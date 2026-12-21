"""Editable flat-texture ID table rebuilt as the whole raw 1D linker object."""
from __future__ import annotations

import hashlib
import json
from pathlib import Path

try:
    from scripts import asset_inputs, texture_table_codec as codec, texture_build
    from scripts.model_character_alpha import checked_spans
except ModuleNotFoundError:
    import asset_inputs
    import texture_table_codec as codec
    import texture_build
    from model_character_alpha import checked_spans

KEY = 'raw1D'
PART = 'asset_raw_1d'
BANK = 0x1D
OUTER_FLAGS = 8          # final outer record, stored without compression
INPUT_DIRECTORY = Path('build/assets/texture-table/us') / KEY
# func_151EEBE8, func_1502B7F0, func_1502B350, func_1502AC88, func_151ED430.
CODE_SPANS = ((0x151EEBE8, 1032, 'f8676c822d3695673ae88d749ec84129bed293dd'),
              (0x1502B7F0, 240, '8f37332e9c2598c7a996b8d1e0c5d9ea82f44cfd'),
              (0x1502B350, 344, 'd789fbbc29db59a4ea107ebe753587f3774b8d51'),
              (0x1502AC88, 636, '24f02469c9605e212ed65a4c75b216d50ef8577e'),
              (0x151ED430, 1244, '900522a88e522f04c6834172be22b92ee7cfe7cd'))
# The sprite descriptor whose resource word receives the table value:
# resource 0, 64x22 texels, RGBA, 16-bit.
DATA_SPANS = ((0x8009013C, 12, '42b1a0b0b6f53643bbd879483da984853bdba6d4'),)


def verify_consumers(code, code_base, data, data_base):
    return {'code': checked_spans(code, code_base, CODE_SPANS),
            'data': checked_spans(data, data_base, DATA_SPANS)}


def sha(data):
    return hashlib.sha256(data).hexdigest()


def reviewed(backing: bytes, parent: dict) -> tuple[dict, dict]:
    """Contract and typed source for the reviewed raw block.

    `parent` carries the block's extent and the outer directory record that
    addresses it; the record's size must cover exactly the table.
    """
    if (parent['key'] != KEY or len(backing) != parent['rom_end'] - parent['rom_start']
            or sha(backing) != parent['original_sha256']
            or parent['outer_record'] != {'stored_size': len(backing), 'flags': OUTER_FLAGS}):
        raise ValueError('texture table differs from the reviewed raw block')
    source = codec.decode(backing)
    manifest = {'schema_version': 1, 'format': codec.FORMAT,
                'rom_start': parent['rom_start'], 'rom_end': parent['rom_end'],
                'entries': len(source['texture_ids']), 'sha256': sha(backing),
                'consumers': [{'start': start, 'size': size, 'sha1': digest}
                              for start, size, digest in CODE_SPANS]}
    return manifest, source


def ensure_inputs(directory: Path, parent: dict, backing: bytes) -> None:
    manifest, source = reviewed(backing, parent)
    if not directory.exists():
        texture_build.publish_inputs(directory, {
            'manifest.json': (json.dumps(manifest, indent=2) + '\n').encode(),
            'table.json': (json.dumps(source, indent=2) + '\n').encode()})


def input_hashes(directory: Path, parent: dict, backing: bytes) -> dict:
    manifest, _ = reviewed(backing, parent)
    return asset_inputs.manifest_hashes(directory, manifest,
                                        ('manifest.json', 'table.json'), 'texture table')


def encoded(directory: Path, parent: dict, backing: bytes) -> list[tuple[int, bytes]]:
    manifest, _ = reviewed(backing, parent)
    fresh = codec.encode(json.loads((directory / 'table.json').read_text()))
    if len(fresh) != manifest['entries'] * 2 or sha(fresh) != manifest['sha256']:
        raise ValueError('texture IDs no longer reproduce the reviewed ROM table')
    return [(0, fresh)]
