from __future__ import annotations

from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / "tools/rules/rules_check.c"
FIXTURES = ROOT / "tests/fixtures/rules"
CC = shutil.which("cc") or shutil.which("gcc")


@unittest.skipUnless(CC, "requires a host C compiler")
class RulesCheckTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tempdir = tempfile.TemporaryDirectory()
        cls.binary = Path(cls.tempdir.name) / "rules_check"
        subprocess.run(
            [CC, "-std=c99", "-D_POSIX_C_SOURCE=200809L", "-O2", "-Wall", "-Werror",
             "-o", str(cls.binary), str(SOURCE)],
            check=True,
        )

    @classmethod
    def tearDownClass(cls):
        cls.tempdir.cleanup()

    def run_checker(self, *args: str) -> subprocess.CompletedProcess[str]:
        return subprocess.run(
            [str(self.binary), *args, "include", "src"],
            cwd=FIXTURES, capture_output=True, text=True, check=False,
        )

    def findings(self, *args: str) -> list[tuple[str, str, str]]:
        result = self.run_checker("--advisory", *args)
        self.assertEqual(result.returncode, 0, result.stderr)
        rows = []
        for line in result.stdout.splitlines():
            if " [match] " not in line and " [advisory] " not in line:
                continue
            location, function, rest = line.split(": ", 2)
            rows.append((Path(location.split(":")[0]).name, function, rest.split(" ", 1)[0]))
        return rows

    def test_summary_counts(self):
        result = self.run_checker()
        self.assertEqual(result.returncode, 0, result.stderr)
        # fix_disabled sits in #if 0, fix_counted_once is defined in both #ifdef branches,
        # and the *_missing functions sit in branches the conditions rule out
        self.assertIn("functions with C bodies (bytes matched): 25", result.stdout)
        self.assertIn("matched under the rules:                 9", result.stdout)
        self.assertIn("MATCH-PENDING:                           16", result.stdout)

    def test_clean_unit_has_no_match_findings(self):
        rows = [row for row in self.findings() if row[0] == "clean.c"]
        self.assertFalse([row for row in rows if row[2] in {"R1", "R2", "R4", "R17", "R18"}], rows)
        # placeholder-free, commented functions: no R7 or R33 either
        self.assertFalse(rows, rows)

    def test_pending_rules_per_function(self):
        result = self.run_checker("--pending")
        pending = {
            line.split()[1]: set(line.split(":", 1)[1].split())
            for line in result.stdout.splitlines() if line.startswith("MATCH-PENDING ")
        }
        self.assertEqual(pending["func_80001000"], {"R2", "R4"})
        self.assertEqual(pending["func_80001040"], {"R4", "R17"})
        self.assertEqual(pending["func_80001080"], {"R1", "R17"})
        self.assertEqual(pending["func_800010C0"], {"R2", "R17"})
        self.assertNotIn("clean_sum", pending)
        self.assertNotIn("parked_offset", pending)

    def test_fake_code_forms(self):
        result = self.run_checker("--findings")
        messages = [line.split("[match] ", 1)[1] for line in result.stdout.splitlines() if " R17 [match] " in line]
        for expected in ("volatile without", "empty if block", "self-assignment", "'* 1'", "'+ 0'",
                         "do { } while ( 0 )", "bare ';' statement", "uses volatile member 'Local.state'"):
            with self.subTest(expected=expected):
                self.assertTrue(any(expected in message for message in messages), messages)

    def test_padding_is_advisory_unless_strict(self):
        self.assertIn(("pending.c", "func_80001080", "R27"), self.findings())
        strict = [row for row in self.findings("--strict-padding") if row[1] == "func_80001080"]
        self.assertNotIn("R27", {row[2] for row in strict})
        result = self.run_checker("--findings", "--strict-padding")
        self.assertIn("func_80001080: R17 [match] uses padding member 'pad1'", result.stdout)
        self.assertNotIn("func_80001080: R17 [match] uses padding member", self.run_checker("--findings").stdout)

    def test_advisory_rules(self):
        rows = self.findings()
        self.assertIn(("pending.c", "func_80001000", "R7"), rows)
        self.assertIn(("pending.c", "func_80001000", "R33"), rows)
        self.assertIn(("pending.c", "func_80001080", "R35"), rows)
        self.assertIn(("pending.c", "(unit)", "R37"), rows)
        self.assertNotIn(("pending.c", "func_800010C0", "R33"), rows)

    def test_single_file_still_reads_include(self):
        result = subprocess.run(
            [str(self.binary), "--pending", "src/pending.c"],
            cwd=FIXTURES, capture_output=True, text=True, check=False,
        )
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn("MATCH-PENDING func_80001080 src/pending.c: R1 R17", result.stdout)
        self.assertIn("functions with C bodies (bytes matched): 4", result.stdout)

    def pending(self) -> dict[str, set[str]]:
        result = self.run_checker("--pending")
        return {
            line.split()[1]: set(line.split(":", 1)[1].split())
            for line in result.stdout.splitlines() if line.startswith("MATCH-PENDING ")
        }

    def match_findings(self, function: str) -> list[str]:
        result = self.run_checker("--findings")
        return [line.split("[match] ", 1)[1] for line in result.stdout.splitlines()
                if f": {function}: " in line and " [match] " in line]

    def test_rom_evidence_note_exempts_empty_if_and_self_assignment(self):
        pending = self.pending()
        self.assertNotIn("fix_rom_evidence", pending)
        self.assertEqual(pending["fix_rom_evidence_missing"], {"R17"})
        findings = self.match_findings("fix_rom_evidence_missing")
        self.assertTrue(any("self-assignment" in f for f in findings), findings)
        self.assertTrue(any("empty if block" in f for f in findings), findings)

    def test_rom_leftover_note_exempts_empty_blocks_with_an_address(self):
        pending = self.pending()
        self.assertNotIn("fix_rom_leftover", pending)
        self.assertEqual(pending["fix_rom_leftover_missing"], {"R17"})
        findings = self.match_findings("fix_rom_leftover_missing")
        self.assertEqual(len(findings), 3, findings)
        for expected in ("empty if block", "empty else block", "self-assignment"):
            with self.subTest(expected=expected):
                self.assertTrue(any(expected in f for f in findings), findings)

    def test_volatile_parameters_are_checked(self):
        self.assertEqual(self.pending()["fix_volatile_param"], {"R17"})

    def test_volatile_initializer_cast_is_not_hardware(self):
        self.assertEqual(self.pending()["fix_volatile_initializer"], {"R17"})

    def test_volatile_members_follow_their_struct(self):
        findings = self.match_findings("fix_volatile_member")
        self.assertEqual(len(findings), 1, findings)
        self.assertIn("'VolatileOwner.flags'", findings[0])

    def test_callback_parameter_types_are_not_extern_names(self):
        source = ("extern void (*D_80001000[])(void *, s32, u8);\nextern s32 (*D_80001004)(f32, s32);\n\n"
                  "s32 fix_casts(f32 value) {\n    return (s32)value;\n}\n\n"
                  "void fix_callback(void) {\n    D_80001000[0](0, 1, 2);\n    D_80001004(0.0f, 1);\n}\n")
        with tempfile.TemporaryDirectory() as directory:
            (Path(directory) / "src").mkdir()
            (Path(directory) / "include").mkdir()
            (Path(directory) / "src/callback.c").write_text(source)
            out = subprocess.run([str(self.binary), "--findings"], cwd=directory,
                                 capture_output=True, text=True, check=False).stdout
        lines = [line for line in out.splitlines() if " R2 [match] " in line]
        self.assertEqual(len(lines), 2, lines)
        self.assertTrue(all(": fix_callback: " in line for line in lines), lines)
        self.assertIn("'D_80001000'", lines[0])
        self.assertIn("'D_80001004'", lines[1])

    def test_notes_marked_match_pending_keep_the_function_pending(self):
        ruling = "(maintainer ruling 2026-12-22, MATCH-PENDING)"
        source = f"""
/* RULE-EXCEPTION: file note {ruling}: belongs to no function. */
typedef int Word;

int in_body(int value) {{
    // RULE-EXCEPTION: variable reuse {ruling}: value holds the sum
    value += 1;
    return value; // RULE-EXCEPTION: named mask {ruling}
}}

int after_in_body(int value) {{
    return value;
}} // RULE-EXCEPTION: trailing note {ruling}

int after_trailing_line(int value) {{
    return value;
}} // RULE-EXCEPTION: wrapped trailing note (maintainer ruling 2026-12-22,
  // MATCH-PENDING)
int after_trailing(int value) {{
    return value;
}}

// RULE-EXCEPTION: unreachable tail {ruling}: the ROM shows one return.
int note_above(int value) {{
    return value;
}}

int wrapped(int value) {{
    // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22,
    // MATCH-PENDING): the ROM shows no test
    value += 1;
    /*
     * RULE-EXCEPTION: constant local (maintainer ruling 2026-12-22, MATCH-
     * PENDING): the ROM shows no copy
     */
    return value;
}}

int unmarked(int value) {{
    // RULE-EXCEPTION: reuse, the ROM keeps both in $v0
    value += 1;
    // This is not a note, so MATCH-PENDING means nothing here.
    return value;
}}

int second_note_marked(int value) {{
    // RULE-EXCEPTION: reuse, the ROM keeps both in $v0
    // RULE-EXCEPTION: goto {ruling}: the ROM jumps
    return value;
}}

int between(int value) /* RULE-EXCEPTION: old signature {ruling} */ {{
    /*
     * RULE-EXCEPTION: reuse, the ROM keeps both in $v0
     * RULE-EXCEPTION: second of two {ruling}
     */
    return value;
}}

// RULE-EXCEPTION: above a directive {ruling}
#pragma once
int after_directive(int value) {{
#if 0
    // RULE-EXCEPTION: dropped branch {ruling}
#endif
    return value;
}}

int with_other_rule(int value) {{
    // RULE-EXCEPTION: empty test {ruling}: the ROM shows no test
    if (value) {{
    }}
    return value;
}}
// RULE-EXCEPTION: end of file {ruling}"""
        with tempfile.TemporaryDirectory() as directory:
            (Path(directory) / "src").mkdir()
            (Path(directory) / "include").mkdir()
            (Path(directory) / "include/notes.h").write_text(f"// RULE-EXCEPTION: header note {ruling}\nextern int x;\n")
            command = [str(self.binary), "--pending", "--findings"]
            path = Path(directory) / "src/notes.c"
            path.write_bytes(source.replace("\n", "\r\n").encode())
            crlf = subprocess.run(command, cwd=directory, capture_output=True, text=True, check=False).stdout
            path.write_text(source)
            out = subprocess.run(command, cwd=directory, capture_output=True, text=True, check=False).stdout
        self.assertEqual(crlf, out)
        pending = {line.split()[1]: line.split(": ", 1)[1] for line in out.splitlines()
                   if line.startswith("MATCH-PENDING ")}
        self.assertEqual(pending, {
            "in_body": "NOTE (variable reuse; named mask)",
            "note_above": "NOTE (unreachable tail)",
            "wrapped": "NOTE (compiler-deleted test; constant local)",
            "second_note_marked": "NOTE (goto)",
            "between": "NOTE (old signature; second of two)",
            "with_other_rule": "R17 NOTE (empty test)",
        })
        self.assertIn("src/notes.c:6: in_body: NOTE [match] note marked MATCH-PENDING: variable reuse", out)
        line = source.split("\n").index("     * RULE-EXCEPTION: second of two " + ruling) + 1
        self.assertIn(f"src/notes.c:{line}: between: NOTE [match] note marked MATCH-PENDING: second of two", out)
        self.assertIn("matched under the rules:                 5", out)
        stray = [row.rsplit(": ", 1)[1] for row in out.splitlines() if " NOTE [stray] " in row]
        self.assertEqual(stray, ["header note", "file note", "trailing note", "wrapped trailing note",
                                 "above a directive", "end of file"])
        self.assertIn("stray notes marked MATCH-PENDING:        6 ", out)

    def test_block_scope_externs_stay_in_their_function(self):
        pending = self.pending()
        self.assertEqual(pending["fix_block_extern"], {"R2"})
        self.assertNotIn("fix_after_block_extern", pending)

    def test_conditional_branches_are_read_once(self):
        result = self.run_checker("--advisory")
        self.assertNotIn("fix_disabled", result.stdout)
        self.assertIn("fixes.c:42: (unit): R37", result.stdout)     # the #if 0 itself, not the #else
        self.assertNotIn("fix_live_branch", self.pending())
        self.assertNotIn("fix_counted_once", self.pending())

    def test_offset_forms(self):
        findings = self.match_findings("fix_offset_forms")
        r4 = [finding for finding in findings if "offset" in finding]
        self.assertEqual(len(r4), 2, findings)     # the indexed cast and &D_x + 4, not ((u8 *)&word)[3]
        self.assertTrue(any("indexed by a constant" in finding for finding in r4), r4)
        self.assertEqual(self.pending()["fix_offset_forms"], {"R2", "R4"})

    def test_unresolved_bases_fall_back_to_the_member_name(self):
        for function in ("fix_volatile_deref", "fix_volatile_chain"):
            with self.subTest(function=function):
                findings = self.match_findings(function)
                self.assertEqual(len(findings), 1, findings)
                self.assertIn("'VolatileOwner.flags'", findings[0])
                self.assertIn("matched by member name", findings[0])

    def test_statements_are_not_declarations(self):
        # `else p = b;` and `return a;` must not hide the real declarations
        for function in ("fix_declared_after_else", "fix_declared_after_return"):
            with self.subTest(function=function):
                findings = self.match_findings(function)
                self.assertEqual(len(findings), 1, findings)
                self.assertIn("'VolatileOwner.flags'", findings[0])
                self.assertNotIn("matched by member name", findings[0])

    def test_scalar_byte_views_stay_inside_the_scalar(self):
        findings = [finding for finding in self.match_findings("fix_scalar_offsets") if "offset" in finding]
        # word + 0x20 is past an int, and gWordPtr is a pointer; ((u8 *)&word)[3] stays exempt
        self.assertEqual(len(findings), 2, findings)
        self.assertEqual(self.pending()["fix_scalar_offsets"], {"R4"})

    def test_header_macros_and_undef(self):
        result = self.run_checker("--advisory")
        self.assertNotIn("fix_header_macro_missing", result.stdout)
        self.assertNotIn("fix_after_undef_missing", result.stdout)
        pending = self.pending()
        self.assertNotIn("fix_header_macro", pending)
        self.assertNotIn("fix_after_undef", pending)

    def test_fail_on_pending(self):
        self.assertEqual(self.run_checker("--fail-on-pending").returncode, 1)


@unittest.skipUnless(CC, "requires a host C compiler")
class PrivateTypeExternTests(unittest.TestCase):
    """R2 accepts an extern whose type and global only its unit uses (ruling of 2026-12-23)."""

    HEADER = """\
#ifndef SHARED_H
#define SHARED_H
typedef signed int s32;
typedef struct Shared { s32 first; s32 second; } Shared;
extern s32 D_80001000;
extern Shared D_80002000[4];
#endif
"""
    TYPE = "typedef struct Slot { s32 id; s32 *data; s32 count; } Slot;\n"
    USER = "\ns32 func_1(void) {\n    return D_80003000[0].id;\n}\n"
    UNIT = '#include "shared.h"\n' + TYPE + "extern Slot D_80003000[];\n" + USER

    @classmethod
    def setUpClass(cls):
        cls.tools = tempfile.TemporaryDirectory()
        cls.binary = Path(cls.tools.name) / "rules_check"
        subprocess.run(
            [CC, "-std=c99", "-D_POSIX_C_SOURCE=200809L", "-O2", "-Wall", "-Werror",
             "-o", str(cls.binary), str(SOURCE)],
            check=True,
        )

    @classmethod
    def tearDownClass(cls):
        cls.tools.cleanup()

    def check(self, unit: str, files: dict[str, str] | None = None, paths: tuple[str, ...] = ("src",)):
        """Run over src/game/unit.c and the other files; return (accepted names, R2 messages, output)."""
        with tempfile.TemporaryDirectory() as tree:
            root = Path(tree)
            sources = {"include/shared.h": self.HEADER, "src/game/unit.c": unit,
                       "src/game/other.c": "int func_2(void) {\n    return 0;\n}\n", **(files or {})}
            for name, text in sources.items():
                (root / name).parent.mkdir(parents=True, exist_ok=True)
                (root / name).write_text(text)
            result = subprocess.run([str(self.binary), "--findings", "--accepted", *paths], cwd=root,
                                    capture_output=True, text=True, check=False)
        self.assertEqual(result.returncode, 0, result.stderr)
        lines = result.stdout.splitlines()
        accepted = [line.split("'")[1] for line in lines if " R2 [accepted] " in line]
        messages = [line.split(" R2 [match] ", 1)[1] for line in lines if " R2 [match] " in line]
        return accepted, messages, result.stdout

    def assert_accepted(self, unit: str, files: dict[str, str] | None = None):
        accepted, messages, _ = self.check(unit, files)
        self.assertEqual((accepted, messages), (["D_80003000"], []))

    def assert_refused(self, reason: str, unit: str | None = None, files: dict[str, str] | None = None,
                       paths: tuple[str, ...] = ("src",)):
        accepted, messages, output = self.check(unit or self.UNIT, files, paths)
        self.assertEqual(accepted, [], output)
        self.assertTrue([message for message in messages if reason in message], messages)

    def declared(self, declaration: str, use: str = "D_80003000") -> str:
        return f'#include "shared.h"\n{declaration}\ns32 func_1(void) {{\n    return (s32)&{use};\n}}\n'

    def test_accepts_private_struct_types(self):
        self.assert_accepted(self.UNIT)
        for declaration in (
            self.TYPE + "extern Slot D_80003000;",
            self.TYPE + "extern Slot *D_80003000;",
            self.TYPE + "extern struct Slot D_80003000[2][3];",
            self.TYPE + "extern const Slot (*D_80003000)[4];",
            self.TYPE + "typedef Slot *SlotPointer;\nextern SlotPointer D_80003000;",
            "union Word { s32 all; signed char bytes[4]; };\nextern union Word D_80003000;",
            "struct Outer { Shared pair[2]; s32 last; };\nextern struct Outer D_80003000;",
            # a callback that takes the type does not define it a second time
            self.TYPE + "typedef void (*SlotCallback)(Slot *slot);\nextern Slot D_80003000[];",
        ):
            with self.subTest(declaration=declaration):
                self.assert_accepted(self.declared(declaration))

    def test_accepts_the_units_own_definition(self):
        self.assert_accepted(self.UNIT + "Slot D_80003000[2] = { { 1, 0, 2 }, { 3, 0, 4 } };\n")

    def test_reports_accepted_externs_as_their_own_count(self):
        _, _, output = self.check(self.UNIT)
        self.assertIn("(ruling of 2026-12-23): 1 in 1 units", output)
        self.assertIn("matched under the rules:                 2", output)

    def test_refuses_types_that_do_not_qualify(self):
        for declaration, reason in (
            ("extern s32 D_80003000;", "'s32' is not a struct type of this unit"),
            ("extern unsigned char D_80003000[];", "'unsigned' is not a struct type of this unit"),
            ("typedef s32 Number;\nextern Number D_80003000;", "'s32' is not a struct type"),
            ("typedef s32 Numbers[4];\nextern Numbers D_80003000;", "'s32' is not a struct type"),
            ("enum Kind { ONE, TWO };\nextern enum Kind D_80003000;", "'enum' is not a struct type"),
            ("typedef void (*Callback)(void);\nextern Callback D_80003000[];", "names no struct of this unit"),
            (self.TYPE + "extern Slot *(*D_80003000)(void);", "it is not a struct"),
            (self.TYPE + "extern Slot *(*D_80003000[])(Slot *);", "it is not a struct"),
            (self.TYPE + "extern Slot (*(*D_80003000)(void))[4];", "it is not a struct"),
            ("extern Shared D_80003000;", "'Shared' is not a struct type of this unit"),
            ("extern struct Shared *D_80003000;", "does not define 'struct Shared' once"),
            ("typedef Shared Mine;\nextern Mine D_80003000;", "'Shared' is not a struct type"),
            ("struct Unknown;\nextern struct Unknown *D_80003000;", "does not define 'struct Unknown' once"),
            ("extern Missing D_80003000;", "'Missing' is not a struct type of this unit"),
        ):
            with self.subTest(declaration=declaration):
                self.assert_refused(reason, self.declared(declaration))

    def test_refuses_types_in_disguise(self):
        for declaration in (
            "typedef struct { s32 value; } Boxed;\nextern Boxed D_80003000;",
            "typedef struct { s32 value[1]; } Boxed;\nextern Boxed D_80003000;",
            "typedef struct { Shared value; } Boxed;\nextern Boxed D_80003000;",
            "typedef struct { struct { s32 value; } inner; } Boxed;\nextern Boxed D_80003000;",
            "typedef struct { s32 value[0x1]; } Boxed;\nextern Boxed D_80003000;",
            "typedef struct { Shared value[1u]; } Boxed;\nextern Boxed D_80003000;",
            "typedef union { s32 first; s32 second; } Boxed;\nextern Boxed D_80003000;",
            "typedef union { unsigned first; unsigned int second[1]; } Boxed;\nextern Boxed D_80003000;",
            "typedef union { void (*first)(s32, s32); void (*second)(s32, s32); } Boxed;\nextern Boxed D_80003000;",
        ):
            with self.subTest(declaration=declaration):
                self.assert_refused("only wraps one value", self.declared(declaration))

    def test_refuses_a_copy_of_a_header_type(self):
        for body in (
            "s32 first; s32 second;",
            "s32 first, second;",
            "int first; const signed int second;",
            "struct { s32 first; s32 second; } both;",
            "signed first; long int second;",
        ):
            with self.subTest(body=body):
                self.assert_refused("its type copies 'Shared' of include/shared.h", self.declared(
                    f"typedef struct {{ {body} }} Mine;\nextern Mine D_80003000;"))
        header = {"include/block.h": "typedef struct Outer {\n    struct Inner { unsigned char bytes[16]; s32 *next; } inner;\n    s32 last;\n} Outer;\n"}
        self.assert_refused("its type copies 'Inner' of include/block.h", self.declared(
            "struct Mine { unsigned char bytes[0x10]; s32 *next; };\nextern struct Mine D_80003000;"), header)

        self.assert_refused("its type copies 'Shared'", self.declared(
            "struct Copy { s32 first; s32 second; };\nstruct Mine { struct Copy copy; };\nextern struct Mine D_80003000;"))

    def test_different_shapes_are_neither_copies_nor_wrappers(self):
        header = {"include/flat.h": "typedef struct { s32 key; float level; short mark; } Flat;\n"}
        for body in (
            "union Mine { struct { u8 r; u8 g; u8 b; u8 a; } c; u8 first; }",
            "union Mine { struct { s16 x; s16 y; } a; struct { s16 u; s16 v; } b; s32 all; }",
            "union Mine { struct LongTagName *pointer; u8 b; }",
            "struct Mine { union { s32 key; float level; } u; short mark; }",
            "struct Mine { unsigned first; s32 second; }",
        ):
            with self.subTest(body=body):
                self.assert_accepted(self.declared(f"{body};\nextern {body[:body.index('{')]}D_80003000;"), header)

    def test_lists_a_header_type_with_the_same_member_types(self):
        unit = self.declared("typedef struct { s32 x; s32 y; } Mine;\nextern Mine D_80003000;")
        accepted, messages, output = self.check(unit)
        self.assertEqual((accepted, messages), (["D_80003000"], []))
        self.assertIn("'D_80003000'; member types as in 'Shared' of include/shared.h", output)
        inner = unit.replace("} Mine;", "} Pair;\ntypedef struct { Pair pair; } Mine;")
        self.assertIn("'D_80003000'; member types as in 'Shared' of include/shared.h", self.check(inner)[2])
        # a pointer member is not the value it points to
        self.assertNotIn("member types as in", self.check(unit.replace("s32 y", "s32 *y"))[2])

    def test_refuses_a_type_another_file_names(self):
        for text in (
            self.TYPE,
            "struct Slot;\n",
            "#if 0\n" + self.TYPE + "#endif\n",
            "#define OTHER Slot\n",
        ):
            with self.subTest(text=text):
                self.assert_refused("src/game/other.c names its type 'Slot' too", files={"src/game/other.c": text})
        self.assert_refused("include/slot.h names its type 'Slot' too", files={"include/slot.h": self.TYPE})
        tagged = self.declared("typedef struct SlotTag { s32 id; s32 count; } Slot;\nextern Slot D_80003000[];")
        self.assert_refused("names its type 'SlotTag' too", tagged, {"src/game/other.c": "struct SlotTag { s32 id; };\n"})

    def test_refuses_a_global_another_file_names(self):
        for text in (
            "extern s32 D_80003000[];\n",
            "typedef struct Other { s32 a; s32 b; } Other;\nextern Other D_80003000[];\n",
            "s32 D_80003000[4] = { 0 };\n",
            "static s32 D_80003000;\n",
            "#define gSlots D_80003000\n",
            "s32 func_2(void) {\n    extern s32 D_80003000;\n    return D_80003000;\n}\n",
            "#if 0 /* CONKER_DEFERRED_CANDIDATE func_2 CURRENT (5) */\nint f(void) { return D_80003000; }\n#endif\n",
            "extern s32 D_8000\\\n3000[];\n",
        ):
            with self.subTest(text=text):
                self.assert_refused("src/game/other.c names it too", files={"src/game/other.c": text})
        self.assert_refused("include/slots.h names it too", files={"include/slots.h": "extern s32 D_80003000[];\n"})

    def test_a_comment_does_not_count_as_a_use(self):
        self.assert_accepted(self.UNIT, {"src/game/other.c": "/* Slot, D_80003000 */\n// D_80003000, 0x80003000\n"})

    def test_reads_the_assembly_of_global_asm_functions(self):
        unit = '#pragma GLOBAL_ASM("asm/nonmatchings/other/func_2.s")\n'
        self.assert_refused("src/game/other.c names it too", files={
            "src/game/other.c": unit, "asm/nonmatchings/other/func_2.s": "lui $a0, %hi(D_80003000)\n"})
        accepted, _, output = self.check(self.UNIT, {"src/game/other.c": unit})
        self.assertEqual(accepted, ["D_80003000"])
        self.assertIn("1 GLOBAL_ASM files were not there to be read", output)

    def test_refuses_an_object_another_file_describes_under_another_name(self):
        for text, reason in (
            ("s32 func_2(void) {\n    return *(s32 *)0x80003000;\n}\n", "names address 0x80003000 inside it"),
            ("extern s32 B_80003000;\n", "names address 0x80003000 inside it"),
            ("extern s32 D_80003008;\n", "names address 0x80003008 inside it"),
            ("extern s32 D_80002FF0[8];\n", "it lies inside 'D_80002FF0' of src/game/other.c"),
            ("s32 D_80002FF0[8];\n", "it lies inside 'D_80002FF0' of src/game/other.c"),
            ("static s32 D_80002FF0[0x8] = { 1, 2 };\n", "it lies inside 'D_80002FF0' of src/game/other.c"),
            ("extern void (*D_80002FF0[5])(void);\n", "it lies inside 'D_80002FF0' of src/game/other.c"),
            ("extern s32 (*D_80002FF0[5])[3];\n", "it lies inside 'D_80002FF0' of src/game/other.c"),
            ("void func_2(void) {\n    extern s32 D_80002FF0[8];\n}\n", "it lies inside 'D_80002FF0' of src/game/other.c"),
        ):
            with self.subTest(text=text):
                self.assert_refused(reason, files={"src/game/other.c": text})
        # the element is 12 bytes long and the array before it ends where it starts
        self.assert_accepted(self.UNIT, {"src/game/other.c": "extern s32 D_8000300C;\nextern s32 D_80002FF0[4];\n"})
        # a size that is not proven does not refuse anything
        self.assert_accepted(self.UNIT, {"src/game/other.c": "extern s32 D_80002FF0[0x10 - 12];\n"})
        # a pointer to an array is one pointer
        self.assert_accepted(self.UNIT, {"src/game/other.c": "extern f32 (*D_80002FFC)[4][4];\n"})

    def test_sizes_a_type_that_points_to_itself(self):
        for member in ("struct Node *", "struct Node const *", "struct Node (*", "Shared *(*"):
            with self.subTest(member=member):
                close = ")(void)" if "(" in member else ""
                members = " ".join(f"{member}link{index}{close};" for index in range(8))
                self.assert_accepted(self.declared(f"struct Node {{ {members} s32 last; }};\nextern struct Node D_80003000;"))

    def test_refuses_when_part_of_the_sources_is_read(self):
        reason = "that takes a run over all of src/"
        for paths in (("src/game/unit.c",), ("src/game",), ("src/game/unit.c", "src/game/other.c")):
            with self.subTest(paths=paths):
                self.assert_refused(reason, paths=paths)
        self.assert_refused(reason, paths=("include/shared.h", "src"))
        for paths in ((), ("src",), ("./src/",), ("include", "src")):
            with self.subTest(paths=paths):
                self.assertEqual(self.check(self.UNIT, paths=paths)[0], ["D_80003000"])

    def test_refuses_a_second_declaration_or_a_macro_in_the_unit(self):
        self.assert_refused("declares it more than once", self.UNIT + "extern Slot D_80003000[];\n")
        self.assert_refused("declares it more than once",
                            self.UNIT + "s32 func_3(void) {\n    extern Slot D_80003000[];\n    return 0;\n}\n")
        self.assert_refused("a macro of this unit replaces 'Slot'", self.UNIT.replace("extern", "#define Slot Shared\nextern"))
        self.assert_refused("a macro of this unit replaces 'D_80003000'",
                            self.UNIT.replace("extern", "#define D_80003000 D_80004000\nextern"))
        # also in a branch the checker takes for dropped
        self.assert_refused("a macro of this unit replaces 'Slot'", self.UNIT.replace(
            "extern", "#ifndef SHARED_H\n#define Slot Shared\n#endif\nextern"))

    def test_refuses_everything_when_a_file_pastes_tokens(self):
        self.assert_refused("src/game/other.c pastes tokens with ##", files={
            "src/game/other.c": "#define GLOBAL(address) D_##address\nextern s32 GLOBAL(80003000)[];\n"})

    CALLBACK = TYPE + "typedef void (*SlotCallback)(Slot *slot, s32 mode);\n"

    def test_accepts_a_callback_type_whose_signature_names_a_private_struct(self):
        for declaration in (
            self.CALLBACK + "extern SlotCallback D_80003000[];",
            self.CALLBACK + "extern SlotCallback D_80003000;",
            self.CALLBACK + "extern SlotCallback *D_80003000;",
            self.CALLBACK + "typedef SlotCallback SlotTable[4];\nextern SlotTable D_80003000;",
            self.TYPE + "typedef Slot *(*SlotCallback)(s32);\nextern SlotCallback D_80003000[2];",
            self.TYPE + "typedef s32 (*SlotCallback)(void *, const struct Slot *, Shared *);\nextern SlotCallback D_80003000[];",
            "union Word { s32 all; signed char bytes[4]; };\n"
            "typedef void (*SlotCallback)(union Word);\nextern SlotCallback D_80003000[];",
        ):
            with self.subTest(declaration=declaration):
                self.assert_accepted(self.declared(declaration))
        _, _, output = self.check(self.declared(self.CALLBACK + "extern SlotCallback D_80003000[];"))
        self.assertIn("R2 [accepted] 'D_80003000'; callback type 'SlotCallback'", output)
        self.assertIn("(1 of them have a callback type whose signature names a private struct)", output)
        self.assertNotIn("callback type", self.check(self.UNIT)[2])
        alike = self.declared("typedef struct { s32 x; s32 y; } Mine;\n"
                              "typedef void (*SlotCallback)(Mine *);\nextern SlotCallback D_80003000[];")
        self.assertIn("callback type 'SlotCallback'; its struct has member types as in 'Shared' of include/shared.h",
                      self.check(alike)[2])

    def test_refuses_callback_types_that_do_not_qualify(self):
        boxed = "typedef struct { s32 value; } Boxed;\n"
        copy = "typedef struct { s32 first; s32 second; } Mine;\n"
        for declaration, reason in (
            ("typedef s32 (*Callback)(s32, void *, f32 *);\nextern Callback D_80003000[];",
             "the signature of 'Callback' names no struct of this unit"),
            ("typedef Shared *(*Callback)(Shared *, struct Shared);\nextern Callback D_80003000[];",
             "the signature of 'Callback' names no struct of this unit"),
            ("struct Opaque;\ntypedef void (*Callback)(struct Opaque *);\nextern Callback D_80003000[];",
             "the signature of 'Callback' names no struct of this unit"),
            ("enum Kind { ONE, TWO };\ntypedef void (*Callback)(enum Kind);\nextern Callback D_80003000[];",
             "the signature of 'Callback' names no struct of this unit"),
            # a struct named only inside a nested function pointer is not looked for
            (self.TYPE + "typedef void (*Callback)(void (*inner)(Slot *));\nextern Callback D_80003000[];",
             "the signature of 'Callback' names no struct of this unit"),
            (self.TYPE + "typedef void (*Callback)(Slot *(*inner)(void));\nextern Callback D_80003000[];",
             "the signature of 'Callback' names no struct of this unit"),
            (self.TYPE + "typedef void (*Callback)(Slot inner(s32));\nextern Callback D_80003000[];",
             "the signature of 'Callback' names no struct of this unit"),
            ("typedef void (*Callback)(struct { s32 a; f32 b; } *);\nextern Callback D_80003000[];",
             "the signature of 'Callback' names no struct of this unit"),
            ("struct Pair { s32 a; f32 b; };\ntypedef void (*Callback)(struct Pair { s32 z; s32 y; } *);\n"
             "extern Callback D_80003000[];", "the signature of 'Callback' names no struct of this unit"),
            # a tag first met in the parameter list is another type than the one defined later
            ("typedef void (*Callback)(struct Late *);\nstruct Late { s32 a; f32 b; };\nextern Callback D_80003000[];",
             "the signature of 'Callback' names no struct of this unit"),
            (boxed + "typedef void (*Callback)(Boxed *);\nextern Callback D_80003000[];",
             "'Boxed' in the signature of 'Callback' only wraps one value"),
            (copy + "typedef void (*Callback)(Mine *);\nextern Callback D_80003000[];",
             "'Mine' in the signature of 'Callback' copies 'Shared' of include/shared.h"),
            (self.TYPE + "typedef void Callback(Slot *);\nextern Callback *D_80003000[];",
             "'Callback' is not a plain pointer-to-function type"),
            (self.TYPE + "typedef void (*Callback[2])(Slot *);\nextern Callback D_80003000;",
             "'Callback' is not a plain pointer-to-function type"),
            (self.TYPE + "typedef void (*(*Callback)(Slot *))(void);\nextern Callback D_80003000;",
             "'Callback' is not a plain pointer-to-function type"),
            (self.TYPE + "typedef void (*First)(Slot *), (*Callback)(Slot *);\nextern Callback D_80003000;",
             "'Callback' is not a plain pointer-to-function type"),
            (self.TYPE + "extern void (*D_80003000[])(Slot *);", "'void' is not a struct type of this unit"),
            (self.TYPE + "extern Slot *(*D_80003000[])(Slot *);", "it is not a struct"),
            (self.CALLBACK + "typedef void (*SlotCallback)(Slot *slot, s32 mode);\nextern SlotCallback D_80003000[];",
             "'SlotCallback' is not a struct type of this unit"),
        ):
            with self.subTest(declaration=declaration):
                self.assert_refused(reason, self.declared(declaration))

    def test_refuses_a_callback_another_file_names(self):
        unit = self.declared(self.CALLBACK + "extern SlotCallback D_80003000[4];")
        for text, reason in (
            ("typedef void (*SlotCallback)(void);\n", "src/game/other.c names its type 'SlotCallback' too"),
            ("#if 0\nSlotCallback\n#endif\n", "src/game/other.c names its type 'SlotCallback' too"),
            ("struct Slot;\n", "src/game/other.c names 'Slot' of the signature of 'SlotCallback' too"),
            ("extern void (*D_80003000[])(void);\n", "src/game/other.c names it too"),
            ("extern s32 D_8000300C;\n", "src/game/other.c names address 0x8000300C inside it"),
            ("extern s32 D_80002FFC[2];\n", "it lies inside 'D_80002FFC' of src/game/other.c"),
        ):
            with self.subTest(text=text):
                self.assert_refused(reason, unit, {"src/game/other.c": text})
        self.assert_refused("include/slot.h names 'Slot' of the signature of 'SlotCallback' too", unit,
                            {"include/slot.h": "struct Slot;\nvoid func_9(struct Slot *);\n"})
        self.assert_accepted(unit, {"src/game/other.c": "extern s32 D_80003010;\n"})
        # one private struct is enough: another file may name a second one
        two = self.declared(self.TYPE + "struct Known { s32 a; s32 b; s32 c; };\n"
                            "typedef void (*SlotCallback)(struct Known *, Slot *);\nextern SlotCallback D_80003000[];")
        self.assert_accepted(two, {"src/game/other.c": "struct Known;\n"})

    def test_callback_types_keep_the_other_conditions(self):
        unit = self.declared(self.CALLBACK + "extern SlotCallback D_80003000[];")
        self.assert_refused("that takes a run over all of src/", unit, paths=("src/game/unit.c",))
        self.assert_refused("declares it more than once", unit + "extern SlotCallback D_80003000[];\n")
        self.assert_refused("a macro of this unit replaces 'SlotCallback'",
                            unit.replace("extern", "#define SlotCallback Other\nextern"))
        self.assert_refused("a macro of this unit replaces 'Slot'", unit.replace("extern", "#define Slot Shared\nextern"))
        block = '#include "shared.h"\n' + self.CALLBACK + "s32 func_1(void) {\n    extern SlotCallback D_80003000[];\n    return (s32)&D_80003000;\n}\n"
        self.assert_refused("block-scope extern 'D_80003000'", block)
        # a member of a callback type does not make a struct private
        self.assert_refused("only wraps one value", self.declared(
            self.CALLBACK + "typedef struct { SlotCallback run; } Boxed;\nextern Boxed D_80003000;"))

    def test_refuses_a_global_whose_address_is_not_known(self):
        self.assert_refused("the address of 'gSlots' is not known", self.UNIT.replace("D_80003000", "gSlots"))
        self.assert_refused("the address of 'gHooks' is not known",
                            self.declared(self.CALLBACK + "extern SlotCallback gHooks[4];", "gHooks"),
                            {"src/game/other.c": "extern s32 D_80003008;\n"})

    def test_the_symbol_files_give_a_name_its_address(self):
        named = self.UNIT.replace("D_80003000", "gSlots")
        for path in ("config/symbols/us.txt", "config/symbols/game-us.txt"):
            with self.subTest(path=path):
                recorded = {path: "// recorded\ngSlots = 0x80003000; // size:0xC\n"}
                accepted, _, output = self.check(named, recorded)
                self.assertEqual(accepted, ["gSlots"], output)
                # the name is as strict as the placeholder it replaces, in both directions
                self.assert_refused("src/game/other.c names address 0x80003008 inside it", named,
                                    {**recorded, "src/game/other.c": "extern s32 D_80003008;\n"})
                self.assert_refused("src/game/other.c names address 0x80003000 inside it", self.UNIT,
                                    {**recorded, "src/game/other.c": "extern s32 gSlots;\n"})
                self.assert_refused("it lies inside 'gSlots' of src/game/other.c",
                                    self.declared(self.TYPE + "extern Slot D_80003004[];", "D_80003004"),
                                    {**recorded, "src/game/other.c": "extern s32 gSlots[8];\n"})

    def test_reads_the_symbols_of_the_linker_file(self):
        linker = "config/game/us-sdk.ld"
        for line in ("g_Library = 0x80003000;", "  g_Library = 0x80003008;", "D_80003000 = 0x80009000;"):
            with self.subTest(line=line):
                self.assert_refused(f"{linker} names", files={linker: f"/* symbols */\n{line}\n"})
        self.assert_refused(f"{linker} names address 0x80003004 inside it",
                            self.declared(self.CALLBACK + "extern SlotCallback D_80003000[2];"),
                            {linker: "g_Library = 0x80003004;\n"})
        # behind the 12 bytes of the element, in a comment, and an address that places a section
        for text in ("g_Library = 0x8000300c;\n", "/*\ng_Library = 0x80003000;\n*/\n",
                     "SECTIONS\n{\n    .data 0x80003000 (INFO) :\n    {\n    }\n}\n"):
            with self.subTest(text=text):
                accepted, _, output = self.check(self.UNIT, {linker: text})
                self.assertEqual(accepted, ["D_80003000"], output)
                self.assertNotIn("us-sdk.ld was not there", output)
        self.assertIn(f"({linker} was not there to be read)", self.check(self.UNIT)[2])

    def test_refuses_a_struct_around_one_shared_struct(self):
        inner = "typedef struct Inner { s32 id; s32 *data; } Inner;\ntypedef struct { Inner inner; } Box;\n"
        direct = self.declared(inner + "extern Box D_80003000;")
        callback = self.declared(inner + "typedef void (*Callback)(Box *);\nextern Callback D_80003000[];")
        for files in ({"include/inner.h": "struct Inner;\nvoid func_9(struct Inner *);\n"},
                      {"src/game/other.c": "typedef struct Inner { s32 id; s32 *data; } Inner;\n"}):
            with self.subTest(files=files):
                self.assert_refused("its struct only wraps one value", direct, files)
                self.assert_refused("'Box' in the signature of 'Callback' only wraps one value", callback, files)
        self.assert_accepted(direct)
        self.assert_accepted(callback)

    def test_a_struct_around_one_pointer_is_a_wrapper(self):
        for member, wraps in (
            ("Slot *p;", True),
            ("struct Slot const *const p;", True),
            ("Slot (*p)[4];", True),
            ("s32 (*p)[4];", True),
            ("Shared (*p)[4];", True),
            ("Slot *(*p)(Slot *);", True),
            ("void (*p)(Slot *, Slot *);", True),
            ("Slot *p[1];", True),
            ("SlotPointer p;", True),
            ("struct { s32 a; f32 b; } *p;", True),
            ("Slot *p[4];", False),
            ("void (*p[4])(Slot *);", False),
            ("s32 p[4];", False),
            ("Slot p;", False),
            ("Slot *p; s32 count;", False),
        ):
            with self.subTest(member=member):
                box = self.TYPE + "typedef Slot *SlotPointer;\ntypedef struct { " + member + " } Box;\n"
                direct = self.declared(box + "extern Box D_80003000;")
                callback = self.declared(box + "typedef void (*Callback)(Box *);\nextern Callback D_80003000[];")
                if wraps:
                    self.assert_refused("its struct only wraps one value", direct)
                    self.assert_refused("'Box' in the signature of 'Callback' only wraps one value", callback)
                else:
                    self.assert_accepted(direct)
                    self.assert_accepted(callback)

    def test_block_scope_externs_stay_findings(self):
        unit = '#include "shared.h"\n' + self.TYPE + "s32 func_1(void) {\n    extern Slot D_80003000[];\n    return D_80003000[0].id;\n}\n"
        self.assert_refused("block-scope extern 'D_80003000'", unit)


if __name__ == "__main__":
    unittest.main()
