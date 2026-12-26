"""Rows of the flat-referenced remainder are admitted by table and fail closed."""
import hashlib
import struct
import unittest
from pathlib import Path
from unittest import mock

from scripts import (model_assets, rzip_pack, texture_assets as t, texture_native,
                     texture_mip_chain as chain, texture_referenced_sources as refs)
import rom_fixtures

ROM = Path(__file__).resolve().parents[1] / 'roms/baserom.us.z64'
ROM_SHA1 = '4cbadd3c4e0729dec46af64ad018050eada4f47a'
EXPECTED_BYTES = 66080
EXPECTED_FAMILIES = {
    'character-descriptor-image': 15, 'indexed-source-image': 20, 'padded-row-source-image': 1,
    'mip-chain-storage': 3, 'cpu-glyph-twin': 4, 'menu-heading-artwork': 3,
    'bank-split-full-image': 1}


def grey(level, alpha=1):
    return (level << 11) | (level << 6) | (level << 1) | alpha


def rgba16_glyph(seed=0):
    """A 32x32 RGBA16 glyph in TMEM layout with no two equal neighbouring texels."""
    linear = struct.pack('>1024H', *(grey((x * 3 + y * 5 + seed) % 32) ^ (x << 6 & 0x7C0)
                                     for y in range(32) for x in range(32)))
    return texture_native.convert_row_layout(linear, t.ROW_LAYOUT_TMEM, 'ia16', 32, 32)


def twin_of(glyph, dx=1, dy=1):
    rows = refs.words16(glyph, 32, 32)
    linear = struct.pack('>960H', *(rows[min(y + dy, 31)][min(max(x + dx, 0), 31)]
                                    for y in range(30) for x in range(32)))
    return texture_native.convert_row_layout(linear, t.ROW_LAYOUT_TMEM, 'ia16', 32, 30)


GLYPH_CONTRACT = {'family': 'cpu-glyph-selector', 'format': 'rgba16', 'width': 32,
                  'height': 32, 'source_origin': 'bottom-left'}


class SyntheticTests(unittest.TestCase):
    def test_tables_are_disjoint_and_reviewed(self):
        ids = refs.table_ids()
        self.assertEqual(len(ids), 47)
        with mock.patch.dict(refs.SOURCE_IMAGES, {817: (32, 64)}):
            with self.assertRaises(ValueError):
                refs.table_ids()

    def test_glyph_twin_needs_the_reviewed_offset_and_glyph(self):
        glyph = rgba16_glyph()
        others = {g: rgba16_glyph(7 * (i + 1)) for i, g in enumerate(refs.C_GLYPHS)}
        candidates = {**others, 1689: glyph}
        contract = refs.twin_contract(1688, twin_of(glyph), GLYPH_CONTRACT, glyph, candidates)
        self.assertEqual((contract['format'], contract['width'], contract['height']), ('rgba16', 32, 30))
        with self.assertRaises(ValueError):
            refs.twin_contract(1688, twin_of(glyph, 0, 1), GLYPH_CONTRACT, glyph, candidates)
        with self.assertRaises(ValueError):  # another glyph repeats it better
            refs.twin_contract(1688, twin_of(others[2985]), GLYPH_CONTRACT, glyph, candidates)
        with self.assertRaises(ValueError):
            refs.twin_contract(1688, twin_of(glyph), dict(GLYPH_CONTRACT, family='hud-selector'),
                               glyph, candidates)
        with self.assertRaises(ValueError):
            refs.twin_contract(1688, twin_of(glyph), None, glyph, candidates)

    def test_padded_rows_must_be_zero(self):
        width, height = 48, 44
        linear = bytearray((y // 4 + (x * 3 // 44)) % 30 + 1 if x < 44 else 0
                           for y in range(height) for x in range(width))
        words = [grey(i) if i in set(linear) else 0x0842 for i in range(256)]
        payload = t.convert_ci8_row_layout(bytes(linear), t.ROW_LAYOUT_TMEM, width, height)
        payload += struct.pack('>256H', *words)
        with mock.patch.dict(refs.REVIEW, {9999: 'synthetic'}):
            contract = refs.padded_contract(9999, payload, (44, 44))
            self.assertEqual(contract['width'], 48)
            linear[5 * 48 + 46] = 3
            bad = t.convert_ci8_row_layout(bytes(linear), t.ROW_LAYOUT_TMEM, width, height)
            with self.assertRaises(ValueError):
                refs.padded_contract(9999, bad + payload[-512:], (44, 44))

    def test_mip_chain_must_regenerate_under_exactly_its_layout(self):
        layout = refs.EXTRA_LAYOUTS['ci8-64x16-4']
        base = bytes((x // 4 + y * 3) % 16 for y in range(16) for x in range(64))
        palette = struct.pack('>256H', *([grey(2 * i) for i in range(16)] + [0] * 240))
        payload = chain.generate(base, palette, layout)
        proofs = [{'loaded_levels': 3}]
        contract = refs.chain_contract(3829, payload, 'ci8-64x16-4', proofs)
        self.assertEqual(contract['consumer']['unloaded_levels_regenerated'], [3])
        forged = bytearray(payload)
        forged[1344] ^= 1  # the unloaded fourth level
        with self.assertRaises(ValueError):
            refs.chain_contract(3829, bytes(forged), 'ci8-64x16-4', proofs)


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
        cls.contracts = refs.load(cls.root, cls.rom, cls.entries, ())

    def test_every_row_is_admitted_and_rebuilds_with_zlib(self):
        self.assertEqual(set(self.contracts), refs.table_ids())
        families = {}
        total = 0
        start = self.layout['flat_assets_start']
        for entry in self.entries:
            if entry.index in self.contracts:
                families[self.contracts[entry.index]['family']] = families.get(
                    self.contracts[entry.index]['family'], 0) + 1
                stored = self.rom[start + entry.start:start + entry.end]
                self.assertEqual(rzip_pack.encode_rzip_chunk(entry.data), stored, entry.index)
                total += len(stored)
        self.assertEqual(families, EXPECTED_FAMILIES)
        self.assertEqual(total, EXPECTED_BYTES)

    def test_excluded_rows_are_left_to_their_owner(self):
        result = refs.load(self.root, self.rom, self.entries, {817, 3018})
        self.assertEqual(set(result), refs.table_ids() - {817, 3018})

    def forged(self, table, key, value):
        with mock.patch.dict(table, {key: value}):
            with self.assertRaises(ValueError):
                refs.load(self.root, self.rom, self.entries, ())

    def test_forged_descriptor_rows_fail(self):
        self.forged(refs.DESCRIPTOR_IMAGES, 4362, ((32, 32), ((119, 18, 10, 18),)))
        self.forged(refs.DESCRIPTOR_IMAGES, 817, ((64, 32), ((105, 6, 7, 5),)))
        self.forged(refs.DESCRIPTOR_IMAGES, 4736, ((32, 32), ((22, 10, 6, 2),)))
        self.forged(refs.DECLARED_ONLY, 944, ((32, 32), ((7, 3),)))

    def test_forged_source_geometry_fails(self):
        self.forged(refs.SOURCE_IMAGES, 7718, (64, 32))
        self.forged(refs.SOURCE_IMAGES, 1972, (32, 64))
        self.forged(refs.SOURCE_IMAGES, 1962, (16, 64))

    def test_forged_chain_layouts_fail(self):
        self.forged(refs.MIP_CHAINS, 3829, 'ci8-32x32-5')
        self.forged(refs.MIP_CHAINS, 4221, 'ci8-64x16-4')
        # 1688 has the size of a ci8-32x32-5 chain but does not regenerate.
        payload = next(e.data for e in self.entries if e.index == 1688)
        with self.assertRaises(ValueError):
            refs.chain_contract(1688, payload, 'ci8-32x32-5', [{'loaded_levels': 4}])

    def test_forged_twins_fail(self):
        self.forged(refs.GLYPH_TWINS, 1688, 2985)
        self.forged(refs.GLYPH_TWINS, 2984, 3744)

    def test_review_f1_cross_glyph_pairings_fail(self):
        # Admitted by the old majority threshold (cross-glyph agreement 0.46-0.51).
        self.forged(refs.GLYPH_TWINS, 2984, 4695)
        self.forged(refs.GLYPH_TWINS, 4694, 3744)

    def test_review_f1_noise_twin_fails_the_majority_bound(self):
        # 7234 (a catalogued CI8 model texture) had a unique argmax at 0.4%.
        self.forged(refs.GLYPH_TWINS, 7234, 3744)

    def test_review_f2_forged_headings_fail(self):
        # 4,096-byte payloads that RGBA32 encodes losslessly but that are no heading.
        for resource in (1692, 4194, 3775):
            with self.subTest(resource=resource):
                headings = refs.HEADINGS + (('forged', 'forged', (resource,)),)
                with mock.patch.object(refs, 'HEADINGS', headings):
                    with self.assertRaises(ValueError):
                        refs.load(self.root, self.rom, self.entries, ())
        for tiles in ((1692, 4194), (4194, 3775), (1976, 1692), (1976, 1977)):
            with self.subTest(tiles=tiles):
                with self.assertRaises(ValueError):
                    refs.heading_seams(tiles, {e.index: e.data for e in self.entries})
        with mock.patch.object(refs, 'HEADINGS', (('bats', 'BATS', (1974, 1976, 1975)),)):
            with self.assertRaises(ValueError):  # wrong tile order breaks a seam
                refs.load(self.root, self.rom, self.entries, ())

    def test_review_f3_forged_visible_width_fails(self):
        self.forged(refs.PADDED_IMAGES, 4193, (46, 44))
        self.forged(refs.PADDED_IMAGES, 4193, (40, 44))

    def test_split_image_must_be_in_the_bank_list(self):
        with mock.patch.dict(refs.SPLIT_IMAGES, {3017: 'not a long image'}):
            with self.assertRaises(ValueError):
                refs.load(self.root, self.rom, self.entries, ())


if __name__ == '__main__':
    unittest.main()
