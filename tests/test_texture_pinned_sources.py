"""Rows of the rulings of 2026-12-24 and 2026-12-25: one named basis per resource, never a rule for others."""
import hashlib
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from scripts import (rzip_gzip, texture_assets as t, texture_build, texture_native,
                     texture_pinned_sources as pinned, texture_row_pitch as pitch, texture_rgba16)
import rom_fixtures

ROOT = Path(__file__).resolve().parents[1]
ROM = ROOT / 'roms/baserom.us.z64'
ROM_SHA1 = '4cbadd3c4e0729dec46af64ad018050eada4f47a'
SEAL = '169435262bece6b5fb5f9386491951e077f29071'
STORED = {2: 97, 3: 96, 4: 100, 5: 98, 6: 94, 184: 88, 304: 1519, 1586: 59, 1692: 466, 1759: 240, 2873: 100,
          2951: 306, 3312: 28, 3352: 51, 3580: 346, 3775: 632, 4679: 441}
TWIN_3064 = {'family': 'ci8-proven', 'format': 'ci8', 'width': 16, 'height': 32,
             'row_layout': t.ROW_LAYOUT_TMEM}
DRAWN = {resource: {'family': family, 'format': 'ia8', 'width': 64, 'height': 64, 'row_layout': t.ROW_LAYOUT_TMEM}
         for resource, family in ((4035, 'native-proven'), (4036, 'model-material'))}
KNOWN = {3064: TWIN_3064, **DRAWN}
GZIP = {184, 3352}


def gnu_gzip():
    try:
        rzip_gzip.require_gnu_gzip()
    except ValueError:
        return False
    return True


class TableTests(unittest.TestCase):
    def test_table_is_exactly_the_approved_rows(self):
        pinned.validate_records()
        text = '\n'.join(':'.join(map(str, record)) + ':' + pinned.REVIEW[record[0]] for record in pinned.RECORDS)
        self.assertEqual(hashlib.sha1(text.encode()).hexdigest(), SEAL)
        self.assertEqual({record[0] for record in pinned.RECORDS}, set(STORED))
        self.assertFalse(set(STORED) & {record[0] for record in pitch.RECORDS})

    def test_a_basis_covers_its_named_resources_only(self):
        for kind in pinned.KINDS:
            row = (3811, kind, 'i4', 64, 128, pinned.TMEM, 'bottom-left', '0' * 40)
            with self.subTest(kind=kind), mock.patch.dict(pinned.REVIEW, {3811: 'forged'}), \
                    self.assertRaisesRegex(ValueError, 'not approved'):
                pinned.validate_records(tuple(sorted(pinned.RECORDS + (row,))))
        rows = [r if r[0] != 304 else r[:5] + (pinned.HALFWORD,) + r[6:] for r in pinned.RECORDS]
        with self.assertRaisesRegex(ValueError, 'halfword row layout'):
            pinned.validate_records(tuple(rows))


class HalfwordRowTests(unittest.TestCase):
    def test_odd_rows_exchange_the_halves_of_each_32_bit_word(self):
        stored = bytes(range(16))
        self.assertEqual(texture_native.convert_row_layout(stored, t.ROW_LAYOUT_HALFWORD, 'i8', 8, 2),
                         bytes(range(8)) + bytes((10, 11, 8, 9, 14, 15, 12, 13)))
        png = texture_native.encode_png(stored, 'i8', t.ROW_LAYOUT_HALFWORD, 8, 2)
        self.assertEqual(texture_native.decode_png(png, 'i8', t.ROW_LAYOUT_HALFWORD, 8, 2), stored)

    def test_every_other_codec_refuses_the_layout(self):
        self.assertNotIn(t.ROW_LAYOUT_HALFWORD, t.ROW_LAYOUTS)
        for fmt, size in (('ia8', 16), ('i4', 8), ('ia16', 32), ('rgba32', 64)):
            with self.subTest(fmt=fmt), self.assertRaisesRegex(ValueError, 'unsupported texture row layout'):
                texture_native.convert_row_layout(bytes(size), t.ROW_LAYOUT_HALFWORD, fmt, 8, 2)
        with self.assertRaises(ValueError):
            t.convert_ci8_row_layout(bytes(16), t.ROW_LAYOUT_HALFWORD, 8, 2)
        with self.assertRaises(ValueError):
            t.convert_row_layout(bytes(16), t.ROW_LAYOUT_HALFWORD, 16, 2)
        with self.assertRaises(ValueError):
            texture_rgba16.convert_row_layout(bytes(32), t.ROW_LAYOUT_HALFWORD, 8, 2)

    def test_the_build_refuses_the_layout_for_other_resources(self):
        contract = {'runtime_resource_id': 7, 'format': 'i8', 'width': 8, 'height': 15,
                    'row_layout': t.ROW_LAYOUT_HALFWORD, 'source_origin': 'top-left'}
        texture = t.TextureAsset(7, 0, 4, bytes(120))
        with self.assertRaisesRegex(ValueError, 'named resources only'):
            texture_build.describe_texture(bytes(4), texture, encoder=texture_build.ENCODERS['zlib'],
                                           contract=contract)


@unittest.skipUnless(ROM.is_file(), 'US ROM is not available')
class RomTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = rom_fixtures.read_rom(ROM)
        if hashlib.sha1(cls.rom).hexdigest() != ROM_SHA1:
            raise unittest.SkipTest('unexpected ROM')
        cls.layout, cls.entries, _ = rom_fixtures.runtime_context(ROM, cls.rom)
        cls.by_id = {entry.index: (ordinal, entry) for ordinal, entry in enumerate(cls.entries)}
        cls.game = pinned.h.parse_game_archive(cls.rom[cls.layout['game_start']:cls.layout['game_end']])
        cls.contracts = pinned.load(ROOT, cls.rom, cls.entries, KNOWN)

    def test_real_build_path_reproduces_every_stored_stream(self):
        self.assertEqual(set(self.contracts), set(STORED))
        start, gnu = self.layout['flat_assets_start'], gnu_gzip()
        encoders = texture_build.json.loads((ROOT / texture_build.ENCODER_CONTRACT).read_text())['encoders']
        for resource, contract in self.contracts.items():
            ordinal, entry = self.by_id[resource]
            texture = t.TextureAsset(ordinal, start + entry.start, start + entry.end, entry.data)
            stored = self.rom[texture.rom_start:texture.rom_end]
            self.assertEqual(len(stored), STORED[resource])
            encoder = encoders[f'{ordinal:04d}']
            self.assertEqual(encoder, 'gzip' if resource in GZIP else 'zlib')
            expected = texture_build.describe_texture(
                self.rom, texture, encoder=texture_build.ENCODERS[encoder], rom_sha1=ROM_SHA1,
                contract={'runtime_resource_id': resource, 'identity': 'runtime-resource', **contract})
            with self.subTest(resource=resource), tempfile.TemporaryDirectory() as parent:
                directory = Path(parent) / 'inputs'
                texture_build.initialize_inputs(directory, expected, entry.data)
                if encoder == 'gzip' and not gnu:
                    # Decode only; the pinned container runs the encoder.
                    png = (directory / expected['file']).read_bytes()
                    self.assertEqual(texture_build.source_png(png, expected, decode=True), entry.data)
                    continue
                self.assertEqual(texture_build.packed_texture(directory, expected)[0], stored)

    def test_glyph_files_are_named_by_letter_and_accent(self):
        self.assertEqual({r: c['image_name'] for r, c in self.contracts.items() if 'image_name' in c},
                         {2: 'capital-a-grave', 3: 'capital-a-acute', 4: 'capital-a-circumflex',
                          5: 'capital-a-tilde', 6: 'capital-a-dieresis', 184: 'capital-c-cedilla'})
        _, entry = self.by_id[2]
        contract = {'runtime_resource_id': 2, **self.contracts[2]}
        expected = texture_build.describe_texture(self.rom, t.TextureAsset(2, 0, 4, entry.data),
                                                  encoder=texture_build.ENCODERS['zlib'], contract=contract)
        self.assertEqual(expected['file'], '0002.capital-a-grave.i8.png')

    def forged(self, resource, **changes):
        keys = ('resource', 'kind', 'fmt', 'width', 'height', 'row', 'origin', 'digest')
        record = dict(zip(keys, next(r for r in pinned.RECORDS if r[0] == resource)), **changes)
        return tuple(record[key] for key in keys)

    def test_other_readings_are_refused(self):
        for resource, changes in ((304, {'width': 64, 'height': 16}), (304, {'width': 16, 'height': 64}),
                                  (4679, {'width': 16, 'height': 32}), (4679, {'width': 64, 'height': 8}),
                                  (3775, {'width': 128, 'height': 64}), (3775, {'width': 32, 'height': 256}),
                                  (3352, {'fmt': 'i4', 'width': 32, 'height': 16})):
            with self.subTest(resource=resource, **changes), self.assertRaises(ValueError):
                pinned.record_contract(self.forged(resource, **changes), self.by_id[resource][1].data,
                                       self.game, self.layout)

    def test_3580_is_admitted_as_i4_64x64_only(self):
        self.assertEqual(pinned.RIM_READINGS, {3580: ('i4', 64, 64)})
        payload = self.by_id[3580][1].data
        # The reading the landed nibble check prefers, and any other reading, is refused by name.
        for changes in ({'fmt': 'i8', 'width': 32, 'height': 64}, {'fmt': 'i4', 'width': 32, 'height': 128},
                        {'fmt': 'ia4', 'width': 64, 'height': 64}):
            with self.subTest(**changes), self.assertRaisesRegex(ValueError, 'I4 64x64 only'):
                pinned.storage_evidence(self.forged(3580, **changes), payload, self.game, self.layout)
        # A basis is checked in record_contract too, not only when the table is loaded.
        with self.assertRaisesRegex(ValueError, 'not approved'):
            pinned.record_contract((3581, *self.forged(3580)[1:]), payload, self.game, self.layout)

    def test_the_landed_gates_still_refuse_these_rows(self):
        payload = {resource: self.by_id[resource][1].data for resource in STORED}
        self.assertIsNone(pitch.row_pitch(payload[304], 'rgba32', 32, 32))
        self.assertIsNone(pitch.row_pitch(payload[4679], 'ci8', 32, 16))
        self.assertIsNotNone(pitch.row_pitch(payload[3775], 'i4', 64, 128))
        self.assertIsNone(pitch.nibble_evidence(payload[3775], 'i4', 64))
        self.assertIsNone(pinned.indexed.single_level_tlut_order(payload[3352], 'ci4', 16, 16))

    def test_2951_takes_its_geometry_from_the_proven_twin(self):
        evidence = self.contracts[2951]['storage_evidence']
        self.assertEqual((evidence['twin'], evidence['equal_colours'], evidence['texels']), (3064, 405, 512))
        self.assertLess(evidence['equal_when_moved_one_texel'], 405)
        self.assertEqual(pinned.TWINS, {2951: (3064, 'ci8-proven', 405)})
        # A twin that is not consumer-proven (here: itself admitted by row pitch) fixes no geometry.
        for known in ({}, {3064: None}, {3064: {**TWIN_3064, 'width': 32, 'height': 16}},
                      {3064: {**TWIN_3064, 'family': 'row-pitch-source-image'}}):
            with self.subTest(known=known), self.assertRaisesRegex(ValueError, 'twin 3064 has no contract'):
                pinned.load(ROOT, self.rom, self.entries, {**DRAWN, **known})

    def test_3580_is_i4_64x64_and_never_i8_32x64(self):
        contract = self.contracts[3580]
        self.assertEqual((contract['format'], contract['width'], contract['height']), ('i4', 64, 64))
        self.assertEqual(contract['storage_evidence']['nibble_order'], [118, 0])
        payload = self.by_id[3580][1].data
        with self.assertRaises(ValueError):
            pinned.record_contract(self.forged(3580, fmt='i8', width=32), payload, self.game, self.layout)
        # The order test tells a proven I8 image apart.
        self.assertEqual(pinned.nibble_order(self.by_id[4179][1].data, 128), (71, 1134))

    def drawn(self, **changed):
        return [(changed.get('data') if half == changed.get('half') else self.by_id[half][1].data,
                 {**DRAWN[half], **(changed.get('contract', {}) if half == changed.get('half') else {})})
                for half in (4036, 4035)]

    def test_1692_is_the_mirrored_silhouette_the_game_draws(self):
        contract = self.contracts[1692]
        evidence = contract['storage_evidence']
        self.assertEqual((contract['format'], contract['width'], contract['height']), ('ia4', 64, 128))
        self.assertIsNone(contract['consumer'])
        self.assertEqual((evidence['texels_set'], evidence['set_in_both'], evidence['set_in_either']),
                         (3682, 3394, 3682))
        self.assertLess(evidence['set_in_both_when_moved_one_texel'], 3394)
        self.assertEqual((evidence['nibble_order'], evidence['drawn_textures']), ([202, 0], [4036, 4035]))
        self.assertIn('2026-12-25', evidence['ruling'])
        self.assertIn('2026-12-24', self.contracts[3580]['storage_evidence']['ruling'])
        self.assertIn('inference', evidence['scope'])

    def test_1692_is_refused_without_the_drawn_textures(self):
        payload, record = self.by_id[1692][1].data, self.forged(1692)
        def prove(drawn, record=record):
            return pinned.record_contract(record, payload, self.game, self.layout, drawn=drawn)
        self.assertEqual(prove(self.drawn())['format'], 'ia4')
        for changes in ({'fmt': 'i4'}, {'width': 128, 'height': 64}, {'width': 32, 'height': 256}):
            with self.subTest(**changes), self.assertRaisesRegex(ValueError, 'IA4 64x128 only'):
                prove(self.drawn(), self.forged(1692, **changes))
        lit = bytearray(self.by_id[4035][1].data)
        lit[0] |= 0x10
        for drawn, message in (((), 'shorter'), (self.drawn()[::-1], 'no IA8 64x64 contract'),
                               (self.drawn(half=4035, contract={'family': 'row-pitch-source-image'},
                                           data=self.by_id[4035][1].data), 'no IA8 64x64 contract'),
                               (self.drawn(half=4035, data=None), 'no IA8 64x64 contract'),
                               (self.drawn(half=4035, data=bytes(lit)), 'no longer black'),
                               (self.drawn(half=4035, data=bytes(4096)), 'no longer matches')):
            with self.subTest(message=message), self.assertRaisesRegex(ValueError, message):
                prove(drawn)

    def test_1759_is_two_discs_of_single_steps(self):
        contract = self.contracts[1759]
        evidence = contract['storage_evidence']
        self.assertEqual((contract['format'], contract['width'], contract['height'], contract['consumer']),
                         ('i4', 64, 62, None))
        self.assertEqual(evidence['steps_between_neighbours'], {'15-14': 204, '14-13': 118})
        self.assertEqual(evidence['disc_spans'], {'14': [6, 55, 6, 55], '13': [17, 44, 17, 44]})
        self.assertEqual((evidence['nibble_order'], evidence['row_pitch']['rows_agreeing']), ([74, 0], 50))
        payload = self.by_id[1759][1].data
        for changes in ({'fmt': 'ia4'}, {'width': 62, 'height': 64}, {'width': 32, 'height': 124}):
            with self.subTest(**changes), self.assertRaisesRegex(ValueError, 'I4 64x62 only'):
                pinned.storage_evidence(self.forged(1759, **changes), payload, self.game, self.layout)
        with self.assertRaisesRegex(ValueError, 'steps or discs changed'):
            pinned.disc_evidence(1759, b'\xfd' + payload[1:])

    def test_3312_is_a_strip_of_six_bands(self):
        contract = self.contracts[3312]
        evidence = contract['storage_evidence']
        self.assertEqual((contract['format'], contract['width'], contract['height']), ('rgba16', 8, 16))
        self.assertEqual((evidence['rows_of_each_band'], evidence['colours']),
                         ([1, 3, 3, 3, 3, 3], ['0x39CE', '0x05C1', '0x4F81', '0xF781', '0xFD01', '0xF801']))
        # The condition of the ruling: the manifest names both as inferred.
        for text in ('format is inferred', '8x16 size is inferred', 'no consumer is known', '4x32 is not excluded'):
            self.assertIn(text, evidence['scope'])
        payload = self.by_id[3312][1].data
        for changes in ({'width': 4, 'height': 32}, {'width': 16, 'height': 8}, {'fmt': 'ia16'}):
            with self.subTest(**changes), self.assertRaisesRegex(ValueError, 'RGBA16 8x16 only'):
                pinned.storage_evidence(self.forged(3312, **changes), payload, self.game, self.layout)
        for changed in (payload[:2] + b'\0\0' + payload[4:], payload[16:32] + payload[16:], payload + payload[:16],
                        payload[:16] + payload[64:80] + payload[32:]):
            with self.assertRaisesRegex(ValueError, 'its rows are no longer|its bands changed'):
                pinned.strip_evidence(3312, changed)

    def test_1586_is_sixteen_uniform_rows(self):
        contract = self.contracts[1586]
        evidence = contract['storage_evidence']
        self.assertEqual((contract['format'], contract['width'], contract['height'], contract['consumer']),
                         ('rgba16', 16, 16, None))
        self.assertEqual((evidence['uniform_rows'], evidence['largest_channel_step']), (16, 1))
        # The condition of the ruling: the manifest says that both are inferred.
        for text in ('the RGBA16 format is inferred', 'the 16x16 size is inferred', 'no consumer is known',
                     'other widths are not excluded'):
            self.assertIn(text, evidence['scope'])
        payload = self.by_id[1586][1].data
        for changes in ({'width': 8, 'height': 32}, {'width': 32, 'height': 8}, {'fmt': 'ia16'}):
            with self.subTest(**changes), self.assertRaisesRegex(ValueError, 'RGBA16 16x16 only'):
                pinned.storage_evidence(self.forged(1586, **changes), payload, self.game, self.layout)
        for changed in (payload[:32] * 16, payload[:2] + b'\0\0' + payload[4:], payload[:32] + bytes(480)):
            with self.assertRaisesRegex(ValueError, 'sixteen neighbouring colours'):
                pinned.band_evidence(1586, changed)

    def test_the_two_judgements_say_so(self):
        for resource in (1586, 1759):
            evidence = self.contracts[resource]['storage_evidence']
            for text in ('supported, not proven', 'not excluded', 'no consumer is known'):
                self.assertIn(text, evidence['scope'])
            self.assertIn('2026-12-25', evidence['ruling'])

    def test_304_keeps_colour_under_low_alpha(self):
        payload = self.by_id[304][1].data
        hidden = sum(payload[k + 3] < 32 and any(payload[k:k + 3]) for k in range(0, len(payload), 4))
        self.assertEqual(hidden, 567)  # of 1,024 texels; the PNG round trip above keeps them

    def test_scope_notes_state_the_descriptor_differences(self):
        note = {r: self.contracts[r]['storage_evidence'] for r in (2873, 3775)}
        self.assertEqual((note[2873]['declared_bytes'], note[2873]['stored_bytes']), (256, 128))
        self.assertIn('past the payload', note[2873]['scope'])
        self.assertEqual((note[3775]['declared_bytes'], note[3775]['stored_bytes']), (2048, 4096))
        self.assertIn('no known reader', note[3775]['scope'])
        self.assertIsNone(self.contracts[3775]['consumer'])

    def test_changed_payload_or_taken_resource_fails(self):
        payload = bytearray(self.by_id[2][1].data)
        payload[0] ^= 1
        with self.assertRaisesRegex(ValueError, 'reviewed payload'):
            pinned.record_contract(pinned.RECORDS[0], bytes(payload), self.game, self.layout)
        with self.assertRaisesRegex(ValueError, 'already has a contract'):
            pinned.load(ROOT, self.rom, self.entries, {304: None})


if __name__ == '__main__':
    unittest.main()
