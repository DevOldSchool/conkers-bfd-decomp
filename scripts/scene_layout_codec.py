"""Terminator record of a native scene cylinder table (bank 0C, child 9).

A cylinder table is an array of eight-byte records ``{u32 offset, u16 count,
u16 id}`` closed by one more record of the same type whose offset is zero.
func_150163D0 walks the array to that zero offset; func_15055E50 compares the
wanted identifier with the ``id`` of every record up to and including the
terminator (``lhu 0xE`` at 15055F38) before it tests that record's offset, and
returns earlier when the wanted identifier is zero (15055EF0). A terminator
identifier of zero is therefore the one value no search can select. The
terminator's ``count`` is loaded (15055F54) only for a selected record.

The scene-cylinder encoder already emits the terminator's zero offset. This
codec emits the other two members of the same record; it stores nothing.
"""
from __future__ import annotations

import struct

TERMINATOR_FORMAT = 'scene-cylinder-terminator-native-v1'
RECORD = struct.Struct('>IHH')          # offset, count, id: the live group record
TERMINATOR = {'offset': 0, 'count': 0, 'id': 0}
OWNED = (4, 8)                          # count and id; bytes 0..3 belong to scene cylinders


def group_count(value):
    if type(value) is not int or not 0 <= value <= 65535:
        raise ValueError('invalid cylinder group count')
    return value


def encode_terminator(groups):
    """Count and identifier of the record that follows ``groups`` live records."""
    record = RECORD.pack(TERMINATOR['offset'], TERMINATOR['count'], TERMINATOR['id'])
    return [(group_count(groups) * RECORD.size + OWNED[0], record[OWNED[0]:OWNED[1]])]


def decode_terminator(data):
    """Locate the terminator the way the native walk does and require its proved extent."""
    groups = 0
    while True:
        at = groups * RECORD.size
        if at + RECORD.size > len(data):
            raise ValueError('missing cylinder table terminator')
        if not RECORD.unpack_from(data, at)[0]:
            break
        groups += 1
    # The first live group's cylinders start directly after the terminator record;
    # an empty table is the terminator alone. Either way the record is eight bytes.
    first = RECORD.unpack_from(data, 0)[0] if groups else len(data)
    if first != (groups + 1) * RECORD.size:
        raise ValueError('cylinder records do not follow an eight-byte terminator')
    if any(data[at:at + len(fresh)] != fresh for at, fresh in encode_terminator(groups)):
        raise ValueError('cylinder terminator count or identifier is not zero')
    return {'format': TERMINATOR_FORMAT, 'groups': groups}
