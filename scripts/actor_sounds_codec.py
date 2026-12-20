"""Bank-12 per-actor-type sound slots resolved by func_1506E46C.

A sound request whose low 15 bits are 2000 or more selects slot
`request - 2000` of the table loaded for the actor's type. The slot word is

    bits 31..24  chance        compared with a random byte; the sound plays
                               when chance >= random (only tested when the
                               upper halfword is nonzero). This is the slot's
                               default: a request word with any of bits
                               0xFF200000 set supplies its own top byte
                               instead (0x1506E540..0x1506E578)
    bits 20..16  variant_count nonzero: func_8000F568 picks one of this many
                               consecutive sounds starting at first_sound
    bits 14..0   first_sound   sound number

A zero word is an absent slot (the resolver returns 0). Bits 23..21 and 15
are zero in all reviewed tables and are rejected rather than carried.
"""
from __future__ import annotations

import struct

FORMAT = 'actor-sound-slots-native-v1'
SLOT_BASE = 2000
SLOTS = 24
FIELDS = ('chance', 'variant_count', 'first_sound')


def integer(value, high, role):
    if type(value) is not int or not 0 <= value <= high:
        raise ValueError(f'{role} is outside its native range')
    return value


def encode(source: dict) -> bytes:
    if (type(source) is not dict or set(source) != {'format', 'slots'}
            or source['format'] != FORMAT or type(source['slots']) is not list
            or len(source['slots']) != SLOTS):
        raise ValueError('actor sound table requires exactly 24 slots')
    words = []
    for slot in source['slots']:
        if slot is None:
            words.append(0)
            continue
        if type(slot) is not dict or set(slot) != set(FIELDS):
            raise ValueError('actor sound slot requires chance, variant count and sound')
        word = (integer(slot['chance'], 255, 'sound chance') << 24
                | integer(slot['variant_count'], 31, 'sound variant count') << 16
                | integer(slot['first_sound'], 0x7FFF, 'sound number'))
        if not word:
            raise ValueError('an absent actor sound slot must be null')
        words.append(word)
    return struct.pack(f'>{SLOTS}I', *words)


def decode(data: bytes) -> dict:
    if len(data) != 4 * SLOTS:
        raise ValueError('actor sound table is not 24 four-byte slots')
    slots = []
    for word, in struct.iter_unpack('>I', data):
        if word & 0x00E08000:
            raise ValueError('actor sound slot sets an unreviewed bit')
        slots.append({'chance': word >> 24, 'variant_count': word >> 16 & 31,
                      'first_sound': word & 0x7FFF} if word else None)
    source = {'format': FORMAT, 'slots': slots}
    if encode(source) != data:
        raise ValueError('actor sound table does not round trip')
    return source
