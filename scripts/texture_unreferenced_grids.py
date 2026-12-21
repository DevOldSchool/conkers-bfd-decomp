"""Unreferenced RGBA32 tile grids stored between two proven US UI grids.

Runtime resources 2442..2481 sit directly after the UI grid declared by
descriptor 0x800917F8 (2412..2441) and directly before the one declared by
0x80091828 (2482..2505). No descriptor, table word or code immediate in the
US ROM names them, so this is a reviewed source-image contract in the style of
``hud_additional_artwork``: it claims storage format and tile arrangement, never
a runtime placement, selector association or rendering state.

Storage format is the neighbouring grids' own contract (12-byte descriptor
``fmt=0 siz=3 32x32``; 151ED430 loads each <=4096-byte source with dxt 0 and
advances one resource ID per tile, column outer, row inner). Arrangement is the
only reviewed claim, and ``seam_report`` measures it instead of assuming it.
"""
from __future__ import annotations

import hashlib
from pathlib import Path

try:
    from scripts import (hud_assets as h, rzip_archive, texture_assets as t,
                         texture_cpu_grids, texture_native)
except ModuleNotFoundError:
    import hud_assets as h
    import rzip_archive
    import texture_assets as t
    import texture_cpu_grids
    import texture_native

FAMILY = 'unreferenced-grid-artwork'
SCOPE = 'reviewed-source-image-no-runtime-consumer-claim'
TEXTURE_FORMAT = 'rgba32'
TILE_WIDTH = TILE_HEIGHT = 32
TILE_BYTES = TILE_WIDTH * TILE_HEIGHT * 4
TILE_ORDER = 'column-major'
ROW_LAYOUT = t.ROW_LAYOUT_TMEM
SOURCE_ORIGIN = 'top-left'
# name, title, first runtime resource ID, tile columns, tile rows
GRIDS = (
    ('conker-64-portrait', 'Conker 64 squirrel portrait', 2442, 4, 4),
    ('conker-64-logo', 'CONKER 64 logo lettering', 2458, 8, 3),
)
# Proven neighbours (texture_cpu_grids.UI_GRIDS): the block must be exactly the
# ID gap between the end of the first and the start of the second.
PRECEDING_GRID = (0x800917F8, 5, 6)   # RGBA32 32x32, 2412..2441
FOLLOWING_GRID = (0x80091828, 8, 3)   # I8 32x32, 2482..2505
# A second RGBA32 8x3 sibling, same shape as the lettering grid.
SIBLING_GRID = (0x8009181C, 8, 3)     # RGBA32 32x32, 2506..2529
# Native 151ED430 (tile iteration, LoadBlock) and 151ED29C (tile declaration).
CONSUMERS = (
    (0x151ED29C, 404, 'fd7af04b49a59c9fd024e24de72878095596d257'),
    (0x151ED430, 1244, '900522a88e522f04c6834172be22b92ee7cfe7cd'),
    (0x1510D0EC, 648, '47b67aab9ed8a4eb1706ced5424981ff21373aba'),
)
RESOURCE_IDS = tuple(first + tile for _, _, first, columns, rows in GRIDS
                     for tile in range(columns * rows))


def grid_resources(grid) -> tuple[int, ...]:
    _, _, first, columns, rows = grid
    return tuple(range(first, first + columns * rows))


def tile_position(ordinal: int, columns: int, rows: int) -> tuple[int, int]:
    """Column outer, row inner: the 151ED430 loop that advances resource IDs."""
    if columns < 1 or rows < 1 or not 0 <= ordinal < columns * rows:
        raise ValueError('grid tile ordinal is outside its grid')
    return ordinal // rows, ordinal % rows


def tile_to_rgba(payload: bytes) -> bytes:
    """Stored TMEM rows to linear top-left RGBA8888 rows."""
    if len(payload) != TILE_BYTES:
        raise ValueError(f'grid tile is not exactly {TILE_BYTES} bytes')
    return texture_native.payload_to_rgba(texture_native.convert_row_layout(
        payload, ROW_LAYOUT, TEXTURE_FORMAT, TILE_WIDTH, TILE_HEIGHT), TEXTURE_FORMAT)


def rgba_to_tile(pixels: bytes) -> bytes:
    if len(pixels) != TILE_BYTES:
        raise ValueError(f'grid tile image is not exactly {TILE_BYTES} bytes')
    return texture_native.convert_row_layout(
        texture_native.rgba_to_payload(pixels, TEXTURE_FORMAT),
        ROW_LAYOUT, TEXTURE_FORMAT, TILE_WIDTH, TILE_HEIGHT)


def compose(payloads, columns: int, rows: int) -> tuple[int, int, bytes]:
    """Place column-major tiles into one top-left RGBA image, byte for byte."""
    payloads = list(payloads)
    if columns < 1 or rows < 1 or len(payloads) != columns * rows:
        raise ValueError('grid tile count differs from its columns and rows')
    width, height = columns * TILE_WIDTH, rows * TILE_HEIGHT
    pixels = bytearray(width * height * 4)
    stride = TILE_WIDTH * 4
    for ordinal, payload in enumerate(payloads):
        column, row = tile_position(ordinal, columns, rows)
        tile = tile_to_rgba(payload)
        for line in range(TILE_HEIGHT):
            target = ((row * TILE_HEIGHT + line) * width + column * TILE_WIDTH) * 4
            pixels[target:target + stride] = tile[line * stride:(line + 1) * stride]
    return width, height, bytes(pixels)


def split(width: int, height: int, pixels: bytes, columns: int, rows: int) -> list[bytes]:
    """Inverse of ``compose``: every image byte lands in exactly one tile."""
    if (columns < 1 or rows < 1 or width != columns * TILE_WIDTH
            or height != rows * TILE_HEIGHT or len(pixels) != width * height * 4):
        raise ValueError('grid image size differs from its columns and rows')
    stride = TILE_WIDTH * 4
    payloads = []
    for ordinal in range(columns * rows):
        column, row = tile_position(ordinal, columns, rows)
        tile = bytearray()
        for line in range(TILE_HEIGHT):
            source = ((row * TILE_HEIGHT + line) * width + column * TILE_WIDTH) * 4
            tile += pixels[source:source + stride]
        payloads.append(rgba_to_tile(bytes(tile)))
    return payloads


def encode_png(payloads, columns: int, rows: int) -> bytes:
    return t.encode_rgba_png(*compose(payloads, columns, rows))


def decode_png(data: bytes, columns: int, rows: int) -> list[bytes]:
    width, height = columns * TILE_WIDTH, rows * TILE_HEIGHT
    return split(width, height, t.decode_rgba_png_pixels(data, width, height), columns, rows)


# --- measured arrangement evidence -------------------------------------------

def _texel(pixels: bytes, x: int, y: int) -> tuple[int, int, int, int]:
    offset = (y * TILE_WIDTH + x) * 4
    alpha = pixels[offset + 3]
    return (pixels[offset] * alpha // 255, pixels[offset + 1] * alpha // 255,
            pixels[offset + 2] * alpha // 255, alpha)


def _distance(first, second) -> int:
    return sum(abs(a - b) for a, b in zip(first, second))


def edge(pixels: bytes, side: str) -> list[tuple[int, int, int, int]]:
    """Premultiplied texels along one tile edge of a linear top-left tile."""
    if side == 'bottom':
        return [_texel(pixels, x, TILE_HEIGHT - 1) for x in range(TILE_WIDTH)]
    if side == 'top':
        return [_texel(pixels, x, 0) for x in range(TILE_WIDTH)]
    if side == 'right':
        return [_texel(pixels, TILE_WIDTH - 1, y) for y in range(TILE_HEIGHT)]
    if side == 'left':
        return [_texel(pixels, 0, y) for y in range(TILE_HEIGHT)]
    raise ValueError('unknown tile edge')


def seam_cost(first: bytes, second: bytes, direction: str) -> int:
    """L1 distance across a seam; ``second`` is below or right of ``first``."""
    sides = {'below': ('bottom', 'top'), 'right': ('right', 'left')}[direction]
    return sum(_distance(a, b) for a, b in zip(edge(first, sides[0]), edge(second, sides[1])))


def row_layout_cost(payload: bytes, row_layout: str) -> int:
    """Vertical neighbour distance inside one tile under a row-layout reading."""
    pixels = texture_native.convert_row_layout(
        payload, row_layout, TEXTURE_FORMAT, TILE_WIDTH, TILE_HEIGHT)
    return sum(_distance(_texel(pixels, x, y), _texel(pixels, x, y + 1))
               for y in range(TILE_HEIGHT - 1) for x in range(TILE_WIDTH))


def layout_cost(tiles: list[bytes], columns: int, rows: int, order: str = TILE_ORDER):
    """Total seam distance and seam count of one arrangement hypothesis."""
    if len(tiles) != columns * rows or order not in ('column-major', 'row-major'):
        raise ValueError('invalid grid arrangement hypothesis')
    place = {}
    for ordinal, tile in enumerate(tiles):
        position = ((ordinal // rows, ordinal % rows) if order == 'column-major'
                    else (ordinal % columns, ordinal // columns))
        place[position] = tile
    total = seams = 0
    for (column, row), tile in place.items():
        if row + 1 < rows:
            total += seam_cost(tile, place[column, row + 1], 'below')
            seams += 1
        if column + 1 < columns:
            total += seam_cost(tile, place[column + 1, row], 'right')
            seams += 1
    return total, seams


def seam_report(tiles_by_id: dict[int, bytes], grid, order: str = TILE_ORDER,
                minimum_opaque: int = 4) -> dict:
    """Rank each claimed neighbour among every other tile of the block.

    A seam is ``decided`` when both facing edges hold at least
    ``minimum_opaque`` non-transparent texels; ``confirmed`` when the claimed
    neighbour is the single closest of all candidates, otherwise an exception.
    ``order`` exists so that rejected arrangements can be measured the same way.
    """
    _, _, first, columns, rows = grid
    if order not in ('column-major', 'row-major'):
        raise ValueError('invalid grid arrangement hypothesis')
    linear = {resource: tile_to_rgba(payload) for resource, payload in tiles_by_id.items()}
    below_step, right_step = (1, rows) if order == 'column-major' else (columns, 1)
    confirmed, undecided, exceptions = 0, 0, []
    for ordinal in range(columns * rows):
        resource = first + ordinal
        column, row = (tile_position(ordinal, columns, rows) if order == 'column-major'
                       else (ordinal % columns, ordinal // columns))
        for direction, present, neighbour, sides in (
                ('below', row + 1 < rows, resource + below_step, ('bottom', 'top')),
                ('right', column + 1 < columns, resource + right_step, ('right', 'left'))):
            if not present:
                continue
            opaque = [sum(1 for texel in edge(linear[r], side) if texel[3])
                      for r, side in zip((resource, neighbour), sides)]
            if min(opaque) < minimum_opaque:
                undecided += 1
                continue
            ranked = sorted((seam_cost(linear[resource], other, direction), candidate)
                            for candidate, other in linear.items() if candidate != resource)
            rank = [candidate for _, candidate in ranked].index(neighbour) + 1
            tied = sum(1 for cost, _ in ranked if cost == ranked[rank - 1][0])
            if rank == 1 and tied == 1:
                confirmed += 1
            else:
                exceptions.append({'resource': resource, 'direction': direction,
                                   'claimed_neighbour': neighbour, 'rank': rank,
                                   'closest': ranked[0][1]})
    return {'grid': grid[0], 'columns': columns, 'rows': rows, 'order': order,
            'confirmed': confirmed, 'undecided': undecided, 'exceptions': exceptions}


# --- catalog contract ---------------------------------------------------------

def verified_context(code, code_base, data, data_base, bank_raw) -> dict:
    """Pin the neighbouring descriptors and the loader the format comes from."""
    for address, size, digest in CONSUMERS:
        raw = h.data_slice(code, code_base, address, address + size)
        if hashlib.sha1(raw).hexdigest() != digest:
            raise ValueError(f'unreferenced grid loader changed: 0x{address:08X}')
    records, _ = texture_cpu_grids.verified_descriptors(code, code_base, data, data_base, bank_raw)
    before, after, sibling = (records[row[0]] for row in
                              (PRECEDING_GRID, FOLLOWING_GRID, SIBLING_GRID))
    shape = (TILE_WIDTH, TILE_HEIGHT, 0, 3)
    if (tuple(before[k] for k in ('width', 'height', 'format', 'size')) != shape
            or tuple(sibling[k] for k in ('width', 'height', 'format', 'size')) != shape
            or (after['width'], after['height']) != (TILE_WIDTH, TILE_HEIGHT)):
        raise ValueError('unreferenced grid neighbours changed format')
    first = before['source'] + PRECEDING_GRID[1] * PRECEDING_GRID[2]
    if first != RESOURCE_IDS[0] or after['source'] != RESOURCE_IDS[-1] + 1:
        raise ValueError('unreferenced grids no longer fill the gap between proven grids')
    cursor = first
    for grid in GRIDS:
        if grid[2] != cursor or grid[3] < 1 or grid[4] < 1:
            raise ValueError('unreferenced grids are not contiguous')
        cursor += grid[3] * grid[4]
    if cursor != after['source']:
        raise ValueError('unreferenced grids no longer fill the gap between proven grids')
    return {'preceding': before, 'following': after, 'sibling': sibling}


def contracts(context: dict, payloads: dict[int, bytes], excluded=()) -> dict[int, dict]:
    excluded, result = set(excluded), {}
    missing = [r for r in RESOURCE_IDS if r not in payloads]
    if missing:
        raise ValueError(f'unreferenced grid is missing runtime resource {missing[0]}')
    for resource in RESOURCE_IDS:
        if len(payloads[resource]) != TILE_BYTES:
            raise ValueError(f'unreferenced grid resource {resource} is not exactly {TILE_BYTES} bytes')
    for grid in GRIDS:
        name, _, first, columns, rows = grid
        resources = grid_resources(grid)
        tiles = [payloads[r] for r in resources]
        if decode_png(encode_png(tiles, columns, rows), columns, rows) != tiles:
            raise ValueError(f'unreferenced grid does not survive its source image: {name}')
        for ordinal, resource in enumerate(resources):
            if resource in excluded:
                continue
            column, row = tile_position(ordinal, columns, rows)
            result[resource] = {
                'format': TEXTURE_FORMAT, 'width': TILE_WIDTH, 'height': TILE_HEIGHT,
                'row_layout': ROW_LAYOUT, 'source_origin': SOURCE_ORIGIN, 'family': FAMILY,
                'consumer': {
                    'kind': 'unreferenced-grid', 'scope': SCOPE, 'grid': name,
                    'first_resource': first, 'columns': columns, 'rows': rows,
                    'column': column, 'row': row, 'tile_order': TILE_ORDER,
                    'preceding_descriptor': context['preceding'],
                    'following_descriptor': context['following'],
                    'sibling_descriptor': context['sibling'],
                    'native_loaders': {f'func_{a:08X}': d for a, _, d in CONSUMERS},
                    'pixel_offset': 0, 'tmem_origin': 0, 'dxt': 0}}
    return result


def load(root: Path, rom: bytes, entries, excluded_ids=()) -> dict[int, dict]:
    """Same entry point as the ``texture_cpu_*`` catalog modules."""
    _, layout = h.resolve_rom('us', root / 'roms/baserom.us.z64')
    if hashlib.sha1(rom).hexdigest() not in layout['normalized_sha1']:
        raise ValueError('unreferenced grid reference ROM changed')
    game = h.parse_game_archive(rom[layout['game_start']:layout['game_end']])
    bank = rzip_archive.parse_asset_banks(rom, layout['asset_table'])[texture_cpu_grids.BANK_INDEX]
    context = verified_context(game.code, layout['game_vram'], game.data,
                               layout['game_data_vram'], rom[bank.start:bank.end])
    payloads = {e.index: e.data for e in entries if e.index in RESOURCE_IDS}
    return contracts(context, payloads, excluded_ids)
