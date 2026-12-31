from __future__ import annotations

from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'scripts'))
import declaration_conflicts as dc
import type_audit as audit

# Synthetic sources and assembly; these fixtures are not copied project or ROM material.


def asm(name: str, *lines: str, start: int = 0x15000000) -> str:
    """A spimdisasm-style listing: `label:` lines are labels, everything else an instruction."""
    out = [f'glabel {name}']
    address = start
    for line in lines:
        if line.endswith(':'):
            out.append(f'  {line}')
            continue
        out.append(f'    /* {address & 0xFFFFFF:X} {address:08X} 00000000 */  {line}')
        address += 4
    return '\n'.join(out) + '\n'


def project(sources: dict[str, str], listings: list[str], states: dict[str, tuple[str, str]],
            headers: dict[str, str] | None = None, symbols: dict[str, int] | None = None
            ) -> tuple[audit.Project, dict[str, str]]:
    headers = headers or {}
    units = {path: audit.build_unit(path, text, headers) for path, text in sources.items()}
    functions = {}
    for listing in listings:
        for function in audit.parse_assembly(listing):
            functions[function.name] = function
    return audit.Project(units, functions, states, symbols or {}), {**headers, **sources}


def findings(report: dict, check: str | None = None) -> list[dict]:
    return [f for entry in report['units'] for f in entry['findings'] if check in (None, f['check'])]


ACTOR = '''
typedef struct Actor {
    s32 id;
    s8 mode;
    u8 flags;
    s16 timer;
    struct Actor *next;
    struct { u8 a; s8 b; } pair[2];
} Actor;
'''


class AssemblyTests(unittest.TestCase):
    def test_instructions_labels_and_operands_are_parsed(self):
        listing = asm('func_A', 'addiu $sp, $sp, -0x18', '.L1:', 'lbu $t6, 0x5($a0)', 'jr $ra', 'nop')
        function, = audit.parse_assembly(listing)
        self.assertEqual('func_A', function.name)
        self.assertEqual(['addiu', 'lbu', 'jr', 'nop'], [i.op for i in function.instructions])
        self.assertEqual(('$t6', '0x5($a0)'), function.instructions[1].args)
        self.assertEqual({'.L1': 1}, function.labels)
        self.assertEqual(0x15000004, function.instructions[1].address)

    def test_memory_and_relocation_operands(self):
        self.assertEqual((None, 0x18, '$sp'), audit.parse_memory('0x18($sp)'))
        self.assertEqual((None, -4, '$t0'), audit.parse_memory('-0x4($t0)'))
        self.assertEqual(('D_800D0000', 0, '$at'), audit.parse_memory('%lo(D_800D0000)($at)'))
        self.assertEqual(('D_800D0000', 4, '$at'), audit.parse_memory('%lo(D_800D0000 + 0x4)($at)'))
        self.assertIsNone(audit.parse_memory('$a0'))
        self.assertEqual(('hi', 'D_800D0000', 0), audit.parse_reloc('%hi(D_800D0000)'))
        self.assertIsNone(audit.parse_reloc('0x10'))

    def test_symbol_addresses_come_from_names_and_symbol_files(self):
        table = audit.symbol_addresses(['gThing = 0x800D1234; // type:u8\n// comment\n'])
        self.assertEqual(0x800D1234, audit.symbol_address('gThing', table))
        self.assertEqual(0x800D0010, audit.symbol_address('D_800D0010', table))
        self.assertEqual(0x80098A94, audit.symbol_address('jtbl_80098A94_game', table))
        self.assertIsNone(audit.symbol_address('func_helper', table))


class LayoutTests(unittest.TestCase):
    def unit(self, text: str, headers: dict[str, str] | None = None) -> audit.Unit:
        return audit.build_unit('src/a.c', text, headers or {})

    def test_members_keep_names_offsets_and_match_the_conflict_layout(self):
        unit = self.unit(ACTOR)
        actor = unit.structs['Actor']
        self.assertEqual([('id', 0), ('mode', 4), ('flags', 5), ('timer', 6), ('next', 8), ('pair', 0xC)],
                         [(m.name, m.offset) for m in actor.members])
        self.assertEqual(0x10, actor.size)
        self.assertEqual(dc.strip(unit.ctx.typedefs['Actor'])[2][0], actor.size)

    def test_resolve_finds_leaves_through_arrays_and_inline_structs(self):
        unit = self.unit(ACTOR)
        t = unit.ctx.typedefs['Actor']
        hit = unit.resolve(t, 5)
        self.assertEqual(('Actor', 'flags', ('i', 1, False), 0), (hit.owner.name, hit.path, hit.leaf, hit.inner))
        hit = unit.resolve(t, 0xF)
        self.assertEqual(('pair[].b', ('i', 1, True)), (hit.path, hit.leaf))
        self.assertEqual(1, unit.resolve(t, 7).inner)  # low byte of the s16
        self.assertIsNone(unit.resolve(t, 0x10))

    def test_nested_named_struct_owns_its_members(self):
        unit = self.unit('typedef struct { s16 x; u8 y; } Inner;\ntypedef struct { s32 a; Inner in[3]; } Outer;\n')
        hit = unit.resolve(unit.ctx.typedefs['Outer'], 4 + 4 + 2)
        self.assertEqual(('Inner', 'y', 2), (hit.owner.name, hit.path, hit.offset))

    def test_unknown_member_keeps_the_known_prefix(self):
        unit = self.unit('typedef struct { u8 a; s8 b; Mystery m; u8 c; } Partial;\n')
        partial = unit.structs['Partial']
        self.assertIsNone(partial.size)
        self.assertEqual(['a', 'b'], [m.name for m in partial.members])
        self.assertEqual('b', unit.resolve(('agg', 'Partial', None), 1).path)

    def test_union_members_that_disagree_are_not_attributed(self):
        unit = self.unit('typedef union { s8 s; u8 u; s32 w; } Mixed;\ntypedef union { u8 a; u8 b; } Same;\n')
        self.assertIsNone(unit.resolve(unit.ctx.typedefs['Mixed'], 0))
        self.assertEqual(('i', 1, False), unit.resolve(unit.ctx.typedefs['Same'], 0).leaf)

    def test_headers_are_read_in_include_order_and_candidates_are_kept_apart(self):
        headers = {'include/shared.h': 'typedef struct { u8 kind; } Shared;\nextern s8 D_800D0000;\n'}
        text = ('#include "shared.h"\n#include <ultra64.h>\nvoid func_A(Shared *arg0) { }\n'
                '#if 0 /* CONKER_DEFERRED_CANDIDATE func_B CURRENT (40) */\n'
                'void func_B(Shared *arg0, s32 arg1) { arg0->kind = (u8 *)arg1; }\n'
                '#endif /* CONKER_DEFERRED_CANDIDATE func_B */\n'
                '#pragma GLOBAL_ASM("asm/nonmatchings/a/func_B.s")\n')
        unit = self.unit(text, headers)
        self.assertEqual(['include/shared.h'], unit.headers)
        self.assertEqual('include/shared.h', unit.structs['Shared'].file)
        self.assertEqual(['func_A'], list(unit.functions))
        self.assertEqual(['func_B'], list(unit.candidates))
        self.assertTrue(unit.candidates['func_B'].pointer_casts)
        self.assertFalse(unit.functions['func_A'].pointer_casts)
        self.assertEqual('include/shared.h', unit.globals['D_800D0000'][0].file)

    def test_block_scope_externs_are_unit_globals(self):
        unit = self.unit('void func_A(void) { extern u8 D_800D0004; D_800D0004 = 1; }\n')
        self.assertTrue(unit.globals['D_800D0004'][0].block_scope)


class TrackerTests(unittest.TestCase):
    def evidence(self, source: str, listing: str, state: str = 'matched',
                 symbols: dict[str, int] | None = None) -> tuple[audit.Evidence, audit.Project]:
        names = [f.name for f in audit.parse_assembly(listing)]
        built, _ = project({'src/a.c': source}, [listing], {name: ('src/a.c', state) for name in names},
                           symbols=symbols)
        return audit.collect_evidence(built), built

    def ops(self, evidence: audit.Evidence, member: str, struct: str = 'Actor') -> list[str]:
        return sorted(site.op for site in evidence.fields.get(('src/a.c', struct, member), {}).values())

    def test_registered_entry_in_retained_assembly_keeps_its_loads(self):
        listing = asm('func_A', 'jr $ra', 'nop', 'resume_here:',
                      'lui $at, %hi(D_800D0000)', 'lb $v0, %lo(D_800D0000)($at)',
                      'jr $ra', 'nop', 'next_entry:', 'lbu $v0, 0x5($a0)', 'jr $ra', 'nop')
        symbols = {'resume_here': 0x15000008, 'next_entry': 0x15000018}
        evidence, _ = self.evidence('', listing, 'original_asm', symbols)
        self.assertIn(0x800D0000, evidence.addresses)
        site, = evidence.addresses[0x800D0000].values()
        self.assertEqual((0x1500000C, 'lb', True), (site.address, site.op, site.direct))
        self.assertEqual(1, evidence.unattributed['base register of unknown type'])

    def test_retained_entries_inside_split_glabels_have_no_separate_inventory_row(self):
        listing = asm('func_A', 'jr $ra', 'nop')
        listing += asm('split_here', 'jr $ra', 'nop', 'resume_here:', 'lb $v0, 0x4($a0)',
                       'jr $ra', 'nop', start=0x15000008)
        built, _ = project({'src/a.c': ''}, [listing], {'func_A': ('src/a.c', 'original_asm')},
                           symbols={'resume_here': 0x15000010})
        evidence = audit.collect_evidence(built)
        self.assertEqual(1, evidence.unattributed['base register of unknown type'])

    def test_only_verified_entries_in_retained_assembly_start_new_paths(self):
        listing = asm('func_A', 'jr $ra', 'nop', 'after_exit:',
                      'lbu $v0, 0x5($a0)', 'jr $ra', 'nop', 'end:')
        for state, symbols in [('original_asm', {}),
                               ('original_asm', {'after_exit': 0x1500000C, 'end': 0x15000014}),
                               ('matched', {'after_exit': 0x15000008}),
                               ('unmatched', {'after_exit': 0x15000008})]:
            with self.subTest(state=state, symbols=symbols):
                evidence, _ = self.evidence('', listing, state, symbols)
                self.assertEqual({}, dict(evidence.unattributed))

    def test_retained_entry_does_not_inherit_the_previous_global_address(self):
        listing = asm('func_A', 'lui $s0, %hi(D_800D0000)', 'addiu $s0, $s0, %lo(D_800D0000)',
                      'resume_here:', 'lw $v0, 0x4($s0)', 'jr $ra', 'nop')
        evidence, _ = self.evidence('', listing, 'original_asm', {'resume_here': 0x15000008})
        self.assertEqual({}, dict(evidence.addresses))
        self.assertEqual(1, evidence.unattributed['base register of unknown type'])

    def test_parameter_register_copies_and_stack_homes_carry_the_type(self):
        source = ACTOR + 'void func_A(s32 arg0, Actor *arg1) { }\n'
        listing = asm('func_A',
                      'addiu $sp, $sp, -0x20', 'sw $a1, 0x24($sp)', 'or $s0, $a1, $zero',
                      'lbu $t6, 0x5($a1)', 'lb $t7, 0x4($s0)', 'jal func_other', 'nop',
                      'lw $t8, 0x24($sp)', 'lh $t9, 0x6($t8)', 'lhu $t0, 0x6($s0)', 'lbu $t1, 0x5($a1)',
                      'jr $ra', 'nop')
        evidence, _ = self.evidence(source, listing)
        self.assertEqual(['lbu'], self.ops(evidence, 'flags'))   # $a1 is dead after the call
        self.assertEqual(['lb'], self.ops(evidence, 'mode'))
        self.assertEqual(['lh', 'lhu'], self.ops(evidence, 'timer'))

    def test_an_untyped_parameter_and_a_clobbered_register_are_not_attributed(self):
        source = ACTOR + 'void func_A(void *arg0, Actor *arg1) { }\n'
        listing = asm('func_A', 'lbu $t6, 0x5($a0)', 'addu $a1, $a1, $t6', 'lbu $t7, 0x5($a1)', 'jr $ra', 'nop')
        evidence, _ = self.evidence(source, listing)
        self.assertEqual({}, dict(evidence.fields))
        self.assertEqual(2, evidence.unattributed['base register of unknown type'])

    def test_pointer_members_and_member_addresses_extend_the_chain(self):
        source = ACTOR + 'void func_A(Actor *arg0) { }\n'
        listing = asm('func_A', 'lw $v0, 0x8($a0)', 'lb $t6, 0x4($v0)', 'addiu $v1, $a0, 0xC',
                      'lb $t7, 0x3($v1)', 'jr $ra', 'nop')
        evidence, _ = self.evidence(source, listing)
        self.assertEqual(['lw'], self.ops(evidence, 'next'))
        self.assertEqual(['lb'], self.ops(evidence, 'mode'))
        self.assertEqual(['lb'], self.ops(evidence, 'pair[].b'))

    def test_merges_keep_only_types_every_path_agrees_on(self):
        source = ACTOR + 'void func_A(Actor *arg0, Actor *arg1, s32 arg2) { }\n'
        listing = asm('func_A',
                      'or $s0, $a0, $zero', 'or $s1, $a0, $zero', 'beqz $a2, .Ljoin', 'nop',
                      'or $s1, $a2, $zero',
                      '.Ljoin:', 'lbu $t6, 0x5($s0)', 'lb $t7, 0x4($s1)', 'jr $ra', 'nop')
        evidence, _ = self.evidence(source, listing)
        self.assertEqual(['lbu'], self.ops(evidence, 'flags'))
        self.assertEqual([], self.ops(evidence, 'mode'))

    def test_a_likely_branch_runs_its_delay_slot_only_when_taken(self):
        source = ACTOR + 'void func_A(Actor *arg0, s32 arg1) { }\n'
        listing = asm('func_A',
                      'beqzl $a1, .Ltaken', 'or $s0, $a0, $zero',
                      'lbu $t6, 0x5($s0)', 'jr $ra', 'nop',
                      '.Ltaken:', 'lb $t7, 0x4($s0)', 'jr $ra', 'nop')
        evidence, _ = self.evidence(source, listing)
        self.assertEqual([], self.ops(evidence, 'flags'))
        self.assertEqual(['lb'], self.ops(evidence, 'mode'))

    def test_loop_back_edges_reach_a_fixpoint(self):
        source = ACTOR + 'void func_A(Actor *arg0) { }\n'
        listing = asm('func_A', 'or $s0, $a0, $zero', '.Lloop:', 'lbu $t6, 0x5($s0)', 'lw $s0, 0x8($s0)',
                      'bnez $s0, .Lloop', 'nop', 'jr $ra', 'nop')
        evidence, _ = self.evidence(source, listing)
        self.assertEqual(['lbu'], self.ops(evidence, 'flags'))

    def test_a_jump_table_makes_every_label_a_successor(self):
        source = ACTOR + 'void func_A(Actor *arg0) { }\n'
        listing = asm('func_A', 'or $s0, $a0, $zero', 'jr $t0', 'nop',
                      '.Lcase:', 'lbu $t6, 0x5($s0)', 'lbu $t7, 0x5($a0)', 'jal func_x', 'nop', 'jr $ra', 'nop')
        evidence, _ = self.evidence(source, listing)
        self.assertEqual(2, len(evidence.fields[('src/a.c', 'Actor', 'flags')]))

    def test_struct_copies_through_at_are_not_evidence(self):
        source = ACTOR + 'void func_A(Actor *arg0) { }\n'
        listing = asm('func_A', 'lhu $at, 0x6($a0)', 'sh $at, 0x6($a1)', 'jr $ra', 'nop')
        evidence, _ = self.evidence(source, listing)
        self.assertEqual({}, dict(evidence.fields))

    def test_stack_parameters_and_call_results_are_typed(self):
        source = ACTOR + ('Actor *func_make(s32);\n'
                          'void func_A(s32 a, s32 b, s32 c, s32 d, Actor *arg4) { }\n')
        listing = asm('func_A', 'addiu $sp, $sp, -0x18', 'lw $t0, 0x28($sp)', 'lbu $t6, 0x5($t0)',
                      'jal func_make', 'nop', 'lb $t7, 0x4($v0)', 'jr $ra', 'nop')
        evidence, _ = self.evidence(source, listing)
        self.assertEqual(['lbu'], self.ops(evidence, 'flags'))
        self.assertEqual(['lb'], self.ops(evidence, 'mode'))

    def test_candidate_and_cast_sites_are_marked(self):
        source = (ACTOR + '#if 0 /* CONKER_DEFERRED_CANDIDATE func_A CURRENT (5) */\n'
                  'void func_A(Actor *arg0) { ((u8 *)arg0)[5] = 0; }\n'
                  '#endif /* CONKER_DEFERRED_CANDIDATE func_A */\n')
        listing = asm('func_A', 'lbu $t6, 0x5($a0)', 'jr $ra', 'nop')
        evidence, _ = self.evidence(source, listing, state='raw_asm')
        site, = evidence.fields[('src/a.c', 'Actor', 'flags')].values()
        self.assertEqual(('candidate', False), (site.provenance, site.clean))
        self.assertIn('candidate', site.text())

    def test_global_loads_are_recorded_by_address_direct_or_indexed(self):
        source = 'extern s8 D_800D0000;\nextern u8 D_800D0010[];\nvoid func_A(void) { }\n'
        listing = asm('func_A',
                      'lui $t0, %hi(D_800D0000)', 'lbu $t1, %lo(D_800D0000)($t0)',
                      'lui $at, %hi(D_800D0010)', 'addu $at, $at, $t1', 'lb $t2, %lo(D_800D0010)($at)',
                      'lui $v0, %hi(D_800D0020)', 'addiu $v0, $v0, %lo(D_800D0020)', 'lhu $t3, 0x2($v0)',
                      'jr $ra', 'nop')
        evidence, _ = self.evidence(source, listing)
        direct, = evidence.addresses[0x800D0000].values()
        indexed, = evidence.addresses[0x800D0010].values()
        through_address, = evidence.addresses[0x800D0022].values()
        self.assertEqual(('lbu', True), (direct.op, direct.direct))
        self.assertEqual(('lb', False), (indexed.op, indexed.direct))
        self.assertEqual('lhu', through_address.op)

    def test_typed_global_pointers_and_struct_globals_attribute_members(self):
        source = ACTOR + 'extern Actor *D_800D0000;\nextern Actor D_800D0100[4];\nvoid func_A(void) { }\n'
        listing = asm('func_A',
                      'lui $t0, %hi(D_800D0000)', 'lw $t0, %lo(D_800D0000)($t0)', 'lbu $t1, 0x5($t0)',
                      'lui $at, %hi(D_800D0114)', 'lb $t2, %lo(D_800D0114)($at)',
                      'lui $v0, %hi(D_800D0100)', 'addiu $v0, $v0, %lo(D_800D0100)', 'addu $v1, $t5, $v0',
                      'lh $t3, 0x6($v1)', 'jr $ra', 'nop')
        evidence, _ = self.evidence(source, listing, state='raw_asm')
        self.assertEqual(['lbu'], self.ops(evidence, 'flags'))
        self.assertEqual(['lb'], self.ops(evidence, 'mode'))     # 0x114 is element 1, offset 4
        self.assertEqual(['lh'], self.ops(evidence, 'timer'))


def site(op: str, clean: bool = True, provenance: str = 'matched', direct: bool = True) -> audit.Site:
    return audit.Site('func_A', 0x15000000, op, provenance, clean, direct)


class ClassificationTests(unittest.TestCase):
    def test_agreeing_loads_and_stores_only_are_silent(self):
        self.assertIsNone(audit.classify_integer(1, True, [site('lb'), site('lb')]))
        self.assertIsNone(audit.classify_integer(2, False, []))

    def test_every_load_of_the_other_signedness_is_a_disagreement(self):
        verdict = audit.classify_integer(1, True, [site('lbu'), site('lbu')])
        self.assertEqual(('disagree', 'u8'), verdict[:2])
        self.assertEqual(('disagree', 's16'), audit.classify_integer(2, False, [site('lh')])[:2])

    def test_disagreement_needs_one_cast_free_matched_site(self):
        self.assertEqual('unconfirmed', audit.classify_integer(1, True, [site('lbu', clean=False)])[0])
        self.assertEqual('unconfirmed', audit.classify_integer(1, True, [site('lbu', provenance='candidate')])[0])

    def test_mixed_loads_propose_only_when_most_disagree(self):
        self.assertEqual(('mixed', 'u8'), audit.classify_integer(1, True, [site('lbu'), site('lbu'), site('lb')])[:2])
        self.assertEqual(('mixed-agree', None),
                         audit.classify_integer(1, True, [site('lbu'), site('lb'), site('lb')])[:2])

    def test_wider_loads_of_a_narrow_declaration(self):
        self.assertEqual('wide-load', audit.classify_integer(1, False, [site('lw')])[0])
        self.assertEqual('placeholder', audit.classify_integer(1, False, [site('lwc1')], array=True)[0])
        self.assertEqual('wide-load', audit.classify_integer(2, True, [site('lw')], array=True)[0])

    def test_a_scalar_read_only_through_an_index_may_be_a_neighbour(self):
        self.assertEqual('indexed-only', audit.classify_integer(1, True, [site('lbu', direct=False)])[0])
        self.assertEqual('disagree', audit.classify_integer(1, True, [site('lbu', direct=False)], array=True)[0])

    def test_integer_word_loaded_only_as_a_float(self):
        self.assertEqual(('kind', 'f32'), audit.classify_word('i', [site('lwc1')])[:2])
        self.assertIsNone(audit.classify_word('i', [site('lwc1'), site('lw')]))


class PrototypeTests(unittest.TestCase):
    def types(self, text: str) -> dict[str, tuple]:
        return {d['name']: d['type'] for d in dc.scan_source(text)}

    def test_struct_pointer_names_are_ignored(self):
        t = self.types('void func_A(struct Local *, s32);\nvoid func_B(struct Other *, s32);\n')
        self.assertEqual([], audit.prototype_differences(t['func_A'], t['func_B']))

    def test_arity_scalar_and_return_differences_are_reported(self):
        t = self.types('s32 func_A(s32, s32);\nu8 func_B(s32, u16, f32);\ns32 func_C(s32, f32);\n')
        classes = [c for c, _ in audit.prototype_differences(t['func_A'], t['func_B'])]
        self.assertEqual(['return', 'arity', 'parameter'], classes)
        self.assertEqual([('parameter', 'parameter 2 s32 vs definition f32')],
                         audit.prototype_differences(t['func_A'], t['func_C']))

    def test_low_signal_classes(self):
        t = self.types('void func_A(s32);\nvoid func_B(void *);\nvoid func_C(u32);\nvoid func_D();\n')
        self.assertEqual(['pointer-integer'], [c for c, _ in audit.prototype_differences(t['func_A'], t['func_B'])])
        self.assertEqual(['word-signedness'], [c for c, _ in audit.prototype_differences(t['func_A'], t['func_C'])])
        self.assertEqual(['unprototyped'], [c for c, _ in audit.prototype_differences(t['func_D'], t['func_A'])])

    def changes(self, caller_text: str, callee_text: str, name: str = 'func_X') -> tuple[dict | None, str | None]:
        caller = audit.build_unit('src/a.c', caller_text, {})
        callee = audit.build_unit('src/b.c', callee_text, {})
        local = caller.prototypes[name][0].type
        changes = audit.prototype_changes(caller, local, callee.functions[name].type)
        return changes, audit.proposed_prototype(name, local, changes) if changes else None

    def test_proposal_follows_the_definition_in_types_the_unit_can_see(self):
        _, text = self.changes('typedef struct { s32 x; } Mine;\ns32 func_X(Mine *, s32, s32);\n',
                               'typedef struct { s32 x; } Theirs;\n'
                               'u8 func_X(Theirs *a, u16 b, f32 c, Theirs *d) { return 0; }\n')
        self.assertEqual('u8 func_X(Mine *, u16, f32, void *);', text)

    def test_pointer_against_integer_positions_keep_the_unit_spelling(self):
        changes, text = self.changes('typedef struct { s32 x; } Mine;\nMine *func_X(s32, s32, s32);\n',
                                     's32 func_X(u8 *a, u8 b, ...) { return 0; }\n')
        self.assertEqual('Mine *func_X(s32, u8, ...);', text)
        self.assertIsNone(changes['return'])
        only_pointers, _ = self.changes('void func_X(s32, s32);\n', 'void func_X(u8 *a, s32 b) { }\n')
        self.assertIsNone(only_pointers)

    def test_void_against_a_value_return_and_struct_by_value(self):
        _, text = self.changes('void func_X(s32);\n', 'u8 *func_X(s32 a) { return 0; }\n')
        self.assertEqual('u8 *func_X(s32);', text)
        refused, _ = self.changes('void func_X(s32, s32);\n',
                                  'typedef struct { s32 x; } Big;\nvoid func_X(s32 a, Big b) { }\n')
        self.assertIsNone(refused)

    def test_edit_keeps_parameter_names_and_untouched_spellings(self):
        changes = {'return': 'void *', 'parameters': [[1, 'u16'], [3, 'f32']], 'count': 4, 'variadic': False}
        edited = audit.edit_prototype('extern void func_X(struct Thing *thing, s32 mode, const u8 *text);',
                                      'func_X', changes)
        self.assertEqual('extern void *func_X(struct Thing *thing, u16 mode, const u8 *text, f32);', edited)
        shorter = {'return': None, 'parameters': [], 'count': 1, 'variadic': True}
        self.assertEqual('s32 func_X(s32 a, ...);', audit.edit_prototype('s32 func_X(s32 a, s32 b);', 'func_X', shorter))
        empty = {'return': None, 'parameters': [], 'count': 0, 'variadic': False}
        self.assertEqual('s32 func_X(void);', audit.edit_prototype('s32 func_X(s32 a);', 'func_X', empty))

    def test_parameter_names_are_told_from_types(self):
        self.assertEqual('arg1', audit.parameter_name('u8 arg1'))
        self.assertEqual('items', audit.parameter_name('Thing *items[4]'))
        for abstract in ('s32', 'unsigned char', 'struct Thing *', 'const Thing', 'Thing *'):
            self.assertIsNone(audit.parameter_name(abstract), abstract)


SOURCE_A = ACTOR + '''
extern s8 D_800D0000;
extern u8 D_800D0001;
extern s16 D_800D0002, D_800D0004;
extern s32 D_800D0008;
s32 func_helper(s32, s32);
void func_A(Actor *arg0) { }
#pragma GLOBAL_ASM("asm/nonmatchings/a/func_B.s")
'''
SOURCE_B = '''
extern u8 D_800D0000;
extern u8 D_800D0008[4];
s32 func_helper(s32 arg0, u16 arg1) { return arg0 + arg1 + D_800D0000 + D_800D0008[0]; }
'''
LISTING = (asm('func_A', 'lbu $t6, 0x4($a0)', 'lui $t0, %hi(D_800D0000)', 'lbu $t1, %lo(D_800D0000)($t0)',
               'lui $t2, %hi(D_800D0001)', 'lbu $t3, %lo(D_800D0001)($t2)', 'jr $ra', 'nop')
           + asm('func_B', 'lui $t0, %hi(D_800D0000)', 'lbu $t1, %lo(D_800D0000)($t0)',
                 'lui $t2, %hi(D_800D0008)', 'lbu $t3, %lo(D_800D0008)($t2)', 'jr $ra', 'nop',
                 start=0x15000100))
STATES = {'func_A': ('src/a.c', 'matched'), 'func_B': ('src/a.c', 'raw_asm'),
          'func_helper': ('src/b.c', 'matched')}


class ReportTests(unittest.TestCase):
    def report(self) -> tuple[dict, dict[str, str]]:
        built, texts = project({'src/a.c': SOURCE_A, 'src/b.c': SOURCE_B}, [LISTING], STATES)
        return audit.analyze(built, ['src/a.c'], texts), texts

    def test_unit_report_lists_each_check_with_evidence(self):
        report, _ = self.report()
        by_subject = {(f['check'], f['subject']): f for f in findings(report)}
        member = by_subject[('field', 'Actor.mode')]
        self.assertEqual(('disagree', 's8', 'u8', 4), (member['class'], member['declared'], member['proposed'],
                                                       member['line']))
        value = by_subject[('global', 'D_800D0000')]
        self.assertEqual(('disagree', 'u8', {'lbu': 2}, ['func_B']),
                         (value['class'], value['proposed'], value['loads'], value['in_unmatched']))
        self.assertNotIn(('global', 'D_800D0001'), by_subject)
        prototype = by_subject[('prototype', 'func_helper')]
        self.assertEqual(('parameter', 's32 func_helper(s32, u16);', 'src/b.c:4'),
                         (prototype['class'], prototype['proposed'], prototype['definition_site']))
        extern = by_subject[('extern', 'D_800D0000')]
        support = {v['type']: v['rom_supports'] for v in extern['variants']}
        self.assertEqual({'s8': False, 'u8': True}, support)
        word = by_subject[('extern', 'D_800D0008')]
        self.assertEqual({'s32': False, 'u8 [4]': True}, {v['type']: v['rom_supports'] for v in word['variants']})
        self.assertEqual(['func_B'], report['units'][0]['unmatched'])
        self.assertEqual(1, report['summary']['findings']['field/disagree'])

    def test_ids_are_unique_and_markdown_names_every_default_finding(self):
        report, _ = self.report()
        ids = [f['id'] for f in findings(report)]
        self.assertEqual(len(ids), len(set(ids)))
        markdown = audit.render_markdown(report)
        for subject in ('Actor.mode', 'D_800D0000', 'func_helper'):
            self.assertIn(subject, markdown)
        self.assertIn('read in unmatched: func_B', markdown)
        self.assertIn('never attributed', markdown)

    def test_header_structs_are_reported_once_under_shared_headers(self):
        headers = {'include/shared.h': ACTOR}
        built, texts = project({'src/a.c': '#include "shared.h"\nvoid func_A(Actor *arg0) { }\n'
                                           '#pragma GLOBAL_ASM("asm/nonmatchings/a/func_B.s")\n'},
                               [LISTING], STATES, headers=headers)
        report = audit.analyze(built, ['src/a.c'], texts)
        self.assertEqual([], findings(report, 'field'))
        self.assertEqual(['Actor.mode'], [f['subject'] for f in report['shared_headers']])
        self.assertEqual('include/shared.h', report['shared_headers'][0]['file'])

    def header_globals(self, pins: list[dict]) -> dict:
        headers = {'include/globals.h': 'extern s8 D_800D0000;\nextern u8 D_800D0001;\n'}
        source = '#include "globals.h"\nvoid func_%s(void) { }\n'
        built, texts = project({'src/a.c': source % 'A', 'src/b.c': source % 'B'}, [LISTING], STATES, headers=headers)
        return audit.analyze(built, ['src/a.c', 'src/b.c'], texts, pins)

    def test_header_globals_are_reported_once_under_shared_headers(self):
        report = self.header_globals([])
        self.assertEqual([], findings(report, 'global'))
        self.assertEqual([('include/globals.h', 'D_800D0000', 'u8')],
                         [(f['unit'], f['subject'], f['proposed']) for f in report['shared_headers']])
        self.assertEqual(1, report['summary']['findings']['shared-global/disagree'])

    def test_a_pinned_row_covers_a_header_global(self):
        pin = {'check': 'global', 'unit': 'include/globals.h', 'subject': 'D_800D0000', 'declared': 's8',
               'supported': 'u8', 'evidence': 'a matched store needs s8'}
        report = self.header_globals([pin])
        self.assertEqual('a matched store needs s8', report['shared_headers'][0]['pinned'])
        self.assertNotIn('shared-global/disagree', report['summary']['findings'])
        self.assertEqual({'shared-global/disagree': 1}, report['summary']['pinned'])
        self.assertEqual([], report['summary']['stale_pins'])
        self.assertNotIn('D_800D0000', audit.render_markdown(report))
        stale, = self.header_globals([dict(pin, declared='s16')])['summary']['stale_pins']
        self.assertEqual('include/globals.h', stale['unit'])


class CorrectionTests(unittest.TestCase):
    def test_retype_edits_one_member_of_the_named_struct(self):
        text = ('typedef struct { s8 mode; } Other;\n' + ACTOR)
        finding = {'check': 'field', 'struct': 'Actor', 'member': 'mode', 'proposed': 'u8'}
        result = audit.retype(text, finding)
        self.assertIn('typedef struct { s8 mode; } Other;', result)
        self.assertIn('    u8 mode;', result)
        self.assertIsNone(audit.retype(result, finding))

    def test_retype_finds_an_anonymous_typedef_and_an_array_member(self):
        text = 'typedef struct {\n    /* 0x0 */ s16 values[4];\n} Table;\n'
        result = audit.retype(text, {'check': 'field', 'struct': 'Table', 'member': 'values[]', 'proposed': 'u16'})
        self.assertIn('/* 0x0 */ u16 values[4];', result)

    def test_retype_edits_every_single_declarator_extern_of_a_global(self):
        text = 'extern s8 D_800D0000;\nvoid func_A(void) {\n    extern s8 D_800D0000;\n}\nextern s8 D_800D00001;\n'
        result = audit.retype(text, {'check': 'global', 'subject': 'D_800D0000', 'proposed': 'u8'})
        self.assertEqual(2, result.count('extern u8 D_800D0000;'))
        self.assertIn('extern s8 D_800D00001;', result)

    def test_shared_declarator_lines_are_left_to_a_manual_edit(self):
        finding = {'check': 'global', 'subject': 'D_800D0002', 'proposed': 'u16'}
        self.assertIsNone(audit.retype('extern s16 D_800D0002, D_800D0004;\n', finding))
        member = {'check': 'field', 'struct': 'Pair', 'member': 'a', 'proposed': 'u8'}
        self.assertIsNone(audit.retype('typedef struct { s8 a, b; } Pair;\n', member))

    def test_reprototype_replaces_file_scope_prototypes_only(self):
        text = 's32 func_helper(s32, s32);\nvoid func_A(void) {\n    func_helper(1, 2);\n}\n'
        finding = {'check': 'prototype', 'subject': 'func_helper',
                   'changes': {'return': None, 'parameters': [[1, 'u16']], 'count': 2, 'variadic': False}}
        result = audit.correct(text, finding)
        self.assertEqual('s32 func_helper(s32, u16);\nvoid func_A(void) {\n    func_helper(1, 2);\n}\n', result)

    def test_write_variants_writes_singles_and_the_combination(self):
        import tempfile
        built, texts = project({'src/a.c': SOURCE_A, 'src/b.c': SOURCE_B}, [LISTING], STATES)
        report = audit.analyze(built, ['src/a.c'], texts)
        with tempfile.TemporaryDirectory() as directory:
            written = audit.write_variants(report, texts, Path(directory), {'disagree', 'parameter'})
            self.assertEqual({'Actor.mode', 'D_800D0000', 'func_helper'}, {w['subject'] for w in written})
            combined = (Path(directory) / 'a' / 'all.c').read_text()
        self.assertIn('    u8 mode;', combined)
        self.assertIn('extern u8 D_800D0000;', combined)
        self.assertIn('s32 func_helper(s32, u16);', combined)
        self.assertIn('extern s16 D_800D0002, D_800D0004;', combined)


PIN = {'check': 'prototype', 'unit': 'src/a.c', 'subject': 'func_helper', 'declared': 's32 (s32, s32)',
       'supported': 's32 (s32, u16)', 'evidence': 'func_A changes under the definition\'s prototype'}


class PinnedTests(unittest.TestCase):
    def report(self, pins: list[dict]) -> tuple[dict, dict[str, str]]:
        built, texts = project({'src/a.c': SOURCE_A, 'src/b.c': SOURCE_B}, [LISTING], STATES)
        return audit.analyze(built, ['src/a.c'], texts, pins), texts

    def helper(self, report: dict) -> dict:
        return next(f for f in findings(report, 'prototype') if f['subject'] == 'func_helper')

    def test_a_pinned_row_moves_its_finding_out_of_the_open_counts(self):
        open_report, _ = self.report([])
        self.assertEqual(1, open_report['summary']['findings']['prototype/parameter'])
        self.assertEqual((PIN['declared'], PIN['supported']),
                         (self.helper(open_report)['declared'], self.helper(open_report)['definition']))
        report, texts = self.report([PIN])
        self.assertEqual(PIN['evidence'], self.helper(report)['pinned'])
        self.assertNotIn('prototype/parameter', report['summary']['findings'])
        self.assertEqual({'prototype/parameter': 1}, report['summary']['pinned'])
        self.assertEqual([], report['summary']['stale_pins'])
        markdown = audit.render_markdown(report)
        self.assertNotIn('**func_helper**', markdown)
        self.assertIn('1 prototype/parameter', markdown)
        self.assertIn('1 pinned', markdown)
        self.assertIn('pinned: ' + PIN['evidence'], audit.render_markdown(report, verbose=True))
        import tempfile
        with tempfile.TemporaryDirectory() as directory:
            written = audit.write_variants(report, texts, Path(directory), {'disagree', 'parameter'})
        self.assertNotIn('func_helper', {w['subject'] for w in written})

    def test_a_row_is_stale_once_either_declaration_changes(self):
        for change in ({'declared': 's32 (s32, u8)'}, {'supported': 's32 (s32, s16)'}):
            report, _ = self.report([dict(PIN, **change)])
            self.assertNotIn('pinned', self.helper(report))
            self.assertEqual(1, report['summary']['findings']['prototype/parameter'])
            stale, = report['summary']['stale_pins']
            self.assertEqual(('src/a.c', 'func_helper'), (stale['unit'], stale['subject']))

    def test_a_row_for_a_unit_that_was_not_audited_is_not_stale(self):
        report, _ = self.report([dict(PIN, unit='src/b.c')])
        self.assertEqual([], report['summary']['stale_pins'])
        self.assertEqual({}, report['summary']['pinned'])

    def test_a_global_row_records_the_type_the_loads_show(self):
        pin = {'check': 'global', 'unit': 'src/a.c', 'subject': 'D_800D0000', 'declared': 's8', 'supported': 'u8',
               'evidence': 'a matched store needs s8'}
        report, _ = self.report([pin])
        value = next(f for f in findings(report, 'global') if f['subject'] == 'D_800D0000')
        self.assertEqual('a matched store needs s8', value['pinned'])
        self.assertEqual({'global/disagree': 1}, report['summary']['pinned'])
        extern = next(f for f in findings(report, 'extern') if f['subject'] == 'D_800D0000')
        self.assertNotIn('pinned', extern)

    def test_load_pins_reads_rows_and_rejects_an_incomplete_one(self):
        import json
        import tempfile
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'pinned.json'
            self.assertEqual([], audit.load_pins(path))
            path.write_text(json.dumps({'schema_version': 1, 'pinned': [PIN]}))
            self.assertEqual([PIN], audit.load_pins(path))
            path.write_text(json.dumps({'pinned': [{k: v for k, v in PIN.items() if k != 'evidence'}]}))
            with self.assertRaisesRegex(ValueError, 'row 1 lacks evidence'):
                audit.load_pins(path)

    def test_the_tracked_list_is_well_formed(self):
        rows = audit.load_pins(ROOT / audit.PINNED_FILE)
        self.assertTrue(rows)
        keys = [(row['unit'], row['subject'], row['declared']) for row in rows]
        self.assertEqual(sorted(keys), keys)
        self.assertEqual(len(keys), len(set(keys)))
        for row in rows:
            self.assertIn(row['check'], ('prototype', 'global'))
            self.assertTrue((ROOT / row['unit']).is_file(), row['unit'])
            self.assertNotEqual(row['declared'], row['supported'])


if __name__ == '__main__':
    unittest.main()
