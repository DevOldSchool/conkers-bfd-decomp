"""Bank-09 entry 447 builds from typed emission points (ruling of 2026-12-23)."""
import json
import struct
import unittest
from pathlib import Path

from scripts import model_emission_points, small_storage_build as build

ROOT = Path(__file__).resolve().parents[1]


class SyntheticTests(unittest.TestCase):
    def test_points_round_trip_through_a_fresh_stream(self):
        payload = struct.pack('>B3x3f', 3, 1.5, -2.0, 0.25) + struct.pack('>B3x3f', 7, 0.0, 8.0, -0.5)
        stream = build.rzip_bounded.encode_payload(payload)
        records = build.mixed_points(stream)
        self.assertEqual(records['points'][1]['matrix_slot'], 7)
        self.assertEqual(build.mixed_stream(records), stream)
        records['points'][0]['local_xyz'][0] = 2.5
        self.assertNotEqual(build.mixed_stream(records), stream)

    def test_unknown_storage_is_refused(self):
        for payload in (struct.pack('>B3s3f', 1, b'\x00\x01\x00', 0.0, 0.0, 0.0), bytes(15)):
            with self.assertRaises(ValueError):
                build.mixed_points(build.rzip_bounded.encode_payload(payload))
        records = build.mixed_points(build.rzip_bounded.encode_payload(bytes(16)))
        records['points'][0]['raw'] = '00'
        with self.assertRaises(ValueError):
            build.mixed_stream(records)

    def test_the_sources_say_that_nothing_selects_the_entry(self):
        self.assertNotIn(build.MIXED_ENTRY, model_emission_points.ENTRIES)
        self.assertIsNone(build.MIXED_STATUS['selector'])
        self.assertIn('none found', build.MIXED_STATUS['reader'])
        self.assertEqual(build.MIXED_FILES, ('manifest.json', 'points.json'))


@unittest.skipUnless((ROOT / 'roms/baserom.us.z64').is_file(), 'US ROM is not available')
class RomTests(unittest.TestCase):
    def test_entry_447_is_54_points_and_the_whole_object_is_generated(self):
        rom, parts = build.reviewed(ROOT)
        part = parts[build.MIXED_PART]
        self.assertEqual(part['rom_ranges'], [[part['rom_start'], part['rom_end']]])
        files = build.mixed_files(rom, part)
        records = json.loads(files['points.json'])
        self.assertEqual(len(records['points']), 54)
        start = part['rom_start'] + part['entry_offset']
        self.assertEqual(build.mixed_stream(records), rom[start:start + part['entry_size']])
        self.assertEqual(part['entry_size'], 738)
        self.assertEqual(json.loads(files['manifest.json'])['status'], build.MIXED_STATUS)


if __name__ == '__main__':
    unittest.main()
