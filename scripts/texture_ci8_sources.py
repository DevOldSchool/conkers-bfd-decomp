"""Reviewed CI8 source images that no recovered consumer names.

These flat resources use the storage of the consumer-proven CI8 textures: one
index byte per pixel followed by a 256-entry RGBA5551 TLUT in the last 0x200
bytes, where func_1510CE60 relocates every mode-one palette reference. No
display list, descriptor, table or immediate that the reviewed catalogs read
names them.

Admission is by the reviewed table below. Every row was decoded and inspected
as an image; nothing is admitted because a payload passes a rule. The rules are
guards that each reviewed row must keep passing, and they are not classifiers:
each one alone also accepts some data of other formats (see the evidence
record). They are:

* TLUT filler: the TLUT slots that no pixel references all hold one word;
* palette order: the stored assignment of palette words to indices makes
  neighbouring pixels closer in colour than the average assignment of the same
  words to the same indices, by a margin measured in exact standard deviations;
* geometry: the committed width and height give the smoothest rows of all
  geometries that consumer-proven siblings of the same size use, by a margin at
  which the measure never disagrees with a consumer-derived sibling contract.

A row that misses the palette-order or the geometry margin, or that has no
unused TLUT slots to hold a filler, needs an explicit review entry that is
bound to what was reviewed.

The contract covers the complete stored payload. It claims no consumer, no
runtime placement and no rendered appearance. Width and height are the reviewed
source-image geometry; the image content never selects them at load time.
"""
from __future__ import annotations

import hashlib
import struct
from fractions import Fraction

try:
    from scripts import hud_assets as h, texture_assets as t, texture_cpu_descriptors as cpu
except ModuleNotFoundError:
    import hud_assets as h
    import texture_assets as t
    import texture_cpu_descriptors as cpu


FAMILY = 'ci8-source-image'
TLUT_ENTRIES = 256
TLUT_BYTES = TLUT_ENTRIES * 2

# func_1510CE60 resolves display-list resource words. With mode bit 0 set it
# replaces the loaded address by payload + decoded size - 0x200.
RESOLVER = (0x1510CE60, 652, '9a12376e197e0ae05d6d351d5d538865aa7dcc68')
TLUT_RULE = {
    0x1510CFBC: 0x31390001,  # andi t9, t1, 1
    0x1510CFCC: 0x13200006,  # beqz t9, mode-two test
    0x1510CFD4: 0x8FAF0424,  # lw t7, decoded size
    0x1510CFD8: 0x004F7021,  # addu t6, v0, t7
    0x1510CFDC: 0x25C2FE00,  # addiu v0, t6, -0x200
    0x1510CFE4: 0xAD020004,  # sw v0, 4(t0)
}

# Every geometry that a consumer-proven single-level CI8 sibling of the same
# decoded size uses. The row measure compares only these.
GEOMETRIES = {
    2560: ((64, 32), (32, 64), (128, 16), (16, 128)),
    1536: ((32, 32), (64, 16), (16, 64)),
    768: ((16, 16), (32, 8), (8, 32)),
}
# At this margin the measure agrees with all consumer-derived sibling contracts;
# the smallest margin of a disagreeing sibling is 0.708 (calibrate.py).
CALIBRATED_MARGIN = Fraction(2, 3)
# The stored palette assignment must be at least this many standard deviations
# smoother than the mean over all assignments of the used words to the used
# indices. No reviewed texture of another format reaches it together with the
# other two rules (calibrate.py).
PALETTE_ORDER_DEVIATIONS = 2
FILLER_RULE = 'unused-slots-share-one-filler'
FULL_PALETTE_RULE = 'full-opaque-palette'
REVIEWED_FULL_PALETTE_RULE = 'reviewed-full-opaque-palette'

# (width, height), runtime resource IDs. Reviewed source-image geometry.
IMAGES = (
    ((32, 64), (
        116, 276, 358, 359, 438, 531, 537, 543, 601, 614, 616, 617, 618, 620, 732, 733,
        867, 1088, 1143, 1147, 1148, 1149, 1150, 1278, 1322, 1516, 1629, 1668, 1669,
        1670, 1671, 1672, 1674, 1675, 1676, 1718, 1758, 1847, 1870, 1874, 1880, 1881, 1912, 2374,
        2388, 2389, 2722, 2723, 2725, 2739, 2756, 2757, 2760, 2761, 2804, 2805, 2806,
        2973, 2974, 2975, 2976, 2996, 3063, 3067, 3068, 3137, 3138, 3139, 3140, 3150,
        3151, 3152, 3153, 3220, 3221, 3225, 3245, 3363, 3364, 3365, 3366, 3367, 3368,
        3369, 3370, 3371, 3448, 3476, 3477, 3478, 3479, 3515, 3516, 3607, 3747, 3751,
        3756, 3797, 3846, 3857, 3868, 3869, 3870, 3871, 3872, 3873, 3874, 3875, 3876,
        3877, 3878, 3879, 3880, 3881, 3882, 3883, 3884, 3885, 3886, 3887, 3888, 3889,
        3890, 3891, 3898, 3920, 3926, 3957, 4010, 4011, 4012, 4013, 4116, 4180, 4181,
        4183, 4184, 4185, 4250, 4251, 4263, 4264, 4356, 4505, 4511, 4512, 4513, 4585,
        4591, 4603, 4629, 4630, 4631, 4632, 4663, 4664, 4665, 4666, 4800, 4801, 7149,
        7150, 7215, 7216, 7217, 7659, 7673, 7692, 7705, 7706, 7729, 7756)),
    ((64, 32), (
        415, 416, 417, 418, 619, 788, 789, 790, 791, 792, 793, 1001, 1002, 1003, 1004,
        1067, 1072, 1273, 1274, 1275, 1361, 1600, 1601, 1602, 1678, 1679, 1680, 1747,
        1913, 1926, 1927, 1928, 2229, 2230, 2231, 2232, 2250, 2286, 2319, 2395, 2397,
        2400, 2401, 2402, 2403, 2406, 2625, 2740, 2758, 2799, 2800, 3420, 3441, 3442,
        3447, 3459, 3526, 3546, 3547, 3548, 3549, 3550, 3919, 3945, 3946, 3947, 4121,
        4122, 4123, 4133, 4135, 4329, 4330, 4331, 4332, 4401, 4633, 4634, 4635, 4792,
        4793, 4794, 4795, 7142, 7162, 7662, 7665, 7674, 7675, 7695, 7697, 7698)),
    ((128, 16), (7696,)),
    ((16, 128), (7700, 7701)),
    ((32, 32), (2251, 2404, 2405, 7214)),
    ((16, 16), (1089, 2407)),
)

# The row measure prefers the committed geometry to its transpose, but not by
# the calibrated margin against every sibling geometry. These rest on review
# of the decoded image, like texture_ci8.TRANSPOSED_PREVIEW_INDICES. Each entry
# is bound to the reviewed (width, height); no other geometry is accepted.
REVIEWED_GEOMETRY = {
    531: ((32, 64), 'blue wave pattern; 16x128 is nearly as smooth'),
    620: ((32, 64), 'pale sky over an orange horizon band and blue sea; row measure inconclusive'),
    2319: ((64, 32), 'dark blue panel with an inset rectangle'),
    2395: ((64, 32), 'carved scroll ornament on dark wood; row measure inconclusive'),
    2397: ((64, 32), 'carved frieze band above a scroll ornament'),
    2758: ((64, 32), 'red pipe with a grey clamp and three studs'),
    3365: ((32, 64), 'tan plaster over a red band and blue stone base, 3363-3371 series'),
    3870: ((32, 64), 'blue-purple rock wall with green growth, 3868-3891 series'),
    3876: ((32, 64), 'blue-purple rock wall with green growth, 3868-3891 series'),
    3957: ((32, 64), 'riveted grey metal plate'),
    4263: ((32, 64), 'sandy cobble band'),
    4264: ((32, 64), 'sandy cobble band'),
    4629: ((32, 64), 'dark foliage mound under a transparent upper edge'),
    4630: ((32, 64), 'dark foliage mound under a transparent upper edge'),
    7674: ((64, 32), 'dark red wood grain with studs along one long edge'),
    7675: ((64, 32), 'orange-brown wood grain with studs along one long edge'),
}

# At most one TLUT slot is unused, so there is no filler to observe and the
# opaque-palette property alone says almost nothing. These rest on review of
# the decoded image together with the palette-order statistic, which each must
# still reach.
REVIEWED_FULL_PALETTE = {
    1670: 'black and yellow hazard-striped ring around a glowing orange lamp',
    2739: 'grey metal cone with a bright highlight against a dark ground',
    3063: 'pale stained plaster panel with rust-coloured marks',
    3870: 'blue-purple rock wall with green growth, 3868-3891 series',
}

# The palette-order statistic cannot decide these: with so few colours it has
# no power. Each entry is bound to the reviewed number of used colours, and the
# used indices must be exactly 0..colours-1 with the filler in every other slot.
REVIEWED_PALETTE_ORDER = {
    116: (4, 'black pointer with a round pivot on a transparent ground; three '
             'near-black opaque colours and one transparent colour are '
             'interchangeable under the statistic'),
}

# Byte-identical to a resource whose consumer contract is already reviewed;
# that contract's format and geometry apply to the same bytes.
DUPLICATES = {358: 1832, 359: 1833, 732: 895, 733: 3104, 1143: 1142,
              1150: 1154, 3607: 1111, 4513: 4572}
DUPLICATE_GEOMETRY = (32, 64)


def image_table() -> dict[int, tuple[int, int]]:
    table = {}
    for geometry, resources in IMAGES:
        for resource in resources:
            if resource in table:
                raise ValueError(f'CI8 source image listed twice: {resource}')
            table[resource] = geometry
    reviewed = set(REVIEWED_GEOMETRY) | set(REVIEWED_FULL_PALETTE) | set(REVIEWED_PALETTE_ORDER)
    if (reviewed - set(table) or set(DUPLICATES) - set(table)
            or set(DUPLICATES.values()) & set(table)
            or set(REVIEWED_FULL_PALETTE) & set(REVIEWED_PALETTE_ORDER)
            or any(table[resource] != geometry
                   for resource, (geometry, _) in REVIEWED_GEOMETRY.items())
            or any(table[resource] != DUPLICATE_GEOMETRY for resource in DUPLICATES)):
        raise ValueError('CI8 source image evidence tables disagree')
    return table


def planes(payload: bytes) -> tuple[bytes, tuple[int, ...]] | None:
    """Split the index plane from the TLUT in the last 0x200 bytes."""
    if len(payload) not in GEOMETRIES:
        return None
    pixels = payload[:-TLUT_BYTES]
    return pixels, struct.unpack(f'>{TLUT_ENTRIES}H', payload[-TLUT_BYTES:])


def tlut_coupling(payload: bytes) -> dict | None:
    """Return what the TLUT shows about the index plane, or None.

    Authored palettes fill every slot that no pixel uses with one word, so two
    or more unused slots must all hold one word. A palette with at most one
    unused slot has no filler to observe; it must at least be opaque in every
    used colour, as all such proven siblings are.

    This is a guard, not a classifier. Data of another format whose last 0x200
    bytes are nearly constant passes the filler rule trivially, and the opaque
    rule holds for any 256 words with bit 0 set. `coupling_evidence` adds the
    palette-order rule and the review entries.
    """
    split = planes(payload)
    if split is None:
        return None
    pixels, words = split
    used = set(pixels)
    if len(used) < 2:
        return None  # A one-colour plane carries no evidence of either kind.
    unused = [words[index] for index in range(TLUT_ENTRIES) if index not in used]
    if len(unused) >= 2:
        if len(set(unused)) != 1:
            return None
        return {'rule': FILLER_RULE, 'used_colors': len(used),
                'unused_slots': len(unused), 'filler_word': f'0x{unused[0]:04X}'}
    if not all(words[index] & 1 for index in used):
        return None
    return {'rule': FULL_PALETTE_RULE, 'used_colors': len(used),
            'unused_slots': len(unused)}


def color(word: int) -> tuple[int, int, int, int]:
    return (word >> 11) & 31, (word >> 6) & 31, (word >> 1) & 31, 8 * (word & 1)


def color_difference(first: int, second: int) -> int:
    a, b = color(first), color(second)
    return abs(a[0] - b[0]) + abs(a[1] - b[1]) + abs(a[2] - b[2]) + abs(a[3] - b[3])


def palette_order(payload: bytes, width: int, height: int) -> tuple[int, Fraction, Fraction]:
    """Adjacent colour difference of the stored palette order and its exact null.

    The statistic sums the RGBA5551 difference over every horizontally or
    vertically adjacent pair of pixels with different indices. Returned are its
    stored value and the exact mean and variance over all assignments of the
    used palette words to the used indices (the unused slots keep their words;
    no pixel reads them). The moments are closed forms over the adjacency
    counts and the colour differences, so no sampling is involved.
    """
    split = planes(payload)
    if split is None or width * height != len(split[0]):
        raise ValueError('CI8 source image geometry does not cover the index plane')
    pixels, words = split
    rows = t.convert_ci8_row_layout(pixels, t.ROW_LAYOUT_TMEM, width, height)
    used = sorted(set(rows))
    count = len(used)
    if count < 2:
        return 0, Fraction(0), Fraction(0)
    position = {index: order for order, index in enumerate(used)}
    adjacent: dict[tuple[int, int], int] = {}
    for offset in range(width * height):
        here = rows[offset]
        for other in ((rows[offset + 1],) if (offset + 1) % width else ()) + (
                (rows[offset + width],) if offset + width < width * height else ()):
            if other != here:
                pair = (here, other) if here < other else (other, here)
                adjacent[pair] = adjacent.get(pair, 0) + 1
    # Sums over ordered pairs of distinct used indices: total, squares, and
    # squared row totals, for the adjacency counts and the colour differences.
    line = [0] * count
    stored = squares = 0
    for (first, second), number in adjacent.items():
        stored += number * color_difference(words[first], words[second])
        squares += number * number
        line[position[first]] += number
        line[position[second]] += number
    a0, a1, a2 = sum(line), 2 * squares, sum(value * value for value in line)
    colors = [color(words[index]) for index in used]
    line = [0] * count
    squares = 0
    for first in range(1, count):
        r, g, b, a = colors[first]
        subtotal = 0
        for second in range(first):
            other = colors[second]
            value = abs(r - other[0]) + abs(g - other[1]) + abs(b - other[2]) + abs(a - other[3])
            subtotal += value
            squares += value * value
            line[second] += value
        line[first] += subtotal
    b0, b1, b2 = sum(line), 2 * squares, sum(value * value for value in line)
    pairs = count * (count - 1)
    mean = Fraction(a0 * b0, pairs)
    second_moment = Fraction(2 * a1 * b1, pairs)
    if count >= 3:
        second_moment += Fraction(4 * (a2 - a1) * (b2 - b1), pairs * (count - 2))
    if count >= 4:
        second_moment += Fraction((a0 * a0 - 4 * a2 + 2 * a1) * (b0 * b0 - 4 * b2 + 2 * b1),
                                  pairs * (count - 2) * (count - 3))
    # The sums count every unordered pair twice.
    return stored, mean / 2, (second_moment - mean * mean) / 4


def palette_order_evidence(payload: bytes, width: int, height: int) -> tuple[bool, dict]:
    """Whether the stored palette order reaches the margin, and its record."""
    stored, mean, variance = palette_order(payload, width, height)
    decided = (variance > 0 and stored < mean
               and (mean - stored) ** 2 >= PALETTE_ORDER_DEVIATIONS ** 2 * variance)
    deviations = float(mean - stored) / float(variance) ** 0.5 if variance > 0 else 0.0
    return decided, {'adjacent_difference': stored, 'mean_over_assignments': f'{float(mean):.1f}',
                     'standard_deviations': f'{deviations:.2f}'}


def coupling_evidence(resource: int, payload: bytes, width: int, height: int) -> dict | None:
    """Fail unless the index plane is tied to the TLUT by measurement or review."""
    coupling = tlut_coupling(payload)
    if coupling is None or width * height + TLUT_BYTES != len(payload):
        return None
    decided, order = palette_order_evidence(payload, width, height)
    if coupling['rule'] == FULL_PALETTE_RULE:
        # No filler exists: the image review and the statistic are both required.
        if (not decided or resource not in REVIEWED_FULL_PALETTE
                or resource in REVIEWED_PALETTE_ORDER):
            return None
        return dict(coupling, rule=REVIEWED_FULL_PALETTE_RULE,
                    review=REVIEWED_FULL_PALETTE[resource],
                    palette_order=dict(order, rule='stored-order-smoother'))
    if resource in REVIEWED_FULL_PALETTE:
        return None  # A review entry must not shadow measured evidence.
    if decided:
        if resource in REVIEWED_PALETTE_ORDER:
            return None
        return dict(coupling, palette_order=dict(order, rule='stored-order-smoother'))
    if resource not in REVIEWED_PALETTE_ORDER:
        return None
    colors, review = REVIEWED_PALETTE_ORDER[resource]
    if coupling['used_colors'] != colors or set(payload[:-TLUT_BYTES]) != set(range(colors)):
        return None
    return dict(coupling, palette_order=dict(order, rule='reviewed-image', review=review))


def row_difference(payload: bytes, width: int, height: int) -> Fraction:
    """Mean RGBA5551 difference between vertically adjacent TMEM-layout pixels."""
    split = planes(payload)
    if split is None or width * height != len(split[0]):
        raise ValueError('CI8 source image geometry does not cover the index plane')
    pixels, words = split
    rows = t.convert_ci8_row_layout(pixels, t.ROW_LAYOUT_TMEM, width, height)
    colors = [color(word) for word in words]
    total = 0
    for offset in range(0, width * (height - 1)):
        upper, lower = colors[rows[offset]], colors[rows[offset + width]]
        total += (abs(upper[0] - lower[0]) + abs(upper[1] - lower[1])
                  + abs(upper[2] - lower[2]) + abs(upper[3] - lower[3]))
    return Fraction(total, width * (height - 1))


def geometry_evidence(resource: int, payload: bytes, width: int, height: int) -> dict | None:
    """Fail unless the committed geometry is measured or explicitly reviewed."""
    candidates = GEOMETRIES.get(len(payload), ())
    if (width, height) not in candidates:
        return None
    scores = {geometry: row_difference(payload, *geometry) for geometry in candidates}
    committed = scores[width, height]
    others = [score for geometry, score in scores.items() if geometry != (width, height)]
    record = {'row_difference': {f'{w}x{h}': f'{float(score):.4f}'
                                 for (w, h), score in scores.items()}}
    if all(other and committed <= CALIBRATED_MARGIN * other for other in others):
        if resource in REVIEWED_GEOMETRY:
            return None  # A review entry must not shadow measured evidence.
        return dict(record, rule='calibrated-row-coherence')
    if resource not in REVIEWED_GEOMETRY:
        return None
    reviewed, review = REVIEWED_GEOMETRY[resource]
    transposed = scores.get((height, width))
    if (reviewed != (width, height) or transposed is None or width == height
            or not committed < transposed):
        return None
    return dict(record, rule='reviewed-image', review=review)


def storage_contract(resource: int, payload: bytes, width: int, height: int) -> dict | None:
    """Complete-payload CI8 contract, or None when any evidence is missing."""
    coupling = coupling_evidence(resource, payload, width, height)
    if coupling is None:
        return None
    geometry = geometry_evidence(resource, payload, width, height)
    if geometry is None:
        return None
    contract = {'format': 'ci8', 'width': width, 'height': height,
                'row_layout': t.ROW_LAYOUT_TMEM, 'source_origin': 'bottom-left'}
    if not cpu.reversible(contract, payload):
        return None
    return dict(contract, family=FAMILY, storage_evidence={
        'pixel_offset': 0, 'pixel_bytes': width * height,
        'tlut_offset': len(payload) - TLUT_BYTES, 'tlut_entries': TLUT_ENTRIES,
        'tlut_rule': f'func_{RESOLVER[0]:08X} mode bit 0: payload end - 0x200',
        'tlut_coupling': coupling, 'geometry': geometry,
        'admission': 'reviewed-table-row; rules are guards, not classifiers',
        'scope': 'complete-stored-source-image-only; no-recovered-consumer; '
                 'no-runtime-placement-or-appearance-claim'})


def verified_resolver(code: bytes, code_base: int) -> None:
    address, size, digest = RESOLVER
    if hashlib.sha1(h.data_slice(code, code_base, address, address + size)).hexdigest() != digest:
        raise ValueError('CI8 source image palette resolver changed')
    for address, word in TLUT_RULE.items():
        if t.word_at_vram(code, code_base, address) != word:
            raise ValueError('CI8 source image palette rule changed')


def load(root, rom, entries, excluded_ids=()):
    _, layout = h.resolve_rom('us', root / 'roms/baserom.us.z64')
    if hashlib.sha1(rom).hexdigest() not in layout['normalized_sha1']:
        raise ValueError('CI8 source image reference ROM changed')
    game = h.parse_game_archive(rom[layout['game_start']:layout['game_end']])
    verified_resolver(game.code, layout['game_vram'])
    groups, _ = t.scan_indirect_preload_groups(
        game.code, game.data, layout, frozenset(), h.RUNTIME_FLAT_ASSET_COUNT)
    payloads, excluded, result = {e.index: e.data for e in entries}, set(excluded_ids), {}
    for resource, (width, height) in sorted(image_table().items()):
        if resource in excluded or resource not in payloads:
            continue
        payload = payloads[resource]
        contract = storage_contract(resource, payload, width, height)
        if contract is None:
            continue
        evidence = contract['storage_evidence']
        if resource in DUPLICATES:
            if payloads.get(DUPLICATES[resource]) != payload:
                raise ValueError(f'CI8 source image duplicate changed: {resource}')
            evidence['byte_identical_resource'] = DUPLICATES[resource]
        for group in groups:
            # A preload establishes that the flat loader reads the entry; it
            # declares neither a format nor a renderer.
            if group['first_flat_index'] <= resource <= group['last_flat_index']:
                evidence['preload_group'] = group['group_index']
        result[resource] = contract
    return result
