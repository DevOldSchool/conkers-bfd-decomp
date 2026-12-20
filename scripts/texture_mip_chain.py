"""Flat textures stored as complete, regenerable TMEM mip chains.

Each admitted payload is the TMEM image the SDK routine guLoadTextureBlockMipMap
builds: level 0, then every further level derived from the previous one by its
3x3 filter, each level on 64-bit TMEM lines with the odd-row word swap and zero
line padding; then optional zero alignment of the pixel area and, for indexed
formats, the RGBA5551 TLUT at the payload end (func_1510CE60 modes 1 and 2).

Nothing here infers a layout from a payload size.  A resource is admitted only
when (1) its reviewed layout below matches the payload size exactly, (2) all
line padding and alignment bytes are zero, and (3) every derived level equals
the stored bytes when regenerated from level 0 and the TLUT.  Level 0 and the
TLUT are therefore the only independent content; everything else is generated.

The contract describes stored texture data.  It claims no display-list
consumer, runtime placement or rendered appearance for these resources.
Evidence: docs/evidence/data-layout/us_texture_mip_chains.md.
"""
from __future__ import annotations

import hashlib
import struct

FORMAT = 'flat-mip-chain-v1'
FAMILY = 'mip-chain-storage'
ROW_LAYOUT = 'tmem-odd-row-32bit-swap'
SOURCE_ORIGIN = 'bottom-left'
DEPTH = {'ci4': 4, 'ci8': 8, 'rgba16': 16, 'ia8': 8, 'i8': 8}
PALETTE_SIZE = {'ci4': 32, 'ci8': 512}
# Channel widths of one texel, most significant first.  Indexed texels are
# filtered as the RGBA5551 colours of their TLUT entries.
# 'i8' note: the SDK filters CI8 indices with the same arithmetic as I8, so the
# bytes alone cannot tell I8 from a TLUT-less CI8 chain.  The reviewed I8 payloads
# hold no TLUT, and every proven indexed flat texture carries its own (see the
# evidence record), which is why they are typed as intensity.
CHANNELS = {'rgba16': (5, 5, 5, 1), 'ia8': (4, 4), 'i8': (8,)}
TLUT_CHANNELS = CHANNELS['rgba16']
# guLoadTextureBlockMipMap (lib/ultralib/src/gu/loadtextureblockmipmap.c): weights of
# the previous level's texels (s-1..s+1, t-1..t+1) around even s, t; sum 16.
KERNEL = ((1, 2, 1), (2, 4, 2), (1, 2, 1))
# cfs/cft are that routine's filter clamp flags: s clamps, t wraps.  The SDK
# filters colour indices as numbers; these payloads instead filter the TLUT
# colours and store the nearest TLUT entry (ROM-proven on the sibling set).
FILTER = {'routine': 'guLoadTextureBlockMipMap', 'kernel': [list(row) for row in KERNEL],
          'divisor': 16, 'rounding': 'floor(x / 16 + 0.5)', 'cfs': 1, 'cft': 0,
          'indexed': 'filter TLUT colours; first index of least squared RGBA5551 '
                     'distance with alpha on the 0..31 scale'}
LINE_BYTES = 8          # one 64-bit TMEM word
ALIGNMENT = 64          # optional zero alignment of the complete pixel area

# name: texel format, level-0 size, stored level count, pixel-area alignment.
LAYOUTS = {
    'ci8-32x32-5': {'format': 'ci8', 'width': 32, 'height': 32, 'level_count': 5, 'alignment': ALIGNMENT},
    'ci4-64x32-5': {'format': 'ci4', 'width': 64, 'height': 32, 'level_count': 5, 'alignment': ALIGNMENT},
    'rgba16-32x32-5': {'format': 'rgba16', 'width': 32, 'height': 32, 'level_count': 5, 'alignment': ALIGNMENT},
    'i8-32x32-5': {'format': 'i8', 'width': 32, 'height': 32, 'level_count': 5, 'alignment': ALIGNMENT},
    'ia8-32x32-5': {'format': 'ia8', 'width': 32, 'height': 32, 'level_count': 5, 'alignment': ALIGNMENT},
    'ci8-16x32-4': {'format': 'ci8', 'width': 16, 'height': 32, 'level_count': 4, 'alignment': None},
    'ci8-32x16-4': {'format': 'ci8', 'width': 32, 'height': 16, 'level_count': 4, 'alignment': ALIGNMENT},
    'ci8-16x16-4': {'format': 'ci8', 'width': 16, 'height': 16, 'level_count': 4, 'alignment': None},
}
# Reviewed runtime resource IDs (compressed-size-table IDs), by layout.
RESOURCES = (
    ('ci8-32x32-5', (1108, 1109, 1110, 1120, 1121, 1122, 1123,
                     1484, 1485, 1486, 1487, 1488, 1489, 1490, 1491, 1492, 1493, 1494, 1495, 1500,
                     1782, 1783, 1784, 1785, 1882, 1883, 1884, 1885, 1890, 1891,
                     2943, 2947, 3305, 3439, 7185, 7689, 7690, 7691, 7693)),
    ('ci4-64x32-5', (373, 611, 1259, 1453, 1454, 2871, 3395, 4523, 7671)),
    ('rgba16-32x32-5', (1112, 1113, 1114, 1115)),
    # The eight i8-32x32-5 chains are GNU gzip streams, admitted after the pinned
    # GNU gzip 1.12 encoder in the toolchain container reproduced their stored
    # bytes (round 44: 305 in batch 3, the other seven in batch 4).
    ('i8-32x32-5', (273, 305, 375, 395, 400, 507, 630, 661)),
    ('ia8-32x32-5', (861,)),
    ('ci8-16x32-4', (3304,)),
    # Round 44 (flat-rest): the generator is bit-exact on the three model-storage
    # siblings of each of these two layouts (1614/2336/2727 and 1070/1651/3929).
    ('ci8-32x16-4', (615,)),
    ('ci8-16x16-4', (7699,)),
)
RESOURCE_LAYOUT = {resource: name for name, resources in RESOURCES for resource in resources}
if len(RESOURCE_LAYOUT) != sum(len(resources) for _, resources in RESOURCES):
    raise ValueError('mip-chain resource listed twice')


def checked_layout(layout: dict) -> dict:
    if (type(layout) is not dict or set(layout) != {'format', 'width', 'height', 'level_count', 'alignment'}
            or layout['format'] not in DEPTH or layout['alignment'] not in (None, ALIGNMENT)
            or any(type(layout[key]) is not int for key in ('width', 'height', 'level_count'))
            or not 2 <= layout['level_count'] <= 6):
        raise ValueError('invalid mip-chain layout')
    bits = DEPTH[layout['format']]
    width, height = layout['width'], layout['height']
    # Level 0 must fill whole TMEM lines; every filtered level needs a 2x parent.
    if (width <= 0 or height <= 0 or width * bits % (LINE_BYTES * 8)
            or width % (1 << layout['level_count'] - 1) or height % (1 << layout['level_count'] - 1)):
        raise ValueError('mip-chain level dimensions are not representable')
    return layout


def levels(layout: dict) -> list[dict]:
    """Level table in the form used by texture_model_storage and texture_build."""
    layout = checked_layout(layout)
    bits, result, cursor = DEPTH[layout['format']], [], 0
    for level in range(layout['level_count']):
        width, height = layout['width'] >> level, layout['height'] >> level
        line = (width * bits + LINE_BYTES * 8 - 1) // (LINE_BYTES * 8) * LINE_BYTES
        result.append({'level': level, 'offset': cursor, 'width': line * 8 // bits, 'height': height,
                       'visible_width': width, 'visible_height': height, 'bytes': line * height})
        cursor += line * height
    return result


def pixel_size(layout: dict) -> int:
    table = levels(layout)
    return table[-1]['offset'] + table[-1]['bytes']


def alignment_size(layout: dict) -> int:
    return -pixel_size(layout) % ALIGNMENT if layout['alignment'] else 0


def payload_size(layout: dict) -> int:
    return pixel_size(layout) + alignment_size(layout) + PALETTE_SIZE.get(layout['format'], 0)


def swap_odd_rows(data: bytes, line: int, height: int) -> bytes:
    """Exchange the 32-bit halves of each 64-bit word on odd rows (self-inverse)."""
    if line % LINE_BYTES or len(data) != line * height:
        raise ValueError('mip level is not stored on whole TMEM lines')
    swapped = bytearray(data)
    for row in range(1, height, 2):
        source = data[row * line:(row + 1) * line]
        swapped[row * line:(row + 1) * line] = bytes(source[column ^ 4] for column in range(line))
    return bytes(swapped)


def unpack_texels(data: bytes, fmt: str, width: int, height: int) -> list[list[int]]:
    bits = DEPTH[fmt]
    line = width * bits // 8
    data = swap_odd_rows(data, line, height)
    rows = []
    for offset in range(0, len(data), line):
        row = data[offset:offset + line]
        if bits == 4:
            rows.append([nibble for value in row for nibble in (value >> 4, value & 15)])
        elif bits == 8:
            rows.append(list(row))
        else:
            rows.append(list(struct.unpack(f'>{width}H', row)))
    return rows


def pack_texels(rows: list[list[int]], fmt: str, width: int, height: int) -> bytes:
    bits = DEPTH[fmt]
    if (len(rows) != height or any(len(row) != width for row in rows)
            or any(type(value) is not int or not 0 <= value < 1 << bits for row in rows for value in row)):
        raise ValueError('mip level texels do not fit their format or size')
    if bits == 4:
        data = bytes(row[i] << 4 | row[i + 1] for row in rows for i in range(0, width, 2))
    elif bits == 8:
        data = bytes(value for row in rows for value in row)
    else:
        data = b''.join(struct.pack(f'>{width}H', *row) for row in rows)
    return swap_odd_rows(data, width * bits // 8, height)


def split_channels(value: int, widths: tuple[int, ...]) -> tuple[int, ...]:
    result = []
    for width in reversed(widths):
        result.append(value & (1 << width) - 1)
        value >>= width
    return tuple(reversed(result))


def join_channels(channels: tuple[int, ...], widths: tuple[int, ...]) -> int:
    value = 0
    for channel, width in zip(channels, widths):
        value = value << width | channel
    return value


def unpack_palette(data: bytes) -> list[tuple[int, ...]]:
    return [split_channels(value, TLUT_CHANNELS) for value, in struct.iter_unpack('>H', data)]


def nearest_palette_index(palette: list[tuple[int, ...]], colour: tuple[int, ...]) -> int:
    """First TLUT index of least squared distance; alpha counts on the 0..31 scale.

    The alpha weight (31 squared) is fitted on display-list-proven siblings: the
    tested weights from 199 upward regenerate all of them, 164 and below do not.
    The reviewed resources below never mix alpha values in a chain, so they do
    not constrain it (any weight, including 0, regenerates them).
    """
    best = index = None
    for candidate, (red, green, blue, alpha) in enumerate(palette):
        distance = ((red - colour[0]) ** 2 + (green - colour[1]) ** 2 + (blue - colour[2]) ** 2
                    + (31 * (alpha - colour[3])) ** 2)
        if best is None or distance < best:
            best, index = distance, candidate
    return index


def reduce_colours(colours: list[list[tuple[int, ...]]], width: int, height: int) -> list[list[tuple[int, ...]]]:
    """One filter step over the visible width x height parent; returns width/2 x height/2."""
    if width < 2 or height < 2 or width % 2 or height % 2:
        raise ValueError('mip filter needs an even parent level')
    count, result = len(colours[0][0]), []
    for t in range(height // 2):
        row = []
        for s in range(width // 2):
            total = [0] * count
            for j, weights in enumerate(KERNEL):
                source_t = (2 * t + j - 1) % height            # row -1 wraps to the last row
                for i, weight in enumerate(weights):
                    source_s = max(2 * s + i - 1, 0)            # column -1 clamps to column 0
                    for channel, value in enumerate(colours[source_t][source_s]):
                        total[channel] += weight * value
            row.append(tuple((value + 8) >> 4 for value in total))
        result.append(row)
    return result


def generate(base: bytes, palette: bytes, layout: dict) -> bytes:
    """Build the complete stored payload from level 0 and the TLUT."""
    table, fmt = levels(layout), layout['format']
    palette_size = PALETTE_SIZE.get(fmt, 0)
    if len(base) != table[0]['bytes'] or len(palette) != palette_size:
        raise ValueError('mip-chain base level or TLUT has the wrong size')
    colours_of = unpack_palette(palette) if palette_size else None
    widths = TLUT_CHANNELS if palette_size else CHANNELS[fmt]
    texels = unpack_texels(base, fmt, table[0]['width'], table[0]['height'])
    parts = [base]
    for parent, level in zip(table, table[1:]):
        visible = [row[:parent['visible_width']] for row in texels]
        colours = [[colours_of[value] if palette_size else split_channels(value, widths) for value in row]
                   for row in visible]
        reduced = reduce_colours(colours, parent['visible_width'], parent['visible_height'])
        padding = [0] * (level['width'] - level['visible_width'])
        texels = [[nearest_palette_index(colours_of, colour) if palette_size
                   else join_channels(colour, widths) for colour in row] + padding for row in reduced]
        parts.append(pack_texels(texels, fmt, level['width'], level['height']))
    return b''.join(parts) + bytes(alignment_size(layout)) + palette


def recover(payload: bytes, layout: dict) -> tuple[bytes, bytes]:
    """Return (level 0, TLUT) only if they regenerate every payload byte."""
    table = levels(layout)
    if len(payload) != payload_size(layout):
        raise ValueError('payload size differs from the mip-chain layout')
    palette_size = PALETTE_SIZE.get(layout['format'], 0)
    base = payload[:table[0]['bytes']]
    palette = payload[len(payload) - palette_size:] if palette_size else b''
    if generate(base, palette, layout) != payload:
        raise ValueError('payload is not a regenerable mip chain of this layout')
    return base, palette


def regenerating_layouts(payload: bytes) -> list[str]:
    """Every reviewed layout that regenerates the payload exactly."""
    names = []
    for name, layout in LAYOUTS.items():
        try:
            recover(payload, layout)
        except ValueError:
            continue
        names.append(name)
    return names


def decode(payload: bytes, name: str) -> dict:
    """Typed, JSON-serialisable source record for one admitted payload."""
    if name not in LAYOUTS:
        raise ValueError('unknown mip-chain layout')
    layout = LAYOUTS[name]
    base, palette = recover(payload, layout)
    record = {'format': FORMAT, 'layout': name, 'texture_format': layout['format'],
              'width': layout['width'], 'height': layout['height'],
              'level_count': layout['level_count'], 'storage_alignment': layout['alignment'],
              'filter': dict(FILTER),
              'texels': unpack_texels(base, layout['format'], layout['width'], layout['height'])}
    if palette:
        record['palette'] = [list(colour) for colour in unpack_palette(palette)]
    return record


def encode(record: dict) -> bytes:
    keys = {'format', 'layout', 'texture_format', 'width', 'height', 'level_count',
            'storage_alignment', 'filter', 'texels'}
    if type(record) is not dict or record.get('layout') not in LAYOUTS:
        raise ValueError('invalid mip-chain source record')
    layout = LAYOUTS[record['layout']]
    indexed = layout['format'] in PALETTE_SIZE
    if (set(record) != keys | ({'palette'} if indexed else set()) or record['format'] != FORMAT
            or record['filter'] != FILTER
            or [record[key] for key in ('texture_format', 'width', 'height', 'level_count', 'storage_alignment')]
            != [layout[key] for key in ('format', 'width', 'height', 'level_count', 'alignment')]
            or type(record['texels']) is not list
            or any(type(row) is not list for row in record['texels'])):
        raise ValueError('invalid mip-chain source record')
    base = pack_texels(record['texels'], layout['format'], layout['width'], layout['height'])
    palette = b''
    if indexed:
        colours = record['palette']
        if (type(colours) is not list or len(colours) * 2 != PALETTE_SIZE[layout['format']]
                or any(type(colour) is not list or len(colour) != 4
                       or any(type(value) is not int or not 0 <= value < 1 << width
                              for value, width in zip(colour, TLUT_CHANNELS)) for colour in colours)):
            raise ValueError('invalid mip-chain TLUT')
        palette = b''.join(struct.pack('>H', join_channels(tuple(colour), TLUT_CHANNELS)) for colour in colours)
    return generate(base, palette, layout)


def storage_contract(resource: int, payload: bytes) -> dict | None:
    """texture_build source contract; None unless the reviewed layout regenerates the payload."""
    name = RESOURCE_LAYOUT.get(resource)
    # A constant image regenerates under any layout and proves nothing; two
    # reviewed layouts of one size (I8 and IA8) must never both fit.
    if name is None or regenerating_layouts(payload) != [name]:
        return None
    layout = LAYOUTS[name]
    table = levels(layout)
    if len(set(payload[:table[0]['bytes']])) < 2:
        return None
    contract = {'format': layout['format'], 'width': table[0]['width'], 'height': table[0]['height'],
                'row_layout': ROW_LAYOUT, 'source_origin': SOURCE_ORIGIN, 'levels': table,
                'palette_size': PALETTE_SIZE.get(layout['format'], 0), 'family': FAMILY,
                'consumer': {'layout': name, 'filter': dict(FILTER),
                             'derived_levels': list(range(1, layout['level_count'])),
                             'payload_sha1': hashlib.sha1(payload).hexdigest(),
                             'scope': 'complete-regenerable-mip-storage; '
                                      'no-display-list-consumer-or-runtime-activation-claim'}}
    if alignment_size(layout):
        contract['zero_alignment'] = {'offset': pixel_size(layout), 'size': alignment_size(layout),
                                      'alignment': ALIGNMENT}
    return contract


def load(root, rom, entries, excluded_ids=()) -> dict[int, dict]:
    """Catalog hook with the signature of the texture_cpu_* modules."""
    payloads, excluded, result = {entry.index: entry.data for entry in entries}, set(excluded_ids), {}
    for resource in sorted(RESOURCE_LAYOUT):
        if resource in excluded or resource not in payloads:
            continue
        contract = storage_contract(resource, payloads[resource])
        if contract is not None:
            result[resource] = contract
    return result
