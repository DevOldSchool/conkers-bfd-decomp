from __future__ import annotations

from collections import Counter
import contextlib
import hashlib
import io
from pathlib import Path
import pickle
import re
import struct
import sys
import tempfile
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


class PrototypeTests(unittest.TestCase):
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
                         {'src/a.c': 'its data or section sizes would change'})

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


def count_findings(tree: Path, checker: Path) -> Counter:
    """Stands in for ./conker rules: typed loads at an offset of a parameter."""
    found: Counter = Counter()
    for path in sorted((tree / 'src').glob('*.c')):
        for name, body in re.findall(r'^\w+ (\w+)\([^;\n]*\) \{\n(.*?)^\}', path.read_text(), re.M | re.S):
            count = len(re.findall(r'\*\(\w+ \*\)\((?:\(u8 \*\))?\w+ \+ \w+\)', body))
            if count:
                found[path.relative_to(tree).as_posix(), name] = count
    return found


@needs_clang
class RunTests(TreeCase):
    def setUp(self):
        super().setUp()
        self.write('include/game_functions.h', 's32 angle(u8 *arg0);\ns32 speed(u8 *arg0);\n')
        self.write('src/a.c', PROLOGUE + 's32 angle(u8 *arg0) {\n    return *(s16 *)(arg0 + 4);\n}\n\n'
                                         's32 speed(u8 *arg0) {\n    return *(f32 *)(arg0 + 0x14);\n}\n')
        self.write('src/b.c', PROLOGUE + 's32 caller(Actor *actor) {\n'
                                         '    return angle((u8 *)actor) + speed((u8 *)actor);\n}\n')
        self.before = convert.files_of(self.root)

    def run_tool(self, *arguments: str, broken: str = '') -> dict | None:
        """`broken`: text whose function the stub compiles to other code."""
        def compile_units(tree: Path, units: list[str]) -> dict[str, gate.Compiled]:
            found = {}
            for unit in units:
                text = (tree / unit).read_text()
                bodies = re.findall(r'^\w+ (\w+)\([^;\n]*\) \{\n(.*?)^\}', text, re.M | re.S)
                found[unit] = compiled({name: 'changed' if broken and broken in body else 'same'
                                        for name, body in bodies})
            return found

        options = convert.parse_arguments(['--jobs', '1', '--no-cache', *arguments])
        compiler = None if options.no_compile else lambda: compile_units
        with (mock.patch.object(convert, 'findings', count_findings), contextlib.redirect_stderr(io.StringIO())):
            work = Path(tempfile.mkdtemp(dir=self.root)) / 'run'
            return convert.run(self.root, work, options, CLANG, Path('checker'), compiler)

    def test_a_dry_run_reports_and_writes_nothing(self):
        report = self.run_tool()
        self.assertEqual([row['function'] for row in report['converted']], ['angle', 'speed'])
        self.assertEqual(report['converted'][0]['retyped'], [{'name': 'arg0', 'from': 'u8 *', 'to': 'Actor *'}])
        self.assertEqual([row['function'] for row in report['callers']], ['caller'])
        self.assertEqual(report['findings'], {'before': 2, 'after': 0})
        self.assertEqual(report['files'], ['include/game_functions.h', 'src/a.c', 'src/b.c'])
        self.assertEqual(convert.files_of(self.root), self.before)
        output = io.StringIO()
        with contextlib.redirect_stdout(output):
            convert.print_report(report, False)
        self.assertIn('  angle: arg0 u8 * -> Actor *; 1 accesses\n', output.getvalue())

    def test_apply_writes_only_what_compiles_to_the_same_code(self):
        report = self.run_tool('--apply', broken='->speeds')
        self.assertEqual([row['function'] for row in report['converted']], ['angle'])
        self.assertEqual([(row['function'], row['reason']) for row in report['left']],
                         [('speed', 'it would compile to other code')])
        self.assertIn('s32 angle(Actor *arg0) {\n    return arg0->angle;\n}', self.read('src/a.c'))
        self.assertIn('s32 speed(u8 *arg0) {\n    return *(f32 *)(arg0 + 0x14);\n}', self.read('src/a.c'))
        self.assertIn('return angle(actor) + speed((u8 *)actor);', self.read('src/b.c'))
        self.assertEqual(self.read('include/game_functions.h'), 's32 angle(Actor *arg0);\ns32 speed(u8 *arg0);\n')

    def test_filters_and_skips_select_functions(self):
        report = self.run_tool('speed', 'sped', '--no-compile')
        self.assertEqual([row['function'] for row in report['converted']], ['speed'])
        self.assertEqual(report['notes'][0], 'sped: no function with R4 findings')
        report = self.run_tool('src/a.c', '--skip', 'speed')
        self.assertEqual([row['function'] for row in report['converted']], ['angle'])

    def test_nothing_is_selected_without_findings(self):
        self.assertIsNone(self.run_tool('caller'))

    def test_a_tree_that_changed_meanwhile_is_not_written(self):
        self.write('src/b.c', PROLOGUE)
        with self.assertRaisesRegex(SystemExit, 'changed during the run'):
            convert.write_changes(self.root, self.before, {'src/a.c': b''})
        self.assertEqual((self.root / 'src/a.c').read_bytes(), self.before['src/a.c'])


class BlameTests(unittest.TestCase):
    def test_a_callee_several_callers_cannot_follow_is_given_up(self):
        program = mock.Mock(unit_of={'callee': 'src/a.c'})
        session = convert.Session(program, None, set(), set(), None, {}, assignment={'P|callee|0': 'Actor'})
        problem = gate.Problem('src/b.c', 'new warning', 'callee(x);')
        self.assertEqual(set(session.blame_callees({'one': problem, 'two': problem})), {'callee'})
        self.assertEqual(set(session.blame_callees({'one': problem})), {'one'})


class CommandTests(unittest.TestCase):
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
