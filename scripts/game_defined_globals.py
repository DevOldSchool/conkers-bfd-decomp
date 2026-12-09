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

Usage:
  game_defined_globals.py OBJECT                 check OBJECT and weaken its reviewed definitions in place
  game_defined_globals.py --list                 print the object names the manifest allows to define a global
  game_defined_globals.py --linker-script PATH   write the address assignments
  game_defined_globals.py --verify OBJECT...     check every object; unreviewed GAME storage fails
"""

from __future__ import annotations

import argparse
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


def manifest(root: Path = ROOT) -> dict[str, tuple[int, int, frozenset[str]]]:
    """Map each reviewed global to its address, size and defining units."""
    path = root / MANIFEST
    if not path.is_file():
        return {}  # Fixtures without a manifest admit no unit-defined global.
    value = json.loads(path.read_text())
    if (not isinstance(value, dict) or value.get("schema_version") != 1
            or not isinstance(value.get("globals"), list)):
        raise ValueError("unsupported GAME defined-globals manifest")
    evidence = value.get("evidence_reference", "")
    if (not isinstance(evidence, str) or not evidence.startswith("docs/evidence/")
            or ".." in Path(evidence).parts or not (root / evidence).is_file()):
        raise ValueError("GAME defined-globals manifest requires recorded evidence")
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
                         pins: dict[str, tuple[int, int, frozenset[str]]]
                         ) -> tuple[int | None, dict[str, int], list[int]]:
    """Check the object's storage against the manifest.

    Returns the .bss section index (None when the object owns no storage), the
    address of each global it defines, and the file offsets of those symbols.
    Storage that is not exactly a set of reviewed globals raises ValueError.
    """
    storage = storage_sections(obj)
    if not storage:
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


def weaken(data: bytes, unit: str, pins: dict[str, tuple[int, int, frozenset[str]]]) -> bytes | None:
    """Return the object with its reviewed definitions weak, or None if unchanged."""
    obj = Object32(data)
    _, _, offsets = reviewed_definitions(obj, unit, pins)
    result = bytearray(data)
    for offset in offsets:
        result[offset + 12] = 0x21  # STB_WEAK, STT_OBJECT
    return bytes(result) if result != data else None


def linker_script(pins: dict[str, tuple[int, int, frozenset[str]]]) -> str:
    lines = ["/* Generated by scripts/game_defined_globals.py; do not edit. */",
             f"/* Reviewed addresses of unit-defined GAME globals: {MANIFEST}. */"]
    lines.extend(f"{name} = 0x{address:08X};" for name, (address, _, _) in pins.items())
    return "\n".join(lines) + "\n"


def verify(paths: list[Path], pins: dict[str, tuple[int, int, frozenset[str]]]) -> list[str]:
    """Check every linked GAME object; return the failures."""
    failures, defined = [], {}
    for path in paths:
        try:
            obj = Object32(path.read_bytes())
            _, addresses, offsets = reviewed_definitions(obj, path.stem, pins)
            if any(obj.data[offset + 12] != 0x21 for offset in offsets):
                raise ValueError("reviewed definitions are not weakened; rebuild the object")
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
    return failures


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("objects", nargs="*", type=Path)
    parser.add_argument("--list", action="store_true")
    parser.add_argument("--linker-script", type=Path)
    parser.add_argument("--verify", action="store_true")
    arguments = parser.parse_args()
    try:
        pins = manifest()
    except ValueError as error:
        print(f"error: {MANIFEST}: {error}", file=sys.stderr)
        return 1
    if arguments.list:
        print(" ".join(sorted({f"{unit}.o" for _, _, units in pins.values() for unit in units})))
        return 0
    if arguments.linker_script is not None:
        arguments.linker_script.parent.mkdir(parents=True, exist_ok=True)
        arguments.linker_script.write_text(linker_script(pins))
        return 0
    if arguments.verify:
        failures = verify(arguments.objects, pins)
        for failure in failures:
            print(f"error: {failure}", file=sys.stderr)
        if not failures:
            print(f"GAME defined globals: {len(pins)} reviewed, {len(arguments.objects)} objects OK")
        return 1 if failures else 0
    if len(arguments.objects) != 1:
        parser.error("one object, --list, --linker-script or --verify is required")
    path = arguments.objects[0]
    try:
        weakened = weaken(path.read_bytes(), path.stem, pins)
    except (ValueError, TableEvidenceError) as error:
        print(f"error: {path}: {error}", file=sys.stderr)
        return 1
    if weakened is not None:
        path.write_bytes(weakened)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
