"""Rebuild three small linker objects that no other builder owns.

* `asset_raw_1d`: the whole raw block from the editable flat-texture ID table.
* `assets_flat_gap`: zeros between the flat archive and the fixed bank table,
  generated from the hashed typed input `flat-gap/layout.json` (flat start,
  7,762 compressed sizes, bank table address). The extent is
  `bank_table - flat_end`; no length or fill is an input.
* `models/raw/01259454`: preserved bank-09 entry 447 with fresh minimum
  eight-byte alignment before and after it. Only the alignment is credited.
"""
from __future__ import annotations

import json
from pathlib import Path

try:
    from scripts import asset_directory_build as directories, asset_inputs, asset_receipts
    from scripts import model_assets, rzip_archive, storage_gap_inputs, texture_build
    from scripts import texture_table_inputs
    from scripts.build_files import write_if_changed
except ModuleNotFoundError:
    import asset_directory_build as directories
    import asset_inputs, asset_receipts
    import model_assets, rzip_archive, storage_gap_inputs, texture_build
    import texture_table_inputs
    from build_files import write_if_changed

ROOT = Path(__file__).resolve().parent.parent
SOURCE_ROOT = Path('build/assets')       # receipts key every input relative to this
INPUT_DIRECTORY = SOURCE_ROOT / 'small-storage/us'
OUTPUT_DIRECTORY = Path('build/us/small-storage/parts')
RAW_PART = texture_table_inputs.PART
GAP_PART = storage_gap_inputs.FLAT_PART
MIXED_PART = 'models/raw/01259454'
MIXED_EXTENT = (0x1259454, 0x1259740)
MIXED_ENTRY = 447
PARTS = (GAP_PART, MIXED_PART, RAW_PART)


def reviewed(root=ROOT):
    """Authenticated ROM facts for the three parts; nothing here is editable."""
    rom, parents = directories.reviewed_directories(root)
    _, layout = model_assets.resolve_rom('us', root / 'roms/baserom.us.z64')
    game = rzip_archive.game_archive(rom, layout['game_start'], layout['game_end'])
    code_base, data_base = layout['game_vram'], layout['game_data_vram']
    outer, table = next(row for row in parents if row[0]['key'] == 'outer')

    record = table['entries'][texture_table_inputs.BANK]
    start = outer['rom_start'] + record['relative_offset']
    end = start + record['stored_size']
    texture_table_inputs.verify_consumers(game.code, code_base, game.data, data_base)
    raw = {'key': texture_table_inputs.KEY, 'part': RAW_PART, 'rom_start': start, 'rom_end': end,
           'original_sha256': directories.sha256(rom[start:end]),
           'outer_record': {k: record[k] for k in ('stored_size', 'flags')}}

    flat = storage_gap_inputs.flat_layout(game.code, code_base, game.data, data_base)
    if (flat['flat_start'], flat['bank_table']) != (layout['flat_assets_start'], layout['asset_table']):
        raise ValueError('native flat archive addresses differ from the reviewed layout')
    gap_start, padding = storage_gap_inputs.flat_gap(flat)
    if gap_start != layout['flat_assets_end'] or rom[gap_start:flat['bank_table']] != padding:
        raise ValueError('flat archive gap is not minimum zero alignment')
    gap = {'key': storage_gap_inputs.FLAT_KEY, 'part': GAP_PART, 'rom_start': gap_start,
           'rom_end': flat['bank_table'], 'layout': flat}

    parent, source = next(row for row in parents if row[0]['key'] == 'bank09')
    bank = table['entries'][9]
    bank_start = outer['rom_start'] + bank['relative_offset']
    entry = source['entries'][MIXED_ENTRY]
    left, right = MIXED_EXTENT
    spans = storage_gap_inputs.entry_alignment(source, bank_start, bank_start + bank['stored_size'], left, right)
    offset = bank_start + entry['relative_offset'] - left
    if (bank_start != parent['rom_start']
            or [(a, len(data)) for a, data in spans]
            != [(0, offset), (offset + entry['stored_size'], right - left - offset - entry['stored_size'])]
            or any(rom[left + a:left + a + len(data)] != data for a, data in spans)):
        raise ValueError('mixed bank-09 object is not one entry inside minimum alignment')
    mixed = {'key': 'bank09-entry447', 'part': MIXED_PART, 'rom_start': left, 'rom_end': right,
             'rom_ranges': [[left + a, left + a + len(data)] for a, data in spans],
             'parent': parent, 'bank_end': bank_start + bank['stored_size'],
             'original_sha256': directories.sha256(rom[left:right])}
    return rom, {RAW_PART: raw, GAP_PART: gap, MIXED_PART: mixed}


def input_directory(part):
    return INPUT_DIRECTORY / part['key']


def mixed_manifest(part):
    return {k: part[k] for k in ('key', 'part', 'rom_start', 'rom_end', 'rom_ranges', 'original_sha256')}


def mixed_files(rom, part):
    return {'manifest.json': (json.dumps(mixed_manifest(part), indent=2) + '\n').encode(),
            'backing.bin': rom[part['rom_start']:part['rom_end']]}


def input_hashes(root, part, rom_slice=None):
    """Hashes of every editable file the part reads, keyed relative to SOURCE_ROOT."""
    directory = input_directory(part)
    if part['part'] == GAP_PART:
        own = storage_gap_inputs.flat_input_hashes(root / directory, part['layout'], rom_slice)
        return {(directory.relative_to(SOURCE_ROOT) / name).as_posix(): digest for name, digest in own.items()}
    if part['part'] == RAW_PART:
        own = texture_table_inputs.input_hashes(root / directory, part, rom_slice)
        return {(directory.relative_to(SOURCE_ROOT) / name).as_posix(): digest for name, digest in own.items()}
    own = asset_inputs.manifest_hashes(root / directory, mixed_manifest(part),
                                       ('manifest.json', 'backing.bin'), 'bank-09 entry backing')
    if own['backing.bin'] != part['original_sha256']:
        raise ValueError('bank-09 entry backing changed')
    hashes = {(directory.relative_to(SOURCE_ROOT) / name).as_posix(): digest for name, digest in own.items()}
    parent = part['parent']
    shared = directories.input_directory(parent['key'])
    hashes.update({(shared.relative_to(SOURCE_ROOT) / name).as_posix(): digest
                   for name, digest in directories.input_hashes(root / shared, parent).items()})
    return hashes


def packed_part(root, part, rom_slice):
    """Fresh object bytes, their credited spans and the hashes of what was read."""
    before = input_hashes(root, part, rom_slice)
    if part['part'] == RAW_PART:
        spans = texture_table_inputs.encoded(root / input_directory(part), part, rom_slice)
        packed = spans[0][1]
    elif part['part'] == GAP_PART:
        # Generated from layout.json on disk; part['layout'] only supplies the reviewed contract.
        spans = storage_gap_inputs.flat_encoded(root / input_directory(part), part['layout'], rom_slice)
        packed = spans[0][1]
    else:
        parent = part['parent']
        source = json.loads((root / directories.input_directory(parent['key']) / 'directory.json').read_text())
        if directories.sha256(directories.codec.encode(source)) != parent['directory_sha256']:
            raise ValueError('bank-09 directory fields changed')
        spans = storage_gap_inputs.entry_alignment(source, parent['rom_start'], part['bank_end'],
                                                   part['rom_start'], part['rom_end'])
        packed = bytearray((root / input_directory(part) / 'backing.bin').read_bytes())
        for offset, data in spans:
            packed[offset:offset + len(data)] = data
        packed = bytes(packed)
        if [[part['rom_start'] + a, part['rom_start'] + a + len(d)] for a, d in spans] != part['rom_ranges']:
            raise ValueError('bank-09 alignment no longer follows its directory')
    if input_hashes(root, part, rom_slice) != before:
        raise ValueError('small storage sources changed during packing')
    return packed, spans, before


def build_parts(root=ROOT):
    rom, parts = reviewed(root)
    candidates = []
    for name in PARTS:
        part = parts[name]
        original = rom[part['rom_start']:part['rom_end']]
        directory = root / input_directory(part)
        if name == RAW_PART:
            texture_table_inputs.ensure_inputs(directory, part, original)
        elif name == GAP_PART:
            storage_gap_inputs.ensure_flat_inputs(directory, part['layout'], original)
        elif name == MIXED_PART and not directory.exists():
            texture_build.publish_inputs(directory, mixed_files(rom, part))
        packed, spans, hashes = packed_part(root, part, original)
        if packed != original:
            raise ValueError(f'{name} differs from the independent ROM')
        candidates.append((part, original, packed, spans, hashes))
    for part, original, _, _, hashes in candidates:
        if input_hashes(root, part, original) != hashes:
            raise ValueError('small storage sources changed before publication')
    receipts = {}
    for part, _, packed, spans, hashes in candidates:
        output = OUTPUT_DIRECTORY / (part['part'] + '.bin')
        write_if_changed(root / output, packed)
        receipts[part['part']] = asset_receipts.part_record(
            output=output, payload=packed, source_inputs=hashes,
            input_directory=SOURCE_ROOT, extent=part, spans=spans)
    asset_receipts.write(root, 'small-storage', __file__, receipts)
    return [part for part, *_ in candidates]


def main(argv=None):
    import argparse
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('command', choices=('list-parts', 'build'))
    args = parser.parse_args(argv)
    try:
        if args.command == 'list-parts':
            print(' '.join(PARTS))
        else:
            parts = build_parts()
            credited = sum(b - a for part in parts
                           for a, b in part.get('rom_ranges', [[part['rom_start'], part['rom_end']]]))
            print(f'Verified {len(parts)} small storage parts: {credited} credited bytes')
    except (OSError, ValueError) as error:
        parser.exit(2, f'error: {error}\n')


if __name__ == '__main__':
    main()
