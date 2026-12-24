"""Typed bank-02 animation clips whose frame segment is longer than the runtime duration reaches.

The ordinary clip codec (``model_animation_build``) accepts a clip only when the
frames selected by the runtime duration cover the whole frame segment.  Two US
clips (entry 124 pair 36, entry 146 pair 21) parse exactly as ``func_150A8A18``
reads a descriptor, but their frame segment holds more fixed-stride frames than
the duration set by ``func_1505E0C4`` lets ``func_1502D824`` fetch.

This codec describes that one layout, the ordinary ten-byte-header descriptor,
with named fields.  It can emit

* the descriptor and any number of leading frames (``encode_descriptor`` +
  ``encode_frames``), which is what the game consumes, and
* the complete aligned descriptor and frame segments (``encode_clip``), where
  the frame count follows from the segment size and the stride.

Every field is a named number.  Stride, mask words, flag byte and both
alignment paddings are derived; no stored bitstream, tail or patch is an input.

One other header is accepted, and only when the caller names it with
``header_variant``: ``without_step_and_reserved``, eight bytes instead of ten.
It is derived from the stored data of clip 82/0 (maintainer ruling 2026-12-24).
No game code parses it, and ``func_150A8A18`` would misread such a clip.  The
record then names the variant and has no ``keyframe_step``.

A second named variant, ``five_bit_root_z_width``, is accepted for clip 83/18
(maintainer ruling 2026-12-24).  Measured: every frame of that clip holds 16 bits
more than its channels need, and in frame 0 they lie between root Y and the
first rotation; no four-bit width can say 16.  Inferred: the 16 bits are one
root Z (travel) field at that place in every frame, and its width is stored in
five bits of byte 7, so that bit ``0x10`` is the top bit of the width.  The game
reads that bit as the separate-decode flag and four bits of width, and would
misread such a clip.  Whether the flag is also meant cannot be recovered: the
stored byte is the same either way.  The record therefore names the variant, has
a root Z width of exactly 16, the one width that was measured, and gives
``separate_frame_decode`` as the string ``unknown``, never as true or false.
"""
from __future__ import annotations

import struct

FORMAT = 'character-animation-residual-v2'
HEADER_SIZE = 10         # func_150A8A18: channel table at descriptor + 10 (0x150A8A3C).
# Data-derived, see the module docstring: descriptor bytes 8 and 9 are absent.
SHORT_HEADER = 'without_step_and_reserved'
SHORT_HEADER_SIZE = 8
# Inferred, see the module docstring: byte 7 bits 0..4 are the root Z width, so the
# width 16 sets the bit the game reads as the separate-decode flag.  Only 16 is accepted:
# no other width above 15 was measured in any clip.
WIDE_ROOT_Z = 'five_bit_root_z_width'
WIDE_ROOT_Z_WIDTH = 16
# The only value of ``separate_frame_decode`` under WIDE_ROOT_Z: the header cannot say it.
UNKNOWN = 'unknown'
CLIP_FIELDS = {'joint_count', 'root_base', 'duration', 'keyframe_step',
               'root_bit_widths', 'optional_words', 'translation_joints',
               'separate_frame_decode', 'rotation_channels', 'frames'}
CHANNEL_FIELDS = {'base', 'bit_width', 'scale_base', 'scale_bit_width'}
FRAME_FIELDS = {'joint_translations', 'root_offsets', 'rotation_offsets', 'scale_offsets'}
MAX_JOINTS = 64          # func_150A8B00 loads the translation mask with one ldl/ldr pair.
SEGMENT_ALIGNMENT = 8    # model_animation_build.animation_segments: offset % 8 == size % 8 == 0.


def _integer(value, low: int, high: int, label: str) -> int:
    if type(value) is not int or not low <= value <= high:
        raise ValueError(f'animation {label} is outside {low}..{high}')
    return value


def _padding(size: int) -> int:
    return -size % SEGMENT_ALIGNMENT


class _Bits:
    """MSB-first reader matching the ldl/ldr + dsllv/dsrlv window of func_150A8C04."""

    def __init__(self, data: bytes):
        self.value = int.from_bytes(data, 'big')
        self.left = len(data) * 8

    def read(self, width: int) -> int:
        if width > self.left:
            raise ValueError('animation frame is shorter than its channels')
        self.left -= width
        return (self.value >> self.left) & ((1 << width) - 1)


def _channel_widths(record: dict) -> list[int]:
    widths = list(record['root_bit_widths'])
    for channel in record['rotation_channels']:
        widths.append(channel['bit_width'])
        if channel['scale_bit_width'] is not None:
            widths.append(channel['scale_bit_width'])
    return widths


def frame_stride(record: dict) -> int:
    """Bytes per stored frame: six per translated joint, then the packed channels."""
    joints = record['translation_joints']
    return 6 * (0 if joints is None else len(joints)) + (sum(_channel_widths(record)) + 7) // 8


def stored_frame_count(stream_size: int, stride: int) -> int:
    """Whole frames in an aligned frame segment; the remainder is alignment only.

    A stride below the eight-byte segment alignment cannot separate a zero frame
    from padding, so such clips are rejected here instead of guessed.
    """
    if type(stream_size) is not int or type(stride) is not int or stride < SEGMENT_ALIGNMENT:
        raise ValueError('animation stride is too small to bound stored frames by segment size')
    count, tail = divmod(stream_size, stride)
    if count < 1 or stream_size % SEGMENT_ALIGNMENT or tail != _padding(count * stride):
        raise ValueError('animation frame segment is not whole frames plus alignment')
    return count


def runtime_frame_count(duration: int, keyframe_step: int) -> int:
    """Highest frame index func_1502D824 can fetch for a tick limit, plus one.

    With limit ``D`` and step ``s`` the function fetches frame ``ceil((D - 1) / s)``
    alone when the position is within one tick of the limit, and otherwise frames
    ``floor(int(position) / s)`` and the next one with ``int(position) <= D - 2``.
    """
    if type(duration) is not int or duration < 1 or type(keyframe_step) is not int or keyframe_step < 1:
        raise ValueError('animation duration and keyframe step must be positive')
    return (duration - 1 + keyframe_step - 1) // keyframe_step + 1


def _checked_variant(header_variant) -> tuple[bool, bool]:
    """(eight-byte header, five-bit root Z width) for a named variant; both false for none."""
    if header_variant not in (None, SHORT_HEADER, WIDE_ROOT_Z):
        raise ValueError('unknown animation header variant')
    return header_variant == SHORT_HEADER, header_variant == WIDE_ROOT_Z


def _checked_descriptor_fields(record: dict, header_variant) -> tuple[int, list[int]]:
    short, wide = _checked_variant(header_variant)
    names = CLIP_FIELDS if header_variant is None else CLIP_FIELDS | {'header_variant'}
    if short:
        names = names - {'keyframe_step'}
    if type(record) is not dict or set(record) != names:
        raise ValueError('invalid residual animation clip schema')
    if header_variant is not None and record['header_variant'] != header_variant:
        raise ValueError('animation record names another header variant')
    joints = _integer(record['joint_count'], 1, MAX_JOINTS, 'joint count')
    for field, size in (('root_base', 3), ('root_bit_widths', 3)):
        if type(record[field]) is not list or len(record[field]) != size:
            raise ValueError(f'animation {field} requires three values')
    for value in record['root_base']:
        _integer(value, -128, 127, 'root base')
    _integer(record['duration'], 1, 255, 'duration')
    if not short:
        _integer(record['keyframe_step'], 1, 256, 'keyframe step')
    for axis, value in zip('XYZ', record['root_bit_widths']):
        # Only the named five-bit variant may exceed the nibble, and then it is exactly 16.
        low, high = (WIDE_ROOT_Z_WIDTH, WIDE_ROOT_Z_WIDTH) if wide and axis == 'Z' else (0, 15)
        _integer(value, low, high, f'root {axis} width')
    if wide:
        # Not a string compared loosely: true and false are both claims the header cannot back.
        if type(record['separate_frame_decode']) is not str or record['separate_frame_decode'] != UNKNOWN:
            raise ValueError('animation separate-decode flag is not recoverable under the five-bit root Z width')
    elif type(record['separate_frame_decode']) is not bool:
        raise ValueError('animation separate-decode flag must be boolean')
    words = record['optional_words']
    if type(words) is not dict or not set(words) <= {'flag_40', 'flag_20'}:
        raise ValueError('animation optional words are keyed by flag_40 and flag_20')
    for value in words.values():
        _integer(value, 0, 0xffff, 'optional word')
    mask = record['translation_joints']
    if mask is not None:
        if (type(mask) is not list or mask != sorted(set(mask))
                or any(type(joint) is not int or not 0 <= joint < joints for joint in mask)):
            raise ValueError('animation translation joints must be sorted unique joint indices')
    channels = record['rotation_channels']
    if type(channels) is not list or len(channels) != joints * 3:
        raise ValueError('animation requires three rotation channels per joint')
    for channel in channels:
        if type(channel) is not dict or set(channel) != CHANNEL_FIELDS:
            raise ValueError('invalid animation rotation channel schema')
        base = _integer(channel['base'], 0, 0xffe0, 'rotation base')
        _integer(channel['bit_width'], 0, 15, 'rotation width')
        if base & 31:
            raise ValueError('animation rotation base must be a multiple of 32')
        if (channel['scale_base'] is None) != (channel['scale_bit_width'] is None):
            raise ValueError('incomplete animation scale channel')
        if channel['scale_base'] is not None:
            scale = _integer(channel['scale_base'], 0, 0xfff0, 'scale base')
            _integer(channel['scale_bit_width'], 0, 15, 'scale width')
            if scale & 15:
                raise ValueError('animation scale base must be a multiple of 16')
    stride = frame_stride(record)
    _integer(stride, 1, 255, 'frame stride')
    return stride, _channel_widths(record)


def encode_descriptor(record: dict, *, header_variant=None) -> bytes:
    """The aligned descriptor segment exactly as func_150A8A18 reads it, or the named variant."""
    try:
        stride, _ = _checked_descriptor_fields(record, header_variant)
        flags = ((0x80 if record['translation_joints'] is not None else 0)
                 | (0x40 if 'flag_40' in record['optional_words'] else 0)
                 | (0x20 if 'flag_20' in record['optional_words'] else 0)
                 | (0x10 if record['separate_frame_decode'] is True else 0))
        # Under the five-bit variant the root Z width (16) supplies bit 0x10 below.
        x, y, z = record['root_base']
        out = bytearray(struct.pack('>bBbBbBBB', x, record['joint_count'] + 1, y, record['duration'], z,
                                    stride, record['root_bit_widths'][0] << 4 | record['root_bit_widths'][1],
                                    flags | record['root_bit_widths'][2]))
        if header_variant != SHORT_HEADER:
            out.extend((record['keyframe_step'] - 1, 0))
        for key in ('flag_40', 'flag_20'):
            if key in record['optional_words']:
                out.extend(struct.pack('>H', record['optional_words'][key]))
        if record['translation_joints'] is not None:
            size = (record['joint_count'] + 15) // 16 * 2
            mask = sum(1 << (size * 8 - 1 - joint) for joint in record['translation_joints'])
            out.extend(mask.to_bytes(size, 'big'))
        for channel in record['rotation_channels']:
            scaled = channel['scale_bit_width'] is not None
            out.extend(struct.pack('>H', channel['base'] | (16 if scaled else 0) | channel['bit_width']))
            if scaled:
                out.extend(struct.pack('>H', channel['scale_base'] | channel['scale_bit_width']))
        out.extend(bytes(_padding(len(out))))
    except (TypeError, KeyError, IndexError, struct.error, OverflowError) as error:
        raise ValueError('invalid residual animation fields') from error
    return bytes(out)


def encode_frames(record: dict, *, header_variant=None) -> bytes:
    """The record's frames at the native stride, without segment alignment."""
    try:
        stride, widths = _checked_descriptor_fields(record, header_variant)
        frames = record['frames']
        if type(frames) is not list or not frames:
            raise ValueError('animation clip requires frames')
        translated = 0 if record['translation_joints'] is None else len(record['translation_joints'])
        channels = record['rotation_channels']
        stream = bytearray()
        for frame in frames:
            if type(frame) is not dict or set(frame) != FRAME_FIELDS:
                raise ValueError('invalid animation frame schema')
            if (type(frame['joint_translations']) is not list or len(frame['joint_translations']) != translated
                    or type(frame['root_offsets']) is not list or len(frame['root_offsets']) != 3
                    or type(frame['rotation_offsets']) is not list or len(frame['rotation_offsets']) != len(channels)
                    or type(frame['scale_offsets']) is not list or len(frame['scale_offsets']) != len(channels)):
                raise ValueError('animation frame channel counts disagree with descriptor')
            for xyz in frame['joint_translations']:
                if type(xyz) is not list or len(xyz) != 3:
                    raise ValueError('animation joint translation requires three values')
                stream.extend(struct.pack('>3h', *(_integer(v, -0x8000, 0x7fff, 'joint translation') for v in xyz)))
            values = list(frame['root_offsets'])
            for value, scale, channel in zip(frame['rotation_offsets'], frame['scale_offsets'], channels):
                values.append(value)
                if channel['scale_bit_width'] is None:
                    if scale is not None:
                        raise ValueError('animation has an undeclared scale channel')
                else:
                    values.append(scale)
            bits = 0
            for value, width in zip(values, widths):
                bits = bits << width | _integer(value, 0, (1 << width) - 1, 'channel offset')
            total = sum(widths)
            stream.extend((bits << -total % 8).to_bytes((total + 7) // 8, 'big'))
        if len(stream) != stride * len(frames):
            raise ValueError('animation frames do not cover their native stride')
    except (TypeError, KeyError, IndexError, struct.error, OverflowError) as error:
        raise ValueError('invalid residual animation fields') from error
    return bytes(stream)


def encode_clip(record: dict, *, header_variant=None) -> tuple[bytes, bytes]:
    """The aligned descriptor and the complete aligned frame segment for one typed clip."""
    stream = encode_frames(record, header_variant=header_variant)
    return encode_descriptor(record, header_variant=header_variant), stream + bytes(_padding(len(stream)))


def decode_descriptor(descriptor: bytes, *, header_variant=None) -> dict:
    """Decode one descriptor segment; the returned record has no frames yet."""
    short, wide = _checked_variant(header_variant)
    header_size = SHORT_HEADER_SIZE if short else HEADER_SIZE
    if len(descriptor) < header_size or len(descriptor) % SEGMENT_ALIGNMENT:
        raise ValueError('animation descriptor is truncated or unaligned')
    x, joints_plus_one, y, duration, z, stride, xy_widths, flag_byte = struct.unpack_from('>bBbBbBBB', descriptor)
    if not short and descriptor[9]:
        raise ValueError('animation reserved header byte is nonzero')
    flags = flag_byte & 0xf0
    if wide:
        if flag_byte & 0x1f != WIDE_ROOT_Z_WIDTH:
            raise ValueError('animation header does not hold the five-bit root Z width of 16')
        flags &= ~WIDE_ROOT_Z_WIDTH
    joints = joints_plus_one - 1
    if not 1 <= joints <= MAX_JOINTS:
        raise ValueError('animation joint count is outside the mask window')
    offset = header_size

    def word() -> int:
        nonlocal offset
        if offset + 2 > len(descriptor):
            raise ValueError('animation descriptor is truncated')
        offset += 2
        return struct.unpack_from('>H', descriptor, offset - 2)[0]

    optional = {}
    if flags & 0x40:
        optional['flag_40'] = word()
    if flags & 0x20:
        optional['flag_20'] = word()
    translation_joints = None
    if flags & 0x80:
        size = (joints + 15) // 16 * 2
        if offset + size > len(descriptor):
            raise ValueError('animation translation mask is truncated')
        mask = int.from_bytes(descriptor[offset:offset + size], 'big')
        offset += size
        translation_joints = [joint for joint in range(size * 8) if mask >> (size * 8 - 1 - joint) & 1]
        if any(joint >= joints for joint in translation_joints):
            raise ValueError('animation translation mask selects an absent joint')
    channels = []
    for _ in range(joints * 3):
        value = word()
        scale = word() if value & 0x10 else None
        channels.append({'base': value & 0xffe0, 'bit_width': value & 0xf,
                         'scale_base': None if scale is None else scale & 0xfff0,
                         'scale_bit_width': None if scale is None else scale & 0xf})
    if any(descriptor[offset:]) or len(descriptor) - offset != _padding(offset):
        raise ValueError('animation descriptor has unexplained trailing storage')
    record = {'joint_count': joints, 'root_base': [x, y, z], 'duration': duration,
              **({} if header_variant is None else {'header_variant': header_variant}),
              **({} if short else {'keyframe_step': descriptor[8] + 1}),
              'root_bit_widths': [xy_widths >> 4, xy_widths & 15, flag_byte & (0x1f if wide else 0x0f)],
              'optional_words': optional, 'translation_joints': translation_joints,
              'separate_frame_decode': UNKNOWN if wide else bool(flags & 0x10),
              'rotation_channels': channels, 'frames': []}
    if frame_stride(record) != stride:
        raise ValueError('animation stride differs from the declared channels')
    if encode_descriptor(record, header_variant=header_variant) != descriptor:
        raise ValueError('residual animation descriptor does not round trip')
    return record


def decode_clip(descriptor: bytes, stream: bytes, frame_count: int, *, header_variant=None) -> dict:
    """Decode one complete clip under a reviewed frame count; reject anything unexplained."""
    record = decode_descriptor(descriptor, header_variant=header_variant)
    stride = frame_stride(record)
    if len(stream) % SEGMENT_ALIGNMENT:
        raise ValueError('animation frame segment is unaligned')
    if type(frame_count) is not int or frame_count < 1:
        raise ValueError('animation requires a positive reviewed frame count')
    size = frame_count * stride
    if len(stream) - size != _padding(size) or any(stream[size:]):
        raise ValueError('animation frame segment is not the reviewed frames plus zero alignment')
    translated = 0 if record['translation_joints'] is None else len(record['translation_joints'])
    channels = record['rotation_channels']
    widths = _channel_widths(record)
    for index in range(frame_count):
        frame = stream[index * stride:(index + 1) * stride]
        reader = _Bits(frame[translated * 6:])
        values = [reader.read(width) for width in widths]
        if reader.left > 7 or reader.read(reader.left):
            raise ValueError('animation frame has nonzero or oversized packed alignment')
        cursor = 3
        rotations, scales = [], []
        for channel in channels:
            rotations.append(values[cursor])
            cursor += 1
            if channel['scale_bit_width'] is None:
                scales.append(None)
            else:
                scales.append(values[cursor])
                cursor += 1
        record['frames'].append({
            'joint_translations': [list(row) for row in struct.iter_unpack('>3h', frame[:translated * 6])],
            'root_offsets': values[:3], 'rotation_offsets': rotations, 'scale_offsets': scales})
    if encode_clip(record, header_variant=header_variant) != (descriptor, stream):
        raise ValueError('residual animation clip does not round trip')
    return record
