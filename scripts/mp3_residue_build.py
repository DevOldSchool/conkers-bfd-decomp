"""Derived block residue after the runtime end of reviewed US MP3 streams.

Credited under the 2026-12-20 ruling: see mp3_residue_codec.py. This child of the spectral
stream build has no editable input and no input directory. It is given the
ranges and the fresh bytes of whichever sibling children the stream builder
composed in the same call and derives the residue from those bytes alone.
"""
from __future__ import annotations
import hashlib
try:
    from scripts import mp3_residue_codec as codec, mp3_spectral_codec as spectral, rzip_archive
    from scripts import mp3_metadata_build as metadata
    from scripts.model_character_alpha import checked_spans
except ModuleNotFoundError:
    import mp3_residue_codec as codec, mp3_spectral_codec as spectral, rzip_archive
    import mp3_metadata_build as metadata
    from model_character_alpha import checked_spans

# Every nonempty bank-16 index slot; the nine empty slots have no stream.
EMPTY_SLOTS = (81, 109, 120, 157, 159, 207, 304, 394, 396)
ENTRIES = tuple(index for index in range(462) if index not in EMPTY_SLOTS)
# Stored length and runtime end: docs/evidence/data-layout/us_mp3_block_residue.md.
MAIN_SPANS = (
    (0x8001263C, 172, 'f6ad9d222cfa0f41da6e1e301eb988304e7e0a9a'),
)
GAME_SPANS = (
    (0x151F2960, 584, '74aadcf8d5ba2966d309942aa17a294dd25a04e6'),
    (0x151F3C4C, 300, '9750a8e24b982adb20a6e2409ea664bce4186f13'),
    (0x151F8088, 1340, '521427169b03cfa6030a524615602579979aff31'),
    (0x151F85C4, 236, 'd9968272ac6ed79d6535b85a6530530db9fc86d2'),
    (0x151F86B0, 436, '07873affa142228a4e117b1993e2b16bee24b7e3'),
)


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def verify_consumers(rom, layout):
    main = checked_spans(rom, 0x80000000, MAIN_SPANS)
    game = rzip_archive.game_archive(rom, layout['game_start'], layout['game_end'])
    return {'main': main, 'game': checked_spans(game.code, layout['game_vram'], GAME_SPANS)}


def stored_frames(frames):
    """Physical frame extents from typed headers; a command follows a copyright frame."""
    result, offset = [], 0
    for frame in frames:
        size = spectral.frame_size(frame['header'])
        has_command = bool(frame['header']['copyright'])
        result.append((offset, size, has_command))
        offset += size + (9 if has_command else 0)
    return result


def runtime_stop(tail):
    """Bytes mp3main_read_frame inspects before it returns 0 on this storage.

    The reader takes one byte at a time, returns 0 unless it is 0xff or 0xf3,
    and accepts a header only after 0xff followed by one of those two values.
    Returns the inspected count, or None if the tail would start a frame.
    """
    synced = False
    for count, value in enumerate(tail, 1):
        if value not in (0xFF, 0xF3):
            return count
        if synced:
            return None
        synced = value == 0xFF
    return len(tail)


def reviewed_stream(original, stream, covered):
    """Reviewed residue contract of one stream, or None if nothing can be derived.

    ``covered`` lists the stored ``[start, end)`` ranges the sibling children
    regenerate in this build. The caller owns that list, so the contract
    follows whichever children are composed and cannot drift from them. The
    stored length and the tag offset are taken from ``original``, the checked
    ROM-derived backing, exactly as the sibling children take their extents.
    """
    index = stream['entry']
    if index not in ENTRIES:
        return None
    if sha256(original) != stream['original_sha256']:
        raise ValueError('residue backing differs from the checked MP3 stream')
    scanned, _, _, audio_end = spectral.scan_stream(original)
    frames = stored_frames(scanned)
    tag = metadata.reviewed_tag(original, stream)
    if (tag is not None) != (original[audio_end:audio_end + 3] == b'TAG'):
        raise ValueError('ID3v1 record at the audio end is not a reviewed metadata entry')
    tag_offset = None if tag is None else tag[0]['tag_offset']
    image, known, real_end = codec.source_image(frames, tag_offset, [(0, original)])
    shift = real_end - len(image)
    if not all(known) or shift != 9 * sum(1 for _, _, has_command in frames if has_command):
        raise ValueError('MP3 real stream is not completely laid out')
    if runtime_stop(original[audio_end:]) is None:
        raise ValueError('MP3 frame reader would accept the storage after the audio end')
    layout = codec.decode(image, original[real_end:])
    covered = [list(pair) for pair in covered]
    if any(type(a) is not int or type(z) is not int or a < 0 or z <= a or z > real_end for a, z in covered):
        raise ValueError('regenerated sibling range lies outside the real stream')
    partial, partial_known, _ = codec.source_image(frames, tag_offset, [(a, original[a:z]) for a, z in covered])
    spans = [(at + shift, data) for at, data in
             codec.encode(partial, len(original) - shift, partial_known)]
    if not spans:
        return None
    for at, data in spans:
        if original[at:at + len(data)] != data:
            raise ValueError('block residue does not reproduce the original tail')
    return {'entry': index, 'stream_sha256': stream['original_sha256'], 'stored_bytes': len(original),
        'tag_offset': tag_offset, 'real_end': real_end, 'command_bytes': shift,
        'block_index': layout['block_index'], 'real_in_block': layout['real_in_block'],
        'reflected_bytes': layout['reflected_bytes'], 'repeated_bytes': layout['repeated_bytes'],
        'ranges': [[at, at + len(data)] for at, data in spans],
        'fields_sha256': sha256(b''.join(data for _, data in spans))}


def generated(frames, tag_offset, stored_bytes, spans):
    """Fresh residue spans in stored coordinates from typed frames and fresh sibling spans."""
    image, known, real_end = codec.source_image(stored_frames(frames), tag_offset, spans)
    shift = real_end - len(image)
    return real_end, [(at + shift, data) for at, data in
                      codec.encode(image, stored_bytes - shift, known)]


def packed_residue(expected, frames, spans):
    """Derive the residue from this build's freshly encoded spans, never from the original."""
    real_end, fresh = generated(frames, expected['tag_offset'], expected['stored_bytes'], spans)
    if real_end != expected['real_end']:
        raise ValueError('MP3 real stream end moved')
    if ([[at, at + len(data)] for at, data in fresh] != expected['ranges']
            or sha256(b''.join(data for _, data in fresh)) != expected['fields_sha256']):
        raise ValueError('freshly encoded MP3 stream no longer reproduces the reviewed block residue')
    return fresh
