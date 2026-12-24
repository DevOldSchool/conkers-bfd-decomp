"""Rebuild typed US B1 control, bounded external sound-bank regions and marker lists."""
from __future__ import annotations

import hashlib
import json
from pathlib import Path
import re

try:
    from scripts import audio_assets, audio_boundaries, sound_bank_codec, texture_build, rzip_pack
    from scripts import asset_inputs
    from scripts.build_files import write_if_changed
    from scripts import asset_receipts
except ModuleNotFoundError:
    import audio_assets
    import audio_boundaries
    import sound_bank_codec
    import texture_build
    import rzip_pack
    import asset_inputs
    from build_files import write_if_changed
    import asset_receipts

ROOT = Path(__file__).resolve().parent.parent
ROM_SHA1 = '4cbadd3c4e0729dec46af64ad018050eada4f47a'
MARKER_PART = 'marker-'
# The ruling of 2026-12-24 covers exactly these lists; the profile split names pin each one.
MARKER_LISTS, MARKER_BYTES = 25, 656


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def part_name(part):
    if part == 'control':
        return 'audio/bank17/sound_bank_control_rzip'
    if not isinstance(part, str) or not re.fullmatch(rf'(?:{MARKER_PART})?[0-9A-F]{{8}}', part):
        raise ValueError('invalid sound-bank part selector')
    if part.startswith(MARKER_PART):
        return 'audio/bank17/sound-bank/marker-lists/' + part.removeprefix(MARKER_PART)
    return 'audio/bank17/sound-bank/regions/' + part


def input_directory(part):
    part_name(part)
    return Path('build/assets/sound-bank-build/us') / part


def external_partition(asset, regions):
    return sound_bank_codec.external_partition(asset, regions)


def reviewed_parts(root=ROOT):
    _, rom, _, family = audio_assets.load_profile_audio_assets('us', root / 'roms/baserom.us.z64')
    if hashlib.sha1(rom).hexdigest() != ROM_SHA1:
        raise ValueError('US sound-bank ROM checksum mismatch')
    sound_bank_codec.verify_consumers(rom)
    regions = sound_bank_codec.typed_regions(*(asset.data for asset in family.assets[:3]))
    if len(regions['control']) != 1:
        raise ValueError('sound-bank control requires one complete typed region')
    control, external = family.assets[:2]
    raw = sound_bank_codec.encode_region(regions['control'][0])
    if raw != control.data:
        raise ValueError('sound-bank control reconstruction differs from original decoded bytes')
    start, end, splits = audio_boundaries.bank_layout(root / 'config/profiles/us.yaml')
    if (start, end) != (family.bank_start, family.bank_end):
        raise ValueError('sound-bank YAML range differs from reviewed ROM')
    extents = {name: (at, splits[i+1][0] if i+1 < len(splits) else end)
               for i, (at, name) in enumerate(splits)}
    if len(extents) != len(splits):
        raise ValueError('duplicate audio YAML names')
    partition = external_partition(external, regions)
    actual = [(at, extents[name][1], name) for at, name in splits
              if external.rom_start <= at < external.rom_end]
    if actual != partition:
        raise ValueError('external sound-bank YAML differs from typed and excluded ranges')
    markers = regions['external_marker_lists']
    if (len(markers), sum(row['end'] - row['start'] for row in markers)) != (MARKER_LISTS, MARKER_BYTES):
        raise ValueError('marker lists differ from the reviewed selection')
    selected = []
    for part, asset, records in [('control', control, regions['control'][0])] + [
            (f"{r['start']:08X}", external, r) for r in regions['external']]:
        begin = asset.rom_start if part == 'control' else asset.rom_start + records['start']
        finish = asset.rom_end if part == 'control' else asset.rom_start + records['end']
        if extents.get(part_name(part)) != (begin, finish):
            raise ValueError('sound-bank candidate YAML extent differs from native records')
        decoded = sound_bank_codec.encode_region(records)
        stored = rzip_pack.encode_rzip_chunk(decoded) if part == 'control' else decoded
        if stored != rom[begin:finish]:
            raise ValueError('sound-bank encoding differs from independent original storage')
        expected = {'schema_version': 1, 'profile': 'us', 'part': part, 'rom_sha1': ROM_SHA1,
                    'rom_start': begin, 'rom_end': finish, 'decoded_size': len(decoded),
                    'original_decoded_sha256': sha256(decoded), 'original_stored_sha256': sha256(stored),
                    'encoder': 'rzip-zlib9' if part == 'control' else 'native-records'}
        selected.append((expected, records))
    typed = {row['start']: row for row in regions['external']}
    for row in markers:
        part = f"{MARKER_PART}{row['start']:08X}"
        begin, finish = external.rom_start + row['start'], external.rom_start + row['end']
        reference = sound_bank_codec.marker_reference(regions['control'][0], typed[row['region']])
        stored = sound_bank_codec.encode_marker_list(row['source'], reference)
        if extents.get(part_name(part)) != (begin, finish) or stored != rom[begin:finish]:
            raise ValueError('marker list differs from its YAML extent or original storage')
        selected.append(({'schema_version': 1, 'profile': 'us', 'part': part, 'rom_sha1': ROM_SHA1,
                          'rom_start': begin, 'rom_end': finish, 'decoded_size': len(stored),
                          'original_decoded_sha256': sha256(stored), 'original_stored_sha256': sha256(stored),
                          'encoder': 'marker-list', 'sound_region': f"{row['region']:08X}"}, row['source']))
    return rom, selected


def input_error(directory, expected, reason):
    return ValueError(f'{directory}: {reason}. Inputs were preserved; restore your files or run '
                      f"./conker audio-assets recover-sound-bank --part {expected['part']} "
                      'to back up this folder and restore reviewed ROM inputs.')


def input_files(expected, records):
    return {name: (json.dumps(value, indent=2) + '\n').encode()
            for name, value in [('manifest.json', expected), ('records.json', records)]}


def reference_paths(expected):
    """Typed records of other parts that locate a marker list, relative to its own folder."""
    if expected['encoder'] != 'marker-list':
        return ()
    return tuple(f'../{part}/records.json' for part in ('control', expected['sound_region']))


def input_hashes(directory, expected):
    try:
        return asset_inputs.manifest_hashes(
            directory, expected, ('manifest.json', 'records.json', *reference_paths(expected)), 'sound-bank')
    except (OSError, ValueError) as error:
        raise input_error(directory, expected, str(error)) from error


def packed_part(directory, expected):
    before = input_hashes(directory, expected)
    try:
        records = json.loads((directory / 'records.json').read_text())
        if expected['encoder'] == 'marker-list':
            reference = sound_bank_codec.marker_reference(
                *(json.loads((directory / name).read_text()) for name in reference_paths(expected)))
            decoded = sound_bank_codec.encode_marker_list(records, reference)
        else:
            decoded = sound_bank_codec.encode_region(records)
        if (len(decoded) != expected['decoded_size'] or sha256(decoded) != expected['original_decoded_sha256']):
            raise ValueError('sound-bank records no longer reconstruct original payload')
        if expected['encoder'] == 'rzip-zlib9':
            packed = rzip_pack.encode_rzip_chunk(decoded)
        elif expected['encoder'] in ('native-records', 'marker-list'):
            packed = decoded
        else:
            raise ValueError('unsupported sound-bank encoder')
        if len(packed) != expected['rom_end'] - expected['rom_start'] or sha256(packed) != expected['original_stored_sha256']:
            raise ValueError('sound-bank encoding differs from original stored bytes')
    except (OSError, ValueError, KeyError, TypeError) as error:
        raise input_error(directory, expected, str(error)) from error
    if input_hashes(directory, expected) != before:
        raise ValueError('sound-bank inputs changed during packing')
    return packed, before


def recover_inputs(part, root=ROOT):
    part_name(part)
    _, selected = reviewed_parts(root)
    pair = next((pair for pair in selected if pair[0]['part'] == part), None)
    if pair is None:
        raise ValueError(f'sound-bank part {part} is not in the reviewed selection')
    expected, records = pair
    directory = root / input_directory(part)
    backup = asset_inputs.recover_directory(
        directory, root / 'build/assets/sound-bank-build/recovery/us', part + '-',
        input_files(expected, records))
    return {'part': part, 'input_directory': str(directory),
            'backup_directory': backup}


def build_parts(root=ROOT):
    rom, selected = reviewed_parts(root)
    candidates = []
    for expected, records in selected:
        directory = root / input_directory(expected['part'])
        if not directory.exists():
            texture_build.publish_inputs(directory, input_files(expected, records))
        packed, hashes = packed_part(directory, expected)
        if packed != rom[expected['rom_start']:expected['rom_end']]:
            raise ValueError('sound-bank part differs from independent original ROM bytes')
        candidates.append((expected, directory, packed, hashes))
    asset_inputs.check_batch_sources(candidates, input_hashes, 'sound-bank')
    proofs, receipts = [], {}
    for expected, directory, packed, hashes in candidates:
        name = part_name(expected['part'])
        write_if_changed(root / 'build/us/sound-bank/parts' / (name + '.bin'), packed)
        proofs.append({**expected, 'source_inputs': hashes, 'stored_sha256': sha256(packed), 'matches_original': True})
        receipts[name] = asset_receipts.part_record(
            output=f'build/us/sound-bank/parts/{name}.bin', payload=packed, source_inputs=hashes,
            input_directory=input_directory(expected['part']), extent=expected)
    asset_receipts.write(root, 'sound-bank', __file__, receipts)
    result = {'part_count': len(proofs), 'stored_bytes': sum(len(p) for _, _, p, _ in candidates),
              'parts': proofs, 'verification': 'typed_records_and_independent_rom_bytes', 'matches_original': True}
    write_if_changed(root / 'build/us/sound-bank/batch.json', (json.dumps(result, indent=2) + '\n').encode())
    return result


def main(argv=None):
    import argparse
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest='command', required=True)
    commands.add_parser('build-parts')
    commands.add_parser('recover').add_argument('--part', required=True)
    args = parser.parse_args(argv)
    try:
        if args.command == 'recover':
            print(json.dumps(recover_inputs(args.part), indent=2))
        else:
            proof = build_parts()
            print(f"Verified {proof['part_count']} sound-bank parts: {proof['stored_bytes']} ROM bytes")
    except (ValueError, OSError) as error:
        parser.exit(2, f'error: {error}\n')


if __name__ == '__main__':
    main()
