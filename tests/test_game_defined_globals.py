from __future__ import annotations

import json
import shutil
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
from candidate_tables import Object32
import game_defined_globals
import linked_aliases

PINS = {"D_800E0BE0": (0x800E0BE0, 23, frozenset({"game_20AE20", "game_20F9A0"})),
        "D_800E0C00": (0x800E0C00, 4, frozenset({"game_20AE20"}))}
TEXT = [0x3C010000, 0xA0380002, 0x03E00008, 0x00000000]  # lui at; sb t8,2(at); jr ra; nop


def build_object(symbols, *, bss_size=0x20, relocations=((0, 5, "D_800E0BE0"), (4, 6, "D_800E0BE0")),
                 bss_name=b".bss", words=TEXT):
    """Minimal ELF32 MIPS REL object: .text, .rel.text, one NOBITS section, symbols.

    ``symbols`` are (name, value, size, info, section) with section "bss",
    "text" or "und"; a section symbol for the storage is always entry 1.
    """
    names = b"\0.text\0.rel.text\0" + bss_name + b"\0.symtab\0.strtab\0.shstrtab\0"
    index = {"und": 0, "text": 1, "bss": 3}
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


def history_object(symbols=(TICK,), **changes):
    return build_object([("func_15000000", 0, 36, 0x12, "text"), *symbols],
                        **{"bss_size": 0x40, "words": HISTORY_TEXT, "relocations": HISTORY_RELOCATIONS, **changes})


def offset_object(symbols=tuple(VECTOR), **changes):
    return build_object([FUNCTION, *symbols],
                        **{"bss_size": 0x10, "words": OFFSET_TEXT, "relocations": OFFSET_RELOCATIONS, **changes})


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
                "units": ["game_20AE20", "game_20F9A0"], **changes}

    def test_reads_address_size_and_units(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.write(root, [self.entry()])
            self.assertEqual(game_defined_globals.manifest(root), {"D_800E0BE0": PINS["D_800E0BE0"]})

    def test_missing_manifest_admits_nothing(self):
        with tempfile.TemporaryDirectory() as temporary:
            self.assertEqual(game_defined_globals.manifest(Path(temporary)), {})

    def test_rejects_unreviewed_or_inconsistent_entries(self):
        second = {"symbol": "D_800E0BF0", "address": "0x800E0BF0", "size": 4, "units": ["game_20AE20"]}
        cases = (
            [self.entry(address="0x800E0BE4")],              # address differs from the name
            [self.entry(symbol="D_8008FE54", address="0x8008FE54")],  # initialized data, not storage
            [self.entry(symbol="buffer")],                    # not an address-bearing name
            [self.entry(size=0)],
            [self.entry(units=[])],
            [self.entry(units=["game_20F9A0", "game_20AE20"])],  # unsorted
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


class VerifyTests(unittest.TestCase):
    def run_verify(self, objects, pins=PINS, storage=None, references=None):
        with tempfile.TemporaryDirectory() as temporary:
            paths = []
            for name, data in objects.items():
                paths.append(Path(temporary) / f"{name}.o")
                paths[-1].write_bytes(data)
            others = []
            for name, data in (references or {}).items():
                others.append(Path(temporary) / f"{name}.s.o")
                others[-1].write_bytes(data)
            return game_defined_globals.verify(paths, pins, storage, others)

    def test_accepts_weakened_definitions_from_every_reviewed_unit(self):
        pins = {"D_800E0BE0": PINS["D_800E0BE0"]}
        weak = game_defined_globals.weaken(build_object([FUNCTION, ARRAY]), "game_20AE20", pins)
        plain = build_object([FUNCTION, ("D_800E0BE0", 0, 0, 0x10, "und")], bss_size=0)
        self.assertEqual(self.run_verify({"game_20AE20": weak, "game_20F9A0": weak, "game_33990": plain}, pins), [])

    def test_reports_unweakened_unreviewed_and_stale_entries(self):
        pins = {"D_800E0BE0": PINS["D_800E0BE0"]}
        strong = build_object([FUNCTION, ARRAY])
        failures = self.run_verify({"game_20AE20": strong, "game_33990": strong}, pins)
        self.assertEqual(len(failures), 3)
        self.assertRegex(failures[0], "not weakened")
        self.assertRegex(failures[1], "not a reviewed defining unit")
        self.assertRegex(failures[2], "not defined by reviewed unit.*game_20AE20, game_20F9A0")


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
