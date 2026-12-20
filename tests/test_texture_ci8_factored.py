"""Storage evidence gates of the CI8 source image with a unique index-plane size."""
import hashlib
import random
import struct
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest import mock

from scripts import texture_assets as t, texture_ci8_factored as factored


def grey(level, alpha=1):
    return (level << 11) | (level << 6) | (level << 1) | alpha


def image(width, height, *, colors=12, filler=0, layout=t.ROW_LAYOUT_TMEM):
    """Vertical stripes of every colour with one horizontal band, like a seamed panel."""
    linear = bytes(((x * 5) // 8 + (3 if height // 3 <= y < height // 3 + 2 else 0)) % colors
                   for y in range(height) for x in range(width))
    pixels = t.convert_ci8_row_layout(linear, layout, width, height)
    words = [grey(2 * index + 1) for index in range(colors)] + [filler] * (256 - colors)
    return pixels + struct.pack('>256H', *words)


class TlutCouplingTests(unittest.TestCase):
    def test_contiguous_prefix_and_one_filler_tie_indices_to_the_tlut(self):
        coupling = factored.tlut_coupling(image(64, 127))
        self.assertEqual(coupling, {'rule': 'contiguous-prefix-and-one-filler', 'used_colors': 12,
                                    'unused_slots': 244, 'filler_word': '0x0000'})

    def test_gaps_extra_words_and_shared_filler_fail(self):
        payload = bytearray(image(64, 127))
        tlut = len(payload) - 512
        skipped = bytes(payload).replace(b'\x05', b'\x20', 1)
        self.assertIsNone(factored.tlut_coupling(skipped))          # index 32 without 12..31
        stray = bytearray(payload)
        struct.pack_into('>H', stray, tlut + 2 * 200, 0x1234)
        self.assertIsNone(factored.tlut_coupling(bytes(stray)))     # two words past the prefix
        shared = bytearray(payload)
        struct.pack_into('>H', shared, tlut + 2 * 3, 0)
        self.assertIsNone(factored.tlut_coupling(bytes(shared)))    # a used slot holds the filler
        self.assertIsNone(factored.tlut_coupling(bytes(8128) + bytes(payload[tlut:])))  # one colour

    def test_full_palettes_short_payloads_and_direct_colour_fail(self):
        full = bytes(range(256)) * 32 + struct.pack('>256H', *(grey(i % 32) for i in range(256)))
        self.assertIsNone(factored.tlut_coupling(full))
        almost = bytes(range(255)) * 32 + struct.pack('>256H', *([grey(1)] * 255 + [0]))
        self.assertIsNone(factored.tlut_coupling(almost))           # one unused slot is no filler
        for size in (0, 1, 512):
            self.assertIsNone(factored.planes(bytes(size)))
            self.assertIsNone(factored.tlut_coupling(bytes(size)))
        noise = random.Random(7).randbytes(8640)
        self.assertIsNone(factored.tlut_coupling(noise))


class GeometryTests(unittest.TestCase):
    def test_factorisations_cover_every_width_of_a_tmem_word_or_more(self):
        rows = factored.factorisations(8128)
        self.assertEqual(sorted({(w, h) for w, h, _ in rows}),
                         [(8, 1016), (16, 508), (32, 254), (64, 127), (127, 64), (254, 32),
                          (508, 16), (1016, 8), (2032, 4), (4064, 2)])
        self.assertTrue(all(w * h == 8128 and h >= 2 for w, h, _ in rows))
        self.assertEqual({layout for w, _, layout in rows if w % 8},
                         {t.ROW_LAYOUT_LINEAR})
        self.assertEqual(sum(layout == t.ROW_LAYOUT_TMEM for _, _, layout in rows), 7)
        self.assertEqual(len(rows), 17)
        self.assertEqual(factored.factorisations(15), [])

    def test_measure_selects_the_stored_geometry_and_row_layout(self):
        for width, height, layout in ((64, 127, t.ROW_LAYOUT_TMEM), (64, 127, t.ROW_LAYOUT_LINEAR)):
            payload = image(width, height, layout=layout)
            best, scores = factored.measured_geometry(payload)
            self.assertEqual(best, (width, height, layout))
            self.assertEqual(len(scores), 17)
            evidence = factored.geometry_evidence(payload, width, height, layout)
            self.assertEqual(evidence['rule'], 'exhaustive-factorisation-row-coherence')
            self.assertEqual(evidence['required_margin'], '1/2')
            other = t.ROW_LAYOUT_LINEAR if layout == t.ROW_LAYOUT_TMEM else t.ROW_LAYOUT_TMEM
            self.assertIsNone(factored.geometry_evidence(payload, width, height, other))
            self.assertIsNone(factored.geometry_evidence(payload, height, width, t.ROW_LAYOUT_LINEAR))

    def test_double_width_alias_prevents_a_selection(self):
        # Rows two apart differ about twice as much as neighbours, so the linear
        # 64x127 reading of a 32x254 image stays within the margin. 64x127 itself
        # has no such alias: 128 does not divide the 8,128-byte plane.
        payload = image(32, 254)
        best, scores = factored.measured_geometry(payload)
        self.assertIsNone(best)
        self.assertEqual(min(scores, key=scores.get), (32, 254, t.ROW_LAYOUT_TMEM))
        ratio = scores[32, 254, t.ROW_LAYOUT_TMEM] / scores[64, 127, t.ROW_LAYOUT_LINEAR]
        self.assertAlmostEqual(float(ratio), 0.5, delta=0.01)
        self.assertIsNone(factored.geometry_evidence(payload, 32, 254, t.ROW_LAYOUT_TMEM))

    def test_no_selection_without_the_margin(self):
        tlut = image(64, 127)[8128:]
        noise = bytes(random.Random(3).randrange(12) for _ in range(8128)) + tlut
        self.assertEqual(factored.measured_geometry(noise)[0], None)
        self.assertIsNone(factored.geometry_evidence(noise, 64, 127, t.ROW_LAYOUT_TMEM))
        # Horizontal bands are equally smooth under both row layouts.
        bands = bytes((y // 11) % 12 for y in range(127) for _ in range(64)) + tlut
        self.assertEqual(factored.measured_geometry(bands)[0], None)
        with self.assertRaises(ValueError):
            factored.row_difference(bytes(8128), (0,) * 256, 64, 126, t.ROW_LAYOUT_TMEM)
        with self.assertRaises(ValueError):
            factored.row_difference(bytes(64), (0,) * 256, 64, 1, t.ROW_LAYOUT_TMEM)


class ContractTests(unittest.TestCase):
    def test_contract_covers_the_whole_payload_and_states_its_scope(self):
        payload = image(64, 127)
        contract = factored.storage_contract(3512, payload, 64, 127, t.ROW_LAYOUT_TMEM)
        self.assertEqual({k: contract[k] for k in ('format', 'width', 'height', 'row_layout',
                                                   'source_origin', 'family')},
                         {'format': 'ci8', 'width': 64, 'height': 127,
                          'row_layout': t.ROW_LAYOUT_TMEM, 'source_origin': 'bottom-left',
                          'family': factored.FAMILY})
        evidence = contract['storage_evidence']
        self.assertEqual((evidence['pixel_offset'], evidence['pixel_bytes'],
                          evidence['tlut_offset'], evidence['tlut_entries']), (0, 8128, 8128, 256))
        self.assertIn('no-recovered-consumer', evidence['scope'])
        self.assertIn('func_1510CE60', evidence['tlut_rule'])
        png = t.encode_ci8_png(payload, t.ROW_LAYOUT_TMEM, 64, 127)
        self.assertEqual(t.decode_ci8_png(png, t.ROW_LAYOUT_TMEM, 64, 127), payload)

    def test_contract_fails_closed(self):
        payload = image(64, 127)
        self.assertIsNone(factored.storage_contract(3512, payload, 127, 64, t.ROW_LAYOUT_LINEAR))
        self.assertIsNone(factored.storage_contract(3512, payload, 64, 127, t.ROW_LAYOUT_LINEAR))
        self.assertIsNone(factored.storage_contract(3512, payload, 64, 126, t.ROW_LAYOUT_TMEM))
        self.assertIsNone(factored.storage_contract(3512, payload + bytes(64), 64, 127,
                                                    t.ROW_LAYOUT_TMEM))
        with mock.patch.object(factored.cpu, 'reversible', return_value=False):
            self.assertIsNone(factored.storage_contract(3512, payload, 64, 127, t.ROW_LAYOUT_TMEM))
        with mock.patch.object(factored, 'tlut_coupling', return_value=None):
            self.assertIsNone(factored.storage_contract(3512, payload, 64, 127, t.ROW_LAYOUT_TMEM))

    def test_resolver_rule_is_authenticated(self):
        base, (address, size, _) = 0x15000000, factored.RESOLVER
        code = bytearray(address - base + size)
        for location, word in factored.TLUT_RULE.items():
            struct.pack_into('>I', code, location - base, word)
        digest = hashlib.sha1(code[address - base:]).hexdigest()
        with mock.patch.object(factored, 'RESOLVER', (address, size, digest)):
            factored.verified_resolver(bytes(code), base)
            for location in factored.TLUT_RULE:
                changed = bytearray(code)
                changed[location - base + 3] ^= 1
                with self.assertRaisesRegex(ValueError, 'palette resolver changed'):
                    factored.verified_resolver(bytes(changed), base)
        with self.assertRaisesRegex(ValueError, 'palette resolver changed'):
            factored.verified_resolver(bytes(code), base)

    def test_rule_words_are_checked_after_the_span_hash(self):
        base, (address, size, _) = 0x15000000, factored.RESOLVER
        code = bytes(address - base + size)
        digest = hashlib.sha1(code[address - base:]).hexdigest()
        with mock.patch.object(factored, 'RESOLVER', (address, size, digest)):
            with self.assertRaisesRegex(ValueError, 'palette rule changed'):
                factored.verified_resolver(code, base)

    def load(self, payloads, excluded=()):
        entries = [SimpleNamespace(index=index, data=data) for index, data in payloads.items()]
        rom = b'rom'
        layout = {'normalized_sha1': [hashlib.sha1(rom).hexdigest()], 'game_start': 0,
                  'game_end': 0, 'game_vram': 0x15000000}
        with mock.patch.object(factored.h, 'resolve_rom', return_value=(None, layout)), \
                mock.patch.object(factored.h, 'parse_game_archive',
                                  return_value=SimpleNamespace(code=b'', data=b'')), \
                mock.patch.object(factored, 'verified_resolver') as resolver:
            result = factored.load(Path('.'), rom, entries, excluded)
            resolver.assert_called_once()
        return result

    def test_load_admits_only_table_rows_that_pass(self):
        good = image(64, 127)
        result = self.load({3512: good, 3511: good})
        self.assertEqual(sorted(result), [3512])
        self.assertEqual(result[3512]['family'], factored.FAMILY)
        self.assertEqual(self.load({3512: good}, excluded=(3512,)), {})
        self.assertEqual(self.load({3511: good}), {})
        self.assertEqual(self.load({3512: image(32, 254)}), {})
        self.assertEqual(self.load({3512: bytes(8640)}), {})

    def test_load_rejects_another_rom_and_inconsistent_tables(self):
        layout = {'normalized_sha1': ['0' * 40]}
        with mock.patch.object(factored.h, 'resolve_rom', return_value=(None, layout)):
            with self.assertRaisesRegex(ValueError, 'reference ROM changed'):
                factored.load(Path('.'), b'rom', [])
        with mock.patch.object(factored, 'REVIEW', {}):
            with self.assertRaisesRegex(ValueError, 'tables disagree'):
                factored.load(Path('.'), b'rom', [])


if __name__ == '__main__':
    unittest.main()
