"""Flat source images whose format their own stored bytes fix.

IDs are runtime compressed-size-table IDs.  No display list, descriptor, table
word or code immediate recovered so far names these resources, so nothing here
claims a consumer, a runtime placement or a rendered appearance.  They earn a
storage contract under maintainer RULING 1 (2026-12-20): a flat texture that
rebuilds byte-exact from a PNG and a manifest under a reviewed format contract.

Every record is a reviewed table row (format, width, height, source origin,
payload SHA-1, image observation).  ``load`` proves each row again on every
build and raises on any mismatch; nothing is admitted because a payload passes
a rule.  The format of a row is fixed by one storage property that is not a
tuned threshold and that, applied to every texture classified before this
module, never selects another format (calibrate.py):

* ``ci8-palette-prefix``: the pixel bytes use exactly the indices 0..N-1
  (2 <= N < 256); the 256-entry RGBA5551 TLUT at payload end - 0x200
  (func_1510CE60 mode one) holds N distinct words in slots 0..N-1 and one
  filler word, different from slot N-1, in every slot from N on.  The filler
  run starts exactly where the index domain ends.
* ``ia8-maximum-intensity``: every byte has intensity nibble 15 and the alpha
  nibbles vary - a white alpha mask.  The record must lie in the interface
  block next to a reviewed IA8 64x32 label of ``hud_additional_artwork`` with
  the same property, with only interface resources between them.
* ``ia4-maximum-intensity``: every texel has intensity 7 and the alpha bit
  varies (nibbles 0xE/0xF only).  Consumer-backed IA4 resources with the same
  nibble domain are pinned per record.
* ``rgba32-opaque-alpha``: every fourth byte (the alpha channel) is 0xFF and
  the colour channels vary.
* ``rgba16-opaque-alpha``: every 16-bit word has its alpha bit set, the high
  bytes are not all odd and both byte planes vary.

Width and height are the reviewed geometry.  The image review is recorded in
``REVIEW``; as a guard, the committed geometry in the TMEM row layout must give
strictly the smallest vertical neighbour difference of every candidate
geometry of the same texel count in either row layout.  The guard has no
margin; it only stops a row whose geometry the bytes contradict.

The storage property and the geometry guard together are not a classifier:
in the adversarial review they also admitted readings of 73 other
unclassified IDs, including geometries the image review rejects (3185 at
8x256).  Admission rests on the per-row image review of the reviewed table;
a new row needs its own image review.  Source origin is convention only:
an origin flip rebuilds byte-identically, so the bytes cannot prove it.

RULING 7 rows: ``IMAGE_REVIEW_TABLE`` holds resources whose format no
storage property singles out.  They load only as listed there, with the
exact table contract, on the strength of an image review in which every
alternative reading is visibly wrong (maintainer RULING 7, 2026-12-21).
"""
from __future__ import annotations

import hashlib
import struct
from collections.abc import Mapping
from fractions import Fraction
from pathlib import Path

try:
    from scripts import (hud_assets as h, texture_assets as t, texture_native,
                         texture_rgba16, texture_indexed_sources as indexed,
                         hud_additional_artwork as artwork)
except ModuleNotFoundError:
    import hud_assets as h
    import texture_assets as t
    import texture_native
    import texture_rgba16
    import texture_indexed_sources as indexed
    import hud_additional_artwork as artwork


FAMILY = 'structured-source-image'
SCOPE = ('complete-stored-source-image-only; no-recovered-consumer; '
         'no-runtime-placement-or-appearance-claim')
KINDS = {
    'ci8-palette-prefix': 'ci8',
    'ia8-maximum-intensity': 'ia8',
    'ia4-maximum-intensity': 'ia4',
    'rgba32-opaque-alpha': 'rgba32',
    'rgba16-opaque-alpha': 'rgba16',
}
BITS = {'ci8': 8, 'ia8': 8, 'ia4': 4, 'ia16': 16, 'rgba32': 32, 'rgba16': 16}
TLUT_BYTES = 0x200
CANDIDATE_WIDTHS = (8, 16, 32, 64, 128, 256)

# resource, kind, format, width, height, source origin, SHA-1 of the payload
RECORDS = (
    (0, 'ci8-palette-prefix', 'ci8', 32, 32, 'bottom-left', 'f4352e770680ffd021adec38d254eb92770c16e3'),
    (133, 'rgba32-opaque-alpha', 'rgba32', 32, 32, 'bottom-left', '34fce68b4c0b3236cfce15563618f01c5af272a6'),
    (134, 'rgba32-opaque-alpha', 'rgba32', 32, 32, 'bottom-left', '399751246d4a6ac9233648584afa05ffb3b72943'),
    (135, 'rgba32-opaque-alpha', 'rgba32', 32, 32, 'bottom-left', '49e00b9840e96625d494637b42071b489e603413'),
    (136, 'rgba32-opaque-alpha', 'rgba32', 32, 32, 'bottom-left', 'ce6389cb77a6e474c7e9c97c184ac0870383ed17'),
    (138, 'rgba32-opaque-alpha', 'rgba32', 32, 32, 'bottom-left', 'ccdadcf36136730dfd994fb69385f53639425813'),
    (140, 'rgba32-opaque-alpha', 'rgba32', 32, 32, 'bottom-left', '47997dbfead91ae291c40c9c7c7dccebd4bbf708'),
    (141, 'rgba32-opaque-alpha', 'rgba32', 32, 32, 'bottom-left', '7ab274494fe0c20e0b2a67eac46e613efe361e9b'),
    (142, 'rgba32-opaque-alpha', 'rgba32', 32, 32, 'bottom-left', 'a87764bbfcb7d8fcc02c423313920a2069d04dab'),
    (303, 'ci8-palette-prefix', 'ci8', 32, 32, 'bottom-left', 'ff716ea4473aa21f057fb51a9b571d56c4f65cc5'),
    (833, 'rgba32-opaque-alpha', 'rgba32', 32, 16, 'bottom-left', '04d52622ac62822d2dc96f9abbe5516c10ff55f5'),
    (1587, 'rgba16-opaque-alpha', 'rgba16', 64, 32, 'bottom-left', '508b85dc83b47bc5ec50c9c32dcae2d44f5f288d'),
    (1622, 'ia4-maximum-intensity', 'ia4', 128, 64, 'bottom-left', 'd17f927ee3020f9cd6b1b3a1dfa69342588eef3f'),
    (2170, 'ia8-maximum-intensity', 'ia8', 64, 32, 'top-left', 'dc66ed20ce52681db45b5f27f1362d7d29974200'),
    (2175, 'ia8-maximum-intensity', 'ia8', 64, 32, 'top-left', 'aa6f8507cd6449a580a5eb7c52d540284535e042'),
    (2179, 'ia8-maximum-intensity', 'ia8', 64, 32, 'top-left', '961ce601079a864f97210f23bcfac34d57ca4782'),
    (2221, 'ia8-maximum-intensity', 'ia8', 64, 32, 'top-left', '87b54df02d8998fbf8d10d873a44abd29b7595af'),
    (2223, 'ia8-maximum-intensity', 'ia8', 64, 32, 'top-left', 'bb1bcf780c1175d5c54f90f98fca0ac27fa50d7b'),
    (2367, 'rgba16-opaque-alpha', 'rgba16', 32, 64, 'bottom-left', '1bdb1ecbf1584750804b964d8eb70c71a565ed65'),
    (2410, 'rgba32-opaque-alpha', 'rgba32', 32, 16, 'bottom-left', '967ad95c0fca6ca9285529fb3e1f0e6a1a921870'),
    (2657, 'ci8-palette-prefix', 'ci8', 64, 64, 'bottom-left', 'b7770b4f6dddffeccd623b9a9853348c393a18ce'),
    (2688, 'ci8-palette-prefix', 'ci8', 32, 64, 'bottom-left', '44024f5a85746efda8463dd7cfa27ba21785df89'),
    (3080, 'ci8-palette-prefix', 'ci8', 32, 64, 'bottom-left', 'b79663c92fb45c198bd12dc7cef8aa020322e872'),
    (3186, 'ci8-palette-prefix', 'ci8', 32, 64, 'bottom-left', '300bb8061002adbe40fe0fa72f83f1d74da01578'),
    (3204, 'ci8-palette-prefix', 'ci8', 32, 64, 'bottom-left', 'ecd5158f5a971b20e73390c88bbf18c092226e22'),
    (3205, 'ci8-palette-prefix', 'ci8', 32, 64, 'bottom-left', '3e9295d3d6aacfc42bd7b546f32734fc5043fee6'),
    (3206, 'ci8-palette-prefix', 'ci8', 32, 64, 'bottom-left', '15225d544a91b9dc244ab9756fa1b59df6c8d1c3'),
    (3207, 'ci8-palette-prefix', 'ci8', 32, 64, 'bottom-left', '7ca5c2ce978aff991bbfdf7d6ef7e0964cb90d1b'),
    (3231, 'ci8-palette-prefix', 'ci8', 32, 64, 'bottom-left', '242448caba113a3ececc84dbc2eb97623f8187fd'),
    (3377, 'rgba16-opaque-alpha', 'rgba16', 64, 32, 'bottom-left', '33c877e4a98fced6798f7c40ee317be194878537'),
    (3573, 'ci8-palette-prefix', 'ci8', 32, 64, 'bottom-left', 'a838e4fd279f8782819432da8562eb37696148e8'),
)
RESOURCE_IDS = tuple(record[0] for record in RECORDS)

# What the decoded image shows in the committed reading.  The rejected
# readings are recorded in the evidence record (review_table.md).
REVIEW = {
    0: 'red splatter of round drops on transparent ground',
    # 131-142 are one 4x3 chalk drawing on a blue board; 131, 132, 137 and 139
    # are tmem-structure records and the tiles join them across every seam (RULING 5).
    133: "blueprint 131-142: 'den' of the chalk formula 'S = Rodent / 2' and the '2'",
    134: "blueprint 131-142: final 't' of 'Rodent', the board's top-right corner",
    135: 'blueprint 131-142: chalk mouse head with round ears',
    136: 'blueprint 131-142: blue board with a long diagonal chalk line',
    138: 'blueprint 131-142: right end of the chalk table top and its leg',
    140: 'blueprint 131-142: chalk mouse arms and hands',
    141: 'blueprint 131-142: diagonal chalk line with a dimension arrow',
    142: 'blueprint 131-142: chalk U-shaped post and a faint circle, bottom-right corner',
    303: 'orange-brown carved wooden knot or boss',
    833: 'back of a green banknote',
    1587: 'two yellow-on-grey hazard chevron strips with bolts at the ends (RULING 5)',
    1622: 'white branching crack line on transparent ground',
    2170: "white italic 'BOSS' label",
    2175: "white italic 'Dogzilla' label",
    2179: "white italic 'Granite' label",
    2221: "white italic 'War' label",
    2223: "white italic 'Windy' label",
    2367: 'orange wood grain board beside a green ribbed strip (RULING 5; weakest row)',
    2410: 'front of a green banknote with a portrait and a green seal',
    2657: 'brown diagonal splinter streaks on transparent ground',
    2688: 'green grass field with small coloured flowers and soft yellow glows',
    3080: 'black arrow on a round base on transparent ground',
    3186: 'half of a grey stone ring',
    3204: 'dark window bay with two lamp cones, frame bar on the left',
    3205: 'dark window bay with two lamp cones, frame bar on the right',
    3206: 'unlit dark window bay, frame bar on the left (3204 without lamps)',
    3207: 'unlit dark window bay, frame bar on the right (3205 without lamps)',
    3231: 'grey metal plate with rivets along its edges',
    3377: 'orange brick wall',
    3573: 'green tapering stone column',
}

# IA8 interface labels: the reviewed hud_additional_artwork label beside each
# record.  Every resource between the two must be an interface resource.
LABEL_SIBLINGS = {2170: 2173, 2175: 2174, 2179: 2174, 2221: 2217, 2223: 2217}
INTERFACE_FAMILIES = ('hud-selector', 'hud-additional-artwork')
LABEL_CONTRACT = ('ia8', 64, 32, 'top-left')

# Consumer-backed IA4 textures whose texels use the same two nibbles.
DOMAIN_TWINS = {1622: (4525, 4526, 4527, 4528, 4529, 4530, 4531, 4532, 4533, 4534)}


# Image-review-only rows (maintainer RULING 7, 2026-12-21).  No storage
# property singles out the format of these resources and no consumer names
# them.  Credit rests on an image review in which the committed reading is a
# coherent picture and every alternative reading (other formats of the same
# size, other widths, unswapped rows) is visibly wrong.  Only rows listed in
# IMAGE_REVIEW_ADMITTED load, and only with the exact table contract; the seal
# binds the table to its review text.
RULING_7 = 'RULING 7 (2026-12-21): image review alone, only where every alternative reading is visibly wrong'
# resource: (format, width, height, row layout, source origin, payload SHA-1)
IMAGE_REVIEW_TABLE = {
    84: ('rgba16', 16, 18, t.ROW_LAYOUT_TMEM, 'top-left',
         '9da8ae1341a98e04853982ab9fd1b98fd5f888a8'),
    85: ('rgba16', 16, 18, t.ROW_LAYOUT_TMEM, 'top-left',
         '4d4f0d3ea9c0517aee920c3732feedf5a76c88a3'),
    86: ('rgba16', 16, 18, t.ROW_LAYOUT_TMEM, 'top-left',
         '846655462cf9f0b770dc15ba7a6f5a3477532ecf'),
    87: ('rgba16', 16, 18, t.ROW_LAYOUT_TMEM, 'top-left',
         '30796eefecc38d35363d12d6a508ee6767c1402f'),
    88: ('rgba16', 16, 18, t.ROW_LAYOUT_TMEM, 'top-left',
         '681d8ff52baae06dc62474084a87705d89487bdc'),
    89: ('rgba16', 16, 18, t.ROW_LAYOUT_TMEM, 'top-left',
         '972cd5e0156034cb24b9b1decf5b43306b46dd91'),
    811: ('rgba16', 32, 30, t.ROW_LAYOUT_TMEM, 'top-left',
         'f7f1b1c9fbe272e0bf392caa755be8c85b89ba77'),
    2865: ('rgba32', 32, 44, t.ROW_LAYOUT_TMEM, 'top-left',
         'cff267664ec2f38c669e022d54ad99059279ec6b'),
}
IMAGE_REVIEW = {
    84: 'blue N64 controller A button, letter upright with top-left origin',
    85: 'green N64 controller B button, letter upright with top-left origin',
    86: 'yellow N64 C button, triangle pointing down',
    87: 'yellow N64 C button, triangle pointing left',
    88: 'yellow N64 C button, triangle pointing right',
    89: 'yellow N64 C button, triangle pointing up',
    811: 'large green N64 B button with highlight',
    2865: 'red blood splash with drops beside a blue object at the left edge',
}
IMAGE_REVIEW_ADMITTED = (84, 85, 86, 87, 88, 89, 811, 2865)
IMAGE_REVIEW_SEAL = 'ac2b10a1e2a3267a192ed23f1fb6aa75e064d9e0'

# Readings that an image review refused because an alternative picture of the
# same bytes is also plausible.  The property and the guard admit each of them
# from a single added row, so a record for any of these IDs is an error in
# validate_records() and load(), even with a review line (RULING 5, review H1).
# texture_row_pitch later settled all of them except 3425 by measuring
# the stored row pitch; they are credited there and stay refused here.
REVIEW_REJECTED = {
    795: 'flat-tmem: the 128x16 alternative is a plausible longer arch strip',
    797: 'flat-tmem: the 128x16 alternative is a plausible longer arch strip',
    865: 'flat-tmem: the 64x32 alternative is also a plausible grass strip',
    3185: 'flat-native2: no geometry singled out; the guard prefers 8x256',
    3379: 'flat-tmem: the 128x16 alternative is also a plausible tile strip',
    3380: 'flat-tmem: the 128x16 alternative is also a plausible tile strip',
    3381: 'flat-rest: the 128x16 alternative is also a plausible tile strip',
    3382: 'flat-tmem: the 128x16 alternative is also a plausible tile strip',
    3425: 'flat-rest (RULING 5): the double-width 64x32 reading is also a plausible wood-grain picture',
    4262: 'flat-tmem: homogeneous pebble strip; the 128x16 alternative is plausible',
    4642: 'flat-tmem: stochastic fur; the 64x16 alternative is also plausible',
    4643: 'flat-tmem: stochastic sand; the 64x16 alternative is also plausible',
    7220: 'flat-rest: homogeneous blue marble; the 128x16 alternative is also plausible',
    7221: 'flat-rest: homogeneous blue marble; the 128x16 alternative is also plausible',
    7222: 'flat-rest: homogeneous blue marble; the 128x16 alternative is also plausible',
}


# --- storage properties ------------------------------------------------------

def palette_prefix(payload: bytes) -> dict | None:
    """CI8 index domain 0..N-1 coupled to the TLUT's filler run, or None."""
    if len(payload) <= TLUT_BYTES:
        return None
    pixels = payload[:-TLUT_BYTES]
    words = struct.unpack('>256H', payload[-TLUT_BYTES:])
    used = set(pixels)
    count = len(used)
    if not 2 <= count < 256 or used != set(range(count)):
        return None
    head, tail = words[:count], words[count:]
    if len(set(tail)) != 1 or len(set(head)) != count or head[-1] == tail[0]:
        return None
    return {'rule': 'index-domain-equals-tlut-prefix', 'indices': count,
            'filler_word': f'0x{tail[0]:04X}', 'filler_slots': len(tail),
            'filler_equals_slot_0': head[0] == tail[0]}


def maximum_intensity(payload: bytes, fmt: str) -> dict | None:
    """White alpha mask: every intensity field at its maximum, alpha varying."""
    if fmt == 'ia8':
        if not payload or any(value >> 4 != 15 for value in payload):
            return None
        alpha = {value & 15 for value in payload}
        if len(alpha) < 2:
            return None
        return {'rule': 'ia8-intensity-nibble-15', 'alpha_values': len(alpha)}
    if fmt == 'ia4':
        nibbles = {n for value in set(payload) for n in (value >> 4, value & 15)}
        if nibbles != {0xE, 0xF}:
            return None
        return {'rule': 'ia4-intensity-7', 'nibbles': ['0xE', '0xF']}
    return None


def opaque_alpha(payload: bytes, fmt: str) -> dict | None:
    if fmt == 'rgba32':
        if (len(payload) % 4 or set(payload[3::4]) != {0xFF}
                or any(len(set(payload[channel::4])) < 2 for channel in range(3))):
            return None
        return {'rule': 'rgba32-alpha-plane-0xFF'}
    if fmt == 'rgba16':
        if (len(payload) % 2 or any(not value & 1 for value in payload[1::2])
                or all(value & 1 for value in payload[0::2])
                or len(set(payload[0::2])) < 3 or len(set(payload[1::2])) < 3):
            return None
        return {'rule': 'rgba16-alpha-bit-set-high-bytes-not-all-odd'}
    return None


def storage_property(kind: str, payload: bytes) -> dict | None:
    fmt = KINDS[kind]
    if kind == 'ci8-palette-prefix':
        return palette_prefix(payload)
    if kind.endswith('maximum-intensity'):
        return maximum_intensity(payload, fmt)
    return opaque_alpha(payload, fmt)


# --- geometry guard ----------------------------------------------------------

def texel_count(payload: bytes, fmt: str) -> int:
    pixels = len(payload) - (TLUT_BYTES if fmt == 'ci8' else 0)
    return pixels * 8 // BITS[fmt]


def candidates(payload: bytes, fmt: str) -> list[tuple[int, int]]:
    count = texel_count(payload, fmt)
    return [(width, count // width) for width in CANDIDATE_WIDTHS
            if not count % width and count // width >= 4 and width * BITS[fmt] // 8 % 8 == 0]


def channels(payload: bytes, fmt: str, width: int, height: int, row: str) -> list[tuple[int, ...]]:
    """Decoded RGBA texels in storage row order (rows restored from `row`)."""
    if fmt == 'ci8':
        plane = t.convert_ci8_row_layout(payload[:width * height], row, width, height)
        words = struct.unpack('>256H', payload[-TLUT_BYTES:])
        palette = [((w >> 11) & 31, (w >> 6) & 31, (w >> 1) & 31, 31 * (w & 1)) for w in words]
        return [palette[index] for index in plane]
    if fmt == 'rgba16':
        # Same 16-bit texel size and swap as IA16.
        plane = texture_native.convert_row_layout(payload, row, 'ia16', width, height)
        words = struct.unpack(f'>{width * height}H', plane)
        return [((w >> 11) & 31, (w >> 6) & 31, (w >> 1) & 31, 31 * (w & 1)) for w in words]
    plane = texture_native.convert_row_layout(payload, row, fmt, width, height)
    rgba = texture_native.payload_to_rgba(plane, fmt)
    return [tuple(rgba[i:i + 4]) for i in range(0, len(rgba), 4)]


def vertical_difference(texels, width: int, height: int) -> Fraction:
    total = 0
    for offset in range(width * (height - 1)):
        upper, lower = texels[offset], texels[offset + width]
        total += sum(abs(a - b) for a, b in zip(upper, lower))
    return Fraction(total, width * (height - 1))


def geometry_guard(payload: bytes, fmt: str, width: int, height: int) -> dict | None:
    """None unless the committed TMEM geometry is the strict minimum."""
    options = candidates(payload, fmt)
    if (width, height) not in options:
        return None
    scores = {(w, h, row): vertical_difference(channels(payload, fmt, w, h, row), w, h)
              for w, h in options for row in (t.ROW_LAYOUT_TMEM, t.ROW_LAYOUT_LINEAR)}
    committed = scores[width, height, t.ROW_LAYOUT_TMEM]
    others = [score for key, score in scores.items() if key != (width, height, t.ROW_LAYOUT_TMEM)]
    if not others or not all(committed < other for other in others):
        return None
    return {'rule': 'committed-tmem-geometry-is-strict-minimum', 'candidates': len(scores),
            'committed': f'{float(committed):.3f}', 'next_smallest': f'{float(min(others)):.3f}'}


# --- PNG round trip ----------------------------------------------------------

def reversible(contract: dict, payload: bytes) -> bool:
    """The texture family's PNG codecs (texture_build.source_png) restore every byte."""
    fmt, width, height = contract['format'], contract['width'], contract['height']
    row, origin = contract['row_layout'], contract['source_origin']
    try:
        if fmt == 'ci8' and origin == 'bottom-left':
            png = t.encode_ci8_png(payload, row, width, height)
            return t.decode_ci8_png(png, row, width, height) == payload
        if fmt == 'rgba16':
            png = texture_rgba16.encode_png(payload, row, width, height, source_origin=origin)
            return texture_rgba16.decode_png(png, row, width, height, source_origin=origin) == payload
        if fmt in ('ia8', 'ia4', 'ia16', 'rgba32'):
            if origin == 'bottom-left':
                png = texture_native.encode_png(payload, fmt, row, width, height)
                return texture_native.decode_png(png, fmt, row, width, height) == payload
            if origin == 'top-left':
                linear = texture_native.convert_row_layout(payload, row, fmt, width, height)
                png = t.encode_rgba_png(width, height, texture_native.payload_to_rgba(linear, fmt))
                pixels = t.decode_rgba_png_pixels(png, width, height)
                restored = texture_native.rgba_to_payload(pixels, fmt)
                return texture_native.convert_row_layout(restored, row, fmt, width, height) == payload
    except ValueError:
        return False
    return False


# --- table and proof ---------------------------------------------------------

def packed_size(fmt: str, width: int, height: int) -> int:
    return width * height * BITS[fmt] // 8 + (TLUT_BYTES if fmt == 'ci8' else 0)


def validate_records(records=None, review=None) -> None:
    """Table invariants that need no ROM."""
    records = RECORDS if records is None else records
    review = REVIEW if review is None else review
    resources = [record[0] for record in records]
    if resources != sorted(set(resources)) or set(review) != set(resources):
        raise ValueError('structured source records must be unique, ordered and reviewed')
    refused = sorted(set(resources) & set(REVIEW_REJECTED))
    if refused:
        raise ValueError(f'structured source {refused[0]} was refused by image review: '
                         f'{REVIEW_REJECTED[refused[0]]}')
    for resource, kind, fmt, width, height, origin, digest in records:
        if (type(resource) is not int or KINDS.get(kind) != fmt
                or type(width) is not int or type(height) is not int or width <= 0 or height <= 0
                or origin not in ('top-left', 'bottom-left')
                or (fmt == 'ci8' and origin != 'bottom-left')
                or type(digest) is not str or len(digest) != 40
                or any(c not in '0123456789abcdef' for c in digest)
                or not isinstance(review[resource], str) or not review[resource]):
            raise ValueError(f'invalid structured source record: {resource}')
        if (kind == 'ia8-maximum-intensity') != (resource in LABEL_SIBLINGS):
            raise ValueError(f'IA8 label record without a reviewed sibling: {resource}')
        if (kind == 'ia4-maximum-intensity') != (resource in DOMAIN_TWINS):
            raise ValueError(f'IA4 record without pinned domain twins: {resource}')
        if kind == 'ia8-maximum-intensity' and (fmt, width, height, origin) != LABEL_CONTRACT:
            raise ValueError(f'IA8 label record differs from its siblings: {resource}')


def label_evidence(resource: int, payloads: Mapping[int, bytes],
                   classified: Mapping[int, dict | None]) -> dict:
    sibling = LABEL_SIBLINGS[resource]
    listed = {index: (fmt, width, height) for _, _, indices, width, height, fmt in artwork.ARTWORK
              for index in indices}
    contract = classified.get(sibling)
    if (listed.get(sibling) != LABEL_CONTRACT[:3] or not isinstance(contract, Mapping)
            or contract.get('family') != 'hud-additional-artwork'
            or (contract.get('format'), contract.get('width'), contract.get('height'),
                contract.get('source_origin')) != LABEL_CONTRACT
            or maximum_intensity(payloads.get(sibling, b''), 'ia8') is None):
        raise ValueError(f'structured source {resource}: label sibling {sibling} is not a reviewed '
                         'IA8 64x32 label with the same property')
    low, high = sorted((resource, sibling))
    for between in range(low + 1, high):
        other = classified.get(between)
        if between in LABEL_SIBLINGS:
            continue
        if between in payloads and (not isinstance(other, Mapping)
                                    or other.get('family') not in INTERFACE_FAMILIES):
            raise ValueError(f'structured source {resource}: resource {between} between it and '
                             f'label {sibling} is not an interface resource')
    return {'label_sibling': sibling, 'sibling_family': 'hud-additional-artwork'}


def domain_twin_evidence(resource: int, payloads: Mapping[int, bytes],
                         classified: Mapping[int, dict | None]) -> dict:
    twins = DOMAIN_TWINS[resource]
    for twin in twins:
        contract = classified.get(twin)
        if (not isinstance(contract, Mapping) or contract.get('consumer') is None
                or contract.get('format') != 'ia4' or contract.get('family') == FAMILY
                or maximum_intensity(payloads.get(twin, b''), 'ia4') is None):
            raise ValueError(f'structured source {resource}: {twin} is not a consumer-backed IA4 '
                             'texture with the same nibble domain')
    return {'consumer_backed_domain_twins': list(twins)}


def record_contract(record, payloads: Mapping[int, bytes],
                    classified: Mapping[int, dict | None]) -> dict:
    """Prove one record or raise."""
    resource, kind, fmt, width, height, origin, digest = record
    if resource in REVIEW_REJECTED:
        raise ValueError(f'structured source {resource} was refused by image review: '
                         f'{REVIEW_REJECTED[resource]}')
    if resource in classified:
        raise ValueError(f'structured source {resource} already has a contract; remove its record')
    payload = payloads.get(resource)
    if payload is None:
        raise ValueError(f'structured source {resource} is missing from the flat archive')
    if hashlib.sha1(payload).hexdigest() != digest:
        raise ValueError(f'structured source {resource} differs from its reviewed payload')
    if len(payload) != packed_size(fmt, width, height):
        raise ValueError(f'structured source {resource} size differs from its reviewed contract')
    storage = storage_property(kind, payload)
    if storage is None:
        raise ValueError(f'structured source {resource} lost its {kind} property')
    geometry = geometry_guard(payload, fmt, width, height)
    if geometry is None:
        raise ValueError(f'structured source {resource}: the bytes contradict the reviewed geometry')
    evidence = {'kind': kind, 'storage_property': storage, 'geometry': geometry,
                'review': REVIEW[resource], 'payload_sha1': digest, 'scope': SCOPE}
    if kind == 'ci8-palette-prefix':
        evidence.update(tlut_offset=len(payload) - TLUT_BYTES, tlut_entries=256,
                        tlut_rule=f'func_{indexed.RESOLVER[0]:08X} mode bit 0: payload end - 0x200')
    elif kind == 'ia8-maximum-intensity':
        evidence.update(label_evidence(resource, payloads, classified))
    elif kind == 'ia4-maximum-intensity':
        evidence.update(domain_twin_evidence(resource, payloads, classified))
    contract = {'format': fmt, 'width': width, 'height': height,
                'row_layout': t.ROW_LAYOUT_TMEM, 'source_origin': origin}
    if not reversible(contract, payload):
        raise ValueError(f'structured source {resource} has no exact PNG inverse')
    return dict(contract, family=FAMILY, consumer=None, storage_evidence=evidence)


def image_review_seal(table=None, review=None) -> str:
    table = IMAGE_REVIEW_TABLE if table is None else table
    review = IMAGE_REVIEW if review is None else review
    text = '\n'.join(f'{r}:' + ':'.join(map(str, table[r])) + f':{review[r]}' for r in sorted(table))
    return hashlib.sha1(text.encode()).hexdigest()


def validate_image_review(table=None, review=None, admitted=None, seal=None) -> None:
    """RULING 7 table invariants that need no ROM."""
    table = IMAGE_REVIEW_TABLE if table is None else table
    review = IMAGE_REVIEW if review is None else review
    admitted = IMAGE_REVIEW_ADMITTED if admitted is None else admitted
    seal = IMAGE_REVIEW_SEAL if seal is None else seal
    if list(admitted) != sorted(set(admitted)):
        raise ValueError('RULING 7 admitted rows must be unique and ordered')
    for resource in admitted:
        if resource not in table:
            raise ValueError(f'structured source {resource} is not in the RULING 7 table')
    if set(review) != set(table) or set(table) & set(RESOURCE_IDS):
        raise ValueError('RULING 7 rows must be reviewed and must not repeat a property row')
    refused = sorted(set(table) & set(REVIEW_REJECTED))
    if refused:
        raise ValueError(f'structured source {refused[0]} was refused by image review: '
                         f'{REVIEW_REJECTED[refused[0]]}')
    for resource, row in table.items():
        if (type(resource) is not int or len(row) != 6 or row[0] not in BITS or row[0] == 'ci8'
                or type(row[1]) is not int or type(row[2]) is not int or row[1] <= 0 or row[2] <= 0
                or row[3] != t.ROW_LAYOUT_TMEM or row[4] not in ('top-left', 'bottom-left')
                or type(row[5]) is not str or len(row[5]) != 40
                or any(c not in '0123456789abcdef' for c in row[5])
                or not isinstance(review[resource], str) or not review[resource]):
            raise ValueError(f'invalid RULING 7 row: {resource}')
    if image_review_seal(table, review) != seal:
        raise ValueError('RULING 7 table differs from its reviewed seal')


def image_review_contract(resource: int, payloads: Mapping[int, bytes],
                          classified: Mapping[int, dict | None]) -> dict:
    """Prove one RULING 7 row or raise; the contract is the table row, never inferred."""
    if resource not in IMAGE_REVIEW_TABLE:
        raise ValueError(f'structured source {resource} is not in the RULING 7 table')
    if resource in REVIEW_REJECTED:
        raise ValueError(f'structured source {resource} was refused by image review: '
                         f'{REVIEW_REJECTED[resource]}')
    fmt, width, height, row, origin, digest = IMAGE_REVIEW_TABLE[resource]
    if resource in classified:
        raise ValueError(f'structured source {resource} already has a contract; remove its row')
    payload = payloads.get(resource)
    if payload is None:
        raise ValueError(f'structured source {resource} is missing from the flat archive')
    if hashlib.sha1(payload).hexdigest() != digest:
        raise ValueError(f'structured source {resource} differs from its reviewed payload')
    if len(payload) != packed_size(fmt, width, height):
        raise ValueError(f'structured source {resource} size differs from its reviewed contract')
    geometry = geometry_guard(payload, fmt, width, height)
    if geometry is None:
        raise ValueError(f'structured source {resource}: the bytes contradict the reviewed geometry')
    contract = {'format': fmt, 'width': width, 'height': height,
                'row_layout': row, 'source_origin': origin}
    if not reversible(contract, payload):
        raise ValueError(f'structured source {resource} has no exact PNG inverse')
    return dict(contract, family=FAMILY, consumer=None, storage_evidence={
        'kind': 'image-review-only', 'ruling': RULING_7, 'storage_property': None,
        'geometry': geometry, 'review': IMAGE_REVIEW[resource], 'payload_sha1': digest,
        'scope': SCOPE})


def load(root: Path, rom: bytes, entries, classified) -> dict[int, dict]:
    """Contracts for the catalog.

    ``classified`` maps every runtime resource ID classified so far to its
    contract (``None`` outside the extended catalog).  A bare ID set cannot
    prove the label and domain-twin rows.
    """
    if not isinstance(classified, Mapping):
        raise ValueError('structured sources need the classified contracts, not only their IDs')
    _, layout = h.resolve_rom('us', root / 'roms/baserom.us.z64')
    if hashlib.sha1(rom).hexdigest() not in layout['normalized_sha1']:
        raise ValueError('structured source reference ROM changed')
    game = h.parse_game_archive(rom[layout['game_start']:layout['game_end']])
    indexed.verified_resolver(game.code, layout['game_vram'])
    validate_records()
    payloads = {entry.index: entry.data for entry in entries}
    validate_image_review()
    result = {record[0]: record_contract(record, payloads, classified) for record in RECORDS}
    result.update((resource, image_review_contract(resource, payloads, classified))
                  for resource in IMAGE_REVIEW_ADMITTED)
    return result
