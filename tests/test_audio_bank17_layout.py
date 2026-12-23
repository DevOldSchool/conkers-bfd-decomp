"""Bank-17 index, derived entry alignment and S1 descriptor table parts."""
import copy
import json
from pathlib import Path
import struct
import tempfile
import unittest

from scripts import audio_bank17_layout as layout, sequence_table_codec as codec

ROM = Path(__file__).resolve().parents[1] / 'roms/baserom.us.z64'


def payload(length, seed):
    return bytes((seed * 31 + i * 7 + (i >> 8)) % 251 + 1 for i in range(length))


class SequenceTableCodecTests(unittest.TestCase):
    def test_table_is_the_libultra_sequence_file_header(self):
        source = {'format': codec.FORMAT, 'revision': 'S1', 'sequences': [
            {'offset': 20, 'length': 97}, {'offset': 120, 'length': 8}]}
        raw = codec.encode(source)
        self.assertEqual(raw, b'S1' + struct.pack('>h4I', 2, 20, 97, 120, 8))
        self.assertEqual(codec.decode(raw), source)
        self.assertEqual(codec.entry_size(source), 128)
        self.assertEqual(codec.encode(json.loads(json.dumps(source))), raw)

    def test_offsets_must_follow_minimum_four_byte_alignment(self):
        good = {'format': codec.FORMAT, 'revision': 'S1', 'sequences': [
            {'offset': 20, 'length': 97}, {'offset': 120, 'length': 8}]}
        for index, field, value in ((0, 'offset', 24), (1, 'offset', 117), (1, 'offset', 124),
                                    (0, 'length', 0), (0, 'length', 101), (1, 'length', -1),
                                    (1, 'length', True), (1, 'offset', 2 ** 32)):
            changed = copy.deepcopy(good)
            changed['sequences'][index][field] = value
            with self.subTest(index=index, field=field, value=value), self.assertRaises(ValueError):
                codec.encode(changed)
        for bad in (dict(good, revision='S2'), dict(good, sequences=[]), dict(good, raw='00'),
                    dict(good, sequences=[{'offset': 12, 'length': 4, 'pad': 0}])):
            with self.assertRaises(ValueError):
                codec.encode(bad)
        raw = codec.encode(good)
        for data in (raw[:-1], raw + bytes(8), b'S2' + raw[2:], raw[:2] + b'\0\0' + raw[4:], b''):
            with self.assertRaises(ValueError):
                codec.decode(data)


class AudioBankLayoutTests(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.directory = Path(temporary.name)
        self.payloads = [payload(n, i) for i, n in enumerate((97, 1030, 8, 2075, 3))]
        table = bytearray(b'S1' + struct.pack('>h', len(self.payloads)) + bytes(8 * len(self.payloads)))
        self.table_size = len(table)
        for index, data in enumerate(self.payloads):
            struct.pack_into('>II', table, 4 + 8 * index, len(table), len(data))
            table.extend(data)
            # Nonzero bytes between sequences, as in the ROM: never a part.
            table.extend(b'\xA5' * (-len(table) % 4))
        entries = [b'c' * 13, b'e' * 16, b'w' * 24, bytes(table), b'o' * 8, b'l' * 16, b'h' * 8]
        self.start = 0x1008
        bank = bytearray(56)
        for index, data in enumerate(entries):
            bank.extend(bytes(-(self.start + len(bank)) % 8))
            flags = 1 if index == 0 else 8 if index == 6 else 0
            struct.pack_into('>II', bank, 8 * index, len(bank), len(data) | flags << 28)
            bank.extend(data)
        self.sequence_base = struct.unpack_from('>I', bank, 24)[0]
        self.rom = bytes(self.start) + bytes(bank) + b'after'
        self.expected = layout.describe(self.rom, self.start, self.start + len(bank))
        layout.ensure_inputs(self.directory, self.expected)
        self.bank = bytes(bank)

    def encode(self):
        return layout.encoded(self.directory, self.expected)

    def test_parts_use_split_names_and_reproduce_storage(self):
        parts = self.encode()
        self.assertEqual([(part['name'], part['offset'], part['size']) for part, _ in parts],
                         [('index', 0, 56), ('padding/00000045', 0x45, 3),
                          ('sequences/index', self.sequence_base, self.table_size)])
        for part, data in parts:
            self.assertEqual(self.bank[part['offset']:part['offset'] + part['size']], data, part['name'])
        self.assertEqual(parts[1][1], bytes(3))
        # Nothing between sequences is produced, and no part names a sequence.
        self.assertIn(b'\xA5', self.bank[self.sequence_base + self.table_size:])
        self.assertFalse(any('sequence' in part for part, _ in parts))
        self.assertFalse(any(part['name'].startswith('sequences/padding') for part, _ in parts))
        hashes = layout.input_hashes(self.directory, self.expected)
        self.assertEqual(set(hashes), {'layout/manifest.json', 'layout/index.json',
                                       'layout/sequence-table.json'})

    def test_edited_tables_fail(self):
        for name, edit in (('index.json', lambda s: s['entries'][1].__setitem__('stored_size', 24)),
                           ('index.json', lambda s: s['entries'][0].__setitem__('flags', 0)),
                           ('sequence-table.json', lambda s: s['sequences'][2].__setitem__('length', 7))):
            path = self.directory / layout.DIRECTORY / name
            original = path.read_text()
            source = json.loads(original)
            edit(source)
            path.write_text(json.dumps(source))
            with self.subTest(name=name), self.assertRaises(ValueError):
                self.encode()
            path.write_text(original)
        (self.directory / layout.DIRECTORY / 'manifest.json').write_text('{}')
        with self.assertRaisesRegex(ValueError, 'manifest differs'):
            layout.input_hashes(self.directory, self.expected)

    def test_unaligned_flags_and_table_disagreement_are_rejected(self):
        expected = copy.deepcopy(self.expected)
        expected['records'][1][0] += 8
        with self.assertRaises(ValueError):
            layout.reviewed(expected)
        expected = copy.deepcopy(self.expected)
        expected['records'][2][1] |= 0x10000000
        with self.assertRaises(ValueError):
            layout.reviewed(expected)
        expected = copy.deepcopy(self.expected)
        expected['sequences'][0]['length'] += 4
        with self.assertRaises(ValueError):
            layout.reviewed(expected)
        with self.assertRaises(ValueError):
            layout.reviewed(dict(self.expected, bank_index=0x16))

    def test_recovery_backs_up_edited_layout(self):
        path = self.directory / layout.DIRECTORY / 'index.json'
        path.write_text('edited')
        result = layout.recover(self.directory, self.expected, self.directory / 'recovery')
        self.assertEqual((Path(result['backup_directory']) / 'index.json').read_text(), 'edited')
        self.encode()


@unittest.skipUnless(ROM.exists(), 'US ROM not available')
class AudioBankLayoutRomTests(unittest.TestCase):
    def test_bank_17_layout_parts_equal_the_rom(self):
        from scripts import model_assets, rzip_archive
        path, rom_layout = model_assets.resolve_rom('us', ROM)
        rom, _ = rzip_archive.read_rom(path)
        game = rzip_archive.game_archive(rom, rom_layout['game_start'], rom_layout['game_end'])
        layout.verify_consumers(rom, game.code, rom_layout['game_vram'])
        bank = rzip_archive.parse_asset_banks(rom, rom_layout['asset_table'])[0x17]
        expected = layout.describe(rom, bank.start, bank.end)
        with tempfile.TemporaryDirectory() as temporary:
            layout.ensure_inputs(Path(temporary), expected)
            parts = layout.encoded(Path(temporary), expected)
        for part, data in parts:
            start = bank.start + part['offset']
            self.assertEqual(rom[start:start + part['size']], data, part['name'])
        self.assertEqual([(part['name'], part['size']) for part, _ in parts],
                         [('index', 56), ('padding/0000134D', 3), ('sequences/index', 1196)])
        self.assertEqual(sum(part['size'] for part, _ in parts), 1255)
        # The typed tables stop at the descriptor table; the 114 gaps between
        # sequences are derived by the builder from each typed sequence.
        base = expected['records'][layout.SEQUENCE_ENTRY][0]
        self.assertEqual(max(part['offset'] + part['size'] for part, _ in parts), base + 1196)
        gaps = [rom[bank.start + base + row['offset'] + row['length']:
                    bank.start + base + row['offset'] + row['length'] + (-row['length'] % 4)]
                for row in expected['sequences']]
        gaps = [gap for gap in gaps if gap]
        self.assertEqual((len(gaps), sum(map(len, gaps)), sum(1 for gap in gaps if any(gap))),
                         (114, 232, 88))


    def test_sequence_gaps_are_derived_from_the_rebuilt_sequences(self):
        from scripts import audio_bank17_layout_build as build
        rom, expected = build.reviewed_layout(ROM.parents[1])
        gaps = expected['gaps']
        self.assertEqual((len(gaps), sum(part['size'] for part, _ in gaps)), (114, 232))
        nonzero = 0
        for part, sequence in gaps:
            payload = rom[sequence['rom_start']:sequence['rom_end']]
            start = expected['rom_start'] + part['offset']
            self.assertEqual(start, sequence['rom_end'])
            self.assertEqual(build.gap_bytes(payload, part['size']), rom[start:start + part['size']], part['name'])
            nonzero += any(rom[start:start + part['size']])
        self.assertEqual(nonzero, 88)


class SequenceGapTests(unittest.TestCase):
    def test_gap_repeats_the_start_of_the_last_block(self):
        from scripts.audio_bank17_layout_build import gap_bytes
        data = bytes(range(256)) * 9                      # 2,304 bytes: last block starts at 2,048
        self.assertEqual(gap_bytes(data[:2053], 3), data[2048:2051])
        self.assertEqual(gap_bytes(data[:2054], 2), data[2048:2050])
        self.assertEqual(gap_bytes(data[:1027], 1), data[1024:1025])

    def test_gaps_that_the_rule_cannot_produce_are_refused(self):
        from scripts.audio_bank17_layout_build import gap_bytes
        data = bytes(2304)
        for payload, size in ((data[:2052], 0), (data[:2053], 2), (data[:2049], 3), (data[:1024], 0), (b'', 0)):
            with self.assertRaises(ValueError):
                gap_bytes(payload, size)

    def test_changed_sequence_changes_its_gap(self):
        from scripts.audio_bank17_layout_build import gap_bytes
        payload = bytearray(range(256)) * 5 + bytearray(b'\x11\x22\x33\x44\x55')   # 1,285 bytes
        self.assertEqual(gap_bytes(bytes(payload), 3), bytes(payload[1024:1027]))
        payload[1025] ^= 0xFF
        self.assertEqual(gap_bytes(bytes(payload), 3)[1], payload[1025])


if __name__ == '__main__':
    unittest.main()
