"""Bank-17 S1 sequence descriptor table.

The table is libultra's ALSeqFile header: an s16 revision ('S1',
AL_SEQBANK_VERSION), an s16 sequence count and one {offset, length} pair per
sequence. func_80008180 sizes its copy as `count * 8 + 4`, alSeqFileNew adds
the entry base to every offset and func_80008CE8 reads `length` bytes from
that address.

Sequences are stored at four-byte boundaries. The one to three bytes after a
sequence whose length is not a multiple of four are not read by the game and
are not zero in the US ROM; this codec neither stores nor derives them. They
keep their raw `audio/bank17/sequences/padding/<offset>` extraction path.
"""
from __future__ import annotations

import struct

FORMAT = 'conker-sequence-table-v1'
REVISION = 'S1'
MAX_SEQUENCES = 32767


def integer(value, high, role):
    if type(value) is not int or not 0 <= value <= high:
        raise ValueError(f'{role} is outside its native range')
    return value


def encode(source: dict) -> bytes:
    if (type(source) is not dict or set(source) != {'format', 'revision', 'sequences'}
            or source['format'] != FORMAT or source['revision'] != REVISION
            or type(source['sequences']) is not list
            or not 1 <= len(source['sequences']) <= MAX_SEQUENCES):
        raise ValueError('invalid sequence table source')
    rows = source['sequences']
    out = bytearray(REVISION.encode('ascii') + struct.pack('>h', len(rows)))
    cursor = 4 + 8 * len(rows)
    for row in rows:
        if type(row) is not dict or set(row) != {'offset', 'length'}:
            raise ValueError('invalid sequence descriptor')
        offset = integer(row['offset'], 0xFFFFFFFF, 'sequence offset')
        # func_80008180 keeps each length in the 16-bit array D_8003C910.
        length = integer(row['length'], 0xFFFF, 'sequence length')
        # Sequences are contiguous apart from minimum four-byte alignment.
        if offset != cursor or not length:
            raise ValueError('sequence does not follow minimal four-byte alignment')
        cursor = offset + length + (-(offset + length) % 4)
        out.extend(struct.pack('>Ii', offset, length))
    return bytes(out)


def decode(data: bytes) -> dict:
    if len(data) < 12 or data[:2] != REVISION.encode('ascii'):
        raise ValueError('sequence table is not an S1 descriptor table')
    count = struct.unpack_from('>h', data, 2)[0]
    if count < 1 or len(data) != 4 + 8 * count:
        raise ValueError('sequence table extent disagrees with its count')
    source = {'format': FORMAT, 'revision': REVISION, 'sequences': [
        {'offset': offset, 'length': length}
        for offset, length in struct.iter_unpack('>II', data[4:])]}
    if encode(source) != data:
        raise ValueError('sequence table does not round trip')
    return source


def entry_size(source: dict) -> int:
    """Stored size of the whole sequence entry, final alignment included."""
    last = source['sequences'][-1]
    end = last['offset'] + last['length']
    return end + (-end % 4)
