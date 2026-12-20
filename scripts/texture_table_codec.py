"""Raw block 1D: the flat-texture ID table read by the native menu picture draw.

`func_151EEBE8` loads the whole block, divides its byte size by two and indexes
it with an unsigned halfword read. The value becomes the `resource` word of the
sprite descriptor at `D_8009013C`; zero draws nothing.
"""
from __future__ import annotations

import struct

FORMAT = 'texture-id-table-native-v1'
MAX_ENTRIES = 0x0FFFFFFF // 2


def encode(record: dict) -> bytes:
    if (type(record) is not dict or set(record) != {'format', 'texture_ids'}
            or record['format'] != FORMAT or type(record['texture_ids']) is not list
            or not 1 <= len(record['texture_ids']) <= MAX_ENTRIES):
        raise ValueError('texture table requires a nonempty list of flat texture IDs')
    out = bytearray()
    for value in record['texture_ids']:
        # None is the native "no picture" slot (stored zero); zero itself is not
        # a second spelling of it.
        if value is None:
            value = 0
        elif type(value) is not int or not 1 <= value <= 0xFFFF:
            raise ValueError('texture ID must be null or an unsigned 16-bit nonzero integer')
        out.extend(struct.pack('>H', value))
    return bytes(out)


def decode(data: bytes) -> dict:
    if not data or len(data) % 2:
        raise ValueError('texture table is not a nonempty array of halfwords')
    record = {'format': FORMAT, 'texture_ids': [
        value or None for (value,) in struct.iter_unpack('>H', data)]}
    if encode(record) != data:
        raise ValueError('texture table does not round trip')
    return record
