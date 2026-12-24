"""Flat RGBA textures that no recovered consumer names, read from their own TMEM structure.

IDs are runtime compressed-size-table IDs. No display list, descriptor, table
word or code immediate recovered so far names these resources, so nothing here
claims a consumer, a runtime placement or a rendered appearance. Each record is
a reviewed source-image contract (format, width, height, TMEM odd-row layout of
the complete payload) under maintainer RULING 1 (2026-12-20), whose precedent
is ``hud_additional_artwork``. A record needs both of the following:

* **Measurement**, repeated by ``load`` on every build. A flat texture is
  stored in LoadBlock order: odd rows exchange the two 32-bit halves of every
  64-bit TMEM word (16-byte groups for 32-bit texels). For every palette-less
  reading (RGBA32, RGBA16, IA16, I8, IA8, I4, IA4; every row length of whole
  TMEM words; with and without the odd-row swap) ``readings`` measures the
  mean absolute difference between vertically and horizontally adjacent
  decoded channel values, in exact rational arithmetic. The record's reading
  must be the smoothest of all, be swapped, be RGBA16 or RGBA32, be one of
  ``SHAPES``, and be smoother by at least ``MARGIN`` than both
  - every reading of another format or width (``alt_margin``) and
  - the same format and width without the swap (``layout_margin``).
  ``MARGIN`` (13/10) is the smallest multiple of 1/20 above every wrong RGBA
  reading of the consumer-proven payloads: an in-sample threshold (worst
  error 1.2819, headroom 1.4%). Fixed on data without that worst case, the
  margin would be 5/4, which admits about one wrong reading in 270-330 held-out
  payloads without the shape gate and none with it. The calibration holds no
  stochastic-texture or width-doubling error, so against those the image review
  alone protects (the evidence record ``us_tmem_structure_textures.md``).
* **Image review**, recorded in ``REVIEW``. The decoded picture of every
  record was inspected next to its unswapped reading, its best alternative
  reading, the other RGBA format and the IA16 and I8 readings of the same row
  bytes. A record is listed only when its picture is coherent and every
  alternative is visibly wrong. Records whose alternative reading also gave a
  plausible picture (homogeneous textures such as sand, fur, grass or tile
  floors) were left out even where the measurement admits them.

``EXTENSION`` marks four records outside the round-43 parked family that were
admitted in a second pass under exactly the same rule and review.

``source_origin`` is presentation only: it fixes which way up the PNG is
written. It follows the neighbouring IDs' families (top-left next to the HUD
artwork and the 64x44 thumbnail grid, bottom-left elsewhere). It is not
evidence and changes no stored byte.

``load`` raises on any record whose payload digest, size, reading or margins
differ, and on a record whose ID another catalog has classified: a different
payload or a newly found consumer is an error to resolve by review, never a
silent reinterpretation.
"""
from __future__ import annotations

import hashlib
from fractions import Fraction
from operator import sub
from pathlib import Path

try:
    from scripts import hud_assets as h, texture_cpu_descriptors as cpu
except ModuleNotFoundError:
    import hud_assets as h
    import texture_cpu_descriptors as cpu


FAMILY = 'tmem-structure-source-image'
EVIDENCE = 'tmem-structure-and-image-review'
SCOPE = ('complete-stored-source-image-only; format-and-size-from-measured-tmem-structure-'
         'and-image-review; no-recovered-consumer; no-runtime-placement-or-appearance-claim; '
         'source-origin-is-unproven-presentation')
SWAPPED, LINEAR = 'tmem-odd-row-32bit-swap', 'linear'
# Palette-less texel sizes (lib/libultrare/include/PR/gbi.h G_IM_SIZ_*).
FORMAT_BITS = {'rgba32': 32, 'rgba16': 16, 'ia16': 16, 'i8': 8, 'ia8': 8, 'i4': 4, 'ia4': 4}
ADMITTED_FORMATS = ('rgba16', 'rgba32')
MIN_WIDTH, MIN_HEIGHT = 8, 4
# Applies to both margins. In-sample maximum over the calibration set (see the
# module docstring). Not tuned per record; no record is admitted below it.
MARGIN = Fraction(13, 10)
# (format, width, height) of the single-image RGBA16/RGBA32 contracts that at
# least two consumer-backed resources of the tracked catalog use (the
# consumer-less RULING 1 families do not count). A reading outside this set is
# never admitted, which keeps mip chains and other layered storage out.
SHAPES = frozenset((
    ('rgba16', 16, 16), ('rgba16', 32, 16), ('rgba16', 32, 32), ('rgba16', 32, 64),
    ('rgba16', 44, 44), ('rgba16', 64, 32), ('rgba16', 64, 44),
    ('rgba32', 8, 64), ('rgba32', 16, 16), ('rgba32', 16, 32), ('rgba32', 16, 64),
    ('rgba32', 32, 16), ('rgba32', 32, 32), ('rgba32', 64, 16),
))
# Presentation only (see the module docstring); every other record is bottom-left.
TOP_LEFT_PRESENTATION = frozenset((2020, 2021, 2022, 2080, 2081, 2089, 2090, 2091,
                                   2092, 2093, 2094, 3000))
# The stored streams of these records are GNU gzip -9 output; all others are
# zlib level 9. A record stays only if the pinned GNU gzip 1.12 reproduces it.
GZIP_CLASS = frozenset((781, 782, 2021, 2080, 2093, 3572, 4712, 4713, 7209))
# Extension, round-44 second pass: four entries outside the round-43 parked
# family (other round-43 sub-lanes) admitted under the same rule and image
# review. Kept as one group so that it can be dropped cleanly.
EXTENSION = frozenset((735, 4390, 7702, 7703))
# resource, format, width, height, SHA-1 of the decoded payload
RECORDS = (
    (131, 'rgba32', 32, 32, 'a5cb6daefdf710bd269cf63d5def5833fc2e50b7'),
    (132, 'rgba32', 32, 32, '6545b75fc6464ef1eb1976495081302773217514'),
    (137, 'rgba32', 32, 32, 'fe45f25939d2a8b5e55314b8639f111bd4e3c55d'),
    (139, 'rgba32', 32, 32, '18fed17879bd0d02b330b33f646d15e657bc4415'),
    (188, 'rgba32', 32, 32, 'cef0ddd8d7f1b8f80ff004b9c3da9c539bcbfb7f'),
    (735, 'rgba16', 32, 32, 'fa6c495d5467e4fece4c024e6e256926b6c02e5a'),  # extension
    (738, 'rgba32', 32, 32, '8f938548556434d55e81eeabbc9aba6a9e1bf7b8'),
    (773, 'rgba16', 32, 32, '7821a698b9625c075598ad076d0f8291602c80d2'),
    (774, 'rgba16', 32, 32, '908d688e1f31f882a0bb29b099bf2bcc71a897a8'),
    (775, 'rgba16', 32, 32, '7f5740893cd70a6d559a8d417a8ded1cac0c9dbf'),
    (776, 'rgba16', 32, 32, 'd89411a319309616f3450a9fd28f9c1612ec1ef1'),
    (777, 'rgba16', 32, 32, 'ba2d5b8e7a6dea9bc9942eec0b51c1d31689c9ba'),
    (778, 'rgba16', 32, 32, '78d832b8d5224b496129ec944409b2a480a18497'),
    (779, 'rgba16', 32, 32, '3494390d69451b599cd84d268046be711f0486e5'),
    (780, 'rgba16', 32, 32, '478c67df6af2042793adb10a03df4ef55fa9c70c'),
    (781, 'rgba16', 32, 32, '1a25490e23a307826fb534beb9a17c7a3d529e83'),
    (782, 'rgba16', 32, 32, 'b71f9a90503efd5e1bc4321151d1ced2e5c70304'),
    (812, 'rgba16', 32, 32, '1a7e62de72f7674ff440cb4d2741a21d9b6b4bb4'),
    (1028, 'rgba32', 16, 64, '6b540f8ca64a47e9a2456663d9d813a9f7fa0be8'),
    (1033, 'rgba32', 32, 32, 'c5f702d14b9017c69d2cc032bff43c872bdfbd67'),
    (1342, 'rgba32', 32, 32, '98db7025996467907b9dcb48c10b81150470a9fe'),
    (1722, 'rgba16', 32, 64, 'b5aba3a4d6f076201f0201f6f4e62ee5c4043e78'),
    (2020, 'rgba32', 32, 32, '32bb2c708416b76b167070e4215cbcc5bd408799'),
    (2021, 'rgba32', 32, 32, 'e55db8e1484782dfb3d940c9206fc6ecffe4cffc'),
    (2022, 'rgba32', 32, 32, 'd875c9a137ff491732cd5619f3226e3f0c02ad8d'),
    (2080, 'rgba32', 32, 32, '16054186a63572b90b74293f05f227de4c0346d8'),
    (2081, 'rgba32', 32, 32, '8b58370096cc451bba99e054442dec7242d4313b'),
    (2089, 'rgba32', 32, 32, 'c9717b5d40836cf4bacddaebcbd5b0b234a42719'),
    (2090, 'rgba32', 32, 32, 'ba09035ba0f850818b41c68587c4b85ecb29d51e'),
    (2091, 'rgba32', 32, 32, '4599e5613bafb0fbbcffd28b7e64379dce442644'),
    (2092, 'rgba32', 32, 32, 'f0773e8f48b2a800f9e99e7c65787f4c9814db5e'),
    (2093, 'rgba32', 32, 32, 'd225c562770b88c4ed48e9302339c9b3dff2db9f'),
    (2094, 'rgba32', 32, 32, '3b59872bdb21ce6c8976f83c79dba94857d87713'),
    (2617, 'rgba32', 16, 16, '4958576727f9fc8e79088c0a074e9f905d462623'),
    (3000, 'rgba16', 64, 44, 'd87e92d2a66b166294a76a9636d8a21048b8f4b4'),
    (3078, 'rgba16', 32, 32, '287c0ad1c6d58b134374e863e6659d499da6fe5b'),
    (3163, 'rgba16', 32, 32, 'dedbf6dfbef5993bdb34acfc608ce7f9eaac137e'),
    (3164, 'rgba16', 32, 32, 'adb359f07d9860d2928c8d88ee751083313af4d9'),
    (3165, 'rgba16', 32, 32, '0b0b7745a6eb7dcbcaec31bb6137cc19f7de1cd0'),
    (3166, 'rgba16', 32, 32, '8c956c6758b54998952d337509fe6fe33b737af8'),
    (3167, 'rgba16', 32, 32, 'cd31a422ec3311b5e0faebfcb5caaa9c23a9865c'),
    (3168, 'rgba16', 32, 32, '4fb0baf3e07cc9001c6a823e266fe8ce2c2fc608'),
    (3169, 'rgba16', 32, 32, '1e42eda361be4bf04fd9a98fc92f79024cd661f8'),
    (3170, 'rgba16', 32, 32, '0bbc0d4caf657628152e3305ab48115a90eadd28'),
    (3171, 'rgba16', 32, 32, 'c0e9ebef0521d621074fa19e430cad0c9adbfb55'),
    (3173, 'rgba16', 32, 32, '1a58f921c130b9bb60916a0825af25c1954058e7'),
    (3174, 'rgba16', 32, 32, '405b3ad182300cc94899d27b51114145a86c9c56'),
    (3201, 'rgba32', 32, 32, '79b55be78152d5174365d76b083569ca40ed47b3'),
    (3218, 'rgba32', 32, 32, 'f2b0f2c372747c61b65b7039f17ecbc5151ee094'),
    (3227, 'rgba16', 32, 64, '6ac8ec363f6711e571771c5309e4e48c1e87d846'),
    (3228, 'rgba16', 32, 64, '183135f89e18ee4e747e121a2031b9b8152e26ea'),
    (3229, 'rgba16', 32, 64, '06b7f3b5a985f7b720ddef96115058a4a298f23c'),
    (3230, 'rgba16', 32, 64, '59176abdb9c839bd934773f31c0c3cf0a50d4d21'),
    (3349, 'rgba32', 32, 32, '6d039c5457864b9dd3595d50a17791a1d38b7d9c'),
    (3384, 'rgba16', 64, 32, 'f295805a3167e1d5adc296e007961a01b2b0799d'),
    (3571, 'rgba32', 32, 32, '4e23c3ef937c20c416571aae48572e8d6c81e5f4'),
    (3572, 'rgba32', 32, 32, '4d64a97b91c4bc500b7be72075e6363d5716ba1f'),
    (3600, 'rgba16', 32, 64, '52e2bf391a41110bf8426acff5426091fed697a2'),
    (3647, 'rgba32', 16, 64, '25121d0b59edca028be876cf0c5a6a1cc761f0e2'),
    (4060, 'rgba32', 16, 64, '6054bd0b65791711694ce580ad2053dbbb9d0e7e'),
    (4226, 'rgba16', 32, 64, 'fb06b68f6d745f567039e037875f3888446c4365'),
    (4227, 'rgba16', 32, 64, 'd5158d0bf95627e990fd51d1f80433e6d6b92152'),
    (4273, 'rgba32', 32, 32, '7674c9b3477264dc91e0df95d18432b25edf4f46'),
    (4390, 'rgba16', 32, 64, 'c7f959546a82fce23a2afe0547b705ce8723517d'),  # extension
    (4711, 'rgba32', 32, 32, '1d307c81da74927ecc2e66d82a497ea74d673e0f'),
    (4712, 'rgba32', 32, 32, 'd642afad759a9c29f15daeb95be6f246fde2a7fc'),
    (4713, 'rgba32', 32, 32, '3f3fa74f518e618021c1ff0e3a8d9d0a7d5d3a61'),
    (7209, 'rgba32', 32, 32, '1d373dc16d68fe30d3939ac2bc04af6918a5503b'),
    (7279, 'rgba32', 32, 32, 'dba168f4b29fce88cd61043968e402392ff63d4b'),
    (7280, 'rgba32', 32, 32, '7d05d9b20615365bd1d6cab833a3c43ac6139511'),
    (7281, 'rgba32', 32, 32, '62e6474b12d6e7f2c00839ce2ed5a2ba149e7129'),
    (7282, 'rgba32', 32, 32, 'e08ddc67218ad58adea7fcfc4a43fa8efd6acd2b'),
    (7702, 'rgba32', 32, 32, '7ff0020295f673aa845525cad416bff9137ba969'),  # extension
    (7703, 'rgba32', 32, 32, 'ef7649c1619f438eb0d08bc7f415bfd32c0c8d36'),  # extension
)
RESOURCE_IDS = tuple(record[0] for record in RECORDS)
_SMOKE = 'smoke-puff frame: pale pink cloud, binary-alpha silhouette changes frame to frame (773-782)'
_SPRITE = ('cartoon figure sprite frame: brown hat, white face, brown coat, blue gloves; '
           'standing, walking and waving poses (3163-3174)')
# What each record's picture shows (descriptive, not evidence of a consumer).
REVIEW = {
    131: 'blueprint tile: dark starburst and a white letter S on blue paper',
    132: 'blueprint tile: white "= R" lettering on blue paper',
    137: 'blueprint tile: white line drawing of a press on blue paper',
    139: 'blueprint tile: white rope-loop drawing on blue paper',
    188: 'cobblestone wall: grey-green stones with dark mortar, opaque',
    738: 'orange orb in a soft yellow glow; alpha falls off radially',
    **{resource: _SMOKE for resource in range(773, 783)},
    735: 'blue round button with an embossed A; circular alpha (companion of 812) [extension]',
    812: 'green round button with an embossed B; circular alpha',
    1028: 'red droplet, teardrop alpha (16x64 like descriptor droplets 1025 and 1027)',
    1033: 'red splat with radial spikes; splat-shaped alpha',
    1342: 'riveted bevelled metal frame, opaque',
    1722: 'tree bark with a dark knot hole, opaque',
    2020: 'golden letter H; with 2021 and 2022 spells HAY, seams continuous',
    2021: "golden letters A and the left of Y; middle tile of HAY",
    2022: 'golden letter Y; last tile of HAY',
    2080: 'sand-coloured letter U; with 2081 spells UG, seam continuous',
    2081: 'sand-coloured letter G; second tile of UG',
    2089: 'dark green letter W; with 2090 and 2091 spells WAR, seams continuous',
    2090: 'dark green letter A; middle tile of WAR',
    2091: 'dark green letter R; last tile of WAR',
    2092: 'green letters WI; with 2093 and 2094 spells WINDY, seams continuous',
    2093: 'green letters NI; middle tile of WINDY',
    2094: 'green letters DY; last tile of WINDY',
    2617: 'diagonal metallic sheen, white and blue-grey bands, opaque',
    3000: 'scene thumbnail: goggled creature on a pedestal before a hut with a red door',
    3078: 'green leaf with veins; leaf-shaped alpha',
    **{resource: _SPRITE for resource in (3163, 3164, 3165, 3166, 3167, 3168, 3169,
                                          3170, 3171, 3173, 3174)},
    3201: 'spiked metal socket around a round hole (same object family as descriptor 3202)',
    3218: 'riveted round metal plate; circular alpha',
    3227: 'left half of a riveted plate with a red cross; joins 3228 at the seam',
    3228: 'right half of the red-cross plate; joins 3227 at the seam',
    3229: 'left half of a riveted plate with a black hook pictogram; joins 3230',
    3230: 'right half of the pictogram plate; joins 3229 at the seam',
    3349: 'player labels P1 P2 P3 P4 in red, blue, green and yellow',
    3384: 'greek-key meander border, orange with a blue edge, opaque',
    3571: 'mottled translucent yellow glow panel (same picture as 3572 without markers)',
    3572: 'the 3571 glow panel with four square markers, red left and blue right',
    3600: 'flag: grey pole at the left, blue upper and red lower wood-grain fields',
    3647: 'orange droplet, teardrop alpha',
    4060: 'amber droplet, teardrop alpha',
    4226: 'left half of a carved stone cross medallion; joins 4227 at the seam',
    4227: 'right half of the stone cross medallion; joins 4226 at the seam',
    4273: 'crossed straight yellow straws; straw-shaped alpha',
    4390: 'left half of a blue, red and white target with a gold rim [extension]',
    4711: 'small figure in a cap, red shirt and blue trousers, arms raised (4711-4713)',
    4712: 'the 4711 figure in a second pose',
    4713: 'the 4711 figure in a third pose',
    7209: 'chrome blob with highlights; blob-shaped alpha',
    7702: 'red blob with a pink ribbed centre; blob-shaped alpha [extension]',
    7703: 'red blob with pink stripes; blob-shaped alpha [extension]',
    7279: 'quadrant of a carved blue-grey stone ring with transparent cut-outs (7279-7282)',
    7280: 'second quadrant of the carved stone ring',
    7281: 'third quadrant of the carved stone ring',
    7282: 'fourth quadrant of the carved stone ring',
}
# Measured by round 43 but refused after review. A record for any of these
# IDs is an error in validate_records() and in load(), even with a review line.
# A margin refusal is a refusal of this module's measurement only: 133-136,
# 138, 140-142, 1587 and 2367 are credited by texture_structured_sources under
# their own image review (RULING 5). The image-review refusals are also refused
# there (texture_structured_sources.REVIEW_REJECTED).  texture_row_pitch credits
# the rows whose stored row pitch it can measure.
# texture_pinned_sources credits 304 on its picture (ruling of 2026-12-24).
DROPPED = {
    **{resource: 'margin below 13/10' for resource in (
        134, 135, 136, 138, 141, 142, 304, 1587, 2367, 2832, 3300, 3425, 7220, 7221, 7222, 7259)},
    **{resource: 'round-43 run record (relaxed 1.10 margin); below 13/10' for resource in (133, 140, 3381)},
    865: 'image review: the 64x32 alternative is also a plausible grass strip',
    3379: 'image review: the 128x16 alternative is also a plausible tile strip',
    3380: 'image review: the 128x16 alternative is also a plausible tile strip',
    3382: 'image review: the 128x16 alternative is also a plausible tile strip',
    4642: 'image review: stochastic fur; the 64x16 alternative is also plausible',
    4643: 'image review: stochastic sand; the 64x16 alternative is also plausible',
    # Extension candidates refused by the second-pass image review.
    795: 'extension image review: the 128x16 alternative is a plausible longer arch strip',
    797: 'extension image review: the 128x16 alternative is a plausible longer arch strip',
    4262: 'extension image review: homogeneous pebble strip; the 128x16 alternative is plausible',
}
_MEASURED: dict[str, dict | None] = {}


def unswap_rows(payload: bytes, row_bytes: int, texel_bits: int) -> bytes:
    """Undo (or apply: the map is an involution) the odd-row TMEM word swap."""
    group = 16 if texel_bits == 32 else 8
    if row_bytes % group or len(payload) % row_bytes:
        raise ValueError('row size is not aligned for TMEM word swapping')
    half = group // 2
    out = bytearray(payload)
    for start in range(row_bytes, len(payload), row_bytes * 2):
        row = payload[start:start + row_bytes]
        for offset in range(0, row_bytes, group):
            out[start + offset:start + offset + half] = row[offset + half:offset + group]
            out[start + offset + half:start + offset + group] = row[offset:offset + half]
    return bytes(out)


def channel_planes(payload: bytes, texture_format: str) -> tuple[bytes, ...]:
    """Decoded channels in texel order, each scaled to 0..255 (gbi.h field widths)."""
    if texture_format == 'rgba32':
        return tuple(payload[channel::4] for channel in range(4))
    if texture_format == 'ia16':
        return payload[0::2], payload[1::2]
    if texture_format == 'rgba16':
        words = [(high << 8) | low for high, low in zip(payload[0::2], payload[1::2])]
        return (bytes((word >> 11 & 31) * 255 // 31 for word in words),
                bytes((word >> 6 & 31) * 255 // 31 for word in words),
                bytes((word >> 1 & 31) * 255 // 31 for word in words),
                bytes((word & 1) * 255 for word in words))
    if texture_format == 'i8':
        return (payload,)
    if texture_format == 'ia8':
        return bytes((value >> 4) * 17 for value in payload), bytes((value & 15) * 17 for value in payload)
    nibbles = bytes(nibble for value in payload for nibble in (value >> 4, value & 15))
    if texture_format == 'i4':
        return (bytes(nibble * 17 for nibble in nibbles),)
    if texture_format == 'ia4':
        return bytes((nibble >> 1) * 255 // 7 for nibble in nibbles), bytes((nibble & 1) * 255 for nibble in nibbles)
    raise ValueError(f'unsupported texture format: {texture_format}')


def roughness(payload: bytes, texture_format: str, width: int, row_layout: str) -> Fraction | None:
    """Mean |difference| of vertical plus horizontal neighbours (exact), or None if inadmissible."""
    bits = FORMAT_BITS[texture_format]
    row_bytes = width * bits // 8
    if width * bits % 64 or not row_bytes or len(payload) % row_bytes:
        return None
    height = len(payload) // row_bytes
    if height < 2 or width < 2:
        return None
    if row_layout == SWAPPED:
        if row_bytes % (16 if bits == 32 else 8):
            return None
        payload = unswap_rows(payload, row_bytes, bits)
    elif row_layout != LINEAR:
        raise ValueError(f'unsupported row layout: {row_layout}')
    vertical = horizontal = 0
    planes = channel_planes(payload, texture_format)
    for plane in planes:
        vertical += sum(map(abs, map(sub, plane, plane[width:])))
        horizontal += sum(map(abs, map(sub, plane, plane[1:])))
        horizontal -= sum(abs(plane[index] - plane[index - 1]) for index in range(width, len(plane), width))
    count = len(planes)
    return (Fraction(vertical, (height - 1) * width * count)
            + Fraction(horizontal, height * (width - 1) * count))


def readings(payload: bytes) -> list[dict]:
    """Every admissible palette-less reading, smoothest first (ties broken by name)."""
    result = []
    for texture_format, bits in FORMAT_BITS.items():
        for row_bytes in range(8, len(payload) // MIN_HEIGHT + 1, 8):
            if len(payload) % row_bytes or row_bytes * 8 % bits:
                continue
            width = row_bytes * 8 // bits
            if width < MIN_WIDTH:
                continue
            for row_layout in (SWAPPED, LINEAR):
                value = roughness(payload, texture_format, width, row_layout)
                if value is not None:
                    result.append({'format': texture_format, 'width': width,
                                   'height': len(payload) // row_bytes,
                                   'row_layout': row_layout, 'roughness': value})
    result.sort(key=lambda item: (item['roughness'], item['format'], item['width'], item['row_layout']))
    return result


def identify(payload: bytes) -> dict | None:
    """The smoothest reading with its two margins, or None for a structureless payload.

    ``alt_margin`` is the roughness of the best reading that differs in format
    or width divided by the best roughness; ``layout_margin`` is the roughness
    of the same format and width under the other row layout divided by it.
    """
    ranked = readings(payload)
    if not ranked or ranked[0]['roughness'] <= 0:
        return None
    best = ranked[0]
    shape = (best['format'], best['width'])
    alternatives = [item for item in ranked[1:] if (item['format'], item['width']) != shape]
    other_layout = [item for item in ranked[1:] if (item['format'], item['width']) == shape]
    if not alternatives or not other_layout:
        return None
    alternative = alternatives[0]
    return dict(best, alt_margin=alternative['roughness'] / best['roughness'],
                alt_reading=(alternative['format'], alternative['width'],
                             alternative['height'], alternative['row_layout']),
                layout_margin=other_layout[0]['roughness'] / best['roughness'])


def admitted_shape(reading: dict | None) -> tuple[str, int, int] | None:
    """The (format, width, height) the measurement admits on its own, or None."""
    if reading is None or reading['row_layout'] != SWAPPED:
        return None
    shape = (reading['format'], reading['width'], reading['height'])
    if (reading['format'] not in ADMITTED_FORMATS or shape not in SHAPES
            or reading['alt_margin'] < MARGIN or reading['layout_margin'] < MARGIN):
        return None
    return shape


def packed_size(texture_format: str, width: int, height: int) -> int:
    bits = FORMAT_BITS.get(texture_format)
    if bits is None or width <= 0 or height <= 0 or width * bits % 64:
        raise ValueError(f'invalid tmem-structure contract: {texture_format} {width}x{height}')
    return width * bits // 8 * height


def validate_records(records=None, review=None) -> None:
    """Table invariants that need no ROM."""
    records = RECORDS if records is None else records
    review = REVIEW if review is None else review
    resources = [record[0] for record in records]
    if resources != sorted(set(resources)):
        raise ValueError('tmem-structure records must be unique and ordered')
    refused = sorted(set(resources) & set(DROPPED))
    if refused:
        raise ValueError(f'tmem-structure record {refused[0]} was refused by review: {DROPPED[refused[0]]}')
    if set(review) != set(resources) or any(not isinstance(text, str) or not text
                                            for text in review.values()):
        raise ValueError('every tmem-structure record needs exactly one image review entry')
    if (not TOP_LEFT_PRESENTATION <= set(resources) or not GZIP_CLASS <= set(resources)
            or not EXTENSION <= set(resources)):
        raise ValueError('tmem-structure presentation or encoder lists name a missing record')
    for resource, fmt, width, height, digest in records:
        if (type(resource) is not int or fmt not in ADMITTED_FORMATS
                or (fmt, width, height) not in SHAPES or type(digest) is not str
                or len(digest) != 40 or any(c not in '0123456789abcdef' for c in digest)):
            raise ValueError(f'invalid tmem-structure record: {resource}')
        packed_size(fmt, width, height)


def contract(record) -> dict:
    resource, fmt, width, height, _ = record
    return {'format': fmt, 'width': width, 'height': height, 'row_layout': SWAPPED,
            'source_origin': 'top-left' if resource in TOP_LEFT_PRESENTATION else 'bottom-left'}


def measured(payload: bytes) -> dict | None:
    """``identify`` once per distinct payload in this process."""
    digest = hashlib.sha1(payload).hexdigest()
    if digest not in _MEASURED:
        _MEASURED[digest] = identify(payload)
    return _MEASURED[digest]


def structure_evidence(record, payload: bytes) -> dict:
    """Prove one record against its payload, or raise."""
    resource, fmt, width, height, digest = record
    if hashlib.sha1(payload).hexdigest() != digest:
        raise ValueError(f'tmem-structure texture {resource} differs from its reviewed payload')
    if len(payload) != packed_size(fmt, width, height):
        raise ValueError(f'tmem-structure texture {resource} size differs from its reviewed contract')
    reading = measured(payload)
    if admitted_shape(reading) != (fmt, width, height):
        raise ValueError(f'tmem-structure texture {resource}: the measurement does not single out '
                         f'{fmt} {width}x{height} by the margin {MARGIN}')
    return {'kind': EVIDENCE, 'payload_sha1': digest, 'review': REVIEW[resource],
            'group': 'extension-round-44-second-pass' if resource in EXTENSION else 'round-43-parked-family',
            'roughness': f"{float(reading['roughness']):.4f}",
            'alt_margin': f"{float(reading['alt_margin']):.4f}",
            'alt_reading': list(reading['alt_reading']),
            'layout_margin': f"{float(reading['layout_margin']):.4f}",
            'required_margin': f'{MARGIN.numerator}/{MARGIN.denominator}',
            'source_origin': 'unproven-presentation', 'scope': SCOPE}


def load(root: Path, rom: bytes, entries, classified) -> dict[int, dict]:
    """Contracts for the catalog; ``classified`` holds every already classified runtime ID.

    It may be a set of IDs or a mapping keyed by ID. A record whose ID is in it
    is an error: the record must be reviewed and removed, not skipped.
    """
    _, layout = h.resolve_rom('us', root / 'roms/baserom.us.z64')
    if hashlib.sha1(rom).hexdigest() not in layout['normalized_sha1']:
        raise ValueError('tmem-structure texture reference ROM changed')
    validate_records()
    classified = set(classified)
    payloads, result = {entry.index: entry.data for entry in entries}, {}
    for record in RECORDS:
        resource = record[0]
        if resource in classified:
            raise ValueError(f'tmem-structure texture {resource} already has a contract; '
                             'review and remove its record')
        if resource not in payloads:
            raise ValueError(f'tmem-structure texture {resource} is missing from the flat archive')
        payload = payloads[resource]
        if resource in DROPPED:
            raise ValueError(f'tmem-structure record {resource} was refused by review: {DROPPED[resource]}')
        evidence = structure_evidence(record, payload)
        source = contract(record)
        reading = measured(payload)
        # The emitted contract, not only the record row, must equal the measurement.
        if ((source['format'], source['width'], source['height'], source['row_layout'])
                != (reading['format'], reading['width'], reading['height'], reading['row_layout'])
                or source['row_layout'] != SWAPPED):
            raise ValueError(f'tmem-structure texture {resource}: emitted contract differs from the measured reading')
        if not cpu.reversible(source, payload):
            raise ValueError(f'tmem-structure texture {resource} has no exact PNG inverse')
        result[resource] = dict(source, family=FAMILY, consumer=None, evidence=evidence)
    return result
