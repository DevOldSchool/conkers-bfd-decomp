from __future__ import annotations

import importlib.util
import io
import json
import sys
import tempfile
import unittest
from contextlib import redirect_stdout
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch


ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "scripts"))
SPEC = importlib.util.spec_from_file_location("project_state", ROOT / "scripts" / "project_state.py")
assert SPEC is not None and SPEC.loader is not None
project_state = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(project_state)


class ProjectStateTests(unittest.TestCase):
    def test_current_inventory_includes_the_first_game_work_item(self) -> None:
        _, functions = project_state.validate_project()
        entry = next(
            entry for entry in functions if entry["symbol"] == "func_15000AC0"
        )
        us_record = entry["regions"]["us"]

        self.assertEqual(entry["overlay"], "game")
        self.assertEqual(us_record["symbol"], "level_texture_orbit_reset")
        self.assertEqual(us_record["vram"], "0x15000AC0")
        self.assertEqual(us_record["state"], "matched")
        self.assertEqual(us_record["evidence"]["current_differences"], 0)

    def test_current_summary_is_consistent_with_the_inventory(self) -> None:
        _, functions = project_state.validate_project()
        result = project_state.summary(functions)

        self.assertEqual(result["active_regions"], ["us"])
        self.assertEqual(result["future_regions"], ["eu"])
        self.assertEqual(result["known_functions"], len(functions))
        files = result["naming"]["files"]
        units = project_state.load_json(project_state.SOURCE_UNITS_FILE)["source_units"]
        self.assertEqual(files["total"], sum(
            "us" in unit["regions"] and unit["source"].startswith("src/game/") for unit in units
        ))
        self.assertIn(f"| GAME files | {files['named']:,} | {files['total']:,} |",
                      project_state.render_markdown(result))
        self.assertEqual(
            result["target_matched"],
            sum(project_state.is_complete(entry) for entry in functions),
        )
        self.assertEqual(
            result["target_matched"] + result["target_remaining"],
            result["known_functions"],
        )
        self.assertEqual(
            sum(values["known_functions"] for values in result["overlays"].values()),
            result["known_functions"],
        )
        code_bytes = result["code_bytes"]
        self.assertEqual(
            code_bytes["matched_bytes"],
            sum(
                values["matched_bytes"]
                for values in code_bytes["overlays"].values()
            ),
        )
        self.assertEqual(
            code_bytes["matched_bytes"],
            sum(
                code_bytes["regions"][region]["matched_bytes"]
                for region in project_state.TARGET_REGIONS
            ),
        )
        self.assertEqual(
            code_bytes["library_text_bytes"],
            sum(
                values["library_text_bytes"]
                for values in code_bytes["overlays"].values()
            ),
        )
        self.assertLessEqual(
            code_bytes["library_text_bytes"], code_bytes["matched_bytes"]
        )
        self.assertLessEqual(code_bytes["matched_bytes"], code_bytes["total_bytes"])
        for counts in result["regions"].values():
            self.assertEqual(sum(counts.values()), result["known_functions"])

    def test_merged_size_does_not_double_count_overlapping_ranges(self) -> None:
        self.assertEqual(project_state.merged_size([(0x10, 0x20), (0x18, 0x28)]), 0x18)

    def test_code_progress_counts_the_active_us_target(self) -> None:
        functions = [
            {
                "overlay": "game",
                "symbol": "func_test",
                "source": "src/game/func_test.c",
                "regions": {
                    "us": {"state": "matched", "vram": "0x15000010"},
                    "eu": {"state": "candidate", "vram": "0x15000014"},
                },
            }
        ]
        units = [
            {
                "source": "src/game/func_test.c",
                "functions": ["func_test"],
                "regions": {
                    "us": {"start": "0x10", "end": "0x20"},
                    "eu": {"start": "0x14", "end": "0x28"},
                },
            }
        ]
        ranges = {
            "main": {"us": (0, 0x100), "eu": (0, 0x100)},
            "game": {"us": (0, 0x100), "eu": (0, 0x100)},
        }

        result = project_state.code_progress(functions, units, ranges)

        self.assertEqual(result["matched_bytes"], 0x10)
        self.assertEqual(result["fully_matched_source_unit_bytes"], 0x10)
        self.assertEqual(result["regions"]["us"]["matched_bytes"], 0x10)
        self.assertEqual(result["regions"]["eu"]["matched_bytes"], 0)

    def test_code_progress_counts_a_matched_function_in_a_mixed_unit(self) -> None:
        functions = [
            {
                "overlay": "game",
                "symbol": "func_matched",
                "regions": {
                    "us": {"state": "matched", "vram": "0x15000010"},
                },
            },
            {
                "overlay": "game",
                "symbol": "func_asm",
                "regions": {
                    "us": {"state": "raw_asm", "vram": "0x15000020"},
                },
            },
        ]
        units = [
            {
                "source": "src/game/mixed.c",
                "functions": ["func_matched", "func_asm"],
                "regions": {"us": {"start": "0x10", "end": "0x30"}},
            }
        ]
        ranges = {
            "main": {"us": (0, 0x100), "eu": (0, 0x100)},
            "game": {"us": (0, 0x100), "eu": (0, 0x100)},
        }

        result = project_state.code_progress(functions, units, ranges)

        self.assertEqual(result["matched_bytes"], 0x10)
        self.assertEqual(result["fully_matched_source_unit_bytes"], 0)
        self.assertEqual(result["overlays"]["game"]["matched_bytes"], 0x10)

    def test_code_progress_counts_archive_text_in_both_byte_metrics(self) -> None:
        functions = [
            {
                "overlay": "game",
                "symbol": "func_test",
                "regions": {"us": {"state": "matched", "vram": "0x15000010"}},
            }
        ]
        units = [
            {
                "source": "src/game/func_test.c",
                "functions": ["func_test"],
                "regions": {"us": {"start": "0x10", "end": "0x20"}},
            }
        ]
        ranges = {
            "main": {"us": (0, 0x100), "eu": (0, 0x100)},
            "game": {"us": (0, 0x100), "eu": (0, 0x100)},
        }
        library_ranges = {"main": {"us": [(0x20, 0x40)]}}

        result = project_state.code_progress(
            functions, units, ranges, library_ranges
        )

        self.assertEqual(result["matched_bytes"], 0x30)
        self.assertEqual(result["fully_matched_source_unit_bytes"], 0x30)
        self.assertEqual(result["library_text_bytes"], 0x20)
        self.assertEqual(result["overlays"]["main"]["matched_bytes"], 0x20)

    def test_code_progress_rejects_archive_overlap_with_a_source_unit(self) -> None:
        functions = [
            {
                "overlay": "main",
                "symbol": "func_test",
                "regions": {"us": {"state": "matched", "vram": "0x80000010"}},
            }
        ]
        units = [
            {
                "source": "src/main/func_test.c",
                "functions": ["func_test"],
                "regions": {"us": {"start": "0x10", "end": "0x30"}},
            }
        ]
        ranges = {
            "main": {"us": (0, 0x100), "eu": (0, 0x100)},
            "game": {"us": (0, 0x100), "eu": (0, 0x100)},
        }

        with self.assertRaisesRegex(project_state.ProjectStateError, "overlaps"):
            project_state.code_progress(
                functions,
                units,
                ranges,
                {"main": {"us": [(0x20, 0x40)]}},
            )

    def test_mapped_library_text_ranges_use_the_next_map_boundary(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            profile_us = root / "config" / "profiles" / "us.yaml"
            profile_us.parent.mkdir(parents=True)
            profile_us.write_text(
                "      - [0x10, asm]\n"
                "      - [0x20, lib, library, object, .text]\n"
                "      - [0x30, lib, library, object, .data]\n"
                "      - [0x40, asm]\n",
                encoding="utf-8",
            )
            (root / "config" / "profiles" / "eu.yaml").write_text(
                "      - [0x10, asm]\n", encoding="utf-8"
            )
            game_maps = root / "config" / "game"
            game_maps.mkdir(parents=True)
            for region in project_state.KNOWN_REGIONS:
                (game_maps / f"{region}.yaml").write_text(
                    "      - [0x0, asm]\n", encoding="utf-8"
                )
            original_root = project_state.ROOT
            try:
                project_state.ROOT = root
                ranges = project_state.mapped_library_text_ranges(
                    {
                        "main": {"us": (0x10, 0x50), "eu": (0x10, 0x50)},
                        "game": {"us": (0, 0x50), "eu": (0, 0x50)},
                    }
                )
            finally:
                project_state.ROOT = original_root

        self.assertEqual(ranges["main"]["us"], [(0x20, 0x30)])

    def test_rejects_unknown_overlay(self) -> None:
        entry = {
            "overlay": "unknown",
            "symbol": "func_12345678",
            "regions": {
                "us": {"state": "raw_asm", "symbol": "func_12345678", "vram": "0x80000000"},
                "eu": {"state": "raw_asm", "symbol": "func_12345678", "vram": "0x80000000"},
            },
        }
        with self.assertRaises(project_state.ProjectStateError):
            project_state.validate_functions({"schema_version": 1, "functions": [entry]})

    def test_match_requires_zero_difference_evidence(self) -> None:
        entry = {
            "symbol": "func_12345678",
            "regions": {
                "us": {"state": "matched", "symbol": "func_12345678", "vram": "0x80000000", "evidence": {"current_differences": 1}},
                "eu": {"state": "raw_asm", "symbol": "func_12345678", "vram": "0x80000000"},
            },
        }
        with self.assertRaises(project_state.ProjectStateError):
            project_state.validate_functions({"schema_version": 1, "functions": [entry]})

    def test_active_match_only_needs_us(self) -> None:
        entry = {
            "symbol": "func_12345678",
            "regions": {
                "us": {"state": "matched", "symbol": "func_12345678", "vram": "0x80000000", "evidence": {"current_differences": 0, "rom_sha1": "a", "verified_revision": "b"}},
                "eu": {"state": "candidate", "symbol": "func_12345678", "vram": "0x80000000"},
            },
        }
        self.assertTrue(project_state.is_complete(entry))

    def test_deferred_function_requires_a_reason_and_revision(self) -> None:
        entry = {
            "symbol": "func_12345678",
            "deferred": {"reason": "", "recorded_revision": "working-tree"},
            "regions": {
                "us": {
                    "state": "raw_asm",
                    "symbol": "func_12345678",
                    "vram": "0x80000000",
                }
            },
        }
        with self.assertRaisesRegex(project_state.ProjectStateError, "needs a reason"):
            project_state.validate_functions(
                {"schema_version": 1, "functions": [entry]}
            )

    def test_completed_source_requires_an_exact_c_map_entry(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            source = root / "src" / "main" / "test.c"
            source.parent.mkdir(parents=True)
            source.write_text("void func_test(void) {}\n", encoding="utf-8")
            profile = root / "config" / "profiles" / "us.yaml"
            profile.parent.mkdir(parents=True)
            profile.write_text(
                "      - [0x10, c, main/test]\n      - [0x20, asm]\n",
                encoding="utf-8",
            )
            overlays = root / "config" / "overlays.json"
            overlays.write_text(
                json.dumps(
                    {
                        "schema_version": 1,
                        "overlays": {
                            overlay: {
                                "code_ranges": {
                                    region: {"start": "0x0", "end": "0x100"}
                                    for region in project_state.KNOWN_REGIONS
                                }
                            }
                            for overlay in project_state.OVERLAYS
                        },
                    }
                ),
                encoding="utf-8",
            )
            function = {
                "symbol": "func_test",
                "source": "src/main/test.c",
                "regions": {"us": {"state": "matched"}},
            }
            unit = {
                "source": "src/main/test.c",
                "functions": ["func_test"],
                "integration": "c",
                "boundary_evidence": {
                    "us": {
                        "kind": "object_symbols",
                        "reference": "review/test-object-symbols",
                        "reviewed": True,
                    }
                },
                "regions": {"us": {"state": "complete", "start": "0x10", "end": "0x20"}},
            }
            original_root = project_state.ROOT
            original_overlays = project_state.OVERLAYS_FILE
            try:
                project_state.ROOT = root
                project_state.OVERLAYS_FILE = overlays
                project_state.validate_source_units(
                    {"schema_version": 1, "source_units": [unit]},
                    [function],
                )
                function["overlay"] = "game"
                with self.assertRaisesRegex(project_state.ProjectStateError, "overlay-compatible"):
                    project_state.validate_source_units(
                        {"schema_version": 1, "source_units": [unit]}, [function]
                    )
                del function["overlay"]
                profile.write_text("      - [0x10, asm]\n      - [0x20, asm]\n", encoding="utf-8")
                with self.assertRaises(project_state.ProjectStateError):
                    project_state.validate_source_units(
                        {"schema_version": 1, "source_units": [unit]},
                        [function],
                    )
                unit["regions"]["us"]["end"] = "0x18"
                profile.write_text(
                    "      - [0x10, c, main/test]\n      - [0x18, asm]\n",
                    encoding="utf-8",
                )
                with self.assertRaises(project_state.ProjectStateError):
                    project_state.validate_source_units(
                        {"schema_version": 1, "source_units": [unit]},
                        [function],
                    )
            finally:
                project_state.ROOT = original_root
                project_state.OVERLAYS_FILE = original_overlays

    def test_completed_source_requires_reviewed_boundary_evidence(self) -> None:
        function = {
            "symbol": "func_test",
            "source": "src/main/test.c",
            "regions": {
                "us": {
                    "state": "matched",
                    "symbol": "func_test",
                    "vram": "0x15000010",
                    "evidence": {
                        "current_differences": 0,
                        "rom_sha1": "a",
                        "verified_revision": "review",
                    },
                }
            },
        }
        unit = {
            "source": "src/main/test.c",
            "functions": ["func_test"],
            "integration": "c",
            "regions": {"us": {"state": "complete", "start": "0x10", "end": "0x20"}},
        }

        with self.assertRaisesRegex(project_state.ProjectStateError, "lacks reviewed boundary evidence"):
            project_state.validate_source_units(
                {"schema_version": 1, "source_units": [unit]}, [function]
            )

    def test_next_reports_only_ready_members_of_a_reviewed_game_unit(self) -> None:
        source = "src/game/test.c"
        functions = [
            {
                "symbol": symbol,
                "source": source,
                "overlay": "game",
                "regions": {"us": {"state": state, "symbol": symbol, "vram": vram}},
            }
            for symbol, state, vram in (
                ("func_matched", "matched", "0x15000000"),
                ("func_ready", "raw_asm", "0x15000010"),
                ("func_deferred", "raw_asm", "0x15000028"),
            )
        ]
        functions[2]["deferred"] = {
            "reason": "register allocation",
            "recorded_revision": "working-tree",
            "candidate_preserved": True,
        }
        unit = {
            "source": source,
            "functions": [entry["symbol"] for entry in functions],
            "integration": "mixed",
            "regions": {"us": {"start": "0x0", "end": "0x40", "state": "in_progress"}},
        }
        output = io.StringIO()
        with (
            patch.object(project_state, "validate_project", return_value=({}, functions)),
            patch.object(project_state, "load_json", return_value={}),
            patch.object(project_state, "validate_source_units", return_value=[unit]),
            redirect_stdout(output),
        ):
            project_state.next_function()

        # The deferred member still bounds the preceding function's byte span.
        self.assertEqual(
            ["func_ready (src/game/test.c; us=func_ready; size=24 bytes)"],
            [line for line in output.getvalue().splitlines() if not line.startswith("#")],
        )

    def test_next_orders_functions_by_size_then_symbol(self) -> None:
        functions = [
            {
                "symbol": "func_large",
                "source": "src/game/test.c",
                "overlay": "game",
                "regions": {
                    "us": {
                        "state": "raw_asm",
                        "symbol": "func_large",
                        "vram": "0x15000000",
                    }
                },
            },
            {
                "symbol": "func_small_b",
                "source": "src/game/test.c",
                "overlay": "game",
                "regions": {
                    "us": {
                        "state": "raw_asm",
                        "symbol": "func_small_b",
                        "vram": "0x15000008",
                    }
                },
            },
            {
                "symbol": "func_small_a",
                "source": "src/game/unassigned.c",
                "overlay": "game",
                "regions": {
                    "us": {
                        "state": "raw_asm",
                        "symbol": "func_small_a",
                        "vram": "0x15000100",
                        "size_bytes": 4,
                    }
                },
            },
        ]
        units = [
            {
                "source": "src/game/test.c",
                "functions": ["func_large", "func_small_b"],
                "regions": {"us": {"start": "0x0", "end": "0xC"}},
            }
        ]
        output = io.StringIO()
        with (
            patch.object(project_state, "validate_project", return_value=({}, functions)),
            patch.object(project_state, "load_json", return_value={}),
            patch.object(project_state, "validate_source_units", return_value=units),
            redirect_stdout(output),
        ):
            project_state.next_function()

        lines = [
            line
            for line in output.getvalue().splitlines()
            if not line.startswith("#")
        ]
        self.assertEqual(
            ["func_small_a", "func_small_b", "func_large"],
            [line.split()[0] for line in lines],
        )
        self.assertIn("./conker m2c <work-item-id>", output.getvalue())
        self.assertIn("size=4 bytes", lines[0])
        self.assertIn("size=4 bytes", lines[1])
        self.assertIn("size=8 bytes", lines[2])

    def test_next_one_details_prints_bounded_local_context(self) -> None:
        function = {
            "symbol": "func_small",
            "source": "src/game/effects/test.c",
            "overlay": "game",
            "regions": {
                "us": {
                    "state": "raw_asm",
                    "symbol": "func_small",
                    "vram": "0x15000000",
                    "size_bytes": 20,
                }
            },
        }
        with tempfile.TemporaryDirectory() as temporary_directory:
            root = Path(temporary_directory)
            source = root / "src" / "game" / "effects" / "test.c"
            assembly = (
                root
                / "asm"
                / "nonmatchings"
                / "effects"
                / "test"
                / "func_small.s"
            )
            caller = root / "reference" / "game" / "us" / "asm" / "caller.s"
            source.parent.mkdir(parents=True)
            assembly.parent.mkdir(parents=True)
            caller.parent.mkdir(parents=True)
            source.write_text(
                '#include "types.h"\n\n'
                'extern s32 D_test;\n\n'
                '#pragma GLOBAL_ASM("asm/nonmatchings/effects/test/func_small.s")\n',
                encoding="utf-8",
            )
            assembly.write_text("glabel func_small\n    jr $ra\n", encoding="utf-8")
            caller.write_text(
                "    or         $a0, $s0, $zero\n"
                "    addiu      $a1, $zero, 1\n"
                "    or         $a2, $zero, $zero\n"
                "    jal        func_small\n"
                "     nop\n",
                encoding="utf-8",
            )
            output = io.StringIO()
            with (
                patch.object(project_state, "ROOT", root),
                patch.object(
                    project_state,
                    "validate_project",
                    return_value=({}, [function]),
                ),
                patch.object(project_state, "load_json", return_value={}),
                patch.object(project_state, "validate_source_units", return_value=[]),
                redirect_stdout(output),
            ):
                project_state.next_function(SimpleNamespace(one=True, details=True))

        details = output.getvalue()
        self.assertIn("work-item: func_small", details)
        self.assertIn("allowed-edit: src/game/effects/test.c", details)
        self.assertIn("target-file-dirty: unknown", details)
        self.assertIn("source-unit-state: not-reviewed", details)
        self.assertIn("post-match-action: stop", details)
        self.assertIn("issue: none recorded; do not query GitHub", details)
        self.assertIn("finish: ./conker finish func_small", details)
        self.assertIn("raw-us-call-sites:\n  reference/game/us/asm/caller.s:4", details)
        self.assertIn("    jal        func_small", details)
        self.assertIn("assembly-body:\n  glabel func_small", details)
        self.assertIn("source-line: 5", details)
        self.assertIn('extern s32 D_test;', details)

    def test_next_source_unit_guidance_reports_required_integration(self) -> None:
        target = {
            "symbol": "func_target",
            "source": "src/game/test.c",
            "overlay": "game",
            "regions": {"us": {"state": "raw_asm"}},
        }
        other = {
            "symbol": "func_other",
            "source": "src/game/test.c",
            "overlay": "game",
            "regions": {"us": {"state": "raw_asm"}},
        }
        unit = {
            "source": "src/game/test.c",
            "functions": ["func_target", "func_other"],
            "integration": "raw_asm",
        }

        self.assertEqual(
            project_state.next_source_unit_guidance(target, [target, other], [unit]),
            ("raw_asm", "integrate"),
        )

        unit["integration"] = "mixed"
        self.assertEqual(
            project_state.next_source_unit_guidance(target, [target, other], [unit]),
            ("mixed", "stop"),
        )
        other["regions"]["us"]["state"] = "matched"
        self.assertEqual(
            project_state.next_source_unit_guidance(target, [target, other], [unit]),
            ("mixed", "integrate"),
        )

    def test_git_path_dirty_reports_porcelain_state(self) -> None:
        with patch.object(
            project_state.subprocess,
            "run",
            return_value=SimpleNamespace(returncode=0, stdout=" M src/game/test.c\n"),
        ):
            self.assertEqual(project_state.git_path_dirty("src/game/test.c"), "yes")

        with patch.object(
            project_state.subprocess,
            "run",
            return_value=SimpleNamespace(returncode=0, stdout=""),
        ):
            self.assertEqual(project_state.git_path_dirty("src/game/test.c"), "no")

    def test_batch_plan_resolves_matched_overlays(self) -> None:
        functions = [
            {
                "symbol": "func_main",
                "regions": {"us": {"state": "matched"}},
            },
            {
                "symbol": "func_game",
                "overlay": "game",
                "regions": {"us": {"state": "matched"}},
            },
        ]
        output = io.StringIO()
        with (
            patch.object(project_state, "validate_project", return_value=({}, functions)),
            redirect_stdout(output),
        ):
            project_state.batch_plan(["func_game", "func_main"])

        self.assertEqual("main game\n", output.getvalue())

    def test_batch_plan_rejects_unmatched_work_item(self) -> None:
        function = {
            "symbol": "func_test",
            "overlay": "game",
            "regions": {"us": {"state": "raw_asm"}},
        }
        with (
            patch.object(project_state, "validate_project", return_value=({}, [function])),
            self.assertRaisesRegex(
                project_state.ProjectStateError,
                "verify-batch requires matched active work items",
            ),
        ):
            project_state.batch_plan(["func_test"])

    def test_batch_fingerprint_changes_with_source_content(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            source = root / "src" / "game" / "test.c"
            source.parent.mkdir(parents=True)
            source.write_text("void func_test(void) {}\n", encoding="utf-8")
            with patch.object(project_state, "ROOT", root):
                before = project_state.batch_fingerprint()
                source.write_text("void func_test(void) { return; }\n", encoding="utf-8")
                after = project_state.batch_fingerprint()

        self.assertNotEqual(before, after)

    def test_next_one_id_only_prints_only_the_work_item_identifier(self) -> None:
        function = {
            "symbol": "func_small",
            "source": "src/game/test.c",
            "overlay": "game",
            "regions": {
                "us": {
                    "state": "raw_asm",
                    "symbol": "func_small",
                    "vram": "0x15000000",
                    "size_bytes": 4,
                }
            },
        }
        output = io.StringIO()
        with (
            patch.object(
                project_state,
                "validate_project",
                return_value=({}, [function]),
            ),
            patch.object(project_state, "load_json", return_value={}),
            patch.object(project_state, "validate_source_units", return_value=[]),
            redirect_stdout(output),
        ):
            project_state.next_function(
                SimpleNamespace(one=True, details=False, id_only=True)
            )

        self.assertEqual("func_small\n", output.getvalue())

    def test_next_skips_deferred_work_items(self) -> None:
        functions = []
        for symbol, size in (("func_deferred", 4), ("func_ready", 8)):
            functions.append(
                {
                    "symbol": symbol,
                    "source": "src/game/test.c",
                    "overlay": "game",
                    "regions": {
                        "us": {
                            "state": "raw_asm",
                            "symbol": symbol,
                            "vram": "0x15000000",
                            "size_bytes": size,
                        }
                    },
                }
            )
        functions[0]["deferred"] = {
            "reason": "register allocation",
            "recorded_revision": "working-tree",
            "candidate_preserved": True,
        }
        output = io.StringIO()
        with (
            patch.object(project_state, "validate_project", return_value=({}, functions)),
            patch.object(project_state, "load_json", return_value={}),
            patch.object(project_state, "validate_source_units", return_value=[]),
            redirect_stdout(output),
        ):
            project_state.next_function(
                SimpleNamespace(one=True, details=False, id_only=True)
            )

        self.assertEqual("func_ready\n", output.getvalue())

    def test_block_raw_skips_without_fabricating_a_candidate_and_can_unblock(self) -> None:
        functions = []
        for symbol, size in (("func_blocked", 4), ("func_ready", 8)):
            functions.append({
                "symbol": symbol,
                "source": "src/game/test.c",
                "overlay": "game",
                "regions": {"us": {
                    "state": "raw_asm", "symbol": symbol,
                    "vram": "0x15000000", "size_bytes": size,
                }},
            })
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            inventory = root / "progress" / "functions.json"
            inventory.parent.mkdir(parents=True)
            inventory.write_text(json.dumps({"schema_version": 1, "functions": functions}), encoding="utf-8")
            source = root / "src" / "game" / "test.c"
            source.parent.mkdir(parents=True)
            original_source = (
                '#pragma GLOBAL_ASM("asm/nonmatchings/test/func_blocked.s")\n'
                '#pragma GLOBAL_ASM("asm/nonmatchings/test/func_ready.s")\n'
            )
            source.write_text(original_source, encoding="utf-8")
            with (
                patch.object(project_state, "ROOT", root),
                patch.object(project_state, "FUNCTIONS_FILE", inventory),
                patch.object(project_state, "render_progress"),
            ):
                project_state.block_raw_function(SimpleNamespace(
                    symbol="func_blocked", reason="m2c found no instructions"
                ))
                blocked = json.loads(inventory.read_text(encoding="utf-8"))["functions"]
                self.assertEqual("blocked", blocked[0]["regions"]["us"]["state"])
                self.assertEqual("m2c found no instructions", blocked[0]["blocked"]["reason"])
                self.assertNotIn("deferred", blocked[0])
                self.assertEqual(original_source, source.read_text(encoding="utf-8"))
                output = io.StringIO()
                with (
                    patch.object(project_state, "validate_project", return_value=({}, blocked)),
                    patch.object(project_state, "load_json", return_value={}),
                    patch.object(project_state, "validate_source_units", return_value=[]),
                    redirect_stdout(output),
                ):
                    project_state.next_function(SimpleNamespace(one=True, details=False, id_only=True))
                self.assertEqual("func_ready\n", output.getvalue())
                project_state.unblock_raw_function(SimpleNamespace(symbol="func_blocked"))
                restored = json.loads(inventory.read_text(encoding="utf-8"))["functions"][0]
                self.assertEqual("raw_asm", restored["regions"]["us"]["state"])
                self.assertNotIn("blocked", restored)
                self.assertEqual(original_source, source.read_text(encoding="utf-8"))

    def test_block_raw_requires_canonical_placeholder(self) -> None:
        entry = {
            "symbol": "func_test", "source": "src/game/test.c",
            "regions": {"us": {"state": "raw_asm", "symbol": "func_test", "vram": "0x15000000"}},
        }
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            inventory = root / "progress" / "functions.json"
            inventory.parent.mkdir(parents=True)
            inventory.write_text(json.dumps({"schema_version": 1, "functions": [entry]}), encoding="utf-8")
            source = root / "src" / "game" / "test.c"
            source.parent.mkdir(parents=True)
            source.write_text("void func_test(void) {}\n", encoding="utf-8")
            with (
                patch.object(project_state, "ROOT", root),
                patch.object(project_state, "FUNCTIONS_FILE", inventory),
                self.assertRaisesRegex(project_state.ProjectStateError, "must retain"),
            ):
                project_state.block_raw_function(SimpleNamespace(symbol="func_test", reason="no starter"))

    def test_blocked_inventory_requires_a_reason(self) -> None:
        entry = {
            "symbol": "func_test", "source": "src/game/test.c",
            "blocked": {"reason": "", "recorded_revision": "working-tree"},
            "regions": {"us": {"state": "blocked", "symbol": "func_test", "vram": "0x15000000"}},
        }
        with self.assertRaisesRegex(project_state.ProjectStateError, "blocked metadata needs a reason"):
            project_state.validate_functions({"schema_version": 1, "functions": [entry]})

    def test_defer_preserves_and_resume_restores_the_best_c_candidate(self) -> None:
        entry = {
            "symbol": "func_test",
            "source": "src/game/test.c",
            "regions": {
                "us": {
                    "state": "raw_asm",
                    "symbol": "func_test",
                    "vram": "0x15000000",
                }
            },
        }
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            inventory = root / "progress" / "functions.json"
            inventory.parent.mkdir(parents=True)
            inventory.write_text(
                json.dumps({"schema_version": 1, "functions": [entry]}),
                encoding="utf-8",
            )
            source = root / "src" / "game" / "test.c"
            source.parent.mkdir(parents=True)
            original_source = (
                "void func_test(void) {\n"
                "    const char *brace = \"}\";\n"
                "    if (brace[0]) { /* ignored } */\n"
                "        return;\n"
                "    }\n"
                "}\n"
            )
            source.write_text(original_source, encoding="utf-8")
            with (
                patch.object(project_state, "ROOT", root),
                patch.object(project_state, "FUNCTIONS_FILE", inventory),
            ):
                project_state.defer_function(
                    SimpleNamespace(
                        symbol="func_test", reason="register allocation", score=30
                    )
                )
                deferred = json.loads(inventory.read_text(encoding="utf-8"))
                deferred_source = source.read_text(encoding="utf-8")
                self.assertEqual(
                    "register allocation",
                    deferred["functions"][0]["deferred"]["reason"],
                )
                self.assertTrue(
                    deferred["functions"][0]["deferred"]["candidate_preserved"]
                )
                self.assertEqual(
                    30, deferred["functions"][0]["deferred"]["current_score"]
                )
                self.assertIn(
                    "#if 0 /* CONKER_DEFERRED_CANDIDATE func_test CURRENT (30) */",
                    deferred_source,
                )
                self.assertIn(original_source.rstrip(), deferred_source)
                self.assertIn(
                    '#pragma GLOBAL_ASM("asm/nonmatchings/test/func_test.s")',
                    deferred_source,
                )
                project_state.resume_function(SimpleNamespace(symbol="func_test"))
                resumed = json.loads(inventory.read_text(encoding="utf-8"))
                self.assertEqual(original_source, source.read_text(encoding="utf-8"))

        self.assertNotIn("deferred", resumed["functions"][0])

    def test_defer_normalizes_legacy_in_progress_state(self) -> None:
        entry = {
            "symbol": "func_test",
            "source": "src/main/test.c",
            "regions": {
                "us": {
                    "state": "in_progress",
                    "symbol": "func_test",
                    "vram": "0x80001000",
                }
            },
        }
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            inventory = root / "progress" / "functions.json"
            inventory.parent.mkdir(parents=True)
            inventory.write_text(
                json.dumps({"schema_version": 1, "functions": [entry]}),
                encoding="utf-8",
            )
            source = root / "src" / "main" / "test.c"
            source.parent.mkdir(parents=True)
            source.write_text("void func_test(void) {\n}\n", encoding="utf-8")
            with (
                patch.object(project_state, "ROOT", root),
                patch.object(project_state, "FUNCTIONS_FILE", inventory),
            ):
                project_state.defer_function(
                    SimpleNamespace(symbol="func_test", reason="legacy plateau", score=30)
                )

            saved = json.loads(inventory.read_text(encoding="utf-8"))
            self.assertEqual("raw_asm", saved["functions"][0]["regions"]["us"]["state"])

    def test_update_deferred_replaces_only_with_a_strictly_better_candidate(self) -> None:
        entry = {
            "symbol": "func_test",
            "source": "src/game/test.c",
            "deferred": {
                "reason": "old candidate",
                "current_score": 30,
                "recorded_revision": "working-tree",
                "candidate_preserved": True,
            },
            "regions": {
                "us": {
                    "state": "raw_asm",
                    "symbol": "func_test",
                    "vram": "0x15000000",
                }
            },
        }
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            inventory = root / "progress" / "functions.json"
            inventory.parent.mkdir(parents=True)
            inventory.write_text(
                json.dumps({"schema_version": 1, "functions": [entry]}),
                encoding="utf-8",
            )
            source = root / "src" / "game" / "test.c"
            source.parent.mkdir(parents=True)
            source.write_text(
                "#if 0 /* CONKER_DEFERRED_CANDIDATE func_test CURRENT (30) */\n"
                "void func_test(void) {\n    old_value();\n}\n"
                "#endif /* CONKER_DEFERRED_CANDIDATE func_test */\n"
                '#pragma GLOBAL_ASM("asm/nonmatchings/test/func_test.s")\n',
                encoding="utf-8",
            )
            best = root / "build" / "us" / "permute" / "func_test" / "best.c"
            best.parent.mkdir(parents=True)
            best.write_text(
                "void func_test(void) {\n    better_value();\n}\n",
                encoding="utf-8",
            )
            with (
                patch.object(project_state, "ROOT", root),
                patch.object(project_state, "FUNCTIONS_FILE", inventory),
            ):
                project_state.update_deferred_function(
                    SimpleNamespace(
                        symbol="func_test",
                        candidate=str(best),
                        reason="improved permutation",
                        score=10,
                    )
                )
                with self.assertRaisesRegex(
                    project_state.ProjectStateError, "must improve"
                ):
                    project_state.update_deferred_function(
                        SimpleNamespace(
                            symbol="func_test",
                            candidate=str(best),
                            reason="not better",
                            score=10,
                        )
                    )

            updated = json.loads(inventory.read_text(encoding="utf-8"))
            updated_source = source.read_text(encoding="utf-8")
            self.assertEqual(10, updated["functions"][0]["deferred"]["current_score"])
            self.assertEqual(
                "improved permutation", updated["functions"][0]["deferred"]["reason"]
            )
            self.assertIn("CURRENT (10)", updated_source)
            self.assertIn("better_value();", updated_source)
            self.assertNotIn("old_value();", updated_source)

    def test_apply_permutation_activates_exact_deferred_candidate_on_host(self) -> None:
        entry = {
            "symbol": "func_test",
            "source": "src/game/test.c",
            "deferred": {
                "reason": "register allocation",
                "current_score": 10,
                "recorded_revision": "working-tree",
                "candidate_preserved": True,
            },
            "regions": {
                "us": {
                    "state": "raw_asm",
                    "symbol": "func_test",
                    "vram": "0x15000000",
                }
            },
        }
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            inventory = root / "progress" / "functions.json"
            inventory.parent.mkdir(parents=True)
            inventory.write_text(
                json.dumps({"schema_version": 1, "functions": [entry]}),
                encoding="utf-8",
            )
            source = root / "src" / "game" / "test.c"
            source.parent.mkdir(parents=True)
            source.write_text(
                "#if 0 /* CONKER_DEFERRED_CANDIDATE func_test CURRENT (10) */\n"
                "void func_test(void) {\n    old_value();\n}\n"
                "#endif /* CONKER_DEFERRED_CANDIDATE func_test */\n"
                '#pragma GLOBAL_ASM("asm/nonmatchings/test/func_test.s")\n',
                encoding="utf-8",
            )
            best = root / "build" / "us" / "permute" / "func_test" / "best.c"
            best.parent.mkdir(parents=True)
            best.write_text(
                "void func_test(void) {\n    exact_value();\n}\n",
                encoding="utf-8",
            )

            with (
                patch.object(project_state, "ROOT", root),
                patch.object(project_state, "FUNCTIONS_FILE", inventory),
            ):
                project_state.apply_permutation_function(
                    SimpleNamespace(symbol="func_test", candidate=str(best))
                )

            updated = json.loads(inventory.read_text(encoding="utf-8"))
            updated_source = source.read_text(encoding="utf-8")
            self.assertNotIn("deferred", updated["functions"][0])
            self.assertEqual(
                "void func_test(void) {\n    exact_value();\n}\n", updated_source
            )

    def test_failed_permutation_rolls_back_source_and_deferred_inventory(self) -> None:
        entry = {
            "symbol": "func_test",
            "source": "src/game/test.c",
            "deferred": {
                "reason": "layout tail",
                "recorded_revision": "working-tree",
                "candidate_preserved": True,
            },
            "regions": {
                "us": {
                    "state": "raw_asm",
                    "symbol": "func_test",
                    "vram": "0x15000000",
                }
            },
        }
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            inventory = root / "progress" / "functions.json"
            inventory.parent.mkdir(parents=True)
            original_inventory = json.dumps(
                {"schema_version": 1, "functions": [entry]}
            )
            inventory.write_text(original_inventory, encoding="utf-8")
            source = root / "src" / "game" / "test.c"
            source.parent.mkdir(parents=True)
            original_source = (
                "#if 0 /* CONKER_DEFERRED_CANDIDATE func_test CURRENT (0) */\n"
                "void func_test(void) {}\n"
                "#endif /* CONKER_DEFERRED_CANDIDATE func_test */\n"
                '#pragma GLOBAL_ASM("asm/nonmatchings/test/func_test.s")\n'
            )
            source.write_text(original_source, encoding="utf-8")
            best = root / "build" / "us" / "permute" / "func_test" / "best.c"
            best.parent.mkdir(parents=True)
            best.write_text("void func_test(void) {}\n", encoding="utf-8")

            with (
                patch.object(project_state, "ROOT", root),
                patch.object(project_state, "FUNCTIONS_FILE", inventory),
            ):
                project_state.apply_permutation_function(
                    SimpleNamespace(symbol="func_test", candidate=str(best))
                )
                project_state.rollback_permutation_function(
                    SimpleNamespace(symbol="func_test")
                )
                transaction = project_state.permutation_transaction_path("func_test")

            self.assertEqual(original_inventory, inventory.read_text(encoding="utf-8"))
            self.assertEqual(original_source, source.read_text(encoding="utf-8"))
            self.assertFalse(transaction.exists())

    def test_recovers_missing_deferred_metadata_from_disabled_candidate(self) -> None:
        entry = {
            "symbol": "func_test",
            "source": "src/game/test.c",
            "regions": {
                "us": {
                    "state": "raw_asm",
                    "symbol": "func_test",
                    "vram": "0x15000000",
                }
            },
        }
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            inventory = root / "progress" / "functions.json"
            inventory.parent.mkdir(parents=True)
            inventory.write_text(
                json.dumps({"schema_version": 1, "functions": [entry]}),
                encoding="utf-8",
            )
            source = root / "src" / "game" / "test.c"
            source.parent.mkdir(parents=True)
            source.write_text(
                "#if 0 /* CONKER_DEFERRED_CANDIDATE func_test CURRENT (0) */\n"
                "void func_test(void) {}\n"
                "#endif /* CONKER_DEFERRED_CANDIDATE func_test */\n"
                '#pragma GLOBAL_ASM("asm/nonmatchings/test/func_test.s")\n',
                encoding="utf-8",
            )

            with (
                patch.object(project_state, "ROOT", root),
                patch.object(project_state, "FUNCTIONS_FILE", inventory),
            ):
                project_state.recover_deferred_function(
                    SimpleNamespace(symbol="func_test", reason="layout tail")
                )

            deferred = json.loads(inventory.read_text(encoding="utf-8"))[
                "functions"
            ][0]["deferred"]
            self.assertEqual("layout tail", deferred["reason"])
            self.assertNotIn("current_score", deferred)

    def test_apply_permutation_replaces_an_active_candidate_without_inventory_edits(self) -> None:
        entry = {
            "symbol": "func_test",
            "source": "src/game/test.c",
            "regions": {
                "us": {
                    "state": "raw_asm",
                    "symbol": "func_test",
                    "vram": "0x15000000",
                }
            },
        }
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            inventory = root / "progress" / "functions.json"
            inventory.parent.mkdir(parents=True)
            original_inventory = json.dumps(
                {"schema_version": 1, "functions": [entry]}
            )
            inventory.write_text(original_inventory, encoding="utf-8")
            source = root / "src" / "game" / "test.c"
            source.parent.mkdir(parents=True)
            source.write_text(
                "void func_test(void) {\n    old_value();\n}\n", encoding="utf-8"
            )
            best = root / "build" / "us" / "permute" / "func_test" / "best.c"
            best.parent.mkdir(parents=True)
            best.write_text(
                "void func_test(void) {\n    exact_value();\n}\n", encoding="utf-8"
            )

            with (
                patch.object(project_state, "ROOT", root),
                patch.object(project_state, "FUNCTIONS_FILE", inventory),
            ):
                project_state.apply_permutation_function(
                    SimpleNamespace(symbol="func_test", candidate=str(best))
                )

            self.assertEqual(original_inventory, inventory.read_text(encoding="utf-8"))
            self.assertIn("exact_value();", source.read_text(encoding="utf-8"))

    def test_apply_permutation_recovers_a_restored_raw_asm_candidate(self) -> None:
        entry = {
            "symbol": "func_test",
            "source": "src/game/test.c",
            "regions": {
                "us": {
                    "state": "raw_asm",
                    "symbol": "func_test",
                    "vram": "0x15000000",
                }
            },
        }
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            inventory = root / "progress" / "functions.json"
            inventory.parent.mkdir(parents=True)
            inventory.write_text(
                json.dumps({"schema_version": 1, "functions": [entry]}),
                encoding="utf-8",
            )
            source = root / "src" / "game" / "test.c"
            source.parent.mkdir(parents=True)
            source.write_text(
                '#pragma GLOBAL_ASM("asm/nonmatchings/test/func_test.s")\n',
                encoding="utf-8",
            )
            best = root / "build" / "us" / "permute" / "func_test" / "best.c"
            best.parent.mkdir(parents=True)
            best.write_text(
                "void func_test(void) {\n    exact_value();\n}\n", encoding="utf-8"
            )

            with (
                patch.object(project_state, "ROOT", root),
                patch.object(project_state, "FUNCTIONS_FILE", inventory),
            ):
                project_state.apply_permutation_function(
                    SimpleNamespace(symbol="func_test", candidate=str(best))
                )

            self.assertEqual(
                "void func_test(void) {\n    exact_value();\n}\n",
                source.read_text(encoding="utf-8"),
            )

    def test_normalizes_reviewed_source_unit_header_below_includes(self) -> None:
        header = (
            "/*\n"
            " * Reviewed source unit: src/game/test.c\n"
            " * Boundary evidence: docs/evidence/test.md\n"
            " */\n"
        )
        content = (
            '#include "types.h"\n\n'
            "typedef struct Test { s32 value; } Test;\n\n"
            f"{header}\n"
            "void func_test(void) {}\n"
        )

        normalized = project_state.normalize_source_unit_header(content)

        self.assertTrue(
            normalized.startswith('#include "types.h"\n\n' + header + "\n")
        )
        self.assertEqual(1, normalized.count("Reviewed source unit:"))
        self.assertTrue(project_state.source_unit_header_follows_includes(normalized))
        self.assertLess(normalized.index(header), normalized.index("typedef struct Test"))

    def test_detects_reviewed_source_unit_header_below_declarations(self) -> None:
        content = (
            '#include "types.h"\n\n'
            "extern s32 D_80000000;\n\n"
            "/*\n * Reviewed source unit: src/game/test.c\n */\n"
        )

        self.assertFalse(project_state.source_unit_header_follows_includes(content))

    def test_defer_rejects_a_function_that_still_uses_global_asm(self) -> None:
        entry = {
            "symbol": "func_test",
            "source": "src/game/test.c",
            "regions": {
                "us": {
                    "state": "raw_asm",
                    "symbol": "func_test",
                    "vram": "0x15000000",
                }
            },
        }
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            inventory = root / "progress" / "functions.json"
            inventory.parent.mkdir(parents=True)
            inventory.write_text(
                json.dumps({"schema_version": 1, "functions": [entry]}),
                encoding="utf-8",
            )
            source = root / "src" / "game" / "test.c"
            source.parent.mkdir(parents=True)
            source.write_text(
                '#pragma GLOBAL_ASM("asm/nonmatchings/test/func_test.s")\n',
                encoding="utf-8",
            )
            with (
                patch.object(project_state, "ROOT", root),
                patch.object(project_state, "FUNCTIONS_FILE", inventory),
                self.assertRaisesRegex(
                    project_state.ProjectStateError, "add the best C candidate"
                ),
            ):
                project_state.defer_function(
                    SimpleNamespace(
                        symbol="func_test", reason="register allocation", score=30
                    )
                )

    def test_validation_rejects_deferred_inventory_without_source_candidate(self) -> None:
        function = {
            "symbol": "func_test",
            "source": "src/game/test.c",
            "deferred": {
                "reason": "register allocation",
                "recorded_revision": "working-tree",
                "candidate_preserved": True,
            },
        }
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            source = root / "src" / "game" / "test.c"
            source.parent.mkdir(parents=True)
            source.write_text(
                '#pragma GLOBAL_ASM("asm/nonmatchings/test/func_test.s")\n',
                encoding="utf-8",
            )
            with (
                patch.object(project_state, "ROOT", root),
                self.assertRaisesRegex(
                    project_state.ProjectStateError,
                    "lacks a preserved deferred candidate",
                ),
            ):
                project_state.validate_deferred_candidate_sources([function])

    def test_next_details_requires_one(self) -> None:
        with self.assertRaisesRegex(project_state.ProjectStateError, "requires --one"):
            project_state.next_function(SimpleNamespace(one=False, details=True))

    def test_next_id_only_requires_one(self) -> None:
        with self.assertRaisesRegex(project_state.ProjectStateError, "requires --one"):
            project_state.next_function(
                SimpleNamespace(one=False, details=False, id_only=True)
            )


class GameInventoryTests(unittest.TestCase):
    def test_inventory_only_and_check_never_read_objdiff_snapshots(self) -> None:
        with patch.object(project_state.objdiff_snapshot, 'read_status', side_effect=AssertionError('snapshot read')):
            for check in (False, True):
                with redirect_stdout(io.StringIO()) as output:
                    project_state.progress(SimpleNamespace(render=False, check=check, inventory_only=True))
                if not check:
                    self.assertIn('Inventory-only mode', output.getvalue())
                    self.assertIn('Canonical inventory (separate from objdiff)', output.getvalue())

    def test_progress_headline_uses_objdiff_instead_of_inventory_percentage(self) -> None:
        status = {'status': 'current', 'reason': 'test', 'matched_code_percent': 12.5}
        with patch.object(project_state.objdiff_snapshot, 'read_status', return_value=status):
            _, functions = project_state.validate_project()
            first = project_state.progress_contents(functions)
            self.assertEqual(first, project_state.progress_contents(functions))
        result = json.loads(first[project_state.SUMMARY_FILE])
        self.assertNotEqual(12.5, result['code_bytes']['percentage'])
        self.assertEqual(12.5, result['objdiff']['matched_code_percent'])
        text = first[project_state.DOCUMENT_FILE]
        self.assertLess(text.index('US Code: 12.5000%'), text.index('Canonical inventory'))

    def test_progress_render_is_deterministic_local_output_and_preserves_guide(self) -> None:
        guide = self.root / "docs/progress.md"
        guide.parent.mkdir(parents=True, exist_ok=True)
        guide.write_text("static guide\n")
        _, functions = project_state.validate_project()
        expected = project_state.progress_contents(functions)
        self.assertEqual(expected, project_state.progress_contents(functions))
        self.assertEqual({self.root / "build/progress"}, {path.parent for path in expected})
        with redirect_stdout(io.StringIO()):
            project_state.progress(SimpleNamespace(render=True, check=False))
        self.assertEqual(expected, {path: path.read_text() for path in expected})
        self.assertEqual("static guide\n", guide.read_text())
        self.assertFalse((self.root / "progress/summary.json").exists())
        # Automatic inventory transactions and the public CLI share one renderer.
        project_state.render_progress(functions)
        self.assertEqual(expected, {path: path.read_text() for path in expected})

    def test_progress_check_needs_no_snapshots_and_never_reads_or_writes_them(self) -> None:
        with redirect_stdout(io.StringIO()):
            project_state.progress(SimpleNamespace(render=False, check=True))
        self.assertFalse(project_state.SUMMARY_FILE.parent.exists())
        project_state.SUMMARY_FILE.parent.mkdir(parents=True)
        project_state.SUMMARY_FILE.write_text("old local snapshot")
        with redirect_stdout(io.StringIO()):
            project_state.progress(SimpleNamespace(render=False, check=True))
        self.assertEqual("old local snapshot", project_state.SUMMARY_FILE.read_text())
        self.assertFalse(project_state.DOCUMENT_FILE.exists())

    def test_all_progress_modes_reject_invalid_canonical_data_before_writing(self) -> None:
        project_state.FUNCTIONS_FILE.write_text('{"schema_version": 999, "functions": []}')
        for render, check in ((True, False), (False, True), (False, False)):
            with self.subTest(render=render, check=check):
                with self.assertRaises(project_state.ProjectStateError):
                    project_state.progress(SimpleNamespace(render=render, check=check))
                self.assertFalse(project_state.SUMMARY_FILE.parent.exists())

    def test_progress_check_exercises_every_renderer(self) -> None:
        for name in ("summary", "render_markdown"):
            with self.subTest(renderer=name), patch.object(project_state, name, side_effect=RuntimeError("render failure")):
                with self.assertRaisesRegex(RuntimeError, "render failure"):
                    project_state.progress(SimpleNamespace(render=False, check=True))

    def setUp(self) -> None:
        self.temporary_directory = tempfile.TemporaryDirectory()
        self.root = Path(self.temporary_directory.name)
        self.original_paths = {
            name: getattr(project_state, name)
            for name in (
                "ROOT",
                "FUNCTIONS_FILE",
                "SOURCE_UNITS_FILE",
                "SUMMARY_FILE",
                "DOCUMENT_FILE",
                "OVERLAYS_FILE",
                "ROMS_FILE",
            )
        }
        project_state.ROOT = self.root
        project_state.FUNCTIONS_FILE = self.root / "progress" / "functions.json"
        project_state.SOURCE_UNITS_FILE = self.root / "progress" / "source_units.json"
        project_state.SUMMARY_FILE = self.root / "build" / "progress" / "summary.json"
        project_state.DOCUMENT_FILE = self.root / "build" / "progress" / "progress.md"
        project_state.OVERLAYS_FILE = self.root / "config" / "overlays.json"
        project_state.ROMS_FILE = self.root / "config" / "roms.json"
        self.write_inventory()
        self.write_assembly("us", "func_15000000", "func_15000004")
        self.write_assembly("eu", "func_15001000", "func_15001004")
        self.write_main_assembly("us", "func_80001000", "func_80001004")

    def tearDown(self) -> None:
        for name, value in self.original_paths.items():
            setattr(project_state, name, value)
        self.temporary_directory.cleanup()

    def write_inventory(self) -> None:
        project_state.FUNCTIONS_FILE.parent.mkdir(parents=True, exist_ok=True)
        project_state.FUNCTIONS_FILE.write_text('{"schema_version": 1, "functions": []}\n', encoding="utf-8")
        project_state.SOURCE_UNITS_FILE.write_text('{"schema_version": 1, "source_units": []}\n', encoding="utf-8")
        project_state.OVERLAYS_FILE.parent.mkdir(parents=True, exist_ok=True)
        project_state.OVERLAYS_FILE.write_text(
            json.dumps(
                {
                    "schema_version": 1,
                    "overlays": {
                        overlay: {
                            "code_ranges": {
                                region: {"start": "0x0", "end": "0x100"}
                                for region in project_state.KNOWN_REGIONS
                            }
                        }
                        for overlay in project_state.OVERLAYS
                    },
                }
            )
            + "\n",
            encoding="utf-8",
        )
        project_state.ROMS_FILE.write_text(
            json.dumps(
                {
                    "schema_version": 1,
                    "profiles": {
                        "us": {
                            "sha1": "a" * 40,
                            "size_bytes": 1,
                            "status": "active",
                        },
                        "eu": {
                            "sha1": "b" * 40,
                            "size_bytes": 1,
                            "status": "future",
                        },
                    },
                }
            )
            + "\n",
            encoding="utf-8",
        )
        game_map = self.root / "config" / "game" / "us.yaml"
        game_map.parent.mkdir(parents=True, exist_ok=True)
        game_map.write_text(
            "    subsegments:\n"
            "      - [0x0, asm]\n"
            "      - [0x10, asm]\n",
            encoding="utf-8",
        )
        main_map = self.root / "config" / "profiles" / "us.yaml"
        main_map.parent.mkdir(parents=True, exist_ok=True)
        main_map.write_text(
            "    subsegments:\n"
            "      - [0x0, asm]\n"
            "      - [0x10, asm]\n",
            encoding="utf-8",
        )

    def write_assembly(self, region: str, first_symbol: str, second_symbol: str) -> None:
        assembly = self.root / "reference" / "game" / region / "asm" / "sample.s"
        assembly.parent.mkdir(parents=True, exist_ok=True)
        vram = "15000000" if region == "us" else "15001000"
        assembly.write_text(
            "\n".join(
                (
                    f"glabel {first_symbol}",
                    f"    /* 0 {vram} 00000000 */  nop",
                    f"glabel {second_symbol}",
                    f"    /* 4 {int(vram, 16) + 4:08X} 03E00008 */  jr         $ra",
                    f"    /* 8 {int(vram, 16) + 8:08X} 00000000 */   nop",
                    "",
                )
            ),
            encoding="utf-8",
        )

    def write_main_assembly(self, region: str, first_symbol: str, second_symbol: str) -> None:
        assembly = self.root / "reference" / region / "asm" / "sample.s"
        assembly.parent.mkdir(parents=True, exist_ok=True)
        assembly.write_text(
            "\n".join(
                (
                    f"glabel {first_symbol}",
                    "    /* 0 80001000 00000000 */  nop",
                    f"glabel {second_symbol}",
                    "    /* 4 80001004 03E00008 */  jr         $ra",
                    "    /* 8 80001008 00000000 */   nop",
                    "",
                )
            ),
            encoding="utf-8",
        )

    def register_main_library_unit(
        self, source: str = "src/libultra/os/interrupt.c", library: str = "libultra_2_0I"
    ) -> tuple[str, str]:
        evidence = "docs/evidence/libultra.md"
        for identifier, symbol in (
            ("__osDisableInt", "func_80001000"),
            ("__osRestoreInt", "func_80001004"),
        ):
            project_state.register_main(
                SimpleNamespace(identifier=identifier, source=source, us=symbol)
            )
        project_state.register_source_unit(
            SimpleNamespace(
                overlay="main",
                source=source,
                functions=["__osDisableInt", "__osRestoreInt"],
                us_start="0x0",
                us_end="0x10",
                evidence_kind="object_symbols",
                evidence_reference=evidence,
            )
        )
        (self.root / "config/profiles/us.yaml").write_text(
            "    subsegments:\n"
            f"      - [0x0, lib, {library}, interrupt, .text]\n"
            "      - [0x10, asm]\n",
            encoding="utf-8",
        )
        reference_map = self.root / "config/reference/us.yaml"
        reference_map.parent.mkdir(parents=True, exist_ok=True)
        reference_map.write_text(
            "    subsegments:\n"
            "      - [0x0, asm, libultra/os/interrupt]\n"
            "      - [0x10, asm]\n",
            encoding="utf-8",
        )
        return source, evidence

    def test_parses_sorted_game_functions_with_ranges(self) -> None:
        functions = project_state.parse_game_functions("us")
        self.assertEqual(["func_15000000", "func_15000004"], [function.symbol for function in functions])
        self.assertEqual((0, 4), (functions[0].offset, functions[0].end))
        self.assertEqual((4, 12), (functions[1].offset, functions[1].end))

    def test_parses_sorted_main_functions_with_ranges(self) -> None:
        functions = project_state.parse_main_functions("us")
        self.assertEqual(
            ["func_80001000", "func_80001004"],
            [function.symbol for function in functions],
        )
        self.assertEqual((0, 4), (functions[0].offset, functions[0].end))
        self.assertEqual((4, 12), (functions[1].offset, functions[1].end))

    def test_main_discovery_excludes_other_overlays_before_bounding_functions(self) -> None:
        configuration = project_state.load_json(project_state.OVERLAYS_FILE)
        configuration["overlays"]["main"]["code_ranges"]["us"]["start"] = "0x4"
        project_state.write_json(project_state.OVERLAYS_FILE, configuration)
        expected = project_state.parse_main_functions("us")
        # Discovery retains the bootstrap entry below the progress start.
        self.assertEqual(0, expected[0].offset)
        assembly = self.root / "reference/us/asm/debugger/debugger.s"
        assembly.parent.mkdir(parents=True)
        assembly.write_text(
            "glabel func_16000000\n"
            "    /* 19EA88 16000000 03E00008 */  jr         $ra\n"
            "    /* 19EA8C 16000004 00000000 */   nop\n",
            encoding="utf-8",
        )
        self.assertEqual(expected, project_state.parse_main_functions("us"))
        self.assertEqual(12, expected[-1].end)
        with self.assertRaisesRegex(project_state.ProjectStateError, "not present"):
            project_state.find_assembly_function("us", "main", "func_16000000")

    def test_register_main_and_reviewed_source_unit(self) -> None:
        source = "src/libultrare/libc/xprintf.c"
        for identifier, symbol in (
            ("_Printf", "func_80001000"),
            ("_Putfld", "func_80001004"),
        ):
            project_state.register_main(
                SimpleNamespace(identifier=identifier, source=source, us=symbol)
            )

        project_state.register_source_unit(
            SimpleNamespace(
                overlay="main",
                source=source,
                functions=["_Printf", "_Putfld"],
                us_start="0x0",
                us_end="0x10",
                evidence_kind="structural_analysis",
                evidence_reference="docs/evidence/libultrare.md",
            )
        )

        functions = json.loads(project_state.FUNCTIONS_FILE.read_text(encoding="utf-8"))
        self.assertEqual(
            ["main", "main"],
            [entry["overlay"] for entry in functions["functions"]],
        )
        units = json.loads(project_state.SOURCE_UNITS_FILE.read_text(encoding="utf-8"))
        self.assertEqual(["_Printf", "_Putfld"], units["source_units"][0]["functions"])
        skeleton = self.root / source
        self.assertIn(
            '#pragma GLOBAL_ASM("asm/nonmatchings/libultrare/libc/xprintf/_Printf.s")',
            skeleton.read_text(encoding="utf-8"),
        )

    def test_register_main_source_unit_accepts_adjacent_lib_endpoint(self) -> None:
        source = "src/libultra/os/interrupt.c"
        for identifier, symbol in (
            ("__osDisableInt", "func_80001000"),
            ("__osRestoreInt", "func_80001004"),
        ):
            project_state.register_main(
                SimpleNamespace(identifier=identifier, source=source, us=symbol)
            )
        (self.root / "config/profiles/us.yaml").write_text(
            "    subsegments:\n"
            "      - [0x0, asm, libultra/os/interrupt]\n"
            "      - [0x10, lib, libultra_rom, stopthread, .text]\n",
            encoding="utf-8",
        )

        project_state.register_source_unit(
            SimpleNamespace(
                overlay="main",
                source=source,
                functions=["__osDisableInt", "__osRestoreInt"],
                us_start="0x0",
                us_end="0x10",
                evidence_kind="object_symbols",
                evidence_reference="docs/evidence/libultra.md",
            )
        )

        units = json.loads(project_state.SOURCE_UNITS_FILE.read_text(encoding="utf-8"))
        self.assertEqual(source, units["source_units"][0]["source"])

    def test_record_region_size_backfills_legacy_matched_function(self) -> None:
        source = "src/main/bootstrap.c"
        project_state.register_main(
            SimpleNamespace(identifier="bootstrap", source=source, us="func_80001000")
        )
        data = json.loads(project_state.FUNCTIONS_FILE.read_text(encoding="utf-8"))
        entry = data["functions"][0]
        entry["regions"]["eu"] = {
            "state": "matched",
            "symbol": "func_80001000",
            "vram": "0x80001000",
            "evidence": {
                "current_differences": 0,
                "rom_sha1": "b" * 40,
                "verified_revision": "working-tree",
            },
        }
        project_state.write_json(project_state.FUNCTIONS_FILE, data)

        project_state.record_region_size(
            SimpleNamespace(symbol="bootstrap", profile="eu", size="0xC")
        )

        data = json.loads(project_state.FUNCTIONS_FILE.read_text(encoding="utf-8"))
        self.assertEqual(12, data["functions"][0]["regions"]["eu"]["size_bytes"])

    def test_register_source_unit_replaces_contained_unreviewed_record(self) -> None:
        old_source = "src/legacy_bootstrap.c"
        new_source = "src/main/bootstrap.c"
        project_state.register_main(
            SimpleNamespace(identifier="bootstrap", source=old_source, us="func_80001000")
        )
        functions = json.loads(project_state.FUNCTIONS_FILE.read_text(encoding="utf-8"))
        source_units = {
            "schema_version": 1,
            "source_units": [
                {
                    "source": old_source,
                    "functions": ["bootstrap"],
                    "integration": "raw_asm",
                    "regions": {
                        "us": {"state": "raw_asm", "start": "0x0", "end": "0x4"}
                    },
                }
            ],
        }
        project_state.write_json(project_state.FUNCTIONS_FILE, functions)
        project_state.write_json(project_state.SOURCE_UNITS_FILE, source_units)

        project_state.register_source_unit(
            SimpleNamespace(
                overlay="main",
                source=new_source,
                functions=None,
                register_members=True,
                us_start="0x0",
                us_end="0x10",
                evidence_kind="structural_analysis",
                evidence_reference="docs/evidence/bootstrap.md",
                replace_unreviewed_sources=[old_source],
            )
        )

        functions = json.loads(project_state.FUNCTIONS_FILE.read_text(encoding="utf-8"))
        self.assertEqual([new_source, new_source], [entry["source"] for entry in functions["functions"]])
        units = json.loads(project_state.SOURCE_UNITS_FILE.read_text(encoding="utf-8"))
        self.assertEqual([new_source], [unit["source"] for unit in units["source_units"]])
        self.assertEqual(
            ["bootstrap", "func_80001004"], units["source_units"][0]["functions"]
        )

    def test_register_source_unit_refuses_to_replace_reviewed_record(self) -> None:
        source = "src/main/bootstrap.c"
        for identifier, symbol in (
            ("bootstrap", "func_80001000"),
            ("bootstrap_next", "func_80001004"),
        ):
            project_state.register_main(
                SimpleNamespace(identifier=identifier, source=source, us=symbol)
            )
        project_state.register_source_unit(
            SimpleNamespace(
                overlay="main",
                source=source,
                functions=["bootstrap", "bootstrap_next"],
                register_members=False,
                us_start="0x0",
                us_end="0x10",
                evidence_kind="structural_analysis",
                evidence_reference="docs/evidence/bootstrap.md",
                replace_unreviewed_sources=None,
            )
        )

        with self.assertRaisesRegex(
            project_state.ProjectStateError, "refusing to replace reviewed"
        ):
            project_state.register_source_unit(
                SimpleNamespace(
                    overlay="main",
                    source=source,
                    functions=None,
                    register_members=True,
                    us_start="0x0",
                    us_end="0x10",
                    evidence_kind="structural_analysis",
                    evidence_reference="docs/evidence/bootstrap.md",
                    replace_unreviewed_sources=[source],
                )
            )

    def test_retire_library_units_removes_only_archive_backed_raw_skeletons(self) -> None:
        source, evidence = self.register_main_library_unit()

        project_state.retire_library_units(
            SimpleNamespace(evidence_reference=evidence)
        )

        functions = json.loads(project_state.FUNCTIONS_FILE.read_text(encoding="utf-8"))
        units = json.loads(project_state.SOURCE_UNITS_FILE.read_text(encoding="utf-8"))
        self.assertEqual([], functions["functions"])
        self.assertEqual([], units["source_units"])
        self.assertFalse((self.root / source).exists())

    def test_retire_library_units_preserves_modified_source(self) -> None:
        source, evidence = self.register_main_library_unit()
        source_path = self.root / source
        source_path.write_text(
            source_path.read_text(encoding="utf-8") + "/* local work */\n",
            encoding="utf-8",
        )

        with self.assertRaisesRegex(
            project_state.ProjectStateError, "refusing to remove modified"
        ):
            project_state.retire_library_units(
                SimpleNamespace(evidence_reference=evidence)
            )

        functions = json.loads(project_state.FUNCTIONS_FILE.read_text(encoding="utf-8"))
        units = json.loads(project_state.SOURCE_UNITS_FILE.read_text(encoding="utf-8"))
        self.assertEqual(2, len(functions["functions"]))
        self.assertEqual(1, len(units["source_units"]))
        self.assertTrue(source_path.is_file())

    def prepare_matched_rare_library_copy(self) -> tuple[SimpleNamespace, bytes]:
        source, evidence = self.register_main_library_unit(
            "src/libultrare/os/interrupt.c", "libultrare"
        )
        functions = json.loads(project_state.FUNCTIONS_FILE.read_text())
        for entry in functions["functions"]:
            entry["regions"]["us"].update(
                state="matched",
                evidence={"current_differences": 0, "rom_sha1": "test", "verified_revision": "test"},
            )
        project_state.FUNCTIONS_FILE.write_text(json.dumps(functions))
        units = json.loads(project_state.SOURCE_UNITS_FILE.read_text())
        units["source_units"][0]["regions"]["us"]["state"] = "candidate"
        project_state.SOURCE_UNITS_FILE.write_text(json.dumps(units))
        # Preserve bytes, including line endings, when retiring completed work.
        content = b'/* matched source */\r\nvoid first(void) {}\r\nvoid second(void) {}\r\n'
        (self.root / source).write_bytes(content)
        preserved = f"lib/libultrare/{source}"
        (self.root / preserved).parent.mkdir(parents=True, exist_ok=True)
        (self.root / preserved).write_bytes(content)
        return SimpleNamespace(
            evidence_reference=evidence, sources=[source], preserved_source=preserved
        ), content

    def test_retire_preserved_matched_source_keeps_exact_archive_copy(self) -> None:
        args, content = self.prepare_matched_rare_library_copy()
        project_state.retire_library_units(args)
        self.assertFalse((self.root / args.sources[0]).exists())
        self.assertEqual(content, (self.root / args.preserved_source).read_bytes())
        self.assertEqual([], json.loads(project_state.FUNCTIONS_FILE.read_text())["functions"])
        self.assertEqual([], json.loads(project_state.SOURCE_UNITS_FILE.read_text())["source_units"])

    def test_retire_preserved_source_rejects_different_copy_without_mutation(self) -> None:
        args, content = self.prepare_matched_rare_library_copy()
        before = project_state.FUNCTIONS_FILE.read_bytes(), project_state.SOURCE_UNITS_FILE.read_bytes()
        (self.root / args.preserved_source).write_bytes(content.replace(b"\r\n", b"\n"))
        with self.assertRaisesRegex(project_state.ProjectStateError, "byte-identical"):
            project_state.retire_library_units(args)
        self.assertEqual(content, (self.root / args.sources[0]).read_bytes())
        self.assertEqual(before, (project_state.FUNCTIONS_FILE.read_bytes(), project_state.SOURCE_UNITS_FILE.read_bytes()))

    def test_retire_preserved_source_requires_all_functions_matched(self) -> None:
        args, content = self.prepare_matched_rare_library_copy()
        functions = json.loads(project_state.FUNCTIONS_FILE.read_text())
        functions["functions"][0]["regions"]["us"]["state"] = "raw_asm"
        project_state.FUNCTIONS_FILE.write_text(json.dumps(functions))
        with self.assertRaisesRegex(project_state.ProjectStateError, "every active function matched"):
            project_state.retire_library_units(args)
        self.assertEqual(content, (self.root / args.sources[0]).read_bytes())

    def test_retire_preserved_source_rejects_unrelated_destination(self) -> None:
        args, content = self.prepare_matched_rare_library_copy()
        args.preserved_source = "lib/libultrare/src/libultrare/os/other.c"
        (self.root / args.preserved_source).write_bytes(content)
        with self.assertRaisesRegex(project_state.ProjectStateError, "matching Rare archive"):
            project_state.retire_library_units(args)
        self.assertEqual(content, (self.root / args.sources[0]).read_bytes())

    def test_retire_preserved_source_restores_original_bytes_after_failure(self) -> None:
        args, content = self.prepare_matched_rare_library_copy()
        before = project_state.FUNCTIONS_FILE.read_bytes(), project_state.SOURCE_UNITS_FILE.read_bytes()
        views = {
            path: path.read_bytes()
            for path in (project_state.SUMMARY_FILE, project_state.DOCUMENT_FILE)
        }
        unlink = Path.unlink

        def fail_after_unlink(path: Path, *positional, **keywords) -> None:
            unlink(path, *positional, **keywords)
            raise OSError("injected retirement failure")

        with patch.object(Path, "unlink", fail_after_unlink):
            with self.assertRaisesRegex(OSError, "injected retirement failure"):
                project_state.retire_library_units(args)
        self.assertEqual(content, (self.root / args.sources[0]).read_bytes())
        self.assertEqual(content, (self.root / args.preserved_source).read_bytes())
        self.assertEqual(before, (project_state.FUNCTIONS_FILE.read_bytes(), project_state.SOURCE_UNITS_FILE.read_bytes()))
        self.assertEqual(views, {path: path.read_bytes() for path in views})

    def register_game_library_unit(self) -> tuple[str, str]:
        source = "src/game/sdk/example.c"
        evidence = "docs/evidence/game-sdk.md"
        project_state.register_source_unit(
            SimpleNamespace(
                overlay="game", source=source, register_members=True,
                us_start="0x0", us_end="0x10", evidence_kind="object_symbols",
                evidence_reference=evidence,
            )
        )
        units = json.loads(project_state.SOURCE_UNITS_FILE.read_text())
        units["source_units"][0]["integration"] = "mixed"
        project_state.SOURCE_UNITS_FILE.write_text(json.dumps(units))
        (self.root / "config/game/us.yaml").write_text(
            "      - [0x0, lib, sdk, example, .text]\n      - [0x10, asm]\n"
        )
        return source, evidence

    def test_retire_mixed_game_library_unit(self) -> None:
        source, evidence = self.register_game_library_unit()
        project_state.retire_library_units(SimpleNamespace(evidence_reference=evidence))
        self.assertFalse((self.root / source).exists())
        self.assertEqual([], json.loads(project_state.FUNCTIONS_FILE.read_text())["functions"])
        self.assertEqual([], json.loads(project_state.SOURCE_UNITS_FILE.read_text())["source_units"])

    def test_retire_source_filter_preserves_other_units_sharing_evidence(self) -> None:
        source, evidence = self.register_game_library_unit()
        other_source = "src/game/other.c"
        functions = json.loads(project_state.FUNCTIONS_FILE.read_text())
        units = json.loads(project_state.SOURCE_UNITS_FILE.read_text())
        other_members = []
        for index, original in enumerate(list(functions["functions"])):
            member = json.loads(json.dumps(original))
            member["source"] = other_source
            member["symbol"] = f"func_150000{0x20 + index * 4:02X}"
            member["regions"]["us"]["symbol"] = member["symbol"]
            member["regions"]["us"]["vram"] = hex(0x15000020 + index * 4)
            functions["functions"].append(member)
            other_members.append(member["symbol"])
        other = json.loads(json.dumps(units["source_units"][0]))
        other.update(source=other_source, functions=other_members, integration="raw_asm")
        other["regions"]["us"].update(start="0x20", end="0x30")
        units["source_units"].append(other)
        project_state.FUNCTIONS_FILE.write_text(json.dumps(functions))
        project_state.SOURCE_UNITS_FILE.write_text(json.dumps(units))
        other_path = self.root / other_source
        content = project_state.source_unit_skeleton_content(other_source, evidence, other_members)
        other_path.write_text(content)
        (self.root / "config/game/us.yaml").write_text(
            "      - [0x0, lib, sdk, example, .text]\n      - [0x10, asm]\n"
            "      - [0x20, asm]\n      - [0x30, asm]\n"
        )
        project_state.retire_library_units(
            SimpleNamespace(evidence_reference=evidence, sources=[source])
        )
        self.assertFalse((self.root / source).exists())
        self.assertEqual(content, other_path.read_text())
        self.assertEqual(
            [other_source],
            [u["source"] for u in json.loads(project_state.SOURCE_UNITS_FILE.read_text())["source_units"]],
        )

    def test_retire_source_filter_rejects_unknown_source_without_changes(self) -> None:
        source, evidence = self.register_game_library_unit()
        before = project_state.FUNCTIONS_FILE.read_bytes()
        with self.assertRaisesRegex(project_state.ProjectStateError, "requested sources"):
            project_state.retire_library_units(
                SimpleNamespace(evidence_reference=evidence, sources=["src/game/missing.c"])
            )
        self.assertEqual(before, project_state.FUNCTIONS_FILE.read_bytes())
        self.assertTrue((self.root / source).exists())

    def test_retire_mixed_game_library_unit_preserves_modified_source(self) -> None:
        source, evidence = self.register_game_library_unit()
        path = self.root / source
        path.write_text(path.read_text() + "/* contributor work */\n")
        before = project_state.FUNCTIONS_FILE.read_bytes()
        with self.assertRaisesRegex(project_state.ProjectStateError, "refusing to remove modified"):
            project_state.retire_library_units(SimpleNamespace(evidence_reference=evidence))
        self.assertEqual(before, project_state.FUNCTIONS_FILE.read_bytes())
        self.assertTrue(path.exists())

    def test_retire_game_library_unit_rejects_wrong_section_or_extent(self) -> None:
        source, evidence = self.register_game_library_unit()
        for entry in ("[0x0, lib, sdk, example, .data]\n      - [0x10, asm]",
                      "[0x0, lib, sdk, example, .text]\n      - [0x20, asm]"):
            with self.subTest(entry=entry):
                (self.root / "config/game/us.yaml").write_text("      - " + entry + "\n")
                with self.assertRaises(project_state.ProjectStateError):
                    project_state.retire_library_units(SimpleNamespace(evidence_reference=evidence))
                self.assertTrue((self.root / source).exists())

    def test_register_game_registers_function_without_source_unit(self) -> None:
        arguments = SimpleNamespace(
            identifier="func_game_test",
            source="src/game/func_game_test.c",
            us="func_15000000",
        )
        project_state.register_game(arguments)

        functions = json.loads(project_state.FUNCTIONS_FILE.read_text(encoding="utf-8"))
        units = json.loads(project_state.SOURCE_UNITS_FILE.read_text(encoding="utf-8"))
        self.assertEqual("raw_asm", functions["functions"][0]["regions"]["us"]["state"])
        self.assertEqual(4, functions["functions"][0]["regions"]["us"]["size_bytes"])
        self.assertEqual({"us"}, set(functions["functions"][0]["regions"]))
        self.assertEqual([], units["source_units"])
        self.assertTrue(project_state.SUMMARY_FILE.is_file())
        self.assertIn("Known functions: **1**", project_state.DOCUMENT_FILE.read_text(encoding="utf-8"))

    def test_register_game_rejects_an_existing_region_symbol(self) -> None:
        arguments = SimpleNamespace(
            identifier="func_game_test",
            source="src/game/func_game_test.c",
            us="func_15000000",
        )
        project_state.register_game(arguments)
        duplicate = SimpleNamespace(
            identifier="func_game_duplicate",
            source="src/game/func_game_duplicate.c",
            us="func_15000000",
        )

        with self.assertRaises(project_state.ProjectStateError):
            project_state.register_game(duplicate)

        functions = json.loads(project_state.FUNCTIONS_FILE.read_text(encoding="utf-8"))
        self.assertEqual(1, len(functions["functions"]))

    def write_split_assembly(self, split: bool) -> None:
        """Write a 16-byte parent span, optionally labelled at its interior return stub."""

        assembly = self.root / "reference" / "game" / "us" / "asm" / "sample.s"
        lines = [
            "glabel func_15000000",
            "    /* 0 15000000 03E00008 */  jr         $ra",
            "    /* 4 15000004 00000000 */   nop",
        ]
        if split:
            lines.append("glabel func_15000008")
        lines += [
            "    /* 8 15000008 03E00008 */  jr         $ra",
            "    /* C 1500000C 00000000 */   nop",
            "glabel func_15000010",
            "    /* 10 15000010 00000000 */  nop",
            "",
        ]
        assembly.write_text("\n".join(lines), encoding="utf-8")

    def register_split_parent_unit(self) -> str:
        source = "src/game/split_test.c"
        self.write_split_assembly(split=False)
        project_state.register_source_unit(SimpleNamespace(
            source=source, register_members=True, functions=None,
            us_start="0x0", us_end="0x10", evidence_kind="structural_analysis",
            evidence_reference="review/boundary.md",
        ))
        path = self.root / source
        path.write_text(path.read_text(encoding="utf-8").replace(
            project_state.global_asm_pragma(source, "func_15000000") + "\n",
            "void func_15000000(void) {\n}\n\nvoid func_15000008(void) {\n}\n",
        ), encoding="utf-8")
        project_state.mark_matched(SimpleNamespace(profile="us", symbol="func_15000000"))
        return source

    def test_split_game_function_partitions_matched_span_inside_its_unit(self) -> None:
        source = self.register_split_parent_unit()
        self.write_split_assembly(split=True)

        with redirect_stdout(io.StringIO()) as output:
            project_state.split_game_function(SimpleNamespace(
                parent="func_15000000", identifier="func_15000008", us="func_15000008",
            ))

        functions = json.loads(project_state.FUNCTIONS_FILE.read_text(encoding="utf-8"))["functions"]
        self.assertEqual(["func_15000000", "func_15000008"], [entry["symbol"] for entry in functions])
        parent, child = functions
        self.assertEqual({"state": "in_progress", "symbol": "func_15000000", "vram": "0x15000000", "size_bytes": 8}, parent["regions"]["us"])
        self.assertEqual("game", child["overlay"])
        self.assertEqual(source, child["source"])
        self.assertEqual({"state": "raw_asm", "symbol": "func_15000008", "vram": "0x15000008", "size_bytes": 8}, child["regions"]["us"])
        units = json.loads(project_state.SOURCE_UNITS_FILE.read_text(encoding="utf-8"))["source_units"]
        self.assertEqual(["func_15000000", "func_15000008"], units[0]["functions"])
        self.assertEqual("in_progress", units[0]["regions"]["us"]["state"])
        self.assertEqual("raw_asm", units[0]["integration"])
        self.assertIn("parent span is now 8 bytes and awaits re-verification", output.getvalue())
        self.assertIn("Known functions: **2**", project_state.DOCUMENT_FILE.read_text(encoding="utf-8"))

    def test_split_game_function_rejects_symbols_outside_the_partitioned_span(self) -> None:
        self.register_split_parent_unit()
        before = (project_state.FUNCTIONS_FILE.read_bytes(), project_state.SOURCE_UNITS_FILE.read_bytes())

        with self.assertRaisesRegex(project_state.ProjectStateError, "not present in generated"):
            project_state.split_game_function(SimpleNamespace(
                parent="func_15000000", identifier="func_15000008", us="func_15000008",
            ))
        self.write_split_assembly(split=True)
        with self.assertRaisesRegex(project_state.ProjectStateError, "not strictly inside"):
            project_state.split_game_function(SimpleNamespace(
                parent="func_15000000", identifier="func_15000010", us="func_15000010",
            ))
        with self.assertRaisesRegex(project_state.ProjectStateError, "already registered"):
            project_state.split_game_function(SimpleNamespace(
                parent="func_15000000", identifier="func_15000000", us="func_15000008",
            ))

        self.assertEqual(before, (project_state.FUNCTIONS_FILE.read_bytes(), project_state.SOURCE_UNITS_FILE.read_bytes()))

    def test_split_game_function_rejects_a_reference_that_does_not_partition_the_span(self) -> None:
        self.register_split_parent_unit()
        assembly = self.root / "reference" / "game" / "us" / "asm" / "sample.s"
        assembly.write_text("\n".join((
            "glabel func_15000000",
            "    /* 0 15000000 03E00008 */  jr         $ra",
            "    /* 4 15000004 00000000 */   nop",
            "glabel func_15000008",
            "    /* 8 15000008 03E00008 */  jr         $ra",
            "glabel func_1500000C",
            "    /* C 1500000C 00000000 */   nop",
            "glabel func_15000010",
            "    /* 10 15000010 00000000 */  nop",
            "",
        )), encoding="utf-8")

        with self.assertRaisesRegex(project_state.ProjectStateError, "does not partition"):
            project_state.split_game_function(SimpleNamespace(
                parent="func_15000000", identifier="func_15000008", us="func_15000008",
            ))

    def register_legacy_overlapping_parent(self) -> None:
        """Split the parent, then restore its legacy pre-split size and evidence."""

        self.register_split_parent_unit()
        evidence = json.loads(project_state.FUNCTIONS_FILE.read_text(encoding="utf-8"))[
            "functions"][0]["regions"]["us"]["evidence"]
        self.write_split_assembly(split=True)
        with redirect_stdout(io.StringIO()):
            project_state.split_game_function(SimpleNamespace(
                parent="func_15000000", identifier="func_15000008", us="func_15000008",
            ))
        data = json.loads(project_state.FUNCTIONS_FILE.read_text(encoding="utf-8"))
        parent = data["functions"][0]["regions"]["us"]
        parent.update(size_bytes=16, state="matched", evidence=evidence)
        project_state.write_json(project_state.FUNCTIONS_FILE, data)

    def test_correct_game_span_ends_parent_at_the_next_unit_member(self) -> None:
        self.register_legacy_overlapping_parent()

        with redirect_stdout(io.StringIO()) as output:
            project_state.correct_game_span(SimpleNamespace(symbol="func_15000000"))

        functions = json.loads(project_state.FUNCTIONS_FILE.read_text(encoding="utf-8"))["functions"]
        self.assertEqual({"state": "in_progress", "symbol": "func_15000000", "vram": "0x15000000", "size_bytes": 8}, functions[0]["regions"]["us"])
        self.assertEqual(8, functions[1]["regions"]["us"]["size_bytes"])
        self.assertIn("from 16 to 8 bytes and it awaits re-verification", output.getvalue())

    def test_correct_game_span_rejects_a_span_without_overlap_or_matching_reference(self) -> None:
        self.register_legacy_overlapping_parent()
        with redirect_stdout(io.StringIO()):
            project_state.correct_game_span(SimpleNamespace(symbol="func_15000000"))
        before = project_state.FUNCTIONS_FILE.read_bytes()
        with self.assertRaisesRegex(project_state.ProjectStateError, "does not overlap"):
            project_state.correct_game_span(SimpleNamespace(symbol="func_15000000"))
        self.assertEqual(before, project_state.FUNCTIONS_FILE.read_bytes())

        data = json.loads(before)
        data["functions"][0]["regions"]["us"]["size_bytes"] = 16
        project_state.write_json(project_state.FUNCTIONS_FILE, data)
        self.write_split_assembly(split=False)
        with self.assertRaisesRegex(project_state.ProjectStateError, "not present in generated|is not 8 bytes"):
            project_state.correct_game_span(SimpleNamespace(symbol="func_15000000"))

    def register_withdrawable_game_unit(self) -> str:
        source = "src/game/withdraw_test.c"
        project_state.register_source_unit(SimpleNamespace(
            source=source, register_members=True, functions=None,
            us_start="0x0", us_end="0x10", evidence_kind="structural_analysis",
            evidence_reference="review/boundary.md",
        ))
        return source

    def test_withdraw_boundary_preserves_function_inventory(self) -> None:
        source = self.register_withdrawable_game_unit()
        original = project_state.FUNCTIONS_FILE.read_bytes()
        project_state.withdraw_source_unit(SimpleNamespace(source=source))
        self.assertEqual(original, project_state.FUNCTIONS_FILE.read_bytes())
        self.assertEqual([], json.loads(project_state.SOURCE_UNITS_FILE.read_text())["source_units"])
        self.assertIn("boundary withdrawn", (self.root / source).read_text())

    def test_withdraw_boundary_restores_mixed_map_to_raw(self) -> None:
        source = self.register_withdrawable_game_unit()
        data = json.loads(project_state.SOURCE_UNITS_FILE.read_text())
        data["source_units"][0]["integration"] = "mixed"
        project_state.write_json(project_state.SOURCE_UNITS_FILE, data)
        map_path = self.root / "config/game/us.yaml"
        map_path.write_text(map_path.read_text().replace("[0x0, asm]", "[0x0, c, game/withdraw_test]"))
        project_state.withdraw_source_unit(SimpleNamespace(source=source))
        self.assertIn("[0x0, asm]", map_path.read_text())
        self.assertNotIn("game/withdraw_test", map_path.read_text())

    def test_withdraw_boundary_rejects_modified_source(self) -> None:
        source = self.register_withdrawable_game_unit()
        path = self.root / source
        path.write_text(path.read_text() + "void new_work(void) {}\n")
        before = project_state.SOURCE_UNITS_FILE.read_bytes()
        with self.assertRaisesRegex(project_state.ProjectStateError, "modified source"):
            project_state.withdraw_source_unit(SimpleNamespace(source=source))
        self.assertEqual(before, project_state.SOURCE_UNITS_FILE.read_bytes())

    def test_withdraw_boundary_rolls_back_render_failure(self) -> None:
        source = self.register_withdrawable_game_unit()
        paths = (project_state.SOURCE_UNITS_FILE, self.root / source, self.root / "config/game/us.yaml")
        before = {path: path.read_bytes() for path in paths}
        with patch.object(project_state, "render_progress", side_effect=RuntimeError("render failed")):
            with self.assertRaisesRegex(RuntimeError, "render failed"):
                project_state.withdraw_source_unit(SimpleNamespace(source=source))
        self.assertEqual(before, {path: path.read_bytes() for path in paths})

    def test_withdraw_boundary_remains_game_only(self) -> None:
        source = self.register_splittable_main_unit()
        before = project_state.SOURCE_UNITS_FILE.read_bytes()
        with self.assertRaisesRegex(project_state.ProjectStateError, "game functions"):
            project_state.withdraw_source_unit(SimpleNamespace(source=source))
        self.assertEqual(before, project_state.SOURCE_UNITS_FILE.read_bytes())

    def register_splittable_main_unit(self) -> str:
        assembly = self.root / "reference" / "us" / "asm" / "sample.s"
        assembly.write_text("\n".join((
            "glabel func_80001000",
            "    /* 0 80001000 03E00008 */  jr         $ra",
            "    /* 4 80001004 00000000 */   nop",
            "    /* 8 80001008 00000000 */  nop",
            "    /* C 8000100C 00000000 */  nop",
            "glabel func_80001010",
            "    /* 10 80001010 03E00008 */  jr         $ra",
            "    /* 14 80001014 00000000 */   nop",
            "glabel func_80001018",
            "    /* 18 80001018 03E00008 */  jr         $ra",
            "    /* 1C 8000101C 00000000 */   nop",
            "    /* 20 80001020 00000000 */  nop",
            "    /* 24 80001024 00000000 */  nop",
            "    /* 28 80001028 00000000 */  nop",
            "    /* 2C 8000102C 00000000 */  nop",
            "",
        )), encoding="utf-8")
        (self.root / "config" / "profiles" / "us.yaml").write_text(
            "    subsegments:\n"
            "      - [0x0, asm]\n"
            "      - [0x10, asm]\n"
            "      - [0x20, asm]\n"
            "      - [0x30, asm]\n",
            encoding="utf-8",
        )
        source = "src/main/split_test.c"
        with redirect_stdout(io.StringIO()):
            project_state.register_source_unit(SimpleNamespace(
                overlay="main", source=source, register_members=True, functions=None,
                us_start="0x0", us_end="0x30", evidence_kind="structural_analysis",
                evidence_reference="docs/evidence/split.md", replace_unreviewed_sources=None,
            ))
        return source

    def prepare_split_members(self, source: str) -> None:
        """Match the first two members, then reopen the second as a deferred candidate."""
        path = self.root / source
        path.write_text(path.read_text(encoding="utf-8").replace(
            '#pragma GLOBAL_ASM("asm/nonmatchings/main/split_test/func_80001000.s")',
            "typedef struct Shared {\n    s32 value;\n} Shared;\n\n"
            "void func_80001000(Shared *shared) {\n    shared->value = 0;\n}",
        ), encoding="utf-8")
        with redirect_stdout(io.StringIO()):
            project_state.mark_matched(SimpleNamespace(profile="us", symbol="func_80001000"))
        path.write_text(path.read_text(encoding="utf-8").replace(
            '#pragma GLOBAL_ASM("asm/nonmatchings/main/split_test/func_80001010.s")',
            "void shared_helper(Shared *);\n\nvoid func_80001010(Shared *shared) {\n    shared_helper(shared);\n}",
        ), encoding="utf-8")
        with redirect_stdout(io.StringIO()):
            project_state.mark_matched(SimpleNamespace(profile="us", symbol="func_80001010"))
            project_state.reopen_match(SimpleNamespace(
                profile="us", symbol="func_80001010", reason="trailing object pad"))

    def split_arguments(self, source: str, us_split: str) -> SimpleNamespace:
        return SimpleNamespace(source=source, new_source="src/main/split_test_tail.c", us_split=us_split)

    def test_split_source_unit_moves_tail_members_into_a_new_reviewed_unit(self) -> None:
        source = self.register_splittable_main_unit()
        self.prepare_split_members(source)
        with redirect_stdout(io.StringIO()) as output:
            project_state.split_source_unit(self.split_arguments(source, "0x10"))
        self.assertIn("src/main/split_test.c=0x0:0x10 (1 functions)", output.getvalue())
        self.assertIn("src/main/split_test_tail.c=0x10:0x30 (2 functions", output.getvalue())

        units = json.loads(project_state.SOURCE_UNITS_FILE.read_text(encoding="utf-8"))["source_units"]
        self.assertEqual(2, len(units))
        first, second = units
        self.assertEqual(("src/main/split_test.c", ["func_80001000"]), (first["source"], first["functions"]))
        self.assertEqual({"start": "0x0", "end": "0x10", "state": "candidate"}, first["regions"]["us"])
        self.assertEqual(("src/main/split_test_tail.c", ["func_80001010", "func_80001018"]),
                         (second["source"], second["functions"]))
        self.assertEqual({"start": "0x10", "end": "0x30", "state": "raw_asm"}, second["regions"]["us"])
        self.assertEqual("raw_asm", second["integration"])
        self.assertEqual(first["boundary_evidence"], second["boundary_evidence"])
        self.assertEqual("docs/evidence/split.md", second["boundary_evidence"]["us"]["reference"])

        functions = json.loads(project_state.FUNCTIONS_FILE.read_text(encoding="utf-8"))["functions"]
        by_symbol = {entry["symbol"]: entry for entry in functions}
        self.assertEqual("src/main/split_test.c", by_symbol["func_80001000"]["source"])
        self.assertEqual("matched", by_symbol["func_80001000"]["regions"]["us"]["state"])
        self.assertEqual("src/main/split_test_tail.c", by_symbol["func_80001010"]["source"])
        self.assertEqual("trailing object pad", by_symbol["func_80001010"]["deferred"]["reason"])
        self.assertEqual("src/main/split_test_tail.c", by_symbol["func_80001018"]["source"])

        head = (self.root / source).read_text(encoding="utf-8")
        self.assertTrue(project_state.source_unit_header_follows_includes(head))
        self.assertIn("void func_80001000(Shared *shared) {", head)
        self.assertNotIn("TODO: Implement these source-unit functions", head)
        self.assertNotIn("func_80001010", head)
        self.assertNotIn("func_80001018", head)
        self.assertTrue(head.endswith("}\n"))

        tail = (self.root / "src/main/split_test_tail.c").read_text(encoding="utf-8")
        self.assertTrue(tail.startswith('#include "types.h"\n\n/*\n * Reviewed source unit: src/main/split_test_tail.c\n'))
        self.assertTrue(project_state.source_unit_header_follows_includes(tail))
        self.assertIn(" * Boundary evidence: docs/evidence/split.md\n", tail)
        self.assertIn(" * - func_80001010\n * - func_80001018\n", tail)
        self.assertIn("typedef struct Shared {", tail)
        self.assertIn("CONKER_DEFERRED_CANDIDATE func_80001010", tail)
        self.assertIn("    shared_helper(shared);\n", tail)
        self.assertIn('#pragma GLOBAL_ASM("asm/nonmatchings/main/split_test_tail/func_80001010.s")', tail)
        self.assertIn('#pragma GLOBAL_ASM("asm/nonmatchings/main/split_test_tail/func_80001018.s")', tail)
        self.assertNotIn("split_test/", tail)
        self.assertNotIn("func_80001000", tail)
        _, _, restored = project_state.restore_deferred_candidate(
            "src/main/split_test_tail.c", "func_80001010")
        self.assertIn("void func_80001010(Shared *shared) {", restored)

        project_state.validate_project()
        self.assertTrue(project_state.DOCUMENT_FILE.is_file())

    def assert_split_rejected(self, source: str, us_split: str, message: str) -> None:
        before = {p: p.read_bytes() for p in self.root.rglob("*") if p.is_file()}
        with self.assertRaisesRegex(project_state.ProjectStateError, message):
            project_state.split_source_unit(self.split_arguments(source, us_split))
        self.assertEqual(before, {p: p.read_bytes() for p in self.root.rglob("*") if p.is_file()})

    def test_split_source_unit_rejects_unaligned_outside_or_non_member_offsets(self) -> None:
        source = self.register_splittable_main_unit()
        self.assert_split_rejected(source, "0x8", "16-byte aligned")
        self.assert_split_rejected(source, "0x20", "not a member start")
        self.assert_split_rejected(source, "0x0", "strictly inside")
        self.assert_split_rejected(source, "0x30", "strictly inside")
        self.assert_split_rejected(source, "zz", "hexadecimal offset")
        main_map = self.root / "config" / "profiles" / "us.yaml"
        main_map.write_text(main_map.read_text(encoding="utf-8").replace("      - [0x10, asm]\n", ""), encoding="utf-8")
        self.assert_split_rejected(source, "0x10", "must already exist")

    def test_split_source_unit_rejects_integrated_units_and_existing_targets(self) -> None:
        source = self.register_splittable_main_unit()
        (self.root / "src/main/split_test_tail.c").write_text("/* unrelated */\n", encoding="utf-8")
        self.assert_split_rejected(source, "0x10", "refusing to overwrite")
        (self.root / "src/main/split_test_tail.c").unlink()
        with self.assertRaisesRegex(project_state.ProjectStateError, "not registered"):
            project_state.split_source_unit(SimpleNamespace(
                source="src/main/missing.c", new_source="src/main/split_test_tail.c", us_split="0x10"))
        data = json.loads(project_state.SOURCE_UNITS_FILE.read_text(encoding="utf-8"))
        data["source_units"][0]["integration"] = "mixed"
        project_state.write_json(project_state.SOURCE_UNITS_FILE, data)
        main_map = self.root / "config" / "profiles" / "us.yaml"
        main_map.write_text(main_map.read_text(encoding="utf-8").replace(
            "[0x0, asm]", "[0x0, c, main/split_test]"), encoding="utf-8")
        self.assert_split_rejected(source, "0x10", "already has a map boundary")

    def mix_split_unit(self, source: str) -> Path:
        """Integrate the fixture unit as mixed C: one C map entry, no inner boundary."""
        data = json.loads(project_state.SOURCE_UNITS_FILE.read_text(encoding="utf-8"))
        data["source_units"][0]["integration"] = "mixed"
        project_state.write_json(project_state.SOURCE_UNITS_FILE, data)
        main_map = self.root / "config" / "profiles" / "us.yaml"
        main_map.write_text(main_map.read_text(encoding="utf-8")
                            .replace("[0x0, asm]", "[0x0, c, main/split_test]")
                            .replace("      - [0x10, asm]\n", ""), encoding="utf-8")
        return main_map

    def test_split_source_unit_maps_the_tail_of_a_mixed_unit_as_c(self) -> None:
        source = self.register_splittable_main_unit()
        self.prepare_split_members(source)
        main_map = self.mix_split_unit(source)
        with redirect_stdout(io.StringIO()):
            project_state.split_source_unit(self.split_arguments(source, "0x10"))
        self.assertEqual(
            "    subsegments:\n"
            "      - [0x0, c, main/split_test]\n"
            "      - [0x10, c, main/split_test_tail]\n"
            "      - [0x20, asm]\n"
            "      - [0x30, asm]\n",
            main_map.read_text(encoding="utf-8"))
        first, second = json.loads(
            project_state.SOURCE_UNITS_FILE.read_text(encoding="utf-8"))["source_units"]
        self.assertEqual(("mixed", "mixed"), (first["integration"], second["integration"]))
        self.assertEqual({"start": "0x0", "end": "0x10"},
                         {key: first["regions"]["us"][key] for key in ("start", "end")})
        self.assertEqual({"start": "0x10", "end": "0x30"},
                         {key: second["regions"]["us"][key] for key in ("start", "end")})
        project_state.validate_project()

    def test_mixed_split_rolls_back_the_map_on_failure(self) -> None:
        source = self.register_splittable_main_unit()
        self.prepare_split_members(source)
        self.mix_split_unit(source)
        before = {p: p.read_bytes() for p in self.root.rglob("*") if p.is_file()}
        with patch.object(project_state, "render_progress", side_effect=RuntimeError("render failed")):
            with self.assertRaisesRegex(RuntimeError, "render failed"):
                project_state.split_source_unit(self.split_arguments(source, "0x10"))
        self.assertEqual(before, {p: p.read_bytes() for p in self.root.rglob("*") if p.is_file()})

    def test_split_source_unit_rolls_back_every_file_on_failure(self) -> None:
        source = self.register_splittable_main_unit()
        self.prepare_split_members(source)
        with redirect_stdout(io.StringIO()):
            project_state.progress(SimpleNamespace(render=True, check=False))
        before = {p: p.read_bytes() for p in self.root.rglob("*") if p.is_file()}
        with patch.object(project_state, "render_progress", side_effect=RuntimeError("render failed")):
            with self.assertRaisesRegex(RuntimeError, "render failed"):
                project_state.split_source_unit(self.split_arguments(source, "0x10"))
        self.assertEqual(before, {p: p.read_bytes() for p in self.root.rglob("*") if p.is_file()})
        self.assertFalse((self.root / "src/main/split_test_tail.c").exists())

    SPLIT_PAGE = "docs/evidence/two_objects.md"
    SPLIT_RODATA = 0x800A1060

    def prepare_completed_split_unit(self) -> str:
        """One completed GAME unit 0x0-0x40 holding two original objects, with a reviewed split layout."""
        assembly = self.root / "reference/game/us/asm/sample.s"
        lines = []
        for offset, size in ((0x0, 0x10), (0x10, 0x20), (0x30, 0x10)):
            lines.append(f"glabel func_150000{offset:02X}")
            lines += [f"    /* {at:X} 150000{at:02X} 00000000 */  nop" for at in range(offset, offset + size, 4)]
        assembly.write_text("\n".join(lines) + "\n", encoding="utf-8")
        source = "src/game/whole.c"
        symbols = ["func_15000000", "func_15000010", "func_15000030"]
        functions = [{"symbol": symbol, "overlay": "game", "source": source, "regions": {"us": {
            "state": "matched", "symbol": symbol, "vram": f"0x{symbol[5:]}", "size_bytes": 16,
            "evidence": {"current_differences": 0, "rom_sha1": "a" * 40, "verified_revision": "working-tree"}}}}
            for symbol in symbols]
        unit = {"source": source, "functions": symbols, "integration": "c",
                "boundary_evidence": {"us": {"kind": "structural_analysis", "reference": "docs/evidence/whole.md",
                                             "reviewed": True}},
                "regions": {"us": {"start": "0x0", "end": "0x40", "state": "complete"}}}
        path = self.root / source
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text('#include "types.h"\n\n' + project_state.source_unit_header_comment(
            "src/game/whole.c", "docs/evidence/whole.md", []) + "\n"
            "f32 helper(f32);\n\n"
            "f32 func_15000000(void) {\n    return -10000.0f;\n}\n\n"
            "const s32 table[2] = { 0x00800060, 0x01000100 };\n\n"
            "f32 func_15000010(void) {\n    return 0.33f;\n}\n\n"
            "f32 func_15000030(void) {\n    return helper(0.33f);\n}\n", encoding="utf-8")
        (self.root / "config/game").mkdir(parents=True, exist_ok=True)
        (self.root / "config/game/us.yaml").write_text(
            "    subsegments:\n      - [0x0, c, game/whole]\n      - [0x40, asm]\n      - [0x100, asm]\n",
            encoding="utf-8")
        (self.root / "config/game/us-rodata.ld").write_text(
            "SECTIONS\n{\n"
            "    /* First literal. */\n"
            "    .game_rodata_whole_0 0x800A1060 (INFO) : SUBALIGN(4) { *whole.o(.rodata.whole_0) }\n"
            "    /* Second literal. */\n"
            "    .game_rodata_whole_4 0x800A1078 (INFO) : SUBALIGN(4) { *whole.o(.rodata.whole_4) }\n"
            "    .game_rodata_other 0x800A1080 (INFO) : SUBALIGN(4) { *other.o(.rodata) }\n"
            "}\n"
            "__game_rodata_whole_0_base = ADDR(.game_rodata_whole_0);\n"
            "__game_rodata_whole_4_base = ADDR(.game_rodata_whole_4) - 0x4;\n"
            "ASSERT(SIZEOF(.game_rodata_whole_0) == 0x4,\n       \"whole first literal changed\")\n"
            "ASSERT(SIZEOF(.game_rodata_whole_4) == 0x4, \"whole second literal changed\")\n"
            "ASSERT(SIZEOF(.game_rodata_other) == 0x10, \"other changed\")\n", encoding="utf-8")
        (self.root / "config/data").mkdir(parents=True, exist_ok=True)
        sources = ["src/game/whole.c", source]
        (self.root / "config/data/us.json").write_text(json.dumps({"owners": {"game": [
            {"address": "0x80090000", "section": ".data", "owner": {"sources": sources}},
            {"address": "0x800A1060", "section": ".rodata.whole_0", "owner": {"sources": sources}},
            {"address": "0x800A1078", "section": ".rodata.whole_4", "owner": {"sources": sources}},
            {"address": "0x800A1080", "section": ".rodata", "owner": {"sources": ["src/game/other.c"]}},
        ]}}, indent=2) + "\n", encoding="utf-8")
        (self.root / "include").mkdir(exist_ok=True)
        (self.root / "include/types.h").write_text("", encoding="utf-8")
        (self.root / "docs/evidence").mkdir(parents=True, exist_ok=True)
        (self.root / self.SPLIT_PAGE).write_text("# Two objects\n", encoding="utf-8")
        project_state.write_json(project_state.FUNCTIONS_FILE, {"schema_version": 1, "functions": functions})
        project_state.write_json(project_state.SOURCE_UNITS_FILE, {"schema_version": 1, "source_units": [unit]})
        project_state.validate_project()
        return source

    def completed_split_arguments(self, source: str, us_split: str = "0x10", **changes: str) -> SimpleNamespace:
        return SimpleNamespace(**{"source": source, "new_source": "src/game/whole_tail.c", "us_split": us_split,
                                  "completed_evidence": self.SPLIT_PAGE, "rodata_start": None, **changes})

    def run_completed_split(self, arguments: SimpleNamespace, *, second_rodata: bytes | None = None,
                            data: bytes | None = None, second_addend: int = 8,
                            unit_data: tuple[bytes | None, bytes | None] | None = None,
                            first_object: bytes | None = None, second_object: bytes | None = None):
        """Run the split with synthetic halves: the first reads its literal, the second its own."""
        import struct
        import test_source_unit_split_check as halves
        first_rodata = halves.FIRST_RODATA
        tail_rodata = second_rodata if second_rodata is not None else halves.SECOND_RODATA
        tail_words = [halves.LUI_AT, halves.lwc1(second_addend), halves.JR_RA] + [halves.NOP] * 9
        objects = {"whole.c": halves.half(first_rodata, 0),
                   "whole_tail.c": halves.half(tail_rodata, second_addend, text_words=tail_words)}
        code = struct.pack(">4I", halves.LUI_AT | 0x800A, halves.lwc1(0x1060), halves.JR_RA, halves.NOP)
        code += struct.pack(">12I", halves.LUI_AT | 0x800A, halves.lwc1(0x1078), halves.JR_RA, *[halves.NOP] * 9)
        image = data if data is not None else halves.DATA
        variables = b""
        if first_object is not None:
            objects["whole.c"] = first_object
        if second_object is not None:
            objects["whole_tail.c"] = second_object
        if unit_data is not None:
            # Each half's .data, or None for a half without one; the ROM holds them one after the other.
            first_data, second_data = unit_data
            if first_data is not None:
                objects["whole.c"] = halves.data_half(first_rodata, 0, first_data, pointer=True)
            if second_data is not None:
                objects["whole_tail.c"] = halves.data_half(tail_rodata, second_addend, second_data,
                                                           text_words=tail_words)
            variables = halves.FIRST_DATA + halves.SECOND_DATA

        def read_data(address: int, size: int) -> bytes:
            if address < self.SPLIT_RODATA:
                return variables[address - 0x80090000:address - 0x80090000 + size]
            return image[address - self.SPLIT_RODATA:address - self.SPLIT_RODATA + size]

        def readers(code_base: int):
            self.assertEqual(code_base, 0x15000000)
            return (lambda address, size: code[address - code_base:address - code_base + size], read_data)
        with patch.object(project_state, "compile_split_half", side_effect=lambda path: objects[path.name]), \
                patch.object(project_state, "game_rom_readers", side_effect=readers), \
                patch.object(project_state, "game_data_image_end", return_value=0x800A1100), \
                redirect_stdout(io.StringIO()) as output:
            project_state.split_source_unit(arguments)
        return output.getvalue()

    def tree(self) -> dict[Path, bytes]:
        return {p: p.read_bytes() for p in self.root.rglob("*") if p.is_file()}

    def assert_completed_split_rejected(self, arguments: SimpleNamespace, message: str, **inputs) -> None:
        before = self.tree()
        with self.assertRaisesRegex(project_state.ProjectStateError, message):
            self.run_completed_split(arguments, **inputs)
        self.assertEqual(before, self.tree())

    def test_completed_unit_split_keeps_the_default_refusal(self) -> None:
        source = self.prepare_completed_split_unit()
        before = self.tree()
        for arguments in (SimpleNamespace(source=source, new_source="src/game/whole_tail.c", us_split="0x10"),
                          self.completed_split_arguments(source, completed_evidence=None)):
            with self.assertRaisesRegex(
                    project_state.ProjectStateError,
                    "split requires a raw-ASM or mixed source unit; completed C units keep their mapped extent"):
                project_state.split_source_unit(arguments)
        self.assertEqual(before, self.tree())

    def test_completed_unit_splits_into_two_whole_objects(self) -> None:
        source = self.prepare_completed_split_unit()
        before = json.loads(project_state.FUNCTIONS_FILE.read_text(encoding="utf-8"))["functions"]
        output = self.run_completed_split(self.completed_split_arguments(source))
        self.assertIn("src/game/whole.c=0x0:0x10 (1 functions, .rodata 0x800A1060+0x10)", output)
        self.assertIn("src/game/whole_tail.c=0x10:0x40 (2 functions, .rodata 0x800A1070+0x10)", output)
        self.assertEqual(
            "    subsegments:\n      - [0x0, c, game/whole]\n      - [0x10, c, game/whole_tail]\n"
            "      - [0x40, asm]\n      - [0x100, asm]\n",
            (self.root / "config/game/us.yaml").read_text(encoding="utf-8"))
        first, second = json.loads(project_state.SOURCE_UNITS_FILE.read_text(encoding="utf-8"))["source_units"]
        self.assertEqual((first["integration"], first["functions"], first["regions"]["us"]),
                         ("c", ["func_15000000"], {"start": "0x0", "end": "0x10", "state": "complete"}))
        self.assertEqual((second["source"], second["integration"], second["functions"], second["regions"]["us"]),
                         ("src/game/whole_tail.c", "c", ["func_15000010", "func_15000030"],
                          {"start": "0x10", "end": "0x40", "state": "complete"}))
        self.assertEqual(first["boundary_evidence"]["us"]["reference"], "docs/evidence/whole.md")
        self.assertEqual(second["boundary_evidence"]["us"],
                         {"kind": "structural_analysis", "reference": self.SPLIT_PAGE, "reviewed": True})
        # Function records move as they are: same total, nothing changed but the source of the moved ones.
        after = json.loads(project_state.FUNCTIONS_FILE.read_text(encoding="utf-8"))["functions"]
        self.assertEqual(len(after), len(before))
        self.assertEqual([{**entry, "source": ""} for entry in after], [{**entry, "source": ""} for entry in before])
        self.assertEqual([entry["source"] for entry in after],
                         ["src/game/whole.c", "src/game/whole_tail.c", "src/game/whole_tail.c"])
        head = (self.root / source).read_text(encoding="utf-8")
        tail = (self.root / "src/game/whole_tail.c").read_text(encoding="utf-8")
        self.assertIn("func_15000000", head)
        self.assertNotIn("func_15000010", head)
        self.assertIn(" * Reviewed source unit: src/game/whole_tail.c\n * Boundary evidence: " + self.SPLIT_PAGE, tail)
        self.assertIn("const s32 table[2] = { 0x00800060, 0x01000100 };\n\nf32 func_15000010(void)", tail)
        self.assertIn("f32 func_15000030(void) {\n    return helper(0.33f);\n}", tail)
        self.assertEqual(
            "SECTIONS\n{\n"
            "    /* First literal. */\n"
            "    .game_rodata_whole 0x800A1060 (INFO) : SUBALIGN(4) { *whole.o(.rodata) }\n"
            "    .game_rodata_whole_tail 0x800A1070 (INFO) : SUBALIGN(4) { *whole_tail.o(.rodata) }\n"
            "    .game_rodata_other 0x800A1080 (INFO) : SUBALIGN(4) { *other.o(.rodata) }\n"
            "}\n"
            "ASSERT(SIZEOF(.game_rodata_other) == 0x10, \"other changed\")\n"
            "ASSERT(SIZEOF(.game_rodata_whole) == 0x10, \"whole whole .rodata section changed\")\n"
            "ASSERT(SIZEOF(.game_rodata_whole_tail) == 0x10, \"whole_tail whole .rodata section changed\")\n",
            (self.root / "config/game/us-rodata.ld").read_text(encoding="utf-8"))
        owners = json.loads((self.root / "config/data/us.json").read_text(encoding="utf-8"))["owners"]["game"]
        self.assertEqual([(row["address"], row["section"], row["owner"]["sources"][-1]) for row in owners], [
            ("0x80090000", ".data", "src/game/whole.c"),
            ("0x800A1060", ".rodata", "src/game/whole.c"),
            ("0x800A1070", ".rodata", "src/game/whole_tail.c"),
            ("0x800A1080", ".rodata", "src/game/other.c")])
        project_state.validate_project()

    def test_completed_unit_split_rejects_an_address_that_is_no_object_start(self) -> None:
        source = self.prepare_completed_split_unit()
        self.assert_completed_split_rejected(self.completed_split_arguments(source, "0x18"), "16-byte aligned")
        # 0x20 is 16-byte aligned but lies inside func_15000010.
        self.assert_completed_split_rejected(self.completed_split_arguments(source, "0x20"), "not a member start")
        self.assert_completed_split_rejected(self.completed_split_arguments(source, "0x40"), "strictly inside")
        # 0x30 is a member start, but the first half's code would have to end at 0x10.
        self.assert_completed_split_rejected(
            self.completed_split_arguments(source, "0x30"), "not two whole objects: whole: .text ends at 0x15000010")

    def test_completed_unit_split_rejects_a_half_that_differs_from_the_rom(self) -> None:
        import struct
        source = self.prepare_completed_split_unit()
        other = struct.pack(">2I", 0x00800060, 0x01000100) + struct.pack(">f", 0.5) + bytes(4)
        self.assert_completed_split_rejected(
            self.completed_split_arguments(source),
            r"not two whole objects: whole_tail: \.rodata differs from the ROM at 0x800A1078", second_rodata=other)
        self.assert_completed_split_rejected(
            self.completed_split_arguments(source),
            r"not two whole objects: whole_tail: \.text differs from the ROM in 1 words", second_addend=4)
        self.assertFalse((self.root / "src/game/whole_tail.c").exists())

    def test_completed_unit_split_rejects_a_half_that_would_need_trimming(self) -> None:
        import struct
        import test_source_unit_split_check as halves
        source = self.prepare_completed_split_unit()
        # Another object's data stands where the second half's section padding would be.
        data = halves.FIRST_RODATA + halves.SECOND_RODATA[:12] + struct.pack(">I", 0x3F800000) + bytes(16)
        self.assert_completed_split_rejected(
            self.completed_split_arguments(source), "would have to be trimmed", data=data)

    def test_completed_unit_split_rolls_back_every_file_on_a_late_failure(self) -> None:
        source = self.prepare_completed_split_unit()
        with redirect_stdout(io.StringIO()):
            project_state.progress(SimpleNamespace(render=True, check=False))
        before = self.tree()
        with patch.object(project_state, "render_progress", side_effect=RuntimeError("render failed")):
            with self.assertRaisesRegex(RuntimeError, "render failed"):
                self.run_completed_split(self.completed_split_arguments(source))
        self.assertEqual(before, self.tree())
        self.assertFalse((self.root / "src/game/whole_tail.c").exists())

    def test_completed_unit_split_rejects_missing_evidence_layouts_and_other_units(self) -> None:
        import split_game_rodata
        source = self.prepare_completed_split_unit()
        self.assert_completed_split_rejected(
            self.completed_split_arguments(source, completed_evidence="docs/evidence/missing.md"),
            "existing page below docs/evidence/")
        self.assert_completed_split_rejected(
            self.completed_split_arguments(source, completed_evidence="README.md"),
            "existing page below docs/evidence/")
        self.assert_completed_split_rejected(
            self.completed_split_arguments(source, new_source="src/game/nested/whole_tail.c"), "beside the unit")
        with patch.dict(split_game_rodata.LAYOUTS, {"whole": (8, [(0, 4), (4, 4)])}):
            self.assert_completed_split_rejected(
                self.completed_split_arguments(source), "still has a reviewed split layout")

    def place_completed_unit_data(self) -> None:
        """Give the unit a reviewed .data placement of 0x20 bytes at 0x80090000 with a payload size."""
        path = self.root / "config/game/us-rodata.ld"
        script = path.read_text(encoding="utf-8")
        self.assertEqual(script.count("\n}\n"), 1)
        script = script.replace(
            "\n}\n", "\n    .game_rodata_whole_data 0x80090000 (INFO) : SUBALIGN(4) { *whole.o(.data) }\n"
                     "    .game_rodata_other_data 0x80090020 (INFO) : SUBALIGN(4) { *other.o(.data) }\n}\n")
        script += ("ASSERT(SIZEOF(.game_rodata_whole_data) == 0x20,\n       \"whole .data extent changed\")\n"
                   "__game_rodata_whole_data_payload_size = 0x14;\n"
                   "ASSERT(SIZEOF(.game_rodata_other_data) == 0x10, \"other .data extent changed\")\n")
        path.write_text(script, encoding="utf-8")

    def test_completed_unit_split_divides_the_units_data_section(self) -> None:
        import test_source_unit_split_check as halves
        source = self.prepare_completed_split_unit()
        self.place_completed_unit_data()
        output = self.run_completed_split(self.completed_split_arguments(source),
                                          unit_data=(halves.FIRST_DATA, halves.SECOND_DATA))
        self.assertIn("whole .data 0x80090000+0x10. whole_tail .data 0x80090010+0x10. ", output)
        script = (self.root / "config/game/us-rodata.ld").read_text(encoding="utf-8")
        self.assertIn(
            "    .game_rodata_whole_data 0x80090000 (INFO) : SUBALIGN(4) { *whole.o(.data) }\n"
            "    .game_rodata_whole_tail_data 0x80090010 (INFO) : SUBALIGN(4) { *whole_tail.o(.data) }\n"
            "    .game_rodata_other_data 0x80090020 (INFO) : SUBALIGN(4) { *other.o(.data) }\n}\n", script)
        self.assertIn(
            "ASSERT(SIZEOF(.game_rodata_whole_data) == 0x10, \"whole whole .data section changed\")\n"
            "ASSERT(SIZEOF(.game_rodata_whole_tail_data) == 0x10, \"whole_tail whole .data section changed\")\n"
            "ASSERT(SIZEOF(.game_rodata_other_data) == 0x10, \"other .data extent changed\")\n", script)
        # The whole sections are compared with the ROM, so no payload size remains.
        self.assertNotIn("__game_rodata_whole_data_payload_size", script)
        self.assertNotIn("whole .data extent changed", script)
        owners = json.loads((self.root / "config/data/us.json").read_text(encoding="utf-8"))["owners"]["game"]
        self.assertEqual([(row["address"], row["section"], row["owner"]["sources"][-1]) for row in owners], [
            ("0x80090000", ".data", "src/game/whole.c"),
            ("0x80090010", ".data", "src/game/whole_tail.c"),
            ("0x800A1060", ".rodata", "src/game/whole.c"),
            ("0x800A1070", ".rodata", "src/game/whole_tail.c"),
            ("0x800A1080", ".rodata", "src/game/other.c")])
        project_state.validate_project()

    def test_completed_unit_split_rejects_data_the_halves_do_not_fill(self) -> None:
        import test_source_unit_split_check as halves
        source = self.prepare_completed_split_unit()
        # Without a reviewed placement a half with .data has no address to be compared at.
        self.assert_completed_split_rejected(
            self.completed_split_arguments(source), r"has a \.data section and no reviewed address",
            unit_data=(halves.FIRST_DATA, None))
        self.place_completed_unit_data()
        # The second half leaves its variable to an extern: 0x10 of the placement's 0x20 would be unowned.
        self.assert_completed_split_rejected(
            self.completed_split_arguments(source), r"\.data sections hold 0x10 bytes, not the 0x20",
            unit_data=(halves.FIRST_DATA, None))
        # A half whose .data differs from the ROM.
        self.assert_completed_split_rejected(
            self.completed_split_arguments(source), r"whole_tail: \.data differs from the ROM at 0x80090010",
            unit_data=(halves.FIRST_DATA, bytes(16)))

    def test_split_does_not_copy_the_first_objects_definitions(self) -> None:
        text = ('#include "types.h"\n'
                "/* A note; with a semicolon. */\n"
                "typedef struct { s32 a; s32 b; } Pair;\n"
                "extern s32 D_80000010;\n"
                "f32 helper(f32);\n\n"
                "/* The unit's variables. */\n"
                "s32 D_80000000 = 0;\n"
                "Pair D_80000004[] = {\n    { 1, 2 }, /* ; */\n    { 3, 4 },\n};\n"
                "char *D_80000014 = \"a;b\";\n"
                "s16 D_80000018;  // kept: not named\n"
                "#define D_80000000_COUNT 4\n")
        kept, removed = project_state.drop_object_definitions(
            text, {"D_80000000", "D_80000004", "D_80000010", "D_80000014", "helper"})
        self.assertEqual(removed, ["D_80000000", "D_80000004", "D_80000014"])
        self.assertEqual(kept, ('#include "types.h"\n'
                                "/* A note; with a semicolon. */\n"
                                "typedef struct { s32 a; s32 b; } Pair;\n"
                                "extern s32 D_80000010;\n"
                                "f32 helper(f32);\n\n"
                                "/* The unit's variables. */\n"
                                "s16 D_80000018;  // kept: not named\n"
                                "#define D_80000000_COUNT 4\n"))
        self.assertEqual(project_state.drop_object_definitions(text, set()), (text, []))

    def test_split_definition_filter_knows_the_forms_a_preamble_can_hold(self) -> None:
        drop = project_state.drop_object_definitions
        # Function-pointer objects are definitions like any other.
        text = ("void (*D_1)(void) = start;\n"
                "s32 (*D_2[])(u8 *) = { NULL };\n"
                "void keep(void);\n")
        self.assertEqual(drop(text, {"D_1", "D_2", "keep"}), ("void keep(void);\n", ["D_1", "D_2"]))
        # A member or an initializer that carries an object's name does not make a definition.
        text = ("struct Pair { s32 count; };\n"
                "s32 other[] = { count };\n"
                "s32 count = 2;\n")
        self.assertEqual(drop(text, {"count"}), ("struct Pair { s32 count; };\ns32 other[] = { count };\n", ["count"]))
        # A function body ends its own statement and stays; so does what follows it.
        text = ("static s32 helper(void) {\n    return 1;\n}\n"
                "s32 D_3 = 1;\n"
                "s32 D_4 = 2;\n")
        self.assertEqual(drop(text, {"D_3"}), ("static s32 helper(void) {\n    return 1;\n}\ns32 D_4 = 2;\n", ["D_3"]))
        # A directive inside an initializer is stepped over, its unpaired quote included.
        text = ("s32 D_5[] = {\n#if 0\n#error can't\n#endif\n    2,\n};\n"
                "s32 D_6 = 3;\n")
        self.assertEqual(drop(text, {"D_6"}), (text[:text.index("s32 D_6")], ["D_6"]))
        # A brace or a comma inside a string is not structure.
        self.assertEqual(drop('char *a = "{,", *D_1 = "x";\ns32 keep = 1;\n', {"D_1"}), ("s32 keep = 1;\n", ["D_1"]))
        # A parameter that carries an object's name is not a definition, first or not.
        text = "void f(s32 D_7, s32 other);\nvoid g(s32 other, s32 D_7);\n"
        self.assertEqual(drop(text, {"D_7"}), (text, []))
        # Two declarators in one statement, one name listed once.
        self.assertEqual(drop("s32 D_7 = 1, D_8 = 2;\n", {"D_7", "D_8"}), ("", ["D_7", "D_8"]))
        # A type and an object in one statement cannot be taken apart safely.
        for text in ("struct Pair { s32 a; } D_9 = { 1 };\n", "const struct Pair { s32 a; } D_9 = { 1 };\n",
                     "static union Both { s32 a; f32 b; } D_9;\n"):
            with self.subTest(text=text), self.assertRaisesRegex(
                    project_state.ProjectStateError, "defined in one statement with its type"):
                drop(text, {"D_9"})
        # An object of a type defined elsewhere is an ordinary definition, braces in its initializer or not.
        self.assertEqual(drop("struct Pair D_9 = { 1 };\nenum Kind D_10 = 2;\n", {"D_9", "D_10"}), ("", ["D_9", "D_10"]))

    def test_completed_unit_split_rewrites_the_real_shapes_of_placements(self) -> None:
        # Two pieces of a split layout under one comment, a placement written over several
        # lines, a payload size, and the unit's placements as the last lines of SECTIONS.
        script = ("SECTIONS\n{\n"
                  "    /* Other. */\n"
                  "    .game_rodata_other 0x800A0000 (INFO) : SUBALIGN(4) { *other.o(.rodata) }\n"
                  "    /* Unit evidence. */\n"
                  "    .game_rodata_whole_0 0x800A1060 (INFO) : SUBALIGN(4) { *whole.o(.rodata.whole_0) }\n"
                  "    .game_rodata_whole_4 0x800A1078 (INFO) : SUBALIGN(4)\n"
                  "    {\n"
                  "        *whole.o(.rodata.whole_4)\n"
                  "    }\n"
                  "}\n"
                  "__game_rodata_whole_0_base = ADDR(.game_rodata_whole_0);\n"
                  "ASSERT(SIZEOF(.game_rodata_other) == 0x10, \"other changed\")\n"
                  "ASSERT(SIZEOF(.game_rodata_whole_0) == 0x4,\n       \"whole first literal changed\")\n"
                  "ASSERT(SIZEOF(.game_rodata_whole_4) == 0x4, \"whole second literal changed\")\n"
                  "__game_rodata_whole_4_payload_size = 0x4;\n")
        expected = ("SECTIONS\n{\n"
                    "    /* Other. */\n"
                    "    .game_rodata_other 0x800A0000 (INFO) : SUBALIGN(4) { *other.o(.rodata) }\n"
                    "    /* Unit evidence. */\n"
                    "    .game_rodata_whole 0x800A1060 (INFO) : SUBALIGN(4) { *whole.o(.rodata) }\n"
                    "    .game_rodata_whole_tail 0x800A1070 (INFO) : SUBALIGN(4) { *whole_tail.o(.rodata) }\n"
                    "}\n"
                    "ASSERT(SIZEOF(.game_rodata_other) == 0x10, \"other changed\")\n"
                    "ASSERT(SIZEOF(.game_rodata_whole) == 0x10, \"whole whole .rodata section changed\")\n"
                    "ASSERT(SIZEOF(.game_rodata_whole_tail) == 0x10, \"whole_tail whole .rodata section changed\")\n")
        halves = [("whole", 0x800A1060, 0x10), ("whole_tail", 0x800A1070, 0x10)]
        self.assertEqual(project_state.rewrite_split_rodata_placements(script, "whole", halves), expected)
        # A whole placement that keeps its name loses the payload size that would hide its padding.
        whole = ("SECTIONS\n{\n"
                 "    .game_rodata_whole 0x800A1060 (INFO) : SUBALIGN(4)\n    {\n        *whole.o(.rodata)\n    }\n"
                 "}\n"
                 "ASSERT(SIZEOF(.game_rodata_whole) == 0x20, \"whole changed\")\n"
                 "__game_rodata_whole_payload_size = 0x1C;\n")
        self.assertEqual(
            project_state.rewrite_split_rodata_placements(whole, "whole", halves),
            "SECTIONS\n{\n"
            "    .game_rodata_whole 0x800A1060 (INFO) : SUBALIGN(4) { *whole.o(.rodata) }\n"
            "    .game_rodata_whole_tail 0x800A1070 (INFO) : SUBALIGN(4) { *whole_tail.o(.rodata) }\n"
            "}\n"
            "ASSERT(SIZEOF(.game_rodata_whole) == 0x10, \"whole whole .rodata section changed\")\n"
            "ASSERT(SIZEOF(.game_rodata_whole_tail) == 0x10, \"whole_tail whole .rodata section changed\")\n")
        # .data written over several lines.
        data = ("SECTIONS\n{\n"
                "    .game_rodata_whole_data 0x80090000 (INFO) : SUBALIGN(4)\n    {\n        *whole.o(.data)\n    }\n"
                "    .game_rodata_other_data 0x80090020 (INFO) : SUBALIGN(4) { *other.o(.data) }\n"
                "}\n"
                "ASSERT(SIZEOF(.game_rodata_whole_data) == 0x20, \"whole .data extent changed\")\n"
                "__game_rodata_whole_data_payload_size = 0x14;\n"
                "ASSERT(SIZEOF(.game_rodata_other_data) == 0x10, \"other .data extent changed\")\n")
        self.assertEqual(project_state.game_data_placement(data, "whole"), ("game_rodata_whole_data", 0x80090000, 0x20))
        self.assertEqual(
            project_state.rewrite_split_data_placements(
                data, "whole", [("whole", 0x80090000, 0x10), ("whole_tail", 0x80090010, 0x10)]),
            "SECTIONS\n{\n"
            "    .game_rodata_whole_data 0x80090000 (INFO) : SUBALIGN(4) { *whole.o(.data) }\n"
            "    .game_rodata_whole_tail_data 0x80090010 (INFO) : SUBALIGN(4) { *whole_tail.o(.data) }\n"
            "    .game_rodata_other_data 0x80090020 (INFO) : SUBALIGN(4) { *other.o(.data) }\n"
            "}\n"
            "ASSERT(SIZEOF(.game_rodata_whole_data) == 0x10, \"whole whole .data section changed\")\n"
            "ASSERT(SIZEOF(.game_rodata_whole_tail_data) == 0x10, \"whole_tail whole .data section changed\")\n"
            "ASSERT(SIZEOF(.game_rodata_other_data) == 0x10, \"other .data extent changed\")\n")

    def test_own_ground_runs_between_the_neighbouring_placements(self) -> None:
        script = ("    .game_rodata_low 0x800A1000 (INFO) : SUBALIGN(4) { *low.o(.rodata) }\n"
                  "    .game_rodata_whole 0x800A1060 (INFO) : SUBALIGN(4) { *whole.o(.rodata) }\n"
                  "    .game_rodata_high 0x800A1100 (INFO) : SUBALIGN(4)\n    {\n        *high.o(.rodata)\n    }\n"
                  "    .game_rodata_far 0x800B0000 (INFO) : SUBALIGN(4) { *far.o(.rodata) }\n"
                  "    .game_rodata_low_data 0x80090000 (INFO) : SUBALIGN(4) { *low.o(.data) }\n"
                  "ASSERT(SIZEOF(.game_rodata_low) == 0x30, \"low changed\")\n")
        self.assertEqual(project_state.game_rodata_own_ground(script, "whole", 0x800A1060), (0x800A1030, 0x800A1100))
        # With no placement below, the ground starts at the unit; with none above, it runs to the
        # end of the data image, so the highest unit of the image is covered too.
        self.assertEqual(project_state.game_rodata_own_ground("", "whole", 0x800A1060), (0x800A1060, 0x800A1060))
        self.assertEqual(project_state.game_rodata_own_ground("", "whole", 0x800A1060, 0x800A2000),
                         (0x800A1060, 0x800A2000))
        self.assertEqual(project_state.game_rodata_own_ground(script, "far", 0x800B0000, 0x800B0100),
                         (0x800A1100, 0x800B0100))

    def test_completed_unit_split_refuses_a_half_whose_literal_is_an_extern(self) -> None:
        import struct
        import test_source_unit_split_check as halves
        from test_objdiff_game_candidate import elf
        source = self.prepare_completed_split_unit()
        # The first half reads its literal through `extern f32 D_800A1060`: it has no .rodata, and
        # the bytes of both halves compare equal. The range no other unit owns shows the stand-in.
        words = [halves.LUI_AT, halves.lwc1(0), halves.JR_RA, halves.NOP]
        bare = elf([(".text", struct.pack(">4I", *words), 6)],
                   [("", 0, 0, 3, ".text"), ("D_800A1060", 0, 0, 0x10, "")], {".text": [(0, 5, 2), (4, 6, 2)]})
        script = self.root / "config/game/us-rodata.ld"
        script.write_text(script.read_text(encoding="utf-8").replace(
            "    /* First literal. */\n",
            "    .game_rodata_low 0x800A1000 (INFO) : SUBALIGN(4) { *low.o(.rodata) }\n    /* First literal. */\n")
            + "ASSERT(SIZEOF(.game_rodata_low) == 0x60, \"low changed\")\n", encoding="utf-8")
        self.assert_completed_split_rejected(
            self.completed_split_arguments(source, rodata_start="0x800A1070"),
            r"whole: the extern D_800A1060 reaches 0x800A1060 in the range 0x800A1060-0x800A1080",
            first_object=bare)

    def test_completed_unit_split_covers_the_last_unit_of_the_image(self) -> None:
        import test_source_unit_split_check as halves
        source = self.prepare_completed_split_unit()
        # No placement stands above the unit: the ground has to run to the end of the data image,
        # or an extern of the second half for data past both halves would pass.
        script = self.root / "config/game/us-rodata.ld"
        text = script.read_text(encoding="utf-8")
        text = text.replace("    .game_rodata_other 0x800A1080 (INFO) : SUBALIGN(4) { *other.o(.rodata) }\n", "")
        text = text.replace("ASSERT(SIZEOF(.game_rodata_other) == 0x10, \"other changed\")\n", "")
        script.write_text(text, encoding="utf-8")
        tail_words = [halves.LUI_AT, halves.lwc1(0), halves.JR_RA] + [halves.NOP] * 9
        reader = halves.half(halves.SECOND_RODATA, 0, symbol="D_800A1090", text_words=tail_words)
        self.assert_completed_split_rejected(
            self.completed_split_arguments(source),
            r"whole_tail: the extern D_800A1090 reaches 0x800A1090 in the range 0x800A1060-0x800A1100",
            second_object=reader)

    def test_completed_unit_split_places_an_unplaced_unit_at_its_given_start(self) -> None:
        source = self.prepare_completed_split_unit()
        script_path = self.root / "config/game/us-rodata.ld"
        owners_path = self.root / "config/data/us.json"
        # Take the unit's placements and rows away: it reads its data as before, but owns none yet.
        script_path.write_text(
            "SECTIONS\n{\n"
            "    .game_rodata_low 0x800A1000 (INFO) : SUBALIGN(4) { *low.o(.rodata) }\n"
            "    .game_rodata_other 0x800A1080 (INFO) : SUBALIGN(4) { *other.o(.rodata) }\n"
            "}\n"
            "ASSERT(SIZEOF(.game_rodata_low) == 0x60, \"low changed\")\n"
            "ASSERT(SIZEOF(.game_rodata_other) == 0x10, \"other changed\")\n", encoding="utf-8")
        owners = json.loads(owners_path.read_text(encoding="utf-8"))
        owners["owners"]["game"] = [row for row in owners["owners"]["game"] if row["section"] == ".rodata"]
        owners_path.write_text(json.dumps(owners, indent=2) + "\n", encoding="utf-8")
        self.assert_completed_split_rejected(self.completed_split_arguments(source), "give --rodata-start")
        output = self.run_completed_split(self.completed_split_arguments(source, rodata_start="0x800A1060"))
        self.assertIn(".rodata 0x800A1060+0x10", output)
        self.assertEqual(
            script_path.read_text(encoding="utf-8"),
            "SECTIONS\n{\n"
            "    .game_rodata_low 0x800A1000 (INFO) : SUBALIGN(4) { *low.o(.rodata) }\n"
            f"    /* Two original objects: {self.SPLIT_PAGE}. */\n"
            "    .game_rodata_whole 0x800A1060 (INFO) : SUBALIGN(4) { *whole.o(.rodata) }\n"
            "    .game_rodata_whole_tail 0x800A1070 (INFO) : SUBALIGN(4) { *whole_tail.o(.rodata) }\n"
            "    .game_rodata_other 0x800A1080 (INFO) : SUBALIGN(4) { *other.o(.rodata) }\n"
            "}\n"
            "ASSERT(SIZEOF(.game_rodata_low) == 0x60, \"low changed\")\n"
            "ASSERT(SIZEOF(.game_rodata_other) == 0x10, \"other changed\")\n"
            "ASSERT(SIZEOF(.game_rodata_whole) == 0x10, \"whole whole .rodata section changed\")\n"
            "ASSERT(SIZEOF(.game_rodata_whole_tail) == 0x10, \"whole_tail whole .rodata section changed\")\n")
        rows = json.loads(owners_path.read_text(encoding="utf-8"))["owners"]["game"]
        self.assertEqual([(row["address"], row["owner"]["sources"][-1]) for row in rows], [
            ("0x800A1060", "src/game/whole.c"), ("0x800A1070", "src/game/whole_tail.c"),
            ("0x800A1080", "src/game/other.c")])

    def test_completed_unit_split_leaves_the_first_objects_variables_out_of_the_new_file(self) -> None:
        import struct
        import test_source_unit_split_check as halves
        from test_objdiff_game_candidate import elf
        source = self.prepare_completed_split_unit()
        path = self.root / source
        text = path.read_text(encoding="utf-8")
        path.write_text(text.replace("f32 helper(f32);\n", "f32 helper(f32);\ns32 unit_count = 3;\n"), encoding="utf-8")
        self.place_completed_unit_data()
        # The first object defines unit_count in .data; the copied preamble must not define it again.
        words = [halves.LUI_AT, halves.lwc1(0), halves.JR_RA, halves.NOP]
        first = elf([(".text", struct.pack(">4I", *words), 6), (".rodata", halves.FIRST_RODATA, 2),
                     (".data", halves.FIRST_DATA[:12] + bytes(4), 3)],
                    [("", 0, 0, 3, ".text"), ("", 0, 0, 3, ".rodata"), ("unit_count", 0, 4, 0x11, ".data")],
                    {".text": [(0, 5, 2), (4, 6, 2)], ".data": [(12, 2, 2)]})
        output = self.run_completed_split(self.completed_split_arguments(source),
                                          unit_data=(None, halves.SECOND_DATA), first_object=first)
        self.assertIn("Not copied to src/game/whole_tail.c, as whole defines them: unit_count. ", output)
        tail = (self.root / "src/game/whole_tail.c").read_text(encoding="utf-8")
        self.assertIn("f32 helper(f32);\n\nconst s32 table[2]", tail)
        self.assertNotIn("unit_count", tail)
        self.assertIn("s32 unit_count = 3;", path.read_text(encoding="utf-8"))

    def test_split_rejects_placements_it_cannot_rewrite(self) -> None:
        script = "    .game_rodata_whole 0x800A1060 (INFO) : SUBALIGN(4) { *whole.o(.rodata) } /* note */\n"
        with self.assertRaisesRegex(project_state.ProjectStateError, "not in the reviewed one-statement form"):
            project_state.game_rodata_placements(script, "whole")
        self.assertEqual(project_state.game_rodata_placements(script.replace(" /* note */", ""), "whole"),
                         [("game_rodata_whole", 0x800A1060, ".rodata")])

    def test_conker_prepares_the_game_reference_for_a_completed_game_unit(self) -> None:
        script = (Path(__file__).resolve().parents[1] / "scripts/conker.sh").read_text(encoding="utf-8")
        block = script[script.index("    split-source-unit)"):script.index("    merge-source-units)")]
        self.assertIn('"$split_source" == src/game/* ', block)
        self.assertIn("make game-asm GAME_REFERENCE_PROFILE=us", block)
        self.assertIn('"$split_source" != src/game/* ', block)

    def test_completed_unit_split_keeps_the_order_of_other_owner_rows(self) -> None:
        def row(address: str, section: str, name: str) -> dict:
            return {"address": address, "section": section,
                    "owner": {"sources": [f"src/game/{name}.c"]}}

        # The real file is not in address order: later rows may stand before earlier ones.
        rows = [row("0x800B0000", ".rodata", "late"), row("0x80090000", ".data", "whole"),
                row("0x800A1060", ".rodata.whole_0", "whole"), row("0x80091000", ".rodata", "early"),
                row("0x800A1074", ".rodata.whole_4", "whole"), row("0x800A0000", ".rodata", "other")]
        content = json.dumps({"owners": {"game": rows}}, indent=2) + "\n"
        updated = json.loads(project_state.rewrite_split_data_owners(
            content, "src/game/whole.c",
            [("src/game/whole_tail.c", 0x800A1070), ("src/game/whole.c", 0x800A1060)]))
        self.assertEqual(updated["owners"]["game"], [
            rows[0], rows[1], row("0x800A1060", ".rodata", "whole"), row("0x800A1070", ".rodata", "whole_tail"),
            rows[3], rows[5]])
        # A unit without a row gets its rows before the first higher .rodata row ...
        added = json.loads(project_state.rewrite_split_data_owners(
            json.dumps({"owners": {"game": [rows[0], rows[1]]}}), "src/game/bare.c",
            [("src/game/bare.c", 0x800A2000), ("src/game/bare_tail.c", 0x800A2010)]))
        self.assertEqual(added["owners"]["game"], [
            row("0x800A2000", ".rodata", "bare"), row("0x800A2010", ".rodata", "bare_tail"), rows[0], rows[1]])
        # ... or, where rows of the section stand below it, the one with the nearest lower address.
        added = json.loads(project_state.rewrite_split_data_owners(
            json.dumps({"owners": {"game": [rows[3], rows[5], rows[0], rows[1]]}}), "src/game/bare.c",
            [("src/game/bare.c", 0x800A2000), ("src/game/bare_tail.c", 0x800A2010)]))
        self.assertEqual(added["owners"]["game"], [
            rows[3], rows[5], row("0x800A2000", ".rodata", "bare"), row("0x800A2010", ".rodata", "bare_tail"),
            rows[0], rows[1]])

    def test_completed_unit_split_places_a_unit_that_had_no_placement(self) -> None:
        script = ("SECTIONS\n{\n"
                  "    .game_rodata_late 0x800B0000 (INFO) : SUBALIGN(4) { *late.o(.rodata) }\n"
                  "    /* Other. */\n"
                  "    .game_rodata_other 0x800A0000 (INFO) : SUBALIGN(4) { *other.o(.rodata) }\n"
                  "    .game_rodata_other_data 0x80090000 (INFO) : SUBALIGN(4) { *other.o(.data) }\n"
                  "}\n"
                  "ASSERT(SIZEOF(.game_rodata_other) == 0x10, \"other changed\")\n")
        self.assertEqual(
            project_state.rewrite_split_rodata_placements(
                script, "bare", [("bare", 0x800A2000, 0x10), ("bare_tail", 0x800A2010, 0x20)],
                comment="Two original objects: docs/evidence/page.md."),
            "SECTIONS\n{\n"
            "    .game_rodata_late 0x800B0000 (INFO) : SUBALIGN(4) { *late.o(.rodata) }\n"
            "    /* Other. */\n"
            "    .game_rodata_other 0x800A0000 (INFO) : SUBALIGN(4) { *other.o(.rodata) }\n"
            "    /* Two original objects: docs/evidence/page.md. */\n"
            "    .game_rodata_bare 0x800A2000 (INFO) : SUBALIGN(4) { *bare.o(.rodata) }\n"
            "    .game_rodata_bare_tail 0x800A2010 (INFO) : SUBALIGN(4) { *bare_tail.o(.rodata) }\n"
            "    .game_rodata_other_data 0x80090000 (INFO) : SUBALIGN(4) { *other.o(.data) }\n"
            "}\n"
            "ASSERT(SIZEOF(.game_rodata_other) == 0x10, \"other changed\")\n"
            "ASSERT(SIZEOF(.game_rodata_bare) == 0x10, \"bare whole .rodata section changed\")\n"
            "ASSERT(SIZEOF(.game_rodata_bare_tail) == 0x20, \"bare_tail whole .rodata section changed\")\n")

    def test_completed_evidence_option_is_refused_for_raw_units(self) -> None:
        source = self.register_splittable_main_unit()
        (self.root / "docs/evidence").mkdir(parents=True, exist_ok=True)
        (self.root / self.SPLIT_PAGE).write_text("# Two objects\n", encoding="utf-8")
        before = self.tree()
        with self.assertRaisesRegex(project_state.ProjectStateError,
                                    "--completed-evidence applies to completed C units only"):
            project_state.split_source_unit(SimpleNamespace(
                source=source, new_source="src/main/split_test_tail.c", us_split="0x10",
                completed_evidence=self.SPLIT_PAGE, rodata_start=None))
        self.assertEqual(before, self.tree())

    MERGE_BODIES = {
        "first": "typedef struct Shared {\n    s32 value;\n} Shared;\n\nvoid *copy(void *, const void *, u32);\n\n"
                 "void func_15000000(Shared *shared) {\n    shared->value = 0;\n}\n",
        "second": "/* second */\ntypedef struct Shared {\n    s32 value; /* same */\n} Shared;\n\n"
                  "void *copy(void *to, const void *from, u32 size);\n\n"
                  "void func_15000010(Shared *other) {\n    other->value = 1;\n}\n",
        "third": "extern f32 D_80000000[];\n\n"
                 "#if 0 /* CONKER_DEFERRED_CANDIDATE func_15000020 CURRENT (40) */\n"
                 "void func_15000020(void) {\n    D_80000000[0] = 1.0f;\n}\n"
                 "#endif /* CONKER_DEFERRED_CANDIDATE func_15000020 */\n"
                 '#pragma GLOBAL_ASM("asm/nonmatchings/third/func_15000020.s")\n'
                 '#pragma GLOBAL_ASM("asm/nonmatchings/third/func_15000028.s")\n',
    }
    MERGE_EVIDENCE = "docs/evidence/merged.md"

    def prepare_mergeable_units(self, *integrations: str, bodies: dict[str, str] | None = None) -> list[str]:
        """Register adjacent game units first, second, ... with the given integrations.

        The third unit holds a deferred candidate and a blocked raw function.
        """
        # A subtest may follow one whose merge succeeded.
        for name in self.MERGE_BODIES:
            (self.root / f"src/game/{name}.c").unlink(missing_ok=True)
        assembly = self.root / "reference/game/us/asm/sample.s"
        lines = []
        for offset in (0x0, 0x10, 0x20, 0x28, 0x30):
            lines += [f"glabel func_150000{offset:02X}",
                      f"    /* {offset:X} 150000{offset:02X} 03E00008 */  jr         $ra",
                      f"    /* {offset + 4:X} 150000{offset + 4:02X} 00000000 */   nop"]
        assembly.write_text("\n".join(lines) + "\n", encoding="utf-8")
        symbols = {"first": ["func_15000000"], "second": ["func_15000010"],
                   "third": ["func_15000020", "func_15000028"]}
        functions, units, sources = [], [], []
        entries = ["    subsegments:\n"]
        for index, (name, integration) in enumerate(zip(symbols, integrations)):
            source = f"src/game/{name}.c"
            reference = f"docs/evidence/{name}.md"
            for symbol in symbols[name]:
                region = {"state": "matched", "symbol": symbol, "vram": f"0x{symbol[5:]}", "size_bytes": 8,
                          "evidence": {"current_differences": 0, "rom_sha1": "a" * 40,
                                       "verified_revision": "working-tree"}}
                entry = {"symbol": symbol, "overlay": "game", "source": source, "regions": {"us": region}}
                if integration == "raw_asm" or name == "third" and integration == "mixed":
                    del region["evidence"]
                    region["state"] = "raw_asm"
                if name == "third" and integration == "mixed":
                    if symbol == "func_15000020":
                        entry["deferred"] = {"reason": "needs its literals", "current_score": 40,
                                             "recorded_revision": "working-tree", "candidate_preserved": True}
                    else:
                        region["state"] = "blocked"
                        entry["blocked"] = {"reason": "unknown callee", "recorded_revision": "working-tree"}
                functions.append(entry)
            pending = [entry["symbol"] for entry in functions
                       if entry["source"] == source and not project_state.is_complete(entry)]
            start, end = index * 0x10, index * 0x10 + 0x10
            units.append({
                "source": source, "functions": symbols[name], "integration": integration,
                "boundary_evidence": {"us": {"kind": "structural_analysis", "reference": reference,
                                             "reviewed": True}},
                "regions": {"us": {"start": f"0x{start:X}", "end": f"0x{end:X}",
                                   "state": "complete" if integration == "c" else "raw_asm"}},
            })
            mapped = source.removeprefix("src/").removesuffix(".c")
            entries.append(f"      - [0x{start:X}, asm]\n" if integration == "raw_asm"
                           else f"      - [0x{start:X}, c, {mapped}]\n")
            path = self.root / source
            path.parent.mkdir(parents=True, exist_ok=True)
            if integration == "raw_asm":
                content = project_state.source_unit_skeleton_content(source, reference, pending)
            else:
                extra = '#include "game_functions.h"\n' if name == "second" else ""
                content = (f'#include "types.h"\n{extra}\n' + project_state.source_unit_header_comment(
                    f"src/game/{name}.c", reference, pending) + "\n" + (bodies or {}).get(
                        name, self.MERGE_BODIES[name]))
            path.write_text(content, encoding="utf-8")
            sources.append(source)
        entries += [f"      - [0x{len(integrations) * 0x10:X}, asm]\n", "      - [0x100, asm]\n"]
        (self.root / "config/game/us.yaml").write_text("".join(entries), encoding="utf-8")
        for name in ("types.h", "game_functions.h"):
            (self.root / "include").mkdir(exist_ok=True)
            (self.root / "include" / name).write_text("", encoding="utf-8")
        project_state.write_json(project_state.FUNCTIONS_FILE, {"schema_version": 1, "functions": functions})
        # The inventory does not have to list units in address order.
        project_state.write_json(project_state.SOURCE_UNITS_FILE,
                                 {"schema_version": 1, "source_units": units[1:] + units[:1]})
        (self.root / "docs/evidence").mkdir(parents=True, exist_ok=True)
        (self.root / self.MERGE_EVIDENCE).write_text("# Evidence\n", encoding="utf-8")
        project_state.validate_project()
        return sources

    def merge_arguments(self, sources: list[str], reference: str = MERGE_EVIDENCE) -> SimpleNamespace:
        return SimpleNamespace(source=sources[0], merge_sources=sources[1:], evidence_reference=reference)

    def merge_snapshot(self) -> dict[Path, bytes | None]:
        return {p: p.read_bytes() if p.is_file() else None for p in self.root.rglob("*")}

    def assert_merge_rejected(self, sources: list[str], message: str, **arguments: str) -> None:
        before = self.merge_snapshot()
        with self.assertRaisesRegex(project_state.ProjectStateError, message):
            project_state.merge_source_units(self.merge_arguments(sources, **arguments))
        self.assertEqual(before, self.merge_snapshot())

    def edit_unit(self, source: str, **changes: object) -> None:
        data = json.loads(project_state.SOURCE_UNITS_FILE.read_text(encoding="utf-8"))
        next(unit for unit in data["source_units"] if unit["source"] == source).update(changes)
        project_state.write_json(project_state.SOURCE_UNITS_FILE, data)

    def replace_in(self, path: str, old: str, new: str) -> None:
        text = (self.root / path).read_text(encoding="utf-8")
        self.assertIn(old, text)
        (self.root / path).write_text(text.replace(old, new), encoding="utf-8")

    def prepare_rename(self) -> list[tuple[str, str]]:
        first, second = self.prepare_mergeable_units("c", "c")
        overlays = project_state.load_json(project_state.OVERLAYS_FILE)
        overlays["overlays"]["game"]["vram"] = "0x15000000"
        project_state.write_json(project_state.OVERLAYS_FILE, overlays)
        functions = project_state.load_json(project_state.FUNCTIONS_FILE)
        functions["functions"][0]["regions"]["eu"] = {
            "vram": "0x15001000", "symbol": "regional_alias", "state": "raw_asm"}
        project_state.write_json(project_state.FUNCTIONS_FILE, functions)
        (self.root / "scripts").mkdir()
        (self.root / "config/data").mkdir()
        (self.root / "config/data/us.json").write_text(json.dumps({"owners": {"game": [
            {"address": "0x800A0000", "section": ".rodata.abc_0", "owner": {"sources": [first]}},
            {"address": "0x800A0100", "section": ".data", "owner": {"sources": [second]}},
        ]}}, indent=2) + "\n")
        (self.root / "config/game/us-rodata.ld").write_text(
            "    .game_rodata_abc_0 0x800A0000 (INFO) : SUBALIGN(4) { *first.o(.rodata.abc_0) }\n"
            "    .game_rodata_second_data 0x800A0100 (INFO) : SUBALIGN(4)\n    {\n        *second.o(.data)\n    }\n"
            'ASSERT(SIZEOF(.game_rodata_abc_0) == 0x4,\n       "first literal")\n'
            "__game_rodata_abc_0_base = ADDR(.game_rodata_abc_0);\n")
        (self.root / "scripts/split_game_rodata.py").write_text(
            "SPLITS = {\n    ('first', 'abc'): (0x10, [(0, 4)]),\n}\n")
        (self.root / "Makefile").write_text(
            "GAME_SPLIT_RODATA_OBJS := first.o other.o\nGAME_MAINTAINED_ASM := another\n")
        (self.root / "config/game/us-defined-globals.json").write_text(
            '{"globals": [{"units": ["first", "second"]}], "static_storage": [{"unit": "first"}]}\n')
        (self.root / "config/type-audit-pinned.json").write_text(
            '{\n  "pinned": [\n    {"unit": "src/game/first.c", "subject": "x", "declared": "s32"},\n'
            '    {"unit": "src/game/second.c", "subject": "y", "declared": "s32"}\n  ]\n}\n')
        (self.root / "config/matching-mechanisms.json").write_text('{"evidence": ["src/game/first.c"]}\n')
        (self.root / "scripts/game_element_names.py").write_text("TABLES = {'x': ('src/game/first.c',)}\n")
        (self.root / "scripts/objdiff_data_targets.py").write_text("OWNERS = {'src/game/second.c'}\n")
        return [(first, "src/game/view_matrix.c"), (second, "src/game/actor_sounds.c")]

    def run_rename(self, pairs: list[tuple[str, str]], *, dry_run: bool = False) -> None:
        with redirect_stdout(io.StringIO()):
            project_state.rename_source_units(SimpleNamespace(move=pairs, dry_run=dry_run))

    def test_rename_preserves_identity_order_contents_and_split_bases(self) -> None:
        moves = self.prepare_rename()
        before = self.merge_snapshot()
        self.run_rename(moves, dry_run=True)
        self.assertEqual(before, self.merge_snapshot())
        self.run_rename(moves)
        project_state.validate_project()
        for old, new in moves:
            self.assertFalse((self.root / old).exists())
            self.assertEqual(before[self.root / old].replace(old.encode(), new.encode()), (self.root / new).read_bytes())
        for path in (project_state.SOURCE_UNITS_FILE, project_state.FUNCTIONS_FILE):
            expected = json.loads(before[path])
            for record in expected.get("functions", expected.get("source_units")):
                record["source"] = dict(moves)[record["source"]]
            self.assertEqual(expected, project_state.load_json(path))
        self.assertIn("[0x0, c, game/view_matrix]", (self.root / "config/game/us.yaml").read_text())
        self.assertIn("[0x10, c, game/actor_sounds]", (self.root / "config/game/us.yaml").read_text())
        script = (self.root / "config/game/us-rodata.ld").read_text()
        self.assertIn("\"view_matrix literal\"", script)
        self.assertIn("*view_matrix.o(.rodata.abc_0)", script)
        self.assertIn("*actor_sounds.o(.data)", script)
        self.assertIn("__game_rodata_abc_0_base = ADDR(.game_rodata_abc_0);", script)
        self.assertIn("('view_matrix', 'abc'): (0x10, [(0, 4)])", (self.root / "scripts/split_game_rodata.py").read_text())
        self.assertIn("view_matrix.o other.o", (self.root / "Makefile").read_text())
        owners = project_state.load_json(self.root / "config/data/us.json")["owners"]["game"]
        self.assertEqual([["src/game/view_matrix.c"], ["src/game/actor_sounds.c"]], [r["owner"]["sources"] for r in owners])
        globals_data = project_state.load_json(self.root / "config/game/us-defined-globals.json")
        self.assertEqual(["actor_sounds", "view_matrix"], globals_data["globals"][0]["units"])
        self.assertEqual("view_matrix", globals_data["static_storage"][0]["unit"])
        pins = project_state.load_json(self.root / "config/type-audit-pinned.json")["pinned"]
        self.assertEqual(["src/game/actor_sounds.c", "src/game/view_matrix.c"], [p["unit"] for p in pins])
        self.assertIn("src/game/view_matrix.c", (self.root / "scripts/game_element_names.py").read_text())
        self.assertIn("src/game/actor_sounds.c", (self.root / "scripts/objdiff_data_targets.py").read_text())
        self.assertTrue(project_state.SUMMARY_FILE.exists())

    def test_rename_moves_units_between_directories_without_changing_objects(self) -> None:
        first, second = (pair[0] for pair in self.prepare_rename())
        moves = [(first, "src/game/effects/fire/first.c"), (second, "src/game/effects/second.c")]
        built = self.root / "build/game-integrated/us/src/game/first.o"
        built.parent.mkdir(parents=True)
        built.write_bytes(b"old object")
        before = self.merge_snapshot()
        self.run_rename(moves, dry_run=True)
        self.assertEqual(before, self.merge_snapshot())
        self.run_rename(moves)
        project_state.validate_project()
        for old, new in moves:
            self.assertFalse((self.root / old).exists())
            self.assertEqual(before[self.root / old].replace(old.encode(), new.encode()), (self.root / new).read_bytes())
        for path in ("Makefile", "scripts/split_game_rodata.py", "config/game/us-defined-globals.json",
                     "config/game/us-rodata.ld"):
            self.assertEqual(before[self.root / path], (self.root / path).read_bytes())
        for path in (project_state.SOURCE_UNITS_FILE, project_state.FUNCTIONS_FILE):
            expected = json.loads(before[path])
            for record in expected.get("functions", expected.get("source_units")):
                record["source"] = dict(moves)[record["source"]]
            self.assertEqual(expected, project_state.load_json(path))
        self.assertIn("[0x0, c, game/effects/fire/first]", (self.root / "config/game/us.yaml").read_text())
        self.assertIn("src/game/effects/fire/first.c", (self.root / "config/type-audit-pinned.json").read_text())
        self.assertIn("src/game/effects/second.c", (self.root / "scripts/objdiff_data_targets.py").read_text())
        self.assertEqual(b"old object", built.read_bytes())
        self.run_rename([(moves[0][1], "src/game/effects/first_hit.c"), (moves[1][1], second)])
        self.assertIn("src/game/effects/first_hit.c", (self.root / "scripts/game_element_names.py").read_text())
        owners = project_state.load_json(self.root / "config/data/us.json")["owners"]["game"]
        self.assertEqual([["src/game/effects/first_hit.c"], [second]], [r["owner"]["sources"] for r in owners])
        self.assertIn("*first_hit.o(.rodata.abc_0)", (self.root / "config/game/us-rodata.ld").read_text())

    def test_rename_rejects_unsafe_or_occupied_directory_moves(self) -> None:
        first, second = (pair[0] for pair in self.prepare_rename())
        game = self.root / "src/game"
        (game / "alias").symlink_to(self.root / "scripts", target_is_directory=True)
        (game / "blocked").write_text("a file")
        before = self.merge_snapshot()
        for target in (first, "src/game/data/first.c", "src/game/data/extra/first.c", "src/game/./first.c",
                       "src/game/a/../first.c", "src/game/Upper/first.c", "src/game/one//first.c",
                       "src/game/wrong-dir/first.c", "src/game/blocked/first.c", "src/game/alias/sub/first.c",
                       "src/game/dir/second.c", "src/game/dir/view_second.c", "src/main/first.c"):
            with self.subTest(target=target), self.assertRaises(project_state.ProjectStateError):
                self.run_rename([(first, target)], dry_run=True)
            self.assertEqual(before, self.merge_snapshot())
        moves = [(first, "src/game/camera/first.c")]
        for name in ("src/game/other/First.c", "src/game/camera/first.s",
                     "build/game-integrated/us/src/game/camera/first.o",
                     "build/game-integrated/us/src/game/elsewhere/FIRST.o"):
            path = self.root / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(b"occupied")
            before = self.merge_snapshot()
            with self.subTest(occupied=name), self.assertRaises(project_state.ProjectStateError):
                self.run_rename(moves)
            self.assertEqual(before, self.merge_snapshot())
            path.unlink()
        with self.assertRaises(project_state.ProjectStateError):
            self.run_rename([(first, "src/game/camera/new.c"), (second, "src/game/other/new.c")])

    def test_rename_restores_only_new_directories_on_failure(self) -> None:
        first, second = (pair[0] for pair in self.prepare_rename())
        (self.root / "src/game/effects").mkdir()
        moves = [(first, "src/game/effects/fire/first.c"), (second, "src/game/math/vector/second.c")]
        before = self.merge_snapshot()

        def fail(_functions):
            for _, new in moves:
                self.assertTrue((self.root / new).is_file())
            raise KeyboardInterrupt()

        with patch.object(project_state, "render_progress", side_effect=fail):
            with self.assertRaises(KeyboardInterrupt):
                self.run_rename(moves)
        self.assertEqual(before, self.merge_snapshot())

        mkdir = Path.mkdir

        def fail_at_leaf(directory, *args, **kwargs):
            if directory.name == "vector":
                raise OSError("cannot create leaf")
            mkdir(directory, *args, **kwargs)

        with patch.object(Path, "mkdir", fail_at_leaf):
            with self.assertRaisesRegex(project_state.ProjectStateError, "cannot create leaf"):
                self.run_rename(moves)
        self.assertEqual(before, self.merge_snapshot())

    def test_rename_checks_nested_owners_selectors_and_map_references(self) -> None:
        first, _ = self.prepare_rename()
        moved = "src/game/camera/first.c"
        self.run_rename([(first[0], moved)])
        for path, old, new in (
            ("config/game/us.yaml", "[0x20, asm]", "{start: 0x20, type: .data, name: game/camera/first}"),
            ("config/data/us.json", moved, first[0]),
            ("config/game/us-rodata.ld", "*first.o", "*other.o"),
            ("Makefile", "first.o", "wrong.o"),
            ("Makefile", "ASM := another", "ASM := other/first another"),
            ("scripts/game_element_names.py", moved, "src/game/math/first.c"),
        ):
            original = (self.root / path).read_text()
            self.replace_in(path, old, new)
            before = self.merge_snapshot()
            with self.subTest(path=path, new=new), self.assertRaises(project_state.ProjectStateError):
                self.run_rename([(moved, "src/game/math/first.c")])
            self.assertEqual(before, self.merge_snapshot())
            (self.root / path).write_text(original)

    def test_rename_moves_evidence_paths_in_other_units_type_pins(self) -> None:
        first, _ = self.prepare_rename()
        pins = self.root / "config/type-audit-pinned.json"
        self.replace_in("config/type-audit-pinned.json", '"unit": "src/game/first.c"',
                        '"unit": "include/globals.h", "evidence": "caller in src/game/first.c:42"')
        self.run_rename([(first[0], "src/game/effects/first.c")])
        row = project_state.load_json(pins)["pinned"][0]
        self.assertEqual("include/globals.h", row["unit"])
        self.assertEqual("caller in src/game/effects/first.c:42", row["evidence"])
        self.run_rename([("src/game/effects/first.c", first[1])])
        self.assertEqual("caller in src/game/view_matrix.c:42", project_state.load_json(pins)["pinned"][0]["evidence"])

    def test_rename_rejects_duplicate_stems_paths_and_stale_inputs(self) -> None:
        first, second = self.prepare_rename()
        (self.root / "src/game/effects").mkdir()
        (self.root / "src/game/effects/Light.c").write_text("/* other unit */\n")
        build = self.root / "build/game-integrated/us/src/game"
        build.mkdir(parents=True)
        (build / "stale.o").write_bytes(b"old")
        before = self.merge_snapshot()
        for pairs in ([first, first], [first, (second[0], first[1])], [(first[0], second[0])],
                      [("src/game/unknown.c", first[1])], [(first[0], "src/game/../bad.c")],
                      [(first[0], "src/game/light.c")], [(first[0], "src/game/stale.c")],
                      [(first[0], "src/game/view_second.c")]):
            with self.subTest(pairs=pairs), self.assertRaises(project_state.ProjectStateError):
                self.run_rename(pairs)
            self.assertEqual(before, self.merge_snapshot())

    def test_rename_rejects_inconsistent_metadata_before_writing(self) -> None:
        moves = self.prepare_rename()
        for path, old, new in (
            ("config/game/us.yaml", "[0x10, c", "[0x0, c"),
            ("config/game/us.yaml", "[0x20, asm]", "[0x20, c, game/first]"),
            ("config/game/us-rodata.ld", "first.o", "absent.o"),
            ("scripts/game_element_names.py", "src/game/first.c", "src/game/view_matrix.c"),
            ("config/data/us.json", "0x800A0100", "0x800A0104"),
            ("scripts/split_game_rodata.py", "'abc'", "'def'"),
            ("Makefile", "first.o", "wrong.o"),
            ("src/game/first.c", "unit: src/game/first.c", "unit: src/game/missing.c"),
            ("progress/functions.json", "0x15000010", "0x15000020"),
        ):
            original = (self.root / path).read_text()
            self.replace_in(path, old, new)
            before = self.merge_snapshot()
            with self.subTest(path=path, new=new), self.assertRaises(project_state.ProjectStateError):
                self.run_rename(moves)
            self.assertEqual(before, self.merge_snapshot())
            (self.root / path).write_text(original)

    def test_rename_rejects_symlinks_and_stale_pins(self) -> None:
        moves = self.prepare_rename()
        original = self.root / moves[0][0]
        original.rename(original.with_suffix(".backup"))
        original.symlink_to(original.with_suffix(".backup"))
        with self.assertRaisesRegex(project_state.ProjectStateError, "symlink"):
            self.run_rename(moves)
        self.assertTrue(original.is_symlink())
        original.unlink()
        original.with_suffix(".backup").rename(original)
        self.replace_in("config/type-audit-pinned.json", moves[0][0], moves[0][1])
        with self.assertRaisesRegex(project_state.ProjectStateError, "stale destination"):
            self.run_rename(moves)

    def test_rename_rolls_back_both_moves_inventories_and_partial_render(self) -> None:
        moves = self.prepare_rename()
        project_state.SUMMARY_FILE.parent.mkdir(parents=True)
        project_state.SUMMARY_FILE.write_bytes(b"prior progress")
        before = self.merge_snapshot()

        def fail(_functions):
            self.assertFalse((self.root / moves[0][0]).exists())
            self.assertTrue((self.root / moves[1][1]).is_file())
            project_state.SUMMARY_FILE.write_bytes(b"partial render")
            project_state.DOCUMENT_FILE.write_bytes(b"new file")
            raise RuntimeError("interrupted render")

        with patch.object(project_state, "render_progress", side_effect=fail):
            with self.assertRaisesRegex(RuntimeError, "interrupted render"):
                self.run_rename(moves)
        self.assertEqual(before, self.merge_snapshot())

    def test_rename_keeps_maintained_assembly_bytes_and_evidence(self) -> None:
        moves = self.prepare_rename()
        old, new = moves[1]
        functions = project_state.load_json(project_state.FUNCTIONS_FILE)
        entry = functions["functions"][1]
        entry["original_asm"] = {"reason": "custom ABI", "reference": self.MERGE_EVIDENCE,
                                 "recorded_revision": "working-tree"}
        entry["regions"]["us"].update(state="original_asm", evidence={
            "rom_sha1": "a" * 40, "span_sha256": "b" * 64, "assembly_sha256": "c" * 64,
            "verified_revision": "working-tree"})
        project_state.write_json(project_state.FUNCTIONS_FILE, functions)
        self.edit_unit(old, integration="mixed", regions={"us": {"state": "raw_asm", "start": "0x10", "end": "0x20"}})
        self.replace_in("Makefile", "ASM := another", "ASM := second another")
        self.replace_in(old, self.MERGE_BODIES["second"], "/* src/game/second.s */\n"
                        + project_state.global_asm_pragma(old, "func_15000010") + "\n")
        body = b"/* historical src/game/second.s */\n"
        (self.root / old).with_suffix(".s").write_bytes(body)
        game_map = self.root / "config/game/us.yaml"
        owner = "      - [0x10, c, game/second]\n"
        tail = ("      # second.o links the whole .text\n"
                "      - {start: 0x18, type: .data, name: game/second, "
                "linker_section_order: .text, linker_section: .text}\n")
        original = game_map.read_text()
        for wrong in ("", tail * 2, tail.replace("0x18", "0x14"), tail.replace("game/second", "game/first"),
                      tail.replace("linker_section: .text", "linker_section: .data")):
            game_map.write_text(original.replace(owner, owner + wrong))
            before = self.merge_snapshot()
            with self.subTest(tail=wrong), self.assertRaises(project_state.ProjectStateError):
                self.run_rename(moves)
            self.assertEqual(before, self.merge_snapshot())
        game_map.write_text(original.replace(owner, owner + tail))
        self.run_rename(moves)
        self.assertIn((owner + tail).replace("second", "actor_sounds"), game_map.read_text())
        self.assertEqual(body, (self.root / new).with_suffix(".s").read_bytes())
        self.assertFalse((self.root / old).with_suffix(".s").exists())
        self.assertIn(project_state.global_asm_pragma(new, "func_15000010"), (self.root / new).read_text())
        self.assertIn("ASM := actor_sounds another", (self.root / "Makefile").read_text())
        self.assertEqual({**entry, "source": new}, project_state.load_json(project_state.FUNCTIONS_FILE)["functions"][1])

        nested = "src/game/audio/actor_sounds.c"
        self.run_rename([(new, nested)])
        self.assertEqual(body, (self.root / nested).with_suffix(".s").read_bytes())
        self.assertFalse((self.root / new).with_suffix(".s").exists())
        self.assertIn(project_state.global_asm_pragma(nested, "func_15000010"), (self.root / nested).read_text())
        self.assertIn("src/game/audio/actor_sounds.s", (self.root / nested).read_text())
        self.assertIn("ASM := audio/actor_sounds another", (self.root / "Makefile").read_text())
        self.assertIn((owner + tail).replace("game/second", "game/audio/actor_sounds").replace(
            "second.o", "actor_sounds.o"), game_map.read_text())
        self.run_rename([(nested, new)])
        self.assertIn("ASM := actor_sounds another", (self.root / "Makefile").read_text())
        self.assertIn(project_state.global_asm_pragma(new, "func_15000010"), (self.root / new).read_text())

    def test_rename_cli_accepts_multiple_moves(self) -> None:
        with patch.object(sys, "argv", ["project_state.py", "rename-source-units", "--move", "a", "b",
                                        "--move", "c", "d", "--dry-run"]):
            args = project_state.parse_args()
        self.assertEqual([["a", "b"], ["c", "d"]], args.move)
        self.assertTrue(args.dry_run)

    def test_merge_source_units_reopens_completed_units_around_a_deferred_member(self) -> None:
        sources = self.prepare_mergeable_units("c", "c", "mixed")
        before = {entry["symbol"]: entry for entry in json.loads(
            project_state.FUNCTIONS_FILE.read_text(encoding="utf-8"))["functions"]}
        with redirect_stdout(io.StringIO()) as output:
            project_state.merge_source_units(self.merge_arguments(sources))
        self.assertIn("src/game/first.c=0x0:0x30 (4 functions, integration=mixed)", output.getvalue())
        for name in ("config/data/us.json", "config/game/us-rodata.ld",
                     "config/type-audit-pinned.json", self.MERGE_EVIDENCE,
                     "docs/evidence/first.md", "docs/evidence/third.md"):
            self.assertIn(name, output.getvalue())
        for source in sources[1:]:
            self.assertFalse((self.root / source).exists())
        self.assertEqual(
            '#include "types.h"\n#include "game_functions.h"\n\n'
            + project_state.source_unit_header_comment(
                "src/game/first.c", self.MERGE_EVIDENCE, ["func_15000020", "func_15000028"])
            + "\n" + self.MERGE_BODIES["first"] + "\n"
            + self.MERGE_BODIES["second"].replace(
                "typedef struct Shared {\n    s32 value; /* same */\n} Shared;\n", "")
            + "\n" + self.MERGE_BODIES["third"].replace("nonmatchings/third/", "nonmatchings/first/"),
            (self.root / "src/game/first.c").read_text(encoding="utf-8"))
        self.assertEqual("    subsegments:\n      - [0x0, c, game/first]\n      - [0x30, asm]\n      - [0x100, asm]\n",
                         (self.root / "config/game/us.yaml").read_text(encoding="utf-8"))
        self.assertEqual([{
            "source": "src/game/first.c",
            "functions": ["func_15000000", "func_15000010", "func_15000020", "func_15000028"],
            "integration": "mixed",
            "boundary_evidence": {"us": {"kind": "structural_analysis", "reference": self.MERGE_EVIDENCE,
                                         "reviewed": True}},
            "regions": {"us": {"start": "0x0", "end": "0x30", "state": "in_progress"}},
        }], json.loads(project_state.SOURCE_UNITS_FILE.read_text(encoding="utf-8"))["source_units"])
        after = {entry["symbol"]: entry for entry in json.loads(
            project_state.FUNCTIONS_FILE.read_text(encoding="utf-8"))["functions"]}
        self.assertEqual({symbol: {**entry, "source": "src/game/first.c"} for symbol, entry in before.items()}, after)
        project_state.validate_project()
        self.assertTrue(project_state.DOCUMENT_FILE.is_file())

    def test_merge_source_units_leaves_a_fully_matched_unit_for_integration_to_verify(self) -> None:
        sources = self.prepare_mergeable_units("c", "c")
        with redirect_stdout(io.StringIO()) as output:
            project_state.merge_source_units(self.merge_arguments(sources))
        unit, = json.loads(project_state.SOURCE_UNITS_FILE.read_text(encoding="utf-8"))["source_units"]
        self.assertEqual(("src/game/first.c", "mixed"), (unit["source"], unit["integration"]))
        self.assertEqual({"start": "0x0", "end": "0x20", "state": "candidate"}, unit["regions"]["us"])
        self.assertIn("      - [0x0, c, game/first]\n      - [0x20, asm]\n",
                      (self.root / "config/game/us.yaml").read_text(encoding="utf-8"))
        merged = (self.root / "src/game/first.c").read_text(encoding="utf-8")
        self.assertIn(" * Reviewed source unit: src/game/first.c\n", merged)
        self.assertNotIn("TODO", merged)
        for source in sources[1:]:
            self.assertFalse((self.root / source).exists())
        self.assertIn("progress integrate func_15000000", output.getvalue())
        project_state.validate_project()

    def test_merge_source_units_says_what_it_did_not_verify(self) -> None:
        sources = self.prepare_mergeable_units("c", "c", "mixed")
        with redirect_stdout(io.StringIO()) as output:
            project_state.merge_source_units(self.merge_arguments(sources))
        self.assertIn("recheck the merged matches with diff and run verify-batch", output.getvalue())
        self.assertNotIn("progress integrate", output.getvalue())

    def test_merge_source_units_keeps_only_a_shared_evidence_kind(self) -> None:
        for kind, expected in (("linker_map", "linker_map"), ("object_symbols", "structural_analysis")):
            with self.subTest(kind=kind):
                sources = self.prepare_mergeable_units("c", "c")
                for source, name, own_kind in zip(sources, ("first", "second"), ("linker_map", kind)):
                    self.edit_unit(source, boundary_evidence={"us": {
                        "kind": own_kind, "reference": f"docs/evidence/{name}.md", "reviewed": True}})
                with redirect_stdout(io.StringIO()):
                    project_state.merge_source_units(self.merge_arguments(sources))
                unit, = json.loads(project_state.SOURCE_UNITS_FILE.read_text(encoding="utf-8"))["source_units"]
                self.assertEqual(expected, unit["boundary_evidence"]["us"]["kind"])

    def test_merge_source_units_joins_raw_units_under_one_asm_entry(self) -> None:
        sources = self.prepare_mergeable_units("raw_asm", "raw_asm", "raw_asm")
        with redirect_stdout(io.StringIO()):
            project_state.merge_source_units(self.merge_arguments(sources))
        unit, = json.loads(project_state.SOURCE_UNITS_FILE.read_text(encoding="utf-8"))["source_units"]
        self.assertEqual(("raw_asm", "raw_asm"), (unit["integration"], unit["regions"]["us"]["state"]))
        self.assertEqual(
            project_state.source_unit_skeleton_content("src/game/first.c", self.MERGE_EVIDENCE, unit["functions"]),
            (self.root / "src/game/first.c").read_text(encoding="utf-8").replace(".s\")\n\n#", ".s\")\n#"))
        self.assertEqual("    subsegments:\n      - [0x0, asm]\n      - [0x30, asm]\n      - [0x100, asm]\n",
                         (self.root / "config/game/us.yaml").read_text(encoding="utf-8"))
        project_state.validate_project()

    def test_merge_source_units_carries_verified_original_assembly(self) -> None:
        sources = self.prepare_mergeable_units("c", "c", "mixed")
        functions = json.loads(project_state.FUNCTIONS_FILE.read_text(encoding="utf-8"))
        entry = functions["functions"][-1]
        del entry["blocked"]
        entry["original_asm"] = {"reason": "custom ABI", "reference": self.MERGE_EVIDENCE,
                                 "recorded_revision": "working-tree"}
        entry["regions"]["us"].update(state="original_asm", evidence={
            "rom_sha1": "a" * 40, "span_sha256": "b" * 64, "assembly_sha256": "c" * 64,
            "verified_revision": "working-tree"})
        project_state.write_json(project_state.FUNCTIONS_FILE, functions)
        with redirect_stdout(io.StringIO()):
            project_state.merge_source_units(self.merge_arguments(sources))
        merged = json.loads(project_state.FUNCTIONS_FILE.read_text(encoding="utf-8"))["functions"][-1]
        self.assertEqual({**entry, "source": "src/game/first.c"}, merged)
        project_state.validate_project()

    def test_merge_source_units_rechecks_carried_original_assembly(self) -> None:
        sources = self.prepare_mergeable_units("c", "c", "mixed")
        functions = json.loads(project_state.FUNCTIONS_FILE.read_text(encoding="utf-8"))
        entry = functions["functions"][-1]
        del entry["blocked"]
        entry["original_asm"] = {"reason": "custom ABI", "reference": self.MERGE_EVIDENCE,
                                 "recorded_revision": "working-tree"}
        entry["regions"]["us"].update(state="original_asm", evidence={
            "rom_sha1": "a" * 40, "span_sha256": "b" * 64, "assembly_sha256": "c" * 64,
            "verified_revision": "working-tree"})
        project_state.write_json(project_state.FUNCTIONS_FILE, functions)
        # The merged unit reads its retained assembly from the first unit's directory.
        stale = self.root / project_state.nonmatching_asm_path("src/game/first.c", entry["symbol"])
        stale.parent.mkdir(parents=True)
        stale.write_text("changed\n", encoding="utf-8")
        self.assert_merge_rejected(sources, "func_15000028: retained original assembly changed")

    def test_merge_source_units_rejects_bad_selections(self) -> None:
        first, second, third = self.prepare_mergeable_units("c", "c", "mixed")
        self.assert_merge_rejected([first], "two or more distinct")
        self.assert_merge_rejected([first, first], "two or more distinct")
        self.assert_merge_rejected([first, "src/game/missing.c"], "not registered")
        self.assert_merge_rejected([first, third], "not adjacent")
        self.assert_merge_rejected([second, first], "not adjacent")
        (self.root / "review.md").write_text("# Not evidence\n", encoding="utf-8")
        (self.root / "docs/evidence/merged.txt").write_text("not Markdown\n", encoding="utf-8")
        for reference in ("docs/evidence/missing.md", "review.md", "docs/evidence/merged.txt",
                          "docs/evidence/../evidence/merged.md"):
            self.assert_merge_rejected([first, second], "existing docs/evidence", reference=reference)
        self.edit_unit(second, regions={"us": {"start": "0x0", "end": "0x20", "state": "complete"}})
        self.replace_in("config/game/us.yaml", "[0x10, c, game/second]", "[0x10, asm]")
        self.replace_in("config/game/us.yaml", "      - [0x0, c", "      - [0x0, c, game/second]\n      - [0x0, c")
        self.assert_merge_rejected([first, second], "not adjacent")

    def test_merge_source_units_rejects_members_that_do_not_fit_their_ranges(self) -> None:
        for boundary, message in (("0x18", "16-byte aligned"), ("0x20", "func_15000010 lies outside its unit")):
            with self.subTest(boundary=boundary):
                first, second = self.prepare_mergeable_units("raw_asm", "raw_asm")
                end = f"0x{int(boundary, 0) + 0x10:X}"
                self.edit_unit(first, regions={"us": {"start": "0x0", "end": boundary, "state": "raw_asm"}})
                self.edit_unit(second, regions={"us": {"start": boundary, "end": end, "state": "raw_asm"}})
                self.assert_merge_rejected([first, second], message)
        sources = self.prepare_mergeable_units("raw_asm", "raw_asm")
        self.replace_in("reference/game/us/asm/sample.s", "glabel func_15000010", "glabel func_renamed")
        self.assert_merge_rejected(sources, "func_15000010 is missing from the US reference assembly")

    def test_merge_source_units_rejects_functions_out_of_address_order(self) -> None:
        sources = self.prepare_mergeable_units("c", "c", "c", bodies={
            "third": "void func_15000028(void) {\n}\n\nvoid func_15000020(void) {\n}\n"})
        self.assert_merge_rejected(sources, "func_15000028 is not in address order")

    def test_merge_source_units_rejects_unreviewed_regional_or_cross_overlay_units(self) -> None:
        first, second = self.prepare_mergeable_units("raw_asm", "raw_asm")
        evidence = {"kind": "structural_analysis", "reference": "docs/evidence/second.md", "reviewed": True}
        self.edit_unit(second, boundary_evidence=None)
        self.assert_merge_rejected([first, second], "requires reviewed US boundary evidence")
        self.edit_unit(second, boundary_evidence={"us": evidence, "eu": evidence})
        self.assert_merge_rejected([first, second], "US regions only")
        self.edit_unit(second, boundary_evidence={"us": evidence})
        functions = json.loads(project_state.FUNCTIONS_FILE.read_text(encoding="utf-8"))
        functions["functions"][1]["overlay"] = "main"
        project_state.write_json(project_state.FUNCTIONS_FILE, functions)
        self.assert_merge_rejected([first, second], "one overlay")

    def test_merge_source_units_rejects_missing_or_symlinked_paths(self) -> None:
        first, second, third = self.prepare_mergeable_units("c", "c", "mixed")
        (self.root / third).rename(self.root / "elsewhere.c")
        (self.root / third).symlink_to(self.root / "elsewhere.c")
        self.assert_merge_rejected([first, second, third], "missing or symlinked")

    def test_merge_source_units_rejects_maps_it_cannot_express(self) -> None:
        sources = self.prepare_mergeable_units("raw_asm", "c")
        self.assert_merge_rejected(sources, "cannot express both")
        sources = self.prepare_mergeable_units("raw_asm", "raw_asm")
        map_path = self.root / "config/game/us.yaml"
        original = map_path.read_text(encoding="utf-8")
        for old, new, message in (
            ("      - [0x10, asm]\n", "      - [0x10, lib, sdk, example, .text]\n", "exactly one raw-ASM entry"),
            ("      - [0x10, asm]\n", "      - [0x8, asm]\n      - [0x10, asm]\n", "exactly one raw-ASM entry"),
            ("      - [0x10, asm]\n", "", "exactly one raw-ASM entry"),
            ("      - [0x10, asm]\n", "      # reviewed\n      - [0x10, asm]\n", "not consecutive plain lines"),
        ):
            with self.subTest(new=new):
                map_path.write_text(original.replace(old, new), encoding="utf-8")
                self.assert_merge_rejected(sources, message)
        sources = self.prepare_mergeable_units("c", "c")
        self.replace_in("config/game/us.yaml", "      - [0x100, asm]\n",
                        "      - [0x100, asm]\n      - [0x200, .rodata, game/second]\n")
        self.assert_merge_rejected(sources, "names game/second in another entry")

    def test_merge_source_units_names_conflicting_file_scope_names(self) -> None:
        definition = "void func_15000010(void) {\n}\n"
        for extra, message in (
            ("typedef struct Shared {\n    f32 value;\n} Shared;\n", "type differently: (struct )?Shared"),
            ("typedef struct Shared *Shared;\n", "type differently: Shared"),
            ("s32 copy(void *, const void *, u32);\n", "name differently: copy"),
            ("extern s32 Shared;\n", "type and a value: Shared"),
            ("void func_15000000(s32 value);\n", "name differently: func_15000000"),
            ("void func_15000010(void);\nstatic s32 helper;\n#define copy other\n", None),
            ("#ifdef PROFILE_US\n#endif\n", "does not understand: #ifdef PROFILE_US"),
            ("BROKEN(1) s32 value;\n", "cannot read"),
            ("/* CONKER_COMPILE_WITH: -Olimit 2000 */\n", "own compiler flags"),
        ):
            with self.subTest(extra=extra):
                sources = self.prepare_mergeable_units("c", "c", bodies={"second": extra + definition})
                if message is None:
                    with redirect_stdout(io.StringIO()):
                        project_state.merge_source_units(self.merge_arguments(sources))
                else:
                    self.assert_merge_rejected(sources, message)

    def test_merge_source_units_rejects_names_that_would_leak_between_files(self) -> None:
        first = self.MERGE_BODIES["first"]
        for leading, second, message in (
            ("#define LIMIT 4\n", "#define LIMIT 5\nvoid func_15000010(void) {\n}\n", "macro differently: LIMIT"),
            ("#define LIMIT 4\n", "void func_15000010(void) {\n    s32 LIMIT;\n}\n", "defines as a macro: LIMIT"),
            ("s32 counter;\n", "s32 counter;\nvoid func_15000010(void) {\n}\n", "both define .*: counter"),
            ("#pragma intrinsic(sqrtf)\n", "void func_15000010(void) {\n    sqrtf(1.0f);\n}\n", "intrinsic .*: sqrtf"),
            ("void early(void) {\n    hidden(1);\n}\n", "void hidden(f32);\nvoid func_15000010(void) {\n}\n",
             "first.c calls hidden without a declaration, but .*second.c declares it"),
            ("f32 scale(f32);\n", "void func_15000010(void) {\n    scale(2.0f);\n}\n",
             "second.c calls scale without a declaration, but .*first.c declares it"),
            ("", "void func_15000010(void) {\n    func_15000000(0);\n}\n",
             "second.c calls func_15000000 without a declaration"),
            ("f32 scale(f32);\n", "void func_15000010(void) {\n    scale(2.0f);\n}\nf32 scale(f32);\n",
             "second.c calls scale without a declaration"),
            ("void early(void) {\n    extern s32 D_1;\n}\n",
             "extern f32 D_1;\nvoid func_15000010(void) {\n}\n", "same name differently: D_1"),
            ("extern s32 D_1;\n",
             "void func_15000010(void) {\n    extern f32 D_1;\n}\n", "same name differently: D_1"),
            ("void early(void) {\n    extern s32 D_1;\n}\n",
             "void func_15000010(void) {\n    extern f32 D_1;\n}\n", "same name differently: D_1"),
        ):
            with self.subTest(message=message):
                sources = self.prepare_mergeable_units("c", "c", bodies={"first": leading + first, "second": second})
                self.assert_merge_rejected(sources, message)

    def test_merge_source_units_accepts_calls_the_later_file_already_declares(self) -> None:
        for name, second in (
            ("file", "f32 scale(f32);\nvoid func_15000010(void) {\n    scale(2.0f);\n}\n"),
            ("block", "void func_15000010(void) {\n    extern f32 scale(f32);\n    scale(2.0f);\n}\n"),
            ("header", "void func_15000010(void) {\n    scale(2.0f);\n}\n"),
        ):
            with self.subTest(declared_in=name):
                sources = self.prepare_mergeable_units("c", "c", bodies={
                    "first": "f32 scale(f32);\n" + self.MERGE_BODIES["first"], "second": second})
                if name == "header":
                    (self.root / "include/types.h").write_text("f32 scale(f32);\n", encoding="utf-8")
                with redirect_stdout(io.StringIO()):
                    project_state.merge_source_units(self.merge_arguments(sources))

    def test_merge_source_units_does_not_take_a_header_comment_for_a_declaration(self) -> None:
        sources = self.prepare_mergeable_units("c", "c", bodies={
            "first": "f32 scale(f32);\n" + self.MERGE_BODIES["first"],
            "second": "void func_15000010(void) {\n    scale(2.0f);\n}\n"})
        (self.root / "include/types.h").write_text("/* scale */\n", encoding="utf-8")
        self.assert_merge_rejected(sources, "calls scale without a declaration")

    def test_merge_source_units_keeps_directives_inside_repeated_types(self) -> None:
        second = ("typedef struct Shared {\n#define SHARED_FLAG 4\n    s32 value;\n} Shared;\n\n"
                  "void func_15000010(Shared *other) {\n    other->value = SHARED_FLAG;\n}\n")
        sources = self.prepare_mergeable_units("c", "c", bodies={"second": second})
        self.assert_merge_rejected(sources, "directive inside it: #define SHARED_FLAG 4")

    def test_merge_source_units_checks_headers_a_file_newly_sees(self) -> None:
        sources = self.prepare_mergeable_units("c", "c")
        header = self.root / "include/game_functions.h"
        for text, message in (
            ("s32 func_15000000(void);\n", "name differently: func_15000000"),
            ("#define Shared Other\n", "macro it already names: Shared"),
            ('#include "absent.h"\n', "cannot be read: absent.h"),
        ):
            with self.subTest(text=text):
                header.write_text(text, encoding="utf-8")
                self.assert_merge_rejected(sources, message)
        sources = self.prepare_mergeable_units("c", "c", bodies={
            "first": "void func_15000000(void) {\n    scale(2.0f);\n}\n"})
        header.write_text("f32 scale(f32);\n", encoding="utf-8")
        self.assert_merge_rejected(sources, "calls scale without a declaration, but would newly include")

    def test_merge_source_units_rejects_files_with_unexpected_text(self) -> None:
        for path, old, new, message in (
            ("src/game/second.c", " */\n\n/* second", " * Extra note.\n */\n\n/* second", "move extra notes"),
            ("src/game/second.c", '#include "types.h"\n', '#include "types.h"\n#define EARLY\n', "inside its include block"),
            ("src/game/second.c", '#include "types.h"\n', '#define EARLY\n#include "types.h"\n', "text above their includes"),
            ("src/game/third.c", "func_15000028.s\")\n", "func_15000028.s\")\n#pragma GLOBAL_ASM(\"asm/other.s\")\n",
             "do not match the unfinished members"),
            ("src/game/second.c", "/* second */\n",
             "/* second */\n/*\n * Reviewed source unit: src/game/other.c\n */\n", "more than one reviewed"),
        ):
            with self.subTest(message=message):
                sources = self.prepare_mergeable_units("c", "c", "mixed")
                self.replace_in(path, old, new)
                self.assert_merge_rejected(sources, message)
        sources = self.prepare_mergeable_units("c", "c")
        path = self.root / sources[1]
        path.write_bytes(path.read_bytes().replace(b"\n", b"\r\n"))
        self.assert_merge_rejected(sources, "CRLF line endings")

    def test_merge_source_units_requires_unfinished_c_to_be_deferred(self) -> None:
        sources = self.prepare_mergeable_units("c", "c", "mixed")
        with redirect_stdout(io.StringIO()):
            project_state.resume_function(SimpleNamespace(symbol="func_15000020"))
        self.assert_merge_rejected(sources, "finish or defer its active C first")

    def test_merge_source_units_rolls_back_every_file_on_failure(self) -> None:
        for step in ("validate_source_units", "validate_deferred_candidate_sources",
                     "validate_blocked_raw_sources", "write_json", "render_progress"):
            with self.subTest(step=step):
                sources = self.prepare_mergeable_units("c", "c", "mixed")
                with redirect_stdout(io.StringIO()):
                    project_state.progress(SimpleNamespace(render=True, check=False))
                before = self.merge_snapshot()
                original = getattr(project_state, step)
                calls = []

                def fail(*arguments: object) -> object:
                    calls.append(arguments)
                    # Both inputs and the merged result are validated; let the first pass.
                    if len(calls) == (1 if step == "render_progress" else 2):
                        self.assertNotEqual(before, self.merge_snapshot())
                        if step.startswith("validate_"):
                            # The result is validated before the inventories record it.
                            self.assertEqual(before[project_state.SOURCE_UNITS_FILE],
                                             project_state.SOURCE_UNITS_FILE.read_bytes())
                        raise RuntimeError("injected failure")
                    return original(*arguments)

                with patch.object(project_state, step, side_effect=fail):
                    with self.assertRaisesRegex(RuntimeError, "injected failure"):
                        project_state.merge_source_units(self.merge_arguments(sources))
                self.assertEqual(before, self.merge_snapshot())

    def test_merge_source_units_is_documented_by_the_wrapper(self) -> None:
        script = (ROOT / "scripts/conker.sh").read_text(encoding="utf-8")
        self.assertIn("  merge-source-units --source <first> --merge-source <next>", script)
        self.assertIn('python3 "$state_tool" merge-source-units "$@"', script)
        with patch.object(sys, "argv", ["project_state.py", "merge-source-units", "--source", "a",
                                        "--merge-source", "b", "--merge-source", "c",
                                        "--evidence-reference", "d"]):
            arguments = project_state.parse_args()
        self.assertEqual(("a", ["b", "c"], "d"),
                         (arguments.source, arguments.merge_sources, arguments.evidence_reference))

    def test_register_source_unit_requires_every_function_in_reviewed_range(self) -> None:
        project_state.register_game(
            SimpleNamespace(
                identifier="func_game_first",
                source="src/game/reviewed_unit.c",
                us="func_15000000",
            )
        )

        with self.assertRaisesRegex(
            project_state.ProjectStateError, "unregistered functions: func_15000004"
        ):
            project_state.register_source_unit(
                SimpleNamespace(
                    source="src/game/reviewed_unit.c",
                    functions=["func_game_first"],
                    us_start="0x0",
                    us_end="0x10",
                    evidence_kind="object_symbols",
                    evidence_reference="review/object-map.txt",
                )
            )
        self.assertFalse((self.root / "src/game/reviewed_unit.c").exists())

    def test_register_source_unit_records_reviewed_boundary_and_all_members(self) -> None:
        for identifier, symbol in (
            ("func_game_first", "func_15000000"),
            ("func_game_second", "func_15000004"),
        ):
            project_state.register_game(
                SimpleNamespace(
                    identifier=identifier,
                    source="src/game/reviewed_unit.c",
                    us=symbol,
                )
            )

        project_state.register_source_unit(
            SimpleNamespace(
                source="src/game/reviewed_unit.c",
                functions=["func_game_first", "func_game_second"],
                us_start="0x0",
                us_end="0x10",
                evidence_kind="object_symbols",
                evidence_reference="review/object-map.txt",
            )
        )

        units = json.loads(project_state.SOURCE_UNITS_FILE.read_text(encoding="utf-8"))
        unit = units["source_units"][0]
        self.assertEqual(["func_game_first", "func_game_second"], unit["functions"])
        self.assertEqual("raw_asm", unit["integration"])
        self.assertEqual("raw_asm", unit["regions"]["us"]["state"])
        self.assertEqual(
            {
                "kind": "object_symbols",
                "reference": "review/object-map.txt",
                "reviewed": True,
            },
            unit["boundary_evidence"]["us"],
        )
        skeleton = self.root / "src/game/reviewed_unit.c"
        self.assertTrue(skeleton.is_file())
        skeleton_content = skeleton.read_text(encoding="utf-8")
        self.assertIn('#include "types.h"', skeleton_content)
        self.assertTrue(
            skeleton_content.startswith(
                '#include "types.h"\n\n/*\n * Reviewed source unit:'
            )
        )
        self.assertIn("Boundary evidence: review/object-map.txt", skeleton_content)
        self.assertIn("TODO: Implement these source-unit functions", skeleton_content)
        self.assertIn(" * - func_game_first", skeleton_content)
        self.assertIn(" * - func_game_second", skeleton_content)
        self.assertIn("generated GLOBAL_ASM placeholders", skeleton_content)
        self.assertIn(
            '#pragma GLOBAL_ASM("asm/nonmatchings/reviewed_unit/func_game_first.s")',
            skeleton_content,
        )
        self.assertIn(
            '#pragma GLOBAL_ASM("asm/nonmatchings/reviewed_unit/func_game_second.s")',
            skeleton_content,
        )

    def test_register_source_unit_preserves_existing_source(self) -> None:
        for identifier, symbol in (
            ("func_game_first", "func_15000000"),
            ("func_game_second", "func_15000004"),
        ):
            project_state.register_game(
                SimpleNamespace(
                    identifier=identifier,
                    source="src/game/reviewed_unit.c",
                    us=symbol,
                )
            )
        source = self.root / "src/game/reviewed_unit.c"
        source.parent.mkdir(parents=True)
        source.write_text("void existing_work(void) {}\n", encoding="utf-8")

        project_state.register_source_unit(
            SimpleNamespace(
                source="src/game/reviewed_unit.c",
                functions=["func_game_first", "func_game_second"],
                us_start="0x0",
                us_end="0x10",
                evidence_kind="object_symbols",
                evidence_reference="review/object-map.txt",
            )
        )

        self.assertEqual("void existing_work(void) {}\n", source.read_text(encoding="utf-8"))

    def test_register_source_unit_can_register_all_recovered_members(self) -> None:
        project_state.register_game(
            SimpleNamespace(
                identifier="existing_first",
                source="src/game/old_guess.c",
                us="func_15000000",
            )
        )

        project_state.register_source_unit(
            SimpleNamespace(
                source="src/game/reviewed_unit.c",
                functions=None,
                register_members=True,
                us_start="0x0",
                us_end="0x10",
                evidence_kind="structural_analysis",
                evidence_reference="docs/evidence/reviewed.md",
            )
        )

        functions = json.loads(project_state.FUNCTIONS_FILE.read_text(encoding="utf-8"))
        by_symbol = {entry["symbol"]: entry for entry in functions["functions"]}
        self.assertEqual("src/game/reviewed_unit.c", by_symbol["existing_first"]["source"])
        self.assertEqual("src/game/reviewed_unit.c", by_symbol["func_15000004"]["source"])
        self.assertEqual("raw_asm", by_symbol["func_15000004"]["regions"]["us"]["state"])
        self.assertEqual(8, by_symbol["func_15000004"]["regions"]["us"]["size_bytes"])

        units = json.loads(project_state.SOURCE_UNITS_FILE.read_text(encoding="utf-8"))
        self.assertEqual(
            ["existing_first", "func_15000004"],
            units["source_units"][0]["functions"],
        )

    def test_mark_matched_does_not_require_a_source_unit(self) -> None:
        project_state.register_game(
            SimpleNamespace(
                identifier="func_game_test",
                source="src/game/func_game_test.c",
                us="func_15000000",
            )
        )

        project_state.mark_matched(SimpleNamespace(profile="us", symbol="func_game_test"))

        functions = json.loads(project_state.FUNCTIONS_FILE.read_text(encoding="utf-8"))
        units = json.loads(project_state.SOURCE_UNITS_FILE.read_text(encoding="utf-8"))
        region = functions["functions"][0]["regions"]["us"]
        self.assertEqual("matched", region["state"])
        self.assertEqual(0, region["evidence"]["current_differences"])
        self.assertEqual("a" * 40, region["evidence"]["rom_sha1"])
        self.assertEqual("working-tree", region["evidence"]["verified_revision"])
        self.assertEqual([], units["source_units"])
        self.assertIn(
            "Matched for active target: **1**",
            project_state.DOCUMENT_FILE.read_text(encoding="utf-8"),
        )

    def test_mark_matched_removes_completed_source_todo_block(self) -> None:
        project_state.register_game(
            SimpleNamespace(
                identifier="func_game_test",
                source="src/game/reviewed_unit.c",
                us="func_15000000",
            )
        )
        project_state.register_source_unit(
            SimpleNamespace(
                source="src/game/reviewed_unit.c",
                functions=None,
                register_members=True,
                us_start="0x0",
                us_end="0x10",
                evidence_kind="structural_analysis",
                evidence_reference="docs/evidence/reviewed.md",
            )
        )
        source_path = self.root / "src/game/reviewed_unit.c"
        source_path.write_text(
            source_path.read_text(encoding="utf-8").replace(
                '#pragma GLOBAL_ASM("asm/nonmatchings/reviewed_unit/func_game_test.s")',
                "void func_game_test(void) {}",
            ),
            encoding="utf-8",
        )

        project_state.mark_matched(
            SimpleNamespace(profile="us", symbol="func_game_test")
        )

        source = source_path.read_text(encoding="utf-8")
        self.assertNotIn(" * - func_game_test\n", source)
        self.assertIn(" * - func_15000004\n", source)
        self.assertIn("Unmatched members use generated GLOBAL_ASM", source)
        source_path.write_text(
            source.replace(
                '#pragma GLOBAL_ASM("asm/nonmatchings/reviewed_unit/func_15000004.s")',
                "void func_15000004(void) {}",
            ),
            encoding="utf-8",
        )

        project_state.mark_matched(
            SimpleNamespace(profile="us", symbol="func_15000004")
        )

        source = source_path.read_text(encoding="utf-8")
        self.assertNotIn("TODO: Implement these source-unit functions", source)
        self.assertNotIn("Unmatched members use generated GLOBAL_ASM", source)
        self.assertIn("Boundary evidence: docs/evidence/reviewed.md", source)

    def test_mark_matched_rejects_unknown_work_item(self) -> None:
        with self.assertRaises(project_state.ProjectStateError):
            project_state.mark_matched(SimpleNamespace(profile="us", symbol="missing"))

    def prepare_matched_unit_for_recheck(self, integration: str = "c") -> tuple[str, list[str]]:
        source = "src/game/reviewed_unit.c"
        with redirect_stdout(io.StringIO()):
            project_state.register_source_unit(
                SimpleNamespace(
                    source=source,
                    functions=None,
                    register_members=True,
                    us_start="0x0",
                    us_end="0x10",
                    evidence_kind="structural_analysis",
                    evidence_reference="docs/evidence/reviewed.md",
                )
            )
            units = project_state.load_json(project_state.SOURCE_UNITS_FILE)
            symbols = units["source_units"][0]["functions"]
            source_path = self.root / source
            content = source_path.read_text(encoding="utf-8")
            for symbol in symbols:
                content = content.replace(
                    project_state.global_asm_pragma(source, symbol),
                    f"void {symbol}(void) {{}}",
                )
            source_path.write_text(content, encoding="utf-8")
            for symbol in symbols:
                project_state.mark_matched(SimpleNamespace(profile="us", symbol=symbol))

        if integration == "c":
            units = project_state.load_json(project_state.SOURCE_UNITS_FILE)
            unit = units["source_units"][0]
            unit["integration"] = "c"
            unit["regions"]["us"]["state"] = "complete"
            project_state.write_json(project_state.SOURCE_UNITS_FILE, units)
            (self.root / "config/game/us.yaml").write_text(
                "    subsegments:\n"
                "      - [0x0, c, game/reviewed_unit]\n"
                "      - [0x10, asm]\n",
                encoding="utf-8",
            )
        return source, symbols

    def assert_recheck_rejected_without_writes(self, symbol: str, message: str) -> None:
        before = {
            path.relative_to(self.root): path.read_bytes()
            for path in self.root.rglob("*")
            if path.is_file()
        }
        with self.assertRaisesRegex(project_state.ProjectStateError, message):
            project_state.mark_matched(SimpleNamespace(profile="us", symbol=symbol))
        after = {
            path.relative_to(self.root): path.read_bytes()
            for path in self.root.rglob("*")
            if path.is_file()
        }
        self.assertEqual(before, after)

    def test_mark_matched_preserves_completed_c_unit(self) -> None:
        source, symbols = self.prepare_matched_unit_for_recheck()
        units_before = project_state.load_json(project_state.SOURCE_UNITS_FILE)
        source_before = (self.root / source).read_bytes()
        map_before = (self.root / "config/game/us.yaml").read_bytes()

        with redirect_stdout(io.StringIO()):
            project_state.mark_matched(SimpleNamespace(profile="us", symbol=symbols[0]))

        self.assertEqual(units_before, project_state.load_json(project_state.SOURCE_UNITS_FILE))
        self.assertEqual(source_before, (self.root / source).read_bytes())
        self.assertEqual(map_before, (self.root / "config/game/us.yaml").read_bytes())
        functions = project_state.load_json(project_state.FUNCTIONS_FILE)["functions"]
        self.assertEqual(len(symbols), sum(project_state.is_complete(item) for item in functions))
        self.assertTrue(all(item["source"] == source for item in functions))
        self.assertEqual(0, functions[0]["regions"]["us"]["evidence"]["current_differences"])

    def test_mark_matched_keeps_raw_unit_candidate(self) -> None:
        source, symbols = self.prepare_matched_unit_for_recheck(integration="raw_asm")
        with redirect_stdout(io.StringIO()):
            project_state.mark_matched(SimpleNamespace(profile="us", symbol=symbols[0]))
        unit = project_state.load_json(project_state.SOURCE_UNITS_FILE)["source_units"][0]
        self.assertEqual(source, unit["source"])
        self.assertEqual("raw_asm", unit["integration"])
        self.assertEqual("candidate", unit["regions"]["us"]["state"])

    def test_mark_matched_rejects_c_unit_with_unfinished_member(self) -> None:
        _, symbols = self.prepare_matched_unit_for_recheck()
        functions = project_state.load_json(project_state.FUNCTIONS_FILE)
        region = functions["functions"][1]["regions"]["us"]
        region["state"] = "raw_asm"
        region.pop("evidence")
        project_state.write_json(project_state.FUNCTIONS_FILE, functions)
        self.assert_recheck_rejected_without_writes(symbols[0], "unfinished function")

    def test_mark_matched_rejects_omitted_owned_member(self) -> None:
        _, symbols = self.prepare_matched_unit_for_recheck()
        functions = project_state.load_json(project_state.FUNCTIONS_FILE)
        region = functions["functions"][1]["regions"]["us"]
        region["state"] = "raw_asm"
        region.pop("evidence")
        units = project_state.load_json(project_state.SOURCE_UNITS_FILE)
        units["source_units"][0]["functions"].remove(symbols[1])
        project_state.write_json(project_state.FUNCTIONS_FILE, functions)
        project_state.write_json(project_state.SOURCE_UNITS_FILE, units)
        self.assert_recheck_rejected_without_writes(
            symbols[0], "uses C integration but is not complete"
        )

    def test_mark_matched_rejects_inconsistent_c_unit_state(self) -> None:
        _, symbols = self.prepare_matched_unit_for_recheck()
        units = project_state.load_json(project_state.SOURCE_UNITS_FILE)
        units["source_units"][0]["regions"]["us"]["state"] = "candidate"
        project_state.write_json(project_state.SOURCE_UNITS_FILE, units)
        self.assert_recheck_rejected_without_writes(symbols[0], "uses C integration but is not complete")

    def test_mark_matched_rejects_unmapped_completed_c_unit(self) -> None:
        _, symbols = self.prepare_matched_unit_for_recheck()
        (self.root / "config/game/us.yaml").write_text(
            "    subsegments:\n      - [0x0, asm]\n      - [0x10, asm]\n",
            encoding="utf-8",
        )
        self.assert_recheck_rejected_without_writes(symbols[0], "is not mapped as C")

    def test_mark_matched_rejects_unreviewed_completed_c_unit(self) -> None:
        _, symbols = self.prepare_matched_unit_for_recheck()
        units = project_state.load_json(project_state.SOURCE_UNITS_FILE)
        units["source_units"][0]["boundary_evidence"]["us"]["reviewed"] = False
        project_state.write_json(project_state.SOURCE_UNITS_FILE, units)
        self.assert_recheck_rejected_without_writes(symbols[0], "boundary evidence is not reviewed")

    def test_reopen_completed_unit_keeps_its_source_and_preserves_sibling_match(self) -> None:
        source, symbols = self.prepare_matched_unit_for_recheck()
        map_before = (self.root / "config/game/us.yaml").read_bytes()
        before = project_state.load_json(project_state.FUNCTIONS_FILE)["functions"]
        sibling = next(item for item in before if item["symbol"] == symbols[1])
        project_state.reopen_match(SimpleNamespace(
            profile="us", symbol=symbols[0], reason="unsupported declaration"))

        content = (self.root / source).read_text()
        self.assertIn(project_state.global_asm_pragma(source, symbols[0]), content)
        self.assertIn(f"CONKER_DEFERRED_CANDIDATE {symbols[0]}", content)
        self.assertIn(f" * - {symbols[0]}\n", content)
        self.assertNotIn(project_state.global_asm_pragma(source, symbols[1]), content)
        functions = project_state.load_json(project_state.FUNCTIONS_FILE)["functions"]
        self.assertTrue(all(item["source"] == source for item in functions))
        reopened = next(item for item in functions if item["symbol"] == symbols[0])
        self.assertEqual("raw_asm", reopened["regions"]["us"]["state"])
        self.assertNotIn("evidence", reopened["regions"]["us"])
        self.assertEqual("unsupported declaration", reopened["deferred"]["reason"])
        self.assertEqual(sibling, next(item for item in functions if item["symbol"] == symbols[1]))
        unit = project_state.load_json(project_state.SOURCE_UNITS_FILE)["source_units"][0]
        self.assertEqual(source, unit["source"])
        self.assertEqual("mixed", unit["integration"])
        self.assertEqual("in_progress", unit["regions"]["us"]["state"])
        self.assertEqual(map_before, (self.root / "config/game/us.yaml").read_bytes())
        project_state.validate_source_units({"schema_version": 1, "source_units": [unit]}, functions)
        project_state.validate_deferred_candidate_sources(functions)

    def test_reopen_completed_unit_rolls_back_on_render_failure(self) -> None:
        source, symbols = self.prepare_matched_unit_for_recheck()
        (self.root / source).chmod(0o640)
        before = {p: p.read_bytes() for p in self.root.rglob("*") if p.is_file()}
        def fail_after_partial_render(functions):
            project_state.SUMMARY_FILE.write_text("partial summary")
            project_state.DOCUMENT_FILE.write_text("partial report")
            raise KeyboardInterrupt("render interrupted")
        with patch.object(project_state, "render_progress", side_effect=fail_after_partial_render):
            with self.assertRaises(KeyboardInterrupt):
                project_state.reopen_match(SimpleNamespace(
                    profile="us", symbol=symbols[0], reason="unsupported declaration"))
        self.assertEqual(before, {p: p.read_bytes() for p in self.root.rglob("*") if p.is_file()})
        self.assertTrue((self.root / source).exists())
        self.assertEqual(0o640, (self.root / source).stat().st_mode & 0o777)

    def test_reopen_completed_unit_rolls_back_partial_inventory_write(self) -> None:
        _, symbols = self.prepare_matched_unit_for_recheck()
        before = {p: p.read_bytes() for p in self.root.rglob("*") if p.is_file()}
        write_json = project_state.write_json
        def fail_second_write(path, data):
            if path == project_state.SOURCE_UNITS_FILE:
                raise OSError("inventory write failed")
            write_json(path, data)
        with patch.object(project_state, "write_json", side_effect=fail_second_write):
            with self.assertRaisesRegex(OSError, "inventory write failed"):
                project_state.reopen_match(SimpleNamespace(
                    profile="us", symbol=symbols[0], reason="unsupported declaration"))
        self.assertEqual(before, {p: p.read_bytes() for p in self.root.rglob("*") if p.is_file()})

    def test_reopen_match_restores_pragma_and_preserves_candidate(self) -> None:
        project_state.register_game(
            SimpleNamespace(
                identifier="func_game_test",
                source="src/game/reviewed_unit.c",
                us="func_15000000",
            )
        )
        project_state.register_source_unit(
            SimpleNamespace(
                source="src/game/reviewed_unit.c",
                functions=None,
                register_members=True,
                us_start="0x0",
                us_end="0x10",
                evidence_kind="structural_analysis",
                evidence_reference="docs/evidence/reviewed.md",
            )
        )
        source_path = self.root / "src/game/reviewed_unit.c"
        source_path.write_text(
            source_path.read_text(encoding="utf-8").replace(
                '#pragma GLOBAL_ASM("asm/nonmatchings/reviewed_unit/func_game_test.s")',
                "void func_game_test(void) {}",
            ),
            encoding="utf-8",
        )
        project_state.mark_matched(
            SimpleNamespace(profile="us", symbol="func_game_test")
        )

        project_state.reopen_match(
            SimpleNamespace(
                profile="us",
                symbol="func_game_test",
                reason="mixed object shifted its successor",
            )
        )

        functions = json.loads(project_state.FUNCTIONS_FILE.read_text(encoding="utf-8"))
        entry = next(
            item for item in functions["functions"] if item["symbol"] == "func_game_test"
        )
        self.assertEqual("raw_asm", entry["regions"]["us"]["state"])
        self.assertNotIn("evidence", entry["regions"]["us"])
        self.assertEqual(
            "mixed object shifted its successor", entry["deferred"]["reason"]
        )
        source = source_path.read_text(encoding="utf-8")
        self.assertIn("CONKER_DEFERRED_CANDIDATE func_game_test", source)
        self.assertIn(
            '#pragma GLOBAL_ASM("asm/nonmatchings/reviewed_unit/func_game_test.s")',
            source,
        )
        self.assertIn(" * - func_game_test\n", source)
        self.assertLess(
            source.index(" * - func_game_test\n"),
            source.index(" * - func_15000004\n"),
        )
