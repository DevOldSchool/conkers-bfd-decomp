"""Per-stream contract and bank-wide fill rule for main data after a US MP3 stream's last granule.

This child of the spectral builder regenerates the zero stuffing from each
stream's typed ``stream.json`` frames alone, and the fill window a further
frame could still address from one typed rule shared by the whole bank
(``build/assets/mp3-stuffing/us/reservoir.json``, field ``fill_word``; credit
rests on maintainer RULING 4, 2026-12-20). It pins the native consumers that
prove both extents and checks every fresh encode against the ranges reviewed
from original framing.
"""
from __future__ import annotations
import functools
import hashlib
import json
from pathlib import Path
try:
    from scripts import mp3_stuffing_codec as codec, asset_inputs, rzip_archive, texture_build
    from scripts.model_character_alpha import checked_spans
except ModuleNotFoundError:
    import mp3_stuffing_codec as codec, asset_inputs, rzip_archive, texture_build
    from model_character_alpha import checked_spans

ROOT = Path(__file__).resolve().parent.parent
ROM_SHA1 = '4cbadd3c4e0729dec46af64ad018050eada4f47a'
# One rule serves the whole bank; no stream has a fill source of its own.
INPUT_DIRECTORY = Path('build/assets/mp3-stuffing/us')
RELATIVE_DIRECTORY = Path('../../../mp3-stuffing/us')  # from mp3-spectral/us/<entry>
SOURCE_NAMES = ('manifest.json', 'reservoir.json')
# Full native consumers: docs/evidence/data-layout/us_mp3_terminal_stuffing.md.
GAME_SPANS = (
    (0x151F63C4, 1452, 'bee3ab8e1948cb8fe0affce0ecf796d48da11511'),  # mp3dec00042238
    (0x151F6FD0, 2276, 'd4a87e1503b9aa3df58b23844aa5d77df4586473'),  # mp3dec_set_side_info
    (0x151F78B4, 1708, '39cedd0737490a6773bd582c2f3b340cc14c4867'),  # mp3dec_decode_frame
    (0x151F7F60, 296, '9777c5e04172afffce6922c7c6fd058b553ed636'),   # mp3main00043dd0
    (0x151F8088, 1340, '521427169b03cfa6030a524615602579979aff31'),  # mp3main_read_frame
)
MANIFEST = {'schema_version': 1, 'format': codec.FILL_FORMAT, 'profile': 'us', 'bank_index': 0x16,
            'rom_sha1': ROM_SHA1, 'reach_bits': codec.REACH_BITS, 'word_bytes': codec.WORD_BYTES,
            'consumers': [{'start': start, 'size': size, 'sha1': digest} for start, size, digest in GAME_SPANS]}


class InputError(ValueError):
    """Preserve fill-rule recovery guidance through the stream builder."""


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def verify_consumers(rom, layout):
    game = rzip_archive.game_archive(rom, layout['game_start'], layout['game_end'])
    return checked_spans(game.code, layout['game_vram'], GAME_SPANS)


@functools.lru_cache(maxsize=4)
def _reviewed_window(original):
    """``codec.review_window`` of one stream, kept for the few streams reviewed last.

    One build reviews a stream several times in a row: before and after its
    inputs are read, when it is packed and when it is reported. The review
    walks every frame and depends on nothing but these bytes.
    """
    ranges, fill = codec.review_window(original)
    return tuple((start, end) for start, end in ranges), fill


def reviewed_stream(original, stream):
    """Credited ranges, their digest and the window's fill, from checked original framing.

    ``window`` says whether the fill window follows a fill rule; when it does
    not, only the zero stuffing is credited and the window stays raw backing.
    ``fill_word`` is the word observed in the window (``None`` when it holds
    no whole word, or when it follows no rule).
    """
    if sha256(original) != stream['original_sha256']:
        raise ValueError('stuffing backing differs from the checked MP3 stream')
    kept, fill = _reviewed_window(bytes(original))
    ranges = [list(pair) for pair in kept]  # The caller's own lists; the kept ones never change.
    return {'entry': stream['entry'], 'stream_sha256': stream['original_sha256'], 'ranges': ranges,
            'fields_sha256': sha256(b''.join(original[start:end] for start, end in ranges)),
            'window': fill is not False, 'fill_word': None if fill is False else fill}


def reproduces(expected, spans):
    return ([[at, at + len(data)] for at, data in spans] == expected['ranges']
            and sha256(b''.join(data for _, data in spans)) == expected['fields_sha256'])


def packed_tail(expected, records, rule=None, rule_directory=None):
    """Fresh bytes for one stream from its typed frames and, for a credited window, the rule.

    When the frames still reproduce the contract with the reviewed fill word and
    only the rule's word differs, the rule is the cause: the error is the fill
    rule's ``InputError`` (recover-stuffing), not a frame error.
    """
    if expected['window'] and rule is None:
        raise ValueError('MPEG terminal fill window needs the bank fill rule')
    spans = codec.encode(records, rule if expected['window'] else None)
    if reproduces(expected, spans):
        return spans
    rule_differs = (expected['window'] and expected['fill_word'] is not None
                    and rule['fill_word'] != expected['fill_word'])
    if rule_differs and reproduces(expected, codec.encode(records, dict(rule, fill_word=expected['fill_word']))):
        reason = (f'fill_word {rule["fill_word"]:#06x} no longer reproduces the reviewed terminal fill window '
                  f'({expected["fill_word"]:#06x})')
        raise input_error(rule_directory, reason) if rule_directory is not None else ValueError(reason)
    raise ValueError('MPEG typed frames no longer reproduce the reviewed terminal stuffing'
                     + ('; the fill rule also differs (./conker mp3-assets recover-stuffing restores it)'
                        if rule_differs else ''))


def reviewed_rule(selected):
    """Every credited window must show the one rule the source will hold."""
    words = {reviewed_stream(original, stream)['fill_word'] for stream, original in selected} - {None}
    if len(words) > 1:
        raise ValueError('MP3 streams do not share one terminal fill word')
    if not words:
        return None
    return {'format': codec.FILL_FORMAT, 'fill_word': words.pop()}


def input_files(rule):
    return {'manifest.json': (json.dumps(MANIFEST, indent=2) + '\n').encode(),
            'reservoir.json': (json.dumps(codec.check_rule(rule), indent=2) + '\n').encode()}


def input_error(directory, reason):
    return InputError(f'{directory}: {reason}. Inputs were preserved; restore your files or run '
                      './conker mp3-assets recover-stuffing to back up and restore the reviewed fill rule.')


def input_hashes(directory):
    try:
        return asset_inputs.manifest_hashes(directory, MANIFEST, SOURCE_NAMES, 'MP3 terminal fill')
    except (OSError, ValueError) as error:
        raise input_error(directory, str(error)) from error


def load_rule(directory):
    try:
        return codec.check_rule(json.loads((directory / 'reservoir.json').read_bytes()))
    except (OSError, ValueError) as error:
        raise input_error(directory, str(error)) from error


def initialize(root, selected):
    """Publish once, before any stream worker starts; existing files are kept."""
    directory = root / INPUT_DIRECTORY
    if not directory.exists():
        rule = reviewed_rule(selected)
        if rule is not None:
            texture_build.publish_inputs(directory, input_files(rule))


def recover_inputs(root=ROOT):
    # reviewed_streams authenticates the whole ROM, the stream layout and every
    # MP3 consumer span, including the ones listed here, before any recovery.
    try:
        from scripts import mp3_spectral_build
    except ModuleNotFoundError:
        import mp3_spectral_build
    _, selected = mp3_spectral_build.reviewed_streams(root)
    rule = reviewed_rule(selected)
    if rule is None:
        raise ValueError('no MP3 stream has a terminal fill window to recover')
    backup = asset_inputs.recover_directory(root / INPUT_DIRECTORY,
        root / 'build/assets/mp3-stuffing/recovery', 'us-', input_files(rule))
    return {'input_directory': str(root / INPUT_DIRECTORY), 'backup_directory': backup}


def main(argv=None):
    import argparse
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('command', choices=('recover',))
    parser.parse_args(argv)
    try:
        print(json.dumps(recover_inputs(), indent=2))
    except (OSError, ValueError) as error:
        parser.exit(2, f'error: {error}\n')


if __name__ == '__main__':
    main()
