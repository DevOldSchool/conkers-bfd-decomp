from __future__ import annotations

import shutil
import json
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
from candidate_tables import Object32
import linked_aliases
import rom_span


class SpanProofTests(unittest.TestCase):
    def test_unapproved_rom_checksum_is_rejected_before_decompression(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            (root / "config").mkdir()
            (root / "rom.z64").write_bytes(b"not the reviewed ROM")
            (root / "config/rzip_layouts.json").write_text(json.dumps({"profiles": {"us": {
                "default_rom": "rom.z64", "normalized_sha1": ["a" * 40]}}}))
            with patch.object(rom_span.rzip_archive, "normalize_rom", return_value=(b"wrong ROM", None)), \
                    patch.object(rom_span.rzip_archive, "parse_game_archive") as parse:
                with self.assertRaisesRegex(ValueError, "checksum-validated"):
                    rom_span.game_code(root)
                parse.assert_not_called()

    def test_full_span_requires_contiguous_rom_bytes_including_final_word(self):
        raw = "/* 0 15000000 03E00008 */ jr $ra\n/* 4 15000004 00000000 */ nop\n"
        code = bytes.fromhex("03e0000800000000")
        self.assertEqual(code, rom_span.raw_span(raw, 0x15000000, 8, code, 0x15000000))
        for assembly, size, payload in ((raw, 4, code), (raw, 12, code),
                                        (raw.replace("15000004", "15000008"), 8, code),
                                        (raw, 8, code[:-1] + b"\x01")):
            with self.assertRaises(ValueError):
                rom_span.raw_span(assembly, 0x15000000, size, payload, 0x15000000)

    def test_comparison_object_preserves_every_byte_and_exact_extent(self):
        payload = bytes.fromhex("03e000082402000100000000")
        obj = Object32(linked_aliases.comparison_object(payload, "func_test"))
        origin, section = linked_aliases.function(obj, "func_test", len(payload))
        self.assertEqual(0, origin)
        self.assertEqual(payload, obj.section(section))
        self.assertFalse(obj.relocations)
        with self.assertRaisesRegex(ValueError, "extent"):
            linked_aliases.function(obj, "func_test", len(payload) - 4)


class AddressNameTests(unittest.TestCase):
    def test_short_splat_names_resolve_to_the_address_they_state(self):
        for name, address in (("D_AB1950", 0x00AB1950), ("D_2D4B0", 0x0002D4B0),
                              ("D_800C3E98", 0x800C3E98), ("func_15000AD0", 0x15000AD0)):
            match = linked_aliases.ADDRESS.fullmatch(name)
            self.assertIsNotNone(match, name)
            self.assertEqual(int(match[1], 16), address)
        for name in ("D_", "D_123456789", "D_ABCDEFG", "sym_AB1950"):
            self.assertIsNone(linked_aliases.ADDRESS.fullmatch(name), name)


@unittest.skipUnless(shutil.which("mips-linux-gnu-as") and shutil.which("mips-linux-gnu-ld"),
                     "requires pinned MIPS binutils")
class LinkedAliasToolchainTests(unittest.TestCase):
    def assemble(self, root, name, expression, *, tail="nop", extent=16):
        path = root / (name + ".s")
        path.write_text(".text\n.set noreorder\n.globl func_15000000\nfunc_15000000:\n"
                        f"lui $v0,%hi({expression})\naddiu $v0,$v0,%lo({expression})\n"
                        f"jr $ra\n{tail}\n.size func_15000000,{extent}\n")
        output = path.with_suffix(".o")
        subprocess.run(["mips-linux-gnu-as", "-EB", "-mabi=32", "-march=vr4300",
                        "-o", str(output), str(path)], check=True, capture_output=True)
        return output

    def prepare(self, root, candidate, reference, address, *, raw_override=None, start=0x15000000):
        high = ((address + 0x8000) >> 16) & 0xFFFF
        words = [0x3C020000 | high, 0x24420000 | (address & 0xFFFF), 0x03E00008, 0]
        code = struct.pack(">4I", *words)
        raw = root / "raw.s"
        raw.write_text(raw_override or "".join(
            f"/* {i*4:X} {start+i*4:08X} {word:08X} */ instruction\n"
            for i, word in enumerate(words)))
        with patch.object(rom_span, "game_code", return_value=(code, start, "rom")):
            return linked_aliases.prepare(root, candidate, reference, raw, "func_15000000", start, 16)

    def test_registered_address_need_only_be_word_aligned(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            candidate = self.assemble(root, "candidate", "D_800E0A30+0x40")
            reference = self.assemble(root, "reference", "D_800E0A70")
            self.assertIsNotNone(self.prepare(root, candidate, reference, 0x800E0A70, start=0x15000004))

    def test_equivalent_aliases_and_signed_low_carry_match(self):
        for base, offset in ((0x800E0A30, 0x40), (0x800E7FFC, 4)):
            with self.subTest(base=base), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                candidate = self.assemble(root, "candidate", f"D_{base:08X}+{offset}")
                reference = self.assemble(root, "reference", f"D_{base+offset:08X}")
                pair = self.prepare(root, candidate, reference, base + offset)
                self.assertIsNotNone(pair)
                self.assertEqual(pair[0].read_bytes(), pair[1].read_bytes())

    def test_wrong_address_or_final_instruction_or_extent_never_becomes_zero(self):
        for expression, tail, extent in (("D_800E0A30+0x44", "nop", 16),
                                          ("D_800E0A30+0x40", "addiu $v1,$zero,1", 16),
                                          ("D_800E0A30+0x40", "nop", 12)):
            with self.subTest(expression=expression, tail=tail, extent=extent), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                candidate = self.assemble(root, "candidate", expression, tail=tail, extent=extent)
                reference = self.assemble(root, "reference", "D_800E0A70")
                self.assertIsNone(self.prepare(root, candidate, reference, 0x800E0A70))

    def test_reference_must_link_to_actual_rom_not_just_agree_with_candidate(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            candidate = self.assemble(root, "candidate", "D_800E0A30+0x40")
            reference = self.assemble(root, "reference", "D_800E0A70")
            with self.assertRaisesRegex(ValueError, "raw-reference span differs"):
                self.prepare(root, candidate, reference, 0x800E0A74)

    def test_unknown_symbol_fails_closed_to_original_symbolic_diff(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            candidate = self.assemble(root, "candidate", "D_800E0A30+0x40", tail="jal unknown_function")
            reference = self.assemble(root, "reference", "D_800E0A70")
            self.assertIsNone(self.prepare(root, candidate, reference, 0x800E0A70))

    def test_literal_eligibility_is_explicit_and_does_not_establish_equality(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            reference = self.assemble(root, "reference", "D_A0000000")
            for literal in ("0xA0000000", "0xA0000004"):
                candidate = self.assemble(root, "candidate", literal)
                current, raw = Object32(candidate.read_bytes()), Object32(reference.read_bytes())
                self.assertFalse(linked_aliases.address_alias_present(current, raw, "func_15000000", 16))
                # GAME opts in explicitly; its complete-unit ROM proof decides
                # equality (see test_game_comparison literal-address cases).
                self.assertTrue(linked_aliases.game_eligible(candidate, reference, "func_15000000", 16))
                self.assertTrue(linked_aliases.address_alias_present(
                    current, raw, "func_15000000", 16, literals=True))


@unittest.skipUnless(shutil.which("mips-linux-gnu-as") and shutil.which("mips-linux-gnu-ld"),
                     "requires pinned MIPS binutils")
class PrivateSectionOrderTests(unittest.TestCase):
    """A proof link places the unit's pools; ld places its .bss after the last one."""

    SYMBOL = "func_15000000"
    # The pools of func_151E6C1C: "_128" sorts before "_30" and "_fc" by name.
    POOLS = {".rodata.unit_30": (0x800AB960, 0x18), ".rodata.unit_fc": (0x800ABA38, 0x2C),
             ".rodata.unit_128": (0x800ABA64, 0x2C)}

    def link(self, root, pools, *, bss=0x40):
        source = root / "candidate.s"
        source.write_text(".text\n.set noreorder\n.globl func_15000000\n.type func_15000000,@function\n"
                          "func_15000000:\njr $ra\nnop\nnop\nnop\n.size func_15000000,16\n"
                          + "".join(f'.section {name},"a",@progbits\n.fill {size // 4},4,{index + 1}\n'
                                    for index, (name, (_, size)) in enumerate(pools.items()))
                          + f".bss\n.space {bss}\n")
        candidate = source.with_suffix(".o")
        subprocess.run(["mips-linux-gnu-as", "-EB", "-mabi=32", "-march=vr4300",
                        "-o", str(candidate), str(source)], check=True, capture_output=True)
        payload = linked_aliases.linked_span(
            candidate, Object32(candidate.read_bytes()), self.SYMBOL, 0x15000000, 16, {}, root / "linked",
            reference=False, section_placements={name: (address, 4) for name, (address, _) in pools.items()})
        self.assertEqual(payload, struct.pack(">4I", 0x03E00008, 0, 0, 0))
        return root / "linked.elf"

    def test_unit_bss_follows_the_highest_pool_and_overlaps_none(self):
        with tempfile.TemporaryDirectory() as temporary:
            elf = self.link(Path(temporary), self.POOLS)
            for index, (name, (address, size)) in enumerate(self.POOLS.items()):
                with self.subTest(name=name):
                    self.assertEqual(linked_aliases.linked_section(elf, name),
                                     (address, struct.pack(">I", index + 1) * (size // 4)))
            address, content = linked_aliases.linked_section(elf, ".bss", storage=True)
            self.assertGreaterEqual(address, 0x800ABA64 + 0x2C)
            self.assertEqual(len(content), 0x40)

    def test_overlapping_pools_still_fail_the_link(self):
        for address in (0x800ABA60, 0x800ABA38, 0x800ABA10):
            pools = {**self.POOLS, ".rodata.unit_128": (address, 0x2C)}
            with (self.subTest(address=hex(address)), tempfile.TemporaryDirectory() as temporary,
                  self.assertRaises(subprocess.CalledProcessError) as caught):
                self.link(Path(temporary), pools, bss=0)
            self.assertIn("overlaps section", caught.exception.stderr)


class CompilerRuntimeNameTests(unittest.TestCase):
    def test_helper_pairs_only_with_the_function_at_its_address(self):
        self.assertTrue(linked_aliases.runtime_alias("__ll_lshift", "func_100268A4"))
        self.assertTrue(linked_aliases.runtime_alias("func_10026800", "__ull_rshift"))
        for left, right in (("__ll_lshift", "func_10026800"), ("__ll_lshift", "D_100268A4"),
                            ("__ll_lshift", "__ll_lshift"), ("__ll_rshift", "func_100268A4"),
                            ("func_100268A4", "func_100268A4")):
            self.assertFalse(linked_aliases.runtime_alias(left, right), (left, right))


@unittest.skipUnless(shutil.which("mips-linux-gnu-as") and shutil.which("mips-linux-gnu-ld"),
                     "requires pinned MIPS binutils")
class CompilerRuntimeAliasToolchainTests(unittest.TestCase):
    START = 0x15000000

    def assemble(self, root, name, body):
        path = root / (name + ".s")
        path.write_text(".text\n.set noreorder\n.globl func_15000000\nfunc_15000000:\n"
                        f"{body}\njr $ra\nnop\n.size func_15000000,16\n")
        output = path.with_suffix(".o")
        subprocess.run(["mips-linux-gnu-as", "-EB", "-mabi=32", "-march=vr4300",
                        "-o", str(output), str(path)], check=True, capture_output=True)
        return output

    def prepare(self, root, candidate, reference, target):
        words = [0x0C000000 | ((target >> 2) & 0x03FFFFFF), 0, 0x03E00008, 0]
        code = struct.pack(">4I", *words)
        raw = root / "raw.s"
        raw.write_text("".join(f"/* {i*4:X} {self.START+i*4:08X} {word:08X} */ instruction\n"
                               for i, word in enumerate(words)))
        with patch.object(rom_span, "game_code", return_value=(code, self.START, "rom")):
            return linked_aliases.prepare(root, candidate, reference, raw, "func_15000000",
                                          self.START, 16)

    def test_shift_helpers_link_to_the_address_named_by_the_reference(self):
        for helper, address in (("__ll_lshift", 0x100268A4), ("__ull_rshift", 0x10026800)):
            with self.subTest(helper=helper), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                candidate = self.assemble(root, "candidate", f"jal {helper}\nnop")
                reference = self.assemble(root, "reference", f"jal func_{address:08X}\nnop")
                pair = self.prepare(root, candidate, reference, address)
                self.assertIsNotNone(pair)
                self.assertEqual(pair[0].read_bytes(), pair[1].read_bytes())

    def test_helper_against_another_function_stays_a_symbolic_mismatch(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            candidate = self.assemble(root, "candidate", "jal __ll_lshift\nnop")
            reference = self.assemble(root, "reference", "jal func_10026800\nnop")
            self.assertIsNone(self.prepare(root, candidate, reference, 0x10026800))

    def test_unlisted_runtime_name_is_not_resolved(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            candidate = self.assemble(root, "candidate", "jal __ll_rshift\nnop")
            reference = self.assemble(root, "reference", "jal func_100268A4\nnop")
            self.assertIsNone(self.prepare(root, candidate, reference, 0x100268A4))

    def test_helper_is_only_ever_a_call_target(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            body = "lui $v0,%hi(__ll_lshift)\naddiu $v0,$v0,%lo(__ll_lshift)"
            candidate = Object32(self.assemble(root, "candidate", body).read_bytes())
            self.assertIsNone(linked_aliases.definitions(candidate, runtime_helpers=True))
            word = Object32(self.assemble(root, "word", ".word __ll_lshift\nnop").read_bytes())
            self.assertIsNone(linked_aliases.definitions(word, runtime_helpers=True))
            call = Object32(self.assemble(root, "call", "jal __ll_lshift\nnop").read_bytes())
            self.assertEqual({"__ll_lshift": 0x100268A4},
                             linked_aliases.definitions(call, runtime_helpers=True))

    def test_helpers_are_resolved_only_when_the_game_path_asks(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            call = Object32(self.assemble(root, "call", "jal __ll_lshift\nnop").read_bytes())
            # Main and main-private-data proofs call definitions() without the flag.
            self.assertIsNone(linked_aliases.definitions(call))

    def test_locally_defined_helper_name_is_rejected(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            path = root / "local.s"
            path.write_text(".text\n.set noreorder\n.globl func_15000000\nfunc_15000000:\n"
                            "jal __ll_lshift\nnop\njr $ra\nnop\n.size func_15000000,16\n"
                            ".globl __ll_lshift\n__ll_lshift:\njr $ra\nnop\n")
            output = path.with_suffix(".o")
            subprocess.run(["mips-linux-gnu-as", "-EB", "-mabi=32", "-march=vr4300",
                            "-o", str(output), str(path)], check=True, capture_output=True)
            self.assertIsNone(linked_aliases.definitions(Object32(output.read_bytes()),
                                                         runtime_helpers=True))

    def test_helper_with_an_addend_or_the_other_helper_never_becomes_zero(self):
        for body, name, target in (("jal __ll_lshift+4\nnop", "func_100268A4", 0x100268A4),
                                   ("jal __ull_rshift\nnop", "func_100268A4", 0x100268A4),
                                   ("jal __ll_lshift\nnop", "func_100268A8", 0x100268A8)):
            with self.subTest(body=body, name=name), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                candidate = self.assemble(root, "candidate", body)
                reference = self.assemble(root, "reference", f"jal {name}\nnop")
                self.assertIsNone(self.prepare(root, candidate, reference, target))
