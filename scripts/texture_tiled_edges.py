"""Complete 32x32 CI8 half tiles stored beside two group-4 tiled views.

Record 0x80089180 of the tiled-view pointer table leaves two 72-resource runs
between its rendered views. The 360-resource preload of func_15000AD0 covers
both runs; the view renderer func_15110CFC does not draw them, and the preload
is gated by D_80038080. This is therefore a source-storage contract, not a
raster or activation claim.

Geometry does not come from payload size. Each run must be a six-column,
twelve-row, column-major grid whose tiles repeat two texels of the next tile on
both axes, and every tile must repeat the vertically flipped 32-column half of
the renderer-proven 64x32 CI8 tile that covers the same part of the preceding
view. Those two tests fix width, height, TMEM row layout, TLUT position, row
order and source origin against texels that the renderer does consume.
"""
from __future__ import annotations

import hashlib
import struct

try:
    from scripts import hud_assets as h, texture_assets as t
except ModuleNotFoundError:
    import hud_assets as h
    import texture_assets as t


FAMILY = 'tiled-view-edges'
FORMAT = 'tiled-view-edge-ci8-v1'
SOURCE_ORIGIN = 'top-left'
WIDTH = t.TILED_EDGE_STORAGE_WIDTH
HEIGHT = t.TILED_STORAGE_HEIGHT
VISIBLE = t.TILED_EDGE_VISIBLE_WIDTH
OVERLAP = WIDTH - VISIBLE
PIXEL_BYTES = WIDTH * HEIGHT
TLUT_ENTRIES = 256
PAYLOAD_SIZE = t.TILED_EDGE_CI8_SIZE
COLUMNS = t.TILED_COLUMNS
ROWS = t.TILED_ROWS
TILES = t.TILED_ENTRIES_PER_VIEW
# The proven sibling is the renderer's 2,560-byte CI8 tile: 64x32 indices and a
# TLUT at +0x800 (0x800891F4/0x800891F8, row 0). Two edge tiles span one
# sibling, so six edge columns cover view columns 3 through 5.
SIBLING_WIDTH = t.TILED_STORAGE_WIDTH
SIBLING_SIZE = SIBLING_WIDTH * HEIGHT + TLUT_ENTRIES * 2
SIBLING_FIRST_COLUMN = COLUMNS - COLUMNS // 2

CONSUMERS = (
    (0x15000AD0, 2448, 'db3541668e93174079730bedd448192d4399922e'),  # preload
    (0x1510D0EC, 648, '47b67aab9ed8a4eb1706ced5424981ff21373aba'),   # flat loader
    (0x1511172C, 300, 'b2e93c0fb4b589feb565a7fdd994dd78dabfe57e'),   # release loop
    (0x1510D694, 116, '5adcbee7111cfcb123ba066ef656471a2942227c'),   # release
    (0x15111AF4, 2604, 'cffa240084a658ffeee1215fd6498746e5bd0b22'),  # view selector
    (0x15110CFC, 2608, 'f3d22f64b51dfd1af115da76d4eb67b9980952f2'),  # tile renderer
)
# Seven five-word view records followed by the seven-pointer selection table.
TABLES = (0x80089130, 168, 'a3e34aee1cc6871b2d8dde839fb0c3b2df438c2e')
SELECTION = 4
RECORD = 0x80089180
PRELOAD_FIRST = 5243
# First resource, preceding rendered view, and that view's first resource.
BLOCKS = ((5315, 0, 5243), (5459, 1, 5387))
# Whole-block and per-pair/per-tile minimum equal fractions. ROM blocks measure
# 97.6% and 99.9% (rows), 97.8% and 100% (columns), 92.1% and 93.6% (CI8
# siblings); the weakest seam pair is 32/64 and the weakest tile 604/1024.
# Every other factorisation of 1,024 bytes and the linear row layout stay
# below 55% per block. Unrelated (non-neighbour) pairs reach 38/64 on rows in
# block 5315 (24/64 in block 5459) and 21/64 and 18/64 on columns, so the
# per-pair minimum is a floor, not a discriminator: discrimination comes from
# the block aggregate, each tile's best seam (at least 53/64) and the sibling
# test. Unrelated tiles reach at most 143/1024 against a sibling.
SEAM_TEXELS = OVERLAP * WIDTH
SEAM_MINIMUM = (9, 10)
PAIR_MINIMUM = (2, 5)
SIBLING_MINIMUM = (3, 4)
TILE_MINIMUM = (1, 3)
SCOPE = ('complete-stored-tile; referenced only by the func_15000AD0 preload '
         'gated by D_80038080; not drawn by func_15110CFC; geometry from '
         'two-texel seams and renderer-proven sibling texels; '
         'no-runtime-activation-or-raster-parity-claim')


def texels(payload: bytes, width: int, height: int = HEIGHT) -> list[list[int]]:
    """RGBA5551 words in storage row order after undoing the TMEM row swap."""
    size = width * height
    if len(payload) != size + TLUT_ENTRIES * 2:
        raise ValueError('tiled edge texel source is not CI8 with a 256-entry TLUT')
    linear = t.convert_ci8_row_layout(payload[:size], t.ROW_LAYOUT_TMEM, width, height)
    tlut = struct.unpack(f'>{TLUT_ENTRIES}H', payload[size:])
    return [[tlut[index] for index in linear[row * width:(row + 1) * width]]
            for row in range(height)]


def palette_entries(payload: bytes) -> int:
    """Number of TLUT entries in use; the remainder must be regenerable zeros."""
    if len(payload) != PAYLOAD_SIZE:
        raise ValueError(f'tiled edge payload is {len(payload)} bytes; expected {PAYLOAD_SIZE}')
    used = max(payload[:PIXEL_BYTES]) + 1
    if any(payload[PIXEL_BYTES + used * 2:]):
        raise ValueError('tiled edge TLUT has data beyond the indexed entries')
    return used


def decode(payload: bytes) -> dict:
    """Typed tile: top row first, indices into a trimmed RGBA5551 palette."""
    used = palette_entries(payload)
    linear = t.convert_ci8_row_layout(payload[:PIXEL_BYTES], t.ROW_LAYOUT_TMEM, WIDTH, HEIGHT)
    words = struct.unpack(f'>{used}H', payload[PIXEL_BYTES:PIXEL_BYTES + used * 2])
    record = {'format': FORMAT, 'width': WIDTH, 'height': HEIGHT,
              'palette': [[word >> 11 & 31, word >> 6 & 31, word >> 1 & 31, word & 1]
                          for word in words],
              'rows': [list(linear[row * WIDTH:(row + 1) * WIDTH]) for row in range(HEIGHT)]}
    if encode(record) != payload:
        raise ValueError('tiled edge tile does not round trip')
    return record


def encode(record: dict) -> bytes:
    if (type(record) is not dict or set(record) != {'format', 'width', 'height', 'palette', 'rows'}
            or record['format'] != FORMAT or type(record['width']) is not int
            or type(record['height']) is not int
            or (record['width'], record['height']) != (WIDTH, HEIGHT)):
        raise ValueError('tiled edge tile requires the reviewed 32x32 CI8 format')
    palette, rows = record['palette'], record['rows']
    if type(palette) is not list or not 1 <= len(palette) <= TLUT_ENTRIES:
        raise ValueError('tiled edge palette requires 1 through 256 colours')
    words = []
    for colour in palette:
        if (type(colour) is not list or len(colour) != 4
                or any(type(value) is not int for value in colour)
                or any(not 0 <= value < 32 for value in colour[:3]) or colour[3] not in (0, 1)):
            raise ValueError('tiled edge colour must be five-bit RGB with a one-bit alpha')
        words.append(colour[0] << 11 | colour[1] << 6 | colour[2] << 1 | colour[3])
    if type(rows) is not list or len(rows) != HEIGHT:
        raise ValueError('tiled edge tile requires 32 rows')
    linear = bytearray()
    for row in rows:
        if (type(row) is not list or len(row) != WIDTH
                or any(type(value) is not int or not 0 <= value < len(palette) for value in row)):
            raise ValueError('tiled edge row requires 32 palette indices')
        linear.extend(row)
    if max(linear) != len(palette) - 1:
        raise ValueError('tiled edge palette has unindexed trailing colours')
    pixels = t.convert_ci8_row_layout(bytes(linear), t.ROW_LAYOUT_TMEM, WIDTH, HEIGHT)
    return pixels + struct.pack(f'>{len(words)}H', *words) + bytes(2 * (TLUT_ENTRIES - len(words)))


def encode_png(payload: bytes, row_layout: str = t.ROW_LAYOUT_TMEM,
               width: int = WIDTH, height: int = HEIGHT) -> bytes:
    """Indexed PNG whose first row is storage row 0 (top-left source origin)."""
    t.validate_ci8_payload(payload, width, height)
    size = width * height
    linear = t.convert_ci8_row_layout(payload[:size], row_layout, width, height)
    # texture_assets writes bottom-left sources, so present it a flipped image.
    return t.encode_ci8_png(t.flip_vertical_ci8(linear, width, height) + payload[size:],
                            t.ROW_LAYOUT_LINEAR, width, height)


def decode_png(data: bytes, row_layout: str = t.ROW_LAYOUT_TMEM,
               width: int = WIDTH, height: int = HEIGHT) -> bytes:
    flipped = t.decode_ci8_png(data, t.ROW_LAYOUT_LINEAR, width, height)
    size = width * height
    linear = t.flip_vertical_ci8(flipped[:size], width, height)
    return t.convert_ci8_row_layout(linear, row_layout, width, height) + flipped[size:]


def seam_pairs(tiles: list[list[list[int]]]) -> tuple[list[int], list[int]]:
    """Equal texels, per neighbour pair, where a tile repeats the next tile's first two lines."""
    rows, columns = [], []
    for position, tile in enumerate(tiles):
        if (position + 1) % ROWS:
            below = tiles[position + 1]
            rows.append(sum(a == b for extra in range(OVERLAP)
                            for a, b in zip(tile[VISIBLE + extra], below[extra])))
        if position + ROWS < len(tiles):
            right = tiles[position + ROWS]
            columns.append(sum(tile[row][VISIBLE + extra] == right[row][extra]
                               for extra in range(OVERLAP) for row in range(HEIGHT)))
    return rows, columns


def sibling_matches(tiles: list[list[list[int]]], siblings: list[bytes]) -> list[int]:
    """Equal texels, per tile, against the flipped half of its renderer-proven CI8 tile."""
    matches = []
    for position, tile in enumerate(tiles):
        column, row = divmod(position, ROWS)
        source = siblings[(SIBLING_FIRST_COLUMN + column // 2) * ROWS + row]
        if len(source) != SIBLING_SIZE:
            continue  # A 16-colour CI4 sibling is a different quantisation.
        view = texels(source, SIBLING_WIDTH)
        left = column % 2 * VISIBLE
        matches.append(sum(tile[y][x] == view[HEIGHT - 1 - y][left + x]
                           for y in range(HEIGHT) for x in range(WIDTH)))
    return matches


def below(counts: list[int], size: int, whole: tuple[int, int], each: tuple[int, int]) -> bool:
    return (not counts or sum(counts) * whole[1] < len(counts) * size * whole[0]
            or min(counts) * each[1] < size * each[0])


def storage_contract(payloads: list[bytes], siblings: list[bytes]) -> dict:
    """Admit one complete block or fail; nothing is inferred from size alone."""
    if len(payloads) != TILES or len(siblings) != TILES:
        raise ValueError('tiled edge block requires 72 tiles and 72 sibling view tiles')
    used = [palette_entries(payload) for payload in payloads]
    tiles = [texels(payload, WIDTH) for payload in payloads]
    rows, columns = seam_pairs(tiles)
    matches = sibling_matches(tiles, siblings)
    if (below(rows, SEAM_TEXELS, SEAM_MINIMUM, PAIR_MINIMUM)
            or below(columns, SEAM_TEXELS, SEAM_MINIMUM, PAIR_MINIMUM)):
        raise ValueError('tiled edge block lacks the two-texel 32x32 seam overlap')
    if below(matches, PIXEL_BYTES, SIBLING_MINIMUM, TILE_MINIMUM):
        raise ValueError('tiled edge block does not repeat its rendered sibling view')
    return {'palette_entries': used,
            'row_seam_equal': [sum(rows), len(rows) * SEAM_TEXELS],
            'column_seam_equal': [sum(columns), len(columns) * SEAM_TEXELS],
            'sibling_equal': [sum(matches), len(matches) * PIXEL_BYTES],
            'compared_siblings': len(matches)}


def edge_blocks(code: bytes, code_base: int, data: bytes, data_base: int) -> list[dict]:
    """Runs the preload covers, the renderer skips, and two views of one record enclose."""
    for address, size, digest in CONSUMERS:
        if hashlib.sha1(h.data_slice(code, code_base, address, address + size)).hexdigest() != digest:
            raise ValueError('tiled edge consumer changed')
    address, size, digest = TABLES
    if hashlib.sha1(h.data_slice(data, data_base, address, address + size)).hexdigest() != digest:
        raise ValueError('tiled edge view table changed')
    layout = {'game_vram': code_base, 'game_data_vram': data_base}
    preloads, _ = t.scan_indirect_preload_groups(
        code, data, layout, frozenset(), h.RUNTIME_FLAT_ASSET_COUNT)
    groups, _ = t.scan_tiled_render_groups(
        code, data, layout, frozenset(), h.RUNTIME_FLAT_ASSET_COUNT)
    rendered = set(range(t.TILED_OVERRIDE_FIRST_INDEX,
                         t.TILED_OVERRIDE_FIRST_INDEX + t.TILED_OVERRIDE_ENTRY_COUNT))
    for group in groups:
        for view in group['views']:
            rendered.update(range(view['first_flat_index'], view['last_flat_index'] + 1))
    blocks = []
    for preload, group in zip(preloads, groups):
        after = {view['last_flat_index'] + 1: view for view in group['views']}
        before = {view['first_flat_index'] for view in group['views']}
        for first, view in sorted(after.items()):
            run = range(first, first + TILES)
            if (rendered.intersection(run) or first + TILES not in before
                    or run[0] < preload['first_flat_index']
                    or run[-1] > preload['last_flat_index']):
                continue
            blocks.append({'selection': group['group_index'],
                           'record': int(group['record_pointer'], 16),
                           'preload_first': preload['first_flat_index'],
                           'first_resource': first, 'sibling_view': view['view_index'],
                           'sibling_first_resource': view['first_flat_index']})
    if (tuple((block['first_resource'], block['sibling_view'], block['sibling_first_resource'])
              for block in blocks) != BLOCKS
            or any((block['selection'], block['record'], block['preload_first'])
                   != (SELECTION, RECORD, PRELOAD_FIRST) for block in blocks)):
        raise ValueError('tiled edge blocks differ from the reviewed group-4 record')
    return blocks


def load(root, rom, entries, excluded_ids=()):
    _, layout = h.resolve_rom('us', root / 'roms/baserom.us.z64')
    if hashlib.sha1(rom).hexdigest() not in layout['normalized_sha1']:
        raise ValueError('tiled edge reference ROM changed')
    game = h.parse_game_archive(rom[layout['game_start']:layout['game_end']])
    blocks = edge_blocks(game.code, layout['game_vram'], game.data, layout['game_data_vram'])
    payloads, excluded, result = {e.index: e.data for e in entries}, set(excluded_ids), {}
    for block in blocks:
        first, base = block['first_resource'], block['sibling_first_resource']
        resources = range(first, first + TILES)
        if excluded.issuperset(resources):
            continue
        if any(resource not in payloads for resource in (*resources, *range(base, base + TILES))):
            raise ValueError('tiled edge block or its sibling view is missing')
        siblings = [payloads[base + position] for position in range(TILES)]
        evidence = storage_contract([payloads[resource] for resource in resources], siblings)
        used = evidence.pop('palette_entries')
        for position, resource in enumerate(resources):
            if resource in excluded:
                continue
            column, row = divmod(position, ROWS)
            sibling = (SIBLING_FIRST_COLUMN + column // 2) * ROWS + row
            result[resource] = {
                'format': 'ci8', 'width': WIDTH, 'height': HEIGHT,
                'row_layout': t.ROW_LAYOUT_TMEM, 'source_origin': SOURCE_ORIGIN,
                'family': FAMILY, 'consumer': {
                    'native_consumers': {f'func_{a:08X}': d for a, _, d in CONSUMERS},
                    'pointer_table': f'0x{t.PRELOAD_POINTER_TABLE_VRAM:08X}',
                    'selection': block['selection'], 'record': f"0x{block['record']:08X}",
                    'preload': {'function': 'func_15000AD0', 'loader': 'func_1510D0EC',
                                'first_resource': block['preload_first'],
                                'count': t.PRELOAD_GROUP_LENGTH, 'gate': 'D_80038080'},
                    'block': {'first_resource': first, 'count': TILES, 'columns': COLUMNS,
                              'rows': ROWS, 'order': 'column-major-top-to-bottom'},
                    'position': {'column': column, 'row': row},
                    'visible': [VISIBLE, t.TILED_VISIBLE_HEIGHT], 'overlap_texels': OVERLAP,
                    'tlut_offset': PIXEL_BYTES, 'palette_entries': used[position],
                    'sibling': {'view_index': block['sibling_view'],
                                'resource': base + sibling,
                                'decoded_size': len(siblings[sibling]),
                                'x_offset': column % 2 * VISIBLE, 'vertical_flip': True},
                    'block_evidence': dict(evidence), 'scope': SCOPE}}
    return result
