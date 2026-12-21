"""Padded visibility node sets: skipped row bytes, native consumer model, packing.

Credit for the `row_padding` field rests on RULING 4 (2026-12-20, maintainer):
the bits are neither derived nor consumed by the game, and the maintainer
directed that they be carried as typed source.
"""
from copy import deepcopy
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch
from scripts import (visibility_build as build, visibility_codec as base,
                     visibility_padding_codec as codec, visibility_padding_inputs as inputs)
from test_visibility_build import native_tree

ROM = Path(__file__).resolve().parent.parent / 'roms/baserom.us.z64'


def codebook():
    """Mixed code lengths, so that padding symbols move later row starts."""
    return {'format': base.FORMAT, 'codes': ['0'] + [f'1{n:08b}' for n in range(1, 256)]}


def record():
    return {'format': codec.FORMAT, 'node_count': 5, 'visible_nodes': [[0, 4], [], [1, 2, 3], [4]],
            'row_padding': [{'row': 1, 'set_flags': [8, 127]}, {'row': 3, 'set_flags': [64]}]}


def native_row_table(stream, tree, stride, row_count):
    """func_150183D0: (byte index as stored by sh, bit index) before each row."""
    table, byte, bit, current = [], -1, 0, 0
    for _ in range(row_count):
        table.append((byte & 0xFFFF, bit))
        for _ in range(stride):
            node = 0
            while tree[node][0] < 0:
                if bit:
                    bit -= 1
                else:
                    byte += 1; current = stream[byte]; bit = 7
                node = tree[node][1 + ((current >> bit) & 1)] // 6
    return table


def native_apply(stream, tree, table, row, node_count):
    """func_150A6760: one flag per threaded node; a symbol every eighth node.

    Returns the applied flags and the number of decoded symbols.  The row
    start is reloaded with lhu, so row zero (stored as -1) is not modelled.
    """
    byte, bit = table[row]
    if byte == 0xFFFF:
        raise ValueError('row zero start is reloaded unsigned by the native consumer')
    current, flags, symbols, value = stream[byte], [], 0, 0
    for node_index in range(node_count):
        shift = node_index % 8
        if not shift:
            node = 0
            while tree[node][0] < 0:
                if bit:
                    bit -= 1
                else:
                    byte += 1; current = stream[byte]; bit = 7
                node = tree[node][1 + ((current >> bit) & 1)] // 6
            value, symbols = tree[node][0], symbols + 1
        flags.append((value >> shift) & 1)
    return flags, symbols


def applied(data, book, node_count):
    row_count, stride, _, _ = codec.dimensions(node_count)
    tree = native_tree(base.encode_codebook(book))
    table = native_row_table(data, tree, stride, row_count)
    return [native_apply(data, tree, table, row, node_count) for row in range(1, row_count)]


class PaddedBitmapCodecTests(unittest.TestCase):
    def test_roundtrip_and_flag_layout(self):
        source, book = record(), codebook()
        data = codec.encode_bitmap(source, book)
        self.assertEqual(codec.decode_bitmap(data, 5, book), source)
        self.assertEqual(len(data) % 8, 0)
        self.assertEqual(codec.dimensions(5), (4, 16, 8, 128))
        flat = {'format': base.FORMAT, 'codes': [f'{n:08b}' for n in range(256)]}
        self.assertEqual(codec.encode_bitmap(source, flat),
                         b'\x11' + bytes(15) + b'\x00\x01' + bytes(13) + b'\x80' + b'\x0e' + bytes(15)
                         + b'\x10' + bytes(7) + b'\x01' + bytes(7))

    def test_native_consumer_skips_padding_and_locator_follows_it(self):
        source, book = record(), codebook()
        data = codec.encode_bitmap(source, book)
        plain = {'format': base.BITMAP_FORMAT, 'node_count': 5, 'visible_nodes': source['visible_nodes']}
        unpadded = base.encode_bitmap(plain, book)
        other = deepcopy(source); other['row_padding'] = [{'row': 0, 'set_flags': list(range(8, 128))}]
        moved = codec.encode_bitmap(other, book)
        self.assertEqual(len({data, unpadded, moved}), 3)
        expected = [([int(n in row) for n in range(5)], 1) for row in source['visible_nodes'][1:]]
        for stream in (data, unpadded, moved):
            self.assertEqual(applied(stream, book, 5), expected)
        tree = native_tree(base.encode_codebook(book))
        self.assertNotEqual(native_row_table(data, tree, 16, 4), native_row_table(unpadded, tree, 16, 4))
        with self.assertRaisesRegex(ValueError, 'row zero'):
            native_apply(data, tree, native_row_table(data, tree, 16, 4), 0, 5)

    def test_rejects_invalid_sources(self):
        book = codebook()
        for bad in (None, [], {}, dict(record(), raw_padding='00'), dict(record(), format=base.BITMAP_FORMAT),
                    {k: v for k, v in record().items() if k != 'row_padding'}):
            with self.assertRaises(ValueError): codec.encode_bitmap(bad, book)
        for value in (None, {}, [], [{}], [{'row': 1}], [{'row': 1, 'set_flags': [8], 'bytes': '01'}],
                      [{'row': 1, 'set_flags': []}], [{'row': 4, 'set_flags': [8]}], [{'row': -1, 'set_flags': [8]}],
                      [{'row': True, 'set_flags': [8]}], [{'row': 1, 'set_flags': [8]}, {'row': 1, 'set_flags': [9]}],
                      [{'row': 2, 'set_flags': [8]}, {'row': 1, 'set_flags': [9]}],
                      [{'row': 1, 'set_flags': [5]}], [{'row': 1, 'set_flags': [7]}], [{'row': 1, 'set_flags': [128]}],
                      [{'row': 1, 'set_flags': [9, 8]}], [{'row': 1, 'set_flags': [8, 8]}],
                      [{'row': 1, 'set_flags': [True]}], [{'row': 1, 'set_flags': ['8']}], [{'row': 1, 'set_flags': 8}]):
            bad = record(); bad['row_padding'] = value
            with self.assertRaises(ValueError): codec.encode_bitmap(bad, book)
        for values in ([1, 0], [0, 0], [5], [8], [-1], [True], ['1']):
            bad = record(); bad['visible_nodes'][0] = values
            with self.assertRaises(ValueError): codec.encode_bitmap(bad, book)
        for value in (None, [[0]], [[]] * 5):
            bad = record(); bad['visible_nodes'] = value
            with self.assertRaises(ValueError): codec.encode_bitmap(bad, book)
        for value in (True, 0, 2, 21849, 1.0):
            with self.assertRaises(ValueError): codec.encode_bitmap(dict(record(), node_count=value), book)
        holes = codebook(); holes['codes'][0x80] = None
        with self.assertRaisesRegex(ValueError, 'no Huffman symbol'): codec.encode_bitmap(record(), holes)

    def test_rejects_unexplained_streams_and_stays_disjoint_from_node_sets(self):
        flat = {'format': base.FORMAT, 'codes': [f'{n:08b}' for n in range(256)]}
        data = codec.encode_bitmap(record(), flat)
        with self.assertRaisesRegex(ValueError, 'unused node bits'): base.decode_bitmap(data, 5, flat)
        for value in (0x20, 0x40, 0x80):
            bad = bytearray(data); bad[0] |= value
            with self.assertRaisesRegex(ValueError, 'unused node bits'): codec.decode_bitmap(bytes(bad), 5, flat)
        for bad in (data[:-1], data + bytes(8)):
            with self.assertRaises(ValueError): codec.decode_bitmap(bad, 5, flat)
        plain = base.encode_bitmap({'format': base.BITMAP_FORMAT, 'node_count': 5,
                                    'visible_nodes': record()['visible_nodes']}, flat)
        with self.assertRaisesRegex(ValueError, 'no row padding'): codec.decode_bitmap(plain, 5, flat)
        book = {'format': base.FORMAT, 'codes': ['0', '10'] + [None] * 254}
        single = {'format': codec.FORMAT, 'node_count': 1, 'visible_nodes': [[0]],
                  'row_padding': [{'row': 0, 'set_flags': [8]}]}
        encoded = codec.encode_bitmap(single, book)
        self.assertEqual(len(encoded), 8)
        self.assertEqual(codec.decode_bitmap(encoded, 1, book), single)
        with self.assertRaisesRegex(ValueError, 'alignment'): codec.decode_bitmap(encoded[:-1] + b'\x01', 1, book)
        with self.assertRaisesRegex(ValueError, 'absent branch'): codec.decode_bitmap(b'\xff' * 8, 1, book)
        with self.assertRaisesRegex(ValueError, 'truncated'): codec.decode_bitmap(b'\x80', 1, book)


class PaddedBitmapPackingTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory(); self.addCleanup(temp.cleanup)
        self.root, self.sources = Path(temp.name), {'4': record(), '5': codebook()}
        self.expected = {'rom_start': 0, 'entries': []}
        payload = bytearray(b'raw-index')
        for index in (4, 5):
            data = codec.encode_bitmap(self.sources['4'], self.sources['5']) if index == 4 else base.encode_codebook(self.sources['5'])
            stored = build.encode_payload(data, 6)
            row = {'entry': index, 'rom_start': len(payload), 'rom_end': len(payload) + len(stored),
                   'encoder': 6, 'decoded_sha256': build.sha256(data)}
            if index == 4:
                row.update(geometry={'node_count': 5}, padding=inputs.padding_summary(self.sources['4']))
            self.expected['entries'].append(row); payload.extend(stored)
        payload.extend(b'raw-uncredited')
        self.rom = bytes(payload)
        self.expected.update(rom_end=len(payload), original_sha256=build.sha256(payload))
        self.directory = self.root / build.INPUT_DIRECTORY
        build.texture_build.publish_inputs(self.directory, build.input_files(self.rom, self.expected, self.sources))

    def test_padded_sources_have_their_own_file_and_drive_ranges(self):
        self.assertEqual(json.loads((self.directory / 'bitmaps.json').read_text()), {})
        self.assertEqual(json.loads((self.directory / inputs.SOURCE).read_text()), {'4': record()})
        packed, spans, hashes = build.packed_bank(self.directory, self.expected)
        self.assertEqual(packed, self.rom)
        self.assertEqual(len(spans), 2)
        self.assertIn(inputs.SOURCE, hashes)

    def test_invalid_or_edited_padded_sources_are_preserved(self):
        path = self.directory / inputs.SOURCE; original = path.read_bytes()
        moved = record(); moved['row_padding'][0]['set_flags'] = [9, 127]
        fewer = record(); fewer['row_padding'].pop()
        nodes = record(); nodes['visible_nodes'][0] = []
        for data in (None, b'[]', b'{}', b'bad', json.dumps({'6': record()}).encode(),
                     json.dumps({'4': moved}).encode(), json.dumps({'4': fewer}).encode(),
                     json.dumps({'4': nodes}).encode()):
            if data is None: path.unlink()
            else: path.write_bytes(data)
            with self.assertRaisesRegex(ValueError, 'Inputs were preserved'): build.packed_bank(self.directory, self.expected)
            self.assertEqual(path.read_bytes() if path.exists() else None, data)
            path.write_bytes(original)
        wrong = deepcopy(self.expected); wrong['entries'][0]['geometry']['node_count'] = 9
        with patch.object(build, 'input_hashes', return_value={}):
            with self.assertRaisesRegex(ValueError, 'native geometry'): build.packed_bank(self.directory, wrong)
        wrong = deepcopy(self.expected); wrong['entries'][0]['padding']['set_flags'] = 4
        with patch.object(build, 'input_hashes', return_value={}):
            with self.assertRaisesRegex(ValueError, 'row padding differs'): build.packed_bank(self.directory, wrong)

    def test_padded_source_race_is_detected(self):
        encode = codec.encode_bitmap
        def changing(*args):
            data = encode(*args)
            with (self.directory / inputs.SOURCE).open('a') as file: file.write(' ')
            return data
        with patch.object(codec, 'encode_bitmap', side_effect=changing):
            with self.assertRaisesRegex(ValueError, 'changed during packing'): build.packed_bank(self.directory, self.expected)


@unittest.skipUnless(ROM.is_file(), 'owned US ROM unavailable')
class OriginalPaddedBitmapTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom, layout = inputs.load_rom(ROM.parent.parent)
        cls.manifest, cls.files = inputs.recover(cls.rom, layout)
        cls.records = json.loads(cls.files[inputs.SOURCE])
        cls.codebooks = json.loads(cls.files[inputs.CODEBOOKS])

    def test_inputs_alone_reproduce_the_three_stored_entries(self):
        with tempfile.TemporaryDirectory() as temp:
            for name, data in self.files.items(): (Path(temp) / name).write_bytes(data)
            spans = inputs.encoded(temp)
            self.assertEqual([(start, start + len(data)) for start, data in spans],
                             [(18213872, 18225289), (18233536, 18235316), (18248288, 18248463)])
            for start, data in spans:
                self.assertEqual(self.rom[start:start + len(data)], data)
            path = Path(temp) / inputs.SOURCE
            edited = deepcopy(self.records); edited['58']['row_padding'][0]['set_flags'].pop()
            path.write_text(json.dumps(edited))
            with self.assertRaisesRegex(ValueError, 'no longer reconstruct'): inputs.encoded(temp)
            path.write_text(json.dumps({k: v for k, v in self.records.items() if k != '58'}))
            with self.assertRaisesRegex(ValueError, 'entry set changed'): inputs.encoded(temp)

    def test_padding_extent_and_native_consumer_equivalence(self):
        self.assertEqual([row['padding'] for row in self.manifest['entries']],
                         [{'rows': 3, 'set_flags': 34}, {'rows': 9, 'set_flags': 245}, {'rows': 16, 'set_flags': 90}])
        for row in self.manifest['entries']:
            record_, book = self.records[str(row['entry'])], self.codebooks[str(row['codebook_entry'])]
            count = record_['node_count']
            _, stride, first, end = codec.dimensions(count)
            self.assertTrue(all(first <= flag < end for item in record_['row_padding'] for flag in item['set_flags']))
            expected = [([int(n in set(visible)) for n in range(count)], (count + 7) // 8)
                        for visible in record_['visible_nodes'][1:]]
            data = codec.encode_bitmap(record_, book)
            self.assertEqual(applied(data, book, count), expected)
            plain = base.encode_bitmap({'format': base.BITMAP_FORMAT, 'node_count': count,
                                        'visible_nodes': record_['visible_nodes']}, book)
            self.assertNotEqual(plain, data)
            self.assertEqual(applied(plain, book, count), expected)
