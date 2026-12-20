"""Editable PNG bundles for the tiled-view edge tiles and their fresh RZIP parts.

Bundles use the texture family's own layout (`runtime/<ordinal>/manifest.json`
plus one indexed PNG) and the manifest `texture_build.describe_texture` writes,
so the same directories serve `texture_build.packed_texture` once its
`source_png` accepts a top-left CI8 source.
"""
from __future__ import annotations

import hashlib
import json
from pathlib import Path

try:
    from scripts import asset_inputs, rzip_pack, texture_assets as t
    from scripts import texture_build, texture_catalog, texture_tiled_edges as edges
except ModuleNotFoundError:
    import asset_inputs
    import rzip_pack
    import texture_assets as t
    import texture_build
    import texture_catalog
    import texture_tiled_edges as edges

ENCODER = texture_build.ENCODERS['zlib']


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def reviewed(root: Path, rom: bytes) -> list[tuple[dict, t.TextureAsset]]:
    """Reviewed manifests in ROM order, with physical ordinals as part names."""
    layout, entries, _ = texture_catalog.runtime_context(root / 'roms/baserom.us.z64', rom)
    contracts = edges.load(root, rom, entries)
    digest = hashlib.sha1(rom).hexdigest()
    selected = []
    for ordinal, entry in enumerate(entries):
        if entry.index not in contracts:
            continue
        texture = t.TextureAsset(ordinal, layout['flat_assets_start'] + entry.start,
                                 layout['flat_assets_start'] + entry.end, entry.data)
        contract = {'identity': 'runtime-resource', 'runtime_resource_id': entry.index,
                    **contracts[entry.index]}
        selected.append((texture_build.describe_texture(
            rom, texture, encoder=ENCODER, rom_sha1=digest, contract=contract), texture))
    if len(selected) != len(edges.BLOCKS) * edges.TILES:
        raise ValueError('tiled edge selection differs from the reviewed blocks')
    return selected


def input_directory(expected: dict) -> Path:
    return texture_build.input_directory(expected['flat_index'], expected)


def checked_contract(expected: dict) -> dict:
    contract = expected.get('source_contract')
    if (type(contract) is not dict or contract.get('family') != edges.FAMILY
            or (contract.get('format'), contract.get('width'), contract.get('height'),
                contract.get('source_origin'), contract.get('row_layout'))
            != ('ci8', edges.WIDTH, edges.HEIGHT, edges.SOURCE_ORIGIN, t.ROW_LAYOUT_TMEM)
            or expected.get('row_layout') != t.ROW_LAYOUT_TMEM
            or expected.get('decoded_size') != edges.PAYLOAD_SIZE
            or expected.get('encoder') != ENCODER
            or expected.get('file') != f"{expected.get('flat_index'):04d}.ci8.png"):
        raise ValueError('tiled edge manifest differs from the reviewed source contract')
    return contract


def ensure_inputs(directory: Path, expected: dict, payload: bytes) -> None:
    checked_contract(expected)
    if sha256(payload) != expected['original_decoded_sha256']:
        raise ValueError('tiled edge payload differs from the reviewed ROM tile')
    edges.decode(payload)
    if not directory.exists():
        texture_build.publish_inputs(directory, {
            'manifest.json': (json.dumps(expected, indent=2) + '\n').encode(),
            expected['file']: edges.encode_png(payload, expected['row_layout'])})


def input_hashes(directory: Path, expected: dict) -> dict[str, str]:
    checked_contract(expected)
    return asset_inputs.manifest_hashes(
        directory, expected, ('manifest.json', expected['file']), 'tiled edge')


def source_payload(directory: Path, expected: dict) -> bytes:
    """Decode the editable PNG; no ROM byte or stored stream enters this path."""
    contract = checked_contract(expected)
    payload = edges.decode_png((directory / expected['file']).read_bytes(),
                               expected['row_layout'], contract['width'], contract['height'])
    edges.decode(payload)
    return payload


def encoded(directory: Path, expected: dict) -> tuple[int, bytes]:
    before = input_hashes(directory, expected)
    payload = source_payload(directory, expected)
    if (len(payload) != expected['decoded_size']
            or sha256(payload) != expected['original_decoded_sha256']):
        raise ValueError('tiled edge PNG no longer reconstructs the original payload')
    packed = rzip_pack.encode_rzip_chunk(payload)
    if (len(packed) != expected['rom_end'] - expected['rom_start']
            or sha256(packed) != expected['original_stored_sha256']):
        raise ValueError('tiled edge encoder output differs from the original RZIP bytes')
    if before != input_hashes(directory, expected):
        raise ValueError('tiled edge inputs changed during packing')
    return expected['rom_start'], packed
