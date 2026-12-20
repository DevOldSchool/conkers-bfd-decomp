"""Stale transfer-block residue after the runtime end of a US MP3 stream.

Credited as a derived-fill family under the maintainer ruling of 2026-12-20
(docs/evidence/data-layout/us_mp3_block_residue.md, "Credit ruling"). The game
does not interpret these bytes and no public format describes them; the ruling
covers this ROM-fitted rule only.

The stored stream is longer than its MPEG frames (plus the ID3v1 record where
one is present). The extra bytes are what a fixed-size block buffer still held
when the authoring tool wrote its final blocks, before the L-command pass
inserted the nine-byte records and set the copyright flag of their frames:

* the pre-command stream is a LEAD_BYTES prefix followed by BLOCK_BYTES
  blocks, so block ``k`` starts at ``LEAD_BYTES + k * BLOCK_BYTES``;
* the block holding the real end is completed with the previous block in
  reverse byte order, a reflection about that block's start;
* a further partial block repeats the block before it.

The family has no input of its own, per stream or per family. Every residue
byte is a function of the freshly encoded real stream and the stored length.
The two block constants are properties of the stored population, recovered
from it without assuming them (see the record); they are not editable. A
residue byte whose source byte was not regenerated is not emitted.
"""
LEAD_BYTES = 4
BLOCK_BYTES = 1020
# ISO/IEC 13818-3 frame header, fourth byte: mode(2) mode_extension(2)
# copyright(1) original(1) emphasis(2). mp3main_continue_file reads an L
# record only after a frame with this flag, so the pre-command stream has it clear.
COPYRIGHT_BIT = 0x08


def plan(real_bytes, stored_bytes, *, lead=LEAD_BYTES, block=BLOCK_BYTES):
    """Describe the residue: block index, real bytes in it, reflected and repeated counts.

    ``lead`` and ``block`` exist for negative controls only; the builder never passes them.
    """
    if (type(real_bytes) is not int or type(stored_bytes) is not int
            or real_bytes < 0 or stored_bytes < real_bytes):
        raise ValueError('MP3 residue extent precedes the real stream end')
    if type(lead) is not int or type(block) is not int or lead < 0 or block < 1:
        raise ValueError('invalid MP3 block geometry')
    index, real_in_block = divmod(real_bytes - lead, block)
    boundary = lead + index * block
    result = {'block_index': index, 'boundary': boundary, 'real_in_block': real_in_block,
              'reflected_bytes': 0, 'repeated_bytes': 0}
    if stored_bytes == real_bytes:
        return result
    if index < 1:
        raise ValueError('MP3 residue has no complete previous block to reflect')
    if not real_in_block:
        raise ValueError('MP3 real stream ends at a block start; its residue is not defined')
    if stored_bytes > boundary + 2 * block:
        raise ValueError('MP3 residue extends beyond one repeated block')
    result['reflected_bytes'] = min(stored_bytes, boundary + block) - real_bytes
    result['repeated_bytes'] = max(0, stored_bytes - boundary - block)
    return result


def sources(real_bytes, stored_bytes, *, lead=LEAD_BYTES, block=BLOCK_BYTES):
    """Position in the real pre-command stream that each residue byte repeats."""
    boundary = plan(real_bytes, stored_bytes, lead=lead, block=block)['boundary']
    result = []
    for position in range(real_bytes, stored_bytes):
        if position >= boundary + block:
            position -= block                         # repeat of the block before
        if position >= real_bytes:
            position = 2 * boundary - 1 - position    # reversed previous block
        result.append(position)
    return result


def merge(spans):
    result = []
    for start, data in sorted(spans):
        if not data:
            raise ValueError('empty reconstructed residue range')
        if result and start < result[-1][0] + len(result[-1][1]):
            raise ValueError('overlapping reconstructed residue ranges')
        if result and start == result[-1][0] + len(result[-1][1]):
            at, previous = result[-1]; result[-1] = (at, previous + data)
        else:
            result.append((start, data))
    return result


def encode(image, stored_bytes, known=None, *, lead=LEAD_BYTES, block=BLOCK_BYTES):
    """Generate residue spans in pre-command coordinates from the real stream.

    ``known`` flags the real bytes that were regenerated; residue repeating any
    other byte is left out instead of being drawn from an original.
    """
    if not isinstance(image, (bytes, bytearray)) or (known is not None and len(known) != len(image)):
        raise ValueError('invalid MP3 real stream image')
    spans = []
    positions = sources(len(image), stored_bytes, lead=lead, block=block)
    for position, source in zip(range(len(image), stored_bytes), positions):
        if known is None or known[source]:
            spans.append((position, image[source:source + 1]))
    return merge(spans)


def decode(image, tail):
    """Accept only a tail that the block rule reproduces byte for byte; return its shape."""
    fresh = encode(bytes(image), len(image) + len(tail))
    if not tail:
        if fresh:
            raise ValueError('MP3 residue rule produced bytes for an empty tail')
    elif fresh != [(len(image), bytes(tail))]:
        raise ValueError('MP3 stream tail is not the reviewed block residue')
    return plan(len(image), len(image) + len(tail))


def source_image(frames, tag, spans):
    """Lay regenerated spans out as the pre-command stream.

    ``frames`` is ``[(stored_offset, size, has_command)]`` from typed headers,
    ``tag`` the stored offset of a 128-byte ID3v1 record or ``None``, ``spans``
    the freshly encoded ``(stored_offset, bytes)`` ranges. L records are
    dropped and the copyright flag of their frames is cleared. Returns the
    image, a per-byte regenerated flag and the stored offset of the real end.
    """
    parts, cursor = [], 0
    for offset, size, has_command in frames:
        if (type(offset) is not int or type(size) is not int or type(has_command) is not bool
                or offset != cursor or size < 4):
            raise ValueError('MP3 frames are not contiguous typed extents')
        parts.append((offset, size, has_command))
        cursor = offset + size + (9 if has_command else 0)
    if not parts:
        raise ValueError('MP3 stream has no frames')
    if tag is not None:
        if tag != cursor:
            raise ValueError('ID3v1 record does not start at the runtime audio end')
        parts.append((cursor, 128, False))
        cursor += 128
    image, known, starts = bytearray(), bytearray(), []
    for offset, size, has_command in parts:
        starts.append((offset, len(image), size))
        image.extend(bytes(size)); known.extend(bytes(size))
    at = 0
    for start, data in sorted(spans):
        end = start + len(data)
        while at < len(starts) and starts[at][0] + starts[at][2] <= start:
            at += 1
        index = at
        while index < len(starts) and starts[index][0] < end:
            offset, target, size = starts[index]
            low, high = max(start, offset), min(end, offset + size)
            if low < high:
                image[target + low - offset:target + high - offset] = data[low - start:high - start]
                known[target + low - offset:target + high - offset] = b'\x01' * (high - low)
            index += 1
    for (offset, size, has_command), (_, target, _) in zip(parts, starts):
        if has_command:
            image[target + 3] &= 0xFF ^ COPYRIGHT_BIT
    return bytes(image), bytes(known), cursor
