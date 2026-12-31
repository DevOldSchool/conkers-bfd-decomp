#!/usr/bin/env python3
"""Names that stand for single elements of a table a GAME unit defines.

A few tables are defined as one array while some of their elements keep a name
of their own: a declaration without a definition, which the link places at the
address recorded in the US GAME map or in a D_ label. The matched code
compares addresses with those names because the ROM loads each such address
on its own. The plain element form (`&TABLE[n]`) compiles to other code. The evidence is in
docs/evidence/data-layout/game_blood_fragment_profiles.md and
game_981e0_front_tables.md. The manifest keeps the original addresses
independent of the C names. The checker rejects names that miss element
boundaries, notes with the wrong index and unlisted names inside a table.

Run: python3 scripts/game_element_names.py   (prints the names; exit 1 on an error)
"""
from __future__ import annotations

import math
import re
import sys
from collections import Counter
from pathlib import Path

from create_bootstrap_symbols import RECORDED_PATTERN

ROOT = Path(__file__).resolve().parent.parent
HEADER = 'include/globals.h'

# table: (source that defines it, element type, element size, dimensions, names of single elements)
TABLES = {
    'D_800A3FD8': ('src/game/effects/blood.c', 'FragmentProfile', 0x10, (20,),
                   ('D_800A3FF8', 'D_800A4018', 'D_800A4028', 'D_800A4038',
                    'D_800A4058', 'D_800A4068', 'D_800A40C8', 'D_800A40F8')),
    'D_80099A3C': ('src/game/animation/actor_animation_events.c', 'u8', 1, (12, 10), ('D_80099A3E', 'D_80099A43')),
    'D_80099AC4': ('src/game/animation/actor_animation_events.c', 'u8', 1, (19,), ('D_80099AD1',)),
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


def table_symbols(root: Path, errors: list[str]) -> dict[str, str]:
    """Map the fixed address labels in TABLES to their current C names."""
    symbols = root / 'config/symbols/game-us.txt'
    if not symbols.exists():
        return {}
    entries = [(name, int(value, 16)) for name, value in RECORDED_PATTERN.findall(symbols.read_text())]
    counts = Counter(name for name, _ in entries)
    result = {}
    for table, (_source, _kind, size, dimensions, names) in TABLES.items():
        start = address(table)
        end = start + size * math.prod(dimensions)
        for name, value in entries:
            if not start <= value < end:
                continue
            label = f'D_{value:08X}'
            if label != table and label not in names:
                errors.append(f'{name}: a name inside {table} that the manifest does not list ({symbols})')
            elif counts[name] != 1:
                errors.append(f'{name}: multiple definitions in {symbols}')
            elif label in result:
                errors.append(f'{name}: {label} already has a name in {symbols}')
            elif re.fullmatch(r'D_[0-9A-F]{8}', name) and name != label:
                errors.append(f'{name}: address disagrees with {label} in {symbols}')
            else:
                result[label] = name
    return result


def check(root: Path = ROOT, *, show: bool = False) -> list[str]:
    errors = []
    symbols = table_symbols(root, errors)
    header = (root / HEADER).read_text()
    for base, (source, kind, size, dimensions, names) in TABLES.items():
        table = symbols.get(base, base)
        text = (root / source).read_text()
        shape = f'{kind} {table}{brackets(dimensions)}'
        if not re.search(rf'^const {re.escape(shape)} = \{{', text, re.M):
            errors.append(f'{table}: {source} does not define `const {shape}`')
        if not re.search(rf'^extern const {re.escape(shape)};', header, re.M):
            errors.append(f'{table}: {HEADER} does not declare `extern const {shape}`')
        start, end = address(base), address(base) + size * math.prod(dimensions)
        for label in names:
            name = symbols.get(label, label)
            try:
                place = brackets(element(base, label))
            except ValueError as error:
                errors.append(str(error))
                continue
            if show:
                print(f'{name} = {table}{place}')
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
                if start < address(other) < end and (other not in names or symbols.get(other, other) != other):
                    errors.append(f'{other}: a name inside {table} that the manifest does not list ({path})')
    return errors


def main() -> int:
    errors = check(show=True)
    for error in errors:
        print(f'error: {error}', file=sys.stderr)
    return 1 if errors else 0


if __name__ == '__main__':
    sys.exit(main())
