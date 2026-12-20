"""Scene cylinder-table terminators derived from the preserved scene sources.

The family owns no source file. It regenerates the count and identifier of each
cylinder-table terminator from the typed inputs that already describe the same
tables: ``scene-directories/directories.json`` (where child 9 of each scene is)
and ``scene-cylinders/cylinders.json`` (how many live groups precede the
terminator). It reads no other scene child and constrains no other storage.
"""
from __future__ import annotations

import hashlib
import json
from pathlib import Path

try:
    from scripts import scene_layout_codec as codec, scene_structure_codec as structures
    from scripts.model_character_alpha import checked_spans
except ModuleNotFoundError:
    import scene_layout_codec as codec, scene_structure_codec as structures
    from model_character_alpha import checked_spans

FAMILIES = ('cylinder-terminators',)
FORMATS = {'cylinder-terminators': codec.TERMINATOR_FORMAT}
SOURCES = {'directories': Path('scene-directories/directories.json'),
           'cylinders': Path('scene-cylinders/cylinders.json')}
CYLINDER_CHILD = 9
CYLINDER_SIZE = 10  # five halfwords per cylinder (func_15055E50 advances by ten)
CODE_SPANS = (
    (0x150163D0, 304, '5d42be01ef96501de4cbd04700429767b3cc0aa9'),
    (0x15055E50, 768, 'f534477307c96c3a7024254c3b6b6a410972d6ae'),
)


def verify_consumers(code, base):
    return checked_spans(code, base, CODE_SPANS)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def check_family(family):
    if family not in FAMILIES:
        raise ValueError('unsupported scene layout family')
    return family


def cylinder_tables(directories, parent):
    """Bank-relative {scene: (offset, size)} of every stored child 9 in the typed directory tree."""
    if (type(directories) is not dict or set(directories) != {'format', 'outer', 'scenes'}
            or directories['format'] != structures.TREE_FORMAT or type(directories['scenes']) is not list):
        raise ValueError('invalid scene directory tree')
    # Reuses the directory encoder's own extent, order and alignment checks.
    structures.encode_tree(directories, parent['rom_start'], parent['rom_end'])
    outer = directories['outer']['entries']
    tables = {}
    for scene in directories['scenes']:
        entries = scene['directory']['entries']
        if len(entries) > CYLINDER_CHILD and entries[CYLINDER_CHILD]['stored_size']:
            entry = entries[CYLINDER_CHILD]
            tables[scene['index']] = (outer[scene['index']]['relative_offset'] + entry['relative_offset'],
                                      entry['stored_size'])
    return tables


def encode(sources, parent, family):
    """Bank-relative terminator spans regenerated only from typed scene sources."""
    check_family(family)
    if type(sources) is not dict or not set(SOURCES) <= set(sources):
        raise ValueError('missing scene layout source')
    size = parent['rom_end'] - parent['rom_start']
    tables = cylinder_tables(sources['directories'], parent)
    source = sources['cylinders']
    if (type(source) is not dict or set(source) != {'format', 'entries'}
            or source['format'] != structures.CYLINDER_FORMAT or type(source['entries']) is not list
            or [entry.get('scene') if type(entry) is dict else None for entry in source['entries']] != sorted(tables)):
        raise ValueError('scene cylinder owners differ from the directory tree')
    spans = []
    for entry in source['entries']:
        offset, extent = tables[entry['scene']]
        if set(entry) != {'scene', 'offset', 'groups'} or entry['offset'] != offset:
            raise ValueError('scene cylinder table moved from its directory entry')
        # The cylinder encoder validates the groups and yields the table and record extents.
        owned = structures.encode_cylinders({'format': structures.CYLINDER_FORMAT, 'groups': entry['groups']})
        groups = entry['groups']
        table = (len(groups) + 1) * codec.RECORD.size
        if table + sum(len(group['cylinders']) for group in groups) * CYLINDER_SIZE != extent:
            raise ValueError('scene cylinder table differs from its directory extent')
        fresh = codec.encode_terminator(len(groups))
        if any(a < b + len(theirs) and b < a + len(ours) for a, ours in fresh for b, theirs in owned):
            raise ValueError('cylinder terminator overlaps the cylinder records')
        spans.extend((offset + a, data) for a, data in fresh)
    if any(a < 0 or a + len(data) > size for a, data in spans) or any(
            a + len(data) > b for (a, data), (b, _) in zip(spans, spans[1:])):
        raise ValueError('scene layout spans are unordered or exceed the bank')
    return spans


def recovered(backing, parent):
    """Typed sources decoded from reviewed storage, in the shapes the scene builders publish."""
    if (parent.get('bank') != 12 or len(backing) != parent['rom_end'] - parent['rom_start']
            or sha(backing) != parent['original_sha256']):
        raise ValueError('scene layout backing differs from reviewed bank')
    tree = structures.decode_tree(backing, parent['rom_start'])
    sources = {'directories': tree, 'cylinders': {'format': structures.CYLINDER_FORMAT, 'entries': []}}
    for scene, (offset, extent) in sorted(cylinder_tables(tree, parent).items()):
        data = backing[offset:offset + extent]
        groups = structures.decode_cylinders(data)['groups']
        if codec.decode_terminator(data)['groups'] != len(groups):
            raise ValueError('cylinder terminator differs from the decoded groups')
        sources['cylinders']['entries'].append({'scene': scene, 'offset': offset, 'groups': groups})
    return sources


def reviewed(backing, parent, family):
    check_family(family)
    sources = recovered(backing, parent)
    spans = encode(sources, parent, family)
    if any(backing[a:a + len(data)] != data for a, data in spans):
        raise ValueError('scene layout does not reproduce original storage')
    manifest = {'schema_version': 1, 'format': FORMATS[family], 'family': family,
                'rom_start': parent['rom_start'], 'rom_end': parent['rom_end'],
                'ranges': [[a, a + len(data)] for a, data in spans],
                'sha256': sha(b''.join(data for _, data in spans)),
                'consumers': [{'start': a, 'size': n, 'sha1': h} for a, n, h in CODE_SPANS]}
    return manifest, sources


def ensure_inputs(directory, parent, backing, family):
    """The family is derived: it reviews the bank and publishes nothing."""
    reviewed(backing, parent, family)


def input_hashes(directory, parent, backing, family):
    reviewed(backing, parent, family)
    return {path.as_posix(): sha((directory / path).read_bytes()) for path in SOURCES.values()}


def read_sources(directory, family):
    check_family(family)
    return {name: json.loads((directory / path).read_text()) for name, path in SOURCES.items()}


def encoded(directory, parent, backing, family):
    manifest, _ = reviewed(backing, parent, family)
    spans = encode(read_sources(directory, family), parent, family)
    if ([[a, a + len(data)] for a, data in spans] != manifest['ranges']
            or sha(b''.join(data for _, data in spans)) != manifest['sha256']):
        raise ValueError('scene layout no longer reproduces reviewed storage')
    return spans
