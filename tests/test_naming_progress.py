import json
import re
import shutil
import subprocess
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
    def count(self, symbols: str, source: str, functions=(), *, assembly: str = "") -> dict:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            for name, text in (("config/symbols/game-us.txt", symbols), ("src/game/a.c", source),
                               ("src/game/b.s", assembly)):
                (root / name).parent.mkdir(parents=True, exist_ok=True)
                (root / name).write_text(text)
            return naming_progress.naming(root, list(functions), [])["globals"]

    def test_functions_use_the_us_symbol_and_not_the_work_item_id(self):
        result = naming_progress.count_functions([
            function("camera_update", 0x15000000), function("func_15000010", 0x15000010),
            function("osSendMesg", 0x80001000, "main")])
        self.assertEqual((2, 3), (result["named"], result["total"]))
        self.assertEqual({"named": 1, "total": 2}, result["overlays"]["game"])
        self.assertEqual({"named": 1, "total": 1}, result["overlays"]["main"])

    def test_game_files_count_registered_us_units_by_basename(self):
        def unit(path, region="us"):
            return {"source": path, "regions": {region: {}}}

        units = [
            unit("src/game/game_13D350.c"),
            unit("src/game/effects/game_ab123.c"),
            unit("src/game/effects/light.c"),
            unit("src/game/system/game_main_loop.c"),
            dict(unit("src/game/math/matrix_identity.c"), integration="mixed", functions=["a", "b"]),
            unit("src/game/effects/actors/reins.c", "eu"),
            unit("src/main/game_12345.c"),
            unit("src/debugger/display.c"),
        ]
        self.assertEqual({"named": 3, "total": 5}, naming_progress.count_game_files(units))
        units[0]["source"] = "src/game/rendering/sky_render.c"
        self.assertEqual({"named": 4, "total": 5}, naming_progress.count_game_files(units))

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

    def test_local_absolute_assembly_operands_do_not_define_data(self):
        values = (0x20000008, 0x20000040, 0x80000FF0, 0x80004000,
                  0xA0000000, 0xA0000010, 0xA0000020, 0xA0000030)
        text = "".join(f".equ D_{a:08X}, 0x{a:08X} /* local */\n"
                       f"lui $t0, %hi(D_{a:08X})\naddiu $t0, $t0, %lo(D_{a:08X})\n" for a in values)
        self.assertEqual({"named": 0, "total": 0}, self.count("", "", assembly=text))
        # Other files can still use the same spelling for actual data.
        self.assertEqual({"named": 1, "total": 2}, self.count(
            "gPage = 0x80004000;\n", "extern u32 D_80000FF0;\n", assembly=text))

    def test_real_labels_and_aliases_survive_assembly_constant_filtering(self):
        text = (".equ D_80001000, gTable + 4\n"
                ".globl gTable, D_80001004\n.equ D_80001004, 0x80001004\n"
                "D_80001008:\n.word D_8000100C # D_80001010\n"
                ".equ D_80001014, 0x80001018\n")
        result = self.count("gTableEntry = 0x80001000;\n", "", assembly=text)
        self.assertEqual({"named": 1, "total": 5}, result)

    def test_registers_are_devices_and_other_kseg1_addresses_still_count(self):
        source = "".join(f"extern u32 D_{address:08X};\n" for address in naming_progress.RCP_REGISTERS)
        self.assertEqual({"named": 0, "total": 0}, self.count("", source))
        self.assertEqual({"named": 1, "total": 3}, self.count(
            "gBuffer = 0xA0000020;\n", source + "extern u32 D_A0000020, D_A0000040, D_A4800020;\n"))

    @unittest.skipUnless(shutil.which("cc") and (ROOT / "lib/ultralib/include/PR/rcp.h").is_file(),
                         "requires a C preprocessor and the libultra submodule")
    def test_device_addresses_match_the_pinned_sdk(self):
        checks = ["#include <PR/R4300.h>", "#include <PR/rcp.h>"]
        for address, register in naming_progress.RCP_REGISTERS.items():
            checks.extend([f"#if !defined({register}) || PHYS_TO_K1({register}) != 0x{address:08X}",
                           f"#error Wrong address for {register}", "#endif"])
        result = subprocess.run(["cc", "-E", "-x", "c", "-D_LANGUAGE_ASSEMBLY",
                                 "-I", str(ROOT / "lib/ultralib/include"), "-"],
                                input="\n".join(checks) + "\n", text=True, capture_output=True)
        self.assertEqual(result.returncode, 0, result.stderr)

    def test_us_branches_keep_live_macros_and_skip_non_us_startup_addresses(self):
        text = ("#if PROFILE_US\n#define stack D_8002D800\n#else\n"
                "#define stack D_8002D810\n#define task D_8002DC10\n#endif\n"
                "#if !PROFILE_US\nextern u32 D_80031C10;\n"
                "#elif defined(PROFILE_EU)\n#define queue_end D_80043ED0\n"
                "#else\n#define queue_end B_80043EE0\n#endif\n")
        self.assertEqual({"named": 0, "total": 2}, self.count("", text))
        self.assertEqual({"named": 0, "total": 3}, self.count("", text + "extern u32 D_80043ED0;\n"))

    def test_unknown_conditions_keep_both_possible_arms_but_respect_outer_scope(self):
        text = ("#ifndef PROFILE_US\n#ifdef OTHER\nD_80000010\n#else\nD_80000014\n#endif\n"
                "#elif defined(PROFILE_US)\n#if OTHER\nD_80000018\n#else\nD_8000001C\n#endif\n"
                "#else\nD_80000020\n#endif\n#if 0\nD_80000024\n#endif\n")
        self.assertEqual({"named": 0, "total": 2}, self.count("", text))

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
        staged = re.search(r"^\s*git add -- (.+)$", workflow, re.M)
        self.assertIsNotNone(staged)
        self.assertEqual(published, set(staged[1].split()))
        with tempfile.TemporaryDirectory() as tmp:
            subprocess.run([sys.executable, str(ROOT / "scripts/naming_progress.py"), "--badges", tmp],
                           check=True, capture_output=True)
            self.assertEqual(published, {path.name for path in Path(tmp).iterdir()})
            for kind, label in naming_progress.BADGES.items():
                data = json.loads((Path(tmp) / f"naming-{kind}.json").read_text())
                self.assertEqual(label, data["label"])
                self.assertIn(f"[![{label}]", readme)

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
