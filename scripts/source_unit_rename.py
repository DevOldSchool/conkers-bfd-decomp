"""Path-only edits to the US GAME build inputs for rename-source-units."""

from __future__ import annotations

from collections import Counter
import json
from pathlib import Path
import re

from objdiff_original_asm import OWNED_TEXT_TAIL


def check_moves(root: Path, pairs: list[tuple[str, str]], registered: set[str]) -> dict[str, str]:
    """Require fresh, one-to-one object names even on a case-insensitive host."""
    moves = dict(pairs)
    if not moves or len(moves) != len(pairs):
        raise ValueError("each source must be specified exactly once")
    occupied = {Path(path).stem.casefold() for path in registered}
    for directory, extensions in (("src", {".c", ".s"}), ("build/game-integrated/us/src", {".o"})):
        occupied.update(path.stem.casefold() for path in (root / directory).rglob("*")
                        if path.suffix.lower() in extensions)
    for old, new in pairs:
        if not re.fullmatch(r"src/game/[A-Za-z]\w*\.c", old, re.ASCII) or old not in registered:
            raise ValueError(f"not a registered top-level GAME source: {old}")
        if not re.fullmatch(r"src/game/[a-z][a-z0-9]*(?:_[a-z0-9]+)*\.c", new):
            raise ValueError(f"expected src/game/<lower_snake_case>.c: {new}")
        stem = Path(new).stem
        if (stem in occupied or (root / new).exists() or (root / new).with_suffix(".s").exists()
                or (root / "build/game-integrated/us" / new).with_suffix(".o").exists()):
            raise ValueError(f"duplicate source or occupied object name: {stem}")
        occupied.add(stem)
    return moves


def source_text(text: str, old: str, new: str, reference: str, assembly: list[str]) -> str:
    """Only the review comment, maintained file references and pragma paths move."""
    header = f"Reviewed source unit: {old}"
    if (text.count("Reviewed source unit:") != 1 or f" * {header}" not in text.splitlines()
            or f" * Boundary evidence: {reference}" not in text.splitlines()):
        raise ValueError(f"stale source-unit header: {old}")
    text = text.replace(header, f"Reviewed source unit: {new}")
    if len(re.findall(r"^\s*#pragma\s+GLOBAL_ASM\b", text, re.M)) != len(assembly):
        raise ValueError(f"unexpected GLOBAL_ASM inventory: {old}")
    if assembly:
        text = text.replace(old[:-2] + ".s", new[:-2] + ".s")
        for symbol in assembly:
            pragma = f'#pragma GLOBAL_ASM("asm/nonmatchings/{Path(old).stem}/{symbol}.s")'
            if text.count(pragma) != 1:
                raise ValueError(f"missing retained pragma for {symbol}")
            text = text.replace(pragma, pragma.replace(f"/{Path(old).stem}/", f"/{Path(new).stem}/"))
    return text


def game_map(text: str, moves: dict[str, str], text_tails: dict[str, int]) -> str:
    """Rename code and any owned .text tail, retaining all original split offsets."""
    names = {old[4:-2]: new[4:-2] for old, new in moves.items()}
    stems = {Path(old).stem: Path(new).stem for old, new in moves.items()}
    selected = names.keys() | set(names.values())
    entries = re.compile(r"\s*-\s*\[0x[\da-fA-F]+,\s*c,\s*([\w/]+)\s*\]\s*")
    lines = text.splitlines(keepends=True)
    seen = Counter()
    pending = None
    for index, line in enumerate(lines):
        if not line.strip() or line.lstrip().startswith("#"):
            lines[index] = re.sub(r"\b(\w+)(?=\.o\b)", lambda m: stems.get(m[1], m[1]), line)
            continue
        if pending:
            tail = OWNED_TEXT_TAIL.fullmatch(line)
            if not tail or tail[2] != pending or int(tail[1], 16) != text_tails[pending]:
                raise ValueError(f"missing or inconsistent .text data tail for {pending}")
            lines[index] = line[:tail.start(2)] + names[pending] + line[tail.end(2):]
            pending = None
            continue
        entry = entries.fullmatch(line)
        if entry and entry[1] in names:
            name = entry[1]
            seen[name] += 1
            lines[index] = line[:entry.start(1)] + names[name] + line[entry.end(1):]
            if name in text_tails:
                pending = name
        elif selected.intersection(re.findall(r"\bgame/\w+", line.split("#", 1)[0])):
            raise ValueError(f"unexpected GAME map reference: {line.strip()}")
    if pending or seen != Counter(names.keys()):
        raise ValueError("expected one C map entry and any owned .text tail per selected source")
    return "".join(lines)


def linker_script(text: str, placements: re.Pattern, stems: dict[str, str], owners: list[dict],
                  objects: set[str]) -> tuple[str, dict[str, str]]:
    """Cross-check every affected INFO placement against the independent ownership map."""
    selected = stems.keys() | set(stems.values())
    expected = Counter()
    prefixes = {}
    for item in owners:
        for source in item["owner"].get("sources", []):
            stem = Path(source).stem
            if stem not in selected:
                continue
            if source != f"src/game/{stem}.c" or stem not in stems:
                raise ValueError(f"stale data owner: {source}")
            section = item["section"]
            expected[stem, int(item["address"], 0), section] += 1
            if section.startswith(".rodata."):
                prefix = section.split(".")[2].rsplit("_", 1)[0]
                if prefixes.setdefault(stem, prefix) != prefix:
                    raise ValueError(f"inconsistent split prefixes: {stem}")

    found = Counter((m[3], int(m[2], 16), m[4]) for m in placements.finditer(text) if m[3] in selected)
    selectors = re.findall(r"\*(\w+)\.o\(", text)
    if (found != expected or any(count != 1 for count in found.values())
            or Counter(s for s in selectors if s in selected) != Counter(s for s, _, _ in found)):
        raise ValueError("object selectors disagree with config/data/us.json")
    # ld's *foo.o also matches bar_foo.o. Do not silently capture another object.
    destinations = set(stems.values())
    for suffix in {stems.get(name, name) for name in selectors}:
        for obj in (objects if suffix in destinations else destinations):
            if obj != suffix and obj.endswith(suffix):
                raise ValueError(f"*{suffix}.o would also select {obj}.o")

    def replace(match: re.Match) -> str:
        return match[1] + stems.get(match[2], match[2])

    text = re.sub(r'(\*)(\w+)(?=\.o\()', replace, text)
    text = re.sub(r'(^ASSERT\(SIZEOF\(\.game_rodata_\w+\)[^"\n]*(?:\n[ \t]*)?")(\w+)(?= )',
                  replace, text, flags=re.M)
    return text, prefixes


def make_objects(text: str, stems: dict[str, str], variable: str, expected: set[str], extension: str) -> str:
    """Only rewrite the two explicit per-object lists, never arbitrary Make syntax."""
    matches = list(re.finditer(rf"^{variable} := (.*)$", text, re.M))
    if len(matches) != 1:
        raise ValueError(f"expected one definition of {variable}")
    match = matches[0]
    items = match[1].split()
    names = {item.removesuffix(extension) for item in items if item.endswith(extension)}
    if (len(names) != len(items) or names.intersection(stems) != expected
            or names.intersection(stems.values())):
        raise ValueError(f"inconsistent object list: {variable}")
    if not expected:
        return text
    updated = " ".join(stems.get(name, name) + extension for name in (item.removesuffix(extension) for item in items))
    return text[:match.start(1)] + updated + text[match.end(1):]


def split_layouts(text: str, stems: dict[str, str], prefixes: dict[str, str]) -> str:
    """Change just the object key. Keep the independent section prefix and every range."""
    pattern = re.compile(r"^    \('(\w+)', '(\w+)'\):", re.M)
    rows = [(unit, prefix) for unit, prefix in pattern.findall(text)
            if unit in stems or unit in stems.values()]
    if Counter(rows) != Counter(prefixes.items()):
        raise ValueError("split layout keys disagree with data owner sections")
    return pattern.sub(lambda m: f"    ('{stems.get(m[1], m[1])}', '{m[2]}'):", text)


def type_pins(text: str, moves: dict[str, str]) -> str:
    rows = json.loads(text)["pinned"]
    destinations = set(moves.values())
    if any(row["unit"] in destinations for row in rows):
        raise ValueError("stale destination path in type-audit pins")
    if not any(row["unit"] in moves for row in rows):
        return text
    for row in rows:
        row["unit"] = moves.get(row["unit"], row["unit"])
    rows.sort(key=lambda row: (row["unit"], row["subject"], row["declared"]))
    array = "[\n" + ",\n".join("    " + json.dumps(row) for row in rows) + "\n  ]"
    start = text.index("[", text.index('"pinned"'))
    _, end = json.JSONDecoder().raw_decode(text, start)
    return text[:start] + array + text[end:]


def global_owners(text: str, stems: dict[str, str]) -> str:
    """Preserve compact manifest formatting and the required sorted owner lists."""
    destinations = set(stems.values())

    def replace(match: re.Match) -> str:
        units = json.loads(match[2])
        if destinations.intersection(units if isinstance(units, list) else [units]):
            raise ValueError("stale destination in defined-globals manifest")
        if isinstance(units, list):
            units = sorted(stems.get(unit, unit) for unit in units)
        else:
            units = stems.get(units, units)
        return match[1] + json.dumps(units)

    return re.sub(r'("units?"\s*:\s*)("\w+"|\[[^]]*\])', replace, text)


def build_inputs(root: Path, moves: dict[str, str], maintained: set[str],
                 text_tails: dict[str, int], placements: re.Pattern) -> dict[Path, str]:
    """Prepare and validate the metadata changes before writing any file."""
    stems = {Path(old).stem: Path(new).stem for old, new in moves.items()}
    edits = {}
    original = {}

    def read(path: str) -> str:
        original[path] = (root / path).read_text(encoding="utf-8")
        return original[path]

    data = json.loads(read("config/data/us.json"))
    owners = data["owners"]["game"]
    objects = {stems.get(path.stem, path.stem) for path in (root / "src/game").rglob("*.c")}
    edits["config/game/us-rodata.ld"], prefixes = linker_script(
        read("config/game/us-rodata.ld"), placements, stems, owners, objects)
    for item in owners:
        sources = item["owner"].get("sources", [])
        sources[:] = [moves.get(source, source) for source in sources]
    edits["config/data/us.json"] = json.dumps(data, indent=2) + "\n"
    edits["config/game/us.yaml"] = game_map(read("config/game/us.yaml"), moves, text_tails)
    edits["config/type-audit-pinned.json"] = type_pins(read("config/type-audit-pinned.json"), moves)
    globals_file = "config/game/us-defined-globals.json"
    edits[globals_file] = global_owners(read(globals_file), stems)
    make = make_objects(read("Makefile"), stems, "GAME_SPLIT_RODATA_OBJS", set(prefixes), ".o")
    edits["Makefile"] = make_objects(make, stems, "GAME_MAINTAINED_ASM", maintained, "")
    layouts = "scripts/split_game_rodata.py"
    edits[layouts] = split_layouts(read(layouts), stems, prefixes)
    # These manifests contain exact source paths as string literals.
    literal = re.compile(r"""(?<=["'])(src/game/\w+\.c)(?=["'])""")
    for path in ("config/matching-mechanisms.json", "scripts/game_element_names.py", "scripts/objdiff_data_targets.py"):
        text = read(path)
        if set(moves.values()).intersection(literal.findall(text)):
            raise ValueError(f"stale destination path in {path}")
        edits[path] = literal.sub(lambda m: moves.get(m[1], m[1]), text)
    return {root / path: text for path, text in edits.items() if text != original[path]}
