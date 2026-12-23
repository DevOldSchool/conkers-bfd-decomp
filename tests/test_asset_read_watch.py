# SPDX-License-Identifier: MIT
"""Pure parts of the asset read watch: load decoding and range mapping."""

import json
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
            (0xC5040020, "lwc1 a0,32(t0)", 0x20, 0x24),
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
        self.assertIn(2873, flats)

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


if __name__ == "__main__":
    unittest.main()
