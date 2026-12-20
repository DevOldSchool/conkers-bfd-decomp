"""Reconstruct bank-04 models 5, 8, 32, 34 and 37 and their index-derived alignment."""
from __future__ import annotations

import hashlib
import json
from pathlib import Path

try:
    from scripts import (asset_directory_build as directories, asset_inputs, asset_receipts,
                         bank_index_inputs, model_assets, model_build, model_unreferenced_normals as codec,
                         rzip_archive, rzip_bounded, texture_build)
    from scripts.build_files import write_if_changed
    from scripts.model_character_alpha import checked_spans
except ModuleNotFoundError:
    import asset_directory_build as directories, asset_inputs, asset_receipts, bank_index_inputs
    import model_assets, model_build, model_unreferenced_normals as codec, rzip_archive, rzip_bounded, texture_build
    from build_files import write_if_changed
    from model_character_alpha import checked_spans

ROOT = Path(__file__).resolve().parent.parent
SOURCE_ROOT = Path('build/assets')
DIRECTORY = SOURCE_ROOT / 'unreferenced-normal-models/us'
# Existing raw objects of config/profiles/us/assets/models04.yaml, one model each.
PARTS = {5: 'models/raw/00FC1BF3', 8: 'models/raw/00FDD7DC', 32: 'models/raw/01072C32',
         34: 'models/raw/0107437E', 37: 'models/raw/010845BF'}
# Entry 34's unselected tables hold 38 authored nonzero pairs with no located
# consumer.  RULING 4 (2026-12-20, maintainer) admits them as the named field
# unconsumed_normal_xy_s8 for this entry only; every other entry stays zero-only.
UNCONSUMED_ENTRIES = frozenset({34})


def unconsumed(entry):
    return entry in UNCONSUMED_ENTRIES
CODE_SPANS = (
    # Bundle loader: relocates header +0x00/+0x08/+0x10 and stores +0x08 for slots 0..3.
    (0x150031EC, 712, 'ed48d58ffb38dab90c140a0d547dbdae13f3225a'),
    (0x150039BC, 36, '3158e418c38cbfc95446c9535ecc73bed4bc28ea'),
    (0x150450CC, 576, 'e6792bb72b55c4d4ff70be77513bc6dd9fc789be'),
    # Placed-object setup: copies header +0x08 to object +0x9C.
    (0x150039E0, 2964, 'b7b5ae00e5b5a3c5a0d28ad82582a25479a3bc66'),
    # Bundle display-list relocation: G_VTX, G_DL and only MoveMem index 0x0E.
    (0x150049A4, 168, '3553c164572e61f2f010f2732de33026a22dc4f6'),
)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def input_directory(entry):
    if entry not in PARTS:
        raise ValueError('unsupported unreferenced-normal model')
    return DIRECTORY / f'{entry:02d}'


def reviewed(root=ROOT):
    rom, parents = directories.reviewed_directories(root)
    parent, index = next(row for row in parents if row[0]['key'] == 'bank04')
    _, layout = model_assets.resolve_rom('us', root / 'roms/baserom.us.z64')
    game = rzip_archive.game_archive(rom, layout['game_start'], layout['game_end'])
    consumers = checked_spans(game.code, layout['game_vram'], CODE_SPANS)
    bank = rzip_archive.parse_asset_banks(rom, layout['asset_table'])[4]
    entries = {e.index: e for e in rzip_archive.parse_asset_entries(rom, bank)}
    if bank.flags or bank.start != parent['rom_start']:
        raise ValueError('unreferenced-normal model directory contract changed')
    rows, end = model_build.layout_bins(root / 'config/profiles/us.yaml', bank=4)
    extents = {name: (a, b) for (a, name), (b, _) in zip(rows, rows[1:] + [(end, '')])}
    gaps = bank_index_inputs.alignment_spans(index, bank.start, bank.end)
    result = []
    for number, part in PARTS.items():
        entry = entries.get(number)
        if entry is None or not entry.compressed or part not in extents:
            raise ValueError('unreferenced-normal model or its raw object is missing')
        start, stop = extents[part]
        if not start <= entry.start < entry.end <= stop:
            raise ValueError('unreferenced-normal model exceeds its original raw object')
        original = rom[entry.start:entry.end]
        chunk = rzip_archive.decode_rzip_chunk(original)
        source = codec.decode(chunk.data, unconsumed=unconsumed(number))
        if (chunk.consumed != len(original) or codec.encode(source, unconsumed=unconsumed(number)) != chunk.data
                or rzip_bounded.encode_payload(chunk.data) != original):
            raise ValueError('unreferenced-normal model is not an exact fresh reconstruction')
        alignment = [[a, b] for a, b in gaps if start <= a < b <= stop]
        if entry.end - entry.start + sum(b - a for a, b in alignment) != stop - start:
            raise ValueError('raw object holds storage beyond one model and its alignment')
        expected = {'schema_version': 1, 'profile': 'us', 'bank': 4, 'entry': number, 'part': part,
                    'rom_sha1': directories.ROM_SHA1, 'rom_start': start, 'rom_end': stop,
                    'original_sha256': sha(rom[start:stop]), 'parent': parent, 'bank_end': bank.end,
                    'entry_start': entry.start, 'entry_end': entry.end,
                    'decoded_sha256': sha(chunk.data), 'stored_sha256': sha(original),
                    'encoder': dict(rzip_bounded.ENCODER),
                    'alignment_ranges': alignment, 'consumers': consumers}
        result.append((expected, source))
    return rom, result


def input_files(expected, source):
    return {'manifest.json': (json.dumps(expected, indent=2) + '\n').encode(),
            'model.json': (json.dumps(source, indent=2) + '\n').encode()}


def input_error(expected, error):
    return ValueError(f'{input_directory(expected["entry"])}: {error}. Inputs were preserved; restore your '
                      f'files or use ./conker unreferenced-normal-models recover --entry {expected["entry"]} '
                      'to back up and recover this model. '
                      'Shared index inputs use ./conker asset-directories recover --part bank04.')


def input_hashes(root, expected):
    try:
        own_directory = input_directory(expected['entry'])
        own = asset_inputs.manifest_hashes(root / own_directory, expected, ('manifest.json', 'model.json'),
                                          'unreferenced-normal model')
        prefix = own_directory.relative_to(SOURCE_ROOT)
        hashes = {(prefix / p).as_posix(): h for p, h in own.items()}
        parent = expected['parent']; shared = directories.input_directory(parent['key'])
        hashes.update({(shared.relative_to(SOURCE_ROOT) / p).as_posix(): h
                       for p, h in directories.input_hashes(root / shared, parent).items()})
        return hashes
    except (OSError, ValueError) as error:
        raise input_error(expected, error) from error


def packed_part(root, expected):
    before = input_hashes(root, expected)
    try:
        source = json.loads((root / input_directory(expected['entry']) / 'model.json').read_text())
        decoded = codec.encode(source, unconsumed=unconsumed(expected['entry']))
        if expected['encoder'] != rzip_bounded.ENCODER:
            raise ValueError('unreferenced-normal model encoder contract changed')
        fresh = rzip_bounded.encode_payload(decoded)
        if (sha(decoded) != expected['decoded_sha256'] or sha(fresh) != expected['stored_sha256']
                or len(fresh) != expected['entry_end'] - expected['entry_start']):
            raise ValueError('unreferenced-normal model fields differ from reviewed storage')
        parent = expected['parent']
        index = json.loads((root / directories.input_directory(parent['key']) / 'directory.json').read_text())
        if sha(directories.codec.encode(index)) != parent['directory_sha256']:
            raise ValueError('unreferenced-normal model index fields changed')
        gaps = bank_index_inputs.alignment_spans(index, parent['rom_start'], expected['bank_end'])
        alignment = [[a, b] for a, b in gaps if expected['rom_start'] <= a < b <= expected['rom_end']]
        if alignment != expected['alignment_ranges']:
            raise ValueError('unreferenced-normal model alignment ranges changed')
        chunks = [(expected['entry_start'], fresh)] + [(a, gaps[a, b]) for a, b in alignment]
        cursor, parts = expected['rom_start'], []
        for at, data in sorted(chunks):
            if at != cursor:
                raise ValueError('unreferenced-normal model fields overlap or leave unexplained storage')
            parts.append(data); cursor += len(data)
        packed = b''.join(parts)
        if cursor != expected['rom_end'] or sha(packed) != expected['original_sha256']:
            raise ValueError('unreferenced-normal model object differs from reviewed storage')
    except (OSError, ValueError, TypeError, KeyError, IndexError) as error:
        raise input_error(expected, error) from error
    if input_hashes(root, expected) != before:
        raise ValueError('unreferenced-normal model sources changed during packing')
    return packed, before


def recover_inputs(entry, root=ROOT):
    _, selected = reviewed(root)
    chosen = next((pair for pair in selected if pair[0]['entry'] == entry), None)
    if chosen is None:
        raise ValueError(f'model entry {entry} is not a reviewed unreferenced-normal model')
    expected, source = chosen
    directory = root / input_directory(entry)
    backup = asset_inputs.recover_directory(directory, root / 'build/assets/unreferenced-normal-models/recovery',
                                           f'us-{entry:02d}-', input_files(expected, source))
    return {'entry': entry, 'input_directory': str(directory), 'backup_directory': backup}


def build_parts(root=ROOT):
    rom, selected = reviewed(root)
    candidates = []
    for expected, source in selected:
        directory = root / input_directory(expected['entry'])
        if not directory.exists():
            texture_build.publish_inputs(directory, input_files(expected, source))
        packed, hashes = packed_part(root, expected)
        if packed != rom[expected['rom_start']:expected['rom_end']]:
            raise ValueError('unreferenced-normal model candidate differs from independent ROM')
        candidates.append((expected, packed, hashes))
    for expected, _, hashes in candidates:
        if input_hashes(root, expected) != hashes:
            raise ValueError('unreferenced-normal model sources changed before publication')
    receipts, proofs = {}, []
    for expected, packed, hashes in candidates:
        output = Path('build/us/unreferenced-normal-models/parts') / (expected['part'] + '.bin')
        write_if_changed(root / output, packed)
        receipts[expected['part']] = asset_receipts.part_record(
            output=output, payload=packed, source_inputs=hashes,
            input_directory=SOURCE_ROOT, extent=expected)
        proofs.append({**expected, 'source_inputs': hashes, 'rebuilt_bytes': len(packed), 'matches_original': True})
    asset_receipts.write(root, 'unreferenced-normal-models', __file__, receipts)
    return proofs


def main(argv=None):
    import argparse
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('command', choices=('list-parts', 'build', 'recover'))
    parser.add_argument('--entry', type=int, choices=sorted(PARTS), help='decimal bank-04 entry (recover)')
    args = parser.parse_args(argv)
    try:
        if args.command == 'list-parts':
            print(' '.join(PARTS.values()))
        elif args.command == 'recover':
            if args.entry is None:
                parser.error('recover requires --entry')
            print(json.dumps(recover_inputs(args.entry), indent=2))
        else:
            proofs = build_parts()
            print(f'Verified {len(proofs)} unreferenced-normal models: '
                  f"{sum(p['rebuilt_bytes'] for p in proofs)} ROM bytes")
    except (OSError, ValueError) as error:
        parser.exit(2, f'error: {error}\n')


if __name__ == '__main__':
    main()
