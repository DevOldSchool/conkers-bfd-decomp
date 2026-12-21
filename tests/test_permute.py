from __future__ import annotations

import importlib.util
import io
import json
import subprocess
import sys
import tempfile
import unittest
from contextlib import redirect_stderr, redirect_stdout
from pathlib import Path
from unittest.mock import patch


ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "scripts"))
SPEC = importlib.util.spec_from_file_location(
    "permute_helper", ROOT / "scripts" / "permute.py"
)
assert SPEC is not None and SPEC.loader is not None
permute_helper = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(permute_helper)


class PermuteTests(unittest.TestCase):
    def test_compile_script_uses_the_units_own_compile_directives(self) -> None:
        plain = permute_helper.compile_script_flags("us", "void f(void) {}\n")
        self.assertNotIn("-Olimit", plain)
        self.assertIn("-g3", plain.split())
        raised = permute_helper.compile_script_flags(
            "us", "/* CONKER_COMPILE_WITH: -Olimit 2000 */\nvoid f(void) {}\n")
        self.assertEqual(plain + " -Olimit 2000", raised)
        without = permute_helper.compile_script_flags(
            "us", "/* CONKER_COMPILE_WITHOUT: -g3 */\nvoid f(void) {}\n")
        self.assertNotIn("-g3", without.split())

    def test_candidate_span_resolves_profile_macro_alias(self) -> None:
        content = (
            "#if PROFILE_US\n"
            "#define clear_region func_80001420\n"
            "#endif\n"
            "void clear_region(void) {\n    return;\n}\n"
        )

        start, end = permute_helper.candidate_function_span(
            content, "func_bootstrap_clear_region", "func_80001420"
        )

        self.assertEqual("void clear_region(void) {\n    return;\n}\n", content[start:end])

    def test_generates_declaration_order_and_lifetime_variants(self) -> None:
        function = (
            "void func_test(s32 arg0) {\n"
            "    s32 first;\n"
            "    s32 second;\n"
            "\n"
            "    first = arg0 | 1;\n"
            "    second = first & ~4;\n"
            "}\n"
        )

        variants = permute_helper.declaration_variants(function, 20)

        self.assertEqual(function, variants[0])
        self.assertTrue(
            any(
                variant.index("s32 second;") < variant.index("s32 first;")
                for variant in variants
                if "s32 second;" in variant and "s32 first;" in variant
            )
        )
        self.assertTrue(
            any("s32 first = arg0 | 1;" in variant for variant in variants)
        )
        self.assertEqual(len(variants), len(set(variants)))

    def test_budget_bounds_generated_variants(self) -> None:
        function = (
            "void func_test(void) {\n"
            "    s32 a;\n"
            "    s32 b;\n"
            "    s32 c;\n"
            "\n"
            "    a = 1;\n"
            "    b = 2;\n"
            "    c = 3;\n"
            "}\n"
        )

        self.assertEqual(3, len(permute_helper.declaration_variants(function, 3)))

    def test_lifetimes_are_not_starved_by_six_local_permutations(self) -> None:
        function = (
            "s32 func_test(void) {\n"
            + "".join(f"    s32 {name};\n" for name in "abcdef")
            + "\n"
            + "".join(f"    {name} = 1;\n" for name in "abcdef")
            + "    return a + b + c + d + e + f;\n}\n"
        )
        variants = permute_helper.source_variants(function, 250)
        self.assertTrue(any("s32 a = 1;" in v for v in variants[:5]))
        self.assertTrue(any("s32 f = 1;" in v for v in variants))
        self.assertLessEqual(len(variants), 250)
        self.assertEqual(len(variants), len(set(variants)))

    def test_pointer_and_project_typedef_declarations_participate(self) -> None:
        function = (
            "void func_test(GameState *arg0) {\n"
            "    GameCallback callback;\n"
            "    s32 *pointer;\n"
            "    s32 index;\n\n"
            "    callback = arg0->callback;\n"
            "    pointer = arg0->pointer;\n"
            "    index = 1;\n"
            "    callback(pointer, index);\n}\n"
        )
        variants = permute_helper.declaration_variants(function, 30)
        self.assertTrue(any("GameCallback callback = arg0->callback;" in v for v in variants))
        self.assertTrue(any("s32 * pointer = arg0->pointer;" in v or "s32 *pointer = arg0->pointer;" in v for v in variants))

    def test_lifetime_does_not_move_into_branch_or_self_initialization(self) -> None:
        for statement in (
            "    if (flag) {\n        value = 1;\n    }",
            "    if (flag)\n        value = 1;",
            "    value = value + 1;",
        ):
            function = "s32 func_test(s32 flag) {\n    s32 value;\n" + statement + "\n    return value;\n}\n"
            self.assertEqual([function], permute_helper.declaration_variants(function, 20))

    def test_source_variants_include_expression_and_assignment_forms(self) -> None:
        function = (
            "void func_test(void) {\n"
            "    value = value | mask;\n"
            "}\n"
        )

        variants = permute_helper.source_variants(function, 10)

        self.assertTrue(any("value |= mask;" in variant for variant in variants))
        self.assertTrue(any("mask | value" in variant for variant in variants))
        self.assertLessEqual(len(variants), 10)

    def test_tight_scopes_split_writes_and_disjoint_reuse(self) -> None:
        function = ("s32 func_test(s32 input) {\n"
                    "    s32 first;\n    s32 second;\n    s32 result;\n"
                    "    first = input + 1;\n    result = first * 2;\n"
                    "    second = input - 1;\n    second = second + 3;\n"
                    "    return result + second;\n}\n")
        variants = permute_helper.declaration_variants(function, 40)
        self.assertTrue(any("first_split" not in v and "second_split0 = second + 3" in v for v in variants))
        self.assertTrue(any("s32 second;" not in v and "first = input - 1" in v for v in variants))
        self.assertTrue(any("result = first * 2;\n    }" in v for v in variants))

    def test_new_lifetime_rules_reject_escaped_addresses_and_control_flow(self) -> None:
        from candidate_lifetimes import lifetime_variants
        for body in ("value = input; consume(&value); return value;",
                     "value = input; consume(&((value))); return value;",
                     "value = input; if (input) { value = 3; } return value;",
                     "value = input; goto end; end: return value;",
                     "value = input; while (input--) value++; return value;"):
            function = "s32 func_test(s32 input) {\n    s32 value;\n    " + body + "\n}\n"
            declarations = list(permute_helper.DECLARATION.finditer(function))
            self.assertEqual([], list(lifetime_variants(function, declarations)))

    def run_search(self, scores, *, exhaustive=False, stack_shapes=False, table_error=None):
        function = "s32 func_test(void) { return 1; }\n"
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            variants = [function.replace("1", str(i + 1)) for i in range(len(scores))]
            argv = ["permute.py", "us", "func_test", "--budget", str(len(scores))]
            if stack_shapes:
                argv.append("--stack-shapes")
            if exhaustive:
                argv.append("--exhaustive")
            source = root / "test.c"
            source.write_text(function)
            (root / "reference.o").write_bytes(b"independent reference")
            values = iter(scores)
            stdout, stderr = io.StringIO(), io.StringIO()

            def score_with_settings(*args):
                settings = args[3] / "diff_settings.py"
                self.assertTrue(settings.is_file())
                self.assertIn("config['arch'] = 'mips'", settings.read_text())
                value = next(values)
                if isinstance(value, Exception):
                    raise value
                return value

            with (patch.object(permute_helper, "ROOT", root),
                  patch.object(permute_helper, "work_item", return_value=({"overlay": "game"} if table_error else {}, "func_test")),
                  patch.object(permute_helper.candidate_tables, "verify_candidate", side_effect=table_error),
                  patch.object(permute_helper, "active_candidate_content", return_value=(root / "test.c", function)),
                  patch.object(permute_helper, "source_variants", return_value=variants),
                  patch.object(permute_helper, "stack_source_variants", return_value=variants),
                  patch.object(permute_helper.diff, "ensure_reference_function", return_value=root / "reference.s"),
                  patch.object(permute_helper.diff, "reference_object", return_value=root / "reference.o"),
                  patch.object(permute_helper.diff, "expected_function_size", return_value=4),
                  patch.object(permute_helper, "score_candidate", side_effect=score_with_settings) as scorer,
                  patch.object(sys, "argv", argv), redirect_stdout(stdout), redirect_stderr(stderr)):
                status = permute_helper.main()
            output = root / "build/us/permute/func_test"
            self.search_output = stdout.getvalue() + stderr.getvalue()
            self.best_saved = (output / "best.c").exists()
            self.assertEqual(function, source.read_text())
            return status, scorer.call_count, json.loads((output / "search-report.json").read_text())

    def test_table_failure_does_not_save_or_accept_instruction_zero(self):
        status, calls, report = self.run_search([0], table_error=ValueError("case target differs"))
        self.assertEqual((2, 1, "table_gate_failure"), (status, calls, report["stop_reason"]))
        self.assertEqual(1, report["compiled"])
        self.assertIsNone(report["best_score"])
        self.assertFalse(self.best_saved)

    def test_stack_probe_stops_on_first_neutral_or_worse_shape(self):
        for scores, calls in (([17, 17, 0], 2), ([17, 20, 0], 2), ([17, 8, 8, 0], 3)):
            status, actual, report = self.run_search(scores, stack_shapes=True)
            self.assertEqual((1, calls, "stack_shape_no_improvement"),
                             (status, actual, report["stop_reason"]))
            self.assertEqual("stack_shapes", report["strategy"])

    def test_identical_nonmatch_search_is_reused(self) -> None:
        function = "s32 func_test(void) { return 1; }\n"
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            source = root / "test.c"
            source.write_text(function)
            reference = root / "reference.o"
            reference.write_bytes(b"raw reference")
            with (patch.object(permute_helper, "ROOT", root),
                  patch.object(permute_helper, "work_item", return_value=({}, "func_test")),
                  patch.object(permute_helper, "active_candidate_content", return_value=(source, function)),
                  patch.object(permute_helper, "source_variants", return_value=[function]),
                  patch.object(permute_helper.diff, "ensure_reference_function", return_value=root / "reference.s"),
                  patch.object(permute_helper.diff, "reference_object", return_value=reference),
                  patch.object(permute_helper.diff, "expected_function_size", return_value=4),
                  patch.object(permute_helper, "score_candidate", return_value=10) as scorer,
                  patch.object(sys, "argv", ["permute.py", "us", "func_test"]),
                  redirect_stdout(io.StringIO())):
                self.assertEqual(1, permute_helper.main())
                self.assertEqual(1, permute_helper.main())
                self.assertEqual(1, scorer.call_count)
                reference.write_bytes(b"changed raw reference")
                self.assertEqual(1, permute_helper.main())
                self.assertEqual(2, scorer.call_count)

    def test_plateau_stops_at_32_and_exhaustive_preserves_full_budget(self) -> None:
        status, calls, report = self.run_search([10] * 80)
        self.assertEqual((1, 32, "plateau"), (status, calls, report["stop_reason"]))
        status, calls, report = self.run_search([10] * 80, exhaustive=True)
        self.assertEqual((1, 80, "variants_exhausted"), (status, calls, report["stop_reason"]))

    def test_improvement_extends_search_until_later_exact_variant(self) -> None:
        status, calls, report = self.run_search([10] * 23 + [5] * 16 + [0] + [3] * 40)
        self.assertEqual((0, 40, 0), (status, calls, report["best_score"]))
        self.assertEqual("exact", report["stop_reason"])

    def test_invalid_variants_also_consume_the_plateau_budget(self) -> None:
        status, calls, report = self.run_search([subprocess.CalledProcessError(1, "compiler")] * 80)
        self.assertEqual((1, 32, 32), (status, calls, report["invalid"]))
        self.assertIsNone(report["best_score"])
        self.assertFalse(self.best_saved)
        self.assertIn("no scored candidates", self.search_output)
        self.assertNotIn("CURRENT (None)", self.search_output)
        self.assertNotIn("saved to", self.search_output)

    def test_scorer_failure_stops_search_and_preserves_measured_best(self) -> None:
        status, calls, report = self.run_search([
            10, permute_helper.PermuteError("asm-differ exited 1"), 0,
        ])
        self.assertEqual((2, 2), (status, calls))
        self.assertEqual("tooling_failure", report["stop_reason"])
        self.assertEqual("asm-differ exited 1", report["error"])
        self.assertEqual(0, report["invalid"])
        self.assertEqual(10, report["best_score"])
        self.assertTrue(self.best_saved)

    def test_first_scorer_failure_does_not_claim_a_best_candidate(self) -> None:
        status, calls, report = self.run_search([
            permute_helper.PermuteError("could not launch asm-differ"), 0,
        ])
        self.assertEqual((2, 1, 0), (status, calls, report["invalid"]))
        self.assertEqual("tooling_failure", report["stop_reason"])
        self.assertIsNone(report["best_score"])
        self.assertFalse(self.best_saved)
        self.assertNotIn("saved to", self.search_output)

    def test_score_candidate_separates_compile_errors_from_scoring_errors(self) -> None:
        compile_error = subprocess.CalledProcessError(1, "compiler")
        outcomes = (
            (compile_error, subprocess.CalledProcessError, None),
            (subprocess.CompletedProcess([], 1, "", "Unable to find diff_settings.py"),
             permute_helper.PermuteError, "Unable to find diff_settings.py"),
            (subprocess.CompletedProcess([], 0, "not-json", ""),
             permute_helper.PermuteError, "invalid JSON match evidence"),
            (OSError("scorer missing"), permute_helper.PermuteError, None),
        )
        for outcome, error_type, log_text in outcomes:
            with self.subTest(outcome=outcome), tempfile.TemporaryDirectory() as temporary:
                directory = Path(temporary)
                compile_failure = outcome is compile_error
                results = [outcome] if compile_failure else [subprocess.CompletedProcess([], 0), outcome]
                with (
                    patch.object(permute_helper.subprocess, "run", side_effect=results) as run,
                    self.assertRaises(error_type),
                ):
                    permute_helper.score_candidate(
                        "us", "func_test", "void func_test(void) {}\n", directory,
                        directory / "reference.o", 16,
                    )
                self.assertEqual(1 if compile_failure else 2, run.call_count)
                if not compile_failure:
                    command = run.call_args.args[0]
                    self.assertFalse(run.call_args.kwargs["check"])
                    self.assertEqual("4", command[command.index("--max-lines") + 1])
                if log_text is not None:
                    self.assertIn(log_text, (directory / "scoring-failure.log").read_text())

    def test_improved_best_is_persisted_before_a_later_process_failure(self) -> None:
        function = "void func_test(void) {\n    value = value | mask;\n}\n"
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            source = root / "src" / "game" / "test.c"
            source.parent.mkdir(parents=True)
            source.write_text(function, encoding="utf-8")
            (root / "reference.o").write_bytes(b"independent raw reference")
            with (
                patch.object(permute_helper, "ROOT", root),
                patch.object(
                    permute_helper, "work_item", return_value=({}, "func_test")
                ),
                patch.object(
                    permute_helper,
                    "active_candidate_content",
                    return_value=(source, function),
                ),
                patch.object(
                    permute_helper.diff,
                    "ensure_reference_function",
                    return_value=root / "reference.s",
                ),
                patch.object(
                    permute_helper.diff,
                    "reference_object",
                    return_value=root / "reference.o",
                ),
                patch.object(
                    permute_helper.diff,
                    "expected_function_size",
                    return_value=4,
                ),
                patch.object(
                    permute_helper,
                    "score_candidate",
                    side_effect=(20, RuntimeError("killed")),
                ),
                patch.object(
                    sys,
                    "argv",
                    ["permute.py", "us", "func_test", "--budget", "2"],
                ),
                redirect_stdout(io.StringIO()),
                self.assertRaisesRegex(RuntimeError, "killed"),
            ):
                permute_helper.main()

            best = root / "build" / "us" / "permute" / "func_test" / "best.c"
            self.assertEqual(function, best.read_text(encoding="utf-8"))


if __name__ == "__main__":
    unittest.main()
