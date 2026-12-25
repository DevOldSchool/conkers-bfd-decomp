# SPDX-License-Identifier: MIT
"""Pure parts of the asset read watch: load decoding and range mapping."""

import json
import os
import tempfile
import unittest
from pathlib import Path

from scripts import asset_read_watch as watch

ROOT = Path(__file__).resolve().parents[1]


class AssetReadWatchTest(unittest.TestCase):
    def test_decodes_the_exact_bytes_of_each_load_width(self) -> None:
        base = 0x8010AD90
        cases = (
            (0x904E0012, "lbu t6,18(v0)", 0x12, 0x13),   # lbu t6, 0x12(v0)
            (0x8C590004, "lw t9,4(v0)", 0x4, 0x8),       # lw t9, 4(v0)
            (0x95090002, "lhu t1,2(t0)", 0x2, 0x4),      # lhu t1, 2(t0)
            (0x8841002C, "lwl at,44(v0)", 0x2C, 0x30),   # lwl covers the rest of its word
            (0x9841002F, "lwr at,47(v0)", 0x2C, 0x30),   # lwr covers the start of its word
            (0xC5040020, "lwc1 f4,32(t0)", 0x20, 0x24),
        )
        for word, text, low, high in cases:
            with self.subTest(text=text):
                self.assertEqual((text, base + low, base + high), watch.decode_load(word, base))

    def test_negative_offsets_and_non_loads(self) -> None:
        self.assertEqual(("lb t0,-4(sp)", 0x80000FFC, 0x80000FFD), watch.decode_load(0x83A8FFFC, 0x80001000))
        self.assertIsNone(watch.decode_load(0xAC2223C0, 0x800D0000))   # sw is a write
        self.assertIsNone(watch.decode_load(0x00000000, 0))

    def test_maps_transfers_onto_uncredited_ranges_only(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "map.json"
            path.write_text(json.dumps({"groups": {
                "done": {"label": "explained and rebuildable", "ranges": [[0, 8]]},
                "fields": {"label": "read by no code we can find", "ranges": [[100, 102], [124, 126]]},
                "flat": {"label": "unknown", "ranges": [[500, 520]], "resources": [7]},
            }}), encoding="utf-8")
            ranges, flats = watch.load_ranges(str(path))
        self.assertEqual({7}, flats)
        self.assertEqual([(100, 102, "fields", 0), (124, 126, "fields", 1), (500, 520, "flat", 0)], ranges)
        starts = [item[0] for item in ranges]
        found = watch.ranges_in_transfer(ranges, starts, 20, 96, 30)
        self.assertEqual([(100, 102, "fields", 0), (124, 126, "fields", 1)], found)
        self.assertEqual([(500, 520, "flat", 0)], watch.ranges_in_transfer(ranges, starts, 20, 519, 16))
        self.assertEqual([], watch.ranges_in_transfer(ranges, starts, 20, 102, 22))

    def test_checked_in_map_supplies_watch_groups_and_flat_targets(self) -> None:
        ranges, flats = watch.load_ranges(str(ROOT / watch.DEFAULT_MAP))
        groups = {item[2] for item in ranges}
        for name in watch.DEFAULT_WATCH_GROUPS.split(","):
            self.assertIn(name, groups)
        # Flats that are still held are targets; flats that the rulings of 2026-12-24 and 2026-12-25 credited are not.
        self.assertIn(3811, flats)
        self.assertNotIn(2873, flats)
        self.assertNotIn(1692, flats)
        self.assertNotIn(1759, flats)
        self.assertNotIn("bank15-header", groups)

    def test_credited_groups_can_be_watched_again(self) -> None:
        ranges, flats = watch.load_ranges(str(ROOT / watch.DEFAULT_MAP), include_credited=True)
        groups = {item[2] for item in ranges}
        # Groups credited by a ruling without a known reader, as traced on 2026-12-23.
        for name in ("bank0C-child2-1C", "bank0C-child4-00", "bank0C-child4-0C", "bank0C-child8-06", "bank15-header",
                     "bank17-marker", "bank16-title", "bank02-clip-82-0", "bank0C-child7", "flat-placeholder"):
            self.assertIn(name, groups)
        self.assertIn(2873, flats)
        # The 58 textures rebuilt on measured evidence carry no ruling and stay out.
        self.assertNotIn("flat-rebuilt", groups)
        starts = [item[0] for item in ranges]
        self.assertEqual(starts, sorted(starts))

    def test_summary_counts_coverage_and_readers_per_table(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "map.json").write_text(json.dumps({"groups": {
                "bank0C-child4-00": {"label": "read by no code we can find", "ranges": [[100, 102], [124, 126], [900, 902]]},
            }}), encoding="utf-8")
            records = [
                {"ev": "scene-load", "scene": 5, "vi": 10},
                {"ev": "transfer", "rom": 100, "size": 48, "whole_ranges": {"bank0C-child4-00": 2}},
                {"ev": "transfer", "rom": 884, "size": 17, "whole_ranges": {}},
                {"ev": "watch-closed", "fixed": None, "groups": ["bank0C-child4-00"], "scene": 5, "vi_from": 10, "vi_to": 70,
                 "reads": 9, "uncredited_reads": 0, "undecoded": 0,
                 "by_pc": [{"pc": "150174F4", "insn": "lhu t0,2(a3)", "count": 9, "offsets": [2, 26]}]},
                {"ev": "hang", "kind": "no controller read", "scene": 5, "vi": 600},
                {"ev": "end", "why": "hang", "vi": 600},
            ]
            (root / "trace.jsonl").write_text("\n".join(json.dumps(item) for item in records) + "\n{\"ev\": \"tr", encoding="utf-8")
            summary = watch.summarise([str(root / "trace.jsonl")], str(root / "map.json"))
        group = summary["groups"]["bank0C-child4-00"]
        self.assertEqual((3, 2, [2], [], 1, 60, 9, 0), (group["ranges"], group["ranges_loaded"], group["ranges_partly_loaded"],
                                                    group["ranges_never_touched"],
                                                    group["scenes_watched"], group["vi_watched"],
                                                    group["reads_of_other_bytes"], group["reads_of_uncredited_bytes"]))
        self.assertEqual([{"pc": "150174F4", "insn": "lhu t0,2(a3)", "count": 9, "offsets": [2]}],
                         summary["readers"]["bank0C-child4-00"])
        self.assertEqual([5], summary["scenes_loaded"])
        self.assertEqual("hang", summary["runs"][0]["end"])
        self.assertTrue(summary["complete"])
        self.assertEqual(([], [], []), (summary["refused_breakpoints"], summary["refused_watches"], summary["errors"]))
        self.assertEqual((0, []), (group["watches_refused"], group["ranges_loaded_in_a_refused_watch"]))

    def test_summary_reports_refused_watches_and_errors(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "map.json").write_text(json.dumps({"groups": {
                "bank0C-child4-00": {"label": "read by no code we can find", "ranges": [[100, 102], [124, 126], [900, 902]]},
            }}), encoding="utf-8")
            records = [
                {"ev": "transfer", "rom": 100, "size": 48, "whole_ranges": {"bank0C-child4-00": 2}},
                {"ev": "breakpoint-refused", "low": "0010AD90"},
                {"ev": "watch-refused", "rom": 100, "ram": "8010AD90", "size": 48, "scene": 5, "vi": 10, "fixed": None,
                 "groups": {"bank0C-child4-00": 2}},
                {"ev": "breakpoint-refused", "low": "00090CE0"},   # an older trace names the address only
                {"ev": "error", "text": "Traceback"},
                {"ev": "end", "why": "error", "vi": 20},
            ]
            (root / "trace.jsonl").write_text("\n".join(json.dumps(item) for item in records) + "\n", encoding="utf-8")
            summary = watch.summarise([str(root / "trace.jsonl")], str(root / "map.json"))
        group = summary["groups"]["bank0C-child4-00"]
        self.assertFalse(summary["complete"])
        self.assertEqual(["0010AD90", "00090CE0"], [item["low"] for item in summary["refused_breakpoints"]])
        self.assertEqual([{"rom": 100, "ram": "8010AD90", "size": 48, "scene": 5, "vi": 10, "fixed": None,
                           "groups": {"bank0C-child4-00": 2}, "trace": "trace.jsonl"}], summary["refused_watches"])
        self.assertEqual([{"trace": "trace.jsonl", "text": "Traceback"}], summary["errors"])
        # The transfer alone still counts the ranges as loaded; the refusal says they were not observed.
        self.assertEqual((2, 0, 1, [0, 1]), (group["ranges_loaded"], group["watches"], group["watches_refused"],
                                             group["ranges_loaded_in_a_refused_watch"]))

    def test_public_command_uses_an_ephemeral_container(self) -> None:
        script = (ROOT / "scripts" / "conker.sh").read_text(encoding="utf-8")
        case = script.split("    asset-read-watch)", 1)[1].split("        ;;", 1)[0]
        self.assertIn("ensure_mupen_image", case)
        self.assertIn("ensure_mupen_software_image", case)
        self.assertIn("run_in_ephemeral_container python3 scripts/asset_read_watch.py", case)
        self.assertIn("asset-read-watch --output <build-path>", script)

    def test_output_must_stay_under_build(self) -> None:
        with self.assertRaises(SystemExit):
            watch.run(watch.parse_arguments(["--output", "docs/trace.jsonl"]))

    def test_every_written_path_must_really_be_under_build(self) -> None:
        refused = (
            ["--output", "build/../docs/trace.jsonl"],
            ["--output", "docs/build/trace.jsonl"],
            ["--output", "/tmp/build/trace.jsonl"],
            ["--output", "build/trace.jsonl", "--save-state", "600:docs/state.st"],
            ["--output", "build/trace.jsonl", "--save-state", "600:build/../state.st"],
            ["--output", "build/trace.jsonl", "--save-state", "build/state.st"],
            ["--output", "build/trace.jsonl", "--eeprom-directory", "assets/saves"],
            ["--output", "build/../summary.json", "--summarise", "build/trace.jsonl"],
        )
        with tempfile.TemporaryDirectory() as directory:
            previous = Path.cwd()
            os.chdir(directory)
            try:
                for arguments in refused:
                    with self.subTest(arguments=arguments), self.assertRaises(SystemExit):
                        watch.checked_outputs(watch.parse_arguments(arguments))
                # main() refuses a summary outside build/ before it writes or reads anything.
                with self.assertRaises(SystemExit):
                    watch.main(["--output", "build/../summary.json", "--summarise", "missing.jsonl"])
                self.assertEqual([], list(Path(directory).iterdir()))
                watch.checked_outputs(watch.parse_arguments(
                    ["--output", "build/asset-read-watch/trace.jsonl", "--save-state", "600:build/trace.st",
                     "--eeprom-directory", "build/asset-read-watch/saves"]))
                (Path(directory) / "elsewhere").mkdir()
                (Path(directory) / "build").mkdir()
                (Path(directory) / "build" / "link").symlink_to(Path(directory) / "elsewhere")
                with self.assertRaises(SystemExit):
                    watch.checked_outputs(watch.parse_arguments(["--output", "build/link/trace.jsonl"]))
            finally:
                os.chdir(previous)


if __name__ == "__main__":
    unittest.main()
