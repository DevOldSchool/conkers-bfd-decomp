"""Editable PNG bundles for the unreferenced proven-twin textures.

The bundle is the texture family's own: ``manifest.json`` plus one PNG per
resource, written and packed by ``texture_build``.  This module only selects
the records of ``texture_unreferenced`` so that they can be prepared, edited
and rebuilt without first joining ``config/profiles/us/assets/flat.yaml``.
After integration ``texture_build`` reaches the same bundles through
``texture_catalog.load_extended``.
"""
from __future__ import annotations

import hashlib
from pathlib import Path

try:
    from scripts import (texture_assets, texture_build, texture_catalog,
                         texture_unreferenced as unreferenced)
except ModuleNotFoundError:
    import texture_assets
    import texture_build
    import texture_catalog
    import texture_unreferenced as unreferenced

DIRECTORY = Path('texture-unreferenced')
# Every admitted stream is zlib level 9 raw DEFLATE (texture_build.ENCODERS['zlib']).
ENCODER = 'zlib'


def classified_contracts(root: Path, rom: bytes, entries) -> dict[int, dict | None]:
    """Runtime resource ID -> contract for every texture classified by another family.

    This is the mapping ``texture_catalog.load_extended`` hands to
    ``texture_unreferenced.load`` after integration: the contracts of the
    extended catalog, and ``None`` for the 64x64 CI4 family that is classified
    outside it.
    """
    _, _, _, _, squares = texture_assets.load_profile_textures('us', root / 'roms/baserom.us.z64')
    by_index = {texture.flat_index: texture for texture in squares}
    classified = {entry.index: None for ordinal, entry in enumerate(entries) if ordinal in by_index}
    extended = texture_catalog.load_extended(root, rom, excluded_indices=by_index)
    classified.update((source['runtime_resource_id'], source) for _, source in extended.values()
                      if source.get('family') != unreferenced.FAMILY)
    return classified


def selected(root: Path, rom: bytes, classified=None) -> list[tuple[dict, bytes]]:
    """(manifest, original payload) for every admitted record, in ROM order."""
    layout, entries, _ = texture_catalog.runtime_context(root / 'roms/baserom.us.z64', rom)
    if classified is None:
        classified = classified_contracts(root, rom, entries)
    ordinals = {entry.index: ordinal for ordinal, entry in enumerate(entries)}
    by_id = {entry.index: entry for entry in entries}
    digest = hashlib.sha1(rom).hexdigest()
    contracts = unreferenced.load(root, rom, entries, classified)
    result = []
    for resource in sorted(contracts):
        entry = by_id[resource]
        texture = texture_assets.TextureAsset(
            ordinals[resource], layout['flat_assets_start'] + entry.start,
            layout['flat_assets_start'] + entry.end, entry.data)
        source = {'identity': 'runtime-resource', 'runtime_resource_id': resource,
                  **contracts[resource]}
        result.append((texture_build.describe_texture(
            rom, texture, encoder=dict(texture_build.ENCODERS[ENCODER]), rom_sha1=digest,
            contract=source), entry.data))
    return result


def input_directory(base: Path, expected: dict) -> Path:
    return base / DIRECTORY / 'runtime' / f"{expected['flat_index']:04d}"


def ensure_inputs(directory: Path, expected: dict, payload: bytes) -> None:
    """Write the PNG and manifest once; never overwrite an edited bundle."""
    if not (directory / 'manifest.json').is_file():
        texture_build.initialize_inputs(directory, expected, payload)


def pack(directory: Path, expected: dict) -> bytes:
    """Decode the current PNG and compress it afresh; the original stream is never read."""
    packed, _ = texture_build.packed_texture(directory, expected)
    return packed
