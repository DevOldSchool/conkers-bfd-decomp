"""Flat resources whose stored form is no single picture, pinned one by one.

The maintainer's rulings of 2026-12-25 approved these eight resources by ID.  Each
form below belongs to the resources named with it; nothing here is a rule for
other payloads, and no gate of another texture family changes.

* ``unshipped-consumer-detail`` (2687): five CI8 levels and an IA4 detail plane,
  the layout of consumer-proven 2689.  No US code or model is known to load it.  The
  geometry comes from the ECTS build, where flat 2622 has the same bytes and model
  bank 5, entry 3 loads it.  The six tile commands of that model are cited here as
  constants; the ECTS ROM is no input of the build and nothing checks them against
  it.  Behind the planes stand 1,040 zero bytes and an all-zero palette.
* ``inferred-level-chain`` (3811): CI8 32x16 with four stored levels, each its own PNG.
  The format, the size and the number of levels are inferred: seven layouts have
  this size, and no consumer was found.
* ``empty_texture_slot`` (1035, 1036, 1208, 3062, 4018): the resource decodes to
  one zero byte.  In the ECTS build five such stubs stand where a texture
  descriptor declares a whole picture, so the form is read as a slot without a
  picture.  The builder generates the byte; no source holds it.
* ``unidentified_data`` (2647): 1,024 bytes, zero but for three.  Format and purpose are
  unknown, so the source states the size and the three bytes, and no picture.

IDs are runtime compressed-size-table IDs.
Evidence: docs/evidence/data-layout/us_texture_row_pitch.md.
"""
from __future__ import annotations

import hashlib

try:
    from scripts import (hud_assets as h, texture_assets as t, texture_authored_chains as authored,
                         texture_mip_chain as chain)
except ModuleNotFoundError:
    import hud_assets as h
    import texture_assets as t
    import texture_authored_chains as authored
    import texture_mip_chain as chain

RULING = 'maintainer ruling of 2026-12-25, for this resource only'
DETAIL, DETAIL_FAMILY, SLOT_FAMILY = 2687, 'pinned-detail-storage', 'pinned-empty-slot'
DETAIL_SHA1 = '54304fce499210dd6a3cc8ffed530f6d058b57d7'
PALETTE_SIZE = 512
# ECTS model bank 5 entry 3 (stream at ROM 0xFDBD90), commands 0x15C0..0x1640.
LOAD = (0xF3000000, 0x07337000)  # 1,648 bytes with dxt 0: TMEM offsets are payload offsets.
# (SetTile, SetTileSize) in the order of the planes: tiles 1-5 are the levels, tile 0 the detail.
TILES = (((0xF5480800, 0x01014050), (0xF2402402, 0x0147E47E)),
         ((0xF5480480, 0x02010441), (0xF2202202, 0x0223E23E)),
         ((0xF54802A0, 0x0300C832), (0xF2102102, 0x0311E11E)),
         ((0xF54802A8, 0x04008C23), (0xF2082082, 0x0408E08E)),
         ((0xF54802AC, 0x05005014), (0xF2042042, 0x05046046)),
         ((0xF56002AE, 0x00013C4F), (0xF2802802, 0x0083E83E)))
UNIDENTIFIED_FAMILY = 'pinned-unidentified-data'
UNIDENTIFIED_SHA1 = {2647: 'a223033a36146fc61c0fabb0e6b26f07189e8715'}
CHAIN, CHAIN_FAMILY = 3811, 'pinned-inferred-chain'
CHAIN_SHA1 = '47810d3279e8c1378d1f7fd39751373a86899adc'
CHAIN_READING = (32, 16, 4)
# Every CI8 layout of the payload's size: level-0 width, height and number of levels.
CHAIN_FITS = [(16, 32, 3), (32, 16, 3), (32, 16, 4), (32, 16, 5), (64, 8, 3), (64, 8, 4), (128, 4, 3)]
CHAIN_PALETTES = (3264, 3436)  # Credited CI8 textures, white line art, with the same 512 palette bytes.
SCOPES = {
    CHAIN: 'supported, not proven: the CI8 format is inferred, the 32x16 size is inferred and the number of levels '
           'is inferred (level 3 and the 16 bytes behind it are zero); no consumer is known, and other layouts are '
           'not excluded; level 0 shows another picture than level 1',
    DETAIL: 'complete stored planes only; the geometry rests on ECTS model bank 5 entry 3, no US consumer is known; '
            '912 of the 1,040 zero bytes are explained by nothing, the load covers the other 128; the palette is '
            'all zero, so the colours are not known; levels 1 to 4 hold one index only and are no reduction of '
            'level 0; entry 9 of the same bank reads the planes as RGBA16',
    'empty_texture_slot': 'one zero byte; "empty slot" is a reading, no build is known to draw one of these five, '
                          'and the US slots 1767 and 1768 are empty in another way, with a stored size of 0',
    'unidentified_data': 'unidentified: the format is unknown, the purpose is unknown and no consumer is known; the '
                         'source describes the stored bytes and recovers no picture',
}


def require(condition, resource: int, message: str) -> None:
    if not condition:
        raise ValueError(f'pinned storage {resource}: {message}')


def planes() -> list[dict]:
    """The stored planes the six cited tiles describe, which must follow each other without a gap."""
    result, cursor = [], 0
    for level, ((tile, bound), size) in enumerate(TILES):
        index = bound >> 24 & 7
        role = 'detail' if level == len(TILES) - 1 else 'mip'
        fmt = {(2, 1): 'ci8', (3, 0): 'ia4'}[tile >> 21 & 7, tile >> 19 & 3]
        stride, start = (tile >> 9 & 511) * 8, (tile & 511) * 8
        width, height = 1 << (bound >> 4 & 15), 1 << (bound >> 14 & 15)
        # SetTileSize names the first and the last texel, in quarter texels.
        extent = [((size[1] >> shift & 0xFFF) - (size[0] >> shift & 0xFFF) + 4) // 4 for shift in (12, 0)]
        bits = 8 if fmt == 'ci8' else 4
        if (start != cursor or index != (0 if role == 'detail' else level + 1) or size[1] >> 24 & 7 != index
                or fmt != ('ia4' if role == 'detail' else 'ci8') or [width, height] != extent):
            raise ValueError('the cited tiles do not describe contiguous planes')
        result.append({'level': level, 'tile': index, 'role': role, 'format': fmt, 'offset': start,
                       'width': stride * 8 // bits, 'height': height, 'visible_width': width,
                       'visible_height': height, 'bytes': stride * height})
        cursor += stride * height
    return result


def detail_contract(resource: int, payload: bytes | None) -> dict:
    require(resource == DETAIL, resource, 'the detail layout is approved for 2687 only')
    require(payload is not None, resource, 'missing from the flat archive')
    require(hashlib.sha1(payload).hexdigest() == DETAIL_SHA1, resource, 'differs from its reviewed payload')
    levels = planes()
    end = levels[-1]['offset'] + levels[-1]['bytes']
    offset, size = t.ZERO_FILL_RESOURCES[resource]
    require((offset, offset + size + PALETTE_SIZE) == (end, len(payload)) and not any(payload[end:]), resource,
            'the zero fill or the zero palette changed')
    # The two smallest levels leave part of their eight-byte rows unused.  Odd rows
    # exchange their 32-bit halves, so there the texels start at byte 4.
    for level in levels[3:5]:
        for row in range(level['height']):
            stored = payload[level['offset'] + row * 8:][:8]
            texels = range(row % 2 * 4, row % 2 * 4 + level['visible_width'])
            require(not any(value for k, value in enumerate(stored) if k not in texels), resource,
                    'the row padding of the narrow levels is not zero')
    return {'format': 'ci8', 'width': 32, 'height': 32, 'row_layout': t.ROW_LAYOUT_TMEM,
            'source_origin': 'bottom-left', 'levels': levels, 'palette_size': PALETTE_SIZE, 'mixed_detail': True,
            'zero_fill': {'offset': offset, 'size': size}, 'family': DETAIL_FAMILY, 'consumer': None,
            'storage_evidence': {
                'kind': 'unshipped-consumer-detail', 'ruling': RULING,
                'misses': 'texture_model_storage.detail_contract needs a US consumer and allows at most 63 '
                          'zero bytes in front of the palette',
                'cited': {'build': 'ECTS', 'flat': 2622, 'model': [5, 3], 'stream': '0xFDBD90',
                          'commands': '0x15C0..0x1640', 'load_block': [f'0x{word:08X}' for word in LOAD],
                          'tiles': [[f'0x{word:08X}' for pair in tile for word in pair] for tile in TILES]},
                'loaded_bytes': (((LOAD[1] >> 12) & 0xFFF) + 1) * 2,
                'level_0_indices': len(set(payload[:levels[0]['bytes']])),
                'palette': 'all zero', 'payload_sha1': DETAIL_SHA1, 'scope': SCOPES[DETAIL]}}


def chain_contract(payload: bytes | None, palettes: dict[int, bytes | None]) -> dict:
    """3811 in its inferred layout; ``palettes`` holds the payloads of the textures with its palette."""
    require(payload is not None, CHAIN, 'missing from the flat archive')
    require(hashlib.sha1(payload).hexdigest() == CHAIN_SHA1, CHAIN, 'differs from its reviewed payload')
    require(authored.size_forced('ci8', len(payload), None) == CHAIN_FITS, CHAIN, 'the layouts of its size changed')
    shape = authored.layout('ci8', *CHAIN_READING, alignment=authored.ALIGNMENT)
    levels = chain.levels(shape)
    end = levels[-1]['offset'] + levels[-1]['bytes']
    require(chain.payload_size(shape) == len(payload) and not any(payload[end:-PALETTE_SIZE]), CHAIN,
            'its layout or its zero alignment changed')
    # Raises when a texel stands in the row padding, as two do at 16x32.
    grids = authored.level_grids(payload, 'ci8', levels)
    for resource in CHAIN_PALETTES:
        other = palettes.get(resource)
        require(other is not None and other[-PALETTE_SIZE:] == payload[-PALETTE_SIZE:], CHAIN,
                f'its palette is no longer that of {resource}')
    contract = {'format': 'ci8', 'width': levels[0]['width'], 'height': levels[0]['height'],
                'row_layout': t.ROW_LAYOUT_TMEM, 'source_origin': 'bottom-left', 'levels': levels,
                'palette_size': PALETTE_SIZE, 'family': CHAIN_FAMILY, 'consumer': None,
                'zero_alignment': {'offset': end, 'size': len(payload) - PALETTE_SIZE - end,
                                   'alignment': authored.ALIGNMENT}}
    contract['storage_evidence'] = {
        'kind': 'inferred-level-chain', 'ruling': RULING,
        'misses': 'texture_authored_chains needs a size that admits one layout only; this one admits seven',
        'layouts_of_this_size': [list(fit) for fit in CHAIN_FITS],
        'same_palette_as': list(CHAIN_PALETTES),
        'texels_set': [sum(value != 0 for row in grid for value in row) for grid in grids],
        'payload_sha1': CHAIN_SHA1, 'scope': SCOPES[CHAIN]}
    return contract


def slot_contract(resource: int, payload: bytes | None) -> dict:
    require(resource in t.EMPTY_SLOT_RESOURCES, resource, 'the empty_texture_slot form is approved for five IDs only')
    require(payload == t.EMPTY_SLOT_PAYLOAD, resource, 'an empty texture slot decodes to one zero byte')
    return {'form': 'empty_texture_slot', 'family': SLOT_FAMILY, 'consumer': None, 'storage_evidence': {
        'kind': 'empty_texture_slot', 'ruling': RULING, 'scope': SCOPES['empty_texture_slot']}}


def unidentified_contract(resource: int, payload: bytes | None) -> dict:
    require(resource in t.UNIDENTIFIED_RESOURCES, resource, 'the unidentified_data form is approved for 2647 only')
    require(payload is not None, resource, 'missing from the flat archive')
    require(hashlib.sha1(payload).hexdigest() == UNIDENTIFIED_SHA1[resource], resource,
            'differs from its reviewed payload')
    size, values = t.UNIDENTIFIED_RESOURCES[resource]
    return {'form': 'unidentified_data', 'family': UNIDENTIFIED_FAMILY, 'format': None, 'purpose': None,
            'consumer': None, 'decoded_size': size,
            'nonzero_bytes': [{'offset': offset, 'value': value} for offset, value in values],
            'storage_evidence': {'kind': 'unidentified_data', 'ruling': RULING,
                                 'payload_sha1': UNIDENTIFIED_SHA1[resource], 'scope': SCOPES['unidentified_data']}}


def load(root, rom: bytes, entries, classified) -> dict[int, dict]:
    """Contracts for the catalog; a resource any other family classifies raises."""
    _, layout = h.resolve_rom('us', root / 'roms/baserom.us.z64')
    if hashlib.sha1(rom).hexdigest() not in layout['normalized_sha1']:
        raise ValueError('pinned storage reference ROM changed')
    payloads = {entry.index: entry.data for entry in entries}
    for resource in (DETAIL, CHAIN, *sorted(t.EMPTY_SLOT_RESOURCES), *sorted(t.UNIDENTIFIED_RESOURCES)):
        require(resource not in classified, resource, 'already has a contract; remove it here')
    return {DETAIL: detail_contract(DETAIL, payloads.get(DETAIL)),
            CHAIN: chain_contract(payloads.get(CHAIN), payloads),
            **{resource: slot_contract(resource, payloads.get(resource))
               for resource in sorted(t.EMPTY_SLOT_RESOURCES)},
            **{resource: unidentified_contract(resource, payloads.get(resource))
               for resource in sorted(t.UNIDENTIFIED_RESOURCES)}}
