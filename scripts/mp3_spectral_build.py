"""Rebuild complete MPEG frame ranges from editable quantized coefficients."""
from __future__ import annotations

from concurrent.futures import ProcessPoolExecutor
import hashlib
import json
import re
import struct
import tempfile
from pathlib import Path

try:
    from scripts import asset_inputs, mp3_assets, mp3_bank, mp3_spectral_codec as codec, mp3_metadata_build as metadata, mp3_cue_build as cues
    from scripts import mp3_residue_build as residue, mp3_stuffing_build as stuffing
    from scripts import mp3_metadata_padding_build as padding
    from scripts import mp3_table_build, texture_build
    from scripts.build_files import write_if_changed, cached_sha256
    from scripts import asset_receipts
    from scripts.build_jobs import job_count
except ModuleNotFoundError:
    import asset_inputs, mp3_assets, mp3_bank, mp3_spectral_codec as codec, mp3_metadata_build as metadata, mp3_cue_build as cues
    import mp3_residue_build as residue, mp3_stuffing_build as stuffing
    import mp3_metadata_padding_build as padding
    import mp3_table_build, texture_build
    from build_files import write_if_changed, cached_sha256
    import asset_receipts
    from build_jobs import job_count

ROOT = Path(__file__).resolve().parent.parent
ROM_SHA1 = mp3_table_build.ROM_SHA1


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def part_name(index):
    return f'audio/mp3/streams/{index:04d}'


ENCODER_EXTRA_SOURCES = ('lib/libultrare/src/libultrare/mp3/decoder.c',)


def input_directory(index):
    return Path(f'build/assets/mp3-spectral/us/{index:04d}')


def raw_relative_name(index):
    # Both paths are generated from the reviewed integer entry index, never JSON.
    return f'../../../mp3-bank/us/streams/{index:04d}.mp3'


def reviewed_streams(root=ROOT):
    _, rom, _, family = mp3_assets.load_profile_mp3_assets('us', root / 'roms/baserom.us.z64')
    if hashlib.sha1(rom).hexdigest() != ROM_SHA1:
        raise ValueError('US spectral reconstruction ROM checksum mismatch')
    # Pin all four full consumers and prove the C codebooks against the original
    # external Huffman/lookup tables before interpreting any audio coefficients.
    checked, _, _ = mp3_table_build.reviewed_tables(root)
    if checked != rom:
        raise ValueError('MP3 decoder table reference differs from stream ROM')
    _, layout = mp3_assets.resolve_rom('us', root / 'roms/baserom.us.z64')
    cues.verify_consumers(rom, layout)
    padding.verify_reader(rom, layout)
    stuffing.verify_consumers(rom, layout)
    residue.verify_consumers(rom, layout)
    bank = mp3_bank.describe_bank(rom, family)
    expected_splits = [(bank['rom_start'], 'audio/mp3/index')] + sorted(
        (bank['rom_start'] + entry['offset'], 'audio/mp3/' + str(Path(entry['file']).with_suffix('')))
        for entry in bank['streams'] + bank['padding'])
    if mp3_bank.layout_bins(root / 'config/profiles/us.yaml') != expected_splits:
        raise ValueError('spectral stream YAML differs from original indexed storage')
    seed_sha = sha256((root / codec.SEED_SOURCE).read_bytes())
    selected = []
    for stream in family.streams:
        ranges, count, selected_count = codec.reviewed_ranges(stream.data)
        expected = {'schema_version': 1, 'profile': 'us', 'entry': stream.entry_index,
                    'rom_sha1': ROM_SHA1, 'rom_start': stream.rom_start, 'rom_end': stream.rom_end,
                    'original_sha256': sha256(stream.data), 'encoder': codec.FORMAT,
                    'seed_source_sha256': seed_sha, 'frame_count': count, 'selected_frames': selected_count,
                    'rom_ranges': [[stream.rom_start + start, stream.rom_start + end] for start, end in ranges]}
        selected.append((expected, stream.data))
    # Each reviewed tag owns exactly its uniform artist fill (RULING 4) and the derived title
    # remainder (ruling of 2026-12-24); anything else is a contract change.
    padding.verify_entries(selected)
    return rom, selected


def input_files(expected, records):
    # One complete semantic frame per line stays editable without multiplying
    # file size through per-coefficient indentation.
    source = '{"format":' + json.dumps(codec.FORMAT) + ',"frames":[\n'
    source += ',\n'.join(json.dumps(frame, separators=(',', ':')) for frame in records['frames'])
    source += '\n]}\n'
    return {'manifest.json': (json.dumps(expected, indent=2) + '\n').encode(),
            'stream.json': source.encode()}


def input_error(directory, expected, reason):
    return ValueError(f'{directory}: {reason}. Inputs were preserved; restore the listed file or run '
                      f"./conker mp3-assets recover-spectral --entry {expected['entry']} "
                      'to back up and restore typed coefficients. Original MP3 files are never replaced.')


def input_hashes(directory, expected, *, include_metadata=False, include_cues=False, include_stuffing=False,
                 include_padding=False):
    try:
        hashes = asset_inputs.manifest_hashes(directory, expected, ('manifest.json', 'stream.json'), 'MPEG coefficients')
        raw = raw_relative_name(expected['entry'])
        hashes[raw] = sha256((directory / raw).read_bytes())
        if hashes[raw] != expected['original_sha256']:
            raise ValueError('original MP3 input changed; restore it before spectral reconstruction')
        if include_metadata:
            reviewed = metadata.reviewed_tag((directory / raw).read_bytes(), expected)
            if reviewed is not None:
                relative = metadata.relative_directory(expected['entry'])
                hashes.update({(relative / name).as_posix(): digest for name, digest in
                               metadata.input_hashes(directory / relative, reviewed[0]).items()})
        if include_cues:
            reviewed = cues.reviewed_stream((directory / raw).read_bytes(), expected)
            if reviewed is not None:
                relative = cues.relative_directory(expected['entry'])
                hashes.update({(relative / name).as_posix(): digest for name, digest in
                               cues.input_hashes(directory / relative, reviewed[0]).items()})
        if include_padding:
            reviewed = padding.reviewed_padding((directory / raw).read_bytes(), expected)
            if reviewed is not None:
                relative = padding.relative_directory(expected['entry'])
                hashes.update({(relative / name).as_posix(): digest for name, digest in
                               padding.input_hashes(directory / relative, reviewed[0]).items()})
        # The bank fill rule is a source only of streams whose fill window is credited.
        if include_stuffing and stuffing.reviewed_stream((directory / raw).read_bytes(), expected)['window']:
            relative = stuffing.RELATIVE_DIRECTORY
            hashes.update({(relative / name).as_posix(): digest for name, digest in
                           stuffing.input_hashes(directory / relative).items()})
        return hashes
    except (metadata.InputError, cues.InputError, stuffing.InputError, padding.InputError):
        raise
    except (OSError, ValueError) as error:
        raise input_error(directory, expected, str(error)) from error


CACHE_MAGIC = b'MP3SPANS\x01'


def prune_legacy_cache(directory):
    """Remove only receipts and abandoned temp files from the old cache format.

    Run before starting workers. New writers use a different temporary prefix,
    so another current builder's in-flight writes are never swept here.
    """
    if directory.exists():
        for path in directory.iterdir():
            if path.is_file() and (re.fullmatch(r'[0-9a-f]{64}\.json', path.name)
                                   or re.fullmatch(r'tmp[a-z0-9_]{8}', path.name)):
                path.unlink(missing_ok=True)


def encoded_spans(records, expected, hashes, include_partial, cache_directory=None):
    """Keep one atomic binary cache entry per stream/mode, replacing old revisions."""
    def encode():
        return codec.encode_stream(records, include_partial=True) if include_partial else codec.encode_stream(records)
    if cache_directory is None:
        return encode()
    entry = expected['entry']
    if type(entry) is not int or entry < 0:
        raise ValueError('invalid spectral cache stream index')
    implementation = {p: cached_sha256(ROOT / 'scripts' / p) for p in
                      ('mp3_spectral_build.py', 'mp3_spectral_codec.py', 'mp3_table_codec.py',
                       'mp3_assets.py', 'build_files.py')}
    identity = {'sources': hashes, 'expected': expected, 'partial': include_partial,
                'implementation': implementation}
    path = cache_directory / f'{entry:04d}-{"partial" if include_partial else "full"}.cache'
    try:
        raw = path.read_bytes()
        if not raw.startswith(CACHE_MAGIC):
            raise ValueError('invalid spectral cache format')
        start = len(CACHE_MAGIC) + 4
        length = struct.unpack('>I', raw[len(CACHE_MAGIC):start])[0]
        receipt = json.loads(raw[start:start + length])
        payload = raw[start + length:]
        if receipt['identity'] == identity and sha256(payload) == receipt['sha256']:
            spans, cursor = [], 0
            for offset, size in receipt['spans']:
                if type(offset) is not int or type(size) is not int or offset < 0 or size <= 0:
                    raise ValueError('invalid cached spectral span')
                spans.append((offset, payload[cursor:cursor + size])); cursor += size
            if cursor == len(payload):
                return spans
    except (OSError, ValueError, KeyError, TypeError, struct.error):
        pass
    spans = encode()
    payload = b''.join(data for _, data in spans)
    receipt = {'identity': identity, 'spans': [[offset, len(data)] for offset, data in spans],
               'sha256': sha256(payload)}
    header = json.dumps(receipt, separators=(',', ':')).encode()
    cache_directory.mkdir(parents=True, exist_ok=True)
    temporary_path = None
    try:
        with tempfile.NamedTemporaryFile(mode='wb', prefix='.spectral-', suffix='.tmp',
                                         dir=cache_directory, delete=False) as temporary:
            temporary_path = Path(temporary.name)
            temporary.write(CACHE_MAGIC + struct.pack('>I', len(header)) + header)
            temporary.write(payload)
        # One file keeps metadata and bytes consistent even with concurrent readers.
        temporary_path.replace(path)
    finally:
        if temporary_path is not None:
            temporary_path.unlink(missing_ok=True)
    return spans


def packed_stream(directory, expected, *, include_partial=False, cache_directory=None, include_metadata=False, include_cues=False,
                  include_stuffing=False, include_residue=False, include_padding=False):
    if include_residue and not include_partial:
        raise ValueError('block residue is derived from the regenerated stream spans')
    if include_padding and not include_metadata:
        raise ValueError('MP3 tag padding is placed by the tag text source; enable metadata composition')
    sources = dict(include_metadata=include_metadata, include_cues=include_cues, include_stuffing=include_stuffing,
                   include_padding=include_padding)
    before = input_hashes(directory, expected, **sources)
    try:
        records = json.loads((directory / 'stream.json').read_text())
        spans = encoded_spans(records, expected, before, include_partial, cache_directory)
        if len(records['frames']) != expected['frame_count']:
            raise ValueError('MPEG frame count differs from original stream')
        ranges = [[expected['rom_start'] + start, expected['rom_start'] + start + len(data)] for start, data in spans]
        original = (directory / raw_relative_name(expected['entry'])).read_bytes()
        wanted_ranges = expected['rom_ranges']
        if include_partial:
            old_ranges, count, selected = codec.reviewed_ranges(original)
            if ([[expected['rom_start'] + a, expected['rom_start'] + z] for a, z in old_ranges] != wanted_ranges
                    or count != expected['frame_count'] or selected != expected['selected_frames']):
                raise ValueError('MPEG original full-frame contract changed')
            extra_ranges, _, _ = codec.reviewed_ranges(original, include_partial=True)
            wanted_ranges = [[expected['rom_start'] + a, expected['rom_start'] + z] for a, z in extra_ranges]
        if ranges != wanted_ranges:
            raise ValueError('MPEG reconstructed ranges differ from reviewed physical frames')
        if include_metadata:
            reviewed = metadata.reviewed_tag(original, expected)
            if reviewed is not None:
                extra, _ = metadata.packed_tag(directory / metadata.relative_directory(expected['entry']), reviewed[0])
                spans = metadata.codec.merge([*spans, *extra])
        if include_cues:
            reviewed = cues.reviewed_stream(original, expected)
            if reviewed is not None:
                extra, _ = cues.packed_fields(directory / cues.relative_directory(expected['entry']), reviewed[0])
                spans = metadata.codec.merge([*spans, *extra])
        if include_padding:
            # Uniform artist fill after the tag's terminator (RULING 4); the tag text places it.
            reviewed = padding.reviewed_padding(original, expected)
            if reviewed is not None:
                extra, _ = padding.packed_padding(
                    directory / padding.relative_directory(expected['entry']), reviewed[0],
                    directory / metadata.relative_directory(expected['entry']), reviewed[2])
                spans = metadata.codec.merge([*spans, *extra])
            # Bytes after the title's terminator: derived from the tag text, no source of their own.
            reviewed = padding.reviewed_title(original, expected)
            if reviewed is not None:
                extra = padding.packed_title(
                    reviewed[0], directory / metadata.relative_directory(expected['entry']), reviewed[1])
                spans = metadata.codec.merge([*spans, *extra])
        if include_stuffing:
            # Zero stuffing after the last granule comes from the same typed
            # frames; a credited fill window also from the bank fill rule
            # (RULING 4). Merge rejects any overlap.
            reviewed = stuffing.reviewed_stream(original, expected)
            rule_directory = directory / stuffing.RELATIVE_DIRECTORY
            rule = stuffing.load_rule(rule_directory) if reviewed['window'] else None
            extra = stuffing.packed_tail(reviewed, records, rule, rule_directory)
            spans = metadata.codec.merge([*spans, *extra])
        if include_residue:
            # Keep this the last child. It has no input of its own: every byte repeats a
            # byte encoded above in this call, and a byte whose source was not encoded
            # above is not emitted. Children added before it extend it without any edit here.
            reviewed = residue.reviewed_stream(original, expected, [[a, a + len(data)] for a, data in spans])
            if reviewed is not None:
                spans = metadata.codec.merge([*spans, *residue.packed_residue(reviewed, records['frames'], spans)])
        packed = bytearray(original)
        if len(packed) != expected['rom_end'] - expected['rom_start']:
            raise ValueError('original MP3 input extent changed')
        # Bytes that no child above generated would come from this backing. With every child
        # enabled no reviewed US stream has any since the ruling of 2026-12-24.
        for start, payload in spans:
            packed[start:start + len(payload)] = payload
        if sha256(packed) != expected['original_sha256']:
            raise ValueError('MPEG coefficients no longer reconstruct original stream bytes')
    except (metadata.InputError, cues.InputError, stuffing.InputError, padding.InputError):
        raise
    except (OSError, ValueError) as error:
        raise input_error(directory, expected, str(error)) from error
    if input_hashes(directory, expected, **sources) != before:
        raise ValueError('MPEG inputs changed during packing')
    return bytes(packed), spans, before


def report_ranges(original, expected):
    ranges, _, _ = codec.reviewed_ranges(original, include_partial=True)
    reviewed = metadata.reviewed_tag(original, expected)
    if reviewed is not None:
        ranges += reviewed[0]['ranges']
    reviewed = cues.reviewed_stream(original, expected)
    if reviewed is not None:
        ranges += reviewed[0]['ranges']
    for reviewed in (padding.reviewed_padding(original, expected), padding.reviewed_title(original, expected)):
        if reviewed is not None:
            ranges += reviewed[0]['ranges']
    ranges += stuffing.reviewed_stream(original, expected)['ranges']
    merged = metadata.codec.merge([(a, original[a:z]) for a, z in ranges])
    ranges = [[a, a + len(data)] for a, data in merged]
    # Last, as in packed_stream: the residue follows the children listed above.
    reviewed = residue.reviewed_stream(original, expected, ranges)
    if reviewed is not None:
        merged = metadata.codec.merge([(a, original[a:z]) for a, z in ranges + reviewed['ranges']])
        ranges = [[a, a + len(data)] for a, data in merged]
    return ranges


def recover_inputs(entry, root=ROOT):
    _, selected = reviewed_streams(root)
    pair = next((pair for pair in selected if pair[0]['entry'] == entry), None)
    if pair is None:
        raise ValueError('MP3 entry is not in the reviewed stream inventory')
    expected, original = pair
    records = codec.decode_stream(original)
    backup = asset_inputs.recover_directory(root / input_directory(entry),
        root / 'build/assets/mp3-spectral/recovery/us', f'{entry:04d}-', input_files(expected, records))
    return {'entry': entry, 'input_directory': str(root / input_directory(entry)), 'backup_directory': backup}


def prepare_candidate(task):
    root, expected, original = task
    directory = root / input_directory(expected['entry'])
    if not directory.exists():
        records = codec.decode_stream(original)
        texture_build.publish_inputs(directory, input_files(expected, records))
    metadata.initialize(root, original, expected)
    cues.initialize(root, original, expected)
    padding.initialize(root, original, expected)
    packed, spans, hashes = packed_stream(directory, expected, include_partial=True,
                                          cache_directory=root / 'build/us/mp3-spectral/cache', include_metadata=True, include_cues=True,
                                          include_stuffing=True, include_residue=True, include_padding=True)
    if packed != original:
        raise ValueError('MPEG candidate differs from independent original stream')
    return expected, directory, packed, hashes


BATCH_SOURCES = dict(include_metadata=True, include_cues=True, include_stuffing=True, include_padding=True)


def reported_candidate(task):
    """One worker's candidate and the ranges its receipt reports."""
    candidate = prepare_candidate(task)
    expected, _, packed, _ = candidate
    return candidate, report_ranges(packed, expected)


def batch_hashes(task):
    directory, expected = task
    return input_hashes(directory, expected, **BATCH_SOURCES)


def build_parts(root=ROOT, entries=None):
    prune_legacy_cache(root / 'build/us/mp3-spectral/cache')
    _, selected = reviewed_streams(root)
    if entries is not None:
        requested = set(entries)
        if not requested <= {e['entry'] for e, _ in selected}:
            raise ValueError('requested MP3 entry is not in the reviewed inventory')
        selected = [(e, raw) for e, raw in selected if e['entry'] in requested]
    # Initialize the established raw inputs only through their existing builder;
    # it preserves existing files. These inputs back uncredited holes only.
    mp3_bank.build_bank(root / 'build/assets/mp3-bank/us', root / 'build/us/audio/asset_bank_16.bin')
    # One fill rule serves the whole bank: publish it before any stream worker starts.
    stuffing.initialize(root, selected)
    with ProcessPoolExecutor(max_workers=job_count()) as workers:
        reported = list(workers.map(reported_candidate, ((root, e, raw) for e, raw in selected)))
        candidates = [candidate for candidate, _ in reported]
        # Every source is read again only once the whole batch is packed; the workers share the reading.
        sources = dict(zip((expected['entry'] for expected, _, _, _ in candidates),
                           workers.map(batch_hashes, ((directory, expected) for expected, directory, _, _ in candidates))))
    asset_inputs.check_batch_sources(candidates, lambda directory, expected: sources[expected['entry']], 'MPEG spectral')
    proofs, receipts = [], {}
    for (expected, directory, packed, hashes), ranges in reported:
        name = part_name(expected['entry'])
        write_if_changed(root / 'build/us/mp3-spectral/parts' / (name + '.bin'), packed)
        physical = [[expected['rom_start'] + a, expected['rom_start'] + z] for a, z in ranges]
        proofs.append({**expected, 'rom_ranges': physical, 'source_inputs': hashes, 'matches_original': True,
                       'reconstructed_bytes': sum(end - start for start, end in physical)})
        receipts[name] = asset_receipts.part_record(
            output=f'build/us/mp3-spectral/parts/{name}.bin', payload=packed, source_inputs=hashes,
            input_directory=input_directory(expected['entry']),
            extent={'rom_start': expected['rom_start'], 'rom_end': expected['rom_end']},
            spans=[(a, packed[a:z]) for a, z in ranges])
    # A focused run adds its streams to the batch receipt; the encoder hash guards both.
    asset_receipts.write(root, 'mp3-spectral', __file__, receipts, extra=ENCODER_EXTRA_SOURCES,
                         merge=entries is not None)
    result = {'stream_count': len(proofs), 'reconstructed_bytes': sum(p['reconstructed_bytes'] for p in proofs),
              'verification': 'native_coefficients_and_linkable_original_streams', 'streams': proofs}
    # Focused runs have a distinct receipt so they cannot masquerade as a batch.
    receipt = 'batch.json' if entries is None else 'selected-' + '-'.join(str(i) for i in sorted(set(entries))) + '.json'
    write_if_changed(root / 'build/us/mp3-spectral' / receipt, (json.dumps(result, indent=2) + '\n').encode())
    return result


def main(argv=None):
    import argparse
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest='command', required=True)
    commands.add_parser('build-parts').add_argument('--entry', type=int, action='append')
    commands.add_parser('recover').add_argument('--entry', type=int, required=True)
    args = parser.parse_args(argv)
    try:
        if args.command == 'recover':
            print(json.dumps(recover_inputs(args.entry), indent=2))
        else:
            proof = build_parts(entries=args.entry)
            print(f"Verified {proof['stream_count']} coefficient-built MP3 streams: "
                  f"{proof['reconstructed_bytes']} reconstructed ROM bytes; opaque ranges excluded")
    except (OSError, ValueError) as error:
        parser.exit(2, f'error: {error}\n')


if __name__ == '__main__':
    main()
