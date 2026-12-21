"""Ownership, edited-input and runtime-evidence guards for the residual animation clips."""
from copy import deepcopy
import json
from pathlib import Path
import struct
import tempfile
import unittest
from unittest.mock import patch

from scripts import animation_residual_codec as codec, animation_residual_inputs as residual
from scripts import animation_clips_build as parent
from scripts import model_animation_build as accepted
from test_animation_residual_codec import clip

ROOT = Path(parent.__file__).resolve().parent.parent
# 5 stored frames of 13 bytes, step 2; a tick limit of 5 reaches frames 0..2.
REVIEWED = {124: {'pair': 1, 'descriptor_size': 32, 'frame_stride': 13, 'stored_frames': 5, 'logical_indices': [3],
                  'runtime_duration': 5, 'runtime_frames': 3}}


def container(parts):
    cursor, words = len(parts) * 8, []
    for index, data in enumerate(parts):
        words.extend((cursor, len(data) | (0x80000000 if index == len(parts) - 1 else 0)))
        cursor += len(data)
    return struct.pack('>' + 'I' * len(words), *words) + b''.join(parts)


class ResidualAnimationInputsTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory(); self.addCleanup(temp.cleanup)
        self.directory = Path(temp.name)
        reviewed = patch.dict(residual.REVIEWED, REVIEWED, clear=True); reviewed.start(); self.addCleanup(reviewed.stop)
        prefix = patch.object(residual, 'CREDIT_UNPLAYED_FRAMES', False); prefix.start(); self.addCleanup(prefix.stop)
        self.record = clip()                                    # 5 stored frames, step 2, duration byte 255
        self.ordinary = codec.encode_clip(clip(frames=3, duration=5))
        self.fresh = codec.encode_clip(self.record)
        self.assertEqual(len(self.fresh[0]), 32)
        self.payload = container([*self.ordinary, *self.fresh])
        # Entry 83 is not reviewed: its opaque pair 0 must stay a raw gap of the object.
        self.other = container([b'unknown!', b'raw clip', *self.ordinary])
        first = 100 + 32
        middle = first + sum(map(len, self.ordinary))
        self.clip_range = [middle, middle + sum(map(len, self.fresh))]
        self.prefix_range = [middle, middle + 32 + 3 * 13]
        self.single = self.object(self.payload)
        second = 100 + len(self.payload)
        self.mixed = self.object(self.payload + self.other)
        self.mixed['entries'].append({'entry': 83, 'pair_count': 2, 'excluded_pair': 0, 'rom_start': second,
                                      'rom_end': second + len(self.other), 'clips': [{'pair': 1}]})
        self.mixed['rom_ranges'].append([second + 32 + 16, second + len(self.other)])
        self.raw_gap = [second + 32, second + 32 + 16]
        self.publish(self.single, self.payload)

    def object(self, backing):
        first = 100 + 32
        return {'part': '00E86CF8', 'rom_start': 100, 'rom_end': 100 + len(backing),
                'original_sha256': residual.sha(backing),
                'entries': [{'entry': 124, 'pair_count': 2, 'excluded_pair': 1, 'rom_start': 100,
                             'rom_end': 100 + len(self.payload), 'clips': [{'pair': 0}]}],
                'rom_ranges': [[first, first + sum(map(len, self.ordinary))]]}

    def publish(self, expected, backing):
        self.expected, self.backing = expected, backing
        (self.directory / 'backing.bin').write_bytes(backing)
        child = self.directory / residual.DIRECTORY
        if child.exists():
            for path in child.iterdir(): path.unlink()
            child.rmdir()
        files = residual.input_files(backing, expected)
        if files:
            child.mkdir()
        for name, data in files.items():
            (child / name).write_bytes(data)
        self.source = child / 'clips.json'

    def manifest(self):
        return json.loads((self.directory / residual.DIRECTORY / 'manifest.json').read_text())

    def test_prefix_contract_credits_descriptor_and_runtime_frames_only(self):
        self.assertEqual(residual.residual_ranges(self.expected), [self.prefix_range])
        self.assertEqual(residual.owned_ranges(self.expected), [[100, 132], [132, self.clip_range[0]], self.prefix_range])
        self.assertEqual(residual.uncredited_ranges(self.expected), [[self.prefix_range[1], self.clip_range[1]]])
        prefix = b''.join(self.fresh)[:32 + 39]
        self.assertEqual(residual.packed_spans(self.directory, self.expected), [(self.prefix_range[0] - 100, prefix)])
        played = dict(self.record, frames=self.record['frames'][:3])
        self.assertEqual(json.loads(self.source.read_text()), {'124': {'1': played}})
        item = self.manifest()['clips'][0]
        self.assertEqual((item['stored_frames'], item['runtime_frames'], item['credited_frames']), (5, 3, 3))
        self.assertEqual(item['uncredited_tail'], [self.prefix_range[1], self.clip_range[1]])
        self.assertFalse(self.manifest()['credit_unplayed_frames'])
        self.assertEqual((self.directory / 'backing.bin').read_bytes(), self.backing)
        self.assertEqual(set(residual.input_hashes(self.directory, self.expected)), set(residual.FILES))

    def test_ruling_switch_credits_the_whole_stored_segment(self):
        with patch.object(residual, 'CREDIT_UNPLAYED_FRAMES', True):
            # Inputs written for the prefix contract are refused, not silently reinterpreted.
            with self.assertRaises(ValueError): residual.packed_spans(self.directory, self.expected)
            self.publish(self.single, self.payload)
            self.assertEqual(residual.residual_ranges(self.expected), [self.clip_range])
            self.assertEqual(residual.uncredited_ranges(self.expected), [])
            self.assertEqual(residual.packed_spans(self.directory, self.expected),
                             [(self.clip_range[0] - 100, b''.join(self.fresh))])
            self.assertEqual(json.loads(self.source.read_text()), {'124': {'1': self.record}})
            item = self.manifest()['clips'][0]
            self.assertEqual((item['stored_frames'], item['runtime_frames'], item['credited_frames'],
                              item['uncredited_tail']), (5, 3, 5, None))
            # A fully reviewed object must then be regenerated completely.
            padded = self.object(self.payload + b'raw tail')
            with self.assertRaisesRegex(ValueError, 'completely regenerated'):
                residual.reviewed(self.payload + b'raw tail', padded)

    def test_unreviewed_entries_keep_their_raw_gap_and_objects_without_clips_get_no_child(self):
        for ruling in (False, True):
            with patch.object(residual, 'CREDIT_UNPLAYED_FRAMES', ruling):
                self.publish(self.mixed, self.payload + self.other)
                credited = self.clip_range if ruling else self.prefix_range
                self.assertEqual(residual.residual_ranges(self.expected), [credited])
                gaps = residual.uncredited_ranges(self.expected)
                self.assertIn(self.raw_gap, gaps)
                self.assertEqual(len(gaps), 1 if ruling else 2)
                spans = residual.packed_spans(self.directory, self.expected)
                self.assertEqual([offset + 100 for offset, _ in spans], [credited[0]])
                self.assertNotIn(b'unknown!', b''.join(data for _, data in spans))
                self.assertEqual([c['entry'] for c in self.manifest()['clips']], [124])
        # An object whose entries are all unreviewed (00D3CBA0 in the ROM) has no residual child at all.
        with patch.dict(residual.REVIEWED, {}, clear=True):
            self.assertFalse(residual.has_clips(self.mixed))
            self.assertEqual(residual.input_files(self.backing, self.mixed), {})
            self.assertEqual(residual.residual_ranges(self.mixed), [])
            self.assertEqual(residual.owned_ranges(self.mixed), parent.indexes.owned_ranges(self.mixed))
            with self.assertRaisesRegex(ValueError, 'no reviewed residual clip'):   # stray child directory
                residual.input_hashes(self.directory, self.mixed)
            for path in (self.directory / residual.DIRECTORY).iterdir(): path.unlink()
            (self.directory / residual.DIRECTORY).rmdir()
            self.assertEqual(residual.input_hashes(self.directory, self.mixed), {})
            self.assertEqual(residual.packed_spans(self.directory, self.mixed), [])

    def test_edited_or_opaque_sources_are_rejected_without_replacing_them(self):
        for ruling, last in ((False, 2), (True, 4)):
            with patch.object(residual, 'CREDIT_UNPLAYED_FRAMES', ruling):
                self.publish(self.single, self.payload)
                original = json.loads(self.source.read_text())
                edits = [lambda r: r['124']['1']['frames'][last]['rotation_offsets'].__setitem__(0, 1),
                         lambda r: r['124']['1']['frames'].pop(),
                         lambda r: r['124']['1']['frames'].append(r['124']['1']['frames'][0]),
                         lambda r: r['124']['1'].__setitem__('layout', 'header8'),
                         lambda r: r['124']['1'].__setitem__('opaque', 'raw'),
                         lambda r: r['124']['1'].__setitem__('tail', '00' * 26),
                         lambda r: r['124']['1'].__setitem__('duration', 254),
                         lambda r: r['124'].__setitem__('0', r['124']['1']),
                         lambda r: r.__setitem__('146', r['124']), lambda r: r.pop('124'),
                         lambda r: r['124'].__setitem__('1', {'frames': [0] * (last + 1)})]
                for edit in edits:
                    changed = deepcopy(original); edit(changed); self.source.write_text(json.dumps(changed))
                    with self.assertRaises(ValueError): residual.packed_spans(self.directory, self.expected)
                    self.assertEqual(json.loads(self.source.read_text()), changed)
                manifest = self.directory / residual.DIRECTORY / 'manifest.json'
                self.source.write_text(json.dumps(original, indent=2) + '\n')
                changed = self.manifest(); changed['clips'][0]['credited_frames'] += 1
                manifest.write_text(json.dumps(changed, indent=2) + '\n')
                with self.assertRaises(ValueError): residual.packed_spans(self.directory, self.expected)

    def test_parent_contract_changes_are_rejected(self):
        for edit in [lambda e: e['entries'][0].__setitem__('excluded_pair', 0),
                     lambda e: e['entries'][0].__setitem__('pair_count', 3),
                     lambda e: e['rom_ranges'].clear(),                      # the gap is no longer one clip
                     lambda e: e['rom_ranges'].append([self.clip_range[0], self.clip_range[0] + 8]),
                     lambda e: e['entries'][0].__setitem__('rom_end', e['entries'][0]['rom_end'] + 8)]:
            expected = deepcopy(self.expected); edit(expected)
            with self.assertRaises(ValueError): residual.reviewed(self.backing, expected)
        with self.assertRaises(ValueError): residual.reviewed(b'x' + self.backing[1:], self.expected)
        # The unplayed tail is checked even though it is not credited: it must be frames plus zero alignment.
        changed = bytearray(self.backing); changed[-1] ^= 1
        expected = dict(self.expected, original_sha256=residual.sha(bytes(changed)))
        with self.assertRaisesRegex(ValueError, 'zero alignment'): residual.reviewed(bytes(changed), expected)

    def test_reviewed_values_are_rederived(self):
        # A clip whose stored frames equal its runtime frames belongs to the ordinary codec.
        for change in ({'runtime_duration': 9, 'runtime_frames': 5}, {'runtime_frames': 4}, {'runtime_duration': 7},
                       {'stored_frames': 4}, {'frame_stride': 12}, {'descriptor_size': 40}, {'pair': 0}):
            with patch.dict(residual.REVIEWED, {124: dict(REVIEWED[124], **change)}):
                with self.assertRaises(ValueError): residual.reviewed(self.backing, self.expected)

    def test_missing_child_and_concurrent_edits_fail(self):
        original = self.source.read_bytes(); self.source.unlink()
        with self.assertRaises(OSError): residual.packed_spans(self.directory, self.expected)
        self.assertFalse(self.source.exists()); self.source.write_bytes(original)
        encode = codec.encode_frames

        def race(record):
            result = encode(record)
            self.source.write_bytes(self.source.read_bytes() + b' ')
            return result
        with patch.object(residual.codec, 'encode_frames', side_effect=race):
            with self.assertRaisesRegex(ValueError, 'changed during packing'):
                residual.packed_spans(self.directory, self.expected)


class ResidualAnimationRulingTests(unittest.TestCase):
    def test_unplayed_frames_are_not_credited_without_a_maintainer_ruling(self):
        # The only assertion to change if the maintainer rules that stored-but-unplayed frames are creditable.
        self.assertIs(residual.CREDIT_UNPLAYED_FRAMES, False)


@unittest.skipUnless((ROOT / 'roms/baserom.us.z64').is_file(), 'owned US ROM unavailable')
class ResidualAnimationRomTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        from scripts import model_assets, rzip_archive
        cls.rom, cls.objects = parent.reviewed_objects(ROOT)
        _, cls.layout = model_assets.resolve_rom('us', ROOT / 'roms/baserom.us.z64')
        cls.game = rzip_archive.game_archive(cls.rom, cls.layout['game_start'], cls.layout['game_end'])

    def ranges(self):
        credited, uncredited, frames = [], {}, {}
        for expected, _ in self.objects:
            backing = self.rom[expected['rom_start']:expected['rom_end']]
            self.assertEqual(bool(residual.input_files(backing, expected)), expected['part'] != '00D3CBA0')
            manifest, records = residual.reviewed(backing, expected)
            uncredited[expected['part']] = residual.uncredited_ranges(expected)
            for item in manifest['clips']:
                record = records[str(item['entry'])][str(item['pair'])]
                fresh = residual._encoded(record, item['uncredited_tail'] is None)
                self.assertEqual(fresh, self.rom[item['rom_start']:item['rom_end']])
                credited.append([item['rom_start'], item['rom_end']])
                frames[item['entry']] = (item['stored_frames'], item['runtime_frames'], len(record['frames']))
        return credited, uncredited, frames

    def test_prefix_contract_credits_the_consumer_reached_prefix_of_two_clips(self):
        with patch.object(residual, 'CREDIT_UNPLAYED_FRAMES', False):
            credited, uncredited, frames = self.ranges()
        self.assertEqual(credited, [[0xe8ed48, 0xe8f84a], [0xf07840, 0xf11867]])
        self.assertEqual(sum(b - a for a, b in credited), 43817)
        self.assertEqual(uncredited, {'00D3CBA0': [[0xd3cc80, 0xd3d1c0], [0xd42d88, 0xd43068]],
                                      '00E86CF8': [[0xe8f84a, 0xe8fa98]], '00EEC120': [[0xf11867, 0xf118f8]]})
        self.assertEqual(frames, {124: (79, 65, 65), 146: (294, 293, 293)})

    def test_ruling_switch_completes_two_objects_and_leaves_entries_82_and_83_raw(self):
        with patch.object(residual, 'CREDIT_UNPLAYED_FRAMES', True):
            credited, uncredited, frames = self.ranges()
        self.assertEqual(credited, [[0xe8ed48, 0xe8fa98], [0xf07840, 0xf118f8]])
        self.assertEqual(sum(b - a for a, b in credited), 44552)
        self.assertEqual(uncredited, {'00D3CBA0': [[0xd3cc80, 0xd3d1c0], [0xd42d88, 0xd43068]],
                                      '00E86CF8': [], '00EEC120': []})
        self.assertEqual(frames, {124: (79, 65, 79), 146: (294, 293, 294)})

    def test_runtime_evidence_and_guards(self):
        evidence = residual.verify_runtime(self.rom, self.layout, self.game)
        self.assertEqual([(c['entry'], c['logical_indices'], c['runtime_duration'], c['runtime_frames'])
                          for c in evidence['clips']], [(124, [37], 255, 65), (146, [23], 585, 293)])
        data_offset = 0x80099426 - int(self.layout['game_data_vram'])
        code_offset = 0x1505E0C4 - int(self.layout['game_vram'])
        for field, offset in (('data', data_offset), ('data', data_offset + 1),
                              ('code', code_offset), ('code', code_offset + 1419)):
            changed = bytearray(getattr(self.game, field)); changed[offset] ^= 1
            fake = type('Game', (), {'code': self.game.code, 'data': self.game.data, field: bytes(changed)})
            with self.assertRaises(ValueError): residual.verify_runtime(self.rom, self.layout, fake)

    def test_ordinary_codec_still_rejects_the_runtime_view(self):
        # The accepted contract is not relaxed: under the runtime duration these clips keep a tail.
        for entry, duration in ((124, 255), (146, 585)):
            expected = next(e for e, _ in self.objects if any(x['entry'] == entry for x in e['entries']))
            item = next(x for x in expected['entries'] if x['entry'] == entry)
            segments = accepted.animation_segments(self.rom[item['rom_start']:item['rom_end']])
            pair = residual.REVIEWED[entry]['pair']
            with self.assertRaisesRegex(ValueError, 'post-duration'):
                accepted.clip_records(segments[pair * 2].data, segments[pair * 2 + 1].data, runtime_duration=duration)


if __name__ == '__main__':
    unittest.main()
