#!/usr/bin/env python3
"""Count the US functions and globals that have a name in place of their address.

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
# `var` followed by an address: the unnamed data of the MP3 library.
GLOBAL_PLACEHOLDER = re.compile(r"(?:D_|B_|var)[0-9A-Fa-f]{8}")
JUMP_TABLE = re.compile(r"jtbl_[0-9A-Fa-f]{8}")  # made by the compiler: nothing to name
SYMBOL = re.compile(r"^(\w+)\s*=\s*0x([0-9A-Fa-f]+)\s*;(.*)$", re.M)
SOURCE_PLACEHOLDER = re.compile(r"\b[DB]_([0-9A-Fa-f]{8})\b")
COMMENT_OR_STRING = re.compile(r'"(?:\\.|[^"\\\n])*"|/\*.*?\*/|//[^\n]*', re.S)

BADGES = {"functions": "US Functions Named", "globals": "US Globals Named"}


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
                text = COMMENT_OR_STRING.sub(" ", path.read_text(encoding="utf-8", errors="replace"))
                unnamed.update(int(address, 16) for address in SOURCE_PLACEHOLDER.findall(text))
    named -= code
    return tally(len(named), len(named | (unnamed - code)))


def naming(root: Path, functions: list[dict[str, Any]]) -> dict[str, Any]:
    addresses = {int(entry["regions"]["us"]["vram"], 16) for entry in functions}
    return {"functions": count_functions(functions), "globals": count_globals(root, addresses)}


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
