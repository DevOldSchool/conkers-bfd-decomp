from __future__ import annotations

import importlib.util
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock


ROOT = Path(__file__).resolve().parent.parent
SCRIPTS = ROOT / "scripts"
sys.path.insert(0, str(SCRIPTS))
SPEC = importlib.util.spec_from_file_location(
    "prepare_nonmatching_asm", SCRIPTS / "prepare_nonmatching_asm.py"
)
assert SPEC is not None and SPEC.loader is not None
prepare_nonmatching_asm = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(prepare_nonmatching_asm)


class PrepareNonmatchingAssemblyTests(unittest.TestCase):
    def test_reference_blocks_use_requested_overlay(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            assembly = root / "sample.s"
            assembly.write_text(
                "glabel func_main\n    /* 0 80001000 00000000 */  nop\n",
                encoding="utf-8",
            )
            with mock.patch.object(
                prepare_nonmatching_asm.project_state,
                "assembly_root",
                return_value=root,
            ) as assembly_root:
                blocks = prepare_nonmatching_asm.reference_function_blocks("us", "main")

            assembly_root.assert_called_once_with("us", "main")
            self.assertIn("func_main", blocks)

    def test_identical_generated_file_keeps_its_timestamp(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            output = Path(directory) / "func_test.s"
            output.write_text("glabel func_test\n", encoding="utf-8")

            with mock.patch.object(Path, "write_text") as write_text:
                changed = prepare_nonmatching_asm.write_if_changed(
                    output, "glabel func_test\n"
                )

            self.assertFalse(changed)
            write_text.assert_not_called()

    def test_changed_generated_file_is_rewritten(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            output = Path(directory) / "func_test.s"
            output.write_text("old\n", encoding="utf-8")

            changed = prepare_nonmatching_asm.write_if_changed(output, "new\n")

            self.assertTrue(changed)
            self.assertEqual(output.read_text(encoding="utf-8"), "new\n")

    def test_only_retained_assembly_is_written_under_its_semantic_name(self) -> None:
        source = "src/game/game_test.c"

        def entry(identifier, symbol, region_state):
            return {"symbol": identifier, "source": source, "overlay": "game",
                    "regions": {"us": {"state": region_state, "symbol": symbol}}}

        entries = [entry("func_15000000", "actor_test_kept", "original_asm"),
                   entry("func_15000010", "actor_test_pending", "raw")]
        unit = {"source": source, "functions": [item["symbol"] for item in entries]}
        blocks = {item["regions"]["us"]["symbol"]: "glabel\n" for item in entries}
        state = prepare_nonmatching_asm.project_state
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / source).parent.mkdir(parents=True)
            (root / source).write_text("", encoding="utf-8")
            with mock.patch.object(prepare_nonmatching_asm, "ROOT", root), \
                    mock.patch.object(state, "load_json"), \
                    mock.patch.object(state, "validate_functions", return_value=entries), \
                    mock.patch.object(state, "validate_source_units", return_value=[unit]), \
                    mock.patch.object(prepare_nonmatching_asm, "reference_function_blocks",
                                      return_value=blocks):
                written = prepare_nonmatching_asm.materialize("us")

        self.assertEqual(["actor_test_kept.s", "func_15000010.s"],
                         [path.name for path in written])


if __name__ == "__main__":
    unittest.main()
