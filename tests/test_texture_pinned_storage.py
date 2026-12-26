"""Flats 2647, 2687 and 3811 and the five empty slots: forms of the ruling of 2026-12-25, for the named resources only."""
import copy
import hashlib
import json
import tempfile
import unittest
from pathlib import Path

from scripts import (rzip_gzip, texture_assets as t, texture_build as build,
                     texture_pinned_storage as storage)
import rom_fixtures

ROOT = Path(__file__).resolve().parents[1]
ROM = ROOT / 'roms/baserom.us.z64'
ROM_SHA1 = '4cbadd3c4e0729dec46af64ad018050eada4f47a'
SLOTS = (1035, 1036, 1208, 3062, 4018)
SLOT_BYTES = bytes.fromhex('00000001630000')
ZLIB = build.ENCODERS['zlib']


def gnu_gzip():
    try:
        rzip_gzip.require_gnu_gzip()
    except ValueError:
        return False
    return True


def named(resource, contract):
    return {'identity': 'runtime-resource', 'runtime_resource_id': resource, **contract}


def slot(resource=1035, payload=b'\0', stored=SLOT_BYTES, **changes):
    texture = t.TextureAsset(7, 0, len(stored), payload)
    contract = {**named(resource, storage.slot_contract(1035, b'\0')), **changes}
    return build.describe_texture(stored, texture, encoder=ZLIB, contract=contract)


class EmptySlotTests(unittest.TestCase):
    def test_the_byte_is_generated_and_no_source_holds_it(self):
        for resource in SLOTS:
            expected = slot(resource)
            with self.subTest(resource=resource), tempfile.TemporaryDirectory() as parent:
                directory = Path(parent) / 'inputs'
                build.initialize_inputs(directory, expected, b'\0')
                self.assertEqual([path.name for path in directory.iterdir()], ['manifest.json'])
                packed, hashes = build.packed_texture(directory, expected)
                self.assertEqual((packed, set(hashes)), (SLOT_BYTES, {'manifest.json'}))
        self.assertEqual(t.EMPTY_SLOT_RESOURCES, set(SLOTS))

    def test_other_resources_and_other_content_are_refused(self):
        for resource, payload in ((1034, b'\0'), (1767, b'\0'), (3811, b'\0'), (1035, b'\1'), (1035, b'\0\0'),
                                  (1035, b''), (1035, None)):
            with self.subTest(resource=resource, payload=payload):
                with self.assertRaises(ValueError):
                    storage.slot_contract(resource, payload)
                if payload is not None:
                    with self.assertRaisesRegex(ValueError, 'named resources of one zero byte'):
                        slot(resource, payload)

    def test_a_changed_manifest_is_refused(self):
        for change in ({'files': ['0007.ci4.png']}, {'decoded_size': 2}, {'file': 'x.png'}):
            with self.subTest(change=change), self.assertRaises(ValueError):
                build.source_images({**slot(), **change})
        expected = slot()
        expected['source_contract']['runtime_resource_id'] = 1034
        with self.assertRaisesRegex(ValueError, 'named resources'):
            build.source_images(expected)


class CitedTileTests(unittest.TestCase):
    def test_the_cited_tiles_give_the_six_planes(self):
        self.assertEqual([(p['tile'], p['format'], p['offset'], p['visible_width'], p['visible_height'], p['bytes'])
                          for p in storage.planes()],
                         [(1, 'ci8', 0, 32, 32, 1024), (2, 'ci8', 1024, 16, 16, 256), (3, 'ci8', 1280, 8, 8, 64),
                          (4, 'ci8', 1344, 4, 4, 32), (5, 'ci8', 1376, 2, 2, 16), (0, 'ia4', 1392, 16, 16, 128)])

    def test_the_zero_fill_belongs_to_2687(self):
        self.assertEqual(t.ZERO_FILL_RESOURCES, {2687: (1520, 1040)})
        expected = {'schema_version': 4, 'source_contract': named(2687, {'zero_fill': {'offset': 1520, 'size': 1040}})}
        self.assertEqual(build.alignment_padding(expected, 1520), bytes(1040))
        for contract, schema, pixels in (
                (named(2689, {'zero_fill': {'offset': 1520, 'size': 1040}}), 4, 1520),
                (named(2687, {'zero_fill': {'offset': 1520, 'size': 1056}}), 4, 1520),
                (named(2687, {'zero_fill': {'offset': 1392, 'size': 1040}}), 4, 1392),
                (named(2687, {'zero_fill': {'offset': 1520, 'size': 1040}}), 4, 1392),
                (named(2687, {'zero_fill': {'offset': 1520, 'size': 1040}}), 3, 1520),
                (named(2687, {'zero_fill': {'offset': 1520, 'size': 1040}, 'zero_alignment': {}}), 4, 1520)):
            with self.subTest(contract=contract, schema=schema), self.assertRaisesRegex(ValueError, 'named resources'):
                build.alignment_padding({'schema_version': schema, 'source_contract': contract}, pixels)
        # The gate of all other textures is unchanged: 64 zeros or more are no alignment.
        with self.assertRaisesRegex(ValueError, 'invalid texture zero alignment'):
            build.alignment_padding({'schema_version': 4, 'source_contract': named(
                2687, {'format': 'ci8', 'zero_alignment': {'offset': 1520, 'size': 1040, 'alignment': 64}})}, 1520)


@unittest.skipUnless(ROM.is_file(), 'US ROM is not available')
class RomTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = rom_fixtures.read_rom(ROM)
        if hashlib.sha1(cls.rom).hexdigest() != ROM_SHA1:
            raise unittest.SkipTest('unexpected ROM')
        cls.layout, cls.entries, _ = rom_fixtures.runtime_context(ROM, cls.rom)
        cls.by_id = {entry.index: (ordinal, entry) for ordinal, entry in enumerate(cls.entries)}
        cls.contracts = storage.load(ROOT, cls.rom, cls.entries, {})
        cls.payload = cls.by_id[2687][1].data

    def expected(self, resource, encoder='zlib'):
        ordinal, entry = self.by_id[resource]
        start = self.layout['flat_assets_start']
        texture = t.TextureAsset(ordinal, start + entry.start, start + entry.end, entry.data)
        return texture, build.describe_texture(self.rom, texture, encoder=build.ENCODERS[encoder], rom_sha1=ROM_SHA1,
                                               contract=named(resource, self.contracts[resource]))

    def test_real_build_path_reproduces_every_stored_stream(self):
        gnu = gnu_gzip()
        encoders = json.loads((ROOT / build.ENCODER_CONTRACT).read_text())['encoders']
        self.assertEqual(set(self.contracts), {2647, 2687, 3811, *SLOTS})
        for resource in self.contracts:
            encoder = 'gzip' if resource == 2647 else 'zlib'
            texture, expected = self.expected(resource, encoder)
            stored = self.rom[texture.rom_start:texture.rom_end]
            self.assertEqual(encoders[f'{texture.flat_index:04d}'], encoder)
            self.assertEqual(len(stored), {2647: 24, 2687: 915, 3811: 53}.get(resource, 7))
            with self.subTest(resource=resource), tempfile.TemporaryDirectory() as parent:
                directory = Path(parent) / 'inputs'
                build.initialize_inputs(directory, expected, texture.payload)
                if encoder == 'gzip' and not gnu:
                    continue  # The pinned container runs this encoder.
                self.assertEqual(build.packed_texture(directory, expected)[0], stored)

    def test_2687_states_what_is_not_known(self):
        contract = self.contracts[2687]
        evidence = contract['storage_evidence']
        self.assertIsNone(contract['consumer'])
        self.assertEqual((evidence['cited']['build'], evidence['loaded_bytes'], evidence['level_0_indices']),
                         ('ECTS', 1648, 57))
        for text in ('no US consumer', '912 of the 1,040', 'all zero', 'RGBA16', 'no reduction of level 0'):
            self.assertIn(text, evidence['scope'])
        # The load ends 128 bytes behind the detail plane.
        self.assertEqual(evidence['loaded_bytes'] - contract['zero_fill']['offset'], 1040 - 912)

    def test_2687_lower_levels_hold_one_index(self):
        self.assertEqual([set(self.payload[level['offset']:level['offset'] + level['bytes']])
                          for level in self.contracts[2687]['levels'][1:5]], [{57}, {57}, {57, 0}, {57, 0}])

    def test_changed_payloads_and_other_resources_are_refused(self):
        for offset in (0, 1392, 1520, 2559, 2560, 3071):
            changed = bytearray(self.payload)
            changed[offset] ^= 1
            with self.subTest(offset=offset), self.assertRaisesRegex(ValueError, 'reviewed payload'):
                storage.detail_contract(2687, bytes(changed))
        for payload in (self.payload[:-16], self.payload + bytes(16)):
            with self.assertRaisesRegex(ValueError, 'reviewed payload'):
                storage.detail_contract(2687, payload)
        with self.assertRaisesRegex(ValueError, 'approved for 2687 only'):
            storage.detail_contract(2689, self.payload)
        with self.assertRaisesRegex(ValueError, 'missing'):
            storage.detail_contract(2687, None)
        with self.assertRaisesRegex(ValueError, 'already has a contract'):
            storage.load(ROOT, self.rom, self.entries, {1208: None})

    def test_other_geometry_or_a_changed_png_is_refused(self):
        texture, expected = self.expected(2687)
        for level, key, value in ((5, 'height', 32), (5, 'format', 'ci4'), (4, 'offset', 1392)):
            altered = copy.deepcopy(expected)
            altered['source_contract']['levels'][level][key] = value
            with self.subTest(level=level, key=key), self.assertRaises(ValueError):
                build.source_images(altered)
        with tempfile.TemporaryDirectory() as parent:
            directory = Path(parent) / 'inputs'
            build.initialize_inputs(directory, expected, texture.payload)
            name, plane, offset, size = build.source_images(expected)[0][-1]
            changed = bytearray(texture.payload[offset:offset + size])
            changed[0] ^= 0x10
            (directory / name).write_bytes(build.source_png(bytes(changed), plane))
            with self.assertRaisesRegex(ValueError, 'no longer reconstructs'):
                build.packed_texture(directory, expected)

    def test_3811_states_what_is_inferred_and_what_speaks_against_it(self):
        contract = self.contracts[3811]
        self.assertIsNone(contract['consumer'])
        for text in ('CI8 format is inferred', '32x16 size is inferred', 'number of levels is inferred',
                     'no consumer is known', 'other layouts are not excluded', 'another picture than level 1'):
            self.assertIn(text, contract['storage_evidence']['scope'])
        self.assertEqual([(p['visible_width'], p['visible_height'], p['offset']) for p in contract['levels']],
                         [(32, 16, 0), (16, 8, 512), (8, 4, 640), (4, 2, 672)])
        self.assertEqual(contract['storage_evidence']['texels_set'], [94, 11, 3, 0])

    def test_3811_the_common_16x32_layout_leaves_texels_in_the_row_padding(self):
        payload = self.by_id[3811][1].data
        self.assertEqual(len(storage.CHAIN_FITS), 7)
        for reading in storage.CHAIN_FITS:
            levels = storage.chain.levels(storage.authored.layout('ci8', *reading, alignment=64))
            with self.subTest(reading=reading):
                if reading == (16, 32, 3):
                    with self.assertRaisesRegex(ValueError, 'row padding'):
                        storage.authored.level_grids(payload, 'ci8', levels)
                else:
                    storage.authored.level_grids(payload, 'ci8', levels)

    def test_3811_refuses_other_bytes_and_another_palette(self):
        payloads = {resource: entry.data for resource, (_, entry) in self.by_id.items()}
        payload = payloads[3811]
        self.assertEqual(storage.chain_contract(payload, payloads), self.contracts[3811])
        for changed in (payload[:-1] + b'\0', payload + b'\0', b'\1' + payload[1:]):
            with self.assertRaisesRegex(ValueError, 'reviewed payload'):
                storage.chain_contract(changed, payloads)
        with self.assertRaisesRegex(ValueError, 'missing'):
            storage.chain_contract(None, payloads)
        for other in (None, bytes(1024)):
            with self.assertRaisesRegex(ValueError, 'no longer that of 3436'):
                storage.chain_contract(payload, {**payloads, 3436: other})

    def test_2647_claims_no_format_and_no_picture(self):
        texture, expected = self.expected(2647)
        contract = self.contracts[2647]
        self.assertEqual([contract[key] for key in ('form', 'format', 'purpose', 'consumer')],
                         ['unidentified_data', None, None, None])
        self.assertFalse({'width', 'height', 'levels', 'row_layout'} & contract.keys())
        for text in ('unidentified', 'format is unknown', 'purpose is unknown', 'no picture'):
            self.assertIn(text, contract['storage_evidence']['scope'])
        self.assertEqual((expected['schema_version'], expected['files']), (6, []))
        self.assertEqual([(i, value) for i, value in enumerate(texture.payload) if value],
                         [(979, 5), (988, 14), (1000, 3)])
        self.assertEqual(build.unidentified_payload(contract), texture.payload)
        with tempfile.TemporaryDirectory() as parent:
            directory = Path(parent) / 'inputs'
            build.initialize_inputs(directory, expected, texture.payload)
            self.assertEqual([path.name for path in directory.iterdir()], ['manifest.json'])

    def test_the_unidentified_form_is_refused_for_other_content_and_resources(self):
        self.assertEqual(set(t.UNIDENTIFIED_RESOURCES), {2647})
        texture, expected = self.expected(2647)
        contract = expected['source_contract']
        with self.assertRaisesRegex(ValueError, 'approved for 2647 only'):
            storage.unidentified_contract(2484, texture.payload)
        for payload in (None, bytes(1024), texture.payload[:-1], b'\1' + texture.payload[1:]):
            with self.subTest(payload=payload and payload[:1]), self.assertRaises(ValueError):
                storage.unidentified_contract(2647, payload)
        for change in ({'runtime_resource_id': 2484}, {'decoded_size': 1025}, {'format': 'i8'},
                       {'width': 32, 'height': 32}, {'nonzero_bytes': contract['nonzero_bytes'][:2]},
                       {'nonzero_bytes': [{'offset': 979, 'value': 6}, *contract['nonzero_bytes'][1:]]}):
            with self.subTest(change=change), self.assertRaisesRegex(ValueError, 'one named resource'):
                build.source_images({**expected, 'source_contract': {**contract, **change}})
        blank = t.TextureAsset(texture.flat_index, texture.rom_start, texture.rom_end, bytes(1024))
        with self.assertRaisesRegex(ValueError, 'one named resource'):
            build.describe_texture(self.rom, blank, encoder=ZLIB, contract=contract)

    def test_the_slots_are_not_the_two_empty_table_entries(self):
        self.assertFalse({1767, 1768} & set(self.by_id))


if __name__ == '__main__':
    unittest.main()
