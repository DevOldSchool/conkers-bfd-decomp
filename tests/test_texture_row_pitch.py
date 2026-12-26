"""The measured row pitch admits reviewed rows only and rejects other widths."""
import hashlib
import unittest
from pathlib import Path
from unittest import mock

from scripts import texture_assets as t, texture_row_pitch as pitch
from scripts.texture_tmem_structure import unswap_rows
import rom_fixtures

ROM = Path(__file__).resolve().parents[1] / 'roms/baserom.us.z64'
ROM_SHA1 = '4cbadd3c4e0729dec46af64ad018050eada4f47a'
STORED = 91405
SEAL = '3bf0158292724263e3f8584cefdd90bc0073c507'


def smooth(width, height):
    """A slow I8 ramp stored in TMEM row order."""
    rows = bytes((x * 3 + y * 2) % 256 for y in range(height) for x in range(width))
    return unswap_rows(rows, width, 8)


class SyntheticTests(unittest.TestCase):
    def test_only_the_stored_pitch_is_admitted(self):
        payload = smooth(32, 64)
        self.assertIsNotNone(pitch.row_pitch(payload, 'i8', 32, 64))
        for width in (8, 16, 64, 128):
            self.assertIsNone(pitch.row_pitch(payload, 'i8', width, len(payload) // width), width)

    def test_a_tiling_double_width_picture_is_told_apart(self):
        # Vertical smoothness cannot reject 64x32 here: both halves of a row repeat.
        row = [bytes(128 + (x % 32 - 16) * 3 + y for x in range(64)) for y in range(32)]
        payload = unswap_rows(b''.join(row), 64, 8)
        self.assertIsNotNone(pitch.row_pitch(payload, 'i8', 64, 32))
        self.assertIsNone(pitch.row_pitch(payload, 'i8', 32, 64))

    def test_unswapped_flat_and_noisy_payloads_give_no_verdict(self):
        linear = bytes((x * 3 + y * 2) % 256 for y in range(64) for x in range(32))
        self.assertIsNone(pitch.row_pitch(linear, 'i8', 32, 64))
        self.assertIsNone(pitch.row_pitch(bytes(2048), 'i8', 32, 64))
        noise = b''.join(hashlib.sha256(bytes([k])).digest() for k in range(64))
        self.assertIsNone(pitch.row_pitch(noise, 'i8', 32, 64))

    def test_chance_is_an_exact_sign_test(self):
        agree, count, probability = pitch.chance([[1], [-1], [2], [3], [0]])
        self.assertEqual((agree, count), (3, 4))
        self.assertEqual(probability, pitch.Fraction(5, 16))

    def test_palette_domain_needs_distinct_words_and_one_filler(self):
        words = [index * 2 + 1 for index in range(4)] + [9] * 252
        def payload(values):
            return bytes([0, 1, 2, 3] * 4) + b''.join(v.to_bytes(2, 'big') for v in values)
        self.assertEqual(pitch.palette_domain(payload(words))['indices'], 4)
        self.assertIsNone(pitch.palette_domain(payload(words[:3] + [1] + words[4:])))
        self.assertIsNone(pitch.palette_domain(payload(words[:-1] + [11])))

    def test_table_invariants(self):
        pitch.validate_records()
        with self.assertRaisesRegex(ValueError, 'unique'):
            pitch.validate_records(pitch.RECORDS + pitch.RECORDS[:1])
        with self.assertRaisesRegex(ValueError, 'reviewed'):
            pitch.validate_records(review={})
        for resource in pitch.HELD:
            record = (resource, 'image-review', 'i4', 64, 128, '0' * 40)
            with self.assertRaisesRegex(ValueError, 'is held'):
                pitch.validate_records((record,), {resource: 'x'})
        bad = (1, 'ci8-palette-domain', 'i8', 64, 64, '0' * 40)
        with self.assertRaisesRegex(ValueError, 'invalid'):
            pitch.validate_records((bad,), {1: 'x'})


@unittest.skipUnless(ROM.is_file(), 'US ROM is not available')
class RomTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = rom_fixtures.read_rom(ROM)
        if hashlib.sha1(cls.rom).hexdigest() != ROM_SHA1:
            raise unittest.SkipTest('unexpected ROM')
        _, cls.entries, _ = rom_fixtures.runtime_context(ROM, cls.rom)
        cls.payloads = {entry.index: entry.data for entry in cls.entries}

    def test_table_is_exactly_the_reviewed_readings(self):
        # Changing a reading must be a reviewed change to this pin as well.
        text = '\n'.join(':'.join(map(str, record)) for record in pitch.RECORDS)
        self.assertEqual(len(pitch.RECORDS), 51)
        self.assertEqual(hashlib.sha1(text.encode()).hexdigest(), SEAL)

    def test_every_record_is_proved_and_consumerless(self):
        contracts = pitch.load(ROM.parents[1], self.rom, self.entries, {})
        self.assertEqual(set(contracts), {record[0] for record in pitch.RECORDS})
        self.assertEqual(sum(entry.end - entry.start for entry in self.entries
                             if entry.index in contracts), STORED)
        for contract in contracts.values():
            self.assertIsNone(contract['consumer'])
            self.assertEqual(contract['row_layout'], t.ROW_LAYOUT_TMEM)
        with self.assertRaisesRegex(ValueError, 'already has a contract'):
            pitch.load(ROM.parents[1], self.rom, self.entries, {pitch.RECORDS[0][0]: None})

    def test_half_and_double_widths_of_every_record_are_rejected(self):
        for resource, kind, fmt, width, height, digest in pitch.RECORDS:
            for other, rows in ((width * 2, height // 2), (width // 2, height * 2)):
                if other * rows != width * height:
                    continue
                with self.subTest(resource=resource, width=other), self.assertRaises(ValueError):
                    pitch.record_contract((resource, kind, fmt, other, rows, digest), self.payloads[resource])

    def test_changed_payload_or_kind_fails(self):
        record = next(r for r in pitch.RECORDS if r[1] == 'ci8-palette-domain')
        payload = bytearray(self.payloads[record[0]])
        payload[0] ^= 1
        with self.assertRaisesRegex(ValueError, 'differs from its reviewed payload'):
            pitch.record_contract(record, bytes(payload))
        with mock.patch.object(pitch, 'palette_domain', return_value=None), \
                self.assertRaisesRegex(ValueError, 'lost its'):
            pitch.record_contract(record, self.payloads[record[0]])

    def test_nibbles_separate_intensity_formats(self):
        records = {record[0]: record for record in pitch.RECORDS}
        for resource, other in ((2655, 'i8'), (2658, 'i8'), (3303, 'i8'), (2656, 'ia8'), (752, 'ia8')):
            record = records[resource]
            with self.subTest(resource=resource), self.assertRaisesRegex(ValueError, 'nibbles do not support'):
                pitch.record_contract(record[:2] + (other,) + record[3:], self.payloads[resource])
        for resource in (97, 356):  # 4-bit texels read as half-width bytes
            _, kind, _, width, height, digest = records[resource]
            for other in ('i8', 'ia8'):
                with self.subTest(resource=resource, fmt=other), self.assertRaises(ValueError):
                    pitch.record_contract((resource, kind, other, width // 2, height, digest),
                                          self.payloads[resource])

    def test_1819_alpha_is_a_saturated_mask(self):
        # Condition of its RULING 7 review: the step alone barely passes.
        lit = [byte for byte in self.payloads[1819] if byte >= 0x10]
        self.assertEqual((len(lit), sum((byte & 15) < (byte >> 4) for byte in lit),
                          sum(byte & 15 == 15 for byte in lit)), (222, 2, 73))

    def test_inconclusive_i4_is_not_admitted(self):
        self.assertIsNone(pitch.nibble_evidence(self.payloads[3580], 'i4', 64))

    def test_no_reading_of_3580_is_admitted(self):
        # Its width and nibble checks together accept I8 32x64, which is wrong.
        payload = self.payloads[3580]
        self.assertIsNotNone(pitch.row_pitch(payload, 'i8', 32, 64))
        self.assertIsNotNone(pitch.nibble_evidence(payload, 'i8', 32))
        for fmt, width in (('i8', 32), ('i4', 64)):
            record = (3580, 'image-review', fmt, width, 64, hashlib.sha1(payload).hexdigest())
            with self.subTest(fmt=fmt), self.assertRaisesRegex(ValueError, 'is held'):
                pitch.record_contract(record, payload)

    def test_weak_agreement_of_a_wrong_format_is_rejected(self):
        self.assertIsNone(pitch.row_pitch(self.payloads[4642], 'i8', 32, 128))


if __name__ == '__main__':
    unittest.main()
