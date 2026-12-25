"""Flat source images whose row pitch the stored rows themselves measure.

IDs are runtime compressed-size-table IDs.  No recovered consumer names these
resources; the contract claims complete stored source images only (maintainer
RULING 1, 2026-12-20, and RULING 7, 2026-12-21; 3425 also needs the ruling of
2026-12-23, which lifts its RULING 5 hold on the measured row pitch; 4179 and
4245 were held by their image review until the ruling of 2026-12-24).

Textures of this game store odd rows with the two halves of every 64-bit TMEM
word exchanged (every 128-bit pair for 32-bit texels).  Neighbouring texels of
a picture are similar, so for each stored word the joins inside it say whether
the word is as drawn or exchanged.  Along the payload that state flips exactly
at every row boundary, which reads the row pitch from the bytes.  A reading at
twice or half the pitch would need every second half-row, or row, stored in
the wrong order.  This is the evidence earlier passes lacked: they compared
vertical smoothness only, where a double-width reading of a tiling picture can
look plausible (REVIEW_REJECTED, DROPPED).

``row_pitch`` admits a committed pitch only when it is the strict best of every
possible pitch and of unswapped storage, carries at least two fifths of the evidence,
and when the per-row sign test for it has probability at most 2**-10 under
chance.  It says nothing about the texel format: many payloads also pass in
another format of the same row bytes.  Format evidence, per record kind:

* ``rgba16-opaque-alpha`` / ``rgba32-opaque-alpha``: the landed storage
  properties of texture_structured_sources.
* ``ci8-palette-domain``: with N distinct pixel bytes, the TLUT at payload end
  - 0x200 holds N distinct words in the used slots and one filler word in every
  unused slot.
* ``image-review``: RULING 7; a reviewer judged every alternative reading
  visibly wrong.  Only rows of the table, bound to their payload SHA-1.  Eight-
  and four-bit rows also pass ``nibble_evidence``: a low nibble that stays
  smooth where the high nibble steps is a separate alpha, which no proven I8
  image shows, and one that fits between its neighbours is its own texel, which
  no proven 8-bit image shows.  The check can only contradict a reading: an I8
  row is merely not contradicted, and I4 texels read as bytes, or an I8 image
  posterised to 16 levels, can look like IA8.  The image review decides those.

Evidence: docs/evidence/data-layout/us_texture_row_pitch.md.
"""
from __future__ import annotations

import hashlib
from fractions import Fraction
from math import comb

try:
    from scripts import (hud_assets as h, texture_assets as t, texture_indexed_sources as indexed,
                         texture_native, texture_structured_sources as structured)
except ModuleNotFoundError:
    import hud_assets as h
    import texture_assets as t
    import texture_indexed_sources as indexed
    import texture_native
    import texture_structured_sources as structured

FAMILY = 'row-pitch-source-image'
TLUT_BYTES = 512
CHANCE = Fraction(1, 1 << 10)
# Weakest admitted chain 0.456; a wrong-format reading of 4642 reaches 0.091.
AGREEMENT = Fraction(2, 5)
# Low-nibble step and midpoint ratio limits, calibrated on consumer-proven
# textures (see the evidence record); values between the step limits decide nothing.
IA8_STEP = Fraction(3)
I8_STEP = Fraction(5)
MIDPOINT = Fraction(4, 5)
BITS = {'rgba32': 32, 'rgba16': 16, 'ia16': 16, 'ia8': 8, 'i8': 8, 'ci8': 8, 'i4': 4, 'ia4': 4, 'ci4': 4}
KINDS = {'rgba16-opaque-alpha': 'rgba16', 'rgba32-opaque-alpha': 'rgba32',
         'ci8-palette-domain': 'ci8', 'image-review': None}
SCOPE = 'complete-stored-source-image-only; no-runtime-selection-placement-or-appearance-claim'

# resource, kind, format, width, height, SHA-1 of the payload
RECORDS = (
    (1, 'image-review', 'rgba32', 64, 16, 'd233cdf194e95fe2b2ae6efc43c0ca972858c4ef'),
    (97, 'image-review', 'i4', 128, 64, '63135030516ccfcbbd1168a952a8cb2e9e60d303'),
    (356, 'image-review', 'i4', 64, 128, '6f5a973251cc40c4c928f05c3de8e40607c3584f'),
    (470, 'image-review', 'rgba32', 32, 32, '20410679e6371a6d1e6fffc551110ce8d7db2247'),
    (734, 'image-review', 'rgba16', 32, 30, 'fae52bd077ed3f5ed5f46c376b0583e277a77e50'),
    (739, 'image-review', 'ia16', 32, 32, '5ad2ab5e3c29cd53ed7d7615a0b53528acc95596'),
    (752, 'image-review', 'i8', 32, 44, '45b1ccdc9c6e8a2f8b268430e6230bacff52a473'),
    (794, 'rgba16-opaque-alpha', 'rgba16', 64, 32, '972661b039d22266aaca004a2d148c321d22c49b'),
    (795, 'rgba16-opaque-alpha', 'rgba16', 64, 32, '607d36d34a3e37ae342672502369b277f161a821'),
    (796, 'rgba16-opaque-alpha', 'rgba16', 64, 32, '28d8f39717084f38aaf551db7ac98f2a5d51b5e9'),
    (797, 'rgba16-opaque-alpha', 'rgba16', 64, 32, 'c22662b05e2ce1021b2988a4a925292dfb8c30c1'),
    (865, 'rgba16-opaque-alpha', 'rgba16', 32, 64, '24d701f15b8c8c980d03b896fb8268019f2eeb7b'),
    (899, 'ci8-palette-domain', 'ci8', 48, 44, 'ecf17468af17df0b8c1974ea396576eaeeeadc85'),
    (979, 'ci8-palette-domain', 'ci8', 48, 44, '7f65d17eb56723fe03829d6fdb4552c2eebaa5b5'),
    (1354, 'image-review', 'rgba16', 44, 44, '9c1c6dbed13d7ccbfd8cc57f9778d3cdc1b72cb2'),
    (1532, 'ci8-palette-domain', 'ci8', 48, 44, '7ff8172f8ac2d1f38f88f282b4925eac4a7c532f'),
    (1819, 'image-review', 'ia8', 16, 64, '84ce992cbede8752884b0f40873c01eda1e8f170'),
    (1877, 'ci8-palette-domain', 'ci8', 16, 32, '58724da364261078a3bbfbe4a1b39c5ffdb425c5'),
    (2655, 'image-review', 'ia8', 64, 64, '26140d4a53bc45969d2a104703ddac9dcb63d44c'),
    (2656, 'image-review', 'i8', 64, 64, 'ca55c42c9179cd0acdf2c85f2aa92a0fd2bc6245'),
    (2658, 'image-review', 'ia8', 64, 64, '87386b20a674d92cf489fa7ce1441cb111883b27'),
    (2832, 'image-review', 'rgba32', 32, 32, '353664fad7fcc922ec78724ca8011860f5640615'),
    (2986, 'image-review', 'rgba16', 32, 44, '4552d7d72e97ed0eb3c82e45b81cbb5e249148e8'),
    (2987, 'image-review', 'rgba16', 32, 44, '3d18a4731f5fc21030fa72865059692bfa5f7a25'),
    (3079, 'ci8-palette-domain', 'ci8', 32, 64, '267b1e7a519e2d2086a20d27a069607015ab81ea'),
    (3185, 'rgba16-opaque-alpha', 'rgba16', 64, 32, '19a0f88562702432cb29176e33faef7a21c4c904'),
    (3300, 'image-review', 'rgba32', 32, 32, '3ca42411db61a762e9f276977277ee02345fe2f5'),
    (3303, 'image-review', 'ia8', 32, 32, '52d2d2031d4e3a0a6c3a3e12d2519c1dfa1ac0d2'),
    (3379, 'rgba16-opaque-alpha', 'rgba16', 64, 32, 'eb88980ca9b5a48eed800735b5a00147d3780a78'),
    (3380, 'rgba16-opaque-alpha', 'rgba16', 64, 32, '58ac611d336f5bebf8a16854840a6b7cb6bd0768'),
    (3381, 'rgba16-opaque-alpha', 'rgba16', 64, 32, '2547743114d432e8ff9ea2e38f0b7c75930669ad'),
    (3382, 'rgba16-opaque-alpha', 'rgba16', 64, 32, 'a741ea552a7cd8d1c6926ec63de47f9089d57c55'),
    (3425, 'rgba16-opaque-alpha', 'rgba16', 32, 64, '2ab89d7ccf9ca3f27dbdd9ba3bc9c3f17f69f4e4'),
    (3568, 'ci8-palette-domain', 'ci8', 48, 44, 'ed8bba468006fe3a1845cefb517a311cd3ee564f'),
    (3738, 'ci8-palette-domain', 'ci8', 16, 16, '75cf170d3b39c5b1a31957140332056b337f8769'),
    (3739, 'ci8-palette-domain', 'ci8', 32, 16, '445302e360ed7e62731d31928be385a4c68e4dd4'),
    (4033, 'ci8-palette-domain', 'ci8', 32, 32, 'f0b21bf29751c4d5122b588872051e661fc7a18a'),
    (4102, 'image-review', 'i8', 32, 32, '1c535215b80f78d44ebb95193fc2ab6149166929'),
    (4179, 'image-review', 'i8', 64, 64, '4facb54b29478ae559a2fb019bc9059a2c4f5fd5'),
    (4194, 'image-review', 'i8', 64, 64, '71d282a0218394dc7046e0ea3c44635de95fb4fe'),
    (4245, 'image-review', 'i4', 128, 64, '882c50d0ebbaf02810908481b9b0fb3f27bfae0f'),
    (4262, 'rgba16-opaque-alpha', 'rgba16', 64, 32, '05b29f358bf7c84c2d3b2abeb8d1b3cdda1313bd'),
    (4642, 'rgba32-opaque-alpha', 'rgba32', 32, 32, 'ca4604df925580233f19307d02eaa7c14f12c6d1'),
    (4643, 'rgba16-opaque-alpha', 'rgba16', 32, 32, '86b682e40ea784067ab5a6cd1fe26accbe7a1f69'),
    (7220, 'rgba16-opaque-alpha', 'rgba16', 64, 32, 'a05bbf3ca2a32e0d118055577bf00b08b6e876e0'),
    (7221, 'rgba16-opaque-alpha', 'rgba16', 64, 32, '38321c0730506ab7ba11a535927fb8766b837b8d'),
    (7222, 'rgba16-opaque-alpha', 'rgba16', 64, 32, '11bb5f7bea1da9b65896d95ffb4af8935390a117'),
    (7258, 'image-review', 'ia8', 64, 64, 'fc9ea549385539b34127e012f39d758032123d31'),
    (7259, 'image-review', 'rgba32', 16, 16, '03b0b4629de9baf2012e44b071776e7c44b23ae3'),
    (7694, 'image-review', 'rgba32', 32, 32, 'd229ced1cc59bf2f526923400f74b0dc70ff6249'),
    (7704, 'image-review', 'rgba32', 32, 32, 'd671e7622f52aeaef9959e67fee5e9201c86348e'),
)

# The reviewed image of each committed reading.  Alternatives for the
# image-review rows are recorded in the evidence record.
REVIEW = {
    1: 'grey streaks with one red, one blue, one black and one yellow marker texel block',
    97: 'carved wooden drawer front',
    356: 'horned stone relief',
    470: 'white concentric motion arcs with soft alpha',
    734: 'blue controller A button (upright in stored row order, inverted in the PNG)',
    739: 'soft white cloud puff',
    752: 'three soft dim grey crescents and a vertical band',
    794: 'orange-brown wall with a dark dripping edge',
    795: 'lamp glow on the 794 wall with three dark arches',
    796: 'the 794 wall without the glow',
    797: 'the 795 arches without the glow',
    865: 'brown bark with grass along one short edge',
    899: 'brass gong, 44 visible columns',
    979: 'riveted steel plate, 44 visible columns',
    1354: 'red crosshair in a circle, clean alpha bit',
    1532: 'orange and purple snail shell, 44 visible columns',
    1819: 'dim drop under a brighter, saturated alpha mask (pinned nibble counts)',
    1877: 'dark turned metal post',
    2655: 'corner glow; its alpha is separate diagonal streaks',
    2656: 'smooth diagonal light streaks',
    2658: 'dark opaque bars over translucent broken glass',
    2832: 'gold crown-shaped splash ring; alpha follows the ring',
    2986: 'brown leaf with veins',
    2987: 'green leaf with the 2986 veins',
    3079: 'pink fold with one red edge',
    3185: 'grey-green metal panel between a light edge and a dark groove',
    3300: 'white streaks with soft alpha',
    3303: 'white streaks like 3300, separate intensity and alpha',
    3379: 'grey stone tiles with square joints',
    3380: 'grey stone tiles, continues 3379',
    3381: 'the 3379 tiles in orange light',
    3382: 'the 3380 tiles in orange light',
    3425: 'vertical wood grain; maintainer ruling of 2026-12-23 lifts the RULING 5 hold',
    3568: 'orange field with a black hole and a diagonal slit, 44 visible columns',
    3738: 'blue-grey tube',
    3739: 'the 3738 tube with a blue end',
    4033: 'grey ribbed barrel shape on transparent black',
    4102: 'grey plaster with a light left edge',
    4179: 'black disc with a soft rim on white (ruling of 2026-12-24)',
    4194: 'white square with soft dark edges',
    4245: 'scattered soft dim specks; "star field" is a judgement (ruling of 2026-12-24)',
    4262: 'round yellow pebbles in shadow',
    4642: 'curled brown fur',
    4643: 'rippled sand',
    7220: 'blue veined surface',
    7221: 'the 7220 surface, second section',
    7222: 'the 7220 surface, third section',
    7258: 'cobweb corner; transparent background',
    7259: 'yellow swirl, soft alpha',
    7694: 'wire mesh, alpha follows the wires',
    7704: 'pink and red gore; alpha follows the shapes',
}

# Measured, but deliberately refused here.  3580, 3775 and 4679 fail a check of
# this module.  For 3580 the checks would even accept a wrong reading, I8 32x64,
# and refuse I4 64x64, so no reading of a held resource is ever proved here.
HELD = {
    1692: 'nibbles 0 and 1 only: I4 or IA4 silhouette; see texture_pinned_sources',
    1759: 'I4 discs or IA4 ring; see texture_pinned_sources',
    3580: 'I4 64x64 aeroplane; the nibble check refuses it and accepts the wrong I8 32x64; '
          'see texture_pinned_sources',
    3775: 'I4 64x128 parachutist, midpoint ratio 0.832 above the limit; see texture_pinned_sources',
    4679: 'row-pitch sign test above the chance limit (14 of 16 rows); see texture_pinned_sources',
}


def texels(payload: bytes, fmt: str) -> list[tuple[int, ...]]:
    """Channel tuples in stored order (indexed ones through their own TLUT)."""
    if fmt == 'ci8':
        palette = indexed.colors(indexed.tlut_words(payload, 'ci8'))
        return [tuple(palette[index]) for index in payload[:-TLUT_BYTES]]
    if fmt == 'ci4':
        palette = indexed.colors(indexed.tlut_words(payload, 'ci4'))
        return [tuple(palette[nibble]) for byte in payload[:-32] for nibble in (byte >> 4, byte & 15)]
    if fmt == 'rgba32':
        return list(zip(*(payload[k::4] for k in range(4))))
    if fmt == 'ia16':
        return list(zip(payload[0::2], payload[1::2]))
    if fmt == 'rgba16':
        words = [(high << 8) | low for high, low in zip(payload[0::2], payload[1::2])]
        return [(w >> 11 & 31, w >> 6 & 31, w >> 1 & 31, (w & 1) * 31) for w in words]
    if fmt == 'i8':
        return [(byte,) for byte in payload]
    if fmt == 'ia8':
        return [(byte >> 4, byte & 15) for byte in payload]
    if fmt == 'ia4':
        return [(nibble >> 1, nibble & 1) for byte in payload for nibble in (byte >> 4, byte & 15)]
    if fmt == 'i4':
        return [(nibble,) for byte in payload for nibble in (byte >> 4, byte & 15)]
    raise ValueError(f'unsupported row-pitch format: {fmt}')


def distance(a, b) -> int:
    return sum(abs(x - y) for x, y in zip(a, b))


def word_costs(points, fmt: str) -> tuple[list[int], list[int]]:
    """Per TMEM word: cost(exchanged) - cost(as stored), inside and to the next word."""
    size = (128 if fmt == 'rgba32' else 64) // BITS[fmt]
    half = size // 2
    inside, across = [], []
    for start in range(0, len(points) - size + 1, size):
        inside.append(distance(points[start + size - 1], points[start])
                      - distance(points[start + half - 1], points[start + half]))
        after = start + size
        across.append(distance(points[start + half - 1], points[after + half])
                      - distance(points[after - 1], points[after]) if after + size <= len(points) else 0)
    return inside, across


def row_costs(costs, pitch: int) -> list[list[int]]:
    inside, across = costs
    return [[inside[i] + (across[i] if i + 1 < start + pitch else 0) for i in range(start, start + pitch)]
            for start in range(0, len(inside) - pitch + 1, pitch)]


def agreement(rows, swapped: bool = True) -> Fraction:
    """Share of the evidence, -1..1, that agrees with alternating rows."""
    total = sum(abs(value) for row in rows for value in row)
    if not total:
        return Fraction(0)
    return Fraction(sum(value * (-1 if swapped and y % 2 else 1)
                        for y, row in enumerate(rows) for value in row), total)


def chance(rows) -> tuple[int, int, Fraction]:
    """(rows that agree, rows with evidence, probability of at least that many)."""
    sums = [(y, sum(row)) for y, row in enumerate(rows)]
    informative = [(y, value) for y, value in sums if value]
    agree = sum((value > 0) == (y % 2 == 0) for y, value in informative)
    count = len(informative)
    return agree, count, Fraction(sum(comb(count, k) for k in range(agree, count + 1)), 1 << count)


def measure(payload: bytes, fmt: str, width: int, height: int) -> dict | None:
    """The row-pitch numbers of one reading without the admission limits; None if undefined."""
    costs = word_costs(texels(payload, fmt), fmt)
    word_texels = (128 if fmt == 'rgba32' else 64) // BITS[fmt]
    count = len(costs[0])
    if width % word_texels or count != width // word_texels * height:
        return None
    pitch = width // word_texels
    committed = agreement(row_costs(costs, pitch))
    others = {'linear': agreement(row_costs(costs, count), swapped=False)}
    others.update((candidate * word_texels, agreement(row_costs(costs, candidate)))
                  for candidate in range(1, count // 2 + 1)
                  if count % candidate == 0 and candidate != pitch)
    rival = max(others, key=lambda key: others[key])
    agree, informative, probability = chance(row_costs(costs, pitch))
    return {'rows_agreeing': agree, 'rows_with_evidence': informative, 'agreement': committed,
            'next_pitch': rival, 'next_agreement': others[rival], 'chance': probability}


def recorded(measured: dict) -> dict:
    return {'rows_agreeing': measured['rows_agreeing'],
            'rows_with_evidence': measured['rows_with_evidence'],
            'agreement': f"{float(measured['agreement']):.3f}", 'next_pitch': measured['next_pitch'],
            'next_agreement': f"{float(measured['next_agreement']):.3f}"}


def row_pitch(payload: bytes, fmt: str, width: int, height: int) -> dict | None:
    """Evidence that rows of ``width`` texels are stored in TMEM order, or None."""
    measured = measure(payload, fmt, width, height) if height >= 8 else None
    if (measured is None or measured['agreement'] <= measured['next_agreement']
            or measured['agreement'] < AGREEMENT or measured['chance'] > CHANCE):
        return None
    return {'rule': 'odd-row word exchange alternates at this pitch', **recorded(measured)}


def nibble_measures(payload: bytes, fmt: str, width: int) -> tuple[int, Fraction, Fraction] | None:
    """(high-nibble steps, mean low-nibble change across them, midpoint ratio) of TMEM rows."""
    size = width * BITS[fmt] // 8
    rows = []
    for y in range(len(payload) // size):
        row = payload[y * size:(y + 1) * size]
        rows.append(b''.join(row[k + 4:k + 8] + row[k:k + 4] for k in range(0, size, 8)) if y % 2 else row)
    beside = [pair for row in rows for pair in zip(row, row[1:])]
    pairs = beside + [pair for above, row in zip(rows, rows[1:]) for pair in zip(above, row)]
    steps = [abs((a & 15) - (b & 15)) for a, b in pairs if a >> 4 != b >> 4]
    own = sum(2 * abs((a & 15) - (a >> 4)) for a, _ in beside)
    between = sum(abs(2 * (a & 15) - (a >> 4) - (b >> 4)) for a, b in beside)
    if len(steps) < 64 or not own:
        return None
    return len(steps), Fraction(sum(steps), len(steps)), Fraction(between, own)


def nibble_evidence(payload: bytes, fmt: str, width: int) -> dict | None:
    """What the low nibbles say about an i8, ia8 or i4 reading, or None if they do not support it."""
    measured = nibble_measures(payload, fmt, width)
    if measured is None:
        return None
    _, step, ratio = measured
    if fmt == 'i4':
        agrees = ratio <= MIDPOINT
    else:
        agrees = ratio > MIDPOINT and (step <= IA8_STEP if fmt == 'ia8' else step >= I8_STEP)
    return {'low_nibble_step': f'{float(step):.2f}', 'midpoint_ratio': f'{float(ratio):.3f}'} if agrees else None


def palette_domain(payload: bytes) -> dict | None:
    used = set(payload[:-TLUT_BYTES])
    words = indexed.tlut_words(payload, 'ci8')
    unused = {words[slot] for slot in range(256) if slot not in used}
    if (len(payload) <= TLUT_BYTES or not 2 <= len(used) < 256 or len(unused) != 1
            or len({words[slot] for slot in used}) != len(used)):
        return None
    return {'rule': 'used slots distinct, unused slots one filler', 'indices': len(used),
            'filler_word': f'0x{unused.pop():04X}'}


def reversible(contract: dict, payload: bytes) -> bool:
    """The texture family's PNG codecs restore every byte."""
    fmt, width, height = contract['format'], contract['width'], contract['height']
    if fmt not in ('i4', 'i8'):
        return structured.reversible(contract, payload)
    row = contract['row_layout']
    try:
        png = texture_native.encode_png(payload, fmt, row, width, height)
        return texture_native.decode_png(png, fmt, row, width, height) == payload
    except (ValueError, IndexError):
        return False


def packed_size(fmt: str, width: int, height: int) -> int:
    return width * height * BITS[fmt] // 8 + (TLUT_BYTES if fmt == 'ci8' else 0)


def validate_records(records=None, review=None) -> None:
    """Table invariants that need no ROM."""
    records = RECORDS if records is None else records
    review = REVIEW if review is None else review
    resources = [record[0] for record in records]
    if resources != sorted(set(resources)) or set(review) != set(resources):
        raise ValueError('row-pitch records must be unique, ordered and reviewed')
    held = sorted(set(resources) & set(HELD))
    if held:
        raise ValueError(f'row-pitch record {held[0]} is held: {HELD[held[0]]}')
    for resource, kind, fmt, width, height, digest in records:
        if (type(resource) is not int or kind not in KINDS or fmt not in BITS or fmt == 'ci4'
                or KINDS[kind] not in (None, fmt) or (kind == 'image-review' and fmt == 'ci8')
                or type(width) is not int or type(height) is not int or width <= 0 or height <= 0
                or type(digest) is not str or len(digest) != 40
                or any(c not in '0123456789abcdef' for c in digest)
                or not isinstance(review[resource], str) or not review[resource]):
            raise ValueError(f'invalid row-pitch record: {resource}')


def record_contract(record, payload: bytes | None) -> dict:
    """Prove one record against its payload, or raise."""
    resource, kind, fmt, width, height, digest = record
    if resource in HELD:
        raise ValueError(f'row-pitch record {resource} is held: {HELD[resource]}')
    if payload is None:
        raise ValueError(f'row-pitch texture {resource} is missing from the flat archive')
    if hashlib.sha1(payload).hexdigest() != digest:
        raise ValueError(f'row-pitch texture {resource} differs from its reviewed payload')
    if len(payload) != packed_size(fmt, width, height):
        raise ValueError(f'row-pitch texture {resource} size differs from its reviewed contract')
    if kind == 'image-review':
        storage = nibble_evidence(payload, fmt, width) if fmt in ('i4', 'i8', 'ia8') else None
        if storage is None and fmt in ('i4', 'i8', 'ia8'):
            raise ValueError(f'row-pitch texture {resource}: its nibbles do not support {fmt}')
    else:
        storage = palette_domain(payload) if fmt == 'ci8' else structured.storage_property(kind, payload)
        if storage is None:
            raise ValueError(f'row-pitch texture {resource} lost its {kind} property')
    pitch = row_pitch(payload, fmt, width, height)
    if pitch is None:
        raise ValueError(f'row-pitch texture {resource}: the stored rows do not measure {width} texels')
    contract = {'format': fmt, 'width': width, 'height': height,
                'row_layout': t.ROW_LAYOUT_TMEM, 'source_origin': 'bottom-left'}
    if not reversible(contract, payload):
        raise ValueError(f'row-pitch texture {resource} has no exact PNG inverse')
    return dict(contract, family=FAMILY, consumer=None, storage_evidence={
        'kind': kind, 'ruling': 'RULING 7' if kind == 'image-review' else 'RULING 1',
        'storage_property': storage, 'row_pitch': pitch, 'review': REVIEW[resource],
        'payload_sha1': digest, 'scope': SCOPE})


def load(root, rom: bytes, entries, classified) -> dict[int, dict]:
    """Contracts for the catalog; a record any other family classifies raises."""
    _, layout = h.resolve_rom('us', root / 'roms/baserom.us.z64')
    if hashlib.sha1(rom).hexdigest() not in layout['normalized_sha1']:
        raise ValueError('row-pitch reference ROM changed')
    game = h.parse_game_archive(rom[layout['game_start']:layout['game_end']])
    indexed.verified_resolver(game.code, layout['game_vram'])
    validate_records()
    payloads = {entry.index: entry.data for entry in entries}
    taken = sorted({record[0] for record in RECORDS} & set(classified))
    if taken:
        raise ValueError(f'row-pitch texture {taken[0]} already has a contract; remove its record')
    return {record[0]: record_contract(record, payloads.get(record[0])) for record in RECORDS}
