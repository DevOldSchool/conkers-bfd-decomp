from __future__ import annotations

import shutil
import json
import re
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


def write_symbols(root, *, main=None, game=None, functions=None):
    """Write the reviewed symbol files, and optionally an inventory, of a fixture root."""
    (root / "config/symbols").mkdir(parents=True, exist_ok=True)
    for name, text in (("us.txt", main), ("game-us.txt", game)):
        if text is not None:
            (root / "config/symbols" / name).write_text(text)
    if functions is not None:
        (root / "progress").mkdir(exist_ok=True)
        (root / "progress/functions.json").write_text(json.dumps({"functions": functions}))
    return root


class ReviewedNamesTests(unittest.TestCase):
    """reviewed_names() admits one address for each name that states none."""

    def test_names_that_state_an_address_are_recognised_as_the_build_does(self):
        for name in ("D_AB1950", "D_800C3E98", "func_15000AD0", "jtbl_800AB960_game", "D_800E0A30_end"):
            self.assertTrue(linked_aliases.states_address(name), name)
        for name in ("gThing", "osFoo", "__osViCurr", "D_", "sym_AB1950", "D_800E0A3G", "actor_D_800E0A30"):
            self.assertFalse(linked_aliases.states_address(name), name)

    def test_only_names_that_state_no_address_are_taken(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = write_symbols(Path(temporary), game=(
                "// Reviewed names.\n"
                "gThing = 0x800E0A70; // size:0x4\n"
                "osFoo = 0x10023580; // type:func\n"
                "  indented = 0x800E0A80;\n"
                "// commented = 0x800E0A90;\n"
                "D_800E0A30 = 0x800E0A30; // size:0x40\n"
                "func_15000010 = 0x15000010; // type:func\n"
                "jtbl_800AB960_game = 0x800AB960;\n"))
            names = linked_aliases.reviewed_names(root, "game")
            self.assertEqual({"gThing": 0x800E0A70, "osFoo": 0x10023580}, names.addresses)
            self.assertEqual(frozenset({"osFoo"}), names.functions)
            self.assertEqual(frozenset(), names.refused)

    def test_missing_file_admits_no_name(self):
        with tempfile.TemporaryDirectory() as temporary:
            for overlay in ("main", "game", "debugger"):
                self.assertEqual(linked_aliases.NO_NAMES, linked_aliases.reviewed_names(Path(temporary), overlay))

    def test_name_recorded_twice_is_refused_even_at_one_address(self):
        for second in ("0x10023580", "0x10023584"):
            with self.subTest(second=second), tempfile.TemporaryDirectory() as temporary:
                root = write_symbols(Path(temporary), game=(
                    "osFoo = 0x10023580; // type:func\ngThing = 0x800E0A70;\n"
                    f"osFoo = {second}; // type:func\n"))
                names = linked_aliases.reviewed_names(root, "game")
                self.assertEqual({"gThing": 0x800E0A70}, names.addresses)
                self.assertEqual(frozenset(), names.functions)
                self.assertEqual(frozenset({"osFoo"}), names.refused)

    def test_label_recorded_at_another_address_than_it_spells_is_refused(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = write_symbols(Path(temporary), game=(
                "D_800E0A30 = 0x800E0A34;\nfunc_15000010 = 0x15000014;\n"
                "jtbl_800AB960_game = 0x800AB964;\nD_800E0A70 = 0x800E0A70;\n"))
            names = linked_aliases.reviewed_names(root, "game")
            self.assertEqual({}, names.addresses)
            self.assertEqual(frozenset({"D_800E0A30", "func_15000010", "jtbl_800AB960_game"}), names.refused)

    def test_record_against_the_inventory_is_refused(self):
        def entry(identifier, name, address, overlay):
            return {"symbol": identifier, "overlay": overlay, "source": "src/x.c",
                    "regions": {"us": {"symbol": name, "vram": f"0x{address:08X}"}}}

        for recorded, refused in ((0x15000010, False), (0x15000020, True)):
            with self.subTest(recorded=hex(recorded)), tempfile.TemporaryDirectory() as temporary:
                root = write_symbols(
                    Path(temporary), game=f"actor_step = 0x{recorded:08X}; // type:func\nosFoo = 0x10023580;\n",
                    main="osFoo = 0x80023580; // type:func\n",
                    functions=[entry("func_15000010", "actor_step", 0x15000010, "game"),
                               # Main registers osFoo where its own file does;
                               # GAME calls it through another address.
                               entry("func_80023580", "osFoo", 0x80023580, "main")])
                names = linked_aliases.reviewed_names(root, "game")
                self.assertEqual(refused, "actor_step" in names.refused)
                self.assertEqual(not refused, names.addresses.get("actor_step") == 0x15000010)
                self.assertEqual(0x10023580, names.addresses["osFoo"])
                self.assertEqual({"osFoo": 0x80023580}, linked_aliases.reviewed_names(root, "main").addresses)
        with tempfile.TemporaryDirectory() as temporary:
            root = write_symbols(Path(temporary), main="osFoo = 0x80023584; // type:func\n",
                                 functions=[entry("func_80023580", "osFoo", 0x80023580, "main"),
                                            entry("func_16000010", "debugger_step", 0x16000010, "debugger")])
            for overlay in ("main", "debugger"):
                names = linked_aliases.reviewed_names(root, overlay)
                self.assertEqual(({}, frozenset({"osFoo"})), (names.addresses, names.refused))

    def test_each_overlay_reads_only_its_own_file(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = write_symbols(Path(temporary), main="osFoo = 0x80023580; // type:func\ngMain = 0x800B0000;\n",
                                 game="osFoo = 0x10023580; // type:func\ngGame = 0x800E0A70;\n")
            self.assertEqual({"osFoo": 0x80023580, "gMain": 0x800B0000},
                             linked_aliases.reviewed_names(root, "main").addresses)
            self.assertEqual(linked_aliases.reviewed_names(root, "main"),
                             linked_aliases.reviewed_names(root, "debugger"))
            self.assertEqual({"osFoo": 0x10023580, "gGame": 0x800E0A70},
                             linked_aliases.reviewed_names(root, "game").addresses)

    def test_live_symbol_files_refuse_nothing_and_agree_with_the_inventory(self):
        root = Path(__file__).resolve().parents[1]
        inventory = json.loads((root / "progress/functions.json").read_text())["functions"]
        for overlay in ("main", "game"):
            names = linked_aliases.reviewed_names(root, overlay, inventory)
            self.assertEqual(frozenset(), names.refused, overlay)
            for entry in inventory:
                region = entry.get("regions", {}).get("us")
                if (region is None or entry.get("overlay", "main") != overlay
                        or linked_aliases.states_address(region["symbol"])):
                    continue
                # A renamed member is placed by the inventory; the reviewed
                # file, which names it in the raw reference, has to agree.
                self.assertEqual(int(region["vram"], 16), names.addresses.get(region["symbol"]), region["symbol"])
                self.assertIn(region["symbol"], names.functions)


@unittest.skipUnless(shutil.which("mips-linux-gnu-as") and shutil.which("mips-linux-gnu-ld"),
                     "requires pinned MIPS binutils")
class ReviewedNameToolchainTests(unittest.TestCase):
    """A name that states no address resolves only through the reviewed file,
    and the linked bytes still have to equal the ROM."""

    START, DATA, CALLEE = 0x15000000, 0x800E0A70, 0x10023580
    RECORDS = ("gThing = 0x800E0A70; // size:0x4\ngBase = 0x800E0A30; // size:0x40\n"
               "osFoo = 0x10023580; // type:func\n")
    # (candidate data, reference data, candidate callee, reference callee)
    SPELLINGS = (("gThing", "D_800E0A70", "osFoo", "func_10023580"),
                 ("D_800E0A30+0x40", "gThing", "func_10023580", "osFoo"),
                 ("gBase+0x40", "gThing", "osFoo", "osFoo"))

    def assemble(self, root, name, data, callee):
        path = root / (name + ".s")
        path.write_text(".text\n.set noreorder\n.globl func_15000000\nfunc_15000000:\n"
                        f"lui $v0,%hi({data})\naddiu $v0,$v0,%lo({data})\n"
                        f"jal {callee}\nnop\n.size func_15000000,16\n")
        output = path.with_suffix(".o")
        subprocess.run(["mips-linux-gnu-as", "-EB", "-mabi=32", "-march=vr4300",
                        "-o", str(output), str(path)], check=True, capture_output=True)
        return output

    def prepare(self, root, candidate, reference, *, data=DATA, callee=CALLEE):
        """The ROM holds ``data`` and a call of ``callee``, whatever the files record."""
        high = ((data + 0x8000) >> 16) & 0xFFFF
        words = [0x3C020000 | high, 0x24420000 | (data & 0xFFFF),
                 0x0C000000 | ((callee >> 2) & 0x03FFFFFF), 0]
        code = struct.pack(">4I", *words)
        raw = root / "raw.s"
        raw.write_text("".join(f"/* {i*4:X} {self.START+i*4:08X} {word:08X} */ instruction\n"
                               for i, word in enumerate(words)))
        with patch.object(rom_span, "game_code", return_value=(code, self.START, "rom")):
            return linked_aliases.prepare(root, candidate, reference, raw, "func_15000000", self.START, 16)

    def pair(self, root, spelling):
        data, raw_data, callee, raw_callee = spelling
        return (self.assemble(root, "candidate", data, callee),
                self.assemble(root, "reference", raw_data, raw_callee))

    def never_a_match(self, root, spelling):
        """No proof: declined, the reference refused against the ROM, or no link at all."""
        try:
            self.assertIsNone(self.prepare(root, *self.pair(root, spelling)))
        except (ValueError, subprocess.CalledProcessError):
            pass

    def test_named_global_and_function_resolve_on_either_side(self):
        for spelling in self.SPELLINGS:
            with self.subTest(spelling=spelling), tempfile.TemporaryDirectory() as temporary:
                root = write_symbols(Path(temporary), game=self.RECORDS)
                pair = self.prepare(root, *self.pair(root, spelling))
                self.assertIsNotNone(pair)
                self.assertEqual(pair[0].read_bytes(), pair[1].read_bytes())
                for name, lines in (("candidate", spelling[0::2]), ("reference", spelling[1::2])):
                    script = (root / "build/us/linked-aliases/func_15000000" / (name + ".ld")).read_text()
                    for line, expected in (("gThing = 0x800E0A70;", "gThing" in lines),
                                           ("gBase = 0x800E0A30;", "gBase+0x40" in lines),
                                           ("osFoo = 0x10023580;", "osFoo" in lines)):
                        self.assertEqual(expected, line in script, (name, line))

    def test_no_name_resolves_without_its_reviewed_record(self):
        for records in (None, "gThing = 0x800E0A70;\ngBase = 0x800E0A30;\n", "osFoo = 0x10023580; // type:func\n"):
            for spelling in self.SPELLINGS:
                with self.subTest(records=records, spelling=spelling), tempfile.TemporaryDirectory() as temporary:
                    root = write_symbols(Path(temporary), game=records)
                    self.assertIsNone(self.prepare(root, *self.pair(root, spelling)))

    def test_the_other_overlays_file_is_never_read(self):
        for spelling in self.SPELLINGS:
            with self.subTest(spelling=spelling), tempfile.TemporaryDirectory() as temporary:
                root = write_symbols(Path(temporary), main=self.RECORDS, game="gOther = 0x800E0A70;\n")
                self.assertIsNone(self.prepare(root, *self.pair(root, spelling)))

    def test_name_recorded_twice_gives_no_proof(self):
        for name in ("gThing", "gBase", "osFoo"):
            duplicate = next(line for line in self.RECORDS.splitlines() if line.startswith(name))
            for spelling in self.SPELLINGS:
                if not any(part.startswith(name) for part in spelling):
                    continue
                with self.subTest(name=name, spelling=spelling), tempfile.TemporaryDirectory() as temporary:
                    root = write_symbols(Path(temporary), game=self.RECORDS + duplicate + "\n")
                    self.assertIsNone(self.prepare(root, *self.pair(root, spelling)))

    def test_wrong_recorded_address_never_becomes_a_match(self):
        cases = (
            # A name only the candidate uses: its bytes leave the ROM's.
            ("gThing", "0x800E0A74", self.SPELLINGS[0], None),
            ("osFoo", "0x10023584", self.SPELLINGS[0], None),
            # A name the reference uses: the reference no longer links to the ROM.
            ("gThing", "0x800E0A74", self.SPELLINGS[1], "raw-reference span differs"),
            ("osFoo", "0x10023584", self.SPELLINGS[1], "raw-reference span differs"),
            ("osFoo", "0x10023584", self.SPELLINGS[2], "raw-reference span differs"),
            ("gBase", "0x800E0A34", self.SPELLINGS[2], None),
        )
        for name, address, spelling, refusal in cases:
            with self.subTest(name=name, spelling=spelling), tempfile.TemporaryDirectory() as temporary:
                records = re.sub(rf"^{name} = 0x[0-9A-F]+;", f"{name} = {address};", self.RECORDS, flags=re.MULTILINE)
                self.assertNotEqual(self.RECORDS, records)
                root = write_symbols(Path(temporary), game=records)
                candidate, reference = self.pair(root, spelling)
                if refusal is None:
                    self.assertIsNone(self.prepare(root, candidate, reference))
                else:
                    with self.assertRaisesRegex(ValueError, refusal):
                        self.prepare(root, candidate, reference)

    def test_wrong_records_that_agree_with_each_other_still_fail_against_the_rom(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = write_symbols(Path(temporary), game=(
                "gThing = 0x800E0A74;\ngOther = 0x800E0A74;\nosFoo = 0x10023580; // type:func\n"))
            candidate = self.assemble(root, "candidate", "gThing", "osFoo")
            reference = self.assemble(root, "reference", "gOther", "osFoo")
            with self.assertRaisesRegex(ValueError, "raw-reference span differs"):
                self.prepare(root, candidate, reference)
            # The same pair is a proof where the ROM does hold that address.
            self.assertIsNotNone(self.prepare(root, candidate, reference, data=0x800E0A74))

    def test_call_target_in_another_region_or_off_a_word_never_becomes_a_match(self):
        # A jal encodes 26 bits of a word address: main's own address of the
        # function (0x80023580) and an unaligned one would encode like the ROM's.
        for address in ("0x80023580", "0x10023582", "0x10023581"):
            for spelling in self.SPELLINGS:
                with self.subTest(address=address, spelling=spelling), tempfile.TemporaryDirectory() as temporary:
                    root = write_symbols(Path(temporary), game=self.RECORDS.replace("0x10023580", address))
                    self.never_a_match(root, spelling)

    def test_spelling_that_states_an_address_is_never_looked_up(self):
        for label, record in (("D_800E0A70_end", "D_800E0A70_end = 0x800E0A70;\n"),
                              ("jtbl_800E0A70", "jtbl_800E0A70 = 0x800E0A70;\n"),
                              ("D_800E0A30+0x40", "D_800E0A30 = 0x800E0A34;\n")):
            with self.subTest(label=label), tempfile.TemporaryDirectory() as temporary:
                root = write_symbols(Path(temporary), game=self.RECORDS + record)
                candidate = self.assemble(root, "candidate", label, "osFoo")
                reference = self.assemble(root, "reference", "gThing", "osFoo")
                self.never_a_match(root, (label, "gThing", "osFoo", "osFoo"))
                names = linked_aliases.reviewed_names(root, "game")
                self.assertIsNone(linked_aliases.definitions(Object32(candidate.read_bytes()), names=names))
                self.assertIsNotNone(linked_aliases.definitions(Object32(reference.read_bytes()), names=names))

    def test_record_against_the_inventory_gives_no_proof(self):
        for registered, accepted in ((0x10023580, True), (0x10023584, False)):
            with self.subTest(registered=hex(registered)), tempfile.TemporaryDirectory() as temporary:
                root = write_symbols(Path(temporary), game=self.RECORDS, functions=[{
                    "symbol": "func_10023580", "overlay": "game", "source": "src/game/x.c",
                    "regions": {"us": {"symbol": "osFoo", "vram": f"0x{registered:08X}"}}}])
                pair = self.prepare(root, *self.pair(root, self.SPELLINGS[0]))
                self.assertEqual(accepted, pair is not None)

    def test_definitions_resolve_names_only_with_the_reviewed_table(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = write_symbols(Path(temporary), game=self.RECORDS)
            names = linked_aliases.reviewed_names(root, "game")
            obj = Object32(self.assemble(root, "candidate", "gBase+0x40", "osFoo").read_bytes())
            self.assertEqual({"gBase": 0x800E0A30, "osFoo": 0x10023580},
                             linked_aliases.definitions(obj, names=names))
            self.assertIsNone(linked_aliases.definitions(obj))
            self.assertIsNone(linked_aliases.definitions(obj, names=linked_aliases.NO_NAMES))
            # A refused name is refused however it is used.
            refused = names._replace(refused=frozenset({"osFoo"}))
            self.assertIsNone(linked_aliases.definitions(obj, names=refused))
            # An unaligned call target is refused before the linker sees it.
            unaligned = names._replace(addresses={**names.addresses, "osFoo": 0x10023582})
            self.assertIsNone(linked_aliases.definitions(obj, names=unaligned))

    def test_alias_eligibility_recognises_a_named_data_symbol(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = write_symbols(Path(temporary), game=self.RECORDS)
            names = linked_aliases.reviewed_names(root, "game")
            for data, raw_data in (("gThing", "D_800E0A70"), ("D_800E0A30+0x40", "gThing"), ("gBase+0x40", "gThing")):
                candidate = self.assemble(root, "candidate", data, "osFoo")
                reference = self.assemble(root, "reference", raw_data, "osFoo")
                current, raw = Object32(candidate.read_bytes()), Object32(reference.read_bytes())
                with self.subTest(data=data, raw_data=raw_data):
                    self.assertTrue(linked_aliases.address_alias_present(current, raw, "func_15000000", 16, names=names))
                    self.assertTrue(linked_aliases.game_eligible(candidate, reference, "func_15000000", 16, names))
                    self.assertTrue(linked_aliases.main_eligible(candidate, reference, "func_15000000", 16, names))
                    # Without the table only D_<address> labels are data addresses.
                    self.assertFalse(linked_aliases.address_alias_present(current, raw, "func_15000000", 16))
                    self.assertFalse(linked_aliases.game_eligible(candidate, reference, "func_15000000", 16))
                    self.assertFalse(linked_aliases.main_eligible(candidate, reference, "func_15000000", 16))

    def test_literal_eligibility_recognises_a_named_data_symbol(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = write_symbols(Path(temporary), game=self.RECORDS)
            names = linked_aliases.reviewed_names(root, "game")
            for data, raw_data in (("0x800E0A70", "gThing"), ("gThing", "0x800E0A70")):
                candidate = self.assemble(root, "candidate", data, "osFoo")
                reference = self.assemble(root, "reference", raw_data, "osFoo")
                with self.subTest(data=data):
                    self.assertTrue(linked_aliases.game_eligible(candidate, reference, "func_15000000", 16, names))
                    self.assertTrue(linked_aliases.main_eligible(candidate, reference, "func_15000000", 16, names))
                    self.assertFalse(linked_aliases.game_eligible(candidate, reference, "func_15000000", 16))
                    self.assertFalse(linked_aliases.main_eligible(candidate, reference, "func_15000000", 16))

    def test_named_function_is_not_a_data_alias(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = write_symbols(Path(temporary), game=self.RECORDS)
            names = linked_aliases.reviewed_names(root, "game")
            # The address of a function taken with lui/addiu, under two spellings.
            candidate = self.assemble(root, "candidate", "osFoo", "func_10023580")
            for raw_data in ("D_10023580", "0x10023580"):
                reference = self.assemble(root, "reference", raw_data, "func_10023580")
                with self.subTest(raw_data=raw_data):
                    self.assertFalse(linked_aliases.game_eligible(candidate, reference, "func_15000000", 16, names))
                    self.assertFalse(linked_aliases.main_eligible(candidate, reference, "func_15000000", 16, names))


@unittest.skipUnless(shutil.which("mips-linux-gnu-as") and shutil.which("mips-linux-gnu-ld"),
                     "requires pinned MIPS binutils")
class CompilerRuntimeRecordTests(unittest.TestCase):
    """A reviewed record of a compiler helper may confirm its address, never move it."""

    def call(self, root, body="jal __ll_lshift\nnop"):
        path = root / "call.s"
        path.write_text(".text\n.set noreorder\n.globl func_15000000\nfunc_15000000:\n"
                        f"{body}\njr $ra\nnop\n.size func_15000000,16\n")
        output = path.with_suffix(".o")
        subprocess.run(["mips-linux-gnu-as", "-EB", "-mabi=32", "-march=vr4300",
                        "-o", str(output), str(path)], check=True, capture_output=True)
        return Object32(output.read_bytes())

    def test_agreeing_record_keeps_the_helper_and_another_address_refuses_it(self):
        for recorded, expected in (("0x100268A4", {"__ll_lshift": 0x100268A4}), ("0x100268A8", None)):
            with self.subTest(recorded=recorded), tempfile.TemporaryDirectory() as temporary:
                root = write_symbols(Path(temporary), game=f"__ll_lshift = {recorded}; // type:func\n")
                names = linked_aliases.reviewed_names(root, "game")
                self.assertEqual(expected, linked_aliases.definitions(self.call(root), runtime_helpers=True,
                                                                      names=names))

    def test_record_does_not_widen_what_a_helper_may_be(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = write_symbols(Path(temporary), game="__ll_lshift = 0x100268A4; // type:func\n")
            names = linked_aliases.reviewed_names(root, "game")
            body = "lui $v0,%hi(__ll_lshift)\naddiu $v0,$v0,%lo(__ll_lshift)"
            self.assertIsNone(linked_aliases.definitions(self.call(root, body), runtime_helpers=True, names=names))
