"""Editable US bank-08 chapter tables, their nested directory and alignment."""
from __future__ import annotations

import hashlib
import json
from pathlib import Path
import struct

try:
    from scripts import asset_inputs, asset_directory_codec as index_codec
    from scripts import chapter_scenes_codec as codec, texture_build
    from scripts.model_character_alpha import checked_spans
except ModuleNotFoundError:
    import asset_inputs
    import asset_directory_codec as index_codec
    import chapter_scenes_codec as codec
    import texture_build
    from model_character_alpha import checked_spans

DIRECTORY = Path('chapter-scenes')
CHAPTERS = 9
OUTER_SIZE = 40
# Loader (bank, child and chapter directories), relocation, table consumers
# and both callers.
CODE_SPANS = ((0x1502AC88, 636, '24f02469c9605e212ed65a4c75b216d50ef8577e'),
              (0x1502B350, 344, 'd789fbbc29db59a4ea107ebe753587f3774b8d51'),
              (0x1502B4A8, 288, 'd1a82190ae64677a9404302b5a61653a5770a7dc'),
              (0x1502B6BC, 308, '91ed9cccb2168331f871d0b5b3597f9cfc8f558f'),
              (0x1509CF28, 300, 'a8207ef0c43e6eef8294d2876d8d10422ac279fc'),
              (0x1509D054, 56, '0e57d93a8331cbfc201ae936b0e2f0dce6da83df'),
              (0x1509D08C, 244, '4a2b3263b3bd83e26a6db627f507d4228da6bfd0'),
              (0x151DF574, 2500, 'fd42b32e4c1dd4362703bda90ace9696758ede83'),
              (0x151E30C4, 440, '885c81514fabd7cd7912c631b6d9a845e74b41d5'))


def verify_consumers(code, base):
    return checked_spans(code, base, CODE_SPANS)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def layout(streams: list[bytes], start: int, end: int) -> list[tuple[int, bytes]]:
    """Derive the nested directory and minimum eight-byte alignment.

    `start` and `end` bound the outer entry inside the bank object. Each stream
    follows the previous one after the fewest zero bytes that reach an
    eight-byte boundary, and the entry ends on one.
    """
    if not streams or start % 8:
        raise ValueError('chapter bank requires aligned streams')
    table = bytearray(8 * len(streams))
    spans, cursor = [], start + len(table)
    for index, stream in enumerate(streams):
        flags = 9 if index == len(streams) - 1 else 1
        struct.pack_into('>II', table, 8 * index, cursor - start, flags << 28 | len(stream))
        spans.append((cursor, stream))
        cursor += len(stream)
        padding = bytes(-cursor % 8)
        if padding:
            spans.append((cursor, padding))
            cursor += len(padding)
    if cursor != end:
        raise ValueError('chapter tables do not fill the reviewed bank entry')
    # The strict directory codec rejects overlapping or non-native records.
    index_codec.decode(bytes(table))
    return [(start, bytes(table))] + spans


def reviewed(backing: bytes, directory: dict) -> tuple[dict, dict]:
    if (directory['key'] != 'bank08' or directory['directory_size'] != OUTER_SIZE
            or len(backing) < OUTER_SIZE + 8 * CHAPTERS
            or sha(backing) != directory['original_sha256']):
        raise ValueError('chapter tables differ from the reviewed native bank')
    if struct.unpack_from('>II', backing) != (OUTER_SIZE, len(backing) - OUTER_SIZE):
        raise ValueError('chapter bank must contain one uncompressed child directory')
    for i in range(1, 5):
        if struct.unpack_from('>II', backing, 8 * i) != (len(backing), 0x80000000 if i == 4 else 0):
            raise ValueError('unexpected additional chapter bank storage')
    raw_index = backing[OUTER_SIZE:OUTER_SIZE + 8 * CHAPTERS]
    if struct.unpack_from('>I', raw_index)[0] != 8 * CHAPTERS:
        raise ValueError('chapter directory must contain nine records')
    chapters, entries, streams = [], [], []
    for i, row in enumerate(index_codec.decode(raw_index)['entries']):
        offset, size = OUTER_SIZE + row['relative_offset'], row['stored_size']
        if (row['flags'] != (9 if i == CHAPTERS - 1 else 1) or size < 5
                or offset + size > len(backing)):
            raise ValueError('invalid nested chapter table extent')
        original = backing[offset:offset + size]
        decoded = codec.unpack(original)
        source = codec.decode(decoded)
        if codec.compress(codec.encode(source)) != original:
            raise ValueError('chapter table does not reproduce original compression')
        chapters.append(source)
        streams.append(original)
        entries.append({'offset': offset, 'stored_size': size, 'decoded_size': len(decoded),
                        'scene_count': len(source['scenes']), 'sha256': sha(original)})
    spans = layout(streams, OUTER_SIZE, len(backing))
    if any(backing[offset:offset + len(data)] != data for offset, data in spans):
        raise ValueError('chapter directory or alignment contains unexplained data')
    manifest = {'schema_version': 1, 'format': codec.FORMAT,
                'rom_start': directory['rom_start'], 'rom_end': directory['rom_end'],
                'ranges': [[offset, offset + len(data)] for offset, data in spans],
                'sha256': sha(b''.join(data for _, data in spans)), 'entries': entries,
                'consumers': [{'start': a, 'size': s, 'sha1': h} for a, s, h in CODE_SPANS]}
    return manifest, {'format': codec.FORMAT, 'chapters': chapters}


def ensure_inputs(directory: Path, expected: dict, backing: bytes) -> None:
    manifest, source = reviewed(backing, expected)
    target = directory / DIRECTORY
    if not target.exists():
        texture_build.publish_inputs(target, {
            'manifest.json': (json.dumps(manifest, indent=2) + '\n').encode(),
            'chapters.json': (json.dumps(source, indent=2) + '\n').encode()})


def input_hashes(directory: Path, expected: dict, backing: bytes) -> dict:
    manifest, _ = reviewed(backing, expected)
    hashes = asset_inputs.manifest_hashes(directory / DIRECTORY, manifest,
                                          ('manifest.json', 'chapters.json'), 'chapter tables')
    return {(DIRECTORY / name).as_posix(): digest for name, digest in hashes.items()}


def encoded(directory: Path, expected: dict, backing: bytes) -> list[tuple[int, bytes]]:
    manifest, _ = reviewed(backing, expected)
    source = json.loads((directory / DIRECTORY / 'chapters.json').read_text())
    if (type(source) is not dict or set(source) != {'format', 'chapters'}
            or source['format'] != codec.FORMAT or type(source['chapters']) is not list
            or len(source['chapters']) != CHAPTERS):
        raise ValueError('chapter bank requires exactly nine chapter tables')
    streams = []
    for chapter, entry in zip(source['chapters'], manifest['entries']):
        decoded = codec.encode(chapter)
        fresh = codec.compress(decoded)
        if (len(chapter['scenes']) != entry['scene_count'] or len(decoded) != entry['decoded_size']
                or len(fresh) != entry['stored_size'] or sha(fresh) != entry['sha256']):
            raise ValueError('chapter tables no longer reproduce reviewed storage')
        streams.append(fresh)
    spans = layout(streams, OUTER_SIZE, expected['rom_end'] - expected['rom_start'])
    if ([[offset, offset + len(data)] for offset, data in spans] != manifest['ranges']
            or sha(b''.join(data for _, data in spans)) != manifest['sha256']):
        raise ValueError('chapter directory no longer reproduces reviewed storage')
    return spans
