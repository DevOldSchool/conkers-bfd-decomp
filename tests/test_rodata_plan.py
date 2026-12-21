import json
import struct
import sys
from pathlib import Path
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import rodata_plan as plan
from candidate_tables import Object32
from test_candidate_tables import object_fixture


class RodataPlanTests(unittest.TestCase):
    def test_missing_size_enforces_source_unit_span(self):
        name = "func_test"
        us = dict(symbol=name, vram="0x15000000")
        entry = dict(symbol=name, overlay="game", regions=dict(us=us))
        unit = dict(functions=[name], regions=dict(us=dict(start="0x100", end="0x120")))
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            progress = root / "progress"
            progress.mkdir()
            (progress / "functions.json").write_text(json.dumps(dict(functions=[entry])))
            (progress / "source_units.json").write_text(json.dumps(dict(source_units=[unit])))
            obj = mock.Mock(sections={1: (0, 1, 4)})
            obj.section.return_value = bytes(36)
            archive = (mock.Mock(code=b""), {"game_vram": us["vram"]}, "")
            with mock.patch.object(plan.diff, "ROOT", root), \
                    mock.patch.object(plan, "Object32", return_value=obj), \
                    mock.patch.object(plan.linked_aliases, "game_rodata", return_value=2), \
                    mock.patch.object(plan.rom_span, "game_archive", return_value=archive):
                for size, error in [(32, "outside GAME text"), (36, "unsupported function extent")]:
                    obj.non_section_symbols = [(name, 0, size, 1)]
                    with self.subTest(size=size), self.assertRaisesRegex(ValueError, error):
                        plan.plan(root, entry, mock.Mock())

    def test_table_relocated_from_nonzero_origin(self):
        obj = Object32(object_fixture())
        data, cases = plan.relocate(obj, 2, 1, 32, 32, 0x15000000)
        self.assertEqual({4, 8}, cases)
        self.assertEqual(struct.pack(">III", 0, 0x15000010, 0x15000014), data)
        raw = struct.pack(">III", 0x3C01800A, 0, 0x8C22BBFC)
        pairs = plan.references(obj, 2, 1, 32, 32, raw)
        self.assertEqual([(0, 8, 4, 0x8009BBFC)], pairs)

    def test_rejects_unsupported_or_external_case(self):
        obj = Object32(object_fixture())
        with self.assertRaisesRegex(ValueError, "outside candidate"):
            plan.relocate(obj, 2, 1, 32, 16, 0x15000000)
        obj.relocations[2, 4] = (5, obj.relocations[2, 4][1])
        with self.assertRaisesRegex(ValueError, "unsupported"):
            plan.relocate(obj, 2, 1, 32, 32, 0x15000000)

    def test_unpaired_and_shifted_operands(self):
        obj = Object32(object_fixture())
        self.assertEqual([(0, 8, 4, None)], plan.references(obj, 2, 1, 32, 32, bytes(32)))
        del obj.relocations[1, 40]
        with self.assertRaisesRegex(ValueError, "complete"):
            plan.references(obj, 2, 1, 32, 32, bytes(32))

    def test_existing_split_pool_shifted_by_new_constants(self):
        payload = b"AAAABBBBCCCC"
        self.assertEqual([(0, 4, 100), (4, 4, 104), (8, 4, 108)],
                         plan.propose(payload, set(), [(0, 4, 4, 104)], payload, 100,
                                      [(0, 4, 100), (4, 4, 108)]))

    def test_reviewed_extent_wins_over_accidentally_equal_zero_tail(self):
        data = b"AAAABBBBCCCC" + bytes(4)
        self.assertEqual([(0, 8, 100), (8, 4, 108)],
                         plan.propose(data, {0, 4}, [(0, 4, 0, 100)], data, 100, [(0, 12, 100)]))

    def test_split_range_and_alignment(self):
        data = b"AAAABBBBCCCC" + bytes(4)
        rom = b"AAAABBBBxxxxCCCCZZZZ"
        self.assertEqual([(0, 4, 100), (4, 4, 104), (8, 4, 112)],
                         plan.propose(data, {4}, [(0, 4, 0, 100)], rom, 100, [(0, 4, 112)]))

    def test_missing_conflicting_and_overlapping_anchors(self):
        for pairs, reason in [([], "no aligned"), ([(0, 4, 0, 100), (8, 12, 0, 104)], "conflicting"),
                              ([(0, 4, 0, 100), (8, 12, 4, 100)], "overlapping")]:
            with self.subTest(reason=reason), self.assertRaisesRegex(ValueError, reason):
                plan.propose(bytes(8), set(), pairs, bytes(8), 100, [])

    def test_bad_bytes_or_referenced_tail_fail_closed(self):
        for payload in (b"AAAAXXXX", b"AAAA" + bytes(4)):
            with self.assertRaisesRegex(ValueError, "differs"):
                plan.propose(payload, set(), [(0, 4, 0, 100), (8, 12, 4, None)], b"AAAABBBB", 100, [])
