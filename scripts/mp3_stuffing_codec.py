"""Zero stuffing after the final granule of a US MPEG Layer III stream.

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
the typed coefficients. It has no source of its own and no fill value. The
main data a further frame could still address (at most the last 255 bytes) is
neither generated nor inspected.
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


def encode(records):
    """Fresh stuffing bytes as ``(stream offset, bytes)`` spans, one per frame."""
    if (not isinstance(records, dict) or set(records) != {'format', 'frames'}
            or records['format'] != spectral.FORMAT):
        raise ValueError('invalid MPEG coefficient source schema')
    frames = records['frames']
    rows, total, starts, end_bit = reservoir_layout(frames)
    first, stop = stuffing_extent(total, end_bit)
    tail = bytearray(stop - first)
    if stop > first and end_bit % 8:
        tail[0] = shared_granule_bits(frames, starts, end_bit)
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

    Only ``[first, stop)`` is inspected. Bytes from ``stop`` on stay within a
    further frame's reach; they are left to raw backing and never read here.
    """
    first, stop = stuffing_extent(len(main), end_bit)
    used = end_bit % 8
    if used and main[first] & (0xFF >> used):
        raise ValueError('MPEG final granule is followed by a nonzero alignment bit')
    if any(main[(end_bit + 7) // 8:stop]):
        raise ValueError('MPEG main data beyond every frame reach is not zero stuffing')
    return first, stop


def review(data):
    """Stream ranges of the stuffing in one original stream, or a refusal."""
    frames, rows, main, starts, end_bit = scan(data)
    check_placement(frames, rows, starts)
    first, stop = check_stuffing(main, end_bit)
    return [[start, start + len(payload)] for start, payload in physical_spans(rows, first, main[first:stop])]


reviewed_ranges = review
