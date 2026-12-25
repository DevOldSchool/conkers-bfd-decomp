"""Scene layout families: cylinder-table terminators, and the record families admitted by maintainer rulings."""
import copy
import hashlib
import json
from pathlib import Path
import struct
import tempfile
import unittest

from scripts import scene_structure_codec as structures, scene_field_codec as fields
from scripts import scene_layout_codec as codec, scene_layout_inputs as inputs, model_placement_codec


def put(backing, spans):
    result = bytearray(backing)
    for at, data in spans:
        result[at:at + len(data)] = data
    return bytes(result)


def cylinders(groups=1):
    return {'format': structures.CYLINDER_FORMAT, 'groups': [{'id': 7 + index, 'cylinders': [
        {'x': -3, 'z': 4, 'bottom': -5, 'height': 6, 'radius': 7, 'inside': True}]} for index in range(groups)]}


def table(source):
    size = (len(source['groups']) + 1) * 8 + 10 * sum(len(group['cylinders']) for group in source['groups'])
    return put(bytes(size), structures.encode_cylinders(source))


def model_record():
    """A child 2 record: typed scene fields, arbitrary other member bytes, zero gaps and zero members."""
    transform = {'format': fields.FORMATS[2], 'records': [{'position': [-10, 20, 30], 'rotation': [0, 90, 180],
        'scale': [1.0, 2.0, -0.0], 'model_source': {'kind': 0, 'index': 51}, 'update_handler': 40,
        'script_selector': 7, 'initial_state': 1, 'transform_flags': 0x21}]}
    return put(put(bytes(range(1, 69)), fields.encode(transform, 2)),
               codec.encode_alignment(1, 2) + codec.encode_zero_members(1, 2))


def group_records():
    """A one-member group and a two-member group; the unused reference slots are zero.

    Both select the one record of model_record(): model source index 51, so halfword 0 is 74.
    """
    one = struct.pack('>HHIHH', 74, 1, 0, 0x2000, 0) + bytes(12)
    two = struct.pack('>HHIHH', 74, 2, 0, 0x2000, 0x3003) + bytes(12)
    return one + two


def native_children():
    pose = struct.pack('>3h4xH3f', 1, 2, 3, 800, 0, 0, 0)
    return {2: model_record(), 4: group_records(), 6: b'\x5A' * 23 + b'\0', 8: pose}


def bank(origin=8, scenes=None, children=None):
    """Scenes with a cylinder child behind real nested directories; other children hold arbitrary bytes."""
    scenes = scenes or {0: 1, 3: 4}     # scene index: live cylinder groups
    extra = children or {2: bytes(range(1, 69)), 4: b'\xA5' * 24, 6: b'\x5A' * 24}
    outer_size, nested, offsets = 552, {}, {}
    cursor = outer_size
    outer = bytearray(outer_size)
    for scene in scenes:
        # Nothing but child 9 is read by this family: the other children are deliberately not native records.
        children = {**extra, 9: table(cylinders(scenes[scene]))}
        body = bytearray(96)
        for index in range(12):
            data = children.get(index, b'')
            if data:
                body.extend(bytes((-(origin + cursor + len(body))) % 16))
            if index == 9:
                offsets[scene] = cursor + len(body)
            struct.pack_into('>II', body, index * 8, len(body), len(data) | (0x80000000 if index == 11 else 0))
            body.extend(data)
        nested[scene] = (cursor, bytes(body))
        cursor += len(body)
        cursor += (-(origin + cursor)) % 8
    payload = bytearray(cursor)
    at = outer_size
    for index in range(69):
        if index in nested:
            at = nested[index][0]
        size = len(nested[index][1]) if index in nested else 0
        struct.pack_into('>II', outer, index * 8, at, size | (0x80000000 if index == 68 else 0))
        if index in nested:
            payload[at:at + size] = nested[index][1]
            at += size + (-(origin + at + size)) % 8
    payload[:outer_size] = outer
    payload = bytes(payload)
    parent = {'bank': 12, 'rom_start': origin, 'rom_end': origin + len(payload),
              'original_sha256': hashlib.sha256(payload).hexdigest()}
    return payload, parent, offsets


class CylinderTerminatorCodecTests(unittest.TestCase):
    def test_terminator_is_one_record_of_the_live_group_type(self):
        self.assertEqual(codec.RECORD.size, 8)
        self.assertEqual(set(codec.TERMINATOR), {'offset', 'count', 'id'})
        self.assertEqual(codec.encode_terminator(0), [(4, bytes(4))])
        self.assertEqual(codec.encode_terminator(1), [(12, bytes(4))])
        self.assertEqual(codec.encode_terminator(4), [(36, bytes(4))])
        for value in (-1, 65536, True, 1.0, '1', None):
            with self.assertRaises(ValueError): codec.encode_terminator(value)

    def test_terminator_completes_the_span_the_cylinder_encoder_leaves_open(self):
        for groups in (1, 2, 5):
            source = cylinders(groups)
            raw = table(source)
            owned = structures.encode_cylinders(source) + codec.encode_terminator(groups)
            covered = sorted((at, at + len(data)) for at, data in owned)
            # Table and terminator offset, terminator count/id, then the cylinder records: no gap, no overlap.
            self.assertEqual(covered, [(0, groups * 8 + 4), (groups * 8 + 4, groups * 8 + 8),
                                       (groups * 8 + 8, len(raw))])
            self.assertEqual(codec.decode_terminator(raw), {'format': codec.TERMINATOR_FORMAT, 'groups': groups})
            # func_15055E50 loads halfword 0xE of the last live record: the terminator identifier.
            last = (groups - 1) * 8
            self.assertEqual(last + 0xE, codec.encode_terminator(groups)[0][0] + 2)
            self.assertEqual(struct.unpack_from('>H', raw, last + 0xE)[0], codec.TERMINATOR['id'])

    def test_decode_fails_closed(self):
        raw = table(cylinders(2))
        for at in (20, 21, 22, 23):
            for value in (1, 0x80, 0xFF):
                bad = bytearray(raw); bad[at] = value
                with self.assertRaisesRegex(ValueError, 'count or identifier'): codec.decode_terminator(bytes(bad))
        # No zero offset inside the child, or records that do not start right after an eight-byte terminator.
        with self.assertRaisesRegex(ValueError, 'missing'): codec.decode_terminator(raw[:16])
        with self.assertRaisesRegex(ValueError, 'missing'): codec.decode_terminator(raw[:20])
        with self.assertRaisesRegex(ValueError, 'missing'): codec.decode_terminator(b'')
        with self.assertRaisesRegex(ValueError, 'eight-byte'):
            codec.decode_terminator(struct.pack('>IHH', 28, 1, 7) + raw[8:])
        with self.assertRaisesRegex(ValueError, 'eight-byte'):
            codec.decode_terminator(struct.pack('>IHH', 20, 1, 7) + raw[8:])
        # An empty table is the terminator alone.
        self.assertEqual(codec.decode_terminator(bytes(8))['groups'], 0)
        with self.assertRaisesRegex(ValueError, 'eight-byte'): codec.decode_terminator(bytes(12))
        with self.assertRaisesRegex(ValueError, 'count or identifier'): codec.decode_terminator(bytes(6) + b'\0\1')


class CylinderTerminatorInputTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory(); self.addCleanup(temp.cleanup)
        self.directory = Path(temp.name)
        self.payload, self.parent, self.offsets = bank()
        self.sources = inputs.recovered(self.payload, self.parent)
        for name, path in inputs.SOURCES.items():
            (self.directory / path).parent.mkdir(parents=True, exist_ok=True)
            (self.directory / path).write_text(json.dumps(self.sources[name], indent=2) + '\n')

    def write(self, name, source):
        (self.directory / inputs.SOURCES[name]).write_text(json.dumps(source))

    def test_family_regenerates_terminators_from_existing_typed_sources(self):
        self.assertEqual(inputs.FAMILIES, ('cylinder-terminators', *inputs.RECORD_FAMILIES))
        self.assertEqual(set(self.sources), set(inputs.SOURCES))
        manifest, _ = inputs.reviewed(self.payload, self.parent, 'cylinder-terminators')
        spans = inputs.encoded(self.directory, self.parent, self.payload, 'cylinder-terminators')
        # Scene 0 has one group, scene 3 has four.
        self.assertEqual(spans, [(self.offsets[0] + 12, bytes(4)), (self.offsets[3] + 36, bytes(4))])
        self.assertEqual([[a, a + len(data)] for a, data in spans], manifest['ranges'])
        self.assertEqual([row['start'] for row in manifest['consumers']], [0x150163D0, 0x15055E50])
        self.assertEqual(inputs.input_hashes(self.directory, self.parent, self.payload, 'cylinder-terminators').keys(),
                         {path.as_posix() for path in inputs.SOURCES.values()})
        inputs.ensure_inputs(self.directory, self.parent, self.payload, 'cylinder-terminators')
        self.assertEqual(sorted(p.relative_to(self.directory).as_posix() for p in self.directory.rglob('*.json')),
                         sorted(path.as_posix() for path in inputs.SOURCES.values()))
        # Disjoint from everything the scene-structure encoders own, and adjacent to the cylinder table.
        owned = list(spans)
        for entry in self.sources['cylinders']['entries']:
            owned += [(entry['offset'] + a, data) for a, data in structures.encode_cylinders(
                {'format': structures.CYLINDER_FORMAT, 'groups': entry['groups']})]
        owned += structures.encode_tree(self.sources['directories'], self.parent['rom_start'], self.parent['rom_end'])
        owned.sort()
        self.assertTrue(all(a + len(data) <= b for (a, data), (b, _) in zip(owned, owned[1:])))
        with self.assertRaises(ValueError): inputs.reviewed(self.payload, self.parent, 'alignment')
        with self.assertRaises(ValueError): inputs.reviewed(self.payload, self.parent, 'opaque')

    def test_added_or_removed_groups_move_the_terminator_or_fail(self):
        # A group without cylinders grows the table by one record: the terminator moves eight bytes.
        source = copy.deepcopy(self.sources['cylinders'])
        source['entries'][0]['groups'].append({'id': 9, 'cylinders': []})
        with self.assertRaisesRegex(ValueError, 'directory extent'):
            inputs.encode({**self.sources, 'cylinders': source}, self.parent, 'cylinder-terminators')
        # A bank authored with that extra group has its terminator eight bytes later, from the typed count alone.
        payload, parent, offsets = bank(scenes={0: 2, 3: 4})
        grown = inputs.recovered(payload, parent)
        self.assertEqual(len(grown['cylinders']['entries'][0]['groups']), 2)
        self.assertEqual(inputs.encode(grown, parent, 'cylinder-terminators')[0], (offsets[0] + 20, bytes(4)))
        self.assertEqual(offsets[0], self.offsets[0])
        self.write('cylinders', source)
        with self.assertRaises(ValueError):
            inputs.encoded(self.directory, self.parent, self.payload, 'cylinder-terminators')
        source = copy.deepcopy(self.sources['cylinders']); source['entries'][1]['groups'].pop()
        with self.assertRaisesRegex(ValueError, 'directory extent'):
            inputs.encode({**self.sources, 'cylinders': source}, self.parent, 'cylinder-terminators')

    def test_table_selection_must_follow_the_directory_tree(self):
        for change in (lambda t: t['entries'].clear(), lambda t: t['entries'].pop(),
                       lambda t: t['entries'][0].update(offset=0), lambda t: t['entries'][0].update(scene=1),
                       lambda t: t['entries'][0].update(raw='00'), lambda t: t['entries'].reverse(),
                       lambda t: t.update(format='other'), lambda t: t.update(entries=None),
                       lambda t: t['entries'].__setitem__(0, 'cylinders')):
            source = copy.deepcopy(self.sources['cylinders']); change(source)
            with self.assertRaises(ValueError):
                inputs.encode({**self.sources, 'cylinders': source}, self.parent, 'cylinder-terminators')
        tree = copy.deepcopy(self.sources['directories'])
        tree['scenes'][0]['directory']['entries'][9]['relative_offset'] += 16
        with self.assertRaises(ValueError):
            inputs.encode({**self.sources, 'directories': tree}, self.parent, 'cylinder-terminators')
        tree = copy.deepcopy(self.sources['directories'])
        tree['scenes'][0]['directory']['entries'][9]['stored_size'] = 0
        with self.assertRaises(ValueError):
            inputs.encode({**self.sources, 'directories': tree}, self.parent, 'cylinder-terminators')
        for sources in ({}, {'cylinders': self.sources['cylinders']}, {'directories': self.sources['directories']}, None):
            with self.assertRaises(ValueError): inputs.encode(sources, self.parent, 'cylinder-terminators')

    def test_only_the_terminator_lanes_constrain_the_reviewed_bank(self):
        lanes = [a + i for a, data in inputs.encode(self.sources, self.parent, 'cylinder-terminators')
                 for i in range(len(data))]
        self.assertEqual(len(lanes), 8)
        for at in lanes:
            changed = bytearray(self.payload); changed[at] = 1
            parent = {**self.parent, 'original_sha256': hashlib.sha256(changed).hexdigest()}
            with self.assertRaises(ValueError): inputs.recovered(bytes(changed), parent)
        with self.assertRaisesRegex(ValueError, 'differs from reviewed bank'):
            inputs.recovered(self.payload, {**self.parent, 'bank': 11})
        # The other children were built from arbitrary nonzero bytes and are accepted as they are.
        model = self.payload.index(bytes(range(1, 69)))
        self.assertTrue(all(self.payload[model + at] for at in (0x1C, 0x35, 0x36, 0x37, 0x3D, 0x42, 0x43)))
        changed = bytearray(self.payload); changed[model + 0x35] ^= 0xFF
        parent = {**self.parent, 'original_sha256': hashlib.sha256(changed).hexdigest()}
        self.assertEqual(inputs.recovered(bytes(changed), parent), self.sources)


class RecordLayoutCodecTests(unittest.TestCase):
    """RULING 4 (2026-12-20): zero gaps between proved members and slot 1 of one-member groups."""

    def test_alignment_lanes_are_the_c_layout_gaps_of_the_proved_members(self):
        self.assertEqual(codec.padding_lanes(2), ((0x35, 0x38), (0x3D, 0x3E), (0x42, 0x44)))
        self.assertEqual(codec.padding_lanes(6), ((0x17, 0x18),))
        # A gap that alignment does not explain (child 2 1C..1F) is never emitted as alignment.
        self.assertFalse(any(start <= 0x1C < end for start, end in codec.padding_lanes(2)))
        self.assertEqual(codec.encode_alignment(2, 6), [(0x17, b'\0'), (24 + 0x17, b'\0')])
        for child in (4, 8, 9, 10):
            with self.assertRaises(ValueError): codec.padding_lanes(child)
        for value in (-1, 65536, True, 1.0):
            with self.assertRaises(ValueError): codec.encode_alignment(value, 2)

    def test_alignment_decode_fails_closed_on_every_lane_byte(self):
        data = model_record() * 2
        self.assertEqual(codec.decode_alignment(data, 2)['records'], 2)
        for at in [68 * r + a for r in range(2) for start, end in codec.padding_lanes(2) for a in range(start, end)]:
            bad = bytearray(data); bad[at] = 1
            with self.assertRaisesRegex(ValueError, 'not zero'): codec.decode_alignment(bytes(bad), 2)
        with self.assertRaises(ValueError): codec.decode_alignment(data[:-1], 2)

    def test_unused_group_slots_are_generated_from_the_member_count(self):
        # Eight slots are inferred from the 24-byte stride minus the base 8; no code bounds the count.
        self.assertEqual(codec.GROUP_SLOT_CAPACITY, 8)
        self.assertEqual(codec.encode_group_slot([1, 2, 7, 8, 3]),
                         [(10, bytes(14)), (24 + 12, bytes(12)), (48 + 22, bytes(2)), (96 + 14, bytes(10))])
        data = group_records()
        self.assertEqual(codec.decode_group_slot(data)['member_counts'], [1, 2])
        for at in (*range(10, 24), *range(24 + 12, 48)):
            bad = bytearray(data); bad[at] = 0x80
            with self.assertRaisesRegex(ValueError, 'unused reference slot'): codec.decode_group_slot(bytes(bad))
        # The two-member record's proved element is not constrained here.
        changed = bytearray(data); changed[24 + 10] = 0x11
        codec.decode_group_slot(bytes(changed))
        for counts in (None, [0], [True], ['1'], [9]):
            with self.assertRaises(ValueError): codec.encode_group_slot(counts)


    def test_group_halfword_0_is_derived_from_the_model_its_one_kind_2_member_selects(self):
        models = [{'kind': 0, 'index': index} for index in (0, 1, 2, 3, 4, 0x58, 0x59, 0x5A, 0x5B, 0xFFFF - 23)]
        groups = [[{'kind': 3, 'index': 99}, {'kind': 2, 'index': index}] for index in range(len(models))]
        spans = codec.encode_group_model(groups, models)
        self.assertEqual([at for at, _ in spans], [24 * index for index in range(len(models))])
        self.assertEqual([struct.unpack('>H', data)[0] for _, data in spans],
                         [23, 14, 25, 2, 27, 0x6F, 0x71, 0x70, 0x72, 0xFFFF])
        self.assertEqual(codec.GROUP_MODEL_EXCEPTIONS, {1: 14, 3: 2, 0x59: 0x71, 0x5A: 0x70})
        # Every group needs exactly one kind-2 member, and it must select a stored kind-0 model record.
        for members in ([], [{'kind': 3, 'index': 0}], [{'kind': 2, 'index': 0}] * 2, [{'kind': 2, 'index': len(models)}]):
            with self.assertRaises(ValueError): codec.encode_group_model([members], models)
        for model in ({'kind': 1, 'index': 4}, {'kind': 2, 'index': 4}, {'kind': 0, 'index': 0x10000 - 23}):
            with self.assertRaises(ValueError): codec.encode_group_model([[{'kind': 2, 'index': 0}]], [model])

    def test_unread_zero_members_are_named_generated_and_shared_with_bank_0b(self):
        self.assertEqual(fields.ZERO_MEMBERS[2], (('unconsumed_word_1C', 0x1C, 4),))
        self.assertEqual(fields.ZERO_MEMBERS[8], (('unconsumed_06', 6, 2), ('unconsumed_08', 8, 2)))
        self.assertEqual(fields.ZERO_MEMBERS[7], (('unconsumed_14', 0x14, 4),))
        self.assertEqual(codec.encode_zero_members(2, 2), [(0x1C, bytes(4)), (68 + 0x1C, bytes(4))])
        self.assertTrue(set(range(0x1C, 0x20)) <= set(model_placement_codec.ZERO_OFFSETS))
        for child in fields.ZERO_MEMBERS:
            stride, blank = fields.STRIDES[child], b'\xA5' * fields.STRIDES[child] * 2
            data = put(blank, codec.encode_zero_members(2, child))
            codec.check_zero_members(data, child)
            for name, offset, width in fields.ZERO_MEMBERS[child]:
                self.assertNotIn(name, fields.FIELDS[child])  # generated, never a source field
                for at in range(offset, offset + width):
                    bad = bytearray(data); bad[stride + at] = 1
                    with self.assertRaisesRegex(ValueError, f'{name} is not zero'):
                        codec.check_zero_members(bytes(bad), child)
            with self.assertRaises(ValueError): codec.check_zero_members(data[:-1], child)
        with self.assertRaises(ValueError): codec.encode_zero_members(1, 4)
        with self.assertRaises(ValueError): codec.encode_zero_members(-1, 2)

    def test_a_stored_halfword_that_breaks_the_rule_is_refused(self):
        data = group_records()
        groups = [value['members'] for value in fields.decode(data, 4)['records']]
        codec.check_group_model(data, groups, [{'kind': 0, 'index': 51}])
        for at in (0, 1, 24, 25):
            bad = bytearray(data); bad[at] ^= 1
            with self.assertRaisesRegex(ValueError, 'does not follow'):
                codec.check_group_model(bytes(bad), groups, [{'kind': 0, 'index': 51}])
        with self.assertRaisesRegex(ValueError, 'does not follow'):
            codec.check_group_model(data, groups, [{'kind': 0, 'index': 3}])
        with self.assertRaises(ValueError): codec.check_group_model(data[:24], groups, [{'kind': 0, 'index': 51}])


class RecordLayoutInputTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory(); self.addCleanup(temp.cleanup)
        self.directory = Path(temp.name)
        self.payload, self.parent, _ = bank(children=native_children())
        self.sources = inputs.recovered_records(self.payload, self.parent)
        for name, path in inputs.RECORD_SOURCES.items():
            (self.directory / path).parent.mkdir(parents=True, exist_ok=True)
            (self.directory / path).write_text(json.dumps(self.sources[name], indent=2) + '\n')
        tree = self.sources['directories']
        self.child = {child: [offset for _, (offset, _) in sorted(inputs.child_tables(tree, self.parent, child).items())]
                      for child in (2, 4, 6, 8)}

    def test_families_regenerate_the_ruling_lanes_from_existing_typed_sources(self):
        self.assertEqual(inputs.RECORD_FAMILIES, ('record-alignment', 'group-reference-slot', 'group-model-halfword',
                                                  'unconsumed-zero-members'))
        self.assertEqual(set(self.sources['records']), {f'{scene}:{child}' for scene in (0, 3) for child in (2, 4, 6, 8)})
        alignment = inputs.encoded(self.directory, self.parent, self.payload, 'record-alignment')
        wanted = sorted([(m + a, bytes(b - a)) for m in self.child[2] for a, b in ((0x35, 0x38), (0x3D, 0x3E), (0x42, 0x44))]
                        + [(s + 0x17, b'\0') for s in self.child[6]])
        self.assertEqual(alignment, wanted)
        slots = inputs.encoded(self.directory, self.parent, self.payload, 'group-reference-slot')
        self.assertEqual(slots, [span for g in self.child[4] for span in ((g + 10, bytes(14)), (g + 36, bytes(12)))])
        halfwords = inputs.encoded(self.directory, self.parent, self.payload, 'group-model-halfword')
        self.assertEqual(halfwords, [(g + a, b'\0\x4A') for g in self.child[4] for a in (0, 24)])
        zeros = inputs.encoded(self.directory, self.parent, self.payload, 'unconsumed-zero-members')
        self.assertEqual(zeros, sorted([(m + 0x1C, bytes(4)) for m in self.child[2]]
                                       + [(p + a, bytes(2)) for p in self.child[8] for a in (6, 8)]))
        for family, starts in (('record-alignment', [0x150039E0, 0x15084D70]),
                               ('unconsumed-zero-members', [0x150039E0, 0x15096A68]),
                               ('group-model-halfword', [0x150174C0, 0x150039E0, 0x1508EDBC]),
                               ('group-reference-slot', [0x150174C0, 0x15017578])):
            manifest, _ = inputs.reviewed(self.payload, self.parent, family)
            self.assertEqual([row['start'] for row in manifest['consumers']], starts)
            self.assertEqual(inputs.input_hashes(self.directory, self.parent, self.payload, family).keys(),
                             {path.as_posix() for path in inputs.RECORD_SOURCES.values()})
        # The families own nothing the scene-field encoder owns.
        owned = alignment + slots + halfwords + zeros
        for key, source in self.sources['records'].items():
            scene, child = map(int, key.split(':'))
            base = dict(inputs.child_tables(self.sources['directories'], self.parent, child))[scene][0]
            owned += [(base + a, data) for a, data in fields.encode(source, child)]
        owned.sort()
        self.assertTrue(all(a + len(data) <= b for (a, data), (b, _) in zip(owned, owned[1:])))

    def test_member_count_edits_move_slot_ownership(self):
        records = copy.deepcopy(self.sources['records'])
        records['0:4']['records'][0]['members'].append({'kind': 3, 'index': 9})
        records['0:4']['records'][1]['members'].pop()
        slots = inputs.encode({**self.sources, 'records': records}, self.parent, 'group-reference-slot')
        self.assertEqual(slots, [(self.child[4][0] + 12, bytes(12)), (self.child[4][0] + 34, bytes(14)),
                                 (self.child[4][1] + 10, bytes(14)), (self.child[4][1] + 36, bytes(12))])
        (self.directory / 'records.json').write_text(json.dumps(records))
        with self.assertRaisesRegex(ValueError, 'no longer reproduces'):
            inputs.encoded(self.directory, self.parent, self.payload, 'group-reference-slot')

    def test_group_halfword_follows_the_typed_model_source_and_stores_nothing(self):
        for record in self.sources['records']['0:4']['records']:
            self.assertEqual(set(record), {'members', 'unconsumed_state_04'})
        records = copy.deepcopy(self.sources['records'])
        records['0:2']['records'][0]['model_source']['index'] = 3
        halfwords = inputs.encode({**self.sources, 'records': records}, self.parent, 'group-model-halfword')
        self.assertEqual([data for _, data in halfwords], [b'\0\2', b'\0\2', b'\0\x4A', b'\0\x4A'])
        (self.directory / 'records.json').write_text(json.dumps(records))
        with self.assertRaisesRegex(ValueError, 'no longer reproduces'):
            inputs.encoded(self.directory, self.parent, self.payload, 'group-model-halfword')
        del records['0:2']
        with self.assertRaisesRegex(ValueError, 'no child 2 records'):
            inputs.encode({**self.sources, 'records': records}, self.parent, 'group-model-halfword')

    def test_planted_bytes_in_the_lanes_are_refused_and_other_bytes_are_not_constrained(self):
        lanes = [a + i for family in inputs.RECORD_FAMILIES
                 for a, data in inputs.encode(self.sources, self.parent, family) for i in range(len(data))]
        self.assertEqual(len(lanes), 2 * (6 + 1 + 14 + 12 + 4 + 4 + 4))
        for at in lanes:
            changed = bytearray(self.payload); changed[at] ^= 1
            parent = {**self.parent, 'original_sha256': hashlib.sha256(changed).hexdigest()}
            with self.assertRaisesRegex(ValueError, 'not zero|does not follow'): inputs.recovered_records(bytes(changed), parent)
        # Members owned by other encoders (child 2 byte 18, a used reference slot) are not described here.
        for at in (self.child[2][0] + 0x18, self.child[4][0] + 24 + 11):
            changed = bytearray(self.payload); changed[at] ^= 0xFF
            parent = {**self.parent, 'original_sha256': hashlib.sha256(changed).hexdigest()}
            for family in inputs.RECORD_FAMILIES:
                manifest, _ = inputs.reviewed(bytes(changed), parent, family)
                self.assertNotIn(at, [a for start, end in manifest['ranges'] for a in range(start, end)])

    def test_sources_must_follow_the_directory_tree_and_record_schema(self):
        for family, change in (('record-alignment', lambda r: r.pop('0:2')),
                               ('record-alignment', lambda r: r['0:6']['records'].pop()),
                               ('record-alignment', lambda r: r['0:2'].update(format='other')),
                               ('group-reference-slot', lambda r: r.pop('3:4')),
                               ('group-reference-slot', lambda r: r['3:4']['records'][0].update(raw='00')),
                               ('group-reference-slot', lambda r: r['3:4']['records'][0].pop('unconsumed_state_04'))):
            records = copy.deepcopy(self.sources['records']); change(records)
            with self.assertRaises(ValueError):
                inputs.encode({**self.sources, 'records': records}, self.parent, family)
        for sources in ({}, {'records': self.sources['records']}, None, {**self.sources, 'records': []}):
            with self.assertRaises(ValueError): inputs.encode(sources, self.parent, 'record-alignment')


class CylinderTerminatorOriginalTests(unittest.TestCase):
    def test_original_bank_totals(self):
        try:
            from scripts import scene_field_build
            rom, expected, _ = scene_field_build.reviewed_bank()
        except (ImportError, OSError, ValueError) as error:
            self.skipTest(f'US reference unavailable: {error}')
        backing = rom[expected['rom_start']:expected['rom_end']]
        manifest, sources = inputs.reviewed(backing, expected, 'cylinder-terminators')
        self.assertEqual(len(manifest['ranges']), 24)
        self.assertEqual(sum(end - start for start, end in manifest['ranges']), 96)
        # Every live identifier is nonzero, so the zero terminator identifier never equals a stored one.
        identifiers = {group['id'] for entry in sources['cylinders']['entries'] for group in entry['groups']}
        self.assertEqual(identifiers, {1, 2, 3, 4, 5})
        # RULING 4 candidates A and B1 (668 bytes of slot 1), plus slots 2..7 (ruling of 2026-12-24).
        for family, ranges, size in (('record-alignment', 1971, 3504), ('group-reference-slot', 511, 668 + 6132)):
            manifest, _ = inputs.reviewed(backing, expected, family)
            self.assertEqual((len(manifest['ranges']), sum(b - a for a, b in manifest['ranges'])), (ranges, size))
        # Ruling of 2026-12-24: child 2 word 1C (511) and child 8 members 06 and 08 (337 each), generated zero.
        # Ruling of 2026-12-25: the last word of the ten child 7 records.
        manifest, _ = inputs.reviewed(backing, expected, 'unconsumed-zero-members')
        self.assertEqual((len(manifest['ranges']), sum(b - a for a, b in manifest['ranges'])), (511 + 2 * 337 + 10, 2044 + 1348 + 40))
        self.assertEqual(sum(row['record_count'] for row in expected['entries'] if row['child'] == 8), 337)
        # The scene-field unit after the typed 0A halfword of the 337 view positions and the ten child 7 records.
        self.assertEqual(sum(b - a for a, b in expected['rom_ranges']), 44411 + 674 + 200)
        manifest, sources = inputs.reviewed(backing, expected, 'group-model-halfword')
        self.assertEqual((len(manifest['ranges']), sum(b - a for a, b in manifest['ranges'])), (511, 1022))
        selected = []
        for key, source in sources['records'].items():
            if key.endswith(':4'):
                groups, models = inputs.group_models(sources['records'], int(key.split(':')[0]))
                selected += [models[m['index']]['index'] for members in groups for m in members if m['kind'] == 2]
        self.assertEqual((len(selected), len(set(selected))), (511, 66))
        self.assertEqual({index: selected.count(index) for index in codec.GROUP_MODEL_EXCEPTIONS},
                         {0x01: 12, 0x03: 165, 0x59: 1, 0x5A: 1})


if __name__ == '__main__':
    unittest.main()
