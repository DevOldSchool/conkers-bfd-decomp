"""Record-granular behavior fill, event streams, rejected native facts and bank composition."""
from copy import deepcopy
import hashlib
import json
from pathlib import Path
import struct
import unittest
from unittest.mock import patch
import zlib

from scripts import animation_control_build
from scripts import animation_control_codec as legacy
from scripts import animation_program_codec as codec, animation_program_inputs as inputs

ROOT = Path(animation_control_build.__file__).resolve().parent.parent


def instruction(opcode, *parameters):
    return {'opcode': opcode, 'parameters': list(parameters) + [0] * (4 - len(parameters))}


def controls():
    """A record using every section; program 0 needs four fill bytes beyond alignment."""
    return {
        'format': codec.FORMAT,
        'routes': [{'descriptor': 4, 'duration_index': 1, 'event': 0},
                   {'descriptor': 6, 'duration_index': 2, 'event': None}],
        'events': [[{'frame': 2.5, 'opcode': 7, 'argument': 0x01020304}],
                   [{'frame': 0.0, 'opcode': 0, 'argument': 0}, {'frame': 12.0, 'opcode': 97, 'argument': 1}]],
        'actions': [{'selector': 1, 'sound': 0xff0103f7, 'response': 25,
                     'phases': [{'animation': 3, 'speed_percent': 100, 'flags': 60},
                                {'animation': 0, 'speed_percent': 0, 'flags': 0},
                                {'animation': 9, 'speed_percent': 50, 'flags': 2}]}],
        'collisions': [{'response': 0x81, 'sound': 0xff010203, 'callback': 9, 'angle': 128,
                        'distance': 42, 'height': -120, 'extent': 250, 'damage_flags': 0x41,
                        'response_angle': 64, 'state_3c': -0.0, 'state_20': 12.5,
                        'state_24': -2.25, 'state_109': 3, 'invulnerability': 0x9e, 'flags': 0x810}],
        'programs': [[instruction(0x33, 0xff), instruction(0x0b, 0xf7, 0, 0x32), {'marker': 0xf7},
                      instruction(8, 0, 1, 0, 1)],
                     [instruction(0x67, 0x8a, 10, 30), instruction(8)]],
        'behaviors': [{'selector': 1, 'program': 0}, {'selector': 2, 'program': 1}, {'selector': 5, 'program': 0}],
    }


def scalars(value, path=()):
    if isinstance(value, dict):
        for key, item in value.items():
            if key not in ('format', 'event', 'program'):
                yield from scalars(item, path + (key,))
    elif isinstance(value, list):
        for index, item in enumerate(value):
            yield from scalars(item, path + (index,))
    elif value is not None:
        yield path


class AnimationProgramCodecTests(unittest.TestCase):
    def test_program_extent_is_whole_records_then_four_byte_alignment(self):
        for length, stored in ((1, 8), (5, 8), (6, 12), (10, 12), (11, 16), (15, 16), (20, 20),
                               (21, 28), (25, 28), (36, 40), (40, 40), (41, 48), (46, 52), (61, 68)):
            with self.subTest(length=length):
                self.assertEqual(codec.program_extent(length), stored)

    def test_fill_and_offsets_are_derived(self):
        record = controls()
        data = codec.encode(record)
        self.assertEqual(codec.decode(data), record)
        behavior, collision, action, action_size = struct.unpack_from('>4I', data)
        self.assertEqual(action_size, 24)
        self.assertEqual(collision, action + 24)
        first = collision + 40
        # 3 instructions + 1 marker = 16 bytes -> 4 records = 20 bytes, already aligned.
        self.assertEqual(data[first:first + 20], bytes.fromhex('33ff000000' '0bf7003200' 'f7' '0800010001') + bytes(4))
        self.assertEqual(struct.unpack_from('>I', data, behavior)[0], first - 16)
        self.assertEqual(struct.unpack_from('>I', data, behavior + 8)[0], first + 20 - 16)
        self.assertEqual(behavior, first + 20 + 12)
        self.assertEqual(len(data) % 16, 0)
        # The legacy codec cannot explain the four-byte record fill.
        with self.assertRaises(ValueError):
            legacy.decode(data, allow_collisions=True)

    def test_other_fill_extents_rejected(self):
        record = controls()
        record['collisions'] = []
        # Minimal four-byte alignment (the legacy layout) is not the native rule.
        record['routes'][1]['event'] = 1
        data = codec.encode(record)
        old = {'format': legacy.FORMAT, 'routes': record['routes'], 'events': record['events'],
               'actions': record['actions'], 'programs': record['programs'], 'behaviors': record['behaviors']}
        minimal = legacy.encode(old)
        self.assertLess(len(minimal.rstrip(b'\0')), len(data.rstrip(b'\0')))
        with self.assertRaisesRegex(ValueError, 'native record rule'):
            codec.decode(minimal)
        behavior = struct.unpack_from('>I', data)[0]
        first = struct.unpack_from('>I', data, behavior)[0] + 16
        for offset in range(first + 16, first + 20):
            changed = bytearray(data)
            changed[offset] = 1
            with self.subTest(offset=offset), self.assertRaises(ValueError):
                codec.decode(bytes(changed))

    def test_trailing_zero_instruction_is_not_editable(self):
        record = controls()
        record['programs'][1].append(instruction(0))
        with self.assertRaisesRegex(ValueError, 'indistinguishable'):
            codec.encode(record)
        record['programs'][1][-1] = instruction(0, 4, 0, 4)  # A nonzero opcode-0 record is native data.
        self.assertEqual(codec.decode(codec.encode(record)), record)

    def test_unreferenced_event_stream_kept_and_stream_bounds_checked(self):
        record = controls()
        data = codec.encode(record)
        decoded = codec.decode(data)
        self.assertEqual(len(decoded['events']), 2)
        self.assertEqual({route['event'] for route in decoded['routes']}, {0, None})
        # An empty stream is one sentinel.
        record['events'].append([])
        self.assertEqual(codec.decode(codec.encode(record)), record)
        # A stream without its sentinel is rejected.
        action = struct.unpack_from('>I', data, 8)[0]
        changed = bytearray(data)
        struct.pack_into('>f', changed, action - 12, 20.0)
        with self.assertRaises(ValueError):
            codec.decode(bytes(changed))

    def test_unsupported_native_facts_rejected_in_both_directions(self):
        record = controls()
        data = codec.encode(record)
        behavior, collision, action, action_size = struct.unpack_from('>4I', data)
        stream = 16 + 3 * 8

        # Collision byte +33 (no native load): only the named unconsumed_33 field
        # writes it, present exactly when the stored byte is nonzero.
        self.assertEqual(data[collision + 33], 0)
        self.assertNotIn('unconsumed_33', codec.decode(data)['collisions'][0])
        changed = bytearray(data)
        changed[collision + 33] = 14
        decoded = codec.decode(bytes(changed))
        self.assertEqual(decoded['collisions'][0]['unconsumed_33'], 14)
        self.assertEqual(codec.encode(decoded), bytes(changed))
        for name, value in (('unread_33', 14), ('pad21', 14), ('byte_33', 14), ('unconsumed_33', 0),
                            ('unconsumed_33', 256), ('unconsumed_33', True)):
            edited = controls()
            edited['collisions'][0][name] = value
            with self.subTest(field=name, value=value), self.assertRaises(ValueError):
                codec.encode(edited)

        # A route pointer to a later record of a stream is the named event_record;
        # off the record grid or past the sentinel is refused.
        changed = bytearray(data)
        struct.pack_into('>I', changed, 16 + 8 + 4, stream + 24 + 12 - 16)
        decoded = codec.decode(bytes(changed))
        self.assertEqual(decoded['routes'][1], {'descriptor': 6, 'duration_index': 2, 'event': 1, 'event_record': 1})
        self.assertEqual(codec.encode(decoded), bytes(changed))
        for delta in (6, 30):
            changed = bytearray(data)
            struct.pack_into('>I', changed, 16 + 8 + 4, stream + 24 + delta - 16)
            with self.subTest(delta=delta), self.assertRaisesRegex(ValueError, 'not a record of an event stream'):
                codec.decode(bytes(changed))
        for route in ({'event': 1, 'event_record': 0}, {'event': 1, 'event_record': 3},
                      {'event': None, 'event_record': 1}, {'event': 1, 'event_first': 1}):
            edited = controls()
            edited['routes'][1].update(route)
            with self.subTest(route=route), self.assertRaises(ValueError):
                codec.encode(edited)

        # An action record the header does not link is not found by position
        # unless the caller names the reviewed fact.
        changed = bytearray(data)
        struct.pack_into('>II', changed, 8, 0, 0)
        with self.assertRaises(ValueError):
            codec.decode(bytes(changed))
        edited = controls()
        edited['action_table_linked'] = False
        with self.assertRaises(ValueError):
            codec.encode(edited)
        edited = controls()
        edited['unlinked_action_table'] = True
        with self.assertRaisesRegex(ValueError, 'not a reviewed fact'):
            codec.encode(edited)

        # A second program in one map-bounded region is not searched for
        # unless the caller names the reviewed fact.
        edited = controls()
        edited['programs'].append([instruction(8)])
        with self.assertRaisesRegex(ValueError, 'unreferenced'):
            codec.encode(edited)
        edited['behaviors'].append({'selector': 9, 'program': 2})
        two = bytearray(codec.encode(edited))
        self.assertEqual(codec.decode(bytes(two)), edited)
        map_offset = struct.unpack_from('>I', two)[0]
        # Drop the last binding: the map now bounds programs 1 and 2 as one region.
        two[map_offset + 24:map_offset + 32] = bytes(8)
        two[map_offset + 32:map_offset + 40] = bytes(8)
        with self.assertRaisesRegex(ValueError, 'native record rule'):
            codec.decode(bytes(two))
        self.assertFalse(hasattr(codec, 'FORMAT_EXTENDED'))
        with self.assertRaises(TypeError):
            codec.decode(data, extended=True)

    def test_unlinked_action_table_needs_the_named_fact(self):
        fact = ('unlinked_action_table',)
        linked = codec.encode(controls())
        stored = bytearray(linked)
        struct.pack_into('>II', stored, 8, 0, 0)
        stored = bytes(stored)
        record = codec.decode(stored, fact)
        self.assertEqual(record, {**controls(), 'unlinked_action_table': True})
        self.assertEqual(codec.encode(record, fact), stored)
        # Naming the fact does not change how a linked table is read.
        self.assertEqual(codec.decode(linked, fact), controls())
        self.assertEqual(codec.encode(controls(), fact), linked)
        # The record must be exactly one, directly between the last sentinel and the next section.
        for actions in ([], controls()['actions'] * 2):
            with self.assertRaisesRegex(ValueError, 'one record'):
                codec.encode({**record, 'actions': actions}, fact)
        with self.assertRaisesRegex(ValueError, 'one record'):
            codec.encode({**record, 'collisions': [], 'programs': [], 'behaviors': None}, fact)
        for value in (False, None, 1):
            with self.assertRaisesRegex(ValueError, 'not a reviewed fact'):
                codec.encode({**record, 'unlinked_action_table': value}, fact)
        without = controls()
        without['actions'] = []
        with self.assertRaises(ValueError):
            codec.decode(codec.encode(without), fact)
        action = struct.unpack_from('>I', linked, 8)[0]
        for offset in (1, 2, 3, 9, 22, 23):  # Bytes the action layout derives as zero.
            changed = bytearray(stored)
            changed[action + offset] = 1
            with self.subTest(offset=offset), self.assertRaises(ValueError):
                codec.decode(bytes(changed), fact)

    def test_unreferenced_program_needs_the_named_fact(self):
        fact = ('unreferenced_program',)
        record = controls()
        # Program 0 ends with the jump and nonempty fill; the new program 1 has no map record.
        record['programs'].insert(1, [instruction(0x33, 2), instruction(8, 0, 9, 0, 1)])
        for binding in record['behaviors']:
            binding['program'] *= 2
        stored = codec.encode(record, fact)
        self.assertEqual(codec.decode(stored, fact), record)
        with self.assertRaisesRegex(ValueError, 'unreferenced'):
            codec.encode(record)
        with self.assertRaises(ValueError):
            codec.decode(stored)
        # Naming the fact does not change how an ordinary entry is read.
        ordinary = codec.encode(controls())
        self.assertEqual(codec.encode(controls(), fact), ordinary)
        self.assertEqual(codec.decode(ordinary, fact), controls())
        # Two such programs, or one that no jump and fill separates, are refused.
        two = deepcopy(record)
        two['programs'].append([instruction(8)])
        no_jump, no_fill, first = deepcopy(record), deepcopy(record), deepcopy(record)
        no_jump['programs'][0][-1] = instruction(0x33, 1)
        no_fill['programs'][0] = [instruction(0x33, k) for k in (1, 2, 3)] + [instruction(8)]
        first['programs'][0], first['programs'][1] = first['programs'][1], first['programs'][0]
        for binding in first['behaviors']:
            binding['program'] = max(binding['program'], 1)
        for name, edited in (('two', two), ('no_jump', no_jump), ('no_fill', no_fill), ('first', first)):
            with self.subTest(name=name), self.assertRaises(ValueError):
                codec.encode(edited, fact)
        # A region that also reads as one ordinary program is not split.
        ambiguous = deepcopy(record)
        ambiguous['programs'][1] = [instruction(0x33, 2), instruction(8)]
        with self.assertRaisesRegex(ValueError, 'cannot be located'):
            codec.encode(ambiguous, fact)
        # The fill between the two programs and after the second one is derived.
        behavior = struct.unpack_from('>I', stored)[0]
        start = struct.unpack_from('>I', stored, behavior)[0] + 16
        for offset in (*range(16, 20), 30, 31):
            changed = bytearray(stored)
            changed[start + offset] = 1
            with self.subTest(offset=offset), self.assertRaises(ValueError):
                codec.decode(bytes(changed), fact)

    def test_absent_and_empty_behavior_maps_differ(self):
        record = controls()
        record.update(collisions=[], programs=[], behaviors=None)
        absent = codec.encode(record)
        self.assertEqual(struct.unpack_from('>I', absent)[0], 0)
        self.assertEqual(codec.decode(absent), record)
        record['behaviors'] = []
        empty = codec.encode(record)
        offset = struct.unpack_from('>I', empty)[0]
        self.assertEqual(offset, len(absent.rstrip(b'\0')) + 2)  # After the action table's two alignment bytes.
        self.assertEqual(empty[offset:offset + 8], bytes(8))
        self.assertEqual(codec.decode(empty), record)
        for invalid in ({'programs': [[instruction(8)]], 'behaviors': None},
                        {'collisions': controls()['collisions'], 'behaviors': None},
                        {'programs': [[instruction(8)]], 'behaviors': []}):
            with self.assertRaises(ValueError):
                codec.encode({**record, **invalid})

    def test_invalid_semantic_values_and_opaque_fields_rejected(self):
        cases = []
        for path in scalars(controls()):
            for value in (True, '1', None, -1, 2 ** 32, float('nan'), float('inf')):
                cases.append((path, value))
        for path, value in cases:
            record = controls()
            target = record
            for key in path[:-1]:
                target = target[key]
            if path[-1] == 'height' and value == -1 or path[-1] in ('state_3c', 'state_20', 'state_24') and value in (-1, 2 ** 32):
                continue
            target[path[-1]] = value
            with self.subTest(path=path, value=str(value)), self.assertRaises(ValueError):
                codec.encode(record)
        mutations = (
            lambda r: r.update(raw='00'),
            lambda r: r['routes'][0].update(descriptor=5),
            lambda r: r['routes'][0].update(descriptor=999),
            lambda r: r['routes'][0].update(event=2),
            lambda r: r['routes'][0].update(event_first=0),
            lambda r: r['events'][0][0].update(frame=900.0),
            lambda r: r['events'][0][0].update(opcode=256),
            lambda r: r['actions'][0]['phases'].pop(),
            lambda r: r['programs'][0].append({'marker': 0xf6}),
            lambda r: r['programs'][0].append({'opcode': 0xf7, 'parameters': [0, 0, 0, 0]}),
            lambda r: r['programs'][0].append({'opcode': 1, 'parameters': [0, 0, 0]}),
            lambda r: r['programs'][0].append({'opcode': 1, 'parameters': [0, 0, 0, 0], 'bytes': '00'}),
            lambda r: r['programs'].append([]),
            lambda r: r['behaviors'][0].update(program=2),
            lambda r: r['collisions'][0].update(unread_33=0),
            lambda r: r['collisions'][0].update(unconsumed_33=0),
            lambda r: r.update(action_table_linked=True),
            lambda r: r.update(format='animation-control-native-v1'),
            lambda r: r.update(format='animation-control-native-v2-extended'),
        )
        for index, change in enumerate(mutations):
            record = controls()
            change(record)
            with self.subTest(mutation=index), self.assertRaises(ValueError):
                codec.encode(record)
        for data in (b'', bytes(31), bytes(48), codec.encode(controls())[:-16], codec.encode(controls()) + bytes(16)):
            with self.assertRaises(ValueError):
                codec.decode(data)

    def test_field_mutations_change_only_native_fields(self):
        source = controls()
        original = codec.encode(source)
        for path in scalars(source):
            record = deepcopy(source)
            target = record
            for key in path[:-1]:
                target = target[key]
            name = next(key for key in reversed(path) if isinstance(key, str))
            step = 2 if name == 'descriptor' else 1.0 if isinstance(target[path[-1]], float) else 1
            target[path[-1]] += -step if target[path[-1]] == 255 else step
            changed = codec.encode(record)
            different = [k for k in range(len(original)) if changed[k] != original[k]]
            with self.subTest(path=path):
                self.assertEqual(len(changed), len(original))
                self.assertTrue(different)
                self.assertLessEqual(different[-1] - different[0], 3)
                self.assertEqual(codec.decode(changed), record)


FACTS_1 = ('unreferenced_event_stream', 'zero_event_record')
FACTS_3 = ('empty_behavior_map', 'zero_event_record')


def empty_map_controls():
    """Every stream referenced, no collisions or programs, and a present, empty map."""
    record = controls()
    record['routes'][1]['event'] = 1
    record.update(collisions=[], programs=[], behaviors=[])
    return record


class AnimationProgramEntrySetTests(unittest.TestCase):
    def test_reviewed_entry_sets(self):
        groups = (inputs.ENTRIES, inputs.collision_control_inputs.ENTRIES,
                  animation_control_build.BANKS[15])
        self.assertEqual([len(group) for group in groups], [54, 16, 82])
        self.assertEqual(len(set().union(*groups)), 152)  # Every stored bank-0F entry, each in one group.
        self.assertEqual(list(inputs.ENTRIES), sorted(inputs.ENTRIES))
        self.assertLessEqual(set(inputs.FACTS), set(inputs.ENTRIES))
        self.assertEqual(sorted(index for index, found in inputs.FACTS.items() if found == ('empty_behavior_map',)), [36, 48])
        self.assertEqual(sorted(index for index, found in inputs.FACTS.items() if 'unreferenced_event_stream' in found),
                         [0, 16, 52, 56, 58, 75, 81, 83, 88, 96, 128, 165])
        self.assertEqual(sorted(index for index, found in inputs.FACTS.items() if 'zero_event_record' in found), [0, 83, 128, 165])
        for fact in ('interior_event_record', 'unconsumed_collision_byte'):
            self.assertEqual(sorted(index for index, found in inputs.FACTS.items() if fact in found), [0, 128])
        self.assertEqual([index for index, found in inputs.FACTS.items() if 'unlinked_action_table' in found], [21])
        self.assertEqual([index for index, found in inputs.FACTS.items() if 'unreferenced_program' in found], [40, 119])
        self.assertEqual(sorted(inputs.NOTES), [21, 40, 119])
        self.assertEqual(len(inputs.FACTS), 17)


class AnimationProgramInputTests(unittest.TestCase):
    def setUp(self):
        self.sources = {'1': controls(), '3': empty_map_controls()}
        streams = {int(index): inputs.compress(codec.encode(record)) for index, record in self.sources.items()}
        table, payload, cursor = bytearray(4 * 8), bytearray(), 4 * 8
        self.offsets = {}
        for index in (1, 3):
            pad = (-cursor) % 8
            payload += bytes(pad) + streams[index]
            cursor += pad
            self.offsets[index] = cursor
            struct.pack_into('>II', table, index * 8, cursor, 0x10000000 | len(streams[index]))
            cursor += len(streams[index])
        struct.pack_into('>II', table, 0, 4 * 8, 0)
        self.backing = bytes(table + payload)
        self.streams = streams
        self.parent = {'bank': 15, 'rom_start': 0x100, 'rom_end': 0x100 + len(self.backing),
                       'original_sha256': hashlib.sha256(self.backing).hexdigest(), 'rom_ranges': []}
        for target, name, value in ((inputs, 'ENTRIES', (1, 3)),
                                    (inputs, 'FACTS', {1: FACTS_1, 3: FACTS_3}),
                                    (inputs.collision_control_inputs, 'ENTRIES', (2,))):
            patcher = patch.object(target, name, value)
            patcher.start()
            self.addCleanup(patcher.stop)

    def files(self):
        files = inputs.input_files(self.backing, self.parent)
        return json.loads(files['manifest.json']), json.loads(files['controls.json'])

    def test_sources_alone_rebuild_original_streams(self):
        manifest, records = self.files()
        self.assertEqual(records, self.sources)
        self.assertEqual(manifest['format'], codec.FORMAT)
        self.assertEqual(manifest['encoder'], inputs.rzip_bounded.ENCODER)
        self.assertEqual(manifest['notes'], {})
        self.assertTrue(all(set(row) == {'entry', 'offset', 'stored_size', 'decoded_size', 'sha256'}
                            for row in manifest['entries']))
        spans = inputs.encode_sources(manifest, records)
        self.assertEqual(spans, [(self.offsets[1], self.streams[1]), (self.offsets[3], self.streams[3])])
        for _, fresh in spans:
            size = struct.unpack_from('>I', fresh)[0]
            decoder = zlib.decompressobj(-15)
            self.assertEqual(len(decoder.decompress(fresh[4:]) + decoder.flush()), size)
            self.assertTrue(decoder.eof and not decoder.unused_data)

    def test_edited_or_reclassified_sources_rejected(self):
        manifest, records = self.files()
        edited = deepcopy(records)
        edited['1']['programs'][0][0]['parameters'][0] ^= 1
        with self.assertRaisesRegex(ValueError, 'no longer reconstruct'):
            inputs.encode_sources(manifest, edited)
        edited = deepcopy(records)
        edited['1']['routes'][1]['event'] = 1  # Every stream referenced: the reviewed fact disappears.
        with self.assertRaisesRegex(ValueError, 'facts differ'):
            inputs.encode_sources(manifest, edited)
        edited = deepcopy(records)
        edited['1']['events'][1][0]['frame'] = 1.0  # No all-zero event record any more.
        with self.assertRaisesRegex(ValueError, 'facts differ'):
            inputs.encode_sources(manifest, edited)
        edited = deepcopy(records)
        edited['3']['behaviors'] = None  # An absent map is a different native state.
        with self.assertRaisesRegex(ValueError, 'facts differ'):
            inputs.encode_sources(manifest, edited)
        edited = deepcopy(records)
        edited['1'], edited['3'] = edited['3'], edited['1']
        with self.assertRaisesRegex(ValueError, 'facts differ'):
            inputs.encode_sources(manifest, edited)
        edited = deepcopy(records)
        edited['1']['collisions'][0]['unread_33'] = 14
        with self.assertRaisesRegex(ValueError, 'unknown or missing fields'):
            inputs.encode_sources(manifest, edited)
        edited = deepcopy(records)
        edited['1']['collisions'][0]['unconsumed_33'] = 14  # Valid storage, but not a reviewed fact of this entry.
        with self.assertRaisesRegex(ValueError, 'facts differ'):
            inputs.encode_sources(manifest, edited)
        edited = deepcopy(records)
        edited['1']['unlinked_action_table'] = True  # Reviewed for entry 21 only.
        with self.assertRaisesRegex(ValueError, 'not a reviewed fact'):
            inputs.encode_sources(manifest, edited)
        edited = deepcopy(records)
        edited['1']['programs'].append([instruction(8)])  # Reviewed for entries 40 and 119 only.
        with self.assertRaisesRegex(ValueError, 'unreferenced behavior program'):
            inputs.encode_sources(manifest, edited)
        edited = deepcopy(records)
        edited['1']['format'] = 'animation-control-native-v2-extended'
        with self.assertRaisesRegex(ValueError, 'unsupported animation control format'):
            inputs.encode_sources(manifest, edited)
        for broken in ({}, {'1': records['1']}, {**records, '5': records['1']}, []):
            with self.assertRaisesRegex(ValueError, 'entry set changed'):
                inputs.encode_sources(manifest, broken)
        for change in ({'encoder': {'level': 6, 'window_bits': -15}}, {'format': 'animation-control-native-v2-extended'},
                       {'entries': manifest['entries'][:1]}):
            with self.assertRaisesRegex(ValueError, 'entry set changed'):
                inputs.encode_sources({**manifest, **change}, records)

    def test_reviewed_bank_contract(self):
        with self.assertRaisesRegex(ValueError, 'reviewed bank'):
            inputs.reviewed(self.backing + b'\0', self.parent)
        start = self.parent['rom_start'] + self.offsets[1]
        with self.assertRaisesRegex(ValueError, 'overlaps'):
            inputs.reviewed(self.backing, {**self.parent, 'rom_ranges': [[start + 4, start + 8]]})
        for target, name, value in ((inputs.collision_control_inputs, 'ENTRIES', (3,)),
                                    (inputs, 'ENTRIES', (3, 1)),
                                    (inputs, 'FACTS', {1: FACTS_1, 3: FACTS_3, 4: ()})):
            with self.subTest(name=name), patch.object(target, name, value):
                with self.assertRaisesRegex(ValueError, 'overlap'):
                    inputs.reviewed(self.backing, self.parent)
        for facts in ({1: FACTS_1}, {1: ('unreferenced_event_stream',), 3: FACTS_3}):
            with patch.object(inputs, 'FACTS', facts):
                with self.assertRaisesRegex(ValueError, 'facts differ'):
                    inputs.reviewed(self.backing, self.parent)
        # A stream that is not the fresh bounded-DEFLATE output is rejected.
        other = zlib.compressobj(level=1, wbits=-15)
        data = codec.encode(self.sources['1'])
        stream = struct.pack('>I', len(data)) + other.compress(data) + other.flush()
        self.assertNotEqual(stream, self.streams[1])
        backing = bytearray(self.backing[:self.offsets[1]] + stream)
        struct.pack_into('>II', backing, 8, self.offsets[1], 0x10000000 | len(stream))
        struct.pack_into('>II', backing, 24, 0, 0)
        parent = {**self.parent, 'original_sha256': hashlib.sha256(backing).hexdigest()}
        with patch.object(inputs, 'ENTRIES', (1,)), patch.object(inputs, 'FACTS', {1: FACTS_1}):
            with self.assertRaisesRegex(ValueError, 'original compression'):
                inputs.reviewed(bytes(backing), parent)

    def test_dispatch_table_evidence(self):
        table = bytearray(40)
        for slot, handler in inputs.DISPATCH_SLOTS:
            struct.pack_into('>I', table, slot * 4, handler)
        base = inputs.DISPATCH_TABLE - 16
        data = bytes(16) + bytes(table)
        self.assertEqual([row['opcode'] for row in inputs.verify_dispatch(data, base)], [0, 8])
        changed = bytearray(data)
        changed[16 + 8 * 4 + 3] ^= 4
        for broken in (bytes(changed), data[:-8], b''):
            with self.assertRaisesRegex(ValueError, 'handler evidence changed'):
                inputs.verify_dispatch(broken, base)
        with self.assertRaises(ValueError):
            inputs.verify_dispatch(data, inputs.DISPATCH_TABLE + 4)


@unittest.skipUnless((ROOT / 'roms/baserom.us.z64').is_file(), 'owned US ROM unavailable')
class AnimationProgramRulingRomTests(unittest.TestCase):
    """The entries credited by the maintainer ruling of 2026-12-24."""
    @classmethod
    def setUpClass(cls):
        rom, cls.parent, _ = animation_control_build.reviewed_bank(15, ROOT)
        cls.backing = rom[cls.parent['rom_start']:cls.parent['rom_end']]
        cls.manifest, cls.records = inputs.reviewed(cls.backing, cls.parent)

    def stored(self, index):
        offset, word = struct.unpack_from('>II', self.backing, index * 8)
        return self.backing[offset:offset + (word & 0xfffffff)]

    def payload(self, index):
        return inputs.rzip_archive.decode_rzip_chunk(self.stored(index)).data

    def test_entry_21_holds_one_unlinked_action_record(self):
        stored, data, record = self.stored(21), self.payload(21), self.records['21']
        self.assertEqual((len(stored), len(data)), (712, 2032))
        self.assertEqual(inputs.checked_record(21, record), data)
        self.assertEqual(inputs.compress(data), stored)
        self.assertIs(record['unlinked_action_table'], True)
        self.assertEqual(struct.unpack_from('>4I', data)[1:], (1220, 0, 0))
        # With the two header words set the entry is an ordinary one with one action record.
        linked = bytearray(data)
        struct.pack_into('>II', linked, 8, 1196, 24)
        ordinary = codec.decode(bytes(linked))
        self.assertEqual({**ordinary, 'unlinked_action_table': True}, record)
        for index in (7, 8, 10):
            other = self.payload(index)
            at, size = struct.unpack_from('>II', other, 8)
            self.assertEqual(other[at:at + size], data[1196:1220])
        with self.assertRaises(ValueError):
            codec.decode(data)
        with self.assertRaisesRegex(ValueError, 'not a reviewed fact'):
            inputs.checked_record(22, record)
        self.assertIn('no code was found', self.manifest['notes']['21'])

    def test_entries_40_and_119_hold_one_unreferenced_program(self):
        self.assertEqual(self.stored(40), self.stored(119))
        self.assertEqual(self.records['40'], self.records['119'])
        for index in (40, 119):
            stored, data, record = self.stored(index), self.payload(index), self.records[str(index)]
            self.assertEqual((len(stored), len(data)), (503, 1280))
            self.assertEqual(inputs.checked_record(index, record), data)
            self.assertEqual(inputs.compress(data), stored)
            used = {binding['program'] for binding in record['behaviors']}
            extra = set(range(len(record['programs']))) - used
            self.assertEqual((len(record['programs']), len(extra)), (17, 1))
            program = record['programs'][extra.pop()]
            self.assertEqual((sum('opcode' in item for item in program), sum('marker' in item for item in program)), (10, 1))
            out = bytearray()
            codec.encode_program(out, program)
            self.assertEqual(bytes(out), data[688:744])
            # Nothing in the entry holds its offset, from the file start or from the route base.
            for value in (688, 672):
                self.assertNotIn(value, struct.unpack('>640H', data))
            with self.assertRaises(ValueError):
                codec.decode(data)
            with self.assertRaisesRegex(ValueError, 'unreferenced behavior program'):
                inputs.checked_record(41, record)
            self.assertIn('no code was found', self.manifest['notes'][str(index)])


if __name__ == '__main__':
    unittest.main()
