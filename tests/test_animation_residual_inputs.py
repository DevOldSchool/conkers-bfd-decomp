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
        # An object whose entries are all unreviewed has no residual child at all.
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

        def race(record, **options):
            result = encode(record, **options)
            self.source.write_bytes(self.source.read_bytes() + b' ')
            return result
        with patch.object(residual.codec, 'encode_frames', side_effect=race):
            with self.assertRaisesRegex(ValueError, 'changed during packing'):
                residual.packed_spans(self.directory, self.expected)


class WideRootZInputsTests(unittest.TestCase):
    """The five-bit root Z width contract on a made-up entry (no ROM needed)."""

    def setUp(self):
        temp = tempfile.TemporaryDirectory(); self.addCleanup(temp.cleanup)
        self.directory = Path(temp.name)
        variant = codec.WIDE_ROOT_Z
        # 5 frames at step 2 under a duration byte of 9; the 16-bit root Z makes 14 bytes per frame.
        self.record = clip(duration=9, root_bit_widths=[3, 0, 16], optional_words={'flag_40': 100},
                           separate_frame_decode=codec.UNKNOWN, header_variant=variant)
        self.fresh = codec.encode_clip(self.record, header_variant=variant)
        self.assertEqual((len(self.fresh[0]), self.fresh[0][5], self.fresh[0][7]), (32, 14, 0xd0))
        # Two ordinary clips of the entry; the fixture gives every clip the same frame 0 pose.
        self.sibling = codec.encode_clip(clip(frames=3, duration=5))
        self.later = codec.encode_clip(clip(frames=3, duration=5, root_bit_widths=[3, 0, 2]))
        self.row = {'pair': 1, 'descriptor_size': 32, 'frame_stride': 14, 'stored_frames': 5, 'logical_indices': [],
                    'runtime_duration': None, 'runtime_frames': 0, 'header_variant': variant,
                    'start_pose_pairs': [0, 2], 'moving_rotation_channels': 4}
        reviewed = patch.dict(residual.REVIEWED, {83: self.row}, clear=True); reviewed.start()
        self.addCleanup(reviewed.stop)
        self.backing = container([*self.sibling, *self.fresh, *self.later])
        start = 100 + 48 + sum(map(len, self.sibling))
        self.clip_range = [start, start + sum(map(len, self.fresh))]
        self.expected = {'part': '00D3CBA0', 'rom_start': 100, 'rom_end': 100 + len(self.backing),
                         'original_sha256': residual.sha(self.backing),
                         'entries': [{'entry': 83, 'pair_count': 3, 'excluded_pair': 1, 'rom_start': 100,
                                      'rom_end': 100 + len(self.backing), 'clips': [{'pair': 0}, {'pair': 2}]}],
                         'rom_ranges': [[100 + 48, start], [self.clip_range[1], 100 + len(self.backing)]]}
        (self.directory / 'backing.bin').write_bytes(self.backing)
        child = self.directory / residual.DIRECTORY
        child.mkdir()
        for name, data in residual.input_files(self.backing, self.expected).items():
            (child / name).write_bytes(data)
        self.source = child / 'clips.json'

    def test_whole_clip_is_credited_and_the_object_is_complete(self):
        self.assertEqual(residual.residual_ranges(self.expected), [self.clip_range])
        self.assertEqual(residual.uncredited_ranges(self.expected), [])
        self.assertEqual(residual.packed_spans(self.directory, self.expected),
                         [(self.clip_range[0] - 100, b''.join(self.fresh))])
        self.assertEqual(json.loads(self.source.read_text()), {'83': {'1': self.record}})
        item, = json.loads((self.directory / residual.DIRECTORY / 'manifest.json').read_text())['clips']
        self.assertEqual((item['header_variant'], item['credited_frames'], item['runtime_frames'],
                          item['uncredited_tail'], item['start_pose_pairs']), (codec.WIDE_ROOT_Z, 5, 0, None, [0, 2]))
        self.assertEqual(item['note'], residual.WIDE_ROOT_Z_NOTE)

    def test_a_changed_source_value_fails_the_check(self):
        original = json.loads(self.source.read_text())
        edits = [lambda c: c['frames'][0]['root_offsets'].__setitem__(2, 2),
                 lambda c: c['frames'][4]['root_offsets'].__setitem__(2, 0),
                 lambda c: c['frames'][2]['rotation_offsets'].__setitem__(0, 0),
                 lambda c: c.__setitem__('separate_frame_decode', True),
                 lambda c: c.__setitem__('separate_frame_decode', False),
                 lambda c: c.__setitem__('separate_frame_decode', None),
                 lambda c: c.pop('separate_frame_decode'),
                 lambda c: c['root_bit_widths'].__setitem__(2, 15),
                 lambda c: c['root_bit_widths'].__setitem__(2, 17),
                 lambda c: c['root_bit_widths'].__setitem__(1, 16),
                 lambda c: c['optional_words'].__setitem__('flag_40', 101),
                 lambda c: c.__setitem__('keyframe_step', 1),
                 lambda c: c.pop('header_variant'),
                 lambda c: c.__setitem__('header_variant', codec.SHORT_HEADER),
                 lambda c: c['frames'].pop()]
        for index, edit in enumerate(edits):
            changed = deepcopy(original); edit(changed['83']['1']); self.source.write_text(json.dumps(changed))
            with self.assertRaises(ValueError, msg=str(index)):
                residual.packed_spans(self.directory, self.expected)
            self.assertEqual(json.loads(self.source.read_text()), changed)       # the edit is kept, not replaced
        text = json.dumps(original)
        flag = '"separate_frame_decode": "unknown"'
        self.source.write_text(text.replace(flag, '"separate_frame_decode": false, ' + flag))
        with self.assertRaisesRegex(ValueError, 'repeats a field'):
            residual.packed_spans(self.directory, self.expected)
        self.source.write_text(text)
        self.assertEqual(len(residual.packed_spans(self.directory, self.expected)), 1)

    def test_the_data_checks_behind_the_variant(self):
        segments = accepted.animation_segments(self.backing)
        check = lambda row, d=self.fresh[0], s=self.fresh[1]: residual._checked_variant_clip(d, s, row, segments)
        self.assertEqual(check(self.row), self.record)
        # A clip the ordinary layout explains, a played clip, a clip without a travel total,
        # a header whose duration and step give another frame count, and a different frame 0.
        with self.assertRaisesRegex(ValueError, 'ordinary layout explains'):
            check(self.row, *self.sibling)
        for change in ({'runtime_frames': 1}, {'runtime_duration': 9}, {'logical_indices': [0]}):
            with self.assertRaisesRegex(ValueError, 'nothing plays'):
                check(dict(self.row, **change))
        variant = codec.WIDE_ROOT_Z
        for changes, message in (({'optional_words': {}}, 'travel total'), ({'optional_words': {'flag_40': 0}}, 'travel total'),
                                 ({'duration': 11}, 'frame counts changed')):
            record = clip(**{'duration': 9, 'root_bit_widths': [3, 0, 16], 'optional_words': {'flag_40': 100},
                             'separate_frame_decode': codec.UNKNOWN, 'header_variant': variant, **changes})
            with self.assertRaisesRegex(ValueError, message):
                check(self.row, *codec.encode_clip(record, header_variant=variant))
        # A second parser reads the stored bytes with the field cut out; its disagreement is fatal.
        plain = residual._without_root_z_field(*self.fresh, self.record)
        self.assertEqual((plain[0][5], plain[0][7]), (12, 0xc0))
        ordinary = {key: value for key, value in self.record.items() if key != 'header_variant'}
        ordinary.update(separate_frame_decode=False, root_bit_widths=[3, 0, 0], frames=[
            {**frame, 'root_offsets': [*frame['root_offsets'][:2], 0]} for frame in self.record['frames']])
        self.assertEqual(codec.decode_clip(*plain, 5), ordinary)
        read = accepted.clip_records

        def misread(*args, **options):
            result = read(*args, **options)
            result['frames'][3]['rotation_offsets'][0] ^= 1
            return result
        with patch.object(residual.model_animation_build, 'clip_records', side_effect=misread):
            with self.assertRaisesRegex(ValueError, 'disagree with the accepted clip codec'):
                check(self.row)
        moved = deepcopy(self.record); moved['frames'][0]['rotation_offsets'][0] ^= 1
        with self.assertRaisesRegex(ValueError, 'starting pose'):
            check(self.row, *codec.encode_clip(moved, header_variant=variant))
        moved = deepcopy(self.record); moved['frames'][0]['root_offsets'][0] ^= 2
        with self.assertRaisesRegex(ValueError, 'starting pose'):
            check(self.row, *codec.encode_clip(moved, header_variant=variant))
        for change in ({'start_pose_pairs': []}, {'start_pose_pairs': [1]}, {'start_pose_pairs': [3]},
                       {'moving_rotation_channels': 5}):
            with self.assertRaisesRegex(ValueError, 'start pose evidence'):
                check(dict(self.row, **change))


class ResidualAnimationRulingTests(unittest.TestCase):
    def test_unplayed_frames_are_credited_by_the_ruling_of_2026_12_23(self):
        # Maintainer ruling of 2026-12-23: stored-but-unplayed frames of these two clips count.
        self.assertIs(residual.CREDIT_UNPLAYED_FRAMES, True)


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
            manifest, records = residual.reviewed(backing, expected)
            uncredited[expected['part']] = residual.uncredited_ranges(expected)
            for item in manifest['clips']:
                record = records[str(item['entry'])][str(item['pair'])]
                fresh = residual._encoded(record, item['uncredited_tail'] is None, item.get('header_variant'))
                self.assertEqual(fresh, self.rom[item['rom_start']:item['rom_end']])
                credited.append([item['rom_start'], item['rom_end']])
                frames[item['entry']] = (item['stored_frames'], item['runtime_frames'], len(record['frames']))
        return credited, uncredited, frames

    def test_prefix_contract_credits_the_consumer_reached_prefix_of_the_routed_clips(self):
        with patch.object(residual, 'CREDIT_UNPLAYED_FRAMES', False):
            credited, uncredited, frames = self.ranges()
        # The switch does not concern clip 82/0: no frame of it is ever played.
        # The switch does not concern clip 83/18 either, for the same reason.
        self.assertEqual(credited, [[0xd3cc80, 0xd3d1c0], [0xd42d88, 0xd43068],
                                    [0xe8ed48, 0xe8f84a], [0xf07840, 0xf11867]])
        self.assertEqual(sum(b - a for a, b in credited), 1344 + 736 + 43817)
        self.assertEqual(uncredited, {'00D3CBA0': [],
                                      '00E86CF8': [[0xe8f84a, 0xe8fa98]], '00EEC120': [[0xf11867, 0xf118f8]]})
        self.assertEqual(frames, {82: (75, 0, 75), 83: (8, 0, 8), 124: (79, 65, 65), 146: (294, 293, 293)})

    def test_ruling_switch_and_both_unrouted_clips_complete_all_three_objects(self):
        with patch.object(residual, 'CREDIT_UNPLAYED_FRAMES', True):
            credited, uncredited, frames = self.ranges()
        self.assertEqual(credited, [[0xd3cc80, 0xd3d1c0], [0xd42d88, 0xd43068],
                                    [0xe8ed48, 0xe8fa98], [0xf07840, 0xf118f8]])
        self.assertEqual(sum(b - a for a, b in credited), 1344 + 736 + 44552)
        self.assertEqual(uncredited, {'00D3CBA0': [], '00E86CF8': [], '00EEC120': []})
        self.assertEqual(frames, {82: (75, 0, 75), 83: (8, 0, 8), 124: (79, 65, 79), 146: (294, 293, 294)})
        # Without the row of clip 83/18 its 736 bytes are the one raw gap again.
        with patch.dict(residual.REVIEWED, {k: v for k, v in residual.REVIEWED.items() if k != 83}, clear=True):
            _, uncredited, _ = self.ranges()
        self.assertEqual(uncredited, {'00D3CBA0': [[0xd42d88, 0xd43068]], '00E86CF8': [], '00EEC120': []})

    def test_header_variant_of_clip_82_0_comes_from_the_data(self):
        expected = next(e for e, _ in self.objects if e['part'] == '00D3CBA0')
        entry = next(e for e in expected['entries'] if e['entry'] == 82)
        raw = self.rom[entry['rom_start']:entry['rom_end']]
        descriptor, stream = (part.data for part in accepted.animation_segments(raw)[:2])
        self.assertEqual((len(descriptor), len(stream)), (64, 1280))
        # The game's layout runs out of words; the eight-byte header closes everything.
        with self.assertRaisesRegex(ValueError, 'truncated'):
            codec.decode_descriptor(descriptor)
        record = codec.decode_clip(descriptor, stream, 75, header_variant=codec.SHORT_HEADER)
        self.assertEqual((record['duration'], record['joint_count'], len(record['frames'])), (75, 8, 75))
        self.assertEqual((sum(codec._channel_widths(record)), codec.frame_stride(record)), (82, 17))
        self.assertEqual(stream[75 * 17:], bytes(5))
        self.assertNotIn('keyframe_step', record)
        self.assertEqual(b''.join(codec.encode_clip(record, header_variant=codec.SHORT_HEADER)),
                         self.rom[0xd3cc80:0xd3d1c0])
        manifest, records = residual.reviewed(self.rom[expected['rom_start']:expected['rom_end']], expected)
        self.assertEqual(records['82'], {'0': record})
        clip_row = next(row for row in manifest['clips'] if row['entry'] == 82)
        self.assertEqual((clip_row['header_variant'], clip_row['runtime_frames']), (codec.SHORT_HEADER, 0))
        for text in ('Nothing plays this clip', 'func_150A8A18 contradicts it', 'is inference'):
            self.assertIn(text, clip_row['note'])

    def test_variant_clip_is_packed_from_its_source_and_an_edit_is_refused(self):
        expected = next(e for e, _ in self.objects if e['part'] == '00D3CBA0')
        backing = self.rom[expected['rom_start']:expected['rom_end']]
        with tempfile.TemporaryDirectory() as temporary:
            directory = Path(temporary)
            (directory / 'backing.bin').write_bytes(backing)
            child = directory / residual.DIRECTORY
            child.mkdir()
            for name, data in residual.input_files(backing, expected).items():
                (child / name).write_bytes(data)
            (offset, fresh), (other, wide) = residual.packed_spans(directory, expected)
            self.assertEqual((expected['rom_start'] + offset, len(fresh)), (0xd3cc80, 1344))
            self.assertEqual((expected['rom_start'] + other, len(wide)), (0xd42d88, 736))
            self.assertEqual(fresh, self.rom[0xd3cc80:0xd3d1c0])
            records = json.loads((child / 'clips.json').read_text())
            records['82']['0']['frames'][0]['rotation_offsets'][3] ^= 1   # a used channel
            (child / 'clips.json').write_text(json.dumps(records, indent=2) + '\n')
            with self.assertRaises(ValueError):
                residual.packed_spans(directory, expected)

    def test_header_variant_is_pinned_to_clip_82_0(self):
        self.assertEqual({entry: row['header_variant'] for entry, row in residual.REVIEWED.items()
                          if 'header_variant' in row}, {82: codec.SHORT_HEADER, 83: codec.WIDE_ROOT_Z})
        # The variant explains neither clip 83/18 nor a clip the ordinary layout explains.
        expected = next(e for e, _ in self.objects if e['part'] == '00D3CBA0')
        entry = next(e for e in expected['entries'] if e['entry'] == 83)
        segments = accepted.animation_segments(self.rom[entry['rom_start']:entry['rom_end']])
        for variant in (None, codec.SHORT_HEADER):
            with self.assertRaises(ValueError):
                codec.decode_descriptor(segments[36].data, header_variant=variant)
        row = residual.REVIEWED[82]
        with self.assertRaisesRegex(ValueError, 'ordinary layout explains'):
            residual._checked_variant_clip(segments[0].data, segments[1].data, row)
        # A route that selected the clip would end the review.
        with patch.dict(residual.REVIEWED, {82: dict(row, pair=1)}):
            with self.assertRaisesRegex(ValueError, 'a route selects'):
                residual.verify_runtime(self.rom, self.layout, self.game)
        backing = self.rom[expected['rom_start']:expected['rom_end']]
        for change in ({'stored_frames': 74}, {'frame_stride': 16}, {'descriptor_size': 72},
                       {'runtime_frames': 1}, {'runtime_duration': 255}, {'logical_indices': [3]}):
            with patch.dict(residual.REVIEWED, {82: dict(row, **change)}), self.assertRaises(ValueError):
                residual.reviewed(backing, expected)

    def clip_83_18(self):
        expected = next(e for e, _ in self.objects if e['part'] == '00D3CBA0')
        entry = next(e for e in expected['entries'] if e['entry'] == 83)
        segments = accepted.animation_segments(self.rom[entry['rom_start']:entry['rom_end']])
        return expected, segments, segments[36].data, segments[37].data

    def test_sixteen_bit_field_closes_the_stride_of_clip_83_18(self):
        expected, segments, descriptor, stream = self.clip_83_18()
        variant = codec.WIDE_ROOT_Z
        self.assertEqual((len(descriptor), len(stream), descriptor[7]), (248, 488, 0x50))
        # As the game reads byte 7 (flags 0x40 and 0x10, root Z width 0) the channels give 59, not 61.
        with self.assertRaisesRegex(ValueError, 'stride differs'):
            codec.decode_descriptor(descriptor)
        record = codec.decode_clip(descriptor, stream, 8, header_variant=variant)
        self.assertEqual((record['duration'], record['keyframe_step'], record['joint_count'], len(record['frames'])),
                         (27, 4, 39, 8))
        self.assertEqual(codec.runtime_frame_count(27, 4), 8)
        self.assertEqual(record['root_bit_widths'], [7, 14, 16])
        self.assertEqual((sum(codec._channel_widths(record)), codec.frame_stride(record)), (487, 61))
        self.assertEqual(len(stream), 8 * 61)                               # no tail
        # The one header bit whose meaning is not recoverable is not given a value.
        self.assertEqual(record['separate_frame_decode'], codec.UNKNOWN)
        self.assertEqual(record['header_variant'], variant)
        self.assertEqual(b''.join(codec.encode_clip(record, header_variant=variant)), self.rom[0xd42d88:0xd43068])
        # Measured, not explained: the field needs all 16 bits, it is 0 in frame 6, and it runs
        # 32,256 from first to last frame against the header's travel total of 31,248.
        travel = [frame['root_offsets'][2] for frame in record['frames']]
        self.assertEqual((max(travel).bit_length(), travel[6], travel[-1] - travel[0],
                          record['optional_words']), (16, 0, 32256, {'flag_40': 31248}))
        backing = self.rom[expected['rom_start']:expected['rom_end']]
        manifest, records = residual.reviewed(backing, expected)
        self.assertEqual(records['83'], {'18': record})
        row = next(item for item in manifest['clips'] if item['entry'] == 83)
        self.assertEqual((row['header_variant'], row['runtime_frames'], row['logical_indices'], row['uncredited_tail'],
                          row['start_pose_pairs'], row['moving_rotation_channels']),
                         (variant, 0, [], None, [2, 6], 55))
        for text in ('Nothing plays this clip', 'no game code parses this layout', 'Measured:', 'Inferred:',
                     'for this clip only', 'would take the width as 0 and misread the clip',
                     'separate_frame_decode is "unknown"', 'not recoverable', 'frame 6 is 0 as stored'):
            self.assertIn(text, row['note'])

    def test_start_pose_fixes_the_place_and_width_of_the_field(self):
        expected, segments, descriptor, stream = self.clip_83_18()
        row = residual.REVIEWED[83]
        record = residual._checked_variant_clip(descriptor, stream, row, segments)
        # Pairs 2 and 6 start in the pose of frame 0; pair 3 differs in one moving channel.
        for change in ({'start_pose_pairs': [3]}, {'start_pose_pairs': [2, 6, 3]}, {'start_pose_pairs': []},
                       {'start_pose_pairs': [18]}, {'start_pose_pairs': [37]}, {'moving_rotation_channels': 54}):
            with self.assertRaisesRegex(ValueError, 'start(ing)? pose'):
                residual._check_wide_root_z_clip(record, dict(row, **change), segments, descriptor, stream)
        # The measurement is about the 55 channels that move in this clip and root X and Y.  The
        # clip holds its other 62 channels at zero, and 32 of those differ from the siblings.
        for pair in (2, 6):
            other = segments[pair * 2].data
            size = residual.model_assets.parse_character_animation_descriptor(other).frame_byte_size
            pose = residual.model_assets.decode_character_animation_frame(other, segments[pair * 2 + 1].data[:size])
            flat = [value for joint in pose.encoded_rotations for value in joint]
            mine = [(c['base'] + (o << 5)) & 0xffff
                    for c, o in zip(record['rotation_channels'], record['frames'][0]['rotation_offsets'])]
            still = [i for i, c in enumerate(record['rotation_channels']) if not c['bit_width']]
            self.assertEqual((len(still), sum(mine[i] != flat[i] for i in still), {mine[i] for i in still},
                              sum(a == b for a, b in zip(mine, flat))), (62, 32, {0}, 85))
        # The 16 bits anywhere else in the frame, or any other frame first, is a different pose.
        moved = deepcopy(record)
        moved['frames'][0], moved['frames'][1] = moved['frames'][1], moved['frames'][0]
        with self.assertRaisesRegex(ValueError, 'starting pose'):
            residual._check_wide_root_z_clip(moved, row, segments,
                                             *codec.encode_clip(moved, header_variant=codec.WIDE_ROOT_Z))
        # With the field cut out of the stored bytes the accepted codec reads the other values.
        plain_descriptor, plain_stream = residual._without_root_z_field(descriptor, stream, record)
        self.assertEqual((len(plain_descriptor), plain_descriptor[5], plain_descriptor[7], len(plain_stream)),
                         (248, 59, 0x40, 8 * 59))
        old = accepted.clip_records(plain_descriptor, plain_stream, runtime_duration=27)
        self.assertEqual([f['rotation_offsets'] for f in old['frames']],
                         [f['rotation_offsets'] for f in record['frames']])
        self.assertEqual([f['root_offsets'] for f in old['frames']],
                         [[*f['root_offsets'][:2], 0] for f in record['frames']])
        bits = int.from_bytes(stream[:61], 'big')
        field = bits >> (488 - 37) & 0xffff                                  # bits 21..36 of frame 0
        self.assertEqual(field, record['frames'][0]['root_offsets'][2])
        end = (bits >> (488 - 21) << (488 - 21)) | (bits & ((1 << (488 - 37)) - 1)) << 16 | field << 1
        with self.assertRaises(ValueError):                                  # the field at the frame end
            residual._checked_variant_clip(descriptor, end.to_bytes(61, 'big') + stream[61:], row, segments)

    def test_clip_83_18_is_packed_from_its_source_and_every_edit_is_refused(self):
        expected, _, _, _ = self.clip_83_18()
        backing = self.rom[expected['rom_start']:expected['rom_end']]
        with tempfile.TemporaryDirectory() as temporary:
            directory = Path(temporary)
            (directory / 'backing.bin').write_bytes(backing)
            child = directory / residual.DIRECTORY
            child.mkdir()
            for name, data in residual.input_files(backing, expected).items():
                (child / name).write_bytes(data)
            spans = dict(residual.packed_spans(directory, expected))
            self.assertEqual(spans[0xd42d88 - expected['rom_start']], self.rom[0xd42d88:0xd43068])
            original = json.loads((child / 'clips.json').read_text())
            self.assertEqual(original['83']['18']['separate_frame_decode'], 'unknown')
            moving = lambda c: next(i for i, x in enumerate(c['rotation_channels']) if x['bit_width'])
            edits = [lambda c: c['frames'][0]['root_offsets'].__setitem__(2, c['frames'][0]['root_offsets'][2] ^ 1),
                     lambda c: c['frames'][6]['root_offsets'].__setitem__(2, 1),            # the unexplained zero
                     lambda c: c['frames'][7]['rotation_offsets'].__setitem__(
                         moving(c), c['frames'][7]['rotation_offsets'][moving(c)] ^ 1),
                     lambda c: c['frames'][3]['root_offsets'].__setitem__(1, c['frames'][3]['root_offsets'][1] ^ 1),
                     lambda c: c.__setitem__('separate_frame_decode', True),
                     lambda c: c.__setitem__('separate_frame_decode', False),
                     lambda c: c.__setitem__('separate_frame_decode', 'Unknown'),
                     lambda c: c['root_bit_widths'].__setitem__(2, 15),
                     lambda c: c['root_bit_widths'].__setitem__(2, 17),
                     lambda c: c['root_bit_widths'].__setitem__(2, 0),
                     lambda c: c['optional_words'].__setitem__('flag_40', 32256),
                     lambda c: c['optional_words'].pop('flag_40'),
                     lambda c: c.__setitem__('duration', 28),
                     lambda c: c.__setitem__('keyframe_step', 3),
                     lambda c: c.__setitem__('header_variant', codec.SHORT_HEADER),
                     lambda c: c.pop('header_variant'),
                     lambda c: c['frames'].pop(),
                     lambda c: c.__setitem__('tail', '00')]
            for index, edit in enumerate(edits):
                changed = deepcopy(original); edit(changed['83']['18'])
                (child / 'clips.json').write_text(json.dumps(changed, indent=2) + '\n')
                with self.assertRaises(ValueError, msg=str(index)):
                    residual.packed_spans(directory, expected)
            # A field given twice is refused, whichever value comes last.
            text = json.dumps(original, indent=2) + '\n'
            flag = '"separate_frame_decode": "unknown"'
            self.assertEqual(text.count(flag), 1)
            for repeated in (flag.replace('"unknown"', 'true') + ', ' + flag, flag + ', ' + flag):
                (child / 'clips.json').write_text(text.replace(flag, repeated))
                with self.assertRaisesRegex(ValueError, 'repeats a field'):
                    residual.packed_spans(directory, expected)
            (child / 'clips.json').write_text(text)
            self.assertEqual(dict(residual.packed_spans(directory, expected)), spans)

    def test_five_bit_root_z_width_is_pinned_to_clip_83_18(self):
        expected, segments, descriptor, stream = self.clip_83_18()
        variant = codec.WIDE_ROOT_Z
        row = residual.REVIEWED[83]
        # The variant explains no other clip of the object: not 82/0, and none the ordinary layout reads.
        first = next(e for e in expected['entries'] if e['entry'] == 82)
        other = accepted.animation_segments(self.rom[first['rom_start']:first['rom_end']])
        with self.assertRaises(ValueError):
            codec.decode_descriptor(other[0].data, header_variant=variant)
        accepted_by_variant = []
        for pair in range(37):
            try:
                codec.decode_descriptor(segments[pair * 2].data, header_variant=variant)
            except ValueError:
                continue
            accepted_by_variant.append(pair)
        self.assertEqual(accepted_by_variant, [18])
        with self.assertRaisesRegex(ValueError, 'ordinary layout explains'):
            residual._checked_variant_clip(segments[0].data, segments[1].data, row, segments)
        # A route of either model that selected the clip would end the review.
        for pair in (17, 19):
            with patch.dict(residual.REVIEWED, {83: dict(row, pair=pair)}):
                with self.assertRaisesRegex(ValueError, 'a route selects'):
                    residual.verify_runtime(self.rom, self.layout, self.game)
        # Also a route in the table of one model alone: the two tables are read separately.
        payload, parse = residual._route_payload, residual.model_assets.parse_character_animation_route_table
        for model in (83, 165):
            seen = []

            def routed(rom, entry):
                seen.append(entry.index)
                return payload(rom, entry)

            def table(data):
                rows = parse(data)
                return [*rows, dict(rows[0], pair_index=18)] if seen[-1] == model else rows
            with patch.object(residual, '_route_payload', side_effect=routed), \
                    patch.object(residual.model_assets, 'parse_character_animation_route_table', side_effect=table):
                with self.assertRaisesRegex(ValueError, 'a route selects'):
                    residual.verify_runtime(self.rom, self.layout, self.game)
            self.assertIn(model, seen)
        # And the entry must still be among the models that use its clips.
        with patch.object(residual, 'clip_model_users', return_value=[165]):
            with self.assertRaisesRegex(ValueError, 'no longer uses its own clips'):
                residual.verify_runtime(self.rom, self.layout, self.game)
        backing = self.rom[expected['rom_start']:expected['rom_end']]
        for change in ({'stored_frames': 7}, {'frame_stride': 59}, {'descriptor_size': 240}, {'runtime_frames': 8},
                       {'runtime_duration': 27}, {'logical_indices': [18]}, {'header_variant': codec.SHORT_HEADER},
                       {'start_pose_pairs': [3]}, {'moving_rotation_channels': 56}):
            with patch.dict(residual.REVIEWED, {83: dict(row, **change)}), self.assertRaises(ValueError):
                residual.reviewed(backing, expected)

    def test_runtime_evidence_and_guards(self):
        evidence = residual.verify_runtime(self.rom, self.layout, self.game)
        self.assertEqual([(c['entry'], c['logical_indices'], c['runtime_duration'], c['runtime_frames'])
                          for c in evidence['clips']],
                         [(82, [], None, 0), (83, [], None, 0), (124, [37], 255, 65), (146, [23], 585, 293)])
        # func_15084D00: model 165 takes its clips from entry 83, and has a route table of its own.
        self.assertEqual({c['entry']: c['clip_users'] for c in evidence['clips'] if 'clip_users' in c},
                         {82: [82], 83: [83, 165]})
        group_offset = 0x8009D94C - int(self.layout['game_data_vram'])      # the group of 83 and 165
        self.assertEqual(self.game.data[group_offset:group_offset + 2], bytes([83, 165]))
        selector = 0x15084D00 - int(self.layout['game_vram'])
        for field, offset in (('data', group_offset + 1), ('code', selector)):
            changed = bytearray(getattr(self.game, field)); changed[offset] ^= 1
            fake = type('Game', (), {'code': self.game.code, 'data': self.game.data, field: bytes(changed)})
            with self.assertRaises(ValueError): residual.verify_runtime(self.rom, self.layout, fake)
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
