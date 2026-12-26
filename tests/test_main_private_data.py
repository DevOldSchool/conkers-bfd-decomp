from pathlib import Path
import contextlib
import hashlib
import io
import json
import shutil
import struct
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "scripts"))
import main_private_data as private
from types import SimpleNamespace
ai = SimpleNamespace(SYMBOL="func_80002DB0", TEXT_VRAM=0x80002DB0, TEXT_ROM=0x2DB0,
                     TEXT_SIZE=160, DATA_VRAM=0x8002AB40, DATA_ROM=0x2AB40,
                     SECTION=".main_private_ai_data", FLAG_RELOCATIONS={12:5,16:6,56:5,64:6,68:5,72:6},
                     CALLS={76:"func_80023390",100:"func_800233C0"})
import linked_aliases
from candidate_tables import Object32


def elf(entries, *, kind=2):
    names = b"\0.shstrtab\0" + b"".join(e[0].encode() + b"\0" for e in entries)
    entries = [(".shstrtab", 3, 0, 0, names, 1, 0, 0, 0)] + entries
    body = bytearray(52)
    headers = [(0,) * 10]
    for name, type_, flags, address, payload, alignment, link, info, width in entries:
        body.extend(bytes(-len(body) % max(alignment, 1)))
        headers.append((names.index(name.encode() + b"\0"), type_, flags, address,
                        len(body), len(payload), link, info, alignment, width))
        body.extend(payload)
    body.extend(bytes(-len(body) % 4))
    offset = len(body)
    body.extend(b"".join(struct.pack(">10I", *h) for h in headers))
    body[:52] = struct.pack(">16sHHIIIIIHHHHHH", b"\x7fELF\x01\x02\x01" + bytes(9),
                            kind, 8, 1, 0, 0, offset, 0, 52, 0, 0, 40, len(headers), 1)
    return bytes(body)


def object_image(*, data=bytes(16), alignment=16, flags=3, addend=0, extra=False,
                 data_relocations=(), bss=0, callees=("func_80023390", "func_800233C0")):
    strings = b"\0.data\0" + ai.SYMBOL.encode() + b"\0" + b"".join(name.encode() + b"\0" for name in callees)
    def symbol(name, value, size, info, section):
        return struct.pack(">IIIBBH", strings.index(name.encode() + b"\0"), value, size, info, 0, section)
    symbols = bytes(16) + symbol(".data", 0, len(data), 3, 3) + symbol(ai.SYMBOL, 0, 148, 0x12, 2)
    symbols += symbol(callees[0], 0, 0, 0x12, 0) + symbol(callees[1], 0, 0, 0x12, 0)
    words = [0] * 40
    relocations = []
    for offset, kind in ai.FLAG_RELOCATIONS.items():
        relocations.append(struct.pack(">II", offset, 256 + kind))
    words[4] = addend
    for index, offset in enumerate(ai.CALLS):
        words[offset // 4] = 0x0C000000
        relocations.append(struct.pack(">II", offset, ((3 + index) << 8) | 4))
    if extra:
        relocations.append(struct.pack(">II", 0x14, 261))
    entries = [(".text", 1, 6, 0, struct.pack(">40I", *words), 16, 0, 0, 0),
               (".data", 1, flags, 0, data, alignment, 0, 0, 0),
               (".strtab", 3, 0, 0, strings, 1, 0, 0, 0),
               (".symtab", 2, 0, 0, symbols, 4, 4, 2, 16),
               (".rel.text", 9, 0, 0, b"".join(relocations), 4, 5, 2, 8)]
    if data_relocations:
        # (offset, symbol index, type): symbol 3 is func_80023390, 4 is func_800233C0.
        entries.append((".rel.data", 9, 0, 0, b"".join(struct.pack(">II", offset, (index << 8) | kind)
                                                        for offset, index, kind in data_relocations), 4, 5, 3, 8))
    image = elf(entries, kind=1)
    if bss:
        # A NOBITS section has no file bytes; give it its size afterwards.
        image = bytearray(elf(entries + [(".bss", 8, 3, 0, b"", 16, 0, 0, 0)], kind=1))
        table = struct.unpack_from(">16sHHIIIIIHHHHHH", image)[6]
        struct.pack_into(">I", image, table + (len(entries) + 2) * 40 + 20, bss)
        image = bytes(image)
    return image


def executable(*, flags=1, address=ai.DATA_VRAM, data=bytes(16), alignment=16,
               main_flags=7, main_address=ai.TEXT_VRAM, omit=False, extra=False):
    backing = bytes(ai.DATA_VRAM + 16 - ai.TEXT_VRAM)
    entries = [(".main", 1, main_flags, main_address, backing, 16, 0, 0, 0)]
    if not omit:
        entries.append((ai.SECTION, 1, flags, address, data, alignment, 0, 0, 0))
    if extra:
        entries.append((".main_private_unreviewed", 1, 1, address, bytes(16), 16, 0, 0, 0))
    return elf(entries)


SOURCE = "src/main/another_unit.c"


def manifest(root, data=bytes(16)):
    evidence = root / "docs/evidence/private.md"
    evidence.parent.mkdir(parents=True, exist_ok=True); evidence.write_text("Reviewed ownership fixture")
    unit = {"sources": [SOURCE, "src/main/second_unit.c"],
            "evidence_reference": "docs/evidence/private.md",
            "sections": [{"input": ".data", "output": ai.SECTION, "vram": hex(ai.DATA_VRAM),
                          "rom_offset": hex(ai.DATA_ROM), "size": 16, "alignment": 16, "flags": 3,
                          "sha256": hashlib.sha256(data).hexdigest()}]}
    path = root / private.MANIFEST; path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps({"schema_version": 1, "units": [unit]}))
    return unit


class PrivateDataTests(unittest.TestCase):
    def test_candidate_contract_uses_actual_section_and_nonzero_rom_bytes(self):
        data = bytes(range(16)); rom = bytes(ai.DATA_ROM) + data
        with tempfile.TemporaryDirectory() as temporary:
            unit = manifest(Path(temporary), data)
            obj = Object32(object_image(data=data))
            indices = private.candidate_sections(obj, unit, rom)
            self.assertEqual(indices, frozenset({3}))
            self.assertIsNone(linked_aliases.definitions(obj))
            self.assertEqual(linked_aliases.definitions(obj, private_sections=indices),
                             {"func_80023390": 0x80023390, "func_800233C0": 0x800233C0})
            for kwargs in [{"data": bytes(15)}, {"data": bytes(32)}, {"data": bytes(16)},
                           {"alignment": 8}, {"flags": 1}]:
                with self.subTest(kwargs=kwargs):
                    self.assertIsNone(private.candidate_sections(Object32(object_image(**kwargs)), unit, rom))
            with self.assertRaisesRegex(ValueError, "digest"):
                private.expected_data(unit["sections"][0], rom[:-1])

    def test_unmapped_allocated_storage_and_pointer_initializers_rejected(self):
        with tempfile.TemporaryDirectory() as temporary:
            unit = manifest(Path(temporary)); blob = object_image(); rom = bytes(ai.DATA_ROM + 16)
            headers = struct.unpack_from(">16sHHIIIIIHHHHHH", blob)
            # Make the string table allocated data: extra emitted storage must not be discarded.
            changed = bytearray(blob); struct.pack_into(">II", changed, headers[6] + 4*40 + 4, 1, 2)
            self.assertIsNone(private.candidate_sections(Object32(changed), unit, rom))
            # Relocations originating in initialized storage are unsupported.
            changed = bytearray(blob); struct.pack_into(">I", changed, headers[6] + 6*40 + 28, 3)
            self.assertIsNone(private.candidate_sections(Object32(changed), unit, rom))

    def test_manifest_fails_closed_on_unreviewed_ambiguous_or_invalid_mapping(self):
        mutations = [lambda u: u.update(evidence_reference="docs/evidence/missing.md"),
                     lambda u: u.update(sources=["../other.c"]),
                     lambda u: u["sources"].append(SOURCE),
                     lambda u: u["sections"][0].update(output=".main"),
                     lambda u: u["sections"][0].update(flags=True),
                     lambda u: u["sections"][0].update(vram="0x8002AB41"),
                     lambda u: u["sections"].append(dict(u["sections"][0]))]
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            for mutate in mutations:
                unit = manifest(root); mutate(unit)
                (root / private.MANIFEST).write_text(json.dumps({"schema_version":1,"units":[unit]}))
                with self.subTest(mutate=mutate), self.assertRaises(ValueError): private.mappings(root)
            manifest(root)
            self.assertIsNone(private.mapping(root, "src/main/unreviewed.c"))
            with self.assertRaisesRegex(ValueError, "more than one source"):
                private.active_units(root, [SOURCE, "src/main/second_unit.c"])

    def test_linker_selects_exact_active_object_and_does_not_rewrite_unchanged_file(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary); manifest(root); output = root / "generated.ld"
            private.linker(root, output, [SOURCE]); stamp = output.stat().st_mtime_ns
            self.assertIn("build/us/src/main/another_unit.o(.data)", output.read_text())
            self.assertIn('(INFO)', output.read_text())
            private.linker(root, output, [SOURCE]); self.assertEqual(stamp, output.stat().st_mtime_ns)
            private.linker(root, output, []); self.assertNotIn(ai.SECTION, output.read_text())

    def test_linked_units_get_no_info_copy_and_no_info_check(self):
        # A unit the canonical map links from its own object: an INFO output
        # would take the section out of the image, and one found in the ELF
        # is an unreviewed section.
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary); unit = manifest(root); unit["linked"] = True
            (root / private.MANIFEST).write_text(json.dumps({"schema_version": 1, "units": [unit]}))
            output = root / "generated.ld"; private.linker(root, output, [SOURCE])
            self.assertNotIn(ai.SECTION, output.read_text())
            self.assertNotIn("(INFO)", output.read_text())
            unit["linked"] = "yes"
            (root / private.MANIFEST).write_text(json.dumps({"schema_version": 1, "units": [unit]}))
            with self.assertRaisesRegex(ValueError, "linked flag"):
                private.mappings(root)

    def verify_linked(self, blob):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary); unit = manifest(root); unit["linked"] = True
            (root / private.MANIFEST).write_text(json.dumps({"schema_version": 1, "units": [unit]}))
            (root / "progress").mkdir()
            (root / "progress/source_units.json").write_text(json.dumps({"source_units":[{
                "source":SOURCE,"functions":[ai.SYMBOL],"boundary_evidence":{"us":{"reviewed":True}},
                "regions":{"us":{"start":hex(ai.TEXT_ROM),"end":hex(ai.TEXT_ROM+160)}}}]}))
            (root / "progress/functions.json").write_text(json.dumps({"functions":[{
                "symbol":ai.SYMBOL,"overlay":"main","regions":{"us":{"vram":hex(ai.TEXT_VRAM)}}}]}))
            output = root / "linked.elf"; output.write_bytes(blob)
            stream = io.StringIO()
            with patch.object(private, "validated_rom", return_value=bytes(ai.DATA_ROM+16)), contextlib.redirect_stdout(stream):
                private.verify(root, output, [SOURCE])
            return stream.getvalue()

    def test_linked_unit_is_left_to_the_rom_comparison(self):
        self.assertIn("checked by the ROM comparison", self.verify_linked(executable(omit=True)))
        with self.assertRaisesRegex(ValueError, "missing or inactive"):
            self.verify_linked(executable())

    def verify(self, blob, *, rom=None, reviewed=True):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary); manifest(root)
            (root / "progress").mkdir()
            (root / "progress/source_units.json").write_text(json.dumps({"source_units":[{
                "source":SOURCE,"functions":[ai.SYMBOL],"boundary_evidence":{"us":{"reviewed":reviewed}},
                "regions":{"us":{"start":hex(ai.TEXT_ROM),"end":hex(ai.TEXT_ROM+160)}}}]}))
            (root / "progress/functions.json").write_text(json.dumps({"functions":[{
                "symbol":ai.SYMBOL,"overlay":"main","regions":{"us":{"vram":hex(ai.TEXT_VRAM)}}}]}))
            output = root / "linked.elf"; output.write_bytes(blob)
            with patch.object(private, "validated_rom", return_value=bytes(ai.DATA_ROM+16) if rom is None else rom), contextlib.redirect_stdout(io.StringIO()):
                private.verify(root, output, [SOURCE])

    def test_integration_checks_info_contract_ownership_entire_text_and_backing(self):
        self.verify(executable())
        for kwargs in [{"flags":3}, {"address":ai.DATA_VRAM+16}, {"data":b"\1"+bytes(15)},
                       {"data":bytes(32)}, {"alignment":8}, {"main_flags":1}, {"omit":True}, {"extra":True}]:
            with self.subTest(kwargs=kwargs), self.assertRaises(ValueError): self.verify(executable(**kwargs))
        with self.assertRaisesRegex(ValueError, "owner"): self.verify(executable(), reviewed=False)
        for offset in [ai.TEXT_ROM, ai.TEXT_ROM+159, ai.DATA_ROM, ai.DATA_ROM+15]:
            rom=bytearray(ai.DATA_ROM+16); rom[offset]=1
            with self.subTest(offset=offset), self.assertRaises(ValueError): self.verify(executable(),rom=bytes(rom))

    def test_malformed_elf_and_duplicate_section_rejected(self):
        valid = executable()
        for length in [0, 51, 52, len(valid)-1]:
            with self.subTest(length=length), self.assertRaises(ValueError): private.sections(valid[:length],2)
        h=struct.unpack_from(">16sHHIIIIIHHHHHH",valid); blob=bytearray(valid)
        blob[h[6]+3*40:h[6]+4*40]=blob[h[6]+2*40:h[6]+3*40]
        with self.assertRaisesRegex(ValueError,"duplicate"): private.sections(bytes(blob),2)

    def test_rom_checksum_and_size_required(self):
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary); (root/"config").mkdir(); (root/"roms").mkdir()
            (root/"roms/baserom.us.z64").write_bytes(b"wrong")
            for sha,size in [("0"*40,5),(hashlib.sha1(b"wrong").hexdigest(),6)]:
                (root/"config/roms.json").write_text(json.dumps({"profiles":{"us":{"sha1":sha,"size_bytes":size}}}))
                with patch.object(private.rzip_archive,"normalize_rom",return_value=(b"wrong",None)), self.assertRaisesRegex(ValueError,"checksum-validated"):
                    private.validated_rom(root)


class RelocatedAndBssTests(unittest.TestCase):
    """A listed pointer word and a unit's own reviewed .bss (ruling of 2026-12-24)."""
    ROM_DATA = bytes(4) + struct.pack(">I", 0x80023390) + bytes(8)

    def unit(self, root, relocations, bss=None):
        unit = manifest(root, self.ROM_DATA)
        unit["sections"][0]["relocations"] = relocations
        if bss is not None:
            (root / "config/main").mkdir(parents=True, exist_ok=True)
            (root / "config/main/us-own-bss.ld").write_text("/* fixture */")
            unit["bss"] = {"vram": "0x80036DD0", "size": bss, "alignment": 16,
                           "placement": "config/main/us-own-bss.ld"}
        (root / private.MANIFEST).write_text(json.dumps({"schema_version": 1, "units": [unit]}))
        return private.mappings(root)[0]

    def test_listed_relocation_is_accepted_and_everything_else_refused(self):
        rom = bytes(ai.DATA_ROM) + self.ROM_DATA
        listed = [{"offset": "0x4", "symbol": "func_80023390"}]
        with tempfile.TemporaryDirectory() as temporary:
            unit = self.unit(Path(temporary), listed)
            good = Object32(object_image(data=bytes(16), data_relocations=[(4, 3, 2)]))
            self.assertEqual(private.candidate_sections(good, unit, rom), frozenset({3}))
            self.assertEqual(linked_aliases.definitions(good, private_sections=frozenset({3})),
                             {"func_80023390": 0x80023390, "func_800233C0": 0x800233C0})
            refused = {
                "no relocation in the object": object_image(data=bytes(16)),
                "extra relocation": object_image(data=bytes(16), data_relocations=[(4, 3, 2), (8, 3, 2)]),
                "wrong target": object_image(data=bytes(16), data_relocations=[(4, 4, 2)]),
                "wrong offset": object_image(data=bytes(16), data_relocations=[(8, 3, 2)]),
                "wrong type": object_image(data=bytes(16), data_relocations=[(4, 3, 5)]),
                "addend in the word": object_image(data=bytes(4) + b"\0\0\0\4" + bytes(8), data_relocations=[(4, 3, 2)]),
                "changed value": object_image(data=bytes(12) + b"\0\0\0\1", data_relocations=[(4, 3, 2)]),
                "unlisted private .bss": object_image(data=bytes(16), data_relocations=[(4, 3, 2)], bss=0x40),
            }
            for name, image in refused.items():
                with self.subTest(name=name):
                    self.assertIsNone(private.candidate_sections(Object32(image), unit, rom))

    def test_listed_target_may_carry_a_reviewed_name_of_the_listed_address(self):
        rom = bytes(ai.DATA_ROM) + self.ROM_DATA
        listed = [{"offset": "0x4", "symbol": "func_80023390"}]
        record = lambda address: linked_aliases.ReviewedNames({"osFoo": address}, frozenset({"osFoo"}), frozenset())
        with tempfile.TemporaryDirectory() as temporary:
            unit = self.unit(Path(temporary), listed)
            renamed = Object32(object_image(data=bytes(16), data_relocations=[(4, 3, 2)],
                                            callees=("osFoo", "func_800233C0")))
            self.assertEqual(private.candidate_sections(renamed, unit, rom, record(0x80023390)), frozenset({3}))
            self.assertEqual(linked_aliases.definitions(renamed, private_sections=frozenset({3}),
                                                        names=record(0x80023390)),
                             {"osFoo": 0x80023390, "func_800233C0": 0x800233C0})
            # No record, or a record of another address, is not the listed word.
            for names in (None, linked_aliases.NO_NAMES, record(0x800233C0), record(0x80023394)):
                with self.subTest(names=names):
                    self.assertIsNone(private.candidate_sections(renamed, unit, rom, names))

    def test_listed_target_must_be_the_rom_word(self):
        rom = bytes(ai.DATA_ROM) + self.ROM_DATA
        with tempfile.TemporaryDirectory() as temporary:
            unit = self.unit(Path(temporary), [{"offset": "0x4", "symbol": "func_800233C0"}])
            with self.assertRaisesRegex(ValueError, "relocation target func_800233C0 differs"):
                private.expected_data(unit["sections"][0], rom)
            image = object_image(data=bytes(16), data_relocations=[(4, 4, 2)])
            self.assertIsNone(private.candidate_sections(Object32(image), unit, rom))

    def test_short_address_names_are_targets_too(self):
        section = {"size": 16, "relocations": [{"offset": "0x0", "symbol": "D_42450"},
                                               {"offset": "0x4", "symbol": "D_19EA88"}]}
        self.assertEqual(private.relocated_words(section), {0: ("D_42450", 0x42450), 4: ("D_19EA88", 0x19EA88)})
        for symbol in ("D_", "D_123456789", "D_4245g", "d_42450"):
            with self.subTest(symbol=symbol), self.assertRaisesRegex(ValueError, "relocation"):
                private.relocated_words({"size": 16, "relocations": [{"offset": "0x0", "symbol": symbol}]})

    def test_manifest_refuses_malformed_relocations(self):
        for listed in ([{"offset": "0x2", "symbol": "func_80023390"}], [{"offset": "0x10", "symbol": "func_80023390"}],
                       [{"offset": "0x4", "symbol": "memcpy"}], [{"offset": "0x4", "symbol": "func_80023390", "addend": 4}],
                       [{"offset": "0x4", "symbol": "func_80023390"}] * 2, {"0x4": "func_80023390"}):
            with self.subTest(listed=listed), tempfile.TemporaryDirectory() as temporary:
                with self.assertRaisesRegex(ValueError, "relocation"):
                    self.unit(Path(temporary), listed)

    def test_own_bss_needs_its_reviewed_size_and_placement(self):
        rom = bytes(ai.DATA_ROM) + self.ROM_DATA
        listed = [{"offset": "0x4", "symbol": "func_80023390"}]
        with tempfile.TemporaryDirectory() as temporary:
            unit = self.unit(Path(temporary), listed, bss=0x40)
            image = object_image(data=bytes(16), data_relocations=[(4, 3, 2)], bss=0x40)
            self.assertEqual(len(private.candidate_sections(Object32(image), unit, rom)), 2)
            for size in (0x30, 0x50):
                wrong = object_image(data=bytes(16), data_relocations=[(4, 3, 2)], bss=size)
                with self.subTest(size=size):
                    self.assertIsNone(private.candidate_sections(Object32(wrong), unit, rom))
            missing = object_image(data=bytes(16), data_relocations=[(4, 3, 2)])
            self.assertIsNone(private.candidate_sections(Object32(missing), unit, rom))
            (Path(temporary) / "config/main/us-own-bss.ld").unlink()
            with self.assertRaisesRegex(ValueError, "placement script"):
                private.mappings(Path(temporary))
        with tempfile.TemporaryDirectory() as temporary:
            unit = manifest(Path(temporary), self.ROM_DATA)
            for record in ({"vram": "0x80036DD4", "size": 0x40, "alignment": 16, "placement": "config/main/us-own-bss.ld"},
                           {"vram": "0x80036DD0", "size": 0, "alignment": 16, "placement": "config/main/us-own-bss.ld"},
                           {"vram": "0x80036DD0", "size": 0x40, "alignment": 16, "placement": "../x.ld"}):
                unit["bss"] = record
                with self.subTest(record=record), self.assertRaisesRegex(ValueError, "private .bss"):
                    private.private_bss(unit)


class ReferenceRelocationListTests(unittest.TestCase):
    """The report's reference and the manifest name the same pointer words."""

    def test_listed_main_data_words_agree_with_the_manifest(self):
        root = Path(__file__).resolve().parent.parent
        listed = {}
        for line in (root / "config/relocs/main-data-us.txt").read_text().splitlines():
            parts = dict(field.split(":", 1) for field in line.split()) if line.startswith("rom:") else None
            if parts and parts["symbol"].startswith("D_1000"):
                self.assertEqual(parts["reloc"], "MIPS_32")
                listed[int(parts["rom"], 16)] = parts["symbol"]
        unit = private.mapping(root, "src/main/init_B1B0.c")
        section = next(s for s in unit["sections"] if s["input"] == ".data")
        base = int(section["rom_offset"], 16)
        manifest = {base + offset: symbol for offset, (symbol, _) in private.relocated_words(section).items()}
        self.assertEqual(len(manifest), 16)
        self.assertEqual(listed, manifest)
        for address, symbol in manifest.items():
            self.assertEqual((address - 0x2B074) % 16, 8, hex(address))
            self.assertTrue(0x2B074 <= address < 0x2B9D4, hex(address))
            self.assertRegex(symbol, r"^D_1000[B-C][0-9A-F]{3}$")


@unittest.skipUnless(shutil.which("mips-linux-gnu-as") and shutil.which("mips-linux-gnu-ld"),
                     "requires pinned MIPS binutils")
class PrivateLinkedTests(unittest.TestCase):
    def assemble(self, root, name, *, raw=False, mutation=None, flag_addend=0, data=bytes(16)):
        flag = "D_8002AB40" if raw else "private_flag"
        if flag_addend:
            flag += "+" + str(flag_addend)
        rows = ["nop"] * 40
        accesses = {3: f"lui $t6,%hi({flag})", 4: f"lbu $t6,%lo({flag})($t6)",
                    14: f"lui $at,%hi({flag})", 16: f"sb $t0,%lo({flag})($at)",
                    17: f"lui $at,%hi({flag})", 18: f"sb $zero,%lo({flag})($at)",
                    19: "jal func_80023390", 25: "jal func_800233C0",
                    27: "lui $t1,%hi(D_A4500000)" if raw else "lui $t1,0xa450",
                    28: "sw $v0,%lo(D_A4500000)($t1)" if raw else "sw $v0,0($t1)",
                    30: "lui $t3,%hi(D_A4500004)" if raw else "lui $t3,0xa450",
                    32: "sw $t2,%lo(D_A4500004)($t3)" if raw else "sw $t2,4($t3)"}
        for index, row in accesses.items(): rows[index] = row
        if mutation: rows[mutation[0]] = mutation[1]
        source = root / (name + ".s")
        source.write_text(".text\n.set noreorder\n.set noat\n.globl " + ai.SYMBOL + "\n.type " + ai.SYMBOL + ",@function\n" + ai.SYMBOL + ":\n" + "\n".join(rows) + "\n.size " + ai.SYMBOL + (",160\n" if raw else ",148\n") +
                          ("" if raw else ".data\n.p2align 4\nprivate_flag:\n.byte " + ",".join(map(str, data)) + "\n"))
        output = source.with_suffix(".o")
        subprocess.run(["mips-linux-gnu-as", "-EB", "-mabi=32", "-march=vr4300", "-o", str(output), str(source)], check=True, capture_output=True)
        return output

    def prove(self, root, candidate, reference):
        words = [0] * 40
        fixed = {3: 0x3C0E8003, 4: 0x91CEAB40, 14: 0x3C018003, 16: 0xA028AB40,
                 17: 0x3C018003, 18: 0xA020AB40, 19: 0x0C008CE4, 25: 0x0C008CF0,
                 27: 0x3C09A450, 28: 0xAD220000, 30: 0x3C0BA450, 32: 0xAD6A0004}
        for index, word in fixed.items(): words[index] = word
        payload = struct.pack(">40I", *words)
        rom = bytearray(ai.DATA_ROM + 16); rom[ai.TEXT_ROM:ai.TEXT_ROM + 160] = payload
        assembly = root / "reference-words.s"
        assembly.write_text("".join(f"/* {ai.TEXT_ROM+i*4:X} {ai.TEXT_VRAM+i*4:08X} {word:08X} */ instruction\n" for i, word in enumerate(words)))
        manifest(root)
        with patch.object(private, "validated_rom", return_value=bytes(rom)), patch.object(private.rom_span, "main_code", return_value=(payload, ai.TEXT_VRAM, "validated")):
            return private.prepare(root, SOURCE, candidate, reference, assembly, ai.SYMBOL, ai.TEXT_VRAM, 160, {})

    def test_full_linked_private_data_and_literal_mmio_proof(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            candidate = self.assemble(root, "candidate")
            reference = self.assemble(root, "reference", raw=True)
            originals = candidate.read_bytes(), reference.read_bytes()
            pair = self.prove(root, candidate, reference)
            self.assertIsNotNone(pair)
            self.assertEqual(pair[0].read_bytes(), pair[1].read_bytes())
            self.assertEqual(originals, (candidate.read_bytes(), reference.read_bytes()))

    def symbols(self, root, records, name="us.txt"):
        if records is not None:
            (root / "config/symbols").mkdir(parents=True, exist_ok=True)
            (root / "config/symbols" / name).write_text(records)

    def test_named_callee_resolves_through_mains_reviewed_file(self):
        for call, raw_call in (("jal osFoo", "jal func_80023390"), ("jal func_80023390", "jal osFoo"),
                               ("jal osFoo", "jal osFoo")):
            with self.subTest(call=call, raw_call=raw_call), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.symbols(root, "osFoo = 0x80023390; // type:func\n")
                candidate = self.assemble(root, "candidate", mutation=(19, call))
                reference = self.assemble(root, "reference", raw=True, mutation=(19, raw_call))
                pair = self.prove(root, candidate, reference)
                self.assertIsNotNone(pair)
                self.assertEqual(pair[0].read_bytes(), pair[1].read_bytes())

    def test_named_callee_without_or_against_its_record_gives_no_proof(self):
        cases = (("no file", None, "us.txt"), ("only in GAME's file", "osFoo = 0x80023390;\n", "game-us.txt"),
                 ("recorded twice", "osFoo = 0x80023390;\n" * 2, "us.txt"),
                 ("wrong address", "osFoo = 0x80023394;\n", "us.txt"),
                 ("off a word", "osFoo = 0x80023392;\n", "us.txt"))
        for name, records, file in cases:
            for call, raw_call in (("jal osFoo", "jal func_80023390"), ("jal func_80023390", "jal osFoo")):
                with self.subTest(name=name, call=call), tempfile.TemporaryDirectory() as temporary:
                    root = Path(temporary)
                    self.symbols(root, records, file)
                    candidate = self.assemble(root, "candidate", mutation=(19, call))
                    reference = self.assemble(root, "reference", raw=True, mutation=(19, raw_call))
                    if (name, raw_call) == ("wrong address", "jal osFoo"):
                        with self.assertRaisesRegex(ValueError, "raw reference"):
                            self.prove(root, candidate, reference)
                    else:
                        self.assertIsNone(self.prove(root, candidate, reference))

    def test_wrong_code_padding_mmio_flag_addend_and_initializer_fail(self):
        cases = [{"mutation": (27, "lui $t1,0xa451")}, {"mutation": (32, "sw $t2,8($t3)")},
                 {"mutation": (39, "addiu $v0,$zero,1")}, {"mutation": (4, "lbu $t7,%lo(private_flag)($t6)")},
                 {"flag_addend": 1}, {"data": b"\1" + bytes(15)}]
        for kwargs in cases:
            with self.subTest(kwargs=kwargs), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.assertIsNone(self.prove(root, self.assemble(root, "candidate", **kwargs), self.assemble(root, "reference", raw=True)))

    def test_unrelated_function_nonzero_data_and_rodata_natural_relocations(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary); symbol="func_80001000"; start=0x80001000
            unit=manifest(root, bytes(range(16)))
            unit["sections"].append({"input":".rodata","output":".main_private_constants",
                "vram":"0x8002AB50","rom_offset":"0x2AB50","size":16,"alignment":16,
                "flags":2,"sha256":hashlib.sha256(bytes(range(16,32))).hexdigest()})
            unit["sections"].append({"input":".sdata","output":".main_private_small_data",
                "vram":"0x8002AB60","rom_offset":"0x2AB60","size":16,"alignment":16,
                "flags":0x10000003,"sha256":hashlib.sha256(bytes(range(32,48))).hexdigest()})
            (root/private.MANIFEST).write_text(json.dumps({"schema_version":1,"units":[unit]}))
            for name,raw in [("candidate",False),("reference",True)]:
                text=(".text\n.set noreorder\n.globl " + symbol + "\n.type " + symbol + ",@function\n" + symbol + ":\n"
                      + "lui $t0,%hi(" + ("D_8002AB40" if raw else "counter") + ")\n"
                      + "lbu $t0,%lo(" + ("D_8002AB40" if raw else "counter") + ")($t0)\n"
                      + "lui $t1,%hi(" + ("D_8002AB50" if raw else "constant") + ")\n"
                      + "lbu $t1,%lo(" + ("D_8002AB50" if raw else "constant") + ")($t1)\n"
                      + "lui $t2,%hi(" + ("D_8002AB60" if raw else "small") + ")\n"
                      + "lbu $t2,%lo(" + ("D_8002AB60" if raw else "small") + ")($t2)\n.size " + symbol + ",24\n")
                if not raw:
                    for section,label,values in [(".data","counter",range(16)),(".rodata","constant",range(16,32)),(".sdata","small",range(32,48))]:
                        text += ".section "+section+"\n.p2align 4\n"+label+":\n.byte "+",".join(map(str,values))+"\n"
                source=root/(name+".s"); source.write_text(text)
                subprocess.run(["mips-linux-gnu-as","-EB","-mabi=32","-march=vr4300","-o",str(source.with_suffix(".o")),str(source)],check=True,capture_output=True)
            payload=struct.pack(">6I",0x3C088003,0x9108AB40,0x3C098003,0x9129AB50,0x3C0A8003,0x914AAB60)
            rom=bytearray(ai.DATA_ROM+48); rom[0x1000:0x1018]=payload; rom[ai.DATA_ROM:]=bytes(range(48))
            assembly=root/"raw.s"; assembly.write_text("".join(f"/* {0x1000+i*4:X} {start+i*4:08X} {word:08X} */ instruction\n" for i,word in enumerate(struct.unpack(">6I",payload))))
            with patch.object(private,"validated_rom",return_value=bytes(rom)), patch.object(private.rom_span,"main_code",return_value=(payload,start,"validated")):
                pair=private.prepare(root,SOURCE,root/"candidate.o",root/"reference.o",assembly,symbol,start,24,{})
                self.assertIsNotNone(pair); self.assertEqual(pair[0].read_bytes(),pair[1].read_bytes())

    def test_wrong_raw_bytes_cannot_become_comparison_evidence(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            candidate = self.assemble(root, "candidate")
            reference = self.assemble(root, "reference", raw=True, mutation=(39, "addiu $v0,$zero,1"))
            with self.assertRaisesRegex(ValueError, "raw reference"):
                self.prove(root, candidate, reference)


if __name__ == "__main__":
    unittest.main()
