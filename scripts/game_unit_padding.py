#!/usr/bin/env python3
"""Compare the padding between adjacent GAME units in the code and in `.rodata`.

IDO pads each object's `.text` and `.rodata` to 16 bytes. Zero words after a
unit's last function (past the delay slot of its last `jr $ra`) are therefore
the first object's code padding: the next unit starts a new original object.
This tool takes every pair of units that are adjacent in link order and both
have reviewed `.rodata` placements, with no unassigned non-zero bytes between
the two, and counts where the second unit's `.rodata` starts:

    code between the units | on a 16-byte address | directly after the first, off one
    padded                 |                      |
    not padded             |                      |

If the GAME image packed `.rodata` on 4 bytes, a padded pair would start on a
16-byte address one time in four. If it keeps the compiler's alignment, every
padded pair does, and a pair that follows directly off a 16-byte address has
no padding in the code either: the two units are one original object.

Usage: game_unit_padding.py [--pairs]
Evidence: docs/evidence/data-layout/game_rodata_tables.md.
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'scripts'))
import data_boundaries
import data_owners
import project_state
import verify_game_rodata

JR_RA = '03E00008'
WORD = re.compile(r'/\* [0-9A-F]+ [0-9A-F]{8} ([0-9A-F]{8}) \*/')


def code_padding(offset: int) -> int | None:
    """Zero words after the unit's last instruction, its last delay slot excluded."""
    path = ROOT / 'reference/game/us/asm' / f'{offset:X}.s'
    if not path.is_file():
        return None
    words = WORD.findall(path.read_text())
    zeros = 0
    while words and words[-1] == '00000000':
        words.pop()
        zeros += 1
    return zeros - 1 if words and words[-1] == JR_RA else zeros


def owner(mapping: dict) -> str:
    selector = re.sub(r'\(.*', '', mapping['input_selector'])
    return selector.split(':')[-1].replace('*', '').replace('.o', '')


def pairs() -> list[dict]:
    data, base = verify_game_rodata.rom_game_data()
    units = {offset: name.rsplit('/', 1)[-1]
             for offset, _, name in project_state.mapped_subsegments('us', 'game') if name}
    order = sorted(units)
    mappings = [m for path in data_owners.PLACEMENT_SCRIPTS
                for m in data_boundaries.external_mappings((ROOT / path).read_text(), path)]
    placed: dict[str, list[tuple[int, int]]] = {}
    for mapping in mappings:
        if base <= mapping['start'] < base + len(data) and mapping['input'].startswith('.rodata'):
            placed.setdefault(owner(mapping), []).append(
                (mapping['start'], mapping['start'] + mapping['emitted_size']))
    with_rodata = [offset for offset in order if units[offset] in placed]
    result = []
    for first, second in zip(with_rodata, with_rodata[1:]):
        if order.index(second) != order.index(first) + 1:
            continue
        end = max(stop for _, stop in placed[units[first]])
        start = min(begin for begin, _ in placed[units[second]])
        if start < end:
            continue
        gap = data[end - base:start - base]
        if any(gap):
            continue
        result.append({'first': units[first], 'second': units[second], 'first_end': end, 'second_start': start,
                       'gap': len(gap), 'code_padding': code_padding(first)})
    return result


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    parser.add_argument('--pairs', action='store_true', help='list the pairs that follow each other off a 16-byte address')
    args = parser.parse_args()
    rows = [row for row in pairs() if row['code_padding'] is not None]
    counts = {(padded, kind): 0 for padded in (True, False) for kind in ('on16', 'direct', 'other')}
    for row in rows:
        kind = ('on16' if row['second_start'] % 16 == 0 else 'direct' if row['gap'] == 0 else 'other')
        counts[(row['code_padding'] > 0, kind)] += 1
    print('code between the units | .rodata on a 16-byte address | directly after, off one | zeros, off one')
    for padded in (True, False):
        print(f"{'padded    ' if padded else 'not padded'}             | "
              f"{counts[(padded, 'on16')]:28} | {counts[(padded, 'direct')]:23} | {counts[(padded, 'other')]}")
    if args.pairs:
        for row in rows:
            if row['second_start'] % 16 and row['gap'] == 0:
                print(f"{row['first']} {row['second']} 0x{row['second_start']:08X} code padding {row['code_padding']}")


if __name__ == '__main__':
    main()
