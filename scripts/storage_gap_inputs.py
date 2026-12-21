"""Generated alignment and directory spans that need no new opaque source.

Three small layouts are derived from typed facts that already exist:

* the gap between the flat texture stream and the fixed bank table,
* minimum eight-byte alignment around a bank-09 entry inside a mixed raw
  object (the rule of `bank_index_inputs.alignment_spans`), and
* the bank-0A outer directory, with the existing native directory codec.

Nothing here accepts a fill byte, a length or raw bytes.

The flat gap has an on-disk typed input (`layout.json`: the two native
addresses and the 7,762 compressed sizes the flat walk adds up). The build
reads that file, hashes it into its receipt and generates the gap from it; it
does not recompute the layout from the ROM.
"""
from __future__ import annotations

import hashlib
import json
from pathlib import Path
import struct

try:
    from scripts import asset_directory_codec as index_codec, asset_inputs, texture_build
    from scripts.model_character_alpha import checked_spans
except ModuleNotFoundError:
    import asset_directory_codec as index_codec
    import asset_inputs
    import texture_build
    from model_character_alpha import checked_spans

FLAT_KEY = 'flat-gap'
FLAT_PART = 'assets_flat_gap'
FLAT_FILES = ('manifest.json', 'layout.json')

FLAT_GAP_FORMAT = 'flat-archive-gap-native-v1'
FLAT_ALIGNMENT = 16
FLAT_COUNT = 0x1E52      # (D_800BC444 - D_800B87A0) / 2, the loop bound of func_15003570
FLAT_SIZE_TABLE = 0x80091D20
# func_15003570 walks the flat archive: base D_1A37E0, one halfword size per ID.
# func_1502B5C8 starts every indexed lookup at D_AB1950.
CODE_SPANS = ((0x15003570, 248, '6b1a9bab443e9f59aa6330ae36ea2aca671aaa85'),
              (0x1502B5C8, 244, '9c411ce6bf78e69583215fa8484bfd0f137edc72'),
              (0x1502AC88, 636, '24f02469c9605e212ed65a4c75b216d50ef8577e'))
DATA_SPANS = ((FLAT_SIZE_TABLE, FLAT_COUNT * 2, '0d0516a99d8b0a4e5f55f2206021f168eda42b24'),)
# lui/addiu pairs that materialize the two ROM addresses.
FLAT_BASE_SITE = (0x150035A4, 0x150035B8, 16)    # lui s0 / addiu s0, s0
BANK_TABLE_SITE = (0x1502B60C, 0x1502B610, 16)   # lui s0 / addiu s0, s0


def verify_consumers(code, code_base, data, data_base):
    return {'code': checked_spans(code, code_base, CODE_SPANS),
            'data': checked_spans(data, data_base, DATA_SPANS)}


def immediate_address(code: bytes, base: int, site: tuple[int, int, int]) -> int:
    """Decode `lui reg, hi` / `addiu reg, reg, lo` at the two given addresses."""
    upper_at, lower_at, register = site
    upper, lower = (struct.unpack_from('>I', code, at - base)[0] for at in (upper_at, lower_at))
    if (upper >> 16 != (0x3C00 | register)
            or lower >> 16 != (0x2400 | register << 5 | register)):
        raise ValueError('native address materialization changed')
    low = lower & 0xFFFF
    return ((upper & 0xFFFF) << 16) + (low - 0x10000 if low & 0x8000 else low)


def flat_layout(code: bytes, code_base: int, data: bytes, data_base: int) -> dict:
    """Typed description of the flat archive extent as native code walks it."""
    verify_consumers(code, code_base, data, data_base)
    sizes = list(struct.unpack_from(f'>{FLAT_COUNT}H', data, FLAT_SIZE_TABLE - data_base))
    return {'format': FLAT_GAP_FORMAT,
            'flat_start': immediate_address(code, code_base, FLAT_BASE_SITE),
            'compressed_sizes': sizes,
            'bank_table': immediate_address(code, code_base, BANK_TABLE_SITE),
            'alignment': FLAT_ALIGNMENT}


def flat_gap(layout: dict) -> tuple[int, bytes]:
    """ROM start and generated zeros between the last flat stream and the bank table."""
    if (type(layout) is not dict
            or set(layout) != {'format', 'flat_start', 'compressed_sizes', 'bank_table', 'alignment'}
            or layout['format'] != FLAT_GAP_FORMAT or layout['alignment'] != FLAT_ALIGNMENT
            or type(layout['compressed_sizes']) is not list
            or len(layout['compressed_sizes']) != FLAT_COUNT):
        raise ValueError('invalid flat archive layout')
    for name in ('flat_start', 'bank_table'):
        if type(layout[name]) is not int or not 0 <= layout[name] < 1 << 32:
            raise ValueError('flat archive address must be an unsigned 32-bit integer')
    if any(type(size) is not int or not 0 <= size <= 0xFFFF for size in layout['compressed_sizes']):
        raise ValueError('flat compressed size must be an unsigned 16-bit integer')
    # The extent is fixed by native code on both sides: the flat walk ends at
    # `end` and every indexed lookup starts at `bank_table`. The modulus is a
    # consistency check on that extent, not its source.
    end = layout['flat_start'] + sum(layout['compressed_sizes'])
    extent = layout['bank_table'] - end
    if extent != (-end) % FLAT_ALIGNMENT:
        raise ValueError('bank table does not follow the flat archive at minimum alignment')
    return end, bytes(extent)


def flat_reviewed(native: dict, original: bytes) -> tuple[dict, dict]:
    """Contract and typed source of the reviewed gap.

    `native` is `flat_layout(...)` of the authenticated GAME image and
    `original` the ROM bytes between the last flat stream and the bank table.
    The extent is `bank_table - flat_end`; both ends come from native code.
    The sixteen-byte modulus only has to agree with that extent.
    """
    start, padding = flat_gap(native)
    if padding != original:
        raise ValueError('flat archive gap is not generated zero alignment')
    manifest = {'schema_version': 1, 'format': FLAT_GAP_FORMAT, 'key': FLAT_KEY, 'part': FLAT_PART,
                'rom_start': start, 'rom_end': native['bank_table'], 'sha256': sha(padding),
                'size_table': {'address': FLAT_SIZE_TABLE, 'entries': FLAT_COUNT},
                'consumers': [{'start': at, 'size': size, 'sha1': digest}
                              for at, size, digest in CODE_SPANS + DATA_SPANS]}
    return manifest, native


def layout_text(layout: dict) -> bytes:
    """One scalar per line except the size list, which is wrapped sixteen to a line."""
    sizes = layout['compressed_sizes']
    rows = ',\n'.join('    ' + ', '.join(map(str, sizes[at:at + 16])) for at in range(0, len(sizes), 16))
    head = {key: value for key, value in layout.items() if key != 'compressed_sizes'}
    text = json.dumps(head, indent=2)[:-2] + ',\n  "compressed_sizes": [\n' + rows + '\n  ]\n}\n'
    if json.loads(text) != layout:
        raise ValueError('flat archive layout does not serialize exactly')
    return text.encode()


def ensure_flat_inputs(directory: Path, native: dict, original: bytes) -> None:
    manifest, source = flat_reviewed(native, original)
    if not directory.exists():
        texture_build.publish_inputs(directory, {
            'manifest.json': (json.dumps(manifest, indent=2) + '\n').encode(),
            'layout.json': layout_text(source)})


def flat_input_hashes(directory: Path, native: dict, original: bytes) -> dict:
    manifest, _ = flat_reviewed(native, original)
    return asset_inputs.manifest_hashes(directory, manifest, FLAT_FILES, 'flat archive gap')


def flat_encoded(directory: Path, native: dict, original: bytes) -> list[tuple[int, bytes]]:
    """The gap generated from `layout.json` on disk; `native` only supplies the contract."""
    manifest, _ = flat_reviewed(native, original)
    start, fresh = flat_gap(json.loads((directory / 'layout.json').read_text()))
    if (start != manifest['rom_start'] or start + len(fresh) != manifest['rom_end']
            or sha(fresh) != manifest['sha256']):
        raise ValueError('flat archive layout no longer reproduces the reviewed ROM gap')
    return [(0, fresh)]


def entry_alignment(source: dict, bank_start: int, bank_end: int,
                    object_start: int, object_end: int) -> list[tuple[int, bytes]]:
    """Minimum eight-byte alignment inside one linker object of an indexed bank.

    Same derivation as `bank_index_inputs.alignment_spans`, restricted to the
    gaps that lie wholly inside `[object_start, object_end)`; offsets are
    relative to the object.
    """
    cursor = bank_start + len(index_codec.encode(source))
    if cursor > bank_end:
        raise ValueError('directory exceeds bank extent')
    spans = []
    for entry in source['entries']:
        if not entry['stored_size']:
            continue
        offset = bank_start + entry['relative_offset']
        padding = bytes((-cursor) % 8)
        if offset != cursor + len(padding) or offset + entry['stored_size'] > bank_end:
            raise ValueError('entry does not follow minimal eight-byte alignment')
        if padding:
            spans.append((cursor, padding))
        cursor = offset + entry['stored_size']
    padding = bytes((-cursor) % 8)
    if cursor + len(padding) != bank_end:
        raise ValueError('bank has unexplained trailing storage')
    if padding:
        spans.append((cursor, padding))
    return [(start - object_start, data) for start, data in spans
            if object_start <= start and start + len(data) <= object_end]


def bank_directory(source: dict, bank_start: int, bank_end: int) -> bytes:
    """Fresh native directory of a bank whose payloads tile it without gaps."""
    encoded = index_codec.encode(source)
    cursor = bank_start + len(encoded)
    for entry in source['entries']:
        if not entry['stored_size']:
            continue
        if bank_start + entry['relative_offset'] != cursor + (-cursor) % 8:
            raise ValueError('entry does not follow minimal eight-byte alignment')
        cursor = bank_start + entry['relative_offset'] + entry['stored_size']
    if cursor + (-cursor) % 8 != bank_end:
        raise ValueError('bank has unexplained trailing storage')
    return encoded


def sha(data):
    return hashlib.sha256(data).hexdigest()
