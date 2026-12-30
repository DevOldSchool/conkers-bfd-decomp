from __future__ import annotations

import sys
import tempfile
import unittest
import unittest.mock
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / 'scripts'))
import game_element_names as names


class GameElementNamesTest(unittest.TestCase):
    def test_tree_has_no_error(self):
        self.assertEqual(names.check(), [])

    def test_element_numbers_come_from_the_addresses(self):
        self.assertEqual(names.element('D_800A3FD8', 'D_800A3FF8'), (2,))
        self.assertEqual(names.element('D_800A3FD8', 'D_800A40C8'), (15,))
        self.assertEqual(names.element('D_800A3FD8', 'D_800A40F8'), (18,))
        self.assertEqual(names.element('D_80099A3C', 'D_80099A43'), (0, 7))
        self.assertEqual(names.element('D_80099AC4', 'D_80099AD1'), (13,))

    def test_name_off_an_element_start_is_refused(self):
        for name in ('D_800A3FDC', 'D_800A3FD8', 'D_800A4118', 'D_800A3FC8'):
            with self.assertRaises(ValueError):
                names.element('D_800A3FD8', name)

    def test_descriptive_names_are_checked_at_the_manifest_addresses(self):
        source = 'row.c'
        table = 'D_80001000'
        alias = 'D_80001006'
        entry = (source, 'u16', 2, (2, 3), (alias,))
        with tempfile.TemporaryDirectory() as folder, unittest.mock.patch.dict(names.TABLES, {table: entry}, clear=True):
            root = Path(folder)
            header = root / names.HEADER
            header.parent.mkdir()
            declarations = ('extern const u16 gRows[2][3];\n'
                            'extern const u16 gRowStart; /* gRows[1][0] */\n')
            header.write_text(declarations)
            body = ('const u16 gRows[2][3] = {\n'
                    '    { 0, 0, 0 },\n'
                    '    { 1, 0, 0 },  /* [1][0], also named gRowStart */\n};\n')
            (root / source).write_text(body)
            symbols = root / 'config/symbols/game-us.txt'
            symbols.parent.mkdir(parents=True)
            bindings = 'gRows = 0x80001000; // size:0xC\ngRowStart = 0x80001006;\n'
            symbols.write_text(bindings + 'gAfter = 0x8000100C;\n')
            self.assertEqual(names.check(root), [])

            for extra, reason in [
                ('gMiddle = 0x80001004;', 'does not list'),
                ('gMiddle = 0x80001007;', 'does not list'),
                ('gDuplicate = 0x80001006;', 'already has a name'),
                ('gRowStart = 0x80002000;', 'multiple definitions'),
                ('gDuplicate = 0x80001000;', 'already has a name'),
            ]:
                with self.subTest(extra=extra):
                    symbols.write_text(bindings + extra + '\n')
                    self.assertTrue(any(reason in error for error in names.check(root)))
            for bad in (bindings.splitlines()[0], bindings.replace('1006', '1008'),
                        bindings.replace('1000;', '0FF0;'), bindings.replace('gRowStart', 'D_80001004')):
                with self.subTest(bindings=bad):
                    symbols.write_text(bad)
                    self.assertTrue(names.check(root))
            symbols.write_text(bindings)
            header.write_text(declarations.replace('[1][0]', '[0][1]'))
            self.assertTrue(any('says gRows[0][1]' in error for error in names.check(root)))
            header.write_text(declarations + 'extern const u16 D_80001004;\n')
            self.assertTrue(any(error.startswith('D_80001004:') for error in names.check(root)))
            header.write_text(declarations)
            (root / source).write_text(body.replace('[1][0]', '[1][1]'))
            self.assertTrue(any('notes element [1][1]' in error for error in names.check(root)))

    def test_wrong_note_and_unlisted_name_are_reported(self):
        table = 'D_800A3FD8'
        with tempfile.TemporaryDirectory() as folder, unittest.mock.patch.dict(
                names.TABLES, {table: names.TABLES[table]}, clear=True):
            root = Path(folder)
            source, kind, _size, dimensions, listed = names.TABLES[table]
            shape = f'{kind} {table}{names.brackets(dimensions)}'
            place = {name: names.brackets(names.element(table, name)) for name in listed}
            (root / 'include').mkdir()
            (root / source).parent.mkdir(parents=True)
            header = '\n'.join([f'extern const {shape};']
                               + [f'extern const {kind} {name}; /* {table}{place[name]} */' for name in listed]) + '\n'
            body = '\n'.join([f'const {shape} = {{']
                             + [f'    {{ 0 }},  /* {place[name]}, also named {name} */' for name in listed] + ['};']) + '\n'
            (root / names.HEADER).write_text(header)
            (root / source).write_text(body)
            self.assertEqual(names.check(root), [])
            (root / names.HEADER).write_text(header.replace(f'{table}[15]', f'{table}[7]'))
            self.assertTrue(any('says D_800A3FD8[7]' in error for error in names.check(root)))
            (root / names.HEADER).write_text(header + f'extern const {kind} D_800A3FE8;\n')
            self.assertTrue(any(error.startswith('D_800A3FE8:') for error in names.check(root)))


if __name__ == '__main__':
    unittest.main()
