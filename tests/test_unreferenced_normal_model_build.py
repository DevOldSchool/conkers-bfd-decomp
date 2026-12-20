from copy import deepcopy
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

from scripts import unreferenced_normal_model_build as build
from scripts import asset_directory_codec as index
from test_model_unreferenced_normals import authored_payload, bundle_payload, two_load_payload
import binary_object
import objdiff_data_targets as report


class UnreferencedNormalModelBuildTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory(); self.addCleanup(temp.cleanup); self.root = Path(temp.name)
        payloads = {5: bundle_payload(), 8: bundle_payload(two_load_payload()), 34: bundle_payload(authored_payload())}
        stored = {entry: build.rzip_bounded.encode_payload(raw) for entry, raw in payloads.items()}
        starts, at = {}, 24
        for entry in payloads:
            starts[entry] = at; at += len(stored[entry]) + (-(at + len(stored[entry]))) % 8
        self.index = {'format': index.FORMAT, 'entries': [
            {'relative_offset': starts[entry], 'stored_size': len(stored[entry]), 'flags': 1} for entry in payloads]}
        table = index.encode(self.index)
        body = b''.join(stored[entry] + bytes((-(starts[entry] + len(stored[entry]))) % 8) for entry in payloads)
        self.rom = table + body + bytes((-len(table + body)) % 8)
        stops = dict(zip(payloads, list(starts.values())[1:] + [len(self.rom)]))
        parent = {'key': 'bank04', 'rom_start': 0, 'rom_end': len(table),
                  'original_sha256': build.sha(table), 'directory_sha256': build.sha(table)}
        gaps = build.bank_index_inputs.alignment_spans(self.index, 0, len(self.rom))
        self.selected = []
        for entry in payloads:
            start, stop = starts[entry], stops[entry]
            expected = {'entry': entry, 'part': build.PARTS[entry], 'rom_start': start, 'rom_end': stop,
                        'original_sha256': build.sha(self.rom[start:stop]),
                        'entry_start': start, 'entry_end': start + len(stored[entry]),
                        'decoded_sha256': build.sha(payloads[entry]), 'stored_sha256': build.sha(stored[entry]),
                        'encoder': dict(build.rzip_bounded.ENCODER), 'parent': parent, 'bank_end': len(self.rom),
                        'alignment_ranges': [[a, b] for a, b in gaps if start <= a < b <= stop]}
            source = build.codec.decode(payloads[entry], unconsumed=build.unconsumed(entry))
            build.texture_build.publish_inputs(self.root / build.input_directory(entry),
                                               build.input_files(expected, source))
            self.selected.append((expected, source))
        self.shared = self.root / build.directories.input_directory('bank04'); self.shared.mkdir(parents=True)
        (self.shared / 'manifest.json').write_text(json.dumps(parent))
        (self.shared / 'directory.json').write_text(json.dumps(self.index))
        (self.shared / 'backing.bin').write_bytes(table)
        self.review = patch.object(build, 'reviewed', return_value=(self.rom, self.selected))
        self.review.start(); self.addCleanup(self.review.stop)

    def output(self, expected):
        return self.root / 'build/us/unreferenced-normal-models/parts' / (expected['part'] + '.bin')

    def packed(self, expected):
        return self.rom[expected['rom_start']:expected['rom_end']]

    def test_exact_full_objects_noop_and_deleted_output_are_reproducible(self):
        for expected, _ in self.selected:
            hashes = build.input_hashes(self.root, expected)
            self.assertEqual(build.packed_part(self.root, expected), (self.packed(expected), hashes))
        self.assertTrue(any(expected['alignment_ranges'] for expected, _ in self.selected))
        proof = build.build_parts(self.root)
        self.assertEqual(sum(row['rebuilt_bytes'] for row in proof), len(self.rom) - 24)
        stamps = {e['entry']: self.output(e).stat().st_mtime_ns for e, _ in self.selected}
        self.assertEqual(build.build_parts(self.root), proof)
        self.assertEqual({e['entry']: self.output(e).stat().st_mtime_ns for e, _ in self.selected}, stamps)
        first = self.selected[0][0]
        self.output(first).unlink(); build.build_parts(self.root)
        self.assertEqual(self.output(first).read_bytes(), self.packed(first))

    def test_changed_or_missing_sources_fail_without_overwrite_and_recovery_backs_up(self):
        build.build_parts(self.root)
        expected, source = self.selected[1]
        directory = self.root / build.input_directory(expected['entry'])
        for folder, names in ((directory, ('manifest.json', 'model.json')),
                              (self.shared, ('manifest.json', 'directory.json', 'backing.bin'))):
            for name in names:
                path = folder / name; original = path.read_bytes()
                for value in (None, b'{}', b'broken'):
                    if value is None: path.unlink()
                    else: path.write_bytes(value)
                    with self.assertRaises(ValueError): build.build_parts(self.root)
                    self.assertEqual(path.read_bytes() if path.exists() else None, value)
                    self.assertEqual(self.output(expected).read_bytes(), self.packed(expected))
                    path.write_bytes(original)
        path = directory / 'model.json'
        # An authored pair in the unselected table is outside the accepted format.
        changed = deepcopy(source); changed['segments'][4]['normal_xy_s8'][1][0][0] = 1
        path.write_text(json.dumps(changed))
        with self.assertRaisesRegex(ValueError, 'not zero'): build.build_parts(self.root)
        changed = deepcopy(source); changed['segments'][4]['vertices'][0][0] += 1
        path.write_text(json.dumps(changed))
        with self.assertRaisesRegex(ValueError, 'fields differ'): build.build_parts(self.root)
        with self.assertRaises(ValueError): build.recover_inputs(7, self.root)
        # Entry 34's authored unselected pairs join the family only under RULING 4.
        self.assertEqual(sorted(build.PARTS), [5, 8, 32, 34, 37])
        self.assertEqual(build.UNCONSUMED_ENTRIES, {34})
        with self.assertRaises(ValueError): build.input_directory(7)
        result = build.recover_inputs(expected['entry'], self.root)
        self.assertEqual(json.loads((Path(result['backup_directory']) / 'model.json').read_text()), changed)
        self.assertEqual(build.packed_part(self.root, expected)[0], self.packed(expected))

    def test_unconsumed_field_is_entry_34_only_and_edits_fail_closed(self):
        build.build_parts(self.root)
        expected, source = self.selected[2]
        self.assertEqual(expected['entry'], 34)
        path = self.root / build.input_directory(34) / 'model.json'
        field = build.codec.UNCONSUMED_FIELD
        self.assertEqual(source['segments'][4][field][0][0], [48, 37])
        # A pair edit re-encodes but is no longer the reviewed stored stream.
        changed = deepcopy(source); changed['segments'][4][field][0][0][0] = 47
        path.write_text(json.dumps(changed))
        with self.assertRaisesRegex(ValueError, 'fields differ'): build.build_parts(self.root)
        self.assertEqual(self.output(expected).read_bytes(), self.packed(expected))
        # The strict field name is not accepted for entry 34, nor the named field elsewhere.
        changed = deepcopy(source); changed['segments'][4]['normal_xy_s8'] = changed['segments'][4].pop(field)
        path.write_text(json.dumps(changed))
        with self.assertRaises(ValueError): build.build_parts(self.root)
        path.write_text(json.dumps(source)); build.build_parts(self.root)
        other, own = self.selected[0]
        changed = deepcopy(own); changed['segments'][4][field] = changed['segments'][4].pop('normal_xy_s8')
        (self.root / build.input_directory(other['entry']) / 'model.json').write_text(json.dumps(changed))
        with self.assertRaises(ValueError): build.build_parts(self.root)

    def test_source_races_and_false_extents_cannot_publish(self):
        old = build.codec.encode
        def race(source, **options):
            data = old(source, **options); path = self.shared / 'directory.json'; path.write_text(path.read_text() + '\n'); return data
        with patch.object(build.codec, 'encode', side_effect=race):
            with self.assertRaisesRegex(ValueError, 'changed during'): build.build_parts(self.root)
        for expected, _ in self.selected:
            for field in ('entry_start', 'entry_end', 'rom_start', 'rom_end'):
                changed = dict(expected); changed[field] += 1
                with patch.object(build, 'input_hashes', return_value={}):
                    with self.assertRaises(ValueError): build.packed_part(self.root, changed)
            changed = dict(expected, encoder={'format': 'zlib'})
            with patch.object(build, 'input_hashes', return_value={}):
                with self.assertRaises(ValueError): build.packed_part(self.root, changed)
            self.assertFalse(self.output(expected).exists())

    def test_native_report_uses_actual_linked_objects_and_independent_rom(self):
        build.build_parts(self.root)
        with patch.object(report, 'ROOT', self.root), patch.object(report, 'unreferenced_normal_model_build', build):
            for expected, _ in self.selected:
                packed = self.packed(expected)
                linked = self.root / 'build/us/assets' / (expected['part'] + '.o'); linked.parent.mkdir(parents=True, exist_ok=True)
                linked.write_bytes(binary_object.binary_object(packed, expected['part'] + '.bin'))
                unit, _ = report.prepare_unreferenced_normal_model_object(self.rom, expected, output=self.root / 'report')
                self.assertTrue(unit['complete']); self.assertEqual(unit['report_data_bytes'], len(packed))
                self.assertEqual(unit['key'], f"unreferenced-normal-model-{expected['entry']:02d}")
                for at in (0, len(packed) - 1):
                    changed = bytearray(packed); changed[at] ^= 1
                    linked.write_bytes(binary_object.binary_object(changed, expected['part'] + '.bin'))
                    with self.assertRaisesRegex(ValueError, 'candidate differs'):
                        report.prepare_unreferenced_normal_model_object(self.rom, expected, output=self.root / 'report')
                linked.write_bytes(binary_object.binary_object(packed, expected['part'] + '.bin'))
                changed = bytearray(self.rom); changed[expected['rom_start']] ^= 1
                unit, _ = report.prepare_unreferenced_normal_model_object(changed, expected, output=self.root / 'report')
                self.assertFalse(unit['complete']); self.assertFalse(unit['literal_payload_matches_rom'])


if __name__ == '__main__':
    unittest.main()
