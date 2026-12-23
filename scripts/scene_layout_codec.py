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

Two further families are credited under maintainer RULING 4 (2026-12-20) and
rest on that ruling, not on a native proof that the bytes are unused:

* record alignment: the gaps that C layout inserts between natively proved
  members of a model-transform record (child 2: ``35..37``, ``3D``, ``42..43``)
  and of a spawn record (child 6: ``17``). They are generated as zero and a
  nonzero byte is refused. Not proved: that no unread 1- or 2-byte member
  occupies a gap.
* group reference slot 1: bytes ``10..11`` of a one-member group record
  (child 4), the second element of the reference array that func_150174C0
  reads at 1501751C for two-member records. Generated as zero for one-member
  records only; a two-member record keeps its proved element (a scene field).
  Not proved: that the unread element must be zero.

The maintainer ruling of 2026-12-24 adds:

* group reference slots 2..7: bytes ``12..23`` of every group record, by the
  same rule as slot 1. The unused slots are generated as zero from the member
  count and a nonzero one is refused. The capacity of eight slots is INFERRED
  from the 24-byte stride minus the array base 8 (sixteen bytes, eight u16).
  No code bounds the member count, no record uses more than two members, and
  no code reads these bytes.

* group model halfword: halfword 0 of a group record (child 4). It is derived,
  and no value is stored for it. Every group has exactly one kind-2 member; that
  member selects a child 2 record of the same scene, and the halfword is that
  record's ``model_source`` index plus 23, except for the four indexes in
  ``GROUP_MODEL_EXCEPTIONS``. No code reads the stored halfword (func_1508EDBC
  only clears it, ``sh $zero, 0`` at 1508EE00), so its meaning is unknown. That
  it is a second numbering of the models is inference from the values.
* unconsumed zero members: the named members in ``scene_field_codec.ZERO_MEMBERS``.
  No code reads them and their purpose is unknown. They are generated as zero and
  a nonzero byte is refused. They are not padding.
"""
from __future__ import annotations

import struct

try:
    from scripts import scene_field_codec as fields
except ModuleNotFoundError:
    import scene_field_codec as fields

TERMINATOR_FORMAT = 'scene-cylinder-terminator-native-v1'
RECORD = struct.Struct('>IHH')          # offset, count, id: the live group record
TERMINATOR = {'offset': 0, 'count': 0, 'id': 0}
OWNED = (4, 8)                          # count and id; bytes 0..3 belong to scene cylinders

ALIGNMENT_FORMAT = 'scene-record-alignment-native-v1'
GROUP_SLOT_FORMAT = 'scene-group-reference-slots-v2'
# (offset, width) of every member with a native access; a member is naturally aligned
# to its width. Child 2: loads through $t0 in func_150039E0 (15003BA8..15004204).
# Child 6: loads in func_15084D70.
MEMBERS = {
    2: ((0x00, 2), (0x02, 2), (0x04, 2), (0x06, 2), (0x08, 2), (0x0A, 2), (0x0C, 4), (0x10, 4),
        (0x14, 4), (0x18, 4), (0x20, 4), (0x24, 4), (0x28, 4), (0x2C, 1), (0x2D, 1), (0x2E, 2),
        (0x30, 2), (0x32, 1), (0x33, 1), (0x34, 1), (0x38, 4), (0x3C, 1), (0x3E, 2), (0x40, 2)),
    6: ((0, 2), (2, 2), (4, 2), (6, 1), (7, 1), (8, 4), (12, 4), (16, 4), (20, 1), (21, 1), (22, 1)),
}
STRIDES = {2: 68, 6: 24}
GROUP_STRIDE = 24                       # func_15017578 divides by 24
GROUP_COUNT = 2                         # member count halfword read at 150174F4
GROUP_SLOTS = 8                         # u16 array base (read at 1501751C)
# Inferred, not proved: eight slots fill the stride after the base. No code bounds the count.
GROUP_SLOT_CAPACITY = (GROUP_STRIDE - GROUP_SLOTS) // 2

GROUP_MODEL_FORMAT = 'scene-group-model-halfword-v1'
MODEL_KIND = 2                          # reference kind of a child 2 record (func_150174C0)
GROUP_MODEL_OFFSET = 23                 # observed: 332 of the 511 records
# model_source index: stored halfword. Unexplained: four observed constants that do not
# follow the +23 rule (records in the US ROM: 12, 165, 1 and 1).
GROUP_MODEL_EXCEPTIONS = {0x01: 0x0E, 0x03: 0x02, 0x59: 0x71, 0x5A: 0x70}

ZERO_MEMBERS_FORMAT = 'scene-unconsumed-zero-members-v1'


def align(value, width):
    return (value + width - 1) // width * width


def padding_lanes(child):
    """Gaps that C layout inserts between the proved members, if the gaps hold no member."""
    if child not in MEMBERS:
        raise ValueError('scene child has no reviewed alignment layout')
    members, stride = MEMBERS[child], STRIDES[child]
    lanes, cursor = [], 0
    for offset, width in members:
        if width not in (1, 2, 4) or offset % width or offset < cursor:
            raise ValueError('scene members are unordered or misaligned')
        if offset != cursor and offset == align(cursor, width):
            lanes.append((cursor, offset))
        cursor = offset + width
    structure = max(width for _, width in members)
    if cursor > stride or stride % structure:
        raise ValueError('scene members exceed their native stride')
    if stride != cursor and stride == align(cursor, structure):
        lanes.append((cursor, stride))
    return tuple(lanes)


def record_count(value, label):
    if type(value) is not int or not 0 <= value <= 65535:
        raise ValueError(f'invalid {label}')
    return value


def encode_alignment(records, child):
    """Zero alignment lanes of ``records`` consecutive native records."""
    lanes, stride = padding_lanes(child), STRIDES[child]
    record_count(records, 'scene record count')
    return [(index * stride + start, bytes(end - start)) for index in range(records) for start, end in lanes]


def decode_alignment(data, child):
    if child not in STRIDES or len(data) % STRIDES[child]:
        raise ValueError('invalid scene alignment extent')
    records = len(data) // STRIDES[child]
    if any(data[at:at + len(zeros)] != zeros for at, zeros in encode_alignment(records, child)):
        raise ValueError('scene alignment padding is not zero')
    return {'format': ALIGNMENT_FORMAT, 'child': child, 'records': records}


def encode_group_slot(member_counts):
    """Zero reference slots after the used ones; the used slots are scene fields."""
    if type(member_counts) is not list:
        raise ValueError('invalid scene group member counts')
    spans = []
    for index, used in enumerate(member_counts):
        if type(used) is not int or not 1 <= used <= GROUP_SLOT_CAPACITY:
            raise ValueError('invalid scene group member count')
        if used < GROUP_SLOT_CAPACITY:
            spans.append((index * GROUP_STRIDE + GROUP_SLOTS + 2 * used, bytes(2 * (GROUP_SLOT_CAPACITY - used))))
    return spans


def decode_group_slot(data):
    if len(data) % GROUP_STRIDE:
        raise ValueError('invalid scene group stride')
    counts = [struct.unpack_from('>H', data, at + GROUP_COUNT)[0] for at in range(0, len(data), GROUP_STRIDE)]
    if any(data[at:at + len(zeros)] != zeros for at, zeros in encode_group_slot(counts)):
        raise ValueError('scene group unused reference slot is not zero')
    return {'format': GROUP_SLOT_FORMAT, 'member_counts': counts}


def encode_group_model(groups, models):
    """Halfword 0 of every group, derived from the child 2 record its one kind-2 member selects.

    ``groups`` holds the member references of each child 4 record and ``models`` the
    ``model_source`` of each child 2 record of the same scene, both as typed scene fields.
    """
    if type(groups) is not list or type(models) is not list:
        raise ValueError('invalid scene group model sources')
    spans = []
    for index, members in enumerate(groups):
        selected = [member['index'] for member in members if member['kind'] == MODEL_KIND]
        if len(selected) != 1:
            raise ValueError('scene group must have exactly one model member')
        if selected[0] >= len(models):
            raise ValueError('scene group model member has no child 2 record')
        model = models[selected[0]]
        if model['kind'] != 0:  # the rule is only observed for kind 0, the kind of all 511 records
            raise ValueError('scene group model halfword has no rule for this model source kind')
        value = GROUP_MODEL_EXCEPTIONS.get(model['index'], model['index'] + GROUP_MODEL_OFFSET)
        if value > 0xFFFF:
            raise ValueError('scene group model halfword exceeds its storage')
        spans.append((index * GROUP_STRIDE, struct.pack('>H', value)))
    return spans


def check_group_model(data, groups, models):
    """Refuse a stored group whose halfword 0 does not follow the derivation."""
    if len(data) != len(groups) * GROUP_STRIDE:
        raise ValueError('invalid scene group stride')
    if any(data[at:at + len(fresh)] != fresh for at, fresh in encode_group_model(groups, models)):
        raise ValueError('scene group halfword 0 does not follow its model source')


def encode_zero_members(records, child):
    """The named unread zero members of ``records`` consecutive native records."""
    if child not in fields.ZERO_MEMBERS:
        raise ValueError('scene child has no unconsumed zero members')
    record_count(records, 'scene record count')
    return [(index * fields.STRIDES[child] + offset, bytes(width))
            for index in range(records) for _, offset, width in fields.ZERO_MEMBERS[child]]


def check_zero_members(data, child):
    """Refuse a stored record with a nonzero value in a named zero member."""
    if child not in fields.ZERO_MEMBERS or len(data) % fields.STRIDES[child]:
        raise ValueError('invalid scene zero member extent')
    for start in range(0, len(data), fields.STRIDES[child]):
        for name, offset, width in fields.ZERO_MEMBERS[child]:
            if any(data[start + offset:start + offset + width]):
                raise ValueError(f'scene member {name} is not zero')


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
