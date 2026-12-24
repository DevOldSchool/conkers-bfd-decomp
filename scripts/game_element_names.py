#!/usr/bin/env python3
"""Names that stand for single elements of a table a GAME unit defines.

A few tables are defined as one array while some of their elements keep a name
of their own: a declaration without a definition, which the link places at the
address in the name. The matched code compares addresses with those names,
because the ROM loads each such address on its own and the plain element form
(`&TABLE[n]`) compiles to other code. docs/evidence/data-layout/game_blood_fragment_profiles.md
records the evidence. This manifest lists every such name; `check` refuses a
name that does not lie at the start of an element of its table, a note that
gives another element number, and any further name inside a listed table.

Run: python3 scripts/game_element_names.py   (prints the names; exit 1 on an error)
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
HEADER = 'include/globals.h'

# table: (source that defines it, element type, element size, element count, names of single elements)
TABLES = {
    'D_800A3FD8': ('src/done/game/effects/blood.c', 'FragmentProfile', 0x10, 20,
                   ('D_800A3FF8', 'D_800A4018', 'D_800A4028', 'D_800A4038',
                    'D_800A4058', 'D_800A4068', 'D_800A40C8', 'D_800A40F8')),
}


def address(name: str) -> int:
    match = re.fullmatch(r'D_([0-9A-F]{8})', name)
    if not match:
        raise ValueError(f'{name}: not an address-bearing name')
    return int(match.group(1), 16)


def element(table: str, name: str) -> int:
    """The element of `table` that `name` stands for; raises if it is not the start of one."""
    _source, _kind, size, count, _names = TABLES[table]
    offset = address(name) - address(table)
    if offset <= 0 or offset % size or offset // size >= count:
        raise ValueError(f'{name}: not the start of an element of {table} past the first')
    return offset // size


def check(root: Path = ROOT) -> list[str]:
    errors = []
    header = (root / HEADER).read_text()
    for table, (source, kind, size, count, names) in TABLES.items():
        text = (root / source).read_text()
        if not re.search(rf'^const {kind} {table}\[{count}\] = \{{', text, re.M):
            errors.append(f'{table}: {source} does not define `const {kind} {table}[{count}]`')
        if not re.search(rf'^extern const {kind} {table}\[{count}\];', header, re.M):
            errors.append(f'{table}: {HEADER} does not declare `extern const {kind} {table}[{count}]`')
        start, end = address(table), address(table) + size * count
        for name in names:
            try:
                number = element(table, name)
            except ValueError as error:
                errors.append(str(error))
                continue
            declaration = re.search(rf'^extern const {kind} {name};\s*/\* {table}\[(\d+)\]', header, re.M)
            if not declaration:
                errors.append(f'{name}: {HEADER} needs `extern const {kind} {name}; /* {table}[{number}] ... */`')
            elif int(declaration.group(1)) != number:
                errors.append(f'{name}: {HEADER} says {table}[{declaration.group(1)}], the address gives [{number}]')
            noted = re.search(rf'/\* (\d+), also named {name} \*/', text)
            if not noted:
                errors.append(f'{name}: {source} has no `/* {number}, also named {name} */` at its element')
            elif int(noted.group(1)) != number:
                errors.append(f'{name}: {source} notes element {noted.group(1)}, the address gives {number}')
        for path in [HEADER, source]:
            for other in set(re.findall(r'\bD_[0-9A-F]{8}\b', (root / path).read_text())):
                if start < address(other) < end and other not in names:
                    errors.append(f'{other}: a name inside {table} that the manifest does not list ({path})')
    return errors


def main() -> int:
    errors = check()
    for table, (_source, _kind, _size, _count, names) in TABLES.items():
        for name in names:
            try:
                print(f'{name} = {table}[{element(table, name)}]')
            except ValueError:
                pass
    for error in errors:
        print(f'error: {error}', file=sys.stderr)
    return 1 if errors else 0


if __name__ == '__main__':
    sys.exit(main())
