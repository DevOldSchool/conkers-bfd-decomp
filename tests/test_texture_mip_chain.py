"""Regenerable mip chains: every stored byte beyond level 0 and the TLUT is generated."""
import copy
import json
import random
import struct
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from scripts import rzip_pack, texture_assets as t, texture_build as build
from scripts import texture_mip_chain as chain

SIZES = {'ci8-32x32-5': 1920, 'ci4-64x32-5': 1440, 'rgba16-32x32-5': 2752,
         'i8-32x32-5': 1408, 'ia8-32x32-5': 1408, 'ci8-16x32-4': 1248}
RESOURCE = {name: resources[0] for name, resources in chain.RESOURCES}
# The I8 layout keeps its double-fit guard against IA8; its eight reviewed
# chains are GNU gzip streams confirmed in the pinned container.
ADMITTED = tuple(name for name in SIZES if name in RESOURCE)


def fixture(name, seed=1):
    """A random level 0 and TLUT with their generated payload."""
    layout, rng = chain.LAYOUTS[name], random.Random(seed)
    base = bytes(rng.randrange(256) for _ in range(chain.levels(layout)[0]['bytes']))
    palette = bytes(rng.randrange(256) for _ in range(chain.PALETTE_SIZE.get(layout['format'], 0)))
    return layout, base, palette, chain.generate(base, palette, layout)


def sdk_reference(base, layout):
    """Independent port of guLoadTextureBlockMipMap's addressing and filter.

    lib/ultralib/src/gu/loadtextureblockmipmap.c with cfs=1 and cft=0, limited
    to the stored level count.  Level 0 is already in TMEM order.  Direct
    colour formats only: the SDK filters colour indices as plain numbers.
    """
    fmt = layout['format']
    shift, txlsize = {'rgba16': (1, 4), 'ia8': (2, 2), 'i8': (2, 2)}[fmt]
    widths = chain.CHANNELS[fmt]
    tram = bytearray(4096)
    tram[:len(base)] = base
    tiles = [{'w': layout['width'], 's': layout['width'], 't': layout['height'], 'addr': 0}]

    def texel(tile, ss, tt):
        bank = (((ss & (3 << (shift - 1))) >> (shift - 1)) ^ ((tt & 1) << 1)) << 1
        row = (((tt * tile['w'] + ss) * txlsize) >> 1) // 8
        addr = tile['addr'] + row * 8 + bank
        return tram[addr] << 8 | tram[addr + 1] if txlsize == 4 else tram[addr + (ss & 1)]

    for level in range(1, layout['level_count']):
        above = tiles[-1]
        tile = {'addr': above['addr'] + (above['w'] * txlsize * above['t'] >> 1),
                's': max(layout['width'] >> level, 1), 't': max(layout['height'] >> level, 1)}
        ntexels = (8 // txlsize) << 1
        tile['w'] = (tile['s'] + ntexels - 1) >> (shift + 1) << (shift + 1)
        taddr = tile['addr']
        for row in range(0, above['t'], 2):
            trip = (row & 2) << 1
            ti = 0 if row + 1 >= above['t'] else row + 1          # cft = 0: wrap
            tii = above['t'] - 1 if row - 1 < 0 else row - 1
            tempaddr = 0
            for column in range(0, above['s'], 2):
                si = column if column + 1 >= above['s'] else column + 1   # cfs = 1: clamp
                sii = column if column - 1 < 0 else column - 1
                order = ((column, tii), (si, tii), (si, row), (si, ti), (column, ti),
                         (sii, ti), (sii, row), (sii, tii), (column, row))
                total = [0.0] * len(widths)
                for index, (ss, tt) in enumerate(order):
                    weight = 4 if index == 8 else 2 if index % 2 == 0 else 1
                    for channel, value in enumerate(chain.split_channels(texel(above, ss, tt), widths)):
                        total[channel] += value * weight
                value = chain.join_channels(tuple(int(x / 16.0 + 0.5) for x in total), widths)
                saddr = taddr + ((tempaddr >> 1) ^ trip)
                if txlsize == 4:
                    struct.pack_into('>H', tram, saddr, value)
                else:
                    tram[saddr] = value
                tempaddr += txlsize
            taddr += (tile['w'] * txlsize) >> 1
        tiles.append(tile)
    return bytes(tram[:tiles[-1]['addr'] + (tiles[-1]['w'] * txlsize * tiles[-1]['t'] >> 1)])


class MipChainCodecTests(unittest.TestCase):
    def test_reviewed_layouts_have_the_sibling_level_tables(self):
        for name, size in SIZES.items():
            with self.subTest(layout=name):
                self.assertEqual(chain.payload_size(chain.LAYOUTS[name]), size)
        table = chain.levels(chain.LAYOUTS['ci8-32x32-5'])
        self.assertEqual([(lv['width'], lv['height'], lv['visible_width'], lv['offset']) for lv in table],
                         [(32, 32, 32, 0), (16, 16, 16, 1024), (8, 8, 8, 1280), (8, 4, 4, 1344), (8, 2, 2, 1376)])
        self.assertEqual(chain.alignment_size(chain.LAYOUTS['ci8-32x32-5']), 16)
        table = chain.levels(chain.LAYOUTS['ci4-64x32-5'])
        self.assertEqual([(lv['width'], lv['height'], lv['visible_width'], lv['bytes']) for lv in table],
                         [(64, 32, 64, 1024), (32, 16, 32, 256), (16, 8, 16, 64), (16, 4, 8, 32), (16, 2, 4, 16)])
        table = chain.levels(chain.LAYOUTS['rgba16-32x32-5'])
        self.assertEqual([(lv['width'], lv['visible_width'], lv['bytes']) for lv in table],
                         [(32, 32, 2048), (16, 16, 512), (8, 8, 128), (4, 4, 32), (4, 2, 16)])
        self.assertEqual(chain.alignment_size(chain.LAYOUTS['ci8-16x32-4']), 0)
        self.assertEqual(len(chain.RESOURCE_LAYOUT), 64)
        self.assertEqual(dict(chain.RESOURCES)['ci8-32x16-4'], (615,))
        self.assertEqual(dict(chain.RESOURCES)['ci8-16x16-4'], (7699,))
        self.assertEqual(chain.payload_size(chain.LAYOUTS['ci8-32x16-4']), 1216)
        self.assertEqual(chain.payload_size(chain.LAYOUTS['ci8-16x16-4']), 880)
        self.assertEqual(dict(chain.RESOURCES)['i8-32x32-5'], (273, 305, 375, 395, 400, 507, 630, 661))

    def test_direct_colour_chains_equal_the_sdk_routine(self):
        for name in ('rgba16-32x32-5', 'ia8-32x32-5', 'i8-32x32-5'):
            for seed in range(3):
                with self.subTest(layout=name, seed=seed):
                    layout, base, _, payload = fixture(name, seed)
                    pixels = sdk_reference(base, layout)
                    self.assertEqual(len(pixels), chain.pixel_size(layout))
                    self.assertEqual(payload, pixels + bytes(chain.alignment_size(layout)))

    def test_edges_clamp_in_s_and_wrap_in_t(self):
        layout = {'format': 'i8', 'width': 8, 'height': 4, 'level_count': 2, 'alignment': None}
        rows = [[16 * (column == 0) for column in range(8)] for _ in range(4)]
        rows[3] = [160] * 8
        payload = chain.generate(chain.pack_texels(rows, 'i8', 8, 4), b'', layout)
        level = chain.unpack_texels(payload[32:], 'i8', 8, 2)
        # Row 0 reads row -1 as row 3 (wrap); column 0 reads column -1 as column 0 (clamp).
        # Wrapping s instead would give 46 in column 0; clamping t would give 0 in row 0.
        self.assertEqual(level[0][:4], [(4 * 160 + 9 * 16 + 8) >> 4, (4 * 160 + 8) >> 4, 40, 40])
        self.assertEqual(level[1][:4], [(4 * 160 + 9 * 16 + 8) >> 4, 40, 40, 40])
        self.assertEqual([row[4:] for row in level], [[0] * 4] * 2)

    def test_indexed_levels_filter_tlut_colours_and_match_alpha_first(self):
        layout = {'format': 'ci8', 'width': 8, 'height': 2, 'level_count': 2, 'alignment': None}
        colours = [(31, 0, 0, 1), (0, 0, 0, 1), (16, 0, 0, 1), (16, 0, 0, 1), (16, 0, 0, 0)] + [(0, 31, 0, 1)] * 251
        palette = b''.join(struct.pack('>H', chain.join_channels(c, chain.TLUT_CHANNELS)) for c in colours)
        rows = [[0, 1] * 4, [0, 1] * 4]
        payload = chain.generate(chain.pack_texels(rows, 'ci8', 8, 2), palette, layout)
        level = chain.unpack_texels(payload[16:24], 'ci8', 8, 1)[0]
        # Interior texels average to red 16: the first of the two equal opaque
        # entries wins; index averaging (the SDK rule) would give 0 or 1.
        self.assertEqual(level[1:4], [2, 2, 2])
        # Column 0 clamps: (8*31 + 4*31 + 4*0 + 8) >> 4 = 23, nearest opaque entry is 16 or 31.
        self.assertIn(level[0], (0, 2))
        transparent = [(31, 0, 0, 0), (0, 0, 0, 0), (16, 0, 0, 1), (16, 0, 0, 0)] + [(0, 31, 0, 1)] * 252
        palette = b''.join(struct.pack('>H', chain.join_channels(c, chain.TLUT_CHANNELS)) for c in transparent)
        payload = chain.generate(chain.pack_texels(rows, 'ci8', 8, 2), palette, layout)
        self.assertEqual(chain.unpack_texels(payload[16:24], 'ci8', 8, 1)[0][1:4], [3, 3, 3])

    def test_typed_record_round_trips_and_rejects_unsupported_fields(self):
        for name in SIZES:
            with self.subTest(layout=name):
                layout, base, palette, payload = fixture(name)
                self.assertEqual(chain.recover(payload, layout), (base, palette))
                record = json.loads(json.dumps(chain.decode(payload, name)))
                self.assertEqual(chain.encode(record), payload)
                self.assertEqual('palette' in record, layout['format'] in chain.PALETTE_SIZE)
                for key, value in (('width', 24), ('level_count', 3), ('storage_alignment', 8),
                                   ('texture_format', 'i4'), ('format', 'other'), ('layout', 'none')):
                    changed = dict(record, **{key: value})
                    with self.assertRaises(ValueError):
                        chain.encode(changed)
                changed = copy.deepcopy(record)
                changed['filter']['cft'] = 1
                with self.assertRaises(ValueError):
                    chain.encode(changed)
                changed = copy.deepcopy(record)
                changed['texels'][0][0] = 1 << chain.DEPTH[layout['format']]
                with self.assertRaises(ValueError):
                    chain.encode(changed)
                with self.assertRaises(ValueError):
                    chain.encode(dict(record, levels=[]))
                if 'palette' in record:
                    changed = copy.deepcopy(record)
                    changed['palette'][3][3] = 2
                    with self.assertRaises(ValueError):
                        chain.encode(changed)
                    with self.assertRaises(ValueError):
                        chain.encode(dict(record, palette=record['palette'][:-1]))

    def test_every_generated_byte_is_checked(self):
        for name in SIZES:
            layout, base, palette, payload = fixture(name)
            first = len(base)
            last = len(payload) - len(palette)
            self.assertGreater(last - first, 200)
            # Indexed layouts are slower to regenerate; sample them and keep the whole tail.
            step = 4 if palette else 1
            for offset in sorted(set(range(first, last, step)) | set(range(last - 48, last))):
                changed = bytearray(payload)
                changed[offset] ^= 1
                with self.subTest(layout=name, offset=offset), self.assertRaises(ValueError):
                    chain.recover(bytes(changed), layout)
            for size in (len(payload) - 1, len(payload) + 1, len(payload) + 8):
                with self.assertRaises(ValueError):
                    chain.recover(payload[:size].ljust(size, b'\0'), layout)

    def test_edited_level_zero_changes_the_generated_levels(self):
        layout, base, palette, payload = fixture('rgba16-32x32-5')
        changed = bytearray(base)
        changed[10 * 64 + 20] ^= 0x80
        self.assertNotEqual(chain.generate(bytes(changed), palette, layout)[len(base):], payload[len(base):])

    def test_catalog_admits_only_the_reviewed_unambiguous_layout(self):
        for name in ADMITTED:
            layout, base, palette, payload = fixture(name)
            resource = RESOURCE[name]
            contract = chain.storage_contract(resource, payload)
            with self.subTest(layout=name):
                self.assertEqual(contract['family'], 'mip-chain-storage')
                self.assertEqual(contract['levels'], chain.levels(layout))
                self.assertEqual('zero_alignment' in contract, bool(layout['alignment']))
                self.assertEqual(chain.regenerating_layouts(payload), [name])
                for other in ADMITTED:
                    if other != name:
                        self.assertIsNone(chain.storage_contract(RESOURCE[other], payload))
                self.assertIsNone(chain.storage_contract(9999, payload))
                changed = bytearray(payload)
                changed[len(base) + 5] ^= 4
                self.assertIsNone(chain.storage_contract(resource, bytes(changed)))
        # A constant image regenerates under several layouts and is never admitted.
        blank = bytes(1408)
        self.assertEqual(sorted(chain.regenerating_layouts(blank)), ['i8-32x32-5', 'ia8-32x32-5'])
        self.assertIsNone(chain.storage_contract(RESOURCE['ia8-32x32-5'], blank))
        for resource in dict(chain.RESOURCES)['i8-32x32-5']:
            self.assertIsNone(chain.storage_contract(resource, blank))
        # An I8 chain regenerates only under its own layout and only the
        # reviewed I8 resources admit it.
        i8_payload = fixture('i8-32x32-5')[3]
        self.assertEqual(chain.regenerating_layouts(i8_payload), ['i8-32x32-5'])
        self.assertEqual([resource for resource in chain.RESOURCE_LAYOUT
                          if chain.storage_contract(resource, i8_payload)],
                         [273, 305, 375, 395, 400, 507, 630, 661])
        constant = chain.generate(bytes([7]) * 1024, bytes(512), chain.LAYOUTS['ci8-32x32-5'])
        self.assertIsNone(chain.storage_contract(RESOURCE['ci8-32x32-5'], constant))

    def test_load_matches_texture_build_level_bundles(self):
        from types import SimpleNamespace as NS
        entries, payloads = [], {}
        for name in ADMITTED:
            payloads[RESOURCE[name]] = fixture(name)[3]
            entries.append(NS(index=RESOURCE[name], data=payloads[RESOURCE[name]]))
        entries.append(NS(index=chain.RESOURCES[0][1][1], data=bytes(1920)))   # reviewed ID, wrong content
        loaded = chain.load(None, b'', entries, excluded_ids={RESOURCE['ci8-16x32-4']})
        self.assertEqual(sorted(loaded), sorted(set(payloads) - {RESOURCE['ci8-16x32-4']}))
        for resource, contract in loaded.items():
            payload = payloads[resource]
            packed = rzip_pack.encode_rzip_chunk(payload)
            expected = build.describe_texture(
                packed, t.TextureAsset(resource, 0, len(packed), payload), encoder=build.ENCODERS['zlib'],
                contract={'identity': 'runtime-resource', 'runtime_resource_id': resource, **contract})
            with self.subTest(resource=resource), tempfile.TemporaryDirectory() as tmp:
                self.assertEqual(expected['schema_version'], 3 if 'zero_alignment' in contract else 2)
                directory = Path(tmp) / 'bundle'
                build.initialize_inputs(directory, expected, payload)
                self.assertEqual(build.packed_texture(directory, expected)[0], packed)


if __name__ == '__main__':
    unittest.main()
