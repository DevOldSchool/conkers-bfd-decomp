from __future__ import annotations

from contextlib import ExitStack
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import diff
import layout_check
import linked_aliases
import list_integrated_sources
import project_state
import rom_span
from candidate_tables import Object32
from test_game_defined_globals import mdebug_section


@unittest.skipUnless(shutil.which("mips-linux-gnu-as") and shutil.which("mips-linux-gnu-ld"),
                     "requires pinned MIPS binutils")
class GameComparisonTests(unittest.TestCase):
    source = "src/game/unit.c"
    symbol = "func_15001010"
    start = 0x15001010
    words = [0x3C02800F, 0x24428000, 0x03E00008, 0]

    def metadata(self, root, renamed=None):
        """``renamed`` maps a work-item ID to the name its member now carries."""
        renamed = renamed or {}
        members = [{"symbol": f"func_{address:08X}", "source": self.source, "overlay": "game",
                    "regions": {"us": {"symbol": renamed.get(f"func_{address:08X}", f"func_{address:08X}"),
                                        "vram": hex(address), "size_bytes": 16}}}
                   for address in (0x15001000, self.start, 0x15001020)]
        unit = {"source": self.source, "functions": [member["symbol"] for member in members],
                "boundary_evidence": {"us": {"reviewed": True}},
                "regions": {"us": {"start": "0x1000", "end": "0x1030"}}}
        (root / "progress").mkdir(exist_ok=True)
        (root / "progress/functions.json").write_text(json.dumps({"functions": members}))
        (root / "progress/source_units.json").write_text(json.dumps({"source_units": [unit]}))

    def assemble(self, root, name, body):
        source = root / (name + ".s")
        source.write_text(".text\n.set noreorder\n" + body)
        output = source.with_suffix(".o")
        subprocess.run(["mips-linux-gnu-as", "-EB", "-mabi=32", "-march=vr4300",
                        "-o", str(output), str(source)], check=True, capture_output=True)
        return output

    def function(self, symbol, body, size=None):
        return (f".globl {symbol}\n{symbol}:\n{body}\n"
                f".size {symbol},{size if size is not None else '.-'+symbol}\n")

    def body(self, expression="D_800E7FFC+4"):
        return f"lui $v0,%hi({expression})\naddiu $v0,$v0,%lo({expression})\njr $ra\nnop"

    def objects(self, root, *, body=None, prefix="jr $ra\nnop\nnop\nnop", size=16,
                neighbor="jal func_15001000\nnop\njr $ra\nnop", tail=""):
        candidate = self.assemble(root, "mixed", self.function("func_15001000", prefix)
                                  + self.function(self.symbol, body or self.body(), size)
                                  + self.function("func_15001020", neighbor) + tail)
        reference = self.assemble(root, "raw", self.function(self.symbol, self.body("D_800E8000")))
        return candidate, reference

    def attach_mdebug(self, path, statics):
        """Give an assembled object the -g3 table IDO writes; .space reserves its room."""
        data = bytearray(path.read_bytes())
        position = data.index(b"MDEBUG")
        table = mdebug_section(statics, position)
        self.assertEqual(data[position:position + len(table)], b"MDEBUG" + bytes(len(table) - 6))
        data[position:position + len(table)] = table
        path.write_bytes(data)

    def symbols(self, root, records):
        """Write GAME's reviewed symbol file; None leaves the fixture without one."""
        if records is not None:
            (root / "config/symbols").mkdir(parents=True, exist_ok=True)
            (root / "config/symbols/game-us.txt").write_text(records)

    def prove(self, root, candidate, reference, *, raw=None, words=None, unit_words=None, start=None,
              symbol=None):
        words = words or self.words
        unit_words = unit_words or [0x03E00008, 0, 0, 0, *words, 0x0D400400, 0, 0x03E00008, 0]
        code = bytes(0x1000) + struct.pack(">" + "I" * len(unit_words), *unit_words)
        assembly = root / "target.s"
        assembly.write_text(raw or "".join(
            f"/* {i*4:X} {self.start+i*4:08X} {word:08X} */ instruction\n"
            for i, word in enumerate(words)))
        with patch.object(rom_span, "game_code", return_value=(code, 0x15000000, "validated")):
            return linked_aliases.prepare_game(root, self.source, candidate, reference, assembly,
                                               symbol or self.symbol, start or self.start, 16)

    def test_exact_endpoint_carry_and_complete_unit_with_real_defined_call(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.metadata(root)
            candidate, reference = self.objects(root)
            original = candidate.read_bytes()
            self.assertTrue(linked_aliases.game_eligible(candidate, reference, self.symbol, 16))
            self.assertIsNone(linked_aliases.definitions(Object32(original)))
            pair = self.prove(root, candidate, reference)
            self.assertIsNotNone(pair)
            self.assertEqual(pair[0].read_bytes(), pair[1].read_bytes())
            self.assertEqual(original, candidate.read_bytes())
            output = root / "build/us/linked-aliases" / self.symbol
            self.assertEqual(48, len((output / "candidate.bin").read_bytes()))
            self.assertNotIn("func_15001000 =", (output / "candidate.ld").read_text())

    def test_static_resolves_only_at_its_reviewed_rom_address(self):
        def entry(address, size=4):
            return {"unit": "unit", "address": address, "size": size, "evidence_reference": "docs/evidence/unit.md",
                    "statics": [{"name": "counter", "address": address, "size": size}]}

        counter = ("counter", 0, 4, None)
        cases = {"reviewed": ([entry("0x800E8000")], True), "unlisted": ([], False),
                 "hidden second static": ([entry("0x800E8000")], False),
                 "no symbol table": ([entry("0x800E8000")], False),
                 "wrong address": ([entry("0x800E7FF0")], False),
                 "wrong size": ([entry("0x800E8000", 0x20)], False),
                 "other unit": ([{**entry("0x800E8000"), "unit": "neighbor"}], False)}
        for name, (storage, proven) in cases.items():
            with self.subTest(name), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.metadata(root)
                (root / "config/game").mkdir(parents=True)
                (root / "docs/evidence").mkdir(parents=True)
                (root / "docs/evidence/unit.md").write_text("evidence\n")
                (root / "config/game/us-defined-globals.json").write_text(json.dumps({
                    "schema_version": 1, "evidence_reference": "docs/evidence/unit.md",
                    "globals": [], "static_storage": storage}))
                candidate, reference = self.objects(
                    root, body=self.body(".Lcounter"), tail=".bss\n.align 4\n.Lcounter: .space 4\n"
                    + ("" if name == "no symbol table" else
                       '.section .mdebug\n.ascii "MDEBUG"\n.space 506\n'))
                if name != "no symbol table":
                    self.attach_mdebug(candidate, [counter, ("hidden", 8, 4, None)]
                                       if name == "hidden second static" else [counter])
                obj = Object32(candidate.read_bytes())
                self.assertTrue(linked_aliases.own_storage_reference(obj, self.symbol))
                self.assertTrue(linked_aliases.game_eligible(candidate, reference, self.symbol, 16))
                pair = self.prove(root, candidate, reference)
                self.assertEqual(pair is not None, proven)
                if proven:
                    self.assertEqual(pair[0].read_bytes(), pair[1].read_bytes())

    def test_unit_wide_raw_reference_resolves_same_unit_callees_at_registered_addresses(self):
        neighbor = "jal func_15001000\nnop\njr $ra\nnop"
        for first, proven in (("func_15001000", True), ("func_15001004", False)):
            with self.subTest(first=first), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.metadata(root)
                candidate, _ = self.objects(root)
                reference = self.assemble(root, "raw", self.function(first, "jr $ra\nnop\nnop\nnop")
                                          + self.function(self.symbol, self.body("D_800E8000"))
                                          + self.function("func_15001020", neighbor.replace(
                                              "func_15001000", first)))
                pair = self.prove(root, candidate, reference)
                if proven:
                    self.assertIsNotNone(pair)
                    self.assertEqual(pair[0].read_bytes(), pair[1].read_bytes())
                else:
                    self.assertIsNone(pair)

    def test_instruction_and_endpoint_errors_cannot_become_a_match(self):
        changes = [self.body("D_800E7FFC+8"), self.body("D_800E7FF8+4"),
                   self.body().replace("$v0", "$v1"), self.body().replace("addiu", "ori"),
                   self.body().replace("nop", "addiu $v1,$zero,1"),
                   self.body().replace("jr $ra", "beq $zero,$zero,func_15001000")]
        for body in changes:
            with self.subTest(body=body), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.metadata(root)
                candidate, reference = self.objects(root, body=body)
                self.assertIsNone(self.prove(root, candidate, reference))

    def test_wrong_neighbor_rejected_even_when_entire_target_matches(self):
        for neighbor in ("jal func_15001000+4\nnop\njr $ra\nnop",
                         "jal func_15001000\nnop\njr $ra\naddiu $v0,$zero,1"):
            with self.subTest(neighbor=neighbor), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.metadata(root)
                candidate, reference = self.objects(root, neighbor=neighbor)
                self.assertIsNone(self.prove(root, candidate, reference))

    def test_full_object_unsupported_dependencies_are_not_hidden_by_target(self):
        cases = [("jal unknown_function\nnop\njr $ra\nnop", ""),
                 ("lui $v0,%hi(jtbl_80091A50)\naddiu $v0,$v0,%lo(jtbl_80091A50)\njr $ra\nnop", ""),
                 ("lui $v0,%hi(D_800E8000)\naddiu $v0,$v0,%lo(D_800E8000)\njr $ra\nnop",
                  ".data\n.globl D_800E8000\nD_800E8000: .word 0\n"),
                 ("lw $v0,%gp_rel(D_800E8000)($gp)\nnop\njr $ra\nnop", ""),
                 ("j func_15001000\nnop\njr $ra\nnop", "")]
        for neighbor, tail in cases:
            with self.subTest(neighbor=neighbor), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.metadata(root)
                candidate, reference = self.objects(root, neighbor=neighbor, tail=tail)
                self.assertIsNone(self.prove(root, candidate, reference))

    def test_neighbor_game_table_resolves_to_its_rom_verified_address(self):
        neighbor = ("lui $v0,%hi(jtbl_80091A50_game)\naddiu $v0,$v0,%lo(jtbl_80091A50_game)\n"
                    "jr $ra\nnop")
        for low, expected in ((0x1A50, True), (0x1A54, False)):
            with self.subTest(low=low), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.metadata(root)
                candidate, reference = self.objects(root, neighbor=neighbor)
                self.assertIsNone(linked_aliases.definitions(Object32(candidate.read_bytes())))
                unit_words = [0x03E00008, 0, 0, 0, *self.words, 0x3C028009, 0x24420000 | low,
                              0x03E00008, 0]
                pair = self.prove(root, candidate, reference, unit_words=unit_words)
                self.assertEqual(expected, pair is not None)
                if pair is not None:
                    self.assertEqual(pair[0].read_bytes(), pair[1].read_bytes())

    def test_unregistered_symbol_inside_member_span_falls_back_to_symbolic_diff(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.metadata(root)
            candidate, reference = self.objects(
                root, neighbor="jr $ra\nnop",
                tail=".globl D_15001028\nD_15001028:\njr $ra\nnop\n")
            unit_words = [0x03E00008, 0, 0, 0, *self.words, 0x03E00008, 0, 0x03E00008, 0]
            with self.assertRaisesRegex(ValueError, "padding overlaps"):
                linked_aliases.function(Object32(candidate.read_bytes()), "func_15001020", 16,
                                        padding=True)
            self.assertIsNone(self.prove(root, candidate, reference, unit_words=unit_words))

    def test_duplicate_foreign_and_incorrectly_defined_callees_are_rejected(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.metadata(root)
            candidate, _ = self.objects(root)
            obj = Object32(candidate.read_bytes())
            _, section = linked_aliases.function(obj, self.symbol, 16)
            addresses = {"func_15001000": 0x15001000}
            self.assertIsNotNone(linked_aliases.game_definitions(obj, addresses, section, 0x15001000))
            self.assertIsNone(linked_aliases.game_definitions(obj, {}, section, 0x15001000))
            self.assertIsNone(linked_aliases.game_definitions(obj, addresses, section, 0x15001004))
            table = next(iter(obj.symbols.values()))
            table.append(next(symbol for symbol in table if symbol[0] == "func_15001000"))
            self.assertIsNone(linked_aliases.game_definitions(obj, addresses, section, 0x15001000))

    def test_short_long_shifted_or_extended_objects_never_supply_proof(self):
        cases = [{"size": 12}, {"size": 20}, {"prefix": "jr $ra\nnop\nnop"},
                 {"prefix": "jr $ra\nnop\nnop\nnop\nnop"}, {"tail": "nop\n"}]
        for options in cases:
            with self.subTest(options=options), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.metadata(root)
                candidate, reference = self.objects(root, **options)
                with self.assertRaises(ValueError):
                    self.prove(root, candidate, reference)

    def test_registration_ownership_gaps_overlaps_and_wrong_base_are_rejected(self):
        changes = [lambda f, u: u[0]["boundary_evidence"]["us"].update(reviewed=False),
                   lambda f, u: u.append(dict(u[0])),
                   lambda f, u: f.append(dict(f[1])),
                   lambda f, u: f[0].update(source="src/game/foreign.c"),
                   lambda f, u: f[0]["regions"]["us"].update(size_bytes=12),
                   lambda f, u: f[1]["regions"]["us"].update(size_bytes=20),
                   lambda f, u: u[0]["regions"]["us"].update(end="0x102C"),
                   lambda f, u: u[0]["regions"]["us"].update(start="0x1010", end="0x1040"),
                   lambda f, u: f[2]["regions"]["us"].update(symbol="func_15001024")]
        for change in changes:
            with self.subTest(change=change), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.metadata(root)
                fp, up = root / "progress/functions.json", root / "progress/source_units.json"
                functions, units = json.loads(fp.read_text()), json.loads(up.read_text())
                change(functions["functions"], units["source_units"])
                fp.write_text(json.dumps(functions))
                up.write_text(json.dumps(units))
                candidate, reference = self.objects(root)
                with self.assertRaises(ValueError):
                    self.prove(root, candidate, reference)

    # Names that state no address: an external global and function of the
    # neighbor, and the three members under the names a unit may give them.
    NAMED = "gLimit = 0x800E8000; // size:0x4\nosFoo = 0x10023580; // type:func\n"
    NAMED_NEIGHBOR = "jal osFoo\nnop\njr $ra\nnop"
    NAMED_UNIT = [0x03E00008, 0, 0, 0, 0x3C02800F, 0x24428000, 0x03E00008, 0, 0x0C008D60, 0, 0x03E00008, 0]
    MEMBERS = {"func_15001000": "actor_reset", "func_15001010": "actor_step", "func_15001020": "actor_draw"}
    MEMBER_RECORDS = ("actor_reset = 0x15001000; // type:func\nactor_step = 0x15001010; // type:func\n"
                      "actor_draw = 0x15001020; // type:func\n")

    def named_objects(self, root, body, raw_body, *, neighbor=None):
        candidate, _ = self.objects(root, body=body, neighbor=neighbor or self.NAMED_NEIGHBOR)
        return candidate, self.assemble(root, "raw", self.function(self.symbol, raw_body))

    def test_named_external_function_and_global_resolve_through_games_reviewed_file(self):
        for body, raw_body in ((self.body("gLimit"), self.body("D_800E8000")),
                               (self.body("D_800E7FFC+4"), self.body("gLimit")),
                               (self.body("gLimit"), self.body("0x800E8000"))):
            with self.subTest(body=body, raw_body=raw_body), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.metadata(root)
                self.symbols(root, self.NAMED)
                candidate, reference = self.named_objects(root, body, raw_body)
                names = linked_aliases.reviewed_names(root, "game")
                self.assertTrue(linked_aliases.game_eligible(candidate, reference, self.symbol, 16, names))
                self.assertFalse(linked_aliases.game_eligible(candidate, reference, self.symbol, 16))
                pair = self.prove(root, candidate, reference, unit_words=self.NAMED_UNIT)
                self.assertIsNotNone(pair)
                self.assertEqual(pair[0].read_bytes(), pair[1].read_bytes())
                output = root / "build/us/linked-aliases" / self.symbol
                self.assertEqual(struct.pack(">12I", *self.NAMED_UNIT), (output / "candidate.bin").read_bytes())
                script = (output / "candidate.ld").read_text()
                self.assertIn("osFoo = 0x10023580;", script)
                self.assertEqual("gLimit" in body, "gLimit = 0x800E8000;" in script)
                self.assertEqual("gLimit" in raw_body,
                                 "gLimit = 0x800E8000;" in (output / "reference.ld").read_text())

    def test_named_external_without_or_against_its_record_gives_no_proof(self):
        records = {"no file": None, "function missing": "gLimit = 0x800E8000;\n",
                   "global missing": "osFoo = 0x10023580; // type:func\n",
                   "function twice": self.NAMED + "osFoo = 0x10023580; // type:func\n",
                   "global twice": self.NAMED + "gLimit = 0x800E8000;\n",
                   "wrong function": self.NAMED.replace("0x10023580", "0x10023584"),
                   "wrong global": self.NAMED.replace("0x800E8000", "0x800E8004"),
                   "function in main's region": self.NAMED.replace("0x10023580", "0x80023580"),
                   "function off a word": self.NAMED.replace("0x10023580", "0x10023582")}
        for name, text in records.items():
            for body, raw_body in ((self.body("gLimit"), self.body("D_800E8000")),
                                   (self.body("D_800E7FFC+4"), self.body("gLimit"))):
                with self.subTest(name=name, body=body), tempfile.TemporaryDirectory() as temporary:
                    root = Path(temporary)
                    self.metadata(root)
                    self.symbols(root, text)
                    candidate, reference = self.named_objects(root, body, raw_body)
                    # Declined, refused against the ROM, or not linkable: never a pair.
                    try:
                        self.assertIsNone(self.prove(root, candidate, reference, unit_words=self.NAMED_UNIT))
                    except ValueError as error:
                        self.assertRegex(str(error), "raw-reference span differs")
                        self.assertEqual(("wrong global", True), (name, "gLimit" in raw_body))
                    except subprocess.CalledProcessError as error:
                        self.assertIn("R_MIPS_26", error.stderr)
                        self.assertEqual("function in main's region", name)

    def test_wrong_record_of_a_name_only_the_reference_uses_is_refused_against_the_rom(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.metadata(root)
            self.symbols(root, self.NAMED.replace("0x800E8000", "0x800E8004"))
            candidate, reference = self.named_objects(
                root, self.body("D_800E7FFC+4"), self.body("gLimit"), neighbor="jal func_10023580\nnop\njr $ra\nnop")
            with self.assertRaisesRegex(ValueError, "raw-reference span differs"):
                self.prove(root, candidate, reference, unit_words=self.NAMED_UNIT)

    def test_mains_reviewed_file_is_never_read_for_game(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.metadata(root)
            (root / "config/symbols").mkdir(parents=True)
            (root / "config/symbols/us.txt").write_text(self.NAMED)
            candidate, reference = self.named_objects(root, self.body("gLimit"), self.body("D_800E8000"))
            self.assertIsNone(self.prove(root, candidate, reference, unit_words=self.NAMED_UNIT))

    def member_objects(self, root, *, target=None, raw=None, labels=("actor_reset", "actor_step", "actor_draw")):
        first, second, third = labels
        candidate = self.assemble(root, "mixed", self.function(first, "jr $ra\nnop\nnop\nnop")
                                  + self.function(second, target or self.body())
                                  + self.function(third, f"jal {first}\nnop\njr $ra\nnop"))
        reference = self.assemble(root, "raw", raw or self.function(second, self.body("D_800E8000")))
        return candidate, reference

    def test_renamed_members_are_placed_by_their_registered_addresses(self):
        # The inventory places a member whatever it is called; the reviewed
        # file may confirm the address, and a missing record changes nothing.
        for records in (self.MEMBER_RECORDS, None):
            with self.subTest(records=records), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.metadata(root, self.MEMBERS)
                self.symbols(root, records)
                candidate, reference = self.member_objects(root)
                pair = self.prove(root, candidate, reference, symbol="actor_step")
                self.assertIsNotNone(pair)
                self.assertEqual(pair[0].read_bytes(), pair[1].read_bytes())
                output = root / "build/us/linked-aliases/actor_step"
                self.assertEqual(48, len((output / "candidate.bin").read_bytes()))
                # The callee is left to the linker, never assigned by name.
                self.assertNotIn("actor_reset", (output / "candidate.ld").read_text())
                _, _, _, addresses, _, _, spans = linked_aliases.game_context(
                    root, self.source, "actor_step", self.start, 16)
                self.assertEqual({"actor_reset": 0x15001000, "actor_step": 0x15001010, "actor_draw": 0x15001020},
                                 addresses)
                self.assertEqual({"actor_reset": 16, "actor_step": 16, "actor_draw": 16}, spans)

    def test_renamed_member_called_by_the_raw_reference_needs_its_reviewed_record(self):
        target = "lui $v0,%hi(D_800E7FFC+4)\naddiu $v0,$v0,%lo(D_800E7FFC+4)\njal actor_reset\nnop"
        raw_target = target.replace("D_800E7FFC+4", "D_800E8000")
        words = [0x3C02800F, 0x24428000, 0x0D400400, 0]
        unit_words = [0x03E00008, 0, 0, 0, *words, 0x0D400400, 0, 0x03E00008, 0]
        for records, proven in ((self.MEMBER_RECORDS, True), (None, False),
                                (self.MEMBER_RECORDS.replace("actor_reset = 0x15001000; // type:func\n", ""), False)):
            with self.subTest(records=records), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.metadata(root, self.MEMBERS)
                self.symbols(root, records)
                candidate, reference = self.member_objects(
                    root, target=target, raw=self.function("actor_step", raw_target))
                pair = self.prove(root, candidate, reference, symbol="actor_step", words=words,
                                  unit_words=unit_words)
                self.assertEqual(proven, pair is not None)
                if proven:
                    output = root / "build/us/linked-aliases/actor_step"
                    self.assertIn("actor_reset = 0x15001000;", (output / "reference.ld").read_text())
                    self.assertNotIn("actor_reset", (output / "candidate.ld").read_text())

    def test_unit_wide_raw_reference_resolves_renamed_callees_at_registered_addresses(self):
        for first, proven in (("actor_reset", True), ("actor_other", False)):
            with self.subTest(first=first), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.metadata(root, self.MEMBERS)
                self.symbols(root, self.MEMBER_RECORDS + "actor_other = 0x15001000; // type:func\n")
                candidate, _ = self.member_objects(root)
                reference = self.assemble(root, "raw", self.function(first, "jr $ra\nnop\nnop\nnop")
                                          + self.function("actor_step", self.body("D_800E8000"))
                                          + self.function("actor_draw", f"jal {first}\nnop\njr $ra\nnop"))
                # A defined callee is no member under another name, whatever the file records.
                self.assertEqual(proven, self.prove(root, candidate, reference, symbol="actor_step") is not None)

    def test_renamed_member_against_its_record_or_registration_is_rejected(self):
        duplicate = self.MEMBER_RECORDS + "actor_reset = 0x15001000; // type:func\n"
        cases = {
            "recorded elsewhere": (self.MEMBER_RECORDS.replace("0x15001000", "0x15001004"), self.MEMBERS),
            "target recorded elsewhere": (self.MEMBER_RECORDS.replace("0x15001010", "0x15001014"), self.MEMBERS),
            "recorded twice": (duplicate, self.MEMBERS),
            "two members share a name": (self.MEMBER_RECORDS, {**self.MEMBERS, "func_15001020": "actor_reset"}),
            "name states another address": (self.MEMBER_RECORDS, {**self.MEMBERS, "func_15001000": "func_15001004"}),
            "name states an address in an unread form": (self.MEMBER_RECORDS,
                                                         {**self.MEMBERS, "func_15001000": "D_15001000"}),
        }
        for name, (records, renamed) in cases.items():
            with self.subTest(name=name), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.metadata(root, renamed)
                self.symbols(root, records)
                labels = tuple(renamed[identifier] for identifier in self.MEMBERS)
                if len(set(labels)) != 3:
                    labels = ("actor_reset", "actor_step", "actor_draw")
                candidate, reference = self.member_objects(root, labels=labels)
                with self.assertRaisesRegex(ValueError, "not contiguous and unambiguous"):
                    self.prove(root, candidate, reference, symbol="actor_step")

    def test_renamed_callee_resolves_only_where_the_inventory_registers_it(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.metadata(root, self.MEMBERS)
            self.symbols(root, self.MEMBER_RECORDS)
            candidate, _ = self.member_objects(root)
            obj = Object32(candidate.read_bytes())
            _, section = linked_aliases.function(obj, "actor_step", 16)
            names = linked_aliases.reviewed_names(root, "game")
            registered = {"actor_reset": 0x15001000}
            for arguments, accepted in (((registered, section, 0x15001000), True),
                                        (({}, section, 0x15001000), False),
                                        (({"actor_reset": 0x15001004}, section, 0x15001000), False),
                                        ((registered, section, 0x15001004), False)):
                for table in (names, None):
                    with self.subTest(arguments=arguments, table=table is not None):
                        result = linked_aliases.game_definitions(obj, *arguments, names=table)
                        self.assertEqual(accepted, result is not None)
            # The reviewed file may not record the member anywhere else, nor twice.
            moved = names._replace(addresses={**names.addresses, "actor_reset": 0x15001004})
            refused = names._replace(refused=frozenset({"actor_reset"}))
            for table in (moved, refused):
                self.assertIsNone(linked_aliases.game_definitions(obj, registered, section, 0x15001000, names=table))

    def padding_objects(self, root, *, body="jr $ra\nnop", tail="", size=8,
                        prefix="jr $ra\nnop\nnop\nnop"):
        self.metadata(root)
        fp, up = root / "progress/functions.json", root / "progress/source_units.json"
        functions, units = json.loads(fp.read_text()), json.loads(up.read_text())
        functions["functions"].pop()
        units["source_units"][0]["functions"].pop()
        units["source_units"][0]["regions"]["us"]["end"] = "0x1020"
        fp.write_text(json.dumps(functions))
        up.write_text(json.dumps(units))
        candidate = self.assemble(root, "mixed", self.function("func_15001000", prefix)
                                  + self.function(self.symbol, body, size) + tail + "\n.balign 16\n")
        reference = self.assemble(root, "raw", self.function(self.symbol, "jr $ra\nnop\nnop\nnop"))
        return candidate, reference

    def prove_padding(self, root, candidate, reference):
        words = [0x03E00008, 0, 0, 0]
        return self.prove(root, candidate, reference, words=words, unit_words=words + words)

    def test_terminal_padding_proves_full_unit_without_aliases_or_invented_bytes(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            candidate, reference = self.padding_objects(root)
            original = candidate.read_bytes()
            self.assertTrue(linked_aliases.game_eligible(candidate, reference, self.symbol, 16))
            pair = self.prove_padding(root, candidate, reference)
            self.assertIsNotNone(pair)
            self.assertEqual(pair[0].read_bytes(), pair[1].read_bytes())
            self.assertEqual(original, candidate.read_bytes())
            output = root / "build/us/linked-aliases" / self.symbol
            self.assertEqual(32, len((output / "candidate.bin").read_bytes()))
            obj = Object32(pair[0].read_bytes())
            _, section = linked_aliases.function(obj, self.symbol, 16)
            self.assertEqual(16, len(obj.section(section)))

    def test_short_focused_object_is_only_eligibility_not_padding_proof(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            _, reference = self.padding_objects(root)
            # There are no trailing bytes in this ELF; the complete unit must
            # supply them. The function payload itself must still be present.
            candidate = root / "focused.o"
            candidate.write_bytes(linked_aliases.comparison_object(struct.pack(">II", 0x03E00008, 0), self.symbol))
            self.assertTrue(linked_aliases.game_eligible(candidate, reference, self.symbol, 16))
            with self.assertRaises(ValueError):
                self.prove_padding(root, candidate, reference)
            self.assertFalse(linked_aliases.game_eligible(candidate, reference, self.symbol, 32))

    def test_short_non_terminal_extent_falls_back_to_symbolic_diff(self):
        # A near-miss candidate two words short: the next function starts
        # inside the registered span, so this is a mismatch, never padding.
        for alias in (False, True):
            with self.subTest(alias=alias), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.metadata(root)
                body = ("lui $v0,%hi(D_800E7FFC+4)\njr $ra\naddiu $v0,$v0,%lo(D_800E7FFC+4)"
                        if alias else "jr $ra\nnop")
                candidate, reference = self.objects(root, body=body, size=None)
                current = Object32(candidate.read_bytes())
                extent = 12 if alias else 8
                with self.assertRaisesRegex(ValueError, "overlaps the next text symbol"):
                    linked_aliases.function(current, self.symbol, 16, padding=True)
                self.assertEqual(extent, linked_aliases.game_interior_short_extent(
                    current, self.symbol, 16, self.start, 0x15001030))
                with self.assertRaises(linked_aliases.ShortInteriorExtent) as raised:
                    self.prove(root, candidate, reference)
                self.assertEqual(extent, raised.exception.extent)
                self.assertNotIsInstance(raised.exception, ValueError)

    @unittest.skipUnless(diff.ASM_DIFFER.is_file() and shutil.which("mips-linux-gnu-objdump"),
                         "requires pinned asm-differ")
    def test_focused_alignment_cannot_fill_short_interior_extent(self):
        # The focused object drops the following GLOBAL_ASM neighbor, so
        # alignment nops make the 8-byte candidate look like the 16-byte span.
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            focused = self.assemble(root, "focused", self.function(self.symbol, "jr $ra\nnop")
                                    + ".balign 16\n")
            reference = self.assemble(root, "raw", self.function(self.symbol, "jr $ra\nnop\nnop\nnop"))
            directory = diff.write_settings("us", root / "unit.c", directory=root / "diff")
            def score(**options):
                result = subprocess.run(diff.asm_diff_command(focused, reference, self.symbol, 16,
                                                              require_match=True, **options),
                                        cwd=directory, capture_output=True, text=True, check=True)
                return diff.current_difference_count(result.stdout)
            self.assertEqual(0, score())
            self.assertGreater(score(candidate_extent=8), 0)
            with patch("sys.stdout"), patch("sys.stderr"):
                self.assertEqual(diff.EXIT_MISMATCH, diff.run_required_asm_diff(
                    focused, reference, self.symbol, directory, 16, compact_mismatch=True,
                    candidate_extent=8))

    def test_terminal_short_extent_is_not_treated_as_interior(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            candidate, _ = self.padding_objects(root, tail="\n.globl tail_label\ntail_label:\n")
            self.assertFalse(linked_aliases.game_interior_short_extent(
                Object32(candidate.read_bytes()), self.symbol, 16, self.start, 0x15001020))

    def test_terminal_padding_rejects_nonzero_named_relocated_and_extended_tails(self):
        tails = ["nop\n.word 1\n", "\n.globl tail_label\ntail_label:\n",
                 "\n.word D_800E8000\n", "\n.space 12\n"]
        for tail in tails:
            with self.subTest(tail=tail), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                candidate, reference = self.padding_objects(root, tail=tail)
                with self.assertRaises(ValueError):
                    self.prove_padding(root, candidate, reference)

    def test_terminal_padding_rejects_wrong_payload_neighbor_or_shifted_members(self):
        for options in ({"body": "jr $ra\naddiu $v0,$zero,1"},
                        {"prefix": "jr $ra\naddiu $v0,$zero,1\nnop\nnop"},
                        {"prefix": "jr $ra\nnop"}):
            with self.subTest(options=options), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                candidate, reference = self.padding_objects(root, **options)
                if len(options.get("prefix", "").splitlines()) == 2:
                    with self.assertRaises(ValueError):
                        self.prove_padding(root, candidate, reference)
                else:
                    self.assertIsNone(self.prove_padding(root, candidate, reference))

    def test_terminal_padding_requires_reviewed_complete_unit(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            candidate, reference = self.padding_objects(root)
            path = root / "progress/source_units.json"
            units = json.loads(path.read_text())
            units["source_units"][0]["boundary_evidence"]["us"]["reviewed"] = False
            path.write_text(json.dumps(units))
            with self.assertRaisesRegex(ValueError, "reviewed"):
                self.prove_padding(root, candidate, reference)

    def foreign_unit(self, root, start, end, *, size=None, overlay="game", profile="us"):
        functions_path = root / "progress/functions.json"
        units_path = root / "progress/source_units.json"
        functions, units = json.loads(functions_path.read_text()), json.loads(units_path.read_text())
        address = (0x15000000 if overlay == "game" else 0x80000000) + start
        symbol, source = f"func_{address:08X}", f"src/{overlay}/foreign.c"
        region = {"symbol": symbol, "vram": hex(address)}
        if size is not None:
            region["size_bytes"] = size
        functions["functions"].append({"symbol": symbol, "source": source, "overlay": overlay,
                                       "regions": {profile: region}})
        units["source_units"].append({"source": source, "functions": [symbol],
                                     "boundary_evidence": {profile: {"reviewed": True}},
                                     "regions": {profile: {"start": hex(start), "end": hex(end)}}})
        functions_path.write_text(json.dumps(functions))
        units_path.write_text(json.dumps(units))

    def test_foreign_unit_intervals_reject_enclosure_and_partial_overlaps_without_sizes(self):
        # A preceding function's explicit short extent (or omitted extent) does
        # not erase its source unit's independently registered ownership interval.
        for start, end in ((0xFF0, 0x1040), (0xFF0, 0x1030), (0xFF0, 0x1010),
                           (0x1028, 0x1040), (0x1008, 0x1028)):
            for size in (None, 4):
                with self.subTest(bounds=(start, end), foreign_size=size), tempfile.TemporaryDirectory() as temporary:
                    root = Path(temporary)
                    self.metadata(root)
                    self.foreign_unit(root, start, end, size=size)
                    candidate, reference = self.objects(root)
                    with self.assertRaisesRegex(ValueError, "overlaps another registered GAME source unit"):
                        self.prove(root, candidate, reference)

    def test_disjoint_touching_and_other_overlay_unit_intervals_do_not_block_proof(self):
        cases = [(0xFE0, 0xFF0, "game", "us"), (0xFF0, 0x1000, "game", "us"),
                 (0x1030, 0x1040, "game", "us"), (0x1040, 0x1050, "game", "us"),
                 (0xFF0, 0x1040, "main", "us"), (0xFF0, 0x1040, "game", "eu")]
        for start, end, overlay, profile in cases:
            with self.subTest(bounds=(start, end), overlay=overlay, profile=profile), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.metadata(root)
                self.foreign_unit(root, start, end, overlay=overlay, profile=profile)
                candidate, reference = self.objects(root)
                self.assertIsNotNone(self.prove(root, candidate, reference))

    def test_noncontiguous_truncated_and_wrong_raw_rom_evidence_fails_closed(self):
        valid = "".join(f"/* {i*4:X} {self.start+i*4:08X} {word:08X} */ instruction\n"
                        for i, word in enumerate(self.words))
        for raw in (valid.replace("15001014", "15001018"), valid.rsplit("/*", 1)[0],
                    valid + "/* 10 15001020 00000000 */ nop\n",
                    valid.replace("03E00008", "03E00009")):
            with self.subTest(raw=raw), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.metadata(root)
                candidate, reference = self.objects(root)
                with self.assertRaises(ValueError):
                    self.prove(root, candidate, reference, raw=raw)
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.metadata(root)
            candidate, reference = self.objects(root)
            with self.assertRaisesRegex(ValueError, "raw-reference span differs"):
                self.prove(root, candidate, reference, words=[*self.words[:-1], 1])

    # The neighbor reads its unit's own .rodata, placed by a reviewed script.
    literal = "lui $at,%hi(.Lliteral)\nlwc1 $f0,%lo(.Lliteral)($at)\njr $ra\nnop"
    literal_words = [0x3C01800A, 0xC4200010, 0x03E00008, 0]
    literal_data = ".section .rodata\n.align 2\n.Lliteral: .word 0x3DCCCCCD, 0, 0, 0\n"
    table = ".Lcase0:\nlui $at,%hi(.Ltable)\nlw $t6,%lo(.Ltable)($at)\n.Lcase1:\njr $t6\nnop"
    table_words = [0x3C01800A, 0x8C2E0010, 0x01C00008, 0]
    table_data = ".section .rodata\n.align 2\n.Ltable: .word .Lcase0, .Lcase1, 0, 0\n"

    def rodata_script(self, root, *, address=0x800A0010, inputs="*unit.o(.rodata)",
                      size=0x10, payload=0x4):
        lines = ["SECTIONS\n{\n",
                 f"    .game_rodata_unit 0x{address:08X} (INFO) : SUBALIGN(4)\n",
                 f"    {{\n        {inputs}\n    }}\n}}\n"]
        if size is not None:
            lines.append(f'ASSERT(SIZEOF(.game_rodata_unit) == 0x{size:X},\n       "unit extent changed")\n')
        if payload is not None:
            lines.append(f"__game_rodata_unit_payload_size = 0x{payload:X};\n")
        (root / "config/game").mkdir(parents=True, exist_ok=True)
        (root / linked_aliases.GAME_RODATA_SCRIPT).write_text("".join(lines))

    def prove_rodata(self, root, candidate, reference, neighbor_words, data):
        unit_words = [0x03E00008, 0, 0, 0, *self.words, *neighbor_words]
        rom_data = bytes(0x10) + data + b"\xff" * 0x10
        with patch.object(rom_span, "game_data", return_value=(rom_data, 0x800A0000, "validated")):
            return self.prove(root, candidate, reference, unit_words=unit_words)

    def test_own_rodata_literal_is_placed_at_reviewed_address_and_proven_against_rom(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.metadata(root)
            self.rodata_script(root)
            candidate, reference = self.objects(root, neighbor=self.literal, tail=self.literal_data)
            original = candidate.read_bytes()
            obj = Object32(original)
            rodata = linked_aliases.game_rodata(obj)
            self.assertIsNotNone(rodata)
            self.assertTrue(any(target[3] == rodata for _, target in obj.relocations.values()))
            # Only the payload is ROM data; the following ROM bytes stay unrelated.
            pair = self.prove_rodata(root, candidate, reference, self.literal_words,
                                     bytes.fromhex("3DCCCCCD"))
            self.assertIsNotNone(pair)
            self.assertEqual(pair[0].read_bytes(), pair[1].read_bytes())
            self.assertEqual(original, candidate.read_bytes())
            output = root / "build/us/linked-aliases" / self.symbol
            self.assertIn(".rodata 0x800A0010 : SUBALIGN(4) { *(.rodata) }",
                          (output / "candidate.ld").read_text())
            self.assertEqual((0x800A0010, bytes.fromhex("3DCCCCCD") + bytes(12)),
                             linked_aliases.linked_section(output / "candidate.elf", ".rodata"))

    def test_own_rodata_jump_table_resolves_text_pointers_and_rom_table(self):
        good = struct.pack(">IIII", 0x15001020, 0x15001028, 0, 0)
        wrong = struct.pack(">IIII", 0x15001020, 0x1500102C, 0, 0)
        for data, expected in ((good, True), (wrong, False)):
            with self.subTest(expected=expected), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.metadata(root)
                self.rodata_script(root, payload=None)
                candidate, reference = self.objects(root, neighbor=self.table, tail=self.table_data)
                pair = self.prove_rodata(root, candidate, reference, self.table_words, data)
                self.assertEqual(expected, pair is not None)

    def test_own_rodata_never_matches_unreviewed_or_differing_bytes(self):
        payload = bytes.fromhex("3DCCCCCD")
        cases = [({"payload": None}, payload, self.literal_data),  # Full 16 bytes differ.
                 ({}, bytes.fromhex("3DCCCCCE"), self.literal_data),
                 ({}, payload, self.literal_data.replace("0, 0, 0", "1, 0, 0")),
                 ({"size": 0x20}, payload, self.literal_data),
                 ({"address": 0x800A0020}, payload, self.literal_data),
                 ({"inputs": "*unit.o(.rodata.unit_0)"}, payload, self.literal_data),
                 ({"inputs": "*other.o(.rodata)"}, payload, self.literal_data),
                 ({"inputs": "*unit.o(.rodata) *other.o(.rodata)"}, payload, self.literal_data),
                 (None, payload, self.literal_data),
                 ({}, payload, self.literal_data + ".data\n.word 0\n"),
                 ({}, payload, self.literal_data.replace(".section .rodata", '.section .rodata,"aw"'))]
        for script, data, tail in cases:
            with self.subTest(script=script, data=data, tail=tail), \
                    tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.metadata(root)
                if script is not None:
                    self.rodata_script(root, **script)
                candidate, reference = self.objects(root, neighbor=self.literal, tail=tail)
                self.assertIsNone(self.prove_rodata(root, candidate, reference,
                                                    self.literal_words, data + b"\xee" * 12))

    def test_own_rodata_relocation_forms_are_restricted(self):
        cases = [(".word .Lliteral\nnop\njr $ra\nnop", self.literal_data),
                 (self.table, self.table_data.replace(".Lcase1,", ".Lcase1+2,")),
                 (self.table, self.table_data.replace(".Lcase1,", ".Lcase1+0x40,")),
                 (self.table, self.table_data.replace(".Lcase1,", "D_800E8000,"))]
        for neighbor, tail in cases:
            with self.subTest(neighbor=neighbor, tail=tail), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                candidate, _ = self.objects(root, neighbor=neighbor, tail=tail)
                obj = Object32(candidate.read_bytes())
                _, section = linked_aliases.function(obj, self.symbol, 16)
                self.assertIsNotNone(linked_aliases.game_rodata(obj))
                self.assertIsNone(linked_aliases.game_definitions(
                    obj, {"func_15001000": 0x15001000}, section, 0x15001000))

    def test_reviewed_rodata_placement_is_read_only_for_one_whole_unit_section(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.assertIsNone(linked_aliases.game_rodata_placement(root, self.source))
            self.rodata_script(root)
            self.assertEqual((".game_rodata_unit", 0x800A0010, 0x10, 0x4),
                             linked_aliases.game_rodata_placement(root, self.source))
            self.assertIsNone(linked_aliases.game_rodata_placement(root, "src/game/other.c"))
            script = root / linked_aliases.GAME_RODATA_SCRIPT
            script.write_text(script.read_text() * 2)
            self.assertIsNone(linked_aliases.game_rodata_placement(root, self.source))
            self.rodata_script(root, address=0x800A0012)
            self.assertIsNone(linked_aliases.game_rodata_placement(root, self.source))

    def test_split_rodata_placements_require_every_reviewed_sub_pool(self):
        import split_game_rodata

        source = "src/game/game_unit.c"
        sections = (".game_rodata_unit_0 0x800A0010 (INFO) : SUBALIGN(4) { *game_unit.o(.rodata.unit_0) }\n"
                    ".game_rodata_unit_8 0x800A0040 (INFO) : SUBALIGN(4) { *game_unit.o(.rodata.unit_8) }\n")
        bases = ("__game_rodata_unit_0_base = ADDR(.game_rodata_unit_0);\n"
                 "__game_rodata_unit_8_base = ADDR(.game_rodata_unit_8) - 0x8;\n")
        sizes = ('ASSERT(SIZEOF(.game_rodata_unit_0) == 0x8, "first")\n'
                 'ASSERT(SIZEOF(.game_rodata_unit_8) == 0x4, "second")\n')
        expected = [(".rodata.unit_0", 0x800A0010, 8, 0), (".rodata.unit_8", 0x800A0040, 4, 8)]
        cases = [(sections + bases + sizes, 0x10, expected),
                 (sections + bases + sizes, 0x20, None),
                 (sections + sizes, 0x10, None),
                 (sections + bases.replace("- 0x8", "- 0x4") + sizes, 0x10, None),
                 (sections + bases + sizes.replace("== 0x4", "== 0x8"), 0x10, None),
                 (sections.replace("0x800A0040", "0x800A0042") + bases + sizes, 0x10, None),
                 (sections * 2 + bases + sizes, 0x10, None),
                 (sections + ".game_rodata_unit 0x800A0080 (INFO) : SUBALIGN(4) { *game_unit.o(.rodata) }\n"
                  + bases + sizes, 0x10, None)]
        layouts = {"game_unit": (0x10, [(0, 8), (8, 4, 0x10, 0x18)])}
        for script, extent, result in cases:
            with (self.subTest(script=script, extent=extent), tempfile.TemporaryDirectory() as temporary,
                  patch.dict(split_game_rodata.LAYOUTS, layouts)):
                root = Path(temporary)
                self.assertIsNone(linked_aliases.game_rodata_split_placements(root, source, extent))
                path = root / linked_aliases.GAME_RODATA_SCRIPT
                path.parent.mkdir(parents=True)
                path.write_text(script)
                self.assertEqual(result, linked_aliases.game_rodata_split_placements(root, source, extent))
                self.assertIsNone(linked_aliases.game_rodata_split_placements(root, "src/game/other.c", extent))

    def test_split_rodata_placements_reject_const_runs_out_of_order_or_overlapping(self):
        import split_game_rodata

        source = "src/game/game_unit.c"

        def script(first, second):
            return (f".game_rodata_unit_0 0x{first:08X} (INFO) : SUBALIGN(4) {{ *game_unit.o(.rodata.unit_0) }}\n"
                    f".game_rodata_unit_8 0x{second:08X} (INFO) : SUBALIGN(4) {{ *game_unit.o(.rodata.unit_8) }}\n"
                    "__game_rodata_unit_0_base = ADDR(.game_rodata_unit_0);\n"
                    "__game_rodata_unit_8_base = ADDR(.game_rodata_unit_8) - 0x8;\n"
                    'ASSERT(SIZEOF(.game_rodata_unit_0) == 0x8, "first")\n'
                    'ASSERT(SIZEOF(.game_rodata_unit_8) == 0x8, "second")\n')
        both_const = {"game_unit": (0x10, [(0, 8, 'const'), (8, 8, 'const')])}
        const_then_pool = {"game_unit": (0x10, [(0, 8, 'const'), (8, 8)])}
        cases = [(both_const, 0x800A0010, 0x800A0040, True),     # source order is ROM order
                 (both_const, 0x800A0040, 0x800A0010, False),    # the second table stands before the first
                 (both_const, 0x800A0010, 0x800A0014, False),    # the two pieces share four bytes
                 (const_then_pool, 0x800A0040, 0x800A0010, True),  # a literal pool may stand before a table
                 (const_then_pool, 0x800A0010, 0x800A0014, False)]
        for layouts, first, second, accepted in cases:
            with (self.subTest(first=first, second=second, layouts=layouts), tempfile.TemporaryDirectory() as temporary,
                  patch.dict(split_game_rodata.LAYOUTS, layouts)):
                root = Path(temporary)
                path = root / linked_aliases.GAME_RODATA_SCRIPT
                path.parent.mkdir(parents=True)
                path.write_text(script(first, second))
                result = linked_aliases.game_rodata_split_placements(root, source, 0x10)
                self.assertEqual(result is not None, accepted)

    def game_sources_by_stem(self):
        sources = list_integrated_sources.mapped_sources("us", overlay="game")
        by_stem = {Path(source).stem: source for source in sources}
        self.assertEqual(len(by_stem), len(sources))
        return by_stem

    def test_repository_split_rodata_placements_cover_each_layout(self):
        import split_game_rodata

        root = Path(__file__).resolve().parents[1]
        sources = self.game_sources_by_stem()
        for stem, (extent, ranges) in split_game_rodata.LAYOUTS.items():
            with self.subTest(stem=stem):
                placements = linked_aliases.game_rodata_split_placements(root, sources[stem], extent)
                self.assertEqual([(item[0], item[1]) for item in ranges],
                                 [(offset, size) for _, _, size, offset in placements])


    # The neighbor reads its unit's own .data, placed whole by a reviewed script.
    variable = "lui $at,%hi(.Lvalue)\nlw $v0,%lo(.Lvalue)($at)\njr $ra\nnop"
    variable_words = [0x3C01800A, 0x8C220010, 0x03E00008, 0]
    variable_data = ".data\n.align 4\n.Lvalue: .word 999, 0, 0, 0\n"

    def data_script(self, root, *, address=0x800A0010, inputs="*unit.o(.data)",
                    size=0x10, payload=0x4, append=False):
        lines = ["SECTIONS\n{\n",
                 f"    .game_rodata_unit_data 0x{address:08X} (INFO) : SUBALIGN(4)\n",
                 f"    {{\n        {inputs}\n    }}\n}}\n"]
        if size is not None:
            lines.append(f'ASSERT(SIZEOF(.game_rodata_unit_data) == 0x{size:X},\n       "unit .data extent changed")\n')
        if payload is not None:
            lines.append(f"__game_rodata_unit_data_payload_size = 0x{payload:X};\n")
        (root / "config/game").mkdir(parents=True, exist_ok=True)
        script = root / linked_aliases.GAME_RODATA_SCRIPT
        script.write_text((script.read_text() if append else "") + "".join(lines))

    def test_own_data_is_placed_at_reviewed_address_and_proven_against_rom(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.metadata(root)
            self.data_script(root)
            candidate, reference = self.objects(root, neighbor=self.variable, tail=self.variable_data)
            original = candidate.read_bytes()
            obj = Object32(original)
            data = linked_aliases.game_data(obj)
            self.assertIsNotNone(data)
            self.assertTrue(any(target[3] == data for _, target in obj.relocations.values()))
            pair = self.prove_rodata(root, candidate, reference, self.variable_words,
                                     struct.pack(">I", 999))
            self.assertIsNotNone(pair)
            self.assertEqual(pair[0].read_bytes(), pair[1].read_bytes())
            self.assertEqual(original, candidate.read_bytes())
            output = root / "build/us/linked-aliases" / self.symbol
            self.assertIn(".data 0x800A0010 : SUBALIGN(4) { *(.data) }",
                          (output / "candidate.ld").read_text())
            self.assertEqual((0x800A0010, struct.pack(">I", 999) + bytes(12)),
                             linked_aliases.linked_section(output / "candidate.elf", ".data"))

    def test_own_data_pointers_resolve_by_linker_and_rom_bytes(self):
        tail = ".data\n.align 4\n.Lvalue: .word func_15001000, D_800E8000+4, .Lvalue+8, 0\n"
        good = struct.pack(">IIII", 0x15001000, 0x800E8004, 0x800A0018, 0)
        wrong = struct.pack(">IIII", 0x15001000, 0x800E8000, 0x800A0018, 0)
        for data, expected in ((good, True), (wrong, False)):
            with self.subTest(expected=expected), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.metadata(root)
                self.data_script(root, payload=None)
                candidate, reference = self.objects(root, neighbor=self.variable, tail=tail)
                pair = self.prove_rodata(root, candidate, reference, self.variable_words, data)
                self.assertEqual(expected, pair is not None)

    def test_own_data_and_rodata_placements_are_both_proven(self):
        neighbor = "lui $at,%hi(.Lvalue)\nlw $v0,%lo(.Lvalue)($at)\nlui $at,%hi(.Lliteral)\njr $ra\nlwc1 $f0,%lo(.Lliteral)($at)\nnop\nnop\nnop"
        words = [0x3C01800A, 0x8C220020, 0x3C01800A, 0x03E00008, 0xC4200010, 0, 0, 0]
        for value, expected in ((999, True), (998, False)):
            with self.subTest(value=value), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                members = [{"symbol": f"func_{address:08X}", "source": self.source, "overlay": "game",
                            "regions": {"us": {"symbol": f"func_{address:08X}", "vram": hex(address),
                                                "size_bytes": size}}}
                           for address, size in ((0x15001000, 16), (self.start, 16), (0x15001020, 32))]
                unit = {"source": self.source, "functions": [member["symbol"] for member in members],
                        "boundary_evidence": {"us": {"reviewed": True}},
                        "regions": {"us": {"start": "0x1000", "end": "0x1040"}}}
                (root / "progress").mkdir(exist_ok=True)
                (root / "progress/functions.json").write_text(json.dumps({"functions": members}))
                (root / "progress/source_units.json").write_text(json.dumps({"source_units": [unit]}))
                self.rodata_script(root)
                self.data_script(root, address=0x800A0020, append=True)
                candidate, reference = self.objects(root, neighbor=neighbor,
                                                    tail=self.literal_data + self.variable_data)
                rom = bytes.fromhex("3DCCCCCD") + bytes(12) + struct.pack(">I", value)
                pair = self.prove_rodata(root, candidate, reference, words, rom)
                self.assertEqual(expected, pair is not None)

    def test_own_data_never_matches_unreviewed_or_differing_bytes(self):
        payload = struct.pack(">I", 999)
        cases = [({"payload": None}, payload, self.variable_data),  # Full 16 bytes differ.
                 ({}, struct.pack(">I", 998), self.variable_data),
                 ({}, payload, self.variable_data.replace("999, 0", "999, 1")),
                 ({"size": 0x20}, payload, self.variable_data),
                 ({"size": None}, payload, self.variable_data),
                 ({"address": 0x800A0020}, payload, self.variable_data),
                 ({"address": 0x800A0014}, payload, self.variable_data),
                 ({"inputs": "*unit.o(.data.unit_0)"}, payload, self.variable_data),
                 ({"inputs": "*other.o(.data)"}, payload, self.variable_data),
                 ({"inputs": "*unit.o(.data) *other.o(.data)"}, payload, self.variable_data),
                 (None, payload, self.variable_data),
                 ({}, payload, self.variable_data + ".bss\n.space 4\n"),
                 ({}, payload, self.variable_data + ".section .sdata\n.word 0\n")]
        for script, data, tail in cases:
            with self.subTest(script=script, data=data, tail=tail), \
                    tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.metadata(root)
                if script is not None:
                    self.data_script(root, **script)
                candidate, reference = self.objects(root, neighbor=self.variable, tail=tail)
                self.assertIsNone(self.prove_rodata(root, candidate, reference,
                                                    self.variable_words, data + b"\xee" * 12))

    def test_own_data_relocation_forms_are_restricted(self):
        cases = [(self.variable, ".data\n.align 4\n.Lvalue: .word unknown_name, 0, 0, 0\n"),
                 (self.variable, ".data\n.align 4\n.Lvalue: .word func_15001000+2, 0, 0, 0\n"),
                 (self.variable, ".data\n.align 4\n.Lvalue: .word func_15001000+0x40, 0, 0, 0\n"),
                 (self.variable, ".data\n.align 4\n.Lvalue: .word .Lvalue+0x10, 0, 0, 0\n"),
                 (".word .Lvalue\nnop\njr $ra\nnop", self.variable_data),
                 ("jal .Lvalue\nnop\njr $ra\nnop", self.variable_data)]
        for neighbor, tail in cases:
            with self.subTest(neighbor=neighbor, tail=tail), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                candidate, _ = self.objects(root, neighbor=neighbor, tail=tail)
                obj = Object32(candidate.read_bytes())
                _, section = linked_aliases.function(obj, self.symbol, 16)
                data = linked_aliases.game_data(obj)
                self.assertIsNotNone(data)
                self.assertIsNone(linked_aliases.game_definitions(
                    obj, {"func_15001000": 0x15001000}, section, 0x15001000, data=data))
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            candidate, _ = self.objects(root, neighbor=self.variable, tail=self.variable_data)
            obj = Object32(candidate.read_bytes())
            _, section = linked_aliases.function(obj, self.symbol, 16)
            addresses = {"func_15001000": 0x15001000}
            self.assertIsNotNone(linked_aliases.game_definitions(
                obj, addresses, section, 0x15001000, data=linked_aliases.game_data(obj)))
            # Without a reviewed placement initialized data stays unsupported.
            self.assertIsNone(linked_aliases.game_definitions(obj, addresses, section, 0x15001000))
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            tail = ".data\n.align 4\n.Lvalue: .word D_800E8000, 0, 0, 0\n"
            candidate, _ = self.objects(root, neighbor=self.variable, tail=tail)
            obj = Object32(candidate.read_bytes())
            _, section = linked_aliases.function(obj, self.symbol, 16)
            data = linked_aliases.game_data(obj)
            self.assertIsNotNone(linked_aliases.game_definitions(
                obj, addresses, section, 0x15001000, data=data))
            # Only whole-word R_MIPS_32 pointers may be stored in initialized data.
            for kind in (4, 5, 6):
                obj.relocations[(data, 0)] = (kind, obj.relocations[(data, 0)][1])
                self.assertIsNone(linked_aliases.game_definitions(
                    obj, addresses, section, 0x15001000, data=data))

    def test_reviewed_data_placement_is_one_asserted_whole_unit_section(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.assertIsNone(linked_aliases.game_data_placement(root, self.source))
            self.data_script(root)
            self.assertEqual((".game_rodata_unit_data", 0x800A0010, 0x10, 0x4),
                             linked_aliases.game_data_placement(root, self.source))
            self.assertIsNone(linked_aliases.game_data_placement(root, "src/game/other.c"))
            self.assertIsNone(linked_aliases.game_rodata_placement(root, self.source))
            self.data_script(root, payload=None)
            self.assertEqual((".game_rodata_unit_data", 0x800A0010, 0x10, None),
                             linked_aliases.game_data_placement(root, self.source))
            self.data_script(root, size=None)
            self.assertIsNone(linked_aliases.game_data_placement(root, self.source))
            self.data_script(root, address=0x800A0014)
            self.assertIsNone(linked_aliases.game_data_placement(root, self.source))
            self.data_script(root)
            script = root / linked_aliases.GAME_RODATA_SCRIPT
            script.write_text(script.read_text() * 2)
            self.assertIsNone(linked_aliases.game_data_placement(root, self.source))

    def test_repository_data_placements_are_all_readable(self):
        root = Path(__file__).resolve().parents[1]
        script = (root / linked_aliases.GAME_RODATA_SCRIPT).read_text()
        import re
        stems = re.findall(r"\*(\w+)\.o\(\.data\)", script)
        self.assertTrue(stems)
        sources = self.game_sources_by_stem()
        for stem in stems:
            with self.subTest(stem=stem):
                placement = linked_aliases.game_data_placement(root, sources[stem])
                self.assertIsNotNone(placement)
                self.assertFalse(placement[1] % 16 or placement[2] % 16)

    def test_own_rodata_opposite_a_bare_reference_literal_is_eligible_and_rom_proven(self):
        # The target itself reads the unit's literal pool; splat spelled the
        # reference address as a bare lui/lwc1 pair, so neither side names D_.
        payload = bytes.fromhex("3DCCCCCD")
        cases = [(0x10, {}, payload, True),
                 (0x14, {}, payload, False),                    # Reference reads another word.
                 (0x10, {"address": 0x800A0020}, payload, False),  # Pool reviewed elsewhere.
                 (0x10, {}, bytes.fromhex("3DCCCCCE"), False),  # ROM pool bytes differ.
                 (0x10, None, payload, False)]                  # No reviewed placement.
        # The reference word opposite the relocation need not be a load at all:
        # eligibility only attempts the proof, and the ROM bytes then refuse it.
        cases.append((None, {}, payload, False))
        for offset, script, data, expected in cases:
            raw_body = f"lui $at,0x800A\nlwc1 $f0,{offset or 0x10:#x}($at)\njr $ra\nnop"
            if offset is None:
                raw_body = "lui $at,0x800A\nori $at,$at,0x10\njr $ra\nnop"
            with self.subTest(offset=offset, script=script, data=data), \
                    tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.metadata(root)
                if script is not None:
                    self.rodata_script(root, **script)
                candidate, _ = self.objects(root, body=self.literal, tail=self.literal_data)
                reference = self.assemble(root, "raw", self.function(self.symbol, raw_body))
                current, raw = Object32(candidate.read_bytes()), Object32(reference.read_bytes())
                self.assertFalse(raw.relocations)
                # Only GAME opts in; the shared and MAIN gates stay closed.
                self.assertFalse(linked_aliases.address_alias_present(
                    current, raw, self.symbol, 16, literals=True))
                self.assertFalse(linked_aliases.main_eligible(candidate, reference, self.symbol, 16))
                self.assertTrue(linked_aliases.game_eligible(candidate, reference, self.symbol, 16))
                words = [0x3C01800A, 0xC4200000 | offset if offset else 0x34210010, 0x03E00008, 0]
                unit_words = [0x03E00008, 0, 0, 0, *words, 0x0D400400, 0, 0x03E00008, 0]
                rom_data = bytes(0x10) + data + bytes(12) + b"\xff" * 0x10
                with patch.object(rom_span, "game_data", return_value=(rom_data, 0x800A0000, "validated")):
                    pair = self.prove(root, candidate, reference, words=words, unit_words=unit_words)
                self.assertEqual(expected, pair is not None)
                if pair is not None:
                    self.assertEqual(pair[0].read_bytes(), pair[1].read_bytes())

    def test_own_rodata_bare_literal_is_proven_through_split_sub_pools(self):
        # The path func_150C8DB8 takes: the unit's .rodata is split into
        # reviewed sub-pools and the target reads the first one through a
        # bare reference pair. A second pool placed elsewhere must still hold
        # the ROM's bytes, and the literal must sit where the reference reads.
        import split_game_rodata

        payload = bytes.fromhex("3DCCCCCD")
        script = ("SECTIONS\n{\n"
                  "    .game_rodata_unit_0 0x800A0010 (INFO) : SUBALIGN(4) { *unit.o(.rodata.unit_0) }\n"
                  "    .game_rodata_unit_4 0x800A0040 (INFO) : SUBALIGN(4) { *unit.o(.rodata.unit_4) }\n"
                  "}\n"
                  "__game_rodata_unit_0_base = ADDR(.game_rodata_unit_0);\n"
                  "__game_rodata_unit_4_base = ADDR(.game_rodata_unit_4) - 0x4;\n"
                  'ASSERT(SIZEOF(.game_rodata_unit_0) == 0x4, "first")\n'
                  'ASSERT(SIZEOF(.game_rodata_unit_4) == 0xC, "second")\n')
        cases = [(0x10, script, payload, bytes(12), True),
                 (0x14, script, payload, bytes(12), False),             # Reference reads another word.
                 (0x10, script, bytes.fromhex("3DCCCCCE"), bytes(12), False),  # First pool differs.
                 (0x10, script, payload, b"\x01" + bytes(11), False),   # Second pool differs.
                 (0x10, script.replace("0x800A0010", "0x800A0020"), payload, bytes(12), False)]
        for offset, text, first, second, expected in cases:
            raw_body = f"lui $at,0x800A\nlwc1 $f0,{offset:#x}($at)\njr $ra\nnop"
            with (self.subTest(offset=offset, first=first, second=second, text=text),
                  tempfile.TemporaryDirectory() as temporary,
                  patch.dict(split_game_rodata.LAYOUTS, {"unit": (0x10, [(0, 4), (4, 0xC)])})):
                root = Path(temporary)
                self.metadata(root)
                (root / "config/game").mkdir(parents=True, exist_ok=True)
                (root / linked_aliases.GAME_RODATA_SCRIPT).write_text(text)
                candidate, _ = self.objects(root, body=self.literal, tail=self.literal_data)
                reference = self.assemble(root, "raw", self.function(self.symbol, raw_body))
                self.assertTrue(linked_aliases.game_eligible(candidate, reference, self.symbol, 16))
                words = [0x3C01800A, 0xC4200000 | offset, 0x03E00008, 0]
                unit_words = [0x03E00008, 0, 0, 0, *words, 0x0D400400, 0, 0x03E00008, 0]
                rom_data = bytearray(0x60)
                rom_data[0x10:0x14] = first
                rom_data[0x20:0x24] = first if "0x800A0020" in text else bytes(4)
                rom_data[0x40:0x4C] = second
                with patch.object(rom_span, "game_data",
                                  return_value=(bytes(rom_data), 0x800A0000, "validated")):
                    pair = self.prove(root, candidate, reference, words=words, unit_words=unit_words)
                self.assertEqual(expected, pair is not None)
                if pair is not None:
                    self.assertEqual(pair[0].read_bytes(), pair[1].read_bytes())

    def test_raw_literal_address_pair_is_proven_only_by_linked_unit_bytes(self):
        # Splat can spell a reference address as a bare lui/addiu literal pair.
        literal = "lui $v0,0x800F\naddiu $v0,$v0,-0x8000\njr $ra\nnop"
        for expression, expected in (("D_800E8000", True), ("D_800E7FFC+4", True),
                                     ("D_800E8004", False), ("D_800F8000", False)):
            with self.subTest(expression=expression), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.metadata(root)
                candidate, _ = self.objects(root, body=self.body(expression))
                reference = self.assemble(root, "raw", self.function(self.symbol, literal))
                current, raw = Object32(candidate.read_bytes()), Object32(reference.read_bytes())
                self.assertFalse(raw.relocations)
                self.assertFalse(linked_aliases.address_alias_present(current, raw, self.symbol, 16))
                self.assertTrue(linked_aliases.game_eligible(candidate, reference, self.symbol, 16))
                pair = self.prove(root, candidate, reference)
                self.assertEqual(expected, pair is not None)
                if pair is not None:
                    self.assertEqual(pair[0].read_bytes(), pair[1].read_bytes())

    def test_literal_eligibility_requires_a_data_address_relocation(self):
        literal = "lui $v0,0x800F\naddiu $v0,$v0,-0x8000\njr $ra\nnop"
        for body in (literal, "lui $v0,%hi(func_15001000)\naddiu $v0,$v0,%lo(func_15001000)\njr $ra\nnop"):
            with self.subTest(body=body), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.metadata(root)
                candidate, _ = self.objects(root, body=body)
                reference = self.assemble(root, "raw", self.function(self.symbol, literal))
                self.assertFalse(linked_aliases.game_eligible(candidate, reference, self.symbol, 16))

    callback = "lui $v0,%hi(func_15001000)\naddiu $v0,$v0,%lo(func_15001000)\njr $ra\nnop"

    def test_same_unit_callback_address_resolves_by_linker_and_rom_bytes(self):
        for low, expected in ((0x1000, True), (0x1004, False)):
            with self.subTest(low=low), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.metadata(root)
                candidate, reference = self.objects(root, neighbor=self.callback)
                obj = Object32(candidate.read_bytes())
                _, section = linked_aliases.function(obj, self.symbol, 16)
                kinds = sorted(kind for kind, target in obj.relocations.values()
                               if target[0] == "func_15001000")
                self.assertEqual([5, 6], kinds)
                addresses = {"func_15001000": 0x15001000}
                self.assertIsNotNone(linked_aliases.game_definitions(obj, addresses, section, 0x15001000))
                # The mixed main path keeps admitting only same-unit jal targets.
                self.assertIsNone(linked_aliases.definitions(
                    obj, text_addresses=addresses, text_section=section, text_base=0x15001000))
                unit_words = [0x03E00008, 0, 0, 0, *self.words, 0x3C021500, 0x24420000 | low,
                              0x03E00008, 0]
                pair = self.prove(root, candidate, reference, unit_words=unit_words)
                self.assertEqual(expected, pair is not None)
                if pair is not None:
                    self.assertNotIn("func_15001000 =", (root / "build/us/linked-aliases" / self.symbol
                                                         / "candidate.ld").read_text())

    def test_same_unit_callback_forms_are_restricted(self):
        neighbors = [self.callback.replace("func_15001000)", "func_15001000+4)"),
                     self.callback.replace("addiu $v0,$v0", "ori $v0,$v0"),
                     self.callback.replace("addiu $v0,$v0,%lo(func_15001000)",
                                           "lw $v0,%lo(func_15001000)($v0)"),
                     ".word func_15001000\nnop\njr $ra\nnop"]
        for neighbor in neighbors:
            with self.subTest(neighbor=neighbor), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.metadata(root)
                candidate, _ = self.objects(root, neighbor=neighbor)
                obj = Object32(candidate.read_bytes())
                _, section = linked_aliases.function(obj, self.symbol, 16)
                addresses = {"func_15001000": 0x15001000}
                self.assertIsNone(linked_aliases.game_definitions(obj, addresses, section, 0x15001000))
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.metadata(root)
            candidate, _ = self.objects(root, neighbor=self.callback)
            obj = Object32(candidate.read_bytes())
            _, section = linked_aliases.function(obj, self.symbol, 16)
            # An unregistered or misplaced callback target never resolves.
            self.assertIsNone(linked_aliases.game_definitions(obj, {}, section, 0x15001000))
            self.assertIsNone(linked_aliases.game_definitions(
                obj, {"func_15001000": 0x15001000}, section, 0x15001004))

    def test_terminal_padding_unit_with_callback_to_target_is_proven(self):
        prefix = "lui $v0,%hi(func_15001010)\naddiu $v0,$v0,%lo(func_15001010)\njr $ra\nnop"
        words = [0x03E00008, 0, 0, 0]
        for low, expected in ((0x1010, True), (0x1014, False)):
            with self.subTest(low=low), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                candidate, reference = self.padding_objects(root, prefix=prefix)
                unit_words = [0x3C021500, 0x24420000 | low, 0x03E00008, 0, *words]
                pair = self.prove(root, candidate, reference, words=words, unit_words=unit_words)
                self.assertEqual(expected, pair is not None)
                if pair is not None:
                    self.assertEqual(pair[0].read_bytes(), pair[1].read_bytes())

class GameComparisonWorkflowTests(unittest.TestCase):
    def test_real_fingerprints_cover_phase_executables_modules_and_proof_inputs(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            files = ["src/game/unit.c", "include/types.h", "src/game/local.h", "raw.s",
                     "asm/raw.s", "progress/functions.json", "progress/source_units.json",
                     "toolchain/tools.lock.json", "Dockerfile", "Makefile", "config/roms.json",
                     "config/overlays.json", "config/reference/us.yaml",
                     "config/game/us.yaml", "config/symbols/game-us.txt", "config/relocs/us.txt",
                     "scripts/compile_c.py", "rom.z64", "installed/ido/cc", "installed/ido/uopt",
                     "installed/asm/build.py", "installed/asm/prelude.inc", "installed/asm/helper.py",
                     "installed/bin/as"]
            for name in files:
                path = root / name
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_text("input\n")
            (root / "config/profiles/us/assets").mkdir(parents=True)
            (root / "config/profiles/us.yaml").write_text(
                'segments:\n  - type: group\n    subsegments: {include: us/assets/bank17.yaml}\n')
            (root / "config/profiles/us/assets/bank17.yaml").write_text('- [0, bin, audio/test]\n')
            (root / "src/game/unit.c").write_text('#pragma GLOBAL_ASM("asm/raw.s")\n')
            (root / "config/rzip_layouts.json").write_text(json.dumps({"profiles": {"us": {"default_rom": "rom.z64"}}}))
            with patch.object(diff, "ROOT", root), \
                    patch.object(diff.compile_c, "IDO_CC", root / "installed/ido/cc"), \
                    patch.object(diff.compile_c, "ASM_PROCESSOR", root / "installed/asm/build.py"), \
                    patch.object(diff.compile_c, "ASM_PROCESSOR_PRELUDE", root / "installed/asm/prelude.inc"), \
                    patch.object(diff.shutil, "which", return_value=str(root / "installed/bin/as")):
                fingerprint = lambda: diff.game_comparison_inputs("src/game/unit.c", root / "raw.s")
                for name in files:
                    with self.subTest(input=name):
                        before = fingerprint()
                        path = root / name
                        original = path.read_bytes()
                        path.write_bytes(original + b"# changed\n")
                        self.assertNotEqual(before, fingerprint())
                        path.write_bytes(original)
                before = fingerprint()
                for name in ('config/profiles/eu.yaml', 'config/profiles/us.yaml',
                             'config/profiles/us/assets/bank17.yaml',
                             'config/profiles/us/assets/unused.yaml'):
                    (root / name).write_text('unrelated change\n')
                    self.assertEqual(before, fingerprint())
                    (root / name).unlink()
                    self.assertEqual(before, fingerprint())
                with patch.object(diff.compile_c, "compiler_flags", return_value=["different"]):
                    self.assertNotEqual(before, fingerprint())
                with patch.object(diff.shutil, "which", return_value=None):
                    with self.assertRaisesRegex(ValueError, "requires"):
                        fingerprint()

    def wrapper(self, root, *, before=None, after=None, deferred=False, proof=None, compile_hook=None):
        source = root / "src/game/unit.c"
        source.parent.mkdir(parents=True)
        body = "void func_15001010(void) {}\n"
        if deferred:
            body = (f"#if 0 /* {project_state.DEFERRED_CANDIDATE_TAG} func_15001010 CURRENT (10) */\n" + body
                    + f"#endif /* {project_state.DEFERRED_CANDIDATE_TAG} func_15001010 */\n"
                    + project_state.global_asm_pragma("src/game/unit.c", "func_15001010") + "\n")
        source.write_text(body)
        with ExitStack() as stack:
            stack.enter_context(patch.object(diff, "ROOT", root))
            stack.enter_context(patch.object(linked_aliases, "game_eligible", return_value=True))
            stack.enter_context(patch.object(linked_aliases, "game_context"))
            materialize = stack.enter_context(patch.object(diff.prepare_nonmatching_asm, "materialize"))
            stack.enter_context(patch.object(diff, "game_comparison_inputs", side_effect=[before or {}, after or {}]))
            command = stack.enter_context(patch.object(diff.compile_c, "compile_command", return_value=["compiler"]))
            run = stack.enter_context(patch.object(diff.subprocess, "run", side_effect=compile_hook))
            reference = stack.enter_context(patch.object(diff, "reference_object", return_value=Path("fresh.o")))
            prepare = stack.enter_context(patch.object(linked_aliases, "prepare_game", return_value=proof))
            result = diff.prepare_game_comparison(source, Path("focused.o"), Path("stale.o"),
                                                 Path("raw.s"), "func_15001010", 0x15001010, 16,
                                                 deferred_symbol="func_15001010" if deferred else None)
            materialize.assert_called_once_with("us", "src/game/unit.c")
            reference.assert_called_once_with("us", "func_15001010", game_reference=True,
                                               assembly=Path("raw.s"), force=True)
            self.assertEqual(Path("fresh.o"), prepare.call_args.args[3])
            self.assertIn("linked-aliases/func_15001010/source.c", str(command.call_args.args[1]))
            run.assert_called_once_with(["compiler"], cwd=root, check=True)
            return result

    def test_active_and_deferred_paths_compile_complete_fresh_context(self):
        for deferred in (False, True):
            with self.subTest(deferred=deferred), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.assertEqual((Path("proved.o"), Path("raw.o")), self.wrapper(
                    root, deferred=deferred, proof=(Path("proved.o"), Path("raw.o"))))
                self.assertNotIn("GLOBAL_ASM", (root / "build/us/linked-aliases/func_15001010/source.c").read_text())

    def test_every_stale_input_class_is_rejected_after_compilation(self):
        for key in ("source", "header", "raw_neighbor", "inventory", "mapping", "settings", "compiler", "ROM"):
            with self.subTest(input=key), tempfile.TemporaryDirectory() as temporary:
                with self.assertRaisesRegex(ValueError, "inputs changed"):
                    self.wrapper(Path(temporary), before={key: "old"}, after={key: "new"},
                                 proof=(Path("proved.o"), Path("raw.o")))

    def test_stale_compilation_cache_is_removed_before_fresh_compile(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            old = root / "build/us/linked-aliases/func_15001010/mixed.o"
            old.parent.mkdir(parents=True)
            old.write_bytes(b"stale")
            self.wrapper(root, compile_hook=lambda *args, **kwargs: self.assertFalse(old.exists()))

    def test_watch_and_strict_rejection_never_fall_through_to_legacy(self):
        for watch, proof in ((False, None), (True, None), (False, (Path("proved.o"), Path("raw-proved.o")))):
            with self.subTest(watch=watch, proof=proof), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                source, reference = root / "unit.c", root / "raw.o"
                source.write_text("void func_15001010(void) {}\n")
                reference.write_bytes(b"raw")
                (root / "progress").mkdir()
                (root / "progress/functions.json").write_text(json.dumps({"functions": [
                    {"regions": {"us": {"symbol": "func_15001010", "vram": "0x15001010"}}}]}))
                with ExitStack() as stack:
                    stack.enter_context(patch.object(diff, "ROOT", root))
                    stack.enter_context(patch.object(sys, "argv", ["diff.py", "us", "func_15001010", "--game"]
                                                       + (["--watch"] if watch else ["--require-match"])))
                    for name, value in (("find_work_item", (source, "func_15001010")),
                                        ("ensure_reference_function", Path("raw.s")),
                                        ("expected_function_size", 16), ("require_c_implementation", None),
                                        ("compile_candidate", Path("original.o")), ("reference_object", reference),
                                        ("write_settings", root), ("asm_diff_command", ["differ"]),
                                        ("run_asm_diff", 0)):
                        stack.enter_context(patch.object(diff, name, return_value=value))
                    stack.enter_context(patch.object(linked_aliases, "game_unit_registered", return_value=True))
                    strict = stack.enter_context(patch.object(diff, "prepare_game_comparison", return_value=proof))
                    storage = stack.enter_context(patch.object(linked_aliases, "require_storage_proof"))
                    legacy = stack.enter_context(patch.object(linked_aliases, "prepare"))
                    table = stack.enter_context(patch.object(diff.candidate_tables, "verify_candidate"))
                    def required(candidate, raw, *args, **kwargs):
                        self.assertEqual(proof[0] if proof else Path("original.o"), candidate)
                        kwargs["table_check"]()
                        return 1
                    stack.enter_context(patch.object(diff, "run_required_asm_diff", side_effect=required))
                    self.assertEqual(0 if watch else 1, diff.main())
                    legacy.assert_not_called()
                    if watch:
                        strict.assert_not_called()
                    else:
                        strict.assert_called_once()
                        table.assert_called_once_with(Path("original.o"), "func_15001010", Path("raw.s"), 16)
                        # Only a symbolic comparison needs the check for unproven statics.
                        if proof is None:
                            storage.assert_called_once_with(Path("original.o"), "func_15001010")
                        else:
                            storage.assert_not_called()


    def test_short_interior_extent_limits_every_focused_diff_mode(self):
        modes = {"--require-match": "run_required_asm_diff", "--diagnose": "run_diagnose_diff",
                 "--score-only": "run_score_only_diff"}
        for flag, runner in modes.items():
            with self.subTest(flag=flag), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                source, reference = root / "unit.c", root / "raw.o"
                source.write_text("void func_15001010(void) {}\n")
                reference.write_bytes(b"raw")
                (root / "progress").mkdir()
                (root / "progress/functions.json").write_text(json.dumps({"functions": [
                    {"symbol": "func_15001010",
                     "regions": {"us": {"symbol": "func_15001010", "vram": "0x15001010"}}}]}))
                with ExitStack() as stack:
                    stack.enter_context(patch.object(diff, "ROOT", root))
                    stack.enter_context(patch.object(sys, "argv", ["diff.py", "us", "func_15001010",
                                                                   "--game", flag]))
                    for name, value in (("find_work_item", (source, "func_15001010")),
                                        ("ensure_reference_function", Path("raw.s")),
                                        ("expected_function_size", 16), ("require_c_implementation", None),
                                        ("compile_candidate", Path("focused.o")), ("reference_object", reference),
                                        ("write_settings", root)):
                        stack.enter_context(patch.object(diff, name, return_value=value))
                    stack.enter_context(patch.object(linked_aliases, "game_unit_registered", return_value=True))
                    stack.enter_context(patch.object(
                        diff, "prepare_game_comparison",
                        side_effect=linked_aliases.ShortInteriorExtent("func_15001010", 8)))
                    run = stack.enter_context(patch.object(diff, runner, return_value=1))
                    self.assertEqual(1, diff.main())
                    self.assertEqual(Path("focused.o"), run.call_args.args[0])
                    self.assertEqual(8, run.call_args.kwargs["candidate_extent"])


@unittest.skipUnless(os.environ.get("CONKER_ROM_TESTS") == "1" and diff.compile_c.IDO_CC.is_file(),
                     "opt-in integration tests require the pinned toolchain and reviewed US ROM")
class RegisteredGameComparisonTests(unittest.TestCase):
    # A name that states no address resolves through config/symbols/game-us.txt
    # and a renamed member is placed by the inventory, so these cases hold in
    # units with and without such names. The first five padding functions and
    # func_15172C50 sit in units that call or read reviewed names, or have
    # renamed members; the others in units where every name states an address.
    no_proof = ("no linked proof: check that every name the unit refers to is recorded once in "
                "config/symbols/game-us.txt, at the address the inventory registers for a member")

    def test_real_terminal_padding_spans_pass_strict_gate_without_source_changes(self):
        root = diff.ROOT
        inventory = (root / "progress/functions.json").read_bytes()
        for identifier in ("func_1507EB4C", "func_15141928", "func_1515D130", "func_151898C0", "func_1519EF04",
                           "func_150440A0", "func_150F9950", "func_150FE7D4", "func_15104634", "func_1509E8A0"):
            with self.subTest(identifier=identifier):
                source, symbol, _ = diff.find_work_item_by_id(identifier, "us")
                original = source.read_bytes()
                output = root / "build/us/linked-aliases" / symbol
                # An earlier run's proof must not stand in for one declined now.
                for name in ("candidate.bin", "candidate.o", "reference.o"):
                    (output / name).unlink(missing_ok=True)
                result = subprocess.run([sys.executable, "scripts/diff.py", "us", symbol,
                                         "--game", "--require-match"], cwd=root,
                                        capture_output=True, text=True)
                self.assertEqual(0, result.returncode, result.stdout + result.stderr)
                self.assertIn("CURRENT (0)", result.stdout)
                self.assertTrue((output / "candidate.bin").is_file(), self.no_proof)
                size = diff.expected_function_size("us", symbol)
                _, _, _, _, start, extent, _ = linked_aliases.game_context(
                    root, source.relative_to(root).as_posix(), symbol, int(identifier[-8:], 16), size)
                code, base, _ = rom_span.game_code(root)
                self.assertEqual(code[start-base:start-base+extent], (output / "candidate.bin").read_bytes())
                for name in ("candidate.o", "reference.o"):
                    obj = Object32((output / name).read_bytes())
                    origin, section = linked_aliases.function(obj, symbol, size)
                    self.assertEqual(size, len(obj.section(section)) - origin)
                self.assertEqual(original, source.read_bytes())
        self.assertEqual(inventory, (root / "progress/functions.json").read_bytes())

    def test_real_renamed_targets_pass_strict_gate_by_work_item_id(self):
        # The target itself carries a reviewed name: level_the_windmill_camera_init
        # needs the proof for terminal padding, level_w1_poo_boss_init for an alias.
        root = diff.ROOT
        inventory = json.loads((root / "progress/functions.json").read_text())["functions"]
        for identifier in ("func_15005AF0", "func_150102D0"):
            with self.subTest(identifier=identifier):
                source, symbol, game = diff.find_work_item_by_id(identifier, "us")
                self.assertTrue(game)
                self.assertFalse(linked_aliases.states_address(symbol),
                                 "the member states its address again: this case needs another renamed member")
                start = int(next(entry for entry in inventory
                                 if entry["symbol"] == identifier)["regions"]["us"]["vram"], 16)
                output = root / "build/us/linked-aliases" / symbol
                for name in ("candidate.bin", "candidate.o", "reference.o"):
                    (output / name).unlink(missing_ok=True)
                result = subprocess.run([sys.executable, "scripts/diff.py", "us", identifier,
                                         "--auto-overlay", "--require-match"], cwd=root,
                                        capture_output=True, text=True)
                self.assertEqual(0, result.returncode, result.stdout + result.stderr)
                self.assertIn("CURRENT (0)", result.stdout)
                self.assertTrue((output / "candidate.bin").is_file(), self.no_proof)
                size = diff.expected_function_size("us", symbol)
                _, _, _, _, unit_start, extent, _ = linked_aliases.game_context(
                    root, source.relative_to(root).as_posix(), symbol, start, size)
                code, base, _ = rom_span.game_code(root)
                self.assertEqual(code[unit_start-base:unit_start-base+extent], (output / "candidate.bin").read_bytes())
                spans = []
                for name in ("candidate.o", "reference.o"):
                    obj = Object32((output / name).read_bytes())
                    origin, section = linked_aliases.function(obj, symbol, size)
                    spans.append(obj.section(section)[origin:origin + size])
                self.assertEqual(code[start-base:start-base+size], spans[0])
                self.assertEqual(spans[0], spans[1])

    def test_real_preceding_unit_cannot_claim_the_initializer_interval(self):
        root = diff.ROOT
        source_path, symbol, _ = diff.find_work_item_by_id("func_15172C50", "us")
        source = source_path.relative_to(root).as_posix()
        functions = json.loads((root / "progress/functions.json").read_text())
        units = json.loads((root / "progress/source_units.json").read_text())
        previous = next(unit for unit in units["source_units"] if unit["functions"][-1] == "func_15172B20")
        self.assertEqual("0x172C50", previous["regions"]["us"]["end"])
        final_member = next(entry for entry in functions["functions"] if entry["symbol"] == previous["functions"][-1])
        final_member["regions"]["us"].pop("size_bytes", None)
        with tempfile.TemporaryDirectory() as temporary:
            fixture = Path(temporary)
            (fixture / "progress").mkdir()
            (fixture / "progress/functions.json").write_text(json.dumps(functions))
            path = fixture / "progress/source_units.json"
            path.write_text(json.dumps(units))
            linked_aliases.game_context(fixture, source, symbol, 0x15172C50, 88)
            for end in ("0x172C60", "0x172F70", "0x172F80"):
                with self.subTest(foreign_end=end):
                    previous["regions"]["us"]["end"] = end
                    path.write_text(json.dumps(units))
                    with self.assertRaisesRegex(ValueError, "overlaps another registered GAME source unit"):
                        linked_aliases.game_context(fixture, source, symbol, 0x15172C50, 88)

    def test_active_real_initializer_with_materialized_raw_neighbor(self):
        # Its unit reads gActors and gLevel, which only the reviewed file resolves.
        self.materialized_raw_neighbor(
            "func_15172C50", "func_15172CA8",
            "542153dd45050da6c8db54294eb8474bec9201ccf47014fe0f383c143b359d96", (88, 800, 16))

    def test_active_real_initializer_with_renamed_raw_neighbor(self):
        # The neighbor's C name is options_reset_invalid: only its work item and
        # its raw assembly file still state the address.
        self.materialized_raw_neighbor(
            "func_151DD970", "func_151DD9E4",
            "929743bdc88074f03ccfb3da7921024a45eaf2cd8b9fda55ccd5446a4d36733e", (116, 560, 16))

    def materialized_raw_neighbor(self, identifier, neighbor, unit_digest, layout):
        """Compare a work item while the work item neighbor stands as raw assembly."""
        root = diff.ROOT
        _, neighbor_symbol, _ = diff.find_work_item_by_id(neighbor, "us")
        source, symbol, _ = diff.find_work_item_by_id(identifier, "us")
        relative = source.relative_to(root)
        original = source.read_bytes()
        content = source.read_text()
        if diff.work_item_is_deferred(identifier):
            content = diff.activate_deferred_candidate(content, source, identifier)
        start, end = project_state.c_function_span(content, neighbor_symbol)
        content = content[:start] + project_state.global_asm_pragma(relative.as_posix(), neighbor) + "\n" + content[end:]
        with tempfile.TemporaryDirectory(dir=root / "build") as temporary:
            fixture = Path(temporary)
            for directory in ("scripts", "progress", "src", "config"):
                shutil.copytree(root / directory, fixture / directory)
            for directory in ("include", "reference", "roms", "toolchain", "docs", "lib"):
                (fixture / directory).symlink_to(root / directory, target_is_directory=True)
            for name in ("Dockerfile", "Makefile"):
                shutil.copy2(root / name, fixture / name)
            (fixture / relative).write_text(content)
            inventory_path = fixture / "progress/functions.json"
            inventory = json.loads(inventory_path.read_text())
            for entry in inventory["functions"]:
                if entry["symbol"] in (identifier, neighbor):
                    entry.pop("deferred", None)
                    entry["regions"]["us"]["state"] = "raw_asm"
            inventory_path.write_text(json.dumps(inventory))
            units_path = fixture / "progress/source_units.json"
            units = json.loads(units_path.read_text())
            unit = next(unit for unit in units["source_units"] if unit["source"] == relative.as_posix())
            unit["integration"] = "mixed"
            members = [entry for entry in inventory["functions"] if entry["symbol"] in unit["functions"]]
            unit["regions"]["us"]["state"] = project_state.source_unit_work_state(members)
            self.assertEqual("in_progress", unit["regions"]["us"]["state"])
            units_path.write_text(json.dumps(units))
            result = subprocess.run([sys.executable, "scripts/diff.py", "us", identifier, "--auto-overlay", "--require-match"],
                                    cwd=fixture, capture_output=True, text=True)
            self.assertEqual(0, result.returncode, result.stdout + result.stderr)
            self.assertIn("CURRENT (0)", result.stdout)
            output = fixture / "build/us/linked-aliases" / symbol
            self.assertIn("GLOBAL_ASM", (output / "source.c").read_text())
            self.assertTrue((output / "candidate.bin").is_file(), self.no_proof)
            self.assertEqual(unit_digest, hashlib.sha256((output / "candidate.bin").read_bytes()).hexdigest())
            symbols, extent, alignment = layout_check.archived_object_layout((output / "mixed.o").read_bytes())
            self.assertEqual(layout, (symbols[neighbor_symbol], extent, alignment))
        self.assertEqual(original, source.read_bytes())

    def test_real_88_byte_initializer_with_address_aliases(self):
        # gLevelEntrances+0x10 against D_800DD2D0; two neighbors read gActors and gLevel.
        self.real_initializer(
            "func_15172C50", 88, "276590b6fd1af72abb45e1b76d352b988397165f8e9a5e69598a41a213e8465a",
            800, "542153dd45050da6c8db54294eb8474bec9201ccf47014fe0f383c143b359d96")
        _, symbol, _ = diff.find_work_item_by_id("func_15172C50", "us")
        script = (diff.ROOT / "build/us/linked-aliases" / symbol / "candidate.ld").read_text()
        reviewed = linked_aliases.reviewed_names(diff.ROOT, "game").addresses
        named = {name: int(address, 16) for name, address in re.findall(r"^(\w+) = (0x[0-9A-F]{8});$", script, re.M)
                 if not linked_aliases.states_address(name)}
        self.assertTrue(named, "the unit refers to no reviewed name any more: this case needs another unit")
        self.assertEqual({name: reviewed[name] for name in named}, named)

    def test_real_116_byte_initializer_with_address_aliases(self):
        self.real_initializer(
            "func_151DD970", 116, "b15d7d7e36e1b9b865561c353dcfb4f0abe54fb80a8e7b369a7809a0da53c5b8",
            560, "929743bdc88074f03ccfb3da7921024a45eaf2cd8b9fda55ccd5446a4d36733e")

    def real_initializer(self, identifier, span, span_digest, unit_size, unit_digest):
        source, symbol, _ = diff.find_work_item_by_id(identifier, "us")
        original = source.read_bytes()
        inventory = (diff.ROOT / "progress/functions.json").read_bytes()
        assembly = diff.ensure_reference_function("us", symbol, game_reference=True)
        reference = diff.reference_object("us", symbol, game_reference=True, assembly=assembly)
        deferred = identifier if diff.work_item_is_deferred(identifier) else None
        candidate = diff.compile_candidate("us", source, deferred_symbol=deferred)
        size = diff.expected_function_size("us", symbol)
        pair = diff.prepare_game_comparison(source, candidate, reference, assembly, symbol,
                                            int(identifier[-8:], 16), size, deferred_symbol=deferred)
        self.assertIsNotNone(pair, self.no_proof)
        self.assertEqual(span, size)
        obj = Object32(pair[0].read_bytes())
        _, section = linked_aliases.function(obj, symbol, span)
        self.assertEqual(span_digest, hashlib.sha256(obj.section(section)).hexdigest())
        unit = diff.ROOT / "build/us/linked-aliases" / symbol / "candidate.bin"
        self.assertEqual(unit_size, unit.stat().st_size)
        self.assertEqual(unit_digest, hashlib.sha256(unit.read_bytes()).hexdigest())
        self.assertEqual(original, source.read_bytes())
        self.assertEqual(inventory, (diff.ROOT / "progress/functions.json").read_bytes())
