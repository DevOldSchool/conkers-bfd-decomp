"""Typed bank-17 index, S1 sequence table and the derived entry alignment.

Mirrors `mp3_layout.py`: every part is an existing bank-17 linker input
(`audio/bank17/index`, `audio/bank17/padding/<offset>`,
`audio/bank17/sequences/index`). Sound-bank records, samples, sequence
payloads and MP3 tables stay with their own families. The one to three bytes
between sequences (`audio/bank17/sequences/padding/<offset>`) are not zero in
the ROM; `audio_bank17_layout_build.gap_bytes` derives them from the typed
sequence before each gap (maintainer ruling of 2026-12-23).
"""
from __future__ import annotations

import hashlib
import json
from pathlib import Path
import struct

try:
    from scripts import asset_directory_codec as index_codec, asset_inputs, audio_consumers
    from scripts import sequence_table_codec as table_codec, texture_build
    from scripts.model_character_alpha import checked_spans
except ModuleNotFoundError:
    import asset_directory_codec as index_codec, asset_inputs, audio_consumers
    import sequence_table_codec as table_codec, texture_build
    from model_character_alpha import checked_spans

DIRECTORY = Path('layout')
INPUT_DIRECTORY = Path('build/assets/audio-bank17/us')
FORMAT = 'audio-bank17-layout-native-v1'
BANK = 0x17
ENTRIES = 7
SEQUENCE_ENTRY = 3
# GAME directory readers used for this bank (0x1502B020/B8E0/B9B4 from the
# main audio loader through its 0x8502xxxx aliases, 0x1502B5C8 for the MP3
# tables), each ending in the shared record walker 0x1502AC88.
CODE_SPANS = ((0x1502AC88, 636, '24f02469c9605e212ed65a4c75b216d50ef8577e'),
              (0x1502B020, 240, 'cf808816ca9e3df778eb77490c317e7eb4b57c02'),
              (0x1502B5C8, 244, '9c411ce6bf78e69583215fa8484bfd0f137edc72'),
              (0x1502B8E0, 212, '2aea02ea13f93c5c25772d23323e71f576b8e0de'),
              (0x1502B9B4, 284, 'accc93aa31acfbf75c5e1115f51de09fd9a22b48'))
# func_80008180 (entry loads, table copy), func_80008CE8 (sequence read),
# the matched bnkf.o holding alSeqFileNew and the compact-sequence decoder.
ROM_SPANS = (audio_consumers.AUDIO_LOADER, audio_consumers.SOUND_BANK[1],
             *audio_consumers.SEQUENCE[1:])


def verify_consumers(rom, code, base):
    audio_consumers.verify_spans(rom, ROM_SPANS, 'bank-17 layout')
    return checked_spans(code, base, CODE_SPANS)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def describe(rom: bytes, rom_start: int, rom_end: int) -> dict:
    """Read the reviewed ROM contract: index words, S1 table and payload hashes."""
    if rom_end - rom_start < 8 * ENTRIES or struct.unpack_from('>I', rom, rom_start)[0] != 8 * ENTRIES:
        raise ValueError('audio bank index must contain seven records')
    records = [list(struct.unpack_from('>II', rom, rom_start + 8 * i)) for i in range(ENTRIES)]
    offset, word = records[SEQUENCE_ENTRY]
    size = word & 0x0fffffff
    if word >> 28 or size < 12 or rom_start + offset + size > rom_end:
        raise ValueError('sequence entry must be raw storage inside the bank')
    start = rom_start + offset
    count = struct.unpack_from('>h', rom, start + 2)[0]
    if count < 1 or 4 + 8 * count > size:
        raise ValueError('sequence table exceeds its entry')
    sequences = []
    for index, (position, length) in enumerate(struct.iter_unpack('>II', rom[start + 4:start + 4 + 8 * count])):
        if position + length > size:
            raise ValueError('sequence exceeds its entry')
        payload = rom[start + position:start + position + length]
        sequences.append({'index': index, 'offset': position, 'length': length,
                          'sha256': sha(payload)})
    return {'schema_version': 1, 'profile': 'us', 'bank_index': BANK,
            'rom_start': rom_start, 'rom_end': rom_end, 'records': records,
            'sequence_table_sha256': sha(rom[start:start + 4 + 8 * count]),
            'sequences': sequences}


def entry_alignment(source: dict, rom_start: int, rom_end: int) -> list[tuple[int, int]]:
    """Minimal absolute eight-byte alignment between consecutive bank entries."""
    cursor, gaps = rom_start + 8 * len(source['entries']), []
    for entry in source['entries']:
        if not entry['stored_size']:
            raise ValueError('audio bank has an empty entry')
        gap = -cursor % 8
        if rom_start + entry['relative_offset'] != cursor + gap:
            raise ValueError('audio entry does not follow minimal eight-byte alignment')
        if gap:
            gaps.append((cursor - rom_start, gap))
        cursor += gap + entry['stored_size']
    if cursor != rom_end:
        raise ValueError('audio bank has unexplained trailing storage')
    return gaps


def reviewed(expected: dict) -> tuple[dict, dict]:
    if (expected['profile'] != 'us' or expected['bank_index'] != BANK
            or len(expected['records']) != ENTRIES):
        raise ValueError('unsupported audio bank layout')
    table = b''.join(struct.pack('>II', *record) for record in expected['records'])
    index = index_codec.decode(table)
    flags = [entry['flags'] for entry in index['entries']]
    if flags != [1, 0, 0, 0, 0, 0, 8]:
        raise ValueError('audio bank index has unreviewed flags')
    parts = [{'name': 'index', 'offset': 0, 'size': len(table)}]
    parts.extend({'name': f'padding/{offset:08X}', 'offset': offset, 'size': size}
                 for offset, size in entry_alignment(index, expected['rom_start'], expected['rom_end']))
    entry = index['entries'][SEQUENCE_ENTRY]
    base = entry['relative_offset']
    sequences = {'format': table_codec.FORMAT, 'revision': table_codec.REVISION,
                 'sequences': [{'offset': row['offset'], 'length': row['length']}
                               for row in expected['sequences']]}
    raw_table = table_codec.encode(sequences)
    if (sha(raw_table) != expected['sequence_table_sha256']
            or table_codec.entry_size(sequences) != entry['stored_size']
            or [row['index'] for row in expected['sequences']] != list(range(len(expected['sequences'])))):
        raise ValueError('sequence table does not describe the reviewed entry')
    parts.append({'name': 'sequences/index', 'offset': base, 'size': len(raw_table)})
    manifest = {'schema_version': 1, 'format': FORMAT,
                'rom_start': expected['rom_start'], 'rom_end': expected['rom_end'],
                'parts': parts,
                'code_consumers': [{'start': a, 'size': n, 'sha1': h} for a, n, h in CODE_SPANS],
                'rom_consumers': [{'start': a, 'size': n, 'sha1': h} for a, n, h in ROM_SPANS]}
    return manifest, {'index.json': index, 'sequence-table.json': sequences}


def input_files(expected: dict) -> dict:
    manifest, sources = reviewed(expected)
    files = {'manifest.json': (json.dumps(manifest, indent=2) + '\n').encode()}
    files.update({name: (json.dumps(source, indent=2) + '\n').encode()
                  for name, source in sources.items()})
    return files


def ensure_inputs(directory: Path, expected: dict) -> None:
    if not (directory / DIRECTORY).exists():
        texture_build.publish_inputs(directory / DIRECTORY, input_files(expected))


def input_hashes(directory: Path, expected: dict) -> dict:
    manifest, sources = reviewed(expected)
    hashes = asset_inputs.manifest_hashes(directory / DIRECTORY, manifest,
                                          ('manifest.json', *sources), 'audio bank layout')
    return {(DIRECTORY / name).as_posix(): value for name, value in hashes.items()}


def encoded(directory: Path, expected: dict) -> list[tuple[dict, bytes]]:
    """Encode every part from the two typed tables; alignment is derived."""
    manifest, _ = reviewed(expected)
    index = json.loads((directory / DIRECTORY / 'index.json').read_text())
    sequences = json.loads((directory / DIRECTORY / 'sequence-table.json').read_text())
    table = index_codec.encode(index)
    raw_table = table_codec.encode(sequences)
    if (table != b''.join(struct.pack('>II', *record) for record in expected['records'])
            or sha(raw_table) != expected['sequence_table_sha256']):
        raise ValueError('audio bank layout no longer reconstructs the reviewed tables')
    result = []
    for part in manifest['parts']:
        if part['name'] == 'index':
            data = table
        elif part['name'] == 'sequences/index':
            data = raw_table
        else:
            data = bytes(part['size'])
        if len(data) != part['size']:
            raise ValueError('audio bank layout part has an unexpected size')
        result.append((part, data))
    return result


def recover(directory: Path, expected: dict, recovery_root: Path) -> dict:
    backup = asset_inputs.recover_directory(directory / DIRECTORY, recovery_root,
                                           'us-layout-', input_files(expected))
    return {'input_directory': str(directory / DIRECTORY), 'backup_directory': backup}
