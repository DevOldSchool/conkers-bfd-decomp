#!/usr/bin/env python3
"""Count US functions, globals and GAME files with descriptive names.

Everything comes from tracked files, so this needs no ROM and no build. SDK names
count as names: the figure says how much of the code reads by name, not how much
this project renamed. docs/progress.md gives the rules.
"""

from __future__ import annotations

import argparse
import json
import re
from pathlib import Path
from typing import Any, Iterable

ROOT = Path(__file__).resolve().parent.parent
SYMBOL_FILES = ("config/symbols/us.txt", "config/symbols/game-us.txt")
SOURCE_ROOTS = ("src", "include")
SOURCE_SUFFIXES = {".c", ".h", ".s"}

FUNCTION_PLACEHOLDER = re.compile(r"func_[0-9A-Fa-f]{8}")
GAME_FILE_PLACEHOLDER = re.compile(r"game_[0-9A-Fa-f]+\.c")
# `var` followed by an address: the unnamed data of the MP3 library.
GLOBAL_PLACEHOLDER = re.compile(r"(?:D_|B_|var)[0-9A-Fa-f]{8}")
JUMP_TABLE = re.compile(r"jtbl_[0-9A-Fa-f]{8}")  # made by the compiler: nothing to name
SYMBOL = re.compile(r"^(\w+)\s*=\s*0x([0-9A-Fa-f]+)\s*;(.*)$", re.M)
SOURCE_PLACEHOLDER = re.compile(r"\b[DB]_[0-9A-Fa-f]{8}\b")
COMMENT_OR_STRING = re.compile(r'"(?:\\.|[^"\\\n])*"|/\*.*?\*/|//[^\n]*', re.S)
ABSOLUTE = re.compile(r"^[ \t]*\.equ[ \t]+([DB]_[0-9A-Fa-f]{8})[ \t]*,[ \t]*"
                      r"(0[xX][0-9A-Fa-f]+|[1-9][0-9]*|0)[ \t]*$", re.M)
EXPORTED = re.compile(r"^[ \t]*\.(?:globl|global|weak)[ \t]+(.+)$", re.M)
CONDITIONAL = re.compile(r"\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)")

# PHYS_TO_K1 of the registers in PR/rcp.h. The badge checkout has no SDK
# submodule. See docs/evidence/names/hardware_init_and_registers_names.md.
# KSEG1 also maps RAM, so the segment alone cannot identify a register.
RCP_REGISTERS = {
    0xA4040010: "SP_STATUS_REG",
    0xA4300000: "MI_MODE_REG",
    0xA4300008: "MI_INTR_REG",
    0xA430000C: "MI_INTR_MASK_REG",
    0xA4400010: "VI_CURRENT_REG",
    0xA450000C: "AI_STATUS_REG",
    0xA4600000: "PI_DRAM_ADDR_REG",
    0xA4600010: "PI_STATUS_REG",
    0xA4800000: "SI_DRAM_ADDR_REG",
    0xA4800004: "SI_PIF_ADDR_RD64B_REG",
    0xA4800010: "SI_PIF_ADDR_WR64B_REG",
    0xA4800018: "SI_STATUS_REG",
}

BADGES = {
    "functions": "US Functions Named",
    "globals": "US Globals Named",
    "files": "US GAME Files Named",
}


def tally(named: int, total: int) -> dict[str, int]:
    return {"named": named, "total": total}


def count_functions(functions: Iterable[dict[str, Any]]) -> dict[str, Any]:
    overlays: dict[str, dict[str, int]] = {}
    for entry in functions:
        counts = overlays.setdefault(entry.get("overlay", "main"), tally(0, 0))
        counts["total"] += 1
        counts["named"] += not FUNCTION_PLACEHOLDER.fullmatch(entry["regions"]["us"]["symbol"])
    return {
        **tally(sum(c["named"] for c in overlays.values()), sum(c["total"] for c in overlays.values())),
        "overlays": overlays,
    }


def us_condition(directive: str, expression: str) -> bool | None:
    """Resolve only the profile switches set by compile_c.py. Keep unknown arms possible."""
    if directive == "else":
        return True
    text = expression.strip()
    if text in ("0", "1"):
        return text == "1"
    negate = directive == "ifndef" or text.startswith("!")
    text = re.sub(r"^!?\s*(?:defined\b\s*)?", "", text)
    if text.startswith("(") and text.endswith(")"):
        text = text[1:-1].strip()
    if text not in ("PROFILE_US", "PROFILE_EU"):
        return None
    return (text == "PROFILE_US") != negate


def us_source(text: str) -> Iterable[str]:
    """Yield active lines, including macro bodies that may contain the only address spelling."""
    # For each #if, remember whether the parent was active and whether
    # another arm can still be taken. An unknown condition allows both.
    stack: list[tuple[bool, bool]] = []
    active = True
    for line in text.splitlines():
        match = CONDITIONAL.match(line)
        if not match:
            if active:
                yield line
            continue
        directive, expression = match.groups()
        if directive == "endif":
            active, _ = stack.pop()
            continue
        if directive in ("elif", "else"):
            parent, possible = stack.pop()
        else:
            parent = possible = active
        condition = us_condition(directive, expression)
        stack.append((parent, possible and condition is not True))
        active = possible and condition is not False


def source_addresses(path: Path) -> set[int]:
    text = COMMENT_OR_STRING.sub(" ", path.read_text(encoding="utf-8", errors="replace"))
    if not SOURCE_PLACEHOLDER.search(text):
        return set()
    if path.suffix == ".s":
        # A local numeric .equ folds into its instructions. Do not remove
        # a linker alias, or a reference to the same address in another file.
        text = re.sub(r"#[^\n]*", "", text)
        constants = {name for name, value in ABSOLUTE.findall(text)
                     if int(name[2:], 16) == int(value, 0)}
        for exports in EXPORTED.findall(text):
            constants.difference_update(SOURCE_PLACEHOLDER.findall(exports))
        labels = set(SOURCE_PLACEHOLDER.findall(text)) - constants
    else:
        labels = {name for line in us_source(text) for name in SOURCE_PLACEHOLDER.findall(line)}
    return {int(name[2:], 16) for name in labels}


def count_globals(root: Path, function_addresses: set[int]) -> dict[str, int]:
    """Count addresses, so a global with both a name and an old D_ alias counts once, as named."""
    named: set[int] = set()
    unnamed: set[int] = set()
    code = set(function_addresses)
    for name in SYMBOL_FILES:
        path = root / name
        if not path.is_file():
            continue
        for symbol, address, notes in SYMBOL.findall(path.read_text(encoding="utf-8")):
            if "type:func" in notes:
                code.add(int(address, 16))
            elif GLOBAL_PLACEHOLDER.fullmatch(symbol):
                unnamed.add(int(address, 16))
            elif not JUMP_TABLE.fullmatch(symbol):
                named.add(int(address, 16))
    for directory in SOURCE_ROOTS:
        for path in sorted((root / directory).rglob("*")):
            if path.suffix in SOURCE_SUFFIXES and path.is_file():
                unnamed.update(source_addresses(path))
    excluded = code | RCP_REGISTERS.keys()
    return tally(len(named - excluded), len((named | unnamed) - excluded))


def count_game_files(source_units: Iterable[dict[str, Any]]) -> dict[str, int]:
    """Count each registered US GAME path once, including units backed by assembly."""
    files = {
        Path(unit["source"]) for unit in source_units
        if "us" in unit["regions"] and unit["source"].startswith("src/game/")
    }
    named = sum(not GAME_FILE_PLACEHOLDER.fullmatch(path.name) for path in files)
    return tally(named, len(files))


def naming(root: Path, functions: list[dict[str, Any]],
           source_units: Iterable[dict[str, Any]] | None = None) -> dict[str, Any]:
    if source_units is None:
        inventory = root / "progress/source_units.json"
        source_units = json.loads(inventory.read_text(encoding="utf-8"))["source_units"]
    addresses = {int(entry["regions"]["us"]["vram"], 16) for entry in functions}
    return {
        "functions": count_functions(functions),
        "globals": count_globals(root, addresses),
        "files": count_game_files(source_units),
    }


def share(counts: dict[str, int]) -> str:
    # Rounded down, so 100.00% means every one.
    hundredths = counts["named"] * 10000 // counts["total"] if counts["total"] else 0
    return f"{hundredths // 100}.{hundredths % 100:02d}%"


def describe(counts: dict[str, int]) -> str:
    return f"{counts['named']:,} / {counts['total']:,} ({share(counts)})"


def badge(kind: str, result: dict[str, Any]) -> dict[str, Any]:
    """A shields.io endpoint badge: https://shields.io/badges/endpoint-badge"""
    return {"schemaVersion": 1, "label": BADGES[kind], "message": share(result[kind]), "color": "blue"}


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--badges", type=Path, metavar="DIR", help="also write the README badge files to DIR")
    args = parser.parse_args()
    inventory = json.loads((ROOT / "progress/functions.json").read_text(encoding="utf-8"))
    result = naming(ROOT, inventory["functions"])
    for kind in BADGES:
        print(f"{kind}: {describe(result[kind])}")
    if args.badges:
        args.badges.mkdir(parents=True, exist_ok=True)
        for kind in BADGES:
            path = args.badges / f"naming-{kind}.json"
            path.write_text(json.dumps(badge(kind, result), indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
