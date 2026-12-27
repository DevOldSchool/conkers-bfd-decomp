from __future__ import annotations

import contextlib
import dataclasses
import io
import json
import shutil
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
from candidate_tables import Object32
import compile_c
import create_bootstrap_symbols
import game_defined_globals
import linked_aliases

PINS = {"D_800E0BE0": (0x800E0BE0, 23, frozenset({"game_20AE20", "game_20B0D0"})),
        "D_800E0C00": (0x800E0C00, 4, frozenset({"game_20AE20"}))}
TEXT = [0x3C010000, 0xA0380002, 0x03E00008, 0x00000000]  # lui at; sb t8,2(at); jr ra; nop


def mdebug_section(statics, position, *, storage=3):
    """A minimal IDO -g3 table with one file, at ``position`` in the object.

    ``statics`` are (name, .bss offset, element bytes, count or None for a
    scalar). Offsets in the table are absolute file offsets.
    """
    strings, entries, types = b"\0", b"", []
    for name, value, width, count in statics:
        basic = {1: 3, 2: 5, 4: 10}[width] << 24  # unsigned char, unsigned short, float
        entries += struct.pack(">iiI", len(strings), value, 2 << 26 | storage << 21 | len(types))
        types += [basic] if count is None else [basic | 3 << 12, 0, 0, count - 1, width * 8]
        strings += name.encode() + b"\0"
    strings += bytes(-len(strings) % 4)
    aux = b"".join(struct.pack(">I", word) for word in types)
    start = position + 0x60
    fields = [0] * 23
    fields[7:9] = len(statics), start
    fields[11:13] = len(types), start + len(entries)
    fields[13:15] = len(strings), start + len(entries) + len(aux)
    fields[17:19] = 1, start + len(entries) + len(aux) + len(strings)
    descriptor = [0] * 19
    descriptor[3], descriptor[5], descriptor[13] = len(strings), len(statics), len(types)
    return (struct.pack(">hh23i", 0x7009, 0, *fields) + entries + aux + strings
            + struct.pack(">IIIIIIIIIIhhIIIIIII", *descriptor))


def build_object(symbols, *, statics=(), mdebug=True, bss_size=0x20, relocations=((0, 5, "D_800E0BE0"), (4, 6, "D_800E0BE0")),
                 bss_name=b".bss", words=TEXT):
    """Minimal ELF32 MIPS REL object: .text, .rel.text, one NOBITS section, symbols.

    ``symbols`` are (name, value, size, info, section) with section "bss",
    "text", "und" or "common"; a section symbol for the storage is always entry 1.
    ``statics`` are listed only in .mdebug, as IDO does; see mdebug_section().
    """
    names = b"\0.text\0.rel.text\0" + bss_name + b"\0.symtab\0.strtab\0.shstrtab\0.mdebug\0"
    index = {"und": 0, "text": 1, "bss": 3, "common": 0xFFF2, "scommon": 0xFF03}
    strings = b"\0"
    entries = [struct.pack(">IIIBBH", 0, 0, 0, 0, 0, 0),
               struct.pack(">IIIBBH", 0, 0, 0, 3, 0, 3)]
    order = {"": 1}
    for name, value, size, info, section in symbols:
        order[name] = len(entries)
        entries.append(struct.pack(">IIIBBH", len(strings), value, size, info, 0, index[section]))
        strings += name.encode() + b"\0"
    text = b"".join(struct.pack(">I", word) for word in words)
    rel = b"".join(struct.pack(">II", offset, order[name] << 8 | kind)
                   for offset, kind, name in relocations)
    symtab = b"".join(entries)
    body = bytearray(52)
    headers = [struct.pack(">10I", *([0] * 10))]

    def add(name, kind, flags, data, link=0, info=0, align=4, entsize=0, size=None):
        body.extend(bytes(-len(body) % 4))
        headers.append(struct.pack(">10I", names.index(name), kind, flags, 0, len(body),
                                   len(data) if size is None else size, link, info, align, entsize))
        body.extend(data)

    add(b".text\0", 1, 6, text, align=16)
    add(b".rel.text\0", 9, 0, rel, link=4, info=1, entsize=8)
    add(bss_name + b"\0", 8, 3, b"", align=16, size=bss_size)
    add(b".symtab\0", 2, 0, symtab, link=5, info=2, entsize=16)
    add(b".strtab\0", 3, 0, strings, align=1)
    add(b".shstrtab\0", 3, 0, names, align=1)
    if mdebug:
        body.extend(bytes(-len(body) % 4))
        add(b".mdebug\0", 0x70000005, 0, mdebug_section(statics, len(body)))
    body.extend(bytes(-len(body) % 4))
    offset = len(body)
    body.extend(b"".join(headers))
    body[:52] = struct.pack(">16sHHIIIIIHHHHHH", b"\x7fELF\x01\x02\x01" + bytes(9),
                            1, 8, 1, 0, 0, offset, 0, 52, 0, 0, 40, len(headers), 6)
    return bytes(body)


FUNCTION = ("func_15000000", 0, 16, 0x12, "text")
ARRAY = ("D_800E0BE0", 0, 23, 0x11, "bss")

# game_45B80: a u8 global, then func_15019F20's static history[10] and accumulator.
EVIDENCE = {"evidence_reference": "docs/evidence/globals.md"}
TICK_GLOBAL = {"symbol": "D_800BE5E0", "address": "0x800BE5E0", "size": 1, "units": ["game_45B80"]}
HISTORY_ENTRY = {
    "unit": "game_45B80", "address": "0x800BE5E0", "size": 0x34, **EVIDENCE, "globals": ["D_800BE5E0"],
    "statics": [{"name": "history", "address": "0x800BE5E8", "size": 40},
                {"name": "accumulated", "address": "0x800BE610", "size": 4}],
    "gaps": [{"address": "0x800BE5E1", "size": 7, "evidence": "alignment of history"}]}
# game_157840: three f32 globals, then func_1512AD54's static f32.
VECTOR_GLOBALS = [{"symbol": f"D_{address:08X}", "address": f"0x{address:08X}", "size": 4, "units": ["game_157840"]}
                  for address in (0x800DC1F0, 0x800DC1F4, 0x800DC1F8)]
OFFSET_ENTRY = {
    "unit": "game_157840", "address": "0x800DC1F0", "size": 0x10, **EVIDENCE,
    "globals": ["D_800DC1F0", "D_800DC1F4", "D_800DC1F8"],
    "statics": [{"name": "height_offset", "address": "0x800DC1FC", "size": 4}]}
STATIC_PINS = {entry["symbol"]: (int(entry["address"], 16), entry["size"], frozenset(entry["units"]))
               for entry in (TICK_GLOBAL, *VECTOR_GLOBALS)}
STORAGE = {
    "game_45B80": game_defined_globals.Storage(
        0x800BE5E0, 0x34, ("D_800BE5E0",),
        (("history", 0x800BE5E8, 40), ("accumulated", 0x800BE610, 4)), ((0x800BE5E1, 7),)),
    "game_157840": game_defined_globals.Storage(
        0x800DC1F0, 0x10, ("D_800DC1F0", "D_800DC1F4", "D_800DC1F8"), (("height_offset", 0x800DC1FC, 4),), ())}
TICK = ("D_800BE5E0", 0, 1, 0x11, "bss")
VECTOR = [(f"D_800DC1F{offset:X}", offset, 4, 0x11, "bss") for offset in (0, 4, 8)]
# lui at; swc1 f0,8(at); lui at; lwc1 f10,8(at); lwc1 f18,12(at); lui a0; lw a0,48(a0); lui v0; addiu v0,v0,16
HISTORY_TEXT = [0x3C010000, 0xE4200008, 0x3C010000, 0xC42A0008, 0xC432000C,
                0x3C040000, 0x8C840030, 0x3C020000, 0x24420010]
HISTORY_RELOCATIONS = tuple((4 * index, 5 if word >> 26 == 15 else 6, "")
                            for index, word in enumerate(HISTORY_TEXT))
OFFSET_TEXT = [0x3C060000, 0x24C6000C, 0x3C010000, 0xC428000C]  # lui a2; addiu a2,a2,12; lui at; lwc1 f8,12(at)
OFFSET_RELOCATIONS = ((0, 5, ""), (4, 6, ""), (8, 5, ""), (12, 6, ""))


HISTORY_STATICS = (("history", 8, 4, 10), ("accumulated", 0x30, 4, None))
OFFSET_STATICS = (("height_offset", 0xC, 4, None),)


def history_object(symbols=(TICK,), **changes):
    return build_object([("func_15000000", 0, 36, 0x12, "text"), *symbols],
                        **{"bss_size": 0x40, "statics": HISTORY_STATICS, "words": HISTORY_TEXT, "relocations": HISTORY_RELOCATIONS, **changes})


def offset_object(symbols=tuple(VECTOR), **changes):
    return build_object([FUNCTION, *symbols],
                        **{"bss_size": 0x10, "statics": OFFSET_STATICS, "words": OFFSET_TEXT, "relocations": OFFSET_RELOCATIONS, **changes})


class ManifestTests(unittest.TestCase):
    def write(self, root, globals_, *, evidence=True, **lists):
        (root / "config/game").mkdir(parents=True)
        (root / "docs/evidence").mkdir(parents=True)
        if evidence:
            (root / "docs/evidence/globals.md").write_text("evidence\n")
        (root / game_defined_globals.MANIFEST).write_text(json.dumps({
            "schema_version": 1, "evidence_reference": "docs/evidence/globals.md", "globals": globals_,
            **lists}))

    def entry(self, **changes):
        return {"symbol": "D_800E0BE0", "address": "0x800E0BE0", "size": 23,
                "units": ["game_20AE20", "game_20B0D0"], **changes}

    def test_reads_address_size_and_units(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.write(root, [self.entry()])
            self.assertEqual(game_defined_globals.manifest(root), {"D_800E0BE0": PINS["D_800E0BE0"]})

    def test_reads_the_address_of_a_renamed_global_from_the_symbol_file(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.write(root, [self.entry(symbol="gOptions")])
            symbols = root / game_defined_globals.SYMBOLS
            symbols.parent.mkdir(parents=True)
            symbols.write_text("gOptions = 0x800E0BE0;\n")
            self.assertEqual(game_defined_globals.manifest(root), {"gOptions": PINS["D_800E0BE0"]})
            for text in ("gOptions = 0x800E0BE4;\n", "gOther = 0x800E0BE0;\n"):
                symbols.write_text(text)
                with self.assertRaises(ValueError, msg=text):
                    game_defined_globals.manifest(root)

    def test_missing_manifest_admits_nothing(self):
        with tempfile.TemporaryDirectory() as temporary:
            self.assertEqual(game_defined_globals.manifest(Path(temporary)), {})

    def test_rejects_unreviewed_or_inconsistent_entries(self):
        second = {"symbol": "D_800E0BF0", "address": "0x800E0BF0", "size": 4, "units": ["game_20AE20"]}
        cases = (
            [self.entry(address="0x800E0BE4")],              # address differs from the name
            [self.entry(symbol="D_8008FE54", address="0x8008FE54")],  # initialized data, not storage
            [self.entry(symbol="buffer")],                    # neither states an address nor has a recorded one
            [self.entry(size=0)],
            [self.entry(units=[])],
            [self.entry(units=["game_20B0D0", "game_20AE20"])],  # unsorted
            [self.entry(), second],                           # overlaps the 23-byte array
            [second, self.entry()],                           # unsorted
            [self.entry(), self.entry()],                     # duplicate
        )
        for globals_ in cases:
            with tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.write(root, globals_)
                with self.assertRaises(ValueError, msg=globals_):
                    game_defined_globals.manifest(root)

    def test_requires_recorded_evidence(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.write(root, [self.entry()], evidence=False)
            with self.assertRaisesRegex(ValueError, "evidence"):
                game_defined_globals.manifest(root)

    def test_repository_manifest_is_valid(self):
        game_defined_globals.static_storage()

    def read_storage(self, storage, globals_=()):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.write(root, list(globals_), static_storage=storage)
            return game_defined_globals.static_storage(root)

    def test_reads_both_reviewed_static_shapes(self):
        self.assertEqual(self.read_storage([HISTORY_ENTRY, OFFSET_ENTRY], [TICK_GLOBAL, *VECTOR_GLOBALS]), STORAGE)

    def test_manifest_without_statics_admits_none(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.assertEqual(game_defined_globals.static_storage(root), {})
            self.write(root, [self.entry()])
            self.assertEqual(game_defined_globals.static_storage(root), {})

    def test_rejects_inconsistent_static_storage(self):
        history, accumulated = HISTORY_ENTRY["statics"]
        gap, = HISTORY_ENTRY["gaps"]
        cases = {
            "unsorted or overlapping": {"address": "0x800B0DB0"},          # before the cleared interval
            "16-byte boundary": {"address": "0x800BE5E8"},
            "invalid size": {"size": 0},
            "one entry per named unit": {"unit": "src/game"},
            "recorded evidence": {"evidence_reference": "docs/evidence/missing.md"},
            "unknown static storage field": {"padding": 12},
            "lists of globals": {"statics": []},
            "exactly the reviewed globals": {"globals": []},               # a global shares the bytes
            "covered exactly at 0x800BE5E1": {"gaps": []},                 # silent padding
            "needs its evidence": {"gaps": [{**gap, "evidence": " "}]},
            "covered exactly at 0x800BE610": {"statics": [history]},       # a missing object
            "covered exactly at 0x800BE614": {"size": 0x40},               # as1's tail padding
            "start and end with an object": {"size": 0x40, "gaps": [
                gap, {"address": "0x800BE614", "size": 12, "evidence": "tail"}]},
            "statics are unsorted": {"statics": [accumulated, history]},
            "own descriptive name": {"statics": [history, {**accumulated, "name": "history"}]},
        }
        for message, change in cases.items():
            with self.subTest(message), self.assertRaisesRegex(ValueError, message):
                self.read_storage([{**HISTORY_ENTRY, **change}], [TICK_GLOBAL])
        overlap = {**accumulated, "address": "0x800BE60C", "size": 8}
        address_name = {**accumulated, "name": "D_800BE610"}
        for change, message in ((overlap, "covered exactly"), (address_name, "own descriptive name")):
            with self.assertRaisesRegex(ValueError, message):
                self.read_storage([{**HISTORY_ENTRY, "statics": [history, change]}], [TICK_GLOBAL])

    def test_static_storage_is_sorted_unique_and_disjoint_from_globals(self):
        with self.assertRaisesRegex(ValueError, "unsorted"):
            self.read_storage([OFFSET_ENTRY, HISTORY_ENTRY], [TICK_GLOBAL, *VECTOR_GLOBALS])
        with self.assertRaisesRegex(ValueError, "one entry per named unit"):
            self.read_storage([HISTORY_ENTRY, HISTORY_ENTRY], [TICK_GLOBAL])
        # A global of another unit overlaps the accumulator.
        foreign = {"symbol": "D_800BE610", "address": "0x800BE610", "size": 4, "units": ["game_33990"]}
        with self.assertRaisesRegex(ValueError, "exactly the reviewed globals"):
            self.read_storage([HISTORY_ENTRY], [TICK_GLOBAL, foreign])
        # The unit defines a further global that the section does not hold.
        outside = {"symbol": "D_800E0C00", "address": "0x800E0C00", "size": 4, "units": ["game_45B80"]}
        with self.assertRaisesRegex(ValueError, "exactly the reviewed globals"):
            self.read_storage([HISTORY_ENTRY], [TICK_GLOBAL, outside])


class ReviewedDefinitionTests(unittest.TestCase):
    def check(self, data, unit="game_20AE20"):
        return game_defined_globals.reviewed_definitions(Object32(data), unit, PINS)

    def test_object_without_storage_needs_no_review(self):
        data = build_object([FUNCTION, ("D_800E0BE0", 0, 0, 0x10, "und")], bss_size=0)
        self.assertEqual(self.check(data, "game_33990"), (None, {}, []))

    def test_reviewed_definition_resolves_to_its_address(self):
        bss, addresses, offsets = self.check(build_object([FUNCTION, ARRAY]))
        self.assertEqual((bss, addresses, len(offsets)), (3, {"D_800E0BE0": 0x800E0BE0}, 1))

    def test_rejects_storage_the_manifest_does_not_cover(self):
        cases = {
            "not a reviewed global": [FUNCTION, ("D_800E0BE8", 0, 23, 0x11, "bss")],
            "reviewed as 0x17": [FUNCTION, ("D_800E0BE0", 0, 24, 0x11, "bss")],
            "not one global object": [FUNCTION, ("D_800E0BE0", 0, 23, 0x01, "bss")],  # static
            "without a reviewed global": [FUNCTION, ("D_800E0BE0", 0, 0, 0x10, "und")],
            "overlap": [FUNCTION, ARRAY, ("D_800E0C00", 0x10, 4, 0x11, "bss")],
        }
        for message, symbols in cases.items():
            with self.assertRaisesRegex(ValueError, message):
                self.check(build_object(symbols, relocations=()))
        with self.assertRaisesRegex(ValueError, "not a reviewed defining unit"):
            self.check(build_object([FUNCTION, ARRAY]), "game_33990")

    def test_rejects_static_storage_beside_a_reviewed_global(self):
        # A static after the last global has no symbol: only the extent shows it.
        with self.assertRaisesRegex(ValueError, "extends beyond"):
            self.check(build_object([FUNCTION, ARRAY], bss_size=0x30))
        # One inside the alignment slack is reached through the section symbol.
        with self.assertRaisesRegex(ValueError, "not a reviewed global"):
            self.check(build_object([FUNCTION, ARRAY], relocations=((0, 5, ""), (4, 6, ""))))

        # One that nothing references shows only in IDO's symbol table.
        with self.assertRaisesRegex(ValueError, r"slack: static at .bss\+0x18 is unreviewed"):
            self.check(build_object([FUNCTION, ARRAY], statics=(("slack", 0x18, 4, None),)))
        with self.assertRaisesRegex(ValueError, "cannot be listed: object has no .mdebug"):
            self.check(build_object([FUNCTION, ARRAY], mdebug=False))

    def test_rejects_common_storage(self):
        for section in ("common", "scommon"):
            common = ("pool", 4, 64, 0x11, section)
            for symbols, size in (([FUNCTION, ARRAY, common], 0x20), ([FUNCTION, common], 0)):
                with self.subTest(section=section, size=size), \
                        self.assertRaisesRegex(ValueError, "pool: common storage is unreviewed"):
                    self.check(build_object(symbols, bss_size=size, relocations=()))

    def test_rejects_storage_outside_bss(self):
        with self.assertRaisesRegex(ValueError, "other than one .bss"):
            self.check(build_object([FUNCTION, ARRAY], bss_name=b".sbss"))


class StaticStorageTests(unittest.TestCase):
    def check(self, data, unit="game_45B80", storage=STORAGE):
        return game_defined_globals.reviewed_definitions(Object32(data), unit, STATIC_PINS, storage)

    def test_accepts_both_reviewed_shapes(self):
        self.assertEqual(self.check(history_object())[:2], (3, {"D_800BE5E0": 0x800BE5E0}))
        self.assertEqual(self.check(offset_object(), "game_157840")[1],
                         {f"D_800DC1F{offset:X}": 0x800DC1F0 + offset for offset in (0, 4, 8)})

    def test_rejects_an_unlisted_static(self):
        for storage in ({}, {"game_157840": STORAGE["game_157840"]}, None):
            with self.assertRaises(ValueError):
                self.check(history_object(), storage=storage)
        with self.assertRaisesRegex(ValueError, "without a reviewed global"):
            self.check(history_object(()), storage={})
        # The other reviewed unit's object under this unit's name.
        with self.assertRaisesRegex(ValueError, "not a reviewed defining unit"):
            self.check(offset_object())

    def test_rejects_wrong_size_and_alignment(self):
        for size in (0x30, 0x38, 0x50):
            with self.assertRaisesRegex(ValueError, "reviewed as 0x34"):
                self.check(history_object(bss_size=size))
        data = bytearray(history_object())
        shoff, = struct.unpack_from(">I", data, 0x20)
        struct.pack_into(">I", data, shoff + 3 * 40 + 32, 32)
        with self.assertRaisesRegex(ValueError, "alignment is 32"):
            self.check(bytes(data))

    def test_rejects_a_base_the_globals_contradict(self):
        with self.assertRaisesRegex(ValueError, r"at .bss\+0x4, reviewed at 0x800BE5E0"):
            self.check(history_object((("D_800BE5E0", 4, 1, 0x11, "bss"),)))

    def test_rejects_a_missing_or_unlisted_object(self):
        with self.assertRaisesRegex(ValueError, "D_800BE5E0: not defined"):
            self.check(history_object(()))
        with self.assertRaisesRegex(ValueError, "extra: .bss definition is not a reviewed global"):
            self.check(history_object((TICK, ("extra", 0x34, 4, 0x01, "bss"))))
        # Nothing reaches the accumulator, so its review states nothing true.
        with self.assertRaisesRegex(ValueError, "accumulated: no reference reaches"):
            self.check(history_object(relocations=HISTORY_RELOCATIONS[:5] + HISTORY_RELOCATIONS[7:]))
        with self.assertRaisesRegex(ValueError, "no longer defines"):
            self.check(history_object(((*TICK[:1], 0, 0, 0x10, "und"),), bss_size=0, relocations=()))

    def test_requires_exactly_the_listed_statics(self):
        history, accumulated = HISTORY_STATICS
        cases = {
            "gap: static at 0x800BE5E4 with 0x4 bytes": (("gap", 4, 1, 4), history, accumulated),
            "tail: static at 0x800BE614 with 0x4 bytes": (history, accumulated, ("tail", 0x34, 4, None)),
            "history: static at 0x800BE5E8 with 0x10 bytes": (
                ("history", 8, 4, 4), ("other", 0x18, 4, 6), accumulated),
            "history: static at 0x800BE5E8 with 0x24 bytes": (("history", 8, 4, 9), accumulated),
            "history: static at 0x800BE5EC with 0x28 bytes": (("history", 0xC, 4, 10), accumulated),
            "total: static at 0x800BE610": (history, ("total", 0x30, 4, None)),
            "accumulated: the object does not define": (history,),
            "exactly once": (history, history, accumulated),
        }
        for message, statics in cases.items():
            with self.subTest(message), self.assertRaisesRegex(ValueError, message):
                self.check(history_object(statics=statics))

    def test_requires_reviewed_extents_to_be_the_real_ones(self):
        reviewed = STORAGE["game_45B80"]
        cases = (  # One entry over both statics, a gap taken into one, and a gap cut out of one.
            ((("history", 0x800BE5E8, 44),), reviewed.gaps),
            ((("history", 0x800BE5E4, 44), reviewed.statics[1]), ((0x800BE5E1, 3),)),
            ((("history", 0x800BE5E8, 36), reviewed.statics[1]), (*reviewed.gaps, (0x800BE60C, 4))),
        )
        for statics, gaps in cases:
            storage = {"game_45B80": dataclasses.replace(reviewed, statics=statics, gaps=gaps)}
            with self.subTest(statics=statics), \
                    self.assertRaisesRegex(ValueError, "history: static at 0x800BE5E8 with 0x28 bytes is not reviewed"):
                self.check(history_object(), storage=storage)

    def test_fails_closed_without_a_readable_symbol_table(self):
        with self.assertRaisesRegex(ValueError, "cannot be listed: object has no .mdebug"):
            self.check(history_object(mdebug=False))
        data = history_object()
        table = data.rindex(struct.pack(">hh", 0x7009, 0))
        for damaged in (data[:table] + bytes(2) + data[table + 2:],                       # unknown header
                        data[:table + 36] + struct.pack(">i", len(data)) + data[table + 40:]):  # symbols past the end
            with self.assertRaisesRegex(ValueError, "cannot be listed"):
                self.check(damaged)
        # A type the reader cannot size is not assumed to fit.
        position = data.index(struct.pack(">I", 10 << 24 | 3 << 12), table)
        with self.assertRaisesRegex(ValueError, "history: static at 0x800BE5E8 with an unreadable size"):
            self.check(data[:position] + struct.pack(">I", 63 << 24) + data[position + 4:])

    def test_rejects_an_addend_outside_every_listed_static(self):
        for low in (0x0, 0x4, 0x34, 0x3C, 0x40, 0xFFFC):  # the global, the gap, tail padding, beyond, before
            words = [*HISTORY_TEXT[:8], 0x24420000 | low]
            with self.subTest(low=low), self.assertRaisesRegex(ValueError, "outside every reviewed static"):
                self.check(history_object(words=words))
        # The high half counts too: %hi 1 with %lo 0x10 is .bss+0x10010.
        with self.assertRaisesRegex(ValueError, "outside every reviewed static"):
            self.check(history_object(words=[*HISTORY_TEXT[:7], 0x3C020001, HISTORY_TEXT[8]]))

    def test_checks_a_later_low_half_against_the_shared_high_half(self):
        words = [*HISTORY_TEXT[:4], 0xC4320034, *HISTORY_TEXT[5:]]
        with self.assertRaisesRegex(ValueError, "reference at 0x10 .* 0x800BE614"):
            self.check(history_object(words=words))

    def test_checks_a_low_half_against_every_high_half_in_use(self):
        # lui at,0; lbu v0,0(at); lui v1,1; lbu a0,0(v1); lbu a1,2(at): the last
        # load reads the gap at +2, not +0x10002, and only the registers say so.
        words = [0x3C010000, 0x90220000, 0x3C030001, 0x90640000, 0x90250002]
        relocations = tuple((4 * index, 5 if word >> 26 == 15 else 6, "") for index, word in enumerate(words))
        storage = {"game_wide": game_defined_globals.Storage(
            0x800C0000, 0x10010, (), (("flag", 0x800C0000, 2), ("big", 0x800C0008, 0x10008)), ((0x800C0002, 6),))}
        data = build_object([FUNCTION], bss_size=0x10010, words=words, relocations=relocations,
                            statics=(("flag", 0, 2, None), ("big", 8, 1, 0x10008)))
        with self.assertRaisesRegex(ValueError, "reference at 0x10 .* 0x800C0002, outside every reviewed static"):
            self.check(data, "game_wide", storage)

    def test_checks_whole_word_pointers(self):
        words = [*HISTORY_TEXT, 0x10]
        self.check(history_object(words=words, relocations=(*HISTORY_RELOCATIONS, (36, 2, ""))))
        with self.assertRaisesRegex(ValueError, "outside every reviewed static"):
            self.check(history_object(words=[*HISTORY_TEXT, 0x34],
                                      relocations=(*HISTORY_RELOCATIONS, (36, 2, ""))))

    def test_rejects_unpaired_and_unsupported_relocations(self):
        cases = {"has no R_MIPS_HI16": ((4, 6, ""),),
                 "has no R_MIPS_LO16": (*HISTORY_RELOCATIONS[:-1],),
                 "unsupported relocation type 4": (*HISTORY_RELOCATIONS[:-2], (28, 4, "")),
                 "not on a lui": ((4, 5, ""),)}
        for message, relocations in cases.items():
            with self.subTest(message), self.assertRaisesRegex(ValueError, message):
                self.check(history_object(relocations=relocations))

    def test_rejects_a_reference_that_leaves_the_shared_global(self):
        relocations = (*HISTORY_RELOCATIONS, (36, 5, "D_800BE5E0"), (40, 6, "D_800BE5E0"))
        self.check(history_object(words=[*HISTORY_TEXT, 0x3C010000, 0x90210000], relocations=relocations))
        with self.assertRaisesRegex(ValueError, "leaves D_800BE5E0"):
            self.check(history_object(words=[*HISTORY_TEXT, 0x3C010000, 0x90210008], relocations=relocations))


class WeakenTests(unittest.TestCase):
    def test_weakens_only_reviewed_definitions_and_is_idempotent(self):
        data = build_object([FUNCTION, ARRAY])
        weakened = game_defined_globals.weaken(data, "game_20AE20", PINS)
        self.assertIsNotNone(weakened)
        infos = {name: info for _, name, _, _, info, _ in game_defined_globals.symbol_records(Object32(weakened))}
        self.assertEqual((infos["D_800E0BE0"], infos["func_15000000"]), (0x21, 0x12))
        self.assertIsNone(game_defined_globals.weaken(weakened, "game_20AE20", PINS))
        self.assertIsNone(game_defined_globals.weaken(
            build_object([FUNCTION, ("D_800E0BE0", 0, 0, 0x10, "und")], bss_size=0), "game_33990", PINS))

    def test_trims_reviewed_static_storage_and_is_idempotent(self):
        built = game_defined_globals.weaken(history_object(), "game_45B80", STATIC_PINS, STORAGE)
        obj = Object32(built)
        self.assertEqual(obj.sections[3][5], 0x34)
        self.assertEqual({name: info for _, name, _, _, info, section in game_defined_globals.symbol_records(obj)
                          if section == 3}, {"": 3, "D_800BE5E0": 0x21})
        self.assertIsNone(game_defined_globals.weaken(built, "game_45B80", STATIC_PINS, STORAGE))

    def test_linker_script_places_and_asserts_static_storage(self):
        script = game_defined_globals.linker_script(STATIC_PINS, STORAGE)
        self.assertIn(".game_storage_game_45B80 0x800BE5E0 (NOLOAD) : SUBALIGN(16) { */game_45B80.o(.bss) }", script)
        self.assertIn("ASSERT(ADDR(.game_storage_game_45B80) == 0x800BE5E0,", script)
        self.assertIn("ASSERT(SIZEOF(.game_storage_game_45B80) == 0x34,", script)
        self.assertNotIn("SECTIONS", game_defined_globals.linker_script(STATIC_PINS, {}))

    def test_linker_script_assigns_each_reviewed_address(self):
        script = game_defined_globals.linker_script(PINS)
        self.assertIn("D_800E0BE0 = 0x800E0BE0;\n", script)
        self.assertNotIn("PROVIDE", script)  # A weak definition would win over PROVIDE.


class RecordedNamesTests(unittest.TestCase):
    def test_reads_the_symbol_file_as_the_link_does(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            path = root / game_defined_globals.SYMBOLS
            path.parent.mkdir(parents=True)
            path.write_text("gFirst = 0x800BE5D8; // size:0x4\n"
                            "gTwice = 0x800BE5E0;\ngTwice = 0x800BE5EC; // the link takes the later record\n"
                            "effect_link = 0x15000010; // type:func\n"
                            "D_800BE610 = 0x800BE5EC;\nfunc_15000000 = 0x800BE5EC; // type:func\n"
                            "// gComment = 0x800BE5EC;\n")
            names = game_defined_globals.recorded_names(root)
            self.assertEqual(names, {"gFirst": 0x800BE5D8, "gTwice": 0x800BE5EC, "effect_link": 0x15000010})
            source = root / "unit.c"
            source.write_text("gFirst gTwice effect_link D_800BE610 func_15000000 gComment\n")
            self.assertEqual(names, create_bootstrap_symbols.named_symbols([path], [source]))
            with self.assertRaises(OSError):
                game_defined_globals.recorded_names(root / "absent")

    def test_repository_names_are_read(self):
        names = game_defined_globals.recorded_names()
        self.assertTrue(names)
        self.assertFalse([name for name in names if game_defined_globals.SYMBOL.fullmatch(name)])


class VerifyTests(unittest.TestCase):
    def run_verify(self, objects, pins=PINS, storage=None, references=None, names=None):
        with tempfile.TemporaryDirectory() as temporary:
            paths = []
            for name, data in objects.items():
                paths.append(Path(temporary) / f"{name}.o")
                paths[-1].write_bytes(data)
            others = []
            for name, data in (references or {}).items():
                others.append(Path(temporary) / f"{name}.s.o")
                others[-1].write_bytes(data)
            return game_defined_globals.verify(paths, pins, storage, others, names)

    def test_accepts_weakened_definitions_from_every_reviewed_unit(self):
        pins = {"D_800E0BE0": PINS["D_800E0BE0"]}
        weak = game_defined_globals.weaken(build_object([FUNCTION, ARRAY]), "game_20AE20", pins)
        plain = build_object([FUNCTION, ("D_800E0BE0", 0, 0, 0x10, "und")], bss_size=0)
        self.assertEqual(self.run_verify({"game_20AE20": weak, "game_20B0D0": weak, "game_33990": plain}, pins), [])

    def test_reports_unweakened_unreviewed_and_stale_entries(self):
        pins = {"D_800E0BE0": PINS["D_800E0BE0"]}
        strong = build_object([FUNCTION, ARRAY])
        failures = self.run_verify({"game_20AE20": strong, "game_33990": strong}, pins)
        self.assertEqual(len(failures), 3)
        self.assertRegex(failures[0], "not weakened")
        self.assertRegex(failures[1], "not a reviewed defining unit")
        self.assertRegex(failures[2], "not defined by reviewed unit.*game_20AE20, game_20B0D0")


    def static_objects(self):
        return {unit: game_defined_globals.weaken(data, unit, STATIC_PINS, STORAGE)
                for unit, data in (("game_45B80", history_object()), ("game_157840", offset_object()))}

    def test_accepts_reviewed_static_storage(self):
        self.assertEqual(self.run_verify(self.static_objects(), STATIC_PINS, STORAGE), [])

    def test_reports_untrimmed_stale_and_unlisted_static_storage(self):
        objects = self.static_objects()
        pins = {"D_800BE5E0": STATIC_PINS["D_800BE5E0"]}
        storage = {"game_45B80": STORAGE["game_45B80"]}
        # Weak but still padded: the padding would cover other units' globals.
        padded = game_defined_globals.weaken(history_object(), "game_45B80", pins, storage)
        padded = bytearray(padded)
        shoff, = struct.unpack_from(">I", padded, 0x20)
        struct.pack_into(">I", padded, shoff + 3 * 40 + 20, 0x40)
        self.assertRegex("\n".join(self.run_verify({"game_45B80": bytes(padded)}, pins, storage)), "not trimmed")
        plain = build_object([FUNCTION, ("D_800E0BE0", 0, 0, 0x10, "und")], bss_size=0)
        self.assertRegex("\n".join(self.run_verify({"game_33990": plain}, {}, storage)),
                         "game_45B80: reviewed static storage is not defined by any object")
        self.assertRegex("\n".join(self.run_verify({"game_45B80": plain}, {}, storage)), "no longer defines")
        self.assertRegex("\n".join(self.run_verify(objects, STATIC_PINS, storage)),
                         "game_157840.o: .bss is referenced through a symbol that is not a reviewed global")

    def test_reports_objects_that_name_a_static_or_gap(self):
        for name, hit in (("D_800BE5EC", True), ("D_800BE610", True), ("D_800BE5E4", True),
                          ("D_800BE5E0", False), ("D_800BE614", False)):
            other = build_object([FUNCTION, (name, 0, 0, 0x10, "und")], bss_size=0, relocations=())
            for arguments in ({"objects": {**self.static_objects(), "game_33990": other}},
                              {"objects": self.static_objects(), "references": {"data": other}}):
                failures = self.run_verify(pins=STATIC_PINS, storage=STORAGE, **arguments)
                with self.subTest(name=name):
                    self.assertEqual(len(failures), int(hit))

    def test_reports_references_that_reach_a_static_through_an_addend(self):
        def references(name, *words):
            return build_object([FUNCTION, (name, 0, 0, 0x10, "und")], bss_size=0, words=words, relocations=tuple(
                (4 * index, {15: 5}.get(word >> 26, 6), name) for index, word in enumerate(words)))

        cases = (
            (references("D_800BE5D8", 0x3C010000, 0xAC220038), "D_800BE5D8: .* 0x4 .* 0x800BE610"),
            (references("D_800BE5E0", 0x3C010000, 0xE4200008), "D_800BE5E0: .* 0x800BE5E8"),
            (references("D_800BE5E0", 0x3C010000, 0xE4200000, 0xE4200004), "D_800BE5E0: .* 0x8 .* 0x800BE5E4"),
            (references("D_800CE610", 0x3C01FFFF, 0xAC220000), "D_800CE610: .* 0x800BE610"),
            (references("D_800BE614", 0xAC22FFFC), "D_800BE614: .* 0x800BE610"),  # lui shared with another label
            (references("D_800BE5D8", 0x3C010000, 0xAC22003C), None),             # the global after the statics
            (references("D_800BE5E0", 0x3C010001, 0xAC220008), None),
            (build_object([FUNCTION, ("D_800BE5D8", 0, 0, 0x10, "und")], bss_size=0, words=[0x38],
                          relocations=((0, 2, "D_800BE5D8"),)), "D_800BE5D8: .* 0x800BE610"),
        )
        for other, message in cases:
            for arguments in ({"objects": {**self.static_objects(), "game_33990": other}},
                              {"objects": self.static_objects(), "references": {"data": other}}):
                failures = self.run_verify(pins=STATIC_PINS, storage=STORAGE, **arguments)
                with self.subTest(message=message, references="references" in arguments):
                    self.assertEqual(len(failures), int(message is not None), failures)
                    if message:
                        self.assertRegex(failures[0], message + ", a static or gap in the storage of game_45B80")

    def test_recorded_name_is_checked_like_the_label_of_its_address(self):
        # A renamed global states no address; the reviewed symbol file gives it.
        names = {"gHistoryTick": 0x800BE5EC, "gHistoryGap": 0x800BE610, "gBefore": 0x800BE5D8,
                 "gHistory": 0x800BE5E0, "gAfter": 0x800BE614}
        named = lambda name: build_object([FUNCTION, (name, 0, 0, 0x10, "und")], bss_size=0, relocations=())
        reaching = build_object([FUNCTION, ("gBefore", 0, 0, 0x10, "und")], bss_size=0,
                                words=(0x3C010000, 0xAC220038),
                                relocations=((0, 5, "gBefore"), (4, 6, "gBefore")))
        cases = ((named("gHistoryTick"), "gHistoryTick: names a static or gap in the storage of game_45B80"),
                 (named("gHistoryGap"), "gHistoryGap: names a static or gap in the storage of game_45B80"),
                 (named("gHistory"), None), (named("gAfter"), None), (named("gUnrecorded"), None),
                 (reaching, "gBefore: .* 0x800BE610, a static or gap in the storage of game_45B80"))
        for other, message in cases:
            for arguments in ({"objects": {**self.static_objects(), "game_33990": other}},
                              {"objects": self.static_objects(), "references": {"data": other}}):
                with self.subTest(message=message, references="references" in arguments):
                    failures = self.run_verify(pins=STATIC_PINS, storage=STORAGE, names=names, **arguments)
                    self.assertEqual(len(failures), int(message is not None), failures)
                    if message:
                        self.assertRegex(failures[0], message)
                    # Without the recorded names the spelling alone says nothing.
                    self.assertEqual([], self.run_verify(pins=STATIC_PINS, storage=STORAGE, **arguments))

    def test_a_jump_to_a_function_of_the_object_is_no_reference(self):
        # as1 relocates a call to a global function of the same object against its name.
        names = {"effect_link": 0x15000010, "gTick": 0x800BE5D8}

        def jumping(*symbol):
            return build_object([FUNCTION, symbol], bss_size=0x10, words=(0x0C000000,),
                                relocations=((0, 4, symbol[0]),))

        for symbol in (("effect_link", 0, 16, 0x12, "text"), ("effect_link", 0, 0, 0x10, "und"),
                       ("D_800BE5D8", 0, 16, 0x12, "text")):
            with self.subTest(symbol=symbol):
                found = game_defined_globals.named_static_storage(Object32(jumping(*symbol)), STORAGE, names)
                self.assertEqual(found, [])
        own = build_object([FUNCTION, ("effect_link", 0, 16, 0x12, "text")], bss_size=0, words=(0x0C000000,),
                           relocations=((0, 4, "effect_link"),))
        for arguments in ({"objects": {**self.static_objects(), "game_33990": own}},
                          {"objects": self.static_objects(), "references": {"data": own}}):
            self.assertEqual([], self.run_verify(pins=STATIC_PINS, storage=STORAGE, names=names, **arguments))
        # A jump into storage stays unsupported, whatever names it.
        for name in ("gTick", "D_800BE5D8"):
            with self.subTest(name=name), self.assertRaisesRegex(
                    ValueError, f"{name} is referenced through unsupported relocation type 4"):
                game_defined_globals.named_static_storage(
                    Object32(jumping(name, 0, 4, 0x11, "bss")), STORAGE, names)

    def test_verify_command_checks_the_recorded_names(self):
        named = build_object([FUNCTION, ("gHistoryTick", 0, 0, 0x10, "und")], bss_size=0, relocations=())
        with tempfile.TemporaryDirectory() as temporary:
            paths = []
            for unit, data in {**self.static_objects(), "game_33990": named}.items():
                paths.append(Path(temporary) / f"{unit}.o")
                paths[-1].write_bytes(data)
            for names, status in (({"gHistoryTick": 0x800BE5EC}, 1), ({"gHistoryTick": 0x800BE5E0}, 0)):
                errors = io.StringIO()
                with mock.patch.object(game_defined_globals, "manifest", return_value=STATIC_PINS), \
                        mock.patch.object(game_defined_globals, "static_storage", return_value=STORAGE), \
                        mock.patch.object(game_defined_globals, "recorded_names", return_value=names), \
                        mock.patch.object(sys, "argv", ["game_defined_globals.py", "--verify", *map(str, paths)]), \
                        contextlib.redirect_stderr(errors), contextlib.redirect_stdout(io.StringIO()):
                    self.assertEqual(game_defined_globals.main(), status)
                reported = "gHistoryTick: names a static or gap in the storage of game_45B80" in errors.getvalue()
                self.assertEqual(reported, bool(status))

    def test_unsupported_references_to_outside_names_fail(self):
        other = build_object([FUNCTION, ("D_800BE5D8", 0, 0, 0x10, "und")], bss_size=0,
                             relocations=((4, 7, "D_800BE5D8"),))
        for arguments in ({"objects": {**self.static_objects(), "game_33990": other}},
                          {"objects": self.static_objects(), "references": {"data": other}}):
            failures = self.run_verify(pins=STATIC_PINS, storage=STORAGE, **arguments)
            self.assertRegex("\n".join(failures), "D_800BE5D8 is referenced through unsupported relocation type 7")


@unittest.skipUnless(shutil.which("mips-linux-gnu-ld"), "needs the MIPS linker")
class StaticLinkTests(unittest.TestCase):
    """The references resolve to the ROM addresses only at the reviewed base."""

    # lui a2,0x800E; addiu a2,a2,-0x3E04; lui at,0x800E; lwc1 f8,-0x3E04(at)
    LINKED = struct.pack(">4I", 0x3C06800E, 0x24C6C1FC, 0x3C01800E, 0xC428C1FC)

    def link(self, root, objects, script):
        paths = []
        for unit, data in objects.items():
            paths.append(root / f"{unit}.o")
            paths[-1].write_bytes(data)
        (root / "storage.ld").write_text(script)
        (root / "text.ld").write_text("SECTIONS { .text 0x15000000 : { *(.text) } .game_bss (NOLOAD) : { *(.bss) } }\n")
        result = subprocess.run(["mips-linux-gnu-ld", "-T", str(root / "storage.ld"), "-T", str(root / "text.ld"),
                                 "-o", str(root / "linked.elf"), *map(str, paths)], capture_output=True, text=True)
        return result, root / "linked.elf"

    def test_generated_script_places_the_section_at_its_reviewed_address(self):
        storage = {"game_157840": STORAGE["game_157840"]}
        pins = {name: pin for name, pin in STATIC_PINS.items() if "game_157840" in pin[2]}
        data = game_defined_globals.weaken(offset_object(), "game_157840", pins, storage)
        script = game_defined_globals.linker_script(pins, storage)
        with tempfile.TemporaryDirectory() as temporary:
            result, elf = self.link(Path(temporary), {"game_157840": data}, script)
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertEqual(linked_aliases.linked_section(elf, ".text")[1], self.LINKED)
            address, content = linked_aliases.linked_section(elf, ".game_storage_game_157840", storage=True)
            self.assertEqual((address, len(content)), (0x800DC1F0, 0x10))
            with self.assertRaises(ValueError):
                linked_aliases.linked_section(elf, ".text", storage=True)

    def test_linker_rejects_untrimmed_or_absent_storage(self):
        storage = {"game_45B80": STORAGE["game_45B80"]}
        pins = {"D_800BE5E0": STATIC_PINS["D_800BE5E0"]}
        script = game_defined_globals.linker_script(pins, storage)
        for unit in ("game_45B80", "game_33990"):  # as1's padded section; the unit is not linked
            with tempfile.TemporaryDirectory() as temporary:
                result, _ = self.link(Path(temporary), {unit: history_object()}, script)
                self.assertNotEqual(result.returncode, 0)
                self.assertIn("game_45B80 static storage size changed", result.stderr)

    def test_focused_link_differs_from_the_rom_at_any_other_base(self):
        with tempfile.TemporaryDirectory() as temporary:
            path = Path(temporary) / "candidate.o"
            path.write_bytes(offset_object())
            for base, equal in ((0x800DC1F0, True), (0x800DC1E0, False), (0x800DC200, False)):
                payload = linked_aliases.linked_span(
                    path, Object32(path.read_bytes()), "func_15000000", 0x15000000, 16, {},
                    Path(temporary) / "linked", reference=False, section_placements={".bss": (base, 16)})
                with self.subTest(base=base):
                    self.assertEqual(payload == self.LINKED, equal)


@unittest.skipUnless(compile_c.IDO_CC.is_file(), "needs the pinned IDO compiler")
class CompiledStaticTests(unittest.TestCase):
    """IDO's own objects, whose code and relocations are the same with a hidden static."""

    SOURCE = """typedef struct { float x; short y[3]; } Pair;
%(file)sunsigned char D_800BE5E0;
void func_15000000(int index) {
    static float history[10];
%(function)s
    if (index) {
        static unsigned int accumulated;
%(block)s
        accumulated += index;
    }
    history[index] = 1.0f;
    D_800BE5E0 = 1;
}
%(end)s"""

    def compile(self, **parts):
        with tempfile.TemporaryDirectory() as temporary:
            source, output = Path(temporary) / "game_45B80.c", Path(temporary) / "game_45B80.o"
            source.write_text(self.SOURCE % {**dict.fromkeys(("file", "function", "block", "end"), ""), **parts})
            compile_c.run_compile("us", source, output, cwd=compile_c.ROOT, check=True, capture_output=True)
            return output.read_bytes()

    def check(self, data):
        return game_defined_globals.reviewed_definitions(Object32(data), "game_45B80", STATIC_PINS, STORAGE)

    def code(self, data):
        obj = Object32(data)
        names = {name: index for symbols in obj.symbols.values() for name, _, _, index in symbols}
        return (obj.section(names["func_15000000"]), obj.relocations.keys(),
                [obj.sections[index][5] for index in game_defined_globals.storage_sections(obj)])

    def test_accepts_the_reviewed_statics(self):
        self.check(self.compile())

    def test_rejects_hidden_unreferenced_statics(self):
        clean = self.compile()
        for message, parts in (("static at 0x800BE614", {"block": "static float hidden;"}),
                               ("static at 0x800BE618", {"end": "static unsigned int hidden[2];\n"})):
            data = self.compile(**parts)
            with self.subTest(message):
                self.assertEqual(self.code(data), self.code(clean))
                with self.assertRaisesRegex(ValueError, "hidden: " + message):
                    self.check(data)

    def test_reads_every_kind_of_static(self):
        data = self.compile(file="static Pair pair[2]; static signed char byte; static void *pointer;"
                                 " static double wide; extern int outside[4];\n")
        found = {name: size for name, _, size in game_defined_globals.defined_statics(Object32(data))}
        self.assertEqual(found, {"pair": 24, "byte": 1, "pointer": 4, "wide": 8, "history": 40, "accumulated": 4})


class AliasProofTests(unittest.TestCase):
    def definitions(self, data, *, defined=True, unit="game_20AE20"):
        obj = Object32(data)
        review = None
        if defined:
            bss, addresses, _ = game_defined_globals.reviewed_definitions(obj, unit, PINS)
            review = (bss, addresses)
        return linked_aliases.game_definitions(obj, {"func_15000000": 0x15000000}, 1, 0x15000000,
                                               defined=review)

    def test_reviewed_global_resolves_despite_its_addend(self):
        self.assertEqual(self.definitions(build_object([FUNCTION, ARRAY])), {"D_800E0BE0": 0x800E0BE0})

    def test_static_storage_is_left_to_the_linker(self):
        obj = Object32(offset_object())
        arguments = obj, {"func_15000000": 0x15000000}, 1, 0x15000000
        # Nothing is assigned by name: the section address decides every reference.
        self.assertEqual(linked_aliases.game_definitions(*arguments, static_bss=3), {})
        self.assertIsNone(linked_aliases.game_definitions(*arguments))
        self.assertIsNone(linked_aliases.game_definitions(*arguments, defined=(3, {})))

    def test_a_symbolic_zero_that_reads_a_static_needs_the_linked_proof(self):
        obj = Object32(offset_object())
        self.assertTrue(linked_aliases.own_storage_reference(obj, "func_15000000"))
        self.assertTrue(linked_aliases.address_alias_present(obj, obj, "func_15000000", 16, own_rodata=True))
        self.assertFalse(linked_aliases.own_storage_reference(
            Object32(build_object([FUNCTION, ARRAY])), "func_15000000"))
        with tempfile.TemporaryDirectory() as temporary:
            path = Path(temporary) / "candidate.o"
            path.write_bytes(obj.data)
            with self.assertRaisesRegex(ValueError, "no linked proof covers its address"):
                linked_aliases.require_storage_proof(path, "func_15000000")
            path.write_bytes(build_object([FUNCTION, ARRAY]))
            linked_aliases.require_storage_proof(path, "func_15000000")

    def test_unreviewed_storage_stays_unsupported(self):
        self.assertIsNone(self.definitions(build_object([FUNCTION, ARRAY]), defined=False))

    def test_only_address_halves_may_reference_a_reviewed_global(self):
        data = build_object([FUNCTION, ARRAY], relocations=((0, 4, "D_800E0BE0"),))
        self.assertIsNone(self.definitions(data))
        data = build_object([FUNCTION, ARRAY], relocations=((0, 2, "D_800E0BE0"),))
        self.assertIsNone(self.definitions(data))


if __name__ == "__main__":
    unittest.main()
