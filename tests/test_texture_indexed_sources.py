import hashlib
import struct
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest import mock

from scripts import texture_assets as t, texture_indexed_sources as sources
from scripts import texture_mip_chain as chain
import rom_fixtures


def grey(level, alpha=1):
    return (level << 11) | (level << 6) | (level << 1) | alpha


def ci8_image(width, height, *, colors=32, filler=0x0842, palette=None):
    """A smooth vertical ramp with a sharp horizontal pattern, stored in TMEM layout."""
    linear = bytes((y * colors // height + (x * 7 // width) * 3) % colors
                   for y in range(height) for x in range(width))
    pixels = t.convert_ci8_row_layout(linear, t.ROW_LAYOUT_TMEM, width, height)
    words = [grey(index % 32) for index in range(colors)] + [filler] * (256 - colors)
    return pixels + struct.pack('>256H', *(palette or words))


def pack_ci4(rows, width, height):
    linear = bytes(row[x] << 4 | row[x + 1] for row in rows for x in range(0, width, 2))
    return t.convert_row_layout(linear, t.ROW_LAYOUT_TMEM, width, height)


def ci4_image(width, height, *, colors=12, filler=0x0842, palette=None):
    rows = [[(y * colors // height + (x * 5 // width) * 5) % colors for x in range(width)]
            for y in range(height)]
    words = [grey(2 * index) for index in range(colors)] + [filler] * (16 - colors)
    return pack_ci4(rows, width, height) + struct.pack('>16H', *(palette or words))


def scrambled(payload):
    """The same indices with the sixteen TLUT words in an unrelated order."""
    words = struct.unpack('>16H', payload[-32:])
    return payload[:-32] + struct.pack('>16H', *(words[slot * 7 % 16] for slot in range(16)))


def mip_chain(*, colors=12, filler=0x0842, mirror_level=None, padding=0, box=False):
    """A 32x64 diagonal ramp and its four reduced levels in the sibling layout.

    The levels come from the SDK generator (texture_mip_chain); box=True
    instead averages each 2x2 block of indices, which fits the box statistic
    but is not a regenerable chain.
    """
    words = [grey(2 * index) for index in range(colors)] + [filler] * (16 - colors)
    grid = [[(x + y) * colors // 95 for x in range(32)] for y in range(64)]
    tlut = struct.pack('>16H', *words)
    generated = None
    if not box:
        generated = chain.generate(pack_ci4(grid, 32, 64), tlut, sources.SDK_CHAIN_LAYOUT)
    planes = []
    for level, (offset, width, height, visible_width, _) in enumerate(sources.MIP_LEVELS):
        if generated is not None:
            grid = [row[:visible_width] for row in chain.unpack_texels(
                generated[offset:offset + width * height // 2], 'ci4', width, height)]
        elif level:
            grid = [[(grid[2 * y][2 * x] + grid[2 * y][2 * x + 1] + grid[2 * y + 1][2 * x]
                      + grid[2 * y + 1][2 * x + 1] + 2) // 4 for x in range(visible_width)]
                    for y in range(height)]
        stored = grid
        if level == mirror_level:
            stored = [row[::-1] for row in grid[::-1]]
        planes.append(pack_ci4([row + [padding] * (width - visible_width) for row in stored],
                               width, height))
    return b''.join(planes) + tlut


class TlutCouplingTests(unittest.TestCase):
    def test_single_filler_ties_indices_to_the_trailing_tlut(self):
        coupling = sources.tlut_coupling(ci8_image(32, 32), 'ci8')
        self.assertEqual(coupling['rule'], 'unused-slots-share-one-filler')
        self.assertEqual((coupling['used_colors'], coupling['unused_slots'], coupling['filler_word']),
                         (32, 224, '0x0842'))
        coupling = sources.tlut_coupling(ci4_image(64, 32), 'ci4')
        self.assertEqual((coupling['rule'], coupling['used_colors'], coupling['unused_slots']),
                         ('unused-slots-share-one-filler', 12, 4))

    def test_two_filler_words_fail_until_the_changed_slot_is_referenced(self):
        payload = bytearray(ci8_image(32, 32))
        struct.pack_into('>H', payload, 1024 + 2 * 200, 0x1234)
        self.assertIsNone(sources.tlut_coupling(bytes(payload), 'ci8'))
        payload[0] = 200
        self.assertIsNotNone(sources.tlut_coupling(bytes(payload), 'ci8'))
        payload = bytearray(ci4_image(64, 32))
        struct.pack_into('>H', payload, 1024 + 2 * 14, 0x1234)
        self.assertIsNone(sources.tlut_coupling(bytes(payload), 'ci4'))

    def test_full_palette_requires_distinct_opaque_used_colors(self):
        pixels = bytes(range(256)) * 4
        distinct = [((i & 31) << 11) | ((i >> 5) << 6) | 1 for i in range(256)]
        opaque = pixels + struct.pack('>256H', *distinct)
        coupling = sources.tlut_coupling(opaque, 'ci8')
        self.assertEqual((coupling['rule'], coupling['used_colors'], coupling['distinct_used_words']),
                         ('full-opaque-palette', 256, 256))
        transparent = bytearray(opaque)
        struct.pack_into('>H', transparent, 1024 + 2 * 9, distinct[9] & ~1)
        self.assertIsNone(sources.tlut_coupling(bytes(transparent), 'ci8'))
        repeated = bytearray(opaque)
        struct.pack_into('>H', repeated, 1024 + 2 * 9, distinct[10])
        self.assertIsNone(sources.tlut_coupling(bytes(repeated), 'ci8'))
        full = ci4_image(64, 32, colors=16)
        self.assertEqual(sources.tlut_coupling(full, 'ci4')['rule'], 'full-opaque-palette')
        transparent = bytearray(full)
        struct.pack_into('>H', transparent, 1024 + 2 * 3, grey(6, 0))
        self.assertIsNone(sources.tlut_coupling(bytes(transparent), 'ci4'))
        # Sixteen used slots that repeat a colour are not a completely used palette.
        repeated = bytearray(full)
        struct.pack_into('>H', repeated, 1024 + 2 * 3, grey(8))
        self.assertIsNone(sources.tlut_coupling(bytes(repeated), 'ci4'))
        # One unused slot is allowed; it need not differ from the used colours.
        fifteen = ci4_image(64, 32, colors=15, filler=grey(0))
        self.assertEqual(sources.tlut_coupling(fifteen, 'ci4')['unused_slots'], 1)

    def test_other_sizes_formats_and_one_colour_images_fail(self):
        for size in (0, 160, 544, 1024, 2048, 2559, 2561, 4096):
            for fmt in ('ci8', 'ci4'):
                self.assertIsNone(sources.tlut_coupling(bytes(size), fmt))
                self.assertIsNone(sources.single_level(bytes(size), fmt))
        self.assertIsNone(sources.tlut_coupling(ci8_image(32, 32), 'ci4'))
        self.assertIsNone(sources.tlut_coupling(ci4_image(64, 32), 'ci8'))
        self.assertIsNone(sources.tlut_coupling(ci8_image(32, 32), 'rgba16'))
        direct = bytes((i * 37 + i // 5) % 251 for i in range(1536))
        self.assertIsNone(sources.tlut_coupling(direct, 'ci8'))
        # A blank plane, or two indices that name one colour, carry no evidence.
        self.assertIsNone(sources.tlut_coupling(bytes(1536), 'ci8'))
        same = bytes([0, 1] * 512) + struct.pack('>256H', *([grey(3)] * 2 + [0] * 254))
        self.assertIsNone(sources.tlut_coupling(same, 'ci8'))
        self.assertIsNone(sources.storage_contract(1, bytes(1024) + ci8_image(32, 32)[1024:],
                                                   'ci8', 32, 32))


class GeometryTests(unittest.TestCase):
    def test_measure_selects_the_stored_geometry_by_the_calibrated_margin(self):
        for fmt, make in (('ci8', ci8_image), ('ci4', ci4_image)):
            for size, geometries in sources.GEOMETRIES[fmt].items():
                for width, height in geometries:
                    if height < 16:
                        continue  # eight-row ramps are too coarse for a synthetic margin
                    payload = make(width, height)
                    with self.subTest(fmt=fmt, size=size, geometry=(width, height)):
                        self.assertEqual(len(payload), size)
                        evidence = sources.geometry_evidence(1, payload, fmt, width, height)
                        self.assertEqual(evidence['rule'], 'calibrated-row-coherence')
                        for other in geometries:
                            if other != (width, height):
                                self.assertIsNone(
                                    sources.geometry_evidence(1, payload, fmt, *other))

    def test_linear_rows_score_worse_than_tmem_rows(self):
        payload = ci8_image(32, 32)
        linear = t.convert_ci8_row_layout(payload[:1024], t.ROW_LAYOUT_TMEM, 32, 32) + payload[1024:]
        self.assertLess(sources.row_difference(payload, 'ci8', 32, 32),
                        sources.row_difference(linear, 'ci8', 32, 32))
        payload = ci4_image(64, 32)
        linear = t.convert_row_layout(payload[:1024], t.ROW_LAYOUT_TMEM, 64, 32) + payload[1024:]
        self.assertLess(sources.row_difference(payload, 'ci4', 64, 32),
                        sources.row_difference(linear, 'ci4', 64, 32))

    def test_unmeasured_geometry_needs_a_review_and_must_still_be_the_smoothest(self):
        noise = bytes((i * 73 + i * i // 11) % 32 for i in range(1024)) + ci8_image(32, 32)[1024:]
        geometries = sources.GEOMETRIES['ci8'][1536]
        for geometry in geometries:
            self.assertIsNone(sources.geometry_evidence(1, noise, 'ci8', *geometry))
        scores = {g: sources.row_difference(noise, 'ci8', *g) for g in geometries}
        best = min(scores, key=scores.get)
        with mock.patch.dict(sources.REVIEWED_GEOMETRY, {1: 'synthetic review'}):
            evidence = sources.geometry_evidence(1, noise, 'ci8', *best)
            self.assertEqual((evidence['rule'], evidence['review']),
                             ('reviewed-image', 'synthetic review'))
            for geometry in geometries:
                if geometry != best:
                    self.assertIsNone(sources.geometry_evidence(1, noise, 'ci8', *geometry))
            # A review entry cannot stand in for measured evidence.
            self.assertIsNone(sources.geometry_evidence(1, ci8_image(32, 32), 'ci8', 32, 32))
        self.assertIsNone(sources.geometry_evidence(1, ci8_image(32, 32), 'ci8', 48, 48))
        with self.assertRaisesRegex(ValueError, 'does not cover'):
            sources.row_difference(ci8_image(32, 32), 'ci8', 32, 64)
        with self.assertRaisesRegex(ValueError, 'does not cover'):
            sources.row_difference(ci4_image(64, 32), 'ci4', 24, 32)

    def test_ci4_margin_is_stricter_than_ci8(self):
        self.assertLess(sources.CALIBRATED_MARGIN['ci4'], sources.CALIBRATED_MARGIN['ci8'])
        self.assertEqual(set(sources.CALIBRATED_MARGIN), set(sources.GEOMETRIES))


class TlutOrderTests(unittest.TestCase):
    def test_permutations_are_fixed_and_complete(self):
        orders = sources.permutations()
        self.assertEqual(len(orders), sources.PERMUTATIONS)
        self.assertEqual(orders, sources.permutations())
        self.assertTrue(all(sorted(order) == list(range(16)) for order in orders))
        self.assertGreater(len(set(orders)), sources.PERMUTATIONS - 2)
        self.assertNotIn(tuple(range(16)), orders)
        self.assertEqual(orders[0], (8, 5, 10, 3, 15, 0, 4, 12, 13, 11, 2, 6, 7, 9, 14, 1))
        # The limit is the 1/100 level of the permutation test.
        self.assertEqual((1 + sources.PERMUTATION_LIMIT) * 100, 1 + sources.PERMUTATIONS)

    def test_stored_order_of_a_single_level_image_beats_permuted_orders(self):
        payload = ci4_image(64, 32, colors=16)
        evidence = sources.single_level_tlut_order(payload, 'ci4', 64, 32)
        self.assertEqual((evidence['rule'], evidence['statistic'], evidence['permutations'],
                          evidence['at_or_below_stored'], evidence['limit']),
                         ('stored-order-beats-permuted-tlut', 'adjacent-texel-difference',
                          sources.PERMUTATIONS, 0, sources.PERMUTATION_LIMIT))
        self.assertLess(evidence['stored'], evidence['smallest_permuted'])
        self.assertIsNone(sources.single_level_tlut_order(scrambled(payload), 'ci4', 64, 32))
        # The scrambled words still pass the coupling rule: only the order test sees them.
        self.assertIsNotNone(sources.tlut_coupling(scrambled(payload), 'ci4'))
        self.assertIsNone(sources.storage_contract(1, scrambled(payload), 'ci4', 64, 32))
        self.assertIsNone(sources.single_level_tlut_order(ci8_image(32, 32), 'ci8', 32, 32))
        self.assertIsNone(sources.single_level_tlut_order(bytes(1024), 'ci4', 64, 32))

    def test_a_palette_of_one_colour_carries_no_order(self):
        payload = ci4_image(64, 32, palette=[grey(5)] * 16)
        # Every permuted order ties with the stored one.
        self.assertIsNone(sources.single_level_tlut_order(payload, 'ci4', 64, 32))

    def test_limit_counts_ties_and_better_orders(self):
        terms = [(0, 1, 1)]
        words = [grey(0), grey(1)] + [grey(31)] * 14
        statistic = lambda palette: sources.neighbour_difference(terms, palette)
        self.assertEqual(statistic(sources.colors(words)), 3)
        # Slots 0 and 1 both land in the fourteen identical words in most orders.
        self.assertIsNone(sources.tlut_order(statistic, words))
        with mock.patch.object(sources, 'PERMUTATION_LIMIT', sources.PERMUTATIONS):
            evidence = sources.tlut_order(statistic, words)
            self.assertEqual(evidence['smallest_permuted'], 0)
            self.assertGreater(evidence['at_or_below_stored'], sources.PERMUTATIONS // 2)

    def test_neighbour_and_box_terms(self):
        self.assertEqual(sources.neighbour_terms([0, 1, 1, 2], 2, 2), [(0, 1, 2), (1, 2, 2)])
        grids = [[[0, 1], [2, 3]], [[5]]]
        self.assertEqual(sources.box_terms(grids), [(5, 0, 1, 2, 3, 1)])
        palette = sources.colors([grey(level) for level in range(16)])
        self.assertEqual(sources.box_difference(sources.box_terms(grids), palette),
                         3 * abs(4 * 5 - 6))
        with self.assertRaisesRegex(ValueError, 'does not halve'):
            sources.box_terms([[[0, 1, 2], [3, 4, 5]], [[0]]])


class MipChainTests(unittest.TestCase):
    def test_box_filtered_levels_with_zero_padding_qualify(self):
        payload = mip_chain()
        self.assertEqual(len(payload), sources.MIP_CHAIN_SIZE)
        evidence = sources.mip_chain_evidence(payload)
        self.assertEqual(evidence['rule'], 'zero-row-padding-and-box-average-levels')
        self.assertEqual(evidence['zero_padding_texels'], 8 * 16 + 12 * 8 + 14 * 4)
        self.assertEqual(len(evidence['reduced_levels']), 4)
        self.assertLess(float(evidence['box_ratio']), float(sources.MIP_MARGIN))
        self.assertEqual(evidence['tlut_coupling']['rule'], 'unused-slots-share-one-filler')
        order = evidence['tlut_order']
        self.assertEqual((order['rule'], order['statistic'], order['at_or_below_stored']),
                         ('stored-order-beats-permuted-tlut', 'reduced-level-box-difference', 0))
        self.assertLess(order['stored'], order['smallest_permuted'])
        contract = sources.storage_contract(1, payload, 'ci4-mip', 32, 64)
        self.assertEqual(contract['storage_evidence']['tlut_order'], order)
        self.assertNotIn('tlut_order', contract['storage_evidence']['mip_chain'])
        self.assertEqual([(level['offset'], level['width'], level['height'], level['bytes'])
                          for level in contract['levels']],
                         [(0, 32, 64, 1024), (1024, 16, 32, 256), (1280, 16, 16, 128),
                          (1408, 16, 8, 64), (1472, 16, 4, 32)])
        self.assertEqual((contract['format'], contract['palette_size'], contract['family']),
                         ('ci4', 32, sources.FAMILY))
        self.assertEqual(contract['storage_evidence']['mip_chain']['rule'], evidence['rule'])
        self.assertTrue(sources.reversible(contract, payload))
        self.assertIn('sdk_regeneration', contract['storage_evidence']['mip_chain'])

    def test_box_statistic_alone_does_not_admit_a_chain(self):
        payload = mip_chain(box=True)
        self.assertNotEqual(payload, mip_chain())
        self.assertIsNotNone(sources.mip_chain_evidence(payload))
        self.assertIsNone(sources.storage_contract(1, payload, 'ci4-mip', 32, 64))

    def test_padding_misplaced_levels_and_other_storage_fail(self):
        self.assertIsNone(sources.mip_chain_evidence(mip_chain(padding=1)))
        one = bytearray(mip_chain())
        one[1280 + 7] = 0x01  # last texel of the first row of the 8-wide level
        self.assertIsNone(sources.mip_chain_evidence(bytes(one)))
        for level in (1, 2):
            self.assertIsNone(sources.mip_chain_evidence(mip_chain(mirror_level=level)))
        self.assertIsNone(sources.mip_chain_evidence(mip_chain()[:-1]))
        self.assertIsNone(sources.mip_chain_evidence(ci8_image(32, 32)))
        self.assertIsNone(sources.mip_chain_evidence(bytes(1536)))
        two_fillers = bytearray(mip_chain())
        struct.pack_into('>H', two_fillers, 1504 + 2 * 15, 0x1234)
        self.assertIsNone(sources.mip_chain_evidence(bytes(two_fillers)))
        self.assertIsNone(sources.storage_contract(1, mip_chain(), 'ci4-mip', 64, 32))
        self.assertIsNone(sources.storage_contract(1, mip_chain(), 'ci4', 32, 64))

    def test_a_fully_used_palette_needs_no_opaque_colours_in_a_chain(self):
        payload = bytearray(mip_chain(colors=16))
        struct.pack_into('>H', payload, 1504, grey(0, 0))
        evidence = sources.mip_chain_evidence(bytes(payload))
        self.assertEqual(evidence['tlut_coupling']['rule'], 'full-palette')
        self.assertEqual(evidence['tlut_coupling']['distinct_used_words'], 16)
        repeated = bytearray(payload)
        struct.pack_into('>H', repeated, 1504 + 2 * 4, grey(10))
        self.assertIsNone(sources.mip_chain_evidence(bytes(repeated)))

    def test_a_fully_used_palette_is_admitted_only_by_the_order_test(self):
        payload = mip_chain(colors=16)
        self.assertEqual(sources.mip_chain_evidence(payload)['tlut_order']['at_or_below_stored'], 0)
        # The full-palette coupling accepts any order of sixteen different
        # words; the order test is what rejects an unrelated one.
        grids, _ = sources.mip_grids(scrambled(payload))
        used = {index for grid in grids for row in grid for index in row}
        self.assertIsNotNone(sources.coupling(used, sources.tlut_words(scrambled(payload), 'ci4'),
                                              opaque_when_full=False))
        terms = sources.box_terms(grids)
        self.assertIsNone(sources.tlut_order(
            lambda palette: sources.box_difference(terms, palette),
            sources.tlut_words(scrambled(payload), 'ci4')))
        self.assertIsNone(sources.mip_chain_evidence(scrambled(payload)))
        with mock.patch.object(sources, 'tlut_order', return_value=None):
            self.assertIsNone(sources.mip_chain_evidence(payload))
            self.assertIsNone(sources.storage_contract(1, payload, 'ci4-mip', 32, 64))


class StorageContractTests(unittest.TestCase):
    def test_contract_covers_and_inverts_the_complete_payload(self):
        for fmt, make, width, height, entries in (('ci8', ci8_image, 32, 32, 256),
                                                  ('ci8', ci8_image, 16, 16, 256),
                                                  ('ci8', ci8_image, 64, 64, 256),
                                                  ('ci4', ci4_image, 64, 32, 16),
                                                  ('ci4', ci4_image, 32, 64, 16)):
            payload = make(width, height)
            contract = sources.storage_contract(1, payload, fmt, width, height)
            with self.subTest(fmt=fmt, geometry=(width, height)):
                self.assertEqual((contract['format'], contract['width'], contract['height'],
                                  contract['row_layout'], contract['source_origin'],
                                  contract['family']),
                                 (fmt, width, height, t.ROW_LAYOUT_TMEM, 'bottom-left',
                                  'indexed-source-image'))
                evidence = contract['storage_evidence']
                self.assertEqual((evidence['pixel_bytes'], evidence['tlut_offset'],
                                  evidence['tlut_entries']),
                                 (len(payload) - 2 * entries, len(payload) - 2 * entries, entries))
                self.assertIn('0x200' if fmt == 'ci8' else '0x20', evidence['tlut_rule'])
                self.assertIn('no-recovered-consumer', evidence['scope'])
                self.assertEqual('tlut_order' in evidence, fmt == 'ci4')
                self.assertTrue(sources.reversible(contract, payload))

    def test_every_missing_piece_of_evidence_fails_closed(self):
        payload = ci8_image(32, 32)
        self.assertIsNone(sources.storage_contract(1, payload, 'ci8', 64, 16))
        self.assertIsNone(sources.storage_contract(1, payload, 'ci8', 16, 16))
        self.assertIsNone(sources.storage_contract(1, payload, 'ci4', 32, 32))
        self.assertIsNone(sources.storage_contract(1, payload, 'ia8', 32, 32))
        self.assertIsNone(sources.storage_contract(1, payload[:-1], 'ci8', 32, 32))
        broken = bytearray(payload)
        struct.pack_into('>H', broken, 1024 + 2 * 100, 0x1235)
        self.assertIsNone(sources.storage_contract(1, bytes(broken), 'ci8', 32, 32))
        with mock.patch.object(sources, 'reversible', return_value=False):
            self.assertIsNone(sources.storage_contract(1, payload, 'ci8', 32, 32))
            self.assertIsNone(sources.storage_contract(1, mip_chain(), 'ci4-mip', 32, 64))
        with mock.patch.object(sources, 'single_level_tlut_order', return_value=None):
            self.assertIsNotNone(sources.storage_contract(1, payload, 'ci8', 32, 32))
            self.assertIsNone(sources.storage_contract(1, ci4_image(64, 32), 'ci4', 64, 32))
        # 160-byte payloads (CI4 16x16) are not a listed size.
        self.assertIsNone(sources.storage_contract(1, ci4_image(16, 16), 'ci4', 16, 16))

    def test_reversible_rejects_png_incompatible_palettes_and_gaps(self):
        contract = sources.storage_contract(1, mip_chain(), 'ci4-mip', 32, 64)
        shifted = dict(contract, levels=[dict(level, offset=level['offset'] + 8 * bool(level['level']))
                                         for level in contract['levels']])
        self.assertFalse(sources.reversible(shifted, mip_chain()))
        self.assertFalse(sources.reversible({'format': 'ci8', 'width': 32, 'height': 16},
                                            ci8_image(32, 32)))


class ReviewedTableTests(unittest.TestCase):
    def test_table_is_unique_and_evidence_tables_agree(self):
        table = sources.image_table()
        self.assertEqual(len(table), 97)
        self.assertEqual(sum(len(resources) for _, resources in sources.IMAGES), 85)
        self.assertEqual(len(sources.MIP_CHAINS), 12)
        # 380, 1265 and 7664 are GNU gzip streams that the pinned GNU gzip 1.12
        # reproduced (round 44); 3352 (160 bytes) fails the CI4 TLUT order test.
        self.assertFalse({3352} & set(table))
        self.assertEqual(set(sources.GEOMETRIES['ci4']), {1056})
        bits = {'ci8': 8, 'ci4': 4}
        for (fmt, width, height), resources in sources.IMAGES:
            self.assertEqual(list(resources), sorted(resources))
            size = width * height * bits[fmt] // 8 + 2 * sources.TLUT_ENTRIES[fmt]
            self.assertIn((width, height), sources.GEOMETRIES[fmt][size])
        self.assertEqual(list(sources.MIP_CHAINS), sorted(sources.MIP_CHAINS))
        self.assertTrue(all(table[resource] == ('ci4-mip', 32, 64) for resource in sources.MIP_CHAINS))
        self.assertEqual(sorted(sources.REVIEWED_GEOMETRY), [2880, 2898])
        self.assertEqual(sources.DUPLICATES, {1043: 3963, 1635: 1636})
        self.assertTrue(all(table[r] == ('ci8', 32, 32) for r in sources.DUPLICATES))

    def test_level_table_is_contiguous_and_ends_at_the_tlut(self):
        cursor = 0
        for offset, width, height, visible_width, visible_height in sources.MIP_LEVELS:
            self.assertEqual(offset, cursor)
            self.assertEqual((width % 16, visible_height), (0, height))
            self.assertLessEqual(visible_width, width)
            cursor += width * height // 2
        self.assertEqual(cursor + 2 * sources.TLUT_ENTRIES['ci4'], sources.MIP_CHAIN_SIZE)

    def test_conflicting_tables_are_rejected(self):
        with mock.patch.object(sources, 'IMAGES', ((('ci8', 32, 32), (5,)), (('ci8', 64, 16), (5,)))), \
                mock.patch.object(sources, 'REVIEWED_GEOMETRY', {}), \
                mock.patch.object(sources, 'DUPLICATES', {}):
            with self.assertRaisesRegex(ValueError, 'listed twice'):
                sources.image_table()
        with mock.patch.object(sources, 'IMAGES', ((('ci8', 32, 32), (379,)),)), \
                mock.patch.object(sources, 'REVIEWED_GEOMETRY', {}), \
                mock.patch.object(sources, 'DUPLICATES', {}):
            with self.assertRaisesRegex(ValueError, 'listed twice'):
                sources.image_table()  # 379 is also a mip-chain row
        for images, reviewed, duplicates in (
                (((('ci8', 64, 16), (1043,)),), {}, {1043: 3963}),      # duplicate geometry differs
                (((('ci8', 32, 32), (5,)),), {6: 'x'}, {}),               # review of an unlisted row
                (((('ci8', 32, 32), (5, 3963)),), {}, {5: 3963}),         # duplicate target is listed
                (((('ci8', 32, 32), (5,)),), {379: 'x'}, {})):            # review of a mip chain
            with mock.patch.object(sources, 'IMAGES', images), \
                    mock.patch.object(sources, 'REVIEWED_GEOMETRY', reviewed), \
                    mock.patch.object(sources, 'DUPLICATES', duplicates):
                with self.assertRaisesRegex(ValueError, 'tables disagree'):
                    sources.image_table()


class LoadTests(unittest.TestCase):
    def load(self, entries, *, excluded=(), duplicates=None):
        code = bytes(range(256)) * 4
        rom = b'synthetic ROM'
        layout = {'normalized_sha1': [hashlib.sha1(rom).hexdigest()], 'game_start': 0,
                  'game_end': 0, 'game_vram': 0x15000000, 'game_data_vram': 0x80000000}
        with mock.patch.object(sources.h, 'resolve_rom', return_value=(None, layout)), \
                mock.patch.object(sources.h, 'parse_game_archive',
                                  return_value=SimpleNamespace(code=code, data=b'')), \
                mock.patch.object(sources, 'RESOLVER',
                                  (0x15000000, 64, hashlib.sha1(code[:64]).hexdigest())), \
                mock.patch.object(sources, 'TLUT_RULE', {0x15000004: 0x04050607}), \
                mock.patch.object(sources, 'IMAGES', ((('ci8', 32, 32), (7, 41, 42)),
                                                      (('ci8', 64, 16), (9,)),
                                                      (('ci4', 64, 32), (11,)))), \
                mock.patch.object(sources, 'MIP_CHAINS', (12, 13)), \
                mock.patch.object(sources, 'REVIEWED_GEOMETRY', {}), \
                mock.patch.object(sources, 'DUPLICATES', duplicates or {}), \
                mock.patch.object(sources, 'DUPLICATE_CONTRACT', ('ci8', 32, 32)):
            return sources.load(Path('/synthetic'), rom, entries, excluded)

    def test_admits_every_listed_row_and_nothing_else(self):
        entry = lambda index, data: SimpleNamespace(index=index, data=data)
        entries = (entry(7, ci8_image(32, 32)), entry(9, ci8_image(64, 16)),
                   entry(41, ci8_image(32, 32)), entry(42, ci8_image(32, 32, colors=20)),
                   entry(50, ci8_image(32, 32)), entry(11, ci4_image(64, 32)),
                   entry(12, mip_chain()), entry(13, mip_chain(colors=16)))
        result = self.load(entries)
        self.assertEqual(sorted(result), [7, 9, 11, 12, 13, 41, 42])  # 50 is not listed
        self.assertEqual(result[11]['format'], 'ci4')
        self.assertIn('tlut_order', result[11]['storage_evidence'])
        self.assertIn('levels', result[12])
        self.assertNotIn('levels', result[7])
        self.assertEqual(sorted(self.load(entries, excluded=(7, 12))), [9, 11, 13, 41, 42])

    def test_a_listed_row_that_fails_its_contract_stops_the_load(self):
        entry = lambda index, data: SimpleNamespace(index=index, data=data)
        good = {7: ci8_image(32, 32), 9: ci8_image(64, 16), 41: ci8_image(32, 32),
                42: ci8_image(32, 32), 11: ci4_image(64, 32), 12: mip_chain(), 13: mip_chain()}
        for resource, payload in ((9, ci8_image(32, 32)),          # another geometry
                                  (42, bytes(1536)),                # blank plane
                                  (11, scrambled(ci4_image(64, 32, colors=16))),  # unrelated TLUT order
                                  (11, ci8_image(32, 32)),          # another size
                                  (13, mip_chain(padding=3)),       # non-zero row padding
                                  (12, scrambled(mip_chain(colors=16)))):
            entries = tuple(entry(index, payload if index == resource else data)
                            for index, data in good.items())
            with self.subTest(resource=resource):
                with self.assertRaisesRegex(ValueError,
                                            f'failed its storage contract: {resource}$'):
                    self.load(entries)
                # A consumer-derived contract for the same resource takes precedence.
                self.assertNotIn(resource, self.load(entries, excluded=(resource,)))
        missing = tuple(entry(index, data) for index, data in good.items() if index != 41)
        with self.assertRaisesRegex(ValueError, 'is missing: 41$'):
            self.load(missing)
        self.assertNotIn(41, self.load(missing, excluded=(41,)))

    def test_duplicate_evidence_requires_identical_bytes(self):
        entry = lambda index, data: SimpleNamespace(index=index, data=data)
        others = (entry(9, ci8_image(64, 16)), entry(41, ci8_image(32, 32)),
                  entry(42, ci8_image(32, 32)), entry(11, ci4_image(64, 32)),
                  entry(12, mip_chain()), entry(13, mip_chain()))
        same = (entry(7, ci8_image(32, 32)), entry(100, ci8_image(32, 32))) + others
        result = self.load(same, duplicates={7: 100})
        self.assertEqual(result[7]['storage_evidence']['byte_identical_resource'], 100)
        changed = (same[0], entry(100, ci8_image(32, 32, filler=0x0844))) + others
        with self.assertRaisesRegex(ValueError, 'duplicate changed'):
            self.load(changed, duplicates={7: 100})

    def test_reference_and_resolver_guards(self):
        code = bytes(range(256))
        with mock.patch.object(sources, 'RESOLVER',
                               (0x15000000, 64, hashlib.sha1(code[:64]).hexdigest())), \
                mock.patch.object(sources, 'TLUT_RULE', {0x15000008: 0x08090A0B}):
            sources.verified_resolver(code, 0x15000000)
            for offset in (0, 9, 63):
                changed = bytearray(code)
                changed[offset] ^= 1
                with self.assertRaisesRegex(ValueError, 'resolver changed'):
                    sources.verified_resolver(bytes(changed), 0x15000000)
            with mock.patch.object(sources, 'TLUT_RULE', {0x15000008: 0x08090A0C}):
                with self.assertRaisesRegex(ValueError, 'palette rule changed'):
                    sources.verified_resolver(code, 0x15000000)
        layout = {'normalized_sha1': ['0' * 40]}
        with mock.patch.object(sources.h, 'resolve_rom', return_value=(None, layout)):
            with self.assertRaisesRegex(ValueError, 'reference ROM changed'):
                sources.load(Path('/synthetic'), b'other', ())

    def test_both_palette_modes_are_authenticated(self):
        words = set(sources.TLUT_RULE.values())
        self.assertIn(0x25C2FE00, words)  # addiu v0, t6, -0x200
        self.assertIn(0x25C2FFE0, words)  # addiu v0, t6, -0x20
        self.assertEqual(len(sources.TLUT_RULE), 12)


ROOT = Path(__file__).resolve().parents[1]
ROM = ROOT / 'roms/baserom.us.z64'


@unittest.skipUnless(ROM.is_file(), 'US reference ROM is not available')
class RomTests(unittest.TestCase):
    def test_every_reviewed_row_meets_its_contract_and_reproduces_its_zlib_stream(self):
        from scripts import rzip_archive, rzip_pack
        rom, _ = rzip_archive.read_rom(ROM)
        layout, entries, _ = rom_fixtures.runtime_context(ROM, rom)
        contracts = sources.load(ROOT, rom, entries)
        self.assertEqual(sorted(contracts), sorted(sources.image_table()))
        by_id = {entry.index: entry for entry in entries}
        zlib_bytes = 0
        for resource in sorted(set(contracts) - {380, 1265, 7664}):
            entry = by_id[resource]
            stored = rom[layout['flat_assets_start'] + entry.start:
                         layout['flat_assets_start'] + entry.end]
            # Every other listed row is a zlib level 9 stream.
            self.assertEqual(rzip_pack.encode_rzip_chunk(entry.data), stored, resource)
            zlib_bytes += len(stored)
        self.assertEqual((len(contracts), zlib_bytes), (97, 61780))
        for resource in (380, 1265, 7664):
            entry = by_id[resource]
            stored = rom[layout['flat_assets_start'] + entry.start:
                         layout['flat_assets_start'] + entry.end]
            self.assertNotEqual(rzip_pack.encode_rzip_chunk(entry.data), stored, resource)
        self.assertEqual(contracts[1043]['storage_evidence']['byte_identical_resource'], 3963)
        self.assertEqual(contracts[2880]['storage_evidence']['geometry']['rule'], 'reviewed-image')
        order = {resource: contract['storage_evidence']['tlut_order']['at_or_below_stored']
                 for resource, contract in contracts.items()
                 if contract['format'] == 'ci4'}
        self.assertEqual(sorted(order), [379, 380, 515, 517, 1265, 1655, 2392, 3360, 3937, 4131,
                                         4524, 4691, 4806, 7205, 7664])
        # 2392 has a near-monochrome palette: four permuted orders do as well.
        self.assertEqual({resource: count for resource, count in order.items() if count},
                         {2392: 4})
        self.assertFalse(any('tlut_order' in contract['storage_evidence']
                             for contract in contracts.values() if contract['format'] == 'ci8'))
        self.assertEqual({contracts[r]['storage_evidence']['tlut_coupling']['rule']
                          for r in (515, 517, 1655)}, {'full-opaque-palette'})
        self.assertEqual(sources.load(ROOT, rom, entries, excluded_ids=set(contracts)), {})


if __name__ == '__main__':
    unittest.main()
