from __future__ import annotations

import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / 'scripts'))
import game_element_names as names


class GameElementNamesTest(unittest.TestCase):
    def test_tree_has_no_error(self):
        self.assertEqual(names.check(), [])

    def test_element_numbers_come_from_the_addresses(self):
        self.assertEqual(names.element('D_800A3FD8', 'D_800A3FF8'), 2)
        self.assertEqual(names.element('D_800A3FD8', 'D_800A40C8'), 15)
        self.assertEqual(names.element('D_800A3FD8', 'D_800A40F8'), 18)

    def test_name_off_an_element_start_is_refused(self):
        for name in ('D_800A3FDC', 'D_800A3FD8', 'D_800A4118', 'D_800A3FC8'):
            with self.assertRaises(ValueError):
                names.element('D_800A3FD8', name)

    def test_wrong_note_and_unlisted_name_are_reported(self):
        table = 'D_800A3FD8'
        source, kind, _size, count, listed = names.TABLES[table]
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            (root / 'include').mkdir()
            (root / source).parent.mkdir(parents=True)
            header = [f'extern const {kind} {table}[{count}];']
            header += [f'extern const {kind} {name}; /* {table}[{names.element(table, name)}] */' for name in listed]
            body = [f'const {kind} {table}[{count}] = {{']
            body += [f'    {{ 0 }},  /* {names.element(table, name)}, also named {name} */' for name in listed]
            body += ['};']
            (root / names.HEADER).write_text('\n'.join(header) + '\n')
            (root / source).write_text('\n'.join(body) + '\n')
            self.assertEqual(names.check(root), [])
            wrong = '\n'.join(header).replace(f'{table}[15]', f'{table}[7]') + '\n'
            (root / names.HEADER).write_text(wrong)
            self.assertTrue(any('says D_800A3FD8[7]' in error for error in names.check(root)))
            (root / names.HEADER).write_text('\n'.join(header) + f'\nextern const {kind} D_800A3FE8;\n')
            self.assertTrue(any(error.startswith('D_800A3FE8:') for error in names.check(root)))


if __name__ == '__main__':
    unittest.main()
