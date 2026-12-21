import hashlib
import itertools
import struct
import unittest
from fractions import Fraction
from pathlib import Path
from types import SimpleNamespace
from unittest import mock

from scripts import texture_assets as t, texture_ci8_sources as sources


def grey(level, alpha=1):
    return (level << 11) | (level << 6) | (level << 1) | alpha


def image(width, height, *, colors=32, filler=0x0842, palette=None):
    """A smooth vertical ramp with a sharp horizontal pattern, stored in TMEM layout."""
    linear = bytes((y * colors // height + (x * 7 // width) * 3) % colors
                   for y in range(height) for x in range(width))
    pixels = t.convert_ci8_row_layout(linear, t.ROW_LAYOUT_TMEM, width, height)
    words = [grey(index % 32) for index in range(colors)] + [filler] * (256 - colors)
    if palette is not None:
        words = palette
    return pixels + struct.pack('>256H', *words)


def full_palette_image(order=lambda index: index):
    """32x64 image using all 256 indices; neighbouring indices hold close colours."""
    linear = bytes(y * 4 + x // 8 for y in range(64) for x in range(32))
    pixels = t.convert_ci8_row_layout(linear, t.ROW_LAYOUT_TMEM, 32, 64)
    words = [((i // 8) << 11) | ((i // 8) << 6) | ((i % 8) << 3) | 1 for i in range(256)]
    return pixels + struct.pack('>256H', *(words[order(i)] for i in range(256)))


def silhouette(indices=(0, 1, 2, 3)):
    """A transparent ground with a near-black shape in three interchangeable colours."""
    ground, *shape = indices
    linear = bytes(shape[(x * 5 + y * 3) % 3] if 12 <= x < 20 and 8 <= y < 56 else ground
                   for y in range(64) for x in range(32))
    pixels = t.convert_ci8_row_layout(linear, t.ROW_LAYOUT_TMEM, 32, 64)
    words = [0] * 256
    for index, word in zip(indices, (0x0000, 0x0801, 0x0841, 0x0001)):
        words[index] = word
    return pixels + struct.pack('>256H', *words)


def constant_tail_rgba16():
    """A 32x40 RGBA16 sprite, not CI8: one sprite row and seven transparent rows end it.

    Read as CI8, the last 0x200 bytes are a "TLUT" whose slots 0..31 hold
    sprite colours and whose other slots hold transparent black. Every unused
    slot then holds one word, so the filler rule accepts the payload.
    """
    def word(x, y):
        return ((y * 4 // 32) << 11) | (((x + y) % 32) << 6) | (x << 1) | 1
    body = [word(x, y) for y in range(32) for x in range(32)]
    tail = [word(x, 31) for x in range(32)] + [0x0001] * 224
    return struct.pack('>1280H', *(body + tail))


class TlutCouplingTests(unittest.TestCase):
    def test_single_filler_ties_indices_to_the_trailing_tlut(self):
        payload = image(32, 64)
        coupling = sources.tlut_coupling(payload)
        self.assertEqual(coupling['rule'], 'unused-slots-share-one-filler')
        self.assertEqual((coupling['used_colors'], coupling['unused_slots'], coupling['filler_word']),
                         (32, 224, '0x0842'))

    def test_two_filler_words_or_a_referenced_filler_boundary_fail(self):
        payload = bytearray(image(32, 64))
        struct.pack_into('>H', payload, 2048 + 2 * 200, 0x1234)
        self.assertIsNone(sources.tlut_coupling(bytes(payload)))
        # Using the changed slot makes it a colour, and the rest share one word again.
        payload[0] = 200
        self.assertIsNotNone(sources.tlut_coupling(bytes(payload)))

    def test_full_palette_requires_opaque_used_colors(self):
        pixels = bytes(range(256)) * 8
        opaque = pixels + struct.pack('>256H', *(grey(i % 32) for i in range(256)))
        self.assertEqual(sources.tlut_coupling(opaque)['rule'], 'full-opaque-palette')
        transparent = bytearray(opaque)
        struct.pack_into('>H', transparent, 2048 + 2 * 9, grey(9, 0))
        self.assertIsNone(sources.tlut_coupling(bytes(transparent)))

    def test_other_sizes_and_direct_color_data_fail(self):
        for size in (0, 1056, 2048, 2559, 2561, 4096):
            self.assertIsNone(sources.tlut_coupling(bytes(size)))
            self.assertIsNone(sources.planes(bytes(size)))
        direct = bytes((i * 37 + i // 5) % 251 for i in range(2560))
        self.assertIsNone(sources.tlut_coupling(direct))
        # A blank plane satisfies every rule vacuously and must not qualify.
        self.assertIsNone(sources.tlut_coupling(bytes(2560)))
        flat = bytes(2048) + image(32, 64)[2048:]
        self.assertIsNone(sources.storage_contract(1, flat, 32, 64))
        with mock.patch.object(sources, 'tlut_coupling', return_value={'rule': 'x'}):
            self.assertIsNone(sources.geometry_evidence(1, flat, 32, 64))
            self.assertIsNone(sources.storage_contract(1, flat, 32, 64))


class GeometryTests(unittest.TestCase):
    def test_measure_selects_the_stored_geometry_by_the_calibrated_margin(self):
        for size, geometries in sources.GEOMETRIES.items():
            for width, height in geometries:
                if height < 16:
                    continue  # eight-row ramps are too coarse for a synthetic margin
                payload = image(width, height)
                with self.subTest(size=size, geometry=(width, height)):
                    self.assertEqual(len(payload), size)
                    evidence = sources.geometry_evidence(1, payload, width, height)
                    self.assertEqual(evidence['rule'], 'calibrated-row-coherence')
                    for other in geometries:
                        if other != (width, height):
                            self.assertIsNone(sources.geometry_evidence(1, payload, *other))

    def test_linear_rows_score_worse_than_tmem_rows(self):
        payload = image(64, 32)
        linear = t.convert_ci8_row_layout(payload[:2048], t.ROW_LAYOUT_TMEM, 64, 32) + payload[2048:]
        self.assertLess(sources.row_difference(payload, 64, 32),
                        sources.row_difference(linear, 64, 32))

    def test_unmeasured_geometry_needs_an_explicit_review_and_beats_its_transpose(self):
        noise = bytes((i * 73 + i * i // 11) % 32 for i in range(2048)) + image(32, 64)[2048:]
        self.assertIsNone(sources.geometry_evidence(1, noise, 32, 64))
        self.assertIsNone(sources.geometry_evidence(1, noise, 64, 32))
        scores = {g: sources.row_difference(noise, *g) for g in ((32, 64), (64, 32))}
        better = min(scores, key=scores.get)
        with mock.patch.dict(sources.REVIEWED_GEOMETRY, {1: (better, 'synthetic review')}):
            self.assertEqual(sources.geometry_evidence(1, noise, *better)['rule'], 'reviewed-image')
            self.assertIsNone(sources.geometry_evidence(1, noise, better[1], better[0]))
            # A review entry cannot stand in for measured evidence.
            self.assertIsNone(sources.geometry_evidence(1, image(32, 64), 32, 64))
        # A review that prefers the less smooth of the pair is rejected.
        with mock.patch.dict(sources.REVIEWED_GEOMETRY, {1: ((better[1], better[0]), 'x')}):
            self.assertIsNone(sources.geometry_evidence(1, noise, better[1], better[0]))
        self.assertIsNone(sources.geometry_evidence(1, image(32, 64), 48, 48))

    def test_a_geometry_review_is_bound_to_the_reviewed_width_and_height(self):
        # The pattern nearly repeats every 16 columns, so no geometry reaches
        # the calibrated margin and both 32x64 and 16x128 beat their transposes.
        linear = bytes(min(31, x % 16 // 4 * 2 + x // 16 + y * 31 // 64 + (x * 31 + y * 17) % 3)
                       for y in range(64) for x in range(32))
        payload = (t.convert_ci8_row_layout(linear, t.ROW_LAYOUT_TMEM, 32, 64)
                   + image(32, 64)[2048:])
        scores = {g: sources.row_difference(payload, *g) for g in sources.GEOMETRIES[2560]}
        self.assertLess(scores[16, 128], scores[128, 16])
        self.assertLess(scores[32, 64], scores[64, 32])
        for geometry in sources.GEOMETRIES[2560]:
            self.assertIsNone(sources.geometry_evidence(1, payload, *geometry))
        with mock.patch.dict(sources.REVIEWED_GEOMETRY, {1: ((32, 64), 'synthetic review')}):
            self.assertEqual(sources.geometry_evidence(1, payload, 32, 64)['rule'], 'reviewed-image')
            self.assertEqual(sources.storage_contract(1, payload, 32, 64)['storage_evidence']
                             ['geometry']['review'], 'synthetic review')
            for geometry in ((64, 32), (16, 128), (128, 16)):
                self.assertIsNone(sources.geometry_evidence(1, payload, *geometry))
                self.assertIsNone(sources.storage_contract(1, payload, *geometry))
        with mock.patch.dict(sources.REVIEWED_GEOMETRY, {1: ((16, 128), 'synthetic review')}):
            self.assertEqual(sources.geometry_evidence(1, payload, 16, 128)['rule'], 'reviewed-image')
            self.assertIsNone(sources.geometry_evidence(1, payload, 32, 64))


class PaletteOrderTests(unittest.TestCase):
    def statistic(self, payload, width, height):
        """Direct recomputation, independent of the closed-form moments."""
        pixels, words = sources.planes(payload)
        rows = t.convert_ci8_row_layout(pixels, t.ROW_LAYOUT_TMEM, width, height)
        total = 0
        for y in range(height):
            for x in range(width):
                here = words[rows[y * width + x]]
                if x + 1 < width:
                    total += sources.color_difference(here, words[rows[y * width + x + 1]])
                if y + 1 < height:
                    total += sources.color_difference(here, words[rows[(y + 1) * width + x]])
        return total

    def test_moments_equal_the_enumeration_of_every_assignment(self):
        for colors, (width, height) in ((2, (16, 16)), (3, (32, 8)), (4, (16, 16)),
                                        (5, (8, 32)), (6, (32, 32))):
            base = bytearray(image(width, height, colors=colors, filler=0x0000))
            used = sorted(set(base[:-512]))
            self.assertEqual(len(used), colors)
            words = [0xF801, 0x07C1, 0x003F, 0x0000, 0x8421, 0xFFFE][:colors]
            values = []
            for assignment in itertools.permutations(words):
                for index, word in zip(used, assignment):
                    struct.pack_into('>H', base, len(base) - 512 + 2 * index, word)
                stored, mean, variance = sources.palette_order(bytes(base), width, height)
                self.assertEqual(stored, self.statistic(bytes(base), width, height))
                values.append((stored, mean, variance))
            with self.subTest(colors=colors):
                self.assertEqual(len({(mean, variance) for _, mean, variance in values}), 1)
                mean = Fraction(sum(value[0] for value in values), len(values))
                variance = Fraction(sum(value[0] ** 2 for value in values), len(values)) - mean ** 2
                self.assertEqual(values[0][1:], (mean, variance))

    def test_stored_order_must_beat_the_mean_assignment_by_the_margin(self):
        payload = image(32, 64)
        decided, record = sources.palette_order_evidence(payload, 32, 64)
        self.assertTrue(decided)
        self.assertGreaterEqual(float(record['standard_deviations']), sources.PALETTE_ORDER_DEVIATIONS)
        evidence = sources.coupling_evidence(1, payload, 32, 64)
        self.assertEqual((evidence['rule'], evidence['palette_order']['rule']),
                         ('unused-slots-share-one-filler', 'stored-order-smoother'))
        # The same indices and the same colours in an unrelated order: the
        # filler rule still passes, the palette-order rule does not.
        scrambled = image(32, 64, palette=[grey(index * 13 % 32) for index in range(32)] + [0x0842] * 224)
        self.assertIsNotNone(sources.tlut_coupling(scrambled))
        self.assertFalse(sources.palette_order_evidence(scrambled, 32, 64)[0])
        self.assertIsNone(sources.coupling_evidence(1, scrambled, 32, 64))
        self.assertIsNone(sources.storage_contract(1, scrambled, 32, 64))
        # One colour or one repeated colour gives the statistic nothing to measure.
        self.assertEqual(sources.palette_order(bytes(2048) + payload[2048:], 32, 64), (0, 0, 0))
        same = image(32, 64, palette=[grey(5)] * 32 + [0x0842] * 224)
        self.assertFalse(sources.palette_order_evidence(same, 32, 64)[0])
        with self.assertRaisesRegex(ValueError, 'does not cover'):
            sources.palette_order(payload, 32, 32)

    def test_constant_tail_rgba16_passes_the_filler_rule_and_fails_the_contract(self):
        payload = constant_tail_rgba16()
        self.assertEqual(len(payload), 2560)
        coupling = sources.tlut_coupling(payload)
        # The filler rule alone accepts this non-CI8 payload.
        self.assertEqual((coupling['rule'], coupling['filler_word']),
                         ('unused-slots-share-one-filler', '0x0001'))
        self.assertGreater(coupling['used_colors'], 32)
        for geometry in sources.GEOMETRIES[2560]:
            with self.subTest(geometry=geometry):
                self.assertFalse(sources.palette_order_evidence(payload, *geometry)[0])
                self.assertIsNone(sources.coupling_evidence(1, payload, *geometry))
                self.assertIsNone(sources.storage_contract(1, payload, *geometry))
        # An entirely constant tail has no palette to order.
        blank_tail = payload[:2048] + struct.pack('>256H', *[0x0001] * 256)
        self.assertIsNotNone(sources.tlut_coupling(blank_tail))
        for geometry in sources.GEOMETRIES[2560]:
            self.assertEqual(sources.palette_order(blank_tail, *geometry)[2], 0)
            self.assertIsNone(sources.storage_contract(1, blank_tail, *geometry))

    def test_full_palette_needs_the_statistic_and_an_image_review(self):
        payload = full_palette_image()
        self.assertEqual(sources.tlut_coupling(payload)['rule'], 'full-opaque-palette')
        self.assertTrue(sources.palette_order_evidence(payload, 32, 64)[0])
        self.assertIsNone(sources.coupling_evidence(1, payload, 32, 64))
        self.assertIsNone(sources.storage_contract(1, payload, 32, 64))
        with mock.patch.dict(sources.REVIEWED_FULL_PALETTE, {1: 'synthetic review'}):
            evidence = sources.coupling_evidence(1, payload, 32, 64)
            self.assertEqual((evidence['rule'], evidence['review'], evidence['palette_order']['rule']),
                             ('reviewed-full-opaque-palette', 'synthetic review', 'stored-order-smoother'))
            # The review does not replace the statistic.
            scrambled = full_palette_image(lambda index: index * 77 % 256)
            self.assertEqual(sources.tlut_coupling(scrambled)['rule'], 'full-opaque-palette')
            self.assertIsNone(sources.coupling_evidence(1, scrambled, 32, 64))
            # Nor does it apply where a filler can be observed.
            self.assertIsNone(sources.coupling_evidence(1, image(32, 64), 32, 64))
            with mock.patch.dict(sources.REVIEWED_PALETTE_ORDER, {1: (256, 'x')}):
                self.assertIsNone(sources.coupling_evidence(1, payload, 32, 64))

    def test_undecided_order_needs_a_review_bound_to_its_colours(self):
        payload = silhouette()
        self.assertEqual(sources.tlut_coupling(payload)['used_colors'], 4)
        self.assertFalse(sources.palette_order_evidence(payload, 32, 64)[0])
        self.assertIsNone(sources.coupling_evidence(1, payload, 32, 64))
        with mock.patch.dict(sources.REVIEWED_PALETTE_ORDER, {1: (4, 'synthetic review')}):
            evidence = sources.coupling_evidence(1, payload, 32, 64)
            self.assertEqual((evidence['rule'], evidence['palette_order']['rule'],
                              evidence['palette_order']['review']),
                             ('unused-slots-share-one-filler', 'reviewed-image', 'synthetic review'))
            # Used indices must be exactly 0..3.
            self.assertIsNone(sources.coupling_evidence(1, silhouette((0, 1, 2, 5)), 32, 64))
            # A review entry cannot stand in for measured evidence.
            self.assertIsNone(sources.coupling_evidence(1, image(32, 64), 32, 64))
        with mock.patch.dict(sources.REVIEWED_PALETTE_ORDER, {1: (3, 'synthetic review')}):
            self.assertIsNone(sources.coupling_evidence(1, payload, 32, 64))
        with self.assertRaisesRegex(ValueError, 'does not cover'):
            sources.row_difference(image(32, 64), 32, 32)


class StorageContractTests(unittest.TestCase):
    def test_contract_covers_and_inverts_the_complete_payload(self):
        payload = image(32, 64)
        contract = sources.storage_contract(1, payload, 32, 64)
        self.assertEqual((contract['format'], contract['width'], contract['height'],
                          contract['row_layout'], contract['source_origin'], contract['family']),
                         ('ci8', 32, 64, t.ROW_LAYOUT_TMEM, 'bottom-left', 'ci8-source-image'))
        evidence = contract['storage_evidence']
        self.assertEqual((evidence['pixel_bytes'], evidence['tlut_offset'], evidence['tlut_entries']),
                         (2048, 2048, 256))
        self.assertIn('no-recovered-consumer', evidence['scope'])
        png = t.encode_ci8_png(payload, t.ROW_LAYOUT_TMEM, 32, 64)
        self.assertEqual(t.decode_ci8_png(png, t.ROW_LAYOUT_TMEM, 32, 64), payload)

    def test_every_missing_piece_of_evidence_fails_closed(self):
        payload = image(32, 64)
        self.assertIsNone(sources.storage_contract(1, payload, 64, 32))
        self.assertIsNone(sources.storage_contract(1, payload, 32, 32))
        self.assertIsNone(sources.storage_contract(1, payload[:-1], 32, 64))
        broken = bytearray(payload)
        struct.pack_into('>H', broken, 2048 + 2 * 100, 0x1235)
        self.assertIsNone(sources.storage_contract(1, bytes(broken), 32, 64))
        with mock.patch.object(sources.cpu, 'reversible', return_value=False):
            self.assertIsNone(sources.storage_contract(1, payload, 32, 64))


class ReviewedTableTests(unittest.TestCase):
    def test_table_is_unique_and_evidence_tables_agree(self):
        table = sources.image_table()
        self.assertEqual(len(table), 273)
        self.assertEqual(sum(len(resources) for _, resources in sources.IMAGES), 273)
        for geometry, resources in sources.IMAGES:
            self.assertEqual(list(resources), sorted(resources))
            self.assertIn(geometry[0] * geometry[1] + sources.TLUT_BYTES, sources.GEOMETRIES)
            self.assertIn(geometry, sources.GEOMETRIES[geometry[0] * geometry[1] + sources.TLUT_BYTES])
        self.assertEqual(len(sources.REVIEWED_GEOMETRY), 16)
        for resource, (geometry, review) in sources.REVIEWED_GEOMETRY.items():
            self.assertEqual(table[resource], geometry)
            self.assertTrue(review)
        self.assertEqual(sorted(sources.REVIEWED_FULL_PALETTE), [1670, 2739, 3063, 3870])
        self.assertEqual(sources.REVIEWED_PALETTE_ORDER[116][0], 4)
        self.assertEqual(list(sources.REVIEWED_PALETTE_ORDER), [116])
        self.assertTrue(all(table[r] == (32, 64) for r in sources.DUPLICATES))

    def test_conflicting_tables_are_rejected(self):
        with mock.patch.object(sources, 'IMAGES', (((32, 64), (5,)), ((64, 32), (5,)))):
            with self.assertRaisesRegex(ValueError, 'listed twice'):
                sources.image_table()
        with mock.patch.object(sources, 'IMAGES', (((64, 32), (358,)),)), \
                mock.patch.object(sources, 'REVIEWED_GEOMETRY', {}), \
                mock.patch.object(sources, 'DUPLICATES', {358: 1832}):
            with self.assertRaisesRegex(ValueError, 'tables disagree'):
                sources.image_table()
        empty = {'REVIEWED_GEOMETRY': {}, 'REVIEWED_FULL_PALETTE': {},
                 'REVIEWED_PALETTE_ORDER': {}, 'DUPLICATES': {}}
        for name, value in (
                ('REVIEWED_GEOMETRY', {6: ((32, 64), 'x')}),   # not a table row
                ('REVIEWED_GEOMETRY', {5: ((64, 32), 'x')}),   # another geometry was reviewed
                ('REVIEWED_GEOMETRY', {5: ((16, 128), 'x')}),
                ('REVIEWED_FULL_PALETTE', {6: 'x'}),
                ('REVIEWED_PALETTE_ORDER', {6: (4, 'x')})):
            with self.subTest(name=name, value=value), \
                    mock.patch.object(sources, 'IMAGES', (((32, 64), (5,)),)), \
                    mock.patch.multiple(sources, **dict(empty, **{name: value})):
                with self.assertRaisesRegex(ValueError, 'tables disagree'):
                    sources.image_table()
        with mock.patch.object(sources, 'IMAGES', (((32, 64), (5,)),)), \
                mock.patch.multiple(sources, **dict(
                    empty, REVIEWED_FULL_PALETTE={5: 'x'}, REVIEWED_PALETTE_ORDER={5: (4, 'x')})):
            with self.assertRaisesRegex(ValueError, 'tables disagree'):
                sources.image_table()
        with mock.patch.object(sources, 'IMAGES', (((32, 64), (5,)),)), \
                mock.patch.multiple(sources, **dict(empty, REVIEWED_GEOMETRY={5: ((32, 64), 'x')})):
            self.assertEqual(sources.image_table(), {5: (32, 64)})


class LoadTests(unittest.TestCase):
    def load(self, entries, *, excluded=(), duplicates=None):
        code = bytes(range(256)) * 4
        rom = b'synthetic ROM'
        layout = {'normalized_sha1': [hashlib.sha1(rom).hexdigest()], 'game_start': 0,
                  'game_end': 0, 'game_vram': 0x15000000, 'game_data_vram': 0x80000000}
        groups = [{'group_index': 2, 'first_flat_index': 40, 'last_flat_index': 49}]
        with mock.patch.object(sources.h, 'resolve_rom', return_value=(None, layout)), \
                mock.patch.object(sources.h, 'parse_game_archive',
                                  return_value=SimpleNamespace(code=code, data=b'')), \
                mock.patch.object(sources, 'RESOLVER',
                                  (0x15000000, 64, hashlib.sha1(code[:64]).hexdigest())), \
                mock.patch.object(sources, 'TLUT_RULE', {0x15000004: 0x04050607}), \
                mock.patch.object(sources.t, 'scan_indirect_preload_groups',
                                  return_value=(groups, frozenset())), \
                mock.patch.object(sources, 'IMAGES', (((32, 64), (7, 41, 42)), ((64, 32), (9,)))), \
                mock.patch.object(sources, 'REVIEWED_GEOMETRY', {}), \
                mock.patch.object(sources, 'REVIEWED_FULL_PALETTE', {}), \
                mock.patch.object(sources, 'REVIEWED_PALETTE_ORDER', {}), \
                mock.patch.object(sources, 'DUPLICATES', duplicates or {}):
            return sources.load(Path('/synthetic'), rom, entries, excluded)

    def test_admits_only_rows_whose_payload_meets_the_contract(self):
        entry = lambda index, data: SimpleNamespace(index=index, data=data)
        entries = (entry(7, image(32, 64)), entry(9, image(32, 64)),  # 9: wrong geometry
                   entry(41, image(32, 64)), entry(42, bytes(2560)), entry(50, image(32, 64)))
        result = self.load(entries)
        self.assertEqual(sorted(result), [7, 41])
        self.assertIn('reviewed-table-row', result[7]['storage_evidence']['admission'])
        # Passing the filler rule is not enough for a table row.
        false_accept = (entry(7, constant_tail_rgba16()), entry(41, full_palette_image()),
                        entry(42, silhouette()))
        self.assertEqual(self.load(false_accept), {})
        self.assertNotIn('preload_group', result[7]['storage_evidence'])
        self.assertEqual(result[41]['storage_evidence']['preload_group'], 2)
        self.assertEqual(sorted(self.load(entries, excluded=(7,))), [41])

    def test_duplicate_evidence_requires_identical_bytes(self):
        entry = lambda index, data: SimpleNamespace(index=index, data=data)
        same = (entry(7, image(32, 64)), entry(100, image(32, 64)))
        result = self.load(same, duplicates={7: 100})
        self.assertEqual(result[7]['storage_evidence']['byte_identical_resource'], 100)
        changed = (same[0], entry(100, image(32, 64, filler=0x0844)))
        with self.assertRaisesRegex(ValueError, 'duplicate changed'):
            self.load(changed, duplicates={7: 100})

    def test_reference_and_resolver_guards(self):
        code = bytes(range(256))
        with mock.patch.object(sources, 'RESOLVER', (0x15000000, 64, hashlib.sha1(code[:64]).hexdigest())), \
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


if __name__ == '__main__':
    unittest.main()
