"""Separately editable bank-0F animation-program entries composed into the bank.

Mirrors ``collision_control_inputs``: a child directory of the animation
control inputs holds a checked manifest and typed controls.  The parent
family, the collision subset and their editable sources are left unchanged.
"""
from __future__ import annotations

import hashlib
import json
from pathlib import Path
import struct

try:
    from scripts import (asset_inputs, animation_program_codec as codec, collision_control_inputs,
                         rzip_archive, rzip_bounded, texture_build)
    from scripts.model_character_alpha import checked_spans
except ModuleNotFoundError:
    import asset_inputs, animation_program_codec as codec, collision_control_inputs
    import rzip_archive, rzip_bounded, texture_build
    from model_character_alpha import checked_spans

DIRECTORY = Path('animation-programs')
# Record-granular program fill; some entries also hold sentinel-delimited event
# streams no route points at, or a present, empty behavior map (see FACTS).
# 'zero_event_record' marks the two identical entries whose unreferenced stream
# holds all-zero records (time 0.0, id 0, parameter 0: no callback natively).
# Entries 0 and 128 also expose collision byte +33 as 'unconsumed_33' (no
# native load, maintainer ruling 2026-12-20) and two route event pointers that
# name a record inside their stream ('event_record').
# Entry 21 holds one action record that its header does not link; no code was
# found that reads it.  The identical entries 40 and 119 hold one behavior
# program that no map record names; no code was found that reaches it.  Both
# facts rest on the maintainer ruling of 2026-12-24.
ENTRIES = (0, 5, 8, 10, 15, 16, 18, 21, 22, 32, 33, 36, 37, 40, 41, 43, 48, 52, 54, 56, 58, 60, 68, 70,
           71, 74, 75, 76, 79, 80, 81, 83, 87, 88, 90, 91, 94, 96, 105, 109, 113, 119, 121, 123,
           128, 131, 140, 142, 146, 147, 149, 154, 155, 165)
# Reviewed native facts beyond record fill.  An entry must show exactly the
# facts listed here (none when absent), so an edit or a ROM difference cannot
# silently move an entry into a less constrained class.  The codec refuses an
# unlinked action table and an unreferenced program unless the entry lists it.
FACTS = {
    0: ('interior_event_record', 'unconsumed_collision_byte', 'unreferenced_event_stream', 'zero_event_record'),
    16: ('unreferenced_event_stream',),
    21: ('unlinked_action_table',),
    36: ('empty_behavior_map',),
    40: ('unreferenced_program',),
    48: ('empty_behavior_map',),
    52: ('unreferenced_event_stream',),
    56: ('unreferenced_event_stream',),
    58: ('unreferenced_event_stream',),
    75: ('unreferenced_event_stream',),
    81: ('unreferenced_event_stream',),
    83: ('unreferenced_event_stream', 'zero_event_record'),
    88: ('unreferenced_event_stream',),
    96: ('unreferenced_event_stream',),
    119: ('unreferenced_program',),
    128: ('interior_event_record', 'unconsumed_collision_byte', 'unreferenced_event_stream', 'zero_event_record'),
    165: ('unreferenced_event_stream', 'zero_event_record'),
}
# Written to the manifest, so the editable inputs say what the evidence record says.
NOTES = {21: 'the header does not link the action record; no code was found that reads it',
         40: 'no map record names the second program of its region; no code was found that reaches it',
         119: 'no map record names the second program of its region; no code was found that reaches it'}
# Consumers not already guarded by the parent and collision families: the two
# remaining functions that receive a collision record pointer.
CODE_SPANS = ((0x1505C1E4, 1524, '6c1a611855d77324c703fd0a9d47932094e18333'),
              (0x1505D024, 416, '85eed7d2c7be1c6e9941c600ad732353fb8dbd5a'))
# func_1507BC14 dispatches behavior opcodes through D_80086730.  Slot 0 is the
# empty function and slot 8 the unconditional program jump func_15075DE8, both
# guarded by the parent family; the slots tie those functions to the opcodes.
DISPATCH_TABLE = 0x80086730
DISPATCH_SLOTS = ((0, 0x1507735C), (8, 0x15075DE8))


def verify_consumers(code, base):
    return checked_spans(code, base, CODE_SPANS)


def verify_dispatch(data, base):
    """Check the behavior opcode table slots the evidence record relies on."""
    for slot, handler in DISPATCH_SLOTS:
        offset = DISPATCH_TABLE - base + slot * 4
        if offset < 0 or offset + 4 > len(data) or struct.unpack_from('>I', data, offset)[0] != handler:
            raise ValueError(f'behavior opcode {slot} handler evidence changed')
    return [{'opcode': slot, 'handler': f'0x{handler:08X}'} for slot, handler in DISPATCH_SLOTS]


def compress(data):
    """Fresh native stream: decoded length plus the reviewed bounded DEFLATE profile."""
    return rzip_bounded.encode_payload(data)


def facts(record):
    """Names of the reviewed native facts a valid record actually shows."""
    found = set()
    if {route['event'] for route in record['routes']} - {None} != set(range(len(record['events']))):
        found.add('unreferenced_event_stream')
    if record['behaviors'] == []:
        found.add('empty_behavior_map')
    if any('event_record' in route for route in record['routes']):
        found.add('interior_event_record')
    if any('unconsumed_33' in collision for collision in record['collisions']):
        found.add('unconsumed_collision_byte')
    if any(not event['frame'] and not event['opcode'] and not event['argument']
           for stream in record['events'] for event in stream):
        found.add('zero_event_record')
    if codec.UNLINKED_ACTION_TABLE in record:
        found.add('unlinked_action_table')
    if {binding['program'] for binding in record['behaviors'] or ()} != set(range(len(record['programs']))):
        found.add('unreferenced_program')
    return tuple(sorted(found))


def checked_record(index, record):
    """Validate one editable record against its reviewed facts; return its bytes."""
    reviewed_facts = FACTS.get(index, ())
    data = codec.encode(record, reviewed_facts)
    if facts(record) != tuple(sorted(reviewed_facts)):
        raise ValueError('animation program facts differ from the reviewed entry')
    return data


def reviewed(backing, parent):
    if (parent['bank'] != 15 or len(backing) < 8
            or hashlib.sha256(backing).hexdigest() != parent['original_sha256']):
        raise ValueError('animation programs differ from the reviewed bank')
    entries = ENTRIES
    if (list(entries) != sorted(set(entries)) or set(entries) & set(collision_control_inputs.ENTRIES)
            or not set(FACTS) <= set(entries)):
        raise ValueError('animation program entry sets overlap')
    table_size = struct.unpack_from('>I', backing)[0]
    if table_size % 8 or table_size > len(backing) or table_size < (max(entries) + 1) * 8:
        raise ValueError('invalid animation program directory')
    rows, records, previous_end = [], {}, table_size
    for index in entries:
        offset, word = struct.unpack_from('>II', backing, index * 8)
        size, flags = word & 0xfffffff, word >> 28
        if flags not in (1, 9) or offset < previous_end or size < 5 or offset + size > len(backing):
            raise ValueError('invalid animation program extent')
        previous_end = offset + size
        # Existing credited entries must remain disjoint from the new family.
        start, end = parent['rom_start'] + offset, parent['rom_start'] + previous_end
        if any(start < b and a < end for a, b in parent['rom_ranges']):
            raise ValueError('animation program overlaps an existing reconstructed entry')
        original = backing[offset:previous_end]
        chunk = rzip_archive.decode_rzip_chunk(original)
        record = codec.decode(chunk.data, FACTS.get(index, ()))
        if chunk.consumed != size or compress(checked_record(index, record)) != original:
            raise ValueError('animation program does not reproduce original compression')
        records[str(index)] = record
        rows.append({'entry': index, 'offset': offset, 'stored_size': size,
                     'decoded_size': len(chunk.data),
                     'sha256': hashlib.sha256(original).hexdigest()})
    manifest = {'schema_version': 1, 'format': codec.FORMAT, 'encoder': rzip_bounded.ENCODER,
                'rom_start': parent['rom_start'], 'rom_end': parent['rom_end'],
                'entries': rows, 'consumers': [{'start': a, 'size': n, 'sha1': h} for a, n, h in CODE_SPANS],
                'dispatch': [{'table': DISPATCH_TABLE, 'opcode': slot, 'handler': handler} for slot, handler in DISPATCH_SLOTS],
                'notes': {str(index): NOTES[index] for index in entries if index in NOTES}}
    return manifest, records


def input_files(backing, expected):
    manifest, records = reviewed(backing, expected)
    return {'manifest.json': (json.dumps(manifest, indent=2) + '\n').encode(),
            'controls.json': (json.dumps(records, indent=2, allow_nan=False) + '\n').encode()}


def ensure_inputs(directory, expected, backing):
    target = directory / DIRECTORY
    if not target.exists():
        texture_build.publish_inputs(target, input_files(backing, expected))


def input_hashes(directory, expected, backing):
    manifest, _ = reviewed(backing, expected)
    hashes = asset_inputs.manifest_hashes(directory / DIRECTORY, manifest,
                                          ('manifest.json', 'controls.json'), 'animation programs')
    return {(DIRECTORY / name).as_posix(): value for name, value in hashes.items()}


def encode_sources(manifest, records):
    """Rebuild stored streams from the editable sources alone."""
    if (type(manifest) is not dict or manifest.get('format') != codec.FORMAT
            or manifest.get('encoder') != rzip_bounded.ENCODER or type(records) is not dict
            or set(records) != {str(row['entry']) for row in manifest['entries']}
            or [row['entry'] for row in manifest['entries']] != list(ENTRIES)):
        raise ValueError('animation program entry set changed')
    spans = []
    for row in manifest['entries']:
        index = row['entry']
        decoded = checked_record(index, records[str(index)])
        fresh = compress(decoded)
        if (len(decoded) != row['decoded_size'] or len(fresh) != row['stored_size']
                or hashlib.sha256(fresh).hexdigest() != row['sha256']):
            raise ValueError('animation programs no longer reconstruct original storage')
        spans.append((row['offset'], fresh))
    return spans


def encoded(directory, expected, backing):
    manifest, _ = reviewed(backing, expected)
    records = json.loads((directory / DIRECTORY / 'controls.json').read_text())
    return encode_sources(manifest, records)
