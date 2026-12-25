"""Resolve texture consumers using runtime IDs, retaining physical storage names."""
from __future__ import annotations

import hashlib
import struct
from pathlib import Path

try:
    from scripts import (texture_assets as t, texture_ci8, texture_rgba16,
                         texture_native, hud_assets as h, hud_additional_artwork as artwork,
                         texture_model_catalog, texture_cpu_descriptors, texture_cpu_effects,
                         texture_cpu_grids, texture_cpu_particles, texture_cpu_literals,
                         texture_cpu_tables, texture_cpu_strips, texture_object_light,
                         texture_cpu_glyphs,
                         texture_ci8_sources, texture_tiled_edges,
                         texture_unreferenced_grids, texture_mip_chain,
                         texture_indexed_sources, texture_ci8_factored,
                         texture_unreferenced, texture_referenced_sources,
                         texture_authored_chains,
                         texture_structured_sources, texture_tmem_structure,
                         texture_row_pitch, texture_pinned_sources, texture_pinned_storage)
except ModuleNotFoundError:
    import texture_assets as t
    import texture_ci8
    import texture_rgba16
    import texture_native
    import hud_assets as h
    import hud_additional_artwork as artwork
    import texture_model_catalog
    import texture_cpu_descriptors
    import texture_cpu_effects
    import texture_cpu_grids
    import texture_cpu_particles
    import texture_cpu_literals
    import texture_cpu_tables
    import texture_cpu_strips
    import texture_object_light
    import texture_cpu_glyphs
    import texture_ci8_sources
    import texture_tiled_edges
    import texture_unreferenced_grids
    import texture_mip_chain
    import texture_indexed_sources
    import texture_ci8_factored
    import texture_unreferenced
    import texture_referenced_sources
    import texture_authored_chains
    import texture_structured_sources
    import texture_tmem_structure
    import texture_row_pitch
    import texture_pinned_sources
    import texture_pinned_storage


def runtime_context(path: Path, rom: bytes):
    """The size table includes empty slots; a stream ordinal is not a resource ID."""
    _, layout = h.resolve_rom('us', path)
    if hashlib.sha1(rom).hexdigest() not in layout['normalized_sha1']:
        raise ValueError('texture catalog reference ROM changed')
    game = h.parse_game_archive(rom[layout['game_start']:layout['game_end']])
    family = h.parse_hud_assets(game.code, game.data,
                               layout['game_vram'], layout['game_data_vram'])
    size_bytes = h.data_slice(game.data, layout['game_data_vram'],
                             h.RUNTIME_FLAT_SIZE_TABLE,
                             h.RUNTIME_FLAT_SIZE_TABLE + h.RUNTIME_FLAT_ASSET_COUNT * 2)
    sizes = struct.unpack(f'>{h.RUNTIME_FLAT_ASSET_COUNT}H', size_bytes)
    if [i for i, size in enumerate(sizes) if not size] != h.RUNTIME_FLAT_IDENTITY['empty_runtime_slots']:
        raise ValueError('US runtime flat asset empty slots changed')
    entries = tuple(h.iter_indexed_flat_rzip_entries(
        rom[layout['flat_assets_start']:layout['flat_assets_end']], sizes))
    return layout, entries, family


def load_extended(root: Path, rom: bytes, *, excluded_indices=()) -> dict[int, tuple[t.TextureAsset, dict]]:
    """Only full-payload, reviewed contracts qualify; duplicate consumers count once."""
    path = root / 'roms/baserom.us.z64'
    digest = hashlib.sha1(rom).hexdigest()
    layout, entries, hud = runtime_context(path, rom)
    by_id = {entry.index: entry for entry in entries}
    ordinals = {entry.index: i for i, entry in enumerate(entries)}
    result = {}

    def add(resource, family, fmt, width, height, row, origin='bottom-left'):
        entry = by_id[resource]
        index = ordinals[resource]
        texture = t.TextureAsset(index, layout['flat_assets_start'] + entry.start,
                                 layout['flat_assets_start'] + entry.end, entry.data)
        contract = {'identity': 'runtime-resource', 'runtime_resource_id': resource,
                    'family': family, 'format': fmt, 'width': width,
                    'height': height, 'row_layout': row, 'source_origin': origin}
        # Multiple consumers can view the same full payload in different shapes.
        # The first reviewed contract wins; the physical range is credited once.
        result.setdefault(index, (texture, contract))

    for family, module, fmt in (
            ('ci8-proven', texture_ci8, 'ci8'),
            ('rgba16-proven', texture_rgba16, 'rgba16'),
            ('native-proven', texture_native, None)):
        manifest, payloads = module.survey('us', path, flat_entries=entries)
        if manifest['normalized_sha1'] != digest:
            raise ValueError('texture catalog reference ROM changed')
        for record in manifest['textures']:
            resource = record['flat_index']
            entry = by_id[resource]
            if (payloads[resource] != entry.data
                    or int(record['rom_start'], 16) != layout['flat_assets_start'] + entry.start
                    or int(record['rom_end'], 16) != layout['flat_assets_start'] + entry.end):
                raise ValueError(f'conflicting texture payload contracts: {resource}')
            add(resource, family, fmt or record['format'], record['width'],
                record['height'], record['row_layout'])

    survey = t.survey_rectangular_textures('us', path, flat_entries=entries)
    if survey['normalized_sha1'] != digest:
        raise ValueError('texture catalog reference ROM changed')
    for record in survey['proven_textures']:
        resource = record['flat_index']
        add(resource, '1056-proven', 'ci4', record['width'], record['height'],
            t.row_layout_for_flat_index(resource))

    tiled_ids = set(range(t.TILED_OVERRIDE_FIRST_INDEX,
                         t.TILED_OVERRIDE_FIRST_INDEX + t.TILED_OVERRIDE_ENTRY_COUNT))
    for group in survey['runtime_tiled_ci4_contract']['groups']:
        for view in group['views']:
            tiled_ids.update(range(view['first_flat_index'], view['last_flat_index'] + 1))
    # Use actual runtime ranges, never the old preview-only neighboring streams.
    formats = {1056: ('ci4', 64, 32), 2560: ('ci8', 64, 32)}
    for resource in sorted(tiled_ids):
        try:
            fmt, width, height = formats[len(by_id[resource].data)]
        except KeyError as error:
            raise ValueError(f'unsupported proven tiled texture storage: {resource}') from error
        add(resource, 'tiled-views', fmt, width, height,
            t.row_layout_for_flat_index(resource))

    dimensions = h.resource_preview_dimensions(hud.sprites)
    for resource in h.reachable_flat_indices(hud.sprites):
        width, height = dimensions[resource]
        payload = by_id[resource].data
        preview = h.resource_preview_image(resource, payload, width, height)
        if (preview is None or preview.bytes_used != len(payload)
                or preview.texture_format not in ('rgba32', 'ia4', 'ia8', 'ia16', 'i4', 'i8')):
            raise ValueError(f'HUD resource lacks a full native texture contract: {resource}')
        add(resource, 'hud-selector', preview.texture_format, preview.width,
            preview.height, preview.row_layout, 'top-left')

    for _, _, resources, width, height, fmt in artwork.ARTWORK:
        for resource in resources:
            if texture_native.packed_row_size(fmt, width) * height != len(by_id[resource].data):
                raise ValueError(f'HUD artwork size differs from reviewed contract: {resource}')
            add(resource, 'hud-additional-artwork', fmt, width, height,
                t.ROW_LAYOUT_TMEM, 'top-left')
    occupied = set(result) | set(excluded_indices)
    excluded_ids = {entry.index for index, entry in enumerate(entries) if index in occupied}
    for resource, contract in texture_model_catalog.load(root, rom, entries, excluded_ids).items():
        if resource in excluded_ids:
            raise ValueError('model catalog returned an already classified texture')
        add(resource, contract['family'], contract['format'], contract['width'],
            contract['height'], contract['row_layout'], contract['source_origin'])
        result[ordinals[resource]][1]['consumer'] = contract['consumer']
        if 'levels' in contract:
            result[ordinals[resource]][1].update(levels=contract['levels'],
                                                palette_size=contract['palette_size'])
            for key in ('zero_alignment', 'pixel_tlut_overlap_bytes', 'clamped_npot_dimensions', 'mixed_detail'):
                if key in contract:
                    result[ordinals[resource]][1][key] = contract[key]
    occupied = set(result) | set(excluded_indices)
    excluded_ids = {entry.index for index, entry in enumerate(entries) if index in occupied}
    for module in (texture_cpu_descriptors, texture_cpu_effects, texture_cpu_grids,
                   texture_cpu_particles, texture_cpu_literals, texture_cpu_tables,
                   texture_cpu_strips, texture_object_light, texture_cpu_glyphs,
                   texture_ci8_sources, texture_tiled_edges,
                   texture_unreferenced_grids, texture_mip_chain,
                   texture_indexed_sources, texture_ci8_factored,
                   texture_referenced_sources):
        # The consumer-less source-image contract stays last: any module that
        # proves a real consumer for the same resources takes precedence.
        for resource, contract in module.load(root, rom, entries, excluded_ids).items():
            if resource in excluded_ids:
                raise ValueError('late texture catalog module returned an already classified texture')
            entry = by_id[resource]
            index = ordinals[resource]
            texture = t.TextureAsset(index, layout['flat_assets_start'] + entry.start,
                                     layout['flat_assets_start'] + entry.end, entry.data)
            result[index] = (texture, {'identity': 'runtime-resource',
                                      'runtime_resource_id': resource, **contract})
            excluded_ids.add(resource)
    # Last: resources no consumer names whose bytes equal a classified twin.
    # The module needs the contracts, not only the IDs, to prove each record.
    classified = dict.fromkeys(excluded_ids)
    classified.update((contract['runtime_resource_id'], contract) for _, contract in result.values())
    # Authored chains need the contracts too: 1706 takes its geometry from a twin.
    for resource, contract in texture_authored_chains.load(root, rom, entries, classified).items():
        if resource in classified:
            raise ValueError('late texture catalog module returned an already classified texture')
        entry = by_id[resource]
        index = ordinals[resource]
        texture = t.TextureAsset(index, layout['flat_assets_start'] + entry.start,
                                 layout['flat_assets_start'] + entry.end, entry.data)
        result[index] = (texture, {'identity': 'runtime-resource',
                                  'runtime_resource_id': resource, **contract})
        excluded_ids.add(resource)
    classified.update((contract['runtime_resource_id'], contract) for _, contract in result.values())
    for resource, contract in texture_unreferenced.load(root, rom, entries, classified).items():
        entry = by_id[resource]
        index = ordinals[resource]
        texture = t.TextureAsset(index, layout['flat_assets_start'] + entry.start,
                                 layout['flat_assets_start'] + entry.end, entry.data)
        result[index] = (texture, {'identity': 'runtime-resource',
                                  'runtime_resource_id': resource, **contract})
    # Then: resources whose own bytes fix the format (storage property + image
    # review, RULING 1).  The label and domain-twin rows need the contracts.
    classified.update((contract['runtime_resource_id'], contract) for _, contract in result.values())
    for resource, contract in texture_structured_sources.load(root, rom, entries, classified).items():
        entry = by_id[resource]
        index = ordinals[resource]
        texture = t.TextureAsset(index, layout['flat_assets_start'] + entry.start,
                                 layout['flat_assets_start'] + entry.end, entry.data)
        result[index] = (texture, {'identity': 'runtime-resource',
                                  'runtime_resource_id': resource, **contract})
    # Very last: consumer-less RGBA images read from their own TMEM structure
    # plus image review (RULING 1). A record that any catalog above classifies
    # makes the module raise; it never takes precedence.
    classified_ids = set(excluded_ids) | {contract['runtime_resource_id'] for _, contract in result.values()}
    for resource, contract in texture_tmem_structure.load(root, rom, entries, classified_ids).items():
        entry = by_id[resource]
        index = ordinals[resource]
        texture = t.TextureAsset(index, layout['flat_assets_start'] + entry.start,
                                 layout['flat_assets_start'] + entry.end, entry.data)
        result[index] = (texture, {'identity': 'runtime-resource',
                                  'runtime_resource_id': resource, **contract})
    # Consumer-less images whose stored odd-row exchange measures the row pitch.
    classified_ids.update(contract['runtime_resource_id'] for _, contract in result.values())
    for resource, contract in texture_row_pitch.load(root, rom, entries, classified_ids).items():
        entry = by_id[resource]
        index = ordinals[resource]
        texture = t.TextureAsset(index, layout['flat_assets_start'] + entry.start,
                                 layout['flat_assets_start'] + entry.end, entry.data)
        result[index] = (texture, {'identity': 'runtime-resource',
                                  'runtime_resource_id': resource, **contract})
    # Rows of the rulings of 2026-12-24 and 2026-12-25, each on its own named
    # basis because a check of the families above refuses or cannot judge it.
    classified = dict.fromkeys(classified_ids)
    classified.update((contract['runtime_resource_id'], contract) for _, contract in result.values())
    pinned = texture_pinned_sources.load(root, rom, entries, classified)
    classified.update(pinned)
    # Forms that are no single picture, by the ruling of 2026-12-25.
    pinned.update(texture_pinned_storage.load(root, rom, entries, classified))
    for resource, contract in pinned.items():
        entry = by_id[resource]
        index = ordinals[resource]
        texture = t.TextureAsset(index, layout['flat_assets_start'] + entry.start,
                                 layout['flat_assets_start'] + entry.end, entry.data)
        result[index] = (texture, {'identity': 'runtime-resource',
                                  'runtime_resource_id': resource, **contract})
    return result
