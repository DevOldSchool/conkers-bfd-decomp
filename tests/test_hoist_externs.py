from __future__ import annotations

from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
TOOLS = ROOT / "tools/rules"
FIXTURES = ROOT / "tests/fixtures/hoist"
CC = shutil.which("cc") or shutil.which("gcc")


@unittest.skipUnless(CC, "requires a host C compiler")
class HoistExternsTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tempdir = tempfile.TemporaryDirectory()
        cls.bin = Path(cls.tempdir.name) / "bin"
        cls.bin.mkdir()
        for tool in ("rules_check", "hoist_externs"):
            subprocess.run(
                [CC, "-std=c99", "-D_POSIX_C_SOURCE=200809L", "-O2", "-Wall", "-Werror",
                 "-o", str(cls.bin / tool), str(TOOLS / f"{tool}.c")],
                check=True,
            )

    @classmethod
    def tearDownClass(cls):
        cls.tempdir.cleanup()

    def setUp(self):
        self.work = Path(tempfile.mkdtemp(dir=self.tempdir.name))
        shutil.copytree(FIXTURES / "include", self.work / "include")
        shutil.copytree(FIXTURES / "src", self.work / "src")

    def hoist(self, *args: str) -> str:
        listing = subprocess.run(
            [str(self.bin / "rules_check"), "--list-globals"],
            cwd=self.work, capture_output=True, text=True, check=True,
        ).stdout
        (self.work / "globals.tsv").write_text(listing)
        return subprocess.run(
            [str(self.bin / "hoist_externs"), *args, "globals.tsv"],
            cwd=self.work, capture_output=True, text=True, check=True,
        ).stdout

    def read(self, path: str) -> str:
        return (self.work / path).read_text()

    def test_dry_run_changes_nothing(self):
        report = self.hoist()
        self.assertIn("dry run: 5 globals declared in include/globals.h", report)
        self.assertFalse((self.work / "include/globals.h").exists())
        self.assertEqual(self.read("src/first.c"), (FIXTURES / "src/first.c").read_text())

    def test_apply_moves_agreeing_globals(self):
        report = self.hoist("--apply")
        self.assertIn("applied: 5 globals declared in include/globals.h", report)
        header = self.read("include/globals.h")
        for line in ("extern s32 D_80000010;", "extern f32 D_80000020[];",
                     "extern s32 (*D_80000070)(s32);", "extern s32 D_80000080;"):
            self.assertIn(line, header)
        # a unit-private type, type conflicts and a macro alias stay local
        for name in ("D_80000040", "D_80000050", "D_80000090", "D_800000A0", "gAlias"):
            self.assertNotIn(name, header)

    def test_bounds_agree_and_header_takes_the_bound(self):
        self.hoist("--apply")
        self.assertIn("extern Shared D_80000060[4];", self.read("include/globals.h"))
        self.assertNotIn("D_80000060", self.read("src/second.c").split("f32 Second_Read")[0])

    def test_units_are_rewritten(self):
        self.hoist("--apply")
        first = self.read("src/first.c")
        self.assertIn('#include "types.h"\n#include "globals.h"\n', first)
        self.assertNotIn("extern s32 D_80000010;", first)
        # a block-scope declaration opens a -g3 scope, so it stays; the header declares the global too
        self.assertIn("s32 First_Read(void) {\n    extern s32 D_80000080;\n\n    return", first)
        # the multi-name line keeps only the global that stays
        self.assertIn("extern f32 D_80000090;", first)
        self.assertNotIn("D_80000020", first)
        for kept in ("extern Local D_80000040;", "extern u8 D_80000050;", "extern u8 gAlias;"):
            self.assertIn(kept, first)
        second = self.read("src/second.c")
        self.assertIn("extern s8 D_80000050;", second)
        self.assertIn("extern s32 D_80000090;", second)
        self.assertNotIn("extern s32 D_80000080;", second)

    def test_storage_units_are_hoisted(self):
        report = self.hoist("--apply")
        self.assertIn("left alone: 0 units marked", report)
        storage = self.read("src/storage.c")
        self.assertIn('#include "globals.h"\n', storage)
        self.assertNotIn("extern s32 D_80000010;", storage)
        self.assertIn("static s32 sCounter;", storage)

    def test_marked_units_are_left_alone(self):
        source = self.read("src/storage.c").replace(
            "extern s32 D_80000010;", "/* hoist-externs: leave, the header moves sCounter */\nextern s32 D_80000010;")
        (self.work / "src/storage.c").write_text(source)
        report = self.hoist("--apply")
        self.assertIn("left alone: 1 units marked `hoist-externs: leave`", report)
        self.assertEqual(self.read("src/storage.c"), source)
        self.assertIn("extern s32 D_80000010;", self.read("include/globals.h"))

    def test_second_run_is_a_no_op(self):
        self.hoist("--apply")
        first = self.read("src/first.c")
        header = self.read("include/globals.h")
        report = self.hoist("--apply")
        self.assertIn("0 declarations removed from 0 units", report)
        self.assertEqual(self.read("src/first.c"), first)
        self.assertEqual(self.read("include/globals.h"), header)

    def test_checker_sees_fewer_r2_findings(self):
        def r2_findings() -> list[str]:
            out = subprocess.run(
                [str(self.bin / "rules_check"), "--findings"],
                cwd=self.work, capture_output=True, text=True, check=True,
            ).stdout
            return [line for line in out.splitlines() if " R2 [match] " in line]

        before = r2_findings()
        self.hoist("--apply")
        after = r2_findings()
        self.assertLess(len(after), len(before))
        moved = [line for line in after if "D_80000010" in line]
        self.assertEqual(moved, [])

    def unify(self, *args: str) -> list[list[str]]:
        self.hoist()                                    # writes globals.tsv only
        out = subprocess.run(
            [str(self.bin / "hoist_externs"), "--unify", *args, "globals.tsv"],
            cwd=self.work, capture_output=True, text=True, check=True,
        ).stdout
        return [line.split("\t") for line in out.splitlines()]

    def test_unify_plans_one_declaration_per_conflict(self):
        rows = self.unify()
        retyped = {(row[1], row[2]): row[4] for row in rows if row[0] == "U"}
        # equal rank and equal use: the first variant seen wins
        self.assertEqual(retyped[("src/second.c", "D_80000050")], "u8 D_80000050")
        self.assertEqual(retyped[("src/second.c", "D_80000090")], "f32 D_80000090")
        self.assertEqual(self.read("src/second.c"), (FIXTURES / "src/second.c").read_text())   # dry run

    def test_unify_choice_picks_the_next_candidate(self):
        rows = self.unify("--choice", "1")
        retyped = {(row[1], row[2]): row[4] for row in rows if row[0] == "U"}
        self.assertEqual(retyped[("src/first.c", "D_80000050")], "s8 D_80000050")

    def test_unify_never_drops_information(self):
        second = self.work / "src/second.c"
        second.write_text(second.read_text().replace("extern s8 D_80000050;", "extern Shared D_80000050;"))
        # the named type is the only candidate that keeps every declaration's information
        rows = self.unify()
        retyped = {(row[1], row[2]): row[4] for row in rows if row[0] == "U"}
        self.assertEqual(retyped[("src/first.c", "D_80000050")], "Shared D_80000050")
        self.assertNotIn(("src/second.c", "D_80000050"), retyped)
        rows = self.unify("--choice", "1")
        self.assertIn(["S", "D_80000050", "no candidate left"], rows)

    def test_unify_apply_rewrites_minority_units(self):
        (self.work / "only.txt").write_text("D_80000050\t1\n")
        self.unify("--apply", "--only", "only.txt")
        self.assertIn("extern s8 D_80000050;", self.read("src/first.c"))
        self.assertIn("extern f32 D_80000020[], D_80000090;", self.read("src/first.c"))   # untouched line
        report = self.hoist("--apply")
        self.assertIn("applied: 6 globals declared", report)
        self.assertIn("extern s8 D_80000050;", self.read("include/globals.h"))

    def listing(self) -> list[list[str]]:
        out = subprocess.run(
            [str(self.bin / "rules_check"), "--list-globals"],
            cwd=self.work, capture_output=True, text=True, check=True,
        ).stdout
        return [line.split("\t") for line in out.splitlines()]

    def hoist_fails(self, *args: str) -> str:
        listing = subprocess.run(
            [str(self.bin / "rules_check"), "--list-globals"],
            cwd=self.work, capture_output=True, text=True, check=True,
        ).stdout
        (self.work / "globals.tsv").write_text(listing)
        result = subprocess.run(
            [str(self.bin / "hoist_externs"), *args, "globals.tsv"],
            cwd=self.work, capture_output=True, text=True,
        )
        self.assertNotEqual(result.returncode, 0)
        return result.stderr

    def test_hand_written_header_content_is_kept(self):
        self.hoist("--apply")
        header = self.work / "include/globals.h"
        begin = "/* BEGIN hoist-externs generated section"
        text = header.read_text()
        self.assertIn(begin, text)
        hand = '#include "audio.h"\nextern AudioState D_800F0000;\nextern s32 D_80000010;\n\n'
        header.write_text(text.replace(begin, hand + begin, 1))
        report = self.hoist("--apply")
        text = header.read_text()
        self.assertIn(hand, text)                      # kept as written
        self.assertEqual(text.count("D_80000010"), 1)  # a hand-written global is not generated again
        self.assertIn("applied: 6 globals declared", report)
        self.assertEqual(self.hoist("--apply"), report)
        self.assertEqual(header.read_text(), text)

    def test_types_of_a_header_the_target_includes_are_known(self):
        (self.work / "include/objects.h").write_text("typedef struct Shelf { s32 count; } Shelf;\n")
        (self.work / "include/unused.h").write_text("typedef struct Crate { s32 count; } Crate;\n")
        (self.work / "src/shelf.c").write_text(
            '#include "types.h"\n\nextern Shelf *D_80000240;\nextern Crate *D_80000250;\n')
        self.hoist("--apply")
        path = self.work / "include/globals.h"
        self.assertNotIn("D_80000240", path.read_text())
        path.write_text(path.read_text().replace('#include "types.h"\n', '#include "types.h"\n#include "objects.h"\n', 1))
        self.hoist("--apply")
        self.assertIn("extern Shelf *D_80000240;", path.read_text())
        self.assertNotIn("D_80000250", path.read_text())

    def test_header_without_generated_section_is_refused(self):
        (self.work / "include/globals.h").write_text('#include "types.h"\nextern s32 D_80000010;\n')
        error = self.hoist_fails("--apply")
        self.assertIn("has no generated section", error)
        self.assertEqual(self.read("src/first.c"), (FIXTURES / "src/first.c").read_text())

    def test_apply_error_writes_nothing(self):
        # processed after src/first.c, and has no #include block to extend
        (self.work / "src/zbare.c").write_text("extern s32 D_80000010;\n\ns32 Bare(void) {\n    return D_80000010;\n}\n")
        error = self.hoist_fails("--apply")
        self.assertIn("src/zbare.c has no #include block", error)
        self.assertEqual(self.read("src/first.c"), (FIXTURES / "src/first.c").read_text())
        self.assertFalse((self.work / "include/globals.h").exists())

    def test_inline_aggregate_storage_is_listed_and_kept(self):
        source = ('#include "types.h"\n\nextern s32 D_80000010;\nstatic struct {\n    s32 a;\n} sState;\n\n'
                  "s32 Inline(void) {\n    return sState.a + D_80000010;\n}\n")
        (self.work / "src/inline.c").write_text(source)
        self.assertIn("sState", [row[4] for row in self.listing() if row[0] == "D" and row[1] == "src/inline.c"])
        report = self.hoist("--apply")
        self.assertIn("left alone: 0 units marked", report)
        self.assertIn("static struct {\n    s32 a;\n} sState;", self.read("src/inline.c"))
        self.assertNotIn("extern s32 D_80000010;", self.read("src/inline.c"))

    def test_function_pointer_definition_keeps_its_parameters(self):
        (self.work / "src/table.c").write_text(
            '#include "types.h"\n\ns32 (*D_800000B0[2])(s32, void *, u8) = { 0, 0 };\n')
        (self.work / "src/caller.c").write_text(
            '#include "types.h"\n\nextern s32 (*D_800000B0[2])(s32, void *, u8);\n\n'
            "s32 Call(void) {\n    return D_800000B0[0](0, 0, 1);\n}\n")
        row = [row for row in self.listing() if row[0] == "D" and row[1] == "src/table.c"][0]
        self.assertTrue(row[5].endswith("( s32 , void * , u8 )"), row)
        self.hoist("--apply")
        self.assertIn("extern s32 (*D_800000B0[2])(s32, void *, u8);", self.read("include/globals.h"))

    def test_function_returning_function_pointer_is_a_prototype(self):
        (self.work / "src/handler.c").write_text('#include "types.h"\n\nextern s32 (*GetHandler(void))(s32);\n')
        rows = [row for row in self.listing() if row[1] == "src/handler.c"]
        self.assertIn("GetHandler", [row[2] for row in rows if row[0] == "P"])
        self.assertEqual([row for row in rows if row[0] == "E"], [])

    def test_unify_keeps_the_type_a_parked_candidate_uses(self):
        def unit(declaration: str, parked: str = "") -> str:
            text = f'#include "types.h"\n\nextern {declaration};\n'
            if parked:
                text += ("#if 0 /* CONKER_DEFERRED_CANDIDATE func_80000400 CURRENT (10) */\n"
                         f"s32 func_80000400(void) {{\n    return {parked};\n}}\n"
                         "#endif /* CONKER_DEFERRED_CANDIDATE func_80000400 */\n")
            return text

        # u8 is seen first, so it would win on equal terms; the parked body was scored with s8
        (self.work / "src/p0.c").write_text(unit("u8 D_80000400"))
        (self.work / "src/p1.c").write_text(unit("s8 D_80000400", "D_80000400"))
        rows = self.unify()
        self.assertEqual([row[1:5] for row in rows if row[0] == "U" and row[2] == "D_80000400"],
                         [["src/p0.c", "D_80000400", "u8 D_80000400", "s8 D_80000400"]])
        self.assertIn(["S", "D_80000400", "no candidate left"], self.unify("--choice", "1"))
        # a longer name that contains it is not a use
        (self.work / "src/p1.c").write_text(unit("s8 D_80000400", "D_80000400_2"))
        self.assertEqual([row[1] for row in self.unify() if row[0] == "U" and row[2] == "D_80000400"], ["src/p1.c"])
        # two parked bodies with different types leave no safe choice
        (self.work / "src/p0.c").write_text(unit("u8 D_80000400", "D_80000400"))
        (self.work / "src/p1.c").write_text(unit("s8 D_80000400", "D_80000400"))
        self.assertIn(["S", "D_80000400", "parked candidates use different types"], self.unify())

    def test_hoisting_a_scalar_adds_no_r4_finding(self):
        # a byte view inside a scalar is not a struct offset, wherever the scalar is declared
        (self.work / "src/view.c").write_text(
            '#include "types.h"\n\nextern s32 D_80000300;\n\n'
            "s32 View(void) {\n    return *(s8 *)((u8 *)&D_80000300 + 2);\n}\n")

        def r4_findings() -> list[str]:
            out = subprocess.run(
                [str(self.bin / "rules_check"), "--findings"],
                cwd=self.work, capture_output=True, text=True, check=True,
            ).stdout
            return [line for line in out.splitlines() if line.startswith("src/view.c") and " R4 [match] " in line]

        self.assertEqual(r4_findings(), [])
        self.hoist("--apply")
        self.assertIn("extern s32 D_80000300;", self.read("include/globals.h"))
        self.assertEqual(r4_findings(), [])

    def test_macro_that_only_uses_a_global_does_not_hold_it_back(self):
        (self.work / "src/macro.c").write_text(
            '#include "types.h"\n\nextern s32 D_80000210[];\nextern s32 D_80000220[];\nextern s32 D_80000230;\n'
            "#define ENTRY(i) (D_80000210[i] * 2)\n#define D_80000230 7\n#define gTable \\\n    D_80000220\n")
        rows = self.listing()
        self.assertIn(["M", "src/macro.c", "D_80000210", "uses"], rows)
        for name in ("ENTRY", "D_80000230", "gTable", "D_80000220"):
            self.assertIn(["M", "src/macro.c", name, "alias"], rows)
        self.hoist("--apply")
        header = self.read("include/globals.h")
        self.assertIn("extern s32 D_80000210[];", header)
        self.assertNotIn("D_80000220", header)
        self.assertNotIn("D_80000230", header)
        self.assertIn("#define ENTRY(i) (D_80000210[i] * 2)", self.read("src/macro.c"))

    def test_assembly_function_declared_as_data_stays(self):
        (self.work / "src/asm.c").write_text(
            '#include "types.h"\n\n#pragma GLOBAL_ASM("asm/nonmatchings/asm/func_80000200.s")\n')
        address = '#include "types.h"\n\nextern s32 func_80000200[];\n'
        (self.work / "src/address.c").write_text(address)
        self.assertIn(["P", "src/asm.c", "func_80000200"], self.listing())
        self.hoist("--apply")
        self.assertNotIn("func_80000200", self.read("include/globals.h"))
        self.assertEqual(self.read("src/address.c"), address)

    def test_unify_keeps_pointer_and_array_shapes(self):
        shapes = {
            "D_800000B0": ("u8 D_800000B0[16]", "s32 D_800000B0"),    # a bounded array is not a scalar
            "D_800000B4": ("u8 *D_800000B4", "s32 D_800000B4"),       # nor is a pointer
            "D_800000B8": ("u8 D_800000B8[]", "s32 D_800000B8"),      # an unbounded byte array is a placeholder
            "D_800000BC": ("f32 D_800000BC[]", "Shared D_800000BC"),  # a named type may replace an array
        }
        for side in (0, 1):
            (self.work / f"src/shape_{side}.c").write_text(
                '#include "types.h"\n\n' + "".join(f"extern {pair[side]};\n" for pair in shapes.values()))
        rows = self.unify()
        retyped = {row[2]: row[4] for row in rows if row[0] == "U"}
        for name in ("D_800000B0", "D_800000B4"):
            self.assertIn(["S", name, "no candidate keeps every declaration's information"], rows)
        self.assertEqual(retyped["D_800000B8"], "s32 D_800000B8")
        self.assertEqual(retyped["D_800000BC"], "Shared D_800000BC")


if __name__ == "__main__":
    unittest.main()
