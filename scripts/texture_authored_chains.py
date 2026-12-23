"""Indexed mip chains whose reduced levels are authored, not generated.

Maintainer RULING 6 (2026-12-21): these flat textures are credited as
authored mip levels, each level its own PNG of the existing layered texture
bundle (manifest schema 2, one indexed PNG per level, shared palette).

Their reduced levels do not regenerate: neither the SDK generator
(texture_mip_chain.generate) nor any of the 36 simple box or corner-pick
filters tried in round 44 reproduces them. They are therefore authored data,
and nothing here derives one level from another. The build reads every level
from its PNG; no generator is called.

A row of the table below is admitted only when all of these hold, and `load`
raises when a listed row fails:

* format: the palette evidence of the landed indexed-source rules. A CI8 row
  must have a 256-word TLUT in the last 0x200 bytes whose slots that no texel
  of any level uses all hold one filler word. A CI4 row must pass the landed
  CI4 TLUT-order test (texture_indexed_sources.tlut_order with the box
  statistic over all levels) unchanged.
* level table forced by size: among every indexed layout of the row's format
  (level-0 width and height powers of two from 4 to 256, one to six levels,
  rows padded to 8-byte TMEM lines, optional 64-byte zero alignment) exactly
  one has the payload's size and the declared level-0 dimensions. Where a
  bank-01 character descriptor names the resource, its dimensions are the
  declared ones and are re-checked here; 1691 has no descriptor and its size
  admits exactly one CI8 layout of any dimensions. Rows of PITCH_FORCED have
  no descriptor either: their level-0 row width is the one that the stored
  odd-row word exchange of level 0 measures (texture_row_pitch.row_pitch,
  re-proved here), and with it the size admits exactly one layout.
* every texel in the TMEM row padding of every level is index 0.
* the reviewed level-0 image (REVIEW).

The contract covers the complete stored payload; it claims no consumer, no
runtime selection and no rendered appearance.
Evidence: docs/evidence/data-layout/us_texture_authored_chains.md.
"""
from __future__ import annotations

import hashlib

try:
    from scripts import (hud_assets as h, model_assets as models, texture_assets as t,
                         texture_indexed_sources as indexed, texture_mip_chain as chain,
                         texture_referenced_sources as referenced, texture_row_pitch as pitch)
except ModuleNotFoundError:
    import hud_assets as h
    import model_assets as models
    import texture_assets as t
    import texture_indexed_sources as indexed
    import texture_mip_chain as chain
    import texture_referenced_sources as referenced
    import texture_row_pitch as pitch

FAMILY = 'authored-mip-chain'
FORMATS = ('ci4', 'ci8')
PALETTE_SIZE = {'ci4': 32, 'ci8': 512}
DEPTH = {'ci4': 4, 'ci8': 8}
SIDES = (4, 8, 16, 32, 64, 128, 256)
ALIGNMENT = chain.ALIGNMENT

# resource: (format, level-0 width, height, level count, descriptors that declare it).
CHAINS = {
    1691: ('ci8', 32, 32, 4, ()),
    4361: ('ci8', 32, 32, 4, ((40, 18),)),
    4599: ('ci8', 16, 32, 3, ((62, 4),)),
    7717: ('ci8', 16, 32, 3, ((62, 3),)),
    7732: ('ci4', 32, 64, 4, ((1, 6), (2, 6), (3, 6), (4, 6))),
    7735: ('ci4', 32, 64, 4, ((1, 5), (2, 5), (3, 5), (4, 5))),
    3101: ('ci4', 16, 32, 3, ((0, 22), (1, 22), (2, 22), (3, 22), (4, 22))),
    # Level-0 width measured from the stored rows (PITCH_FORCED).
    980: ('ci8', 64, 16, 3, ()),
    981: ('ci8', 64, 16, 3, ()),
    982: ('ci8', 64, 16, 3, ()),
    1181: ('ci8', 32, 32, 4, ()),
    1258: ('ci4', 32, 32, 4, ()),
    1630: ('ci4', 32, 64, 4, ()),
    1696: ('ci8', 16, 32, 3, ()),
    1860: ('ci8', 8, 64, 2, ()),
    1971: ('ci8', 64, 16, 3, ()),
    7663: ('ci4', 32, 64, 5, ()),
}
PITCH_FORCED = frozenset((980, 981, 982, 1181, 1258, 1630, 1696, 1860, 1971, 7663))
REVIEW = {
    1691: 'white bone-shaped bar (same artwork as 1690); levels 1-3 smaller copies',
    4361: 'yellow ring around a star emblem on green; levels 1-3 blur it toward olive',
    4599: 'flame or fang tip, light core on a transparent ground; levels 1-2 narrower copies',
    7717: 'curved flame with a red root, transparent ground; levels 1-2 coarser copies',
    7732: 'blue padded jacket with an orange hem (as CI8 7733/7736); levels 1-3 coarser',
    7735: 'mirror-side blue jacket of 7732; levels 1-3 coarser',
    3101: 'dark blue shape with pale stripes over a yellow base; levels 1-2 coarser',
    980: 'one edge strip of a riveted blue steel frame, dark bevel and three rivets; levels follow',
    981: 'middle strip of the 980 frame, bevel sides and two rivets; levels follow',
    982: 'opposite edge strip of the 980 frame, bevel and three rivets; levels follow',
    1181: 'yellow and green reptile snout with an eye; levels follow',
    1258: 'dark red-brown wood with two diagonal grooves; levels follow',
    1630: 'dark brown nailed plank; levels follow',
    1696: 'grey spool or bone shape on a transparent background; levels follow',
    1860: 'narrow bronze streaks; the 4x32 level follows',
    1971: 'bevelled steel strip with one dark edge and two rivets; levels follow',
    7663: 'curved wood grain, the 7664 plank family; levels follow',
}


def table_ids() -> set[int]:
    if set(CHAINS) != set(REVIEW):
        raise ValueError('authored mip chain table and review entries disagree')
    return set(CHAINS)


def layout(fmt: str, width: int, height: int, levels: int, alignment=None) -> dict:
    return {'format': fmt, 'width': width, 'height': height, 'level_count': levels,
            'alignment': alignment}


def candidate_sizes(fmt: str):
    """(width, height, levels, alignment, payload size) of every listed layout.

    Every level, level 0 included, is stored on whole 8-byte TMEM lines; a
    level must be at least one texel each way.
    """
    bits = DEPTH[fmt]
    for width in SIDES:
        for height in SIDES:
            for levels in range(1, 7):
                if width >> (levels - 1) < 1 or height >> (levels - 1) < 1:
                    continue
                pixels = sum(((width >> n) * bits + 63) // 64 * 8 * (height >> n)
                             for n in range(levels))
                for alignment in (None, ALIGNMENT):
                    padding = -pixels % alignment if alignment else 0
                    yield width, height, levels, alignment, pixels + padding + PALETTE_SIZE[fmt]


def size_forced(fmt: str, size: int, dimensions) -> list[tuple[int, int, int]]:
    """Distinct (width, height, levels) of `fmt` with this payload size."""
    fits = {(w, h_, n) for w, h_, n, _, s in candidate_sizes(fmt) if s == size}
    if dimensions is not None:
        fits = {fit for fit in fits if fit[:2] == dimensions}
    return sorted(fits)


def level_grids(payload: bytes, fmt: str, table: list[dict]) -> list[list[list[int]]]:
    grids = []
    for level in table:
        texels = chain.unpack_texels(payload[level['offset']:level['offset'] + level['bytes']],
                                     fmt, level['width'], level['height'])
        if any(any(row[level['visible_width']:]) for row in texels):
            raise ValueError('authored mip chain row padding is not index 0')
        grids.append([row[:level['visible_width']] for row in texels])
    return grids


def palette_evidence(fmt: str, payload: bytes, grids) -> dict | None:
    words = indexed.tlut_words(payload, fmt)
    used = {value for grid in grids for row in grid for value in row}
    if fmt == 'ci8':
        tlut = indexed.coupling(used, words, opaque_when_full=False)
        if tlut is None or tlut['rule'] != 'unused-slots-share-one-filler':
            return None
        return {'tlut_coupling': tlut}
    terms = indexed.box_terms(grids)
    order = indexed.tlut_order(lambda palette: indexed.box_difference(terms, palette), words)
    if order is None:
        return None
    return {'tlut_coupling': indexed.coupling(used, words, opaque_when_full=False),
            'tlut_order': dict(order, statistic='reduced-level-box-difference')}


def reversible(contract: dict, payload: bytes) -> bool:
    fmt, palette = contract['format'], payload[-contract['palette_size']:]
    encode = t.encode_indexed_png if fmt == 'ci4' else t.encode_ci8_png
    decode = t.decode_indexed_png if fmt == 'ci4' else t.decode_ci8_png
    restored = []
    for level in contract['levels']:
        raw = payload[level['offset']:level['offset'] + level['bytes']] + palette
        try:
            png = encode(raw, t.ROW_LAYOUT_TMEM, level['width'], level['height'])
            if decode(png, t.ROW_LAYOUT_TMEM, level['width'], level['height']) != raw:
                return False
        except (ValueError, IndexError):
            return False
        restored.append(raw[:level['bytes']])
    return b''.join(restored) + palette == payload


def storage_contract(resource: int, payload: bytes, descriptors_found: list[dict]) -> dict:
    fmt, width, height, levels, declared = CHAINS[resource]
    if fmt not in FORMATS:
        raise ValueError(f'authored mip chain format is not indexed: {resource}')
    if declared and resource in PITCH_FORCED:
        raise ValueError(f'authored mip chain has two sources for its dimensions: {resource}')
    dimensions = (width, height) if declared or resource in PITCH_FORCED else None
    fits = size_forced(fmt, len(payload), dimensions)
    if fits != [(width, height, levels)]:
        raise ValueError(f'authored mip chain level table is not forced by its size: {resource}')
    shape = layout(fmt, width, height, levels)
    if chain.payload_size(shape) != len(payload):
        raise ValueError(f'authored mip chain needs alignment, which is not supported: {resource}')
    table = chain.levels(shape)
    grids = level_grids(payload, fmt, table)
    measured = None
    if resource in PITCH_FORCED:
        base = payload[:table[0]['bytes']] + payload[-PALETTE_SIZE[fmt]:]
        measured = pitch.row_pitch(base, fmt, table[0]['width'], table[0]['height'])
        if measured is None:
            raise ValueError(f'authored mip chain level-0 rows do not measure {width} texels: {resource}')
    if len({value for row in grids[0] for value in row}) < 2:
        raise ValueError(f'authored mip chain level 0 is constant: {resource}')
    evidence = palette_evidence(fmt, payload, grids)
    if evidence is None:
        raise ValueError(f'authored mip chain palette evidence fails for {fmt}: {resource}')
    contract = {'format': fmt, 'width': table[0]['width'], 'height': table[0]['height'],
                'row_layout': t.ROW_LAYOUT_TMEM, 'source_origin': 'bottom-left',
                'levels': table, 'palette_size': PALETTE_SIZE[fmt], 'family': FAMILY}
    if not reversible(contract, payload):
        raise ValueError(f'authored mip chain is not reversible: {resource}')
    regenerates = True
    try:
        chain.recover(payload, shape)
    except ValueError:
        regenerates = False
    if regenerates:
        raise ValueError(f'chain regenerates; it belongs to mip-chain-storage: {resource}')
    contract['storage_evidence'] = {
        'tlut_offset': len(payload) - PALETTE_SIZE[fmt],
        'tlut_rule': f'func_{indexed.RESOLVER[0]:08X} {indexed.TLUT_MODE[fmt]}',
        **evidence,
        'level_table': {'rule': 'unique indexed layout of this size'
                                + (' and the declared level-0 size' if declared else '')
                                + (' and the measured level-0 row pitch' if measured else ''),
                        'fits': [list(fit) for fit in fits]},
        'declared_by': descriptors_found,
        **({'row_pitch': measured} if measured else {}),
        'reduced_levels': 'authored; not reproduced by the SDK generator or any filter tried',
        'review': REVIEW[resource],
        'scope': 'complete-stored-source-image-only; authored mip levels (RULING 6); '
                 'no-runtime-selection-placement-or-appearance-claim'}
    return contract


def load(root, rom, entries, excluded_ids=()) -> dict[int, dict]:
    path = root / 'roms/baserom.us.z64'
    digest = hashlib.sha1(rom).hexdigest()
    _, rom_layout = h.resolve_rom('us', path)
    if digest not in rom_layout['normalized_sha1']:
        raise ValueError('authored mip chain reference ROM changed')
    game = h.parse_game_archive(rom[rom_layout['game_start']:rom_layout['game_end']])
    indexed.verified_resolver(game.code, rom_layout['game_vram'])
    payloads, excluded, result = {e.index: e.data for e in entries}, set(excluded_ids), {}
    missing = table_ids() - set(payloads)
    if missing:
        raise ValueError(f'authored mip chain is missing: {sorted(missing)}')
    wanted = {entry for _, _, _, _, rows in CHAINS.values() for entry, _ in rows}
    found, _ = referenced.character_models(path, digest, wanted)
    for resource, (fmt, width, height, _, rows) in sorted(CHAINS.items()):
        if resource in excluded:
            continue  # A consumer-derived contract takes precedence.
        declared = []
        for entry, index in rows:
            referenced.declared(found[entry][2], index, resource, width, height)
            declared.append({'model': [1, entry, 0], 'descriptor_index': index,
                             'model_sha1': hashlib.sha1(found[entry][0].data).hexdigest()})
        result[resource] = storage_contract(resource, payloads[resource], declared)
    return result
