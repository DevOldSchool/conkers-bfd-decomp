"""Chapter table semantics, derived directories and source preservation (bank 08)."""
import copy
import json
from pathlib import Path
import struct
import tempfile
import unittest

from scripts import asset_directory_codec as index_codec
from scripts import chapter_scenes_codec as codec, chapter_scenes_inputs as inputs

ROM = Path(__file__).resolve().parents[1] / 'roms/baserom.us.z64'


def chapter(number):
    return {'format': codec.FORMAT, 'label': 'Chapter ' + 'x' * number, 'scenes': [
        {'start_score': 100 * number + scene, 'required_descriptors': [scene + number, 203][:1 + scene % 2]}
        for scene in range(number + 1)]}


class ChapterSceneCodecTests(unittest.TestCase):
    def test_layout_is_derived_from_label_and_scene_fields(self):
        source = {'format': codec.FORMAT, 'label': 'Windy', 'scenes': [
            {'start_score': 200, 'required_descriptors': [117]},
            {'start_score': 300, 'required_descriptors': [28, 11, 39]}]}
        raw = codec.encode(source)
        # Three records; the label size is strlen + 1 and the last is terminal.
        self.assertEqual(struct.unpack_from('>6I', raw), (24, 6, 32, 20, 56, 0x80000018))
        self.assertEqual(raw[24:32], b'Windy\0\0\0')
        # Scene: nested two-record directory, start score, descriptors, zero fill.
        self.assertEqual(raw[32:56], struct.pack('>4I2h', 16, 2, 18, 0x80000002, 200, 117) + bytes(4))
        self.assertEqual(raw[56:], struct.pack('>4I4h', 16, 2, 18, 0x80000006, 300, 28, 11, 39))
        self.assertEqual(codec.decode(raw), source)
        self.assertEqual(codec.encode(json.loads(json.dumps(source))), raw)
        self.assertEqual(codec.unpack(codec.compress(raw)), raw)

    def test_every_field_changes_the_encoding(self):
        source = chapter(3)
        raw = codec.encode(source)
        for index, scene in enumerate(source['scenes']):
            for field in ('start_score', 'required_descriptors'):
                changed = copy.deepcopy(source)
                if field == 'start_score':
                    changed['scenes'][index][field] += 1
                else:
                    changed['scenes'][index][field][0] ^= 1
                self.assertNotEqual(codec.encode(changed), raw)
        self.assertNotEqual(codec.encode(dict(source, label='Other')), raw)

    def test_invalid_sources_are_rejected(self):
        good = chapter(1)
        for label in ('', 'x' * 64, 'café', 'a\nb', 5, None):
            with self.subTest(label=label), self.assertRaises(ValueError):
                codec.encode(dict(good, label=label))
        for scenes in ([], good['scenes'] * 16, [{}], [dict(good['scenes'][0], raw='00')],
                       [{'start_score': -1, 'required_descriptors': [0]}],
                       [{'start_score': 32768, 'required_descriptors': [0]}],
                       [{'start_score': True, 'required_descriptors': [0]}],
                       [{'start_score': 0, 'required_descriptors': []}],
                       [{'start_score': 0, 'required_descriptors': [204]}],
                       [{'start_score': 0, 'required_descriptors': [0] * 17}],
                       [{'start_score': 0, 'required_descriptors': '0'}]):
            with self.subTest(scenes=str(scenes)[:60]), self.assertRaises(ValueError):
                codec.encode(dict(good, scenes=scenes))
        with self.assertRaises(ValueError):
            codec.encode(dict(good, format='other'))
        with self.assertRaises(ValueError):
            codec.encode(dict(good, bytes='00'))

    def test_unexplained_native_bytes_fail_closed(self):
        raw = bytearray(codec.encode(chapter(2)))
        cases = {'nonzero label fill': (struct.unpack_from('>I', raw)[0] + 11, 1),
                 'label terminator': (struct.unpack_from('>I', raw)[0] + 10, 0x41),
                 'directory flag': (4, 0x10), 'nested offset': (struct.unpack_from('>I', raw, 8)[0] + 3, 17),
                 'trailing fill': (len(raw) - 1, 1)}
        for name, (offset, value) in cases.items():
            changed = bytearray(raw)
            changed[offset] = value
            with self.subTest(name), self.assertRaises(ValueError):
                codec.decode(bytes(changed))
        for data in (b'', bytes(47), bytes(48), bytes(raw) + bytes(8), bytes(raw[:-8])):
            with self.assertRaises(ValueError):
                codec.decode(data)
        blob = codec.compress(bytes(raw))
        for bad in (blob[:-1], blob + b'junk', bytes(5), bytes.fromhex('ffffffff') + blob[4:]):
            with self.assertRaises(ValueError):
                codec.unpack(bad)


class ChapterSceneInputTests(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.directory = Path(temporary.name) / 'bank08'
        self.directory.mkdir()
        self.chapters = [chapter(number) for number in range(inputs.CHAPTERS)]
        streams = [codec.compress(codec.encode(source)) for source in self.chapters]
        size = sum(len(s) + (-len(s) % 8) for s in streams) + 8 * inputs.CHAPTERS
        backing = bytearray(struct.pack('>10I', 40, size, 40 + size, 0, 40 + size, 0,
                                        40 + size, 0, 40 + size, 0x80000000))
        backing.extend(bytes(size))
        self.spans = inputs.layout(streams, 40, len(backing))
        for offset, data in self.spans:
            backing[offset:offset + len(data)] = data
        self.backing = bytes(backing)
        self.expected = {'key': 'bank08', 'directory_size': 40, 'rom_start': 1000,
                         'rom_end': 1000 + len(backing), 'original_sha256': inputs.sha(self.backing)}
        inputs.ensure_inputs(self.directory, self.expected, self.backing)
        self.source = self.directory / inputs.DIRECTORY / 'chapters.json'

    def test_fresh_encoding_covers_directory_streams_and_alignment(self):
        spans = inputs.encoded(self.directory, self.expected, self.backing)
        self.assertEqual(spans, self.spans)
        self.assertEqual(spans[0][0], 40)
        self.assertEqual(len(index_codec.decode(spans[0][1])['entries']), inputs.CHAPTERS)
        cursor = 40
        for offset, data in spans:
            self.assertEqual(offset, cursor)
            cursor += len(data)
        self.assertEqual(cursor, len(self.backing))
        self.assertEqual(b''.join(data for _, data in spans), self.backing[40:])
        self.assertIn('chapter-scenes/chapters.json',
                      inputs.input_hashes(self.directory, self.expected, self.backing))

    def test_edits_fail_without_touching_sources(self):
        original = json.loads(self.source.read_text())
        for number, table in enumerate(original['chapters']):
            changed = copy.deepcopy(original)
            changed['chapters'][number]['scenes'][0]['start_score'] += 1
            self.source.write_text(json.dumps(changed))
            before = self.source.read_bytes()
            with self.assertRaisesRegex(ValueError, 'no longer reproduce'):
                inputs.encoded(self.directory, self.expected, self.backing)
            self.assertEqual(self.source.read_bytes(), before)
        self.source.write_text(json.dumps(dict(original, chapters=original['chapters'][:-1])))
        with self.assertRaisesRegex(ValueError, 'exactly nine'):
            inputs.encoded(self.directory, self.expected, self.backing)
        (self.directory / inputs.DIRECTORY / 'manifest.json').write_text('{}')
        with self.assertRaisesRegex(ValueError, 'manifest differs'):
            inputs.input_hashes(self.directory, self.expected, self.backing)

    def test_unexplained_bank_bytes_are_rejected(self):
        gap = next(offset for offset, data in self.spans[1:] if not any(data) and len(data) < 8)
        for offset in (gap, 44):
            changed = bytearray(self.backing)
            changed[offset] ^= 1
            expected = dict(self.expected, original_sha256=inputs.sha(bytes(changed)))
            with self.subTest(offset=offset), self.assertRaises(ValueError):
                inputs.reviewed(bytes(changed), expected)
        with self.assertRaises(ValueError):
            inputs.reviewed(self.backing, dict(self.expected, key='bank09'))

    def test_existing_child_directory_is_never_replaced(self):
        self.source.write_text('edited')
        inputs.ensure_inputs(self.directory, self.expected, self.backing)
        self.assertEqual(self.source.read_text(), 'edited')


@unittest.skipUnless(ROM.exists(), 'US ROM not available')
class ChapterSceneRomTests(unittest.TestCase):
    def test_bank_08_is_reproduced_and_consumers_are_pinned(self):
        from scripts import model_assets, rzip_archive
        path, layout = model_assets.resolve_rom('us', ROM)
        rom, _ = rzip_archive.read_rom(path)
        game = rzip_archive.game_archive(rom, layout['game_start'], layout['game_end'])
        self.assertEqual(len(inputs.verify_consumers(game.code, layout['game_vram'])), len(inputs.CODE_SPANS))
        changed = bytearray(game.code)
        changed[0x1509D08C - layout['game_vram']] ^= 1
        with self.assertRaises(ValueError):
            inputs.verify_consumers(bytes(changed), layout['game_vram'])
        bank = rzip_archive.parse_asset_banks(rom, layout['asset_table'])[8]
        backing = rom[bank.start:bank.end]
        expected = {'key': 'bank08', 'directory_size': 40, 'rom_start': bank.start,
                    'rom_end': bank.end, 'original_sha256': inputs.sha(backing)}
        manifest, source = inputs.reviewed(backing, expected)
        self.assertEqual([c['label'] for c in source['chapters']],
                         ['Hungover', 'Windy', 'Bats Tower', 'Barn Boys', 'Sloprano',
                          'Ugga Bugga', 'Spooky', "It's War", 'The Heist'])
        self.assertEqual(sum(len(c['scenes']) for c in source['chapters']), 62)
        self.assertEqual(manifest['ranges'][0], [40, 112])
        self.assertEqual(sum(b - a for a, b in manifest['ranges']), 856)


if __name__ == '__main__':
    unittest.main()
