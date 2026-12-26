#!/usr/bin/env python3
"""Manifest-driven proof and integration of reviewed initialized main data.

Mappings require explicit ownership evidence. Never infer placement from a
candidate's symbol spelling, zero initializer, or improved diff score.
"""
from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
import re

from candidate_tables import Object32
from elf_sections import sections
import layout_check
import rom_span
try:
    from scripts import rzip_archive
except ModuleNotFoundError:
    import rzip_archive

ROOT = Path(__file__).resolve().parent.parent
MANIFEST = "config/main/private-data.json"
# A relocated word names its target by address, so the manifest alone says
# which ROM word the link has to produce.
# The raw split also names ROM addresses this way with fewer digits (D_42450).
TARGET = re.compile(r"(?:D|func)_([0-9A-F]{1,8})")


def relocated_words(section: dict) -> dict[int, tuple[str, int]]:
    """Listed R_MIPS_32 words of one mapped section: offset -> (symbol, address)."""
    result = {}
    listed = section.get("relocations", [])
    if not isinstance(listed, list):
        raise ValueError("invalid private-data relocation list")
    for item in listed:
        if not isinstance(item, dict) or set(item) != {"offset", "symbol"}:
            raise ValueError("invalid private-data relocation")
        match = TARGET.fullmatch(item["symbol"]) if isinstance(item["symbol"], str) else None
        try:
            offset = int(item["offset"], 0)
        except (TypeError, ValueError) as error:
            raise ValueError("invalid private-data relocation offset") from error
        if (match is None or offset < 0 or offset % 4 or offset + 4 > section["size"]
                or offset in result):
            raise ValueError("invalid, duplicate or unnamed private-data relocation")
        result[offset] = (item["symbol"], int(match[1], 16))
    return result


def private_bss(unit: dict) -> tuple[int, int, int] | None:
    """Reviewed address, size and alignment of a unit's own .bss, if it has one."""
    record = unit.get("bss")
    if record is None:
        return None
    try:
        address, size, alignment = int(record["vram"], 0), record["size"], record["alignment"]
        placement = record["placement"]
    except (KeyError, TypeError, ValueError) as error:
        raise ValueError("invalid private .bss record") from error
    if (set(record) != {"vram", "size", "alignment", "placement"} or type(size) is not int or size <= 0
            or type(alignment) is not int or alignment <= 0 or alignment & (alignment - 1)
            or address % alignment or not isinstance(placement, str)
            or not re.fullmatch(r"config/main/[a-z0-9-]+\.ld", placement)):
        raise ValueError("invalid private .bss record")
    return address, size, alignment


def mappings(root: Path = ROOT) -> list[dict]:
    path = root / MANIFEST
    if not path.exists():
        return []  # Small fixtures and unregistered sources keep symbolic proof.
    value = json.loads(path.read_text())
    if not isinstance(value, dict) or value.get("schema_version") != 1 or not isinstance(value.get("units"), list):
        raise ValueError("unsupported main private-data manifest")
    sources, outputs, intervals = set(), set(), []
    for unit in value["units"]:
        if not isinstance(unit, dict):
            raise ValueError("invalid private-data unit")
        aliases = unit.get("sources")
        evidence = unit.get("evidence_reference", "")
        if (not isinstance(aliases, list) or not aliases
                or not all(isinstance(s, str) and re.fullmatch(r"src/main/[A-Za-z0-9_/]+\.c", s)
                           and ".." not in s for s in aliases)
                or len(set(aliases)) != len(aliases) or sources.intersection(aliases)):
            raise ValueError("ambiguous or unsafe private-data source aliases")
        if (not isinstance(evidence, str) or not evidence.startswith("docs/evidence/")
                or ".." in Path(evidence).parts or not (root / evidence).is_file()
                or not (root / evidence).resolve().is_relative_to(root.resolve())):
            raise ValueError("private-data mapping requires recorded ownership evidence")
        sources.update(aliases)
        if not isinstance(unit.get("sections"), list) or not unit["sections"]:
            raise ValueError("private-data unit needs initialized section mappings")
        inputs = set()
        for section in unit["sections"]:
            if not isinstance(section, dict):
                raise ValueError("invalid private-data section")
            input_, output = section.get("input"), section.get("output")
            if (input_ not in (".data", ".rodata", ".sdata") or input_ in inputs
                    or not isinstance(output, str) or not re.fullmatch(r"\.main_private_[a-z0-9_]+", output)
                    or output in outputs or output in (".main", ".main_bss",)):
                raise ValueError("duplicate or unsupported private-data section")
            inputs.add(input_); outputs.add(output)
            try:
                address, offset = int(section["vram"], 0), int(section["rom_offset"], 0)
                size, alignment, flags = section["size"], section["alignment"], section["flags"]
                digest = section["sha256"]
            except (KeyError, TypeError, ValueError) as error:
                raise ValueError("invalid private-data mapping") from error
            if (type(size) is not int or size <= 0 or type(alignment) is not int
                    or alignment <= 0 or alignment & (alignment - 1)
                    or address % alignment or offset < 0 or address != 0x80000000 + offset
                    or type(flags) is not int
                    or flags not in ((3, 0x10000003) if input_ == ".sdata" else (2, 3)) or not isinstance(digest, str)
                    or not re.fullmatch(r"[0-9a-f]{64}", digest)):
                raise ValueError("invalid private-data address, extent, alignment or digest")
            if any(address < end and address + size > start for start, end in intervals):
                raise ValueError("overlapping private-data mappings")
            intervals.append((address, address + size))
            if relocated_words(section) and input_ == ".sdata":
                raise ValueError("relocated small data is not supported")
        bss = private_bss(unit)
        if bss is not None and not (root / unit["bss"]["placement"]).is_file():
            raise ValueError("private .bss needs its reviewed placement script")
        if unit.get("linked", False) not in (False, True):
            raise ValueError("invalid private-data linked flag")
    return value["units"]


def mapping(root: Path, source: str) -> dict | None:
    return next((unit for unit in mappings(root) if source in unit["sources"]), None)


def validated_rom(root: Path) -> bytes:
    metadata = json.loads((root / "config/roms.json").read_text())["profiles"]["us"]
    rom, _ = rzip_archive.read_rom(root / "roms/baserom.us.z64")
    if len(rom) != metadata["size_bytes"] or rzip_archive.rom_sha1(rom) != metadata["sha1"]:
        raise ValueError("private data requires a checksum-validated US ROM")
    return rom


def expected_data(section: dict, rom: bytes) -> bytes:
    offset = int(section["rom_offset"], 0)
    payload = rom[offset:offset + section["size"]]
    if len(payload) != section["size"] or hashlib.sha256(payload).hexdigest() != section["sha256"]:
        raise ValueError("reviewed private-data digest differs from US ROM")
    for at, (symbol, address) in relocated_words(section).items():
        if int.from_bytes(payload[at:at + 4], "big") != address:
            raise ValueError(f"private-data relocation target {symbol} differs from the US ROM word")
    return payload


def unlinked_data(section: dict, rom: bytes) -> bytes:
    """The ROM payload as an object holds it: every listed word still zero."""
    payload = bytearray(expected_data(section, rom))
    for at in relocated_words(section):
        payload[at:at + 4] = bytes(4)
    return bytes(payload)


def target_address(name: str, names=None) -> int | None:
    """The address a relocation target means: the one its name states, or the
    one the reviewed symbol file records (linked_aliases.reviewed_names)."""
    match = TARGET.fullmatch(name)
    if match is not None:
        return int(match[1], 16)
    return names.addresses.get(name) if names is not None else None


def candidate_sections(obj: Object32, unit: dict, rom: bytes, names=None) -> frozenset[int] | None:
    parsed = sections(obj.data, 1)
    indices = set()
    for record in unit["sections"]:
        if record["input"] not in parsed:
            return None
        section, payload = parsed[record["input"]]
        try:
            unlinked = unlinked_data(record, rom)
        except ValueError:
            return None
        if (section[1:4] != (1, record["flags"], 0) or section[5] != record["size"]
                or section[8] != record["alignment"] or payload != unlinked):
            return None
        index = obj.sections.index(section)
        indices.add(index)
        # Every relocation in the section is listed, and nothing else is: a
        # word of type R_MIPS_32 against an undefined symbol with no addend.
        # The source may call the target by a reviewed name; it is the listed
        # address that counts, and the linked word is compared with the ROM.
        found = {offset: target for (where, offset), target in obj.relocations.items() if where == index}
        listed = relocated_words(record)
        if set(found) != set(listed):
            return None
        for offset, (kind, (name, value, _, target)) in found.items():
            if (kind != 2 or target != 0 or value != 0
                    or (name != listed[offset][0] and target_address(name, names) != listed[offset][1])):
                return None
    # A unit's own .bss is admitted only with a reviewed address and size.
    bss = private_bss(unit)
    if bss is not None:
        if ".bss" not in parsed:
            return None
        section, _ = parsed[".bss"]
        if section[1:3] != (8, 3) or section[5] != bss[1] or section[8] != bss[2]:
            return None
        indices.add(obj.sections.index(section))
    # Do not silently place additional emitted storage.
    for name, (section, _) in parsed.items():
        if name != ".text" and section[5] and section[2] & 2 and section[1] in (1, 8):
            if obj.sections.index(section) not in indices:
                return None
    return frozenset(indices)


def prepare(root: Path, source: str, candidate: Path, reference: Path, assembly: Path,
            symbol: str, start: int, size: int, addresses: dict[str, int],
            names=None) -> tuple[Path, Path] | None:
    """``names`` are main's reviewed names (linked_aliases.reviewed_names), read here when not given."""
    import linked_aliases

    unit = mapping(root, source)
    if unit is None:
        return None
    if names is None:
        names = linked_aliases.reviewed_names(root, "main")
    current, raw = Object32(candidate.read_bytes()), Object32(reference.read_bytes())
    rom = validated_rom(root)
    private = candidate_sections(current, unit, rom, names)
    if private is None:
        return None
    origin, text = linked_aliases.function(current, symbol, size, padding=True)
    definitions = linked_aliases.definitions(current, text_addresses=addresses,
                                             text_section=text, text_base=start - origin,
                                             private_sections=private, names=names)
    raw_definitions = linked_aliases.definitions(raw, names=names)
    if definitions is None or raw_definitions is None:
        return None
    code, base, _ = rom_span.main_code(root)
    expected = rom_span.raw_span(assembly.read_text(), start, size, code, base)
    directory = root / "build/us/linked-aliases" / symbol
    directory.mkdir(parents=True, exist_ok=True)
    raw_bytes = linked_aliases.linked_span(reference, raw, symbol, start, size,
                                          raw_definitions, directory / "reference", reference=True)
    if raw_bytes != expected:
        raise ValueError("private-data raw reference differs from the US ROM")
    placements = {s["input"]: (int(s["vram"], 0), s["alignment"]) for s in unit["sections"]}
    bss = private_bss(unit)
    if bss is not None:
        placements[".bss"] = (bss[0], bss[2])
    current_bytes = linked_aliases.linked_span(candidate, current, symbol, start, size,
                                              definitions, directory / "candidate", reference=False,
                                              padding=True, section_placements=placements)
    linked = sections((directory / "candidate.elf").read_bytes(), 2)
    for record in unit["sections"]:
        section, payload = linked[record["input"]]
        if (section[1:4] != (1, record["flags"], int(record["vram"], 0))
                or section[5] != record["size"] or section[8] != record["alignment"]
                or payload != expected_data(record, rom)):
            raise ValueError("linked private-data section differs from reviewed mapping")
    if bss is not None and linked[".bss"][0][3:6:2] != (bss[0], bss[1]):
        raise ValueError("linked private .bss differs from reviewed placement")
    if current_bytes != expected:
        return None
    if current.data != candidate.read_bytes() or raw.data != reference.read_bytes():
        raise ValueError("private-data objects changed during proof")
    paths = directory / "candidate.o", directory / "reference.o"
    for path, payload in zip(paths, (current_bytes, raw_bytes)):
        path.write_bytes(linked_aliases.comparison_object(payload, symbol))
    return paths


def active_units(root: Path, sources: list[str]) -> list[tuple[dict, str]]:
    result = []
    for unit in mappings(root):
        active = set(unit["sources"]).intersection(sources)
        if len(active) > 1:
            raise ValueError("more than one source of a private-data unit is active")
        if active:
            result.append((unit, active.pop()))
    return result


def linker(root: Path, output: Path, sources: list[str]) -> None:
    lines = ["/* Generated from reviewed private-data mappings. */", "SECTIONS", "{",
             "    __main_private_saved_dot = ABSOLUTE(.);"]
    assertions = []
    for unit, source in active_units(root, sources):
        if unit.get("linked"):
            # The canonical map links these sections from the object itself;
            # an INFO copy would take them out of the image.
            continue
        object_path = "build/us/" + source.removesuffix(".c") + ".o"
        for record in unit["sections"]:
            lines.extend([f"    {record['output']} {record['vram']} (INFO) : SUBALIGN({record['alignment']})",
                          "    {", f"        {object_path}({record['input']})", "    }"])
            assertions.append(f"ASSERT(SIZEOF({record['output']}) == {record['size']}, \"private data extent changed\")")
    lines.extend(["    . = __main_private_saved_dot;", "}"] + assertions)
    payload = "\n".join(lines) + "\n"
    output.parent.mkdir(parents=True, exist_ok=True)
    if not output.exists() or output.read_text() != payload:
        output.write_text(payload)


def verify(root: Path, elf: Path, sources: list[str]) -> None:
    linked = sections(elf.read_bytes(), 2)
    active = active_units(root, sources)
    outputs = {s["output"] for unit, _ in active if not unit.get("linked") for s in unit["sections"]}
    all_outputs = {s["output"] for unit in mappings(root) for s in unit["sections"]}
    if ({name for name in linked if name.startswith(".main_private_")} != outputs
            or all_outputs.intersection(linked) != outputs):
        raise ValueError("missing or inactive private-data output section")
    if not active:
        return
    main, backing = linked[".main"]
    if main[1] != 1 or not main[2] & 2:
        raise ValueError("private-data backing must be allocated main PROGBITS")
    rom = validated_rom(root)
    units = json.loads((root / "progress/source_units.json").read_text())["source_units"]
    functions = json.loads((root / "progress/functions.json").read_text())["functions"]
    for unit, source in active:
        owners = [u for u in units if u["source"] == source and u.get("boundary_evidence", {}).get("us", {}).get("reviewed") is True]
        if len(owners) != 1:
            raise ValueError("private data needs one reviewed source-unit owner")
        owner = owners[0]
        addresses = [int(f["regions"]["us"]["vram"], 0) for f in functions
                     if f["symbol"] in owner["functions"] and f.get("overlay", "main") == "main"]
        if len(addresses) != len(owner["functions"]):
            raise ValueError("private-data unit has incomplete main membership")
        text_start = min(addresses)
        text_size = int(owner["regions"]["us"]["end"], 0) - int(owner["regions"]["us"]["start"], 0)
        offset = text_start - main[3]
        rom_offset = int(owner["regions"]["us"]["start"], 0)
        if offset < 0 or offset + text_size > len(backing) or backing[offset:offset + text_size] != rom[rom_offset:rom_offset + text_size]:
            raise ValueError("entire linked private-data source unit differs from US ROM")
        if unit.get("linked"):
            # Linked from the object: the image itself holds the section, so
            # the whole-ROM comparison of the build is its check. The manifest
            # entry stays as the contract of the focused proof.
            for record in unit["sections"]:
                expected_data(record, rom)
            print(f"{source}: data linked from the object ({sum(r['size'] for r in unit['sections'])} bytes); "
                  "checked by the ROM comparison")
            continue
        for record in unit["sections"]:
            s, payload = linked[record["output"]]
            address = int(record["vram"], 0)
            if (s[1:4] != (1, record["flags"] & ~2, address) or s[5] != record["size"]
                    or s[8] != record["alignment"] or payload != expected_data(record, rom)):
                raise ValueError("private-data INFO mapping differs from reviewed contract")
            offset = address - main[3]
            if offset < 0 or offset + len(payload) > len(backing) or backing[offset:offset + len(payload)] != payload:
                raise ValueError("original allocated backing differs from private data")
        bss = private_bss(unit)
        if bss is not None and not any(header[3] == bss[0] and header[5] == bss[1] and name != ".main_bss"
                                       for name, (header, _) in linked.items()):
            raise ValueError("private .bss is not at its reviewed placement")
        print(f"{source}: private data and entire {text_size}-byte linked unit match US ROM")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("action", choices=("linker", "verify"))
    parser.add_argument("--output", type=Path)
    parser.add_argument("--elf", type=Path)
    parser.add_argument("--source", action="append", default=[])
    args = parser.parse_args()
    try:
        if args.action == "linker":
            if args.output is None: parser.error("linker needs --output")
            linker(ROOT, args.output, args.source)
        else:
            if args.elf is None: parser.error("verify needs --elf")
            verify(ROOT, args.elf, args.source)
    except (ValueError, OSError, KeyError) as error:
        parser.exit(1, f"error: {error}\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
