"""Main data after the final granule of a US MPEG Layer III stream.

Layer III main data is one byte sequence shared by all frames. A granule
starts ``main_data_begin`` bytes before its own frame's main data, on a byte
boundary, and spans ``part2_3_length`` bits; the native decoder reads nothing
else. Two kinds of main data after the last granule can belong to no granule,
whatever frame might follow:

* the alignment bits that complete the final granule's last byte, and
* every byte more than ``REACH_LIMIT`` bytes before the end of main data,
  because ``main_data_begin`` is an 8-bit field.

Both are zero stuffing, as between granules. This codec regenerates them from
the stream's typed frames; the granule bits that share the last byte come from
the typed coefficients. They have no source of their own and no fill value.

The remaining main data, at most the last ``REACH_LIMIT`` bytes, is the fill
window a further frame could still address. No code reads it and no
specification gives its content; the authoring encoder left it filled with one
16-bit word repeated from the window's first byte, low byte first, with an
unpaired last byte zero. Under maintainer RULING 4 (2026-12-20) the window is
generated from one typed rule, ``{"format", "fill_word"}``, whose only field is
that observed word. A window that does not follow the rule is not generated
and stays uncredited; it never makes the stream fail.
"""
from __future__ import annotations

try:
    from scripts import mp3_spectral_codec as spectral
except ModuleNotFoundError:
    import mp3_spectral_codec as spectral

# mp3dec_set_side_info (151F6FD0, decoder.c:2758) reads an 8-bit MPEG-2
# main_data_begin; mp3dec_decode_frame (151F78B4, decoder.c:2860) starts the
# granule at (position - main_data_begin) * 8. A frame therefore addresses at
# most 255 earlier main-data bytes, always from a byte boundary.
REACH_BITS = 8
REACH_LIMIT = (1 << REACH_BITS) - 1
PREFIX_BYTES = 13  # four header bytes and nine MPEG-2 mono side-info bytes
# The fill window's one typed field: a 16-bit word, stored low byte first.
FILL_FORMAT = 'conker-mp3-terminal-fill-v1'
WORD_BYTES = 2
RULE_FIELDS = {'format', 'fill_word'}
SCAN_FIELDS = {'header', 'side_info'}  # what original framing alone provides


def reservoir_layout(frames, fields=spectral.FRAME_FIELDS):
    """Typed headers and side information give every extent this codec uses.

    Returns ``(rows, total, starts, end_bit)``: one ``(physical, position,
    size)`` row per frame's main data, the stream's main-data byte count, each
    granule's first bit and the final granule's end bit. A frame with a
    missing or an unknown field is refused, as in the spectral encoder.
    """
    if not isinstance(frames, list) or not 1 <= len(frames) <= 100000:
        raise ValueError('MPEG stream has no typed frames')
    rows, physical, total = [], 0, 0
    for frame in frames:
        if not isinstance(frame, dict) or set(frame) != fields:
            raise ValueError('invalid MPEG frame source fields')
        # Both calls check the exact native schema and every field width.
        size = spectral.frame_size(frame['header']) - PREFIX_BYTES
        spectral.encode_side(frame['side_info'])
        rows.append((physical + PREFIX_BYTES, total, size))
        physical += PREFIX_BYTES + size + (9 if frame['header']['copyright'] else 0)
        total += size
    starts, end_bit = [], 0
    for frame, (_, position, _) in zip(frames, rows):
        side = frame['side_info']
        start = (position - side['main_data_begin']) * 8
        end = start + side['part2_3_length']
        if start < end_bit or end > total * 8:
            raise ValueError('MPEG granules overlap or exceed the bit reservoir')
        starts.append(start)
        end_bit = end
    return rows, total, starts, end_bit


def stuffing_extent(total, end_bit):
    """Main-data bytes ``[first, stop)`` that no granule can ever own.

    ``first`` is the byte holding the final granule's last bit when that byte
    is only partly used, otherwise the first byte after the granule. ``stop``
    is where a further frame's reach would begin: that frame's main data
    starts at ``total`` or later and it can point back ``REACH_LIMIT`` bytes.
    """
    return end_bit // 8, max((end_bit + 7) // 8, total - REACH_LIMIT)


def check_rule(rule):
    """The fill rule: exactly ``format`` and an integer ``fill_word`` in 0..65535."""
    if (type(rule) is not dict or set(rule) != RULE_FIELDS or rule['format'] != FILL_FORMAT
            or type(rule['fill_word']) is not int or not 0 <= rule['fill_word'] < 1 << (8 * WORD_BYTES)):
        raise ValueError('invalid MPEG terminal fill rule')
    return rule


def fill_window(fill_word, size):
    """``size`` window bytes: whole words from the window start, then zero."""
    word, window = fill_word.to_bytes(WORD_BYTES, 'little'), bytearray(size)
    for at in range(0, size - WORD_BYTES + 1, WORD_BYTES):
        window[at:at + WORD_BYTES] = word
    return bytes(window)


def shared_granule_bits(frames, starts, end_bit):
    """Typed coefficient bits of a partly used final byte, in its high bits."""
    first, used = divmod(end_bit, 8)
    if not used:
        return 0
    # Granules start on byte boundaries, so only the final one reaches the
    # byte in which it ends; encode_granule checks its declared bit length.
    bits = spectral.encode_granule(frames[-1])
    if starts[-1] > first * 8 or starts[-1] + len(bits) != end_bit:
        raise ValueError('MPEG final granule does not end in its shared byte')
    return int(bits[first * 8 - starts[-1]:].ljust(8, '0'), 2)


def physical_spans(rows, first, tail):
    """Split main-data bytes ``[first, first + len(tail))`` by physical frame."""
    spans, stop = [], first + len(tail)
    for physical, position, size in rows:
        begin, end = max(position, first), min(position + size, stop)
        if begin < end:
            spans.append((physical + begin - position, tail[begin - first:end - first]))
    return spans


def encode(records, rule=None):
    """Fresh bytes as ``(stream offset, bytes)`` spans, one per frame.

    Without ``rule`` only the zero stuffing; with a fill rule the window from
    the end of the stuffing to the end of main data follows it.
    """
    if (not isinstance(records, dict) or set(records) != {'format', 'frames'}
            or records['format'] != spectral.FORMAT):
        raise ValueError('invalid MPEG coefficient source schema')
    frames = records['frames']
    rows, total, starts, end_bit = reservoir_layout(frames)
    first, stop = stuffing_extent(total, end_bit)
    tail = bytearray(stop - first)
    if stop > first and end_bit % 8:
        tail[0] = shared_granule_bits(frames, starts, end_bit)
    if rule is not None:
        tail += fill_window(check_rule(rule)['fill_word'], total - stop)
    return physical_spans(rows, first, bytes(tail))


def scan(data):
    """Original framing only; coefficients are not interpreted here."""
    frames, positions, main, _ = spectral.scan_stream(data)
    rows, total, starts, end_bit = reservoir_layout(frames, SCAN_FIELDS)
    if [position for _, position, _ in rows] != positions or total != len(main):
        raise ValueError('MPEG reservoir layout differs from independent original framing')
    return frames, rows, bytes(main), starts, end_bit


def check_placement(frames, rows, starts):
    """Every granule starts at the earliest byte its frame can address.

    Whole stuffing bytes then exist only where the 8-bit field is saturated,
    which is the one situation this codec's zero bytes continue past the last
    frame. A stream assembled differently is refused, not credited.
    """
    previous_end = 0
    for frame, (_, position, _), start in zip(frames, rows, starts):
        if frame['side_info']['main_data_begin'] != min(REACH_LIMIT, position - (previous_end + 7) // 8):
            raise ValueError('MPEG granule placement differs from the reviewed reservoir rule')
        previous_end = start + frame['side_info']['part2_3_length']


def check_stuffing(main, end_bit):
    """Refuse original main data whose unownable bits are not zero.

    Only ``[first, stop)`` is checked. Bytes from ``stop`` on stay within a
    further frame's reach; no content of theirs is ever refused here.
    """
    first, stop = stuffing_extent(len(main), end_bit)
    used = end_bit % 8
    if used and main[first] & (0xFF >> used):
        raise ValueError('MPEG final granule is followed by a nonzero alignment bit')
    if any(main[(end_bit + 7) // 8:stop]):
        raise ValueError('MPEG main data beyond every frame reach is not zero stuffing')
    return first, stop


def observed_fill(window):
    """The fill word a window follows, ``None`` for one too short to hold a
    word, or ``False`` when the window follows no fill rule."""
    if len(window) < WORD_BYTES:
        return None if not any(window) else False
    word = int.from_bytes(window[:WORD_BYTES], 'little')
    return word if fill_window(word, len(window)) == window else False


def review_window(data):
    """The zero stuffing is checked as in ``review``; then the fill window.

    Returns ``(ranges, fill)``: ``fill`` is the observed word (``None`` when
    the window holds no whole word) and ``ranges`` cover the stuffing and the
    window, or ``fill`` is ``False`` and ``ranges`` cover the stuffing only.
    """
    frames, rows, main, starts, end_bit = scan(data)
    check_placement(frames, rows, starts)
    first, stop = check_stuffing(main, end_bit)
    fill = observed_fill(main[stop:])
    end = stop if fill is False else len(main)
    return [[start, start + len(payload)] for start, payload in physical_spans(rows, first, main[first:end])], fill


def review(data):
    """Stream ranges of the zero stuffing in one original stream, or a refusal."""
    frames, rows, main, starts, end_bit = scan(data)
    check_placement(frames, rows, starts)
    first, stop = check_stuffing(main, end_bit)
    return [[start, start + len(payload)] for start, payload in physical_spans(rows, first, main[first:stop])]


reviewed_ranges = review
