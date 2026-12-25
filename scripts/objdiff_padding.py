"""Count the zero end padding that a unit's own compiled object produces.

IDO's assembler aligns `.data` and `.rodata` to 16 bytes and pads each
section's size to 16. Where a reviewed placement puts a unit's section in the
GAME data image and the ROM holds zeros from the end of the placed data to the
end of that section, those zeros are what the rebuilt object emits there. The
report may count them, but only on proof taken from the object and the ROM at
every run. Nothing here reads a list of addresses.

An open (unassigned) GAME data range counts only if all of this holds:

- it starts where a placed piece of a C unit ends, and that piece is linked from
  the unit's object and verified against the ROM;
- the unit's source, compiled again with the build's own command, gives the
  linked object, debug information apart, once the build's later steps (split,
  trim, weak definitions) run on it, and holds the placed bytes at the piece's offset;
- from the end of the placed bytes to the end of that compiled section there
  are only zero bytes, and the range is exactly that tail: not shorter, not longer;
- the section is 16-byte aligned, its size is a multiple of 16, the tail is
  shorter than 16 bytes and the section stands on a 16-byte address in the ROM;
- the tail holds nothing the source declares: the same source with as many
  extra words as the tail has room for compiles to a section of the same size,
  with the same bytes before the tail and the extra words filling all of it. A
  trailing `0.0f`, an empty string or a zero table entry would push them out;
- the range ends at the next placement or at the image end, and the ROM bytes
  are zero;
- no symbol of the object lies in the tail or reaches into it, no relocation
  sits in it, and no relocation of the object points into it;
- no code reference, declared symbol or data word of the ROM images holds an
  address inside the range. If any of these inputs is missing or an operand
  cannot be read, nothing is counted.

Every other zero range stays open: zeros beyond the object's section, a tail
that differs from the range, a seam between the pieces of a split unit, zeros
written by a maintained assembly file, and units that still hold GLOBAL_ASM.
The bytes after a data-only file (`src/done/game/data`) need the same proof and
have a label and a total of their own, because the original object is unknown
(maintainer ruling of 2026-12-24). Two more kinds that the unit's own object does
not end with are proved in another way (objdiff_padding_runs) and also counted
under labels of their own (maintainer ruling of 2026-12-25). The bytes after an
SDK archive member are measured but not counted: this tool has no source compile
to probe.

A range that passes keeps its own report unit. Its candidate is a small object
holding the tail bytes read from the compiled object, so objdiff measures it
natively against the independent ROM reference. The placements, the linked
image and the totals of the data audit are unchanged.
"""
from __future__ import annotations

from concurrent.futures import ThreadPoolExecutor
import hashlib
from pathlib import Path
import re
import struct
import subprocess
import time

from candidate_tables import Object32
from elf_sections import sections

ALIGNMENT = 16
OVERLAYS = ('main', 'game', 'debugger')
CATEGORY = 'object_padding'
CATEGORY_NAME = 'Object padding'
DATA_FILE_CATEGORY = 'data_file_padding'
DATA_FILE_CATEGORY_NAME = 'Padding after data-only files'
POOL_CATEGORY = 'literal_padding'
POOL_CATEGORY_NAME = 'Padding behind literals'
ASSEMBLY_CATEGORY = 'assembly_padding'
ASSEMBLY_CATEGORY_NAME = 'Alignment in maintained assembly'
CATEGORIES = ((CATEGORY, CATEGORY_NAME), (DATA_FILE_CATEGORY, DATA_FILE_CATEGORY_NAME),
              (POOL_CATEGORY, POOL_CATEGORY_NAME), (ASSEMBLY_CATEGORY, ASSEMBLY_CATEGORY_NAME))
# The groups objdiff_padding_runs proves, and where the summary keeps each label's total.
GROUP_CATEGORIES = {'literal_pool_end': POOL_CATEGORY, 'maintained_assembly': ASSEMBLY_CATEGORY}
TOTALS = {DATA_FILE_CATEGORY: 'after_data_only_files', POOL_CATEGORY: 'behind_literals',
          ASSEMBLY_CATEGORY: 'in_maintained_assembly'}
DATA_ONLY_DIRECTORY = 'src/done/game/data/'
SPLIT_PIECE = re.compile(r'\.rodata\.\w+?_([0-9a-f]+)')
LOW_REFERENCE = re.compile(r'%lo\(([A-Za-z_.$][\w.$]*)(?: ([+-]) 0x([0-9A-Fa-f]+))?\)')
ADDRESS_NAME = re.compile(r'(?:D|jtbl|func|L|B)_([0-9A-F]{1,8})(?:_\w+)?')
TARGET_OBJECT = re.compile(r'"([^"]+)\.o"')
ROM_ROW = re.compile(r'/\* [0-9A-F]+ ([0-9A-F]{8}) ([0-9A-F]{8}) \*/')
DECLARED = re.compile(r'^\s*([A-Za-z_.$][\w.$]*)\s*=\s*(0x[0-9A-Fa-f]+)\s*;', re.M)


class Refused(ValueError):
    """The range does not qualify; the message is the recorded reason."""


def category(proof: dict) -> str:
    """The report label of a proved range; every kind but a unit's own end padding has its own."""
    if 'group' in proof:
        if proof['group'] not in GROUP_CATEGORIES:
            raise ValueError(f'unknown padding group {proof["group"]!r}')
        return GROUP_CATEGORIES[proof['group']]
    return (DATA_FILE_CATEGORY if (proof.get('owner_source') or '').startswith(DATA_ONLY_DIRECTORY)
            else CATEGORY)


def signed16(value: int) -> int:
    value &= 0xFFFF
    return value - 0x10000 if value & 0x8000 else value


def section_index(data: bytes, name: str) -> tuple[int, tuple[int, ...], bytes]:
    parsed = sections(data, 1)
    if name not in parsed:
        raise Refused(f'the object has no {name} section')
    header, payload = parsed[name]
    return list(parsed).index(name) + 1, header, payload


def pointed_offsets(obj: Object32, index: int) -> list[int]:
    """Offsets inside section `index` that the object's own relocations address.

    REL addends live in the relocated words. A HI16 pairs with the LO16 rows
    that follow it for the same symbol. Any relocation type against the
    section that this cannot resolve is refused, never skipped. An offset may
    be negative: `table[index - 8]` puts the bias in the address.
    """
    result = []
    high: dict[tuple, int] = {}
    waiting: set[tuple] = set()
    for (section, location), (kind, symbol) in obj.relocations.items():
        if symbol[3] != index:
            continue
        word = obj.word(section, location & ~3)
        key = (section, symbol)
        if kind == 2:  # R_MIPS_32
            addend = word
        elif kind == 4:  # R_MIPS_26
            addend = (word & 0x03FFFFFF) << 2
        elif kind == 5:  # R_MIPS_HI16
            high[key] = (word & 0xFFFF) << 16
            waiting.add(key)
            continue
        elif kind == 6:  # R_MIPS_LO16
            if key not in high:
                raise Refused('a LO16 relocation against the section has no HI16')
            waiting.discard(key)
            addend = high[key] + signed16(word)
        else:
            raise Refused(f'unsupported relocation type {kind} against the section')
        target = (symbol[1] + addend) & 0xFFFFFFFF
        result.append(target - (1 << 32) if target & 0x80000000 else target)
    if waiting:
        raise Refused('a HI16 relocation against the section has no LO16')
    return result


def section_tail(data: bytes, name: str, offset: int, size: int) -> bytes:
    """Return the zero padding after `size` placed bytes at `offset` of a compiled section.

    `data` is the object as the compiler wrote it. The tail is returned only
    when it can be nothing but the assembler's end padding.
    """
    try:
        obj = Object32(data)
        index, header, payload = section_index(data, name)
    except Refused:
        raise
    except ValueError as error:
        raise Refused(f'unreadable object: {error}') from error
    if header[1] != 1 or not header[2] & 2:
        raise Refused('the section is not allocated program data')
    if header[8] != ALIGNMENT or header[5] % ALIGNMENT or header[5] != len(payload):
        raise Refused('the section is not aligned and padded to 16 bytes')
    end = offset + size
    if offset < 0 or size <= 0 or offset % 4 or size % 4 or end > len(payload):
        raise Refused('the placed piece lies outside the compiled section')
    tail = payload[end:]
    if not tail:
        raise Refused('the compiled section has no bytes after the placed data')
    if len(tail) >= ALIGNMENT:
        raise Refused('more than alignment padding follows the placed data in the section')
    if any(tail):
        raise Refused('the compiled section holds nonzero bytes after the placed data')
    for symbol in obj.non_section_symbols:
        if symbol[3] == index and (symbol[1] >= end or symbol[1] + symbol[2] > end):
            raise Refused(f'symbol {symbol[0]} lies in the padding or reaches into it')
    if any(section == index and location >= end for section, location in obj.relocations):
        raise Refused('a relocation sits in the padding')
    try:
        pointed = pointed_offsets(obj, index)
    except Refused:
        raise
    except ValueError as error:
        raise Refused(f'unreadable relocation: {error}') from error
    if any(target >= end for target in pointed):
        raise Refused('a relocation of the object points into the padding')
    return tail


def same_placed_piece(compiled: bytes, name: str, offset: int, size: int,
                      linked: bytes, linked_name: str) -> None:
    """Require the compiled section to hold, at `offset`, exactly the piece the link took."""
    try:
        index, _, payload = section_index(compiled, name)
        linked_index, linked_header, linked_payload = section_index(linked, linked_name)
        relocated = {location - offset for section, location in Object32(compiled).relocations
                     if section == index and offset <= location < offset + size}
        linked_relocated = {location for section, location in Object32(linked).relocations
                            if section == linked_index}
    except Refused:
        raise
    except ValueError as error:
        raise Refused(f'unreadable object: {error}') from error
    # A trimmed or split section ends with the piece; an untouched one keeps its padding.
    if (len(linked_payload) != linked_header[5] or not size <= len(linked_payload) < size + ALIGNMENT
            or any(linked_payload[size:])):
        raise Refused('the linked section is not the placed piece with at most zero padding')
    if payload[offset:offset + size] != linked_payload[:size] or relocated != linked_relocated:
        raise Refused('the compiled section differs from the linked piece')


def prove_range(*, piece_start: int, piece_size: int, start: int, end: int, limit: int,
                tail: bytes, rom: bytes, referenced: set[int]) -> None:
    """Check one open range against the tail of the object placed before it.

    `limit` is the start of the next placement, or the image end.
    """
    if start != piece_start + piece_size:
        raise Refused('the range does not start at the end of the placed piece')
    if end - start != len(tail):
        raise Refused(f'the range is {end - start} bytes; the object pads {len(tail)}')
    if not 0 < len(tail) < ALIGNMENT:
        raise Refused('the range is not shorter than the alignment')
    if len(rom) != len(tail) or any(rom):
        raise Refused('the ROM bytes of the range are not all zero')
    if any(tail):
        raise Refused('the object bytes of the range are not all zero')
    if end % ALIGNMENT:
        raise Refused('the padded section would not end on a 16-byte address')
    if end != limit:
        raise Refused('the range does not end at the next placement or the image end')
    hits = sorted(address for address in range(start, end) if address in referenced)
    if hits:
        raise Refused(f'address 0x{hits[0]:08X} inside the range is referenced')


def padding_object(name: str, payload: bytes, labels: list[tuple[str, int, int]]) -> bytes:
    """A relocatable ELF32 big-endian MIPS object: one section of the given bytes under the given labels.

    objdiff measures data through symbols, so the bytes carry the names of the
    addresses they link at, as the anonymous data of a unit's comparison copy does.
    """
    names = b'\0' + name.encode() + b'\0.symtab\0.strtab\0.shstrtab\0'
    at = {text: names.index(b'\0' + text.encode() + b'\0') + 1
          for text in (name, '.symtab', '.strtab', '.shstrtab')}
    strings, symbols = b'\0', bytes(16) + struct.pack('>IIIBBH', 0, 0, 0, 3, 0, 1)
    for label, offset, size in labels:
        symbols += struct.pack('>IIIBBH', len(strings), offset, size, 0x11, 0, 1)
        strings += label.encode() + b'\0'
    body = bytearray(52)
    offsets = []
    for part in (payload, symbols, strings, names):
        body += b'\0' * (-len(body) % 4)
        offsets.append(len(body))
        body += part
    body += b'\0' * (-len(body) % 4)
    flags = 3 if name in ('.data', '.sdata') else 2
    table = [(0,) * 10,
             (at[name], 1, flags, 0, offsets[0], len(payload), 0, 0, 1, 0),
             (at['.symtab'], 2, 0, 0, offsets[1], len(symbols), 3, 2, 4, 16),
             (at['.strtab'], 3, 0, 0, offsets[2], len(strings), 0, 0, 1, 0),
             (at['.shstrtab'], 3, 0, 0, offsets[3], len(names), 0, 0, 1, 0)]
    struct.pack_into('>16sHHIIIIIHHHHHH', body, 0, b'\x7fELF\x01\x02\x01', 1, 8, 1, 0, 0,
                     len(body), 0x20001000, 52, 0, 0, 40, len(table), 4)
    return bytes(body) + b''.join(struct.pack('>10I', *row) for row in table)


def address_name(address: int) -> str:
    return f'D_{address:08X}'


def reference_labels(target: bytes, section: str, address: int, size: int) -> list[tuple[str, int, int]]:
    """The labels of the range in the independent reference: address names that cover it without a gap.

    Usually that is one. Where code indexes the table behind the range with a
    bias, the reference has a second label at `table - bias`. The caller has
    then already proved that nothing refers to an address in the range, with
    `code_references` counting such an operand for the table.
    """
    try:
        index, header, _ = section_index(target, section)
        held = sorted((symbol[1], symbol[2], symbol[0])
                      for symbol in Object32(target).non_section_symbols if symbol[3] == index)
    except Refused:
        raise
    except ValueError as error:
        raise Refused(f'unreadable reference object: {error}') from error
    end = 0
    for offset, extent, name in held:
        if offset != end or not extent or name != address_name(address + offset):
            break
        end += extent
    else:
        if held and header[5] == size == end:
            return [(name, offset, extent) for offset, extent, name in held]
    raise Refused('the reference does not hold the range as address-named symbols')


def declared_addresses(text: str) -> dict[str, int]:
    """Names and addresses of a splat symbol file."""
    return {name: int(value, 16) for name, value in DECLARED.findall(text)}


def code_references(assembly: str, names: dict[str, int]) -> set[int]:
    """Addresses the `%lo` operands of a disassembly form, by number or declared name.

    `NAME - 0x4` counts as a reference to NAME. The disassembly writes it only
    where config/relocs records that the code indexes the table NAME with a
    bias, as in `NAME[index - 1]`. The compiled function carries the same
    relocation, or it would not match its reference.
    """
    result = set()
    operands = LOW_REFERENCE.findall(assembly)
    if len(operands) != assembly.count('%lo('):
        raise Refused('a %lo operand of the disassembly has an unknown form')
    for name, sign, offset in operands:
        numbered = ADDRESS_NAME.fullmatch(name)
        if not numbered and name not in names:
            raise Refused(f'the address of {name} in the disassembly is unknown')
        base = int(numbered[1], 16) if numbered else names[name]
        delta = int(offset, 16) if offset else 0
        result.add(base if sign == '-' else (base + delta) & 0xFFFFFFFF)
    return result


def data_words(image: bytes) -> set[int]:
    """Every aligned word of a loaded data image; one of them may be a pointer."""
    return {int.from_bytes(image[offset:offset + 4], 'big') for offset in range(0, len(image) - 3, 4)}


def disassembly_files(directory: Path) -> list[Path]:
    """The disassembly of every object the verified reference link of one overlay took."""
    script = directory / 'targets.ld'
    if not script.is_file():
        raise Refused(f'no reference link script in {directory.name}')
    files = sorted({directory / (Path(name).name + '.s') for name in TARGET_OBJECT.findall(script.read_text())})
    missing = [path.name for path in files if not path.is_file()]
    if not files or missing:
        raise Refused(f'the {directory.name} disassembly is missing ' + (missing[0] if missing else 'entirely'))
    return files


def entry_references(code: bytes) -> set[int]:
    """Addresses a short run of raw instructions forms from `lui` and a signed or `ori` low half."""
    result, high = set(), {}
    for word, in struct.iter_unpack('>I', code):
        operation, source, target = word >> 26, word >> 21 & 31, word >> 16 & 31
        if operation == 15:  # lui
            high[target] = (word & 0xFFFF) << 16
        elif source in high and (operation in (8, 9, 13) or operation >= 32):
            low = word & 0xFFFF if operation == 13 else signed16(word)
            result.add((high[source] + low) & 0xFFFFFFFF)
    return result


def uncovered_code(overlay: str, texts: list[str], code: bytes, base: int) -> bytes:
    """Require the disassembly to show every ROM code word; return what precedes its first row.

    An emptied or shortened file would otherwise lose its references unnoticed.
    Only the entry code in front of the first disassembled unit may be absent.
    """
    rows = {int(address, 16): word for text in texts for address, word in ROM_ROW.findall(text)}
    inside = [address for address in rows if base <= address < base + len(code)]
    if not inside:
        raise Refused(f'the reference scan read nothing from {overlay}')
    first = min(inside)
    for offset in range(first - base, len(code), 4):
        if rows.get(base + offset) != code[offset:offset + 4].hex().upper():
            raise Refused(f'the {overlay} disassembly does not show the ROM word at 0x{base + offset:08X}')
    return code[:first - base]


def scan_references(symbols: dict[str, str], assemblies: dict[str, list[Path]],
                    images: dict[str, bytes], codes: dict[str, tuple[bytes, int]]) -> tuple[set[int], dict]:
    """Every address the ROM's code and data may refer to, and a list of what was read.

    Refuses when an input is missing or empty: an address nobody looked for is
    not an unreferenced address.
    """
    import data_owners
    if (set(assemblies) != set(OVERLAYS) or set(images) != set(OVERLAYS) or not symbols
            or set(codes) != set(OVERLAYS)):
        raise Refused('the reference scan needs the symbols, disassembly, code and data image of every overlay')
    names: dict[str, int] = {}
    for file, text in symbols.items():
        declared = declared_addresses(text)
        if not declared:
            raise Refused(f'no declared symbol in {file}')
        names.update(declared)
    result = set(names.values())
    scanned = {'symbol_files': {file: len(declared_addresses(text)) for file, text in symbols.items()},
               'disassembly_files': {}, 'code_references': {}, 'data_image_words': {}}
    for overlay in OVERLAYS:
        found: set[int] = set()
        texts = [path.read_text() for path in assemblies[overlay]]
        found |= entry_references(uncovered_code(overlay, texts, *codes[overlay]))
        for text in texts:
            found |= code_references(text, names)
            found.update(data_owners.raw_base_references(text.splitlines()))
        words = data_words(images[overlay])
        if not found or not words:
            raise Refused(f'the reference scan read nothing from {overlay}')
        result |= found | words
        scanned['disassembly_files'][overlay] = len(assemblies[overlay])
        scanned['code_references'][overlay] = len(found)
        scanned['data_image_words'][overlay] = len(images[overlay]) // 4
    return result, scanned


def referenced_addresses(root: Path, targets: Path) -> tuple[set[int], dict]:
    """Read this run's own reference inputs for `scan_references`."""
    import data_boundaries
    import main_private_data
    import rom_span
    try:
        symbols = {name: (root / 'config/symbols' / name).read_text() for name in ('us.txt', 'game-us.txt')}
        assemblies = {overlay: disassembly_files(targets / overlay) for overlay in OVERLAYS}
        debugger = rom_span.debugger_image(root)
        codes = {'main': rom_span.main_code(root)[:2], 'game': rom_span.game_code(root)[:2],
                 'debugger': (debugger[0], debugger[2])}
        images = {'main': data_boundaries.main_image(root, main_private_data.validated_rom(root))[0],
                  'game': rom_span.game_data(root)[0], 'debugger': debugger[1]}
    except OSError as error:
        raise Refused(f'a reference input is missing: {error.filename}') from error
    return scan_references(symbols, assemblies, images, codes)


def probe_words(section: bytes, count: int) -> list[int]:
    """Float constants the section does not hold, one per word of its tail."""
    held = {section[offset:offset + 4] for offset in range(0, len(section) - 3)}
    result = []
    mantissa = 0x12345
    while len(result) < count:
        mantissa += 0x1111
        word = 0x3E800000 | mantissa  # a normal float in [0.25, 0.5)
        if word.to_bytes(4, 'big') not in held:
            result.append(word)
    return result


def probe_source(text: str, words: dict[str, list[int]]) -> str:
    """The unit's source with extra data after everything it declares.

    `.rodata` gets float constants of one more function, because the compiler
    writes a unit's constants after its const objects; `.data` gets one array.
    """
    lines = [text, '']
    for name, values in sorted(words.items()):
        if name == '.rodata':
            body = ' '.join(f'if (selector == {index}) {{ return {float_literal(value)}; }}'
                            for index, value in enumerate(values[:-1]))
            lines.append(f'float conker_padding_probe(int selector) {{ {body} return {float_literal(values[-1])}; }}')
        elif name == '.data':
            lines.append('unsigned int conker_padding_probe_data[%d] = { %s };'
                         % (len(values), ', '.join(f'0x{value:08X}' for value in values)))
        else:
            raise Refused(f'no probe for a {name} section')
    return '\n'.join(lines) + '\n'


def float_literal(word: int) -> str:
    """A decimal constant that reads back as exactly this single-precision word."""
    value, = struct.unpack('>f', word.to_bytes(4, 'big'))
    return f'{value:.12e}f'


def tail_is_free(compiled: bytes, probed: bytes, name: str, end: int, words: list[int]) -> None:
    """Require the extra words to fill the whole tail and nothing else to move.

    The assembler pads a section after its last object. If the source declares
    anything in the tail, zero or not, the extra words cannot all stand there
    and the section grows or differs.
    """
    try:
        _, header, payload = section_index(compiled, name)
        _, probe_header, probe = section_index(probed, name)
    except Refused:
        raise
    except ValueError as error:
        raise Refused(f'unreadable object: {error}') from error
    if len(payload) - end != 4 * len(words) or not words:
        raise Refused('the probe does not have the size of the tail')
    tail = sorted(int.from_bytes(probe[offset:offset + 4], 'big') for offset in range(end, len(probe) - 3, 4))
    if (header[5] != probe_header[5] or header[8] != probe_header[8] or len(probe) != len(payload)
            or probe[:end] != payload[:end] or tail != sorted(words)):
        raise Refused('the source declares data in the tail, or more data does not fit there')


def same_linked_storage(left: bytes, right: bytes) -> bool:
    """Compare two objects in everything but `.mdebug`, which names files and is never linked."""
    def storage(data: bytes) -> tuple:
        obj = Object32(data)
        kept = {name: (header[1:4], header[5], header[8], payload)
                for name, (header, payload) in sections(data, 1).items()
                if name not in ('.mdebug', '.shstrtab')}
        return kept, obj.relocations, obj.non_section_symbols
    try:
        return storage(left) == storage(right)
    except ValueError:
        return False


def built_object(fresh: bytes, unit: str, *, layouts: dict, sizes: dict[str, int],
                 pins: dict, storage: dict) -> bytes:
    """Apply the steps the build runs on a compiled GAME object (Makefile, game-integrated)."""
    import game_defined_globals
    import split_game_rodata
    import trim_game_rodata
    try:
        if unit in layouts:
            fresh = split_game_rodata.split(fresh, unit)
        if unit + '.o' in sizes:
            fresh = trim_game_rodata.trim_rodata(fresh, sizes[unit + '.o']) or fresh
        if unit in storage or any(unit in units for _, _, units in pins.values()):
            fresh = game_defined_globals.weaken(fresh, unit, pins, storage) or fresh
    except (ValueError, KeyError, struct.error) as error:
        raise Refused(f'a build step refuses the fresh object: {error}') from error
    return fresh


def piece_in_object(unit: dict) -> tuple[str, int]:
    """The compiled section and offset a placed piece comes from."""
    section = unit['section']
    if not section.startswith('.rodata.'):
        return section, 0
    import split_game_rodata
    match = SPLIT_PIECE.fullmatch(section)
    layout = split_game_rodata.LAYOUTS.get(Path(unit.get('source', '')).stem)
    if match is None or layout is None:
        raise Refused('a split piece without a reviewed layout')
    offset = int(match[1], 16)
    if not any(item[0] == offset and item[1] == unit['size'] for item in layout[1]):
        raise Refused('the split piece is not a range of the reviewed layout')
    return '.rodata', offset


def c_source(unit: dict, root: Path) -> str:
    """The source text of a unit whose object is compiler output alone."""
    import compile_c
    source = unit.get('source') or ''
    if not source.endswith('.c') or 'sources' not in (unit.get('owner') or {}):
        raise Refused('the unit before is not compiled from a C source')
    if (root / source).with_suffix('.s').exists():
        raise Refused('the unit before is linked from a maintained assembly file')
    text = (root / source).read_text()
    if compile_c.GLOBAL_ASM_PRAGMA.search(text):
        raise Refused('the unit before still holds GLOBAL_ASM')
    return text


def candidate_ranges(units: list[dict], image_end: int) -> list[tuple[dict, dict, int]]:
    """Open GAME ranges that follow a placement, with the start of what follows them."""
    result = []
    for index, unit in enumerate(units):
        if unit.get('overlay') != 'game' or unit['kind'] != 'unassigned' or index == 0:
            continue
        before = units[index - 1]
        if before.get('overlay') != 'game' or before['kind'] != 'external_payload':
            continue
        following = units[index + 1] if index + 1 < len(units) else None
        limit = (following['start'] if following and following.get('overlay') == 'game'
                 else image_end)
        result.append((unit, before, limit))
    return result


def compile_unit(source: Path, text: str, target: Path, root: Path) -> bytes | None:
    """Compile one source with the command the build derives for that text."""
    import compile_c
    target.unlink(missing_ok=True)
    try:
        command = compile_c.compile_command('us', source, target.relative_to(root), source_text=text)
    except ValueError as error:
        raise Refused(f'no compile command: {error}') from error
    with target.with_suffix('.log').open('w') as log:
        result = subprocess.run(command, cwd=root, stdout=log, stderr=log)
    return target.read_bytes() if result.returncode == 0 and target.is_file() else None


def prove_tail(unit: dict, before: dict, limit: int, rom: bytes, *, output: Path, root: Path,
               directory: Path, steps: dict) -> tuple[bytes, dict]:
    """Run the object side of the proof for one range; return the tail and its record."""
    if unit['start'] != before['end']:
        raise Refused('the range does not start at the end of the placed piece')
    if not unit['size'] < ALIGNMENT:
        raise Refused('the range is not shorter than the alignment')
    if not before.get('base_path'):
        raise Refused('the piece before has no compiled object')
    linked = (output / before['base_path']).read_bytes()
    name, offset = piece_in_object(before)
    sdk = 'archive' in (before.get('owner') or {})
    proof = {'owner': before['key'], 'owner_source': before.get('source'),
             'owner_input_selector': before['input_selector'], 'section': name,
             'piece_offset': offset, 'piece_size': before['size'], 'bytes': unit['size']}
    if sdk:
        fresh, path = linked, output / before['base_path']
    else:
        text = c_source(before, root)
        if not (before.get('complete') and before.get('data_completion_verified')):
            raise Refused('the piece before is not linked from its own verified object')
        source = Path(before['source'])
        path = directory / f'{source.stem}.{unit["key"]}.o'
        fresh = compile_unit(source, text, path, root)
        if fresh is None:
            raise Refused('the unit before does not compile alone')
        if not same_linked_storage(built_object(fresh, source.stem, **steps), linked):
            raise Refused('the fresh compile does not reproduce the linked object')
        same_placed_piece(fresh, name, offset, before['size'], linked, before['section'])
    tail = section_tail(fresh, name, offset, before['size'])
    prove_range(piece_start=before['start'], piece_size=before['size'], start=unit['start'],
                end=unit['end'], limit=limit, tail=tail, rom=rom, referenced=set())
    if not sdk:
        end = offset + before['size']
        words = probe_words(section_index(fresh, name)[2], len(tail) // 4)
        probe_file = path.with_suffix('.probe.c')
        probe_file.write_text(probe_source(text, {name: words}))
        probed = compile_unit(probe_file.relative_to(root), probe_file.read_text(),
                              path.with_suffix('.probe.o'), root)
        if probed is None:
            raise Refused('the source does not compile with the probe')
        tail_is_free(fresh, probed, name, end, words)
        proof['probe_sha256'] = hashlib.sha256(probed).hexdigest()
        proof['probe'] = path.with_suffix('.probe.o').relative_to(root).as_posix()
        proof['probe_words'] = words
    proof.update(object=path.relative_to(root).as_posix(),
                 object_sha256=hashlib.sha256(fresh).hexdigest(),
                 section_size=offset + before['size'] + len(tail))
    return tail, proof


def prepare(units: list[dict], config: list[dict], *, output: Path, root: Path) -> dict:
    """Give every qualifying open GAME range a candidate and record why the others stay open."""
    from build_jobs import job_count
    import game_defined_globals
    import rom_span
    import split_game_rodata
    import trim_game_rodata

    started = time.perf_counter()
    if not any(unit.get('overlay') == 'game' and unit.get('kind') == 'unassigned' for unit in units):
        return {}
    image, base, _ = rom_span.game_data(root)
    items = {unit['key']: item for unit, item in zip(units, config, strict=True)}
    directory = output / 'padding'
    directory.mkdir(parents=True, exist_ok=True)
    pins = game_defined_globals.manifest(root)
    steps = {'layouts': split_game_rodata.LAYOUTS, 'pins': pins,
             'sizes': trim_game_rodata.reviewed_sizes((root / 'config/game/us-rodata.ld').read_text()),
             'storage': game_defined_globals.static_storage(root, pins)}
    position = {id(unit): index for index, unit in enumerate(units)}
    ranges = [(unit, before, limit, image[unit['start'] - base:unit['end'] - base])
              for unit, before, limit in candidate_ranges(units, base + len(image))]
    ranges = [item for item in ranges if not any(item[3])]
    scanned: dict = {}
    try:
        referenced, scanned = referenced_addresses(root, output.parent / 'targets')
    except Refused as error:
        for unit, *_ in ranges:
            unit['padding_refusal'] = f'no complete reference scan: {error}'
        return {'refused': str(error)}

    def prove(item: tuple) -> tuple[bytes, dict, list] | Refused:
        unit, before, limit, rom = item
        try:
            tail, proof = prove_tail(unit, before, limit, rom, output=output, root=root,
                                     directory=directory, steps=steps)
            prove_range(piece_start=before['start'], piece_size=before['size'], start=unit['start'],
                        end=unit['end'], limit=limit, tail=tail, rom=rom, referenced=referenced)
            return tail, proof, reference_labels((output / unit['target_path']).read_bytes(), unit['section'],
                                                 unit['start'], unit['size'])
        except Refused as reason:
            return reason

    with ThreadPoolExecutor(max_workers=job_count()) as pool:
        results = list(pool.map(prove, ranges))
    other = prove_other_kinds(units, [(position[id(unit)], limit) for (unit, _, limit, _), result
                                      in zip(ranges, results, strict=True) if isinstance(result, Refused)],
                              image, base, output=output, root=root, directory=directory, steps=steps,
                              referenced=referenced)
    for (unit, before, _, _), result in zip(ranges, results, strict=True):
        if isinstance(result, Refused):
            proof = other[position[id(unit)]]
            if isinstance(proof, Refused):
                unit['padding_refusal'], unit['padding_unproved'] = str(result), str(proof)
                continue
            try:
                result = bytes(unit['size']), proof, reference_labels(
                    (output / unit['target_path']).read_bytes(), unit['section'], unit['start'], unit['size'])
            except Refused as reason:
                unit['padding_refusal'] = str(reason)
                continue
        tail, proof, labels = result
        if not before.get('source'):
            unit['padding_uncounted'] = {**proof, 'group': 'sdk_member'}
            continue
        candidate = padding_object(unit['section'], tail, labels)
        target = output / unit['key'] / 'base.o'
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_bytes(candidate)
        unit['base_path'] = target.relative_to(output).as_posix()
        unit['base_sha256'] = hashlib.sha256(candidate).hexdigest()
        unit['candidate_origin'] = 'object_padding'
        unit['padding_proof'] = proof
        source = proof['owner_source']
        unit['source_inputs'] = {source: hashlib.sha256((root / source).read_bytes()).hexdigest()}
        items[unit['key']]['base_path'] = unit['base_path']
    return {**scanned, 'seconds': round(time.perf_counter() - started, 1)}


def prove_other_kinds(units: list[dict], refused: list[tuple[int, int]], image: bytes, base: int, *,
                      output: Path, root: Path, directory: Path, steps: dict,
                      referenced: set[int]) -> dict[int, dict | Refused]:
    """Try the proofs of objdiff_padding_runs on the ranges the unit's own object does not end with."""
    if not refused:
        return {}
    import objdiff_padding_runs as runs
    from build_jobs import job_count
    try:
        ranges = runs.linked_ranges(root)
    except (OSError, ValueError):  # Without it no assembly piece passes.
        ranges = {}

    def attempt(item: tuple[int, int]) -> dict | Refused:
        index, limit = item
        try:
            return runs.prove(units, index, limit, image, base, output=output, root=root, directory=directory,
                              steps=steps, ranges=ranges, referenced=referenced)
        except Refused as reason:
            return reason
        except (OSError, ValueError) as error:
            return Refused(f'the proof failed: {error}')

    with ThreadPoolExecutor(max_workers=job_count()) as pool:
        return {index: result for (index, _), result in zip(refused, pool.map(attempt, refused), strict=True)}


def summary(units: list[dict], scanned: dict | None = None) -> dict:
    """Totals the report prints and records, so the padding is visible as such."""
    def total(selected: list[dict]) -> dict:
        return {'ranges': len(selected), 'bytes': sum(unit['size'] for unit in selected)}

    refused: dict[str, list[dict]] = {}
    for unit in units:
        if unit.get('padding_refusal'):
            reason = re.sub(r'0x[0-9A-F]{8}|\b\d+\b', 'N', unit['padding_refusal'])
            refused.setdefault(reason, []).append(unit)
    proved = [unit for unit in units if unit.get('padding_proof')]
    counted = [unit for unit in proved if category(unit['padding_proof']) == CATEGORY]
    return {**total(counted),
            **{key: total([unit for unit in proved if category(unit['padding_proof']) == label])
               for label, key in TOTALS.items()},
            'by_section': {name: total([unit for unit in counted if unit['padding_proof']['section'] == name])
                           for name in sorted({unit['padding_proof']['section'] for unit in counted})},
            'uncounted': {group: total([unit for unit in units
                                        if (unit.get('padding_uncounted') or {}).get('group') == group])
                          for group in ('sdk_member',)},
            'open_zero_ranges': {reason: total(selected) for reason, selected in sorted(refused.items())},
            'reference_scan': scanned or {}}


def recorded_bytes(recorded: dict) -> dict[str, int]:
    """The bytes a summary records under each report label."""
    return {CATEGORY: recorded.get('bytes', 0),
            **{label: recorded.get(key, {}).get('bytes', 0) for label, key in TOTALS.items()}}


def check_recorded(spec: dict, item: dict) -> None:
    """Refuse a candidate for an open range unless a padding proof stands behind it."""
    proof = spec.get('padding_proof')
    labels = [name for name in item.get('metadata', {}).get('progress_categories', [])
              if name in dict(CATEGORIES)]
    labelled = bool(labels)
    if not (item.get('base_path') or spec.get('base_path') or proof or labelled):
        return
    if spec.get('kind') != 'unassigned' or spec.get('overlay') != 'game' or not proof:
        raise ValueError('a candidate for an unowned range requires a padding proof')
    size = spec['end'] - spec['start']
    if (spec.get('candidate_origin') != 'object_padding' or not spec.get('base_path')
            or item.get('base_path') != spec['base_path'] or labels != [category(proof)]
            or item.get('metadata', {}).get('complete') or spec.get('complete')
            or spec.get('report_data_bytes') != size or proof.get('bytes') != size
            or not 0 < size < ALIGNMENT or not proof.get('owner_source') or not proof.get('probe')
            # Behind a literal our section goes on or ends elsewhere; every other tail ends it.
            or ('group' not in proof or proof['group'] == 'maintained_assembly')
            and (proof.get('piece_offset', 0) + proof.get('piece_size', 0) + size != proof.get('section_size')
                 or proof['section_size'] % ALIGNMENT)):
        raise ValueError('object padding must be proved, labelled and cannot be fully linked')


def verify_recorded(spec: dict, item: dict, root: Path, output: Path, placed: dict[int, dict]) -> None:
    """Re-check a recorded padding credit from the files on disk (report validation).

    `placed` maps the end of every placed GAME range of this report to its record.
    """
    check_recorded(spec, item)
    proof = spec['padding_proof']
    owner = placed.get(spec['start'], {})
    assembly = proof.get('group') == 'maintained_assembly'
    owned = owner.get('source') or ''
    if assembly:  # The placement names the C path of the unit; the file is the .s beside it.
        owned = Path(owned).with_suffix('.s').as_posix() if owned else ''
    if (owner.get('kind') != 'external_payload'
            or not (assembly or owner.get('complete') and owner.get('data_completion_verified'))
            or owned != proof['owner_source'] or owner.get('size') != proof['piece_size']
            or owner.get('input_selector') != proof['owner_input_selector']
            or not owner.get('section', '').startswith(proof['section']) or spec['end'] % ALIGNMENT):
        raise ValueError('object padding proof does not belong to the piece placed before the range')
    if spec['end'] not in {part['start'] for part in placed.values()} and spec['end'] < max(placed):
        raise ValueError('object padding does not end at the next placement or the image end')
    source = root / proof['owner_source']
    if (set(spec.get('source_inputs', {})) != {proof['owner_source']}
            or not assembly and source.with_suffix('.s').exists()
            or hashlib.sha256(source.read_bytes()).hexdigest() != spec['source_inputs'][proof['owner_source']]):
        raise ValueError('object padding proof names a changed source')
    size = spec['end'] - spec['start']
    labels = reference_labels((output / spec['target_path']).read_bytes(), spec['section'], spec['start'], size)
    candidate = (output / spec['base_path']).read_bytes()
    parsed = sections(candidate, 1)
    held = [(name, payload) for name, (header, payload) in parsed.items() if header[1] == 1 and header[2] & 2]
    if (hashlib.sha256(candidate).hexdigest() != spec.get('base_sha256')
            or held != [(spec['section'], bytes(size))]
            or candidate != padding_object(spec['section'], bytes(size), labels)):
        raise ValueError('object padding candidate differs from its recorded proof')
    compiled = (root / proof['object']).read_bytes()
    probed = (root / proof['probe']).read_bytes()
    if (hashlib.sha256(compiled).hexdigest() != proof['object_sha256']
            or hashlib.sha256(probed).hexdigest() != proof['probe_sha256']):
        raise ValueError('object padding proof names a changed object')
    import objdiff_padding_runs as runs
    try:
        if proof.get('group') == 'literal_pool_end':
            runs.same_pool_piece(owner, proof, compiled, probed, (output / owner['base_path']).read_bytes())
            return
        if assembly and runs.linked_piece(owner, runs.linked_ranges(root))['object_sha256'] != proof['object_sha256']:
            raise Refused('the recorded object is not the linked one')
        tail = section_tail(compiled, proof['section'], proof['piece_offset'], proof['piece_size'])
        tail_is_free(compiled, probed, proof['section'], proof['piece_offset'] + proof['piece_size'],
                     proof['probe_words'])
    except Refused as error:
        raise ValueError(f'object padding proof no longer holds: {error}') from error
    if tail != bytes(size):
        raise ValueError('object padding proof no longer holds')
