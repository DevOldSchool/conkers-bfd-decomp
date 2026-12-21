"""Flat textures that no recovered consumer names but whose bytes a consumer proves.

IDs are runtime compressed-size-table IDs.  No display list, descriptor, table
word or code immediate recovered so far names the resources below, so nothing
here claims a consumer, a runtime placement or a rendered appearance for them.

A record is admitted only as a *proven twin*: its decoded payload is
byte-identical to another flat resource (the twin) that a consumer-backed
catalog has already classified.  The same bytes loaded by the same
LoadBlock path have one meaning, so the record repeats the twin's format,
width, height, row layout and source origin.  The catalog passes the contracts
it has classified so far; a record is an error, never a reinterpretation,
unless

* its payload has the pinned SHA-1 and the size of its contract,
* the record's own ID has no consumer contract,
* the twin holds a single-image consumer contract equal to the record's, and
* the twin's payload equals the record's payload.
"""
from __future__ import annotations

import hashlib
from collections.abc import Mapping
from pathlib import Path

try:
    from scripts import (hud_assets as h, texture_assets as t,
                         texture_cpu_descriptors as cpu)
except ModuleNotFoundError:
    import hud_assets as h
    import texture_assets as t
    import texture_cpu_descriptors as cpu


FAMILY = 'unreferenced-source-image'
EVIDENCE = 'proven-twin'
SCOPE = 'payload-identical-to-consumer-proven-twin-no-consumer-no-runtime-placement-claim'
# The twin's contract must equal the record in every one of these fields.
CONTRACT_FIELDS = ('format', 'width', 'height', 'row_layout', 'source_origin')
# Palette-less single-image texel sizes (lib/libultrare/include/PR/gbi.h).
FORMAT_BITS = {'rgba32': 32, 'rgba16': 16, 'ia16': 16, 'ia8': 8, 'i8': 8, 'ia4': 4, 'i4': 4}
# resource, format, width, height, source origin, twin resource,
# SHA-1 of the decoded payload (shared with the twin)
RECORDS = (
    (706, 'rgba16', 32, 64, 'bottom-left', 364, '80642e5a817e04c5c08a8b250c81a9bf23958bfa'),
    (707, 'rgba16', 32, 64, 'bottom-left', 364, '80642e5a817e04c5c08a8b250c81a9bf23958bfa'),
    (708, 'rgba16', 32, 64, 'bottom-left', 364, '80642e5a817e04c5c08a8b250c81a9bf23958bfa'),
    (709, 'rgba16', 32, 64, 'bottom-left', 364, '80642e5a817e04c5c08a8b250c81a9bf23958bfa'),
    (1026, 'rgba32', 16, 64, 'bottom-left', 1027, 'a72a5f25da14a7aeea0c09afa5a2024aeeb1983a'),
    (3203, 'rgba32', 32, 32, 'bottom-left', 3202, '8600e807ca0db54af697bf5b59887029ad30e780'),
    (4019, 'ia8', 64, 64, 'bottom-left', 1209, '7c41187f03bc1f32f49faf4e8fa86b0fb40b84fc'),
    (4020, 'ia8', 64, 64, 'bottom-left', 1210, '7f31c360d3c3c812f85682bb6fd9ddd06b3d9479'),
    (4034, 'rgba32', 32, 32, 'bottom-left', 4032, 'd8aaf10b12e6e43ad3869b901c7fc360362186d8'),
    (4372, 'rgba32', 32, 32, 'bottom-left', 4373, 'c84861588260cd757142b5ea11006fcfd9f6d764'),
)
RESOURCE_IDS = tuple(record[0] for record in RECORDS)


def packed_size(texture_format: str, width: int, height: int) -> int:
    bits = FORMAT_BITS.get(texture_format)
    if bits is None:
        raise ValueError(f'unsupported unreferenced texture format: {texture_format}')
    if width <= 0 or height <= 0 or width * bits % 64:
        raise ValueError('texture row does not fill whole TMEM words')
    return width * bits // 8 * height


def validate_records(records=None) -> None:
    """Table invariants that need no ROM."""
    records = RECORDS if records is None else records
    resources = [record[0] for record in records]
    if resources != sorted(set(resources)):
        raise ValueError('unreferenced texture records must be unique and ordered')
    for resource, fmt, width, height, origin, twin, digest in records:
        if (type(resource) is not int or origin not in ('top-left', 'bottom-left')
                or type(digest) is not str or len(digest) != 40
                or any(c not in '0123456789abcdef' for c in digest)
                or packed_size(fmt, width, height) <= 0):
            raise ValueError(f'invalid unreferenced texture record: {resource}')
        if type(twin) is not int or twin in resources:
            raise ValueError(f'twin of {resource} must be a consumer-proven resource')


def contract(record) -> dict:
    _, fmt, width, height, origin, _, _ = record
    return {'format': fmt, 'width': width, 'height': height,
            'row_layout': t.ROW_LAYOUT_TMEM, 'source_origin': origin}


def checked_payload(record, payloads: Mapping[int, bytes]) -> bytes:
    resource, fmt, width, height, _, _, digest = record
    if resource not in payloads:
        raise ValueError(f'unreferenced texture {resource} is missing from the flat archive')
    payload = payloads[resource]
    if hashlib.sha1(payload).hexdigest() != digest:
        raise ValueError(f'unreferenced texture {resource} differs from its reviewed payload')
    if len(payload) != packed_size(fmt, width, height):
        raise ValueError(f'unreferenced texture {resource} size differs from its reviewed contract')
    return payload


def twin_evidence(record, payloads: Mapping[int, bytes],
                  classified: Mapping[int, dict | None]) -> dict:
    """Prove one record against the contracts classified so far, or raise."""
    resource, _, _, _, _, twin, digest = record
    payload = checked_payload(record, payloads)
    if resource in classified:
        raise ValueError(f'unreferenced texture {resource} already has a consumer contract; '
                         'remove its record')
    other = classified.get(twin)
    if not isinstance(other, Mapping):
        raise ValueError(f'unreferenced texture {resource}: twin {twin} has no consumer contract')
    if other.get('family') == FAMILY or other.get('consumer') is None:
        raise ValueError(f'unreferenced texture {resource}: twin {twin} is not consumer-backed')
    if payloads.get(twin) != payload:
        raise ValueError(f'unreferenced texture {resource} no longer equals proven resource {twin}')
    source = contract(record)
    different = [field for field in CONTRACT_FIELDS if other.get(field) != source[field]]
    if different or 'levels' in other:
        raise ValueError(f'unreferenced texture {resource}: contract differs from twin {twin} '
                         f"({', '.join(different) or 'layered twin'})")
    return {'kind': EVIDENCE, 'twin_resource': twin, 'twin_family': other['family'],
            'payload_sha1': digest, 'scope': SCOPE}


def load(root: Path, rom: bytes, entries, classified) -> dict[int, dict]:
    """Contracts for the catalog.

    ``classified`` maps every already classified runtime resource ID to its
    contract (``None`` for IDs classified outside the extended catalog).  It
    must be a mapping: a bare ID set cannot prove a twin's contract.
    """
    if not isinstance(classified, Mapping):
        raise ValueError('unreferenced textures need the classified contracts, not only their IDs')
    _, layout = h.resolve_rom('us', root / 'roms/baserom.us.z64')
    if hashlib.sha1(rom).hexdigest() not in layout['normalized_sha1']:
        raise ValueError('unreferenced texture reference ROM changed')
    validate_records()
    payloads, result = {entry.index: entry.data for entry in entries}, {}
    for record in RECORDS:
        evidence = twin_evidence(record, payloads, classified)
        source = contract(record)
        if not cpu.reversible(source, payloads[record[0]]):
            raise ValueError(f'unreferenced texture {record[0]} has no exact PNG inverse')
        result[record[0]] = dict(source, family=FAMILY, consumer=None, evidence=evidence)
    return result
