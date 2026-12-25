"""Flat source images admitted row by row, each on its own named basis.

IDs are runtime compressed-size-table IDs.  The maintainer's rulings of
2026-12-24 and, for 1586, 1692, 1759 and 3312, 2026-12-25 approved these resources one by one.  Each of them is refused by a
check of the other flat families, or cannot be judged by it: its row names the
check it misses and the basis used instead.  A basis applies only to the
resources KINDS lists for it; nothing here is a rule for other payloads, and no
limit of another family changes.

* ``halfword-glyph`` (2-6, 184): capital letters with accents.  They read only
  when odd rows exchange the 16-bit halves of each 32-bit word, a row layout
  known from these six resources alone (texture_assets.ROW_LAYOUT_HALFWORD).
* ``descriptor`` (2873, 3775): the game's own CPU texture descriptor names the
  resource and its intensity format.  The stored image is not the declared one;
  ``scope`` says how they differ.
* ``image-review`` (304, 3352, 4679): RULING 7; the picture decides, after a
  numeric gate refused the row (304, 4679) or could not apply (3352).
* ``near-twin`` (2951): the same picture as consumer-proven 3064 texel for texel
  in most positions; the geometry is taken from that twin's contract.
* ``nibble-order-and-rim`` (3580): the nibbles are in four-bit order, and the
  soft rim is a brightness ramp in I4 but broken dots in IA4.
* ``drawn-silhouette`` (1692): the game draws the same picture from the two IA8
  textures 4035 and 4036, which are black with the shape in the alpha alone; read
  as IA4, 1692 is built the same way.  No loader of 1692 itself is known.
* ``single-step-discs`` (1759): four-bit texels of the values 13, 14 and 15 only.
  Neighbours differ by one at most, a brightness step in I4; in IA4 the step
  from 14 to 13 would change the intensity and switch the alpha at once.  Supported, not proven.
* ``uniform-row-band`` (1586): 16 blocks of 32 equal bytes, each one RGBA16
  colour and at most one step per channel from the next.  Read 16 wide every
  block is a row.  The format and the 16x16 size are inferred: no consumer was
  found, and other widths, 8x32 among them, are not excluded.
* ``uniform-row-strip`` (3312): 16 blocks of 16 equal bytes: one transparent row, then five
  opaque bands of three rows each.  Read wider than 8 two colours share a row.  The
  format and the 8x16 size are inferred: no consumer was found, and 4x32 fits too.

The numbers in ``storage_evidence`` are recomputed by ``load``, which raises
when one differs.  Evidence: docs/evidence/data-layout/us_texture_row_pitch.md.
"""
from __future__ import annotations

import hashlib
import struct
from collections.abc import Mapping

try:
    from scripts import (hud_assets as h, texture_assets as t, texture_cpu_descriptors as descriptors,
                         texture_indexed_sources as indexed, texture_native, texture_rgba16,
                         texture_row_pitch as pitch)
except ModuleNotFoundError:
    import hud_assets as h
    import texture_assets as t
    import texture_cpu_descriptors as descriptors
    import texture_indexed_sources as indexed
    import texture_native
    import texture_rgba16
    import texture_row_pitch as pitch

FAMILY = 'pinned-source-image'
RULING = 'maintainer ruling of 2026-12-24, for this resource only'
RULINGS = dict.fromkeys((1586, 1692, 1759, 3312), 'maintainer ruling of 2026-12-25, for this resource only')
SCOPE = 'complete-stored-source-image-only; no-runtime-selection-placement-or-appearance-claim'
TMEM, HALFWORD, LINEAR = t.ROW_LAYOUT_TMEM, t.ROW_LAYOUT_HALFWORD, t.ROW_LAYOUT_LINEAR
KINDS = {
    'halfword-glyph': t.HALFWORD_ROW_RESOURCES,
    'descriptor': frozenset((2873, 3775)),
    'image-review': frozenset((304, 3352, 4679)),
    'near-twin': frozenset((2951,)),
    'nibble-order-and-rim': frozenset((3580,)),
    'drawn-silhouette': frozenset((1692,)),
    'single-step-discs': frozenset((1759,)),
    'uniform-row-band': frozenset((1586,)),
    'uniform-row-strip': frozenset((3312,)),
}

# resource, kind, format, width, height, row layout, source origin, SHA-1 of the payload
RECORDS = (
    (2, 'halfword-glyph', 'i8', 8, 15, HALFWORD, 'top-left', '7df2fb40da1a4318043a8349ee2a41ab3f6f540c'),
    (3, 'halfword-glyph', 'i8', 8, 15, HALFWORD, 'top-left', 'd421e8de95c172b2dfea018ae6251ef7e33e18f9'),
    (4, 'halfword-glyph', 'i8', 8, 15, HALFWORD, 'top-left', '48fecfaab860a87597a25a1a85bede99b7b5fae2'),
    (5, 'halfword-glyph', 'i8', 8, 15, HALFWORD, 'top-left', 'f97cfda7ac3aa9d9fd3816fa47ee36dcf62aaed4'),
    (6, 'halfword-glyph', 'i8', 8, 15, HALFWORD, 'top-left', '5c9a0229435362c6c17e29f550145f6603d8d0e0'),
    (184, 'halfword-glyph', 'i8', 8, 11, HALFWORD, 'top-left', '84a7f36f9614c366bdc30c74674f561134f69f80'),
    (304, 'image-review', 'rgba32', 32, 32, TMEM, 'bottom-left', 'ab6abd5396596e8db23fa321c3c1f610813bf2bc'),
    (1586, 'uniform-row-band', 'rgba16', 16, 16, TMEM, 'bottom-left', '85953d872daf194f8fb80448a4895c2e52aae9e2'),
    (1692, 'drawn-silhouette', 'ia4', 64, 128, TMEM, 'bottom-left', '8fc600ea9b20bf8c49d4fae6ce9ed814764776db'),
    (1759, 'single-step-discs', 'i4', 64, 62, TMEM, 'bottom-left', '0583c1f040733151def8889c2490935cddca0f60'),
    (2873, 'descriptor', 'i4', 256, 1, LINEAR, 'bottom-left', 'f9e83064ec08edca79c9be44ba0391dd932e98a9'),
    (2951, 'near-twin', 'ci8', 16, 32, TMEM, 'bottom-left', '14b129158eaa4fc3050a2e51dda2ce431eaba235'),
    (3312, 'uniform-row-strip', 'rgba16', 8, 16, TMEM, 'bottom-left', 'a262269954067afcc7e99ca6adf85923245ad32a'),
    (3352, 'image-review', 'ci4', 16, 16, TMEM, 'bottom-left', '1c99df1988ed4c8e58992bd96d544d28860e4039'),
    (3580, 'nibble-order-and-rim', 'i4', 64, 64, TMEM, 'bottom-left', '0df3459851235a24d2576abf16e23dd431bb1578'),
    (3775, 'descriptor', 'i4', 64, 128, TMEM, 'bottom-left', 'b7ba17d9d8f90d814818444e268e631dfca92a31'),
    (4679, 'image-review', 'ci8', 32, 16, TMEM, 'bottom-left', '944e7eda9431e6c1d2bae7d474e8e289eac3dfd1'),
)
# The letters are part of the reviewed source form and name the PNG files.
IMAGE_NAMES = {2: 'capital-a-grave', 3: 'capital-a-acute', 4: 'capital-a-circumflex',
               5: 'capital-a-tilde', 6: 'capital-a-dieresis', 184: 'capital-c-cedilla'}
REVIEW = {
    2: 'anti-aliased capital A with grave accent',
    3: 'anti-aliased capital A with acute accent',
    4: 'anti-aliased capital A with circumflex',
    5: 'anti-aliased capital A with tilde',
    6: 'anti-aliased capital A with dieresis',
    184: 'anti-aliased capital C with cedilla',
    304: 'opening between two grey posts above an orange plank floor; soft alpha edge around the opening',
    1586: 'horizontal band of dark blue that grows lighter to its middle, each row one colour',
    1692: 'black hooded figure with a scythe, hard edged; the mirror image of 4035 and 4036',
    1759: 'soft spot of two concentric discs, one and two steps darker than the white ground',
    2873: 'grey ramp up and down, an exact palindrome of 256 four-bit texels',
    2951: 'green vertical gradient, as 3064 without its light line',
    3312: 'one transparent row, then green, lime, yellow, orange and red bands of three rows each',
    3352: 'small green grenade or bottle with a grey top on a transparent ground',
    3580: 'white aeroplane silhouette with a soft rim',
    3775: 'one parachutist hanging below an open parachute',
    4679: 'green panel with a dark slot and five rivets',
}
# What the check of another family says about the row.
MISSES = {
    'halfword-glyph': 'no landed row layout: the linear and the 32-bit-swap readings are broken letters',
    304: 'row_pitch refuses it (sign test, 23 of 32 rows); texture_tmem_structure dropped it earlier '
         '(layout margin 1.267, below 1.3)',
    1586: 'row_pitch has nothing to measure: every stored row is one colour at 16 wide and at 8 wide; '
          'texture_structured_sources refuses it, because 8 wide differs less from row to row',
    1692: 'texture_row_pitch holds it: the nibbles are 0 and 1 only, which I4 and IA4 both read',
    1759: 'texture_row_pitch holds it: the texels are four bits wide, but its checks do not choose between I4 and IA4',
    2873: 'one stored row has no row pitch; the descriptor uploads 256 bytes, the payload holds 128',
    2951: 'row_pitch refuses it (sign test, 14 of 18 rows); the picture looks alike at 8, 16 and 32 wide',
    3312: 'row_pitch has nothing to measure: every stored row is one colour at 8 wide and at 4 wide',
    3352: 'the CI4 palette-order test cannot judge a palette with eleven empty slots; it stays unchanged',
    3580: 'nibble_evidence refuses I4 64x64 (midpoint ratio 0.930, limit 0.8) and accepts I8 32x64, '
          'which is wrong',
    3775: 'nibble_evidence does not support I4 (midpoint ratio 0.832, limit 0.8)',
    4679: 'row_pitch refuses it (sign test, 14 of 16 rows)',
}
# (rows that agree, rows with evidence) of the committed width, which must also
# be the strict best of every pitch that divides the payload.
ROWS_AGREEING = {304: (23, 32), 1692: (126, 126), 1759: (50, 50), 2951: (14, 18), 3580: (49, 51),
                 3775: (121, 122), 4679: (14, 16)}
# resource: (consumer-proven twin, the family that proves the twin, equal colours at the same positions)
TWINS = {2951: (3064, 'ci8-proven', 405)}
# resource: (the drawn IA8 textures with the families that prove them, in stored row order,
#            texels set in both pictures, texels set in either)
DRAWN = {1692: (((4036, 'model-material'), (4035, 'native-proven')), 3394, 3682)}
# descriptor address, declared width, height, format, size
DESCRIPTORS = {2873: (0x80091100, 256, 1, 4, 1), 3775: (0x80091858, 64, 64, 4, 0)}
POINTER_3775 = 0x8008CA4C + 66 * 4
# Both draw descriptor 0x80091100: address, size, SHA-1.
DRAWS_2873 = ((0x150D4300, 1728, '006de98781a29f955a016a8872840e45ee011833'),
              (0x151B7C38, 1684, 'bf01745bc8d1d36403ba4a1368e6de9619add2da'))
SCOPES = {
    1586: 'supported, not proven: the RGBA16 format is inferred and the 16x16 size is inferred; no consumer is '
          'known, and other widths are not excluded (8x32 fits the bytes too, with every row doubled)',
    1692: 'the IA4 format rests on the drawn textures 4035 and 4036; no loader or load command of 1692 '
          'is known, and that it is an unused earlier version of them is inference',
    1759: 'supported, not proven: I4 is the likelier reading, IA4 is not excluded; the two right-hand columns '
          'hold ground only, so a visible picture 62 wide is inference; no consumer is known',
    2873: 'stored as I4 256x1; the game samples the same 128 bytes as I8 128x1 and its descriptor '
          'uploads 256 bytes, past the payload',
    3312: 'supported, not proven: the RGBA16 format is inferred and the 8x16 size is inferred; no consumer is '
          'known, no other RGBA16 texture is this narrow, reduced levels aside, and 4x32 is not excluded (every row doubled)',
    3775: 'the descriptor declares and uploads only the first 64 stored rows (2,048 of 4,096 bytes); '
          'the other 64 rows have no known reader; the I4 format rests on the descriptor',
}


def require(condition, resource: int, message: str) -> None:
    if not condition:
        raise ValueError(f'pinned texture {resource}: {message}')


def validate_records(records=None) -> None:
    """Table invariants that need no ROM; a basis covers its named resources only."""
    records = RECORDS if records is None else records
    resources = [record[0] for record in records]
    if resources != sorted(set(resources)) or set(resources) != set(REVIEW):
        raise ValueError('pinned texture records must be unique, ordered and reviewed')
    for resource, kind, fmt, _, _, row, origin, digest in records:
        require(kind in KINDS and resource in KINDS[kind], resource, f'the {kind} basis is not approved for it')
        require((row == HALFWORD) == (resource in t.HALFWORD_ROW_RESOURCES), resource,
                'the halfword row layout belongs to its six glyphs')
        require(origin in ('top-left', 'bottom-left') and fmt in pitch.BITS and len(digest) == 40,
                resource, 'invalid record')


def swap_rows(payload: bytes, row_bytes: int, mask: int) -> list[bytes]:
    """Rows with byte ``column ^ mask`` read on odd rows."""
    return [bytes(payload[start + (column ^ (mask if start // row_bytes % 2 else 0))]
                  for column in range(row_bytes)) for start in range(0, len(payload), row_bytes)]


def nibble_order(payload: bytes, width: int) -> tuple[int, int]:
    """(bytes whose nibbles fit their neighbours as stored, bytes that fit better exchanged).

    Four-bit texels continue across a byte; the low nibble of an 8-bit texel does not.
    """
    stored = exchanged = 0
    for row in swap_rows(payload, width // 2, 4):
        texels = [nibble for byte in row for nibble in (byte >> 4, byte & 15)]
        for k in range(2, len(texels) - 2, 2):
            before, high, low, after = texels[k - 1:k + 3]
            order = abs(before - high) + abs(low - after) - abs(before - low) - abs(high - after)
            stored += order < 0
            exchanged += order > 0
    return stored, exchanged


def equal_colours(rows, words, twin_rows, twin_words) -> tuple[int, int]:
    """(texels of equal colour in place, most when the twin is moved by one texel)."""
    counts = {}
    for dy in (-1, 0, 1):
        for dx in (-1, 0, 1):
            counts[dx, dy] = sum(
                words[value] == twin_words[twin_rows[y + dy][x + dx]]
                for y, row in enumerate(rows) for x, value in enumerate(row)
                if 0 <= y + dy < len(rows) and 0 <= x + dx < len(row))
    return counts.pop((0, 0)), max(counts.values())


def twin_evidence(resource: int, payload: bytes, contract: dict, twin_payload, twin_contract) -> dict:
    """The twin's own proven contract declares this geometry, and the pictures coincide in place."""
    twin, family, expected = TWINS[resource]
    keys = ('format', 'width', 'height', 'row_layout')
    # The twin's geometry counts only while the consumer-proven family named here supplies it.
    require(isinstance(twin_contract, Mapping) and twin_payload is not None and len(twin_payload) == len(payload)
            and twin_contract.get('family') == family
            and all(twin_contract[key] == contract[key] for key in keys),
            resource, f'twin {twin} has no contract of this geometry')
    fmt, width, height = (contract[key] for key in keys[:3])
    grids = []
    for data in (payload, twin_payload):
        flat = indexed.indices(data[:-512], fmt, width, height)
        grids += [flat[k:k + width] for k in range(0, len(flat), width)], indexed.tlut_words(data, fmt)
    equal, moved = equal_colours(*grids)
    require(equal == expected and moved < equal, resource, f'it no longer matches twin {twin}')
    return {'twin': twin, 'twin_family': twin_contract['family'], 'equal_colours': equal,
            'texels': width * height, 'equal_when_moved_one_texel': moved}


def rim_evidence(resource: int, payload: bytes) -> dict:
    """Read as IA4, dark rim texels would be opaque black and light ones transparent."""
    texels = [nibble for byte in payload for nibble in (byte >> 4, byte & 15)]
    rim = [value for value in texels if value not in (0, 15)]
    measured = {'nibble_order': list(nibble_order(payload, 64)), 'rim_texels': len(rim),
                'ia4_black_but_opaque': rim.count(1), 'ia4_light_but_transparent': rim.count(14) + rim.count(12)}
    require(measured == {'nibble_order': [118, 0], 'rim_texels': 135, 'ia4_black_but_opaque': 18,
                         'ia4_light_but_transparent': 29}, resource, 'its nibble order or rim changed')
    return measured


def silhouette_evidence(resource: int, payload: bytes, drawn) -> dict:
    """The drawn IA8 halves are black with the shape in the alpha, and it is this picture mirrored."""
    halves, both, either = DRAWN[resource]
    drawn_rows = []
    for (half, family), (data, contract) in zip(halves, drawn, strict=True):
        require(isinstance(contract, Mapping) and data is not None and len(data) == 4096
                and contract.get('family') == family
                and [contract.get(key) for key in ('format', 'width', 'height', 'row_layout')]
                == ['ia8', 64, 64, TMEM], resource, f'drawn texture {half} has no IA8 64x64 contract')
        require(all(value < 16 for value in data), resource, f'drawn texture {half} is no longer black')
        drawn_rows += swap_rows(data, 64, 4)
    rows = [[nibble for byte in row for nibble in (byte >> 4, byte & 15)] for row in swap_rows(payload, 32, 4)]
    # IA4 nibble 1 is intensity 0 with the alpha bit set, nibble 0 is fully transparent.
    require({nibble for row in rows for nibble in row} == {0, 1}, resource, 'its nibbles are not 0 and 1 only')
    # Pairs of (set here, at least half opaque in the mirrored drawn picture), in place and moved by one texel.
    counts = {}
    for dy in (-1, 0, 1):
        for dx in (-1, 0, 1):
            pairs = [(row[x], 0 <= y + dy < 128 and 0 <= x + dx < 64 and drawn_rows[y + dy][63 - x - dx] >= 8)
                     for y, row in enumerate(rows) for x in range(64)]
            counts[dx, dy] = sum(bool(a and b) for a, b in pairs), sum(bool(a or b) for a, b in pairs)
    found = counts.pop((0, 0))
    require(found == (both, either) and max(value[0] for value in counts.values()) < both, resource,
            'it no longer matches the drawn textures')
    return {'nibble_order': list(nibble_order(payload, 64)), 'drawn_textures': [half for half, _ in halves],
            'drawn_intensity': 0, 'texels_set': sum(map(sum, rows)), 'set_in_both': both, 'set_in_either': either,
            'set_in_both_when_moved_one_texel': max(value[0] for value in counts.values())}


def disc_evidence(resource: int, payload: bytes) -> dict:
    """Two concentric discs, each one step darker than what surrounds it."""
    rows = [[nibble for byte in row for nibble in (byte >> 4, byte & 15)] for row in swap_rows(payload, 32, 4)]
    steps = {}
    for a, b in ([pair for row in rows for pair in zip(row, row[1:])]
                 + [pair for above, row in zip(rows, rows[1:]) for pair in zip(above, row)]):
        if a != b:
            key = f'{max(a, b)}-{min(a, b)}'
            steps[key] = steps.get(key, 0) + 1
    # First and last column, then row, of the texels at least this dark.
    spans = {}
    for value in (14, 13):
        held = [(x, y) for y, row in enumerate(rows) for x, texel in enumerate(row) if texel <= value]
        spans[value] = [f(axis) for axis in zip(*held) for f in (min, max)]
    measured = {'nibble_order': list(nibble_order(payload, 64)), 'values': sorted({v for row in rows for v in row}),
                'steps_between_neighbours': steps, 'disc_spans': spans}
    require(measured == {'nibble_order': [74, 0], 'values': [13, 14, 15],
                         'steps_between_neighbours': {'15-14': 204, '14-13': 118},
                         'disc_spans': {14: [6, 55, 6, 55], 13: [17, 44, 17, 44]}},
            resource, 'its steps or discs changed')
    return {**measured, 'disc_spans': {str(value): span for value, span in spans.items()}}


def band_evidence(resource: int, payload: bytes) -> dict:
    """Every 32-byte block is one RGBA5551 colour, a step at most from the next in each channel."""
    blocks = [payload[k:k + 32] for k in range(0, len(payload), 32)]
    words = [int.from_bytes(block[:2], 'big') for block in blocks]
    colours = [(word >> 11, word >> 6 & 31, word >> 1 & 31, word & 1) for word in words]
    largest = max(abs(a - b) for one, two in zip(colours, colours[1:]) for a, b in zip(one, two))
    require(len(blocks) == 16 and all(block == block[:2] * 16 for block in blocks) and largest == 1
            and all(one != two for one, two in zip(words, words[1:])), resource,
            'its rows are no longer sixteen neighbouring colours')
    return {'uniform_rows': len(blocks), 'largest_channel_step': largest,
            'also_reads_as': '8x32 with every row doubled'}


def strip_evidence(resource: int, payload: bytes) -> dict:
    """One transparent and five opaque RGBA5551 bands, whose edges allow no row wider than 16 bytes."""
    blocks = [payload[k:k + 16] for k in range(0, len(payload), 16)]
    require(len(blocks) == 16 and all(block == block[:2] * 8 for block in blocks)
            and [block[1] & 1 for block in blocks] == [0] + [1] * 15, resource,
            'its rows are no longer one transparent and fifteen opaque ones of one colour each')
    bands = []
    for block in blocks:
        if bands and bands[-1][0] == block:
            bands[-1][1] += 1
        else:
            bands.append([block, 1])
    require([count for _, count in bands] == [1, 3, 3, 3, 3, 3], resource, 'its bands changed')
    return {'uniform_rows': len(blocks), 'rows_of_each_band': [count for _, count in bands],
            'colours': [f'0x{band[:2].hex().upper()}' for band, _ in bands],
            'also_reads_as': '4x32 with every row doubled'}


# The one reading each of these bases supports, whatever a record states.
RIM_READINGS = {3580: ('i4', 64, 64)}
SILHOUETTE_READINGS = {1692: ('ia4', 64, 128)}
DISC_READINGS = {1759: ('i4', 64, 62)}
BAND_READINGS = {1586: ('rgba16', 16, 16)}
STRIP_READINGS = {3312: ('rgba16', 8, 16)}


def shapes(rows: list[list[int]]) -> int:
    """Connected groups (eight neighbours) of non-zero texels."""
    left, count = {(x, y) for y, row in enumerate(rows) for x, value in enumerate(row) if value}, 0
    while left:
        count += 1
        queue = [left.pop()]
        while queue:
            x, y = queue.pop()
            near = {(x + i, y + j) for i in (-1, 0, 1) for j in (-1, 0, 1)} & left
            left -= near
            queue.extend(near)
    return count


def glyph_evidence(resource: int, payload: bytes) -> dict:
    """The halfword exchange is the smoothest row rule and the only one with a repeated last column."""
    rough, repeated = {}, {}
    for name, mask in ((LINEAR, 0), (HALFWORD, 2), (TMEM, 4)):
        rows = swap_rows(payload, 8, mask)
        rough[name] = sum(abs(a - b) for above, row in zip(rows, rows[1:]) for a, b in zip(above, row))
        repeated[name] = sum(row[6] == row[7] for row in rows)
    count = len(payload) // 8
    require(all(rough[HALFWORD] < value for name, value in rough.items() if name != HALFWORD)
            and [name for name, value in repeated.items() if value == count] == [HALFWORD],
            resource, 'the stored rows do not single out the halfword exchange')
    return {'rule': 'odd rows exchange the 16-bit halves of each 32-bit word',
            'vertical_difference': rough, 'rows_with_equal_last_columns': repeated}


def pitch_evidence(resource: int, payload: bytes, fmt: str, width: int, height: int) -> dict:
    """The committed width measures best; the pinned count says how far the sign test got."""
    measured = pitch.measure(payload, fmt, width, height)
    require(measured is not None and measured['agreement'] > measured['next_agreement']
            and measured['agreement'] >= pitch.AGREEMENT
            and (measured['rows_agreeing'], measured['rows_with_evidence']) == ROWS_AGREEING[resource],
            resource, 'the stored rows no longer measure as reviewed')
    return {'rule': 'best of every pitch that divides the payload', **pitch.recorded(measured)}


def grenade_evidence(resource: int, payload: bytes) -> dict:
    words = indexed.tlut_words(payload, 'ci4')
    counts = {}
    for width, height in ((16, 16), (32, 8), (64, 4)):
        flat = indexed.indices(payload[:-32], 'ci4', width, height)
        counts[f'{width}x{height}'] = shapes([flat[k:k + width] for k in range(0, len(flat), width)])
    used = set(flat)
    coupling = indexed.coupling(used, words, opaque_when_full=False)
    require(used == set(range(5)) and coupling is not None
            and coupling['rule'] == 'unused-slots-share-one-filler'
            and [size for size, count in counts.items() if count == 1] == ['16x16'],
            resource, 'palette prefix or connected shape changed')
    return {'indices': '0-4', 'tlut_coupling': coupling, 'connected_shapes': counts}


def descriptor_evidence(resource: int, payload: bytes, game, layout: dict) -> dict:
    """The descriptor in game data still names the resource as reviewed."""
    address, width, height, fmt, size = DESCRIPTORS[resource]
    raw = h.data_slice(game.data, layout['game_data_vram'], address, address + 12)
    pointer, count, flags, *declared = struct.unpack('>IBBHHBB', raw)
    if pointer >= 0x80000000:
        pointer, = struct.unpack('>I', h.data_slice(game.data, layout['game_data_vram'], pointer, pointer + 4))
    require((pointer, count, flags, declared) == (resource, 1, 0, [width, height, fmt, size]),
            resource, 'its descriptor changed')
    evidence = {'descriptor': f'0x{address:08X}',
                'declared': {'width': width, 'height': height, 'format': fmt, 'size': size},
                'declared_bytes': width * height * (4 << size) // 8, 'stored_bytes': len(payload)}
    if resource == 3775:
        word = h.data_slice(game.data, layout['game_data_vram'], POINTER_3775, POINTER_3775 + 4)
        order = nibble_order(payload, 64)
        require(word == struct.pack('>I', address) and order == (247, 0), resource,
                'its pointer-table entry or nibble order changed')
        return {**evidence, 'pointer_table_entry': 'D_8008CA4C[66]', 'nibble_order': list(order)}
    descriptors.verified_descriptors(game.code, layout['game_vram'], game.data, layout['game_data_vram'])
    for start, length, digest in DRAWS_2873:
        code = h.data_slice(game.code, layout['game_vram'], start, start + length)
        require(hashlib.sha1(code).hexdigest() == digest, resource, f'its consumer func_{start:08X} changed')
    texels = [nibble for byte in payload for nibble in (byte >> 4, byte & 15)]
    require(texels == texels[::-1] and payload != payload[::-1], resource, 'the four-bit palindrome is gone')
    return {**evidence, 'four_bit_palindrome': True}


def storage_evidence(record, payload: bytes, game, layout: dict) -> dict:
    resource, kind, fmt, width, height = record[:5]
    if kind == 'nibble-order-and-rim':
        # Before any measurement: the landed checks prefer a wrong I8 32x64 reading of 3580.
        require(RIM_READINGS.get(resource) == (fmt, width, height), resource,
                'the nibble order and rim test support I4 64x64 only')
    if kind == 'drawn-silhouette':
        require(SILHOUETTE_READINGS.get(resource) == (fmt, width, height), resource,
                'the drawn textures support IA4 64x128 only')
    if kind == 'single-step-discs':
        require(DISC_READINGS.get(resource) == (fmt, width, height), resource, 'the ruling covers I4 64x62 only')
    if kind == 'uniform-row-band':
        require(BAND_READINGS.get(resource) == (fmt, width, height), resource, 'the ruling covers RGBA16 16x16 only')
        return band_evidence(resource, payload)
    if kind == 'uniform-row-strip':
        require(STRIP_READINGS.get(resource) == (fmt, width, height), resource, 'the ruling covers RGBA16 8x16 only')
        return strip_evidence(resource, payload)
    if kind == 'halfword-glyph':
        return {'rows': glyph_evidence(resource, payload)}
    if resource == 2873:
        return descriptor_evidence(resource, payload, game, layout)
    if resource == 3352:
        return grenade_evidence(resource, payload)
    result = {'row_pitch': pitch_evidence(resource, payload, fmt, width, height)}
    if kind == 'descriptor':
        result.update(descriptor_evidence(resource, payload, game, layout))
    if fmt == 'ci8':
        result['palette_domain'] = pitch.palette_domain(payload)
        require(result['palette_domain'] is not None, resource, 'the CI8 palette rule fails')
    if kind == 'nibble-order-and-rim':
        result.update(rim_evidence(resource, payload))
    if kind == 'single-step-discs':
        result.update(disc_evidence(resource, payload))
    return result


def packed_size(fmt: str, width: int, height: int) -> int:
    return width * height * pitch.BITS[fmt] // 8 + {'ci4': 32, 'ci8': 512}.get(fmt, 0)


def reversible(contract: dict, payload: bytes) -> bool:
    """The texture family's PNG codecs restore every byte."""
    fmt, row, width, height = (contract[key] for key in ('format', 'row_layout', 'width', 'height'))
    try:
        if fmt in ('ci4', 'ci8'):
            encode = t.encode_indexed_png if fmt == 'ci4' else t.encode_ci8_png
            decode = t.decode_indexed_png if fmt == 'ci4' else t.decode_ci8_png
            return decode(encode(payload, row, width, height), row, width, height) == payload
        if fmt == 'rgba16':
            return texture_rgba16.decode_png(texture_rgba16.encode_png(payload, row, width, height),
                                             row, width, height) == payload
        # The source origin only turns the PNG over.
        png = texture_native.encode_png(payload, fmt, row, width, height)
        return texture_native.decode_png(png, fmt, row, width, height) == payload
    except (ValueError, IndexError):
        return False


def record_contract(record, payload: bytes | None, game, layout: dict,
                    twin_payload: bytes | None = None, twin_contract=None, drawn=()) -> dict:
    """Prove one record against its payload, or raise."""
    resource, kind, fmt, width, height, row, origin, digest = record
    require(kind in KINDS and resource in KINDS[kind], resource, f'the {kind} basis is not approved for it')
    require(payload is not None, resource, 'missing from the flat archive')
    require(hashlib.sha1(payload).hexdigest() == digest, resource, 'differs from its reviewed payload')
    require(len(payload) == packed_size(fmt, width, height), resource, 'size differs from its reviewed contract')
    evidence = storage_evidence(record, payload, game, layout)
    contract = {'format': fmt, 'width': width, 'height': height, 'row_layout': row, 'source_origin': origin}
    if resource in TWINS:
        evidence.update(twin_evidence(resource, payload, contract, twin_payload, twin_contract))
    if resource in DRAWN:
        evidence.update(silhouette_evidence(resource, payload, drawn))
    require(reversible(contract, payload), resource, 'no exact PNG inverse')
    if resource in IMAGE_NAMES:
        contract['image_name'] = IMAGE_NAMES[resource]
    consumer = None
    if resource == 2873:
        consumer = {'descriptor': '0x80091100',
                    'native_consumers': {f'func_{address:08X}': sha1 for address, _, sha1 in DRAWS_2873}}
    return dict(contract, family=FAMILY, consumer=consumer, storage_evidence={
        'kind': kind, 'ruling': RULINGS.get(resource, RULING), 'misses': MISSES.get(resource, MISSES.get(kind)), **evidence,
        'review': REVIEW[resource], 'payload_sha1': digest, 'scope': SCOPES.get(resource, SCOPE)})


def load(root, rom: bytes, entries, classified) -> dict[int, dict]:
    """Contracts for the catalog; a record any other family classifies raises.

    ``classified`` maps every resource classified so far to its contract, which
    the near-twin and drawn-silhouette rows need.
    """
    _, layout = h.resolve_rom('us', root / 'roms/baserom.us.z64')
    if hashlib.sha1(rom).hexdigest() not in layout['normalized_sha1']:
        raise ValueError('pinned texture reference ROM changed')
    game = h.parse_game_archive(rom[layout['game_start']:layout['game_end']])
    indexed.verified_resolver(game.code, layout['game_vram'])
    validate_records()
    payloads = {entry.index: entry.data for entry in entries}
    for record in RECORDS:
        require(record[0] not in classified, record[0], 'already has a contract; remove its record')
    result = {}
    for record in RECORDS:
        known = classified if isinstance(classified, Mapping) else {}
        twin = TWINS.get(record[0], (None,))[0]
        drawn = [(payloads.get(half), known.get(half)) for half, _ in DRAWN.get(record[0], ((),))[0]]
        result[record[0]] = record_contract(record, payloads.get(record[0]), game, layout,
                                            payloads.get(twin), known.get(twin), drawn)
    return result
