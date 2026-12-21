"""Reviewed small indexed source images that no recovered consumer names.

These flat resources use the storage of the consumer-proven indexed textures:

* single-level CI8: one index byte per pixel, then a 256-entry RGBA5551 TLUT
  in the last 0x200 bytes;
* single-level CI4: one index nibble per pixel, then a 16-entry TLUT in the
  last 0x20 bytes;
* CI4 mip chain: a 32x64 base and four reduced levels stored in whole
  eight-byte TMEM rows, then a 16-entry TLUT in the last 0x20 bytes.

func_1510CE60 relocates every mode-one palette reference to payload end -
0x200 and every mode-two reference to payload end - 0x20. No display list,
descriptor, table or immediate that the reviewed catalogs read names these
resources, so a contract is admitted on storage evidence alone:

* TLUT coupling: the TLUT slots that no pixel references all hold one filler
  word (or the palette is completely used, opaque and free of repeated words);
* TLUT order (every CI4 contract): the stored order of the sixteen TLUT words
  gives a smaller image statistic than pseudo-random permutations of those
  words do; a completely used palette is no evidence without this test;
* geometry: the committed width and height give the smoothest rows of all
  geometries that are tested for that decoded size, by a margin at which the
  measure never disagrees with a consumer-derived sibling contract; a smaller
  margin needs an explicit image review entry;
* mip chains: every stored texel outside the visible width of a reduced level
  is a zero nibble, and every reduced level is at least as close to the 2x2
  average of the level above it as to the same average taken at the mirrored
  position (closer by a calibrated margin when summed over the levels). Zero
  padding alone does not exclude a CI8 image whose padding positions fall in
  zero index bytes; the box-average and TLUT-order rules do.

The contract covers the complete stored payload. It claims no consumer, no
runtime placement and no rendered appearance. Width and height are the reviewed
source-image geometry; the image content never selects them at load time.
"""
from __future__ import annotations

import hashlib
import struct
from fractions import Fraction

try:
    from scripts import hud_assets as h, texture_assets as t, texture_mip_chain as chain
except ModuleNotFoundError:
    import hud_assets as h
    import texture_assets as t
    import texture_mip_chain as chain


FAMILY = 'indexed-source-image'
SCOPE = ('complete-stored-source-image-only; no-recovered-consumer; '
         'no-runtime-placement-or-appearance-claim')

# func_1510CE60 resolves display-list resource words. With mode bit 0 set it
# replaces the loaded address by payload + decoded size - 0x200; otherwise,
# with mode bit 1 set, by payload + decoded size - 0x20.
RESOLVER = (0x1510CE60, 652, '9a12376e197e0ae05d6d351d5d538865aa7dcc68')
TLUT_RULE = {
    0x1510CFBC: 0x31390001,  # andi t9, t1, 1
    0x1510CFCC: 0x13200006,  # beqz t9, mode-two test
    0x1510CFD4: 0x8FAF0424,  # lw t7, decoded size
    0x1510CFD8: 0x004F7021,  # addu t6, v0, t7
    0x1510CFDC: 0x25C2FE00,  # addiu v0, t6, -0x200
    0x1510CFE4: 0xAD020004,  # sw v0, 4(t0)
    0x1510CFE8: 0x31390002,  # andi t9, t1, 2
    0x1510CFEC: 0x13200004,  # beqz t9, no palette relocation
    0x1510CFF0: 0x8FAF0424,  # lw t7, decoded size
    0x1510CFF4: 0x004F7021,  # addu t6, v0, t7
    0x1510CFF8: 0x25C2FFE0,  # addiu v0, t6, -0x20
    0x1510CFFC: 0xAD020004,  # sw v0, 4(t0)
}
TLUT_ENTRIES = {'ci8': 256, 'ci4': 16}
TLUT_MODE = {'ci8': 'mode bit 0: payload end - 0x200', 'ci4': 'mode bit 1: payload end - 0x20'}

# Geometries the row measure compares, per format and decoded size: every
# geometry that a consumer-proven single-level sibling of that size uses, and
# further power-of-two geometries of the same area that the TMEM row layout can
# store. Additional candidates only make the rule stricter.
GEOMETRIES = {
    'ci8': {
        4608: ((64, 64), (128, 32), (32, 128)),
        2560: ((64, 32), (32, 64), (128, 16), (16, 128)),
        1536: ((32, 32), (64, 16), (16, 64)),
        768: ((16, 16), (32, 8), (8, 32)),
    },
    'ci4': {
        1056: ((64, 32), (32, 64), (128, 16), (16, 128)),
    },
}
# At these margins the measure agrees with all consumer-derived sibling
# contracts; the smallest margins of a disagreeing sibling are 0.708 (CI8) and
# 0.611 (CI4, a tiled-view landscape tile), see calibrate.py.
CALIBRATED_MARGIN = {'ci8': Fraction(2, 3), 'ci4': Fraction(1, 2)}

# CI4 mip chain of the 83 consumer-proven model-storage siblings of 1,536
# bytes: (offset, stored width, height, visible width, visible height).
MIP_LEVELS = ((0, 32, 64, 32, 64), (1024, 16, 32, 16, 32), (1280, 16, 16, 8, 16),
              (1408, 16, 8, 4, 8), (1472, 16, 4, 2, 4))
MIP_CHAIN_SIZE = 1536
# The same chain as a guLoadTextureBlockMipMap layout of texture_mip_chain: its
# generator must rebuild levels 1-4 byte for byte from level 0 and the TLUT.
SDK_CHAIN_LAYOUT = {'format': 'ci4', 'width': 32, 'height': 64, 'level_count': 5, 'alignment': None}
# No reduced level may be farther from the box average at its own position
# than from the one at the mirrored position, and summed over the reduced
# levels the texels must be at most this fraction as far. The largest ratio of
# a proven sibling is 0.553 (calibrate.py); the smallest ratio of a sibling of
# another format, with its padding texels forced to zero, is 0.718
# (research/mip_explore.py).
MIP_MARGIN = Fraction(2, 3)

# TLUT order test for CI4 contracts. PERMUTATIONS pseudo-random orders of the
# sixteen TLUT words are drawn from a fixed generator; at most
# PERMUTATION_LIMIT of them may give a statistic at or below the stored
# order's, which is the permutation-test level (1 + 9) / (1 + 999) = 1/100 for
# the hypothesis that the trailing 0x20 bytes are not ordered by the indices.
# All 83 proven chains score 0 of 999 (calibrate.py).
PERMUTATIONS = 999
PERMUTATION_LIMIT = 9
PERMUTATION_SEED = 0x43495F34

# (format, width, height), runtime resource IDs. Reviewed source-image geometry.
IMAGES = (
    (('ci8', 64, 64), (4389,)),
    (('ci8', 64, 32), (3735,)),
    (('ci8', 32, 64), (4522,)),
    (('ci8', 16, 128), (4316,)),
    (('ci8', 64, 16), (900,)),
    (('ci8', 32, 32), (
        952, 1043, 1069, 1257, 1264, 1271, 1408, 1571, 1572, 1635, 1737, 1738, 1739, 1740,
        1826, 1828, 1892, 1893, 2359, 2667, 2887, 2949, 3412, 3413, 3414, 3716, 3717, 3730, 3731,
        3732, 3733, 3734, 4315, 4681, 4685, 4687)),
    (('ci8', 16, 64), (4317,)),
    (('ci8', 16, 16), (
        1092, 1705, 1741, 1742, 2325, 2876, 2877, 2878, 2879, 2880, 2881, 2882, 2884, 2885,
        2886, 2888, 2889, 2890, 2891, 2892, 2893, 2894, 2895, 2896, 2897, 2898, 2899,
        2900, 2901, 2902, 2903, 2904, 2905, 2906, 4041, 4043, 4046, 4191, 4338, 4683)),
    (('ci4', 64, 32), (515, 517)),
    (('ci4', 32, 64), (1655,)),
)
# 32x64 five-level CI4 mip chains (MIP_LEVELS).
MIP_CHAINS = (379, 380, 1265, 2392, 3360, 3937, 4131, 4524, 4691, 4806, 7205, 7664)

# The row measure prefers the committed geometry to every other tested one, but
# not by the calibrated margin. These rest on review of the decoded image, like
# texture_ci8.TRANSPOSED_PREVIEW_INDICES.
REVIEWED_GEOMETRY = {
    2880: "black 'Del' key legend on white, 2876-2906 keyboard glyph series",
    2898: "black return-arrow key legend on white, 2876-2906 keyboard glyph series",
}

# Byte-identical to a resource whose consumer contract is already reviewed;
# that contract's format and geometry apply to the same bytes.
DUPLICATES = {1043: 3963, 1635: 1636}
DUPLICATE_CONTRACT = ('ci8', 32, 32)


def image_table() -> dict[int, tuple[str, int, int]]:
    """Resource -> (format, width, height); mip chains are ('ci4-mip', 32, 64)."""
    table = {}
    rows = IMAGES + ((('ci4-mip', MIP_LEVELS[0][1], MIP_LEVELS[0][2]), MIP_CHAINS),)
    for contract, resources in rows:
        for resource in resources:
            if resource in table:
                raise ValueError(f'indexed source image listed twice: {resource}')
            table[resource] = contract
    if (set(REVIEWED_GEOMETRY) - set(table) or set(DUPLICATES) - set(table)
            or set(DUPLICATES.values()) & set(table)
            or any(table[resource] != DUPLICATE_CONTRACT for resource in DUPLICATES)
            or any(table[resource][0] == 'ci4-mip' for resource in REVIEWED_GEOMETRY)):
        raise ValueError('indexed source image evidence tables disagree')
    return table


def tlut_words(payload: bytes, fmt: str) -> tuple[int, ...]:
    entries = TLUT_ENTRIES[fmt]
    return struct.unpack(f'>{entries}H', payload[-2 * entries:])


def colors(words) -> list[tuple[int, int, int, int]]:
    return [((word >> 11) & 31, (word >> 6) & 31, (word >> 1) & 31, 8 * (word & 1))
            for word in words]


def indices(plane: bytes, fmt: str, width: int, height: int) -> list[int]:
    """Texel indices of one stored plane, rows restored from the TMEM layout."""
    if fmt == 'ci8':
        if width % 8 or len(plane) != width * height:
            raise ValueError('CI8 source image geometry does not cover the index plane')
        return list(t.convert_ci8_row_layout(plane, t.ROW_LAYOUT_TMEM, width, height))
    if fmt != 'ci4' or width % 16 or len(plane) * 2 != width * height:
        raise ValueError('CI4 source image geometry does not cover the index plane')
    rows = t.convert_row_layout(plane, t.ROW_LAYOUT_TMEM, width, height)
    return [nibble for byte in rows for nibble in (byte >> 4, byte & 15)]


def single_level(payload: bytes, fmt: str) -> bytes | None:
    """The index plane of a single-level image of a listed size, or None."""
    if fmt not in GEOMETRIES or len(payload) not in GEOMETRIES[fmt]:
        return None
    return payload[:-2 * TLUT_ENTRIES[fmt]]


def coupling(used: set[int], words, *, opaque_when_full: bool) -> dict | None:
    """Return how the TLUT is tied to the referenced indices, or None.

    Authored palettes fill every slot that no pixel uses with one word. Two or
    more unused slots holding one word cannot be explained by another format.
    A palette with at most one unused slot qualifies only when no two used
    slots hold the same word and, for a single-level image, every used colour
    is opaque: the properties all such proven siblings have (calibrate.py).
    That is a consistency condition, not proof: with `opaque_when_full` false
    ('full-palette') it only says that sixteen different words follow the
    indices. CI4 contracts therefore also need `tlut_order`.
    """
    if len({words[index] for index in used}) < 2:
        return None  # A one-colour image carries no evidence of either kind.
    unused = [word for index, word in enumerate(words) if index not in used]
    if len(unused) >= 2:
        if len(set(unused)) != 1:
            return None
        return {'rule': 'unused-slots-share-one-filler', 'used_colors': len(used),
                'unused_slots': len(unused), 'filler_word': f'0x{unused[0]:04X}'}
    if len({words[index] for index in used}) != len(used):
        return None  # A completely used palette that repeats a colour is not one.
    if opaque_when_full and not all(words[index] & 1 for index in used):
        return None
    return {'rule': 'full-opaque-palette' if opaque_when_full else 'full-palette',
            'used_colors': len(used), 'distinct_used_words': len(used),
            'unused_slots': len(unused)}


def tlut_coupling(payload: bytes, fmt: str) -> dict | None:
    """TLUT coupling of a single-level CI8 or CI4 payload, or None."""
    plane = single_level(payload, fmt)
    if plane is None:
        return None
    if fmt == 'ci8':
        used = set(plane)
    else:
        used = {nibble for byte in set(plane) for nibble in (byte >> 4, byte & 15)}
    return coupling(used, tlut_words(payload, fmt), opaque_when_full=True)


def permutations() -> tuple[tuple[int, ...], ...]:
    """The fixed pseudo-random orders of the sixteen CI4 TLUT slots."""
    if not _PERMUTATIONS:
        state = PERMUTATION_SEED
        for _ in range(PERMUTATIONS):
            order = list(range(TLUT_ENTRIES['ci4']))
            for last in range(len(order) - 1, 0, -1):  # Fisher-Yates
                state = (state * 1103515245 + 12345) & 0x7FFFFFFF
                other = (state >> 8) % (last + 1)
                order[last], order[other] = order[other], order[last]
            _PERMUTATIONS.append(tuple(order))
    return tuple(_PERMUTATIONS)


_PERMUTATIONS: list[tuple[int, ...]] = []


def tlut_order(statistic, words) -> dict | None:
    """Permutation test of the stored order of a 16-entry TLUT, or None.

    `statistic(palette)` is an image measure that is small when the indices
    are read through the right colours. If the trailing words were not the
    palette of these indices, the stored order would be one arbitrary order
    among 16! and would rarely give the smallest value.
    """
    palette = colors(words)
    stored = statistic(palette)
    at_or_below, smallest = 0, None
    for order in permutations():
        value = statistic([palette[slot] for slot in order])
        smallest = value if smallest is None else min(smallest, value)
        if value <= stored:
            at_or_below += 1
            if at_or_below > PERMUTATION_LIMIT:
                return None
    return {'rule': 'stored-order-beats-permuted-tlut', 'permutations': PERMUTATIONS,
            'at_or_below_stored': at_or_below, 'limit': PERMUTATION_LIMIT,
            'stored': stored, 'smallest_permuted': smallest}


def neighbour_terms(rows: list[int], width: int, height: int) -> list[tuple[int, int, int]]:
    """(index, index, count) of horizontally and vertically adjacent texels."""
    pairs: dict[tuple[int, int], int] = {}
    for y in range(height):
        for x in range(width):
            index = rows[y * width + x]
            if x + 1 < width:
                key = (index, rows[y * width + x + 1])
                pairs[key] = pairs.get(key, 0) + 1
            if y + 1 < height:
                key = (index, rows[(y + 1) * width + x])
                pairs[key] = pairs.get(key, 0) + 1
    return [(first, second, count) for (first, second), count in sorted(pairs.items())
            if first != second]


def neighbour_difference(terms, palette) -> int:
    """Summed RGBA5551 difference between adjacent texels."""
    total = 0
    for first, second, count in terms:
        a, b = palette[first], palette[second]
        total += count * (abs(a[0] - b[0]) + abs(a[1] - b[1]) + abs(a[2] - b[2]) + abs(a[3] - b[3]))
    return total


def single_level_tlut_order(payload: bytes, fmt: str, width: int, height: int) -> dict | None:
    """TLUT order evidence of a single-level CI4 image in its committed geometry."""
    plane = single_level(payload, fmt)
    if plane is None or fmt != 'ci4':
        return None
    terms = neighbour_terms(indices(plane, fmt, width, height), width, height)
    evidence = tlut_order(lambda palette: neighbour_difference(terms, palette),
                          tlut_words(payload, fmt))
    return evidence and dict(evidence, statistic='adjacent-texel-difference')


def box_terms(grids) -> list[tuple[int, int, int, int, int, int]]:
    """(reduced-level index, its four parent indices, count) over all reduced levels."""
    blocks: dict[tuple[int, int, int, int, int], int] = {}
    for upper, lower in zip(grids, grids[1:]):
        height, width = len(lower), len(lower[0])
        if (len(upper), len(upper[0])) != (2 * height, 2 * width):
            raise ValueError('CI4 mip level table does not halve')
        for row in range(height):
            for column in range(width):
                key = (lower[row][column], *sorted(upper[2 * row + dy][2 * column + dx]
                                                   for dy in (0, 1) for dx in (0, 1)))
                blocks[key] = blocks.get(key, 0) + 1
    return [(*key, count) for key, count in sorted(blocks.items())]


def box_difference(terms, palette) -> int:
    """Summed difference between each reduced texel and its 2x2 parent average (times 4)."""
    total = 0
    for index, first, second, third, fourth, count in terms:
        color, a, b, c, d = (palette[index], palette[first], palette[second],
                             palette[third], palette[fourth])
        total += count * (abs(4 * color[0] - a[0] - b[0] - c[0] - d[0])
                          + abs(4 * color[1] - a[1] - b[1] - c[1] - d[1])
                          + abs(4 * color[2] - a[2] - b[2] - c[2] - d[2])
                          + abs(4 * color[3] - a[3] - b[3] - c[3] - d[3]))
    return total


def row_difference(payload: bytes, fmt: str, width: int, height: int) -> Fraction:
    """Mean RGBA5551 difference between vertically adjacent pixels."""
    plane = single_level(payload, fmt)
    if plane is None or height < 2:
        raise ValueError('indexed source image geometry does not cover the index plane')
    rows = indices(plane, fmt, width, height)
    palette = colors(tlut_words(payload, fmt))
    total = 0
    for offset in range(width * (height - 1)):
        upper, lower = palette[rows[offset]], palette[rows[offset + width]]
        total += (abs(upper[0] - lower[0]) + abs(upper[1] - lower[1])
                  + abs(upper[2] - lower[2]) + abs(upper[3] - lower[3]))
    return Fraction(total, width * (height - 1))


def geometry_evidence(resource: int, payload: bytes, fmt: str,
                      width: int, height: int) -> dict | None:
    """Fail unless the committed geometry is measured or explicitly reviewed."""
    candidates = GEOMETRIES.get(fmt, {}).get(len(payload), ())
    if (width, height) not in candidates:
        return None
    scores = {geometry: row_difference(payload, fmt, *geometry) for geometry in candidates}
    committed = scores[width, height]
    others = [score for geometry, score in scores.items() if geometry != (width, height)]
    record = {'row_difference': {f'{w}x{h}': f'{float(score):.4f}'
                                 for (w, h), score in scores.items()}}
    if all(other and committed <= CALIBRATED_MARGIN[fmt] * other for other in others):
        if resource in REVIEWED_GEOMETRY:
            return None  # A review entry must not shadow measured evidence.
        return dict(record, rule='calibrated-row-coherence')
    if resource not in REVIEWED_GEOMETRY or not all(committed < other for other in others):
        return None
    return dict(record, rule='reviewed-image', review=REVIEWED_GEOMETRY[resource])


def mip_grids(payload: bytes) -> tuple[list[list[list[int]]], int] | None:
    """Visible texel indices per level, or None unless all row padding is zero."""
    if len(payload) != MIP_CHAIN_SIZE:
        return None
    grids, padding = [], 0
    for offset, width, height, visible_width, visible_height in MIP_LEVELS:
        if visible_height != height:
            raise ValueError('CI4 mip level table is not row-complete')
        texels = indices(payload[offset:offset + width * height // 2], 'ci4', width, height)
        rows = [texels[row * width:(row + 1) * width] for row in range(height)]
        if any(any(row[visible_width:]) for row in rows):
            return None
        padding += (width - visible_width) * height
        grids.append([row[:visible_width] for row in rows])
    return grids, padding


def mip_chain_evidence(payload: bytes) -> dict | None:
    """Evidence that a 1,536-byte payload is the five-level CI4 chain, or None.

    The stored rows of the three smallest levels are wider than the level. The
    excess texels are zero nibbles in every proven sibling. Each reduced level
    is compared, in TLUT colour space, with the 2x2 box average of the level
    above it at the same position and at the point-mirrored position. The same
    box difference, summed over the reduced levels, must be smaller under the
    stored TLUT order than under permuted orders: that ties the trailing 0x20
    bytes to the indices even when all sixteen slots are used.
    """
    split = mip_grids(payload)
    if split is None:
        return None
    grids, padding = split
    palette = colors(tlut_words(payload, 'ci4'))
    used = {index for grid in grids for row in grid for index in row}
    palette_coupling = coupling(used, tlut_words(payload, 'ci4'), opaque_when_full=False)
    if palette_coupling is None:
        return None
    levels, totals = [], [0, 0]
    for upper, lower in zip(grids, grids[1:]):
        height, width = len(lower), len(lower[0])
        if (len(upper), len(upper[0])) != (2 * height, 2 * width):
            raise ValueError('CI4 mip level table does not halve')

        def box(row: int, column: int) -> list[int]:
            block = [palette[upper[2 * row + dy][2 * column + dx]] for dy in (0, 1) for dx in (0, 1)]
            return [sum(color[channel] for color in block) for channel in range(4)]

        here = mirrored = 0
        for row in range(height):
            for column in range(width):
                color = palette[lower[row][column]]
                same = box(row, column)
                other = box(height - 1 - row, width - 1 - column)
                here += sum(abs(4 * color[channel] - same[channel]) for channel in range(4))
                mirrored += sum(abs(4 * color[channel] - other[channel]) for channel in range(4))
        if here > mirrored:
            return None  # No level may fit the mirrored position better than its own.
        totals[0] += here
        totals[1] += mirrored
        levels.append({'box_difference': f'{here / (4 * width * height):.4f}',
                       'mirrored_box_difference': f'{mirrored / (4 * width * height):.4f}'})
    if not totals[1] or totals[0] > MIP_MARGIN * totals[1]:
        return None
    terms = box_terms(grids)
    order = tlut_order(lambda permuted: box_difference(terms, permuted), tlut_words(payload, 'ci4'))
    if order is None:
        return None
    if order['stored'] != totals[0]:
        raise ValueError('CI4 mip chain box statistics disagree')
    return {'rule': 'zero-row-padding-and-box-average-levels', 'zero_padding_texels': padding,
            'box_ratio': f'{totals[0] / totals[1]:.4f}', 'reduced_levels': levels,
            'tlut_coupling': palette_coupling,
            'tlut_order': dict(order, statistic='reduced-level-box-difference')}


def reversible(contract: dict, payload: bytes) -> bool:
    """The family's PNG codecs must restore every stored byte."""
    fmt = contract['format']
    encode = t.encode_indexed_png if fmt == 'ci4' else t.encode_ci8_png
    decode = t.decode_indexed_png if fmt == 'ci4' else t.decode_ci8_png
    palette = payload[-2 * TLUT_ENTRIES[fmt]:]
    planes = contract.get('levels', [{'offset': 0, 'bytes': len(payload) - len(palette),
                                      'width': contract['width'], 'height': contract['height']}])
    restored, cursor = [], 0
    for plane in planes:
        if plane['offset'] != cursor:
            return False
        raw = payload[cursor:cursor + plane['bytes']] + palette
        try:
            png = encode(raw, t.ROW_LAYOUT_TMEM, plane['width'], plane['height'])
            if decode(png, t.ROW_LAYOUT_TMEM, plane['width'], plane['height']) != raw:
                return False
        except ValueError:
            return False
        restored.append(raw[:plane['bytes']])
        cursor += plane['bytes']
    return b''.join(restored) + palette == payload


def storage_contract(resource: int, payload: bytes, fmt: str,
                     width: int, height: int) -> dict | None:
    """Complete-payload contract, or None when any evidence is missing."""
    if fmt == 'ci4-mip':
        return mip_chain_contract(payload, width, height)
    if fmt not in GEOMETRIES:
        return None
    entries = TLUT_ENTRIES[fmt]
    tlut = tlut_coupling(payload, fmt)
    if tlut is None or width * height * (8 if fmt == 'ci8' else 4) // 8 + 2 * entries != len(payload):
        return None
    geometry = geometry_evidence(resource, payload, fmt, width, height)
    if geometry is None:
        return None
    order = {}
    if fmt == 'ci4':
        # A sixteen-slot palette is usually completely used, which leaves the
        # coupling rule little to test; the order test is required instead.
        evidence = single_level_tlut_order(payload, fmt, width, height)
        if evidence is None:
            return None
        order = {'tlut_order': evidence}
    contract = {'format': fmt, 'width': width, 'height': height,
                'row_layout': t.ROW_LAYOUT_TMEM, 'source_origin': 'bottom-left'}
    if not reversible(contract, payload):
        return None
    return dict(contract, family=FAMILY, storage_evidence={
        'pixel_offset': 0, 'pixel_bytes': len(payload) - 2 * entries,
        'tlut_offset': len(payload) - 2 * entries, 'tlut_entries': entries,
        'tlut_rule': f'func_{RESOLVER[0]:08X} {TLUT_MODE[fmt]}',
        'tlut_coupling': tlut, **order, 'geometry': geometry, 'scope': SCOPE})


def mip_chain_contract(payload: bytes, width: int, height: int) -> dict | None:
    if (width, height) != MIP_LEVELS[0][1:3]:
        return None
    evidence = mip_chain_evidence(payload)
    if evidence is None:
        return None
    try:
        chain.recover(payload, SDK_CHAIN_LAYOUT)
    except ValueError:
        return None  # Levels 1-4 must regenerate exactly, not only fit the box statistic.
    evidence['sdk_regeneration'] = 'texture_mip_chain.generate: levels 1-4 exact from level 0 and the TLUT'
    levels = [{'level': level, 'offset': offset, 'width': stored_width, 'height': stored_height,
               'visible_width': visible_width, 'visible_height': visible_height,
               'bytes': stored_width * stored_height // 2}
              for level, (offset, stored_width, stored_height, visible_width, visible_height)
              in enumerate(MIP_LEVELS)]
    contract = {'format': 'ci4', 'width': width, 'height': height,
                'row_layout': t.ROW_LAYOUT_TMEM, 'source_origin': 'bottom-left',
                'levels': levels, 'palette_size': 2 * TLUT_ENTRIES['ci4']}
    if not reversible(contract, payload):
        return None
    tlut, order = evidence.pop('tlut_coupling'), evidence.pop('tlut_order')
    return dict(contract, family=FAMILY, storage_evidence={
        'pixel_offset': 0, 'pixel_bytes': len(payload) - 2 * TLUT_ENTRIES['ci4'],
        'tlut_offset': len(payload) - 2 * TLUT_ENTRIES['ci4'], 'tlut_entries': TLUT_ENTRIES['ci4'],
        'tlut_rule': f'func_{RESOLVER[0]:08X} {TLUT_MODE["ci4"]}',
        'tlut_coupling': tlut, 'tlut_order': order, 'mip_chain': evidence, 'scope': SCOPE})


def verified_resolver(code: bytes, code_base: int) -> None:
    address, size, digest = RESOLVER
    if hashlib.sha1(h.data_slice(code, code_base, address, address + size)).hexdigest() != digest:
        raise ValueError('indexed source image palette resolver changed')
    for address, word in TLUT_RULE.items():
        if t.word_at_vram(code, code_base, address) != word:
            raise ValueError('indexed source image palette rule changed')


def load(root, rom, entries, excluded_ids=()):
    _, layout = h.resolve_rom('us', root / 'roms/baserom.us.z64')
    if hashlib.sha1(rom).hexdigest() not in layout['normalized_sha1']:
        raise ValueError('indexed source image reference ROM changed')
    game = h.parse_game_archive(rom[layout['game_start']:layout['game_end']])
    verified_resolver(game.code, layout['game_vram'])
    payloads, excluded, result = {e.index: e.data for e in entries}, set(excluded_ids), {}
    for resource, (fmt, width, height) in sorted(image_table().items()):
        if resource in excluded:
            continue  # A consumer-derived contract already owns this resource.
        if resource not in payloads:
            raise ValueError(f'indexed source image is missing: {resource}')
        payload = payloads[resource]
        contract = storage_contract(resource, payload, fmt, width, height)
        if contract is None:
            # A reviewed row that no longer proves its format must stop the
            # build here, not disappear from the catalog.
            raise ValueError(f'indexed source image failed its storage contract: {resource}')
        if resource in DUPLICATES:
            if payloads.get(DUPLICATES[resource]) != payload:
                raise ValueError(f'indexed source image duplicate changed: {resource}')
            contract['storage_evidence']['byte_identical_resource'] = DUPLICATES[resource]
        result[resource] = contract
    return result
