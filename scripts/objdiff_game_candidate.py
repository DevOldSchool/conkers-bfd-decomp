"""Comparison copies of completed GAME objects for stock objdiff.

IDO leaves literals and switch tables anonymous and stores table entries as
REL addends against ``.text``. Stock objdiff bounds a data comparison by the
last named symbol and compares relocations by target name, so those sections
never match natively although the linked GAME data image proves their bytes.

This module names the objects an integrated object's own relocations address
and moves each jump-table addend into a destination label. Everything is
derived from the candidate object and its reviewed linked placement:

- object starts come from the candidate's HI16/LO16 and R_MIPS_32 relocations
  against its own ``.rodata`` and ``.data`` sections (a function-scope static
  has no symbol either), including the ``__game_rodata_*_base`` symbols of a
  reviewed split (scripts/split_game_rodata.py);
- a symbol reaches the next addressed or source-named object or the end of
  the reviewed payload, as the independent reference disassembly sizes its
  symbols; the loading instruction gives the least it must hold (``lwc1`` 4,
  ``ldc1`` 8, a dispatched table its run of relocated code pointers);
- names are the linked addresses of the reviewed placements.

No reference object, splat output or ROM byte is read. ``verify`` re-derives
every permitted change, and checks the copy against the linked GAME data image
that scripts/link_game_data.py verified against the ROM. The linker input is
never rewritten. See docs/objdiff.md (Linked GAME data image).
"""
from __future__ import annotations

from dataclasses import asdict, dataclass
import hashlib
import re
import struct

from objdiff_candidate import AnnotationError, Elf, add_labels, rs, rt, signed16

BASE_SYMBOL = re.compile(r'__game_rodata_(\w+)_([0-9a-f]+)_base')
# Sections whose objects IDO can leave unnamed: literals, tables, statics.
DATA_SECTION = re.compile(r'\.rodata(\.\w+)?|\.data')
FLOAT_LOAD, DOUBLE_LOAD, WORD_LOAD = 49, 53, 35


@dataclass(frozen=True)
class Symbol:
    section: str
    offset: int
    size: int
    name: str
    kind: str
    entries: int = 0  # relocated code pointers of a dispatched table


@dataclass(frozen=True)
class Reference:
    source: int   # section holding the relocated word or instruction
    site: int     # offset of the LO16 instruction or R_MIPS_32 word
    paired: bool  # HI16/LO16 pair rather than a data word
    section: int  # addressed data section
    offset: int


def data_target(obj: Elf, symbol: tuple) -> tuple[int, int] | None:
    """Return (section, bias) when a relocation symbol addresses the object's own data."""
    name, value, _, info, _, shndx = symbol
    if info & 15 == 3 and 0 < shndx < len(obj.names) and DATA_SECTION.fullmatch(obj.names[shndx]):
        return shndx, value
    match = BASE_SYMBOL.fullmatch(name)
    if shndx == 0 and match:
        section = f'.rodata.{match[1]}_{match[2]}'
        if section not in obj.names:
            raise AnnotationError('split base symbol without its section: ' + name)
        return obj.names.index(section), -int(match[2], 16)
    return None


def references(obj: Elf) -> list[Reference]:
    """Every candidate relocation that addresses one of its own data sections, in table order."""
    result = []
    for header in obj.headers:
        if header[1] != 9:
            continue
        source, highs = header[7], {}
        for at in range(header[4], header[4] + header[5], 8):
            offset, info = struct.unpack_from('>II', obj.data, at)
            kind, index = info & 255, info >> 8
            target = data_target(obj, obj.symbols[index])
            if target is None:
                continue
            section, bias = target
            if kind == 5:
                upper = obj.word(source, offset)
                if upper >> 26 != 15 or rs(upper) != 0 or rt(upper) == 0:
                    raise AnnotationError('HI16 relocation is not a LUI')
                highs[index] = (upper & 0xFFFF) << 16
            elif kind == 6:
                if index not in highs:
                    raise AnnotationError('unpaired data LO16 relocation')
                addend = highs[index] + signed16(obj.word(source, offset))
                result.append(Reference(source, offset, True, section, addend + bias))
            elif kind == 2:
                result.append(Reference(source, offset, False, section, obj.word(source, offset) + bias))
            else:
                raise AnnotationError('unsupported data relocation')
    for reference in result:
        if not 0 <= reference.offset < obj.headers[reference.section][5]:
            raise AnnotationError('data reference outside its section')
    return result


def code_pointer(obj: Elf, section: int, offset: int, text: int) -> int | None:
    """Destination of a relocated ``.text`` pointer word, else None."""
    kind, index = obj.relocations.get((section, offset), (None, None))
    if kind != 2:
        return None
    target = obj.symbols[index]
    if target[5] != text:
        return None
    destination = target[1] + obj.word(section, offset)
    if destination % 4 or not 0 <= destination < obj.headers[text][5]:
        raise AnnotationError('switch destination outside candidate text')
    return destination


def dispatches(obj: Elf, text: int, site: int) -> bool:
    """The loaded word is the target of the indirect jump that follows it."""
    if site + 12 > obj.headers[text][5]:
        return False
    load, jump = obj.word(text, site), obj.word(text, site + 4)
    return load >> 26 == WORD_LOAD and rt(load) != 0 and jump == (rt(load) << 21 | 8)


def discover(candidate: bytes, bases: dict[str, int], extents: dict[str, int]) -> list[Symbol]:
    """Name the unnamed data objects the candidate itself addresses.

    ``bases`` holds the linked address and ``extents`` the reviewed payload
    size of each placed section. A reference into a section without a reviewed
    placement fails closed.
    """
    obj = Elf(candidate)
    if '.text' not in obj.names:
        raise AnnotationError('candidate has no code section')
    text = obj.names.index('.text')
    refs = references(obj)
    named: dict[int, list[tuple[int, int]]] = {}
    for name, value, size, info, _, shndx in obj.symbols:
        if name and info & 15 != 3 and 0 < shndx < len(obj.names) and DATA_SECTION.fullmatch(obj.names[shndx]):
            named.setdefault(shndx, []).append((value, value + max(1, size)))
    # Objects the source already names keep their own symbols.
    refs = [r for r in refs if not any(a <= r.offset < b for a, b in named.get(r.section, []))]
    starts: dict[int, set[int]] = {}
    for reference in refs:
        starts.setdefault(reference.section, set()).add(reference.offset)
    for section, extents_ in named.items():
        starts.setdefault(section, set()).update(a for a, _ in extents_)
    found = {}
    for reference in refs:
        section, offset = reference.section, reference.offset
        name = obj.names[section]
        if name not in bases or name not in extents:
            raise AnnotationError('reference into a section without a reviewed placement: ' + name)
        limit = extents[name]
        if not 0 < limit <= obj.headers[section][5] or offset >= limit:
            raise AnnotationError('reference outside the reviewed payload: ' + name)
        following = min((s for s in starts[section] if s > offset), default=limit)
        opcode = obj.word(reference.source, reference.site) >> 26 if reference.paired else None
        if reference.paired and reference.source != text:
            raise AnnotationError('paired data reference outside code')
        # The loading instruction gives the least the object can hold. Its
        # symbol reaches the next addressed object or the end of the reviewed
        # payload, the convention the independent reference disassembly uses.
        if opcode == FLOAT_LOAD:
            least, kind, prefix, alignment = 4, 'float', 'D', 4
        elif opcode == DOUBLE_LOAD:
            least, kind, prefix, alignment = 8, 'double', 'D', 8
        elif opcode == WORD_LOAD and dispatches(obj, text, reference.site):
            least = 0
            while offset + least < following and code_pointer(obj, section, offset + least, text) is not None:
                least += 4
            if not least:
                raise AnnotationError('dispatched table holds no relocated code pointer')
            kind, prefix, alignment = 'jump_table', 'jtbl', 4
        else:
            least, kind, prefix, alignment = 1, 'object', 'D', 1
        size = following - offset
        if (bases[name] + offset) % alignment or size < least or offset + size > limit:
            raise AnnotationError('anonymous object extent/alignment invalid')
        key = (section, offset)
        symbol = Symbol(name, offset, size, f'{prefix}_{bases[name] + offset:08X}', kind,
                        least // 4 if kind == 'jump_table' else 0)
        previous = found.get(key)
        if previous is None or previous.kind == 'object':
            found[key] = symbol
        elif symbol.kind != 'object' and previous != symbol:
            raise AnnotationError('ambiguous anonymous extent')
    ordered = sorted(found.items())
    for (section, offset), symbol in ordered:
        for name, value, size, info, other, shndx in obj.symbols:
            if info & 15 == 3 or not name or shndx != section:
                continue
            if value < offset + symbol.size and offset < value + max(1, size):
                raise AnnotationError('anonymous extent overlaps a named symbol')
        if any(s == section and offset < o < offset + symbol.size for (s, o), _ in ordered):
            raise AnnotationError('anonymous extents overlap')
        if symbol.kind in ('float', 'double') and any(
                (section, at) in obj.relocations
                for at in range(offset, offset + (8 if symbol.kind == 'double' else 4), 4)):
            raise AnnotationError('literal contains relocations')
    names = {s.name for _, s in ordered}
    if len(names) != len(ordered) or any(s[0] in names and not undefined(s) for s in obj.symbols):
        raise AnnotationError('annotation name collision')
    return [symbol for _, symbol in ordered]


def destination_labels(obj: Elf, symbols: list[Symbol], bases: dict[str, int]) -> list[tuple]:
    """Label only the code destinations of discovered tables."""
    text = obj.names.index('.text')
    if '.text' not in bases:
        raise AnnotationError('missing actual code base')
    labels = set()
    for table in symbols:
        if table.kind != 'jump_table':
            continue
        section = obj.names.index(table.section)
        for offset in range(table.offset, table.offset + table.entries * 4, 4):
            destination = code_pointer(obj, section, offset, text)
            if destination is None or not 0 <= bases['.text'] + destination < 0x100000000:
                raise AnnotationError('non-code switch destination')
            name = f'.L{bases[".text"] + destination:08X}'
            label = (name, destination, 0, 0x10, 0, text)
            if any(s[0] == name and s != label for s in obj.symbols):
                raise AnnotationError('code label collision')
            labels.add(label)
    return sorted(labels, key=lambda s: (s[1], s[0]))


def undefined(symbol: tuple) -> bool:
    """An extern declaration IDO recorded: no section, no value, global."""
    return symbol[5] == 0 and symbol[1] == 0 and symbol[3] >> 4 == 1


def promotions(obj: Elf, symbols: list[Symbol]) -> dict[int, tuple]:
    """Undefined symbols that carry a discovered object's own name.

    A unit may still declare ``extern f32 D_<address>`` for a constant its own
    literal pool now holds. The integrated link resolves that name to the same
    address, so the comparison copy defines the existing symbol in place of
    adding a second one with the same name.
    """
    wanted = {s.name: (s.name, s.offset, s.size, 0x11, 0, obj.names.index(s.section)) for s in symbols}
    result = {}
    for index, symbol in enumerate(obj.symbols):
        if symbol[0] in wanted and undefined(symbol):
            if symbol[0] in {obj.symbols[i][0] for i in result}:
                raise AnnotationError('annotation name collision')
            result[index] = wanted[symbol[0]]
    return result


def additions(obj: Elf, symbols: list[Symbol], labels: list[tuple]) -> list[tuple]:
    promoted = {entry[0] for entry in promotions(obj, symbols).values()}
    named = [(s.name, s.offset, s.size, 0x11, 0, obj.names.index(s.section))
             for s in symbols if s.name not in promoted]
    return named + [label for label in labels if label not in obj.symbols]


def promote(candidate: bytes, obj: Elf, promoted: dict[int, tuple]) -> bytes:
    data = bytearray(candidate)
    table = obj.headers[obj.symtab][4]
    for index, (_, value, size, info, other, section) in promoted.items():
        name_offset = struct.unpack_from('>I', data, table + index * 16)[0]
        struct.pack_into('>IIIBBH', data, table + index * 16, name_offset, value, size, info, other, section)
    return bytes(data)


def canonicalize(candidate: bytes, bases: dict[str, int], extents: dict[str, int]) -> tuple[bytes, dict]:
    """Pure bytes-to-bytes comparison copy. No filesystem, subprocess or network I/O."""
    obj = Elf(candidate)
    symbols = discover(candidate, bases, extents)
    labels = destination_labels(obj, symbols, bases)
    added = additions(obj, symbols, labels)
    promoted = promotions(obj, symbols)
    if not added and not promoted:
        return candidate, {'symbols': [], 'destination_labels': []}
    labeled = add_labels(promote(candidate, obj, promoted), added)
    after = Elf(labeled)
    data = bytearray(labeled)
    words = {(obj.names.index(s.section), at) for s in symbols if s.kind == 'jump_table'
             for at in range(s.offset, s.offset + s.entries * 4, 4)}
    text = obj.names.index('.text')
    index_of = {label[1]: after.symbols.index(label) for label in labels}
    for header in after.headers:
        if header[1] != 9:
            continue
        for at in range(header[4], header[4] + header[5], 8):
            offset, _ = struct.unpack_from('>II', labeled, at)
            key = (header[7], offset)
            if key not in words:
                continue
            destination = code_pointer(after, key[0], offset, text)
            struct.pack_into('>I', data, after.headers[key[0]][4] + offset, 0)
            struct.pack_into('>I', data, at + 4, index_of[destination] << 8 | 2)
    result = bytes(data)
    return result, {'method': 'candidate-relocations-and-linked-placement',
                    'symbols': [asdict(s) for s in symbols],
                    'destination_labels': [label[0] for label in labels],
                    'defined_externs': sorted(entry[0] for entry in promoted.values()),
                    'section_bases': dict(bases), 'canonical_table_words': len(words),
                    'input_sha256': hashlib.sha256(candidate).hexdigest(),
                    'output_sha256': hashlib.sha256(result).hexdigest()}


def verify(before: bytes, after: bytes, bases: dict[str, int], extents: dict[str, int],
           image: bytes, image_base: int) -> dict:
    """Independently audit the comparison copy.

    Re-derives the permitted symbol additions and table words from the
    original candidate, requires every other byte, header, symbol and
    relocation to be unchanged, requires each rewritten R_MIPS_32 entry to
    keep its section, location and effective destination, and requires every
    placed section of the copy, resolved at its linked address, to equal the
    verified linked GAME data image.
    """
    left, right = Elf(before), Elf(after)
    symbols = discover(before, bases, extents)
    labels = destination_labels(left, symbols, bases)
    added = additions(left, symbols, labels)
    promoted = promotions(left, symbols)
    expected = [promoted.get(index, symbol) for index, symbol in enumerate(left.symbols)]
    if (left.header != right.header or left.names != right.names
            or right.symbols != expected + added
            or right.payload(right.strtab) != left.payload(left.strtab) +
                b''.join(s[0].encode('ascii') + b'\0' for s in added)
            or set(left.relocations) != set(right.relocations)):
        raise AnnotationError('comparison copy changed object structure or symbols')
    words = {(left.names.index(s.section), at) for s in symbols if s.kind == 'jump_table'
             for at in range(s.offset, s.offset + s.entries * 4, 4)}
    text = left.names.index('.text')
    payloads = {i: bytearray(left.payload(i)) for i in range(len(left.headers))}
    for key, (kind, index) in left.relocations.items():
        new_kind, new_index = right.relocations[key]
        if key not in words:
            if (kind, index) != (new_kind, new_index):
                raise AnnotationError('unrelated relocation changed')
            continue
        section, offset = key
        old_target, new_target = left.symbols[index], right.symbols[new_index]
        if (kind != 2 or new_kind != 2 or old_target[5] != text or new_target[5] != text
                or new_target not in labels or right.word(section, offset) != 0
                or old_target[1] + left.word(section, offset) != new_target[1]):
            raise AnnotationError('R_MIPS_32 destination changed')
        struct.pack_into('>I', payloads[section], offset, 0)
    for i, header in enumerate(left.headers):
        if header[1] == 9:
            for at in range(0, header[5], 8):
                location, _ = struct.unpack_from('>II', payloads[i], at)
                key = (header[7], location)
                if key in words:
                    kind, index = right.relocations[key]
                    struct.pack_into('>I', payloads[i], at + 4, index << 8 | kind)
        other = right.headers[i]
        if i in (left.symtab, left.strtab):
            if header[:4] + header[6:] != other[:4] + other[6:]:
                raise AnnotationError('symbol table header semantics changed')
        elif header != other or bytes(payloads[i]) != right.payload(i):
            raise AnnotationError('unapproved section/header byte change')
    linked = {}
    for name, base in bases.items():
        if name == '.text':
            continue
        if name not in right.names or name not in extents:
            raise AnnotationError('placed section missing from the candidate: ' + name)
        section = right.names.index(name)
        size = extents[name]
        start = base - image_base
        if not 0 <= start <= start + size <= len(image) or size > right.headers[section][5]:
            raise AnnotationError('placement outside the linked GAME data image')
        resolved = bytearray(right.payload(section)[:size])
        for (owner, offset), (kind, index) in right.relocations.items():
            if owner != section or offset >= size:
                continue
            target = right.symbols[index]
            if kind != 2:
                raise AnnotationError('unsupported data relocation in a placed section')
            if target[5] == 0:
                # Another object's symbol: unchanged from the linker input, and
                # resolved by the integrated link that produced the image.
                resolved[offset:offset + 4] = image[start + offset:start + offset + 4]
                continue
            owner_name = right.names[target[5]] if target[5] < len(right.names) else None
            if owner_name not in bases:
                raise AnnotationError('data relocation into an unplaced section')
            value = (bases[owner_name] + target[1] + right.word(section, offset)) & 0xFFFFFFFF
            struct.pack_into('>I', resolved, offset, value)
        if bytes(resolved) != image[start:start + size]:
            raise AnnotationError('comparison copy differs from the linked GAME data image: ' + name)
        linked[name] = {'address': base, 'bytes': size,
                        'sha256': hashlib.sha256(bytes(resolved)).hexdigest()}
    return {'relocations_verified': len(left.relocations), 'canonical_table_words': len(words),
            'effective_destinations_identical': True, 'other_sections_identical': True,
            'existing_symbols_identical': True, 'linked_image_sections': linked}
