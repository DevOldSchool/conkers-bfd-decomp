from __future__ import annotations

import importlib.util
import sys
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "scripts"))
SPEC = importlib.util.spec_from_file_location(
    "candidate_rewrites", ROOT / "scripts" / "candidate_rewrites.py"
)
assert SPEC is not None and SPEC.loader is not None
rewrites = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = rewrites
SPEC.loader.exec_module(rewrites)


class CandidateRewriteTests(unittest.TestCase):
    def test_generates_compound_and_commutative_forms(self) -> None:
        function = "void func_test(void) {\n    value = value | mask;\n}\n"

        variants = rewrites.rewrite_variants([function], 10)

        self.assertTrue(any("value |= mask;" in variant for variant in variants))
        self.assertTrue(any("mask | value" in variant for variant in variants))
        self.assertEqual(len(variants), len(set(variants)))

    def test_rewrite_budget_is_strict(self) -> None:
        function = "void func_test(void) { value = value | mask; }\n"
        self.assertEqual(2, len(rewrites.rewrite_variants([function], 2)))

    def test_preserves_declarations_casts_and_operator_precedence(self) -> None:
        function = """\
s32 func_test(s32 *arg0, s32 a, s32 b, s32 c) {
    GameState *state;
    s32 value;
    value = a + b * c;
    return *(s32 *)((u8 *)arg0 + 4) + value;
}
"""
        variants = rewrites.swap_commutative_expressions(function)
        self.assertTrue(any("a + c * b" in v for v in variants))
        self.assertTrue(any("4 + (u8 *)arg0" in v for v in variants))
        for variant in variants:
            self.assertIn("s32 *arg0", variant)
            self.assertIn("GameState *state;", variant)
            self.assertNotIn("b + a * c", variant)
            self.assertNotIn("(u8 *)4", variant)

    def test_does_not_rewrite_literals_comments_or_side_effecting_operands(self) -> None:
        function = """\
s32 func_test(s32 a, s32 b) {
    /* a + b and s32 *arg0 */
    text = "a + b";
    return next() + b++;
}
"""
        self.assertEqual([], rewrites.swap_commutative_expressions(function))

    def test_assignment_rewrites_ignore_comment_lines(self) -> None:
        function = "void func_test(void) {\n/*\n    value = value | mask;\n*/\n}\n"
        self.assertEqual([], rewrites.assignment_form_variants(function))

    def test_unknown_syntax_is_left_untouched(self) -> None:
        for expression in ("a ? b + c : d", "(UnknownType)a + b"):
            function = f"s32 func_test(void) {{ return {expression}; }}"
            self.assertEqual([], rewrites.swap_commutative_expressions(function))

    def test_integer_rewrites_preserve_values_across_precedence_boundaries(self) -> None:
        for expression in ("a + b * c", "a * b + c", "a - b + c", "a + b | c", "a & b ^ c", "(a + b) * c"):
            function = f"s32 func_test(s32 a, s32 b, s32 c) {{ return {expression}; }}"
            for variant in rewrites.swap_commutative_expressions(function):
                rewritten = variant.split("return ", 1)[1].split(";", 1)[0]
                for values in ({"a": 2, "b": 3, "c": 5}, {"a": -5, "b": 7, "c": -2}):
                    self.assertEqual(eval(expression, {"__builtins__": {}}, values), eval(rewritten, {"__builtins__": {}}, values))

    def test_rewrites_saturate_without_growing_parentheses(self) -> None:
        function = "s32 func_test(s32 a, s32 b) { return a + b; }"
        variants = rewrites.rewrite_variants([function], 250)
        self.assertEqual(2, len(variants))
        self.assertTrue(all(v.count("(") == function.count("(") for v in variants))


if __name__ == "__main__":
    unittest.main()
