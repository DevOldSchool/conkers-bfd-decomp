from __future__ import annotations

import json
import struct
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
                 bss_name=b".bss"):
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
    text = b"".join(struct.pack(">I", word) for word in TEXT)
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


class ManifestTests(unittest.TestCase):
    def write(self, root, globals_, *, evidence=True):
        (root / "config/game").mkdir(parents=True)
        (root / "docs/evidence").mkdir(parents=True)
        if evidence:
            (root / "docs/evidence/globals.md").write_text("evidence\n")
        (root / game_defined_globals.MANIFEST).write_text(json.dumps({
            "schema_version": 1, "evidence_reference": "docs/evidence/globals.md", "globals": globals_}))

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
        game_defined_globals.manifest()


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

    def test_linker_script_assigns_each_reviewed_address(self):
        script = game_defined_globals.linker_script(PINS)
        self.assertIn("D_800E0BE0 = 0x800E0BE0;\n", script)
        self.assertNotIn("PROVIDE", script)  # A weak definition would win over PROVIDE.


class VerifyTests(unittest.TestCase):
    def run_verify(self, objects, pins=PINS):
        with tempfile.TemporaryDirectory() as temporary:
            paths = []
            for name, data in objects.items():
                paths.append(Path(temporary) / f"{name}.o")
                paths[-1].write_bytes(data)
            return game_defined_globals.verify(paths, pins)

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

    def test_unreviewed_storage_stays_unsupported(self):
        self.assertIsNone(self.definitions(build_object([FUNCTION, ARRAY]), defined=False))

    def test_only_address_halves_may_reference_a_reviewed_global(self):
        data = build_object([FUNCTION, ARRAY], relocations=((0, 4, "D_800E0BE0"),))
        self.assertIsNone(self.definitions(data))
        data = build_object([FUNCTION, ARRAY], relocations=((0, 2, "D_800E0BE0"),))
        self.assertIsNone(self.definitions(data))


if __name__ == "__main__":
    unittest.main()
