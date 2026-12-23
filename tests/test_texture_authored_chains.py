"""Authored mip chains (RULING 6) are admitted by table and fail closed."""
import hashlib
import struct
import unittest
from pathlib import Path
from unittest import mock

from scripts import (rzip_pack, texture_assets as t, texture_catalog,
                     texture_mip_chain as chain, texture_authored_chains as chains)

ROM = Path(__file__).resolve().parents[1] / 'roms/baserom.us.z64'
ROM_SHA1 = '4cbadd3c4e0729dec46af64ad018050eada4f47a'
EXPECTED = {1691: 659, 3101: 332, 4361: 1421, 4599: 881, 7717: 937, 7732: 1063, 7735: 1032,
            # Level-0 pitch measured from the stored odd-row exchange.
            980: 1174, 981: 1167, 982: 1037, 1181: 1431, 1258: 304, 1630: 1208, 1696: 597,
            1860: 818, 1971: 1134, 7663: 1319}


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
        cls.rom = ROM.read_bytes()
        if hashlib.sha1(cls.rom).hexdigest() != ROM_SHA1:
            raise unittest.SkipTest('unexpected ROM')
        cls.root = ROM.parents[1]
        cls.layout, cls.entries, _ = texture_catalog.runtime_context(ROM, cls.rom)
        cls.contracts = chains.load(cls.root, cls.rom, cls.entries, ())

    def test_every_row_is_admitted_and_rebuilds_with_zlib(self):
        self.assertEqual(set(self.contracts), set(EXPECTED))
        start = self.layout['flat_assets_start']
        for entry in self.entries:
            if entry.index in self.contracts:
                stored = self.rom[start + entry.start:start + entry.end]
                self.assertEqual(len(stored), EXPECTED[entry.index])
                self.assertEqual(rzip_pack.encode_rzip_chunk(entry.data), stored, entry.index)
                contract = self.contracts[entry.index]
                self.assertEqual(contract['family'], 'authored-mip-chain')
                # Authored: the SDK generator does not reproduce the levels.
                shape = chains.layout(contract['format'], *chains.CHAINS[entry.index][1:4])
                with self.assertRaises(ValueError):
                    chain.recover(entry.data, shape)
        self.assertEqual(sum(EXPECTED.values()), 16514)

    def test_excluded_rows_are_left_to_their_owner(self):
        self.assertEqual(set(chains.load(self.root, self.rom, self.entries, {4361})),
                         set(EXPECTED) - {4361})

    def forged(self, resource, row):
        with mock.patch.dict(chains.CHAINS, {resource: row}), \
                mock.patch.dict(chains.REVIEW, {resource: 'forged'}):
            with self.assertRaises(ValueError):
                chains.load(self.root, self.rom, self.entries, ())

    def test_unclassified_payloads_are_not_admitted(self):
        self.forged(1971, ('ci8', 32, 32, 3, ()))       # size admits it, the row pitch does not
        self.forged(1971, ('ci8', 16, 64, 3, ()))
        self.forged(1706, ('ci8', 32, 16, 3, ()))       # size admits three chains, pitch unmeasured
        self.forged(1692, ('ci4', 64, 64, 1, ()))       # 0/1 mask, no palette
        self.forged(2987, ('ci8', 32, 32, 5, ()))       # RGBA16 leaf
        self.forged(7733, ('ci8', 32, 64, 1, ()))       # single-level CI8 image
        self.forged(4213, ('ci8', 32, 32, 5, ()))       # SDK-generated chain

    def test_forged_level_tables_and_formats_fail(self):
        self.forged(4361, ('ci8', 32, 32, 3, ((40, 18),)))
        self.forged(4599, ('ci8', 32, 16, 3, ((62, 4),)))
        self.forged(7732, ('ci8', 32, 64, 4, ((1, 6),)))
        self.forged(3101, ('ci4', 8, 32, 3, ((0, 22),)))
        self.forged(7717, ('ci8', 16, 32, 3, ((62, 4),)))  # another resource's descriptor


if __name__ == '__main__':
    unittest.main()
