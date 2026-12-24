"""Editable uniform fill after terminated fields in reviewed US MP3 source tags.

A child of the MP3 metadata source (``mp3_metadata_build``): the tag text
decides where a fill starts, this source names the character that fills it.
Only a remainder that is one repeated printable character is owned here.

The bytes after the title's terminator are derived without any source of their
own (``codec.title_remainder``, maintainer ruling of 2026-12-24): one constant
shared by all reviewed entries, then characters of the tag's typed artist text.
"""
from __future__ import annotations
import hashlib
import json
from pathlib import Path
try:
    from scripts import mp3_metadata_padding_codec as codec, mp3_metadata_build as metadata
    from scripts import asset_inputs, texture_build, rzip_archive
    from scripts.model_character_alpha import checked_spans
except ModuleNotFoundError:
    import mp3_metadata_padding_codec as codec, mp3_metadata_build as metadata
    import asset_inputs, texture_build, rzip_archive
    from model_character_alpha import checked_spans

ROOT = Path(__file__).resolve().parent.parent


class InputError(ValueError):
    """Preserve the padding-specific recovery action through parent builders."""


# The reviewed metadata entries whose artist ends with a NUL followed by
# spaces up to the field width. Their title also ends with a NUL; the 21 bytes
# after it follow codec.title_remainder. Entries 118, 119, 141, 142 and 175 fill
# every field with text and have neither.
ENTRIES = (
    7, 18, 19, 20, 21, 28, 125, 126, 127, 128, 129, 131, 134, 135, 136, 139,
    140, 143, 144, 146, 148, 155, 156, 158, 160, 161, 162, 163, 164, 165, 166, 168,
    170, 171, 174, 176, 177, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189,
    202, 204, 206, 208, 209, 210, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221,
    222, 223, 225, 227, 228, 229, 230, 231, 232, 233, 235, 236, 237, 238, 239, 240,
    241, 243, 244, 245, 246, 247, 248, 249, 250, 251, 253, 254, 255, 256, 257, 260,
    261, 262, 263, 264, 265, 266, 267, 268, 269, 270, 271, 272, 273, 274, 275, 276,
    277, 279, 280, 281, 282, 283, 284, 285, 286, 287, 290, 291, 292, 294, 296, 297,
    298, 299, 300, 301, 302, 303, 305, 306, 307, 308, 310, 311, 312, 313, 314, 315,
    316, 317, 318, 319, 320, 321, 322)


# No native code interprets a tag. These are the two routines that bound what
# the game can read from a stream: mp3main_read_frame returns 0 at the first
# byte that is neither 0xFF nor 0xF3 (a tag starts with 'T'), and
# mp3_handle_dma clamps every read to the indexed stream size.
# lib/libultrare/src/libultrare/mp3/main.c, playback.c.
READER_SPANS = (
    (0x151F3C4C, 300, '9750a8e24b982adb20a6e2409ea664bce4186f13'),
    (0x151F8088, 1340, '521427169b03cfa6030a524615602579979aff31'),
)


def sha256(data):
    return hashlib.sha256(data).hexdigest()


# The reviewed US scope: every entry owns one range, the fill of this field.
REVIEWED_FIELDS = ('artist',)
REVIEWED_FILL_BYTES = 15
REVIEWED_TITLE_RANGE = (12, 33)


def verify_reader(rom, layout):
    game = rzip_archive.game_archive(rom, layout['game_start'], layout['game_end'])
    return checked_spans(game.code, layout['game_vram'], READER_SPANS)


def verify_entries(selected):
    """Pin the reviewed scope against the checked US streams.

    ``selected`` is ``mp3_spectral_build.reviewed_streams()[1]``. Each of the
    151 entries must own exactly one range: the 15-byte artist fill that ends
    where the album field begins. A stream that owns less, more or another
    field is a contract change and stops the build. So is a stream whose 21
    bytes after the title's terminator do not follow the derived rule.
    """
    total = 0
    for expected, original in selected:
        if expected['entry'] not in ENTRIES:
            continue
        reviewed = reviewed_padding(original, expected)
        if reviewed is None:
            raise ValueError(f"MP3 entry {expected['entry']} has no uniform field fill")
        manifest, record, _ = reviewed
        at = manifest['tag_offset']
        if (tuple(record['fields']) != REVIEWED_FIELDS
                or manifest['ranges'] != [[at + 63 - REVIEWED_FILL_BYTES, at + 63]]):
            raise ValueError(f"MP3 entry {expected['entry']} does not own exactly its artist fill")
        title = reviewed_title(original, expected)
        if title is None or title[0]['ranges'] != [[at + end for end in REVIEWED_TITLE_RANGE]]:
            raise ValueError(f"MP3 entry {expected['entry']} has a title remainder outside the reviewed rule")
        total += 1
    if total != len(ENTRIES):
        raise ValueError('reviewed MP3 field fill entries are missing from the stream set')
    start, end = REVIEWED_TITLE_RANGE
    return {'entries': total, 'bytes': total * REVIEWED_FILL_BYTES, 'title_bytes': total * (end - start)}


def input_directory(index):
    if type(index) is not int or index not in ENTRIES:
        raise ValueError('unsupported US metadata padding entry')
    return Path(f'build/assets/mp3-metadata-padding/us/{index:04d}')


def relative_directory(index):
    input_directory(index)
    return Path(f'../../../mp3-metadata-padding/us/{index:04d}')


def reviewed_padding(original, stream):
    """Return ``(manifest, fill record, tag manifest)``.

    Returns ``None`` when the entry is not reviewed or when its record has no
    uniform remainder after a terminator: such a record has nothing this
    source can own, and no source directory is created for it.
    """
    index = stream['entry']
    if index not in ENTRIES:
        return None
    reviewed = metadata.reviewed_tag(original, stream)
    if reviewed is None:
        raise ValueError('MP3 field fill entry has no reviewed metadata tag')
    tag_expected, tag = reviewed
    offset = tag_expected['tag_offset']
    record = codec.decode(original[offset:offset + codec.RECORD_SIZE])
    spans = codec.encode(record, tag)
    if not spans:
        return None
    expected = {'schema_version': 1, 'format': codec.FORMAT, 'entry': index,
        'stream_sha256': stream['original_sha256'], 'tag_offset': offset,
        'tag_fields_sha256': tag_expected['fields_sha256'],
        'ranges': [[offset + at, offset + at + len(data)] for at, data in spans],
        'padding_sha256': sha256(b''.join(data for _, data in spans))}
    return expected, record, tag_expected


def reviewed_title(original, stream):
    """Return ``(contract, tag manifest)`` of the derived title remainder.

    ``None`` when the entry is not reviewed, has no bytes after the title's
    terminator or holds other bytes there than the rule gives: those are not
    owned, and ``verify_entries`` stops the build if a reviewed entry has them.
    """
    if stream['entry'] not in ENTRIES:
        return None
    tag_expected, tag = metadata.reviewed_tag(original, stream)
    offset = tag_expected['tag_offset']
    try:
        spans = [(offset + at, data) for at, data in codec.title_remainder(tag)]
    except ValueError:
        return None
    if not spans or any(original[at:at + len(data)] != data for at, data in spans):
        return None
    return {'tag_offset': offset, 'ranges': [[at, at + len(data)] for at, data in spans],
            'title_sha256': sha256(b''.join(data for _, data in spans))}, tag_expected


def packed_title(expected, tag_directory, tag_expected):
    """Derive the title remainder from the tag text currently on disk."""
    before = metadata.input_hashes(tag_directory, tag_expected)
    try:
        tag = json.loads((tag_directory / 'tag.json').read_bytes())
        spans = [(expected['tag_offset'] + at, data) for at, data in codec.title_remainder(tag)]
        if ([[at, at + len(data)] for at, data in spans] != expected['ranges']
                or sha256(b''.join(data for _, data in spans)) != expected['title_sha256']):
            raise ValueError('tag text no longer reproduces the reviewed title remainder')
    except (OSError, ValueError) as error:
        raise metadata.input_error(tag_directory, tag_expected, str(error)) from error
    if metadata.input_hashes(tag_directory, tag_expected) != before:
        raise ValueError('MP3 metadata inputs changed during title derivation')
    return spans


def input_files(expected, record):
    return {'manifest.json': (json.dumps(expected, indent=2) + '\n').encode(),
            'padding.json': (json.dumps(record, indent=2) + '\n').encode()}


def input_hashes(directory, expected):
    try:
        return asset_inputs.manifest_hashes(directory, expected, ('manifest.json', 'padding.json'),
                                            'MP3 source metadata field fill')
    except (OSError, ValueError) as error:
        raise input_error(directory, expected, str(error)) from error


def input_error(directory, expected, reason):
    return InputError(f'{directory}: {reason}. Inputs were preserved; restore your files or run '
        f'./conker mp3-assets recover-metadata-padding --entry {expected["entry"]} to back up and restore the reviewed fill.')


def packed_padding(directory, expected, tag_directory, tag_expected):
    """Encode the fill against the tag text currently on disk.

    ``tag_directory``/``tag_expected`` are the metadata child's own source and
    manifest; its hashes are rechecked here so a concurrent text edit cannot
    move the fill unnoticed. The manifest ranges and hash decide which fields
    the source must name: a source that names fewer or more fields is refused.
    """
    before = input_hashes(directory, expected)
    tag_before = metadata.input_hashes(tag_directory, tag_expected)
    try:
        tag = json.loads((tag_directory / 'tag.json').read_bytes())
        record = json.loads((directory / 'padding.json').read_bytes())
        spans = [(expected['tag_offset'] + at, data) for at, data in codec.encode(record, tag)]
        ranges = [[at, at + len(data)] for at, data in spans]
        if (ranges != expected['ranges']
                or sha256(b''.join(data for _, data in spans)) != expected['padding_sha256']):
            raise ValueError('field fill no longer reproduces reviewed ranges')
    except (OSError, ValueError) as error:
        raise input_error(directory, expected, str(error)) from error
    if (input_hashes(directory, expected) != before
            or metadata.input_hashes(tag_directory, tag_expected) != tag_before):
        raise ValueError('MP3 metadata field fill inputs changed during packing')
    return spans, before


def initialize(root, original, stream):
    reviewed = reviewed_padding(original, stream)
    if reviewed is not None:
        expected, record, _ = reviewed
        directory = root / input_directory(stream['entry'])
        if not directory.exists():
            texture_build.publish_inputs(directory, input_files(expected, record))


def recover_inputs(index, root=ROOT):
    input_directory(index)
    # This authenticates the same whole ROM, full consumers and layout used by
    # coefficient reconstruction before recovering any fill source.
    try:
        from scripts import mp3_spectral_build
    except ModuleNotFoundError:
        import mp3_spectral_build
    _, selected = mp3_spectral_build.reviewed_streams(root)
    stream, original = next(pair for pair in selected if pair[0]['entry'] == index)
    reviewed = reviewed_padding(original, stream)
    if reviewed is None:
        raise ValueError('MP3 entry has no uniform field fill to recover')
    expected, record, _ = reviewed
    backup = asset_inputs.recover_directory(root / input_directory(index),
        root / 'build/assets/mp3-metadata-padding/recovery/us', f'{index:04d}-', input_files(expected, record))
    return {'entry': index, 'backup_directory': backup}


def main(argv=None):
    import argparse
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('command', choices=('list-entries', 'recover'))
    parser.add_argument('--entry', type=int)
    args = parser.parse_args(argv)
    if args.command == 'recover' and args.entry is None: parser.error('recover requires --entry')
    if args.command != 'recover' and args.entry is not None: parser.error('--entry is only valid for recover')
    try:
        if args.command == 'list-entries': print(' '.join(f'{index:04d}' for index in ENTRIES))
        else: print(json.dumps(recover_inputs(args.entry), indent=2))
    except (OSError, ValueError) as error:
        parser.exit(2, f'error: {error}\n')


if __name__ == '__main__':
    main()
