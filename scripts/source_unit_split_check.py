#!/usr/bin/env python3
"""Check the two halves of a completed GAME C unit split at an original object boundary.

The compiler pads the `.text`, `.data` and `.rodata` of every object to 16
bytes and the linker sets the objects one after the other. A mapped unit that
holds two original objects therefore shows the first object's padding inside
its data: zero bytes up to a 16-byte boundary between the first object's
literals and the second object's tables or literals. The code may show
nothing: where the first object's code ends exactly on a 16-byte address no
padding stands between the two.

A split at such a boundary is accepted only when each half, compiled alone,
reproduces the ROM with its whole sections:

- the linked `.text` equals the ROM code from the half's first address for
  the full size of the section, padding included;
- the linked `.rodata` equals the ROM data in the same way, so nothing has to
  be trimmed and no reviewed split layout is needed;
- the linked `.data`, where a half has one, equals the ROM data in the same
  way, at the address the caller gives for it;
- no `extern` stands in for the half's own data: every address the half
  reaches through an undefined symbol lies outside its own `.rodata` and
  `.data` and outside the range the caller names as the unit's own ground
  (the data between the neighbouring units' placements), except where it
  lies in an object the other half defines under a global name. A literal the
  source reads through `extern f32 D_x`
  would pass the byte comparison but is not the original statement, and a
  half whose literals are all externs has no `.rodata` of its own to compare;
- the halves are adjacent: the second starts where the first ends, in the
  code and in each data section.

The check cannot tell which half a variable belongs to when both placements
give the same bytes (a zero variable at the end of the first half's `.data`
or alone in the second's); the evidence page has to say how that was decided.
Nor can it tell which half a named `const` object at the seam belongs to when
the other half reads it: defined at the end of the first or at the start of
the second, with an `extern` in the other, both pass. An unnamed object of the
other half (a literal, a static table) reached through an `extern` is refused:
that read crosses the seam and speaks against it.

Nothing here writes a file. `project_state.split_completed_source_unit` calls
`check_split` before it records a split of a completed unit.
"""
from __future__ import annotations

import re
from dataclasses import dataclass
from typing import Callable

from objdiff_candidate import AnnotationError, Elf

ALIGNMENT = 16
ADDRESS_NAME = re.compile(r'(?:D|jtbl|func|L)_([0-9A-F]{8})(?:_game)?')

Reader = Callable[[int, int], bytes]
Resolver = Callable[[str], 'int | None']
Use = Callable[[str, int], None]


class SplitCheckError(ValueError):
    """A half does not reproduce the ROM as one whole object."""


@dataclass(frozen=True)
class Half:
    label: str
    text_address: int
    text_size: int
    rodata_address: int
    rodata_size: int
    data_address: int = 0
    data_size: int = 0


def signed16(value: int) -> int:
    return (value & 0xFFFF) - ((value & 0x8000) << 1)


def named_address(name: str) -> int | None:
    """Address a project symbol carries in its own name, such as `D_800A1070`."""
    match = ADDRESS_NAME.fullmatch(name)
    return int(match[1], 16) if match else None


def link_section(obj: Elf, name: str, addresses: dict[str, int], resolve: Resolver,
                 external_use: Use | None = None) -> bytes:
    """Bytes of one section with every relocation applied, as the linker would leave them.

    `external_use` is told every data address reached through a symbol the
    object does not define: the symbol's name and the address with its addend.
    """
    if name not in obj.names:
        return b''
    index = obj.names.index(name)
    data = bytearray(obj.payload(index))

    def used(symbol_index: int, value: int) -> None:
        symbol_name, _, _, _, _, shndx = obj.symbols[symbol_index]
        if external_use is not None and shndx in (0, 0xFFF1):
            external_use(symbol_name, value & 0xFFFFFFFF)

    def symbol_address(symbol_index: int) -> int:
        symbol_name, value, _, _, _, shndx = obj.symbols[symbol_index]
        if shndx == 0:
            address = resolve(symbol_name)
            if address is None:
                raise SplitCheckError(f'{name}: cannot resolve the external symbol {symbol_name}')
            return address
        if shndx == 0xFFF1:
            return value
        if not 0 < shndx < len(obj.names) or obj.names[shndx] not in addresses:
            where = obj.names[shndx] if 0 < shndx < len(obj.names) else hex(shndx)
            raise SplitCheckError(f'{name}: a relocation needs the address of {where}')
        return addresses[obj.names[shndx]] + value

    pending: list[tuple[int, int, int]] = []
    last_high = None
    for (section, offset), (kind, symbol_index) in obj.relocations.items():
        if section != index:
            continue
        word = int.from_bytes(data[offset:offset + 4], 'big')
        base = symbol_address(symbol_index)
        if kind == 5:
            pending.append((offset, base, word))
            continue
        if kind == 6:
            low = signed16(word)
            for high_offset, high_base, high_word in pending:
                value = high_base + ((high_word & 0xFFFF) << 16) + low
                data[high_offset:high_offset + 4] = (
                    high_word & 0xFFFF0000 | (value + 0x8000) >> 16 & 0xFFFF).to_bytes(4, 'big')
            if pending:
                last_high = (pending[-1][2] & 0xFFFF) << 16
            pending = []
            if last_high is None:
                raise SplitCheckError(f'{name}: LO16 relocation at 0x{offset:X} has no HI16 before it')
            value = base + last_high + low
            used(symbol_index, value)
            data[offset:offset + 4] = (word & 0xFFFF0000 | value & 0xFFFF).to_bytes(4, 'big')
        elif kind == 4:
            value = base + ((word & 0x03FFFFFF) << 2)
            data[offset:offset + 4] = (word & 0xFC000000 | value >> 2 & 0x03FFFFFF).to_bytes(4, 'big')
        elif kind == 2:
            used(symbol_index, base + word)
            data[offset:offset + 4] = (base + word & 0xFFFFFFFF).to_bytes(4, 'big')
        else:
            raise SplitCheckError(f'{name}: unsupported relocation type {kind} at 0x{offset:X}')
    if pending:
        raise SplitCheckError(f'{name}: HI16 relocation at 0x{pending[0][0]:X} has no LO16 after it')
    return bytes(data)


def named_spans(obj: Elf, section: str, address: int) -> list[tuple[int, int]]:
    """Address spans of the objects one compiled object defines under global names in `section`."""
    if section not in obj.names:
        return []
    index = obj.names.index(section)
    return [(address + value, address + value + max(size, 1))
            for name, value, size, info, _, shndx in obj.symbols
            if shndx == index and name and info >> 4 == 1 and info & 15 != 3]


def section_size(obj: Elf, name: str) -> int:
    return obj.headers[obj.names.index(name)][5] if name in obj.names else 0


def whole_section(label: str, name: str, linked: bytes, address: int, rom_data: Reader) -> None:
    """Require one linked data section to equal the ROM over its whole length, padding included."""
    expected = rom_data(address, len(linked))
    if linked == expected:
        return
    payload = len(linked.rstrip(b'\0')) + 3 & ~3
    if payload and linked[:payload] == expected[:payload]:
        raise SplitCheckError(
            f'{label}: {name} equals the ROM for 0x{payload:X} bytes but its padding up to '
            f'0x{address + len(linked):08X} does not: the section would have to be trimmed, '
            'so the object does not end there')
    differing = next(at for at in range(len(linked)) if linked[at:at + 1] != expected[at:at + 1])
    raise SplitCheckError(f'{label}: {name} differs from the ROM at 0x{address + (differing & ~3):08X}')


def check_half(label: str, candidate: bytes, text_address: int, rodata_address: int,
               rom_code: Reader, rom_data: Reader, resolve: Resolver,
               data_address: int | None = None, own_ground: tuple[int, int] | None = None,
               other_half: list[tuple[int, int]] | None = None) -> Half:
    """Require one half, compiled alone, to equal the ROM with its whole `.text`, `.rodata` and `.data`.

    `data_address` is where the half's `.data` stands; a half with a `.data`
    section and no address for it is refused. `own_ground` is an address range
    around the unit's `.rodata` in which no other unit has a placement: an
    `extern` that reaches into it stands for data nobody else defines, unless
    it lies in `other_half`, the address spans of the objects the other half
    defines in its `.rodata` under global names.
    """
    try:
        obj = Elf(candidate)
    except AnnotationError as error:
        raise SplitCheckError(f'{label}: {error}') from error
    if text_address % ALIGNMENT or rodata_address % ALIGNMENT:
        raise SplitCheckError(f'{label}: an object starts on a {ALIGNMENT}-byte address')
    for name in ('.bss', '.sdata', '.sbss', '.lit4', '.lit8'):
        if section_size(obj, name):
            raise SplitCheckError(
                f'{label}: {name} is not empty; this check covers .text, .rodata and .data only')
    if any(name.startswith('.rodata.') for name in obj.names):
        raise SplitCheckError(f'{label}: the object carries a reviewed split layout')
    text_size, rodata_size = section_size(obj, '.text'), section_size(obj, '.rodata')
    data_size = section_size(obj, '.data')
    if not text_size or text_size % ALIGNMENT or rodata_size % ALIGNMENT or data_size % ALIGNMENT:
        raise SplitCheckError(
            f'{label}: .text, .rodata and .data are not whole {ALIGNMENT}-byte padded sections')
    addresses = {'.text': text_address, '.rodata': rodata_address}
    if data_size:
        if data_address is None:
            raise SplitCheckError(f'{label}: the object has a .data section and no reviewed address for it')
        if data_address % ALIGNMENT:
            raise SplitCheckError(f'{label}: an object\'s .data starts on a {ALIGNMENT}-byte address')
        addresses['.data'] = data_address

    def own_data(address: int) -> str | None:
        if rodata_address <= address < rodata_address + rodata_size:
            return "the object's own .rodata"
        if data_size and data_address <= address < data_address + data_size:
            return "the object's own .data"
        if any(start <= address < end for start, end in other_half or ()):
            return None  # the other object of the pair defines it by name: an ordinary extern
        if own_ground and own_ground[0] <= address < own_ground[1]:
            return (f'the range 0x{own_ground[0]:08X}-0x{own_ground[1]:08X} around the unit\'s .rodata, '
                    'in which no unit has a placement')
        return None

    def resolving(name: str) -> int | None:
        address = named_address(name)
        return resolve(name) if address is None else address

    def external_use(name: str, address: int) -> None:
        # The address a relocation ends at, addend included, decides: an extern below the
        # object's data with an offset into it is the same stand-in.
        if own_data(address):
            raise SplitCheckError(
                f'{label}: the extern {name} reaches 0x{address:08X} in {own_data(address)}; '
                'if the data is this object\'s, define it or write the literal; if it is another '
                'object\'s, that object needs its placement first')

    text = link_section(obj, '.text', addresses, resolving, external_use)
    if text != rom_code(text_address, text_size):
        expected = rom_code(text_address, text_size)
        differing = [at for at in range(0, text_size, 4) if text[at:at + 4] != expected[at:at + 4]]
        raise SplitCheckError(
            f'{label}: .text differs from the ROM in {len(differing)} words, first at '
            f'0x{text_address + differing[0]:08X}')
    if rodata_size:
        whole_section(label, '.rodata', link_section(obj, '.rodata', addresses, resolving, external_use),
                      rodata_address, rom_data)
    if data_size:
        whole_section(label, '.data', link_section(obj, '.data', addresses, resolving, external_use),
                      data_address, rom_data)
    return Half(label, text_address, text_size, rodata_address, rodata_size, data_address or 0, data_size)


def check_split(first: bytes, second: bytes, *, start: int, split: int, end: int, rodata_start: int,
                rom_code: Reader, rom_data: Reader, resolve: Resolver,
                labels: tuple[str, str] = ('first half', 'second half'),
                data_start: int | None = None,
                own_ground: tuple[int, int] | None = None) -> tuple[Half, Half]:
    """Require both halves to be whole objects that follow each other in the ROM.

    `start`, `split` and `end` are code addresses; `rodata_start` is where the
    first half's `.rodata` stands (or would stand if it has none), `data_start`
    the same for `.data` when the unit has one. `own_ground` is the range
    around the unit's `.rodata` that no other unit owns (see `check_half`).
    """
    if not start < split < end:
        raise SplitCheckError('the split address lies outside the unit')
    if split % ALIGNMENT:
        raise SplitCheckError(f'the split address 0x{split:08X} is not on a {ALIGNMENT}-byte boundary')
    try:
        objects = [Elf(half) for half in (first, second)]
    except AnnotationError as error:
        raise SplitCheckError(str(error)) from error
    starts = [rodata_start, rodata_start + section_size(objects[0], '.rodata')]
    spans = [named_spans(obj, '.rodata', start) for obj, start in zip(objects, starts)]
    head = check_half(labels[0], first, start, rodata_start, rom_code, rom_data, resolve, data_start, own_ground,
                      spans[1])
    if start + head.text_size != split:
        raise SplitCheckError(
            f'{labels[0]}: .text ends at 0x{start + head.text_size:08X}, not at the split address 0x{split:08X}')
    tail = check_half(labels[1], second, split, rodata_start + head.rodata_size, rom_code, rom_data, resolve,
                      None if data_start is None else data_start + head.data_size, own_ground, spans[0])
    if split + tail.text_size != end:
        raise SplitCheckError(
            f'{labels[1]}: .text ends at 0x{split + tail.text_size:08X}, not at the unit end 0x{end:08X}')
    return head, tail
