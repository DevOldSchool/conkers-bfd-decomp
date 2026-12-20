"""Scene cylinder-table terminators: the count and identifier of the zero-offset record."""
import copy
import hashlib
import json
from pathlib import Path
import struct
import tempfile
import unittest

from scripts import scene_structure_codec as structures
from scripts import scene_layout_codec as codec, scene_layout_inputs as inputs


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


def bank(origin=8, scenes=None):
    """Scenes with a cylinder child behind real nested directories; other children hold arbitrary bytes."""
    scenes = scenes or {0: 1, 3: 4}     # scene index: live cylinder groups
    outer_size, nested, offsets = 552, {}, {}
    cursor = outer_size
    outer = bytearray(outer_size)
    for scene in scenes:
        # Nothing but child 9 is read by this family: the other children are deliberately not native records.
        children = {2: bytes(range(1, 69)), 4: b'\xA5' * 24, 6: b'\x5A' * 24, 9: table(cylinders(scenes[scene]))}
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
        self.assertEqual(inputs.FAMILIES, ('cylinder-terminators',))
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


if __name__ == '__main__':
    unittest.main()
