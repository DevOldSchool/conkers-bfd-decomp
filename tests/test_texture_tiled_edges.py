"""Tiled-view edge tiles: typed codec, top-left PNG, block proof and input gates."""
import functools
import hashlib
import json
from pathlib import Path
import random
import struct
import tempfile
import unittest
from unittest import mock

from scripts import rzip_pack, texture_assets as t, texture_build
from scripts import texture_tiled_edges as edges, texture_tiled_edges_inputs as inputs

ROM = texture_build.ROOT / 'roms/baserom.us.z64'


@functools.lru_cache(maxsize=None)
def picture(salt):
    """A 364x362 source picture of opaque RGBA5551 words, 200 distinct colours."""
    source = random.Random(salt)
    return [[source.randrange(200) * 2 + 1 for _ in range(364)] for _ in range(362)]


def image(x, y, salt=0):
    return picture(salt)[y][x]


def pack(rows, tmem=True):
    """CI8 payload from texel rows in storage order: sorted palette, zero TLUT tail."""
    width = len(rows[0])
    palette = sorted({word for row in rows for word in row})
    linear = bytes(palette.index(word) for row in rows for word in row)
    pixels = (t.convert_ci8_row_layout(linear, t.ROW_LAYOUT_TMEM, width, len(rows))
              if tmem else linear)
    return pixels + struct.pack(f'>{len(palette)}H', *palette) + bytes(2 * (256 - len(palette)))


def edge_tile(column, row, salt=0, tmem=True):
    return pack([[image(180 + 30 * column + x, 30 * row + y, salt) for x in range(32)]
                 for y in range(32)], tmem)


def view_tile(column, row, salt=0):
    # Renderer-proven siblings are bottom-left: storage row s is image row 31 - s.
    return pack([[image(60 * column + x, 30 * row + 31 - s, salt) for x in range(64)]
                 for s in range(32)])


def block(salt=0, tmem=True):
    return [edge_tile(position // 12, position % 12, salt, tmem) for position in range(72)]


def view(salt=0, ci4_columns=(0, 1, 2)):
    return [bytes(1056) if position // 12 in ci4_columns
            else view_tile(position // 12, position % 12, salt) for position in range(72)]


class TiledEdgeCodecTests(unittest.TestCase):
    def setUp(self):
        self.payload = edge_tile(2, 5)
        self.record = edges.decode(self.payload)

    def test_typed_record_names_every_stored_byte(self):
        self.assertEqual(len(self.payload), 1536)
        self.assertEqual(set(self.record), {'format', 'width', 'height', 'palette', 'rows'})
        self.assertEqual(edges.encode(json.loads(json.dumps(self.record))), self.payload)
        rows, palette = self.record['rows'], self.record['palette']
        # Row 0 is stored first; odd storage rows swap 32-bit words (TMEM).
        self.assertEqual(self.payload[:32], bytes(rows[0]))
        self.assertEqual(self.payload[32:40], bytes(rows[1][4:8] + rows[1][:4]))
        word = struct.unpack_from('>H', self.payload, 1024 + 2 * rows[0][0])[0]
        self.assertEqual(palette[rows[0][0]],
                         [word >> 11 & 31, word >> 6 & 31, word >> 1 & 31, word & 1])
        self.assertEqual(word, image(180 + 60, 150))
        self.assertFalse(any(self.payload[1024 + 2 * len(palette):]))
        for y, x in ((0, 0), (1, 5), (31, 31)):
            changed = json.loads(json.dumps(self.record))
            changed['rows'][y][x] = (changed['rows'][y][x] + 1) % (len(palette) - 1)
            self.assertNotEqual(edges.encode(changed), self.payload)
        changed = json.loads(json.dumps(self.record))
        changed['palette'][3][1] ^= 1
        self.assertNotEqual(edges.encode(changed), self.payload)

    def test_png_source_is_top_left_and_reversible(self):
        png = edges.encode_png(self.payload)
        self.assertEqual(edges.decode_png(png), self.payload)
        # texture_assets returns PNG rows bottom-up, so its last row is PNG row 0.
        bottom_up = t.decode_ci8_png(png, t.ROW_LAYOUT_LINEAR, 32, 32)
        self.assertEqual(list(bottom_up[31 * 32:32 * 32]), self.record['rows'][0])
        self.assertEqual(list(bottom_up[:32]), self.record['rows'][31])
        self.assertNotEqual(t.decode_ci8_png(png, t.ROW_LAYOUT_TMEM, 32, 32), self.payload)

    def test_malformed_payloads_and_records_fail_closed(self):
        for payload in (self.payload[:-1], self.payload + b'\0', bytes(1056), bytes(2560),
                        self.payload[:-2] + b'\0\1'):
            with self.subTest(size=len(payload)), self.assertRaises(ValueError):
                edges.decode(payload)

        def changed(**fields):
            return {**json.loads(json.dumps(self.record)), **fields}
        rows, palette = self.record['rows'], self.record['palette']
        cases = [changed(format='ci8'), changed(width=64), changed(height=True),
                 changed(palette=[]), changed(palette=palette + [[0, 0, 0, 1]]),
                 changed(palette=[[32, 0, 0, 1]] + palette[1:]),
                 changed(palette=[[0, 0, 0, 2]] + palette[1:]),
                 changed(palette=[[0, 0, 0]] + palette[1:]),
                 changed(palette=[[True, 0, 0, 1]] + palette[1:]),
                 changed(palette=[[0, 0, 0, 1]] * 257),
                 changed(rows=rows[:31]), changed(rows=rows + [rows[0]]),
                 changed(rows=[rows[0][:31]] + rows[1:]),
                 changed(rows=[[len(palette)] + rows[0][1:]] + rows[1:]),
                 changed(rows=[[-1] + rows[0][1:]] + rows[1:]),
                 changed(rows=[[0.0] + rows[0][1:]] + rows[1:]),
                 {key: value for key, value in self.record.items() if key != 'height'},
                 dict(self.record, extra=1), [self.record]]
        for index, record in enumerate(cases):
            with self.subTest(case=index), self.assertRaises(ValueError):
                edges.encode(record)


class TiledEdgeBlockTests(unittest.TestCase):
    def test_complete_block_matches_seams_and_rendered_siblings(self):
        evidence = edges.storage_contract(block(), view())
        self.assertEqual(evidence['row_seam_equal'], [66 * 2 * 32, 66 * 2 * 32])
        self.assertEqual(evidence['column_seam_equal'], [60 * 2 * 32, 60 * 2 * 32])
        self.assertEqual(evidence['sibling_equal'], [72 * 1024, 72 * 1024])
        self.assertEqual(evidence['compared_siblings'], 72)
        self.assertEqual(len(evidence['palette_entries']), 72)
        # Only CI8 siblings are compared; 16-colour CI4 siblings are skipped.
        partial = edges.storage_contract(block(), view(ci4_columns=(0, 1, 2, 4)))
        self.assertEqual(partial['compared_siblings'], 48)

    def test_other_geometries_orders_and_sources_are_rejected(self):
        tiles, siblings = block(), view()
        row_major = [tiles[(position % 6) * 12 + position // 6] for position in range(72)]
        swapped = tiles[:10] + [tiles[11], tiles[10]] + tiles[12:]
        for name, candidate in (('row-major', row_major), ('linear rows', block(tmem=False)),
                                ('reversed', tiles[::-1]), ('one swapped pair', swapped)):
            with self.subTest(case=name), self.assertRaisesRegex(ValueError, 'seam overlap'):
                edges.storage_contract(candidate, siblings)
        # A block moved by one position keeps 60 of 66 row seams; no block passes.
        with self.assertRaises(ValueError):
            edges.storage_contract(tiles[1:] + tiles[:1], siblings)
        # One wrong sibling tile is enough even when the block total is high.
        one = list(siblings); one[40] = view_tile(3, 4, salt=9)
        with self.assertRaisesRegex(ValueError, 'rendered sibling'):
            edges.storage_contract(tiles, one)
        for name, others in (('other image', view(salt=57)),
                             ('left half', [siblings[(position + 36) % 72]
                                            for position in range(72)]),
                             ('unflipped', [bytes(1056)] * 36 + [
                                 pack([[image(60 * (3 + p // 12) + x, 30 * (p % 12) + s)
                                        for x in range(64)] for s in range(32)])
                                 for p in range(36)]),
                             ('no ci8 sibling', [bytes(1056)] * 72)):
            with self.subTest(case=name), self.assertRaisesRegex(ValueError, 'rendered sibling'):
                edges.storage_contract(tiles, others)
        with self.assertRaisesRegex(ValueError, '72 tiles'):
            edges.storage_contract(tiles[:71], siblings)
        tail = bytearray(tiles[7]); tail[-1] = 1
        with self.assertRaisesRegex(ValueError, 'beyond the indexed entries'):
            edges.storage_contract(tiles[:7] + [bytes(tail)] + tiles[8:], siblings)
        with self.assertRaisesRegex(ValueError, '1536'):
            edges.storage_contract(tiles[:7] + [bytes(2560)] + tiles[8:], siblings)

    def scan(self, records, selection=None):
        """Seven records in table order; preloads start at each record's first view."""
        groups = [{'group_index': index, 'record_pointer': f'0x{0x80089130 + 20 * slot:X}',
                   'views': [{'view_index': view_index, 'first_flat_index': base,
                              'last_flat_index': base + 71}
                             for view_index, base in enumerate(bases)]}
                  for index, (slot, bases) in enumerate(records)]
        preloads = [{'first_flat_index': bases[0], 'last_flat_index': bases[0] + 359}
                    for _, bases in records]
        code, data = bytes(range(48)), bytes(range(100, 160))
        with mock.patch.object(edges, 'CONSUMERS',
                               ((0x15000000, 48, hashlib.sha1(code).hexdigest()),)), \
                mock.patch.object(edges, 'TABLES', (0x80000000, 60, hashlib.sha1(data).hexdigest())), \
                mock.patch.object(edges.t, 'scan_indirect_preload_groups',
                                  return_value=(preloads, frozenset())), \
                mock.patch.object(edges.t, 'scan_tiled_render_groups',
                                  return_value=(groups, frozenset())):
            return edges.edge_blocks(code if selection is None else selection[0], 0x15000000,
                                     data if selection is None else selection[1], 0x80000000)

    RECORDS = ((0, (6113, 6185, 6041, 6257, 6329)), (1, (5753, 5825, 5675, 5897, 5969)),
               (2, (7371, 7443, 7299, 7515, 7587)), (3, (6473, 6545, 6401, 6617, 6689)),
               (4, (5243, 5387, 4811, 5531, 5603)), (6, (6833, 6905, 6761, 6977, 7049)),
               (5, (4955, 5027, 4883, 5099, 5171)))

    def test_only_runs_enclosed_by_views_of_one_record_qualify(self):
        blocks = self.scan(self.RECORDS)
        self.assertEqual([(b['first_resource'], b['sibling_view'], b['sibling_first_resource'])
                          for b in blocks], [(5315, 0, 5243), (5459, 1, 5387)])
        self.assertEqual({(b['selection'], b['record'], b['preload_first']) for b in blocks},
                         {(4, 0x80089180, 5243)})
        # Preload overruns past a record's last view (7121.., 7659..) and runs
        # that another record renders (6401.., 5243..) never become blocks.
        for index, bases in ((4, (5243, 5315, 4811, 5387, 5459)),
                             (4, (5243, 5387, 4811, 5603, 5675)),
                             (2, (7371, 7515, 7299, 7587, 7659))):
            records = list(self.RECORDS)
            records[index] = (records[index][0], bases)
            with self.subTest(bases=bases), self.assertRaisesRegex(ValueError, 'reviewed group-4'):
                self.scan(records)

    def test_consumer_and_table_guards_cover_every_byte(self):
        code, data = bytes(range(48)), bytes(range(100, 160))
        for offset in (0, 23, 47):
            changed = bytearray(code); changed[offset] ^= 1
            with self.assertRaisesRegex(ValueError, 'consumer changed'):
                self.scan(self.RECORDS, (bytes(changed), data))
        for offset in (0, 31, 59):
            changed = bytearray(data); changed[offset] ^= 1
            with self.assertRaisesRegex(ValueError, 'view table changed'):
                self.scan(self.RECORDS, (code, bytes(changed)))


class TiledEdgeInputTests(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.payload = edge_tile(1, 3)
        self.stored = rzip_pack.encode_rzip_chunk(self.payload)
        self.rom = b'before' + self.stored + b'after'
        texture = t.TextureAsset(5313, 6, 6 + len(self.stored), self.payload)
        contract = {'identity': 'runtime-resource', 'runtime_resource_id': 5315,
                    'format': 'ci8', 'width': 32, 'height': 32,
                    'row_layout': t.ROW_LAYOUT_TMEM, 'source_origin': 'top-left',
                    'family': edges.FAMILY, 'consumer': {'scope': edges.SCOPE}}
        self.expected = texture_build.describe_texture(
            self.rom, texture, encoder=inputs.ENCODER, contract=contract)
        self.directory = Path(temporary.name) / inputs.input_directory(self.expected)
        inputs.ensure_inputs(self.directory, self.expected, self.payload)

    def test_fresh_compression_of_the_png_equals_the_stored_part(self):
        self.assertEqual(self.directory.parts[-2:], ('runtime', '5313'))
        self.assertEqual(sorted(p.name for p in self.directory.iterdir()),
                         ['5313.ci8.png', 'manifest.json'])
        self.assertEqual(inputs.encoded(self.directory, self.expected), (6, self.stored))
        self.assertEqual(self.rom[6:6 + len(self.stored)], self.stored)
        self.assertEqual(set(inputs.input_hashes(self.directory, self.expected)),
                         {'manifest.json', '5313.ci8.png'})
        # Existing sources are never replaced.
        before = (self.directory / '5313.ci8.png').read_bytes()
        inputs.ensure_inputs(self.directory, self.expected, self.payload)
        self.assertEqual((self.directory / '5313.ci8.png').read_bytes(), before)

    def test_edits_missing_sources_and_foreign_contracts_are_rejected(self):
        record = edges.decode(self.payload)
        record['rows'][9][9] ^= 1
        png = self.directory / '5313.ci8.png'
        original = png.read_bytes()
        png.write_bytes(edges.encode_png(edges.encode(record)))
        with self.assertRaisesRegex(ValueError, 'no longer reconstructs'):
            inputs.encoded(self.directory, self.expected)
        png.write_bytes(t.encode_ci8_png(self.payload, t.ROW_LAYOUT_TMEM, 32, 32))
        with self.assertRaisesRegex(ValueError, 'no longer reconstructs'):
            inputs.encoded(self.directory, self.expected)  # bottom-left source
        png.write_bytes(original[:-1])
        with self.assertRaises(ValueError):
            inputs.encoded(self.directory, self.expected)
        png.unlink()
        with self.assertRaises(FileNotFoundError):
            inputs.encoded(self.directory, self.expected)
        png.write_bytes(original)
        manifest = self.directory / 'manifest.json'
        manifest.write_text(manifest.read_text().replace('"rom_start": 6', '"rom_start": 7'))
        with self.assertRaisesRegex(ValueError, 'manifest differs'):
            inputs.encoded(self.directory, self.expected)
        for field, value in (('source_origin', 'bottom-left'), ('width', 64),
                             ('format', 'ci4'), ('family', 'tiled-views')):
            foreign = json.loads(json.dumps(self.expected))
            foreign['source_contract'][field] = value
            with self.subTest(field=field), self.assertRaisesRegex(ValueError, 'source contract'):
                inputs.encoded(self.directory, foreign)
        with self.assertRaisesRegex(ValueError, 'reviewed ROM tile'):
            inputs.ensure_inputs(self.directory.with_name('5314'), self.expected, edge_tile(1, 4))


@unittest.skipUnless(ROM.is_file(), 'owned US ROM unavailable')
class TiledEdgeRomTests(unittest.TestCase):
    def test_two_blocks_cover_exactly_the_reviewed_storage(self):
        from scripts import rzip_archive
        rom, _ = rzip_archive.read_rom(ROM)
        selected = inputs.reviewed(ROM.parents[1], rom)
        self.assertEqual([e['source_contract']['runtime_resource_id'] for e, _ in selected],
                         [*range(5315, 5387), *range(5459, 5531)])
        self.assertEqual([e['flat_index'] for e, _ in selected],
                         [*range(5313, 5385), *range(5457, 5529)])
        self.assertEqual((selected[0][0]['rom_start'], selected[71][0]['rom_end'],
                          selected[72][0]['rom_start'], selected[143][0]['rom_end']),
                         (9094856, 9160922, 9262082, 9323927))
        self.assertEqual(sum(e['rom_end'] - e['rom_start'] for e, _ in selected), 127911)
        evidence = [selected[index][0]['source_contract']['consumer']['block_evidence']
                    for index in (0, 72)]
        self.assertEqual([e['row_seam_equal'] for e in evidence], [[4123, 4224], [4218, 4224]])
        self.assertEqual([e['column_seam_equal'] for e in evidence],
                         [[3757, 3840], [3840, 3840]])
        self.assertEqual([e['sibling_equal'] for e in evidence],
                         [[35826, 38912], [42164, 45056]])
        for expected, texture in selected:
            fresh = rzip_pack.encode_rzip_chunk(edges.decode_png(edges.encode_png(texture.payload)))
            self.assertEqual(fresh, rom[expected['rom_start']:expected['rom_end']])


if __name__ == '__main__':
    unittest.main()
