from copy import deepcopy
import struct
import unittest

from scripts import model_assets, model_unreferenced_normals as codec
from test_model_bundle_build import bundle_payload as regular_bundle_payload, surface_payload
from test_model_extended_build import normal_surface_payload


def unreferenced_payload(*, primary=True):
    """One three-vertex load, a declared zero 32-slot table and no DC38000E command."""
    raw = surface_payload()
    header = list(struct.unpack_from('>10I', raw))
    end = header[0] + header[1]
    surface = raw[end:-4]
    header[2:4] = [end, 64]
    header[4] = end + 64
    if not primary:
        header[5] -= 8
        surface = surface[8:]
    return struct.pack('>10I', *header) + raw[40:end] + bytes(64) + surface + bytes(4)


def two_load_payload():
    """A child with two vertex loads: slots 0..2, then slots 1..3."""
    vertices = surface_payload()[40:88] + struct.pack('>hhhHhh4B', 10, 10, 0, 0, 0, 0, 255, 255, 255, 255)
    commands = [(0x01003006, 0x01000000), (0x05000204, 0), (0x01003008, 0x01000010), (0x05020406, 0),
                (0xDF000000, 0)]
    display = b''.join(struct.pack('>II', *row) for row in commands)
    start = 40 + len(vertices)
    end = start + len(display)
    return (struct.pack('>10I', start, len(display), end, 128, 0, 0, 0, 0, 0, 0x80000000)
            + vertices + display + bytes(128))


AUTHORED_PAIRS = [[48, 37], [-59, -7], [127, -128]]


def authored_payload(*, primary=False):
    """The unreferenced table with authored pairs in its three loaded slots (entry-34 shape)."""
    raw = bytearray(unreferenced_payload(primary=primary))
    table = struct.unpack_from('>I', raw, 8)[0]
    for slot, pair in enumerate(AUTHORED_PAIRS):
        struct.pack_into('>bb', raw, table + 2 * slot, *pair)
    return bytes(raw)


def bundle_payload(child=None):
    primary = unreferenced_payload()
    child = unreferenced_payload(primary=False) if child is None else child
    end = 40 + len(primary)
    return (struct.pack('>10I', 40, len(primary), end, 0, end, 0, end, 0, end, len(child) | 0x80000000)
            + primary + child)


class UnreferencedNormalCodecTests(unittest.TestCase):
    def test_roundtrip_types_one_zero_pair_per_loaded_slot_and_rejects_any_nonzero_pair(self):
        raw = bundle_payload(); source = codec.decode(raw)
        self.assertEqual(codec.encode(source), raw)
        self.assertEqual([row and row['format'] for row in source['segments']],
                         [codec.MODEL_FORMAT, None, None, None, codec.MODEL_FORMAT])
        for index in (0, 4):
            model = source['segments'][index]
            self.assertEqual(model['primary'], index == 0)
            self.assertEqual(model['normal_xy_s8'], [[[0, 0]] * 3])
            self.assertEqual(len(model['surface_header']), 2 if index == 0 else 0)
            table = source['descriptors'][index][0] + model['header_words'][2]
            self.assertFalse(any(raw[table:table + 64]))
            for slot in range(3):
                for component in (0, 1):
                    for value in (1, -1, 127, False, 0.0, None):
                        changed = deepcopy(source); changed['segments'][index]['normal_xy_s8'][0][slot][component] = value
                        with self.assertRaisesRegex(ValueError, 'not zero'): codec.encode(changed)
            # Every byte of the declared table, loaded slot or not, must be zero.
            for at in range(64):
                changed = bytearray(raw); changed[table + at] = 1
                with self.assertRaisesRegex(ValueError, 'not zero'): codec.decode(bytes(changed))
            # A typed geometry field still moves exactly its own bytes.
            changed = deepcopy(source); changed['segments'][index]['vertices'][1][0] += 1
            packed = codec.encode(changed); start = source['descriptors'][index][0] + 40 + 16
            self.assertTrue(all(start <= i < start + 2 for i, (a, b) in enumerate(zip(raw, packed)) if a != b))
            self.assertNotEqual(packed, raw); self.assertEqual(codec.decode(packed), changed)

    def test_one_zero_table_per_vertex_load_follows_each_loads_cache_slots(self):
        child = two_load_payload(); raw = bundle_payload(child); source = codec.decode(raw)
        self.assertEqual(codec.encode(source), raw)
        model = source['segments'][4]
        self.assertEqual(codec.vertex_loads(model['display_commands']), [(0, 3), (1, 4)])
        self.assertEqual(model['normal_xy_s8'], [[[0, 0]] * 3, [[0, 0]] * 3])
        self.assertEqual(model['header_words'][3], 128)
        table = source['descriptors'][4][0] + model['header_words'][2] + 64
        changed = bytearray(raw); changed[table + 2 * 1 + 1] = 0xF7
        with self.assertRaisesRegex(ValueError, 'not zero'): codec.decode(bytes(changed))
        changed = deepcopy(source); changed['segments'][4]['normal_xy_s8'][1][0][1] = -9
        with self.assertRaisesRegex(ValueError, 'not zero'): codec.encode(changed)
        changed = deepcopy(source); changed['segments'][4]['normal_xy_s8'].pop()
        with self.assertRaises(ValueError): codec.encode(changed)

    def test_nonzero_tables_selected_tables_and_wrong_extents_are_rejected(self):
        for primary in (True, False):
            raw = unreferenced_payload(primary=primary)
            header = list(struct.unpack_from('>10I', raw))
            self.assertEqual(codec.model_encode(codec.model_decode(raw, primary=primary)), raw)
            cases = []
            changed = bytearray(raw); changed[header[2]] = 1; cases.append(changed)              # loaded slot 0
            changed = bytearray(raw); changed[header[2] + 2 * 3] = 1; cases.append(changed)      # slot 3 not loaded
            changed = bytearray(raw); changed[header[2] + 63] = 1; cases.append(changed)
            for word, value in ((2, header[2] + 8), (3, 128), (3, 32), (8, 4), (9, 0)):
                changed = bytearray(raw); struct.pack_into('>I', changed, 4 * word, value); cases.append(changed)
            changed = bytearray(raw); changed[-1] = 1; cases.append(changed)
            cases.append(raw + bytes(16))
            for changed in cases:
                with self.assertRaises(ValueError): codec.model_decode(bytes(changed), primary=primary)
        selected = normal_surface_payload()
        self.assertFalse(codec.is_unreferenced(selected))
        with self.assertRaisesRegex(ValueError, 'selects a normal table'):
            codec.model_decode(selected, primary=True)
        with self.assertRaisesRegex(ValueError, 'no unreferenced normal table'):
            codec.decode(regular_bundle_payload())

    def test_schema_counts_roles_and_unknown_fields_are_rejected(self):
        source = codec.decode(bundle_payload())
        cases = []
        for field, value in [('format', 'model-bundle'), ('segments', [None] * 5), ('opaque', [])]:
            cases.append(dict(source, **{field: value}))
        for field, value in [('normal_xy_s8', []), ('normal_xy_s8', [[[0, 0]] * 2]), ('normal_xy_s8', [[[0, 0]] * 32]),
                             ('normal_xy_s8', [[[0, 128], [0, 0], [0, 0]]]), ('normal_xy_s8', [[[0, 1], [0, 0], [0, 0]]]),
                             ('normal_xy_s8', [[[0, 0, 0], [0, 0], [0, 0]]]), ('normal_xy_s8', [[0, 0, 0]]),
                             ('normal_xy_s8', [[[0, False], [0, 0], [0, 0]]]), ('vertices', []),
                             ('header_words', [0] * 10), ('zero_suffix_bytes', 2), ('opaque', [])]:
            changed = deepcopy(source); changed['segments'][4][field] = value; cases.append(changed)
        changed = deepcopy(source); changed['segments'][0]['primary'] = False; cases.append(changed)
        changed = deepcopy(source); changed['segments'][4]['primary'] = True; cases.append(changed)
        changed = deepcopy(source); changed['segments'][0]['surface_header'][1] = 6; cases.append(changed)
        changed = deepcopy(source); changed['descriptors'][4][0] += 8; cases.append(changed)
        changed = deepcopy(source)
        changed['segments'][4]['display_commands'][0] = [model_assets.CHARACTER_CUSTOM_MOVEMEM_COMMAND, 0]
        cases.append(changed)
        for changed in cases:
            with self.assertRaises(ValueError): codec.encode(changed)



class UnconsumedNormalPairTests(unittest.TestCase):
    """RULING 4 (2026-12-20): entry 34's authored pairs as the named unconsumed field."""

    def test_authored_pairs_need_the_named_field_and_round_trip(self):
        raw = bundle_payload(authored_payload())
        with self.assertRaisesRegex(ValueError, 'not zero'): codec.decode(raw)
        source = codec.decode(raw, unconsumed=True)
        self.assertEqual(codec.encode(source, unconsumed=True), raw)
        model = source['segments'][4]
        self.assertNotIn('normal_xy_s8', model)
        self.assertEqual(model[codec.UNCONSUMED_FIELD], [AUTHORED_PAIRS])
        self.assertEqual(source['segments'][0][codec.UNCONSUMED_FIELD], [[[0, 0]] * 3])
        # The strict schema and the unconsumed schema never accept each other's source.
        with self.assertRaises(ValueError): codec.encode(source)
        with self.assertRaises(ValueError): codec.encode(codec.decode(bundle_payload()), unconsumed=True)

    def test_every_pair_edit_changes_only_its_own_byte(self):
        raw = bundle_payload(authored_payload()); source = codec.decode(raw, unconsumed=True)
        table = source['descriptors'][4][0] + source['segments'][4]['header_words'][2]
        for slot in range(3):
            for component in (0, 1):
                for value in (0, 1, -1, 127, -128):
                    changed = deepcopy(source)
                    changed['segments'][4][codec.UNCONSUMED_FIELD][0][slot][component] = value
                    packed = codec.encode(changed, unconsumed=True)
                    self.assertEqual(codec.decode(packed, unconsumed=True), changed)
                    differ = [i for i, (a, b) in enumerate(zip(raw, packed)) if a != b]
                    self.assertTrue(set(differ) <= {table + 2 * slot + component})
                    self.assertEqual(packed[table + 2 * slot + component], value & 255)
                for value in (128, -129, True, 0.0, None, '1'):
                    changed = deepcopy(source)
                    changed['segments'][4][codec.UNCONSUMED_FIELD][0][slot][component] = value
                    with self.assertRaises(ValueError): codec.encode(changed, unconsumed=True)
        for value in ([], [AUTHORED_PAIRS[:2]], [AUTHORED_PAIRS + [[0, 0]]], [[[0, 0, 0]] * 3], [[0, 0, 0]]):
            changed = deepcopy(source); changed['segments'][4][codec.UNCONSUMED_FIELD] = value
            with self.assertRaises(ValueError): codec.encode(changed, unconsumed=True)

    def test_nonzero_bytes_outside_the_named_field_are_still_rejected(self):
        raw = bundle_payload(authored_payload()); source = codec.decode(raw, unconsumed=True)
        start = source['descriptors'][4][0]; model = source['segments'][4]
        table = start + model['header_words'][2]
        for at in range(6, 64):          # slots 3..31 are not loaded
            changed = bytearray(raw); changed[table + at] = 1
            with self.assertRaisesRegex(ValueError, 'outside the vertex load'):
                codec.decode(bytes(changed), unconsumed=True)
        changed = bytearray(raw); changed[-1] = 1  # child zero suffix
        with self.assertRaises(ValueError): codec.decode(bytes(changed), unconsumed=True)
        changed = deepcopy(source); changed['segments'][4]['zero_suffix_bytes'] = 2
        with self.assertRaises(ValueError): codec.encode(changed, unconsumed=True)
        changed = deepcopy(source); changed['segments'][4]['opaque'] = []
        with self.assertRaises(ValueError): codec.encode(changed, unconsumed=True)
        changed = deepcopy(source); changed['segments'][4]['normal_xy_s8'] = [[[0, 0]] * 3]
        with self.assertRaises(ValueError): codec.encode(changed, unconsumed=True)
        # Without the ruling's flag the same bytes stay rejected, as for entries 5, 8, 32 and 37.
        for primary in (True, False):
            with self.assertRaisesRegex(ValueError, 'not zero'):
                codec.model_decode(authored_payload(primary=primary), primary=primary)


if __name__ == '__main__':
    unittest.main()
