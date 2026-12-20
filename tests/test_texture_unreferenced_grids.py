"""Unreferenced grid artwork: every byte comes from a tile position in a source image."""
import hashlib
from pathlib import Path
import unittest
from unittest.mock import patch

try:
    from scripts import (rzip_pack, texture_build, texture_catalog,
                         texture_unreferenced_grids as grids)
except ImportError:
    import rzip_pack
    import texture_build
    import texture_catalog
    import texture_unreferenced_grids as grids

ROOT = next((p for p in Path(__file__).resolve().parents if (p / 'roms').is_dir()), None)
ROM = ROOT / 'roms/baserom.us.z64' if ROOT else None


def tile(seed, alpha=255):
    """Asymmetric linear RGBA rows, then the stored TMEM row layout."""
    pixels = bytes(channel for y in range(32) for x in range(32)
                   for channel in ((x * 7 + seed) % 256, (y * 11 + seed * 3) % 256,
                                   (x + y * 3 + seed) % 256, alpha))
    return grids.rgba_to_tile(pixels), pixels


def smooth_tiles(columns, rows, order='column-major'):
    """One continuous gradient cut into tiles, so true neighbours share edges."""
    width, height = columns * 32, rows * 32
    image = bytes(channel for y in range(height) for x in range(width)
                  for channel in (x * 255 // (width - 1), y * 255 // (height - 1),
                                  (x * 3 + y * 5) % 256, 255))
    column_major = grids.split(width, height, image, columns, rows)
    if order == 'column-major':
        return column_major
    return [column_major[(k % columns) * rows + k // columns] for k in range(columns * rows)]


def descriptor(source, fmt=0, size=3, width=32, height=32):
    return dict(source=source, count=1, flags=0, width=width, height=height,
                format=fmt, size=size, address='0x0', sha1='0')


class GridCodecTests(unittest.TestCase):
    def test_tiles_advance_down_a_column_before_the_next_column(self):
        self.assertEqual([grids.tile_position(k, 4, 4) for k in (0, 1, 3, 4, 15)],
                         [(0, 0), (0, 1), (0, 3), (1, 0), (3, 3)])
        self.assertEqual([grids.tile_position(k, 8, 3) for k in (2, 3, 23)],
                         [(0, 2), (1, 0), (7, 2)])
        for ordinal, columns, rows in ((-1, 4, 4), (16, 4, 4), (0, 0, 4), (0, 4, 0)):
            with self.assertRaises(ValueError):
                grids.tile_position(ordinal, columns, rows)

    def test_odd_rows_use_the_rgba32_tmem_word_swap(self):
        stored, pixels = tile(5)
        self.assertEqual(stored[:128], pixels[:128])
        # Row 1: the two 8-byte halves of every 16-byte group are exchanged.
        self.assertEqual(stored[128:136], pixels[136:144])
        self.assertEqual(stored[136:144], pixels[128:136])
        self.assertEqual(grids.tile_to_rgba(stored), pixels)
        for size in (4095, 4097, 1024):
            with self.assertRaisesRegex(ValueError, 'exactly 4096'):
                grids.tile_to_rgba(bytes(size))
            with self.assertRaisesRegex(ValueError, 'exactly 4096'):
                grids.rgba_to_tile(bytes(size))

    def test_compose_places_each_tile_once_and_split_inverts_it(self):
        stored = [tile(seed)[0] for seed in range(6)]
        width, height, image = grids.compose(stored, 3, 2)
        self.assertEqual((width, height), (96, 64))
        # Ordinal 1 is directly below ordinal 0; ordinal 2 starts column 1.
        self.assertEqual(image[32 * width * 4:32 * width * 4 + 128], tile(1)[1][:128])
        self.assertEqual(image[32 * 4:32 * 4 + 128], tile(2)[1][:128])
        self.assertEqual(grids.split(width, height, image, 3, 2), stored)
        self.assertNotEqual(grids.split(width, height, image, 3, 2),
                            grids.split(height, width, image, 2, 3))
        for payloads, columns, rows in ((stored[:5], 3, 2), (stored, 2, 2), (stored, 0, 6)):
            with self.assertRaisesRegex(ValueError, 'columns and rows'):
                grids.compose(payloads, columns, rows)
        with self.assertRaisesRegex(ValueError, 'columns and rows'):
            grids.split(width, height, image[:-4], 3, 2)

    def test_png_round_trip_is_exact_and_keeps_colour_under_zero_alpha(self):
        stored = [tile(seed, alpha=0 if seed % 2 else 255)[0] for seed in range(4)]
        png = grids.encode_png(stored, 2, 2)
        self.assertEqual(grids.decode_png(png, 2, 2), stored)
        with self.assertRaises(ValueError):
            grids.decode_png(png, 4, 1)
        with self.assertRaises(ValueError):
            grids.decode_png(b'not a png', 2, 2)

    def test_seams_confirm_the_true_arrangement_and_reject_others(self):
        stored = smooth_tiles(4, 3)
        by_id = {100 + k: payload for k, payload in enumerate(stored)}
        true = grids.seam_report(by_id, ('g', 'G', 100, 4, 3))
        self.assertEqual((true['confirmed'], true['undecided'], true['exceptions']), (17, 0, []))
        wrong = grids.seam_report(by_id, ('g', 'G', 100, 3, 4))
        self.assertGreater(len(wrong['exceptions']), wrong['confirmed'])
        row_major = grids.seam_report(by_id, ('g', 'G', 100, 4, 3), 'row-major')
        self.assertTrue(row_major['exceptions'])
        self.assertLess(grids.layout_cost([grids.tile_to_rgba(p) for p in stored], 4, 3)[0],
                        grids.layout_cost([grids.tile_to_rgba(p) for p in stored], 3, 4)[0])
        with self.assertRaises(ValueError):
            grids.seam_report(by_id, ('g', 'G', 100, 4, 3), 'diagonal')

    def test_transparent_edges_are_undecided_not_confirmed(self):
        by_id = {100 + k: bytes(4096) for k in range(4)}
        report = grids.seam_report(by_id, ('g', 'G', 100, 2, 2))
        self.assertEqual((report['confirmed'], report['undecided'], report['exceptions']), (0, 4, []))

    def test_tmem_reading_is_smoother_than_linear_for_a_real_gradient(self):
        stored = smooth_tiles(2, 2)[0]
        self.assertLess(grids.row_layout_cost(stored, grids.ROW_LAYOUT),
                        grids.row_layout_cost(stored, 'linear'))


class GridContractTests(unittest.TestCase):
    def records(self, **changes):
        records = {grids.PRECEDING_GRID[0]: descriptor(2412),
                   grids.FOLLOWING_GRID[0]: descriptor(2482, fmt=4, size=1),
                   grids.SIBLING_GRID[0]: descriptor(2506)}
        for address, change in changes.items():
            records[getattr(grids, address)[0]].update(change)
        return records

    def context(self, records=None, code=b'loader bytes'):
        consumers = ((0x1000, len(b'loader bytes'), hashlib.sha1(b'loader bytes').hexdigest()),)
        with patch.object(grids, 'CONSUMERS', consumers), \
                patch.object(grids.texture_cpu_grids, 'verified_descriptors',
                             return_value=(records or self.records(), ())):
            return grids.verified_context(code, 0x1000, b'', 0, b'')

    def test_block_is_exactly_the_gap_between_the_two_proven_grids(self):
        context = self.context()
        self.assertEqual(context['preceding']['source'] + 5 * 6, grids.RESOURCE_IDS[0])
        self.assertEqual(context['following']['source'], grids.RESOURCE_IDS[-1] + 1)
        self.assertEqual(len(grids.RESOURCE_IDS), 40)
        self.assertEqual([grids.grid_resources(g)[0] for g in grids.GRIDS], [2442, 2458])

    def test_changed_loader_neighbour_format_or_gap_fails_closed(self):
        with self.assertRaisesRegex(ValueError, 'loader changed'):
            self.context(code=b'loader bytez')
        for name, change, message in (
                ('PRECEDING_GRID', {'source': 2411}, 'gap'),
                ('FOLLOWING_GRID', {'source': 2483}, 'gap'),
                ('PRECEDING_GRID', {'size': 2}, 'format'),
                ('PRECEDING_GRID', {'width': 64}, 'format'),
                ('SIBLING_GRID', {'format': 4}, 'format'),
                ('FOLLOWING_GRID', {'height': 16}, 'format')):
            with self.subTest(name=name, change=change), self.assertRaisesRegex(ValueError, message):
                self.context(self.records(**{name: change}))
        with patch.object(grids, 'GRIDS', grids.GRIDS[:1]), \
                self.assertRaisesRegex(ValueError, 'gap'):
            self.context()

    def test_contracts_cover_whole_payloads_and_record_no_runtime_claim(self):
        payloads = {r: tile(r % 251)[0] for r in grids.RESOURCE_IDS}
        result = grids.contracts(self.context(), payloads, excluded={2443})
        self.assertEqual(sorted(result), [r for r in grids.RESOURCE_IDS if r != 2443])
        contract = result[2461]
        self.assertEqual({k: contract[k] for k in ('format', 'width', 'height', 'row_layout',
                                                    'source_origin', 'family')},
                         {'format': 'rgba32', 'width': 32, 'height': 32,
                          'row_layout': 'tmem-odd-row-32bit-swap', 'source_origin': 'top-left',
                          'family': 'unreferenced-grid-artwork'})
        self.assertEqual((contract['consumer']['grid'], contract['consumer']['column'],
                          contract['consumer']['row']), ('conker-64-logo', 1, 0))
        self.assertIn('no-runtime-consumer', contract['consumer']['scope'])
        self.assertEqual(texture_build.source_png(
            texture_build.source_png(payloads[2461], {'source_contract': contract,
                                                      'row_layout': contract['row_layout']}),
            {'source_contract': contract, 'row_layout': contract['row_layout']}, decode=True),
            payloads[2461])

    def test_missing_or_wrong_sized_resources_are_refused(self):
        payloads = {r: bytes(4096) for r in grids.RESOURCE_IDS}
        with self.assertRaisesRegex(ValueError, 'missing runtime resource 2450'):
            grids.contracts(self.context(), {r: p for r, p in payloads.items() if r != 2450})
        with self.assertRaisesRegex(ValueError, 'not exactly 4096'):
            grids.contracts(self.context(), {**payloads, 2470: bytes(1024)})


ROM_START, ROM_END = 0x539850, 0x54BC1E
# Stored with GNU gzip 1.12 -9 (config/texture_encoders.us.json); the rest use zlib.
GZIP_RESOURCES = (2454, 2459, 2464, 2467)


@unittest.skipUnless(ROM is not None and ROM.is_file(), 'US ROM is not available')
class GridRomTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = ROM.read_bytes()
        cls.layout, cls.entries, _ = texture_catalog.runtime_context(ROM, cls.rom)
        cls.payloads = {e.index: e.data for e in cls.entries if e.index in grids.RESOURCE_IDS}

    def test_catalog_contracts_cover_the_reviewed_rom_span(self):
        result = grids.load(ROOT, self.rom, self.entries)
        self.assertEqual(sorted(result), list(grids.RESOURCE_IDS))
        by_id = {e.index: e for e in self.entries}
        flat = self.layout['flat_assets_start']
        self.assertEqual(flat + by_id[2442].start, ROM_START)
        self.assertEqual(flat + by_id[2481].end, ROM_END)
        self.assertEqual(sum(by_id[r].end - by_id[r].start for r in grids.RESOURCE_IDS), 74702)

    def test_measured_seams_confirm_both_arrangements(self):
        portrait, logo = (grids.seam_report(self.payloads, grid) for grid in grids.GRIDS)
        self.assertEqual((portrait['confirmed'], portrait['undecided'],
                          len(portrait['exceptions'])), (23, 0, 1))
        self.assertEqual((logo['confirmed'], logo['undecided'], len(logo['exceptions'])), (26, 8, 3))
        single = grids.seam_report(self.payloads, ('x', 'x', 2442, 5, 8))
        self.assertGreater(len(single['exceptions']), 10)
        self.assertTrue(all(grids.row_layout_cost(p, grids.ROW_LAYOUT)
                            <= grids.row_layout_cost(p, 'linear') for p in self.payloads.values()))

    def test_zlib_tiles_reproduce_their_stored_entries(self):
        by_id = {e.index: e for e in self.entries}
        flat = self.layout['flat_assets_start']
        for resource in grids.RESOURCE_IDS:
            if resource not in GZIP_RESOURCES:
                entry = by_id[resource]
                self.assertEqual(rzip_pack.encode_rzip_chunk(entry.data),
                                 self.rom[flat + entry.start:flat + entry.end], resource)


if __name__ == '__main__':
    unittest.main()
