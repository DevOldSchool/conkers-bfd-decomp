"""Typed bank-04 bundles whose model declares a zero normal region no command selects.

Header pair 2 of a bank-04 model is a loader-relocated secondary region.
Thirty-one bank-03/04 models use it for one 32-slot signed XY normal table per
vertex load, each selected by a ``DC38000E`` command; the accepted model codecs
own those.  Bank-04 entries 5, 8, 32 and 37 (one model stored four times)
declare the same region with the same one-table-per-vertex-load extent, but the
display list never selects it and every byte of it is zero.  This codec types
exactly that case and rejects every other.

An unselected table with a nonzero pair (bank-04 entry 34 segments 4 and 5) is
rejected: no instruction, command or specification consumes those authored
values, so they stay unreconstructed until a consumer is located or the
maintainers rule on them.
"""
from __future__ import annotations

import struct

try:
    from scripts import model_assets, model_build, model_bundle_build, model_extended_build as extended
except ModuleNotFoundError:
    import model_assets, model_build, model_bundle_build
    import model_extended_build as extended

FORMAT = 'model-bundle-unreferenced-normals'
MODEL_FORMAT = 'unreferenced-normal-model'
NORMAL_BASE = model_assets.CHARACTER_CUSTOM_MOVEMEM_COMMAND
CACHE_SLOTS = 32
TABLE_BYTES = 2 * CACHE_SLOTS
MODEL_FIELDS = {'format', 'primary', 'header_words', 'vertices', 'display_commands', 'normal_xy_s8',
                'surface_header', 'face_words', 'zero_suffix_bytes'}


def vertex_loads(commands):
    """Cache-slot interval of every G_VTX command; refuse a selected normal base."""
    loads = []
    for command, _ in commands:
        if command == NORMAL_BASE:
            raise ValueError('model selects a normal table; it is not an unreferenced-normal model')
        if command >> 24 == 1:
            count, stop = command >> 12 & 255, command >> 1 & 127
            if not 0 < count <= stop <= CACHE_SLOTS:
                raise ValueError('vertex load leaves the 32-slot vertex cache')
            loads.append((stop - count, stop))
    if not loads:
        raise ValueError('unreferenced-normal model has no vertex load')
    return loads


def is_unreferenced(payload):
    """True when the header declares a secondary region and no command selects one."""
    if len(payload) < 48:
        return False
    header = struct.unpack_from('>10I', payload)
    start, size = header[:2]
    if not header[2] or start % 8 or size % 8 or start + size > len(payload):
        return False
    return all(command != NORMAL_BASE for command, _ in struct.iter_unpack('>II', payload[start:start + size]))


def model_decode(payload, *, primary):
    geometry = model_assets.parse_model_geometry(payload)
    header = list(geometry.header_words)
    display_end = header[0] + header[1]
    commands = [list(row) for row in struct.iter_unpack('>II', payload[header[0]:display_end])]
    loads = vertex_loads(commands)
    normal_end = display_end + TABLE_BYTES * len(loads)
    if (header[0] != 40 + 16 * len(geometry.vertices)
            or header[2:4] != [display_end, TABLE_BYTES * len(loads)]
            or header[6:] != [0, 0, 0, 0x80000000] or normal_end > len(payload)):
        raise ValueError('unreferenced normal region is not one table per vertex load')
    tables = []
    for index, (start, stop) in enumerate(loads):
        at = display_end + TABLE_BYTES * index
        # Only a zero table is typed here: nothing consumes an unselected table, so a
        # nonzero pair would be an authored value without evidence for its meaning.
        if any(payload[at:at + TABLE_BYTES]):
            raise ValueError('unselected normal table is not zero')
        tables.append([[0, 0] for _ in range(start, stop)])
    surface_header, words, end = [], [], normal_end
    if header[4]:
        if header[4] != normal_end:
            raise ValueError('face table does not follow the normal region')
        if primary:
            segment = model_assets.ModelSegment(0, 0, len(payload), True, payload)
            words = list(model_assets.bank_04_collision_surface_words(segment, geometry))
            surface_header = list(struct.unpack_from('>2I', payload, header[4]))
        else:
            if header[5] != 4 * len(geometry.faces):
                raise ValueError('child face table does not cover every face')
            words = list(struct.unpack_from(f'>{len(geometry.faces)}I', payload, header[4]))
        end = header[4] + header[5]
    elif header[5]:
        raise ValueError('face table size lacks its pointer')
    suffix = len(payload) - end
    if suffix not in (0, 4, 8, 12) or any(payload[end:]):
        raise ValueError('unreferenced-normal model has unsupported trailing storage')
    return {'format': MODEL_FORMAT, 'primary': primary, 'header_words': header,
            'vertices': [[v.x, v.y, v.z, v.flag, v.s, v.t, *v.color] for v in geometry.vertices],
            'display_commands': commands, 'normal_xy_s8': tables,
            'surface_header': surface_header, 'face_words': words, 'zero_suffix_bytes': suffix}


def model_encode(source):
    if (type(source) is not dict or set(source) != MODEL_FIELDS or source['format'] != MODEL_FORMAT
            or type(source['primary']) is not bool or type(source['normal_xy_s8']) is not list
            or type(source['zero_suffix_bytes']) is not int
            or source['zero_suffix_bytes'] not in (0, 4, 8, 12)):
        raise ValueError('invalid unreferenced-normal model schema')
    try:
        loads = vertex_loads(source['display_commands'])
        if len(loads) != len(source['normal_xy_s8']):
            raise ValueError('normal tables do not match the vertex loads')
        normals = bytearray()
        for (start, stop), pairs in zip(loads, source['normal_xy_s8']):
            if type(pairs) is not list or len(pairs) != stop - start:
                raise ValueError('normal table does not cover exactly its loaded cache slots')
            if any(type(pair) is not list or len(pair) != 2 or any(type(value) is not int or value for value in pair)
                   for pair in pairs):
                raise ValueError('unselected normal table is not zero')
            # One zero pair per loaded cache slot; the other slots are regenerated as zero.
            normals += bytes(TABLE_BYTES)
        payload = (struct.pack('>10I', *source['header_words'])
                   + b''.join(struct.pack('>hhhHhh4B', *row) for row in source['vertices'])
                   + b''.join(struct.pack('>II', *row) for row in source['display_commands'])
                   + bytes(normals)
                   + b''.join(struct.pack('>I', word) for word in source['surface_header'] + source['face_words'])
                   + bytes(source['zero_suffix_bytes']))
        checked = model_decode(payload, primary=source['primary'])
    except (struct.error, TypeError, IndexError, KeyError, OverflowError) as error:
        raise ValueError('invalid unreferenced-normal model fields') from error
    if checked != source:
        raise ValueError('unreferenced-normal model fields disagree with native layout')
    return payload


def regular_decode(payload, index):
    """Existing bank-04 segment codecs, unchanged, for every other segment."""
    try:
        if index == 0:
            return model_bundle_build.surface_records(payload)
        if struct.unpack_from('>I', payload, 16)[0]:
            return model_bundle_build.surface_records(payload, primary=False)
        return model_build.model_records(payload, bank=3)
    except ValueError:
        return extended.extended_records(payload, primary=index == 0)


def regular_encode(source, index):
    if source.get('format') == 'extended-model':
        if source.get('primary') != (index == 0):
            raise ValueError('bundle model role changed')
        return extended.encode_extended_records(source)
    if index == 0 or source.get('format') == 'part-tertiary-direct':
        return model_bundle_build.encode_surface_records(source)
    return model_build.encode_records(source, bank=3)


def decode(payload):
    segments = model_assets.parse_model_bundle(payload)
    if len(segments) < 4 or not segments[0].data:
        raise ValueError('bundle lacks its primary model or initial slots')
    rows = []
    for segment in segments:
        if not segment.data:
            rows.append(None)
        elif is_unreferenced(segment.data):
            rows.append(model_decode(segment.data, primary=segment.index == 0))
        else:
            rows.append(regular_decode(segment.data, segment.index))
    if not any(row is not None and row.get('format') == MODEL_FORMAT for row in rows):
        raise ValueError('bundle has no unreferenced normal table; the model family owns it')
    return {'format': FORMAT, 'descriptors': [[s.offset, s.size | (0x80000000 if s.final_flag else 0)]
                                             for s in segments], 'segments': rows}


def encode(source):
    if (type(source) is not dict or set(source) != {'format', 'descriptors', 'segments'}
            or source['format'] != FORMAT or type(source['segments']) is not list
            or type(source['descriptors']) is not list or len(source['segments']) < 4
            or len(source['segments']) != len(source['descriptors'])
            or any(row is not None and type(row) is not dict for row in source['segments'])
            or source['segments'][0] is None):
        raise ValueError('invalid unreferenced-normal bundle schema')
    try:
        parts = []
        for index, row in enumerate(source['segments']):
            if row is None:
                parts.append(b'')
            elif row.get('format') == MODEL_FORMAT:
                if row.get('primary') != (index == 0):
                    raise ValueError('unreferenced-normal model role disagrees with its slot')
                parts.append(model_encode(row))
            else:
                parts.append(regular_encode(row, index))
        payload = b''.join(struct.pack('>II', *row) for row in source['descriptors']) + b''.join(parts)
        checked = decode(payload)
    except (struct.error, TypeError, IndexError, KeyError, OverflowError) as error:
        raise ValueError('invalid unreferenced-normal bundle fields') from error
    if checked != source:
        raise ValueError('unreferenced-normal bundle fields disagree with native descriptors')
    return payload
