"""A reviewed CI8 source image whose index-plane size no other resource shares.

Runtime flat resource 3512 decodes to 8,640 bytes. The reviewed reading is
8,128 CI8 index bytes followed by a 256-entry RGBA5551 TLUT in the last 0x200
bytes. No display list, descriptor, table or immediate that the reviewed
catalogs read names the resource, and no consumer-proven texture has the same
size, so the contract is a storage contract without a recovered consumer.

IMAGES is a reviewed table of one row. The functions below do not classify
flat entries and are not evidence that would admit another resource; they are
guards that fail the build when the payload stops supporting that one row:

* TLUT position. func_1510CE60 moves a mode-one palette reference to payload
  end - 0x200. That rule was not observed acting on 3512, because no resource
  word naming 3512 was found. The position is inferred from the rule together
  with the payload: the twelve words at end - 0x200 are the colours of the
  twelve index values in use and the 244 words after them are zero.
* TLUT coupling (tlut_coupling). The pixels use a contiguous prefix of the
  TLUT and every later slot holds one filler word. The rule is necessary for
  this reading, not sufficient for any other entry: 717 of the 2,692
  consumer-proven single-level CI8 textures fail it.
* Geometry (geometry_evidence). The committed width, height and row layout
  must give the smoothest rows of every factorisation of the index plane, with
  at most ROW_MARGIN of the row difference of each alternative. The margin is
  calibrated on few cases: among the consumer-proven textures only seven
  selections reach a ratio of 1/2 (all seven agree with their consumer), and
  the one contradicting selection has ratio 0.580 (calibrate.py in the
  evidence record). Seven agreements do not make the measure a classifier.

The contract covers the complete stored payload. It claims no consumer, no
runtime placement and no rendered appearance. Width and height are the reviewed
source-image geometry: the table commits them and the measure only confirms
them, the image content never selects them at load time. Whether a contract
without a consumer earns matching credit is a maintainer ruling; the scope
string keeps "no-recovered-consumer".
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


FAMILY = 'ci8-factored-source-image'
TLUT_ENTRIES = 256
TLUT_BYTES = TLUT_ENTRIES * 2

# func_1510CE60 resolves display-list resource words. With mode bit 0 set it
# replaces the loaded address by payload + decoded size - 0x200. The rule is
# authenticated here; it is applied to 3512 by inference, not by a found word.
RESOLVER = (0x1510CE60, 652, '9a12376e197e0ae05d6d351d5d538865aa7dcc68')
TLUT_RULE = {
    0x1510CFBC: 0x31390001,  # andi t9, t1, 1
    0x1510CFCC: 0x13200006,  # beqz t9, mode-two test
    0x1510CFD4: 0x8FAF0424,  # lw t7, decoded size
    0x1510CFD8: 0x004F7021,  # addu t6, v0, t7
    0x1510CFDC: 0x25C2FE00,  # addiu v0, t6, -0x200
    0x1510CFE4: 0xAD020004,  # sw v0, 4(t0)
}

# Runtime resource ID -> (width, height, row layout). Reviewed geometry.
IMAGES = {
    3512: (64, 127, t.ROW_LAYOUT_TMEM),
}
REVIEW = {
    3512: 'grey metal panel with a hexagonal inset and a vertical seam',
}
# The committed geometry's row difference may be at most this fraction of
# every other factorisation's. The smallest ratio at which the measure
# contradicts a consumer-derived sibling contract is 0.580; only seven
# consumer-proven selections reach 1/2, so this guards the one reviewed row.
ROW_MARGIN = Fraction(1, 2)
MIN_WIDTH = 8


def planes(payload: bytes) -> tuple[bytes, tuple[int, ...]] | None:
    """Split the index plane from the TLUT in the last 0x200 bytes."""
    if len(payload) <= TLUT_BYTES:
        return None
    return payload[:-TLUT_BYTES], struct.unpack(f'>{TLUT_ENTRIES}H', payload[-TLUT_BYTES:])


def tlut_coupling(payload: bytes) -> dict | None:
    """Return how the TLUT is tied to the index plane, or None.

    Stricter than a shared filler alone: the used indices must be exactly
    0..n-1, at least two slots must be unused and every unused slot must hold
    one word that no used slot holds.
    """
    split = planes(payload)
    if split is None:
        return None
    pixels, words = split
    used = sorted(set(pixels))
    count = len(used)
    if count < 2 or used != list(range(count)) or TLUT_ENTRIES - count < 2:
        return None
    filler = set(words[count:])
    if len(filler) != 1 or filler & set(words[:count]):
        return None
    return {'rule': 'contiguous-prefix-and-one-filler', 'used_colors': count,
            'unused_slots': TLUT_ENTRIES - count, 'filler_word': f'0x{filler.pop():04X}'}


def factorisations(pixel_bytes: int) -> list[tuple[int, int, str]]:
    """Every (width, height, row layout) that covers the index plane.

    A CI8 row occupies at least one 64-bit TMEM word; a narrower "row" would
    only compare horizontal neighbours, so widths below MIN_WIDTH are no
    candidates.
    """
    result = []
    for width in range(MIN_WIDTH, pixel_bytes // 2 + 1):
        if pixel_bytes % width:
            continue
        height = pixel_bytes // width
        result.append((width, height, t.ROW_LAYOUT_LINEAR))
        if width % 8 == 0:
            # The odd-row exchange swaps the 32-bit halves of each TMEM word.
            result.append((width, height, t.ROW_LAYOUT_TMEM))
    return result


def row_difference(pixels: bytes, words: tuple[int, ...], width: int, height: int,
                   row_layout: str) -> Fraction:
    """Mean RGBA5551 difference between vertically adjacent source pixels."""
    if width * height != len(pixels) or height < 2:
        raise ValueError('CI8 source image geometry does not cover the index plane')
    rows = t.convert_ci8_row_layout(pixels, row_layout, width, height)
    colors = [((word >> 11) & 31, (word >> 6) & 31, (word >> 1) & 31, 8 * (word & 1))
              for word in words]
    total = 0
    for offset in range(0, width * (height - 1)):
        upper, lower = colors[rows[offset]], colors[rows[offset + width]]
        total += (abs(upper[0] - lower[0]) + abs(upper[1] - lower[1])
                  + abs(upper[2] - lower[2]) + abs(upper[3] - lower[3]))
    return Fraction(total, width * (height - 1))


def measured_geometry(payload: bytes) -> tuple[tuple[int, int, str] | None, dict]:
    """The factorisation that wins by ROW_MARGIN over all others, if one does."""
    split = planes(payload)
    if split is None:
        return None, {}
    pixels, words = split
    scores = {geometry: row_difference(pixels, words, *geometry)
              for geometry in factorisations(len(pixels))}
    if not scores:
        return None, scores
    best = min(scores, key=scores.get)
    others = [score for geometry, score in scores.items() if geometry != best]
    if not others or any(not other or scores[best] > ROW_MARGIN * other for other in others):
        return None, scores
    return best, scores


def geometry_evidence(payload: bytes, width: int, height: int, row_layout: str) -> dict | None:
    """Fail unless the committed geometry is the measured one."""
    best, scores = measured_geometry(payload)
    if best != (width, height, row_layout):
        return None
    runner_up = min(score for geometry, score in scores.items() if geometry != best)
    return {'rule': 'exhaustive-factorisation-row-coherence',
            'factorisations_compared': len(scores),
            'row_difference': f'{float(scores[best]):.4f}',
            'runner_up_row_difference': f'{float(runner_up):.4f}',
            'required_margin': f'{ROW_MARGIN.numerator}/{ROW_MARGIN.denominator}'}


def storage_contract(resource: int, payload: bytes, width: int, height: int,
                     row_layout: str) -> dict | None:
    """Complete-payload CI8 contract, or None when any evidence is missing."""
    coupling = tlut_coupling(payload)
    if coupling is None or width * height + TLUT_BYTES != len(payload):
        return None
    geometry = geometry_evidence(payload, width, height, row_layout)
    if geometry is None:
        return None
    contract = {'format': 'ci8', 'width': width, 'height': height,
                'row_layout': row_layout, 'source_origin': 'bottom-left'}
    if not cpu.reversible(contract, payload):
        return None
    return dict(contract, family=FAMILY, storage_evidence={
        'pixel_offset': 0, 'pixel_bytes': width * height,
        'tlut_offset': len(payload) - TLUT_BYTES, 'tlut_entries': TLUT_ENTRIES,
        'tlut_rule': f'func_{RESOLVER[0]:08X} mode bit 0: payload end - 0x200 '
                     '(inferred from the rule and the payload; no resource word found)',
        'tlut_coupling': coupling, 'geometry': geometry, 'review': REVIEW[resource],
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
    if set(IMAGES) != set(REVIEW):
        raise ValueError('CI8 factored source image tables disagree')
    _, layout = h.resolve_rom('us', root / 'roms/baserom.us.z64')
    if hashlib.sha1(rom).hexdigest() not in layout['normalized_sha1']:
        raise ValueError('CI8 factored source image reference ROM changed')
    game = h.parse_game_archive(rom[layout['game_start']:layout['game_end']])
    verified_resolver(game.code, layout['game_vram'])
    payloads, excluded, result = {e.index: e.data for e in entries}, set(excluded_ids), {}
    for resource, (width, height, row_layout) in sorted(IMAGES.items()):
        if resource in excluded or resource not in payloads:
            continue
        contract = storage_contract(resource, payloads[resource], width, height, row_layout)
        if contract is not None:
            result[resource] = contract
    return result
