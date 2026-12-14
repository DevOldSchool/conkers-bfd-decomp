from __future__ import annotations

from pathlib import Path
import shutil
import struct
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'scripts'))
import r4_convert as r4

# Synthetic sources and objects; these fixtures are not copied project or ROM material.
FIXTURES = ROOT / 'tests/fixtures/r4_convert'
CC = shutil.which('cc') or shutil.which('gcc')
FOREIGN = {'D_80002000': 'FixtureWorld in src/other.c'}
UNIT = Path('src/fixture.c')


def accept(text: str) -> None:
    return None


def convert(text: str, check=accept, **options) -> tuple[str, dict]:
    return r4.convert_unit(UNIT, text, {}, check, FOREIGN, **options)


def function(body: str, parameters: str = 'u8 *arg0', prefix: str = '') -> str:
    return f'#include "types.h"\n{prefix}\ns32 probe({parameters}) {{\n{body}\n}}\n'


def elf(text: bytes, relocations: list[tuple[int, int, str]] = (), functions: dict[str, int] | None = None,
        debug: bytes = b'debug') -> bytes:
    """A minimal 32-bit big-endian relocatable object with .text, .rel.text and .mdebug."""
    names = ['', '.text', '.rel.text', '.symtab', '.strtab', '.shstrtab', '.mdebug']
    shstrtab = b''
    name_offsets = []
    for name in names:
        name_offsets.append(len(shstrtab))
        shstrtab += name.encode() + b'\0'
    strtab = b'\0'
    symbols = [struct.pack('>IIIBBH', 0, 0, 0, 0, 0, 0)]
    index_of: dict[str, int] = {}
    for name, value in (functions or {}).items():
        index_of[name] = len(symbols)
        symbols.append(struct.pack('>IIIBBH', len(strtab), value, 0, 0x12, 0, 1))
        strtab += name.encode() + b'\0'
    rel = b''
    for where, kind, name in relocations:
        if name not in index_of:
            index_of[name] = len(symbols)
            symbols.append(struct.pack('>IIIBBH', len(strtab), 0, 0, 0x10, 0, 0))
            strtab += name.encode() + b'\0'
        rel += struct.pack('>II', where, index_of[name] << 8 | kind)
    symtab = b''.join(symbols)
    bodies = [b'', text, rel, symtab, strtab, shstrtab, debug]
    kinds = [0, 1, 9, 2, 3, 3, 0x70000005]
    flags = [0, 6, 0, 0, 0, 0, 0]
    links = [0, 0, 3, 4, 0, 0, 0]
    infos = [0, 0, 1, 1, 0, 0, 0]
    data = bytearray(52)
    headers = b''
    for i, body in enumerate(bodies):
        offset = len(data)
        data += body
        headers += struct.pack('>10I', name_offsets[i], kinds[i], flags[i], 0, offset, len(body), links[i],
                               infos[i], 4, 16 if i == 3 else 8 if i == 2 else 0)
    shoff = len(data)
    data += headers
    data[:52] = struct.pack('>16sHHIIIIIHHHHHH', b'\x7fELF\x01\x02\x01' + b'\0' * 9, 1, 8, 1, 0, 0, shoff, 0,
                            52, 0, 0, 40, len(bodies), 5)
    return bytes(data)


class RewriteTests(unittest.TestCase):
    def test_fixture_unit_matches_the_expected_source(self):
        final, report = convert((FIXTURES / 'input.c').read_text())
        self.assertEqual(final, (FIXTURES / 'expected.c').read_text())
        self.assertEqual(report['converted'], ['fixture_param', 'fixture_nested', 'fixture_global_b'])
        self.assertEqual(report['partial'], ['fixture_typed', 'fixture_left'])
        self.assertEqual(report['untouched'], ['fixture_global_a'])
        self.assertEqual(report['reverted'], [])

    def test_typed_access_becomes_a_member_of_a_generated_struct(self):
        final, _ = convert(function('    return *(s32 *)(arg0 + 0x2C) + *(s32 *)((u8 *)arg0 + 0x2C);'))
        self.assertIn('typedef struct ProbeArg0 {\n    /* 0x00 */ u8 unk_00[0x2C];\n'
                      '    /* 0x2C */ s32 unk_2C;\n} ProbeArg0;\n', final)
        self.assertIn('return ((ProbeArg0 *)arg0)->unk_2C + ((ProbeArg0 *)arg0)->unk_2C;', final)

    def test_struct_goes_above_the_function_header_comment(self):
        text = '#include "types.h"\n\n/* Header comment. */\ns32 probe(u8 *arg0) {\n    return *(s32 *)(arg0 + 4);\n}\n'
        final, _ = convert(text)
        self.assertIn('} ProbeArg0;\n\n/* Header comment. */\ns32 probe(u8 *arg0) {', final)

    def test_address_and_arrow_forms(self):
        final, _ = convert(function('    use((f32 *)(arg0 + 8));\n    return ((Vec3i *)(arg0 + 0x10))->y;',
                                    prefix='typedef struct Vec3i { s32 x, y, z; } Vec3i;\nvoid use(f32 *);'))
        self.assertIn('use(&((ProbeArg0 *)arg0)->unk_08);', final)
        self.assertIn('return ((ProbeArg0 *)arg0)->unk_10.y;', final)
        self.assertIn('/* 0x10 */ Vec3i unk_10;', final)

    def test_byte_address_becomes_an_array_for_the_unknown_range(self):
        final, _ = convert(function('    use((u8 *)arg0 + 0x10);\n    return *(s32 *)(arg0 + 0x20);',
                                    prefix='void use(u8 *);'))
        self.assertIn('/* 0x10 */ u8 unk_10[0x10];', final)
        self.assertIn('use(((ProbeArg0 *)arg0)->unk_10);', final)

    def test_byte_address_of_a_typed_member_keeps_its_cast(self):
        final, _ = convert(function('    use((u8 *)arg0 + 0x10);\n    return *(s32 *)(arg0 + 0x10);',
                                    prefix='void use(u8 *);'))
        self.assertIn('use((u8 *)&((ProbeArg0 *)arg0)->unk_10);', final)

    def test_narrower_read_of_a_member_goes_through_a_cast(self):
        final, _ = convert(function('    return *(s32 *)(arg0 + 4) + *(u16 *)(arg0 + 4);'))
        self.assertIn('/* 0x04 */ s32 unk_04;', final)
        self.assertIn('((ProbeArg0 *)arg0)->unk_04 + *(u16 *)&((ProbeArg0 *)arg0)->unk_04;', final)

    def test_pointer_members_read_as_another_pointer_use_a_value_cast(self):
        final, _ = convert(function('    use(*(void **)(arg0 + 4));\n    *(u8 **)(arg0 + 4) = arg0;\n'
                                    '    *(u8 **)(arg0 + 4) = arg0;\n    *(u8 **)(arg0 + 4) = arg0;\n'
                                    '    *(void **)(arg0 + 4) = arg0;\n    return 0;',
                                    prefix='void use(void *);'))
        self.assertIn('/* 0x04 */ u8 *unk_04;', final)
        self.assertIn('use((void *)((ProbeArg0 *)arg0)->unk_04);', final)
        self.assertIn('*(void * *)&((ProbeArg0 *)arg0)->unk_04 = arg0;', final)

    def test_existing_struct_members_are_used(self):
        prefix = ('typedef struct Actor { s32 state; f32 speed; s16 counts[4]; u8 pad10[0x10]; u8 flags; } Actor;')
        body = ('    *(f32 *)((u8 *)actor + 4) = 2.0f;\n    *(s16 *)((u8 *)actor + 0xC) = 1;\n'
                '    ((u8 *)actor)[0x20] = 1;\n    return *(s32 *)((u8 *)actor + 0x14);')
        final, report = convert(function(body, 'Actor *actor', prefix))
        self.assertIn('actor->speed = 2.0f;', final)
        self.assertIn('actor->counts[2] = 1;', final)
        self.assertIn('actor->flags = 1;', final)
        self.assertIn('return *(s32 *)((u8 *)actor + 0x14);', final)
        self.assertNotIn('typedef struct Probe', final)
        self.assertEqual(report['functions']['probe']['left'][0]['reason'],
                         '0x14 is in padding member pad10 of Actor')

    def test_types_the_struct_could_not_name_are_left(self):
        body = ('    typedef struct { s32 a; } Entry;\n'
                '    return (*(Entry **)(arg0 + 4))->a + *(s32 *)((u8 *)late + 4) + (*(Late **)(arg0 + 8))->b;')
        text = function(body, 'u8 *arg0, struct Late *late') + 'typedef struct Late { s32 a; s32 b; } Late;\n'
        final, report = convert(text)
        self.assertEqual(final, text)
        self.assertEqual(sorted(left['reason'] for left in report['functions']['probe']['left']),
                         ['Late is defined after probe', 'struct Late is defined after probe',
                          'type Entry is not declared at file scope'])

    def test_incomplete_struct_base_is_left(self):
        final, report = convert(function('    return *(s32 *)((u8 *)view + 4);', 'View *view',
                                         'typedef struct View View;'))
        self.assertEqual(report['untouched'], ['probe'])
        self.assertEqual(report['functions']['probe']['left'][0]['reason'], 'base has incomplete type View')
        self.assertNotIn('unk_04', final)

    def test_accesses_the_plan_leaves_alone(self):
        cases = {
            '    return *(s32 *)(arg0 - 4);': 'negative offset',
            '    return *(volatile s32 *)(arg0 + 4);': 'volatile cast',
            '    return *(s32 *)(arg0 + 6);': 'offset 0x6 is misaligned for s32',
            '    return *(s32 *)(arg0 + 4) + *(s32 *)(arg0 + 4) + *(s16 *)(arg0 + 6);': 'overlaps unk_04',
            '    return *(Mystery *)(arg0 + 4);': 'type Mystery is not declared at file scope',
        }
        for body, reason in cases.items():
            with self.subTest(body=body):
                _, report = convert(function(body))
                self.assertIn(reason, [left['reason'] for left in report['functions']['probe']['left']])

    def test_expressions_that_are_not_offsets_are_not_touched(self):
        for body in ('    return ((u8 *)&word)[3];', '    return arg0[4];', '    return *(s32 *)arg0;'):
            with self.subTest(body=body):
                text = function(body, 'u8 *arg0, s32 word')
                final, report = convert(text)
                self.assertEqual(final, text)
                self.assertEqual(report['functions'], {})

    def test_reported_shapes_that_are_not_a_member_are_left_with_the_reason(self):
        # the rule reports these; none is `base + constant` read as one member
        for body in ('    return *(u8 *)arg0 + 5;', '    return *((u8 *)arg0 + 4 * word);',
                     '    return *(s16 *)(arg0 + 0x20 + word * 2);'):
            with self.subTest(body=body):
                text = function(body, 'u8 *arg0, s32 word')
                final, report = convert(text)
                self.assertEqual(final, text)
                self.assertEqual(report['untouched'], ['probe'])
                self.assertEqual(report['functions']['probe']['left'][0]['reason'], r4.UNSUPPORTED)

    def test_second_run_keeps_the_struct_a_base_already_has(self):
        first, _ = convert(function('    return *(s32 *)(arg0 + 0x10);'))
        text = first.replace('return ', 'return *(s16 *)(arg0 + 0x12) + *(u8 *)(arg0 + 4) + ')
        final, report = convert(text)
        self.assertEqual(final, text)
        self.assertEqual([left['reason'] for left in report['functions']['probe']['left']],
                         ['0x12 is inside member unk_10', '0x4 is in the unknown range unk_00 of ProbeArg0'])

    def test_access_exposed_by_an_inner_rewrite_is_converted_in_the_same_run(self):
        # without the extra accesses, the inner rewrite leaves `(u8 *)x->unk_04 + 8`, which the rule reports
        def check(text: str) -> str | None:
            return '.text differs' if 'unk_3D' in text else None

        body = '    return *(s32 *)((u8 *)*(void **)(arg0 + 4) + 8) + arg0[0x3D];'
        final, report = convert(function(body), check)
        self.assertEqual(report['converted'], ['probe'])
        self.assertIn('((ProbeArg0Unk4 *)((ProbeArg0 *)arg0)->unk_04)->unk_08 + arg0[0x3D];', final)

    def test_index_on_a_byte_pointer_is_converted_only_beside_a_finding(self):
        final, _ = convert(function('    return arg0[0x3D] + *(s32 *)(arg0 + 4);'))
        self.assertIn('((ProbeArg0 *)arg0)->unk_3D + ((ProbeArg0 *)arg0)->unk_04', final)
        final, _ = convert(function('    return arg0[0x3D] + *(s32 *)(arg0 + 4);'), companions=False)
        self.assertIn('arg0[0x3D] + ((ProbeArg0 *)arg0)->unk_04', final)

    def test_one_global_gets_one_struct_for_the_unit(self):
        text = ('#include "types.h"\nextern u8 *D_80001000;\n'
                'void first(void) {\n    *(s32 *)((u8 *)D_80001000 + 4) = 1;\n}\n'
                'void second(void) {\n    *(s16 *)((u8 *)D_80001000 + 8) = 1;\n}\n')
        final, _ = convert(text)
        self.assertEqual(final.count('typedef struct'), 1)
        self.assertIn('((FirstD80001000 *)D_80001000)->unk_08 = 1;', final)

    def test_global_with_a_struct_type_elsewhere_gets_no_second_struct(self):
        text = ('#include "types.h"\nextern u8 *D_80002000;\n'
                'void first(void) {\n    *(s32 *)((u8 *)D_80002000 + 4) = 1;\n}\n')
        final, report = convert(text)
        self.assertEqual(final, text)
        self.assertEqual(report['functions']['first']['left'][0]['reason'],
                         "'D_80002000' is declared as FixtureWorld in src/other.c elsewhere")

    def test_generated_names_do_not_collide_with_existing_types(self):
        final, _ = convert(function('    return *(s32 *)(arg0 + 4);', prefix='typedef struct ProbeArg0 { s32 a; } ProbeArg0;'))
        self.assertIn('typedef struct ProbeArg02 {', final)

    def test_generated_structs_with_the_same_members_are_emitted_once(self):
        body = '    return *(s32 *)(arg0 + 4) + *(s16 *)(arg0 + 8) + *(f32 *)(arg0 + 0xC)'
        text = ('#include "types.h"\n'
                f's32 first(u8 *arg0) {{\n{body};\n}}\n'
                f's32 second(u8 *arg0) {{\n{body};\n}}\n'
                f's32 third(u8 *arg0) {{\n{body} + *(s32 *)(arg0 + 0x10);\n}}\n'
                's32 fourth(u8 *arg0) {\n    return *(s32 *)(arg0 + 4);\n}\n'
                's32 fifth(u8 *arg0) {\n    return *(s32 *)(arg0 + 4);\n}\n')
        final, _ = convert(text)
        self.assertEqual(final.count('typedef struct'), 4)
        self.assertNotIn('SecondArg0', final)
        self.assertIn('s32 second(u8 *arg0) {\n    return ((FirstArg0 *)arg0)->unk_04', final)
        self.assertIn('((ThirdArg0 *)arg0)->unk_10', final)
        self.assertIn('((FifthArg0 *)arg0)->unk_04', final)  # too few members to call it the same struct

    def test_parked_candidates_are_not_rewritten(self):
        text = ('#include "types.h"\n#if 0 /* CONKER_DEFERRED_CANDIDATE probe CURRENT (40) */\n'
                's32 probe(u8 *arg0) {\n    return *(s32 *)(arg0 + 4);\n}\n#endif\n')
        final, report = convert(text)
        self.assertEqual(final, text)
        self.assertEqual(report['functions'], {})


class GateTests(unittest.TestCase):
    TEXT = ('#include "types.h"\n'
            's32 first(u8 *arg0) {\n    return *(s32 *)(arg0 + 4);\n}\n'
            's32 second(u8 *arg0) {\n    return *(s32 *)(arg0 + 4) + *(s32 *)(arg0 + 8) + *(s32 *)(arg0 + 0xC);\n}\n'
            's32 third(u8 *arg0) {\n    return *(s32 *)(arg0 + 4);\n}\n')

    def test_function_whose_rewrite_changes_bytes_is_reverted(self):
        calls = []

        def check(text: str) -> str | None:
            calls.append(text)
            return '.text differs' if 'SecondArg0' in text else None

        final, report = convert(self.TEXT, check)
        self.assertEqual(report['converted'], ['first', 'third'])
        self.assertEqual(report['reverted'], ['second'])
        self.assertEqual(report['functions']['second']['reason'], '.text differs')
        self.assertIn('return *(s32 *)(arg0 + 4) + *(s32 *)(arg0 + 8) + *(s32 *)(arg0 + 0xC);', final)
        self.assertIn('((ThirdArg0 *)arg0)->unk_04', final)
        self.assertEqual(final, calls[-1])  # the kept source is one the gate accepted

    def test_partial_keeps_the_accesses_that_do_not_change_bytes(self):
        def check(text: str) -> str | None:
            return '.text differs' if '((SecondArg0 *)arg0)->unk_08' in text else None

        final, report = convert(self.TEXT, check, partial=True)
        self.assertEqual(report['bytes-partial'], ['second'])
        self.assertIn('((SecondArg0 *)arg0)->unk_04 + *(s32 *)(arg0 + 8) + ((SecondArg0 *)arg0)->unk_0C', final)
        self.assertNotIn('unk_08;', final)
        self.assertEqual([left['reason'] for left in report['functions']['second']['left']], [r4.BYTES_CHANGE])

    def test_unit_that_passes_whole_needs_one_check(self):
        calls = []
        convert(self.TEXT, lambda text: calls.append(text))
        self.assertEqual(len(calls), 1)

    def test_only_named_functions_are_converted(self):
        final, report = convert(self.TEXT, only={'third'})
        self.assertEqual(report['converted'], ['third'])
        self.assertNotIn('FirstArg0', final)


class ObjectComparisonTests(unittest.TestCase):
    def test_debug_information_is_not_compared(self):
        base = r4.object_view(elf(b'\x01\x02\x03\x04' * 4, [(4, 5, 'D_80001000')], {'first': 0}, b'one'))
        same = r4.object_view(elf(b'\x01\x02\x03\x04' * 4, [(4, 5, 'D_80001000')], {'first': 0}, b'another'))
        self.assertIsNone(r4.view_difference(base, same))
        self.assertEqual(r4.view_digest(base), r4.view_digest(same))

    def test_changed_instruction_names_the_function(self):
        base = r4.object_view(elf(b'\0' * 16, functions={'first': 0, 'second': 8}))
        changed = r4.object_view(elf(b'\0' * 12 + b'\0\0\0\x01', functions={'first': 0, 'second': 8}))
        self.assertEqual(r4.view_difference(base, changed), '.text differs (first changed: second)')

    def test_changed_size_relocation_and_symbol_are_differences(self):
        base = r4.object_view(elf(b'\0' * 16, [(4, 5, 'D_80001000')], {'first': 0}))
        longer = r4.object_view(elf(b'\0' * 20, [(4, 5, 'D_80001000')], {'first': 0}))
        self.assertTrue(r4.view_difference(base, longer).startswith('.text size 0x10 -> 0x14'))
        other_symbol = r4.object_view(elf(b'\0' * 16, [(4, 5, 'D_80001004')], {'first': 0}))
        self.assertEqual(r4.view_difference(base, other_symbol), 'relocations .text differs')
        moved = r4.object_view(elf(b'\0' * 16, [(4, 5, 'D_80001000')], {'first': 4}))
        self.assertEqual(r4.view_difference(base, moved), 'symbols differs')


@unittest.skipUnless(CC, 'requires a host C compiler')
class RuleCheckerAgreementTests(unittest.TestCase):
    """The rewritten fixture has no R4 finding left except the accesses the report lists."""

    def test_rewritten_fixture_clears_the_reported_findings(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            binary = root / 'rules_check'
            subprocess.run([CC, '-std=c99', '-D_POSIX_C_SOURCE=200809L', '-O2', '-o', str(binary),
                            str(ROOT / 'tools/rules/rules_check.c')], check=True)
            (root / 'include').mkdir()
            (root / 'src').mkdir()
            (root / 'include/types.h').write_text('typedef unsigned char u8;\n')
            counts = {}
            for name in ('input.c', 'expected.c'):
                (root / 'src/fixture.c').write_text((FIXTURES / name).read_text())
                output = subprocess.run([str(binary), '--findings', 'include', 'src'], cwd=root,
                                        capture_output=True, text=True, check=True).stdout
                counts[name] = sorted(line.split(': ')[1] for line in output.splitlines() if ': R4 [match]' in line)
        _, report = convert((FIXTURES / 'input.c').read_text())
        left = sorted(name for name, record in report['functions'].items() for _ in record['left'])
        self.assertEqual(len(counts['input.c']), 23)
        self.assertEqual(sorted(set(counts['expected.c'])), sorted(set(left)))
        for name in report['converted']:
            self.assertNotIn(name, counts['expected.c'])


if __name__ == '__main__':
    unittest.main()
