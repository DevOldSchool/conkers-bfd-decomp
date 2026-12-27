#!/usr/bin/env python3
"""Pin GAME globals that a unit defines itself to their reviewed addresses.

IDO emits an uninitialised file-scope definition (`s8 D_800E0BE0[23];`) as a
global symbol in the object's own .bss (`.globl` + `.lcomm`), and as1 shares
one `lui` between accesses only when the symbol is defined in the unit. Some
of these globals are defined by more than one unit, which the original link
tolerated. This build has no GAME .bss layout: every `D_<address>` label, and
every name in config/symbols/game-us.txt, is an absolute address. A reviewed manifest therefore names each such global, its
size and the units allowed to define it. The compile step weakens those
definitions, and a generated linker script assigns the reviewed address, which
replaces the weak definitions. See
docs/evidence/data-layout/game_unit_defined_globals.md.

A `static` object has no symbol: the code reaches it through the .bss section
symbol plus an offset. The manifest's `static_storage` list therefore reviews
the complete .bss of a unit that owns statics: its address and every byte of
it, as a global, a static or a recorded gap. IDO's -g3 symbol table names
every static of the unit, referenced or not; the listed ones must be exactly
those, by name, offset and size. Every reference must land inside a listed
object, and the generated linker script places the section itself.

Usage:
  game_defined_globals.py OBJECT                 check OBJECT, weaken its reviewed definitions and trim a
                                                 reviewed static section to its reviewed size, in place
  game_defined_globals.py --list                 print the object names the manifest allows to own storage
  game_defined_globals.py --linker-script PATH   write the address assignments and section placements
  game_defined_globals.py --verify OBJECT... [--references OBJECT...]
                                                 check every object; unreviewed GAME storage fails, and so
                                                 does an object of either list whose D_ labels or recorded
                                                 names (config/symbols/game-us.txt) name or reach (symbol
                                                 plus addend) another unit's static storage
"""

from __future__ import annotations

import argparse
from dataclasses import dataclass
import json
from pathlib import Path
import re
import struct
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))

from candidate_tables import Object32, TableEvidenceError
import create_bootstrap_symbols
import ido_mdebug

ROOT = Path(__file__).resolve().parent.parent
MANIFEST = "config/game/us-defined-globals.json"
# GAME's link takes the address of a name that states none from this file.
SYMBOLS = "config/symbols/game-us.txt"
# The startup-cleared GAME interval; see docs/evidence/matching/done_declaration_fixes.md.
STORAGE_START, STORAGE_END = 0x800B0DC0, 0x800E9D00
SYMBOL = re.compile(r"D_([0-9A-F]{8})")
UNIT = re.compile(r"[A-Za-z0-9_]+")
IDENTIFIER = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
# SHN_MIPS_ACOMMON, SHN_MIPS_SCOMMON and SHN_COMMON: storage the linker allocates.
COMMON_SECTIONS = (0xFF00, 0xFF03, 0xFFF2)
BSS_ALIGNMENT = 16  # as1 aligns every .bss section to 16 bytes and pads its size to 16.


@dataclass(frozen=True)
class Storage:
    """The reviewed .bss section of one unit that owns static objects."""
    address: int
    size: int  # Up to the end of the last object, without as1's tail padding.
    globals: tuple[str, ...]
    statics: tuple[tuple[str, int, int], ...]  # (name, address, size)
    gaps: tuple[tuple[int, int], ...]  # (address, size)


def recorded_evidence(root: Path, value: dict, owner: str) -> None:
    evidence = value.get("evidence_reference", "")
    if (not isinstance(evidence, str) or not evidence.startswith("docs/evidence/")
            or ".." in Path(evidence).parts or not (root / evidence).is_file()):
        raise ValueError(f"{owner} requires recorded evidence")


def load(root: Path) -> dict:
    """Read the manifest file; a missing one admits no unit-defined storage."""
    path = root / MANIFEST
    if not path.is_file():
        return {"globals": []}
    value = json.loads(path.read_text())
    if (not isinstance(value, dict) or value.get("schema_version") != 1
            or not isinstance(value.get("globals"), list)):
        raise ValueError("unsupported GAME defined-globals manifest")
    recorded_evidence(root, value, "GAME defined-globals manifest")
    return value


def manifest(root: Path = ROOT) -> dict[str, tuple[int, int, frozenset[str]]]:
    """Map each reviewed global to its address, size and defining units."""
    value = load(root)
    recorded = recorded_names(root) if (root / SYMBOLS).is_file() else {}
    result: dict[str, tuple[int, int, frozenset[str]]] = {}
    previous_end = STORAGE_START
    for entry in value["globals"]:
        if not isinstance(entry, dict):
            raise ValueError("invalid GAME defined-global entry")
        name, size, units = entry.get("symbol"), entry.get("size"), entry.get("units")
        match = SYMBOL.fullmatch(name) if isinstance(name, str) else None
        # A renamed global states no address: the link takes it from SYMBOLS.
        address = int(match[1], 16) if match else recorded.get(name) if isinstance(name, str) else None
        if address is None or name in result:
            raise ValueError(f"a GAME defined global needs one D_<address> name or a name in {SYMBOLS}")
        if entry.get("address") != f"0x{address:08X}":
            raise ValueError(f"{name}: the manifest's address differs from the name's")
        if not isinstance(size, int) or isinstance(size, bool) or size <= 0:
            raise ValueError(f"{name}: invalid size")
        # Entries are sorted and disjoint, inside the startup-cleared interval.
        if address < previous_end or address + size > STORAGE_END:
            raise ValueError(f"{name}: outside GAME storage, unsorted or overlapping")
        if (not isinstance(units, list) or not units or units != sorted(set(units))
                or not all(isinstance(unit, str) and UNIT.fullmatch(unit) for unit in units)):
            raise ValueError(f"{name}: defining units must be a sorted list of unit names")
        result[name] = (address, size, frozenset(units))
        previous_end = address + size
    return result


def extent(entry: object, owner: str) -> tuple[int, int]:
    """Read one entry's address and size, in the manifest's canonical spelling."""
    if not isinstance(entry, dict):
        raise ValueError(f"{owner}: invalid entry")
    text, size = entry.get("address"), entry.get("size")
    if not isinstance(text, str) or re.fullmatch(r"0x[0-9A-F]{8}", text) is None:
        raise ValueError(f"{owner}: invalid address")
    if not isinstance(size, int) or isinstance(size, bool) or size <= 0:
        raise ValueError(f"{owner}: invalid size")
    return int(text, 16), size


def static_storage(root: Path = ROOT,
                   pins: dict[str, tuple[int, int, frozenset[str]]] | None = None) -> dict[str, Storage]:
    """Map each unit that owns static objects to its reviewed .bss section.

    The section's globals, statics and gaps must cover it exactly, in address
    order, so no byte is absorbed without a statement about it.
    """
    pins = manifest(root) if pins is None else pins
    entries = load(root).get("static_storage", [])
    if not isinstance(entries, list):
        raise ValueError("static_storage must be a list")
    result: dict[str, Storage] = {}
    previous_end = STORAGE_START
    for entry in entries:
        unit = entry.get("unit") if isinstance(entry, dict) else None
        if not isinstance(unit, str) or UNIT.fullmatch(unit) is None or unit in result:
            raise ValueError("static storage needs one entry per named unit")
        unknown = set(entry) - {"unit", "address", "size", "globals", "statics", "gaps", "evidence_reference"}
        if unknown:
            raise ValueError(f"{unit}: unknown static storage field {sorted(unknown)[0]}")
        recorded_evidence(root, entry, f"{unit} static storage")
        address, size = extent(entry, unit)
        if address % BSS_ALIGNMENT:
            raise ValueError(f"{unit}: .bss must start on a {BSS_ALIGNMENT}-byte boundary")
        if address < previous_end or address + size > STORAGE_END:
            raise ValueError(f"{unit}: static storage outside GAME storage, unsorted or overlapping")
        previous_end = address + size
        names, statics, gaps = entry.get("globals", []), entry.get("statics"), entry.get("gaps", [])
        if not isinstance(names, list) or not isinstance(statics, list) or not statics or not isinstance(gaps, list):
            raise ValueError(f"{unit}: static storage needs lists of globals, statics and gaps")
        # The section holds every global the unit defines, and nobody else's.
        inside = [name for name, (start, length, _) in pins.items()
                  if start < address + size and start + length > address]
        defined = [name for name, (_, _, units) in pins.items() if unit in units]
        if names != inside or names != defined:
            raise ValueError(f"{unit}: static storage must list exactly the reviewed globals it holds, "
                             "which are all the globals the unit defines")
        covered = [(*pins[name][:2], "global") for name in names]
        objects = []
        for static in statics:
            start, length = extent(static, f"{unit} static")
            name = static.get("name")
            if (not isinstance(name, str) or IDENTIFIER.fullmatch(name) is None or SYMBOL.fullmatch(name)
                    or any(name == known for known, _, _ in objects)):
                raise ValueError(f"{unit}: every static needs its own descriptive name")
            objects.append((name, start, length))
            covered.append((start, length, "static"))
        padding = []
        for gap in gaps:
            start, length = extent(gap, f"{unit} gap")
            if not isinstance(gap.get("evidence"), str) or not gap["evidence"].strip():
                raise ValueError(f"{unit}: the gap at 0x{start:08X} needs its evidence")
            padding.append((start, length))
            covered.append((start, length, "gap"))
        for kind, listed in (("statics", objects), ("gaps", padding)):
            starts = [item[-2] for item in listed]
            if starts != sorted(starts):
                raise ValueError(f"{unit}: {kind} are unsorted")
        covered.sort()
        cursor = address
        for start, length, _ in covered:
            if start != cursor:
                raise ValueError(f"{unit}: static storage is not covered exactly at 0x{min(start, cursor):08X}")
            cursor += length
        if cursor != address + size:
            raise ValueError(f"{unit}: static storage is not covered exactly at 0x{min(cursor, address + size):08X}")
        # as1 puts an object at offset 0, and its tail padding is not storage.
        if covered[0][2] == "gap" or covered[-1][2] == "gap":
            raise ValueError(f"{unit}: static storage must start and end with an object")
        result[unit] = Storage(address, size, tuple(names), tuple(objects), tuple(padding))
    return result


def storage_sections(obj: Object32) -> list[int]:
    """Allocated, nonempty NOBITS sections: storage this object would own."""
    return [index for index, section in enumerate(obj.sections)
            if section[1] == 8 and section[2] & 2 and section[5]]


def symbol_records(obj: Object32):
    """Yield (file offset, name, value, size, info, section) for every symbol."""
    for table, entries in obj.symbols.items():
        base = obj.sections[table][4]
        for index, (name, value, size, section) in enumerate(entries):
            info, = obj.unpack(">B", base + index * 16 + 12)
            yield base + index * 16, name, value, size, info, section


def defined_statics(obj: Object32) -> list[tuple[str, int, int | None]]:
    """(name, .bss offset, size) of every static the object holds in .bss.

    A static has no ELF symbol, so an unreferenced one shows only here: the
    section size, the code and the relocations are the same without it.
    """
    try:
        return ido_mdebug.read(obj.data).bss_statics()
    except (ValueError, IndexError, struct.error) as error:
        raise ValueError(f"the statics in .bss cannot be listed: {error}") from error


def reviewed_definitions(obj: Object32, unit: str,
                         pins: dict[str, tuple[int, int, frozenset[str]]],
                         reviewed_storage: dict[str, Storage] | None = None
                         ) -> tuple[int | None, dict[str, int], list[int]]:
    """Check the object's storage against the manifest.

    ``reviewed_storage`` is the static_storage() list; a unit it names must
    have exactly the reviewed .bss section, and any other unit no static.

    Returns the .bss section index (None when the object owns no storage), the
    address of each global it defines, and the file offsets of those symbols.
    Storage that is not exactly a set of reviewed globals raises ValueError.
    """
    statics = (reviewed_storage or {}).get(unit)
    for _, name, _, _, _, section in symbol_records(obj):
        if section in COMMON_SECTIONS:
            raise ValueError(f"{name or 'unnamed storage'}: common storage is unreviewed")
    storage = storage_sections(obj)
    if not storage:
        if statics is not None:
            raise ValueError(f"{unit}: the object no longer defines its reviewed static storage")
        return None, {}, []
    header = obj.unpack(">16sHHIIIIIHHHHHH", 0)
    names = obj.section(header[13])
    if len(storage) != 1 or names[obj.sections[storage[0]][0]:].split(b"\0", 1)[0] != b".bss":
        raise ValueError("GAME storage other than one .bss section is unreviewed")
    bss = storage[0]
    addresses, offsets, extents = {}, [], []
    for offset, name, value, size, info, section in symbol_records(obj):
        if section != bss or info & 15 == 3:
            continue
        if name not in pins:
            raise ValueError(f"{name or 'unnamed storage'}: .bss definition is not a reviewed global")
        address, reviewed, units = pins[name]
        # A file-scope definition is a global object; the compile step weakens it.
        if info not in (0x11, 0x21) or name in addresses:
            raise ValueError(f"{name}: definition is not one global object")
        if size != reviewed:
            raise ValueError(f"{name}: defined with 0x{size:X} bytes, reviewed as 0x{reviewed:X}")
        if unit not in units:
            raise ValueError(f"{name}: {unit} is not a reviewed defining unit")
        addresses[name] = address
        offsets.append(offset)
        extents.append((value, value + size))
        if statics is not None and address != statics.address + value:
            raise ValueError(f"{name}: at .bss+0x{value:X}, reviewed at 0x{address:08X}")
    if statics is not None:
        check_static_section(obj, bss, statics, addresses)
        return bss, addresses, offsets
    if not addresses:
        raise ValueError(".bss holds storage without a reviewed global")
    extents.sort()
    if any(left[1] > right[0] for left, right in zip(extents, extents[1:])):
        raise ValueError(".bss definitions overlap")
    # Storage after the last global, or reached through the section symbol,
    # belongs to a static or function-local object: no manifest entry covers it.
    if obj.sections[bss][5] > (extents[-1][1] + 15 & ~15):
        raise ValueError(".bss extends beyond its reviewed globals")
    for _, (name, _, _, section) in obj.relocations.values():
        if section == bss and name not in addresses:
            raise ValueError(".bss is referenced through a symbol that is not a reviewed global")
    # One in the alignment slack that nothing references shows in no other way.
    for name, offset, _ in defined_statics(obj):
        raise ValueError(f"{name}: static at .bss+0x{offset:X} is unreviewed")
    return bss, addresses, offsets


def holds_code(obj: Object32, section: int) -> bool:
    """The symbol's section is one of instructions (SHF_EXECINSTR)."""
    return 0 < section < len(obj.sections) and bool(obj.sections[section][2] & 4)


def symbol_references(obj: Object32, selected):
    """Yield (location section, offset, symbol name, symbol value, addend, complete)
    for each relocation against a symbol ``selected`` accepts.

    The object holds a 32-bit addend in two halves, and nothing in it says
    which R_MIPS_HI16 a R_MIPS_LO16 belongs to: as1 reaches several offsets
    through one register and can interleave two registers. Each low half is
    therefore yielded with every high half used for that symbol in the same
    section, so an ambiguous reference cannot pass as the harmless reading. A
    low half without any high half yields its own part as the addend, marked
    incomplete; so does a high half no low half follows, with the addend None.
    """
    lows: list[tuple[tuple[int, str], int, int, int]] = []
    highs: dict[tuple[int, str], set[int]] = {}
    unpaired: dict[tuple[int, str], tuple[int, int]] = {}
    contents: dict[int, bytes] = {}
    for (location, offset), (kind, (name, value, _, section)) in obj.relocations.items():
        if not selected(name, section):
            continue
        if location not in contents:
            contents[location] = obj.section(location)
        if offset % 4 or offset + 4 > len(contents[location]):
            raise ValueError(f"relocation against {name or '.bss'} at 0x{offset:X} is outside its section")
        word, = struct.unpack_from(">I", contents[location], offset)
        key = location, name
        if kind == 2:
            yield location, offset, name, value, word, True
        elif kind == 5:
            if word >> 26 != 15:
                raise ValueError(f"R_MIPS_HI16 against {name or '.bss'} at 0x{offset:X} is not on a lui")
            highs.setdefault(key, set()).add(word & 0xFFFF)
            unpaired[key] = offset, value
        elif kind == 6:
            lows.append((key, offset, value, (word & 0xFFFF ^ 0x8000) - 0x8000))
            unpaired.pop(key, None)
        # A jump to an outside symbol, or to a function the object holds, reads no storage.
        elif kind != 4 or (section and not holds_code(obj, section)):
            raise ValueError(f"{name or '.bss'} is referenced through unsupported relocation type {kind}")
    for (location, name), offset, value, low in lows:
        for high in sorted(highs.get((location, name), ())):
            yield location, offset, name, value, (high << 16) + low, True
        if (location, name) not in highs:
            yield location, offset, name, value, low, False
    for (location, name), (offset, value) in unpaired.items():
        yield location, offset, name, value, None, False


def section_references(obj: Object32, target: int):
    """Yield (location section, offset, symbol, section offset) for each reference to ``target``."""
    for location, offset, name, value, addend, complete in symbol_references(
            obj, lambda _, section: section == target):
        if not complete:
            missing = ("R_MIPS_HI16", "R_MIPS_LO16") if addend is None else ("R_MIPS_LO16", "R_MIPS_HI16")
            raise ValueError(f"{missing[0]} against .bss at 0x{offset:X} has no {missing[1]}")
        yield location, offset, name, value + addend & 0xFFFFFFFF


def check_defined_statics(obj: Object32, statics: Storage) -> None:
    """Require the object's statics to be exactly the reviewed ones."""
    reviewed = {(name, address - statics.address, size) for name, address, size in statics.statics}
    defined = defined_statics(obj)
    for name, offset, size in defined:
        if (name, offset, size) not in reviewed:
            extent = "an unreadable size" if size is None else f"0x{size:X} bytes"
            raise ValueError(f"{name}: static at 0x{statics.address + offset:08X} with {extent} is not reviewed")
    if len(defined) != len(reviewed) or set(defined) != reviewed:
        name, offset, size = min(reviewed - set(defined), default=("a static", 0, 0))
        raise ValueError(f"{name}: the object does not define this reviewed static exactly once")


def check_static_section(obj: Object32, bss: int, statics: Storage, addresses: dict[str, int]) -> None:
    """Require the exact reviewed section, and every reference inside one of its objects."""
    size, alignment = obj.sections[bss][5], obj.sections[bss][8]
    if size not in (statics.size, statics.size + BSS_ALIGNMENT - 1 & -BSS_ALIGNMENT):
        raise ValueError(f".bss is 0x{size:X} bytes, reviewed as 0x{statics.size:X}")
    if alignment != BSS_ALIGNMENT:
        raise ValueError(f".bss alignment is {alignment}, not {BSS_ALIGNMENT}")
    missing = [name for name in statics.globals if name not in addresses]
    if missing:
        raise ValueError(f"{missing[0]}: not defined in the reviewed static storage")
    check_defined_statics(obj, statics)
    sizes = {name: length for _, name, _, length, _, section in symbol_records(obj) if section == bss}
    reached = set()
    for location, offset, name, position in section_references(obj, bss):
        address = statics.address + position
        if name in addresses:
            if not addresses[name] <= address < addresses[name] + sizes[name]:
                raise ValueError(f"reference at 0x{offset:X} in section {location} leaves {name}")
            continue
        # Any other symbol here is the section symbol: reviewed_definitions
        # rejects every named .bss symbol that is not a reviewed global.
        owner = [static for static, start, length in statics.statics if start <= address < start + length]
        if not owner:
            raise ValueError(f"reference at 0x{offset:X} in section {location} resolves to 0x{address:08X}, "
                             "outside every reviewed static")
        reached.update(owner)
    unreached = [name for name, _, _ in statics.statics if name not in reached]
    if unreached:
        raise ValueError(f"{unreached[0]}: no reference reaches this reviewed static")


def trim_static_section(obj: Object32, result: bytearray, bss: int, size: int) -> None:
    """Drop as1's tail padding: the ROM keeps other units' globals there."""
    shoff, = obj.unpack(">I", 0x20)
    struct.pack_into(">I", result, shoff + bss * 40 + 20, size)
    for offset, _, _, length, info, section in symbol_records(obj):
        if section == bss and info & 15 == 3 and length > size:
            struct.pack_into(">I", result, offset + 8, size)


def weaken(data: bytes, unit: str, pins: dict[str, tuple[int, int, frozenset[str]]],
           reviewed_storage: dict[str, Storage] | None = None) -> bytes | None:
    """Return the object with its reviewed definitions weak and a reviewed
    static section trimmed to its reviewed size, or None if unchanged."""
    obj = Object32(data)
    bss, _, offsets = reviewed_definitions(obj, unit, pins, reviewed_storage)
    result = bytearray(data)
    for offset in offsets:
        result[offset + 12] = 0x21  # STB_WEAK, STT_OBJECT
    if bss is not None and unit in (reviewed_storage or {}):
        trim_static_section(obj, result, bss, reviewed_storage[unit].size)
    return bytes(result) if result != data else None


def linker_script(pins: dict[str, tuple[int, int, frozenset[str]]],
                  reviewed_storage: dict[str, Storage] | None = None) -> str:
    lines = ["/* Generated by scripts/game_defined_globals.py; do not edit. */",
             f"/* Reviewed addresses of unit-defined GAME globals: {MANIFEST}. */"]
    lines.extend(f"{name} = 0x{address:08X};" for name, (address, _, _) in pins.items())
    if reviewed_storage:
        # This script precedes the integrated one, so these patterns claim the
        # units' .bss before its image-relative .game_bss can. ld itself
        # rejects a placement that overlaps another allocated section.
        lines.append("SECTIONS\n{")
        lines.extend(f"    .game_storage_{unit} 0x{storage.address:08X} (NOLOAD) : "
                     f"SUBALIGN({BSS_ALIGNMENT}) {{ */{unit}.o(.bss) }}"
                     for unit, storage in reviewed_storage.items())
        lines.append("}")
        for unit, storage in reviewed_storage.items():
            section = f".game_storage_{unit}"
            lines.append(f'ASSERT(ADDR({section}) == 0x{storage.address:08X}, "{unit} static storage moved")')
            lines.append(f'ASSERT(SIZEOF({section}) == 0x{storage.size:X}, "{unit} static storage size changed")')
    return "\n".join(lines) + "\n"


def recorded_names(root: Path = ROOT) -> dict[str, int]:
    """The address GAME's link gives each name that states none.

    Read as create_bootstrap_symbols.named_symbols reads the file to write the
    link's definitions: the later of two records counts, and a name whose
    spelling states an address is left to its spelling. The focused proof's
    reader (linked_aliases.reviewed_names) gives a name it refuses no address;
    a check for forbidden references must not lose a name that way.
    """
    text = (root / SYMBOLS).read_text(encoding="utf-8")
    recorded = {}
    for match in create_bootstrap_symbols.RECORDED_PATTERN.finditer(text):
        if create_bootstrap_symbols.SYMBOL_PATTERN.fullmatch(match["name"]) is None:
            recorded[match["name"]] = int(match["address"], 16)
    return recorded


def named_static_storage(obj: Object32, reviewed_storage: dict[str, Storage],
                         names: dict[str, int] | None = None) -> list[str]:
    """Names with a known address, and references through them, that fall in a reviewed static or gap.

    A D_<address> label states its address; ``names`` gives the address of each
    name that states none (recorded_names: a renamed global is still a name for
    its address).
    No other unit can name a static, and a gap is only a gap while nothing
    refers to it. An array element is a neighbouring name plus an addend. Not
    seen here: a bare literal address, a displacement the code adds to a loaded
    base address, an index known only at run time, and a name whose address
    neither its spelling nor ``names`` gives.
    """
    spans = [(start, start + size, unit) for unit, storage in reviewed_storage.items()
             for start, size in [(start, size) for _, start, size in storage.statics] + list(storage.gaps)]
    names = names or {}

    def owners(address: int) -> list[str]:
        return [unit for start, end, unit in spans if start <= address < end]

    def stated(name: str) -> int | None:
        match = SYMBOL.fullmatch(name)
        return int(match[1], 16) if match is not None else names.get(name)

    found = set()
    for symbols in obj.symbols.values():
        for name, _, _, _ in symbols:
            address = stated(name)
            for unit in owners(address) if address is not None else ():
                found.add(f"{name}: names a static or gap in the storage of {unit}")
    for location, offset, name, _, addend, _ in symbol_references(obj, lambda name, _: stated(name) is not None):
        if not addend:  # The name alone, reported above, or a high half without its low half.
            continue
        address = stated(name) + addend & 0xFFFFFFFF
        for unit in owners(address):
            found.add(f"{name}: the reference at 0x{offset:X} in section {location} resolves to 0x{address:08X}, "
                      f"a static or gap in the storage of {unit}")
    return sorted(found)


def verify(paths: list[Path], pins: dict[str, tuple[int, int, frozenset[str]]],
           reviewed_storage: dict[str, Storage] | None = None,
           references: list[Path] | None = None,
           names: dict[str, int] | None = None) -> list[str]:
    """Check every linked GAME object; return the failures.

    ``references`` are the linked objects that define no C storage (assembly);
    they are only searched for references that contradict the static storage.
    ``names`` are the addresses of the names that state none (recorded_names).
    """
    reviewed_storage = reviewed_storage or {}
    failures, defined, owners = [], {}, set()
    for path in paths:
        try:
            obj = Object32(path.read_bytes())
            bss, addresses, offsets = reviewed_definitions(obj, path.stem, pins, reviewed_storage)
            if any(obj.data[offset + 12] != 0x21 for offset in offsets):
                raise ValueError("reviewed definitions are not weakened; rebuild the object")
            if path.stem in reviewed_storage:
                if obj.sections[bss][5] != reviewed_storage[path.stem].size:
                    raise ValueError("reviewed static storage is not trimmed; rebuild the object")
                if path.stem in owners:
                    raise ValueError("two objects share the name of a reviewed static storage unit")
                owners.add(path.stem)
            failures.extend(f"{path}: {name}" for name in named_static_storage(obj, reviewed_storage, names))
        except (ValueError, TableEvidenceError) as error:
            failures.append(f"{path}: {error}")
            continue
        for name in addresses:
            defined.setdefault(name, set()).add(path.stem)
    for name, (_, _, units) in pins.items():
        # A listed unit that no longer defines the global leaves a stale review.
        missing = sorted(units - defined.get(name, set()))
        if missing:
            failures.append(f"{name}: not defined by reviewed unit(s) {', '.join(missing)}")
    failures.extend(f"{unit}: reviewed static storage is not defined by any object"
                    for unit in reviewed_storage if unit not in owners)
    for path in references or [] if reviewed_storage else []:
        try:
            found = named_static_storage(Object32(path.read_bytes()), reviewed_storage, names)
        except (ValueError, TableEvidenceError) as error:
            found = [str(error)]
        failures.extend(f"{path}: {name}" for name in found)
    return failures


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("objects", nargs="*", type=Path)
    parser.add_argument("--list", action="store_true")
    parser.add_argument("--linker-script", type=Path)
    parser.add_argument("--verify", action="store_true")
    parser.add_argument("--references", nargs="*", type=Path, default=[],
                        help="with --verify: other linked objects, checked for references to static storage")
    arguments = parser.parse_args()
    try:
        pins = manifest()
        reviewed_storage = static_storage(ROOT, pins)
    except ValueError as error:
        print(f"error: {MANIFEST}: {error}", file=sys.stderr)
        return 1
    if arguments.list:
        units = {unit for _, _, units in pins.values() for unit in units} | set(reviewed_storage)
        print(" ".join(sorted(f"{unit}.o" for unit in units)))
        return 0
    if arguments.linker_script is not None:
        arguments.linker_script.parent.mkdir(parents=True, exist_ok=True)
        arguments.linker_script.write_text(linker_script(pins, reviewed_storage))
        return 0
    if arguments.verify:
        try:
            names = recorded_names()
        except OSError as error:
            print(f"error: {SYMBOLS}: {error}", file=sys.stderr)
            return 1
        failures = verify(arguments.objects, pins, reviewed_storage, arguments.references, names)
        for failure in failures:
            print(f"error: {failure}", file=sys.stderr)
        if not failures:
            print(f"GAME defined globals: {len(pins)} reviewed, {len(reviewed_storage)} units with reviewed "
                  f"statics, {len(arguments.objects)} objects OK")
        return 1 if failures else 0
    if len(arguments.objects) != 1:
        parser.error("one object, --list, --linker-script or --verify is required")
    path = arguments.objects[0]
    try:
        weakened = weaken(path.read_bytes(), path.stem, pins, reviewed_storage)
    except (ValueError, TableEvidenceError) as error:
        print(f"error: {path}: {error}", file=sys.stderr)
        return 1
    if weakened is not None:
        path.write_bytes(weakened)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
