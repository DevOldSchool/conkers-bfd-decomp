"""Extent, prefix and fail-closed checks for the residual animation clip codec (no ROM needed)."""
from copy import deepcopy
import unittest

from scripts import animation_residual_codec as codec
from scripts import model_animation_build as accepted


def channel(base=0, width=0, scale_base=None, scale_width=None):
    return {'base': base, 'bit_width': width, 'scale_base': scale_base, 'scale_bit_width': scale_width}


def clip(frames=5, **changes):
    """Two joints, joint 1 translated, one scaled channel: 6 + ceil(50 / 8) = 13 bytes per frame."""
    record = {'joint_count': 2, 'root_base': [-1, 0, 3], 'duration': 255,
              'keyframe_step': 2, 'root_bit_widths': [3, 0, 9], 'optional_words': {},
              'translation_joints': [1], 'separate_frame_decode': False,
              'rotation_channels': [channel(0xf920, 9), channel(), channel(0x40, 7, 0x4000, 9),
                                    channel(0xffe0, 1), channel(0x20, 12), channel()],
              'frames': []}
    record.update(changes)
    widths = codec._channel_widths(record)
    for index in range(frames):
        record['frames'].append({
            'joint_translations': [[index, -index, 7]] * (len(record['translation_joints'] or [])),
            'root_offsets': [(index * 5 + 1) % (1 << width) for width in record['root_bit_widths']],
            'rotation_offsets': [(index * 37 + k) % (1 << c['bit_width']) for k, c in enumerate(record['rotation_channels'])],
            'scale_offsets': [None if c['scale_bit_width'] is None else (index * 11) % (1 << c['scale_bit_width'])
                              for c in record['rotation_channels']]})
    assert sum(widths) % 8, 'fixture keeps packed alignment bits'
    return record


class ResidualAnimationCodecTests(unittest.TestCase):
    def test_clip_round_trips_and_matches_accepted_codec_over_stored_extent(self):
        record = clip()
        descriptor, stream = codec.encode_clip(record)
        self.assertEqual((len(descriptor) % 8, len(stream) % 8, descriptor[5]), (0, 0, 13))
        self.assertEqual(descriptor[:10], bytes([0xff, 3, 0, 255, 3, 13, 0x30, 0x89, 1, 0]))
        self.assertEqual(codec.decode_clip(descriptor, stream, 5), record)
        self.assertEqual(codec.decode_descriptor(descriptor), dict(record, frames=[]))
        self.assertEqual(codec.stored_frame_count(len(stream), 13), 5)
        # The accepted clip codec sees the same frames once told the stored extent (5 frames, step 2).
        old = accepted.clip_records(descriptor, stream, runtime_duration=9)
        self.assertEqual(old['frames'], record['frames'])
        self.assertEqual(accepted.encode_clip(old, runtime_duration=9), (descriptor, stream))
        # Under a shorter runtime duration it refuses the stored tail instead of hiding it.
        with self.assertRaisesRegex(ValueError, 'post-duration'):
            accepted.clip_records(descriptor, stream, runtime_duration=5)

    def test_frame_counts(self):
        # func_1502D824: limit 585 / step 2 and limit 255 / step 4 reach frames 0..292 and 0..64.
        self.assertEqual([codec.runtime_frame_count(*x) for x in ((585, 2), (586, 2), (255, 4), (5, 2), (5, 1))],
                         [293, 294, 65, 3, 5])
        self.assertEqual(codec.stored_frame_count(40872, 139), 294)
        self.assertEqual(codec.stored_frame_count(3320, 42), 79)
        for size, stride in ((16, 2), (40872, 138), (3321, 42), (3328, 42), (0, 42), (40, 42)):
            with self.assertRaises(ValueError):
                codec.stored_frame_count(size, stride)
        for duration, step in ((0, 1), (5, 0), (5.0, 1)):
            with self.assertRaises(ValueError):
                codec.runtime_frame_count(duration, step)

    def test_descriptor_and_leading_frames_are_a_prefix_of_the_whole_clip(self):
        record = clip()
        descriptor, stream = codec.encode_clip(record)
        self.assertEqual(codec.encode_descriptor(record), descriptor)
        self.assertEqual(codec.encode_frames(record) + bytes(7), stream)       # 65 bytes + derived alignment
        played = dict(record, frames=record['frames'][:3])
        self.assertEqual(codec.encode_descriptor(played), descriptor)          # the descriptor is frame-independent
        self.assertEqual(codec.encode_frames(played), stream[:39])
        with self.assertRaises(ValueError):
            codec.encode_frames(dict(record, frames=[]))

    def test_only_the_consumer_layout_exists_unless_the_variant_is_named(self):
        record = clip()
        descriptor, stream = codec.encode_clip(record)
        self.assertFalse(hasattr(codec, 'LAYOUTS'))
        with self.assertRaises(ValueError):                    # a layout selector is not a field
            codec.encode_clip(dict(record, layout='header8'))
        with self.assertRaises(TypeError):                     # and not a decode argument
            codec.decode_clip(descriptor, stream, 'header8', 5)
        # Byte 7's low nibble is the root Z width (0x150A8CFC): 0x50 means flags 0x40|0x10 with a
        # zero-width Z, so a stride that would only close with a wider Z is rejected.
        wide = bytearray(codec.encode_descriptor(clip(root_bit_widths=[3, 0, 0], optional_words={'flag_40': 31248},
                                                      translation_joints=None, separate_frame_decode=True)))
        self.assertEqual(wide[7], 0x50)
        self.assertEqual(codec.decode_descriptor(bytes(wide))['root_bit_widths'][2], 0)
        wide[5] += 2
        with self.assertRaisesRegex(ValueError, 'stride'):
            codec.decode_descriptor(bytes(wide))
        # The channel table starts at byte 10 (0x150A8A3C); a descriptor without the step and
        # reserved bytes does not parse.
        short = descriptor[:8] + descriptor[10:26]              # the channel words end at 26
        self.assertEqual((len(short), descriptor[26:]), (24, bytes(6)))
        with self.assertRaises(ValueError):
            codec.decode_descriptor(short)
        # Only the caller can name the data-derived header variant, and the record must repeat it.
        variant = codec.SHORT_HEADER
        decoded = codec.decode_clip(short, stream, 5, header_variant=variant)
        named = {**{key: value for key, value in record.items() if key != 'keyframe_step'}, 'header_variant': variant}
        self.assertEqual(decoded, named)
        self.assertEqual(codec.encode_clip(named, header_variant=variant), (short, stream))
        for source, name in ((named, None), (record, variant), (dict(named, keyframe_step=1), variant),
                             (dict(named, header_variant='header8'), variant), (named, 'header8')):
            with self.assertRaises(ValueError):
                codec.encode_clip(source, header_variant=name)
        for data, name in ((descriptor, variant), (short, 'header8')):
            with self.assertRaises(ValueError):
                codec.decode_descriptor(data, header_variant=name)

    def test_five_bit_root_z_width_exists_only_when_named_and_never_states_the_shared_flag(self):
        variant = codec.WIDE_ROOT_Z
        record = clip(root_bit_widths=[3, 0, 16], optional_words={'flag_40': 31248}, translation_joints=None,
                      separate_frame_decode=codec.UNKNOWN, header_variant=variant)
        descriptor, stream = codec.encode_clip(record, header_variant=variant)
        # Byte 7: flag 0x40 and the width 16, whose top bit is the bit the game reads as flag 0x10.
        self.assertEqual((descriptor[7], descriptor[8], descriptor[9]), (0x50, 1, 0))
        self.assertEqual(codec.decode_clip(descriptor, stream, 5, header_variant=variant), record)
        # The game's reading of the same byte, flags 0x40|0x10 and width 0, does not close the stride.
        with self.assertRaisesRegex(ValueError, 'stride'):
            codec.decode_descriptor(descriptor)
        # The ordinary record cannot say 16, and the named record cannot say less or state the flag.
        plain = {key: value for key, value in record.items() if key != 'header_variant'}
        refused = [(plain, None), (dict(plain, separate_frame_decode=True), None), (record, None), (plain, variant),
                   (dict(record, separate_frame_decode=True), variant),
                   (dict(record, separate_frame_decode=False), variant),
                   (dict(record, separate_frame_decode=None), variant),
                   (dict(record, separate_frame_decode='not recoverable'), variant),
                   (dict(record, root_bit_widths=[3, 0, 15]), variant),
                   (dict(record, root_bit_widths=[3, 0, 17]), variant),
                   (dict(record, root_bit_widths=[3, 0, 21]), variant),
                   (dict(record, root_bit_widths=[3, 0, 32]), variant),
                   (dict(record, root_bit_widths=[16, 0, 16]), variant),
                   (dict(record, root_bit_widths=[3, 16, 16]), variant),
                   (dict(record, header_variant=codec.SHORT_HEADER), variant), (record, codec.SHORT_HEADER)]
        for index, (source, name) in enumerate(refused):
            with self.assertRaises(ValueError, msg=str(index)):
                codec.encode_clip(source, header_variant=name)
        # Only 16 was measured: a header whose five bits say anything else is not this variant.
        for low_bits in (0x00, 0x09, 0x11, 0x15, 0x1f):
            other = bytearray(descriptor); other[7] = 0x40 | low_bits
            with self.assertRaisesRegex(ValueError, 'five-bit root Z width of 16'):
                codec.decode_descriptor(bytes(other), header_variant=variant)
        ordinary = codec.encode_descriptor(clip(root_bit_widths=[3, 0, 9]))
        with self.assertRaisesRegex(ValueError, 'five-bit root Z width of 16'):
            codec.decode_descriptor(ordinary, header_variant=variant)
        # An edited travel value changes the bytes and still reparses under the variant only.
        changed = deepcopy(record); changed['frames'][1]['root_offsets'][2] = 0xffff
        again = codec.encode_clip(changed, header_variant=variant)
        self.assertNotEqual(again, (descriptor, stream))
        self.assertEqual(codec.decode_clip(*again, 5, header_variant=variant), changed)
        changed['frames'][1]['root_offsets'][2] = 0x10000
        with self.assertRaises(ValueError):
            codec.encode_clip(changed, header_variant=variant)

    def test_edits_change_bytes_and_reparse(self):
        record = clip()
        original = codec.encode_clip(record)
        edits = [lambda r: r['frames'][4]['rotation_offsets'].__setitem__(4, 4095),
                 lambda r: r['frames'][0]['scale_offsets'].__setitem__(2, 511),
                 lambda r: r['frames'][2]['joint_translations'].__setitem__(0, [-32768, 32767, 0]),
                 lambda r: r['frames'][1]['root_offsets'].__setitem__(2, 0),
                 lambda r: r.__setitem__('duration', 254),
                 lambda r: r['root_base'].__setitem__(1, -128),
                 lambda r: r.__setitem__('keyframe_step', 4),
                 lambda r: r['frames'].append(deepcopy(r['frames'][0])),
                 lambda r: r['frames'].pop()]
        for edit in edits:
            changed = deepcopy(record)
            edit(changed)
            packed = codec.encode_clip(changed)
            self.assertNotEqual(packed, original)
            self.assertEqual(codec.decode_clip(*packed, len(changed['frames'])), changed)

    def test_invalid_sources_are_rejected(self):
        record = clip()
        edits = [lambda r: r.__setitem__('opaque', '00'),
                 lambda r: r.pop('duration'),
                 lambda r: r.__setitem__('layout', 'standard'),
                 lambda r: r.__setitem__('frames', []),
                 lambda r: r['frames'][0].__setitem__('tail', [0]),
                 lambda r: r['frames'][0]['rotation_offsets'].__setitem__(0, 512),
                 lambda r: r['frames'][0]['rotation_offsets'].__setitem__(1, 1),
                 lambda r: r['frames'][0]['rotation_offsets'].__setitem__(0, True),
                 lambda r: r['frames'][0]['scale_offsets'].__setitem__(0, 0),
                 lambda r: r['frames'][0]['scale_offsets'].__setitem__(2, None),
                 lambda r: r['frames'][0]['joint_translations'].append([0, 0, 0]),
                 lambda r: r['frames'][0]['joint_translations'].__setitem__(0, [0, 0, 32768]),
                 lambda r: r['frames'][0]['root_offsets'].pop(),
                 lambda r: r.__setitem__('translation_joints', [2]),
                 lambda r: r.__setitem__('translation_joints', [1, 1]),
                 lambda r: r.__setitem__('joint_count', 65),
                 lambda r: r['rotation_channels'].pop(),
                 lambda r: r['rotation_channels'][0].__setitem__('base', 0xf921),
                 lambda r: r['rotation_channels'][0].__setitem__('bit_width', 16),
                 lambda r: r['rotation_channels'][2].__setitem__('scale_base', None),
                 lambda r: r['rotation_channels'][2].__setitem__('scale_base', 0x4001),
                 lambda r: r['rotation_channels'][0].__setitem__('raw', 0),
                 lambda r: r.__setitem__('root_bit_widths', [3, 0, 16]),
                 lambda r: r.__setitem__('optional_words', {'flag_10': 0}),
                 lambda r: r.__setitem__('optional_words', {'flag_40': 65536}),
                 lambda r: r.__setitem__('duration', 0),
                 lambda r: r.__setitem__('keyframe_step', 257),
                 lambda r: r.__setitem__('separate_frame_decode', 1)]
        for index, edit in enumerate(edits):
            changed = deepcopy(record)
            edit(changed)
            with self.assertRaises(ValueError, msg=str(index)):
                codec.encode_clip(changed)

    def test_unexplained_storage_is_rejected(self):
        record = clip()
        descriptor, stream = codec.encode_clip(record)
        self.assertEqual(len(stream), 5 * 13 + 7)

        def flipped(data, position, value=1):
            changed = bytearray(data)
            changed[position] ^= value
            return bytes(changed)

        cases = [(flipped(descriptor, 9), stream, 5),                    # reserved header byte
                 (flipped(descriptor, len(descriptor) - 1), stream, 5),  # descriptor alignment
                 (descriptor, flipped(stream, len(stream) - 1), 5),      # stream alignment
                 (descriptor, flipped(stream, 12, 0x20), 5),             # packed alignment bits of frame 0
                 (flipped(descriptor, 5), stream, 5),                    # declared stride
                 (flipped(descriptor, 10, 0x20), stream, 5),             # mask selects absent joint 2
                 (descriptor, stream, 4), (descriptor, stream, 6),       # frame count against segment
                 (descriptor, stream + bytes(8), 5), (descriptor[:16], stream, 5),
                 (descriptor + bytes(8), stream, 5), (descriptor, stream[:-1], 5)]
        for index, (d, s, count) in enumerate(cases):
            with self.assertRaises(ValueError, msg=str(index)):
                codec.decode_clip(d, s, count)


if __name__ == '__main__':
    unittest.main()
