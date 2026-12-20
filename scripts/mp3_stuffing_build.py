"""Per-stream contract for the zero stuffing after a US MP3 stream's last granule.

This child of the spectral builder has no editable source of its own: the
stuffing follows from each stream's typed ``stream.json`` frames alone. It
pins the native consumers that prove the extent and checks every fresh encode
against the ranges reviewed from original framing.
"""
from __future__ import annotations
import hashlib
try:
    from scripts import mp3_stuffing_codec as codec, rzip_archive
    from scripts.model_character_alpha import checked_spans
except ModuleNotFoundError:
    import mp3_stuffing_codec as codec, rzip_archive
    from model_character_alpha import checked_spans

# Full native consumers: docs/evidence/data-layout/us_mp3_terminal_stuffing.md.
GAME_SPANS = (
    (0x151F63C4, 1452, 'bee3ab8e1948cb8fe0affce0ecf796d48da11511'),  # mp3dec00042238
    (0x151F6FD0, 2276, 'd4a87e1503b9aa3df58b23844aa5d77df4586473'),  # mp3dec_set_side_info
    (0x151F78B4, 1708, '39cedd0737490a6773bd582c2f3b340cc14c4867'),  # mp3dec_decode_frame
    (0x151F7F60, 296, '9777c5e04172afffce6922c7c6fd058b553ed636'),   # mp3main00043dd0
    (0x151F8088, 1340, '521427169b03cfa6030a524615602579979aff31'),  # mp3main_read_frame
)


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def verify_consumers(rom, layout):
    game = rzip_archive.game_archive(rom, layout['game_start'], layout['game_end'])
    return checked_spans(game.code, layout['game_vram'], GAME_SPANS)


def reviewed_stream(original, stream):
    """Stuffing ranges and their digest, from checked original framing."""
    if sha256(original) != stream['original_sha256']:
        raise ValueError('stuffing backing differs from the checked MP3 stream')
    ranges = codec.review(original)
    return {'entry': stream['entry'], 'stream_sha256': stream['original_sha256'], 'ranges': ranges,
            'fields_sha256': sha256(b''.join(original[start:end] for start, end in ranges))}


def packed_tail(expected, records):
    """Fresh stuffing bytes for one stream from its typed frames only."""
    spans = codec.encode(records)
    if ([[at, at + len(data)] for at, data in spans] != expected['ranges']
            or sha256(b''.join(data for _, data in spans)) != expected['fields_sha256']):
        raise ValueError('MPEG typed frames no longer reproduce the reviewed terminal stuffing')
    return spans
