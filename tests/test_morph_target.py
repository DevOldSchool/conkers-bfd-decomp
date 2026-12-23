"""Bank-18 morph target: read positions, named unread colours (ruling of 2026-12-23)."""
import hashlib
import json
import struct
import tempfile
import unittest
from pathlib import Path

from scripts import asset_directory_build as build
from scripts import morph_target_codec as codec, morph_target_inputs as inputs

ROOT = Path(__file__).resolve().parents[1]


def model(colors):
    """A decoded bank-09 model header with one vertex per colour."""
    body = b''.join(struct.pack('>3h6x4B', index, -index, 2 * index, *color)
                    for index, color in enumerate(colors))
    return struct.pack('>I20x', 0x18 + len(body)) + body


class CodecTests(unittest.TestCase):
    def setUp(self):
        self.colors = [[1, 2, 3, 255], [9, 8, 7, 6], [0, 0, 0, 0]]
        self.record = {'format': codec.FORMAT, 'vertices': [
            {'position': [index - 1, -300 * index, 0x7FFF], 'unconsumed_color': color}
            for index, color in enumerate(self.colors)]}
        self.data = codec.encode(self.record)

    def test_ten_byte_records_round_trip(self):
        self.assertEqual(len(self.data), 30)
        self.assertEqual(self.data[10:20], struct.pack('>3h4B', 0, -300, 0x7FFF, 9, 8, 7, 6))
        self.assertEqual(codec.decode(self.data), self.record)
        self.assertEqual(codec.unpack(codec.compress(self.data)), self.data)

    def test_schema_and_domains_are_strict(self):
        for change in (lambda r: r['vertices'][0].update(color=[0, 0, 0, 0]),
                       lambda r: r['vertices'][0].pop('unconsumed_color'),
                       lambda r: r['vertices'][0]['position'].append(0),
                       lambda r: r['vertices'][0]['position'].__setitem__(0, 0x8000),
                       lambda r: r['vertices'][0]['unconsumed_color'].__setitem__(3, 256),
                       lambda r: r['vertices'][0]['unconsumed_color'].__setitem__(0, True),
                       lambda r: r.update(format='other'), lambda r: r.update(vertices=[])):
            record = json.loads(json.dumps(self.record))
            change(record)
            with self.assertRaises(ValueError):
                codec.encode(record)
        for data in (b'', self.data[:-1], bytes(2560)):
            with self.assertRaises(ValueError):
                codec.decode(data)

    def test_model_binding_states_the_known_fact(self):
        self.assertEqual(codec.check_model_binding(self.record, model(self.colors)), 3)
        with self.assertRaisesRegex(ValueError, 'colours differ'):
            codec.check_model_binding(self.record, model([[1, 2, 3, 254]] + self.colors[1:]))
        with self.assertRaisesRegex(ValueError, 'counts differ'):
            codec.check_model_binding(self.record, model(self.colors[:2]))

    def test_inputs_reproduce_the_stream_and_fail_closed(self):
        stream = codec.compress(self.data)
        backing = struct.pack('>2I', 8, 0x90000000 | len(stream)) + stream + bytes(3)
        expected = {'key': 'bank18', 'directory_size': 8, 'rom_start': 100, 'rom_end': 100 + len(backing),
                    'original_sha256': hashlib.sha256(backing).hexdigest()}
        with tempfile.TemporaryDirectory() as temp:
            directory = Path(temp)
            inputs.ensure_inputs(directory, expected, backing)
            manifest = json.loads((directory / inputs.DIRECTORY / 'manifest.json').read_text())
            self.assertIn('never read', manifest['fields']['unconsumed_color'])
            self.assertIn('purpose unknown', manifest['fields']['unconsumed_color'])
            self.assertEqual(inputs.encoded(directory, expected, backing), [(8, stream)])
            self.assertEqual(set(inputs.input_hashes(directory, expected, backing)),
                             {'morph-target/manifest.json', 'morph-target/target.json'})
            path = directory / inputs.DIRECTORY / 'target.json'
            source = json.loads(path.read_text())
            source['vertices'][1]['unconsumed_color'][0] ^= 1
            path.write_text(json.dumps(source))
            with self.assertRaises(ValueError):
                inputs.encoded(directory, expected, backing)
        for bad in (struct.pack('>2I', 12, 0x90000000 | len(stream)) + backing[8:],
                    struct.pack('>2I', 8, 0x10000000 | len(stream)) + backing[8:]):
            with self.assertRaises(ValueError):
                inputs.reviewed(bad, {**expected, 'original_sha256': hashlib.sha256(bad).hexdigest()})


@unittest.skipUnless((ROOT / 'roms/baserom.us.z64').is_file(), 'US ROM is not available')
class RomTests(unittest.TestCase):
    def test_the_whole_stream_rebuilds_and_all_232_colours_equal_the_model(self):
        rom, reviewed = build.reviewed_directories(ROOT)
        expected, _ = next(row for row in reviewed if row[0]['key'] == 'bank18')
        backing = rom[expected['rom_start']:expected['rom_end']]
        manifest, source = inputs.reviewed(backing, expected)
        self.assertEqual((manifest['entry']['stored_size'], len(source['vertices'])), (785, 232))
        self.assertEqual(codec.compress(codec.encode(source)), backing[8:8 + 785])
        layout = build.model_assets.resolve_rom('us', ROOT / 'roms/baserom.us.z64')[1]
        banks = build.rzip_archive.parse_asset_banks(rom, layout['asset_table'])
        self.assertEqual(inputs.verify_binding(rom, banks), 232)


if __name__ == '__main__':
    unittest.main()
