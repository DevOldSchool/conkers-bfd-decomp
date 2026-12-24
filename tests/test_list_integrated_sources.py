from __future__ import annotations

import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch


ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "scripts"))
import list_integrated_sources


class MappedSourceTests(unittest.TestCase):
    def setUp(self) -> None:
        self.temporary = tempfile.TemporaryDirectory()
        self.addCleanup(self.temporary.cleanup)
        self.root = Path(self.temporary.name)
        self.root_patch = patch.object(list_integrated_sources.project_state, "ROOT", self.root)
        self.root_patch.start()
        self.addCleanup(self.root_patch.stop)
        profiles = self.root / "config/profiles"
        profiles.mkdir(parents=True)
        (profiles / "us.yaml").write_text(
            "segments:\n"
            "  - name: main\n"
            "    subsegments:\n"
            "      - [0x1000, c, main/entry]\n"
            "      - [0x1020, asm, main/raw]\n"
            "      - [0x1040, data, main/data]\n"
            "  - name: debugger\n"
            "    subsegments:\n"
            "      - [0x2000, c, debugger/first]\n"
            "      - {start: 0x2020, type: c, name: debugger/second}\n"
            "      - [0x2040, asm, debugger/tlb]\n"
            "  - [0x3000]\n",
            encoding="utf-8",
        )
        (profiles / "eu.yaml").write_text(
            "segments:\n  - name: main\n    subsegments:\n      - [0x1000, asm]\n",
            encoding="utf-8",
        )

    def test_main_listing_excludes_other_executable_segments(self) -> None:
        self.assertEqual(
            ["src/main/entry.c"],
            list_integrated_sources.mapped_sources("us", overlay="main"),
        )

    def test_main_adds_a_data_only_file_the_map_links_a_section_from(self) -> None:
        profile = self.root / "config/profiles/us.yaml"
        profile.write_text(
            "segments:\n"
            "  - name: main\n"
            "    subsegments:\n"
            "      - [0x1000, c, done/main/entry]\n"
            "      - {start: 0x1040, type: .data, name: done/main/entry}\n"
            "      - {start: 0x1050, type: .data, name: done/main/data/main_data_80001050}\n"
            "      - {start: 0x1060, type: .rodata, name: done/main/data/main_data_80001050}\n"
            "      - {start: 0x1070, type: .rodata, name: 6240}\n"
            "      - [0x1080, rodata, done/main/data/extracted]\n"
            "      - {start: 0x1090, type: .rodata, name: done/debugger/data/other}\n"
            "  - name: debugger\n"
            "    subsegments:\n"
            "      - [0x2000, c, done/debugger/first]\n"
            "      - {start: 0x2020, type: .rodata, name: done/main/data/main_data_80001050}\n",
            encoding="utf-8",
        )
        # Once, after the units; a unit's own section, an assembly file's
        # section and extracted data name no further source.
        self.assertEqual(
            ["src/done/main/entry.c", "src/done/main/data/main_data_80001050.c"],
            list_integrated_sources.mapped_sources("us", overlay="main"),
        )
        # A segment compiles only files of its own data directory.
        self.assertEqual(
            ["src/done/debugger/first.c"],
            list_integrated_sources.mapped_sources("us", profile_segment="debugger"),
        )

    def test_the_us_map_links_the_last_main_rodata_from_its_data_only_file(self) -> None:
        self.root_patch.stop()
        self.addCleanup(self.root_patch.start)
        sources = list_integrated_sources.mapped_sources("us", overlay="main")
        source = "src/done/main/data/main_data_8002C930.c"
        self.assertEqual(sources.count(source), 1)
        text = (ROOT / source).read_text(encoding="utf-8")
        # The file says that its original file is unknown and names its reader.
        self.assertIn("Original file unknown", text)
        self.assertIn("func_1501A39C", text)
        self.assertIn("const Gfx D_8002C930[5] = {", text)

    def test_explicit_segment_lists_ordered_c_sources_only(self) -> None:
        self.assertEqual(
            ["src/debugger/first.c", "src/debugger/second.c"],
            list_integrated_sources.mapped_sources("us", profile_segment="debugger"),
        )

    def test_future_profile_without_debugger_adds_no_sources(self) -> None:
        self.assertEqual(
            [], list_integrated_sources.mapped_sources("eu", profile_segment="debugger")
        )

    def test_game_keeps_its_separate_map(self) -> None:
        with patch.object(
            list_integrated_sources.project_state, "mapped_subsegments",
            return_value=[(0, "c", "done/game/example"), (16, "asm", None)],
        ) as mapping:
            self.assertEqual(
                ["src/done/game/example.c"],
                list_integrated_sources.mapped_sources("us", overlay="game"),
            )
        mapping.assert_called_once_with("us", "game")

    def test_game_adds_data_only_files_after_the_mapped_units(self) -> None:
        directory = self.root / list_integrated_sources.GAME_DATA_ONLY_DIRECTORY
        directory.mkdir(parents=True)
        (directory / "game_data_80000020.c").write_text("const int second = 2;\n")
        (directory / "game_data_80000010.c").write_text("const int first = 1;\n")
        (directory / "notes.txt").write_text("not a source\n")
        with patch.object(
            list_integrated_sources.project_state, "mapped_subsegments",
            return_value=[(0, "c", "done/game/example")],
        ):
            self.assertEqual(
                ["src/done/game/example.c",
                 "src/done/game/data/game_data_80000010.c",
                 "src/done/game/data/game_data_80000020.c"],
                list_integrated_sources.mapped_sources("us", overlay="game"),
            )
            # The files hold US addresses, so no other profile links them.
            self.assertEqual(
                ["src/done/game/example.c"],
                list_integrated_sources.mapped_sources("eu", overlay="game"),
            )


if __name__ == "__main__":
    unittest.main()
