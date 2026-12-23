"""Typed bank-18 morph target composed into the original bank-18 linker object.

The build fails closed: a changed target no longer reproduces the reviewed stream.
"""
from __future__ import annotations

import hashlib
import json
from pathlib import Path
import struct

try:
    from scripts import asset_inputs, morph_target_codec as codec, rzip_archive, texture_build
    from scripts.model_character_alpha import checked_spans
except ModuleNotFoundError:
    import asset_inputs
    import morph_target_codec as codec
    import rzip_archive
    import texture_build
    from model_character_alpha import checked_spans

DIRECTORY = Path('morph-target')
FILES = ('manifest.json', 'target.json')
MODEL = (9, 0xB9)        # func_1509093C passes 0xB9 to the bank-09 loader func_1502FE10
# func_1509093C, func_1502FE10, func_1502B7F0, func_1502B350, func_1502AC88.
CODE_SPANS = ((0x1509093C, 2232, '7f181f001e790262a58c7cc718fe9f4352ef2bd9'),
              (0x1502FE10, 456, '8637778facf0ce5e9a4cd03316b390e02fdf84e2'),
              (0x1502B7F0, 240, '8f37332e9c2598c7a996b8d1e0c5d9ea82f44cfd'),
              (0x1502B350, 344, 'd789fbbc29db59a4ea107ebe753587f3774b8d51'),
              (0x1502AC88, 636, '24f02469c9605e212ed65a4c75b216d50ef8577e'))
# What is and is not known about each record, stated beside the typed source.
STATUS = {
    'position': 'read by func_1509093C: signed halfwords at record offsets 0, 2 and 4',
    'unconsumed_color': ('record bytes 6..9: never read from this asset; purpose unknown; '
                         'equal to the vertex colours of model [9, 0xB9] in every record'),
}


def verify_consumers(code, base):
    return checked_spans(code, base, CODE_SPANS)


def stream(backing: bytes) -> tuple[int, bytes]:
    offset, word = struct.unpack_from('>2I', backing)
    size, flags = word & 0x0fffffff, word >> 28
    # One compressed entry carrying the final-record flag.
    if offset != 8 or flags != 9 or size < 5 or offset + size > len(backing):
        raise ValueError('invalid native morph target extent')
    return offset, backing[offset:offset + size]


def verify_binding(rom: bytes, banks) -> int:
    """The ROM fact STATUS states: every unconsumed colour equals the model's vertex colour."""
    entry = next(e for e in rzip_archive.parse_asset_entries(rom, banks[MODEL[0]]) if e.index == MODEL[1])
    model = rzip_archive.decode_rzip_chunk(rom[entry.start:entry.end]).data
    _, original = stream(rom[banks[0x18].start:banks[0x18].end])
    return codec.check_model_binding(codec.decode(codec.unpack(original)), model)


def reviewed(backing: bytes, directory: dict) -> tuple[dict, dict]:
    if (directory['key'] != 'bank18' or directory['directory_size'] != 8
            or len(backing) < 13
            or hashlib.sha256(backing).hexdigest() != directory['original_sha256']):
        raise ValueError('morph target differs from the reviewed native bank')
    offset, original = stream(backing)
    decoded = codec.unpack(original)
    source = codec.decode(decoded)
    if codec.compress(codec.encode(source)) != original:
        raise ValueError('morph target does not reproduce original compression')
    expected = {'schema_version': 1, 'format': codec.FORMAT,
                'rom_start': directory['rom_start'], 'rom_end': directory['rom_end'],
                'model': {'bank': MODEL[0], 'entry': MODEL[1]}, 'fields': STATUS,
                'entry': {'offset': offset, 'stored_size': len(original), 'decoded_size': len(decoded),
                          'sha256': hashlib.sha256(original).hexdigest()},
                'consumers': [{'start': start, 'size': size, 'sha1': digest}
                              for start, size, digest in CODE_SPANS]}
    return expected, source


def ensure_inputs(directory: Path, expected: dict, backing: bytes) -> None:
    manifest, source = reviewed(backing, expected)
    target = directory / DIRECTORY
    if not target.exists():
        texture_build.publish_inputs(target, {
            'manifest.json': (json.dumps(manifest, indent=2) + '\n').encode(),
            'target.json': (json.dumps(source, indent=2) + '\n').encode()})


def input_hashes(directory: Path, expected: dict, backing: bytes) -> dict:
    manifest, _ = reviewed(backing, expected)
    hashes = asset_inputs.manifest_hashes(directory / DIRECTORY, manifest, FILES, 'morph target')
    return {(DIRECTORY / name).as_posix(): digest for name, digest in hashes.items()}


def encoded(directory: Path, expected: dict, backing: bytes) -> list[tuple[int, bytes]]:
    manifest, _ = reviewed(backing, expected)
    source = json.loads((directory / DIRECTORY / 'target.json').read_text())
    decoded = codec.encode(source)
    fresh = codec.compress(decoded)
    entry = manifest['entry']
    if (len(decoded) != entry['decoded_size'] or len(fresh) != entry['stored_size']
            or hashlib.sha256(fresh).hexdigest() != entry['sha256']):
        raise ValueError('morph vertices no longer reproduce the reviewed ROM stream')
    return [(entry['offset'], fresh)]
