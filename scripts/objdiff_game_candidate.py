"""Comparison copies of completed GAME objects for stock objdiff.

IDO leaves literals and switch tables anonymous and stores table entries as
REL addends against ``.text``. Stock objdiff bounds a data comparison by the
last named symbol and compares relocations by target name, so those sections
never match natively although the linked GAME data image proves their bytes.

This module names the objects an integrated object's own relocations address
and moves each jump-table addend into a destination label. Everything is
derived from the candidate object and its reviewed linked placement (``Layout``):

- object starts are the start of each reviewed placement and the targets of
  the candidate's HI16/LO16 and R_MIPS_32 relocations
  against its own ``.rodata`` and ``.data`` sections (a function-scope static
  has no symbol either), including the ``__game_rodata_*_base`` symbols of a
  reviewed split (scripts/split_game_rodata.py);
- a symbol reaches the next addressed or source-named object or the end of
  the reviewed payload, as the independent reference disassembly sizes its
  symbols; the loading instruction gives the least it must hold (``lwc1`` 4,
  ``ldc1`` 8, a dispatched table its run of relocated code pointers);
- names are the linked addresses of the reviewed placements;
- a data word `D_<address> + offset` against another object is respelled
  `D_<address + offset>`, the reference's name for a pointer it knows no symbol
  for, unless the symbol file declares that extern with a size containing the
  destination (``Layout.declared_extents``, read by the caller): the reference
  then writes `D_<address> + offset` too and the word is left alone.

An object assembled from a maintained assembly file (``Layout.assembled``) has
named tables instead: labels without a size, named ``jtbl_<address>_game`` as
the code disassembly names them, with entries ``.text + offset``. Its copy
gives each label the reference's name and extent and names each entry
``func_<linked address>`` (`table_renames`, `label_extents`, `code_words`).
A label of such an object that states an address, ``jtbl_<address>_game`` or
``D_<address>``, must be linked at that address (`stated_addresses`).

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

# The GAME code disassembly's name for a jump table; the name states the linked
# address of the table. This is linked_aliases.GAME_TABLE, repeated here so that
# this module imports nothing but objdiff_candidate (linked_aliases loads yaml
# and the compile and layout modules); tests/test_objdiff_game_candidate.py
# keeps the two equal.
GAME_TABLE = re.compile(r'jtbl_([0-9A-Fa-f]{8})_game')
# A data label named by its linked address, as a maintained assembly file
# writes it (`stated_addresses`).
DATA_LABEL = re.compile(r'D_([0-9A-Fa-f]{8})')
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
    interior: bool = False  # a data word that points past the start of a named object


class Layout:
    """Where the candidate's bytes are linked: section -> [(offset, size, address)].

    A completed owner's integrated object has one piece per placed section.
    A C-only candidate of a unit that still holds assembly has one ``.text``
    piece per registered function and, for a reviewed rodata split, one
    ``.rodata`` piece per placed range.
    """
    def __init__(self, pieces: dict[str, list[tuple[int, int, int]]], code_bias: int = 0,
                 declared: frozenset[str] = frozenset(),
                 declared_extents: dict[str, tuple[int, int]] | None = None, assembled: bool = False):
        # Main objects store a code pointer's addend rebased to the 0x10000000
        # execution alias; ``code_bias`` is that constant part of the addend.
        self.code_bias = code_bias
        # Symbols whose size the canonical symbol file states. The reference
        # keeps that size and leaves zero padding after it anonymous, so the
        # copy keeps the size the object states for them.
        self.declared = frozenset(declared)
        # Symbol -> (address, size) as the canonical symbol file states them
        # (objdiff_data_targets.declared_data_symbols). The reference spells a
        # word that points inside such an extent `symbol + offset`; see
        # `extern_pointer_words`. The caller reads the file; this module never does.
        self.declared_extents = dict(declared_extents or {})
        # The object is assembled from a maintained assembly file, not compiled:
        # its data labels record no size, its tables are named as the code
        # disassembly names them and their entries are `.text + offset`. Only
        # then do `table_renames`, `stated_addresses`, `label_extents` and
        # `code_words` apply; a compiled object's copy is the same with or
        # without this module's handling of assembled objects.
        self.assembled = assembled
        self.pieces = {name: sorted(tuple(piece) for piece in items) for name, items in pieces.items()}
        for name, items in self.pieces.items():
            cursor = 0
            for offset, size, address in items:
                if offset < cursor or size <= 0 or not 0 <= address <= address + size <= 0x100000000:
                    raise AnnotationError('invalid or overlapping linked pieces: ' + name)
                cursor = offset + size

    @classmethod
    def placed(cls, bases: dict[str, int], extents: dict[str, int], code_bias: int = 0,
               declared: frozenset[str] = frozenset(),
               declared_extents: dict[str, tuple[int, int]] | None = None) -> 'Layout':
        """One piece per section: its linked base and reviewed payload size."""
        if set(extents) - set(bases) or set(bases) - set(extents) - {'.text'}:
            raise AnnotationError('placed sections need both a base and an extent')
        return cls({name: [(0, extents.get(name, 0x100000000 - base), base)] for name, base in bases.items()},
                   code_bias, declared, declared_extents)

    def piece(self, section: str, offset: int) -> tuple[int, int, int] | None:
        for start, size, address in self.pieces.get(section, ()):
            if start <= offset < start + size:
                return start, size, address
        return None

    def address(self, section: str, offset: int) -> int | None:
        piece = self.piece(section, offset)
        return None if piece is None else piece[2] + offset - piece[0]

    def within_declared(self, name: str, base: int, destination: int) -> bool:
        """The reference spells ``destination`` as ``name + offset``.

        That is so when the symbol file declares ``name`` at ``base`` with a
        size that contains ``destination``, and no other declared symbol
        starts after ``base`` at or before ``destination`` (the disassembly
        names a word by the nearest symbol at or below its value).
        """
        start, size = self.declared_extents.get(name, (None, 0))
        if start != base or not base <= destination < base + size:
            return False
        return not any(base < other <= destination
                       for symbol, (other, _) in self.declared_extents.items() if symbol != name)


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


def named_data_destination(obj: Elf, section: int, offset: int, kind: int, target: tuple) -> tuple[int, int] | None:
    """(section, offset) a data word reaches inside a source-named data object, past its start.

    ``&table[2]`` in an initializer is a relocation against ``table`` with the
    element offset as its in-place addend.
    """
    name, value, _, info, _, shndx = target
    if (kind != 2 or not name or info & 15 == 3 or not 0 < shndx < len(obj.names)
            or not DATA_SECTION.fullmatch(obj.names[shndx])):
        return None
    addend = obj.word(section, offset)
    return (shndx, value + addend) if addend else None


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
                pointed = named_data_destination(obj, source, offset, kind, obj.symbols[index])
                if pointed is not None:
                    result.append(Reference(source, offset, False, *pointed, True))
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


def code_pointer(obj: Elf, section: int, offset: int, text: int, bias: int = 0) -> int | None:
    """Destination of a relocated ``.text`` pointer word, else None."""
    kind, index = obj.relocations.get((section, offset), (None, None))
    if kind != 2:
        return None
    target = obj.symbols[index]
    if target[5] != text:
        return None
    destination = (target[1] + obj.word(section, offset) - bias) & 0xFFFFFFFF
    if destination % 4 or not 0 <= destination < obj.headers[text][5]:
        raise AnnotationError('switch destination outside candidate text')
    return destination


def dispatches(obj: Elf, text: int, site: int) -> bool:
    """The loaded word is the target of the indirect jump that follows it."""
    if site + 12 > obj.headers[text][5]:
        return False
    load, jump = obj.word(text, site), obj.word(text, site + 4)
    return load >> 26 == WORD_LOAD and rt(load) != 0 and jump == (rt(load) << 21 | 8)


def code_section(obj: Elf, layout: Layout) -> int | None:
    """Index of the code section; None for a data-only source, placed without one."""
    if '.text' in obj.names:
        return obj.names.index('.text')
    if '.text' in layout.pieces:
        raise AnnotationError('candidate has no code section')
    return None


def discover(candidate: bytes, layout: Layout) -> list[Symbol]:
    """Name the unnamed data objects the candidate itself addresses.

    ``layout`` holds the linked address of each reviewed payload. A reference
    outside it fails closed.
    """
    obj = Elf(candidate)
    text = code_section(obj, layout)
    refs = references(obj)
    named: dict[int, list[tuple[int, int]]] = {}
    for name, value, size, info, _, shndx in obj.symbols:
        if name and info & 15 != 3 and 0 < shndx < len(obj.names) and DATA_SECTION.fullmatch(obj.names[shndx]):
            named.setdefault(shndx, []).append((value, value + max(1, size)))
    # Objects the source already names keep their own symbols. A data word that
    # points into one starts an object there, as it does in the reference.
    refs = [r for r in refs
            if not any(a <= r.offset < b for a, b in named.get(r.section, []))
            or (r.interior and not any(a == r.offset for a, _ in named.get(r.section, [])))]
    # A reviewed placement begins an object even when no candidate relocation
    # addresses its first byte (a constant only retained assembly reads).
    for name, pieces in layout.pieces.items():
        if name == '.text' or name not in obj.names:
            continue
        section = obj.names.index(name)
        for start, _, _ in pieces:
            if not any(a <= start < b for a, b in named.get(section, [])):
                refs.append(Reference(section, start, False, section, start))
    starts: dict[int, set[int]] = {}
    for reference in refs:
        starts.setdefault(reference.section, set()).add(reference.offset)
    for section, extents_ in named.items():
        starts.setdefault(section, set()).update(a for a, _ in extents_)
    found = {}
    for reference in refs:
        section, offset = reference.section, reference.offset
        name = obj.names[section]
        if name not in layout.pieces:
            raise AnnotationError('reference into a section without a reviewed placement: ' + name)
        piece = layout.piece(name, offset)
        if piece is None or piece[0] + piece[1] > obj.headers[section][5]:
            raise AnnotationError('reference outside the reviewed payload: ' + name)
        limit, linked = piece[0] + piece[1], piece[2] + offset - piece[0]
        following = min([s for s in starts[section] if s > offset] + [limit])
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
            while offset + least < following and code_pointer(obj, section, offset + least, text, layout.code_bias) is not None:
                least += 4
            if not least:
                raise AnnotationError('dispatched table holds no relocated code pointer')
            kind, prefix, alignment = 'jump_table', 'jtbl', 4
        else:
            least, kind, prefix, alignment = 1, 'object', 'D', 1
        size = following - offset
        if linked % alignment or size < least or offset + size > limit:
            raise AnnotationError('anonymous object extent/alignment invalid')
        key = (section, offset)
        symbol = Symbol(name, offset, size, f'{prefix}_{linked:08X}', kind,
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
            if value < offset + symbol.size and offset < value + max(1, size) and not value < offset:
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


def destination_labels(obj: Elf, symbols: list[Symbol], layout: Layout) -> list[tuple]:
    """Label only the code destinations of discovered tables."""
    text = code_section(obj, layout)
    labels = set()
    for table in symbols:
        if table.kind != 'jump_table':
            continue
        section = obj.names.index(table.section)
        for offset in range(table.offset, table.offset + table.entries * 4, 4):
            destination = code_pointer(obj, section, offset, text, layout.code_bias)
            linked = None if destination is None else layout.address('.text', destination)
            if linked is None:
                raise AnnotationError('switch destination outside the linked code')
            name = f'.L{linked:08X}'
            label = (name, destination, 0, 0x10, 0, text)
            if any(s[0] == name and s != label for s in obj.symbols):
                raise AnnotationError('code label collision')
            labels.add(label)
    return sorted(labels, key=lambda s: (s[1], s[0]))


def pointer_words(obj: Elf, symbols: list[Symbol]) -> dict[tuple[int, int], tuple]:
    """Data words to respell as the object discovered at the address they hold.

    Two spellings reach such an object: ``named + offset`` past the start of a
    source-named one, and ``section + offset`` for one the source leaves
    without a name, as the pointer to a string literal in a table.
    """
    found = {(obj.names.index(s.section), s.offset): (s.name, s.offset, s.size, 0x11, 0, obj.names.index(s.section))
             for s in symbols}
    result = {}
    for (section, offset), (kind, index) in obj.relocations.items():
        symbol = obj.symbols[index]
        pointed = named_data_destination(obj, section, offset, kind, symbol)
        if pointed is None and kind == 2 and symbol[3] & 15 == 3 and obj.names[section] != '.text':
            # An object without a name (a string literal, a function-scope
            # static) is addressed through its section: `.rodata + offset`.
            target = data_target(obj, symbol)
            if target is not None:
                pointed = (target[0], target[1] + obj.word(section, offset))
        if pointed in found:
            result[(section, offset)] = found[pointed]
    return result


EXTERN_DATA = re.compile(r'D_([0-9A-F]{8})')
# A routine named by its linked address, as the project names every routine it
# has no other name for; objdiff_original_asm resolves such a name the same way.
EXTERN_CODE = re.compile(r'func_([0-9A-F]{8})')


def extern_offset_words(obj: Elf, layout: Layout) -> list[tuple[tuple[int, int], str, int, int]]:
    """Placed data words ``D_<address> + offset`` against another object: (key, name, address, offset)."""
    result = []
    for (section, offset), (kind, index) in obj.relocations.items():
        name, value, _, info, _, shndx = obj.symbols[index]
        match = EXTERN_DATA.fullmatch(name)
        if (kind != 2 or shndx != 0 or value or not match or obj.names[section] == '.text'
                or layout.piece(obj.names[section], offset) is None):
            continue
        addend = obj.word(section, offset)
        if 0 < addend < 0x10000:
            result.append(((section, offset), name, int(match[1], 16), addend))
    return result


def extern_pointer_words(obj: Elf, layout: Layout) -> dict[tuple[int, int], str]:
    """Placed data words to respell: extern ``D_<address> + offset`` becomes ``D_<address + offset>``.

    The project names every data extern by its linked address, so the new name
    denotes the same address; the verifier checks it against the linked image.
    That is the reference's spelling of a pointer it knows no symbol for. Where
    the symbol file declares the extern with a size that contains the
    destination, the reference writes ``D_<address> + offset`` itself, and the
    word is left as the object has it (`declared_pointer_words`).
    """
    return {key: f'D_{base + addend:08X}' for key, name, base, addend in extern_offset_words(obj, layout)
            if not layout.within_declared(name, base, base + addend)}


def declared_pointer_words(obj: Elf, layout: Layout) -> dict[tuple[int, int], int]:
    """Placed data words kept as ``D_<address> + offset``: word -> the address it must hold.

    These are not rewritten. The address is the declared one plus the in-place
    addend, and `verify` requires the linked image to hold exactly it, so a
    kept word that points elsewhere than the image says fails like any other.
    """
    return {key: base + addend for key, name, base, addend in extern_offset_words(obj, layout)
            if layout.within_declared(name, base, base + addend)}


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


def resizes(obj: Elf, symbols: list[Symbol], layout: Layout) -> dict[int, tuple]:
    """Source-named data symbols whose slot ends in zero alignment padding.

    IDO sizes ``u8 flag = 9;`` as one byte and places the next object on the
    next word. The reference disassembly ends a symbol where the next one
    begins, so the copy gives a named symbol the same reach: up to the next
    named or discovered object, or the end of its reviewed piece, when every
    byte in between is zero and unrelocated. The padding bytes then take part
    in the comparison; no byte is excluded. A recorded size that overruns the
    next object is cut back to it.

    A symbol whose size the canonical symbol file declares is left as the
    object states it: the reference gives it exactly the declared size and
    keeps the padding after it as anonymous bytes, which objdiff still
    compares as part of the section. If object and declaration disagree, the
    two sizes differ in the comparison.
    """
    result = {}
    discovered: dict[int, set[int]] = {}
    for symbol in symbols:
        discovered.setdefault(obj.names.index(symbol.section), set()).add(symbol.offset)
    for index, (name, value, size, info, other, section) in enumerate(obj.symbols):
        if (not name or info & 15 == 3 or not 0 < section < len(obj.names)
                or obj.names[section] == '.text' or obj.names[section] not in layout.pieces):
            continue
        if name in layout.declared or (layout.assembled and not size):
            continue  # an assembled label without a size: `label_extents`
        piece = layout.piece(obj.names[section], value)
        if piece is None or piece[0] + piece[1] > obj.headers[section][5]:
            continue
        starts = discovered.get(section, set()) | {
            s[1] for s in obj.symbols if s[0] and s[3] & 15 != 3 and s[5] == section}
        end = min([s for s in starts if s > value] + [piece[0] + piece[1]])
        gap = obj.payload(section)[value + size:end]
        if end < value + size:
            # IDO records `u8 (*table[])[224]` as 224 bytes; a symbol cannot
            # run into the next object.
            result[index] = (name, value, end - value, info, other, section)
        elif end > value + size and not any(gap) and not any(
                (section, at) in obj.relocations for at in range((value + size) & ~3, end, 4)):
            result[index] = (name, value, end - value, info, other, section)
    return result


def label_extents(obj: Elf, symbols: list[Symbol], layout: Layout) -> dict[int, tuple]:
    """Assembled data labels without ``.size``: symbol index -> the symbol with its extent.

    The assembler records size 0 for a label that has no ``.size`` directive:
    the object states no extent for it. The label reaches the next label of
    its section, or the end of the placed payload, which is how the reference
    disassembly sizes its symbols. Nothing is taken from the reference: if
    the labels stood elsewhere, their addresses and extents would differ from
    the reference's. No byte is excluded either; `verify` compares the whole
    placed piece with the linked image.
    """
    result = {}
    if not layout.assembled:
        return result
    discovered: dict[int, set[int]] = {}
    for symbol in symbols:
        discovered.setdefault(obj.names.index(symbol.section), set()).add(symbol.offset)
    for index, (name, value, size, info, other, section) in enumerate(obj.symbols):
        if (not name or size or info & 15 == 3 or not 0 < section < len(obj.names)
                or obj.names[section] == '.text' or obj.names[section] not in layout.pieces):
            continue
        piece = layout.piece(obj.names[section], value)
        if piece is None or piece[0] + piece[1] > obj.headers[section][5]:
            continue
        starts = discovered.get(section, set()) | {
            s[1] for s in obj.symbols if s[0] and s[3] & 15 != 3 and s[5] == section}
        end = min([s for s in starts if s > value] + [piece[0] + piece[1]])
        result[index] = (name, value, end - value, info, other, section)
    return result


def table_renames(obj: Elf, layout: Layout, taken: set[str]) -> dict[int, str]:
    """Assembled tables: symbol index -> the reference's name for the table.

    The GAME code disassembly names a jump table ``jtbl_<address>_game``, and a
    maintained assembly file keeps that label because its code is compared
    with that disassembly. The name denotes the address it states
    (``linked_aliases.GAME_TABLE``, the rule the code comparison resolves it
    by); the data reference names the same table ``jtbl_<address>``. The
    suffix is dropped only where the label is linked at exactly that address,
    so the new name states where these bytes are linked, as every name this
    module gives does. A label that states another address fails closed.
    ``taken`` holds the names the copy adds for other reasons.
    """
    result = {}
    if not layout.assembled:
        return result
    for index, (name, value, _, info, _, section) in enumerate(obj.symbols):
        match = GAME_TABLE.fullmatch(name)
        if (match is None or info & 15 == 3 or not 0 < section < len(obj.names)
                or not DATA_SECTION.fullmatch(obj.names[section])):
            continue
        linked = layout.address(obj.names[section], value)
        if linked is None or linked != int(match[1], 16):
            raise AnnotationError('table label is not linked at the address it states: ' + name)
        result[index] = f'jtbl_{linked:08X}'
    names = list(result.values())
    if len(set(names)) != len(names) or set(names) & (taken | {s[0] for s in obj.symbols}):
        raise AnnotationError('annotation name collision')
    return result


def stated_addresses(obj: Elf, layout: Layout) -> list[str]:
    """Assembled data labels named ``D_<address>``, each linked at exactly that address.

    A maintained assembly file names a data label by the address the ROM has
    it at, and the copy keeps that name. Nothing else ties the name to the
    place: the placed bytes are compared with the image position by position
    whatever the labels are called, so a label that stands four bytes from
    where its name says would pass `verify` and reach the comparison with a
    name that is not true of its bytes. As for ``jtbl_<address>_game``
    (`table_renames`), a label that states another address than the one it is
    linked at, or that lies outside the placed payload, fails closed.
    """
    result = []
    if not layout.assembled:
        return result
    for name, value, _, info, _, section in obj.symbols:
        match = DATA_LABEL.fullmatch(name)
        if (match is None or info & 15 == 3 or not 0 < section < len(obj.names)
                or not DATA_SECTION.fullmatch(obj.names[section])):
            continue
        linked = layout.address(obj.names[section], value)
        if linked is None or linked != int(match[1], 16):
            raise AnnotationError('data label is not linked at the address it states: ' + name)
        result.append(name)
    return result


def code_target(obj: Elf, name: str, text: int, destination: int) -> tuple | None:
    """The candidate's own symbol that already carries a code word's new name, if any.

    Either an undefined reference to that name, or a definition at the very
    offset the word addresses. Any other symbol of that name would give the
    name two meanings in one object.
    """
    matches = [s for s in obj.symbols if s[0] == name]
    if not matches:
        return None
    own = matches[0][5] == text and matches[0][1] == destination and matches[0][3] & 15 != 3
    if len(matches) != 1 or not (undefined(matches[0]) or own):
        raise AnnotationError('code pointer name collision: ' + name)
    return matches[0]


def code_words(obj: Elf, layout: Layout) -> dict[tuple[int, int], tuple[str, int]]:
    """Assembled table entries to respell: placed data word -> (name, offset in ``.text``).

    ``.word .Lentry`` in an assembly file is a relocation against the ``.text``
    section with the label's offset as its in-place addend. The reference
    names a word that holds an address inside the GAME code by that address,
    ``func_<address>`` with a zero addend
    (objdiff_data_targets.named_game_code_words). The copy spells the word the
    same way from the candidate's own destination: the linked address of that
    offset, which is the linked base of the registered function it lies in
    plus the offset into it. A destination outside the linked code fails
    closed. `verify` then requires the linked image to hold exactly the
    address in the name, so an entry that addresses another label than the
    ROM's gets a name the image contradicts and the copy is refused.
    """
    result = {}
    if not layout.assembled or '.text' not in obj.names:
        return result
    text = obj.names.index('.text')
    for (section, offset), (kind, index) in obj.relocations.items():
        target = obj.symbols[index]
        if (kind != 2 or target[3] & 15 != 3 or target[5] != text or obj.names[section] == '.text'
                or layout.piece(obj.names[section], offset) is None):
            continue
        destination = code_pointer(obj, section, offset, text, layout.code_bias)
        linked = layout.address('.text', destination)
        if linked is None:
            raise AnnotationError('table entry outside the linked code')
        name = f'func_{linked:08X}'
        code_target(obj, name, text, destination)
        result[(section, offset)] = (name, destination)
    return result


def additions(obj: Elf, symbols: list[Symbol], labels: list[tuple], layout: Layout) -> list[tuple]:
    promoted = {entry[0] for entry in promotions(obj, symbols).values()}
    named = [(s.name, s.offset, s.size, 0x11, 0, obj.names.index(s.section))
             for s in symbols if s.name not in promoted]
    known = {s[0] for s in obj.symbols} | {entry[0] for entry in named}
    wanted = set(extern_pointer_words(obj, layout).values()) | {name for name, _ in code_words(obj, layout).values()}
    externs = [(name, 0, 0, 0x10, 0, 0) for name in sorted(wanted - known)]
    return named + [label for label in labels if label not in obj.symbols] + externs


def promote(candidate: bytes, obj: Elf, promoted: dict[int, tuple]) -> bytes:
    data = bytearray(candidate)
    table = obj.headers[obj.symtab][4]
    for index, (_, value, size, info, other, section) in promoted.items():
        name_offset = struct.unpack_from('>I', data, table + index * 16)[0]
        struct.pack_into('>IIIBBH', data, table + index * 16, name_offset, value, size, info, other, section)
    return bytes(data)


def rename(candidate: bytes, names: dict[int, str]) -> bytes:
    """Give symbols new names. The new strings are appended; no existing string changes."""
    if not names:
        return candidate
    obj = Elf(candidate)
    strings, output = bytearray(obj.payload(obj.strtab)), bytearray(candidate)
    table = obj.headers[obj.symtab][4]
    for index, name in sorted(names.items()):
        struct.pack_into('>I', output, table + index * 16, len(strings))
        strings.extend(name.encode('ascii') + b'\0')
    output.extend(bytes((-len(output)) % max(1, obj.headers[obj.strtab][8])))
    start = len(output)
    output.extend(strings)
    struct.pack_into('>II', output, obj.header[6] + obj.strtab * 40 + 16, start, len(strings))
    return bytes(output)


def distinct(*groups) -> bool:
    """No word is in two of the sets of words the copy treats specially."""
    return sum(len(group) for group in groups) == len(set().union(*groups))


def canonicalize(candidate: bytes, layout: Layout) -> tuple[bytes, dict]:
    """Pure bytes-to-bytes comparison copy. No filesystem, subprocess or network I/O."""
    obj = Elf(candidate)
    symbols = discover(candidate, layout)
    labels = destination_labels(obj, symbols, layout)
    added = additions(obj, symbols, labels, layout)
    promoted = promotions(obj, symbols)
    resized = resizes(obj, symbols, layout)
    sized = label_extents(obj, symbols, layout)
    externs = extern_pointer_words(obj, layout)
    code = code_words(obj, layout)
    renamed = table_renames(obj, layout, {entry[0] for entry in added})
    stated_addresses(obj, layout)
    if not added and not promoted and not resized and not externs and not sized and not code and not renamed:
        return candidate, {'symbols': [], 'destination_labels': []}
    labeled = rename(add_labels(promote(candidate, obj, {**promoted, **resized, **sized}), added), renamed)
    after = Elf(labeled)
    data = bytearray(labeled)
    words = {(obj.names.index(s.section), at) for s in symbols if s.kind == 'jump_table'
             for at in range(s.offset, s.offset + s.entries * 4, 4)}
    text = code_section(obj, layout)
    pointers = pointer_words(obj, symbols)
    if not distinct(words, pointers, externs, code):
        raise AnnotationError('a word has two respellings')
    index_of = {label[1]: after.symbols.index(label) for label in labels}
    for header in after.headers:
        if header[1] != 9:
            continue
        for at in range(header[4], header[4] + header[5], 8):
            offset, _ = struct.unpack_from('>II', labeled, at)
            key = (header[7], offset)
            if key in words:
                index = index_of[code_pointer(after, key[0], offset, text, layout.code_bias)]
            elif key in pointers:
                index = after.symbols.index(pointers[key])
            elif key in externs:
                index = next(i for i, symbol in enumerate(after.symbols) if symbol[0] == externs[key])
            elif key in code:
                index = next(i for i, symbol in enumerate(after.symbols) if symbol[0] == code[key][0])
            else:
                continue
            struct.pack_into('>I', data, after.headers[key[0]][4] + offset, 0)
            struct.pack_into('>I', data, at + 4, index << 8 | 2)
    result = bytes(data)
    return result, {'method': 'candidate-relocations-and-linked-placement',
                    'symbols': [asdict(s) for s in symbols],
                    'destination_labels': [label[0] for label in labels],
                    'defined_externs': sorted(entry[0] for entry in promoted.values()),
                    'padded_symbols': sorted(entry[0] for entry in resized.values()),
                    'sized_labels': sorted(renamed.get(index, entry[0]) for index, entry in sized.items()),
                    'renamed_tables': {obj.symbols[index][0]: name for index, name in sorted(renamed.items())},
                    'canonical_code_words': len(code),
                    'linked_pieces': {name: [list(piece) for piece in items]
                                      for name, items in layout.pieces.items() if name != '.text'},
                    'canonical_table_words': len(words),
                    'canonical_pointer_words': len(pointers) + len(externs),
                    'input_sha256': hashlib.sha256(candidate).hexdigest(),
                    'output_sha256': hashlib.sha256(result).hexdigest()}


def verify(before: bytes, after: bytes, layout: Layout, image: bytes, image_base: int) -> dict:
    """Independently audit the comparison copy.

    Re-derives the permitted symbol additions and table words from the
    original candidate, requires every other byte, header, symbol and
    relocation to be unchanged, requires each rewritten R_MIPS_32 entry to
    keep its section, location and effective destination, and requires every
    placed piece of the copy, resolved at its linked address, to equal the
    verified linked GAME data image.

    Three kinds of word against another object are resolved for the image
    comparison to the address their name states, never to the image's own
    word: a respelled ``D_<address>``; a kept ``D_<address> + offset`` inside
    a declared extent (the declared address plus the addend); and, in an
    assembled object only, ``func_<address>``, both the respelled table
    entries and the object's own pointers to other units' routines (the
    address in the name plus the addend). The copy cannot carry one of these
    unless the linked, ROM-checked image holds that address in that word; this
    is the check that keeps a pointer to the wrong place from being compared
    as if it were the right one.

    Every other word against an undefined symbol takes the image's own word,
    so this function proves nothing about where it points. That includes a
    ``D_<address>`` extern with a zero addend (or an addend
    `extern_offset_words` does not read as an offset), a ``func_<address>``
    word of a compiled object, and an extern with any other name. It is safe
    only because the copy leaves such a word exactly as the object has it:
    its relocation and its in-place addend must be unchanged here, so objdiff
    compares the object's own symbol and addend with the reference's, and a
    wrong one shows as a difference in the comparison itself.
    """
    left, right = Elf(before), Elf(after)
    symbols = discover(before, layout)
    labels = destination_labels(left, symbols, layout)
    added = additions(left, symbols, labels, layout)
    promoted = {**promotions(left, symbols), **resizes(left, symbols, layout),
                **label_extents(left, symbols, layout)}
    renamed = table_renames(left, layout, {entry[0] for entry in added})
    # The copy keeps every `D_<address>` label of an assembled object by name;
    # the structure check below then holds the copy to the same names and places.
    stated_addresses(left, layout)
    expected = [promoted.get(index, symbol) for index, symbol in enumerate(left.symbols)]
    expected = [(renamed.get(index, symbol[0]), *symbol[1:]) for index, symbol in enumerate(expected)]
    if (left.header != right.header or left.names != right.names
            or right.symbols != expected + added
            or right.payload(right.strtab) != left.payload(left.strtab) +
                b''.join(name.encode('ascii') + b'\0'
                         for name in [s[0] for s in added] + [name for _, name in sorted(renamed.items())])
            or set(left.relocations) != set(right.relocations)):
        raise AnnotationError('comparison copy changed object structure or symbols')
    words = {(left.names.index(s.section), at) for s in symbols if s.kind == 'jump_table'
             for at in range(s.offset, s.offset + s.entries * 4, 4)}
    text = code_section(left, layout)
    pointers = pointer_words(left, symbols)
    externs = extern_pointer_words(left, layout)
    # Words left as `D_<address> + offset`: not in any set of respelled words,
    # so the loop below requires their relocation unchanged and the section
    # comparison their addend unchanged; the image comparison then requires
    # the declared address plus that addend.
    kept = declared_pointer_words(left, layout)
    code = code_words(left, layout)
    if not distinct(words, pointers, externs, kept, code):
        raise AnnotationError('a word has two respellings')
    payloads = {i: bytearray(left.payload(i)) for i in range(len(left.headers))}
    for key, (kind, index) in left.relocations.items():
        new_kind, new_index = right.relocations[key]
        if key not in words and key not in pointers and key not in externs and key not in code:
            if (kind, index) != (new_kind, new_index):
                raise AnnotationError('unrelated relocation changed')
            continue
        section, offset = key
        old_target, new_target = left.symbols[index], right.symbols[new_index]
        if key in code:
            # `.text + offset` of an assembled table: the copy may only name the
            # linked address of that same offset, as an undefined name or as
            # the candidate's own symbol at that offset, with a zero addend.
            # The linked-image comparison below then resolves the name by the
            # address it states, so the image must hold exactly that address.
            name, destination = code[key]
            own = new_target[5] == text and new_target[1] == destination and new_target[3] & 15 != 3
            if (kind != 2 or new_kind != 2 or new_target[0] != name or right.word(section, offset) != 0
                    or not (undefined(new_target) or own)):
                raise AnnotationError('code pointer changed')
            struct.pack_into('>I', payloads[section], offset, 0)
            continue
        if key in externs:
            # Same address by name: D_<a> + n and D_<a + n>. The linked-image
            # comparison below resolves the new name by its address.
            linked = (layout.address(right.names[new_target[5]], new_target[1])
                      if 0 < new_target[5] < len(right.names) else int(new_target[0][2:], 16))
            if (kind != 2 or new_kind != 2 or new_target[0] != externs[key] or right.word(section, offset) != 0
                    or linked != int(old_target[0][2:], 16) + left.word(section, offset)):
                raise AnnotationError('extern data pointer changed')
            struct.pack_into('>I', payloads[section], offset, 0)
            continue
        permitted = new_target in labels if key in words else new_target == pointers[key]
        bias = layout.code_bias if key in words else 0
        if (kind != 2 or new_kind != 2 or old_target[5] != new_target[5] or not permitted
                or (key in words and old_target[5] != text) or right.word(section, offset) != 0
                or (old_target[1] + left.word(section, offset) - bias) & 0xFFFFFFFF != new_target[1]):
            raise AnnotationError('R_MIPS_32 destination changed')
        struct.pack_into('>I', payloads[section], offset, 0)
    words = words | set(pointers) | set(externs) | set(code)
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
    for name, pieces in layout.pieces.items():
        if name == '.text':
            continue
        if name not in right.names:
            raise AnnotationError('placed section missing from the candidate: ' + name)
        section = right.names.index(name)
        payload = right.payload(section)
        for start, size, address in pieces:
            at = address - image_base
            if not 0 <= at <= at + size <= len(image) or start + size > len(payload):
                raise AnnotationError('placement outside the linked GAME data image')
            resolved = bytearray(payload[start:start + size])
            for (owner, offset), (kind, index) in right.relocations.items():
                if owner != section or not start <= offset < start + size:
                    continue
                target = right.symbols[index]
                if kind != 2:
                    raise AnnotationError('unsupported data relocation in a placed section')
                if (section, offset) in code:
                    # This check is what keeps a wrong table entry from passing:
                    # the copy's `func_<address>` is accepted only if the linked,
                    # ROM-checked image holds that address in this word.
                    value = int(target[0][5:], 16)
                elif target[5] == 0 and (section, offset) in externs:
                    value = int(target[0][2:], 16)
                elif target[5] == 0 and (section, offset) in kept:
                    # `D_<address> + offset` inside the extent the symbol file
                    # declares: the image must hold that address, not merely
                    # whatever the link resolved.
                    value = kept[(section, offset)]
                elif target[5] == 0 and layout.assembled and EXTERN_CODE.fullmatch(target[0]):
                    # An assembled table's pointer to a routine of another unit,
                    # `.word func_<address>`: the image must hold that address
                    # too, so that every relocated entry of the table is proven.
                    value = (int(target[0][5:], 16) + right.word(section, offset)) & 0xFFFFFFFF
                elif target[5] == 0:
                    # Another object's symbol: unchanged from the linker input, and
                    # resolved by the integrated link that produced the image. This
                    # takes the image's word and so proves nothing about the word;
                    # the comparison itself shows the object's symbol and addend.
                    value = int.from_bytes(image[at + offset - start:at + offset - start + 4], 'big')
                else:
                    owner_name = right.names[target[5]] if target[5] < len(right.names) else ''
                    value = layout.address(owner_name, target[1] + right.word(section, offset))
                    if value is None:
                        raise AnnotationError('data relocation outside the linked pieces')
                struct.pack_into('>I', resolved, offset - start, value)
            if bytes(resolved) != image[at:at + size]:
                raise AnnotationError('comparison copy differs from the linked GAME data image: ' + name)
            linked.setdefault(name, []).append({'offset': start, 'address': address, 'bytes': size,
                                                'sha256': hashlib.sha256(bytes(resolved)).hexdigest()})
    return {'relocations_verified': len(left.relocations), 'canonical_words': len(words),
            'declared_extent_words': len(kept), 'code_words': len(code),
            'effective_destinations_identical': True, 'other_sections_identical': True,
            'existing_symbols_identical': True, 'linked_image_sections': linked}
