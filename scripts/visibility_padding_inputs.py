"""Editable padded visibility node sets for bank-05 entries 24, 46 and 58.

`scripts/visibility_build.py` owns the bank-05 linker part; it calls
`decode_entry`, `source_file`, `read_sources` and `encode_entry` for the
three bitstreams whose rows carry set flags in skipped padding bytes.
`recover` and `encoded` are the same contract as a standalone transaction:
typed JSON out of the ROM, then stored bytes from that JSON alone.
"""
from __future__ import annotations

import hashlib
import json
from pathlib import Path

try:
    from scripts import (model_assets, rzip_archive, rzip_bounded, visibility_codec,
                         visibility_geometry, visibility_padding_codec as codec)
    from scripts.model_character_alpha import checked_spans
except ModuleNotFoundError:
    import model_assets
    import rzip_archive
    import rzip_bounded
    import visibility_codec
    import visibility_geometry
    import visibility_padding_codec as codec
    from model_character_alpha import checked_spans

ROM_SHA1 = '4cbadd3c4e0729dec46af64ad018050eada4f47a'
BANK, SCENE_BANK = 5, 4
ENTRIES = (24, 46, 58)
ENCODER = 'bounded6'
SOURCE = 'padded_bitmaps.json'
CODEBOOKS = 'codebooks.json'
NAMES = ('manifest.json', SOURCE, CODEBOOKS)
# func_150A6760 (flag applicator), func_150183D0 (row locator), func_15018500
# (tree), func_150025FC (stride and loads), func_1510FC34 (only caller of the
# applicator), func_1510FD20/func_1510FE30 (leaf lookup and row index), and the
# source unit holding func_15001B10/15001BC8/15001DE0/15002560 (node allocation,
# preorder threading).
CODE_SPANS = (
    (0x150A6760, 256, '8962df8ba492ec8ddb19a9460ec1e8961284374e'),
    (0x150183D0, 304, 'd81697ea28726ad4979ab992e6a85ff54e4a98b0'),
    (0x15018500, 464, 'b21668751b16dee2de164e058895ce0935b01d3a'),
    (0x150025FC, 200, 'f0c6709831a249d31ec728521c808de4320272a5'),
    (0x1510FC34, 236, '4aa1f980bc8195fe2d4ba7bd74e12325e0931370'),
    (0x1510FD20, 272, '6c7f9bd1c9d3e211765e6e8df3f2baa884251288'),
    (0x15000AC0, 9824, '3dbe9e48ed8af17da2d8a93df12637424371907f'),
)


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def verify_consumers(code, base):
    return checked_spans(code, base, CODE_SPANS)


def decode_entry(data, node_count, codebook):
    return codec.decode_bitmap(data, node_count, codebook)


def encode_entry(record, codebook, row):
    """Decoded payload of one manifest row from its editable record."""
    data = codec.encode_bitmap(record, codebook)
    if record['node_count'] != row['geometry']['node_count']:
        raise ValueError('visibility source dimensions differ from native geometry')
    if sha256(data) != row['decoded_sha256']:
        raise ValueError('visibility sources no longer reconstruct original decoded data')
    return data


def source_file(records):
    """Only the padded records of a decoded bank; other records keep their own files."""
    selected = {key: record for key, record in records.items()
                if isinstance(record, dict) and record.get('format') == codec.FORMAT}
    return (json.dumps(selected, indent=2) + '\n').encode()


def read_sources(directory, entries=ENTRIES):
    records = json.loads((Path(directory) / SOURCE).read_text())
    if not isinstance(records, dict) or set(records) != {str(index) for index in entries}:
        raise ValueError('padded visibility source entry set changed')
    return records


def padding_summary(record):
    return {'rows': len(record['row_padding']),
            'set_flags': sum(len(item['set_flags']) for item in record['row_padding'])}


def recover(rom, layout):
    """Manifest and input files for the three padded bitstreams of one US ROM."""
    if rzip_archive.rom_sha1(rom) != ROM_SHA1:
        raise ValueError('US visibility ROM checksum mismatch')
    game = rzip_archive.game_archive(rom, layout['game_start'], layout['game_end'])
    consumers = verify_consumers(game.code, layout['game_vram'])
    banks = {bank.index: bank for bank in rzip_archive.parse_asset_banks(rom, layout['asset_table'])}
    stored = {entry.index: entry for entry in rzip_archive.parse_asset_entries(rom, banks[BANK])}
    scenes = {entry.index: entry for entry in rzip_archive.parse_asset_entries(rom, banks[SCENE_BANK])}

    def payload(entry):
        original = rom[entry.start:entry.end]
        if entry.type_flags & ~0x90 or not entry.compressed:
            raise ValueError('visibility entry flags differ from reviewed storage')
        chunk = rzip_archive.decode_rzip_chunk(original)
        if chunk.consumed != len(original):
            raise ValueError('visibility compressed entry has unexplained trailing bytes')
        return chunk.data

    rows, records, codebooks = [], {}, {}
    for index in ENTRIES:
        entry, scene_entry = stored[index], scenes[index // 2]
        codebook = visibility_codec.decode_codebook(payload(stored[index + 1]))
        source = rom[scene_entry.start:scene_entry.end]
        scene = rzip_archive.decode_rzip_chunk(source).data if scene_entry.compressed else source
        geometry = visibility_geometry.scene_dimensions(scene)
        data = payload(entry)
        record = decode_entry(data, geometry['node_count'], codebook)
        if rzip_bounded.encode_payload(data) != rom[entry.start:entry.end]:
            raise ValueError('visibility fresh compressor differs from reviewed ROM entry')
        records[str(index)], codebooks[str(index + 1)] = record, codebook
        rows.append({'entry': index, 'codebook_entry': index + 1, 'rom_start': entry.start, 'rom_end': entry.end,
                     'decoded_sha256': sha256(data), 'encoder': ENCODER,
                     'geometry': {'scene': index // 2, **geometry}, 'padding': padding_summary(record)})
    manifest = {'schema_version': 1, 'profile': 'us', 'bank': BANK, 'rom_sha1': ROM_SHA1,
                'format': codec.FORMAT, 'codebook_format': visibility_codec.FORMAT,
                'entries': rows, 'rom_ranges': [[row['rom_start'], row['rom_end']] for row in rows],
                'consumers': consumers}
    files = {'manifest.json': (json.dumps(manifest, indent=2) + '\n').encode(),
             SOURCE: source_file(records),
             CODEBOOKS: (json.dumps(codebooks, indent=2) + '\n').encode()}
    return manifest, files


def encoded(directory):
    """Stored bytes per ROM range from the JSON inputs alone; no ROM access."""
    directory = Path(directory)
    manifest = json.loads((directory / 'manifest.json').read_text())
    if (not isinstance(manifest, dict) or manifest.get('schema_version') != 1
            or manifest.get('format') != codec.FORMAT or manifest.get('rom_sha1') != ROM_SHA1
            or [row.get('entry') for row in manifest.get('entries', ())] != list(ENTRIES)):
        raise ValueError('padded visibility manifest differs from the reviewed contract')
    records = read_sources(directory)
    codebooks = json.loads((directory / CODEBOOKS).read_text())
    if not isinstance(codebooks, dict) or set(codebooks) != {str(index + 1) for index in ENTRIES}:
        raise ValueError('padded visibility codebook entry set changed')
    spans = []
    for row in manifest['entries']:
        record = records[str(row['entry'])]
        data = encode_entry(record, codebooks[str(row['codebook_entry'])], row)
        if padding_summary(record) != row['padding']:
            raise ValueError('visibility row padding differs from the reviewed manifest')
        if row['encoder'] != ENCODER:
            raise ValueError('unsupported visibility encoder')
        fresh = rzip_bounded.encode_payload(data)
        if len(fresh) != row['rom_end'] - row['rom_start']:
            raise ValueError('visibility compression extent differs from reviewed ROM')
        spans.append((row['rom_start'], fresh))
    return spans


def load_rom(root):
    path, layout = model_assets.resolve_rom('us', Path(root) / 'roms/baserom.us.z64')
    rom, _ = rzip_archive.read_rom(path)
    return rom, layout
