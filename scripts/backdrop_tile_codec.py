"""Bank-0D backdrop tile formats selected by the native tile draw `func_15110CFC`.

A mode-4 scene backdrop has five faces of 72 tile textures (six columns of
twelve). One byte per tile selects the entry of the two-row texel tables that
`func_15111AF4` copies from `D_800891EC..D_800891FC`: load-block increment and
shift, palette offset, palette length and render tile. Row 0 is an 8-bit
colour-indexed tile with 256 palette entries, row 1 a 4-bit tile with 16.
"""
from __future__ import annotations

import struct
import zlib

try:
    from scripts import rzip_bounded
except ModuleNotFoundError:
    import rzip_bounded

FORMAT = 'backdrop-tile-formats-native-v1'
FACES = 5
TILES_PER_FACE = 72      # 360 / 60 columns times 360 / 30 rows of one face
SIZE = FACES * TILES_PER_FACE
# Native table row -> source name. The names state the texel depth the row loads.
NAMES = ('ci8', 'ci4')
# Rows of D_800891EC (increment), D_800891F0 (shift), D_800891F4 (palette offset),
# D_800891F8 (palette length - 1) and D_800891FC (render tile), for documentation
# and for the texture cross-check.
NATIVE_ROWS = {'ci8': {'increment': 1, 'shift': 1, 'palette_offset': 0x800,
                       'palette_last': 0xFF, 'render_tile': 0},
               'ci4': {'increment': 4, 'shift': 2, 'palette_offset': 0x400,
                       'palette_last': 0x0F, 'render_tile': 1}}


def encode(record: dict) -> bytes:
    if (type(record) is not dict or set(record) != {'format', 'faces'}
            or record['format'] != FORMAT or type(record['faces']) is not list
            or len(record['faces']) != FACES):
        raise ValueError('backdrop requires exactly five faces')
    out = bytearray()
    for face in record['faces']:
        if type(face) is not list or len(face) != TILES_PER_FACE:
            raise ValueError('backdrop face requires exactly 72 tile formats')
        for name in face:
            if type(name) is not str or name not in NAMES:
                raise ValueError('backdrop tile format must be "ci8" or "ci4"')
            out.append(NAMES.index(name))
    return bytes(out)


def decode(data: bytes) -> dict:
    if len(data) != SIZE or any(value >= len(NAMES) for value in data):
        raise ValueError('backdrop is not 360 two-valued tile formats')
    record = {'format': FORMAT, 'faces': [
        [NAMES[value] for value in data[face * TILES_PER_FACE:(face + 1) * TILES_PER_FACE]]
        for face in range(FACES)]}
    if encode(record) != data:
        raise ValueError('backdrop does not round trip')
    return record


def compress(data: bytes) -> bytes:
    """Decoded-length word plus raw DEFLATE from the repository's own bounded encoder.

    No host zlib compressor is involved; `rzip_bounded` only uses zlib to check
    that its output decodes back to `data`.
    """
    if len(data) != SIZE:
        raise ValueError('backdrop requires exactly 360 tile formats')
    return rzip_bounded.encode_payload(bytes(data))


def unpack(blob: bytes) -> bytes:
    if len(blob) < 5:
        raise ValueError('truncated backdrop tile formats')
    if struct.unpack_from('>I', blob)[0] != SIZE:
        raise ValueError('invalid backdrop decoded size')
    decoder = zlib.decompressobj(wbits=-15)
    try:
        data = decoder.decompress(blob[4:], SIZE + 1)
    except zlib.error as error:
        raise ValueError('invalid backdrop compressed stream') from error
    if (len(data) != SIZE or not decoder.eof or decoder.unused_data
            or decoder.unconsumed_tail):
        raise ValueError('backdrop stream has an invalid extent')
    decode(data)
    return data


def texture_size(name: str) -> int:
    """Decoded bytes of one 64x32 tile texture of this format, palette included."""
    row = NATIVE_ROWS[name]
    return row['palette_offset'] + (row['palette_last'] + 1) * 2


def check_tile_textures(record: dict, face_bases: list[int], texture_sizes) -> None:
    """Fail unless every tile's flat texture has the size its format loads.

    `face_bases` are the five texture IDs of `D_800891BC[selection]`;
    `texture_sizes` maps a flat texture ID to its decoded byte count.
    """
    if len(face_bases) != FACES:
        raise ValueError('backdrop requires five face texture bases')
    for face, base in zip(record['faces'], face_bases):
        for index, name in enumerate(face):
            if texture_sizes(base + index) != texture_size(name):
                raise ValueError('backdrop tile format disagrees with its texture')
