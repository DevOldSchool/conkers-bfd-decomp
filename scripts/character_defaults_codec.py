"""Native bank-0x11 character defaults: a two-child container per model index.

`func_1503D774` loads bank 0x11 at path depth two and asks `func_1502B6BC` to
relocate two eight-byte child records. Child 0 is the 64-byte defaults record
stored in `D_800D1C90[model]`; child 1 is an array of ten-byte expression
records reached through the relocated directory at defaults `-8` / `-4`.

Every exposed field has a direct native load (see
docs/evidence/data-layout/us_character_defaults.md). Three defaults bytes are
stored nonzero but have NO native load: 0x16, 0x31 and 0x32. Strict mode rejects
any record that needs them, which is every record in the US ROM.
`unconsumed=True` exposes them as explicitly named `unconsumed_u8_XX` values;
RULING 3 (maintainer, 2026-12-20) accepts that mode for credit.
"""
from __future__ import annotations

import struct
import zlib

FORMAT = 'character-defaults-native-v1'
DEFAULTS_OFFSET = 16
DEFAULTS_SIZE = 64
EXPRESSION_OFFSET = DEFAULTS_OFFSET + DEFAULTS_SIZE
EXPRESSION_SIZE = 10
MAX_EXPRESSIONS = 255  # the actor's expression selector is one unsigned byte
TERMINAL = 0x80000000
ALIGNMENT = 16

# (offset, native storage). Each row is a load through D_800D1C90[model].
DEFAULT_FIELDS = (
    (0x00, 's16'), (0x02, 's16'), (0x04, 'u8'), (0x05, 'u8'), (0x06, 's16'),
    (0x08, 'u8'), (0x09, 'u8'), (0x0A, 'u8'), (0x0B, 'u8'), (0x0C, 'u8'), (0x0D, 'u8'),
    (0x0E, 'u16'), (0x10, 's16'), (0x12, 'u8'), (0x14, 's16'),
    (0x17, 'u8'), (0x18, 'u8'), (0x19, 'u8'),
    (0x1A, 's16'), (0x1C, 's16'), (0x1E, 's16'), (0x20, 's16'), (0x22, 's16'), (0x24, 's16'),
    (0x26, 'u8'), (0x27, 'u8'), (0x28, 'u8'), (0x29, 'u8'), (0x2A, 'u16'),
    (0x2C, 's8'), (0x2D, 's8'), (0x2E, 's8'), (0x2F, 's8'), (0x30, 's8'),
    (0x33, 's8'), (0x34, 'u32'),
    (0x38, 'u8'), (0x39, 'u8'), (0x3A, 'u8'), (0x3B, 'u8'), (0x3C, 'u8'), (0x3E, 'u16'))
# Stored zero in all 186 records, no native load: constrained, never exposed.
DEFAULT_ZERO_OFFSETS = (0x13, 0x3D)
# Stored nonzero, no native load. Width is bounded by the byte-loaded neighbours.
DEFAULT_UNCONSUMED = ((0x16, 'u8'), (0x31, 'u8'), (0x32, 'u8'))

# Each row is a load through the pointer returned by func_1507E908.
EXPRESSION_FIELDS = ((0, 'u8'), (1, 'u8'), (2, 'u8'), (3, 'u8'), (4, 'u8'),
                     (6, 'u16'), (8, 'u8'), (9, 'u8'))
EXPRESSION_ZERO_OFFSETS = (5,)

FORMATS = {'u8': ('B', 0, 0xFF), 's8': ('b', -0x80, 0x7F),
           'u16': ('H', 0, 0xFFFF), 's16': ('h', -0x8000, 0x7FFF),
           'u32': ('I', 0, 0xFFFFFFFF)}


def key(offset: int, kind: str) -> str:
    return f'{kind}_{offset:02X}'


def unconsumed_key(offset: int, kind: str) -> str:
    return f'unconsumed_{kind}_{offset:02X}'


def _coverage(size, fields, zero, extra=()):
    used = [None] * size
    for offset, kind in (*fields, *extra):
        for position in range(offset, offset + struct.calcsize('>' + FORMATS[kind][0])):
            if used[position] is not None:
                raise AssertionError('overlapping native fields')
            used[position] = kind
    for offset in zero:
        if used[offset] is not None:
            raise AssertionError('zero lane overlaps a native field')
        used[offset] = 'zero'
    return used


if None in _coverage(DEFAULTS_SIZE, DEFAULT_FIELDS, DEFAULT_ZERO_OFFSETS, DEFAULT_UNCONSUMED):
    raise AssertionError('defaults field map does not cover the native record')
if None in _coverage(EXPRESSION_SIZE, EXPRESSION_FIELDS, EXPRESSION_ZERO_OFFSETS):
    raise AssertionError('expression field map does not cover the native record')


def _pack(out, base, fields, record, names, what):
    if type(record) is not dict or set(record) != set(names):
        raise ValueError(f'{what} has unknown or missing fields')
    for (offset, kind), name in zip(fields, names, strict=True):
        value = record[name]
        fmt, low, high = FORMATS[kind]
        if type(value) is not int or not low <= value <= high:
            raise ValueError(f'invalid {what} field {name}')
        struct.pack_into('>' + fmt, out, base + offset, value)


def _default_layout(unconsumed):
    fields = DEFAULT_FIELDS + (DEFAULT_UNCONSUMED if unconsumed else ())
    names = [key(o, k) for o, k in DEFAULT_FIELDS]
    if unconsumed:
        names += [unconsumed_key(o, k) for o, k in DEFAULT_UNCONSUMED]
    return fields, names


def encode(record: dict, *, unconsumed: bool = False) -> bytes:
    """Return the decoded container: directory, defaults, expressions, padding."""
    if (type(record) is not dict or set(record) != {'defaults', 'expressions'}
            or type(record['expressions']) is not list
            or len(record['expressions']) > MAX_EXPRESSIONS):
        raise ValueError('character defaults require one defaults record and at most 255 expressions')
    count = len(record['expressions'])
    size = count * EXPRESSION_SIZE
    end = EXPRESSION_OFFSET + size
    out = bytearray(end + (-end) % ALIGNMENT)
    # func_1502B4A8 turns a zero-sized child into a null pointer, so the stored
    # offset of an empty expression child is zero rather than 80.
    struct.pack_into('>4I', out, 0, DEFAULTS_OFFSET, DEFAULTS_SIZE,
                     EXPRESSION_OFFSET if count else 0, TERMINAL | size)
    fields, names = _default_layout(unconsumed)
    _pack(out, DEFAULTS_OFFSET, fields, record['defaults'], names, 'character defaults')
    names = [key(o, k) for o, k in EXPRESSION_FIELDS]
    for index, expression in enumerate(record['expressions']):
        _pack(out, EXPRESSION_OFFSET + index * EXPRESSION_SIZE, EXPRESSION_FIELDS,
              expression, names, 'character expression')
    return bytes(out)


def decode(data: bytes, *, unconsumed: bool = False) -> dict:
    if len(data) < EXPRESSION_OFFSET or len(data) % ALIGNMENT:
        raise ValueError('character-default container has an invalid extent')
    offset, size, expression_offset, word = struct.unpack_from('>4I', data)
    expression_size = word & 0x0FFFFFFF
    if ((offset, size) != (DEFAULTS_OFFSET, DEFAULTS_SIZE) or word >> 28 != 8
            or expression_size % EXPRESSION_SIZE
            or expression_size > MAX_EXPRESSIONS * EXPRESSION_SIZE
            or expression_offset != (EXPRESSION_OFFSET if expression_size else 0)):
        raise ValueError('character-default directory differs from the native layout')
    end = EXPRESSION_OFFSET + expression_size
    if len(data) != end + (-end) % ALIGNMENT:
        raise ValueError('character-default container has unexplained trailing storage')
    fields, names = _default_layout(unconsumed)
    record = {
        'defaults': {name: struct.unpack_from('>' + FORMATS[kind][0], data, DEFAULTS_OFFSET + off)[0]
                     for (off, kind), name in zip(fields, names, strict=True)},
        'expressions': [
            {key(off, kind): struct.unpack_from('>' + FORMATS[kind][0], data, start + off)[0]
             for off, kind in EXPRESSION_FIELDS}
            for start in range(EXPRESSION_OFFSET, end, EXPRESSION_SIZE)]}
    if encode(record, unconsumed=unconsumed) != data:
        raise ValueError('character defaults have unexplained storage')
    return record


def compress(data: bytes) -> bytes:
    compressor = zlib.compressobj(level=6, wbits=-15)
    return struct.pack('>I', len(data)) + compressor.compress(data) + compressor.flush()


def unpack(blob: bytes) -> bytes:
    """Strictly decode one stored stream: size prefix plus one raw DEFLATE stream."""
    if len(blob) < 5:
        raise ValueError('truncated character-default stream')
    size = struct.unpack_from('>I', blob)[0]
    limit = EXPRESSION_OFFSET + MAX_EXPRESSIONS * EXPRESSION_SIZE
    limit += (-limit) % ALIGNMENT
    if not EXPRESSION_OFFSET <= size <= limit or size % ALIGNMENT:
        raise ValueError('invalid character-default decoded size')
    decoder = zlib.decompressobj(wbits=-15)
    try:
        data = decoder.decompress(blob[4:], size + 1)
    except zlib.error as error:
        raise ValueError('invalid character-default compressed stream') from error
    if (len(data) != size or not decoder.eof or decoder.unused_data
            or decoder.unconsumed_tail):
        raise ValueError('character-default stream has an invalid extent')
    return data
