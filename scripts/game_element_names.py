#!/usr/bin/env python3
"""Names that stand for single elements of a table a GAME unit defines.

A few tables are defined as one array while some of their elements keep a name
of their own: a declaration without a definition, which the link places at the
address in the name. The matched code compares addresses with those names,
because the ROM loads each such address on its own and the plain element form
(`&TABLE[n]`) compiles to other code. The evidence is in
docs/evidence/data-layout/game_blood_fragment_profiles.md and game_981e0_front_tables.md. This manifest lists every such name; `check` refuses a
name that does not lie at the start of an element of its table, a note that
gives another element number, and any further name inside a listed table.

Run: python3 scripts/game_element_names.py   (prints the names; exit 1 on an error)
"""
from __future__ import annotations

import math
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
HEADER = 'include/globals.h'

# table: (source that defines it, element type, element size, dimensions, names of single elements)
TABLES = {
    'D_800A3FD8': ('src/done/game/effects/blood.c', 'FragmentProfile', 0x10, (20,),
                   ('D_800A3FF8', 'D_800A4018', 'D_800A4028', 'D_800A4038',
                    'D_800A4058', 'D_800A4068', 'D_800A40C8', 'D_800A40F8')),
    'D_80099A3C': ('src/done/game/game_981E0.c', 'u8', 1, (12, 10), ('D_80099A3E', 'D_80099A43')),
    'D_80099AC4': ('src/done/game/game_981E0.c', 'u8', 1, (19,), ('D_80099AD1',)),
}


def address(name: str) -> int:
    match = re.fullmatch(r'D_([0-9A-F]{8})', name)
    if not match:
        raise ValueError(f'{name}: not an address-bearing name')
    return int(match.group(1), 16)


def element(table: str, name: str) -> tuple[int, ...]:
    """The subscripts of the element of `table` that `name` stands for; raises if it is not the start of one."""
    _source, _kind, size, dimensions, _names = TABLES[table]
    offset = address(name) - address(table)
    number = offset // size
    if offset <= 0 or offset % size or number >= math.prod(dimensions):
        raise ValueError(f'{name}: not the start of an element of {table} past the first')
    subscripts = []
    for length in reversed(dimensions):
        number, index = divmod(number, length)
        subscripts.insert(0, index)
    return tuple(subscripts)


def brackets(numbers: tuple[int, ...]) -> str:
    return ''.join(f'[{number}]' for number in numbers)


def check(root: Path = ROOT) -> list[str]:
    errors = []
    header = (root / HEADER).read_text()
    for table, (source, kind, size, dimensions, names) in TABLES.items():
        text = (root / source).read_text()
        shape = f'{kind} {table}{brackets(dimensions)}'
        if not re.search(rf'^const {re.escape(shape)} = \{{', text, re.M):
            errors.append(f'{table}: {source} does not define `const {shape}`')
        if not re.search(rf'^extern const {re.escape(shape)};', header, re.M):
            errors.append(f'{table}: {HEADER} does not declare `extern const {shape}`')
        start, end = address(table), address(table) + size * math.prod(dimensions)
        for name in names:
            try:
                place = brackets(element(table, name))
            except ValueError as error:
                errors.append(str(error))
                continue
            declared = re.search(rf'^extern const {kind} {name}(?:\[\])?;\s*/\* {table}((?:\[\d+\])+)', header, re.M)
            if not declared:
                errors.append(f'{name}: {HEADER} needs `extern const {kind} {name}; /* {table}{place} ... */`')
            elif declared.group(1) != place:
                errors.append(f'{name}: {HEADER} says {table}{declared.group(1)}, the address gives {place}')
            noted = re.search(rf'((?:\[\d+\])+), also named {name}\b', text)
            if not noted:
                errors.append(f'{name}: {source} has no `{place}, also named {name}` at its element')
            elif noted.group(1) != place:
                errors.append(f'{name}: {source} notes element {noted.group(1)}, the address gives {place}')
        for path in [HEADER, source]:
            for other in set(re.findall(r'\bD_[0-9A-F]{8}\b', (root / path).read_text())):
                if start < address(other) < end and other not in names:
                    errors.append(f'{other}: a name inside {table} that the manifest does not list ({path})')
    return errors


def main() -> int:
    errors = check()
    for table, (_source, _kind, _size, _dimensions, names) in TABLES.items():
        for name in names:
            try:
                print(f'{name} = {table}{brackets(element(table, name))}')
            except ValueError:
                pass
    for error in errors:
        print(f'error: {error}', file=sys.stderr)
    return 1 if errors else 0


if __name__ == '__main__':
    sys.exit(main())
