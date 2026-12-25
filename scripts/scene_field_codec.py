"""Native typed fields within bounded US scene records.

A byte no code reads is either left to another unit or, where a maintainer ruling names it,
a stored `unconsumed_XX` field whose purpose is unknown (child 8 halfword 0A, child 7).
"""
from __future__ import annotations
import struct
try:
    from scripts.scene_volume_codec import integer, floats, vector16, records
except ModuleNotFoundError:
    from scene_volume_codec import integer, floats, vector16, records

FORMATS = {2: 'conker-scene-model-transforms-v2', 4: 'conker-scene-group-references-v2', 6: 'conker-scene-spawn-fields-v1',
           7: 'conker-scene-unread-records-v1', 8: 'conker-scene-view-pose-fields-v2', 10: 'conker-scene-sprite-choices-v1'}
# Child 7 (maintainer ruling of 2026-12-25). No US code loads it and no build reads its
# members. The ECTS build has the loader: func_15014B54 loads {0xD, scene, 7}, keeps the
# pointer and `size / 0x18`, which gives the 24-byte record and its count. That the members
# are five floats and a word is read from the values, not from code.
UNREAD_FLOATS = ('unconsumed_00', 'unconsumed_04', 'unconsumed_08', 'unconsumed_0C', 'unconsumed_10')
STRIDES = {2: 68, 4: 24, 6: 24, 7: 24, 8: 24, 10: 4}
FIELDS = {2: {'position', 'rotation', 'scale', 'model_source', 'update_handler', 'script_selector', 'initial_state', 'transform_flags'}, 4: {'members', 'unconsumed_state_04'},
          6: {'position', 'view_position', 'view_selector', 'heading', 'spawn_option', 'transition', 'alternate_spawn'},
          7: set(UNREAD_FLOATS),
          8: {'position', 'unconsumed_0A', 'view_parameters'}, 10: {'sprite', 'flags'}}
# (name, offset, width) of members that no code reads and that are zero in every record.
# Maintainer rulings of 2026-12-24 and, for child 7, 2026-12-25: they are generated as zero, never stored in a source, and
# a nonzero stored value is refused. Their purpose is unknown and they are not padding.
# func_150039E0 loads 24 members of the 68-byte record around 1C..1F and never these four
# bytes; the bank 0B records of the same type (model_placement_codec) share the member.
# func_15096A68 reads child 8 halfwords 0/2/4 and floats 0C/10/14, and nothing between them.
ZERO_MEMBERS = {2: (('unconsumed_word_1C', 0x1C, 4),),
                7: (('unconsumed_14', 0x14, 4),),
                8: (('unconsumed_06', 6, 2), ('unconsumed_08', 8, 2))}


def encode(source, child):
    if child not in FORMATS:
        raise ValueError('unsupported scene field child')
    output = []
    for index, record in enumerate(records(source, FORMATS[child])):
        if not isinstance(record, dict) or set(record) != FIELDS[child]:
            raise ValueError('invalid scene field record schema')
        at = index * STRIDES[child]
        if child == 2:
            model = record['model_source']
            if not isinstance(model, dict) or set(model) != {'kind', 'index'}:
                raise ValueError('invalid scene model source')
            selection = struct.pack('>3I', integer(model['kind'], 0, 2), integer(model['index'], 0, 0xFFFFFFFF),
                                 integer(record['update_handler'], 0, 0xFFFFFFFF))
            output.extend([(at, vector16(record['position']) + vector16(record['rotation']) + selection),
                           (at + 32, floats(record['scale'], 3)),
                           (at + 51, struct.pack('>2B', integer(record['script_selector'], 0, 255),
                                                integer(record['initial_state'], 0, 255))),
                           (at + 60, bytes([integer(record['transform_flags'], 0, 255)]))])
        elif child == 4:
            members = record['members']
            if not isinstance(members, list) or not 1 <= len(members) <= 8:
                raise ValueError('scene group must have one to eight native references')
            values = []
            for member in members:
                if not isinstance(member, dict) or set(member) != {'kind', 'index'}:
                    raise ValueError('invalid scene group reference')
                values.append(integer(member['kind'], 0, 15) << 12 | integer(member['index'], 0, 4095))
            # Word 4 is store-only: func_1508EDBC clears it (sw $zero, 4 at 1508EDF4) and no US code
            # reads it. It is credited as a typed field under RULING 4 (2026-12-20), not derived.
            output.extend([(at + 2, struct.pack('>H', len(values))),
                           (at + 4, struct.pack('>I', integer(record['unconsumed_state_04'], 0, 0xFFFFFFFF))),
                           (at + 8, struct.pack(f'>{len(values)}H', *values))])
        elif child == 6:
            payload = (vector16(record['position'])
                + struct.pack('>2B', integer(record['view_selector'], 0, 255), integer(record['heading'], 0, 255))
                + floats(record['view_position'], 3)
                + struct.pack('>Bbb', integer(record['spawn_option'], 0, 255),
                    integer(record['transition'], -128, 127), integer(record['alternate_spawn'], -128, 127)))
            output.append((at, payload))
        elif child == 7:
            output.append((at, floats([record[name] for name in UNREAD_FLOATS], len(UNREAD_FLOATS))))
        elif child == 8:
            # No code reads bytes 06..0B and the purpose of the stored value at 0A is unknown
            # (maintainer ruling of 2026-12-24). Its width is open: that it is a u16 at 0A rather
            # than the low half of a u32 at 08 is inference, because bytes 08..09 are always zero.
            output.extend([(at, vector16(record['position'])),
                           (at + 10, struct.pack('>H', integer(record['unconsumed_0A'], 0, 65535))),
                           (at + 12, floats(record['view_parameters'], 3))])
        else:
            output.append((at, struct.pack('>2H', integer(record['sprite'], 0, 65535), integer(record['flags'], 0, 65535))))
    return output


def decode(data, child):
    if child not in STRIDES or len(data) % STRIDES[child]:
        raise ValueError('invalid scene native record stride')
    result = {'format': FORMATS[child], 'records': []}
    for at in range(0, len(data), STRIDES[child]):
        if child == 2:
            record = {'position': list(struct.unpack_from('>3h', data, at)),
                      'rotation': list(struct.unpack_from('>3h', data, at + 6)),
                      'scale': list(struct.unpack_from('>3f', data, at + 32)),
                      'model_source': {'kind': struct.unpack_from('>I', data, at + 12)[0],
                                       'index': struct.unpack_from('>I', data, at + 16)[0]},
                      'update_handler': struct.unpack_from('>I', data, at + 20)[0],
                      'script_selector': data[at + 51], 'initial_state': data[at + 52],
                      'transform_flags': data[at + 60]}
        elif child == 4:
            count = struct.unpack_from('>H', data, at + 2)[0]
            if not 1 <= count <= 8:
                raise ValueError('invalid scene group member count')
            members = struct.unpack_from(f'>{count}H', data, at + 8)
            record = {'members': [{'kind': value >> 12, 'index': value & 4095} for value in members],
                      'unconsumed_state_04': struct.unpack_from('>I', data, at + 4)[0]}
        elif child == 6:
            selector, heading = struct.unpack_from('>2B', data, at + 6)
            option, transition, alternate = struct.unpack_from('>Bbb', data, at + 20)
            record = {'position': list(struct.unpack_from('>3h', data, at)), 'view_selector': selector,
                      'heading': heading, 'view_position': list(struct.unpack_from('>3f', data, at + 8)),
                      'spawn_option': option, 'transition': transition, 'alternate_spawn': alternate}
        elif child == 7:
            record = dict(zip(UNREAD_FLOATS, struct.unpack_from('>5f', data, at)))
        elif child == 8:
            record = {'position': list(struct.unpack_from('>3h', data, at)),
                      'unconsumed_0A': struct.unpack_from('>H', data, at + 10)[0],
                      'view_parameters': list(struct.unpack_from('>3f', data, at + 12))}
        else:
            sprite, flags = struct.unpack_from('>2H', data, at)
            record = {'sprite': sprite, 'flags': flags}
        result['records'].append(record)
    for at, payload in encode(result, child):
        if payload != data[at:at + len(payload)]:
            raise ValueError('scene field source does not reproduce native storage')
    return result
