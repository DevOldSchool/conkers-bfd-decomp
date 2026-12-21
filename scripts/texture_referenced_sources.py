"""Complete flat textures of the round-43 flat-referenced remainder.

Every resource here is admitted by a reviewed table row; nothing is admitted
because a payload passes a rule. Each row names one reading (format, stored
geometry, levels) that was decoded and inspected as an image, and the rules
below are guards that the row must keep passing at load time. A listed row that
fails its guards raises: it must stop the build, not drop out of the catalog.

Six storage classes, each resting on a different kind of evidence:

* character-descriptor-image: CI8 images whose dimensions a bank-01 character
  texture descriptor declares. For the twelve DESCRIPTOR_IMAGES rows the same
  model's segment-6/7/10/11 material decodes the complete payload (CI8 with
  the full TLUT) when that descriptor index is selected; only the stored
  selector value is missing. The three DECLARED_ONLY rows belong to models
  without such material: the descriptor declares their dimensions, the
  storage guards declare the rest.
* indexed-source-image: single-level CI8 images that meet the landed contract
  of scripts/texture_indexed_sources.py (TLUT filler coupling, calibrated row
  geometry, PNG inverse) unchanged.
* padded-row-source-image: a CI8 image of 44 visible columns stored on 48-texel
  TMEM rows whose four trailing texels are zero in every row.
* mip-chain-storage: CI8 mip chains that bank-01 display lists load with
  fewer levels than the payload holds. Every stored level, including the
  unloaded smallest one, equals the output of the landed SDK generator
  (texture_mip_chain.generate) from level 0 and the TLUT.
* cpu-glyph-twin: RGBA16 32x30 images stored directly before a C-button glyph
  whose RGBA16 32x32 contract texture_cpu_glyphs proves; a majority of texels
  equal that glyph's at a one-row, one-column shift, which is the unique
  maximum of the offset window, and the
  listed glyph is the unique best of the four C glyphs there.
* menu-heading-artwork / bank-split-full-image: an RGBA32 32x32 three-tile
  heading of the hud_additional_artwork MENU_ARTWORK class whose adjacent
  tiles repeat one opaque edge column in all 32 rows, and the complete
  64x63 RGBA16 image whose first 44 rows the bank-1D split consumer reads.

Credit for rows without a located consumer rests on the maintainer ruling of
2026-12-20 (a flat texture that rebuilds byte-exact from a PNG plus manifest
under a reviewed format contract earns credit even when no game consumer is
located). No row claims a runtime selection, placement or rendered appearance.
Evidence: docs/evidence/data-layout/us_texture_referenced_sources.md.
"""
from __future__ import annotations

import hashlib
import struct
from fractions import Fraction

try:
    from scripts import (hud_assets as h, model_assets as models, rzip_archive,
                         texture_assets as t, texture_rgba16, texture_native,
                         texture_model_catalog, texture_indexed_sources as indexed,
                         texture_mip_chain as chain, texture_cpu_glyphs as glyphs,
                         texture_cpu_grids as grids)
except ModuleNotFoundError:
    import hud_assets as h
    import model_assets as models
    import rzip_archive
    import texture_assets as t
    import texture_rgba16
    import texture_native
    import texture_model_catalog
    import texture_indexed_sources as indexed
    import texture_mip_chain as chain
    import texture_cpu_glyphs as glyphs
    import texture_cpu_grids as grids

DESCRIPTOR_FAMILY = 'character-descriptor-image'
PADDED_FAMILY = 'padded-row-source-image'
TWIN_FAMILY = 'cpu-glyph-twin'
HEADING_FAMILY = 'menu-heading-artwork'
SPLIT_FAMILY = 'bank-split-full-image'
NO_ACTIVATION = 'no-runtime-selection-placement-or-appearance-claim'

# resource: ((width, height), ((model entry, descriptor index, segment, material run), ...)).
# Every listed material run of bank 01 must decode the complete payload as CI8
# at the descriptor's dimensions when the descriptor index is selected for the
# run's segment (models.rom_default_preview_texture, then the catalog's
# full_payload_contract inverse). Image review: an eye or face part each.
DESCRIPTOR_IMAGES = {
    817: ((32, 64), ((105, 6, 7, 5), (105, 6, 6, 6))),
    1935: ((32, 64), ((0, 35, 6, 34), (0, 35, 7, 35), (1, 35, 6, 26), (1, 35, 7, 27),
                      (2, 35, 6, 27), (2, 35, 7, 28), (3, 35, 6, 24), (3, 35, 7, 25))),
    1961: ((32, 64), ((154, 16, 6, 24), (154, 16, 7, 25))),
    1967: ((32, 64), ((154, 14, 6, 24), (154, 14, 7, 25))),
    2242: ((32, 32), ((15, 5, 6, 0), (15, 5, 7, 1), (70, 5, 6, 0), (70, 5, 7, 1),
                      (76, 5, 6, 0), (76, 5, 7, 1), (145, 3, 7, 1), (145, 3, 6, 16))),
    2917: ((32, 32), ((109, 7, 7, 0), (109, 7, 6, 1))),
    3840: ((32, 32), ((123, 16, 11, 59), (123, 16, 11, 61))),
    4362: ((32, 32), ((119, 17, 10, 18),)),
    4363: ((32, 32), ((119, 18, 10, 18),)),
    4365: ((32, 32), ((119, 19, 10, 18),)),
    4562: ((32, 32), ((52, 7, 6, 18), (52, 7, 7, 19), (66, 1, 6, 18), (66, 1, 7, 19))),
    4736: ((32, 32), ((22, 10, 7, 1), (22, 10, 6, 6), (22, 10, 6, 9), (22, 10, 6, 13),
                      (100, 10, 7, 1), (100, 10, 6, 7))),
}
# Descriptor-only rows: (model entry, descriptor index) pairs that declare the
# resource and its dimensions; these models have no segment-6/7/10/11 material.
DECLARED_ONLY = {
    944: ((32, 32), ((7, 2), (35, 13))),
    1938: ((32, 32), ((7, 3), (35, 14))),
    1973: ((44, 44), ((30, 7),)),
}
# Single-level CI8 images under the unchanged texture_indexed_sources contract.
SOURCE_IMAGES = {
    1690: (32, 64), 1972: (64, 32), 2874: (64, 32), 4597: (32, 64), 4598: (32, 64),
    7718: (32, 64), 7719: (32, 64), 7720: (32, 64), 7721: (32, 64), 7722: (32, 64),
    7723: (32, 64), 7724: (32, 64), 7725: (32, 64), 7733: (32, 64), 7736: (32, 64),
    1962: (32, 32), 1963: (32, 32), 1964: (32, 32), 4196: (32, 32), 4197: (32, 32),
}
REVIEW = {
    1690: 'white bone-shaped bar on a transparent ground',
    1972: 'lilac metal panel with an inset square and two rivets',
    2874: 'KEEP OUT sign on wooden boards',
    4597: 'left half of a metal cuff on a lilac ground (pairs with 4598)',
    4598: 'right half of the same metal cuff (mirror of 4597)',
    7718: 'left half of a green RAY arrow panel on rusty metal (pairs with 7719)',
    7719: 'right half of the RAY arrow panel',
    7720: 'red button in a dark bezel on brushed metal, green button below',
    7721: 'left half of a dark screen bezel with a green glow (pairs with 7722)',
    7722: 'right half of the screen bezel with a highlight',
    7723: 'green button above a small RAY arrow panel on brushed metal',
    7724: 'screen bezel above a dark handle bar (pairs with 7725)',
    7725: 'mirror of 7724',
    7733: 'left half of a blue padded jacket with an orange hem (pairs with 7736)',
    7736: 'right half of the same jacket',
    1962: 'purple ball with a half-closed yellow eye (blink frame)',
    1963: 'purple ball, eye closed (blink frame)',
    1964: 'yellow-green eye with a black pupil (blink frame)',
    4196: 'grey metal sphere on a green ground',
    4197: 'grey sphere with a white eye and pupil on a green ground',
    944: 'shaded yellow sphere on white',
    1938: 'white eyeball with a green iris',
    1973: 'lilac metal plate with an inset square and four rivets',
    4193: 'riveted round metal shield on a transparent ground',
}
# CI8 image whose rows are padded from 44 to 48 texels (TMEM lines of 8 bytes).
PADDED_IMAGES = {1973: (44, 44), 4193: (44, 44)}
PADDED_STORAGE_WIDTH = 48
# Every width a TMEM-loadable CI8 row of this plane can have (multiple of 8
# bytes dividing the plane, at least 8 rows); the committed one must be the
# smoothest by the landed CI8 margin.
PADDED_MARGIN = indexed.CALIBRATED_MARGIN['ci8']

# resource: (layout name, extra layout). The two ci8-32x32-5 rows use the
# landed layout; 3829 is a 64x16 four-level chain with the same 64-byte zero
# alignment, which texture_mip_chain does not list.
MIP_CHAINS = {
    3829: 'ci8-64x16-4',
    4213: 'ci8-32x32-5',
    4221: 'ci8-32x32-5',
}
EXTRA_LAYOUTS = {
    'ci8-64x16-4': {'format': 'ci8', 'width': 64, 'height': 16, 'level_count': 4,
                    'alignment': chain.ALIGNMENT},
}

# twin: consumer-proven glyph whose RGBA16 32x32 texels it repeats at (+1, +1).
GLYPH_TWINS = {1688: 1689, 2984: 2985, 3743: 3744, 4694: 4695}
TWIN_SIZE = (32, 30)
TWIN_OFFSETS = [(dx, dy) for dy in range(0, 3) for dx in range(-2, 3)]
TWIN_OFFSET = (1, 1)
# The four C-button glyphs (cpu-glyph-selector, RGBA16 32x32). A twin must
# agree best with its listed glyph among all four, and best at TWIN_OFFSET.
C_GLYPHS = (1689, 2985, 3744, 4695)
TWIN_REVIEW = {1688: 'yellow C-up button', 2984: 'yellow C-left button',
               3743: 'yellow C-right button', 4694: 'yellow C-down button'}

# Three RGBA32 32x32 tiles of one heading, read left to right (top-left origin),
# as hud_additional_artwork.MENU_ARTWORK headings are.
HEADINGS = (('bats-heading', 'BATS heading, dark letters with orange rims', (1974, 1975, 1976)),)

# Bank 1D image whose complete payload is one RGBA16 image of the split
# consumer's width; the consumer reads its first two 22-row tiles.
SPLIT_IMAGES = {3018: 'tower, trees and a stream; rows 44-62 continue the scene'}

GLYPH_FAMILY = 'cpu-glyph-selector'


def _expected_tables() -> None:
    ids = (list(DESCRIPTOR_IMAGES) + list(DECLARED_ONLY) + list(SOURCE_IMAGES)
           + [r for r in PADDED_IMAGES if r not in DECLARED_ONLY] + list(MIP_CHAINS)
           + list(GLYPH_TWINS) + [r for _, _, rs in HEADINGS for r in rs] + list(SPLIT_IMAGES))
    if len(ids) != len(set(ids)):
        raise ValueError('referenced source image listed twice')
    if any(r not in REVIEW for r in list(SOURCE_IMAGES) + list(DECLARED_ONLY) + list(PADDED_IMAGES)):
        raise ValueError('referenced source image lacks its review entry')


def table_ids() -> set[int]:
    _expected_tables()
    return (set(DESCRIPTOR_IMAGES) | set(DECLARED_ONLY) | set(SOURCE_IMAGES) | set(PADDED_IMAGES)
            | set(MIP_CHAINS) | set(GLYPH_TWINS) | {r for _, _, rs in HEADINGS for r in rs}
            | set(SPLIT_IMAGES))


# ---------------------------------------------------------------- PNG inverse

def reversible(contract: dict, payload: bytes) -> bool:
    """The texture_build codec for this contract must restore every byte."""
    fmt, origin = contract['format'], contract['source_origin']
    row = t.ROW_LAYOUT_TMEM
    if 'levels' in contract:
        if fmt != 'ci8':
            return False
        palette = payload[-contract['palette_size']:]
        alignment = contract.get('zero_alignment', {}).get('size', 0)
        restored, cursor = [], 0
        for plane in contract['levels']:
            raw = payload[plane['offset']:plane['offset'] + plane['bytes']] + palette
            if plane['offset'] != cursor:
                return False
            try:
                png = t.encode_ci8_png(raw, row, plane['width'], plane['height'])
                if t.decode_ci8_png(png, row, plane['width'], plane['height']) != raw:
                    return False
            except (ValueError, IndexError):
                return False
            restored.append(raw[:plane['bytes']])
            cursor += plane['bytes']
        return b''.join(restored) + bytes(alignment) + palette == payload
    width, height = contract['width'], contract['height']
    try:
        if fmt == 'ci8' and origin == 'bottom-left':
            return t.decode_ci8_png(t.encode_ci8_png(payload, row, width, height),
                                    row, width, height) == payload
        if fmt == 'rgba16':
            png = texture_rgba16.encode_png(payload, row, width, height, source_origin=origin)
            return texture_rgba16.decode_png(png, row, width, height, source_origin=origin) == payload
        if fmt == 'rgba32' and origin == 'top-left':
            linear = texture_native.convert_row_layout(payload, row, fmt, width, height)
            png = t.encode_rgba_png(width, height, texture_native.payload_to_rgba(linear, fmt))
            pixels = t.decode_rgba_png_pixels(png, width, height)
            return texture_native.convert_row_layout(
                texture_native.rgba_to_payload(pixels, fmt), row, fmt, width, height) == payload
    except (ValueError, IndexError):
        return False
    return False


# ------------------------------------------------- character descriptor rows

def character_models(path, digest: str, wanted: set[int]) -> tuple[dict, tuple]:
    _, _, checked, bundles, tables = models.load_model_bundles('us', path, 1)
    if checked != digest:
        raise ValueError('referenced source image model bank changed')
    found = {}
    for bundle in bundles:
        if bundle.index not in wanted:
            continue
        for segment in bundle.segments:
            if segment.index == 0 and segment.data:
                geometry, character = models.parse_character_model_geometry(segment.data)
                found[bundle.index] = (segment, geometry, character['texture_descriptors'])
    if set(found) != wanted:
        raise ValueError('referenced source image character model is missing')
    return found, tables


def declared(descriptors, index: int, resource: int, width: int, height: int) -> dict:
    if not 0 <= index < len(descriptors):
        raise ValueError(f'character descriptor {index} is missing for {resource}')
    descriptor = descriptors[index]
    if (descriptor['record_index'] != index or descriptor['flat_index'] != resource
            or (descriptor['width'], descriptor['height']) != (width, height)):
        raise ValueError(f'character descriptor no longer declares resource {resource}')
    return descriptor


def descriptor_consumers(resource, width, height, rows, found, tables, defaults, payloads):
    """Every listed run must decode the complete payload when the index is selected."""
    proofs = []
    for entry, index, segment_number, run_index in rows:
        segment, geometry, descriptors = found[entry]
        declared(descriptors, index, resource, width, height)
        initial = defaults['entries'].get(entry)
        if initial is None or run_index >= len(geometry.material_runs):
            raise ValueError(f'character material for resource {resource} is missing')
        run = geometry.material_runs[run_index]
        if run.pixel is None or run.pixel.segment != segment_number:
            raise ValueError(f'character material segment changed for resource {resource}')
        selected = {**initial, 'preset': f'descriptor-{index}-segment-{segment_number}',
                    'descriptor_indices': {**initial['descriptor_indices'], str(segment_number): index}}
        preview, status, _ = models.rom_default_preview_texture(
            run, selected, descriptors, payloads, tables)
        contract = (None if preview is None or preview.flat_index != resource
                    else texture_model_catalog.full_payload_contract(preview, payloads[resource]))
        if contract is None or (contract['format'], contract['width'], contract['height']) != ('ci8', width, height):
            raise ValueError(f'character material no longer consumes resource {resource} completely')
        proofs.append({'model': [1, entry, 0], 'descriptor_index': index, 'segment': segment_number,
                       'material_run': run_index, 'status': status,
                       'model_sha1': hashlib.sha1(segment.data).hexdigest(),
                       'initializer_sha1': initial['sha1']})
    return proofs


def ci8_guards(resource: int, payload: bytes, width: int, height: int) -> dict:
    contract = indexed.storage_contract(resource, payload, 'ci8', width, height)
    if contract is None:
        raise ValueError(f'referenced CI8 image failed the indexed-source guards: {resource}')
    return contract


# --------------------------------------------------------------- padded rows

def plane_row_difference(plane: bytes, words, width: int, height: int) -> Fraction:
    """texture_indexed_sources.row_difference for a CI8 plane of any TMEM width."""
    rows = indexed.indices(plane, 'ci8', width, height)
    palette = indexed.colors(words)
    total = 0
    for offset in range(width * (height - 1)):
        upper, lower = palette[rows[offset]], palette[rows[offset + width]]
        total += sum(abs(a - b) for a, b in zip(upper, lower))
    return Fraction(total, width * (height - 1))


def padded_contract(resource: int, payload: bytes, visible: tuple[int, int]) -> dict:
    width, height = PADDED_STORAGE_WIDTH, visible[1]
    plane_bytes = width * height
    if len(payload) != plane_bytes + 2 * indexed.TLUT_ENTRIES['ci8']:
        raise ValueError(f'padded CI8 image size changed: {resource}')
    plane = payload[:plane_bytes]
    rows = t.convert_ci8_row_layout(plane, t.ROW_LAYOUT_TMEM, width, height)
    if any(rows[y * width + x] for y in range(height) for x in range(visible[0], width)):
        raise ValueError(f'padded CI8 image has non-zero row padding: {resource}')
    # The visible width is the one whose last column holds data: columns
    # visible..47 are all zero and column visible-1 is not.
    if not 0 < visible[0] < width or not any(rows[y * width + visible[0] - 1] for y in range(height)):
        raise ValueError(f'padded CI8 image visible width is not unique: {resource}')
    words = indexed.tlut_words(payload, 'ci8')
    tlut = indexed.coupling(set(plane), words, opaque_when_full=True)
    if tlut is None:
        raise ValueError(f'padded CI8 image TLUT is not coupled to its indices: {resource}')
    scores = {}
    for candidate in range(8, plane_bytes // 8 + 1, 8):
        if plane_bytes % candidate == 0 and plane_bytes // candidate >= 8:
            scores[candidate] = plane_row_difference(plane, words, candidate, plane_bytes // candidate)
    committed = scores[width]
    if not all(other and committed <= PADDED_MARGIN * other
               for candidate, other in scores.items() if candidate != width):
        raise ValueError(f'padded CI8 image geometry is not the smoothest: {resource}')
    contract = {'format': 'ci8', 'width': width, 'height': height,
                'row_layout': t.ROW_LAYOUT_TMEM, 'source_origin': 'bottom-left'}
    if not reversible(contract, payload):
        raise ValueError(f'padded CI8 image is not reversible: {resource}')
    return dict(contract, family=PADDED_FAMILY, storage_evidence={
        'pixel_offset': 0, 'pixel_bytes': plane_bytes, 'tlut_offset': plane_bytes,
        'tlut_entries': 256, 'tlut_rule': f'func_{indexed.RESOLVER[0]:08X} {indexed.TLUT_MODE["ci8"]}',
        'tlut_coupling': tlut, 'visible_width': visible[0], 'visible_height': visible[1],
        'row_padding': f'texels {visible[0]}..{width - 1} of every row are index 0',
        'geometry': {'rule': 'smoothest-tmem-row-width', 'margin': str(PADDED_MARGIN),
                     'row_difference': {f'{w}x{plane_bytes // w}': f'{float(s):.4f}'
                                        for w, s in scores.items()}},
        'review': REVIEW[resource],
        'scope': 'complete-stored-source-image-only; ' + NO_ACTIVATION})


# ---------------------------------------------------------------- mip chains

def layout_of(name: str) -> dict:
    return chain.LAYOUTS[name] if name in chain.LAYOUTS else EXTRA_LAYOUTS[name]


def chain_consumers(resource: int, layout: dict, bundles_runs) -> list[dict]:
    """Bank-01 display lists that load a prefix of the stored levels as CI8."""
    table = chain.levels(layout)
    prefixes = {level['offset'] + level['bytes']: level['level'] + 1 for level in table}
    proofs = []
    for entry, segment, geometry in bundles_runs:
        for index, run in enumerate(geometry.material_runs):
            pixel = run.pixel
            if pixel is None or pixel.flat_index != resource or pixel.mode != 0:
                continue
            image, load = pixel.image_command, pixel.load_command
            state = models.texture_coordinate_state(run)
            # The block is loaded through a 16-bit image; the render tile and
            # the same-index TLUT load make the texels CI8.
            if load is None or state is None or (state['format'], state['size']) != (2, 1):
                raise ValueError(f'mip-chain consumer is not a CI8 block load: {resource}')
            loaded = (((load[1] >> 12) & 0xFFF) + 1) * (1, 1, 2, 4)[(image >> 19) & 3]
            if (loaded not in prefixes or prefixes[loaded] >= layout['level_count']
                    or (state['width'], state['height']) != (layout['width'], layout['height'])):
                raise ValueError(f'mip-chain consumer loads another layout: {resource}')
            proofs.append({'model': [1, entry, segment.index], 'material_run': index,
                           'loaded_bytes': loaded, 'loaded_levels': prefixes[loaded],
                           'model_sha1': hashlib.sha1(segment.data).hexdigest()})
    if not proofs:
        raise ValueError(f'mip-chain display-list consumer is missing: {resource}')
    return proofs


def chain_contract(resource: int, payload: bytes, name: str, proofs: list[dict]) -> dict:
    layout = layout_of(name)
    fits = [other for other, candidate in {**chain.LAYOUTS, **EXTRA_LAYOUTS}.items()
            if chain.payload_size(candidate) == len(payload) and _regenerates(payload, candidate)]
    if fits != [name]:
        raise ValueError(f'mip chain does not regenerate under exactly its layout: {resource}')
    table = chain.levels(layout)
    if len(set(payload[:table[0]['bytes']])) < 2:
        raise ValueError(f'mip chain base level is constant: {resource}')
    contract = {'format': layout['format'], 'width': table[0]['width'], 'height': table[0]['height'],
                'row_layout': chain.ROW_LAYOUT, 'source_origin': chain.SOURCE_ORIGIN, 'levels': table,
                'palette_size': chain.PALETTE_SIZE[layout['format']], 'family': chain.FAMILY}
    if chain.alignment_size(layout):
        contract['zero_alignment'] = {'offset': chain.pixel_size(layout),
                                      'size': chain.alignment_size(layout), 'alignment': chain.ALIGNMENT}
    unloaded = [level['level'] for level in table if level['level'] >= max(p['loaded_levels'] for p in proofs)]
    contract['consumer'] = {
        'layout': name, 'filter': dict(chain.FILTER), 'derived_levels': list(range(1, layout['level_count'])),
        'payload_sha1': hashlib.sha1(payload).hexdigest(), 'display_lists': proofs,
        'unloaded_levels_regenerated': unloaded,
        'scope': 'complete-regenerable-mip-storage; display lists load a prefix; '
                 'unloaded levels equal the SDK generator output; ' + NO_ACTIVATION}
    if not reversible(contract, payload):
        raise ValueError(f'mip chain is not reversible: {resource}')
    return contract


def _regenerates(payload: bytes, layout: dict) -> bool:
    try:
        chain.recover(payload, layout)
    except ValueError:
        return False
    return True


# ---------------------------------------------------------------- glyph twins

def words16(payload: bytes, width: int, height: int) -> list[tuple[int, ...]]:
    linear = texture_native.convert_row_layout(payload[:width * height * 2], t.ROW_LAYOUT_TMEM,
                                               'ia16', width, height)
    values = struct.unpack(f'>{width * height}H', linear)
    return [values[y * width:(y + 1) * width] for y in range(height)]


def twin_agreement(twin: bytes, glyph: bytes) -> dict[tuple[int, int], Fraction]:
    """Fraction of twin texels equal to the glyph texel at (x + dx, y + dy)."""
    width, height = TWIN_SIZE
    a, b = words16(twin, width, height), words16(glyph, 32, 32)
    result = {}
    for dx, dy in TWIN_OFFSETS:
        equal = total = 0
        for y in range(height):
            for x in range(width):
                if 0 <= x + dx < 32 and 0 <= y + dy < 32:
                    total += 1
                    equal += a[y][x] == b[y + dy][x + dx]
        result[dx, dy] = Fraction(equal, total)
    return result


def twin_contract(resource: int, payload: bytes, glyph_contract: dict | None, glyph: bytes,
                  candidates: dict[int, bytes]) -> dict:
    width, height = TWIN_SIZE
    if len(payload) != width * height * 2:
        raise ValueError(f'glyph twin size changed: {resource}')
    if (glyph_contract is None or glyph_contract.get('family') != GLYPH_FAMILY
            or (glyph_contract['format'], glyph_contract['width'], glyph_contract['height']) != ('rgba16', 32, 32)):
        raise ValueError(f'glyph twin neighbour lost its RGBA16 32x32 glyph contract: {resource}')
    listed = GLYPH_TWINS[resource]
    if listed not in C_GLYPHS or set(candidates) != set(C_GLYPHS) or candidates[listed] != glyph:
        raise ValueError(f'glyph twin names no C-button glyph: {resource}')
    agreement = twin_agreement(payload, glyph)
    # Parameter-free: the reviewed offset is the unique maximum of the window,
    # and the listed glyph is the unique maximum over the four C glyphs there.
    best = max(agreement.values())
    # Fixed majority bound: more than half of the texels must repeat the glyph
    # (true rows 0.715-0.754, cross-glyph pairings at most 0.513), so noise
    # with a tiny unique maximum fails closed.
    if agreement[TWIN_OFFSET] <= Fraction(1, 2):
        raise ValueError(f'glyph twin repeats its glyph in no majority of texels: {resource}')
    if agreement[TWIN_OFFSET] != best or list(agreement.values()).count(best) != 1:
        raise ValueError(f'glyph twin no longer repeats its glyph at the reviewed offset: {resource}')
    across = {other: twin_agreement(payload, data)[TWIN_OFFSET] for other, data in candidates.items()}
    top = max(across.values())
    if across[listed] != top or list(across.values()).count(top) != 1:
        raise ValueError(f'glyph twin repeats another glyph better than its listed one: {resource}')
    contract = {'format': 'rgba16', 'width': width, 'height': height,
                'row_layout': t.ROW_LAYOUT_TMEM, 'source_origin': glyph_contract['source_origin']}
    if not reversible(contract, payload):
        raise ValueError(f'glyph twin is not reversible: {resource}')
    return dict(contract, family=TWIN_FAMILY, storage_evidence={
        'glyph_resource': GLYPH_TWINS[resource], 'glyph_family': GLYPH_FAMILY,
        'glyph_format': 'rgba16 32x32', 'offset': list(TWIN_OFFSET),
        'agreement': {f'{dx},{dy}': f'{float(v):.4f}' for (dx, dy), v in sorted(agreement.items())},
        'agreement_by_glyph': {str(g): f'{float(v):.4f}' for g, v in sorted(across.items())},
        'rule': 'majority (> 1/2) of texels equal at the reviewed offset; unique maximum there over the window, and for the listed glyph over the four C glyphs',
        'review': TWIN_REVIEW[resource],
        'scope': 'complete-stored-source-image-only; no-recovered-consumer; ' + NO_ACTIVATION})


# -------------------------------------------------------- heading and split

def rgba32_columns(payload: bytes) -> tuple[bytes, bytes]:
    """First and last column (32 texels of 4 bytes) of a 32x32 RGBA32 tile, TMEM-corrected."""
    linear = texture_native.convert_row_layout(payload, t.ROW_LAYOUT_TMEM, 'rgba32', 32, 32)
    rows = [linear[y * 128:(y + 1) * 128] for y in range(32)]
    return b''.join(r[:4] for r in rows), b''.join(r[124:] for r in rows)


def heading_seams(ids, payloads) -> list[int]:
    """Adjacent tiles must repeat the edge column: last column of tile k equals
    the first column of tile k+1 in all 32 rows. Returns opaque edge texels per seam."""
    if len(ids) < 2 or any(len(payloads[r]) != 4096 for r in ids):
        raise ValueError(f'heading needs at least two RGBA32 32x32 tiles: {ids}')
    opaque = []
    for left, right in zip(ids, ids[1:]):
        _, last = rgba32_columns(payloads[left])
        first, _ = rgba32_columns(payloads[right])
        if last != first:
            raise ValueError(f'heading tiles {left}|{right} do not share their edge column')
        opaque.append(sum(1 for i in range(3, 128, 4) if last[i]))
        if not opaque[-1]:
            # Two transparent edges match trivially; a seam must carry artwork.
            raise ValueError(f'heading tiles {left}|{right} share only a transparent edge')
    return opaque


def heading_contract(resource: int, payload: bytes, name: str, title: str, ids, position: int) -> dict:
    if len(payload) != 32 * 32 * 4:
        raise ValueError(f'heading tile size changed: {resource}')
    contract = {'format': 'rgba32', 'width': 32, 'height': 32,
                'row_layout': t.ROW_LAYOUT_TMEM, 'source_origin': 'top-left'}
    if not reversible(contract, payload):
        raise ValueError(f'heading tile is not reversible: {resource}')
    return dict(contract, family=HEADING_FAMILY, storage_evidence={
        'artwork': name, 'title': title, 'tiles': list(ids), 'tile': position,
        'seam_rule': 'last column of each tile equals the first column of the next in all 32 rows',
        'class': 'hud_additional_artwork.MENU_ARTWORK three-tile RGBA32 headings',
        'scope': 'complete-stored-source-image-only; no-recovered-consumer; ' + NO_ACTIVATION})


def split_contract(resource: int, payload: bytes, record: dict, bank_ids) -> dict:
    if resource not in bank_ids:
        raise ValueError(f'bank-split image left the bank-1D list: {resource}')
    if (record['format'], record['size']) != (0, 2):
        raise ValueError('bank-split descriptor is no longer RGBA16')
    row_bytes = record['width'] * 2
    consumed = row_bytes * record['height'] * 2
    if len(payload) % row_bytes or len(payload) <= consumed:
        raise ValueError(f'bank-split image is not whole RGBA16 rows past the consumer: {resource}')
    contract = {'format': 'rgba16', 'width': record['width'], 'height': len(payload) // row_bytes,
                'row_layout': t.ROW_LAYOUT_TMEM, 'source_origin': 'top-left'}
    if not reversible(contract, payload):
        raise ValueError(f'bank-split image is not reversible: {resource}')
    return dict(contract, family=SPLIT_FAMILY, storage_evidence={
        'descriptor': record['address'], 'bank': grids.BANK_INDEX, 'bank_sha1': grids.BANK_SHA1,
        'slots': [i for i, value in enumerate(bank_ids) if value == resource],
        'consumer_rows': record['height'] * 2, 'consumer_bytes': consumed,
        'unconsumed_rows': len(payload) // row_bytes - record['height'] * 2,
        'review': SPLIT_IMAGES[resource],
        'scope': 'consumer-proven format and width; complete image beyond the consumed rows; '
                 + NO_ACTIVATION})


# ---------------------------------------------------------------------- load

def load(root, rom, entries, excluded_ids=()) -> dict[int, dict]:
    path = root / 'roms/baserom.us.z64'
    digest = hashlib.sha1(rom).hexdigest()
    _, layout = h.resolve_rom('us', path)
    if digest not in layout['normalized_sha1']:
        raise ValueError('referenced source image reference ROM changed')
    game = h.parse_game_archive(rom[layout['game_start']:layout['game_end']])
    indexed.verified_resolver(game.code, layout['game_vram'])
    payloads, excluded, result = {e.index: e.data for e in entries}, set(excluded_ids), {}
    missing = table_ids() - set(payloads)
    if missing:
        raise ValueError(f'referenced source image is missing: {sorted(missing)}')

    def wanted(resource):
        return resource not in excluded  # A consumer-derived contract takes precedence.

    entries_needed = ({row[0] for _, rows in DESCRIPTOR_IMAGES.values() for row in rows}
                      | {entry for _, rows in DECLARED_ONLY.values() for entry, _ in rows})
    found, tables = character_models(path, digest, entries_needed)
    defaults = models.load_character_defaults('us', path, digest)
    scope = ('complete-stored-image-declared-by-character-descriptor; '
             'no-stored-selector-located; ' + NO_ACTIVATION)
    for resource, ((width, height), rows) in sorted(DESCRIPTOR_IMAGES.items()):
        if not wanted(resource):
            continue
        guards = ci8_guards(resource, payloads[resource], width, height)
        guards['storage_evidence']['scope'] = scope
        proofs = descriptor_consumers(resource, width, height, rows, found, tables, defaults, payloads)
        result[resource] = dict(guards, family=DESCRIPTOR_FAMILY, consumer={
            'kind': 'descriptor-with-complete-same-model-material', 'materials': proofs,
            'scope': scope})
    for resource, ((width, height), rows) in sorted(DECLARED_ONLY.items()):
        if not wanted(resource):
            continue
        for entry, index in rows:
            declared(found[entry][2], index, resource, width, height)
        if resource in PADDED_IMAGES:
            contract = padded_contract(resource, payloads[resource], PADDED_IMAGES[resource])
        else:
            contract = ci8_guards(resource, payloads[resource], width, height)
            contract['storage_evidence']['review'] = REVIEW[resource]
        contract['storage_evidence']['scope'] = scope
        result[resource] = dict(contract, family=DESCRIPTOR_FAMILY, consumer={
            'kind': 'descriptor-only', 'descriptors': [
                {'model': [1, entry, 0], 'descriptor_index': index, 'width': width, 'height': height,
                 'model_sha1': hashlib.sha1(found[entry][0].data).hexdigest()} for entry, index in rows],
            'scope': scope})
    for resource, (width, height) in sorted(SOURCE_IMAGES.items()):
        if wanted(resource):
            contract = ci8_guards(resource, payloads[resource], width, height)
            contract['storage_evidence']['review'] = REVIEW[resource]
            result[resource] = contract
    for resource, visible in sorted(PADDED_IMAGES.items()):
        if wanted(resource) and resource not in DECLARED_ONLY:
            result[resource] = padded_contract(resource, payloads[resource], visible)

    _, _, checked, bundles, _ = models.load_model_bundles('us', path, 1)
    if checked != digest:
        raise ValueError('referenced source image model bank changed')
    runs = []
    for bundle in bundles:
        for segment in bundle.segments:
            if segment.data:
                geometry, _ = models.parse_character_model_geometry(segment.data)
                runs.append((bundle.index, segment, geometry))
    for resource, name in sorted(MIP_CHAINS.items()):
        if wanted(resource):
            proofs = chain_consumers(resource, layout_of(name), runs)
            result[resource] = chain_contract(resource, payloads[resource], name, proofs)

    glyph_contracts = glyphs.load(root, rom, entries, ())
    for resource, glyph in sorted(GLYPH_TWINS.items()):
        if wanted(resource):
            result[resource] = twin_contract(resource, payloads[resource], glyph_contracts.get(glyph),
                                             payloads[glyph], {g: payloads[g] for g in C_GLYPHS})
    for name, title, ids in HEADINGS:
        heading_seams(ids, payloads)
        for position, resource in enumerate(ids):
            if wanted(resource):
                result[resource] = heading_contract(resource, payloads[resource], name, title, ids, position)

    bank = rzip_archive.parse_asset_banks(rom, layout['asset_table'])[grids.BANK_INDEX]
    records, bank_ids = grids.verified_descriptors(game.code, layout['game_vram'], game.data,
                                                   layout['game_data_vram'], rom[bank.start:bank.end])
    for resource in sorted(SPLIT_IMAGES):
        if wanted(resource):
            result[resource] = split_contract(resource, payloads[resource],
                                              records[grids.BANK_DESCRIPTOR], bank_ids)
    return result
