"""The partial-animation builder with a reviewed residual clip next to an unreviewed raw clip."""
from copy import deepcopy
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

from scripts import animation_clips_build as build
from test_animation_residual_codec import clip
from test_animation_residual_inputs import REVIEWED, container

residual = build.residual
codec = residual.codec


class ResidualAnimationClipsBuildTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory(); self.addCleanup(temp.cleanup)
        self.root = Path(temp.name); self.part = '00E86CF8'
        reviewed = patch.dict(residual.REVIEWED, REVIEWED, clear=True); reviewed.start(); self.addCleanup(reviewed.stop)
        prefix = patch.object(residual, 'CREDIT_UNPLAYED_FRAMES', False); prefix.start(); self.addCleanup(prefix.stop)
        ordinary = codec.encode_clip(clip(frames=3, duration=5))
        self.ordinary = b''.join(ordinary)
        self.stored = b''.join(codec.encode_clip(clip()))           # 32-byte descriptor, 5 frames of 13 bytes + 7
        self.prefix = self.stored[:32 + 3 * 13]                     # descriptor + the three runtime frames
        first = container([*ordinary, self.stored[:32], self.stored[32:]])     # entry 124: pair 1 is reviewed
        second = container([b'unknown!', b'raw clip', *ordinary])               # entry 83: pair 0 stays raw
        self.tables = [first[:32], second[:32]]
        self.payload = first + second
        self.rom = b'prefix' + self.payload + b'suffix'
        record = build.codec.clip_records(*ordinary, runtime_duration=5)
        self.records = {'124': {'0': deepcopy(record)}, '83': {'1': deepcopy(record)}}
        self.expected = {'part': self.part, 'rom_start': 6, 'rom_end': 6 + len(self.payload),
                         'original_sha256': build.sha256(self.payload), 'entries': [], 'rom_ranges': []}
        for entry, pair, excluded, start, raw, skip in ((124, 0, 1, 6, first, 0),
                                                        (83, 1, 0, 6 + len(first), second, 16)):
            offset = start + 32 + skip
            row = {'pair': pair, 'rom_start': offset, 'rom_end': offset + len(self.ordinary),
                   'descriptor_size': len(ordinary[0]), 'stream_size': len(ordinary[1]), 'runtime_duration': 5,
                   'original_sha256': build.sha256(self.ordinary)}
            self.expected['entries'].append({'entry': entry, 'pair_count': 2, 'excluded_pair': excluded,
                                             'rom_start': start, 'rom_end': start + len(raw), 'clips': [row]})
            self.expected['rom_ranges'].append([row['rom_start'], row['rom_end']])
        self.clip_start = 6 + 32 + len(self.ordinary)
        self.directory = self.root / build.input_directory(self.part)

    def publish(self):
        files = build.input_files(self.rom, self.expected, self.records)
        files.update({'indexes/' + p: d for p, d in build.indexes.input_files(self.payload, self.expected).items()})
        files.update({'residual/' + p: d for p, d in residual.input_files(self.payload, self.expected).items()})
        for name, data in files.items():
            (self.directory / name).parent.mkdir(parents=True, exist_ok=True)
            (self.directory / name).write_bytes(data)
        return files

    def test_runtime_prefix_is_rebuilt_and_everything_else_of_the_clip_stays_backing(self):
        files = self.publish()
        self.assertEqual(sorted(files), ['backing.bin', 'clips.json', 'indexes/indexes.json', 'indexes/manifest.json',
                                         'manifest.json', 'residual/clips.json', 'residual/manifest.json'])
        packed, spans, hashes = build.packed_object(self.directory, self.expected)
        self.assertEqual(packed, self.payload)
        self.assertEqual([data for _, data in spans],
                         [self.tables[0], self.ordinary, self.prefix, self.tables[1], self.ordinary])
        self.assertEqual(sorted(hashes), sorted(files))
        fresh = sum(len(data) for _, data in spans)
        self.assertEqual(len(self.payload) - fresh, (len(self.stored) - len(self.prefix)) + 16)   # unplayed tail + raw pair
        with patch.object(build, 'reviewed_objects', return_value=(self.rom, [(self.expected, self.records)])):
            proofs = build.build_parts(self.root)
        self.assertEqual(proofs[0]['rebuilt_bytes'], fresh)
        self.assertEqual(proofs[0]['rom_ranges'], residual.owned_ranges(self.expected))
        self.assertIn([self.clip_start, self.clip_start + len(self.prefix)], proofs[0]['rom_ranges'])

    def test_ruling_switch_extends_the_same_span_to_the_stored_segment(self):
        with patch.object(residual, 'CREDIT_UNPLAYED_FRAMES', True):
            self.publish()
            packed, spans, _ = build.packed_object(self.directory, self.expected)
            self.assertEqual(packed, self.payload)
            self.assertEqual([data for _, data in spans],
                             [self.tables[0], self.ordinary, self.stored, self.tables[1], self.ordinary])
            self.assertEqual(len(self.payload) - sum(len(data) for _, data in spans), 16)       # raw pair of entry 83
        # Inputs published under the ruling are refused once it is withdrawn.
        with self.assertRaisesRegex(ValueError, 'Inputs were preserved'):
            build.packed_object(self.directory, self.expected)

    def test_build_publishes_the_child_only_for_objects_with_a_reviewed_clip(self):
        with patch.object(build, 'reviewed_objects', return_value=(self.rom, [(self.expected, self.records)])):
            build.build_parts(self.root)
            self.assertTrue((self.directory / 'residual/clips.json').is_file())
            part = self.root / 'build/us/animation-clips/parts' / (build.part_name(self.part) + '.bin')
            self.assertEqual(part.read_bytes(), self.payload)
            (self.directory / 'residual/clips.json').write_text('{}')
            with self.assertRaisesRegex(ValueError, 'Inputs were preserved'):
                build.build_parts(self.root)
            result = build.recover_inputs(self.part, self.root)
            self.assertEqual((Path(result['backup_directory']) / 'residual/clips.json').read_text(), '{}')
            self.assertEqual(build.packed_object(self.directory, self.expected)[0], self.payload)
        with patch.dict(residual.REVIEWED, {}, clear=True):
            other = self.root / 'unreviewed'
            with patch.object(build, 'input_directory', return_value=Path('unreviewed')):
                with patch.object(build, 'reviewed_objects', return_value=(self.rom, [(self.expected, self.records)])):
                    proofs = build.build_parts(self.root)
            self.assertFalse((other / 'residual').exists())
            self.assertEqual(proofs[0]['rom_ranges'], build.indexes.owned_ranges(self.expected))

    def test_residual_edits_are_refused_by_the_combined_pack(self):
        self.publish()
        source = self.directory / 'residual/clips.json'
        original = json.loads(source.read_text())
        for edit in [lambda r: r['124']['1']['frames'][2]['rotation_offsets'].__setitem__(0, 1),
                     lambda r: r['124']['1']['frames'].append(r['124']['1']['frames'][0]),
                     lambda r: r['124']['1'].__setitem__('tail', self.stored[len(self.prefix):].hex()),
                     lambda r: r.__setitem__('83', r['124'])]:
            changed = deepcopy(original); edit(changed); source.write_text(json.dumps(changed))
            with self.assertRaisesRegex(ValueError, 'Inputs were preserved'):
                build.packed_object(self.directory, self.expected)
            self.assertEqual(json.loads(source.read_text()), changed)
        source.unlink()
        with self.assertRaisesRegex(ValueError, 'Inputs were preserved'):
            build.packed_object(self.directory, self.expected)

    def test_report_credits_the_prefix_and_not_the_tail(self):
        from test_objdiff_data_targets import object_file, targets
        self.publish()
        linked = self.root / 'build/us/assets' / (build.part_name(self.part) + '.o')
        linked.parent.mkdir(parents=True); linked.write_bytes(object_file([('.data', 1, 3, self.payload)]))
        output = self.root / 'report'
        with patch.object(targets, 'ROOT', self.root):
            unit, item = targets.prepare_animation_clips_object(self.rom, self.expected, output=output)
        self.assertEqual(unit['rom_ranges'], residual.owned_ranges(self.expected))
        self.assertEqual(unit['size'], 64 + 2 * len(self.ordinary) + len(self.prefix))
        candidate = targets.sections((output / unit['base_path']).read_bytes(), 1)['.data'][1]
        self.assertEqual(candidate, self.tables[0] + self.ordinary + self.prefix + self.tables[1] + self.ordinary)


if __name__ == '__main__':
    unittest.main()
