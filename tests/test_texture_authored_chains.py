"""Authored mip chains (RULING 6) are admitted by table and fail closed."""
import hashlib
import struct
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from scripts import (model_assets, rzip_gzip, rzip_pack, texture_assets as t, texture_build,
                     texture_mip_chain as chain, texture_authored_chains as chains)
import rom_fixtures

ROM = Path(__file__).resolve().parents[1] / 'roms/baserom.us.z64'
ROM_SHA1 = '4cbadd3c4e0729dec46af64ad018050eada4f47a'
EXPECTED = {1691: 659, 3101: 332, 4361: 1421, 4599: 881, 7717: 937, 7732: 1063, 7735: 1032,
            # Level-0 pitch measured from the stored odd-row exchange.
            980: 1174, 981: 1167, 982: 1037, 1181: 1431, 1258: 304, 1630: 1208, 1696: 597,
            1860: 818, 1971: 1134, 7663: 1319,
            # Ruling of 2026-12-24: near-twin geometry, and one RGBA16 chain.
            1706: 638, 890: 426}
TWIN_1707 = {'family': 'model-storage', 'format': 'ci8',
             'levels': chain.levels(chains.layout('ci8', 32, 16, 3))}


def grey(level, alpha=1):
    return (level << 11) | (level << 6) | (level << 1) | alpha


class SyntheticTests(unittest.TestCase):
    def test_size_forcing(self):
        self.assertEqual(chains.size_forced('ci8', 1888, None), [(32, 32, 4)])
        self.assertEqual(chains.size_forced('ci4', 1504, None), [(32, 64, 4)])
        self.assertEqual(chains.size_forced('ci8', 1216, (16, 32)), [(16, 32, 3)])
        # 1971's size admits four CI8 chains; only its stored row pitch selects one.
        self.assertEqual(len(chains.size_forced('ci8', 1856, None)), 4)
        self.assertEqual(chains.size_forced('ci4', 1888, None), [])

    def test_row_padding_must_be_zero(self):
        shape = chains.layout('ci8', 16, 32, 3)
        table = chain.levels(shape)
        payload = bytearray(chain.pixel_size(shape) + 512)
        level = table[2]  # 4x8 stored on 8-texel lines
        payload[level['offset'] + 6] = 1
        with self.assertRaises(ValueError):
            chains.level_grids(bytes(payload), 'ci8', table)

    def test_scrambled_ci4_palette_fails_the_order_test(self):
        width, height = 32, 64
        shape = chains.layout('ci4', width, height, 4)
        base = [[(y // 4 + x // 8) % 16 for x in range(width)] for y in range(height)]
        palette = struct.pack('>16H', *(grey(2 * i) for i in range(16)))
        payload = chain.generate(chain.pack_texels(base, 'ci4', width, height), palette, shape)
        grids = chains.level_grids(payload, 'ci4', chain.levels(shape))
        self.assertIsNotNone(chains.palette_evidence('ci4', payload, grids))
        words = struct.unpack('>16H', palette)
        scrambled = payload[:-32] + struct.pack('>16H', *(words[i * 7 % 16] for i in range(16)))
        self.assertIsNone(chains.palette_evidence('ci4', scrambled, grids))


@unittest.skipUnless(ROM.is_file(), 'US ROM is not available')
class RomTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rom = rom_fixtures.read_rom(ROM)
        if hashlib.sha1(cls.rom).hexdigest() != ROM_SHA1:
            raise unittest.SkipTest('unexpected ROM')
        cls.root = ROM.parents[1]
        cls.layout, cls.entries, _ = rom_fixtures.runtime_context(ROM, cls.rom)
        # Each forged row reloads the family, and every load parses the same model bank.
        rom_fixtures.share(cls, model_assets, 'load_model_bundles', 'parse_character_model_geometry')
        cls.contracts = chains.load(cls.root, cls.rom, cls.entries, {1707: TWIN_1707})

    def test_every_row_is_admitted_and_rebuilds_with_zlib(self):
        self.assertEqual(set(self.contracts), set(EXPECTED))
        start = self.layout['flat_assets_start']
        for entry in self.entries:
            if entry.index in self.contracts:
                stored = self.rom[start + entry.start:start + entry.end]
                self.assertEqual(len(stored), EXPECTED[entry.index])
                if entry.index != 890:  # GNU gzip stream
                    self.assertEqual(rzip_pack.encode_rzip_chunk(entry.data), stored, entry.index)
                contract = self.contracts[entry.index]
                self.assertEqual(contract['family'], 'authored-mip-chain')
                # Authored: the SDK generator does not reproduce the levels.
                shape = (chains.layout('rgba16', 32, 32, 5, 64) if entry.index == 890 else
                         chains.layout(contract['format'], *chains.CHAINS[entry.index][1:4]))
                with self.assertRaises(ValueError):
                    chain.recover(entry.data, shape)
        self.assertEqual(sum(EXPECTED.values()), 17578)

    def test_excluded_rows_are_left_to_their_owner(self):
        self.assertEqual(set(chains.load(self.root, self.rom, self.entries, {4361: None, 1707: TWIN_1707})),
                         set(EXPECTED) - {4361})

    def forged(self, resource, row):
        with mock.patch.dict(chains.CHAINS, {resource: row}), \
                mock.patch.dict(chains.REVIEW, {resource: 'forged'}):
            with self.assertRaises(ValueError):
                chains.load(self.root, self.rom, self.entries, {1707: TWIN_1707})

    def test_unclassified_payloads_are_not_admitted(self):
        self.forged(1971, ('ci8', 32, 32, 3, ()))       # size admits it, the row pitch does not
        self.forged(1971, ('ci8', 16, 64, 3, ()))
        self.forged(1706, ('ci8', 64, 8, 3, ()))        # size admits it, the twin's level table does not
        self.forged(1692, ('ci4', 64, 64, 1, ()))       # 0/1 mask, no palette
        self.forged(2987, ('ci8', 32, 32, 5, ()))       # RGBA16 leaf
        self.forged(7733, ('ci8', 32, 64, 1, ()))       # single-level CI8 image
        self.forged(4213, ('ci8', 32, 32, 5, ()))       # SDK-generated chain

    def test_1706_needs_the_proven_contract_of_its_twin(self):
        evidence = self.contracts[1706]['storage_evidence']['near_twin']
        self.assertEqual(evidence['basis'], 'near-twin of credited 1707')
        self.assertEqual((evidence['equal_colours'], evidence['texels']), ([430, 106, 26], [512, 128, 32]))
        self.assertEqual(chains.TWIN_FORCED, {1706: (1707, 'model-storage', (430, 106, 26))})
        for known in ((), {1707: None}, {1707: {**TWIN_1707, 'levels': []}},
                      {1707: {**TWIN_1707, 'family': 'authored-mip-chain'}}):
            with self.assertRaisesRegex(ValueError, 'twin 1707 has no contract'):
                chains.load(self.root, self.rom, self.entries, known)
        with mock.patch.object(chains, 'TWIN_FORCED', {}), self.assertRaisesRegex(ValueError, 'not forced'):
            chains.load(self.root, self.rom, self.entries, {1707: TWIN_1707})

    def test_rgba16_levels_are_authored_for_890_only(self):
        self.assertEqual(set(chains.RGBA16_CHAINS), {890})
        self.assertEqual(chains.FORMATS, ('ci4', 'ci8'))
        contract = self.contracts[890]
        self.assertEqual([level['visible_width'] for level in contract['levels']], [32, 16, 8, 4, 2])
        self.assertEqual(contract['zero_alignment'], {'offset': 2736, 'size': 16, 'alignment': 64})
        payload = bytearray(next(entry.data for entry in self.entries if entry.index == 890))
        payload[-1] = 1
        row = chains.RGBA16_CHAINS[890]
        forged = {890: row[:3] + (hashlib.sha1(payload).hexdigest(),) + row[4:]}
        with self.assertRaisesRegex(ValueError, 'reviewed payload'):
            chains.rgba16_contract(890, bytes(payload))
        with mock.patch.object(chains, 'RGBA16_CHAINS', forged), \
                self.assertRaisesRegex(ValueError, 'zero alignment'):
            chains.rgba16_contract(890, bytes(payload))

    def test_new_chains_rebuild_from_their_level_pngs(self):
        for resource, count, encoder in ((1706, 3, 'zlib'), (890, 5, 'gzip')):
            ordinal, entry = next((i, e) for i, e in enumerate(self.entries) if e.index == resource)
            start = self.layout['flat_assets_start']
            texture = t.TextureAsset(ordinal, start + entry.start, start + entry.end, entry.data)
            expected = texture_build.describe_texture(
                self.rom, texture, encoder=texture_build.ENCODERS[encoder], rom_sha1=ROM_SHA1,
                contract={'runtime_resource_id': resource, **self.contracts[resource]})
            self.assertEqual(len(expected['files']), count)
            with tempfile.TemporaryDirectory() as parent:
                directory = Path(parent) / 'inputs'
                texture_build.initialize_inputs(directory, expected, entry.data)
                if encoder == 'gzip':
                    try:
                        rzip_gzip.require_gnu_gzip()
                    except ValueError:  # Decode only; the pinned container runs the encoder.
                        planes = [texture_build.source_png((directory / name).read_bytes(), plane, decode=True)
                                  for name, plane, _, _ in texture_build.source_images(expected)[0]]
                        self.assertEqual(b''.join(planes) + bytes(16), entry.data)
                        continue
                self.assertEqual(texture_build.packed_texture(directory, expected)[0],
                                 self.rom[texture.rom_start:texture.rom_end])

    def test_forged_level_tables_and_formats_fail(self):
        self.forged(4361, ('ci8', 32, 32, 3, ((40, 18),)))
        self.forged(4599, ('ci8', 32, 16, 3, ((62, 4),)))
        self.forged(7732, ('ci8', 32, 64, 4, ((1, 6),)))
        self.forged(3101, ('ci4', 8, 32, 3, ((0, 22),)))
        self.forged(7717, ('ci8', 16, 32, 3, ((62, 4),)))  # another resource's descriptor


if __name__ == '__main__':
    unittest.main()
