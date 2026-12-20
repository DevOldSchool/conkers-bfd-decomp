"""Native L-command fields and the unconsumed delimiter; the unread subtype byte stays opaque.

Offset 1 (``unconsumed_delimiter``, ':' in every US record) is never loaded by
func_15080228; the transport ends a record at its first zero, so the field is
any nonzero byte. It is exposed as a named field under the maintainer ruling
of 2026-12-20 (docs/evidence/data-layout/us_mp3_cue_fields.md). Offset 2 is
never emitted.
"""
FORMAT = 'conker-mp3-l-command-fields-v2'
KEYS = {'format', 'action', 'duration_numerator', 'unconsumed_delimiter'}


def encode(record):
    if (type(record) is not dict or set(record) != KEYS
            or record['format'] != FORMAT or type(record['action']) is not int
            or not 0 <= record['action'] <= 254
            or type(record['duration_numerator']) is not int
            or not 0 <= record['duration_numerator'] < 1 << 28
            or type(record['unconsumed_delimiter']) is not int
            or not 1 <= record['unconsumed_delimiter'] <= 255):
        raise ValueError('invalid native MP3 L-command fields')
    duration = record['duration_numerator']
    encoded = bytes(0x80 | ((duration >> shift) & 0x7F) for shift in (21, 14, 7, 0))
    return [(0, bytes([ord('L'), record['unconsumed_delimiter']])),
            (3, bytes([record['action'] + 1]) + encoded + b'\0')]


def decode(data):
    if (len(data) != 9 or data[0] != ord('L') or data[-1] != 0
            or not all(data[1:8]) or not all(byte & 0x80 for byte in data[4:8])):
        raise ValueError('unsupported native MP3 L-command encoding')
    duration = 0
    for byte in data[4:8]:
        duration = (duration << 7) | (byte & 0x7F)
    record = {'format': FORMAT, 'action': data[3] - 1, 'duration_numerator': duration,
              'unconsumed_delimiter': data[1]}
    for offset, payload in encode(record):
        if data[offset:offset + len(payload)] != payload:
            raise ValueError('L-command does not reconstruct consumed fields')
    return record
