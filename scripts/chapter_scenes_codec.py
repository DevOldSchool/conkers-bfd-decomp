"""Bank-08 chapter tables: a label and counted scene start/unlock records.

Decoded layout consumed by func_1509CF28 and func_1509D08C:

    directory[0]      label: offset, size = strlen + 1 (the loader replaces
                      the size word with the scene count)
    directory[1..N]   scene i - 1: offset, size; the last record carries the
                      terminal flag that func_1502B4A8 counts to
    scene record      a two-record nested directory (same terminal flag),
                      one s16 start score, then size / 2 s16 descriptors

Every offset, size, flag and zero alignment byte is derived from the label
and the scene fields; none of them is an input.
"""
from __future__ import annotations

import struct
import zlib

FORMAT = 'chapter-scenes-native-v1'
# func_1509CA98 walks 204 resource descriptors at gTaskTable.
DESCRIPTOR_COUNT = 204
MAX_SCENES = 31
MAX_DESCRIPTORS = 16
MAX_LABEL = 63
MAX_SIZE = 8192
TERMINAL = 8
SCENE_FIELDS = {'start_score', 'required_descriptors'}


def integer(value, low, high, role):
    if type(value) is not int or not low <= value <= high:
        raise ValueError(f'{role} is outside its native range')
    return value


def encode_scene(scene: dict) -> bytes:
    if type(scene) is not dict or set(scene) != SCENE_FIELDS:
        raise ValueError('chapter scene requires a start score and descriptors')
    descriptors = scene['required_descriptors']
    if type(descriptors) is not list or not 1 <= len(descriptors) <= MAX_DESCRIPTORS:
        raise ValueError('chapter scene requires 1 through 16 descriptors')
    values = [integer(value, 0, DESCRIPTOR_COUNT - 1, 'resource descriptor')
              for value in descriptors]
    score = integer(scene['start_score'], 0, 32767, 'scene start score')
    return (struct.pack('>IIII', 16, 2, 18, TERMINAL << 28 | 2 * len(values))
            + struct.pack(f'>h{len(values)}h', score, *values))


def encode(source: dict) -> bytes:
    if (type(source) is not dict or set(source) != {'format', 'label', 'scenes'}
            or source['format'] != FORMAT or type(source['scenes']) is not list
            or not 1 <= len(source['scenes']) <= MAX_SCENES):
        raise ValueError('chapter table requires a label and 1 through 31 scenes')
    label = source['label']
    if (type(label) is not str or not 1 <= len(label) <= MAX_LABEL
            or any(not 0x20 <= ord(character) <= 0x7E for character in label)):
        raise ValueError('chapter label must be printable ASCII')
    records = [label.encode('ascii') + b'\0'] + [encode_scene(scene) for scene in source['scenes']]
    out = bytearray(8 * len(records))
    for index, record in enumerate(records):
        flags = TERMINAL if index == len(records) - 1 else 0
        struct.pack_into('>II', out, 8 * index, len(out), flags << 28 | len(record))
        out.extend(record)
        # Minimum zero fill to the next eight-byte record boundary.
        out.extend(bytes(-len(out) % 8))
    if len(out) > MAX_SIZE:
        raise ValueError('chapter table exceeds the reviewed size bound')
    return bytes(out)


def directory(data: bytes, offset: int, limit: int) -> list[tuple[int, int]]:
    """Read records up to the terminal flag exactly as func_1502B4A8 counts them."""
    rows = []
    while True:
        if offset + 8 > limit:
            raise ValueError('chapter directory lacks its terminal record')
        start, word = struct.unpack_from('>II', data, offset)
        flags = word >> 28
        if flags not in (0, TERMINAL):
            raise ValueError('unsupported chapter directory flags')
        rows.append((start, word & 0x0fffffff))
        offset += 8
        if flags:
            return rows
        if len(rows) > MAX_SCENES + 1:
            raise ValueError('chapter directory exceeds the reviewed scene bound')


def decode(data: bytes) -> dict:
    if not 48 <= len(data) <= MAX_SIZE or len(data) % 8:
        raise ValueError('chapter table is not a bounded eight-byte aligned record')
    rows = directory(data, 0, len(data))
    if len(rows) < 2:
        raise ValueError('chapter table has no scenes')
    start, size = rows[0]
    if start + size > len(data) or size < 2 or data[start + size - 1]:
        raise ValueError('chapter label is not NUL terminated')
    try:
        label = data[start:start + size - 1].decode('ascii')
    except UnicodeDecodeError as error:
        raise ValueError('chapter label must be printable ASCII') from error
    scenes = []
    for start, size in rows[1:]:
        if size < 20 or size % 2 or start + size > len(data):
            raise ValueError('chapter scene record has an invalid extent')
        nested = directory(data, start, start + size)
        if nested != [(16, 2), (18, size - 18)]:
            raise ValueError('chapter scene record has an unreviewed layout')
        values = struct.unpack_from(f'>{(size - 16) // 2}h', data, start + 16)
        scenes.append({'start_score': values[0], 'required_descriptors': list(values[1:])})
    source = {'format': FORMAT, 'label': label, 'scenes': scenes}
    if encode(source) != data:
        raise ValueError('chapter table does not reproduce native storage')
    return source


def compress(data: bytes) -> bytes:
    compressor = zlib.compressobj(level=6, wbits=-15)
    return struct.pack('>I', len(data)) + compressor.compress(data) + compressor.flush()


def unpack(blob: bytes) -> bytes:
    if len(blob) < 5:
        raise ValueError('truncated chapter table stream')
    size = struct.unpack_from('>I', blob)[0]
    if not 48 <= size <= MAX_SIZE or size % 8:
        raise ValueError('invalid chapter table decoded size')
    decoder = zlib.decompressobj(wbits=-15)
    try:
        data = decoder.decompress(blob[4:], size + 1)
    except zlib.error as error:
        raise ValueError('invalid chapter table compressed stream') from error
    if (len(data) != size or not decoder.eof or decoder.unused_data
            or decoder.unconsumed_tail):
        raise ValueError('chapter table stream has an invalid extent')
    decode(data)
    return data
