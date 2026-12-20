"""Derived flat-archive gap, in-object entry alignment and the bank-0A directory."""
import copy
import json
from pathlib import Path
import struct
import tempfile
import unittest

from scripts import asset_directory_codec as index_codec, storage_gap_inputs as gaps


def layout(start, sizes, table):
    return {'format': gaps.FLAT_GAP_FORMAT, 'flat_start': start,
            'compressed_sizes': sizes + [0] * (gaps.FLAT_COUNT - len(sizes)),
            'bank_table': table, 'alignment': 16}


class StorageGapTests(unittest.TestCase):
    def test_native_address_pair_is_decoded_with_signed_low_half(self):
        code = struct.pack('>6I', 0x3C1000AB, 0, 0x26101950, 0x3C10001B, 0x2610C7E0, 0x3C0500AB)
        self.assertEqual(gaps.immediate_address(code, 0x100, (0x100, 0x108, 16)), 0xAB1950)
        self.assertEqual(gaps.immediate_address(code, 0x100, (0x10C, 0x110, 16)), 0x1AC7E0)
        for site in ((0x104, 0x108, 16), (0x100, 0x104, 16), (0x114, 0x108, 16), (0x100, 0x108, 17)):
            with self.subTest(site=site), self.assertRaises(ValueError):
                gaps.immediate_address(code, 0x100, site)

    def test_flat_gap_is_minimum_sixteen_byte_alignment(self):
        self.assertEqual(gaps.flat_gap(layout(0x1000, [0x30, 0, 0x11], 0x1050)), (0x1041, bytes(15)))
        self.assertEqual(gaps.flat_gap(layout(0x1000, [0x40], 0x1040)), (0x1040, b''))
        for table in (0x1041, 0x1048, 0x104F, 0x1060):
            with self.subTest(table=table), self.assertRaises(ValueError):
                gaps.flat_gap(layout(0x1000, [0x30, 0, 0x11], table))

    def test_flat_layout_has_no_free_fill_or_length(self):
        good = layout(0x1000, [0x41], 0x1050)
        for change in ({'alignment': 8}, {'format': 'other'}, {'flat_start': -1}, {'bank_table': 1.0},
                       {'compressed_sizes': good['compressed_sizes'][:-1]},
                       {'compressed_sizes': [0x10000] + good['compressed_sizes'][1:]},
                       {'compressed_sizes': [True] + good['compressed_sizes'][1:]}):
            with self.subTest(change=list(change)), self.assertRaises(ValueError):
                gaps.flat_gap({**good, **change})
        for extra in ('fill', 'padding', 'length'):
            with self.assertRaises(ValueError):
                gaps.flat_gap({**good, extra: 15})

    def test_flat_gap_is_generated_from_the_hashed_file_on_disk(self):
        native = layout(0x1000, [0x30, 0, 0x11], 0x1050)
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        directory = Path(temporary.name) / 'flat-gap'
        manifest, source = gaps.flat_reviewed(native, bytes(15))
        self.assertEqual((manifest['rom_start'], manifest['rom_end']), (0x1041, 0x1050))
        self.assertEqual(manifest['sha256'], gaps.sha(bytes(15)))
        self.assertNotIn('compressed_sizes', manifest)
        self.assertEqual(source, native)
        # The reviewed gap must be the generated zeros, at the generated extent.
        for original in (bytes(14), bytes(16), b'\x00' * 14 + b'\x01'):
            with self.assertRaises(ValueError):
                gaps.flat_reviewed(native, original)
        gaps.ensure_flat_inputs(directory, native, bytes(15))
        path = directory / 'layout.json'
        self.assertEqual(json.loads(path.read_text()), native)
        self.assertEqual(path.read_bytes(), gaps.layout_text(native))
        self.assertEqual(gaps.flat_encoded(directory, native, bytes(15)), [(0, bytes(15))])
        hashes = gaps.flat_input_hashes(directory, native, bytes(15))
        self.assertEqual(set(hashes), {'manifest.json', 'layout.json'})
        self.assertEqual(hashes['layout.json'], gaps.sha(path.read_bytes()))
        # Edits are preserved, hashed as they are on disk and refused when the
        # generated gap no longer is the reviewed one.
        for change in ({'compressed_sizes': [0x31] + native['compressed_sizes'][1:]},
                       {'flat_start': 0x1010}, {'bank_table': 0x1060}, {'alignment': 8}, {'fill': 0}):
            edited = {**native, **change}
            path.write_text(json.dumps(edited))
            gaps.ensure_flat_inputs(directory, native, bytes(15))
            self.assertEqual(json.loads(path.read_text()), edited)
            self.assertEqual(gaps.flat_input_hashes(directory, native, bytes(15))['layout.json'],
                             gaps.sha(path.read_bytes()))
            with self.subTest(change=list(change)), self.assertRaises(ValueError):
                gaps.flat_encoded(directory, native, bytes(15))
        # Nothing is regenerated from the native layout when the file is missing.
        path.unlink()
        with self.assertRaises(OSError):
            gaps.flat_encoded(directory, native, bytes(15))
        with self.assertRaises(OSError):
            gaps.flat_input_hashes(directory, native, bytes(15))
        path.write_bytes(gaps.layout_text(native))
        (directory / 'manifest.json').write_text(json.dumps(dict(manifest, rom_end=0x1060)))
        with self.assertRaisesRegex(ValueError, 'manifest differs'):
            gaps.flat_input_hashes(directory, native, bytes(15))

    def directory(self):
        # Bank at 0x108: 24-byte directory, entries of 5, 0 (empty) and 9 bytes.
        return index_codec.decode(struct.pack('>6I', 24, 5, 999, 0, 32, 9 | 8 << 28))

    def test_entry_alignment_is_restricted_to_one_object(self):
        source = self.directory()
        # Absolute cursor after entry 0 is 0x125 -> pad to 0x128; entry 2 ends 0x131 -> pad to 0x138.
        self.assertEqual(gaps.entry_alignment(source, 0x108, 0x138, 0x108, 0x138),
                         [(0x1D, bytes(3)), (0x29, bytes(7))])
        self.assertEqual(gaps.entry_alignment(source, 0x108, 0x138, 0x125, 0x131), [(0, bytes(3))])
        self.assertEqual(gaps.entry_alignment(source, 0x108, 0x138, 0x128, 0x138), [(9, bytes(7))])
        self.assertEqual(gaps.entry_alignment(source, 0x108, 0x138, 0x126, 0x136), [])
        for end in (0x137, 0x139, 0x140):
            with self.assertRaises(ValueError):
                gaps.entry_alignment(source, 0x108, end, 0x108, end)
        moved = copy.deepcopy(source)
        moved['entries'][2]['relative_offset'] = 40
        with self.assertRaises(ValueError):
            gaps.entry_alignment(moved, 0x108, 0x140, 0x108, 0x140)

    def test_bank_directory_requires_tiling_payloads(self):
        source = self.directory()
        self.assertEqual(gaps.bank_directory(source, 0x108, 0x138),
                         struct.pack('>6I', 24, 5, 999, 0, 32, 9 | 8 << 28))
        with self.assertRaises(ValueError):
            gaps.bank_directory(source, 0x108, 0x140)
        changed = copy.deepcopy(source)
        changed['entries'][2]['flags'] = 0
        self.assertNotEqual(gaps.bank_directory(changed, 0x108, 0x138), gaps.bank_directory(source, 0x108, 0x138))
        changed['entries'][2]['relative_offset'] = 48
        with self.assertRaises(ValueError):
            gaps.bank_directory(changed, 0x108, 0x138)
        with self.assertRaises(ValueError):
            gaps.bank_directory(dict(source, raw='00'), 0x108, 0x138)

    def test_changed_native_consumer_is_rejected(self):
        with self.assertRaisesRegex(ValueError, 'evidence changed'):
            gaps.verify_consumers(bytes(0x400000), 0x15000000, bytes(0x40000), 0x80082B20)


if __name__ == '__main__':
    unittest.main()
