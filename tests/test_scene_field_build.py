"""Bounded semantic scene fields and cooperative ownership of the real bank."""
from copy import deepcopy
import json
from pathlib import Path
import struct
import tempfile
import unittest
from unittest.mock import patch
from scripts import scene_field_codec as codec, scene_field_build as build
from test_scene_volume_build import volume


def transform():
    return {'format': codec.FORMATS[2], 'records': [{'position': [-10, 20, 30],
        'rotation': [0, 90, 180], 'scale': [1.0, 2.0, -0.0],
        'model_source': {'kind': 0, 'index': 51}, 'update_handler': 40,
        'script_selector': 7, 'initial_state': 1, 'transform_flags': 0x21}]}


def source(child, record):
    return {'format': codec.FORMATS[child], 'records': [record]}


def put_fields(backing, fields):
    result = bytearray(backing)
    for at, data in fields: result[at:at + len(data)] = data
    return bytes(result)


class SceneFieldCodecTests(unittest.TestCase):
    def test_transform_fields_preserve_unknown_model_record_bytes(self):
        spans = codec.encode(transform(), 2)
        self.assertEqual(spans, [(0, struct.pack('>6h3I', -10, 20, 30, 0, 90, 180, 0, 51, 40)),
                                 (32, struct.pack('>3f', 1, 2, -0.0)), (51, b'\x07\x01'), (60, b'!')])
        original = bytes(range(68)); packed = put_fields(original, spans)
        for start, end in ((24, 32), (44, 51), (53, 60), (61, 68)):
            self.assertEqual(packed[start:end], original[start:end])
        self.assertEqual(codec.decode(packed, 2), transform())

    def test_group_member_labels_derive_native_count_and_packed_references(self):
        group = source(4, {'members': [{'kind': 2, 'index': 123}, {'kind': 3, 'index': 6}],
                           'unconsumed_state_04': 0x04050607})
        spans = codec.encode(group, 4)
        self.assertEqual(spans, [(2, b'\0\2'), (4, b'\4\5\6\7'), (8, b'\x20\x7b\x30\x06')])
        backing = bytes(range(24)); packed = put_fields(backing, spans)
        self.assertEqual(codec.decode(packed, 4), group)
        self.assertEqual(packed[:2], backing[:2])
        self.assertEqual(packed[12:], backing[12:])
        group['records'][0]['members'][1]['index'] = 7
        self.assertEqual(codec.encode(group, 4)[2][1][-2:], b'\x30\x07')

    def test_group_word_4_is_a_typed_unconsumed_field_under_ruling_4(self):
        group = source(4, {'members': [{'kind': 2, 'index': 123}], 'unconsumed_state_04': 0})
        backing = bytes(range(24)); base = put_fields(backing, codec.encode(group, 4))
        self.assertEqual(base[4:8], bytes(4))
        for value in (1, 0x80, 0xFFFFFFFF, 0x12345678):
            changed = deepcopy(group); changed['records'][0]['unconsumed_state_04'] = value
            packed = put_fields(backing, codec.encode(changed, 4))
            # An edit round-trips and changes only the field's own four bytes.
            self.assertEqual(packed[4:8], struct.pack('>I', value))
            self.assertEqual(packed[:4] + packed[8:], base[:4] + base[8:])
            self.assertEqual(codec.decode(packed, 4), changed)
        for value in (-1, 1 << 32, True, 1.0, '0', None):
            changed = deepcopy(group); changed['records'][0]['unconsumed_state_04'] = value
            with self.assertRaises(ValueError): codec.encode(changed, 4)
        legacy = deepcopy(group); del legacy['records'][0]['unconsumed_state_04']
        with self.assertRaises(ValueError): codec.encode(legacy, 4)
        legacy['format'] = 'conker-scene-group-references-v1'
        with self.assertRaises(ValueError): codec.encode(legacy, 4)

    def test_spawn_view_and_sprite_fields_have_native_widths_and_offsets(self):
        spawn = source(6, {'position': [-10, 20, 30], 'view_selector': 6, 'heading': 192,
                          'view_position': [1.25, -2.5, 3.0], 'spawn_option': 3,
                          'transition': -2, 'alternate_spawn': -1})
        fields = codec.encode(spawn, 6)
        self.assertEqual(fields, [(0, struct.pack('>3h2B3fBbb', -10, 20, 30, 6, 192, 1.25, -2.5, 3, 3, -2, -1))])
        self.assertEqual(codec.decode(fields[0][1] + b'\xA5', 6), spawn)
        pose = source(8, {'position': [10, -20, 30], 'unconsumed_0A': 800, 'view_parameters': [-30.5, 90.0, 0.0]})
        fields = codec.encode(pose, 8)
        self.assertEqual([at for at, _ in fields], [0, 10, 12]); self.assertEqual([len(v) for _, v in fields], [6, 2, 12])
        self.assertEqual(fields[1][1], b'\x03\x20')
        packed = put_fields(bytes(range(24)), fields)
        self.assertEqual(packed[6:10], bytes(range(6, 10)))  # the zero-member unit owns these
        self.assertEqual(codec.decode(packed, 8), pose)
        sprites = source(10, {'sprite': 67, 'flags': 0x1234})
        self.assertEqual(codec.encode(sprites, 10), [(0, b'\0C\x12\x34')])
        self.assertEqual(codec.decode(b'\0C\x12\x34', 10), sprites)

    def test_view_pose_halfword_0a_is_a_typed_unread_field(self):
        pose = source(8, {'position': [0, 0, 0], 'unconsumed_0A': 0, 'view_parameters': [0.0, 0.0, 0.0]})
        for value in (0, 100, 65535):
            changed = deepcopy(pose); changed['records'][0]['unconsumed_0A'] = value
            packed = put_fields(bytes(24), codec.encode(changed, 8))
            self.assertEqual(packed, bytes(10) + struct.pack('>H', value) + bytes(12))
            self.assertEqual(codec.decode(packed, 8), changed)
        for value in (-1, 65536, True, 1.0, '0', None):
            changed = deepcopy(pose); changed['records'][0]['unconsumed_0A'] = value
            with self.assertRaises(ValueError): codec.encode(changed, 8)
        legacy = deepcopy(pose); del legacy['records'][0]['unconsumed_0A']
        with self.assertRaises(ValueError): codec.encode(legacy, 8)
        legacy = dict(pose, format='conker-scene-view-pose-fields-v1')
        with self.assertRaises(ValueError): codec.encode(legacy, 8)

    def test_child_7_is_a_list_of_unread_floats_with_a_generated_zero_word(self):
        from scripts import scene_layout_codec as layout
        values = dict(zip(codec.UNREAD_FLOATS, (-263.0, 1007.0, -371.0, 100.0, 0.5)))
        unread = source(7, values)
        self.assertEqual(codec.encode(unread, 7), [(0, struct.pack('>5f', -263, 1007, -371, 100, 0.5))])
        packed = put_fields(b'\xA5' * 48, codec.encode({**unread, 'records': [values] * 2}, 7)
                            + layout.encode_zero_members(2, 7))
        self.assertEqual(packed[20:24] + packed[44:], bytes(8))
        # The record count is the extent divided by 0x18, as in the ECTS loader.
        self.assertEqual(codec.decode(packed, 7), {**unread, 'records': [values] * 2})
        layout.check_zero_members(packed, 7)
        for at in (*range(20, 24), 47):
            bad = bytearray(packed); bad[at] = 1
            with self.assertRaisesRegex(ValueError, 'unconsumed_14 is not zero'): layout.check_zero_members(bytes(bad), 7)
        for record in ({**values, 'unconsumed_14': 0}, {k: v for k, v in values.items() if k != 'unconsumed_10'},
                       {**values, 'unconsumed_08': float('inf')}, {**values, 'unconsumed_08': '1'}):
            with self.assertRaises(ValueError): codec.encode(source(7, record), 7)
        with self.assertRaises(ValueError): codec.decode(packed[:-4], 7)

    def test_invalid_schema_fields_and_unbounded_reference_lists_fail(self):
        for bad in ([], {}, None, dict(transform(), raw='00')):
            with self.assertRaises(ValueError): codec.encode(bad, 2)
        for field, value in [('position', [0, 0, 32768]), ('rotation', [0, True, 0]),
                             ('scale', [1, float('nan'), 1]), ('opaque', '00'),
                             ('model_source', {'kind': 3, 'index': 1}), ('model_source', {'kind': 0}),
                             ('model_source', {'kind': 0, 'index': -1}), ('update_handler', 1 << 32),
                             ('script_selector', True), ('initial_state', 256), ('transform_flags', -1)]:
            bad = transform(); bad['records'][0][field] = value
            with self.assertRaises(ValueError): codec.encode(bad, 2)
        for members in ([], [{'kind': 2, 'index': 0}] * 9, [{'kind': 16, 'index': 1}],
                        [{'kind': 2, 'index': 4096}], [{'kind': True, 'index': 0}]):
            with self.assertRaises(ValueError): codec.encode(source(4, {'members': members, 'unconsumed_state_04': 0}), 4)
        for child, stride in codec.STRIDES.items():
            with self.assertRaises(ValueError): codec.decode(bytes(stride - 1), child)
        with self.assertRaises(ValueError): codec.encode(transform(), 3)

    def test_model_controls_use_native_widths_and_reject_a_legacy_schema(self):
        source = transform()
        for field, value, at, packed in (
                ('update_handler', 0x151150B0, 20, bytes.fromhex('151150B0')),
                ('script_selector', 255, 51, b'\xff'),
                ('initial_state', 0, 52, b'\0'),
                ('transform_flags', 255, 60, b'\xff')):
            changed = deepcopy(source); changed['records'][0][field] = value
            actual = put_fields(bytes(range(68)), codec.encode(changed, 2))
            self.assertEqual(actual[at:at + len(packed)], packed)
        for kind in (1, 2):
            changed = deepcopy(source); changed['records'][0]['model_source']['kind'] = kind
            actual = put_fields(bytes(range(68)), codec.encode(changed, 2))
            self.assertEqual(struct.unpack_from('>I', actual, 12)[0], kind)
        source['format'] = 'conker-scene-model-transforms-v1'
        with self.assertRaises(ValueError): codec.encode(source, 2)


class UnreadRecordSelectionTests(unittest.TestCase):
    """Child 7 is approved for ten scenes (maintainer ruling of 2026-12-25)."""

    def test_the_selection_names_exactly_the_ten_scenes(self):
        self.assertEqual([scene for scene, child in build.SELECTION if child == 7],
                         [3, 8, 13, 21, 22, 24, 33, 34, 37, 42])
        self.assertEqual(list(build.SELECTION), sorted(set(build.SELECTION)))

    def test_original_bank_refuses_one_scene_more_or_less(self):
        try:
            rom, expected, decoded = build.reviewed_bank()
        except (OSError, ValueError) as error:
            self.skipTest(f'US reference unavailable: {error}')
        rows = [row for row in expected['entries'] if row['child'] == 7]
        self.assertEqual([(row['record_count'], row['rom_end'] - row['rom_start']) for row in rows], [(1, 24)] * 10)
        self.assertEqual(len({rom[row['rom_start']:row['rom_end']] for row in rows}), 1)
        self.assertTrue(all(decoded[row['key']]['records'][0]['unconsumed_04'] == 1007.0 for row in rows))
        more = tuple(sorted((*build.SELECTION, (0, 7))))
        less = tuple(row for row in build.SELECTION if row != (42, 7))
        for selection, reason in ((more, 'differ from reviewed inventory'), (less, 'selection or flags differ')):
            with patch.object(build, 'SELECTION', selection), self.assertRaisesRegex(ValueError, reason):
                build.reviewed_bank()


class SceneFieldBuildTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory(); self.addCleanup(temp.cleanup); self.root = Path(temp.name)
        self.records = {'0:2': transform()}; vol = build.volumes.codec.encode(volume(), 5)
        # Alignment lanes and the unread member 1C..1F are zero: derived units generate them.
        from scripts import scene_layout_codec as layout
        native = put_fields(put_fields(bytes(range(68)), layout.encode_alignment(1, 2) + layout.encode_zero_members(1, 2)), codec.encode(transform(), 2))
        # A real nested directory layout keeps every cooperating encoder active.
        from scripts import scene_structure_codec as structures
        cylinder = {'format': structures.CYLINDER_FORMAT, 'groups': [
            {'id': 7, 'cylinders': [{'x': -3, 'z': 4, 'bottom': -5, 'height': 6,
                                    'radius': 7, 'inside': True}]}]}
        collision = bytearray(26)
        for at, data in structures.encode_cylinders(cylinder): collision[at:at + len(data)] = data
        # Bytes 12..15 are the terminator's count and identifier: zero, generated by the terminator unit.
        nested = bytearray(96); offsets = {}
        for i in range(12):
            data = {2: native, 5: vol, 9: bytes(collision), 10: bytes(60)}.get(i, b'')
            if data: nested.extend(bytes((-len(nested)) % 16))
            offsets[i] = len(nested)
            struct.pack_into('>II', nested, i * 8, len(nested), len(data) | (0x80000000 if i == 11 else 0))
            nested.extend(data)
        outer = bytearray(552)
        for i in range(69): struct.pack_into('>II', outer, i * 8, 552, (len(nested) if i == 0 else 0) | (0x80000000 if i == 68 else 0))
        self.payload = bytes(outer + nested)
        self.payload += bytes((-(8 + len(self.payload))) % 8)
        self.rom = bytes(8) + self.payload + b'suffix'
        self.model_offset = 552 + offsets[2]
        self.cylinder_offset = 552 + offsets[9]
        model_start = 8 + self.model_offset; volume_start = 8 + 552 + offsets[5]
        common = {'bank': 12, 'rom_start': 8, 'rom_end': 8 + len(self.payload),
                  'original_sha256': build.sha256(self.payload)}
        field_ranges = [[0, 24], [32, 44], [51, 53], [60, 61]]
        self.expected = {**common, 'entries': [{'scene': 0, 'child': 2, 'key': '0:2', 'rom_start': model_start,
            'rom_end': model_start + 68, 'record_count': 1, 'field_ranges': field_ranges,
            'field_sha256': build.sha256(native[:24] + native[32:44] + native[51:53] + native[60:61])}],
            'rom_ranges': [[model_start + a, model_start + b] for a, b in field_ranges]}
        self.volume_expected = {**common, 'entries': [{'scene': 0, 'child': 5, 'key': '0:5', 'rom_start': volume_start,
            'rom_end': volume_start + len(vol), 'record_count': 1, 'decoded_sha256': build.sha256(vol)}],
            'rom_ranges': [[volume_start, volume_start + len(vol)]]}
        self.volume_records = {'0:5': volume()}
        self.directory = self.root / build.INPUT_DIRECTORY; self.volume_directory = self.root / build.volumes.INPUT_DIRECTORY
        build.texture_build.publish_inputs(self.directory, build.input_files(self.rom, self.expected, self.records))
        build.texture_build.publish_inputs(self.volume_directory, build.volumes.input_files(self.rom, self.volume_expected, self.volume_records))
        self.review = patch.object(build, 'reviewed_bank', return_value=(self.rom, self.expected, self.records))
        self.review.start(); self.addCleanup(self.review.stop)
        self.volume_review = patch.object(build.volumes, 'reviewed_bank', return_value=(self.rom, self.volume_expected, self.volume_records))
        self.volume_review.start(); self.addCleanup(self.volume_review.stop)

    def test_both_families_compose_the_actual_bank_and_keep_all_source_hashes(self):
        hashes = build.input_hashes(self.directory, self.expected)
        volume_hashes = build.volumes.input_hashes(self.volume_directory, self.volume_expected)
        proof = build.build_parts(self.root); part = self.root / 'build/us/scene-fields/parts' / (build.PART + '.bin')
        self.assertEqual(part.read_bytes(), self.payload); self.assertEqual(proof['rebuilt_bytes'], 39)
        timestamp = part.stat().st_mtime_ns; build.build_parts(self.root); self.assertEqual(part.stat().st_mtime_ns, timestamp)
        part.unlink(); build.build_parts(self.root); self.assertEqual(part.read_bytes(), self.payload)
        self.assertEqual(build.input_hashes(self.directory, self.expected), hashes)
        self.assertEqual(build.volumes.input_hashes(self.volume_directory, self.volume_expected), volume_hashes)

    def test_either_family_failure_preserves_part_and_inputs_and_recovery_backs_up(self):
        build.build_parts(self.root); part = self.root / 'build/us/scene-fields/parts' / (build.PART + '.bin')
        for directory in (self.directory, self.volume_directory):
            for name, bad in [('records.json', None), ('records.json', b'null'), ('manifest.json', b'{}'), ('backing.bin', b'changed')]:
                path = directory / name; original = path.read_bytes()
                if bad is None: path.unlink()
                else: path.write_bytes(bad)
                before = {p.relative_to(directory).as_posix(): p.read_bytes() for p in directory.rglob('*') if p.is_file()}
                with self.assertRaisesRegex(ValueError, 'Inputs were preserved'): build.build_parts(self.root)
                self.assertEqual({p.relative_to(directory).as_posix(): p.read_bytes() for p in directory.rglob('*') if p.is_file()}, before)
                self.assertEqual(part.read_bytes(), self.payload); path.write_bytes(original)
        (self.directory / 'records.json').write_bytes(b'edited')
        result = build.recover_inputs(self.root)
        self.assertEqual((Path(result['backup_directory']) / 'records.json').read_bytes(), b'edited')
        self.assertEqual(build.packed_bank(self.directory, self.expected)[0], self.payload)

    def test_range_count_and_source_races_cannot_publish_stale_credit(self):
        for field, value in [('record_count', 2), ('rom_end', 143), ('field_ranges', [[0, 13], [32, 44]])]:
            expected = deepcopy(self.expected); expected['entries'][0][field] = value
            with patch.object(build, 'input_hashes', return_value={}):
                with self.assertRaises(ValueError): build.packed_bank(self.directory, expected)
        encode = build.codec.encode
        def changing(*args):
            data = encode(*args)
            with (self.directory / 'records.json').open('a') as file: file.write(' ')
            return data
        with patch.object(build.codec, 'encode', side_effect=changing):
            with self.assertRaisesRegex(ValueError, 'changed during packing'): build.packed_bank(self.directory, self.expected)
        pack = build.volumes.packed_bank
        def change_volume(*args):
            result = pack(*args)
            with (self.volume_directory / 'records.json').open('a') as file: file.write(' ')
            return result
        with patch.object(build.volumes, 'packed_bank', side_effect=change_volume):
            with self.assertRaisesRegex(ValueError, 'changed during batch'): build.build_parts(self.root)
        self.assertFalse((self.root / 'build/us/scene-fields/parts' / (build.PART + '.bin')).exists())

    def test_report_uses_fresh_fields_and_shared_actual_bank_without_opaque_bytes(self):
        build.build_parts(self.root)
        from test_objdiff_data_targets import object_file, targets
        linked = self.root / 'build/us/assets' / (build.PART + '.o'); linked.parent.mkdir(parents=True)
        linked.write_bytes(object_file([('.data', 1, 3, self.payload)])); output = self.root / 'report'
        with patch.object(targets, 'ROOT', self.root):
            unit, item = targets.prepare_scene_field_bank(self.rom, self.expected, output=output)
            self.assertEqual(unit['size'], 39); self.assertEqual(unit['rom_ranges'], self.expected['rom_ranges'])
            self.assertEqual(item['name'], 'assets/scenes/fields')
            expected = b''.join(data for _, data in codec.encode(transform(), 2))
            self.assertEqual(targets.sections((output / unit['base_path']).read_bytes(), 1)['.data'][1], expected)
            changed = bytearray(self.payload); changed[1] ^= 1
            linked.write_bytes(object_file([('.data', 1, 3, bytes(changed))]))
            with self.assertRaisesRegex(ValueError, 'linked candidate'):
                targets.prepare_scene_field_bank(self.rom, self.expected, output=output)
