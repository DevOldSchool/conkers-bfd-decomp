"""Unreferenced proven-twin textures must be pinned, twin-proven and exactly reversible."""
import hashlib
from pathlib import Path
from types import SimpleNamespace
import unittest
from unittest.mock import patch

from scripts import texture_assets as t
from scripts import texture_unreferenced as unreferenced
import rom_fixtures

ROOT = Path(__file__).resolve().parents[1]
ROM = ROOT / 'roms/baserom.us.z64'


def picture(width, height, phase=0):
    """RGBA32 payload in TMEM order (odd rows swap their 64-bit halves pairwise)."""
    out = bytearray()
    for y in range(height):
        row = bytearray()
        for x in range(width):
            row += bytes((40 + 6 * x & 255, (30 + 5 * y + phase) % 256, 200 - 3 * x & 255, 255))
        if y & 1:
            row = b''.join(row[i + 8:i + 16] + row[i:i + 8] for i in range(0, len(row), 16))
        out += row
    return bytes(out)


def record(resource, payload, twin=7, shape=('rgba32', 32, 32), origin='bottom-left'):
    return (resource, *shape, origin, twin, hashlib.sha1(payload).hexdigest())


def proven(family='cpu-texture-descriptor', **changes):
    contract = {'format': 'rgba32', 'width': 32, 'height': 32, 'row_layout': t.ROW_LAYOUT_TMEM,
                'source_origin': 'bottom-left', 'family': family,
                'consumer': {'descriptor': {'address': '0x80090000'}}}
    contract.update(changes)
    return contract


class UnreferencedTextureTests(unittest.TestCase):
    def load(self, records, payloads, classified, rom=b'synthetic ROM'):
        entries = [SimpleNamespace(index=index, data=data) for index, data in payloads.items()]
        layout = {'normalized_sha1': [hashlib.sha1(b'synthetic ROM').hexdigest()]}
        with patch.object(unreferenced, 'RECORDS', records), \
                patch.object(unreferenced.h, 'resolve_rom', return_value=(None, layout)):
            return unreferenced.load(Path('.'), rom, entries, classified)

    def test_reviewed_table_is_ordered_unique_and_twin_only(self):
        unreferenced.validate_records()
        self.assertEqual(len(unreferenced.RECORDS), 10)
        self.assertEqual(unreferenced.RESOURCE_IDS,
                         (706, 707, 708, 709, 1026, 3203, 4019, 4020, 4034, 4372))
        self.assertEqual({record[5] for record in unreferenced.RECORDS},
                         {364, 1027, 3202, 1209, 1210, 4032, 4373})
        self.assertFalse({record[5] for record in unreferenced.RECORDS} & set(unreferenced.RESOURCE_IDS))
        self.assertEqual(sum(unreferenced.packed_size(*record[1:4]) for record in unreferenced.RECORDS),
                         10 * 4096)

    def test_table_rejects_duplicates_bad_fields_and_self_or_listed_twins(self):
        payload = picture(32, 32)
        good = record(10, payload)
        for bad, message in (
                ((good, good), 'unique and ordered'),
                ((record(11, payload), good), 'unique and ordered'),
                ((record(10, payload, origin='centre'),), 'invalid'),
                (((10, 'rgba32', 32, 32, 'bottom-left', 7, 'xyz'),), 'invalid'),
                ((record(10, payload, shape=('ci8', 32, 32)),), 'unsupported'),
                ((record(10, payload, shape=('rgba16', 30, 32)),), 'whole TMEM words'),
                ((record(10, payload, twin=None),), 'consumer-proven'),
                ((record(10, payload, twin=10),), 'consumer-proven'),
                ((good, record(11, payload, twin=10)), 'consumer-proven')):
            with self.subTest(message=message), self.assertRaisesRegex(ValueError, message):
                unreferenced.validate_records(bad)

    def test_twin_record_repeats_the_classified_contract_with_a_no_consumer_scope(self):
        payload = picture(32, 32)
        result = self.load((record(10, payload),), {7: payload, 10: payload}, {7: proven()})
        self.assertEqual(set(result), {10})
        self.assertEqual({key: result[10][key] for key in unreferenced.CONTRACT_FIELDS},
                         {key: proven()[key] for key in unreferenced.CONTRACT_FIELDS})
        self.assertEqual(result[10]['family'], unreferenced.FAMILY)
        self.assertIsNone(result[10]['consumer'])
        self.assertEqual(result[10]['evidence'], {
            'kind': 'proven-twin', 'twin_resource': 7, 'twin_family': 'cpu-texture-descriptor',
            'payload_sha1': hashlib.sha1(payload).hexdigest(), 'scope': unreferenced.SCOPE})

    def test_build_path_rejects_a_record_whose_contract_differs_from_its_twin(self):
        """The forged cases of the round-43 review: same bytes, another reading."""
        payload = picture(32, 32)
        payloads = {7: payload, 10: payload}
        for forged in (record(10, payload, shape=('rgba32', 16, 64)),
                       record(10, payload, shape=('rgba32', 64, 16)),
                       record(10, payload, shape=('rgba16', 64, 32)),
                       record(10, payload, shape=('rgba16', 32, 64)),
                       record(10, payload, shape=('ia8', 64, 64)),
                       record(10, payload, shape=('i8', 64, 64)),
                       record(10, payload, shape=('i4', 128, 64)),
                       record(10, payload, origin='top-left')):
            with self.subTest(forged=forged[1:5]), \
                    self.assertRaisesRegex(ValueError, 'contract differs from twin 7'):
                self.load((forged,), payloads, {7: proven()})
        good = (record(10, payload),)
        for field, value in (('format', 'rgba16'), ('width', 16), ('height', 64),
                             ('row_layout', 'linear'), ('source_origin', 'top-left')):
            with self.subTest(twin_field=field), \
                    self.assertRaisesRegex(ValueError, f'contract differs from twin 7 .*{field}'):
                self.load(good, payloads, {7: proven(**{field: value})})
        with self.assertRaisesRegex(ValueError, 'layered twin'):
            self.load(good, payloads, {7: proven(levels=[{'level': 0}])})

    def test_twin_must_be_classified_consumer_backed_and_byte_identical(self):
        payload = picture(32, 32)
        good = (record(10, payload),)
        with self.assertRaisesRegex(ValueError, 'twin 7 has no consumer contract'):
            self.load(good, {7: payload, 10: payload}, {})
        with self.assertRaisesRegex(ValueError, 'twin 7 has no consumer contract'):
            self.load(good, {7: payload, 10: payload}, {7: None})
        with self.assertRaisesRegex(ValueError, 'not consumer-backed'):
            self.load(good, {7: payload, 10: payload}, {7: proven(consumer=None)})
        with self.assertRaisesRegex(ValueError, 'not consumer-backed'):
            self.load(good, {7: payload, 10: payload}, {7: proven(family=unreferenced.FAMILY)})
        with self.assertRaisesRegex(ValueError, 'no longer equals proven resource 7'):
            self.load(good, {7: picture(32, 32, 9), 10: payload}, {7: proven()})
        with self.assertRaisesRegex(ValueError, 'no longer equals proven resource 7'):
            self.load(good, {10: payload}, {7: proven()})
        with self.assertRaisesRegex(ValueError, 'need the classified contracts'):
            self.load(good, {7: payload, 10: payload}, {7})

    def test_changed_payload_size_rom_or_gained_consumer_fails_closed(self):
        payload = picture(32, 32)
        good = (record(10, payload),)
        altered = bytearray(payload)
        altered[100] ^= 1
        with self.assertRaisesRegex(ValueError, 'reviewed payload'):
            self.load(good, {7: payload, 10: bytes(altered)}, {7: proven()})
        with self.assertRaisesRegex(ValueError, 'size differs'):
            self.load((record(10, payload, shape=('rgba32', 16, 32)),), {7: payload, 10: payload},
                      {7: proven()})
        with self.assertRaisesRegex(ValueError, 'missing from the flat archive'):
            self.load(good, {7: payload}, {7: proven()})
        with self.assertRaisesRegex(ValueError, 'reference ROM changed'):
            self.load(good, {7: payload, 10: payload}, {7: proven()}, rom=b'another ROM')
        for own in (proven(), None):
            with self.subTest(own=own), self.assertRaisesRegex(ValueError, 'already has a consumer contract'):
                self.load(good, {7: payload, 10: payload}, {7: proven(), 10: own})

    def test_payload_without_an_exact_png_inverse_is_rejected(self):
        # IA8 PNGs hold 4-bit intensity and alpha; reversible() must agree with the payload.
        payload = bytes(range(256)) * 16
        twin = proven(format='ia8', width=64, height=64)
        result = self.load((record(10, payload, shape=('ia8', 64, 64)),), {7: payload, 10: payload}, {7: twin})
        self.assertEqual(result[10]['format'], 'ia8')
        with patch.object(unreferenced.cpu, 'reversible', return_value=False), \
                self.assertRaisesRegex(ValueError, 'no exact PNG inverse'):
            self.load((record(10, payload, shape=('ia8', 64, 64)),), {7: payload, 10: payload}, {7: twin})

    @unittest.skipUnless(ROM.is_file(), 'US ROM is not available')
    def test_original_rom_records_equal_their_classified_twins(self):
        from scripts import texture_catalog
        from scripts import texture_unreferenced_inputs as inputs
        rom = rom_fixtures.read_rom(ROM)
        _, entries, _ = rom_fixtures.runtime_context(ROM, rom)
        # classified_contracts builds the whole extended catalog; here it takes the shared one.
        with patch.object(texture_catalog, 'load_extended', rom_fixtures.load_extended), \
                patch.object(t, 'load_profile_textures', rom_fixtures.load_profile_textures):
            classified = inputs.classified_contracts(ROOT, rom, entries)
        payloads = {entry.index: entry.data for entry in entries}
        contracts = unreferenced.load(ROOT, rom, entries, classified)
        self.assertEqual(tuple(contracts), unreferenced.RESOURCE_IDS)
        expected = {706: (364, 'model-sequence'), 707: (364, 'model-sequence'),
                    708: (364, 'model-sequence'), 709: (364, 'model-sequence'),
                    1026: (1027, 'cpu-texture-descriptor'), 3203: (3202, 'cpu-texture-descriptor'),
                    4019: (1209, 'cpu-texture-descriptor'), 4020: (1210, 'cpu-texture-descriptor'),
                    4034: (4032, 'model-material'), 4372: (4373, 'model-selector')}
        for resource, source in contracts.items():
            twin = source['evidence']['twin_resource']
            self.assertEqual((twin, source['evidence']['twin_family']), expected[resource])
            self.assertEqual(payloads[resource], payloads[twin])
            self.assertNotIn(resource, classified)
            self.assertIsNotNone(classified[twin]['consumer'])
            self.assertTrue(unreferenced.cpu.reversible(source, payloads[resource]))
        addresses = {twin: classified[twin]['consumer']['descriptor']['address']
                     for twin in (1027, 3202, 1209, 1210)}
        self.assertEqual(addresses, {1027: '0x80090E54', 3202: '0x8009119C',
                                     1209: '0x80090CEC', 1210: '0x80090CF8'})
        # The forged readings found in review must fail in the build path.
        for resource, fmt, width, height in ((4019, 'i4', 128, 64), (4019, 'i8', 64, 64),
                                             (1026, 'rgba32', 32, 32), (706, 'rgba16', 64, 32),
                                             (3203, 'rgba16', 64, 32)):
            forged = tuple((r[0], fmt, width, height, *r[4:]) if r[0] == resource else r
                           for r in unreferenced.RECORDS)
            with self.subTest(resource=resource, fmt=fmt), \
                    patch.object(unreferenced, 'RECORDS', forged), \
                    self.assertRaisesRegex(ValueError, 'contract differs from twin'):
                unreferenced.load(ROOT, rom, entries, classified)


if __name__ == '__main__':
    unittest.main()
