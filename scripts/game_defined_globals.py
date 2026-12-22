#!/usr/bin/env python3
"""Pin GAME globals that a unit defines itself to their reviewed addresses.

IDO emits an uninitialised file-scope definition (`s8 D_800E0BE0[23];`) as a
global symbol in the object's own .bss (`.globl` + `.lcomm`), and as1 shares
one `lui` between accesses only when the symbol is defined in the unit. Some
of these globals are defined by more than one unit, which the original link
tolerated. This build has no GAME .bss layout: every `D_<address>` label is an
absolute address. A reviewed manifest therefore names each such global, its
size and the units allowed to define it. The compile step weakens those
definitions, and a generated linker script assigns the reviewed address, which
replaces the weak definitions. See
docs/evidence/data-layout/game_unit_defined_globals.md.

A `static` object has no symbol: the code reaches it through the .bss section
symbol plus an offset. The manifest's `static_storage` list therefore reviews
the complete .bss of a unit that owns statics: its address and every byte of
it, as a global, a static or a recorded gap. Every reference must land inside
a listed object, and the generated linker script places the section itself.

Usage:
  game_defined_globals.py OBJECT                 check OBJECT, weaken its reviewed definitions and trim a
                                                 reviewed static section to its reviewed size, in place
  game_defined_globals.py --list                 print the object names the manifest allows to own storage
  game_defined_globals.py --linker-script PATH   write the address assignments and section placements
  game_defined_globals.py --verify OBJECT... [--references OBJECT...]
                                                 check every object; unreviewed GAME storage fails, and so
                                                 does an object of either list that names static storage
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

ROOT = Path(__file__).resolve().parent.parent
MANIFEST = "config/game/us-defined-globals.json"
# The startup-cleared GAME interval; see docs/evidence/matching/done_declaration_fixes.md.
STORAGE_START, STORAGE_END = 0x800B0DC0, 0x800E9D00
SYMBOL = re.compile(r"D_([0-9A-F]{8})")
UNIT = re.compile(r"[A-Za-z0-9_]+")
IDENTIFIER = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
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
    result: dict[str, tuple[int, int, frozenset[str]]] = {}
    previous_end = STORAGE_START
    for entry in value["globals"]:
        if not isinstance(entry, dict):
            raise ValueError("invalid GAME defined-global entry")
        name, size, units = entry.get("symbol"), entry.get("size"), entry.get("units")
        match = SYMBOL.fullmatch(name) if isinstance(name, str) else None
        if match is None or name in result:
            raise ValueError("a GAME defined global needs one address-bearing D_ name")
        address = int(match[1], 16)
        if entry.get("address") != f"0x{address:08X}":
            raise ValueError(f"{name}: the recorded address differs from the name")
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
    return bss, addresses, offsets


def section_references(obj: Object32, target: int):
    """Yield (location section, offset, symbol, section offset) for each reference to ``target``.

    A R_MIPS_HI16 takes its low half from the next R_MIPS_LO16 against the same
    symbol, as the linker pairs them; as1 may then reach further offsets
    through the same register, so a later R_MIPS_LO16 keeps the last high half.
    """
    pending: dict[tuple[int, str], list[tuple[int, int]]] = {}
    high: dict[tuple[int, str], int] = {}
    for (location, offset), (kind, (name, value, _, section)) in obj.relocations.items():
        if section != target:
            continue
        key, word = (location, name), obj.word(location, offset)
        if kind == 2:
            yield location, offset, name, value + word & 0xFFFFFFFF
        elif kind == 5:
            if word >> 26 != 15:
                raise ValueError(f"R_MIPS_HI16 against .bss at 0x{offset:X} is not on a lui")
            pending.setdefault(key, []).append((offset, word & 0xFFFF))
        elif kind == 6:
            low = (word & 0xFFFF ^ 0x8000) - 0x8000
            if key not in pending and key not in high:
                raise ValueError(f"R_MIPS_LO16 against .bss at 0x{offset:X} has no R_MIPS_HI16")
            for position, upper in pending.pop(key, ()):
                high[key] = upper
                yield location, position, name, value + (upper << 16) + low & 0xFFFFFFFF
            yield location, offset, name, value + (high[key] << 16) + low & 0xFFFFFFFF
        else:
            raise ValueError(f".bss is referenced through unsupported relocation type {kind}")
    if pending:
        raise ValueError("R_MIPS_HI16 against .bss has no R_MIPS_LO16")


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


def named_static_storage(obj: Object32, reviewed_storage: dict[str, Storage]) -> list[str]:
    """Address-bearing names in the object that fall in a reviewed static or gap.

    No other unit can name a static, and a gap is only a gap while nothing
    refers to it. A bare literal address carries no name and is not seen here.
    """
    found = []
    for symbols in obj.symbols.values():
        for name, _, _, _ in symbols:
            match = SYMBOL.fullmatch(name)
            if match is None:
                continue
            address = int(match[1], 16)
            for unit, storage in reviewed_storage.items():
                spans = [(start, size) for _, start, size in storage.statics] + list(storage.gaps)
                if any(start <= address < start + size for start, size in spans):
                    found.append(f"{name}: names a static or gap in the storage of {unit}")
    return sorted(set(found))


def verify(paths: list[Path], pins: dict[str, tuple[int, int, frozenset[str]]],
           reviewed_storage: dict[str, Storage] | None = None,
           references: list[Path] | None = None) -> list[str]:
    """Check every linked GAME object; return the failures.

    ``references`` are the linked objects that define no C storage (assembly);
    they are only searched for names that contradict the static storage.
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
            failures.extend(f"{path}: {name}" for name in named_static_storage(obj, reviewed_storage))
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
            obj = Object32(path.read_bytes())
        except TableEvidenceError as error:
            failures.append(f"{path}: {error}")
            continue
        failures.extend(f"{path}: {name}" for name in named_static_storage(obj, reviewed_storage))
    return failures


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("objects", nargs="*", type=Path)
    parser.add_argument("--list", action="store_true")
    parser.add_argument("--linker-script", type=Path)
    parser.add_argument("--verify", action="store_true")
    parser.add_argument("--references", nargs="*", type=Path, default=[],
                        help="with --verify: other linked objects, checked for names of static storage")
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
        failures = verify(arguments.objects, pins, reviewed_storage, arguments.references)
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
