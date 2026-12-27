import json
import re
import sys
import tempfile
import unittest
from pathlib import Path

import yaml

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
import naming_progress


def function(symbol: str, vram: int, overlay: str = "game") -> dict:
    return {"overlay": overlay, "symbol": f"func_{vram:08X}", "regions": {"us": {"symbol": symbol, "vram": f"0x{vram:08X}"}}}


class NamingProgressTests(unittest.TestCase):
    def count(self, symbols: str, source: str, functions=()) -> dict:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            for name, text in (("config/symbols/game-us.txt", symbols), ("src/game/a.c", source)):
                (root / name).parent.mkdir(parents=True, exist_ok=True)
                (root / name).write_text(text)
            return naming_progress.naming(root, list(functions))["globals"]

    def test_functions_use_the_us_symbol_and_not_the_work_item_id(self):
        result = naming_progress.count_functions([
            function("camera_update", 0x15000000), function("func_15000010", 0x15000010),
            function("osSendMesg", 0x80001000, "main")])
        self.assertEqual((2, 3), (result["named"], result["total"]))
        self.assertEqual({"named": 1, "total": 2}, result["overlays"]["game"])
        self.assertEqual({"named": 1, "total": 1}, result["overlays"]["main"])

    def test_globals_count_symbol_files_and_code_once_per_address(self):
        result = self.count(
            "gCamera = 0x80080000; // size:0x4\nD_80080010 = 0x80080010;\nvar70054b40 = 0x80080020;\n",
            "extern s32 D_80080010;\nextern s32 D_80080000;\ns32 D_80080030 = 0;\n")
        # D_80080000 is an old alias of gCamera; D_80080010 is in both places.
        self.assertEqual({"named": 1, "total": 4}, result)

    def test_functions_jump_tables_comments_and_strings_are_not_globals(self):
        result = self.count(
            "gCamera = 0x80080000;\ncamera_update = 0x15000000; // type:func\njtbl_80080040 = 0x80080040;\n",
            '/* D_80080050 */ // D_80080060\nchar *s = "D_80080070";\nextern s32 D_15000000, D_15000010;\n',
            [function("func_15000010", 0x15000010)])
        self.assertEqual({"named": 1, "total": 1}, result)

    def test_share_never_rounds_up_to_complete(self):
        self.assertEqual("99.99%", naming_progress.share({"named": 99999, "total": 100000}))
        self.assertEqual("100.00%", naming_progress.share({"named": 5, "total": 5}))
        self.assertEqual("0.00%", naming_progress.share({"named": 0, "total": 0}))

    def test_repository_counts_and_badges(self):
        functions = json.loads((ROOT / "progress/functions.json").read_text())["functions"]
        result = naming_progress.naming(ROOT, functions)
        self.assertEqual(len(functions), result["functions"]["total"])
        for kind in naming_progress.BADGES:
            self.assertTrue(0 < result[kind]["named"] <= result[kind]["total"])
            badge = naming_progress.badge(kind, result)
            self.assertEqual({"schemaVersion", "label", "message", "color"}, set(badge))
            self.assertRegex(badge["message"], r"^\d+\.\d\d%$")

    def test_readme_badges_read_the_files_the_workflow_publishes(self):
        readme = (ROOT / "README.md").read_text()
        published = set(re.findall(r"badges%2F(naming-\w+\.json)", readme))
        self.assertEqual({f"naming-{kind}.json" for kind in naming_progress.BADGES}, published)
        workflow = (ROOT / ".github/workflows/naming-badges.yml").read_text()
        for name in published:
            self.assertIn(name, workflow)

    def test_only_reviewed_main_code_gets_the_write_token(self):
        workflow = yaml.safe_load((ROOT / ".github/workflows/naming-badges.yml").read_text())
        events = workflow.get("on", workflow.get(True))
        self.assertEqual({"push", "workflow_dispatch"}, set(events))
        self.assertEqual(["main"], events["push"]["branches"])
        self.assertEqual({"contents": "read"}, workflow["permissions"])
        job = workflow["jobs"]["publish"]
        self.assertEqual({"contents": "write"}, job["permissions"])
        self.assertEqual("github.ref == 'refs/heads/main'", job["if"])
        self.assertIs(job["steps"][0]["with"]["persist-credentials"], False)
        self.assertNotIn("secrets.", str(workflow))


if __name__ == "__main__":
    unittest.main()
