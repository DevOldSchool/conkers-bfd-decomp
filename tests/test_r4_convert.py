from __future__ import annotations

from collections import Counter
import contextlib
import errno
import hashlib
import io
import json
import os
from pathlib import Path
import pickle
import re
import signal
import struct
import subprocess
import sys
import tempfile
from types import SimpleNamespace
import unittest
from unittest import mock

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'scripts'))
import r4_convert as convert
import r4_facts as facts
import r4_gate as gate
import r4_infer as infer
import r4_rewrite as rewrite

# Synthetic sources and data; these fixtures are not copied project or ROM material.
# CI runs the suite where no clang is installed: a class marked `needs_clang` is skipped there, so what the
# tool decides (labels, gate, writing) is tested on facts and rewrites written out by hand as well.
CLANG = facts.find_clang()
needs_clang = unittest.skipUnless(CLANG, 'needs clang on the host')

TYPES = '''\
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef int s32; typedef float f32; typedef double f64;
typedef struct Vec3f { f32 x, y, z; } Vec3f;
typedef struct Link { s32 kind; s16 left; s16 right; } Link;
typedef struct Actor {
    /* 0x00 */ s32 state;
    /* 0x04 */ s16 angle;
    /* 0x06 */ u8 flags;
    /* 0x07 */ u8 pad07[1];
    /* 0x08 */ Vec3f position;
    /* 0x14 */ f32 speeds[3];
    /* 0x20 */ s16 grid[2][3];
    /* 0x2C */ Link *link;
    /* 0x30 */ Link links[2];
    /* 0x40 */ u8 name[8];
} Actor;
typedef struct Camera { s16 mode; s16 timer; f32 zoom; } Camera;
#endif
'''
HEADER = '#include "types.h"\n'
PROLOGUE = '#include "types.h"\n#include "game_functions.h"\n'


class TreeCase(unittest.TestCase):
    """A throwaway source tree."""

    def setUp(self):
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.root = Path(directory.name).resolve()
        for name in ('src', 'include', 'lib/ultralib/include', 'asm'):
            (self.root / name).mkdir(parents=True)
        self.write('include/types.h', TYPES)
        self.write('include/game_functions.h', '')

    def write(self, path: str, text: str) -> None:
        (self.root / path).write_text(text)

    def read(self, path: str) -> str:
        return (self.root / path).read_text()

    def unit(self, text: str, path: str = 'src/unit.c') -> facts.Unit:
        self.write(path, PROLOGUE + text)
        unit = facts.Reader(None, CLANG, self.root).unit(path)
        self.assertEqual(unit.error, '')
        return unit

    def labels(self, *texts: str, tables: infer.CallbackTables | None = None) -> infer.Labels:
        units = [facts.extract(self.unit(text, f'src/unit{index}.c')) for index, text in enumerate(texts)]
        return infer.Labels(infer.Program(units, infer.shared_type_names(self.root), tables))


def type_table() -> facts.TypeTable:
    """What clang reports for the structures of TYPES, as far as the tests use them."""
    def layout(size: int, *fields: tuple) -> facts.Layout:
        return facts.Layout(size, 4, tuple(facts.Field(offset, name, text, width, None, False)
                                           for offset, name, text, width in fields))

    return facts.TypeTable(
        {'u8': 'unsigned char', 's16': 'short', 's32': 'int', 'f32': 'float', 'Actor': 'struct Actor',
         'Camera': 'struct Camera', 'Link': 'struct Link', 'Mine': 'struct Mine'},
        {'struct Actor': 'actor', 'struct Camera': 'camera', 'struct Link': 'link', 'struct Mine': 'mine'},
        {'actor': layout(0x48, (0, 'state', 's32', 4), (4, 'angle', 's16', 2), (0x14, 'speeds', 'f32[3]', 12),
                         (0x2C, 'link', 'Link *', 4)),
         'camera': layout(8, (0, 'mode', 's16', 2), (2, 'timer', 's16', 2), (4, 'zoom', 'f32', 4)),
         'link': layout(8, (0, 'kind', 's32', 4), (4, 'left', 's16', 2)),
         'mine': layout(4, (0, 'state', 's32', 4))})


def unit_facts(path: str, functions: dict[str, dict[str, str]], edges=(), accesses=(), casts=(),
               mentions=(), **options) -> facts.UnitFacts:
    """`functions`: name -> {parameter: type}; an access is (node, offset, type)."""
    types = type_table()
    variables = {f'P|{name}|{index}': facts.Variable(name, parameter, text)
                 for name, parameters in functions.items()
                 for index, (parameter, text) in enumerate(parameters.items())}
    prototypes = [facts.Prototype(name, 's32 ()', tuple(parameters.values()), True)
                  for name, parameters in functions.items()]
    return facts.UnitFacts(
        path, types, list(functions), {name: set() for name in functions}, variables,
        [facts.Edge(*edge) for edge in edges],
        [(node, facts.Access(offset, text, types.scalar(text), types.size(text))) for node, offset, text in accesses],
        list(casts), options.get('globals', {}), prototypes, {*functions, *mentions})


class LabelTests(unittest.TestCase):
    """The rules of `r4_infer` on facts written out by hand."""
    SHARED = {'Actor', 'Camera', 'Link'}

    def labels(self, *units: facts.UnitFacts, tables: infer.CallbackTables | None = None) -> infer.Labels:
        return infer.Labels(infer.Program(list(units), self.SHARED, tables))

    def callee(self, casts=(), accesses=(), callers=(), type: str = 'u8 *', **options) -> infer.Labels:
        """Labels of `callee(type arg0)` and callers that each pass a pointer of one type."""
        units = [unit_facts('src/callee.c', {'callee': {'arg0': type}}, casts=[('P|callee|0', cast) for cast in casts],
                            accesses=[('P|callee|0', *access) for access in accesses])]
        units += [unit_facts(f'src/caller{index}.c', {f'caller{index}': {'object': passed}},
                             [('P|callee|0', f'P|caller{index}|0')]) for index, passed in enumerate(callers)]
        return self.labels(*units, **options)

    def test_a_parameter_gets_the_type_its_callers_pass(self):
        labels = self.callee(accesses=[(4, 's16')], callers=['Actor *', 'Actor *'])
        self.assertEqual(labels.of['P|callee|0'], 'Actor')
        usable = infer.usable_types(labels.program, labels, set())
        self.assertEqual(infer.plan(labels.program, labels, {'callee'}, usable), {'P|callee|0': 'Actor'})

    def test_a_member_of_another_width_refuses_the_type(self):
        labels = self.callee(accesses=[(4, 's32')], callers=['Actor *'])
        self.assertEqual(labels.explain('P|callee|0'), 'Actor has no s32 at 0x4')

    def test_callers_that_disagree_give_no_type(self):
        self.assertEqual(self.callee(callers=['Actor *', 'Actor *', 'Camera *']).explain('P|callee|0'),
                         'reached by Actor and Camera')

    def test_the_most_frequent_cast_does_not_win(self):
        labels = self.callee(casts=['Actor *'] * 5 + ['Camera *'])
        self.assertNotIn('P|callee|0', labels.of)
        self.assertEqual(labels.explain('P|callee|0'), 'reached by Actor and Camera')

    def test_a_cast_does_not_outrank_what_the_caller_passes(self):
        labels = self.callee(casts=['Camera *'], callers=['Actor *'])
        self.assertEqual(labels.explain('P|callee|0'), 'reached by Actor and Camera')
        self.assertEqual(labels.of['P|caller0|0'], 'Actor')  # its declaration stands

    def test_a_declaration_outranks_what_reaches_it(self):
        labels = self.callee(casts=['Camera *'], callers=['Camera *'], type='Actor *')
        self.assertEqual(labels.of['P|callee|0'], 'Actor')

    def test_a_private_view_does_not_decide_and_does_not_disturb(self):
        self.assertNotIn('P|callee|0', self.callee(casts=['Mine *']).of)
        self.assertEqual(self.callee(casts=['Mine *'], callers=['Actor *']).of['P|callee|0'], 'Actor')

    def test_types_that_meet_after_some_steps_give_none_where_they_meet(self):
        chain = [f'P|step{index}|0' for index in range(4)]
        ends = {'one': {'object': 'Actor *'}, 'two': {'object': 'Camera *'}}
        steps = {f'step{index}': {'arg0': 'u8 *'} for index in range(4)}
        labels = self.labels(unit_facts('src/chain.c', ends | steps, [
            ('P|one|0', chain[0]), *zip(chain, chain[1:]), (chain[3], 'P|two|0')]))
        self.assertEqual([labels.of.get(node) for node in chain], ['Actor', None, None, 'Camera'])
        self.assertEqual(labels.explain(chain[1]), 'reached by Actor and Camera')

    def test_a_global_declared_in_two_ways_has_no_type(self):
        first = unit_facts('src/a.c', {}, globals={'D_1': 'Actor *'})
        second = unit_facts('src/b.c', {}, globals={'D_1': 'Camera *'})
        self.assertNotIn('G|D_1', self.labels(first, second).of)
        self.assertEqual(self.labels(first, first).of['G|D_1'], 'Actor')

    def test_effect_callbacks_keep_shared_types_off_their_object(self):
        row = infer.EFFECT_TABLE + 0x23 * infer.EFFECT_STRIDE
        data = bytes(row - infer.EFFECT_TABLE) + struct.pack('>13I', 0x15000010, *[0] * 12)
        tables = infer.CallbackTables(data, infer.EFFECT_TABLE, {0x15000010: 'callee'}, {})
        labels = self.callee(callers=['Actor *'], tables=tables)
        self.assertIn('wait for a ruling', labels.explain('P|callee|0'))
        self.assertEqual(self.callee(callers=['Actor *']).of['P|callee|0'], 'Actor')  # why --apply needs the tables


@needs_clang
class LayoutTests(TreeCase):
    def test_layouts_follow_o32(self):
        types = self.unit('typedef struct Mixed { u8 a; s16 b; union { s32 word; u8 bytes[6]; } c; u8 d; f64 e;'
                          ' u32 f : 5; u32 g : 27; u32 h : 1; u8 i; } Mixed;').types
        layout = types.layout('struct Mixed')
        self.assertEqual([(item.name, item.offset) for item in layout.fields],
                         [('a', 0), ('b', 2), ('c', 4), ('d', 12), ('e', 16), ('f', 24), ('g', 24), ('h', 28), ('i', 29)])
        self.assertEqual((layout.size, layout.align), (32, 8))

    def test_members_list_elements_and_nested_members(self):
        types = self.unit('').types
        paths = {offset: [member.text for member in members]
                 for offset, members in types.members('struct Actor').items()}
        self.assertEqual(paths[0x0C], ['position.y'])
        self.assertEqual(paths[0x28], ['grid[1][1]'])
        self.assertEqual(paths[0x3C], ['links[1].left'])
        self.assertEqual(paths[0x20], ['grid', 'grid[0]', 'grid[0][0]'])

    def test_facts_survive_the_cache_without_the_tree(self):
        self.write('src/unit.c', PROLOGUE + 's32 probe(Actor *actor) { return actor->link->kind; }')
        reader = facts.Reader(self.root / 'cache', CLANG, self.root)
        first = reader.facts('src/unit.c')
        with mock.patch.object(facts, 'parse', side_effect=AssertionError('parsed again')):
            again = reader.facts('src/unit.c')
        self.assertEqual(pickle.dumps(first.accesses), pickle.dumps(again.accesses))
        self.assertIsNotNone(again.types.layout('struct Link'))
        self.assertIsNone(again.types.layout('struct Camera'))  # the unit does not use it
        self.write('src/unit.c', PROLOGUE)
        reader.prune(['src/unit.c'])
        self.assertEqual(list((self.root / 'cache').iterdir()), [])

    def test_the_address_of_a_function_is_a_mention(self):
        unit = self.unit('s32 angle(u8 *);\nvoid start(s32 (*)(u8 *));\nvoid probe(void) { start(&angle); }\n')
        self.assertEqual(facts.extract(unit).mentions, {'angle', 'start', 'probe'})


class CacheKeyTests(TreeCase):
    def test_facts_are_read_again_after_a_header_or_the_clang_changed(self):
        self.write('src/unit.c', '')
        def key(clang: str = 'one') -> Path:
            with mock.patch.object(facts, 'clang_identity', side_effect=lambda name: name):
                return facts.Reader(self.root / 'cache', clang, self.root).path('src/unit.c')

        keys = [key(), key('two')]
        self.write('lib/ultralib/include/os.h', 'typedef int OSTime;')
        keys.append(key())
        self.write('include/types.h', TYPES + '\n')
        keys.append(key())
        self.assertEqual(len(set(keys)), 4)
        self.assertEqual(key(), keys[-1])


@needs_clang
class InferenceTests(TreeCase):
    CALLEE = 's32 callee(u8 *arg0) {\n    return *(s16 *)(arg0 + 4);\n}\n'

    def test_a_parameter_gets_the_type_its_caller_passes(self):
        labels = self.labels(self.CALLEE, 's32 callee(u8 *);\nvoid caller(Actor *actor) { callee((u8 *)actor); }')
        self.assertEqual(labels.of['P|callee|0'], 'Actor')
        chosen = infer.plan(labels.program, labels, {'callee'}, infer.usable_types(labels.program, labels, set()))
        self.assertEqual(chosen, {'P|callee|0': 'Actor'})

    def test_a_member_of_another_width_refuses_the_type(self):
        labels = self.labels(self.CALLEE.replace('s16', 's32'),
                             's32 callee(u8 *);\nvoid caller(Actor *actor) { callee((u8 *)actor); }')
        self.assertNotIn('P|callee|0', labels.of)
        self.assertEqual(labels.explain('P|callee|0'), 'Actor has no s32 at 0x4')

    def test_two_types_give_none(self):
        labels = self.labels('void callee(u8 *arg0) { }\n'
                             'void caller(Actor *actor, Camera *camera) { callee((u8 *)actor); callee((u8 *)camera); }')
        self.assertEqual(labels.explain('P|callee|0'), 'reached by Actor and Camera')

    def test_types_spread_through_pointer_members_and_returns(self):
        labels = self.labels('u8 *get(u8 *arg0) {\n    u8 *link = *(u8 **)(arg0 + 0x2C);\n    return link;\n}\n'
                             'void caller(Actor *actor) { get((u8 *)actor); }')
        self.assertEqual(labels.of['R|get'], 'Link')

    def test_generic_and_private_types_do_not_spread(self):
        labels = self.labels('typedef struct Mine { s32 a; } Mine;\n'
                             'void one(u8 *arg0) { }\nvoid two(u8 *arg0) { }\n'
                             'void caller(Vec3f *vector, Mine *mine) { one((u8 *)vector); two((u8 *)mine); }')
        self.assertFalse({'P|one|0', 'P|two|0'} & set(labels.of))
        self.assertEqual(labels.explain('P|caller|1'), 'private structure Mine')

    def test_callbacks_share_their_arguments_through_the_rom_table(self):
        base = 0x80080000
        data = struct.pack('>4I', 0x15000010, 0x15000020, 0, 0x15000030)
        tables = infer.CallbackTables(data, base, {0x15000010: 'first', 0x15000020: 'second', 0x15000030: 'third'},
                                      {base: 'D_80080000', base + 12: 'D_8008000C'})
        self.assertEqual(dict(tables.tables), {'D_80080000': {'first', 'second'}, 'D_8008000C': {'third'}})
        labels = self.labels('typedef void (*Callback)(void *);\nextern Callback D_80080000[];\n'
                             'void first(void *arg0) { }\nvoid second(void *arg0) { }\nvoid third(void *arg0) { }\n'
                             'void caller(Actor *actor, s32 i) {\n    Callback callback = D_80080000[i];\n'
                             '    callback(actor);\n}\n', tables=tables)
        self.assertEqual([labels.of.get(f'P|{name}|0') for name in ('first', 'second', 'third')],
                         ['Actor', 'Actor', None])

    def test_effect_objects_keep_their_label_and_are_not_retyped(self):
        row = infer.EFFECT_TABLE + 0x23 * infer.EFFECT_STRIDE
        data = bytes(row - infer.EFFECT_TABLE) + struct.pack('>13I', 0x15000010, *[0] * 12)
        tables = infer.CallbackTables(data, infer.EFFECT_TABLE, {0x15000010: 'spark'}, {})
        labels = self.labels('void spark(u8 *arg0) { *(s16 *)(arg0 + 4) = 0; }\n'
                             'void caller(Actor *actor) { spark((u8 *)actor); }', tables=tables)
        self.assertEqual(labels.of['P|spark|0'], 'effect 1765E0')
        self.assertIn('wait for a ruling', labels.explain('P|spark|0'))
        self.assertNotIn('effect 1765E0', infer.usable_types(labels.program, labels, set()))


@needs_clang
class RewriteTests(TreeCase):
    def convert(self, body: str, assignment: dict[str, str] | None = None, parameters: str = 'u8 *arg0',
                before: str = '', refuse_casts: bool = False) -> tuple[str, rewrite.Result]:
        """The converted function `probe`, whose arg0 is an Actor."""
        unit = self.unit(f'{before}s32 probe({parameters}) {{\n    {body}\n}}\n')
        conversion = rewrite.Conversion(unit)
        results = conversion.run(assignment or {'P|probe|0': 'Actor'}, {'probe'}, refuse_casts)
        text = conversion.text(results).decode()
        return text.removeprefix(PROLOGUE), results.get('probe', rewrite.Result())

    def assertBody(self, old: str, new: str, **options):
        text, result = self.convert(old, **options)
        self.assertIsNone(result.refused)
        self.assertIn(f') {{\n    {new}\n}}\n', text)
        return text

    def assertRefused(self, body: str, reason: str, **options):
        text, result = self.convert(body, **options)
        self.assertIn(reason, result.refused or 'not refused')
        self.assertIn(body, text)

    def test_loads_and_stores_become_members(self):
        text = self.assertBody('*(s16 *)(arg0 + 4) = *(s32 *)arg0 + arg0[6]; return ((s16 *)arg0)[2];',
                               'arg0->angle = arg0->state + arg0->flags; return arg0->angle;')
        self.assertIn('s32 probe(Actor *arg0) {', text)

    def test_nested_structures_and_arrays(self):
        self.assertBody('*(f32 *)(arg0 + 0xC) = *(f32 *)(arg0 + 0x18); return *(s16 *)(arg0 + 0x28);',
                        'arg0->position.y = arg0->speeds[1]; return arg0->grid[1][1];')

    def test_a_variable_index_walks_the_array_member(self):
        self.assertBody('return *(f32 *)(arg0 + 0x14 + i * 4) + *(f32 *)(arg0 + (i << 2) + 0x14);',
                        'return arg0->speeds[i] + arg0->speeds[i];', parameters='u8 *arg0, s32 i')

    def test_an_element_of_an_array_of_structures(self):
        self.assertBody('return *(s32 *)(arg0 + 0x30 + i * 8);', 'return arg0->links[i].kind;',
                        parameters='u8 *arg0, s32 i')

    def test_addresses_of_members(self):
        before = 'void use(Vec3f *, f32 *, u8 *);\n'
        self.assertBody('use((Vec3f *)(arg0 + 8), (f32 *)(arg0 + 0x14), arg0 + 0x40); return 0;',
                        'use(&arg0->position, arg0->speeds, arg0->name); return 0;', before=before)

    def test_a_scalar_passed_as_bytes_is_refused(self):
        self.assertRefused('use(arg0 + 4); return 0;', 'passed as bytes', before='void use(u8 *);\n')

    def test_a_member_of_another_width_or_kind_is_refused(self):
        self.assertRefused('return *(s32 *)(arg0 + 4);', 'no member at Actor+0x4 for s32')
        self.assertRefused('return *(s32 *)(arg0 + 8);', 'no member at Actor+0x8 for s32')
        self.assertRefused('return *(u8 *)(arg0 + 7);', 'no member at Actor+0x7 for u8')  # padding

    def test_another_sign_is_kept_with_a_note(self):
        _, result = self.convert('return *(u16 *)(arg0 + 4);')
        self.assertEqual(result.notes, ['Actor+0x4: was u16, the member is s16'])

    def test_arithmetic_whose_scale_would_change_is_refused(self):
        self.assertRefused('arg0 += 4; return *(s32 *)arg0;', 'pointer arithmetic on a retyped pointer')
        self.assertRefused('arg0++; return 0;', 'pointer arithmetic on a retyped pointer')
        self.assertRefused('return *(s16 *)(arg0 + i);', 'no array at Actor+0x0', parameters='u8 *arg0, s32 i')

    def test_comments_and_macros_are_not_rewritten(self):
        self.assertRefused('return *(s16 *)(arg0 /* the actor */ + 4);', 'a comment inside')
        self.assertRefused('return ANGLE(arg0);', 'macro', before='#define ANGLE(p) (*(s16 *)((p) + 4))\n')

    def test_casts_that_bridged_the_byte_pointer_go(self):
        before = 'void use(Actor *);\nvoid any(void *);\n'
        self.assertBody('use((Actor *)arg0); any((u8 *)arg0); return 0;', 'use(arg0); any(arg0); return 0;',
                        before=before)

    def test_a_conversion_that_ends_with_more_casts_is_refused(self):
        before = 'void bytes(u8 *);\n'
        text, result = self.convert('bytes(arg0); return *(s16 *)(arg0 + 4);', before=before)
        self.assertIn('bytes((u8 *)arg0); return arg0->angle;', text)
        self.assertEqual(result.passed, [('bytes', 0)])
        self.assertRefused('bytes(arg0); bytes(arg0); return *(s16 *)(arg0 + 4);', 'it would add a cast',
                           before=before, refuse_casts=True)

    def test_a_retyped_local_leaves_a_shared_declaration(self):
        unit = self.unit('s32 probe(Actor *arg0) {\n    u8 *link = (u8 *)arg0->link, *other;\n\n'
                         '    other = 0;\n    return *(s16 *)(link + 4);\n}\n')
        node = unit.functions[0]['inner'][-1]['inner'][0]['inner'][0]
        conversion = rewrite.Conversion(unit)
        key = facts.local_key(unit.path, 'probe', node)
        text = conversion.text(conversion.run({key: 'Link'}, {'probe'})).decode()
        self.assertIn('    Link *link = arg0->link;\n    u8 *other;\n', text)
        self.assertIn('return link->left;', text)

    def test_other_functions_change_only_where_the_new_type_reaches(self):
        unit = self.unit('s32 callee(u8 *arg0);\n'
                         's32 caller(Actor *actor) {\n    *(s16 *)((u8 *)actor + 4) = 0;\n'
                         '    return callee((u8 *)actor);\n}\ns32 callee(u8 *arg0) {\n    return arg0[6];\n}\n')
        conversion = rewrite.Conversion(unit)
        text = conversion.text(conversion.run({'P|callee|0': 'Actor'}, {'callee'})).decode()
        self.assertIn('s32 callee(Actor *arg0);', text)
        self.assertIn('*(s16 *)((u8 *)actor + 4) = 0;\n    return callee(actor);', text)
        self.assertIn('return arg0->flags;', text)

    def test_callback_tables_cast_a_retyped_function(self):
        unit = self.unit('typedef s32 (*Callback)(u8 *);\ntypedef struct Row { s32 kind; Callback run; } Row;\n'
                         's32 probe(u8 *arg0) {\n    return arg0[6];\n}\ns32 other(u8 *arg0) {\n    return 0;\n}\n'
                         'Callback D_1[] = { probe, other };\nRow D_2[] = { { 1, probe } };\n')
        conversion = rewrite.Conversion(unit)
        text = conversion.text(conversion.run({'P|probe|0': 'Actor'}, {'probe'})).decode()
        self.assertIn('{ (Callback)probe, other }', text)
        self.assertIn('{ { 1, (Callback)probe } }', text)

    def test_a_private_structure_goes_with_its_last_user(self):
        before = ('/* The actor. */\ntypedef struct Mine {\n    s32 state;\n} Mine;\n\n'
                  'typedef struct Unused {\n    s32 state;\n} Unused;\n\n')
        text, _ = self.convert('return ((Mine *)arg0)->state;', before=before)
        self.assertIn('return arg0->state;', text)
        self.assertNotIn('Mine', text)
        self.assertNotIn('The actor.', text)
        self.assertIn('Unused', text)  # it had no user before either

    def test_comments_that_name_what_is_gone_are_reported(self):
        stale = rewrite.stale_comments('/* reads + 0x2A of temp_v0 */\nx = *(temp_v0 + 0x2A);\n',
                                       '/* reads + 0x2A of temp_v0 */\nx = actor->angle;\n')
        self.assertEqual(stale, [(1, ['+ 0x2A', 'temp_v0'], '/* reads + 0x2A of temp_v0 */')])


    def test_a_structure_whose_header_the_unit_does_not_include_is_refused(self):
        self.write('include/game_objects.h', '#include "types.h"\ntypedef struct Spawn { s16 x; s16 y; } Spawn;\n')
        text, result = self.convert('return *(s16 *)(arg0 + 2);', {'P|probe|0': 'Spawn'})
        self.assertEqual(result.refused, 'its unit does not include the header that defines Spawn')
        self.assertIn('u8 *arg0', text)
        text, result = self.convert('return *(s16 *)(arg0 + 2);', {'P|probe|0': 'Spawn'},
                                    before='#include "game_objects.h"\n')
        self.assertIn('s32 probe(Spawn *arg0) {\n    return arg0->y;', text)


class PrototypeTests(unittest.TestCase):
    HEADERS = {'include/types.h': b'typedef struct Actor {\n    s32 state;\n} Actor;\n',
               'include/game_objects.h': b'#include "types.h"\ntypedef struct Spawn {\n    s16 x;\n} Spawn;\n'
                                         b'typedef struct Swing {\n    s16 y;\n} Swing;\n',
               'include/game_functions.h': b'#include "types.h"\nstruct Swing;\ns32 one(u8 *);\n',
               'include/globals.h': b'#include "types.h"\n#include "game_objects.h"\n'}

    def test_a_header_names_only_the_structures_it_sees(self):
        headers = convert.Headers(self.HEADERS)
        names = [headers.spelling('include/game_functions.h', label, label) for label in ('Actor', 'Swing', 'Spawn')]
        self.assertEqual(names, ['Actor', 'struct Swing', None])
        self.assertEqual(headers.spelling('include/globals.h', 'Spawn', 'Spawn'), 'Spawn')

    def test_included_headers_are_followed(self):
        found = convert.Headers(self.HEADERS).reached(b'#include "globals.h"\n#include <PR/mbi.h>\n')
        self.assertEqual(found, {'include/globals.h', 'include/game_objects.h', 'include/types.h'})

    def test_shared_structures_come_from_every_header(self):
        with tempfile.TemporaryDirectory() as directory:
            (Path(directory) / 'include').mkdir()
            for path, text in self.HEADERS.items():
                (Path(directory) / path).write_bytes(text)
            self.assertEqual(infer.shared_type_names(Path(directory)), {'Actor', 'Spawn', 'Swing'})

    def test_header_prototypes_take_the_new_type_and_keep_the_name(self):
        text = 's32 one(u8 *actor, s32);\nvoid two(void *, s32 count);\nvoid three(s32 (*)(u8 *), u8 *);\n'
        new, failed = convert.retype_prototypes(text, {'one': {0: 'Actor'}, 'two': {0: 'struct Link'}, 'three': {1: 'Actor'}})
        self.assertEqual(new, 's32 one(Actor *actor, s32);\nvoid two(struct Link *, s32 count);\n'
                              'void three(s32 (*)(u8 *), u8 *);\n')
        self.assertEqual(failed, {'three'})

    def test_parameter_names(self):
        self.assertEqual([convert.parameter_name(text) for text in ('s32 arg0', 's32', 'u8 *', 'struct Actor *a')],
                         ['arg0', '', '', 'a'])


def compiled(functions: dict[str, str], log: str = '', data: str = '') -> gate.Compiled:
    return gate.Compiled(hashlib.sha256(repr((functions, data)).encode()).hexdigest(), functions, log)


class GateTests(unittest.TestCase):
    SOURCE = b's32 one(void) {\n    return 1;\n}\n\ns32 two(void) {\n    return 2;\n}\n'
    FUNCTIONS = [(0, 31, 'one'), (33, 64, 'two')]

    def compare(self, old: gate.Compiled, new: gate.Compiled, edits=()) -> dict[str, str]:
        candidate = gate.Candidate(self.SOURCE, rewrite.apply_edits(self.SOURCE, list(edits)), list(edits),
                                   self.FUNCTIONS)
        return {name: problem.reason for name, problem in gate.Gate.compare('src/a.c', candidate, old, new).items()}

    def test_identical_objects_pass(self):
        self.assertEqual(self.compare(compiled({'one': 'a'}), compiled({'one': 'a'})), {})

    def test_changed_code_names_the_function(self):
        self.assertEqual(self.compare(compiled({'one': 'a', 'two': 'b'}), compiled({'one': 'a', 'two': 'c'})),
                         {'two': 'it would compile to other code'})

    def test_changed_data_blames_the_unit(self):
        self.assertEqual(self.compare(compiled({'one': 'a'}), compiled({'one': 'a'}, data='x')),
                         {'src/a.c': 'its data, section sizes or variable positions would change'})

    def test_new_warnings_name_the_function_in_the_new_text(self):
        warning = 'cfe: Warning 709: src/a.c, line {}: Incompatible pointer type assignment\n     f(x);\n -----^\n'
        old = compiled({'one': 'a'}, warning.format(2))
        edits = [(0, 0, '/* two\n   lines */\n')]
        self.assertEqual(self.compare(old, compiled({'one': 'a'}, warning.format(4)), edits), {})
        self.assertEqual(self.compare(old, compiled({'one': 'a'}, warning.format(4) + warning.format(8)), edits),
                         {'two': 'new warning: Incompatible pointer type assignment'})

    def test_a_unit_without_a_baseline_proves_nothing(self):
        broken = gate.Compiled(None, {}, 'cfe: Error: src/a.c: 1: Cannot open file x.s')
        self.assertIn('does not compile before', self.compare(broken, compiled({}))['src/a.c'])

    def test_function_digests_ignore_where_the_function_lies(self):
        listing = ('Disassembly of section .text:\n\n{0} <one>:\n   {1}:\t03e00008 \tjr\tra\n\n'
                   '{2} <two>:\n   {3}:\t10000001 \tb\t{4} <two+0x8>\n')
        first = gate.function_digests(listing.format('00000000', '0', '00000008', '8', '10'))
        moved = gate.function_digests(listing.format('00000000', '0', '00000010', '10', '18'))
        self.assertEqual(first, moved)
        self.assertEqual(set(first), {'one', 'two'})


class SymbolTests(unittest.TestCase):
    TABLE = ('SYMBOL TABLE:\n00000000 l    d  .bss\t00000000 .bss\n{0} g     O .bss\t00000004 D_1\n'
             '{1} g     O .bss\t00000004 D_2\n00000010 g     F .text\t00000020 func_1\n'
             '00000000         *UND*\t00000000 D_3\n')

    def test_two_variables_that_change_places_are_seen(self):
        first = gate.storage_symbols(self.TABLE.format('00000000', '00000004'))
        self.assertEqual({line.split()[-1] for line in first}, {'.bss', 'D_1', 'D_2'})
        self.assertNotEqual(first, gate.storage_symbols(self.TABLE.format('00000004', '00000000')))


class ContainerTests(unittest.TestCase):
    def test_a_file_the_container_shows_differently_stops_the_gate(self):
        with tempfile.NamedTemporaryFile() as file, mock.patch.object(gate, 'VISIBLE_SECONDS', 0):
            gate.wait_until_visible({file.name: hashlib.sha256(b'').hexdigest()})
            with self.assertRaisesRegex(gate.GateError, 'does not see'):
                gate.wait_until_visible({file.name: hashlib.sha256(b'new').hexdigest()})

    def test_the_request_names_what_the_units_read(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            for path in ('build/tree/include/types.h', 'build/tree/src/a.c'):
                (root / path).parent.mkdir(parents=True)
                (root / path).write_text(path)
            output = json.dumps(['src/a.c', 'digest', {'one': 'x'}, 'log']) + '\n'
            done = subprocess.CompletedProcess([], 0, output, '')
            with mock.patch.object(gate.subprocess, 'run', return_value=done) as run:
                found = gate.container_compiler(root, 'box', 2)(root / 'build/tree', ['src/a.c'])
            self.assertEqual(found, {'src/a.c': gate.Compiled('digest', {'one': 'x'}, 'log')})
            request = json.loads(run.call_args.kwargs['input'])
            self.assertEqual((sorted(request['files']), request['jobs']), (['include/types.h', 'src/a.c'], 2))
            self.assertEqual(run.call_args.args[0][-1], 'build/tree')
            failed = subprocess.CompletedProcess([], 1, '', 'no such container')
            with (mock.patch.object(gate.subprocess, 'run', return_value=failed),
                  self.assertRaisesRegex(gate.GateError, 'no such container')):
                gate.container_compiler(root, 'box', 2)(root / 'build/tree', ['src/a.c'])


def count_findings(tree: Path, checker: Path) -> Counter:
    """Stands in for ./conker rules: typed loads at an offset of a parameter."""
    found: Counter = Counter()
    for path in sorted((tree / 'src').glob('*.c')):
        for name, body in re.findall(r'^\w+ (\w+)\([^;\n]*\) \{\n(.*?)^\}', path.read_text(), re.M | re.S):
            count = len(re.findall(r'\*\(\w+ \*\)\((?:\(u8 \*\))?\w+ \+ \w+\)', body))
            if count:
                found[path.relative_to(tree).as_posix(), name] = count
    return found


NO_TABLES = infer.CallbackTables(b'', 0, {}, {})  # the ROM is there and lists no callback of these units


class RunCases:
    """Whole runs on a small tree; the compiler is a stub."""
    CLANG = CLANG

    def setUp(self):
        super().setUp()
        self.write('include/game_functions.h', HEADER + 's32 angle(u8 *arg0);\ns32 speed(u8 *arg0);\n')
        self.write('src/a.c', PROLOGUE + 's32 angle(u8 *arg0) {\n    return *(s16 *)(arg0 + 4);\n}\n\n'
                                         's32 speed(u8 *arg0) {\n    return *(f32 *)(arg0 + 0x14);\n}\n')
        self.write('src/b.c', PROLOGUE + 's32 caller(Actor *actor) {\n'
                                         '    return angle((u8 *)actor) + speed((u8 *)actor);\n}\n')
        self.before = convert.files_of(self.root)
        self.compiled: set[str] = set()

    def run_tool(self, *arguments: str, broken: str = '', tables=NO_TABLES) -> dict | None:
        """`broken`: text whose function the stub compiles to other code."""
        def compile_units(tree: Path, units: list[str]) -> dict[str, gate.Compiled]:
            found = {}
            self.compiled.update(units)
            for unit in units:
                text = (tree / unit).read_text()
                bodies = re.findall(r'^\w+ (\w+)\([^;\n]*\) \{\n(.*?)^\}', text, re.M | re.S)
                found[unit] = compiled({name: 'changed' if broken and broken in body else 'same'
                                        for name, body in bodies})
            return found

        options = convert.parse_arguments(['--jobs', '1', '--no-cache', *arguments])
        compiler = None if options.no_compile else lambda: compile_units
        load = mock.Mock(side_effect=tables) if isinstance(tables, Exception) else mock.Mock(return_value=tables)
        with (mock.patch.object(convert, 'findings', count_findings), contextlib.redirect_stderr(io.StringIO()),
              mock.patch.object(convert, 'load_callback_tables', load)):
            work = Path(tempfile.mkdtemp(dir=self.root)) / 'run'
            return convert.run(self.root, work, options, self.CLANG, Path('checker'), compiler)

    def report_text(self, report: dict) -> str:
        output = io.StringIO()
        with contextlib.redirect_stdout(output):
            convert.print_report(report, False)
        return output.getvalue()

    def test_a_dry_run_reports_and_writes_nothing(self):
        report = self.run_tool()
        self.assertEqual([row['function'] for row in report['converted']], ['angle', 'speed'])
        self.assertEqual(report['converted'][0]['retyped'], [{'name': 'arg0', 'from': 'u8 *', 'to': 'Actor *'}])
        self.assertEqual([row['function'] for row in report['callers']], ['caller'])
        self.assertEqual(report['findings'], {'before': 2, 'after': 0})
        self.assertEqual(report['files'], ['include/game_functions.h', 'src/a.c', 'src/b.c'])
        self.assertEqual(convert.files_of(self.root), self.before)
        self.assertIn('  angle: arg0 u8 * -> Actor *; 1 accesses\n', self.report_text(report))

    def test_apply_writes_only_what_compiles_to_the_same_code(self):
        report = self.run_tool('--apply', broken='->speeds')
        self.assertEqual([row['function'] for row in report['converted']], ['angle'])
        self.assertEqual([(row['function'], row['reason']) for row in report['left']],
                         [('speed', 'it would compile to other code')])
        self.assertIn('s32 angle(Actor *arg0) {\n    return arg0->angle;\n}', self.read('src/a.c'))
        self.assertIn('s32 speed(u8 *arg0) {\n    return *(f32 *)(arg0 + 0x14);\n}', self.read('src/a.c'))
        self.assertIn('return angle(actor) + speed((u8 *)actor);', self.read('src/b.c'))
        self.assertEqual(self.read('include/game_functions.h'),
                         HEADER + 's32 angle(Actor *arg0);\ns32 speed(u8 *arg0);\n')
        self.assertEqual(set(convert.files_of(self.root)), set(self.before))

    def test_apply_needs_the_callback_tables(self):
        with self.assertRaisesRegex(SystemExit, "needs the ROM's callback tables .no ROM.*nothing written"):
            self.run_tool('--apply', tables=ValueError('no ROM'))
        self.assertEqual(convert.files_of(self.root), self.before)

    def test_a_dry_run_without_the_tables_warns_first(self):
        report = self.run_tool(tables=ImportError('no yaml'))
        self.assertRegex(self.report_text(report), r'^WARNING: .*no yaml.*effect objects are not recognised')

    def test_filters_and_skips_select_functions(self):
        report = self.run_tool('speed', 'sped', '--no-compile')
        self.assertEqual([row['function'] for row in report['converted']], ['speed'])
        self.assertEqual(report['notes'][0], 'sped: no function with R4 findings')
        report = self.run_tool('src/a.c', '--skip', 'speed')
        self.assertEqual([row['function'] for row in report['converted']], ['angle'])

    def test_nothing_is_selected_without_findings(self):
        self.assertIsNone(self.run_tool('caller'))

    def test_the_gate_compiles_every_unit_a_changed_header_can_reach(self):
        self.write('src/c.c', PROLOGUE + 'void start(s32 (*)(u8 *));\nvoid probe(void) {\n    start(&angle);\n}\n')
        self.write('src/d.c', PROLOGUE + '// hoist-externs: leave, headers move its storage\ns32 D_1;\n')
        self.write('src/e.c', PROLOGUE + '// speaks of angle only\ns32 D_2;\n')
        self.run_tool()
        self.assertEqual(self.compiled, {'src/a.c', 'src/b.c', 'src/c.c', 'src/d.c'})


@needs_clang
class RunTests(RunCases, TreeCase):
    """Runs with clang and worker processes."""


class StubbedRunTests(RunCases, TreeCase):
    """The same runs where no clang is installed: facts and rewrites are written out here."""
    CLANG = 'no clang'
    REWRITES = {
        'src/a.c': {'angle': [('s32 angle(u8 *arg0)', 's32 angle(Actor *arg0)'), ('*(s16 *)(arg0 + 4)', 'arg0->angle')],
                    'speed': [('s32 speed(u8 *arg0)', 's32 speed(Actor *arg0)'),
                              ('*(f32 *)(arg0 + 0x14)', 'arg0->speeds[0]')]},
        'src/b.c': {'angle': [('angle((u8 *)actor)', 'angle(actor)')], 'speed': [('speed((u8 *)actor)', 'speed(actor)')]}}

    def read_facts(self, unit: str) -> facts.UnitFacts | str:
        if unit == 'src/a.c':
            return unit_facts(unit, {'angle': {'arg0': 'u8 *'}, 'speed': {'arg0': 'u8 *'}},
                              accesses=[('P|angle|0', 4, 's16'), ('P|speed|0', 0x14, 'f32')])
        if unit == 'src/b.c':
            return unit_facts(unit, {'caller': {'actor': 'Actor *'}}, mentions=['angle', 'speed'],
                              edges=[('P|angle|0', 'P|caller|0'), ('P|speed|0', 'P|caller|0')])
        return f'{unit}: clang gave no syntax tree'  # the gate must not depend on it

    def convert_unit(self, job: tuple) -> tuple[str, convert.UnitResult]:
        unit, assignment, _, _ = job
        text = (self.root / unit).read_text()
        results: dict[str, rewrite.Result] = {}
        for callee, changes in self.REWRITES.get(unit, {}).items():
            if f'P|{callee}|0' in assignment:
                name = callee if unit == 'src/a.c' else 'caller'
                result = results.setdefault(name, rewrite.Result())
                result.edits += [(text.index(old), text.index(old) + len(old), new) for old, new in changes]
                result.accesses += unit == 'src/a.c'
        edits = [edit for result in results.values() for edit in result.edits]
        functions = [(match.start(), match.end(), match[1])
                     for match in re.finditer(r'^\w+ (\w+)\([^;\n]*\) \{\n.*?^\}', text, re.M | re.S)]
        source = text.encode()
        return unit, convert.UnitResult(results, gate.Candidate(source, rewrite.apply_edits(source, edits), edits, functions))

    def run_tool(self, *arguments: str, **options) -> dict | None:
        pool = SimpleNamespace(map=lambda function, jobs, chunksize=1: map(function, jobs))
        with (mock.patch.object(convert, 'worker_pool', lambda *_: contextlib.nullcontext(pool)),
              mock.patch.object(convert, 'read_facts', self.read_facts),
              mock.patch.object(convert, 'convert_unit', self.convert_unit)):
            return super().run_tool(*arguments, **options)

    def test_units_without_a_syntax_tree_are_named(self):
        self.write('src/c.c', PROLOGUE)
        self.assertEqual(self.run_tool()['notes'], ['not analysed: src/c.c: clang gave no syntax tree'])


class WriteTests(TreeCase):
    """`write_changes` leaves all files changed or none."""

    def setUp(self):
        super().setUp()
        for name in 'abcde':
            self.write(f'src/{name}.c', f'old {name}\n')
        (self.root / 'src/a.c').chmod(0o755)
        self.before = convert.files_of(self.root)
        self.changes = {f'src/{name}.c': f'new {name}\n'.encode() for name in 'abcde'}

    def write_all(self) -> None:
        convert.write_changes(self.root, self.before, self.changes)

    def fail_at(self, owner, name: str, count: int, action) -> mock._patch:
        """Run `action` instead of the call number `count` and all later ones."""
        original, calls = getattr(owner, name), []

        def call(*arguments, **options):
            calls.append(arguments)
            return action(*arguments) if len(calls) >= count else original(*arguments, **options)
        return mock.patch.object(owner, name, call)

    @staticmethod
    def no_space(*_):
        raise OSError(errno.ENOSPC, 'No space left on device')

    def test_all_files_are_written_and_nothing_is_left_beside_them(self):
        self.write_all()
        self.assertEqual(convert.files_of(self.root), self.before | self.changes)
        self.assertEqual((self.root / 'src/a.c').stat().st_mode & 0o777, 0o755)

    def test_a_tree_that_changed_meanwhile_is_not_written(self):
        self.write('src/b.c', 'edited')
        with self.assertRaisesRegex(SystemExit, 'changed during the run'):
            self.write_all()
        self.assertEqual(self.read('src/a.c'), 'old a\n')

    def test_a_full_disk_stops_the_run_before_a_source_changes(self):
        with (self.fail_at(convert.shutil, 'copymode', 3, self.no_space),
              self.assertRaisesRegex(SystemExit, 'No space left on device; nothing written')):
            self.write_all()
        self.assertEqual(convert.files_of(self.root), self.before)

    def test_a_failing_rename_is_undone(self):
        failed = []

        def fail_once(source, target):
            if not failed:
                failed.append(target)
                self.no_space()
            os.rename(source, target)
        with self.fail_at(convert.os, 'replace', 3, fail_once), self.assertRaisesRegex(SystemExit, 'nothing written'):
            self.write_all()
        self.assertEqual(convert.files_of(self.root), self.before)

    def test_a_signal_while_writing_is_undone(self):
        for number in (signal.SIGTERM, signal.SIGHUP):
            sent = []

            def interrupted(source, target):
                os.rename(source, target)
                if not sent:
                    sent.append(number)
                    os.kill(os.getpid(), number)
            with (self.subTest(number), convert.signals((number,), convert.stop),
                  self.fail_at(convert.os, 'replace', 3, interrupted), self.assertRaises(SystemExit) as raised):
                self.write_all()
            self.assertEqual(raised.exception.code, 128 + number)
            self.assertEqual(convert.files_of(self.root), self.before)

    def test_a_file_that_cannot_be_restored_is_named_and_the_others_are_restored(self):
        def fail(source, target):
            if (Path(target).name, Path(source).suffix) in (('d.c', convert.NEW), ('b.c', convert.OLD)):
                self.no_space()
            os.rename(source, target)
        with self.fail_at(convert.os, 'replace', 1, fail), self.assertRaises(SystemExit) as raised:
            self.write_all()
        self.assertRegex(str(raised.exception), r'not restored.*: src/b\.c$')
        texts = convert.files_of(self.root)
        self.assertEqual([texts[f'src/{name}.c'] for name in 'acde'],
                         [self.before[f'src/{name}.c'] for name in 'acde'])
        self.assertEqual(texts['src/b.c' + convert.OLD], b'old b\n')
        with self.assertRaisesRegex(SystemExit, 'changed during the run'):
            self.write_all()
        self.before = texts
        with self.assertRaisesRegex(SystemExit, 'files of a run that was killed'):  # never overwrites the old text
            self.write_all()
        self.assertEqual(self.read('src/b.c' + convert.OLD), 'old b\n')


class BlameTests(unittest.TestCase):
    def test_a_callee_several_callers_cannot_follow_is_given_up(self):
        program = mock.Mock(unit_of={'callee': 'src/a.c'})
        session = convert.Session(program, None, set(), set(), None, None, {}, assignment={'P|callee|0': 'Actor'})
        problem = gate.Problem('src/b.c', 'new warning', 'callee(x);')
        self.assertEqual(set(session.blame_callees({'one': problem, 'two': problem})), {'callee'})
        self.assertEqual(set(session.blame_callees({'one': problem})), {'one'})


class CommandTests(unittest.TestCase):
    def main(self, root: Path, run) -> tuple[int, str]:
        (root / convert.CHECKER).parent.mkdir(parents=True, exist_ok=True)
        (root / convert.CHECKER).touch()
        errors = io.StringIO()
        with (mock.patch.object(convert, 'ROOT', root), mock.patch.object(convert, 'run', run),
              mock.patch.object(convert, 'find_clang', return_value='clang'), contextlib.redirect_stderr(errors)):
            return convert.main(['--no-compile', '--jobs', '1']), errors.getvalue()

    def test_the_working_copy_goes_however_the_run_ends(self):
        def fail(root, work, *_):
            work.mkdir(parents=True)
            raise gate.GateError('no container')

        def interrupted(root, work, *_):
            work.mkdir(parents=True)
            os.kill(os.getpid(), signal.SIGTERM)

        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            self.assertEqual(self.main(root, fail), (1, 'error: no container; nothing written\n'))
            handler = signal.getsignal(signal.SIGTERM)
            with self.assertRaises(SystemExit) as raised:
                self.main(root, interrupted)
            self.assertEqual(raised.exception.code, 128 + signal.SIGTERM)
            self.assertEqual(signal.getsignal(signal.SIGTERM), handler)
            self.assertEqual(list((root / convert.WORK).iterdir()), [])

    def test_only_working_copies_of_dead_runs_are_deleted(self):
        ended = subprocess.Popen([sys.executable, '-c', ''])
        ended.wait()
        with tempfile.TemporaryDirectory() as directory:
            names = [f'run-{ended.pid}', f'run-{os.getpid()}', 'run-notes', 'cache']
            for name in names:
                (Path(directory) / name / 'src').mkdir(parents=True)
            convert.remove_stale_runs(Path(directory))
            self.assertEqual({path.name for path in Path(directory).iterdir()}, set(names[1:]))

    def test_a_missing_clang_is_said_plainly(self):
        errors = io.StringIO()
        with mock.patch.object(convert, 'find_clang', return_value=None), contextlib.redirect_stderr(errors):
            self.assertEqual(convert.main([]), 1)
        self.assertIn('needs clang on the host', errors.getvalue())

    def test_apply_requires_the_gate(self):
        with contextlib.redirect_stderr(io.StringIO()), self.assertRaises(SystemExit):
            convert.parse_arguments(['--apply', '--no-compile'])


if __name__ == '__main__':
    unittest.main()
