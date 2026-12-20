from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import starter_types as st


class StarterTests(unittest.TestCase):
    def test_vector_and_record(self):
        body = """void f(void) {
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    s16 sp14;
    s32 spC;
    g(&sp18, sp20, &spC, sp14); /* sp20 */
}
"""
        result = st.group(st.group(body, "sp18", True), "spC:sp14")
        self.assertIn("u8 pad10[0x4];", result)
        self.assertIn("g(&vec18[0], vec18[2], &recordC.spC, recordC.sp14); /* sp20 */", result)
        with self.assertRaises(ValueError):
            st.group(body.replace("f32 sp1C", "s32 sp1C"), "sp18", True)
        with self.assertRaises(ValueError):
            st.group(body.replace("s32 spC", "MyType sp10;\n    s32 spC"), "spC:sp14")

    def test_padded_and_raw_accesses(self):
        prefix = "typedef struct { u8 pad[0xC]; s16 value; } View;\n"
        body = "M2C_FIELD(p, f32 *, 4) = ((View *)(p))->value;"
        decl, use = st.fields_for(prefix, body, "f", "p")
        self.assertIn("u8 pad8[0x4];", decl)
        self.assertIn("s16 fieldC;", decl)
        self.assertEqual(use, "((View_f_p *)p)->field4 = ((View_f_p *)p)->fieldC;")
        with self.assertRaises(ValueError):
            st.fields_for(prefix, body + "M2C_FIELD(p, u32 *, 0xC)", "f", "p")

    def test_signatures_require_agreement(self):
        body = "void f(void) { func_A(g(0, 1)); }"
        sig = "s32 func_A(s16);"
        self.assertIn(sig, st.add_signatures("", body, sig))
        for evidence in [sig + "void func_A(u8);", "void func_A(void);", "static void func_A(s16);"]:
            self.assertEqual("", st.add_signatures("", body, evidence))

    def test_peer_locals_are_not_declaration_evidence(self):
        prefix = """extern u8 colors[3];
void peer(void) {
    s32 sp18;
    if (1) { s32 *p; }
}
struct Item { s32 sp18; };
extern u8 other[4];
"""
        body = "void f(void) { struct { s32 x; s32 y; } sp18; g(&sp18); }"
        self.assertEqual([], list(st.checks(prefix, body, {}, {"colors": 3, "other": 4})))
        self.assertIn("storage unknown", next(st.checks(prefix, body, {}, {"sp18": 8})))
        with self.assertRaises(ValueError):
            st.advance(prefix, "void f(void) { Custom *p; p += 8; }", "p", 8)

    def test_scope_handles_braces_in_strings_and_comments(self):
        prefix = 'void peer(void) { puts("}"); /* } */ u8 hidden[3]; } extern s16 good[2];'
        self.assertEqual([], list(st.checks(prefix, "", {}, {"good": 4})))
        self.assertIn("storage unknown", next(st.checks(prefix, "", {}, {"hidden": 3})))
        self.assertEqual("", st.file_scope("void peer(void) { s32 sp18;"))
        self.assertEqual("", st.file_scope("} s32 sp18;"))

    def test_indexed_scalar(self):
        self.assertIn("single declared object", next(st.checks("extern u8 *a;", "p = (&a)[i];", {}, {})))
        self.assertEqual([], list(st.checks("extern s8 a;", "p = (&a)[0];", {}, {})))

    def test_complete_extern_and_pointer_walk(self):
        prefix = "extern u8 a[]; extern u8 a[4];"
        self.assertIn("storage 4", next(st.checks(prefix, "", {}, {"a": 16})))
        self.assertEqual([], list(st.checks("", "u8 **p; p++;", {"p": 4}, {})))
        body = "Command *p; f(p + 8);"
        self.assertIn("[64]", next(st.checks("", body, {"p": 8}, {}, {"p": 8})))
        with self.assertRaises(ValueError):
            st.advance("", "u32 *p; *p += 8;", "p", 4)

    def test_mixed_updates_do_not_hide_a_stride_error(self):
        prefix = "s32 *p; "
        body = "p += 2U; p += (8);"
        self.assertIn("[8, 32]", next(st.checks(prefix, body, {"p": 8}, {})))
        self.assertEqual(st.advance(prefix, "p += (8U);", "p", 8), "p += (2U);")
        for expr in ["p += n;", "p += (2 + 6);"]:
            self.assertIn("unknown", next(st.checks(prefix, "p += 2; " + expr, {"p": 8}, {})))
            with self.assertRaises(ValueError):
                st.advance(prefix, "p += 2; " + expr, "p", 8)

    def test_stride_and_extent(self):
        prefix = "extern u16 buttons[]; extern s8 slots[4];"
        body = "s32 *p; s32 i; p += 8; i += 2; x = i + buttons; /* p += 2; */"
        issues = list(st.checks(prefix, body, {"p": 8, "buttons": 2}, {"slots": 16}))
        self.assertEqual(len(issues), 3)
        self.assertIn("[4]", issues[0])
        self.assertIn("[32]", issues[1])
        self.assertIn("storage 4", issues[2])
        fixed = st.advance(prefix, body, "p", 8)
        self.assertIn("p += 2;", fixed)
        self.assertEqual([], list(st.checks(prefix, fixed, {"p": 8, "buttons": 4}, {"slots": 4})))
        with self.assertRaises(ValueError):
            st.advance(prefix, body, "p", 3)
        self.assertIn("unknown", next(st.checks(prefix, "", {}, {"buttons": 12})))
