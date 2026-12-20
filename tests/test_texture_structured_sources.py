"""Structured flat source images must be pinned, property-proven and exactly reversible."""
import hashlib
import json
import struct
from pathlib import Path
from types import SimpleNamespace
import unittest
from unittest.mock import patch

from scripts import texture_assets as t
from scripts import texture_structured_sources as s

ROOT = Path(__file__).resolve().parents[1]
ROM = ROOT / 'roms/baserom.us.z64'


def ci8_picture(width=32, height=64):
    """Smooth CI8 image in TMEM order whose indices are exactly 0..N-1."""
    rows = bytes((x + y) // 2 for y in range(height) for x in range(width))
    count = max(rows) + 1
    words = [((i // 2) << 11) | ((i & 1) << 6) | 1 for i in range(count)] + [0] * (256 - count)
    plane = t.convert_ci8_row_layout(rows, t.ROW_LAYOUT_TMEM, width, height)
    return plane + struct.pack('>256H', *words)


def ia8_label(width=64, height=32):
    """White IA8 mask (intensity 15) with a smooth alpha ramp, TMEM order."""
    rows = bytes(0xF0 | ((x // 4 + y // 4) % 16) for y in range(height) for x in range(width))
    return s.texture_native.convert_row_layout(rows, t.ROW_LAYOUT_TMEM, 'ia8', width, height)


def record(resource, payload, kind='ci8-palette-prefix', shape=('ci8', 32, 64), origin='bottom-left'):
    return (resource, kind, *shape, origin, hashlib.sha1(payload).hexdigest())


class PropertyTests(unittest.TestCase):
    def test_palette_prefix_needs_the_filler_run_to_start_at_the_index_domain(self):
        payload = ci8_picture()
        self.assertEqual(s.palette_prefix(payload)['indices'], 48)
        pixels, tlut = payload[:-0x200], bytearray(payload[-0x200:])
        self.assertIsNone(s.palette_prefix(pixels.replace(b'\x05', b'\x30') + bytes(tlut)))  # index gap
        late = bytearray(tlut)
        late[2 * 60:2 * 60 + 2] = b'\x12\x34'  # filler run broken after the domain
        self.assertIsNone(s.palette_prefix(pixels + bytes(late)))
        early = bytearray(tlut)
        early[2 * 47:2 * 47 + 2] = b'\x00\x00'  # last used slot equals the filler
        self.assertIsNone(s.palette_prefix(pixels + bytes(early)))
        repeat = bytearray(tlut)
        repeat[2:4] = repeat[0:2]  # a palette does not repeat a used colour
        self.assertIsNone(s.palette_prefix(pixels + bytes(repeat)))
        self.assertIsNone(s.palette_prefix(bytes(0x200)))

    def test_intensity_and_alpha_properties_are_format_specific(self):
        label = ia8_label()
        self.assertIsNotNone(s.maximum_intensity(label, 'ia8'))
        self.assertIsNone(s.maximum_intensity(bytes([0xE0]) + label[1:], 'ia8'))
        self.assertIsNone(s.maximum_intensity(bytes([0xF3]) * 64, 'ia8'))  # constant alpha
        self.assertIsNotNone(s.maximum_intensity(bytes([0xEF, 0xFE, 0xEE]) * 8, 'ia4'))
        self.assertIsNone(s.maximum_intensity(bytes([0xEF, 0xDE]) * 8, 'ia4'))
        rgba32 = bytes(v for i in range(64) for v in (i, 2 * i & 255, 255 - i, 0xFF))
        self.assertIsNotNone(s.opaque_alpha(rgba32, 'rgba32'))
        self.assertIsNone(s.opaque_alpha(rgba32[:-1] + b'\xFE', 'rgba32'))
        rgba16 = struct.pack('>64H', *(((i % 31) << 11) | ((i % 7) << 6) | 1 for i in range(64)))
        self.assertIsNotNone(s.opaque_alpha(rgba16, 'rgba16'))
        self.assertIsNone(s.opaque_alpha(rgba16[:-1] + b'\x00', 'rgba16'))
        self.assertIsNone(s.opaque_alpha(bytes([0xF1, 0xF3, 0xF5, 0xF7]) * 16, 'rgba16'))  # IA8 white mask

    def test_geometry_guard_rejects_any_other_geometry_or_row_layout(self):
        payload = ci8_picture()
        self.assertIsNotNone(s.geometry_guard(payload, 'ci8', 32, 64))
        for width, height in ((64, 32), (16, 128), (128, 16), (32, 32)):
            self.assertIsNone(s.geometry_guard(payload, 'ci8', width, height))
        label = ia8_label()
        self.assertIsNotNone(s.geometry_guard(label, 'ia8', 64, 32))
        self.assertIsNone(s.geometry_guard(label, 'ia8', 32, 64))


class LoadTests(unittest.TestCase):
    def load(self, records, payloads, classified, review=None):
        entries = [SimpleNamespace(index=index, data=data) for index, data in payloads.items()]
        layout = {'normalized_sha1': [hashlib.sha1(b'synthetic ROM').hexdigest()],
                  'game_start': 0, 'game_end': 0, 'game_vram': 0}
        review = review or {r[0]: 'reviewed' for r in records}
        with patch.object(s, 'RECORDS', records), patch.object(s, 'REVIEW', review), \
                patch.object(s, 'IMAGE_REVIEW_ADMITTED', ()), \
                patch.object(s, 'LABEL_SIBLINGS', {}), patch.object(s, 'DOMAIN_TWINS', {}), \
                patch.object(s.h, 'resolve_rom', return_value=(None, layout)), \
                patch.object(s.h, 'parse_game_archive', return_value=SimpleNamespace(code=b'')), \
                patch.object(s.indexed, 'verified_resolver'):
            return s.load(Path('.'), b'synthetic ROM', entries, classified)

    def test_valid_record_is_admitted_with_its_evidence(self):
        payload = ci8_picture()
        result = self.load((record(5, payload),), {5: payload}, {})
        self.assertEqual(result[5]['family'], s.FAMILY)
        self.assertIsNone(result[5]['consumer'])
        self.assertEqual((result[5]['format'], result[5]['width'], result[5]['height']), ('ci8', 32, 64))
        self.assertEqual(result[5]['storage_evidence']['storage_property']['indices'], 48)

    def test_build_path_rejects_forged_or_stale_records(self):
        payload = ci8_picture()
        good = record(5, payload)
        with self.assertRaisesRegex(ValueError, 'not only their IDs'):
            self.load((good,), {5: payload}, set())
        with self.assertRaisesRegex(ValueError, 'already has a contract'):
            self.load((good,), {5: payload}, {5: None})
        with self.assertRaisesRegex(ValueError, 'reviewed payload'):
            self.load((good,), {5: payload[:-1] + b'\x01'}, {})
        with self.assertRaisesRegex(ValueError, 'contradict the reviewed geometry'):
            self.load((record(5, payload, shape=('ci8', 64, 32)),), {5: payload}, {})
        with self.assertRaisesRegex(ValueError, 'invalid structured source record'):
            self.load((record(5, payload, kind='ia8-maximum-intensity', shape=('ci8', 32, 64)),),
                      {5: payload}, {})
        with self.assertRaisesRegex(ValueError, 'size differs'):
            self.load((record(5, payload, kind='rgba16-opaque-alpha', shape=('rgba16', 32, 32)),),
                      {5: payload}, {})
        with self.assertRaisesRegex(ValueError, 'lost its rgba16-opaque-alpha'):
            self.load((record(5, payload, kind='rgba16-opaque-alpha', shape=('rgba16', 32, 40)),),
                      {5: payload}, {})
        with self.assertRaisesRegex(ValueError, 'reviewed'):
            self.load((good,), {5: payload}, {}, review={6: 'other'})

    def test_label_rows_need_a_reviewed_sibling_and_only_interface_resources_between(self):
        label = ia8_label()
        sibling_contract = {'family': 'hud-additional-artwork', 'format': 'ia8', 'width': 64,
                            'height': 32, 'source_origin': 'top-left'}
        payloads = {10: label, 11: b'x', 13: label}
        rows = (record(10, label, kind='ia8-maximum-intensity', shape=('ia8', 64, 32), origin='top-left'),)
        artwork = (('label', 'Label', (13,), 64, 32, 'ia8'),)
        classified = {11: {'family': 'hud-selector'}, 13: sibling_contract}

        def run(classified, artwork=artwork):
            entries = [SimpleNamespace(index=i, data=d) for i, d in payloads.items()]
            layout = {'normalized_sha1': [hashlib.sha1(b'synthetic ROM').hexdigest()],
                      'game_start': 0, 'game_end': 0, 'game_vram': 0}
            with patch.object(s, 'RECORDS', rows), patch.object(s, 'REVIEW', {10: 'label'}), \
                    patch.object(s, 'IMAGE_REVIEW_ADMITTED', ()), \
                    patch.object(s, 'LABEL_SIBLINGS', {10: 13}), patch.object(s, 'DOMAIN_TWINS', {}), \
                    patch.object(s.artwork, 'ARTWORK', artwork), \
                    patch.object(s.h, 'resolve_rom', return_value=(None, layout)), \
                    patch.object(s.h, 'parse_game_archive', return_value=SimpleNamespace(code=b'')), \
                    patch.object(s.indexed, 'verified_resolver'):
                return s.load(Path('.'), b'synthetic ROM', entries, classified)

        self.assertEqual(run(classified)[10]['storage_evidence']['label_sibling'], 13)
        with self.assertRaisesRegex(ValueError, 'not an interface resource'):
            run({**classified, 11: {'family': 'model-material'}})
        with self.assertRaisesRegex(ValueError, 'not a reviewed IA8 64x32 label'):
            run({**classified, 13: dict(sibling_contract, family='cpu-texture-descriptor')})
        with self.assertRaisesRegex(ValueError, 'not a reviewed IA8 64x32 label'):
            run(classified, artwork=())


@unittest.skipUnless(ROM.is_file(), 'needs the US ROM')
class RomTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        from scripts import texture_catalog
        rom = ROM.read_bytes()
        _, normalized, _, _, squares = t.load_profile_textures('us', ROM)
        squares = {texture.flat_index for texture in squares}
        _, entries, _ = texture_catalog.runtime_context(ROM, normalized)
        extended = texture_catalog.load_extended(ROOT, normalized, excluded_indices=squares)
        classified = {e.index: None for o, e in enumerate(entries) if o in squares}
        classified.update((c['runtime_resource_id'], c) for _, c in extended.values()
                          if c.get('family') != s.FAMILY)
        cls.rom, cls.entries, cls.classified = normalized, entries, classified
        del rom

    def test_reviewed_table_loads(self):
        s.validate_records()
        result = s.load(ROOT, self.rom, self.entries, self.classified)
        self.assertEqual(tuple(sorted(result)),
                         tuple(sorted(s.RESOURCE_IDS + s.IMAGE_REVIEW_ADMITTED)))
        self.assertEqual(len(result), 31 + 8)

    def test_forged_readings_are_rejected(self):
        forged = {
            2170: (2170, 'ia8-maximum-intensity', 'ia8', 32, 64, 'top-left'),
            3204: (3204, 'ci8-palette-prefix', 'ci8', 64, 32, 'bottom-left'),
            833: (833, 'rgba32-opaque-alpha', 'rgba32', 16, 32, 'bottom-left'),
            1622: (1622, 'ia4-maximum-intensity', 'ia4', 64, 128, 'bottom-left'),
            3377: (3377, 'rgba16-opaque-alpha', 'rgba16', 32, 64, 'bottom-left'),
            2657: (2657, 'ci8-palette-prefix', 'ci8', 128, 32, 'bottom-left'),
        }
        for resource, fields in forged.items():
            digest = next(r[6] for r in s.RECORDS if r[0] == resource)
            records = tuple((*fields, digest) if r[0] == resource else r for r in s.RECORDS)
            with self.subTest(resource=resource), patch.object(s, 'RECORDS', records):
                with self.assertRaises(ValueError):
                    s.load(ROOT, self.rom, self.entries, self.classified)
        # Another format for the same bytes: the property does not hold.
        for resource, kind, fmt, width, height in ((2170, 'rgba32-opaque-alpha', 'rgba32', 32, 16),
                                                   (3377, 'ci8-palette-prefix', 'ci8', 32, 112),
                                                   (2410, 'rgba16-opaque-alpha', 'rgba16', 32, 32)):
            digest = next(r[6] for r in s.RECORDS if r[0] == resource)
            records = tuple((resource, kind, fmt, width, height, 'bottom-left', digest)
                            if r[0] == resource else r for r in s.RECORDS)
            with self.subTest(resource=resource, kind=kind), patch.object(s, 'RECORDS', records):
                with self.assertRaises(ValueError):
                    s.load(ROOT, self.rom, self.entries, self.classified)


class ImageReviewTests(unittest.TestCase):
    """RULING 7 rows: only the reviewed table, only its exact contracts."""

    def test_table_is_exactly_the_reviewed_readings(self):
        s.validate_image_review()
        self.assertEqual(s.IMAGE_REVIEW_ADMITTED, (84, 85, 86, 87, 88, 89, 811, 2865))
        self.assertEqual({r: (row[0], row[1], row[2], row[4]) for r, row in s.IMAGE_REVIEW_TABLE.items()}, {
            84: ('rgba16', 16, 18, 'top-left'),
            85: ('rgba16', 16, 18, 'top-left'),
            86: ('rgba16', 16, 18, 'top-left'),
            87: ('rgba16', 16, 18, 'top-left'),
            88: ('rgba16', 16, 18, 'top-left'),
            89: ('rgba16', 16, 18, 'top-left'),
            811: ('rgba16', 32, 30, 'top-left'),
            2865: ('rgba32', 32, 44, 'top-left'),
        })
        self.assertTrue(all(row[3] == t.ROW_LAYOUT_TMEM for row in s.IMAGE_REVIEW_TABLE.values()))

    def test_table_edits_without_a_new_review_are_refused(self):
        resource = s.IMAGE_REVIEW_ADMITTED[0]
        row = s.IMAGE_REVIEW_TABLE[resource]
        for forged in ((row[0], row[2], row[1], *row[3:]), ('ia16' if row[0] != 'ia16' else 'rgba16', *row[1:]),
                       (*row[:4], 'top-left' if row[4] == 'bottom-left' else 'bottom-left', row[5])):
            table = {**s.IMAGE_REVIEW_TABLE, resource: forged}
            with self.subTest(forged=forged), self.assertRaisesRegex(ValueError, 'seal'):
                s.validate_image_review(table=table)
        with self.assertRaisesRegex(ValueError, 'not in the RULING 7 table'):
            s.validate_image_review(admitted=(*s.IMAGE_REVIEW_ADMITTED, 99999))
        linear = {**s.IMAGE_REVIEW_TABLE, resource: (*row[:3], t.ROW_LAYOUT_LINEAR, *row[4:])}
        with self.assertRaisesRegex(ValueError, 'invalid RULING 7 row'):
            s.validate_image_review(table=linear, seal=s.image_review_seal(linear))
        with self.assertRaisesRegex(ValueError, 'must not repeat a property row'):
            twin = {**s.IMAGE_REVIEW_TABLE, s.RESOURCE_IDS[0]: row}
            review = {**s.IMAGE_REVIEW, s.RESOURCE_IDS[0]: 'x'}
            s.validate_image_review(table=twin, review=review, seal=s.image_review_seal(twin, review))

    def test_refused_readings_cannot_enter_the_image_review_table(self):
        row = s.IMAGE_REVIEW_TABLE[s.IMAGE_REVIEW_ADMITTED[0]]
        for resource in sorted(s.REVIEW_REJECTED):
            table = {**s.IMAGE_REVIEW_TABLE, resource: row}
            review = {**s.IMAGE_REVIEW, resource: 'forged review'}
            with self.subTest(resource=resource), self.assertRaisesRegex(ValueError, 'refused by image review'):
                s.validate_image_review(table=table, review=review,
                                        admitted=tuple(sorted((*s.IMAGE_REVIEW_ADMITTED, resource))),
                                        seal=s.image_review_seal(table, review))
            with self.subTest(contract=resource), patch.object(s, 'IMAGE_REVIEW_TABLE', table), \
                    self.assertRaisesRegex(ValueError, 'refused by image review'):
                s.image_review_contract(resource, {}, {})

    def test_held_739_stays_raw(self):
        # RULING 7 review: the RGBA32 16x32 reading of 739 is also a plausible
        # picture, so the IA16 cloud puff is held (no table row, key or texture row).
        self.assertNotIn(739, s.IMAGE_REVIEW_TABLE)
        self.assertNotIn(739, s.IMAGE_REVIEW_ADMITTED)
        self.assertNotIn(739, s.RESOURCE_IDS)
        encoders = json.loads((ROOT / 'config/texture_encoders.us.json').read_text())['encoders']
        self.assertNotIn('0739', encoders)
        flat = (ROOT / 'config/profiles/us/assets/flat.yaml').read_text()
        self.assertNotIn('flat/textures/0739]', flat)


@unittest.skipUnless(ROM.is_file(), 'needs the US ROM')
class ImageReviewRomTests(unittest.TestCase):
    setUpClass = classmethod(RomTests.setUpClass.__func__)

    def resealed(self, resource, row):
        table = {**s.IMAGE_REVIEW_TABLE, resource: row}
        return (patch.object(s, 'IMAGE_REVIEW_TABLE', table),
                patch.object(s, 'IMAGE_REVIEW_SEAL', s.image_review_seal(table)))

    def test_rows_load_with_their_table_contract(self):
        result = s.load(ROOT, self.rom, self.entries, self.classified)
        for resource in s.IMAGE_REVIEW_ADMITTED:
            fmt, width, height, row, origin, _ = s.IMAGE_REVIEW_TABLE[resource]
            contract = result[resource]
            self.assertEqual((contract['format'], contract['width'], contract['height'],
                              contract['row_layout'], contract['source_origin']),
                             (fmt, width, height, row, origin))
            self.assertEqual(contract['storage_evidence']['kind'], 'image-review-only')
            self.assertIsNone(contract['consumer'])

    def test_forged_rows_are_refused_by_load(self):
        # A re-sealed change of format at the same byte size can pass load();
        # test_table_is_exactly_the_reviewed_readings pins every row against it.
        resource = s.IMAGE_REVIEW_ADMITTED[0]
        fmt, width, height, row, origin, digest = s.IMAGE_REVIEW_TABLE[resource]
        forgeries = (
            (fmt, height, width, row, origin, digest) if width != height else (fmt, width * 2, height // 2, row, origin, digest),
            (fmt, width, height, row, origin, '0' * 40),
            (fmt, width, height + 1, row, origin, digest),
        )
        for forged in forgeries:
            first, second = self.resealed(resource, forged)
            with self.subTest(forged=forged), first, second, self.assertRaises(ValueError):
                s.load(ROOT, self.rom, self.entries, self.classified)
        with patch.object(s, 'IMAGE_REVIEW_TABLE', {**s.IMAGE_REVIEW_TABLE, resource: forged}), \
                self.assertRaisesRegex(ValueError, 'seal'):
            s.load(ROOT, self.rom, self.entries, self.classified)
        with patch.object(s, 'IMAGE_REVIEW_ADMITTED', (*s.IMAGE_REVIEW_ADMITTED, 4018)), \
                self.assertRaisesRegex(ValueError, 'not in the RULING 7 table'):
            s.load(ROOT, self.rom, self.entries, self.classified)
        with self.assertRaisesRegex(ValueError, 'already has a contract'):
            s.load(ROOT, self.rom, self.entries, {**self.classified, resource: None})

    def test_held_739_is_not_loaded(self):
        self.assertNotIn(739, s.load(ROOT, self.rom, self.entries, self.classified))
        self.assertNotIn(739, self.classified)


if __name__ == '__main__':
    unittest.main()
