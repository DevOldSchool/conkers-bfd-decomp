"""Editable US bank-12 actor sound tables; the outer directory stays separate."""
from __future__ import annotations

import hashlib
import json
from pathlib import Path

try:
    from scripts import asset_inputs, asset_directory_codec as index_codec
    from scripts import actor_sounds_codec as codec, texture_build
    from scripts.model_character_alpha import checked_spans
except ModuleNotFoundError:
    import asset_inputs
    import asset_directory_codec as index_codec
    import actor_sounds_codec as codec
    import texture_build
    from model_character_alpha import checked_spans

DIRECTORY = Path('actor-sounds')
ACTOR_TYPES = 187
# Loader, table load per scene actor type, slot lookup and slot resolver.
CODE_SPANS = ((0x1502AC88, 636, '24f02469c9605e212ed65a4c75b216d50ef8577e'),
              (0x1502B350, 344, 'd789fbbc29db59a4ea107ebe753587f3774b8d51'),
              (0x1502B7F0, 240, '8f37332e9c2598c7a996b8d1e0c5d9ea82f44cfd'),
              (0x15016850, 336, '8ed454041584dd8b9c65c43db0cdf30762ac880f'),
              (0x15084CB0, 80, 'e356399f82ef76bc3d231de19bb2789cc9c3d469'),
              (0x1506E46C, 400, '6637e33d19e55b3c8d728a19254d9189594d23d4'))
# func_8000F568, the variant picker, as a ROM file span of the main segment.
ROM_SPANS = ((0xF568, 336, '08f655d45f466ad4e1f687ab974888e134863bde'),)


def verify_consumers(code, base, rom):
    for start, size, digest in ROM_SPANS:
        if hashlib.sha1(rom[start:start + size]).hexdigest() != digest:
            raise ValueError(f'ROM actor sound consumer changed at 0x{start:X}')
    return checked_spans(code, base, CODE_SPANS)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def reviewed(backing: bytes, directory: dict) -> tuple[dict, dict]:
    size = 8 * ACTOR_TYPES
    if (directory['key'] != 'bank12' or directory['directory_size'] != size
            or len(backing) < size or sha(backing) != directory['original_sha256']):
        raise ValueError('actor sound tables differ from the reviewed native bank')
    tables, entries, cursor = {}, [], size
    for actor_type, row in enumerate(index_codec.decode(backing[:size])['entries']):
        if row['flags'] != (8 if actor_type == ACTOR_TYPES - 1 else 0):
            raise ValueError('actor sound tables must be uncompressed')
        if not row['stored_size']:
            continue
        offset = row['relative_offset']
        if row['stored_size'] != 4 * codec.SLOTS or offset != cursor:
            raise ValueError('actor sound table has an unreviewed extent')
        cursor = offset + row['stored_size']
        original = backing[offset:cursor]
        tables[str(actor_type)] = codec.decode(original)
        entries.append({'actor_type': actor_type, 'offset': offset,
                        'stored_size': row['stored_size'], 'sha256': sha(original)})
    if cursor != len(backing) or not entries:
        raise ValueError('actor sound bank has unexplained storage')
    manifest = {'schema_version': 1, 'format': codec.FORMAT,
                'rom_start': directory['rom_start'], 'rom_end': directory['rom_end'],
                'entries': entries,
                'code_consumers': [{'start': a, 'size': s, 'sha1': h} for a, s, h in CODE_SPANS],
                'rom_consumers': [{'start': a, 'size': s, 'sha1': h} for a, s, h in ROM_SPANS]}
    return manifest, {'format': codec.FORMAT, 'tables': tables}


def ensure_inputs(directory: Path, expected: dict, backing: bytes) -> None:
    manifest, source = reviewed(backing, expected)
    target = directory / DIRECTORY
    if not target.exists():
        texture_build.publish_inputs(target, {
            'manifest.json': (json.dumps(manifest, indent=2) + '\n').encode(),
            'sounds.json': (json.dumps(source, indent=2) + '\n').encode()})


def input_hashes(directory: Path, expected: dict, backing: bytes) -> dict:
    manifest, _ = reviewed(backing, expected)
    hashes = asset_inputs.manifest_hashes(directory / DIRECTORY, manifest,
                                          ('manifest.json', 'sounds.json'), 'actor sounds')
    return {(DIRECTORY / name).as_posix(): digest for name, digest in hashes.items()}


def encoded(directory: Path, expected: dict, backing: bytes) -> list[tuple[int, bytes]]:
    manifest, _ = reviewed(backing, expected)
    source = json.loads((directory / DIRECTORY / 'sounds.json').read_text())
    if (type(source) is not dict or set(source) != {'format', 'tables'}
            or source['format'] != codec.FORMAT or type(source['tables']) is not dict
            or set(source['tables']) != {str(entry['actor_type']) for entry in manifest['entries']}):
        raise ValueError('actor sound bank requires the reviewed actor types')
    spans = []
    for entry in manifest['entries']:
        fresh = codec.encode(source['tables'][str(entry['actor_type'])])
        if len(fresh) != entry['stored_size'] or sha(fresh) != entry['sha256']:
            raise ValueError('actor sounds no longer reproduce reviewed storage')
        spans.append((entry['offset'], fresh))
    return spans
