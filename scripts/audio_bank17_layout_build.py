"""Rebuild the US bank-17 index, entry alignment and S1 sequence table linker inputs."""
from __future__ import annotations

import hashlib
import json
from pathlib import Path

try:
    from scripts import asset_receipts, audio_bank17_layout as layout
    from scripts import audio_boundaries, model_assets, rzip_archive, sequence_build
    from scripts.build_files import write_if_changed
except ModuleNotFoundError:
    import asset_receipts, audio_bank17_layout as layout
    import audio_boundaries, model_assets, rzip_archive, sequence_build
    from build_files import write_if_changed

ROOT = Path(__file__).resolve().parent.parent
ROM_SHA1 = '4cbadd3c4e0729dec46af64ad018050eada4f47a'
FAMILY = 'audio-bank17-layout'
PARTS = Path('build/us/audio-bank17-layout/parts')


BLOCK = 1024
# Relative to layout.INPUT_DIRECTORY; receipts allow '..' for inputs of another family.
SEQUENCE_INPUTS = Path('../../sequence-build/us')


def part_name(name):
    return 'audio/bank17/' + name


def gap_bytes(payload, size):
    """The bytes between one sequence and the next four-byte boundary.

    What is known (maintainer ruling of 2026-12-23,
    docs/evidence/data-layout/us_unreconstructed_storage.md): no code reads
    them, since every sequence length ends before them, and in all 114 gaps of
    the US ROM they repeat the start of the sequence's own last 1,024-byte
    block. That is what a writer leaves when it flushes a 1,024-byte buffer and
    then rounds the file size up to four. The rule is observed, not specified.
    """
    tail = payload[BLOCK * (len(payload) // BLOCK):]
    if size != -len(payload) % 4 or not 0 < size <= len(tail):
        raise ValueError('sequence gap is not derivable from its last block')
    return tail[:size]


def sequence_gaps(expected, selected):
    """Gap parts after the sequences whose length is not a multiple of four."""
    rows = {row['entry']: row for row, _ in selected}
    base = expected['records'][layout.SEQUENCE_ENTRY][0]
    gaps = []
    for row in expected['sequences']:
        size = -row['length'] % 4
        if size:
            relative = row['offset'] + row['length']
            gaps.append(({'name': f'sequences/padding/{relative:08X}', 'offset': base + relative,
                          'size': size, 'sequence': row['index']}, rows[row['index']]))
    return gaps


def reviewed_layout(root=ROOT):
    """ROM contract, checked against the consumers, the YAML splits and the sequence family."""
    rom, selected = sequence_build.reviewed_sequences(root)
    if hashlib.sha1(rom).hexdigest() != ROM_SHA1:
        raise ValueError('US audio layout ROM checksum mismatch')
    _, rom_layout = model_assets.resolve_rom('us', root / 'roms/baserom.us.z64')
    game = rzip_archive.game_archive(rom, rom_layout['game_start'], rom_layout['game_end'])
    layout.verify_consumers(rom, game.code, rom_layout['game_vram'])
    start, end, splits = audio_boundaries.bank_layout(root / 'config/profiles/us.yaml')
    expected = layout.describe(rom, start, end)
    manifest, _ = layout.reviewed(expected)
    extents = {name: (begin, splits[i + 1][0] if i + 1 < len(splits) else end)
               for i, (begin, name) in enumerate(splits)}
    for part in manifest['parts']:
        begin = start + part['offset']
        if extents.get(part_name(part['name'])) != (begin, begin + part['size']):
            raise ValueError('audio layout YAML extent differs from the reviewed bank')
    sequences = {row['entry']: row for row, _ in selected}
    base = start + expected['records'][layout.SEQUENCE_ENTRY][0]
    for row in expected['sequences']:
        sequence = sequences.get(row['index'])
        if (sequence is None or sequence['original_sha256'] != row['sha256']
                or (sequence['rom_start'], sequence['rom_end'])
                != (base + row['offset'], base + row['offset'] + row['length'])):
            raise ValueError('sequence table disagrees with the reviewed sequence family')
    if len(sequences) != len(expected['sequences']):
        raise ValueError('sequence table and sequence family select different entries')
    gaps = sequence_gaps(expected, selected)
    for part, _ in gaps:
        begin = start + part['offset']
        if extents.get(part_name(part['name'])) != (begin, begin + part['size']):
            raise ValueError('sequence gap YAML extent differs from the reviewed bank')
    expected['gaps'] = gaps
    return rom, expected


def packed_parts(root, expected):
    """Fresh bytes and source hashes for every part."""
    directory = root / layout.INPUT_DIRECTORY
    before = layout.input_hashes(directory, expected)
    result = [(part, data, before) for part, data in layout.encoded(directory, expected)]
    for part, sequence in expected.get('gaps', ()):
        payload, own = sequence_build.packed_sequence(root / sequence_build.input_directory(sequence['entry']), sequence)
        result.append((part, gap_bytes(payload, part['size']), {**before, **gap_inputs(sequence, own)}))
    if layout.input_hashes(directory, expected) != before:
        raise ValueError('audio layout inputs changed during packing')
    return result


def gap_inputs(sequence, own):
    directory = SEQUENCE_INPUTS / f"{sequence['entry']:04d}"
    return {(directory / name).as_posix(): digest for name, digest in own.items()}


def part_hashes(root, expected, part):
    """Current hashes of every editable file one part reads."""
    hashes = layout.input_hashes(root / layout.INPUT_DIRECTORY, expected)
    if 'sequence' in part:
        sequence = next(row for gap, row in expected['gaps'] if gap['name'] == part['name'])
        hashes.update(gap_inputs(sequence, sequence_build.input_hashes(
            root / sequence_build.input_directory(sequence['entry']), sequence)))
    return hashes


def input_error(directory, reason):
    return ValueError(f'{directory}: {reason}. Inputs were preserved; restore your files or run '
                      './conker audio-assets recover-layout to back up this folder and restore '
                      'the reviewed sources.')


def build_parts(root=ROOT):
    rom, expected = reviewed_layout(root)
    directory = root / layout.INPUT_DIRECTORY
    layout.ensure_inputs(directory, expected)
    try:
        packed = packed_parts(root, expected)
    except (OSError, ValueError, KeyError, TypeError) as error:
        raise input_error(directory / layout.DIRECTORY, str(error)) from error
    for part, data, _ in packed:
        begin = expected['rom_start'] + part['offset']
        if data != rom[begin:begin + part['size']]:
            raise ValueError(f"audio layout part {part['name']} differs from independent original ROM bytes")
    receipts, proofs = {}, []
    for part, data, hashes in packed:
        name = part_name(part['name'])
        begin = expected['rom_start'] + part['offset']
        extent = {'rom_start': begin, 'rom_end': begin + part['size']}
        write_if_changed(root / PARTS / (name + '.bin'), data)
        receipts[name] = asset_receipts.part_record(
            output=PARTS / (name + '.bin'), payload=data, source_inputs=hashes,
            input_directory=layout.INPUT_DIRECTORY, extent=extent)
        proofs.append({'part': name, **extent, 'source_inputs': hashes, 'matches_original': True})
    asset_receipts.write(root, FAMILY, __file__, receipts)
    result = {'part_count': len(proofs), 'stored_bytes': sum(len(data) for _, data, _ in packed),
              'parts': proofs, 'verification': 'typed_tables_derived_entry_alignment_sequence_gaps_and_independent_rom_bytes',
              'matches_original': True}
    write_if_changed(root / 'build/us/audio-bank17-layout/batch.json',
                     (json.dumps(result, indent=2) + '\n').encode())
    return result


def recover_inputs(root=ROOT):
    _, expected = reviewed_layout(root)
    return layout.recover(root / layout.INPUT_DIRECTORY, expected,
                          root / 'build/assets/audio-bank17/recovery')


def main(argv=None):
    import argparse
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('command', choices=('build-parts', 'recover', 'list-parts'))
    args = parser.parse_args(argv)
    try:
        if args.command == 'recover':
            print(json.dumps(recover_inputs(), indent=2))
        elif args.command == 'list-parts':
            _, expected = reviewed_layout()
            print(' '.join(part_name(part['name']) for part in
                           [*layout.reviewed(expected)[0]['parts'], *(gap for gap, _ in expected['gaps'])]))
        else:
            proof = build_parts()
            print(f"Verified {proof['part_count']} bank-17 layout parts: {proof['stored_bytes']} ROM bytes")
    except (ValueError, OSError) as error:
        parser.exit(2, f'error: {error}\n')


if __name__ == '__main__':
    main()
