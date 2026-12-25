"""Scene layout families derived from the preserved scene sources.

No family owns a source file. ``cylinder-terminators`` regenerates the count
and identifier of each cylinder-table terminator from the typed inputs that
already describe the same tables: ``scene-directories/directories.json``
(where child 9 of each scene is) and ``scene-cylinders/cylinders.json`` (how
many live groups precede the terminator); it reads no other scene child.

``record-alignment`` and ``group-reference-slot`` are credited under maintainer
RULING 4 (2026-12-20). They regenerate zero storage from the directory tree and
the scene-field records (``records.json``): the alignment gaps of every child 2
and child 6 record, and reference slot 1 of every one-member child 4 group. The
ruling of 2026-12-24 extends the second family to the unused slots 2..7 of every
group; that a group has eight slots is inferred from its stride, not proved.

``group-model-halfword`` is credited under the maintainer ruling of 2026-12-24.
It derives halfword 0 of every child 4 group from the scene-field records alone:
the group's one kind-2 member and the model source of the child 2 record it selects.
``unconsumed-zero-members``, under the same ruling, generates the named members that no
code reads and that are zero in every record (``scene_field_codec.ZERO_MEMBERS``);
the ruling of 2026-12-25 adds the last word of child 7.
"""
from __future__ import annotations

import hashlib
import json
from pathlib import Path

try:
    from scripts import scene_field_codec as fields
    from scripts import scene_layout_codec as codec, scene_structure_codec as structures
    from scripts.model_character_alpha import checked_spans
except ModuleNotFoundError:
    import scene_field_codec as fields
    import scene_layout_codec as codec, scene_structure_codec as structures
    from model_character_alpha import checked_spans

RECORD_FAMILIES = ('record-alignment', 'group-reference-slot', 'group-model-halfword', 'unconsumed-zero-members')
FAMILIES = ('cylinder-terminators', *RECORD_FAMILIES)
FORMATS = {'cylinder-terminators': codec.TERMINATOR_FORMAT, 'record-alignment': codec.ALIGNMENT_FORMAT,
           'group-reference-slot': codec.GROUP_SLOT_FORMAT, 'group-model-halfword': codec.GROUP_MODEL_FORMAT,
           'unconsumed-zero-members': codec.ZERO_MEMBERS_FORMAT}
SOURCES = {'directories': Path('scene-directories/directories.json'),
           'cylinders': Path('scene-cylinders/cylinders.json')}
RECORD_SOURCES = {'directories': Path('scene-directories/directories.json'), 'records': Path('records.json')}
FAMILY_CHILDREN = {'record-alignment': tuple(sorted(codec.MEMBERS)), 'group-reference-slot': (4,),
                   'group-model-halfword': (4,), 'unconsumed-zero-members': tuple(sorted(fields.ZERO_MEMBERS))}
MODEL_CHILD = 2
CYLINDER_CHILD = 9
CYLINDER_SIZE = 10  # five halfwords per cylinder (func_15055E50 advances by ten)
CONSUMERS = {
    'cylinder-terminators': (
        (0x150163D0, 304, '5d42be01ef96501de4cbd04700429767b3cc0aa9'),
        (0x15055E50, 768, 'f534477307c96c3a7024254c3b6b6a410972d6ae'),
    ),
    'record-alignment': (
        (0x150039E0, 2964, 'b7b5ae00e5b5a3c5a0d28ad82582a25479a3bc66'),
        (0x15084D70, 1696, '6719f8ecec0d801585f952735b0f11f137f7d123'),
    ),
    'group-reference-slot': (
        (0x150174C0, 184, 'da6f2f90acb6ade2a374542cffb52669d233f55f'),
        (0x15017578, 104, 'f6259c9efe9c590262915929790350ea2ea7672e'),
    ),
    # Kind-2 reference relocation, the model source loads, and the only access to halfword 0 (a clear).
    'group-model-halfword': (
        (0x150174C0, 184, 'da6f2f90acb6ade2a374542cffb52669d233f55f'),
        (0x150039E0, 2964, 'b7b5ae00e5b5a3c5a0d28ad82582a25479a3bc66'),
        (0x1508EDBC, 80, 'a94080d9fa4e6d3e12d95a8f3e87a553265d2b87'),
    ),
    # The record readers (children 2 and 8), which load the members around the unread ones.
    # Child 7 has none: no US code loads it (see scene_field_codec).
    'unconsumed-zero-members': (
        (0x150039E0, 2964, 'b7b5ae00e5b5a3c5a0d28ad82582a25479a3bc66'),
        (0x15096A68, 672, '9f22ef86dcd8c6bb0e93b949475704c6d0ec8207'),
    ),
}
CODE_SPANS = tuple(span for family in FAMILIES for span in CONSUMERS[family])


def verify_consumers(code, base):
    return checked_spans(code, base, CODE_SPANS)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def check_family(family):
    if family not in FAMILIES:
        raise ValueError('unsupported scene layout family')
    return family


def source_paths(family):
    return RECORD_SOURCES if check_family(family) in RECORD_FAMILIES else SOURCES


def child_tables(directories, parent, child):
    """Bank-relative {scene: (offset, size)} of every stored ``child`` in the typed directory tree."""
    if (type(directories) is not dict or set(directories) != {'format', 'outer', 'scenes'}
            or directories['format'] != structures.TREE_FORMAT or type(directories['scenes']) is not list):
        raise ValueError('invalid scene directory tree')
    # Reuses the directory encoder's own extent, order and alignment checks.
    structures.encode_tree(directories, parent['rom_start'], parent['rom_end'])
    outer = directories['outer']['entries']
    tables = {}
    for scene in directories['scenes']:
        entries = scene['directory']['entries']
        if len(entries) > child and entries[child]['stored_size']:
            entry = entries[child]
            tables[scene['index']] = (outer[scene['index']]['relative_offset'] + entry['relative_offset'],
                                      entry['stored_size'])
    return tables


def cylinder_tables(directories, parent):
    return child_tables(directories, parent, CYLINDER_CHILD)


def group_models(records, scene):
    """Member references of a scene's groups and the model sources of its child 2 records."""
    key = f'{scene}:{MODEL_CHILD}'
    if key not in records:
        raise ValueError('scene groups have no child 2 records')
    fields.encode(records[key], MODEL_CHILD)
    return ([value['members'] for value in records[f'{scene}:4']['records']],
            [value['model_source'] for value in records[key]['records']])


def encode_records(sources, parent, family):
    """Spans of the record families, from the directory tree and the scene-field records."""
    if type(sources) is not dict or not set(RECORD_SOURCES) <= set(sources):
        raise ValueError('missing scene layout source')
    records = sources['records']
    if type(records) is not dict:
        raise ValueError('invalid scene field records')
    rows = sorted((offset, extent, scene, child) for child in FAMILY_CHILDREN[family]
                  for scene, (offset, extent) in child_tables(sources['directories'], parent, child).items())
    spans = []
    for offset, extent, scene, child in rows:
        key = f'{scene}:{child}'
        if key not in records:
            raise ValueError('scene child has no typed records')
        # The scene-field encoder validates the complete typed schema of every record.
        fields.encode(records[key], child)
        values = records[key]['records']
        if len(values) * fields.STRIDES[child] != extent:
            raise ValueError('scene record count differs from its directory extent')
        if family == 'record-alignment':
            fresh = codec.encode_alignment(len(values), child)
        elif family == 'group-model-halfword':
            fresh = codec.encode_group_model(*group_models(records, scene))
        elif family == 'unconsumed-zero-members':
            fresh = codec.encode_zero_members(len(values), child)
        else:
            fresh = codec.encode_group_slot([len(value['members']) for value in values])
        spans.extend((offset + a, data) for a, data in fresh)
    return spans


def encode(sources, parent, family):
    """Bank-relative terminator spans regenerated only from typed scene sources."""
    check_family(family)
    size = parent['rom_end'] - parent['rom_start']
    if family in RECORD_FAMILIES:
        return checked_order(encode_records(sources, parent, family), size)
    if type(sources) is not dict or not set(SOURCES) <= set(sources):
        raise ValueError('missing scene layout source')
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
    return checked_order(spans, size)


def checked_order(spans, size):
    if any(a < 0 or a + len(data) > size for a, data in spans) or any(
            a + len(data) > b for (a, data), (b, _) in zip(spans, spans[1:])):
        raise ValueError('scene layout spans are unordered or exceed the bank')
    return spans


def recovered_records(backing, parent):
    """Directory tree and scene-field records decoded from reviewed storage; bytes that break a rule are refused."""
    if (parent.get('bank') != 12 or len(backing) != parent['rom_end'] - parent['rom_start']
            or sha(backing) != parent['original_sha256']):
        raise ValueError('scene layout backing differs from reviewed bank')
    tree = structures.decode_tree(backing, parent['rom_start'])
    sources = {'directories': tree, 'records': {}}
    for child in sorted({child for family in RECORD_FAMILIES for child in FAMILY_CHILDREN[family]}):
        for scene, (offset, extent) in sorted(child_tables(tree, parent, child).items()):
            data = backing[offset:offset + extent]
            sources['records'][f'{scene}:{child}'] = fields.decode(data, child)
            if child in codec.MEMBERS:
                codec.decode_alignment(data, child)
            if child in fields.ZERO_MEMBERS:
                codec.check_zero_members(data, child)
            if child == 4:
                codec.decode_group_slot(data)
                codec.check_group_model(data, *group_models(sources['records'], scene))
    return sources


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
    sources = recovered_records(backing, parent) if family in RECORD_FAMILIES else recovered(backing, parent)
    spans = encode(sources, parent, family)
    if any(backing[a:a + len(data)] != data for a, data in spans):
        raise ValueError('scene layout does not reproduce original storage')
    manifest = {'schema_version': 1, 'format': FORMATS[family], 'family': family,
                'rom_start': parent['rom_start'], 'rom_end': parent['rom_end'],
                'ranges': [[a, a + len(data)] for a, data in spans],
                'sha256': sha(b''.join(data for _, data in spans)),
                'consumers': [{'start': a, 'size': n, 'sha1': h} for a, n, h in CONSUMERS[family]]}
    return manifest, sources


def ensure_inputs(directory, parent, backing, family):
    """The family is derived: it reviews the bank and publishes nothing."""
    reviewed(backing, parent, family)


def input_hashes(directory, parent, backing, family):
    reviewed(backing, parent, family)
    return {path.as_posix(): sha((directory / path).read_bytes()) for path in source_paths(family).values()}


def read_sources(directory, family):
    return {name: json.loads((directory / path).read_text()) for name, path in source_paths(family).items()}


def encoded(directory, parent, backing, family):
    manifest, _ = reviewed(backing, parent, family)
    spans = encode(read_sources(directory, family), parent, family)
    if ([[a, a + len(data)] for a, data in spans] != manifest['ranges']
            or sha(b''.join(data for _, data in spans)) != manifest['sha256']):
        raise ValueError('scene layout no longer reproduces reviewed storage')
    return spans
