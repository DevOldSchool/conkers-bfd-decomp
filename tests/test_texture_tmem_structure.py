"""tmem-structure source images: pinned, measured on every load, and closed against forged readings."""
import hashlib
from fractions import Fraction
from pathlib import Path
from types import SimpleNamespace
import unittest
from unittest.mock import patch

from scripts import texture_tmem_structure as tmem
import rom_fixtures

ROOT = Path(__file__).resolve().parents[1]
ROM = ROOT / 'roms/baserom.us.z64'
DROPPED = tuple(sorted(tmem.DROPPED))
# Families whose records rest on no located consumer.  The round-44 lanes
# flat-ref2 (glyph twins, menu headings) and flat-native2 (structured sources)
# landed before this module and are consumer-less in the same sense.
CONSUMER_LESS = ('hud-additional-artwork', 'ci8-source-image', 'ci8-factored-source-image',
                 'indexed-source-image', 'mip-chain-storage', 'tiled-view-edges',
                 'unreferenced-grid-artwork', 'unreferenced-source-image',
                 'cpu-glyph-twin', 'menu-heading-artwork', 'structured-source-image',
                 'row-pitch-source-image', 'authored-mip-chain', 'pinned-source-image',
                 'pinned-detail-storage', 'pinned-inferred-chain', 'pinned-empty-slot', 'pinned-unidentified-data',
                 tmem.FAMILY)


def picture(width, height, phase=0, swapped=True):
    """RGBA32 disk on a two-way gradient, stored in TMEM order unless ``swapped`` is false."""
    out = bytearray()
    for y in range(height):
        row = bytearray()
        for x in range(width):
            inside = (x - width / 2) ** 2 + (y - height / 2) ** 2 < (width / 2.5) ** 2
            row += bytes(((40 + 6 * x + phase) & 255, (30 + 7 * y) & 255,
                          (200 - 3 * x + 2 * y) & 255, 255 if inside else 0))
        if swapped and y & 1:
            row = b''.join(row[i + 8:i + 16] + row[i:i + 8] for i in range(0, len(row), 16))
        out += row
    return bytes(out)


def record(resource, payload, shape=('rgba32', 32, 32)):
    return (resource, *shape, hashlib.sha1(payload).hexdigest())


class TmemStructureTableTests(unittest.TestCase):
    def test_reviewed_table(self):
        tmem.validate_records()
        self.assertEqual(len(tmem.RECORDS), 74)
        self.assertEqual(tmem.EXTENSION, frozenset((735, 4390, 7702, 7703)))
        self.assertLessEqual(tmem.EXTENSION, set(tmem.RESOURCE_IDS))
        self.assertFalse(tmem.EXTENSION & tmem.GZIP_CLASS)
        self.assertEqual(tmem.MARGIN, Fraction(13, 10))
        self.assertEqual(set(tmem.REVIEW), set(tmem.RESOURCE_IDS))
        self.assertLessEqual(tmem.GZIP_CLASS, set(tmem.RESOURCE_IDS))
        self.assertEqual(len(tmem.GZIP_CLASS), 9)
        self.assertLessEqual(tmem.TOP_LEFT_PRESENTATION, set(tmem.RESOURCE_IDS))
        self.assertFalse(set(DROPPED) & set(tmem.RESOURCE_IDS))
        self.assertEqual({record[1:4] for record in tmem.RECORDS}, {
            ('rgba32', 32, 32), ('rgba32', 16, 64), ('rgba32', 16, 16),
            ('rgba16', 32, 32), ('rgba16', 32, 64), ('rgba16', 64, 32), ('rgba16', 64, 44)})
        self.assertEqual(sum(tmem.packed_size(*record[1:4]) for record in tmem.RECORDS), 252_416)

    def test_table_rejects_bad_rows(self):
        payload = picture(32, 32)
        good = record(10, payload)
        review = {10: 'x', 11: 'y'}
        with patch.object(tmem, 'TOP_LEFT_PRESENTATION', frozenset()), \
                patch.object(tmem, 'GZIP_CLASS', frozenset()), patch.object(tmem, 'EXTENSION', frozenset()):
            tmem.validate_records((good,), {10: 'x'})
        bad_tables = (
            ((good, good), review), ((record(11, payload), good), review),
            ((good,), {}), ((good,), {10: ''}), ((good,), {10: 'x', 12: 'z'}),
            (((10, 'ia16', 32, 32, good[4]),), {10: 'x'}),
            (((10, 'rgba16', 128, 16, good[4]),), {10: 'x'}),
            (((10, 'rgba32', 32, 32, 'A' * 40),), {10: 'x'}),
            (((10, 'rgba32', 32, 32, good[4][:-1]),), {10: 'x'}),
            ((('10', 'rgba32', 32, 32, good[4]),), {'10': 'x'}),
        )
        for table, text in bad_tables:
            with self.subTest(table=table), patch.object(tmem, 'TOP_LEFT_PRESENTATION', frozenset()), \
                    patch.object(tmem, 'GZIP_CLASS', frozenset()), patch.object(tmem, 'EXTENSION', frozenset()), \
                    self.assertRaises(ValueError):
                tmem.validate_records(table, text)

    def test_measurement_is_exact_and_reads_the_tmem_swap(self):
        payload = picture(32, 32)
        reading = tmem.identify(payload)
        self.assertIsInstance(reading['roughness'], Fraction)
        self.assertEqual(tmem.admitted_shape(reading), ('rgba32', 32, 32))
        self.assertGreaterEqual(min(reading['alt_margin'], reading['layout_margin']), tmem.MARGIN)
        self.assertEqual(tmem.unswap_rows(tmem.unswap_rows(payload, 128, 32), 128, 32), payload)
        linear = tmem.identify(picture(32, 32, swapped=False))
        self.assertEqual(linear['row_layout'], tmem.LINEAR)
        self.assertIsNone(tmem.admitted_shape(linear))
        self.assertIsNone(tmem.identify(bytes(4096)))  # structureless


class TmemStructureLoadTests(unittest.TestCase):
    def load(self, records, payloads, classified=(), rom=b'synthetic ROM', review=None):
        entries = [SimpleNamespace(index=index, data=data) for index, data in payloads.items()]
        layout = {'normalized_sha1': [hashlib.sha1(b'synthetic ROM').hexdigest()]}
        review = {r[0]: 'synthetic picture' for r in records} if review is None else review
        with patch.object(tmem, 'RECORDS', records), patch.object(tmem, 'REVIEW', review), \
                patch.object(tmem, 'TOP_LEFT_PRESENTATION', frozenset()), \
                patch.object(tmem, 'GZIP_CLASS', frozenset()), \
                patch.object(tmem, 'EXTENSION', frozenset()), \
                patch.object(tmem.h, 'resolve_rom', return_value=(None, layout)):
            return tmem.load(Path('.'), rom, entries, classified)

    def test_measured_record_is_admitted_with_its_evidence(self):
        payload = picture(32, 32)
        result = self.load((record(10, payload),), {10: payload})
        self.assertEqual(result[10]['format'], 'rgba32')
        self.assertEqual(result[10]['row_layout'], tmem.SWAPPED)
        self.assertEqual(result[10]['source_origin'], 'bottom-left')
        self.assertIsNone(result[10]['consumer'])
        self.assertEqual(result[10]['family'], tmem.FAMILY)
        self.assertEqual(result[10]['evidence']['required_margin'], '13/10')
        self.assertEqual(result[10]['evidence']['source_origin'], 'unproven-presentation')

    def test_forged_readings_raise(self):
        payload = picture(32, 32)
        # Every other admissible shape of the same 4,096 bytes, in or out of SHAPES.
        for shape in (('rgba16', 32, 64), ('rgba16', 64, 32), ('rgba32', 16, 64),
                      ('rgba32', 64, 16), ('rgba16', 16, 128), ('rgba32', 8, 128)):
            with self.subTest(shape=shape), patch.object(tmem, 'SHAPES', tmem.SHAPES | {shape}), \
                    self.assertRaisesRegex(ValueError, 'does not single out'):
                self.load(((10, *shape, record(10, payload)[4]),), {10: payload})
        with self.assertRaisesRegex(ValueError, 'size differs'):
            self.load((record(10, payload, ('rgba32', 16, 16)),), {10: payload})
        unswapped = picture(32, 32, swapped=False)
        with self.assertRaisesRegex(ValueError, 'does not single out'):
            self.load((record(10, unswapped),), {10: unswapped})
        with patch.object(tmem, 'MARGIN', Fraction(5, 2)), \
                self.assertRaisesRegex(ValueError, 'does not single out'):
            self.load((record(10, payload),), {10: payload})

    def test_emitted_contract_must_equal_the_measurement(self):
        payload = picture(32, 32)
        original = tmem.contract
        for change in ({'row_layout': tmem.LINEAR}, {'width': 64, 'height': 16}, {'format': 'rgba16'}):
            forged = lambda record, change=change: dict(original(record), **change)
            with self.subTest(change=change), patch.object(tmem, 'contract', forged), \
                    self.assertRaisesRegex(ValueError, 'emitted contract differs'):
                self.load((record(10, payload),), {10: payload})

    def test_review_refused_ids_cannot_be_re_added(self):
        payload = picture(32, 32)
        self.assertEqual(len(tmem.DROPPED), 28)
        for resource in (865, 3379, 4643, 133, 7259, 795, 4262):
            with self.subTest(resource=resource), patch.object(tmem, 'DROPPED', dict(tmem.DROPPED)), \
                    self.assertRaisesRegex(ValueError, 'refused by review'):
                self.load((record(resource, payload),), {resource: payload})
        # load() checks the table itself, not only validate_records().
        with patch.object(tmem, 'validate_records', lambda: None), \
                self.assertRaisesRegex(ValueError, 'refused by review'):
            self.load((record(865, payload),), {865: payload})

    def test_changed_payload_rom_missing_or_classified_record_fails_closed(self):
        payload = picture(32, 32)
        good = (record(10, payload),)
        with self.assertRaisesRegex(ValueError, 'reviewed payload'):
            self.load(good, {10: picture(32, 32, phase=1)})
        with self.assertRaisesRegex(ValueError, 'missing from the flat archive'):
            self.load(good, {11: payload})
        with self.assertRaisesRegex(ValueError, 'reference ROM changed'):
            self.load(good, {10: payload}, rom=b'another ROM')
        for classified in ({10}, {10: None}, {10: {'family': 'model-material'}}):
            with self.subTest(classified=classified), self.assertRaisesRegex(ValueError, 'already has a contract'):
                self.load(good, {10: payload}, classified)
        with self.assertRaisesRegex(ValueError, 'image review entry'):
            self.load(good, {10: payload}, review={})
        with patch.object(tmem.cpu, 'reversible', return_value=False), \
                self.assertRaisesRegex(ValueError, 'no exact PNG inverse'):
            self.load(good, {10: payload})

    @unittest.skipUnless(ROM.is_file(), 'US ROM is not available')
    def test_original_rom_records_pass_and_every_forged_shape_fails(self):
        rom = rom_fixtures.read_rom(ROM)
        _, entries, _ = rom_fixtures.runtime_context(ROM, rom)
        payloads = {entry.index: entry.data for entry in entries}
        contracts = tmem.load(ROOT, rom, entries, set())
        self.assertEqual(tuple(contracts), tmem.RESOURCE_IDS)
        for resource, fmt, width, height, digest in tmem.RECORDS:
            payload = payloads[resource]
            size = len(payload)
            # The row passes alone, so a refusal below is the refusal of the forged shape.
            self.assertEqual(tuple(self.load(((resource, fmt, width, height, digest),), {resource: payload})),
                             (resource,))
            for other in ('rgba32', 'rgba16'):
                for other_width in (8, 16, 32, 44, 64, 128):
                    other_height = size // (other_width * tmem.FORMAT_BITS[other] // 8)
                    shape = (other, other_width, other_height)
                    if shape == (fmt, width, height) or other_width * other_height * tmem.FORMAT_BITS[other] // 8 != size:
                        continue
                    # self.load gives the row its own review entry. Under the whole review table
                    # the row is refused before its shape is measured, and each such load hashed
                    # the ROM again.
                    with self.subTest(resource=resource, shape=shape), \
                            patch.object(tmem, 'SHAPES', tmem.SHAPES | {shape}), \
                            self.assertRaisesRegex(ValueError, 'does not single out'):
                        self.load(((resource, *shape, digest),), {resource: payload})

    def check_2687_against_consumer_proven_2689(self, contracts):
        """Belongs to texture_pinned_storage; it is here because loading every contract takes a minute."""
        self.assertEqual([(contracts[r]['format'], contracts[r]['width'], contracts[r]['height'])
                          for r in (3264, 3436)], [('ci8', 64, 32), ('ci8', 32, 16)])  # The palettes of 3811.
        pinned, proven = contracts[2687], contracts[2689]
        self.assertEqual((pinned['consumer'], proven['consumer']['status']), (None, 'direct-detail-indexed-base'))
        self.assertEqual((len(pinned['levels']), pinned['levels'][:5]), (6, proven['levels'][:5]))
        # The detail planes start at the same byte; that of 2689 is twice as high.
        self.assertEqual([contract['levels'][5]['offset'] for contract in (pinned, proven)], [1392] * 2)

    @unittest.skipUnless(ROM.is_file(), 'US ROM is not available')
    def test_shapes_are_the_consumer_backed_rgba_shapes_used_twice(self):
        from collections import Counter
        rom = rom_fixtures.read_rom(ROM)
        _, _, _, _, squares = rom_fixtures.load_profile_textures('us', ROM)
        extended = rom_fixtures.load_extended(ROOT, rom, excluded_indices={
            texture.flat_index: texture for texture in squares})
        self.check_2687_against_consumer_proven_2689(
            {contract.get('runtime_resource_id'): contract for _, contract in extended.values()})
        counts = Counter()
        for texture, contract in extended.values():
            if (contract['family'] in CONSUMER_LESS or contract['format'] not in tmem.ADMITTED_FORMATS
                    or contract['row_layout'] != tmem.SWAPPED
                    or tmem.packed_size(contract['format'], contract['width'], contract['height'])
                    != len(texture.payload)
                    or len(contract.get('levels', [None])) != 1):
                continue
            counts[(contract['format'], contract['width'], contract['height'])] += 1
        self.assertEqual({shape for shape, count in counts.items() if count >= 2}, tmem.SHAPES)


if __name__ == '__main__':
    unittest.main()
