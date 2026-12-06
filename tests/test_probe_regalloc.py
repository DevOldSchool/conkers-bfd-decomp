"""Parsing of uopt's register-allocation listings into the `probe --regalloc` report.

The fixtures under ``tests/fixtures/regalloc`` are the listings the diagnostic
uopt wrote for ``regalloc_fixture.c`` at debug levels 4, 5 and 6 (pinned flags
without the project includes), with trailing whitespace removed.
"""

from __future__ import annotations

from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'scripts'))
import probe_report

FIXTURES = ROOT / 'tests' / 'fixtures' / 'regalloc'
# Frame-top offsets of the fixture's parameters and locals, as .mdebug records them.
NAMES = {
    'fixture_calls': {('P', 0): 'list', ('P', 4): 'count', ('P', 8): 'scale', ('M', -4): 'total', ('M', -8): 'i'},
    'fixture_leaf': {('P', 0): 'values', ('P', 4): 'first', ('P', 8): 'second', ('M', -4): 'low', ('M', -8): 'high'},
}


def section(level: int, symbol: str) -> str:
    return probe_report.function_section((FIXTURES / f'zdbug{level}.lst').read_text(encoding='utf-8'), symbol)


def variables(symbol: str):
    return lambda memory, _block, offset: NAMES[symbol].get((memory, offset))


def report(symbol: str) -> list[str]:
    ranges = probe_report.live_ranges(section(5, symbol))
    decisions, splits = probe_report.colouring_decisions(section(6, symbol))
    return probe_report.regalloc_lines(ranges, decisions, splits, probe_report.ichain_table(section(5, symbol)),
                                       probe_report.loop_depths(section(5, symbol)), variables(symbol),
                                       {3: 'D_table'})


class RegisterNameTests(unittest.TestCase):
    def test_integer_registers_follow_uopt_numbering(self):
        self.assertEqual([probe_report.uopt_register(index) for index in range(1, 14)],
                         ['v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 'ra'])
        self.assertEqual([probe_report.uopt_register(index) for index in range(14, 24)],
                         ['s0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 'fp', 'ra'])

    def test_float_registers_follow_the_integer_ones(self):
        self.assertEqual([probe_report.uopt_register(index) for index in range(24, 36)],
                         ['f0', 'f2', 'f12', 'f14', 'f16', 'f18', 'f20', 'f22', 'f24', 'f26', 'f28', 'f30'])

    def test_code_generator_temporaries_are_never_allocated(self):
        self.assertFalse({'t6', 't7', 't8', 't9', 'f4', 'f6', 'f8', 'f10'} & set(probe_report.UOPT_REGISTERS))

    def test_no_register_and_unknown_indices(self):
        self.assertEqual(probe_report.uopt_register(0), '')
        self.assertEqual(probe_report.uopt_register(-1), '')
        self.assertEqual(probe_report.uopt_register(36), 'r36')


class PriorityArithmeticTests(unittest.TestCase):
    def test_block_count_is_compressed_above_two(self):
        self.assertEqual([probe_report.compressed_blocks(count) for count in (1, 2, 3, 5, 6, 9, 10, 13, 31, 34)],
                         [1, 2, 2, 2, 3, 3, 4, 4, 9, 10])

    def test_first_use_cost_is_a_quarter_per_block_with_bounds(self):
        self.assertEqual([probe_report.first_use_cost(blocks) for blocks in (3, 16, 34, 100, 400)],
                         [4.0, 4.0, 8.5, 25.0, 60.0])

    def test_bit_sets_expand_ranges(self):
        self.assertEqual(probe_report.bit_set('   2,   4,   7..   9'), [2, 4, 7, 8, 9])
        self.assertEqual(probe_report.bit_set(''), [])


class ListingTests(unittest.TestCase):
    def test_section_is_cut_to_one_function(self):
        text = section(5, 'fixture_leaf')
        self.assertIn('flow graph for fixture_leaf', text)
        self.assertNotIn('fixture_calls', text)

    def test_unknown_function_is_reported(self):
        with self.assertRaisesRegex(ValueError, 'func_missing is not in the uopt listing'):
            section(5, 'func_missing')

    def test_truncated_listing_is_reported(self):
        text = (FIXTURES / 'zdbug5.lst').read_text(encoding='utf-8')
        cut = text[:text.index('REEMISSION OF fixture_leaf')]
        with self.assertRaisesRegex(ValueError, 'ends inside fixture_leaf'):
            probe_report.function_section(cut, 'fixture_leaf')

    def test_live_ranges_carry_register_priority_and_units(self):
        ranges = {entry.bit: entry for entry in probe_report.live_ranges(section(5, 'fixture_calls'))}
        index = ranges[3]
        self.assertEqual((index.register, index.priority, index.references, index.blocks, index.divisor),
                         (14, 20.5, 5, 4, 2))
        self.assertEqual([(unit.block, unit.loads, unit.stores, unit.hint) for unit in index.units],
                         [(0, 0, 1, 0), (2, 1, 0, 4), (3, 2, 1, 0)])
        self.assertEqual(index.reaching, [1])
        self.assertEqual([probe_report.uopt_register(value) for value in index.forbidden], ['v0', 'a0', 'a1', 'a2'])
        self.assertEqual(len(index.interferes), 5)
        self.assertTrue(index.has_store)

    def test_reload_penalty_and_constant_value_are_read(self):
        ranges = {entry.bit: entry for entry in probe_report.live_ranges(section(5, 'fixture_calls'))}
        constant = ranges[35]
        self.assertEqual(constant.constant, '74565')
        self.assertEqual([(unit.block, unit.reload, unit.save) for unit in constant.units],
                         [(2, True, False), (3, False, False)])
        address = next(entry for entry in ranges.values() if entry.constant == '3 0')
        self.assertEqual(address.register, -1)

    def test_loop_depths_cover_every_block(self):
        depths = probe_report.loop_depths(section(5, 'fixture_calls'))
        self.assertEqual(len(depths), 8)
        self.assertEqual({block for block, depth in depths.items() if depth == 2}, {2, 3})

    def test_colouring_order_and_register_come_from_level_six(self):
        decisions, splits = probe_report.colouring_decisions(section(6, 'fixture_calls'))
        coloured = [(decision.bit, probe_report.uopt_register(decision.register), decision.constrained)
                    for decision in decisions if decision.register]
        self.assertEqual(coloured, [(3, 's0', True), (0, 's1', True), (10, 's2', True), (17, 's3', True),
                                    (35, 's4', True), (6, 's5', True)])
        self.assertEqual([(decision.bit, decision.reason) for decision in decisions if not decision.register],
                         [(36, '-ve save')])
        self.assertEqual(splits, {})

    def test_leaf_function_is_coloured_unconstrained_in_bit_order(self):
        decisions, _splits = probe_report.colouring_decisions(section(6, 'fixture_leaf'))
        self.assertEqual([(decision.bit, probe_report.uopt_register(decision.register), decision.constrained)
                          for decision in decisions],
                         [(0, 'f2', False), (2, 'a0', False), (4, 'a1', False), (10, 'f12', False), (12, 'a2', False)])

    def test_splits_and_reasons_are_parsed(self):
        text = ('live range 103:  103 split out  117\n'
                ' 103:  103 not colored (-ve save)\n'
                ' 103:  117 assigned (constrained)   7\n'
                '  12:   12 not colored, not splittable\n')
        decisions, splits = probe_report.colouring_decisions(text)
        self.assertEqual(splits, {117: 103})
        self.assertEqual([(d.order, d.origin, d.bit, d.register, d.reason) for d in decisions],
                         [(1, 103, 103, 0, '-ve save'), (2, 103, 117, 7, ''), (3, 12, 12, 0, 'not splittable')])


class DescriptionTests(unittest.TestCase):
    def describe(self, symbol: str, bit: int) -> str:
        table = probe_report.ichain_table(section(5, symbol))
        key = next(key for key, row in table.items() if row.bit == bit)
        return probe_report.describe(key, table, {}, variables(symbol))

    def test_variables_are_named_by_frame_offset(self):
        self.assertEqual(self.describe('fixture_calls', 0), 'total')
        self.assertEqual(self.describe('fixture_calls', 6), 'count')
        self.assertEqual(self.describe('fixture_leaf', 10), 'high')

    def test_unresolved_variables_keep_memory_type_and_offset(self):
        table = probe_report.ichain_table(section(5, 'fixture_calls'))
        key = next(key for key, row in table.items() if row.bit == 3)
        self.assertEqual(probe_report.describe(key, table, {}, lambda *_: None), 'M-8')

    def test_register_variables_are_named_as_registers(self):
        self.assertEqual(self.describe('fixture_calls', 14), '$v0')
        self.assertEqual(self.describe('fixture_leaf', 21), '$f0')

    def test_operations_show_their_operands(self):
        table = {
            '5|0': probe_report.Ichain('5|0', 0, 'isvar', 'P    4     4vreg'),
            '7|0': probe_report.Ichain('7|0', 2, 'isop', 'uilod{   5|0}'),
            '9|1': probe_report.Ichain('9|1', 3, 'isop', 'uadd{   7|0} {  11|0}'),
            '12|0': probe_report.Ichain('12|0', 4, 'isop', 'umpy{   9|1} {   9|1}'),
        }
        names = lambda memory, _block, offset: 'arg1' if (memory, offset) == ('P', 4) else None
        self.assertEqual(probe_report.describe('7|0', table, {}, names), 'ilod(arg1)')
        self.assertEqual(probe_report.describe('9|1', table, {'11|0': 'const 0x40'}, names),
                         'add(ilod(arg1), const 0x40)')
        self.assertEqual(probe_report.describe('12|0', table, {}, names), 'mpy(add(e7, e11), add(e7, e11))')
        self.assertEqual(probe_report.describe('30|2', table, {}, names), 'e30.2')

    def test_constants_are_integers_reals_or_addresses(self):
        symbols = {3: 'D_table'}
        self.assertEqual(probe_report.describe_constant('74565', symbols), 'const 0x12345')
        self.assertEqual(probe_report.describe_constant('-1', symbols), 'const -1')
        self.assertEqual(probe_report.describe_constant('0.5', symbols), 'const 0.5')
        self.assertEqual(probe_report.describe_constant('3 0', symbols), '&D_table')
        self.assertEqual(probe_report.describe_constant('3 8', symbols), '&D_table+0x8')
        self.assertEqual(probe_report.describe_constant('9 0', symbols), '&sym9')

    def test_address_of_a_local_uses_the_variable_name(self):
        names = lambda memory, block, offset: 'buffer' if (memory, block, offset) == ('M', 4, -16) else None
        self.assertEqual(probe_report.describe_constant('4 -16', {4: 'func_A'}, names), '&buffer')


class ReportTests(unittest.TestCase):
    def test_rows_follow_colouring_order_with_uopt_numbers(self):
        lines = report('fixture_calls')
        self.assertEqual(lines[0], 'blocks: 8, deepest loop nesting 1; the first use of a callee-saved '
                                   'register costs 4')
        self.assertEqual(lines[1], 'coloured: 6 by priority (constrained), 0 in bit order (unconstrained); '
                                   '1 left in memory')
        self.assertEqual([line.split() for line in lines[2:10]], [
            ['order', 'reg', 'bit', 'value', 'refs', 'blocks', 'n', 'priority', 'intf', 'note'],
            ['1', 's0', '3', 'i', '5', '3+1', '2', '20.50', '=', '41/2', '5'],
            ['2', 's1', '0', 'total', '6', '5+3', '3', '8.00', '=', '24/3', '6'],
            ['3', 's2', '10', 'list', '1', '2+2', '2', '5.00', '=', '10/2', '5'],
            ['4', 's3', '17', 'scale', '1', '2+2', '2', '5.00', '=', '10/2', '5'],
            ['5', 's4', '35', 'const', '0x12345', '1', '2+0', '2', '5.00', '=', '10/2', '5'],
            ['6', 's5', '6', 'count', '4', '4+4', '3', '4.33', '=', '13/3', '6'],
            ['-', '-', '14', '$v0', '2', '2+0', '2', '0.00', '=', '0/2', '0'],
        ])

    def test_single_reference_memory_ranges_are_counted_not_listed(self):
        lines = report('fixture_calls')
        self.assertIn('not listed: 1 single-reference range left in memory '
                      '(constants, addresses, aggregate members)', lines)
        self.assertFalse(any('&D_table' in line for line in lines))

    def test_per_block_counts_show_weights_hints_and_penalties(self):
        lines = report('fixture_calls')
        self.assertIn('  bit 3 i: 0:0/1 2:1x10@a1 3:2/1x10 | through 1 | not v0 a0 a1 a2', lines)
        self.assertIn('  bit 10 list: 0:0@a0 2:1x10@a0 | through 1,3 | not v0 a1 a2 s0 s1', lines)
        self.assertIn('  bit 35 const 0x12345: 2:0x10!r 3:1x10 | not v0 a0 a1 s0 s1 s2 s3', lines)

    def test_unconstrained_rows_are_marked(self):
        lines = report('fixture_leaf')
        self.assertEqual(lines[1], 'coloured: 0 by priority (constrained), 5 in bit order (unconstrained); '
                                   '1 left in memory')
        self.assertEqual([line.split()[:4] for line in lines[3:8]],
                         [['1u', 'f2', '0', 'low'], ['2u', 'a0', '2', 'values'], ['3u', 'a1', '4', 'first'],
                          ['4u', 'f12', '10', 'high'], ['5u', 'a2', '12', 'second']])

    def test_split_pieces_and_reasons_go_to_the_note_column(self):
        ranges = [probe_report.LiveRange('8|0', 4, -1, -0.5, units=[probe_report.LiveUnit(1, 1, 0, reload=True)]),
                  probe_report.LiveRange('8|0', 9, 7, 2.0, units=[probe_report.LiveUnit(2, 2, 0)])]
        decisions = [probe_report.Decision(1, 4, 9, 7), probe_report.Decision(2, 4, 4, 0, reason='-ve save')]
        table = {'8|0': probe_report.Ichain('8|0', 4, 'isvar', 'P    4     4vreg')}
        lines = probe_report.regalloc_lines(ranges, decisions, {9: 4}, table, {1: 1, 2: 1},
                                            lambda *_: 'arg1')
        self.assertEqual(lines[1], 'coloured: 1 by priority (constrained), 0 in bit order (unconstrained); '
                                   '1 left in memory; 1 split, counts are those after splitting')
        self.assertEqual(lines[3].split(), ['1', 't0', '9', 'arg1', '2', '1+0', '1', '2.00', '=', '2/1', '0',
                                            'split', 'from', 'bit', '4'])
        self.assertEqual(lines[4].split(), ['-', 'mem', '4', 'arg1', '1', '1+0', '1', '-0.50', '=', '-0.5/1', '0',
                                            '-ve', 'save'])


REGIONS = '''! ! ! ! ! node           1 ! ! ! ! !
antlocs --(  2) [   5]
region --(  2) [   5,   9]
! ! ! ! ! node           2 ! ! ! ! !
antlocs --(  2) []
region --(  2) [   9,  12]
! ! ! ! ! node           3 ! ! ! ! !
region --(  2) [  14]
coloreditems ****(  2) [   5,   9,  12,  14]
'''


class SpillSlotTests(unittest.TestCase):
    def test_slots_are_first_fit_in_bit_order_over_shared_blocks(self):
        self.assertEqual(probe_report.spill_slots(REGIONS),
                         [(5, 0, [1]), (9, 1, [1, 2]), (12, 0, [2]), (14, 0, [3])])

    def test_fixture_without_region_expressions_has_no_slots(self):
        self.assertEqual(probe_report.spill_slots(section(4, 'fixture_calls')), [])
        self.assertEqual(probe_report.spill_slot_lines([], {}), ['spill temporaries: none'])

    def test_slot_lines_name_the_expressions(self):
        lines = probe_report.spill_slot_lines(probe_report.spill_slots(REGIONS), {5: 'ilod(arg1)', 9: 'mpy(i, e4)'})
        self.assertEqual(lines[0], 'spill temporaries (predicted, 2 slots; slot 0 is directly below the named '
                                   'homes, one word assumed each):')
        self.assertEqual(lines[1:3], ['  slot 0: bit 5 ilod(arg1) (blocks 1)', '  slot 1: bit 9 mpy(i, e4) (blocks 1-2)'])
        self.assertEqual(lines[4], '  slot 0: bit 14 ? (blocks 3)')


if __name__ == '__main__':
    unittest.main()
