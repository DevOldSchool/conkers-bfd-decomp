"""Navigation graph variants: header copy, out-of-range neighbours and bank-19 sources."""
import copy
import json
from pathlib import Path
import struct
import tempfile
import unittest

from scripts import navigation_variant_codec as codec, navigation_variant_inputs as inputs
from scripts import route_codec

ROM = Path(__file__).resolve().parents[1] / 'roms/baserom.us.z64'


def graph(count, header=0, out_of_range=None):
    nodes = [{'position': [10 * i, -i, 7 - i], 'height_band': i % 6, 'identifier': i,
              'radius': 20 + i, 'neighbors': [None, (i + 1) % count, None, (i - 1) % count, None],
              'group': i % 2, 'trigger': 0} for i in range(count)]
    if out_of_range is not None:
        nodes[0]['neighbors'] = [{'out_of_range': out_of_range}] * 5
    return {'format': codec.FORMAT, 'global_80087294': header, 'nodes': nodes}


class NavigationVariantCodecTests(unittest.TestCase):
    def test_plain_graph_equals_the_reviewed_route_encoding(self):
        record = graph(7)
        reviewed = {'format': route_codec.GRAPH_FORMAT, 'nodes': record['nodes']}
        self.assertEqual(codec.encode(record), route_codec.encode_graph(reviewed))

    def test_header_copy_and_out_of_range_neighbours_round_trip(self):
        record = graph(19, header=61, out_of_range=253)
        raw = codec.encode(record)
        self.assertEqual(struct.unpack_from('>Hh', raw), (19, 61))
        self.assertEqual(raw[4 + 9:4 + 14], bytes([253] * 5))
        self.assertEqual(len(raw), 4 + 19 * 16 + 4)
        self.assertEqual(raw[-4:], bytes(4))
        self.assertEqual(codec.decode(raw), record)
        self.assertEqual(codec.encode(json.loads(json.dumps(record))), raw)
        # The reviewed route codec refuses both variants.
        with self.assertRaises(ValueError):
            route_codec.decode_graph(raw)
        with self.assertRaises(ValueError):
            route_codec.decode_graph(codec.encode(graph(19, out_of_range=253)))
        self.assertEqual(struct.unpack_from('>Hh', codec.encode(graph(3, header=-2))), (3, -2))

    def test_every_field_changes_exactly_its_native_bytes(self):
        record = graph(5, header=9, out_of_range=200)
        raw = codec.encode(record)
        changed = copy.deepcopy(record)
        changed['global_80087294'] += 1
        self.assertEqual([i for i in range(len(raw)) if raw[i] != codec.encode(changed)[i]], [3])
        offsets = {'height_band': 6, 'identifier': 7, 'radius': 8, 'group': 14, 'trigger': 15}
        for node in range(5):
            for field, offset in offsets.items():
                changed = copy.deepcopy(record)
                changed['nodes'][node][field] ^= 1
                fresh = codec.encode(changed)
                self.assertEqual([i for i in range(len(raw)) if raw[i] != fresh[i]],
                                 [4 + 16 * node + offset])
            for slot in range(5):
                changed = copy.deepcopy(record)
                changed['nodes'][node]['neighbors'][slot] = {'out_of_range': 77}
                fresh = codec.encode(changed)
                self.assertEqual([i for i in range(len(raw)) if raw[i] != fresh[i]],
                                 [4 + 16 * node + 9 + slot])

    def test_invalid_neighbours_headers_and_storage_are_rejected(self):
        good = graph(4)
        for value in (4, -1, True, {'out_of_range': 3}, {'out_of_range': 255},
                      {'out_of_range': 256}, {'out_of_range': 9, 'raw': 1}, {'unlinked': 9},
                      {'node': 9}, '1'):
            changed = copy.deepcopy(good)
            changed['nodes'][1]['neighbors'][2] = value
            with self.subTest(value=str(value)), self.assertRaises(ValueError):
                codec.encode(changed)
        for header in (32768, -32769, 1.0, None):
            with self.subTest(header=header), self.assertRaises(ValueError):
                codec.encode(dict(good, global_80087294=header))
        for nodes in ([], good['nodes'] * 64, [dict(good['nodes'][0], raw='00')]):
            with self.assertRaises(ValueError):
                codec.encode(dict(good, nodes=nodes))
        raw = codec.encode(good)
        for data in (raw[:-1], raw + bytes(8), raw[:-1] + b'\x01', bytes(3),
                     struct.pack('>Hh', 0, 0) + bytes(4)):
            with self.assertRaises(ValueError):
                codec.decode(data)


class NavigationVariantInputTests(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.directory = Path(temporary.name) / 'bank19'
        self.directory.mkdir()
        self.graphs = {26: graph(141, header=61), 38: graph(19, out_of_range=253)}
        count = 40
        backing = bytearray(8 * count)
        self.spans = []
        for entry in range(count):
            data = inputs.compress(codec.encode(self.graphs[entry])) if entry in self.graphs else b''
            struct.pack_into('>II', backing, 8 * entry, len(backing),
                             len(data) | (0x10000000 if data else 0) | (0x80000000 if entry == count - 1 else 0))
            if data:
                self.spans.append((len(backing), data))
                backing.extend(data + bytes(-len(data) % 8))
        self.backing = bytes(backing)
        self.parent = {'bank': 0x19, 'rom_start': 512, 'rom_end': 512 + len(backing),
                       'original_sha256': inputs.sha(self.backing)}
        inputs.ensure_inputs(self.directory, self.parent, self.backing)
        self.source = self.directory / inputs.DIRECTORY / 'graphs.json'

    def test_fresh_compression_reproduces_both_entries(self):
        self.assertEqual(inputs.encoded(self.directory, self.parent, self.backing), self.spans)
        self.assertEqual(set(json.loads(self.source.read_text())), {'26', '38'})
        self.assertIn('graph-variants/graphs.json',
                      inputs.input_hashes(self.directory, self.parent, self.backing))

    def test_edits_and_entry_changes_fail_without_overwrite(self):
        original = json.loads(self.source.read_text())
        for entry, edit in (('26', lambda g: g.__setitem__('global_80087294', 60)),
                            ('38', lambda g: g['nodes'][0]['neighbors'].__setitem__(0, None)),
                            ('38', lambda g: g['nodes'].append(copy.deepcopy(g['nodes'][1])))):
            changed = copy.deepcopy(original)
            edit(changed[entry])
            self.source.write_text(json.dumps(changed))
            before = self.source.read_bytes()
            with self.assertRaisesRegex(ValueError, 'no longer reproduce'):
                inputs.encoded(self.directory, self.parent, self.backing)
            self.assertEqual(self.source.read_bytes(), before)
        self.source.write_text(json.dumps({'26': original['26']}))
        with self.assertRaisesRegex(ValueError, 'entry set changed'):
            inputs.encoded(self.directory, self.parent, self.backing)

    def test_wrong_bank_trailing_stream_bytes_and_raw_entries_are_rejected(self):
        with self.assertRaises(ValueError):
            inputs.reviewed(self.backing, dict(self.parent, bank=0x10))
        backing = bytearray(self.backing)
        struct.pack_into('>I', backing, 8 * 26 + 4, struct.unpack_from('>I', backing, 8 * 26 + 4)[0] + 1)
        with self.assertRaises(ValueError):
            inputs.reviewed(bytes(backing), dict(self.parent, original_sha256=inputs.sha(bytes(backing))))
        backing = bytearray(self.backing)
        backing[8 * 38 + 4] &= 0x0F
        with self.assertRaises(ValueError):
            inputs.reviewed(bytes(backing), dict(self.parent, original_sha256=inputs.sha(bytes(backing))))


@unittest.skipUnless(ROM.exists(), 'US ROM not available')
class NavigationVariantRomTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        from scripts import model_assets, rzip_archive
        path, cls.layout = model_assets.resolve_rom('us', ROM)
        cls.rom, _ = rzip_archive.read_rom(path)
        cls.game = rzip_archive.game_archive(cls.rom, cls.layout['game_start'], cls.layout['game_end'])
        cls.bank = rzip_archive.parse_asset_banks(cls.rom, cls.layout['asset_table'])[0x19]

    def test_header_global_is_write_only_and_a_new_reader_is_detected(self):
        base = self.layout['game_vram']
        inputs.verify_consumers(self.game.code, base)
        # Plant `lui $t0, 0x8008; lh $t1, 0x7294($t0)` over unrelated code.
        code = bytearray(self.game.code)
        struct.pack_into('>II', code, 0x15100000 - base, 0x3C088008, 0x85097294)
        with self.assertRaisesRegex(ValueError, 'write-only'):
            inputs.verify_consumers(bytes(code), base)
        code = bytearray(self.game.code)
        code[0x15085B70 - base] ^= 1
        with self.assertRaises(ValueError):
            inputs.verify_consumers(bytes(code), base)

    def test_pointer_route_to_the_header_global_is_detected(self):
        base = self.layout['game_vram']
        inputs.verify_header_global(self.game.code, base)

        def planted(address, *words):
            code = bytearray(self.game.code)
            struct.pack_into(f'>{len(words)}I', code, address - base, *words)
            return bytes(code)

        # func_15085DF8 forms &D_80087290 in $s6 at 0x15085F34 and reads it
        # with `lh $t3, 0($s6)` at 0x15085F38.
        self.assertEqual(struct.unpack_from('>II', self.game.code, 0x15085F34 - base),
                         (0x26D67290, 0x86CB0000))
        cases = {
            'lh 4(pointer)': planted(0x15085F38, 0x86CB0004),
            'lhu 4(pointer)': planted(0x15085F38, 0x96CB0004),
            'lw 0(pointer)': planted(0x15085F38, 0x8ECB0000),
            'pointer + 4 into another register': planted(0x15085F38, 0x26C80004),
            'pointer copied with or': planted(0x15085F38, 0x02C04025),
            'pointer spilled': planted(0x15085F38, 0xAFB60010),
            'second pointer in func_150891E8': planted(0x15089258, 0x85630004),
            'third pointer in func_150896EC': planted(0x150897A0, 0x85040004),
            'new address formation': planted(0x15100000, 0x3C088008, 0x25087290),
            'new direct byte load': planted(0x15100000, 0x3C088008, 0x81097295),
            'address of the global itself': planted(0x15100000, 0x3C088008, 0x25087294),
        }
        for name, code in cases.items():
            with self.subTest(name=name), self.assertRaisesRegex(ValueError, 'write-only'):
                inputs.verify_header_global(code, base)
        # The two functions that form the pointer are pinned as consumers.
        for address in (0x150891E8, 0x150896EC):
            code = bytearray(self.game.code)
            code[address - base + 3] ^= 1
            with self.subTest(address=hex(address)), self.assertRaises(ValueError):
                inputs.verify_consumers(bytes(code), base)

    def test_entries_26_and_38_are_reproduced(self):
        backing = self.rom[self.bank.start:self.bank.end]
        parent = {'bank': 0x19, 'rom_start': self.bank.start, 'rom_end': self.bank.end,
                  'original_sha256': inputs.sha(backing)}
        manifest, source = inputs.reviewed(backing, parent)
        self.assertEqual([(e['entry'], e['stored_size'], e['node_count']) for e in manifest['entries']],
                         [(26, 1757, 141), (38, 183, 19)])
        self.assertEqual(source['26']['global_80087294'], 61)
        self.assertEqual(source['38']['global_80087294'], 0)
        beyond = [(i, n) for i, node in enumerate(source['38']['nodes'])
                  for n in node['neighbors'] if isinstance(n, dict)]
        self.assertEqual(beyond, [(0, {'out_of_range': 253})] * 5)
        # The other 18 nodes of entry 38 have no neighbour at all.
        self.assertTrue(all(n is None for node in source['38']['nodes'][1:] for n in node['neighbors']))
        self.assertFalse(any(isinstance(n, dict) for node in source['26']['nodes'] for n in node['neighbors']))


if __name__ == '__main__':
    unittest.main()
