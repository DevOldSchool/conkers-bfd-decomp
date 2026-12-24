#!/usr/bin/env python3
"""Split reviewed discontiguous US rodata ranges without changing instructions.

A range is a jump table, a float literal pool or a run of named `const`
objects. REL instruction addends retain their original offsets. Each range's
HI16/LO16 references use a linker-defined base (runtime address minus original
offset). Table R_MIPS_32 relocations still refer to the original .text symbol;
literal pools have no data relocations.

A `const` range holds the tables and strings the source defines, which the
compiler writes before every literal, in source order. Its named symbols move
with it; references to the names are relocated against the names and need no
change. What a const range may hold is kept narrow, because the tool cannot
see where an unnamed object begins or ends:
- every const range holds at least one named object, and no relocated word
  (the compiler puts pointer tables in .data; a jump table is a table range);
- a reference to an unnamed object (a string, a static table) is relocated
  against the section, and its addend may lie before the object (`t[i - 1]`)
  or a range boundary may cut the object. Such references are accepted only
  when the unit has a single const range, where every addend inside it has
  one base; with two or more const ranges every const object needs a name;
- only padding of less than 16 zero bytes may follow the last range.
A unit with a const range that does not stand directly before its first
literal holds more than one original object: the compiler never sets a table
after a literal inside one object. The layout says where each piece stands in
the ROM, not where the objects divide; that boundary is not known for these
units (docs/evidence/boundaries/game/game_object_seams.md). game_127060 is
the one exception: between its const range and its literals stand only the
48 bytes of a data-only file; if those are its own, its tables stand directly
before its literals and it may be one object
(docs/evidence/data-layout/game_rodata_tables.md). game_10D7B0 is part of
an object and not more than one: between its const range and its literals
stand game_10D080's words, whose last literal is followed by game_10D7B0's
first off a 16-byte address, so the two units were compiled together
(docs/evidence/data-layout/game_10d7b0_float_constants.md). That the const
ranges stand in the ROM in source order, and that no two placements overlap,
is checked against the linker script by
`linked_aliases.game_rodata_split_placements`.
"""
from __future__ import annotations

import argparse
from pathlib import Path
import struct

# (object extent, [range, ...]) with ranges tiling the object rodata in order.
# A table range is (offset, payload size, HI16 site, LO16 site) for its one
# reviewed dispatch. A literal pool is (offset, payload size): its HI16/LO16
# sites are every .text reference whose LO16 addend lies inside the pool, each
# HI16 joining the next LO16 as in the REL pairing convention. A run of named
# const objects is (offset, payload size, 'const').
# ROM provenance and dispatch bounds: docs/evidence/data-layout/automation_jump_tables.md;
# literal pools and the blood and game_1C1150 additions:
# docs/evidence/data-layout/game_rodata_literal_sub_pools.md.
LAYOUTS = {
    'game_5D2C0': (0xC30, [(0x0, 0x3C, 0x1C70, 0x1C78), (0x3C, 0xA0, 0x1C9C, 0x1CA4), (0xDC, 0xC0, 0x1E80, 0x1E88), (0x19C, 0x8C, 0x2210, 0x2218), (0x228, 0xAC, 0x2314, 0x231C), (0x2D4, 0x74, 0x23D0, 0x23D8), (0x348, 0x40, 0x26D4, 0x26DC), (0x388, 0x73C, 0x281C, 0x2824), (0xAC4, 0x138, 0x2844, 0x284C), (0xBFC, 0x28, 0x316C, 0x3174)]),
    'game_B4080': (0x280, [(0, 0x4), (0x4, 0xC), (0x10, 0x10), (0x20, 0x8), (0x28, 0x20, 0x3028, 0x3030),
                              (0x48, 0x18), (0x60, 0x4), (0x64, 0x8), (0x6C, 0x4), (0x70, 0x20), (0x90, 0x4),
                              (0x94, 0xFC, 0x7B10, 0x7B18), (0x190, 0xE4, 0x7BD4, 0x7BDC)]),
    'game_16EE20': (0x490, [(0x0, 0x18, 'const'), (0x18, 0x1A4, 'const'), (0x1BC, 0xB4, 0x2B8, 0x2C0), (0x270, 0x164, 0x2D8, 0x2E0), (0x3D4, 0x40, 0x3B4, 0x3BC), (0x414, 0x18, 0x171C, 0x1724), (0x42C, 0x14, 0x284C, 0x2854), (0x440, 0x38, 0x29A0, 0x29A8), (0x478, 0x4), (0x47C, 0x8)]),
    'game_83300': (0x1D0, [(0x0, 0x18, 'const'), (0x18, 0x8), (0x20, 0x20), (0x40, 0x30), (0x70, 0xEC, 0x8CF4, 0x8CFC), (0x15C, 0x8), (0x164, 0x58), (0x1BC, 0x4), (0x1C0, 0x4)]),
    'game_11D830': (0x30, [(0, 0x4), (0x4, 0x20)]),
    'game_64120': (0x960, [(0x0, 0x4C0, 'const'), (0x4C0, 0x100, 0xE0, 0xE8), (0x5C0, 0xC), (0x5CC, 0x4), (0x5D0, 0x2C4, 0x370, 0x378), (0x894, 0x4), (0x898, 0x4), (0x89C, 0xC), (0x8A8, 0xC), (0x8B4, 0x4), (0x8B8, 0x14), (0x8CC, 0x7C, 0x3CB8, 0x3CC0), (0x948, 0x10), (0x958, 0x4)]),
    'game_127060': (0xE0, [(0x0, 0x70, 'const'), (0x70, 0x64)]),
    'game_10D7B0': (0x60, [(0x0, 0x30, 'const'), (0x30, 0x24)]),
    'game_F5D80': (0x80, [(0x0, 0x28, 'const'), (0x28, 0x44), (0x6C, 0xC)]),
    'game_1F2730': (0x50, [(0x0, 0x24, 'const'), (0x24, 0x8), (0x2C, 0xC), (0x38, 0x14)]),
    'game_90840': (0x360, [(0x0, 0x38, 'const'), (0x38, 0xB8, 0x450, 0x458), (0xF0, 0x30, 0xF9C, 0xFA4), (0x120, 0x18), (0x138, 0x98), (0x1D0, 0x108, 0x27E0, 0x27E8), (0x2D8, 0x7C)]),
    'game_1A20A0': (0x50, [(0x0, 0x4, 'const'), (0x4, 0x4), (0x8, 0x40)]),
    'camera_camera': (0x70, [(0x0, 0x20, 'const'), (0x20, 0x4), (0x24, 0x28), (0x4C, 0x1C)]),
    'game_F9430': (0xA0, [(0x0, 0x84, 'const'), (0x84, 0x8), (0x8C, 0xC)]),
    'game_1EF500': (0x80, [(0, 0x60), (0x60, 0x4), (0x64, 0x18), (0x7C, 0x4)]),
    'game_981E0': (0x560, [(0x0, 0x15C, 'const'), (0x15C, 0x44, 0x1A9C, 0x1AA4), (0x1A0, 0x8), (0x1A8, 0x40, 0x205C, 0x2064), (0x1E8, 0x10), (0x1F8, 0x48, 0x23CC, 0x23D4), (0x240, 0x14), (0x254, 0x38, 0x3170, 0x3178), (0x28C, 0x10C), (0x398, 0x80), (0x418, 0x18, 0x7E58, 0x7E60), (0x430, 0x12C, 0x7EC0, 0x7EC8)]),
    'blood': (0xBB0, [(0x0, 0x384, 'const'), (0x384, 0x24), (0x3A8, 0x238, 'const'), (0x5E0, 0x204, 0x1C, 0x24), (0x7E4, 0x5C, 0x3C, 0x44), (0x840, 0x64), (0x8A4, 0x1C), (0x8C0, 0x1CC, 0x3604, 0x360C), (0xA8C, 0x50, 0x4CB0, 0x4CB8), (0xADC, 0x34), (0xB10, 0x38), (0xB48, 0x68)]),
    'effects_sight': (0x280, [(0x0, 0x8, 'const'), (0x8, 0x13C, 'const'), (0x144, 0x10), (0x154, 0x24), (0x178, 0xCC, 0x2A84, 0x2A8C), (0x244, 0x1C), (0x260, 0x18)]),
    'game_40490': (0xF0, [(0, 0x64), (0x64, 0x4C, 0x3F4, 0x3FC), (0xB0, 0x10), (0xC0, 0x2C)]),
    'game_AEB40': (0x1E0, [(0, 0x44, 0x850, 0x858), (0x44, 0x4), (0x48, 0x114, 0x138C, 0x1394),
                            (0x15C, 0x78, 0x1D14, 0x1D1C)]),
    'game_1483E0': (0x140, [(0, 0x20, 0x278, 0x280), (0x20, 0x4), (0x24, 0x4), (0x28, 0x10),
                    (0x38, 0xD8, 0x2EAC, 0x2EB4), (0x110, 0x2C)]),
    'game_14BC30': (0x60, [(0, 0x38, 0x16C, 0x174), (0x38, 0x18), (0x50, 0x8)]),
    'game_20B0D0': (0x520, [(0x0, 0x3F0, 'const'), (0x3F0, 0x18, 0x1424, 0x142C), (0x408, 0x18, 0x1480, 0x1488), (0x420, 0x4), (0x424, 0x28, 0x4750, 0x4758), (0x44C, 0x28, 0x485C, 0x4864), (0x474, 0x8), (0x47C, 0x18, 0x5E90, 0x5E98), (0x494, 0x18, 0x6004, 0x600C), (0x4AC, 0x10), (0x4BC, 0x2C, 0x7F74, 0x7F7C), (0x4E8, 0x2C)]),
}


def split(data: bytes, unit: str) -> bytes:
    if len(data) < 52 or data[:7] != b'\x7fELF\x01\x02\x01':
        raise ValueError('expected big-endian ELF32')
    header = list(struct.unpack_from('>16sHHIIIIIHHHHHH', data))
    if header[1:3] != [1, 8] or header[10] or header[11] != 40:
        raise ValueError('expected relocatable MIPS object without program headers')
    if header[6] + header[12] * 40 > len(data):
        raise ValueError('truncated section table')
    sections = [list(struct.unpack_from('>10I', data, header[6] + i * 40)) for i in range(header[12])]

    def payload(index):
        section = sections[index]
        if section[1] == 8:
            return b''
        start, size = section[4:6]
        if start + size > len(data):
            raise ValueError('truncated section')
        return data[start:start + size]

    contents = [payload(i) for i in range(len(sections))]
    original_contents = contents.copy()
    names = contents[header[13]]
    decoded = [names[s[0]:].split(b'\0', 1)[0].decode() for s in sections]
    ro = decoded.index('.rodata')
    text = decoded.index('.text')
    sym = decoded.index('.symtab')
    relro = decoded.index('.rel.rodata') if '.rel.rodata' in decoded else None
    extent, ranges = LAYOUTS[unit]
    if sections[ro][5] != extent or sections[ro][1] != 1:
        raise ValueError('reviewed rodata extent changed')
    end = 0
    for item in ranges:
        if (len(item) not in (2, 3, 4) or len(item) == 3 and item[2] != 'const'
                or item[0] != end or item[1] <= 0 or item[1] % 4):
            raise ValueError('reviewed rodata ranges must tile the object rodata')
        end += item[1]
    const_runs = [i for i, item in enumerate(ranges) if len(item) == 3]

    def const_range(offset):
        """Index in `ranges` of the const run that holds `offset`, or None."""
        return next((i for i, item in enumerate(ranges)
                     if len(item) == 3 and item[0] <= offset < item[0] + item[1]), None)

    if end > extent:
        raise ValueError('reviewed rodata ranges exceed the object extent')
    if any(contents[ro][end:]):
        raise ValueError('nonzero object alignment bytes')
    if const_runs and extent - end >= 16:
        raise ValueError('more than alignment padding follows the last reviewed range')
    if sections[sym][9] != 16 or len(contents[sym]) % 16:
        raise ValueError('invalid symbol table')
    symbols = [list(struct.unpack_from('>IIIBBH', contents[sym], i)) for i in range(0, len(contents[sym]), 16)]
    ro_symbols = [i for i, s in enumerate(symbols) if s[5] == ro and s[3] & 15 == 3]
    if len(ro_symbols) != 1 or symbols[ro_symbols[0]][1] != 0 or symbols[ro_symbols[0]][3] != 3:
        raise ValueError('expected one rodata section symbol')
    ro_symbol = ro_symbols[0]
    named = [i for i, s in enumerate(symbols) if s[5] == ro and i != ro_symbol]
    for i in named:
        # A named object lies wholly inside one const run; nothing else in .rodata has a name.
        run = const_range(symbols[i][1])
        if run is None or symbols[i][1] + symbols[i][2] > ranges[run][0] + ranges[run][1]:
            raise ValueError('named rodata object outside the reviewed const ranges')
    if {const_range(symbols[i][1]) for i in named} != set(const_runs):
        raise ValueError('a const range holds no named object')
    strings = bytearray(contents[sections[sym][6]])
    names = bytearray(names)
    base_symbols = []
    prefix = unit.removeprefix('game_').lower()
    for start, *_ in ranges:
        name = f'__game_rodata_{prefix}_{start:x}_base'.encode() + b'\0'
        base_symbols.append(len(symbols))
        symbols.append([len(strings), 0, 0, 0x10, 0, 0])  # undefined global
        strings.extend(name)
    expected = {site: (kind, base_symbols[i], item[0]) for i, item in enumerate(ranges) if len(item) == 4
                for site, kind in ((item[2], 5), (item[3], 6))}
    pools = [(item[0], item[0] + item[1], base_symbols[i]) for i, item in enumerate(ranges) if len(item) == 2]
    seen = set()
    for i, section in enumerate(sections):
        if section[1] == 4:
            raise ValueError('RELA relocations are unsupported')
        if section[1] != 9:
            continue
        if section[6] != sym or section[9] != 8 or len(contents[i]) % 8:
            raise ValueError('invalid REL section')
        rel = bytearray(contents[i])
        pending, group = [], None
        for pos in range(0, len(rel), 8):
            location, info = struct.unpack_from('>II', rel, pos)
            if info >> 8 != ro_symbol:
                continue
            if section[7] == ro:
                continue  # a word inside .rodata: checked with the table relocations below
            if section[7] != text or location in seen or location + 4 > len(contents[text]):
                raise ValueError('unreviewed reference to rodata')
            if location not in expected:
                # Literal pool load: lui %hi(.rodata) ... lwc1 %lo(.rodata+offset).
                kind = info & 255
                immediate = struct.unpack_from('>I', contents[text], location)[0] & 0xFFFF
                if kind == 5 and immediate == 0:
                    pending.append(pos)
                elif kind == 6:
                    pool = [p for p in pools if p[0] <= immediate < p[1] and not immediate % 4]
                    run = const_range(immediate)
                    if run is not None:  # the address of an unnamed const object (a string)
                        if len(const_runs) != 1:
                            raise ValueError('with more than one const range every const object needs a name')
                        pool = [(ranges[run][0], ranges[run][0] + ranges[run][1], base_symbols[run])]
                    if not pool or not pending and group != pool[0]:
                        raise ValueError('unreviewed reference to rodata')
                    group = pool[0]
                    for site in pending + [pos]:
                        struct.pack_into('>I', rel, site + 4, group[2] << 8 | struct.unpack_from('>I', rel, site + 4)[0] & 255)
                    pending = []
                else:
                    raise ValueError('unreviewed reference to rodata')
                seen.add(location)
                continue
            if pending:
                raise ValueError('unpaired literal HI16 relocation')
            kind, symbol, start = expected[location]
            if info & 255 != kind or location + 4 > len(contents[text]):
                raise ValueError('unexpected table relocation')
            instruction = struct.unpack_from('>I', contents[text], location)[0]
            if instruction & 0xFFFF != (0 if kind == 5 else start):
                raise ValueError('table instruction addend changed')
            struct.pack_into('>I', rel, pos + 4, symbol << 8 | kind)
            seen.add(location)
        if pending:
            raise ValueError('unpaired literal HI16 relocation')
        contents[i] = bytes(rel)
    if not expected.keys() <= seen:
        raise ValueError('missing reviewed table references')
    relocated = b'' if relro is None else contents[relro]
    all_relocations = [struct.unpack_from('>II', relocated, i) for i in range(0, len(relocated), 8)]
    if any(const_range(off) is not None for off, _ in all_relocations):
        raise ValueError('a const range holds no relocated word')
    table_relocations = all_relocations
    table_words = [off for item in ranges if len(item) == 4 for off in range(item[0], item[0] + item[1], 4)]
    if [off for off, _ in table_relocations] != table_words:
        raise ValueError('table relocation coverage changed')
    for _, info in table_relocations:
        if info & 255 != 2 or info >> 8 >= len(symbols) or symbols[info >> 8][5] != text:
            raise ValueError('jump table must contain only relocated text pointers')
    moved = {}
    for position, (start, size, *table) in enumerate(ranges):
        section_name = f'.rodata.{prefix}_{start:x}'
        name_offset = len(names)
        names.extend(section_name.encode() + b'\0')
        index = len(sections)
        sections.append([name_offset, 1, sections[ro][2], 0, 0, size, 0, 0, 4, 0])
        contents.append(contents[ro][start:start + size])
        moved[position] = index
        if len(table) != 2:
            continue
        name_offset = len(names)
        names.extend(('.rel' + section_name).encode() + b'\0')
        relocations = b''.join(struct.pack('>II', off - start, info) for off, info in table_relocations if start <= off < start + size)
        sections.append([name_offset, 9, sections[relro][2], 0, 0, len(relocations), sym, index, 4, 8])
        contents.append(relocations)
    for i in named:
        run = const_range(symbols[i][1])
        symbols[i][1] -= ranges[run][0]
        symbols[i][5] = moved[run]
    contents[ro] = b''
    if relro is not None:
        contents[relro] = b''
    symbols[ro_symbol][2] = 0
    contents[sym] = b''.join(struct.pack('>IIIBBH', *s) for s in symbols)
    contents[sections[sym][6]] = bytes(strings)
    contents[header[13]] = bytes(names)
    # Keep untouched sections at their original file offsets: MIPS .mdebug
    # contains file-relative ECOFF offsets that must not move with ELF metadata.
    result = bytearray(data)
    for i, (section, content) in enumerate(zip(sections, contents)):
        if section[1] == 8:
            continue
        if i < len(original_contents) and content == original_contents[i]:
            continue
        alignment = max(1, section[8])
        result.extend(bytes((-len(result)) % alignment))
        section[4], section[5] = len(result), len(content)
        result.extend(content)
    result.extend(bytes((-len(result)) % 4))
    header[6], header[12] = len(result), len(sections)
    result.extend(b''.join(struct.pack('>10I', *s) for s in sections))
    struct.pack_into('>16sHHIIIIIHHHHHH', result, 0, *header)
    return bytes(result)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('object', type=Path)
    args = parser.parse_args()
    try:
        output = split(args.object.read_bytes(), args.object.stem)
        temporary = args.object.with_suffix('.rodata.tmp')
        temporary.write_bytes(output)
        temporary.replace(args.object)
    except (ValueError, KeyError, OSError, struct.error) as error:
        parser.exit(1, f'error: {error}\n')


if __name__ == '__main__':
    main()
