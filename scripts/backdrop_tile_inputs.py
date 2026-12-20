"""Editable bank-0D backdrop tile formats composed into the bank-0D linker object."""
from __future__ import annotations

import hashlib
import json
from pathlib import Path
import struct

try:
    from scripts import asset_inputs, backdrop_tile_codec as codec, texture_build
    from scripts.model_character_alpha import checked_spans
except ModuleNotFoundError:
    import asset_inputs
    import backdrop_tile_codec as codec
    import texture_build
    from model_character_alpha import checked_spans

DIRECTORY = Path('backdrop-tiles')
SETS = 7
# func_15000AD0, func_1511172C (loaders), func_15110CFC (tile draw),
# func_15111AF4 (face loop and table copy), func_1502B7F0, func_1502B350, func_1502AC88.
CODE_SPANS = ((0x15000AD0, 2448, 'db3541668e93174079730bedd448192d4399922e'),
              (0x1511172C, 300, 'b2e93c0fb4b589feb565a7fdd994dd78dabfe57e'),
              (0x15110CFC, 2608, 'f3d22f64b51dfd1af115da76d4eb67b9980952f2'),
              (0x15111AF4, 2604, 'cffa240084a658ffeee1215fd6498746e5bd0b22'),
              (0x1502B7F0, 240, '8f37332e9c2598c7a996b8d1e0c5d9ea82f44cfd'),
              (0x1502B350, 344, 'd789fbbc29db59a4ea107ebe753587f3774b8d51'),
              (0x1502AC88, 636, '24f02469c9605e212ed65a4c75b216d50ef8577e'))
# D_800891BC: seven pointers to five face texture bases each (and the bases);
# D_800891EC..D_800891FF: the two-row texel tables indexed by the stored byte.
DATA_SPANS = ((0x80089130, 140, 'c6d5a892863c0ffc4e1ebeaa70b13c573be8438d'),
              (0x800891BC, 28, '96b64589f6f4d3a019e26d1f78e05bdb7c3f3f22'),
              (0x800891EC, 20, '766533740743bab738917ba067427a19a6ebcd4b'))
FACE_BASE_POINTERS = 0x800891BC


def verify_consumers(code, code_base, data, data_base):
    return {'code': checked_spans(code, code_base, CODE_SPANS),
            'data': checked_spans(data, data_base, DATA_SPANS)}


def face_bases(data: bytes, data_base: int) -> list[list[int]]:
    """The five flat texture bases of each backdrop set, from the native tables."""
    result = []
    for pointer in struct.unpack_from(f'>{SETS}I', data, FACE_BASE_POINTERS - data_base):
        offset = pointer - data_base
        if not 0 <= offset <= len(data) - 20:
            raise ValueError('backdrop face table pointer is outside game data')
        result.append(list(struct.unpack_from('>5i', data, offset)))
    return result


def sha(data):
    return hashlib.sha256(data).hexdigest()


def reviewed(backing: bytes, directory: dict) -> tuple[dict, dict]:
    if (directory['key'] != 'bank0D' or directory['directory_size'] != SETS * 8
            or len(backing) < SETS * 8 or struct.unpack_from('>I', backing)[0] != SETS * 8
            or sha(backing) != directory['original_sha256']):
        raise ValueError('backdrop tiles differ from the reviewed native bank')
    sets, entries = [], []
    previous_end = SETS * 8
    for index in range(SETS):
        offset, word = struct.unpack_from('>2I', backing, index * 8)
        size, flags = word & 0x0fffffff, word >> 28
        if (flags != (9 if index == SETS - 1 else 1) or offset < previous_end
                or size < 5 or offset + size > len(backing)):
            raise ValueError('invalid native backdrop stream extent or flags')
        previous_end = offset + size
        original = backing[offset:previous_end]
        source = codec.decode(codec.unpack(original))
        if codec.compress(codec.encode(source)) != original:
            raise ValueError('backdrop tiles do not reproduce original compression')
        sets.append(source)
        entries.append({'offset': offset, 'stored_size': size, 'sha256': sha(original)})
    expected = {'schema_version': 1, 'format': codec.FORMAT,
                'rom_start': directory['rom_start'], 'rom_end': directory['rom_end'],
                'entries': entries,
                'consumers': [{'start': start, 'size': size, 'sha1': digest}
                              for start, size, digest in CODE_SPANS]}
    return expected, {'format': codec.FORMAT, 'sets': sets}


def ensure_inputs(directory: Path, expected: dict, backing: bytes) -> None:
    manifest, source = reviewed(backing, expected)
    target = directory / DIRECTORY
    if not target.exists():
        texture_build.publish_inputs(target, {
            'manifest.json': (json.dumps(manifest, indent=2) + '\n').encode(),
            'backdrops.json': (json.dumps(source, indent=1) + '\n').encode()})


def input_hashes(directory: Path, expected: dict, backing: bytes) -> dict:
    manifest, _ = reviewed(backing, expected)
    hashes = asset_inputs.manifest_hashes(directory / DIRECTORY, manifest,
                                          ('manifest.json', 'backdrops.json'), 'backdrop tiles')
    return {(DIRECTORY / name).as_posix(): digest for name, digest in hashes.items()}


def encoded(directory: Path, expected: dict, backing: bytes) -> list[tuple[int, bytes]]:
    manifest, _ = reviewed(backing, expected)
    source = json.loads((directory / DIRECTORY / 'backdrops.json').read_text())
    if (type(source) is not dict or set(source) != {'format', 'sets'}
            or source['format'] != codec.FORMAT or type(source['sets']) is not list
            or len(source['sets']) != SETS):
        raise ValueError('backdrop bank requires exactly seven tile-format sets')
    spans = []
    for record, entry in zip(source['sets'], manifest['entries']):
        fresh = codec.compress(codec.encode(record))
        if len(fresh) != entry['stored_size'] or sha(fresh) != entry['sha256']:
            raise ValueError('backdrop tiles no longer reproduce the reviewed ROM stream')
        spans.append((entry['offset'], fresh))
    return spans
