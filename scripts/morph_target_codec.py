"""Bank-18 vertex morph target blended by the native `func_1509093C`.

Each ten-byte record holds three signed halfword coordinates, which the
function reads and interpolates into the live vertices of model `[9, 0xB9]`,
and four more bytes that it never reads from this asset.

What is known about those four bytes: the base copy that the same function
builds from the model has this record layout with the vertex colour in the
same place, and in all 232 records they equal the model's vertex colours in
order.  Their purpose in this asset is unknown.  They are the named field
``unconsumed_color`` (maintainer ruling of 2026-12-23,
docs/evidence/data-layout/us_unreconstructed_storage.md).
"""
from __future__ import annotations

import struct
import zlib

FORMAT = 'vertex-morph-target-native-v1'
STRIDE = 10
MAX_VERTICES = 255  # the native vertex count is stored in one unsigned byte


def encode(record: dict) -> bytes:
    if (type(record) is not dict or set(record) != {'format', 'vertices'}
            or record['format'] != FORMAT or type(record['vertices']) is not list
            or not 1 <= len(record['vertices']) <= MAX_VERTICES):
        raise ValueError('morph target requires 1 through 255 vertices')
    out = bytearray()
    for vertex in record['vertices']:
        if type(vertex) is not dict or set(vertex) != {'position', 'unconsumed_color'}:
            raise ValueError('morph vertex requires a position and an unconsumed colour')
        position, color = vertex['position'], vertex['unconsumed_color']
        if (type(position) is not list or len(position) != 3
                or any(type(v) is not int or not -0x8000 <= v <= 0x7FFF for v in position)):
            raise ValueError('morph position requires three signed 16-bit coordinates')
        if (type(color) is not list or len(color) != 4
                or any(type(v) is not int or not 0 <= v <= 0xFF for v in color)):
            raise ValueError('morph colour requires four unsigned bytes')
        out.extend(struct.pack('>3h4B', *position, *color))
    return bytes(out)


def decode(data: bytes) -> dict:
    if not data or len(data) % STRIDE or len(data) > MAX_VERTICES * STRIDE:
        raise ValueError('morph target is not a bounded array of ten-byte vertices')
    record = {'format': FORMAT, 'vertices': [
        {'position': list(row[:3]), 'unconsumed_color': list(row[3:])}
        for row in struct.iter_unpack('>3h4B', data)]}
    if encode(record) != data:
        raise ValueError('morph target does not round trip')
    return record


def compress(data: bytes) -> bytes:
    compressor = zlib.compressobj(level=6, wbits=-15)
    return struct.pack('>I', len(data)) + compressor.compress(data) + compressor.flush()


def unpack(blob: bytes) -> bytes:
    if len(blob) < 5:
        raise ValueError('truncated morph target')
    size = struct.unpack_from('>I', blob)[0]
    if not STRIDE <= size <= MAX_VERTICES * STRIDE or size % STRIDE:
        raise ValueError('invalid morph target decoded size')
    decoder = zlib.decompressobj(wbits=-15)
    try:
        data = decoder.decompress(blob[4:], size + 1)
    except zlib.error as error:
        raise ValueError('invalid morph target compressed stream') from error
    if (len(data) != size or not decoder.eof or decoder.unused_data
            or decoder.unconsumed_tail):
        raise ValueError('morph target stream has an invalid extent')
    decode(data)
    return data


def model_colors(model: bytes) -> list[list[int]]:
    """Vertex colours of a decoded bank-09 model, counted as `func_1509093C` counts them.

    `func_1502FE10` returns the vertex array at header offset 0x18 and the
    first child pointer; the consumer derives the count from their distance.
    """
    if len(model) < 0x18:
        raise ValueError('truncated model header')
    first_child = struct.unpack_from('>I', model)[0]
    if first_child < 0x18 or (first_child - 0x18) % 16 or first_child > len(model):
        raise ValueError('model vertex array has an invalid extent')
    count = ((first_child - 0x18) >> 4) & 0xFF
    return [list(model[0x24 + index * 16:0x28 + index * 16]) for index in range(count)]


def check_model_binding(record: dict, model: bytes) -> int:
    """Number of vertices; fails unless every unconsumed colour equals the model's vertex colour."""
    colors = model_colors(model)
    if len(colors) != len(record['vertices']):
        raise ValueError('morph target and model vertex counts differ')
    if any(vertex['unconsumed_color'] != color for vertex, color in zip(record['vertices'], colors)):
        raise ValueError('morph target colours differ from the model vertices')
    return len(colors)
