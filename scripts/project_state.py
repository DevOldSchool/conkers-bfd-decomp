#!/usr/bin/env python3
"""Validate local ROM setup and generate progress for the active US target."""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import subprocess
import sys
from collections import Counter
from pathlib import Path
from typing import Any, Iterable, NamedTuple

import original_asm
import layout_check
import objdiff_snapshot
import source_unit_merge

ROOT = Path(__file__).resolve().parent.parent
ROMS_FILE = ROOT / "config" / "roms.json"
OVERLAYS_FILE = ROOT / "config" / "overlays.json"
FUNCTIONS_FILE = ROOT / "progress" / "functions.json"
SOURCE_UNITS_FILE = ROOT / "progress" / "source_units.json"
SUMMARY_FILE = ROOT / "build" / "progress" / "summary.json"
DOCUMENT_FILE = ROOT / "build" / "progress" / "progress.md"
LOCAL_SETUP_FILE = ROOT / ".conker" / "roms.json"
ROM_LINKS = {
    "us": ROOT / "roms" / "baserom.us.z64",
    "eu": ROOT / "roms" / "baserom.eu.z64",
}
TARGET_REGIONS = ("us",)
FUTURE_REGIONS = ("eu",)
KNOWN_REGIONS = TARGET_REGIONS + FUTURE_REGIONS
REGION_NAMES = {"us": "US", "eu": "EU/PAL"}
OVERLAYS = {"main": "Main ROM", "game": "Game overlay", "debugger": "Debugger overlay"}
STATES = {"raw_asm", "in_progress", "candidate", "matched", "blocked", "original_asm"}
SOURCE_UNIT_STATES = {"raw_asm", "in_progress", "candidate", "complete", "blocked"}
SOURCE_UNIT_INTEGRATIONS = {"raw_asm", "mixed", "c"}
BOUNDARY_EVIDENCE_KINDS = {"linker_map", "object_symbols", "structural_analysis"}
GLABEL_PATTERN = re.compile(r"^glabel\s+([A-Za-z_][A-Za-z0-9_]*)\s*$")
INSTRUCTION_PATTERN = re.compile(
    r"^\s*/\*\s*([0-9A-Fa-f]+)\s+([0-9A-Fa-f]+)\s+([0-9A-Fa-f]{8})\s*\*/\s*([A-Za-z.][A-Za-z0-9._]*)"
)
SUBSEGMENT_PATTERN = re.compile(
    r"^\s*-\s*\[(0x[0-9A-Fa-f]+),\s*(asm|hasm|c|lib|data)(?:,\s*([^\]]+))?\]\s*$"
)
DICT_SUBSEGMENT_PATTERN = re.compile(
    r"^\s*-\s*\{[^}]*\bstart:\s*(0x[0-9A-Fa-f]+),\s*"
    r"type:\s*(asm|hasm|c|lib|data)(?:,\s*name:\s*([^,}]+))?[^}]*\}\s*$"
)
BATCH_FINGERPRINT_INPUTS = (
    "Makefile",
    "config",
    "include",
    "lib",
    "progress",
    "scripts",
    "src",
    "toolchain",
    "tools",
)
DEFERRED_CANDIDATE_TAG = "CONKER_DEFERRED_CANDIDATE"


class ProjectStateError(RuntimeError):
    """Raised for configuration errors that contributors can correct."""


class AssemblyFunction(NamedTuple):
    """A bounded function recovered from generated raw assembly."""

    symbol: str
    offset: int
    vram: int
    end: int
    word_count: int
    shape: str


def load_json(path: Path) -> dict[str, Any]:
    try:
        return json.loads(path.read_text(encoding="utf-8"))
    except FileNotFoundError as error:
        raise ProjectStateError(f"missing required file: {path.relative_to(ROOT)}") from error
    except json.JSONDecodeError as error:
        raise ProjectStateError(f"invalid JSON in {path.relative_to(ROOT)}: {error}") from error


def write_json(path: Path, data: dict[str, Any]) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    content = json.dumps(data, indent=2, sort_keys=True) + "\n"
    path.write_text(content, encoding="utf-8")


def assembly_root(region: str, overlay: str) -> Path:
    """Return the independently generated raw-assembly root for one overlay."""

    if overlay in {"main", "debugger"}:
        return ROOT / "reference" / region / "asm"
    if overlay == "game":
        return ROOT / "reference" / "game" / region / "asm"
    raise ProjectStateError(f"unknown overlay: {overlay}")


def game_assembly_root(region: str) -> Path:
    return assembly_root(region, "game")


def parse_assembly_functions(region: str, overlay: str) -> list[AssemblyFunction]:
    """Return functions in file-offset order from generated raw assembly."""

    root = assembly_root(region, overlay)
    if not root.is_dir():
        preparation = (
            f"./conker _prepare-reference --profile {region}"
            if overlay != "game"
            else f"./conker game-asm --profile {region}"
        )
        raise ProjectStateError(
            f"missing {root.relative_to(ROOT)}; run {preparation} first"
        )

    discovered: list[tuple[str, int, int, list[str]]] = []
    for path in sorted(root.rglob("*.s")):
        current_symbol: str | None = None
        current_offset: int | None = None
        current_vram: int | None = None
        mnemonics: list[str] = []
        for line in path.read_text(encoding="utf-8").splitlines():
            label = GLABEL_PATTERN.match(line)
            if label:
                if current_symbol is not None and current_offset is not None and current_vram is not None:
                    discovered.append((current_symbol, current_offset, current_vram, mnemonics))
                current_symbol = label.group(1)
                current_offset = None
                current_vram = None
                mnemonics = []
                continue
            instruction = INSTRUCTION_PATTERN.match(line)
            if current_symbol is not None and instruction:
                if current_offset is None:
                    current_offset = int(instruction.group(1), 16)
                    current_vram = int(instruction.group(2), 16)
                mnemonics.append(instruction.group(4))
        if current_symbol is not None and current_offset is not None and current_vram is not None:
            discovered.append((current_symbol, current_offset, current_vram, mnemonics))

    if overlay == "main":
        # The full-ROM reference also contains separately loaded overlays.
        # Exclude them before assigning adjacent function endpoints. Keep the
        # bootstrap entry below the progress range's start discoverable.
        _, code_end = validate_code_ranges(load_json(OVERLAYS_FILE))[overlay][region]
        discovered = [item for item in discovered if item[1] < code_end]
    elif overlay == "debugger":
        ranges = validate_code_ranges(load_json(OVERLAYS_FILE)).get(overlay, {})
        if region not in ranges:
            raise ProjectStateError(f"no reviewed {region} debugger code range")
        code_start, code_end = ranges[region]
        discovered = [item for item in discovered if code_start <= item[1] < code_end]

    if not discovered:
        raise ProjectStateError(f"no functions found in {root.relative_to(ROOT)}")

    discovered.sort(key=lambda item: item[1])
    functions: list[AssemblyFunction] = []
    for index, (symbol, offset, vram, mnemonics) in enumerate(discovered):
        if index + 1 < len(discovered):
            end = discovered[index + 1][1]
        else:
            end = offset + max(len(mnemonics), 1) * 4
        shape = hashlib.sha1(" ".join(mnemonics).encode("utf-8")).hexdigest()[:10]
        functions.append(
            AssemblyFunction(
                symbol=symbol,
                offset=offset,
                vram=vram,
                end=end,
                word_count=len(mnemonics),
                shape=shape,
            )
        )
    return functions


def parse_game_functions(region: str) -> list[AssemblyFunction]:
    """Return game-overlay functions in file-offset order."""

    return parse_assembly_functions(region, "game")


def parse_main_functions(region: str) -> list[AssemblyFunction]:
    """Return main-executable functions in file-offset order."""

    return parse_assembly_functions(region, "main")


def format_range(start: int, end: int) -> str:
    return f"0x{start:X}:0x{end:X}"


def completed_source_path(source: str, overlay: str) -> str:
    """Mirror the entire src-relative path under src/done/."""

    if not source.startswith("src/") or not source.endswith(".c") or ".." in Path(source).parts:
        raise ProjectStateError(f"{source} is not a C source path below src/")
    if source.startswith("src/game/done/"):
        # Legacy integration misplaced main units in the game's done directory.
        relative = f"{overlay}/{source.removeprefix('src/game/done/')}"
    else:
        relative = source.removeprefix("src/").removeprefix("done/")
    return f"src/done/{relative}"


def nonmatching_asm_directory(source: str) -> Path:
    # Completed units retain the raw-reference location of their original source.
    if source.startswith("src/done/"):
        source = "src/" + source.removeprefix("src/done/")
    if source.startswith("src/debugger/"):
        # The existing full-ROM Splat build owns these US scaffold paths.
        return Path("asm/us/nonmatchings") / Path(source).relative_to("src").with_suffix("")
    source_path = Path(source)
    try:
        relative = source_path.relative_to("src/game").with_suffix("")
    except ValueError:
        relative = source_path.relative_to("src").with_suffix("")
    return Path("asm/nonmatchings") / relative


def nonmatching_asm_path(source: str, symbol: str) -> Path:
    return nonmatching_asm_directory(source) / f"{symbol}.s"


def global_asm_pragma(source: str, symbol: str) -> str:
    return f'#pragma GLOBAL_ASM("{nonmatching_asm_path(source, symbol)}")'


def matching_delimiter(content: str, start: int, opening: str, closing: str) -> int:
    """Find a balanced C delimiter while ignoring comments and literals."""

    depth = 0
    index = start
    state = "code"
    while index < len(content):
        char = content[index]
        following = content[index + 1] if index + 1 < len(content) else ""
        if state == "code":
            if char == "/" and following == "*":
                state = "block_comment"
                index += 2
                continue
            if char == "/" and following == "/":
                state = "line_comment"
                index += 2
                continue
            if char == '"':
                state = "string"
            elif char == "'":
                state = "character"
            elif char == opening:
                depth += 1
            elif char == closing:
                depth -= 1
                if depth == 0:
                    return index
        elif state == "block_comment" and char == "*" and following == "/":
            state = "code"
            index += 2
            continue
        elif state == "line_comment" and char == "\n":
            state = "code"
        elif state in {"string", "character"}:
            if char == "\\":
                index += 2
                continue
            if (state == "string" and char == '"') or (
                state == "character" and char == "'"
            ):
                state = "code"
        index += 1
    raise ProjectStateError("unterminated C delimiter while preserving deferred candidate")


def c_function_span(content: str, symbol: str) -> tuple[int, int]:
    """Locate one ordinary source-level C definition by symbol."""

    matches: list[tuple[int, int]] = []
    for match in re.finditer(rf"\b{re.escape(symbol)}\s*\(", content):
        opening_parenthesis = content.find("(", match.start())
        closing_parenthesis = matching_delimiter(
            content, opening_parenthesis, "(", ")"
        )
        body_start = closing_parenthesis + 1
        while body_start < len(content) and content[body_start].isspace():
            body_start += 1
        if body_start >= len(content) or content[body_start] != "{":
            continue
        body_end = matching_delimiter(content, body_start, "{", "}") + 1
        line_start = content.rfind("\n", 0, match.start()) + 1
        if not content[line_start:match.start()].strip():
            raise ProjectStateError(
                f"cannot preserve multiline return declaration for {symbol}"
            )
        if body_end < len(content) and content[body_end] == "\n":
            body_end += 1
        matches.append((line_start, body_end))
    if len(matches) != 1:
        raise ProjectStateError(
            f"expected exactly one C definition for {symbol}; found {len(matches)}"
        )
    return matches[0]


def work_item_function_span(
    content: str, identifier: str, regional_symbol: str | None = None
) -> tuple[int, int]:
    """Locate a work-item definition, including a profile macro alias."""

    candidates = [identifier]
    if regional_symbol is not None:
        candidates.insert(0, regional_symbol)
        alias_pattern = re.compile(
            rf"(?m)^\s*#\s*define\s+([A-Za-z_]\w*)\s+"
            rf"{re.escape(regional_symbol)}\s*$"
        )
        candidates.extend(match.group(1) for match in alias_pattern.finditer(content))
    for candidate in dict.fromkeys(candidates):
        try:
            return c_function_span(content, candidate)
        except ProjectStateError:
            continue
    expected = regional_symbol or identifier
    raise ProjectStateError(f"expected exactly one C definition for {expected}; found 0")


def deferred_candidate_markers(
    symbol: str, current_score: int | None = None
) -> tuple[str, str]:
    score = f" CURRENT ({current_score})" if current_score is not None else ""
    return (
        f"#if 0 /* {DEFERRED_CANDIDATE_TAG} {symbol}{score} */",
        f"#endif /* {DEFERRED_CANDIDATE_TAG} {symbol} */",
    )


def preserve_deferred_candidate(
    source: str,
    symbol: str,
    current_score: int | None,
    regional_symbol: str | None = None,
) -> tuple[Path, str, str]:
    """Disable the best C candidate in place and restore its raw-ASM pragma."""

    path = ROOT / source
    content = path.read_text(encoding="utf-8")
    pragma = global_asm_pragma(source, symbol)
    start_marker, end_marker = deferred_candidate_markers(symbol, current_score)
    marker_prefix = f"#if 0 /* {DEFERRED_CANDIDATE_TAG} {symbol}"
    if marker_prefix in content or end_marker in content:
        raise ProjectStateError(f"{symbol} already has a preserved deferred candidate")
    if pragma in content:
        raise ProjectStateError(
            f"{symbol} still uses GLOBAL_ASM; add the best C candidate before deferring it"
        )
    start, end = work_item_function_span(content, symbol, regional_symbol)
    candidate = content[start:end].rstrip("\n")
    replacement = (
        f"{start_marker}\n{candidate}\n{end_marker}\n{pragma}\n"
    )
    return path, content, content[:start] + replacement + content[end:]


def add_source_todo(
    content: str, symbol: str, ordered_symbols: list[str] | None = None
) -> str:
    """Return source text with a reopened function restored to its TODO header."""

    span = source_unit_header_span(content)
    if span is None:
        return content
    header = content[span[0] : span[1]]
    todo_line = f" * - {symbol}\n"
    if todo_line in header:
        return content
    unmatched_marker = " * Unmatched members use generated GLOBAL_ASM placeholders below.\n"
    if " * TODO: Implement these source-unit functions:\n" in header:
        marker = header.find(unmatched_marker)
        if marker < 0:
            raise ProjectStateError("reviewed source-unit TODO block lacks unmatched marker")
        insertion = marker
        if insertion >= 3 and header[insertion - 3 : insertion] == " *\n":
            insertion -= 3
        if ordered_symbols is not None and symbol in ordered_symbols:
            symbol_index = ordered_symbols.index(symbol)
            for match in re.finditer(r"^ \* - (\S+)\n", header, re.MULTILINE):
                existing = match.group(1)
                if (
                    existing in ordered_symbols
                    and ordered_symbols.index(existing) > symbol_index
                ):
                    insertion = match.start()
                    break
        header = header[:insertion] + todo_line + header[insertion:]
    else:
        closing = header.rfind(" */")
        if closing < 0:
            raise ProjectStateError("reviewed source-unit header lacks closing delimiter")
        block = (
            " *\n"
            " * TODO: Implement these source-unit functions:\n"
            f"{todo_line}"
            " *\n"
            f"{unmatched_marker}"
        )
        header = header[:closing] + block + header[closing:]
    return content[: span[0]] + header + content[span[1] :]


def restore_deferred_candidate(source: str, symbol: str) -> tuple[Path, str, str]:
    """Restore a preserved C candidate and remove its raw-ASM pragma."""

    path = ROOT / source
    content = path.read_text(encoding="utf-8")
    pragma = global_asm_pragma(source, symbol)
    _, end_marker = deferred_candidate_markers(symbol)
    marker_pattern = re.compile(
        rf"#if 0 /\* {re.escape(DEFERRED_CANDIDATE_TAG)} "
        rf"{re.escape(symbol)}(?: CURRENT \(\d+\))? \*/"
    )
    marker_match = marker_pattern.search(content)
    if marker_match is None:
        raise ProjectStateError(f"{symbol} lacks a preserved deferred candidate")
    start = marker_match.start()
    candidate_start = marker_match.end()
    if content[candidate_start:candidate_start + 1] == "\n":
        candidate_start += 1
    marker_start = content.find(end_marker, candidate_start)
    if marker_start < 0:
        raise ProjectStateError(f"{symbol} has an unterminated deferred candidate")
    candidate = content[candidate_start:marker_start].rstrip("\n")
    block_end = marker_start + len(end_marker)
    if content[block_end:block_end + 1] == "\n":
        block_end += 1
    if content[block_end:block_end + len(pragma)] != pragma:
        raise ProjectStateError(
            f"{symbol} deferred candidate is not followed by its GLOBAL_ASM pragma"
        )
    block_end += len(pragma)
    if content[block_end:block_end + 1] == "\n":
        block_end += 1
    return path, content, content[:start] + candidate + "\n" + content[block_end:]


def replace_deferred_candidate(
    source: str,
    symbol: str,
    candidate: str,
    current_score: int,
    regional_symbol: str | None = None,
) -> tuple[Path, str, str]:
    """Replace one preserved candidate and its score without activating it."""

    if current_score <= 0:
        raise ProjectStateError("deferred candidate score must be positive")
    candidate = candidate.strip() + "\n"
    function_start, function_end = work_item_function_span(
        candidate, symbol, regional_symbol
    )
    if candidate[:function_start].strip() or candidate[function_end:].strip():
        raise ProjectStateError(
            f"replacement for {symbol} must contain exactly one C definition"
        )

    path = ROOT / source
    content = path.read_text(encoding="utf-8")
    pragma = global_asm_pragma(source, symbol)
    _, end_marker = deferred_candidate_markers(symbol)
    marker_pattern = re.compile(
        rf"#if 0 /\* {re.escape(DEFERRED_CANDIDATE_TAG)} "
        rf"{re.escape(symbol)}(?: CURRENT \(\d+\))? \*/"
    )
    marker_match = marker_pattern.search(content)
    if marker_match is None:
        raise ProjectStateError(f"{symbol} lacks a preserved deferred candidate")
    old_end_marker = content.find(end_marker, marker_match.end())
    if old_end_marker < 0:
        raise ProjectStateError(f"{symbol} has an unterminated deferred candidate")
    block_end = old_end_marker + len(end_marker)
    after = content[block_end:]
    newline = "\r\n" if "\r\n" in content else "\n"
    if not after.startswith(newline + pragma):
        raise ProjectStateError(
            f"{symbol} deferred candidate is not followed by its GLOBAL_ASM pragma"
        )
    normalized_candidate = candidate.rstrip("\n").replace("\n", newline)
    start_marker, new_end_marker = deferred_candidate_markers(symbol, current_score)
    replacement = (
        start_marker + newline + normalized_candidate + newline + new_end_marker
    )
    return (
        path,
        content,
        content[: marker_match.start()] + replacement + content[block_end:],
    )


def source_unit_header_span(content: str) -> tuple[int, int] | None:
    """Locate the reviewed-source-unit block comment, if present."""

    marker = content.find("Reviewed source unit:")
    if marker < 0:
        return None
    start = content.rfind("/*", 0, marker)
    end = content.find("*/", marker)
    if start < 0 or end < 0:
        raise ProjectStateError("reviewed source-unit header is not a complete block comment")
    return start, end + 2


def source_unit_header_follows_includes(content: str) -> bool:
    """Return whether the reviewed-source-unit block immediately follows includes."""

    span = source_unit_header_span(content)
    if span is None:
        return True
    lines = content.splitlines(keepends=True)
    header_line = content.count("\n", 0, span[0])
    include_lines = [
        index for index, line in enumerate(lines) if line.startswith("#include ")
    ]
    if not include_lines:
        return header_line == 0
    last_include = include_lines[-1]
    return (
        header_line == last_include + 2
        and lines[last_include + 1].strip() == ""
    )


def normalize_source_unit_header(content: str) -> str:
    """Move a reviewed-source-unit block directly below the include block."""

    span = source_unit_header_span(content)
    if span is None or source_unit_header_follows_includes(content):
        return content
    lines = content.splitlines(keepends=True)
    start_line = content.count("\n", 0, span[0])
    end_line = content.count("\n", 0, span[1] - 1) + 1
    header = lines[start_line:end_line]
    del lines[start_line:end_line]
    while start_line < len(lines) and not lines[start_line].strip():
        del lines[start_line]

    include_lines = [
        index for index, line in enumerate(lines) if line.startswith("#include ")
    ]
    insertion = include_lines[-1] + 1 if include_lines else 0
    while insertion < len(lines) and not lines[insertion].strip():
        del lines[insertion]
    lines[insertion:insertion] = ["\n", *header, "\n"] if include_lines else [*header, "\n"]
    return "".join(lines)


def normalize_source_unit_headers() -> None:
    """Normalize every reviewed C source header without changing its contents."""

    changed: list[Path] = []
    for path in sorted((ROOT / "src").rglob("*.c")):
        content = path.read_text(encoding="utf-8")
        normalized = normalize_source_unit_header(content)
        if normalized == content:
            continue
        path.write_text(normalized, encoding="utf-8")
        changed.append(path)
    print(f"Normalized reviewed source-unit headers in {len(changed)} file(s).")


def file_sha1(path: Path) -> str:
    digest = hashlib.sha1()
    with path.open("rb") as source:
        for chunk in iter(lambda: source.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def validate_rom_config(config: dict[str, Any]) -> None:
    profiles = config.get("profiles")
    if config.get("schema_version") != 1 or not isinstance(profiles, dict):
        raise ProjectStateError("config/roms.json must use schema_version 1 and a profiles object")
    if set(profiles) != set(KNOWN_REGIONS):
        raise ProjectStateError("config/roms.json must define exactly the us and eu profiles")
    for region in KNOWN_REGIONS:
        profile = profiles[region]
        if not isinstance(profile, dict):
            raise ProjectStateError(f"ROM profile '{region}' must be an object")
        sha1 = profile.get("sha1")
        if sha1 is not None and (not isinstance(sha1, str) or len(sha1) != 40):
            raise ProjectStateError(f"ROM profile '{region}' has an invalid sha1")
        size = profile.get("size_bytes")
        if not isinstance(size, int) or size <= 0:
            raise ProjectStateError(f"ROM profile '{region}' requires a positive size_bytes")
        expected_status = "active" if region in TARGET_REGIONS else "future"
        if profile.get("status") != expected_status:
            raise ProjectStateError(
                f"ROM profile '{region}' must have status '{expected_status}'"
            )


def validate_code_ranges(config: dict[str, Any]) -> dict[str, dict[str, tuple[int, int]]]:
    """Validate and normalize the byte ranges used by progress reporting."""

    configured = config.get("overlays")
    if config.get("schema_version") != 1 or not isinstance(configured, dict):
        raise ProjectStateError("config/overlays.json must use schema_version 1 and an overlays object")
    if not {"main", "game"}.issubset(configured):
        raise ProjectStateError("config/overlays.json must define progress ranges for main and game")

    ranges: dict[str, dict[str, tuple[int, int]]] = {}
    for overlay in OVERLAYS:
        if overlay not in configured:
            continue
        raw_ranges = configured[overlay].get("code_ranges")
        required = set(TARGET_REGIONS if overlay == "debugger" else KNOWN_REGIONS)
        if (not isinstance(raw_ranges, dict) or not required.issubset(raw_ranges)
                or set(raw_ranges) - set(KNOWN_REGIONS)):
            raise ProjectStateError(f"{overlay} must define its reviewed regional code ranges")
        ranges[overlay] = {}
        for region in raw_ranges:
            raw_range = raw_ranges[region]
            if not isinstance(raw_range, dict):
                raise ProjectStateError(f"{overlay}/{region} code range must be an object")
            try:
                start = int(raw_range["start"], 0)
                end = int(raw_range["end"], 0)
            except (KeyError, TypeError, ValueError) as error:
                raise ProjectStateError(
                    f"{overlay}/{region} code range needs hexadecimal start and end"
                ) from error
            if start < 0 or end <= start:
                raise ProjectStateError(f"{overlay}/{region} code range must be non-empty")
            ranges[overlay][region] = (start, end)
    return ranges


def is_complete(entry: dict[str, Any]) -> bool:
    """Return whether a function matches every currently active target."""

    return all(entry["regions"][region]["state"] == "matched" for region in TARGET_REGIONS)


def validate_region_keys(regions: Any, owner: str) -> dict[str, Any]:
    """Require active targets while allowing preserved future-region metadata."""

    if not isinstance(regions, dict):
        raise ProjectStateError(f"{owner} must have a regions object")
    missing = set(TARGET_REGIONS) - set(regions)
    unknown = set(regions) - set(KNOWN_REGIONS)
    if missing:
        raise ProjectStateError(f"{owner} is missing active region entries: {', '.join(sorted(missing))}")
    if unknown:
        raise ProjectStateError(f"{owner} has unknown region entries: {', '.join(sorted(unknown))}")
    return regions


def source_unit_alignment(overlay: str) -> int:
    """Return the mapped image's minimum reviewed source-boundary alignment."""

    return 8 if overlay == "debugger" else 16


def profile_map_path(region: str, overlay: str) -> Path:
    if overlay not in OVERLAYS:
        raise ProjectStateError(f"unknown overlay: {overlay}")
    directory = "game" if overlay == "game" else "profiles"
    return ROOT / "config" / directory / f"{region}.yaml"


def mapped_subsegments(region: str, overlay: str) -> list[tuple[int, str, str | None]]:
    """Read the checked-in map entries that determine object boundaries."""

    path = profile_map_path(region, overlay)
    entries: list[tuple[int, str, str | None]] = []
    for line in path.read_text(encoding="utf-8").splitlines():
        match = SUBSEGMENT_PATTERN.match(line) or DICT_SUBSEGMENT_PATTERN.match(line)
        if match:
            name = match.group(3).strip() if match.group(3) else None
            entries.append((int(match.group(1), 0), match.group(2), name))
    if overlay == "debugger":
        ranges = validate_code_ranges(load_json(OVERLAYS_FILE)).get(overlay, {})
        if region not in ranges:
            return []
        start, end = ranges[region]
        entries = [entry for entry in entries if start <= entry[0] <= end]
    return entries


def mapped_library_text_ranges(
    code_ranges: dict[str, dict[str, tuple[int, int]]],
) -> dict[str, dict[str, list[tuple[int, int]]]]:
    """Return executable ranges supplied by archives in the canonical build map."""

    ranges: dict[str, dict[str, list[tuple[int, int]]]] = {
        overlay: {region: [] for region in code_ranges[overlay]} for overlay in code_ranges
    }
    for overlay in code_ranges:
        for region in code_ranges[overlay]:
            code_start, code_end = code_ranges[overlay][region]
            map_path = profile_map_path(region, overlay)
            if not map_path.is_file():
                continue
            entries = mapped_subsegments(region, overlay)
            for index, (start, kind, name) in enumerate(entries):
                if kind != "lib" or name is None:
                    continue
                fields = [field.strip() for field in name.split(",")]
                # RSP has a separate ISA and payload ledger; preserve CPU progress.
                if fields[0] == "librsp":
                    continue
                if len(fields) < 3 or fields[-1] != ".text":
                    continue
                if start < code_start or start >= code_end:
                    raise ProjectStateError(
                        f"{overlay}/{region} library .text start 0x{start:X} falls outside "
                        f"the tracked code range {format_range(code_start, code_end)}"
                    )
                end = code_end
                for next_start, _, _ in entries[index + 1 :]:
                    if next_start > start:
                        end = min(next_start, code_end)
                        break
                if end <= start:
                    raise ProjectStateError(
                        f"{overlay}/{region} library .text at 0x{start:X} has no positive range"
                    )
                ranges[overlay][region].append((start, end))
    return ranges


def reference_subsegments(region: str, overlay: str) -> list[tuple[int, str, str | None]]:
    """Read the independent raw map, materializing game C/archive ranges as ASM."""

    if overlay == "game":
        return [
            (offset, "asm", None) if kind in {"c", "lib"} else (offset, kind, name)
            for offset, kind, name in mapped_subsegments(region, overlay)
        ]
    elif overlay in {"main", "debugger"}:
        content = (ROOT / "config" / "reference" / f"{region}.yaml").read_text(encoding="utf-8")
    else:
        raise ProjectStateError(f"unknown overlay: {overlay}")
    entries: list[tuple[int, str, str | None]] = []
    for line in content.splitlines():
        match = SUBSEGMENT_PATTERN.match(line) or DICT_SUBSEGMENT_PATTERN.match(line)
        if match:
            name = match.group(3).strip() if match.group(3) else None
            entries.append((int(match.group(1), 0), match.group(2), name))
    if overlay == "debugger":
        ranges = validate_code_ranges(load_json(OVERLAYS_FILE)).get(overlay, {})
        if region not in ranges:
            return []
        start, end = ranges[region]
        entries = [entry for entry in entries if start <= entry[0] <= end]
    return entries


def validate_integrated_source_mapping(
    source: str,
    unit_regions: dict[str, Any],
    members: list[dict[str, Any]],
) -> None:
    """Require a completed unit to exist and own its exact active C-map range."""

    source_path = ROOT / source
    if not source_path.is_file():
        raise ProjectStateError(f"completed source unit does not exist: {source}")
    overlays = {member.get("overlay", "main") for member in members}
    if len(overlays) != 1:
        raise ProjectStateError(f"{source} cannot span multiple overlays")
    overlay = overlays.pop()
    mapped_name = source.removeprefix("src/").removesuffix(".c")
    for region in TARGET_REGIONS:
        start = int(unit_regions[region]["start"], 0)
        end = int(unit_regions[region]["end"], 0)
        alignment = source_unit_alignment(overlay)
        if start % alignment or end % alignment:
            raise ProjectStateError(f"{source}/{region} C range must use {alignment}-byte object boundaries")
        entries = mapped_subsegments(region, overlay)
        if (start, "c", mapped_name) not in entries:
            raise ProjectStateError(
                f"{source}/{region} is integrated but is not mapped as C at 0x{start:X}"
            )
        _, code_end = validate_code_ranges(load_json(OVERLAYS_FILE))[overlay][region]
        offsets = {offset for offset, _, _ in entries}
        if end != code_end and end not in offsets:
            raise ProjectStateError(
                f"{source}/{region} is integrated but has no map boundary at 0x{end:X}"
            )


def source_unit_work_state(members: list[dict[str, Any]]) -> str:
    if all(is_complete(member) for member in members):
        return "candidate"
    if any(
        member["regions"][region]["state"] in {"in_progress", "candidate", "matched"}
        for member in members
        for region in TARGET_REGIONS
    ):
        return "in_progress"
    return "raw_asm"


def validate_functions(data: dict[str, Any]) -> list[dict[str, Any]]:
    if data.get("schema_version") != 1 or not isinstance(data.get("functions"), list):
        raise ProjectStateError("progress/functions.json must use schema_version 1 and a functions array")
    identifiers: set[str] = set()
    functions: list[dict[str, Any]] = data["functions"]
    for entry in functions:
        identifier = entry.get("symbol")
        if not isinstance(identifier, str) or not identifier:
            raise ProjectStateError("each function needs a non-empty symbol")
        if identifier in identifiers:
            raise ProjectStateError(f"duplicate function symbol: {identifier}")
        identifiers.add(identifier)
        if entry.get("overlay", "main") not in OVERLAYS:
            raise ProjectStateError(f"{identifier} has an invalid overlay")
        regions = validate_region_keys(entry.get("regions"), identifier)
        for region in regions:
            result = regions[region]
            if not isinstance(result, dict) or result.get("state") not in STATES:
                raise ProjectStateError(f"{identifier}/{region} has an invalid state")
            region_symbol = result.get("symbol")
            if not isinstance(region_symbol, str) or not region_symbol:
                raise ProjectStateError(f"{identifier}/{region} needs a non-empty region symbol")
            vram = result.get("vram")
            if not isinstance(vram, str) or not vram.startswith("0x"):
                raise ProjectStateError(f"{identifier}/{region} needs a hexadecimal vram address")
            size_bytes = result.get("size_bytes")
            if size_bytes is not None and (
                not isinstance(size_bytes, int) or isinstance(size_bytes, bool) or size_bytes <= 0
            ):
                raise ProjectStateError(f"{identifier}/{region} size_bytes must be a positive integer")
            if result["state"] == "matched":
                evidence = result.get("evidence")
                if not isinstance(evidence, dict) or evidence.get("current_differences") != 0:
                    raise ProjectStateError(
                        f"{identifier}/{region} is matched but lacks zero-difference evidence"
                    )
                for key in ("rom_sha1", "verified_revision"):
                    if not isinstance(evidence.get(key), str) or not evidence[key]:
                        raise ProjectStateError(f"{identifier}/{region} evidence needs {key}")
        blocked = entry.get("blocked")
        blocked_regions = [
            region for region in TARGET_REGIONS
            if regions[region]["state"] == "blocked"
        ]
        if blocked_regions:
            if len(blocked_regions) != len(TARGET_REGIONS):
                raise ProjectStateError(f"{identifier} must be blocked in every active region")
            if not isinstance(blocked, dict) or not isinstance(blocked.get("reason"), str) or not blocked["reason"].strip():
                raise ProjectStateError(f"{identifier} blocked metadata needs a reason")
            if not isinstance(blocked.get("recorded_revision"), str) or not blocked["recorded_revision"]:
                raise ProjectStateError(f"{identifier} blocked metadata needs recorded_revision")
        elif blocked is not None:
            raise ProjectStateError(f"{identifier} has blocked metadata but is not blocked")
        deferred = entry.get("deferred")
        if deferred is not None:
            if blocked is not None:
                raise ProjectStateError(f"{identifier} cannot be blocked and deferred")
            if not isinstance(deferred, dict):
                raise ProjectStateError(f"{identifier} deferred metadata must be an object")
            reason = deferred.get("reason")
            if not isinstance(reason, str) or not reason.strip():
                raise ProjectStateError(f"{identifier} deferred metadata needs a reason")
            revision = deferred.get("recorded_revision")
            if not isinstance(revision, str) or not revision:
                raise ProjectStateError(
                    f"{identifier} deferred metadata needs recorded_revision"
                )
            if deferred.get("candidate_preserved") is not True:
                raise ProjectStateError(
                    f"{identifier} deferred metadata must confirm candidate_preserved"
                )
            current_score = deferred.get("current_score")
            if current_score is not None and (
                not isinstance(current_score, int)
                or isinstance(current_score, bool)
                or current_score <= 0
            ):
                raise ProjectStateError(
                    f"{identifier} deferred metadata current_score must be a positive integer"
                )
            if is_complete(entry):
                raise ProjectStateError(f"matched function {identifier} cannot be deferred")
        try:
            original_asm.validate_metadata(entry)
        except ValueError as error:
            raise ProjectStateError(f"{identifier}: {error}") from error
    return functions


def validate_source_units(
    data: dict[str, Any],
    functions: list[dict[str, Any]],
    *,
    archive_replacements: frozenset[str] = frozenset(),
    allow_legacy_done_paths: bool = False,
) -> list[dict[str, Any]]:
    if data.get("schema_version") != 1 or not isinstance(data.get("source_units"), list):
        raise ProjectStateError("progress/source_units.json must use schema_version 1 and a source_units array")
    functions_by_symbol = {entry["symbol"]: entry for entry in functions}
    seen_sources: set[str] = set()
    units: list[dict[str, Any]] = data["source_units"]
    for unit in units:
        source = unit.get("source")
        if not isinstance(source, str) or not source.startswith("src/") or source in seen_sources:
            raise ProjectStateError("each source unit needs a unique source path under src/")
        seen_sources.add(source)
        names = unit.get("functions")
        if not isinstance(names, list) or not names or any(name not in functions_by_symbol for name in names):
            raise ProjectStateError(f"{source} must list one or more registered functions")
        if any(functions_by_symbol[name].get("source") != source for name in names):
            raise ProjectStateError(f"{source} must own every function it lists")
        integration = unit.get("integration")
        if integration not in SOURCE_UNIT_INTEGRATIONS:
            raise ProjectStateError(f"{source} integration must be raw_asm, mixed, or c")
        regions = validate_region_keys(unit.get("regions"), source)
        member_regions = [set(functions_by_symbol[name]["regions"]) for name in names]
        if any(not set(regions).issubset(available) for available in member_regions):
            raise ProjectStateError(f"{source} region entries must be available for every function it owns")
        for region in regions:
            result = regions[region]
            if not isinstance(result, dict) or result.get("state") not in SOURCE_UNIT_STATES:
                raise ProjectStateError(f"{source}/{region} has an invalid source-unit state")
            for key in ("start", "end"):
                if not isinstance(result.get(key), str) or not result[key].startswith("0x"):
                    raise ProjectStateError(f"{source}/{region} needs hexadecimal {key}")
        complete = all(regions[region]["state"] == "complete" for region in TARGET_REGIONS)
        boundary_evidence = unit.get("boundary_evidence")
        if boundary_evidence is not None:
            if not isinstance(boundary_evidence, dict):
                raise ProjectStateError(f"{source} boundary_evidence must be an object")
            unknown_evidence = set(boundary_evidence) - set(KNOWN_REGIONS)
            if unknown_evidence:
                raise ProjectStateError(
                    f"{source} has boundary evidence for unknown regions: "
                    f"{', '.join(sorted(unknown_evidence))}"
                )
            for region, evidence in boundary_evidence.items():
                if not isinstance(evidence, dict) or evidence.get("kind") not in BOUNDARY_EVIDENCE_KINDS:
                    raise ProjectStateError(f"{source}/{region} has invalid boundary evidence kind")
                if evidence.get("reviewed") is not True:
                    raise ProjectStateError(f"{source}/{region} boundary evidence is not reviewed")
                reference = evidence.get("reference")
                if not isinstance(reference, str) or not reference.strip():
                    raise ProjectStateError(f"{source}/{region} boundary evidence needs a reference")
        members = [functions_by_symbol[name] for name in names]
        overlays = {member.get("overlay", "main") for member in members}
        completed_path = len(overlays) == 1 and source.startswith("src/done/")
        if completed_path:
            try:
                validate_registration_source("src/" + source.removeprefix("src/done/"), next(iter(overlays)))
            except ProjectStateError:
                completed_path = False
        legacy_path = allow_legacy_done_paths and source.startswith("src/game/done/")
        if complete and (integration != "c" or not (completed_path or legacy_path)):
            raise ProjectStateError(f"{source} is complete only after C integration under src/done/ with an overlay-compatible source path")
        if complete and not all(is_complete(member) for member in members):
            raise ProjectStateError(f"{source} is complete but has an unfinished function")
        if integration == "c" and not complete:
            raise ProjectStateError(f"{source} uses C integration but is not complete")
        if integration == "mixed" and (complete or source.startswith(("src/done/", "src/game/done/"))):
            raise ProjectStateError(f"{source} mixed integration must remain outside src/done/")
        if integration in {"mixed", "c"}:
            missing_evidence = [
                region
                for region in TARGET_REGIONS
                if not isinstance(boundary_evidence, dict) or region not in boundary_evidence
            ]
            if missing_evidence:
                raise ProjectStateError(
                    f"{source} is integrated but lacks reviewed boundary evidence for "
                    f"{', '.join(missing_evidence)}"
                )
            # Retirement validates the exact archive extent and untouched source
            # below; its map has already transitioned from C to a library entry.
            if source not in archive_replacements:
                validate_integrated_source_mapping(source, regions, members)
        source_path = ROOT / source
        if source_path.is_file():
            source_content = source_path.read_text(encoding="utf-8")
            if not source_unit_header_follows_includes(source_content):
                raise ProjectStateError(
                    f"{source} reviewed source-unit header must immediately follow its includes"
                )
            stale_placeholders = [
                member["symbol"]
                for member in members
                if is_complete(member)
                and global_asm_pragma(source, member["symbol"]) in source_content
            ]
            if stale_placeholders:
                raise ProjectStateError(
                    f"{source} still uses GLOBAL_ASM for matched functions: "
                    + ", ".join(stale_placeholders)
                )
    return units


def validate_deferred_candidate_sources(functions: list[dict[str, Any]]) -> None:
    """Require every deferred inventory record to retain a resumable source block."""

    for function in functions:
        if not function.get("deferred"):
            continue
        source = function.get("source")
        if not isinstance(source, str) or not source:
            raise ProjectStateError(
                f"deferred function {function['symbol']} needs an assigned source"
            )
        try:
            restore_deferred_candidate(source, function["symbol"])
        except FileNotFoundError as error:
            raise ProjectStateError(
                f"deferred function {function['symbol']} source does not exist: {source}"
            ) from error


def validate_blocked_raw_sources(functions: list[dict[str, Any]]) -> None:
    """A skipped raw item must retain its canonical assembly placeholder."""

    for function in functions:
        if not function.get("blocked"):
            continue
        source = function.get("source")
        if not isinstance(source, str) or not source:
            raise ProjectStateError(f"blocked function {function['symbol']} needs an assigned source")
        path = ROOT / source
        if not path.is_file():
            raise ProjectStateError(f"blocked function {function['symbol']} source does not exist: {source}")
        pragma = global_asm_pragma(source, function["regions"][TARGET_REGIONS[0]]["symbol"])
        if pragma not in path.read_text(encoding="utf-8"):
            raise ProjectStateError(f"blocked function {function['symbol']} must retain {pragma}")


def validate_project(*, original_asm_refresh: str | Iterable[str] | None = None) -> tuple[dict[str, Any], list[dict[str, Any]]]:
    roms = load_json(ROMS_FILE)
    functions = load_json(FUNCTIONS_FILE)
    validate_rom_config(roms)
    validate_code_ranges(load_json(OVERLAYS_FILE))
    validated_functions = validate_functions(functions)
    # Only the explicitly named refresh items may carry a stale text hash.
    refreshing = ({original_asm_refresh} if isinstance(original_asm_refresh, str)
                  else set(original_asm_refresh or ()))
    classified = {entry["symbol"] for entry in validated_functions
                  if entry["regions"]["us"]["state"] == "original_asm"}
    if original_asm_refresh is not None and (not refreshing or not refreshing <= classified):
        raise ProjectStateError("refresh requires an already classified original assembly span")
    validate_deferred_candidate_sources(validated_functions)
    validate_blocked_raw_sources(validated_functions)
    for function in validated_functions:
        if function.get("original_asm"):
            try:
                if function["symbol"] in refreshing:
                    original_asm.validate_source(ROOT, function, allow_stale_hash=True)
                else:
                    original_asm.validate_source(ROOT, function)
            except ValueError as error:
                raise ProjectStateError(f"{function['symbol']}: {error}") from error
    validate_source_units(load_json(SOURCE_UNITS_FILE), validated_functions)
    return roms, validated_functions


def merged_size(ranges: list[tuple[int, int]]) -> int:
    """Return the union size so accidental overlapping inventory cannot inflate progress."""

    total = 0
    current_start: int | None = None
    current_end: int | None = None
    for start, end in sorted(ranges):
        if current_start is None:
            current_start, current_end = start, end
        elif start > current_end:
            total += current_end - current_start
            current_start, current_end = start, end
        else:
            current_end = max(current_end, end)
    if current_start is not None and current_end is not None:
        total += current_end - current_start
    return total


def percentage(matched: int, total: int) -> float:
    return round((matched / total) * 100, 6) if total else 0.0


def code_progress(
    functions: list[dict[str, Any]],
    source_units: list[dict[str, Any]],
    code_ranges: dict[str, dict[str, tuple[int, int]]],
    library_ranges: dict[str, dict[str, list[tuple[int, int]]]] | None = None,
) -> dict[str, Any]:
    """Count matched functions, source units, and archive text against executable bytes."""

    functions_by_symbol = {entry["symbol"]: entry for entry in functions}
    library_ranges = library_ranges or {}
    source_unit_ranges: dict[str, dict[str, list[tuple[int, int]]]] = {
        overlay: {region: [] for region in KNOWN_REGIONS} for overlay in code_ranges
    }
    complete_unit_ranges: dict[str, dict[str, list[tuple[int, int]]]] = {
        overlay: {region: [] for region in KNOWN_REGIONS} for overlay in code_ranges
    }

    for unit in source_units:
        members = [functions_by_symbol[name] for name in unit["functions"]]
        overlay = members[0].get("overlay", "main")
        if any(member.get("overlay", "main") != overlay for member in members):
            raise ProjectStateError(f"{unit['source']} cannot span multiple overlays")
        for region in KNOWN_REGIONS:
            if region not in unit["regions"]:
                continue
            start = int(unit["regions"][region]["start"], 0)
            end = int(unit["regions"][region]["end"], 0)
            range_start, range_end = code_ranges[overlay][region]
            if start < range_start or end > range_end or end <= start:
                raise ProjectStateError(
                    f"{unit['source']}/{region} range {format_range(start, end)} falls outside "
                    f"the {overlay} code range {format_range(range_start, range_end)}"
                )
            source_unit_ranges[overlay][region].append((start, end))
            region_matched = all(
                member.get("regions", {}).get(region, {}).get("state") == "matched"
                for member in members
            )
            if region_matched:
                complete_unit_ranges[overlay][region].append((start, end))

    library_text_bytes: dict[str, dict[str, int]] = {
        overlay: {region: 0 for region in KNOWN_REGIONS} for overlay in code_ranges
    }
    for overlay in code_ranges:
        for region in code_ranges[overlay]:
            range_start, range_end = code_ranges[overlay][region]
            archive_ranges = library_ranges.get(overlay, {}).get(region, [])
            for start, end in archive_ranges:
                if start < range_start or end > range_end or end <= start:
                    raise ProjectStateError(
                        f"{overlay}/{region} library range {format_range(start, end)} falls "
                        f"outside the tracked code range {format_range(range_start, range_end)}"
                    )
                if any(
                    start < unit_end and unit_start < end
                    for unit_start, unit_end in source_unit_ranges[overlay][region]
                ):
                    raise ProjectStateError(
                        f"{overlay}/{region} library range {format_range(start, end)} overlaps "
                        "a tracked source unit"
                    )
            library_text_bytes[overlay][region] = merged_size(archive_ranges)

    matched_function_bytes: dict[str, dict[str, int]] = {
        overlay: {region: 0 for region in KNOWN_REGIONS} for overlay in code_ranges
    }
    for region in KNOWN_REGIONS:
        sizes = active_function_sizes(functions, source_units, region)
        for entry in functions:
            region_record = entry.get("regions", {}).get(region)
            if region_record is None or region_record["state"] != "matched":
                continue
            symbol = entry["symbol"]
            if symbol not in sizes:
                raise ProjectStateError(
                    f"cannot determine matched byte count for {symbol}/{region}"
                )
            overlay = entry.get("overlay", "main")
            matched_function_bytes[overlay][region] += sizes[symbol]

    overlay_results: dict[str, dict[str, Any]] = {}
    region_results = {
        region: {
            "matched_bytes": 0,
            "fully_matched_source_unit_bytes": 0,
            "library_text_bytes": 0,
            "total_bytes": 0,
        }
        for region in KNOWN_REGIONS
    }
    matched_total = 0
    complete_unit_total = 0
    byte_total = 0
    for overlay in code_ranges:
        overlay_matched = 0
        overlay_complete_units = 0
        overlay_total = 0
        overlay_regions: dict[str, dict[str, Any]] = {}
        for region in code_ranges[overlay]:
            start, end = code_ranges[overlay][region]
            total = end - start
            archive_bytes = library_text_bytes[overlay][region]
            matched = matched_function_bytes[overlay][region] + archive_bytes
            complete_units = merged_size(complete_unit_ranges[overlay][region]) + archive_bytes
            if matched > total or complete_units > total:
                raise ProjectStateError(
                    f"matched {overlay}/{region} bytes exceed the tracked code range"
                )
            if region in TARGET_REGIONS:
                overlay_matched += matched
                overlay_complete_units += complete_units
                overlay_total += total
            region_results[region]["matched_bytes"] += matched
            region_results[region]["fully_matched_source_unit_bytes"] += complete_units
            region_results[region]["library_text_bytes"] += archive_bytes
            region_results[region]["total_bytes"] += total
            overlay_regions[region] = {
                "matched_bytes": matched,
                "fully_matched_source_unit_bytes": complete_units,
                "library_text_bytes": archive_bytes,
                "total_bytes": total,
                "percentage": percentage(matched, total),
                "fully_matched_source_unit_percentage": percentage(complete_units, total),
            }
        overlay_results[overlay] = {
            "matched_bytes": overlay_matched,
            "fully_matched_source_unit_bytes": overlay_complete_units,
            "library_text_bytes": sum(
                library_text_bytes[overlay][region] for region in TARGET_REGIONS
            ),
            "total_bytes": overlay_total,
            "percentage": percentage(overlay_matched, overlay_total),
            "fully_matched_source_unit_percentage": percentage(
                overlay_complete_units, overlay_total
            ),
            "regions": overlay_regions,
        }
        matched_total += overlay_matched
        complete_unit_total += overlay_complete_units
        byte_total += overlay_total

    for values in region_results.values():
        values["percentage"] = percentage(values["matched_bytes"], values["total_bytes"])
        values["fully_matched_source_unit_percentage"] = percentage(
            values["fully_matched_source_unit_bytes"], values["total_bytes"]
        )
    return {
        "matched_bytes": matched_total,
        "fully_matched_source_unit_bytes": complete_unit_total,
        "library_text_bytes": sum(
            library_text_bytes[overlay][region]
            for overlay in code_ranges
            for region in TARGET_REGIONS
        ),
        "total_bytes": byte_total,
        "percentage": percentage(matched_total, byte_total),
        "fully_matched_source_unit_percentage": percentage(
            complete_unit_total, byte_total
        ),
        "overlays": overlay_results,
        "regions": region_results,
    }


def summary(functions: list[dict[str, Any]]) -> dict[str, Any]:
    per_region: dict[str, dict[str, int]] = {}
    for region in TARGET_REGIONS:
        counts = Counter(entry["regions"][region]["state"] for entry in functions)
        per_region[region] = {state: counts.get(state, 0) for state in sorted(STATES)}
    target_matched = sum(is_complete(entry) for entry in functions)
    source_units = validate_source_units(load_json(SOURCE_UNITS_FILE), functions)
    assigned_functions = {
        identifier for unit in source_units for identifier in unit["functions"]
    }
    code_ranges = validate_code_ranges(load_json(OVERLAYS_FILE))
    bytes_result = code_progress(
        functions,
        source_units,
        code_ranges,
        mapped_library_text_ranges(code_ranges),
    )
    complete_units = sum(
        all(unit["regions"][region]["state"] == "complete" for region in TARGET_REGIONS)
        for unit in source_units
    )
    overlays: dict[str, dict[str, int]] = {}
    for overlay in code_ranges:
        members = [entry for entry in functions if entry.get("overlay", "main") == overlay]
        overlays[overlay] = {
            "known_functions": len(members),
            "target_matched": sum(is_complete(entry) for entry in members),
        }
    return {
        "schema_version": 1,
        "active_regions": list(TARGET_REGIONS),
        "future_regions": list(FUTURE_REGIONS),
        "known_functions": len(functions),
        "target_matched": target_matched,
        "target_original_asm": sum(bool(entry.get("original_asm")) for entry in functions),
        "target_remaining": len(functions) - target_matched,
        "source_units": len(source_units),
        "mixed_source_units": sum(unit["integration"] == "mixed" for unit in source_units),
        "unassigned_functions": sum(
            entry["symbol"] not in assigned_functions for entry in functions
        ),
        "complete_source_units": complete_units,
        "code_bytes": bytes_result,
        "overlays": overlays,
        "regions": per_region,
    }


def render_markdown(result: dict[str, Any]) -> str:
    lines = [
        "# Decompilation progress",
        "",
        "This file is generated by `./conker progress render`; do not edit it manually.",
        "",
        *objdiff_snapshot.render_status(result.get('objdiff', objdiff_snapshot.inventory_only())),
        "## Canonical inventory (separate from objdiff)",
        "",
        "Counts from the canonical inventories. The objdiff figure above is the only progress percentage.",
        "",
        f"- Known functions: **{result['known_functions']}**",
        "- Active target: **North America (US)**",
        "- Future target: **Europe/PAL (not counted)**",
        f"- Matched for active target: **{result['target_matched']}**",
        f"- Verified original assembly (excluded from C matches): **{result['target_original_asm']}**",
        f"- Remaining: **{result['target_remaining']}**",
        f"- Deferred candidate records: **{result['regions']['us']['candidate']}** (disabled C; no objdiff credit).",
        f"- Completed source units: **{result['complete_source_units']} / {result['source_units']}**",
        f"- Mixed C/ASM source units in the canonical build: **{result['mixed_source_units']}**",
        f"- Functions awaiting reviewed source-unit boundaries: **{result['unassigned_functions']}**",
        "- Matched function bytes for active target: "
        f"**{result['code_bytes']['matched_bytes']:,} / {result['code_bytes']['total_bytes']:,}**",
        "- Fully matched source-unit bytes: "
        f"**{result['code_bytes']['fully_matched_source_unit_bytes']:,} / "
        f"{result['code_bytes']['total_bytes']:,}**",
        "- Archive-backed library text bytes included above: "
        f"**{result['code_bytes']['library_text_bytes']:,}**",
        "",
        "| Region | Raw ASM | In progress | Candidate | Matched | Blocked | Verified original ASM |",
        "| --- | ---: | ---: | ---: | ---: | ---: | ---: |",
    ]
    for region in TARGET_REGIONS:
        counts = result["regions"][region]
        lines.append(
            "| {name} | {raw} | {progress} | {candidate} | {matched} | {blocked} | {original} |".format(
                name=REGION_NAMES[region],
                raw=counts["raw_asm"],
                progress=counts["in_progress"],
                candidate=counts["candidate"],
                matched=counts["matched"],
                blocked=counts["blocked"],
                original=counts["original_asm"],
            )
        )
    lines.extend(
        [
            "",
            "| Region | Matched function bytes | Fully matched source-unit bytes | Total code bytes |",
            "| --- | ---: | ---: | ---: |",
        ]
    )
    for region in KNOWN_REGIONS:
        values = result["code_bytes"]["regions"][region]
        lines.append(
            f"| {REGION_NAMES[region]} | {values['matched_bytes']:,} | "
            f"{values['fully_matched_source_unit_bytes']:,} | "
            f"{values['total_bytes']:,} |"
        )
    lines.extend(
        [
            "",
            "| Area | Known functions | Matched for active target | Matched function bytes | Fully matched source-unit bytes | Total bytes |",
            "| --- | ---: | ---: | ---: | ---: | ---: |",
        ]
    )
    for overlay, counts in result["overlays"].items():
        byte_counts = result["code_bytes"]["overlays"][overlay]
        lines.append(
            f"| {OVERLAYS[overlay]} | {counts['known_functions']} | {counts['target_matched']} | "
            f"{byte_counts['matched_bytes']:,} | "
            f"{byte_counts['fully_matched_source_unit_bytes']:,} | "
            f"{byte_counts['total_bytes']:,} |"
        )
    lines.extend(
        [
            "",
            "A function inventory entry is matched when its US record has zero-difference evidence.",
            "Each regional byte total credits functions with independent zero-difference evidence for that region, including C functions in mixed C/`GLOBAL_ASM` source units, plus executable `.text` ranges supplied by verified archives in the canonical build map.",
            "Fully matched source-unit bytes credit a reviewed regional range only after every function in that unit matches, and also include those archive-backed `.text` ranges as complete source objects.",
            "EU/PAL inventory figures are informational for the inactive future target; no verified EU objdiff report is claimed.",
            "A source unit is complete only after reviewed boundary evidence, every listed US function is matched, and the unit is integrated as C under `src/done/`, preserving its original path relative to `src/`.",
            "",
        ]
    )
    return "\n".join(lines)


def progress_contents(functions: list[dict[str, Any]], *, inventory_only: bool = False) -> dict[Path, str]:
    """Render local views deterministically for fixed inventory/snapshot inputs."""

    result = summary(functions)
    result['objdiff'] = (objdiff_snapshot.inventory_only() if inventory_only
                         else objdiff_snapshot.read_status(ROOT))
    return {
        SUMMARY_FILE: json.dumps(result, indent=2, sort_keys=True) + "\n",
        DOCUMENT_FILE: render_markdown(result),
    }


def progress(args: argparse.Namespace) -> None:
    _, functions = validate_project()
    contents = progress_contents(functions, inventory_only=args.check or getattr(args, 'inventory_only', False))
    if args.render:
        write_progress(contents)
        print("Updated " + ", ".join(str(path.relative_to(ROOT)) for path in contents))
        print("Local report: build/progress/progress.md (ignored; do not commit).")
    elif args.check:
        # Validate inputs and exercise every renderer even in a fresh checkout.
        # Local snapshots can be absent or old; they are not acceptance evidence.
        print("Canonical progress and report rendering are valid (local files are not checked).")
    else:
        print(contents[DOCUMENT_FILE], end="")


def write_progress(contents: dict[Path, str]) -> None:
    for path, content in contents.items():
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(content, encoding="utf-8")


def render_progress(functions: list[dict[str, Any]]) -> None:
    """Refresh ignored local views after an inventory change.

    Transaction snapshots use the same output constants, including rollback
    when no local report existed before the transaction.
    """

    write_progress(progress_contents(functions))


def remove_source_todo(source: str, symbol: str) -> bool:
    """Remove one exact matched symbol from a reviewed source-unit TODO header."""

    path = ROOT / source
    if not path.is_file():
        return False
    lines = path.read_text(encoding="utf-8").splitlines(keepends=True)
    if not remove_source_todo_lines(lines, symbol):
        return False
    path.write_text("".join(lines), encoding="utf-8")
    return True


def remove_source_todo_lines(lines: list[str], symbol: str) -> bool:
    """Drop one TODO entry in place, removing the block once it is empty."""

    todo_start = next(
        (
            index
            for index, line in enumerate(lines)
            if "TODO: Implement these source-unit functions:" in line
        ),
        None,
    )
    if todo_start is None:
        return False
    todo_end = next(
        (
            index
            for index in range(todo_start + 1, len(lines))
            if "Unmatched members use generated GLOBAL_ASM placeholders below."
            in lines[index]
        ),
        None,
    )
    if todo_end is None:
        return False
    expected = f" * - {symbol}"
    matches = [
        index
        for index in range(todo_start + 1, todo_end)
        if lines[index].rstrip("\r\n") == expected
    ]
    if len(matches) != 1:
        return False
    del lines[matches[0]]
    todo_end = next(
        index
        for index in range(todo_start + 1, len(lines))
        if "Unmatched members use generated GLOBAL_ASM placeholders below."
        in lines[index]
    )
    if not any(
        lines[index].startswith(" * - ")
        for index in range(todo_start + 1, todo_end)
    ):
        block_start = todo_start
        if todo_start > 0 and lines[todo_start - 1].rstrip("\r\n") == " *":
            block_start -= 1
        del lines[block_start : todo_end + 1]
    return True


def mark_matched(args: argparse.Namespace) -> None:
    """Record independently verified zero-difference evidence for one work item."""

    roms = load_json(ROMS_FILE)
    validate_rom_config(roms)
    functions_data = load_json(FUNCTIONS_FILE)
    source_units_data = load_json(SOURCE_UNITS_FILE)
    functions = validate_functions(functions_data)
    units = validate_source_units(source_units_data, functions)

    function = next((entry for entry in functions if entry["symbol"] == args.symbol), None)
    if function is None:
        raise ProjectStateError(f"unknown work-item ID: {args.symbol}")
    region = function["regions"].get(args.profile)
    if region is None:
        raise ProjectStateError(f"{args.symbol} is not registered for the {args.profile} profile")
    source_unit = next(
        (
            unit
            for unit in units
            if unit["source"] == function.get("source") and args.symbol in unit["functions"]
        ),
        None,
    )
    region["state"] = "matched"
    region["evidence"] = {
        "current_differences": 0,
        "rom_sha1": roms["profiles"][args.profile]["sha1"],
        "verified_revision": "working-tree",
    }
    function.pop("deferred", None)
    if source_unit is not None:
        unit_region = source_unit["regions"][args.profile]
        unit_members = [
            entry for entry in functions if entry["symbol"] in source_unit["functions"]
        ]
        owned_symbols = {
            entry["symbol"]
            for entry in functions
            if entry.get("source") == source_unit["source"]
        }
        # Rechecking a member must preserve a previously validated C integration.
        # Raw and mixed units still require their separate integration transition.
        if not (
            source_unit["integration"] == "c"
            and unit_region["state"] == "complete"
            and set(source_unit["functions"]) == owned_symbols
            and all(is_complete(member) for member in unit_members)
        ):
            unit_region["state"] = source_unit_work_state(unit_members)

    validated_functions = validate_functions(functions_data)
    validate_source_units(source_units_data, validated_functions)
    source_todo_updated = bool(function.get("source")) and remove_source_todo(
        function["source"], args.symbol
    )
    write_json(FUNCTIONS_FILE, functions_data)
    if source_unit is not None:
        write_json(SOURCE_UNITS_FILE, source_units_data)
    render_progress(validated_functions)
    print(
        f"Marked {args.symbol}/{args.profile} as matched; updated "
        f"{FUNCTIONS_FILE.relative_to(ROOT)}, "
        + (f"{SOURCE_UNITS_FILE.relative_to(ROOT)}, " if source_unit is not None else "")
        + (f"{function['source']}, " if source_todo_updated else "")
        + f"{SUMMARY_FILE.relative_to(ROOT)} "
        + f"and {DOCUMENT_FILE.relative_to(ROOT)}."
    )


def verify_original_asm(args: argparse.Namespace) -> None:
    """Verify retained ROM assembly, optionally recording a separate classification."""
    refresh = bool(getattr(args, "refresh", False))
    if refresh and (args.check or args.reason or args.evidence_reference):
        raise ProjectStateError("--refresh preserves classification and cannot combine with --check, --reason or --evidence-reference")
    refresh_with = list(getattr(args, "refresh_with", None) or [])
    if refresh_with and not refresh:
        raise ProjectStateError("--refresh-with requires --refresh")
    _, functions = (validate_project(original_asm_refresh=[args.symbol, *refresh_with])
                    if refresh else validate_project())
    function = next((entry for entry in functions if entry["symbol"] == args.symbol), None)
    if function is None:
        raise ProjectStateError(f"unknown work-item ID: {args.symbol}")
    state = function["regions"]["us"]["state"]
    if state not in {"raw_asm", "blocked", "original_asm"} or function.get("deferred"):
        raise ProjectStateError("original assembly classification requires retained, non-deferred raw ASM")
    if args.proof_output:
        output = Path(args.proof_output).resolve()
        if not output.is_relative_to((ROOT / "build").resolve()):
            raise ProjectStateError("original assembly proof must be written under build/")
        try:
            evidence = (original_asm.verify(ROOT, function, refresh=True) if refresh
                        else original_asm.verify(ROOT, function))
        except (ValueError, OSError, subprocess.CalledProcessError) as error:
            raise ProjectStateError(f"{args.symbol}: original assembly verification failed: {error}") from error
        output.parent.mkdir(parents=True, exist_ok=True)
        write_json(output, {"symbol": args.symbol, "evidence": evidence})
        print(f"{args.symbol}: assembled full-span US ROM proof saved")
        return
    if args.check and state != "original_asm":
        raise ProjectStateError(f"{args.symbol} is not classified as verified original assembly")
    if not args.check and not refresh:
        if not args.reason or not args.reason.strip() or not args.evidence_reference:
            raise ProjectStateError("classification requires --reason and --evidence-reference")
        reference = (ROOT / args.evidence_reference).resolve()
        if not reference.is_relative_to(ROOT.resolve()) or not reference.is_file():
            raise ProjectStateError("classification requires an existing repository evidence document")
    try:
        if not args.proof:
            raise ValueError("use ./conker verify-original-asm to assemble a fresh proof")
        evidence = original_asm.read_proof(ROOT, function, Path(args.proof))
        if refresh:
            original_asm.require_unchanged_span(function, evidence)
    except (ValueError, OSError, subprocess.CalledProcessError) as error:
        raise ProjectStateError(f"{args.symbol}: original assembly verification failed: {error}") from error
    if args.check:
        if evidence != function["regions"]["us"]["evidence"]:
            raise ProjectStateError(f"{args.symbol}: original assembly evidence is stale")
    else:
        if not refresh:
            function.pop("blocked", None)
            function["original_asm"] = {"reason": args.reason.strip(),
                                        "reference": reference.relative_to(ROOT.resolve()).as_posix(),
                                        "recorded_revision": "working-tree"}
        function["regions"]["us"].update(state="original_asm", evidence=evidence)
        data = {"schema_version": 1, "functions": functions}
        validate_functions(data)
        original_asm.validate_source(ROOT, function)
        paths = [FUNCTIONS_FILE, SUMMARY_FILE, DOCUMENT_FILE]
        previous = {path: path.read_bytes() if path.exists() else None for path in paths}
        try:
            write_json(FUNCTIONS_FILE, data)
            render_progress(functions)
        except Exception:
            for path, content in previous.items():
                if content is None:
                    path.unlink(missing_ok=True)
                else:
                    path.write_bytes(content)
            raise
    print(f"{args.symbol}: VERIFIED_ORIGINAL_ASM (full US ROM span; excluded from C matches)")


def block_raw_function(args: argparse.Namespace) -> None:
    """Transactionally skip a raw item that cannot enter the C candidate loop."""

    functions_data = load_json(FUNCTIONS_FILE)
    functions = validate_functions(functions_data)
    function = next((entry for entry in functions if entry["symbol"] == args.symbol), None)
    if function is None:
        raise ProjectStateError(f"unknown work-item ID: {args.symbol}")
    if function.get("deferred") or function.get("blocked"):
        raise ProjectStateError(f"{args.symbol} is already deferred or blocked")
    if any(function["regions"][region]["state"] != "raw_asm" for region in TARGET_REGIONS):
        raise ProjectStateError(f"{args.symbol} must be raw_asm in every active region")
    reason = args.reason.strip()
    if not reason:
        raise ProjectStateError("block-raw requires a non-empty reason")
    source = function.get("source")
    if not isinstance(source, str) or not source:
        raise ProjectStateError(f"{args.symbol} needs an assigned source")
    source_path = ROOT / source
    if not source_path.is_file():
        raise ProjectStateError(f"{args.symbol} source does not exist: {source}")
    pragma = global_asm_pragma(source, function["regions"][TARGET_REGIONS[0]]["symbol"])
    if pragma not in source_path.read_text(encoding="utf-8"):
        raise ProjectStateError(f"{args.symbol} must retain {pragma}")
    function["blocked"] = {"reason": reason, "recorded_revision": "working-tree"}
    for region in TARGET_REGIONS:
        function["regions"][region]["state"] = "blocked"
    validated_functions = validate_functions(functions_data)
    validate_blocked_raw_sources(validated_functions)
    write_json(FUNCTIONS_FILE, functions_data)
    render_progress(validated_functions)
    print(f"Blocked raw {args.symbol}; preserved {source} unchanged: {reason}")


def unblock_raw_function(args: argparse.Namespace) -> None:
    """Return a previously skipped raw item to manual selection."""

    functions_data = load_json(FUNCTIONS_FILE)
    functions = validate_functions(functions_data)
    function = next((entry for entry in functions if entry["symbol"] == args.symbol), None)
    if function is None:
        raise ProjectStateError(f"unknown work-item ID: {args.symbol}")
    if not function.get("blocked"):
        raise ProjectStateError(f"{args.symbol} is not blocked")
    validate_blocked_raw_sources([function])
    function.pop("blocked")
    for region in TARGET_REGIONS:
        function["regions"][region]["state"] = "raw_asm"
    validated_functions = validate_functions(functions_data)
    write_json(FUNCTIONS_FILE, functions_data)
    render_progress(validated_functions)
    print(f"Unblocked raw {args.symbol}; returned it to manual selection")


def defer_function(args: argparse.Namespace) -> None:
    """Temporarily remove a stubborn raw-ASM item from automatic selection."""

    original_inventory = FUNCTIONS_FILE.read_bytes()
    functions_data = load_json(FUNCTIONS_FILE)
    functions = validate_functions(functions_data)
    function = next((entry for entry in functions if entry["symbol"] == args.symbol), None)
    if function is None:
        raise ProjectStateError(f"unknown work-item ID: {args.symbol}")
    if is_complete(function):
        raise ProjectStateError(f"matched function {args.symbol} cannot be deferred")
    deferrable_states = {"raw_asm", "in_progress", "candidate"}
    if not all(
        function["regions"][region]["state"] in deferrable_states
        for region in TARGET_REGIONS
    ):
        raise ProjectStateError(
            f"{args.symbol} must be unfinished in every active region before it can be deferred"
        )
    reason = args.reason.strip()
    if not reason:
        raise ProjectStateError("defer requires a non-empty reason")
    proof = getattr(args, "layout_failure_proof", None)
    if args.score < 0 or (args.score == 0 and proof is None):
        raise ProjectStateError("defer requires a positive score or verified layout-failure proof")
    if args.score > 0 and proof is not None:
        raise ProjectStateError("layout-failure proof applies only to an exact focused candidate")
    source = function.get("source")
    if not isinstance(source, str) or not source:
        raise ProjectStateError(f"{args.symbol} needs an assigned source before deferral")
    receipt = None
    if proof is not None:
        proof_path = Path(proof)
        if not proof_path.is_absolute():
            proof_path = ROOT / proof_path
        try:
            receipt = layout_check.validate_failure_proof(ROOT, proof_path, function, "us")
        except (ValueError, OSError, KeyError, TypeError, ZeroDivisionError) as error:
            raise ProjectStateError(f"invalid layout-failure proof: {error}") from error
    source_path, old_source, deferred_source = preserve_deferred_candidate(
        source,
        args.symbol,
        args.score if args.score > 0 else None,
        function["regions"][TARGET_REGIONS[0]]["symbol"],
    )
    if receipt is not None and hashlib.sha256(old_source.encode("utf-8")).hexdigest() != receipt["source_sha256"]:
        raise ProjectStateError("candidate source changed after layout proof validation")
    function["deferred"] = {
        "reason": reason,
        "recorded_revision": "working-tree",
        "candidate_preserved": True,
    }
    if args.score > 0:
        function["deferred"]["current_score"] = args.score
    else:
        function["deferred"]["layout_failure"] = {
            "focused_current_differences": 0,
            "source_sha256": receipt["source_sha256"],
            "object_sha256": receipt["object_sha256"],
            "reason": receipt["error"],
        }
    for region in TARGET_REGIONS:
        function["regions"][region]["state"] = "raw_asm"
    validate_functions(functions_data)
    try:
        source_path.write_text(deferred_source, encoding="utf-8")
        write_json(FUNCTIONS_FILE, functions_data)
    except Exception:
        source_path.write_text(old_source, encoding="utf-8")
        FUNCTIONS_FILE.write_bytes(original_inventory)
        raise
    print(f"Deferred {args.symbol}; preserved its C candidate in {source}: {reason}")


def resume_function(args: argparse.Namespace) -> None:
    """Return a deferred item to automatic selection."""

    functions_data = load_json(FUNCTIONS_FILE)
    functions = validate_functions(functions_data)
    function = next((entry for entry in functions if entry["symbol"] == args.symbol), None)
    if function is None:
        raise ProjectStateError(f"unknown work-item ID: {args.symbol}")
    if "deferred" not in function:
        raise ProjectStateError(f"{args.symbol} is not deferred")
    source = function.get("source")
    if not isinstance(source, str) or not source:
        raise ProjectStateError(f"{args.symbol} needs an assigned source before resume")
    source_path, old_source, resumed_source = restore_deferred_candidate(
        source, args.symbol
    )
    function.pop("deferred")
    validate_functions(functions_data)
    source_path.write_text(resumed_source, encoding="utf-8")
    try:
        write_json(FUNCTIONS_FILE, functions_data)
    except Exception:
        source_path.write_text(old_source, encoding="utf-8")
        raise
    print(
        f"Resumed {args.symbol}; restored its C candidate and made it eligible "
        "for next --ready again."
    )


def update_deferred_function(args: argparse.Namespace) -> None:
    """Transactionally retain a strictly better measured deferred candidate."""

    functions_data = load_json(FUNCTIONS_FILE)
    functions = validate_functions(functions_data)
    function = next((entry for entry in functions if entry["symbol"] == args.symbol), None)
    if function is None:
        raise ProjectStateError(f"unknown work-item ID: {args.symbol}")
    deferred = function.get("deferred")
    if not isinstance(deferred, dict):
        raise ProjectStateError(f"{args.symbol} is not deferred")
    old_score = deferred.get("current_score")
    if not isinstance(old_score, int) or isinstance(old_score, bool):
        raise ProjectStateError(f"{args.symbol} has no recorded deferred score")
    if args.score <= 0 or args.score >= old_score:
        raise ProjectStateError(
            f"replacement score must improve CURRENT ({old_score}); got CURRENT ({args.score})"
        )
    reason = args.reason.strip()
    if not reason:
        raise ProjectStateError("update-deferred requires a non-empty reason")
    candidate_path = Path(args.candidate)
    if not candidate_path.is_absolute():
        candidate_path = ROOT / candidate_path
    candidate_path = candidate_path.resolve()
    if not candidate_path.is_relative_to(ROOT.resolve()) or not candidate_path.is_file():
        raise ProjectStateError("update-deferred candidate must be a file inside the repository")
    source = function.get("source")
    if not isinstance(source, str) or not source:
        raise ProjectStateError(f"{args.symbol} needs an assigned source")
    source_path, old_source, updated_source = replace_deferred_candidate(
        source,
        args.symbol,
        candidate_path.read_text(encoding="utf-8"),
        args.score,
        function["regions"][TARGET_REGIONS[0]]["symbol"],
    )
    function["deferred"] = {
        "reason": reason,
        "current_score": args.score,
        "recorded_revision": "working-tree",
        "candidate_preserved": True,
    }
    validate_functions(functions_data)
    source_path.write_text(updated_source, encoding="utf-8")
    try:
        validate_deferred_candidate_sources(functions)
        write_json(FUNCTIONS_FILE, functions_data)
    except Exception:
        source_path.write_text(old_source, encoding="utf-8")
        raise
    print(
        f"Updated deferred {args.symbol} from CURRENT ({old_score}) to "
        f"CURRENT ({args.score}); preserved the better candidate in {source}."
    )


def apply_permutation_function(args: argparse.Namespace) -> None:
    """Apply a container-generated exact permutation from the writable build tree."""

    original_functions_content = FUNCTIONS_FILE.read_text(encoding="utf-8")
    functions_data = load_json(FUNCTIONS_FILE)
    functions = validate_functions(functions_data)
    function = next((entry for entry in functions if entry["symbol"] == args.symbol), None)
    if function is None:
        raise ProjectStateError(f"unknown work-item ID: {args.symbol}")
    if is_complete(function):
        raise ProjectStateError(f"matched function {args.symbol} cannot be permuted")
    source = function.get("source")
    if not isinstance(source, str) or not source:
        raise ProjectStateError(f"{args.symbol} needs an assigned source")

    candidate_path = Path(args.candidate)
    if not candidate_path.is_absolute():
        candidate_path = ROOT / candidate_path
    candidate_path = candidate_path.resolve()
    if not candidate_path.is_relative_to(ROOT.resolve()) or not candidate_path.is_file():
        raise ProjectStateError(
            "apply-permutation candidate must be a file inside the repository"
        )
    candidate = candidate_path.read_text(encoding="utf-8").strip() + "\n"
    candidate_start, candidate_end = c_function_span(candidate, args.symbol)
    if candidate[:candidate_start].strip() or candidate[candidate_end:].strip():
        raise ProjectStateError(
            f"permutation for {args.symbol} must contain exactly one C definition"
        )

    was_deferred = isinstance(function.get("deferred"), dict)
    if was_deferred:
        source_path, old_source, active_source = restore_deferred_candidate(
            source, args.symbol
        )
        function.pop("deferred")
        validate_functions(functions_data)
    else:
        source_path = ROOT / source
        old_source = source_path.read_text(encoding="utf-8")
        active_source = old_source
    newline = "\r\n" if "\r\n" in active_source else "\n"
    normalized_candidate = candidate.rstrip("\n").replace("\n", newline)
    pragma = global_asm_pragma(source, args.symbol)
    if not was_deferred and pragma in active_source:
        pragma_pattern = re.compile(rf"(?m)^[ \t]*{re.escape(pragma)}(?:\r?\n|$)")
        pragma_matches = list(pragma_pattern.finditer(active_source))
        if len(pragma_matches) != 1:
            raise ProjectStateError(
                f"expected exactly one GLOBAL_ASM pragma for {args.symbol}; "
                f"found {len(pragma_matches)}"
            )
        pragma_match = pragma_matches[0]
        updated_source = (
            active_source[: pragma_match.start()]
            + normalized_candidate
            + newline
            + active_source[pragma_match.end() :]
        )
    else:
        function_start, function_end = c_function_span(active_source, args.symbol)
        updated_source = (
            active_source[:function_start]
            + normalized_candidate
            + newline
            + active_source[function_end:]
        )
    transaction_path = permutation_transaction_path(args.symbol)
    write_json(
        transaction_path,
        {
            "schema_version": 1,
            "symbol": args.symbol,
            "source": source,
            "source_content": old_source,
            "functions_content": original_functions_content,
        },
    )
    source_path.write_text(updated_source, encoding="utf-8")
    try:
        if was_deferred:
            validate_deferred_candidate_sources(functions)
            write_json(FUNCTIONS_FILE, functions_data)
    except Exception:
        source_path.write_text(old_source, encoding="utf-8")
        FUNCTIONS_FILE.write_text(original_functions_content, encoding="utf-8")
        transaction_path.unlink(missing_ok=True)
        raise
    print(
        f"Applied exact permutation for {args.symbol} to {source} on the host"
        + (" and removed its deferred marker." if was_deferred else ".")
    )


def permutation_transaction_path(symbol: str) -> Path:
    return ROOT / "build" / "us" / "permute" / symbol / "apply-transaction.json"


def rollback_permutation_function(args: argparse.Namespace) -> None:
    """Restore host source and inventory after an exact permutation fails finish."""

    path = permutation_transaction_path(args.symbol)
    transaction = load_json(path)
    if transaction.get("schema_version") != 1 or transaction.get("symbol") != args.symbol:
        raise ProjectStateError(f"invalid permutation transaction for {args.symbol}")
    source = transaction.get("source")
    old_source = transaction.get("source_content")
    old_functions = transaction.get("functions_content")
    if not all(isinstance(value, str) for value in (source, old_source, old_functions)):
        raise ProjectStateError(f"incomplete permutation transaction for {args.symbol}")
    assert isinstance(source, str)
    assert isinstance(old_source, str)
    assert isinstance(old_functions, str)
    source_path = (ROOT / source).resolve()
    if not source.startswith("src/") or not source_path.is_relative_to(ROOT.resolve()):
        raise ProjectStateError(f"invalid rollback source for {args.symbol}")

    current_functions = validate_functions(load_json(FUNCTIONS_FILE))
    current = next(
        (entry for entry in current_functions if entry["symbol"] == args.symbol), None
    )
    if current is None:
        raise ProjectStateError(f"unknown work-item ID: {args.symbol}")
    if is_complete(current):
        path.unlink(missing_ok=True)
        print(
            f"Retained matched permutation for {args.symbol}; "
            "later finish gate requires manual recovery."
        )
        return

    try:
        old_functions_data = json.loads(old_functions)
    except json.JSONDecodeError as error:
        raise ProjectStateError(
            f"invalid saved inventory for {args.symbol}: {error}"
        ) from error
    validated_old = validate_functions(old_functions_data)
    old_entry = next(
        (entry for entry in validated_old if entry["symbol"] == args.symbol), None
    )
    if old_entry is None or old_entry.get("source") != source:
        raise ProjectStateError(f"saved permutation state does not match {args.symbol}")

    current_source = source_path.read_text(encoding="utf-8")
    source_path.write_text(old_source, encoding="utf-8")
    try:
        FUNCTIONS_FILE.write_text(old_functions, encoding="utf-8")
    except Exception:
        source_path.write_text(current_source, encoding="utf-8")
        raise
    path.unlink(missing_ok=True)
    print(f"Rolled back failed permutation for {args.symbol}; source and inventory restored.")


def clear_permutation_transaction(args: argparse.Namespace) -> None:
    """Discard the rollback snapshot after finish succeeds."""

    permutation_transaction_path(args.symbol).unlink(missing_ok=True)


def recover_deferred_function(args: argparse.Namespace) -> None:
    """Recreate deferred inventory metadata from an intact disabled source block."""

    functions_data = load_json(FUNCTIONS_FILE)
    functions = validate_functions(functions_data)
    function = next((entry for entry in functions if entry["symbol"] == args.symbol), None)
    if function is None:
        raise ProjectStateError(f"unknown work-item ID: {args.symbol}")
    if function.get("deferred") is not None:
        raise ProjectStateError(f"{args.symbol} is already deferred")
    if is_complete(function):
        raise ProjectStateError(f"matched function {args.symbol} cannot be deferred")
    source = function.get("source")
    if not isinstance(source, str) or not source:
        raise ProjectStateError(f"{args.symbol} needs an assigned source")
    restore_deferred_candidate(source, args.symbol)
    content = (ROOT / source).read_text(encoding="utf-8")
    marker = re.search(
        rf"#if 0 /\* {re.escape(DEFERRED_CANDIDATE_TAG)} "
        rf"{re.escape(args.symbol)}(?: CURRENT \((?P<score>\d+)\))? \*/",
        content,
    )
    if marker is None:
        raise ProjectStateError(f"{args.symbol} lacks a preserved deferred candidate")
    reason = args.reason.strip()
    if not reason:
        raise ProjectStateError("recover-deferred requires a non-empty reason")
    deferred: dict[str, Any] = {
        "reason": reason,
        "recorded_revision": "working-tree",
        "candidate_preserved": True,
    }
    score_text = marker.group("score")
    if score_text is not None and int(score_text) > 0:
        deferred["current_score"] = int(score_text)
    function["deferred"] = deferred
    validate_functions(functions_data)
    validate_deferred_candidate_sources(functions)
    write_json(FUNCTIONS_FILE, functions_data)
    print(f"Recovered deferred inventory metadata for {args.symbol} from {source}.")


def reopen_match(args: argparse.Namespace) -> None:
    """Withdraw a match, demoting a completed unit without losing its C."""

    functions_data = load_json(FUNCTIONS_FILE)
    source_units_data = load_json(SOURCE_UNITS_FILE)
    functions = validate_functions(functions_data)
    units = validate_source_units(source_units_data, functions)
    function = next((entry for entry in functions if entry["symbol"] == args.symbol), None)
    if function is None:
        raise ProjectStateError(f"unknown work-item ID: {args.symbol}")
    region = function["regions"].get(args.profile)
    if region is None or region["state"] != "matched":
        raise ProjectStateError(
            f"{args.symbol}/{args.profile} must be matched before it can be reopened"
        )
    source = function.get("source")
    if not isinstance(source, str) or not source:
        raise ProjectStateError(f"{args.symbol} needs an assigned source before reopening")
    reason = args.reason.strip()
    if not reason:
        raise ProjectStateError("reopen-match requires a non-empty reason")

    source_unit = next(
        (
            unit
            for unit in units
            if unit["source"] == source and args.symbol in unit["functions"]
        ),
        None,
    )
    source_path = ROOT / source
    if source_path.is_symlink():
        raise ProjectStateError(f"refusing to reopen symlinked source: {source}")
    source_path, _, deferred_source = preserve_deferred_candidate(
        source, args.symbol, None
    )
    deferred_source = add_source_todo(
        deferred_source,
        args.symbol,
        source_unit["functions"] if source_unit is not None else None,
    )
    region["state"] = "raw_asm"
    region.pop("evidence", None)
    function["deferred"] = {
        "reason": reason,
        "recorded_revision": "working-tree",
        "candidate_preserved": True,
    }
    destination = source
    maps: dict[Path, str] = {}
    if source_unit is not None:
        members = [
            entry for entry in functions if entry["symbol"] in source_unit["functions"]
        ]
        source_unit["regions"][args.profile]["state"] = source_unit_work_state(members)
        if source_unit["integration"] == "c":
            destination = "src/" + source.removeprefix("src/done/")
            overlay = function.get("overlay", "main")
            validate_registration_source(destination, overlay)
            destination_path = ROOT / destination
            if destination_path.exists() or destination_path.is_symlink():
                raise ProjectStateError(f"reopened source destination already exists: {destination}")
            for profile in TARGET_REGIONS:
                path = profile_map_path(profile, overlay)
                content = path.read_text(encoding="utf-8")
                start = int(source_unit["regions"][profile]["start"], 0)
                old_name = source.removeprefix("src/").removesuffix(".c")
                new_name = destination.removeprefix("src/").removesuffix(".c")
                pattern = rf"(?m)^(\s*-\s*\[0x{start:X},\s*c,\s*){re.escape(old_name)}(\]\s*)$"
                content, count = re.subn(
                    pattern, lambda match: match[1] + new_name + match[2], content,
                    flags=re.IGNORECASE,
                )
                if count != 1:
                    raise ProjectStateError(f"could not identify one exact C mapping for {source}")
                maps[path] = content
            source_unit["integration"] = "mixed"
            source_unit["source"] = destination
            for member in members:
                member["source"] = destination

    destination_path = ROOT / destination
    tracked = (source_path, destination_path, FUNCTIONS_FILE, SOURCE_UNITS_FILE,
               SUMMARY_FILE, DOCUMENT_FILE, *maps)
    snapshots = {path: path.read_bytes() if path.exists() else None for path in tracked}
    created_directories: list[Path] = []
    moved = False
    try:
        parent = destination_path.parent
        while not parent.exists():
            created_directories.append(parent)
            parent = parent.parent
        destination_path.parent.mkdir(parents=True, exist_ok=True)
        if destination_path != source_path:
            source_path.rename(destination_path)
            moved = True
        destination_path.write_text(deferred_source, encoding="utf-8")
        for path, content in maps.items():
            path.write_text(content, encoding="utf-8")
        validated_functions = validate_functions(functions_data)
        validate_source_units(source_units_data, validated_functions)
        write_json(FUNCTIONS_FILE, functions_data)
        if source_unit is not None:
            write_json(SOURCE_UNITS_FILE, source_units_data)
        render_progress(validated_functions)
    except BaseException:
        if moved:
            destination_path.rename(source_path)
        for path, content in snapshots.items():
            if content is None:
                path.unlink(missing_ok=True)
            else:
                path.write_bytes(content)
        for directory in created_directories:
            directory.rmdir()
        raise
    print(
        f"Reopened {args.symbol}/{args.profile}; preserved its C candidate, restored "
        f"GLOBAL_ASM in {destination}, and regenerated progress: {reason}"
    )


def game_index() -> None:
    """Print US game functions as review candidates."""

    print("# Proposed US game-overlay work items (review before registering)")
    print("# ID | US symbol [range] words/shape")
    for index, function in enumerate(parse_game_functions("us"), start=1):
        detail = (
            f"{function.symbol} [{format_range(function.offset, function.end)}] "
            f"{function.word_count}/{function.shape}"
        )
        print(f"{index:03d} | {detail}")


def find_assembly_function(region: str, overlay: str, symbol: str) -> AssemblyFunction:
    for function in parse_assembly_functions(region, overlay):
        if function.symbol == symbol:
            return function
    preparation = (
        f"./conker _prepare-reference --profile {region}"
        if overlay != "game"
        else f"./conker game-asm --profile {region}"
    )
    raise ProjectStateError(
        f"{symbol} is not present in generated {region} {overlay} assembly; "
        f"run {preparation} and choose a listed symbol"
    )


def find_game_function(region: str, symbol: str) -> AssemblyFunction:
    return find_assembly_function(region, "game", symbol)


def validate_registration_source(source: str, overlay: str) -> None:
    """Require a safe C source path appropriate for the selected overlay."""

    parts = Path(source).parts
    if not source.startswith("src/") or not source.endswith(".c") or ".." in parts:
        raise ProjectStateError("--source must be a C path below src/")
    if source.startswith(("src/done/", "src/game/done/")):
        raise ProjectStateError("--source must not use a completed-source directory")
    if overlay == "game" and not source.startswith("src/game/"):
        raise ProjectStateError("game --source must be a C path below src/game/")
    if overlay == "debugger" and not source.startswith("src/debugger/"):
        raise ProjectStateError("debugger --source must be a C path below src/debugger/")
    if overlay == "main" and source.startswith(("src/game/", "src/debugger/")):
        raise ProjectStateError("main --source must not be below src/game/ or src/debugger/")


def register_function(args: argparse.Namespace, overlay: str) -> None:
    """Register one explicitly reviewed US function for an executable overlay."""

    source = args.source
    validate_registration_source(source, overlay)

    selected = {"us": find_assembly_function("us", overlay, args.us)}
    functions_data = load_json(FUNCTIONS_FILE)
    source_units_data = load_json(SOURCE_UNITS_FILE)
    functions = validate_functions(functions_data)
    units = validate_source_units(source_units_data, functions)

    if any(entry["symbol"] == args.identifier for entry in functions):
        raise ProjectStateError(f"function ID already registered: {args.identifier}")
    if any(unit["source"] == source for unit in units):
        raise ProjectStateError(f"source unit already registered: {source}")
    for region in TARGET_REGIONS:
        if any(entry["regions"][region]["symbol"] == selected[region].symbol for entry in functions):
            raise ProjectStateError(f"{region} function already registered: {selected[region].symbol}")

    function = {
        "overlay": overlay,
        "source": source,
        "symbol": args.identifier,
        "regions": {
            region: {
                "state": "raw_asm",
                "symbol": selected[region].symbol,
                "vram": f"0x{selected[region].vram:X}",
                "size_bytes": selected[region].end - selected[region].offset,
            }
            for region in TARGET_REGIONS
        },
    }
    updated_functions = {**functions_data, "functions": [*functions, function]}
    validated_functions = validate_functions(updated_functions)
    validate_source_units(source_units_data, validated_functions)

    write_json(FUNCTIONS_FILE, updated_functions)
    render_progress(validated_functions)
    print(
        f"Registered {overlay} function work {args.identifier}: "
        f"us={selected['us'].symbol}; source={source}; "
        "source-unit boundary remains unassigned"
    )


def register_game(args: argparse.Namespace) -> None:
    """Register one explicitly reviewed US game-overlay function."""

    register_function(args, "game")


def register_main(args: argparse.Namespace) -> None:
    """Register one explicitly reviewed US main-executable function."""

    register_function(args, "main")


def register_debugger(args: argparse.Namespace) -> None:
    """Register one explicitly reviewed US debugger function, without a unit claim."""

    register_function(args, "debugger")


def record_region_size(args: argparse.Namespace) -> None:
    """Record a reviewed legacy function span when raw regional assembly is unavailable."""

    data = load_json(FUNCTIONS_FILE)
    functions = validate_functions(data)
    entry = next((item for item in functions if item["symbol"] == args.symbol), None)
    if entry is None:
        raise ProjectStateError(f"unknown function: {args.symbol}")
    record = entry["regions"].get(args.profile)
    if record is None:
        raise ProjectStateError(f"{args.symbol} has no {args.profile} region")
    try:
        size = int(args.size, 0)
    except ValueError as error:
        raise ProjectStateError("--size must be hexadecimal or decimal") from error
    if size <= 0 or size % 4:
        raise ProjectStateError("--size must be a positive instruction-aligned byte count")
    existing = record.get("size_bytes")
    if existing is not None and existing != size:
        raise ProjectStateError(
            f"refusing to replace {args.symbol}/{args.profile} size {existing} with {size}"
        )
    record["size_bytes"] = size
    validated = validate_functions(data)
    write_json(FUNCTIONS_FILE, data)
    render_progress(validated)
    print(f"Recorded {args.symbol}/{args.profile} size_bytes={size}.")


def split_game_function(args: argparse.Namespace) -> None:
    """Register an interior US game symbol as its own function and shorten its parent.

    The parent's registered span must be partitioned exactly by the regenerated
    raw reference: the parent label now ends where the new symbol starts and the
    new symbol ends where the old span ended. The parent keeps its source and
    unit membership but loses match evidence, because its verified span changed;
    ``finish`` re-proves both spans. No source, map or assembly text changes.
    """

    functions_data = load_json(FUNCTIONS_FILE)
    source_units_data = load_json(SOURCE_UNITS_FILE)
    functions = validate_functions(functions_data)
    units = validate_source_units(source_units_data, functions)

    parent = next((entry for entry in functions if entry["symbol"] == args.parent), None)
    if parent is None:
        raise ProjectStateError(f"unknown work-item ID: {args.parent}")
    if parent.get("overlay") != "game" or "us" not in parent["regions"]:
        raise ProjectStateError(f"{args.parent} is not a registered US game function")
    if parent.get("deferred") is not None or parent.get("blocked") is not None:
        raise ProjectStateError(f"{args.parent} must not be deferred or blocked before a split")
    parent_region = parent["regions"]["us"]
    if parent_region["state"] not in {"raw_asm", "in_progress", "candidate", "matched"}:
        raise ProjectStateError(f"{args.parent}/us state {parent_region['state']} cannot be split")
    if any(entry["symbol"] == args.identifier for entry in functions):
        raise ProjectStateError(f"function ID already registered: {args.identifier}")
    if any(entry["regions"].get("us", {}).get("symbol") == args.us for entry in functions):
        raise ProjectStateError(f"us function already registered: {args.us}")

    parent_size = active_function_sizes(functions, units).get(args.parent)
    if parent_size is None:
        raise ProjectStateError(f"cannot determine the registered span of {args.parent}")
    parent_vram = int(parent_region["vram"], 0)
    parent_asm = find_game_function("us", parent_region["symbol"])
    child_asm = find_game_function("us", args.us)
    if args.us != f"func_{child_asm.vram:08X}":
        raise ProjectStateError("--us must be the canonical func_<vram> symbol of the new span")
    if not parent_vram < child_asm.vram < parent_vram + parent_size:
        raise ProjectStateError(
            f"{args.us} is not strictly inside the registered span of {args.parent}"
        )
    head = child_asm.vram - parent_vram
    tail = child_asm.end - child_asm.offset
    if (parent_asm.vram != parent_vram or parent_asm.end - parent_asm.offset != head
            or head + tail != parent_size):
        raise ProjectStateError(
            "regenerated raw assembly does not partition the registered span of "
            f"{args.parent} at {args.us}; run ./conker game-asm --profile us"
        )

    child = {
        "overlay": "game",
        "source": parent["source"],
        "symbol": args.identifier,
        "regions": {
            "us": {
                "state": "raw_asm",
                "symbol": args.us,
                "vram": f"0x{child_asm.vram:X}",
                "size_bytes": tail,
            }
        },
    }
    parent_region["size_bytes"] = head
    if parent_region["state"] == "matched":
        parent_region["state"] = "in_progress"
        parent_region.pop("evidence", None)
    functions.insert(functions.index(parent) + 1, child)

    source_unit = next(
        (unit for unit in units if unit["source"] == parent["source"] and args.parent in unit["functions"]),
        None,
    )
    if source_unit is not None:
        members = source_unit["functions"]
        members.insert(members.index(args.parent) + 1, args.identifier)
        unit_members = [entry for entry in functions if entry["symbol"] in members]
        source_unit["regions"]["us"]["state"] = source_unit_work_state(unit_members)

    validated_functions = validate_functions(functions_data)
    validate_source_units(source_units_data, validated_functions)
    paths = (FUNCTIONS_FILE, SOURCE_UNITS_FILE, SUMMARY_FILE, DOCUMENT_FILE)
    originals = {path: path.read_bytes() if path.exists() else None for path in paths}
    try:
        write_json(FUNCTIONS_FILE, functions_data)
        if source_unit is not None:
            write_json(SOURCE_UNITS_FILE, source_units_data)
        render_progress(validated_functions)
    except Exception:
        for path, original in originals.items():
            if original is None:
                path.unlink(missing_ok=True)
            else:
                path.write_bytes(original)
        raise
    print(
        f"Split {args.parent}/us at {args.us}: parent span is now {head} bytes"
        + (" and awaits re-verification" if parent_region["state"] == "in_progress" else "")
        + f"; registered {args.identifier} ({tail} bytes, raw_asm) in {parent['source']}"
        + (f" and source unit {source_unit['source']}" if source_unit is not None else "")
        + "."
    )


def correct_game_span(args: argparse.Namespace) -> None:
    """Shorten a US game span that overlaps the next member of its source unit.

    Early registrations recorded some parents with the length they had before an
    interior stub became its own function. The corrected size must end exactly
    where the next registered member starts and must equal the parent's label in
    the regenerated raw reference. A matched parent loses its evidence, because
    its verified span changed; ``finish`` re-proves it. No source, map or
    assembly text changes.
    """

    functions_data = load_json(FUNCTIONS_FILE)
    source_units_data = load_json(SOURCE_UNITS_FILE)
    functions = validate_functions(functions_data)
    units = validate_source_units(source_units_data, functions)

    entry = next((item for item in functions if item["symbol"] == args.symbol), None)
    if entry is None:
        raise ProjectStateError(f"unknown work-item ID: {args.symbol}")
    if entry.get("overlay") != "game" or "us" not in entry["regions"]:
        raise ProjectStateError(f"{args.symbol} is not a registered US game function")
    region = entry["regions"]["us"]
    size = region.get("size_bytes")
    if size is None:
        raise ProjectStateError(f"{args.symbol}/us has no recorded size to correct")
    unit = next((item for item in units if args.symbol in item["functions"]), None)
    if unit is None or "us" not in unit["regions"]:
        raise ProjectStateError(f"{args.symbol} is not a member of a US source unit")

    by_symbol = {item["symbol"]: item for item in functions}
    vram = int(region["vram"], 0)
    following = sorted(
        int(by_symbol[member]["regions"]["us"]["vram"], 0)
        for member in unit["functions"]
        if int(by_symbol[member]["regions"]["us"]["vram"], 0) > vram
    )
    if not following or not vram < following[0] < vram + size:
        raise ProjectStateError(
            f"{args.symbol}/us does not overlap the next member of {unit['source']}"
        )
    corrected = following[0] - vram
    assembly = find_game_function("us", region["symbol"])
    if assembly.vram != vram or assembly.end - assembly.offset != corrected:
        raise ProjectStateError(
            f"regenerated raw assembly for {region['symbol']} is not {corrected} bytes; "
            "run ./conker game-asm --profile us"
        )

    region["size_bytes"] = corrected
    if region["state"] == "matched":
        region["state"] = "in_progress"
        region.pop("evidence", None)
    members = [item for item in functions if item["symbol"] in unit["functions"]]
    unit["regions"]["us"]["state"] = source_unit_work_state(members)

    validated_functions = validate_functions(functions_data)
    validate_source_units(source_units_data, validated_functions)
    paths = (FUNCTIONS_FILE, SOURCE_UNITS_FILE, SUMMARY_FILE, DOCUMENT_FILE)
    originals = {path: path.read_bytes() if path.exists() else None for path in paths}
    try:
        write_json(FUNCTIONS_FILE, functions_data)
        write_json(SOURCE_UNITS_FILE, source_units_data)
        render_progress(validated_functions)
    except Exception:
        for path, original in originals.items():
            if original is None:
                path.unlink(missing_ok=True)
            else:
                path.write_bytes(original)
        raise
    print(
        f"Corrected {args.symbol}/us span from {size} to {corrected} bytes"
        + (" and it awaits re-verification" if region["state"] == "in_progress" else "")
        + "."
    )


def source_unit_header_comment(
    source: str,
    evidence_reference: str,
    pending_functions: list[str],
) -> str:
    """Return the reviewed-source-unit block comment for one C file."""

    safe_reference = evidence_reference.replace("*/", "* /")
    lines = [
        "/*",
        f" * Reviewed source unit: {source}",
        f" * Boundary evidence: {safe_reference}",
    ]
    if pending_functions:
        lines.extend(
            [
                " *",
                " * TODO: Implement these source-unit functions:",
                *(f" * - {identifier}" for identifier in pending_functions),
                " *",
                " * Unmatched members use generated GLOBAL_ASM placeholders below.",
            ]
        )
    lines.append(" */")
    return "".join(f"{line}\n" for line in lines)


def source_unit_skeleton_content(
    source: str,
    evidence_reference: str,
    pending_functions: list[str],
) -> str:
    """Return the canonical unmodified raw-ASM source-unit skeleton."""

    pragma_lines = "".join(
        f"{global_asm_pragma(source, identifier)}\n" for identifier in pending_functions
    )
    return (
        '#include "types.h"\n\n'
        + source_unit_header_comment(source, evidence_reference, pending_functions)
        + "\n"
        + pragma_lines
    )


def member_source_item_span(
    content: str, source: str, member: dict[str, Any]
) -> tuple[int, int]:
    """Locate one member's complete source item.

    The item is its preserved deferred candidate block with the pragma that
    follows it, its raw GLOBAL_ASM pragma line, or its C definition.
    """

    names = list(
        dict.fromkeys(
            name
            for name in (
                member["symbol"],
                member["regions"].get(TARGET_REGIONS[0], {}).get("symbol"),
            )
            if name
        )
    )
    for name in names:
        marker_pattern = re.compile(
            rf"#if 0 /\* {re.escape(DEFERRED_CANDIDATE_TAG)} "
            rf"{re.escape(name)}(?: CURRENT \(\d+\))? \*/"
        )
        marker_match = marker_pattern.search(content)
        pragma = global_asm_pragma(source, name)
        if marker_match is not None:
            _, end_marker = deferred_candidate_markers(name)
            end = content.find(end_marker, marker_match.end())
            if end < 0:
                raise ProjectStateError(f"{name} has an unterminated deferred candidate")
            end += len(end_marker)
            start = content.rfind("\n", 0, marker_match.start()) + 1
            after = end
            if content.startswith("\r\n", after):
                after += 2
            elif content.startswith("\n", after):
                after += 1
            if content.startswith(pragma, after):
                end = after + len(pragma)
        else:
            position = content.find(pragma)
            if position < 0:
                continue
            start = content.rfind("\n", 0, position) + 1
            end = position + len(pragma)
        if content.startswith("\r\n", end):
            end += 2
        elif content.startswith("\n", end):
            end += 1
        return start, end
    return work_item_function_span(
        content, member["symbol"], member["regions"].get(TARGET_REGIONS[0], {}).get("symbol")
    )


def split_source_unit_content(
    content: str,
    source: str,
    new_source: str,
    evidence_reference: str,
    retained: list[dict[str, Any]],
    moved: list[dict[str, Any]],
) -> tuple[str, str]:
    """Split one reviewed C file after the last retained member item.

    Every member item from the first moved member onward, including the
    declarations written between items, moves to the new file. Declarations
    above the first member item are copied so both files still compile; the
    contributor prunes whichever copies are unused.
    """

    header = source_unit_header_span(content)
    if header is None:
        raise ProjectStateError(f"{source} lacks a reviewed source-unit header")
    newline = "\r\n" if "\r\n" in content else "\n"
    retained_spans = [member_source_item_span(content, source, member) for member in retained]
    moved_spans = [member_source_item_span(content, source, member) for member in moved]
    cut = max(end for _, end in retained_spans)
    first_moved = min(start for start, _ in moved_spans)
    if cut > first_moved:
        raise ProjectStateError(
            f"{source} member order does not follow the split boundary; "
            "reorder the moved definitions after the retained ones first"
        )
    first_item = min(start for start, _ in retained_spans + moved_spans)
    if first_item < header[1]:
        raise ProjectStateError(f"{source} member items must follow the reviewed header")
    preamble = content[header[1]:first_item].strip("\r\n")
    tail = content[cut:].lstrip("\r\n")
    head = content[:cut].rstrip("\r\n") + newline

    for member in moved:
        for name in dict.fromkeys(
            (member["symbol"], member["regions"].get(TARGET_REGIONS[0], {}).get("symbol"))
        ):
            if name:
                tail = tail.replace(
                    global_asm_pragma(source, name), global_asm_pragma(new_source, name)
                )
    head_lines = head.splitlines(keepends=True)
    for member in moved:
        remove_source_todo_lines(head_lines, member["symbol"])
    head = "".join(head_lines)

    lines = content.splitlines(keepends=True)
    include_lines = [index for index, line in enumerate(lines) if line.startswith("#include ")]
    include_block = "".join(lines[: include_lines[-1] + 1]) if include_lines else ""
    pending = [member["symbol"] for member in moved if not is_complete(member)]
    new_header = source_unit_header_comment(new_source, evidence_reference, pending)
    parts = [include_block, newline if include_block else "", new_header.replace("\n", newline), newline]
    if preamble:
        parts.extend([preamble, newline, newline])
    parts.append(tail)
    return head, "".join(parts)


def create_source_unit_skeleton(
    source: str,
    evidence_reference: str,
    pending_functions: list[str],
) -> bool:
    """Create a reviewed unit's C workspace without replacing existing work."""

    source_path = ROOT / source
    if source_path.exists():
        if not source_path.is_file():
            raise ProjectStateError(f"source-unit path exists but is not a file: {source}")
        return False
    source_path.parent.mkdir(parents=True, exist_ok=True)
    content = source_unit_skeleton_content(source, evidence_reference, pending_functions)
    try:
        with source_path.open("x", encoding="utf-8") as output:
            output.write(content)
    except FileExistsError:
        if not source_path.is_file():
            raise ProjectStateError(f"source-unit path exists but is not a file: {source}")
        return False
    return True


def retire_library_units(args: argparse.Namespace) -> None:
    """Retire archive-backed work, preserving completed source in the library."""

    validate_rom_config(load_json(ROMS_FILE))
    validate_code_ranges(load_json(OVERLAYS_FILE))
    evidence_reference = args.evidence_reference
    functions_data = load_json(FUNCTIONS_FILE)
    source_units_data = load_json(SOURCE_UNITS_FILE)
    functions = validate_functions(functions_data)
    validate_deferred_candidate_sources(functions)
    requested_sources = set(getattr(args, "sources", None) or [])
    preserved_source = getattr(args, "preserved_source", None)
    if preserved_source and len(requested_sources) != 1:
        raise ProjectStateError("--preserved-source requires exactly one --source")
    replacements = frozenset(
        unit["source"]
        for unit in source_units_data.get("source_units", [])
        if unit.get("boundary_evidence", {}).get("us", {}).get("reference")
        == evidence_reference
        and (not requested_sources or unit["source"] in requested_sources)
    )
    if requested_sources - replacements:
        raise ProjectStateError(
            "requested sources do not use this boundary evidence: "
            + ", ".join(sorted(requested_sources - replacements))
        )
    units = validate_source_units(
        source_units_data, functions, archive_replacements=replacements
    )
    selected = [
        unit
        for unit in units
        if unit["source"] in replacements
    ]
    if not selected:
        raise ProjectStateError(
            f"no source units use boundary evidence {evidence_reference}"
        )

    functions_by_id = {entry["symbol"]: entry for entry in functions}
    source_contents: dict[Path, bytes] = {}
    retired_ids: set[str] = set()

    for unit in selected:
        source = unit["source"]
        members = [functions_by_id[identifier] for identifier in unit["functions"]]
        overlays = {member.get("overlay", "main") for member in members}
        if len(overlays) != 1:
            raise ProjectStateError(f"{source} cannot span multiple overlays")
        overlay = overlays.pop()
        working = mapped_subsegments("us", overlay)
        reference = reference_subsegments("us", overlay)
        working_by_offset = {offset: (kind, name) for offset, kind, name in working}
        reference_by_offset = {offset: (kind, name) for offset, kind, name in reference}
        working_offsets = sorted(working_by_offset)
        if preserved_source:
            if unit.get("integration") not in {"raw_asm", "mixed"} or not all(
                is_complete(member) and member.get("deferred") is None
                for member in members
            ):
                raise ProjectStateError(f"{source} must have every active function matched before source preservation")
        else:
            if unit.get("integration") not in {"raw_asm", "mixed"} or any(
                unit["regions"][region]["state"] != "raw_asm"
                for region in TARGET_REGIONS
            ):
                raise ProjectStateError(f"{source} is not an untouched raw-ASM source unit")
            if any(
                member.get("deferred") is not None
                or any(
                    member["regions"][region]["state"] != "raw_asm"
                    for region in TARGET_REGIONS
                )
                for member in members
            ):
                raise ProjectStateError(f"{source} has active or completed function work")

        start = int(unit["regions"]["us"]["start"], 0)
        end = int(unit["regions"]["us"]["end"], 0)
        mapped_kind, mapped_name = working_by_offset.get(start, (None, None))
        if mapped_kind != "lib" or not mapped_name or mapped_name.split(",")[-1].strip() != ".text":
            raise ProjectStateError(
                f"{source} is not library-backed at working-map offset 0x{start:X}"
            )
        following = next((offset for offset in working_offsets if offset > start), None)
        if following != end:
            raise ProjectStateError(
                f"{source} library map does not own exact range 0x{start:X}:0x{end:X}"
            )
        if reference_by_offset.get(start, (None, None))[0] != "asm":
            raise ProjectStateError(
                f"{source} raw reference is not ASM at offset 0x{start:X}"
            )

        source_path = ROOT / source
        if not source_path.is_file():
            raise ProjectStateError(f"raw-ASM source-unit skeleton is missing: {source}")
        content = source_path.read_bytes()
        if preserved_source:
            archive_path = ROOT / preserved_source
            archive, member, _ = [part.strip() for part in mapped_name.split(",")]
            if (
                not source.startswith("src/libultrare/")
                or preserved_source != f"lib/libultrare/{source}"
                or archive != "libultrare"
                or member != source_path.stem
                or source_path.is_symlink()
                or archive_path.is_symlink()
                or not source_path.resolve().is_relative_to(ROOT.resolve() / "src/libultrare")
                or not archive_path.resolve().is_relative_to(ROOT.resolve() / "lib/libultrare")
            ):
                raise ProjectStateError("preserved source must use the matching Rare archive source path and member")
            if not archive_path.is_file() or archive_path.read_bytes() != content:
                raise ProjectStateError("preserved library source must be a byte-identical copy")
            if b"GLOBAL_ASM" in content:
                raise ProjectStateError("preserved matched library source must not contain GLOBAL_ASM")
        else:
            expected = source_unit_skeleton_content(
                source,
                evidence_reference,
                unit["functions"],
            )
            if content != expected.encode("utf-8"):
                raise ProjectStateError(
                    f"refusing to remove modified source-unit skeleton: {source}"
                )
        source_contents[source_path] = content
        retired_ids.update(unit["functions"])

    updated_functions = {
        **functions_data,
        "functions": [
            entry for entry in functions if entry["symbol"] not in retired_ids
        ],
    }
    selected_sources = {unit["source"] for unit in selected}
    updated_units = {
        **source_units_data,
        "source_units": [
            unit for unit in units if unit["source"] not in selected_sources
        ],
    }
    validated_functions = validate_functions(updated_functions)
    validate_source_units(updated_units, validated_functions)

    original_files = {
        path: path.read_bytes() if path.is_file() else None
        for path in (FUNCTIONS_FILE, SOURCE_UNITS_FILE, SUMMARY_FILE, DOCUMENT_FILE)
    }
    try:
        write_json(FUNCTIONS_FILE, updated_functions)
        write_json(SOURCE_UNITS_FILE, updated_units)
        render_progress(validated_functions)
        for source_path in source_contents:
            source_path.unlink()
    except Exception:
        # The map already names an archive. Rendering the restored old inventory
        # would reject its overlap with that map, masking the original failure.
        for path, original in original_files.items():
            if original is None:
                path.unlink(missing_ok=True)
            else:
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_bytes(original)
        for source_path, content in source_contents.items():
            if not source_path.exists():
                source_path.parent.mkdir(parents=True, exist_ok=True)
                source_path.write_bytes(content)
        raise

    print(
        f"Retired {len(selected)} library-backed source units and "
        f"{len(retired_ids)} function work items; "
        f"evidence={evidence_reference}"
    )


def normalize_done_sources() -> None:
    """Transactionally move legacy completed units into src/done/<overlay>/."""

    functions_data = load_json(FUNCTIONS_FILE)
    functions = validate_functions(functions_data)
    units_data = load_json(SOURCE_UNITS_FILE)
    units = validate_source_units(units_data, functions, allow_legacy_done_paths=True)
    by_symbol = {entry["symbol"]: entry for entry in functions}
    moves = []
    maps = {}
    destinations = set()
    for unit in units:
        if unit["integration"] != "c":
            continue
        members = [by_symbol[symbol] for symbol in unit["functions"]]
        overlay = members[0].get("overlay", "main")
        source = unit["source"]
        destination = completed_source_path(source, overlay)
        if source == destination:
            continue
        source_path, destination_path = ROOT / source, ROOT / destination
        if destination_path.exists() or destination_path.is_symlink() or destination in destinations:
            raise ProjectStateError(f"completed source destination already exists: {destination}")
        if source_path.is_symlink() or "GLOBAL_ASM" in source_path.read_text(encoding="utf-8"):
            raise ProjectStateError(f"refusing to relocate non-finalized source: {source}")
        destinations.add(destination)
        for region in TARGET_REGIONS:
            path = profile_map_path(region, overlay)
            content = maps.get(path, path.read_text(encoding="utf-8"))
            start = int(unit["regions"][region]["start"], 0)
            old_name = source.removeprefix("src/").removesuffix(".c")
            new_name = destination.removeprefix("src/").removesuffix(".c")
            pattern = rf"(?m)^(\s*-\s*\[0x{start:X},\s*c,\s*){re.escape(old_name)}(\]\s*)$"
            content, count = re.subn(pattern, lambda match: match[1] + new_name + match[2], content,
                                     flags=re.IGNORECASE)
            if count != 1:
                raise ProjectStateError(f"could not identify one exact C mapping for {source}")
            maps[path] = content
        moves.append((source_path, destination_path, unit, members, destination))

    if not moves:
        print("Completed source paths are already normalized.")
        return

    tracked = (FUNCTIONS_FILE, SOURCE_UNITS_FILE, SUMMARY_FILE, DOCUMENT_FILE,
               *maps)
    snapshots = {path: path.read_bytes() if path.exists() else None for path in tracked}
    moved = []
    created_directories = set()
    try:
        for source_path, destination_path, unit, members, destination in moves:
            parent = destination_path.parent
            while not parent.exists():
                created_directories.add(parent)
                parent = parent.parent
            destination_path.parent.mkdir(parents=True, exist_ok=True)
            source_path.rename(destination_path)
            moved.append((source_path, destination_path))
            unit["source"] = destination
            for member in members:
                member["source"] = destination
        for path, content in maps.items():
            path.write_text(content, encoding="utf-8")
        validate_source_units(units_data, functions)
        write_json(FUNCTIONS_FILE, functions_data)
        write_json(SOURCE_UNITS_FILE, units_data)
        render_progress(functions)
    except BaseException:
        for path, content in snapshots.items():
            if content is None:
                path.unlink(missing_ok=True)
            else:
                path.write_bytes(content)
        for source_path, destination_path in reversed(moved):
            destination_path.rename(source_path)
        for directory in sorted(created_directories, key=lambda path: len(path.parts), reverse=True):
            directory.rmdir()
        raise

    print(f"Relocated {len(moves)} completed source units under src/done/<overlay>/; "
          "run verify-batch for main and game before handoff.")


def withdraw_source_unit(args: argparse.Namespace) -> None:
    """Withdraw a game boundary while preserving its untouched function work."""
    functions = validate_functions(load_json(FUNCTIONS_FILE))
    data = load_json(SOURCE_UNITS_FILE)
    units = validate_source_units(data, functions)
    unit = next((unit for unit in units if unit["source"] == args.source), None)
    if unit is None:
        raise ProjectStateError(f"source unit not registered: {args.source}")
    members = [entry for entry in functions if entry["symbol"] in unit["functions"]]
    if unit.get("integration") not in {"raw_asm", "mixed"} or any(
        entry.get("overlay", "main") != "game"
        or entry.get("deferred") is not None
        or any(record["state"] != "raw_asm" for record in entry["regions"].values())
        for entry in members
    ):
        raise ProjectStateError("withdrawal requires untouched raw-ASM game functions")
    source_path = ROOT / args.source
    expected = source_unit_skeleton_content(
        args.source, unit["boundary_evidence"]["us"]["reference"], unit["functions"]
    )
    if source_path.is_symlink() or source_path.read_text() != expected:
        raise ProjectStateError("refusing to withdraw a modified source skeleton")
    map_path = ROOT / "config/game/us.yaml"
    map_text = map_path.read_text()
    start = int(unit["regions"]["us"]["start"], 0)
    end = int(unit["regions"]["us"]["end"], 0)
    entries = mapped_subsegments("us", "game")
    position = next(i for i, entry in enumerate(entries) if entry[0] == start)
    if position + 1 >= len(entries) or entries[position + 1][0] != end:
        raise ProjectStateError("withdrawal requires the exact mapped source interval")
    kind, name = entries[position][1:]
    mapped_source = args.source.removeprefix("src/").removesuffix(".c")
    if (kind, name) not in {("c", mapped_source), ("asm", None)}:
        raise ProjectStateError("working map does not name the source being withdrawn")
    if kind == "c":
        pattern = rf"(?m)^(\s*- \[0x{start:X}, )c, {re.escape(mapped_source)}(\]\s*)$"
        map_text, count = re.subn(pattern, r"\1asm\2", map_text)
        if count != 1:
            raise ProjectStateError("could not identify one exact source mapping")
    updated = {**data, "source_units": [item for item in units if item is not unit]}
    paths = (SOURCE_UNITS_FILE, map_path, source_path, SUMMARY_FILE, DOCUMENT_FILE)
    originals = {path: path.read_bytes() if path.exists() else None for path in paths}
    try:
        write_json(SOURCE_UNITS_FILE, updated)
        map_path.write_text(map_text)
        source_path.write_text(expected.replace("Reviewed source unit:", "Raw function collection (boundary withdrawn):"))
        validate_source_units(updated, functions)
        render_progress(functions)
    except Exception:
        for path, original in originals.items():
            if original is None:
                path.unlink(missing_ok=True)
            else:
                path.write_bytes(original)
        raise
    print(f"Withdrew boundary {args.source}; retained {len(members)} raw function work items.")


GAME_RODATA_SCRIPT = "config/game/us-rodata.ld"
DATA_OWNERS_FILE = "config/data/us.json"
SPLIT_SYMBOL_FILES = ("config/symbols/game-us.txt", "config/symbols/us.txt")


def file_scope_statements(text: str) -> list[tuple[int, int]]:
    """Spans of the statements written at file scope in C text.

    A statement runs to its closing `;`, or to the closing brace of its body
    when it is a function definition. Comments, string and character literals
    and preprocessor lines are stepped over, and braces are counted, so an
    initializer or a struct body stays inside its statement. A span starts at
    the statement's first character.
    """

    spans: list[tuple[int, int]] = []
    start = None
    depth = 0
    index = 0
    line_start = True
    function_body = False
    last = ""
    while index < len(text):
        char = text[index]
        if text.startswith("/*", index):
            end = text.find("*/", index + 2)
            index = len(text) if end < 0 else end + 2
            continue
        if text.startswith("//", index):
            end = text.find("\n", index)
            index = len(text) if end < 0 else end
            continue
        if char == "#" and line_start:
            while index < len(text):
                end = text.find("\n", index)
                if end < 0:
                    index = len(text)
                    break
                index = end + 1
                if not text[:end].rstrip(" \t\r").endswith("\\"):
                    break
            continue
        if char in "\"'":
            index += 1
            while index < len(text) and text[index] != char:
                index += 2 if text[index] == "\\" else 1
            index += 1
            line_start = False
            last = char
            continue
        if char == "\n":
            line_start = True
            index += 1
            continue
        if not char.isspace():
            line_start = False
            if start is None:
                start = index
            if char == "{":
                if depth == 0 and last == ")":
                    function_body = True
                depth += 1
            elif char == "}":
                depth -= 1
                if depth == 0 and function_body:
                    spans.append((start, index + 1))
                    start, function_body = None, False
            elif char == ";" and depth == 0:
                spans.append((start, index + 1))
                start = None
            last = char
        index += 1
    return spans


def drop_object_definitions(text: str, names: set[str]) -> tuple[str, list[str]]:
    """Remove the file-scope definitions of the objects `names` from C text.

    A split copies the declarations above the first function into the new
    file. A variable defined there belongs to the first object, so its
    definition must not be copied: the second object would hold it again.
    Returns the text without those statements and the names removed. `extern`
    declarations, typedefs, prototypes and function bodies are kept. A name is
    looked for in the declarator only, not inside a struct body or an
    initializer. A statement that defines a type and an object at once is
    refused: taking it out would take the type with it.
    """

    removed: list[str] = []
    pieces: list[str] = []
    position = 0
    for start, end in file_scope_statements(text):
        statement = text[start:end]
        if re.match(r"(?:typedef|extern)\b", statement) or statement.endswith("}"):
            continue
        bare = re.sub(r"/\*.*?\*/|//[^\n]*", " ", statement, flags=re.S)
        bare = re.sub(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', '""', bare)  # no braces or commas from literals
        # The declarator: what stands outside braces, up to the initializer.
        outside, braces, parens, initializer, type_body = [], 0, 0, False, False
        for char in bare:
            if char == "{":
                type_body = type_body or not initializer   # a brace before any `=`: a struct, union or enum body
                braces += 1
                continue
            if char == "}":
                braces -= 1
                continue
            if braces:
                continue
            if char == "(":
                parens += 1
            elif char == ")":
                parens -= 1
            if initializer:
                if char == "," and parens == 0:
                    initializer = False
                    outside.append(char)
                continue
            if char == "=" and parens == 0:
                initializer = True
                continue
            outside.append(char)
        declarator = "".join(outside).rstrip().rstrip(";") + ";"

        def declared(name: str) -> bool:
            for match in re.finditer(rf"\b{re.escape(name)}\b", declarator):
                before, after = declarator[:match.start()], declarator[match.end():]
                depth = before.count("(") - before.count(")")
                if depth == 0 and re.match(r"\s*(?:\[[^\]]*\]\s*)*(?:,|;)", after):
                    return True     # a plain object or array
                if depth == 1 and re.search(r"\(\s*\*+\s*$", before):
                    return True     # (*name)(...) or (*name[])(...): a pointer to a function
            return False

        found = [name for name in sorted(names) if declared(name)]
        if not found:
            continue
        if type_body:
            raise ProjectStateError(
                f"{found[0]} is defined in one statement with its type; write the type and the object "
                "as two statements before the split")
        removed += [name for name in found if name not in removed]
        line_end = text.find("\n", end)
        stop = end if line_end < 0 or text[end:line_end].strip() else line_end + 1
        pieces.append(text[position:start])
        position = stop
    pieces.append(text[position:])
    return "".join(pieces), removed


def defined_data_objects(candidate: bytes) -> set[str]:
    """Names of the variables and constants one compiled object defines in its data sections."""

    from objdiff_candidate import Elf

    obj = Elf(candidate)
    names = set()
    for name, _value, _size, info, _other, shndx in obj.symbols:
        if (name and info & 0xF != 3 and 0 < shndx < len(obj.names)
                and obj.names[shndx] in (".data", ".rodata", ".bss", ".sdata", ".sbss")):
            names.add(name)
    return names


def compile_split_half(source_path: Path) -> bytes:
    """Compile one half alone with the project compiler and return its object."""

    import tempfile

    relative = source_path.relative_to(ROOT)
    with tempfile.TemporaryDirectory(dir=ROOT / "build") as directory:
        output = Path(directory) / "half.o"
        result = subprocess.run(
            [sys.executable, str(ROOT / "scripts" / "compile_c.py"), "--profile", "us",
             "--output", str(output), str(relative)],
            cwd=ROOT, capture_output=True, text=True,
        )
        if result.returncode or not output.is_file():
            errors = [line for line in result.stderr.splitlines() if "rror" in line][-3:]
            raise ProjectStateError(
                f"{relative} does not compile alone: " + (" | ".join(errors) or "compiler failed")
            )
        return output.read_bytes()


def game_rom_readers(code_base: int):
    """Return readers of the checksum-validated US GAME code and data images by address."""

    import rzip_archive
    import verify_game_rodata

    layout = json.loads((ROOT / "config" / "rzip_layouts.json").read_text())["profiles"]["us"]
    rom, _ = rzip_archive.normalize_rom((ROOT / layout["default_rom"]).read_bytes())
    if hashlib.sha1(rom).hexdigest() not in layout["normalized_sha1"]:
        raise ProjectStateError("a completed split needs a checksum-validated US ROM")
    code = rzip_archive.parse_game_archive(
        rom[int(layout["game_start"], 0):int(layout["game_end"], 0)]
    ).code
    data, data_base = verify_game_rodata.rom_game_data()

    def read(image: bytes, base: int):
        def reader(address: int, size: int) -> bytes:
            start = address - base
            if start < 0 or start + size > len(image):
                raise ProjectStateError(f"0x{address:08X} lies outside the GAME image")
            return image[start:start + size]
        return reader

    return read(code, code_base), read(data, data_base)


def split_external_addresses() -> dict[str, int]:
    """Addresses of the symbols the reviewed symbol files name."""

    result: dict[str, int] = {}
    for name in SPLIT_SYMBOL_FILES:
        path = ROOT / name
        if path.is_file():
            for symbol, address in re.findall(
                r"^\s*([A-Za-z_.$][\w.$]*)\s*=\s*(0x[0-9A-Fa-f]+)\s*;", path.read_text(), re.M
            ):
                result.setdefault(symbol, int(address, 16))
    return result


def game_rodata_placements(script: str, stem: str) -> list[tuple[str, int, str]]:
    """Reviewed `.rodata` placements of one GAME object: (output section, address, input section)."""

    found = [(match[1], int(match[2], 16), match[4])
             for match in game_placement_pattern(stem, r"\.rodata[\w.]*").finditer(script)]
    mentions = len(re.findall(rf"\*{re.escape(stem)}\.o\(\.rodata", script))
    if mentions != len(found):
        raise ProjectStateError(
            f"{stem}: {mentions - len(found)} .rodata placement(s) in config/game/us-rodata.ld are not "
            "in the reviewed one-statement form; the split cannot rewrite them")
    return found


def game_placement_pattern(stem: str | None, section: str) -> re.Pattern[str]:
    """One whole placement statement of `us-rodata.ld`, on one line or several.

    Groups: output section, address, object stem, input section.
    """

    obj = r"\w+" if stem is None else re.escape(stem)
    return re.compile(
        rf"[ \t]*\.(game_rodata_\w+)\s+0x([0-9A-Fa-f]+)\s+\(INFO\)\s*:\s*SUBALIGN\(4\)\s*"
        rf"\{{\s*\*({obj})\.o\(({section})\);?\s*\}}[ \t]*\n")


def remove_placement_claims(script: str, names: set[str]) -> str:
    """Remove the base symbols, payload sizes and size assertions of the output sections `names`."""

    for name in names:
        script = re.sub(rf"(?m)^[ \t]*__{name}_(?:base|payload_size)\s*=[^;\n]*;[ \t]*\n", "", script)
        script = re.sub(rf"(?m)^[ \t]*ASSERT\(SIZEOF\(\.{name}\)[^\"]*\"[^\"]*\"\s*\)[ \t]*;?[ \t]*\n", "", script)
    return script


def game_rodata_own_ground(script: str, stem: str, rodata_start: int,
                           image_end: int | None = None) -> tuple[int, int]:
    """The address range around `rodata_start` in which no other object has a reviewed `.rodata` placement.

    It runs from the end of the nearest placement below to the start of the
    nearest one above, or to `image_end`, the end of the GAME data image, when
    none stands above. An `extern` of the unit that reaches into it stands for
    data no placed object defines.
    """

    below: list[int] = []
    above: list[int] = []
    for match in game_placement_pattern(None, r"\.rodata[\w.]*").finditer(script):
        if match[3] == stem:
            continue
        address = int(match[2], 16)
        if address > rodata_start:
            above.append(address)
            continue
        size = re.search(rf"ASSERT\(SIZEOF\(\.{match[1]}\)\s*==\s*0x([0-9A-Fa-f]+)", script)
        below.append(min(address + (int(size[1], 16) if size else 0), rodata_start))
    return (max(below) if below else rodata_start,
            min(above) if above else max(image_end or rodata_start, rodata_start))


def game_data_image_end() -> int:
    """Address just past the GAME data image of the checksum-validated US ROM."""

    import verify_game_rodata

    data, base = verify_game_rodata.rom_game_data()
    return base + len(data)


def rewrite_split_rodata_placements(
    script: str, stem: str, halves: list[tuple[str, int, int]], comment: str | None = None
) -> str:
    """Replace every reviewed `.rodata` placement of `stem` by one whole placement per half.

    `halves` holds (object stem, address, section size) for each half that has
    a `.rodata`. The size asserted is the whole section, so nothing is trimmed.
    The new lines take the place of the unit's first placement and keep the
    comment above it; a comment line directly above a later piece of a split
    layout goes with that piece. A unit that had no placement gets its halves,
    under `comment`, after the `.rodata` placement with the nearest lower
    address; the script is not in address order.
    """

    inserted = "".join(
        f"    .game_rodata_{name.removeprefix('game_').lower()} 0x{address:08X} (INFO) : "
        f"SUBALIGN(4) {{ *{name}.o(.rodata) }}\n"
        for name, address, _ in halves
    )
    matches = list(game_placement_pattern(stem, r"\.rodata[\w.]*").finditer(script))
    names = {match[1] for match in matches}
    if matches:
        pieces: list[str] = []
        position = 0
        for index, match in enumerate(matches):
            start = match.start()
            if index:
                line = script.rfind("\n", 0, max(start - 1, 0)) + 1
                if line >= position and re.fullmatch(r"[ \t]*/\*[^\n]*\*/[ \t]*\n", script[line:start]):
                    start = line
            pieces.append(script[position:start])
            if not index:
                pieces.append(inserted)
            position = match.end()
        pieces.append(script[position:])
        text = "".join(pieces)
    else:
        others = list(game_placement_pattern(None, r"\.rodata[\w.]*").finditer(script))
        if not others:
            raise ProjectStateError("config/game/us-rodata.ld has no .rodata placement to follow")
        first_address = min(address for _, address, _ in halves) if halves else 0
        lower = [match for match in others if int(match[2], 16) < first_address]
        position = (max(lower, key=lambda match: int(match[2], 16)).end() if lower else others[0].start())
        note = f"    /* {comment} */\n" if comment else ""
        text = script[:position] + note + inserted + script[position:]
    new_names = {f"game_rodata_{name.removeprefix('game_').lower()}" for name, _, _ in halves}
    text = remove_placement_claims(text, names | new_names).rstrip("\n") + "\n"
    for name, _, size in halves:
        text += (f"ASSERT(SIZEOF(.game_rodata_{name.removeprefix('game_').lower()}) == 0x{size:X}, "
                 f"\"{name} whole .rodata section changed\")\n")
    return text


def game_data_placement(script: str, stem: str) -> tuple[str, int, int] | None:
    """Reviewed `.data` placement of one GAME object: (output section, address, asserted size)."""

    match = game_placement_pattern(stem, r"\.data").search(script)
    if match is None:
        return None
    size = re.search(rf"ASSERT\(SIZEOF\(\.{match[1]}\)\s*==\s*0x([0-9A-Fa-f]+)", script)
    if size is None:
        raise ProjectStateError(f"{stem}: the .data placement has no size assertion")
    return match[1], int(match[2], 16), int(size[1], 16)


def rewrite_split_data_placements(
    script: str, stem: str, halves: list[tuple[str, int, int]]
) -> str:
    """Replace the reviewed `.data` placement of `stem` by one whole placement per half.

    `halves` holds (object stem, address, section size) for each half that has
    a `.data`. The new lines and assertions take the place of the old ones. The
    payload-size symbol is dropped: without it the whole section is compared
    with the ROM.
    """

    match = game_placement_pattern(stem, r"\.data").search(script)
    if match is None:
        raise ProjectStateError(f"{stem} has no reviewed .data placement to replace")
    old = match[1]
    names = {name: f"game_rodata_{name.removeprefix('game_')}_data" for name, _, _ in halves}
    claim = re.search(rf"(?m)^[ \t]*ASSERT\(SIZEOF\(\.{old}\)[^\"]*\"[^\"]*\"\s*\)[ \t]*;?[ \t]*\n", script)
    if claim is None or claim.start() < match.end():
        raise ProjectStateError(f"{stem}: the .data size assertion does not follow its placement")
    placed = "".join(f"    .{names[name]} 0x{address:08X} (INFO) : SUBALIGN(4) {{ *{name}.o(.data) }}\n"
                     for name, address, _ in halves)
    claims = "".join(f"ASSERT(SIZEOF(.{names[name]}) == 0x{size:X}, \"{name} whole .data section changed\")\n"
                     for name, _, size in halves)
    tail = remove_placement_claims(script[claim.end():], {old} | set(names.values()))
    return (script[:match.start()] + placed
            + remove_placement_claims(script[match.end():claim.start()], {old} | set(names.values()))
            + claims + tail)


def rewrite_split_data_owners(
    content: str, source: str, halves: list[tuple[str, int]], section: str = ".rodata"
) -> str:
    """Replace the owner rows of `source` in `section` by one row per half: (source, address).

    `.rodata` also takes the rows of a split layout (`.rodata.<x>`). The rows
    of a unit that had none follow the row of that section with the nearest
    lower address, or stand before the first higher one.
    """

    def in_section(row: dict[str, Any]) -> bool:
        name = str(row.get("section", ""))
        return name == section or (section == ".rodata" and name.startswith(".rodata."))

    data = json.loads(content)
    owners = data["owners"]["game"]
    replaced = [
        index for index, row in enumerate(owners)
        if in_section(row) and source in row.get("owner", {}).get("sources", [])
    ]
    rows = []
    for half_source, address in sorted(halves, key=lambda half: half[1]):
        raw = half_source.replace("src/done/game/", "src/game/", 1)
        rows.append({
            "address": f"0x{address:08X}", "section": section,
            "owner": {"sources": [raw, half_source] if raw != half_source else [half_source]},
        })
    if replaced:
        position = replaced[0]
    else:
        first_address = min((address for _, address in halves), default=0)
        lower = [index for index, row in enumerate(owners)
                 if in_section(row) and int(str(row["address"]), 16) < first_address]
        higher = [index for index, row in enumerate(owners)
                  if in_section(row) and int(str(row["address"]), 16) > first_address]
        position = (1 + max(lower, key=lambda index: int(str(owners[index]["address"]), 16)) if lower
                    else min(higher) if higher else len(owners))
    # The new rows take the place of the unit's first row; every other row keeps its position.
    data["owners"]["game"] = [
        *(row for index, row in enumerate(owners[:position]) if index not in replaced),
        *rows,
        *(row for index, row in enumerate(owners[position:], position) if index not in replaced),
    ]
    return json.dumps(data, indent=2) + "\n"


def split_completed_source_unit(
    args: argparse.Namespace,
    functions_data: dict[str, Any],
    units_data: dict[str, Any],
    functions: list[dict[str, Any]],
    units: list[dict[str, Any]],
    unit: dict[str, Any],
) -> None:
    """Split one completed GAME C unit where the ROM shows two original objects.

    The source text, the function records and the boundary evidence move as
    they are. The split is recorded only when each half, compiled alone,
    equals the ROM with its whole `.text` and `.rodata` (see
    `source_unit_split_check`); otherwise every file is put back.
    """

    import source_unit_split_check
    import split_game_rodata

    source, new_source = args.source, args.new_source
    page = args.completed_evidence
    page_path = ROOT / page
    if (not page.startswith("docs/evidence/") or not page.endswith(".md") or ".." in Path(page).parts
            or not page_path.is_file()):
        raise ProjectStateError("--completed-evidence must name an existing page below docs/evidence/")
    evidence = unit.get("boundary_evidence")
    if not isinstance(evidence, dict) or "us" not in evidence:
        raise ProjectStateError("split requires reviewed US boundary evidence")
    if set(unit["regions"]) != {"us"} or unit["regions"]["us"].get("state") != "complete":
        raise ProjectStateError("a completed split needs a complete US-only unit")
    members = [entry for entry in functions if entry["symbol"] in unit["functions"]]
    if {member.get("overlay", "main") for member in members} != {"game"}:
        raise ProjectStateError("completed splits are supported for GAME units only")
    if not source.startswith("src/done/game/"):
        raise ProjectStateError("a completed GAME unit lives below src/done/game/")
    new_parts = Path(new_source).parts
    if (Path(new_source).parent != Path(source).parent or not new_source.endswith(".c")
            or ".." in new_parts):
        raise ProjectStateError("--new-source must be a C file beside the unit that is split")
    if new_source == source or any(other["source"] == new_source for other in units):
        raise ProjectStateError(f"source unit already registered: {new_source}")
    source_path, new_path = ROOT / source, ROOT / new_source
    if new_path.exists() or new_path.is_symlink():
        raise ProjectStateError(f"refusing to overwrite existing source: {new_source}")
    if source_path.is_symlink() or not source_path.is_file():
        raise ProjectStateError(f"source unit file is missing or symlinked: {source}")
    stem, new_stem = Path(source).stem, Path(new_source).stem
    if not re.fullmatch(r"\w+", new_stem):
        raise ProjectStateError("--new-source must have a plain name: it becomes a section name")
    if stem in split_game_rodata.LAYOUTS or new_stem in split_game_rodata.LAYOUTS:
        raise ProjectStateError(
            f"{stem} still has a reviewed split layout; remove it from scripts/split_game_rodata.py "
            "and from GAME_SPLIT_RODATA_OBJS in the Makefile first: two whole objects need none"
        )

    try:
        split = int(args.us_split, 0)
    except ValueError as error:
        raise ProjectStateError("--us-split must be a hexadecimal offset") from error
    start = int(unit["regions"]["us"]["start"], 0)
    end = int(unit["regions"]["us"]["end"], 0)
    alignment = source_unit_alignment("game")
    if split % alignment:
        raise ProjectStateError(f"split offset 0x{split:X} must be {alignment}-byte aligned")
    if not start < split < end:
        raise ProjectStateError(
            f"split offset 0x{split:X} must lie strictly inside {format_range(start, end)}"
        )
    map_path = profile_map_path("us", "game")
    if split in {offset for offset, _, _ in mapped_subsegments("us", "game")}:
        raise ProjectStateError(
            f"the unit already has a map boundary at 0x{split:X} in {map_path.relative_to(ROOT)}"
        )
    old_name = source.removeprefix("src/").removesuffix(".c")
    new_name = new_source.removeprefix("src/").removesuffix(".c")
    map_text = map_path.read_text(encoding="utf-8")
    pattern = (rf"(?m)^([ \t]*-[ \t]*\[)0x{start:X}(,[ \t]*c,[ \t]*)"
               rf"{re.escape(old_name)}(\][ \t]*)$")
    mapped = list(re.finditer(pattern, map_text, flags=re.IGNORECASE))
    if len(mapped) != 1:
        raise ProjectStateError(f"could not identify one exact C mapping for {source}")
    line = mapped[0]
    map_content = (map_text[:line.end()] + f"\n{line[1]}0x{split:X}{line[2]}{new_name}{line[3]}"
                   + map_text[line.end():])

    by_regional_symbol = {
        function.symbol: function for function in parse_assembly_functions("us", "game")
    }
    member_offsets: dict[str, int] = {}
    for member in members:
        function = by_regional_symbol.get(member["regions"]["us"]["symbol"])
        if function is None:
            raise ProjectStateError(
                f"{member['regions']['us']['symbol']} is missing from the US reference assembly"
            )
        member_offsets[member["symbol"]] = function.offset
    if split not in member_offsets.values():
        starts = ", ".join(f"0x{offset:X}" for offset in sorted(member_offsets.values()))
        raise ProjectStateError(
            f"split offset 0x{split:X} is not a member start (members begin at {starts})"
        )
    ordered = sorted(members, key=lambda member: member_offsets[member["symbol"]])
    retained = [member for member in ordered if member_offsets[member["symbol"]] < split]
    moved = [member for member in ordered if member_offsets[member["symbol"]] >= split]
    bases = {int(member["regions"]["us"]["vram"], 0) - member_offsets[member["symbol"]]
             for member in members}
    if len(bases) != 1:
        raise ProjectStateError(f"{source} members do not share one code base address")
    code_base = bases.pop()

    content = source_path.read_text(encoding="utf-8")
    head, tail = split_source_unit_content(content, source, new_source, page, retained, moved)
    # A completed unit's header names its path before integration.
    tail = tail.replace(f" * Reviewed source unit: {new_source}",
                        f" * Reviewed source unit: {new_source.replace('src/done/game/', 'src/game/', 1)}", 1)

    script_path, owners_path = ROOT / GAME_RODATA_SCRIPT, ROOT / DATA_OWNERS_FILE
    script = script_path.read_text(encoding="utf-8")
    placed = game_rodata_placements(script, stem)
    if getattr(args, "rodata_start", None):
        try:
            rodata_start = int(args.rodata_start, 0)
        except ValueError as error:
            raise ProjectStateError("--rodata-start must be a hexadecimal address") from error
    elif placed:
        rodata_start = min(address for _, address, _ in placed)
    else:
        raise ProjectStateError(f"{stem} has no reviewed .rodata placement; give --rodata-start")
    data_placed = game_data_placement(script, stem)

    moved_ids = [member["symbol"] for member in moved]
    retained_ids = [member["symbol"] for member in retained]
    updated_entries = [
        {**entry, "source": new_source} if entry["symbol"] in moved_ids else entry
        for entry in functions
    ]
    changed = [(old, new) for old, new in zip(functions, updated_entries) if old != new]
    if (len(updated_entries) != len(functions) or len(changed) != len(moved_ids)
            or any({**old, "source": new_source} != new for old, new in changed)):
        raise ProjectStateError("a split may change nothing of a function record but its source")
    updated_functions = {**functions_data, "functions": updated_entries}
    first_unit = {
        **unit,
        "functions": retained_ids,
        "regions": {"us": {**unit["regions"]["us"], "end": f"0x{split:X}"}},
    }
    second_unit = {
        "source": new_source,
        "functions": moved_ids,
        "integration": "c",
        "boundary_evidence": {"us": {**json.loads(json.dumps(evidence["us"])), "reference": page}},
        "regions": {"us": {**unit["regions"]["us"], "start": f"0x{split:X}", "end": f"0x{end:X}"}},
    }
    position = units.index(unit)
    updated_units = {
        **units_data,
        "source_units": [*units[:position], first_unit, second_unit, *units[position + 1:]],
    }
    validated_functions = validate_functions(updated_functions)

    paths = (source_path, new_path, FUNCTIONS_FILE, SOURCE_UNITS_FILE, SUMMARY_FILE, DOCUMENT_FILE,
             map_path, script_path, owners_path)
    snapshots = {path: path.read_bytes() if path.exists() else None for path in paths}
    try:
        source_path.write_text(head, encoding="utf-8")
        first_object = compile_split_half(source_path)
        # What the first object defines above its first function is its own: the copy in the new
        # file would define it a second time.
        moved_text = content[len(head.rstrip("\r\n")):].lstrip("\r\n")
        if not tail.endswith(moved_text):
            raise ProjectStateError(f"could not tell the copied declarations of {new_source} from its own text")
        copied, dropped = drop_object_definitions(
            tail[:len(tail) - len(moved_text)], defined_data_objects(first_object))
        tail = copied + moved_text
        with new_path.open("x", encoding="utf-8") as output:
            output.write(tail)
        rom_code, rom_data = game_rom_readers(code_base)
        externals = split_external_addresses()
        try:
            first_half, second_half = source_unit_split_check.check_split(
                first_object, compile_split_half(new_path),
                start=code_base + start, split=code_base + split, end=code_base + end,
                rodata_start=rodata_start, rom_code=rom_code, rom_data=rom_data,
                resolve=externals.get, labels=(stem, new_stem),
                data_start=data_placed[1] if data_placed else None,
                own_ground=game_rodata_own_ground(script, stem, rodata_start, game_data_image_end()),
            )
        except source_unit_split_check.SplitCheckError as error:
            raise ProjectStateError(f"the halves are not two whole objects: {error}") from error
        halves = [(name, half.rodata_address, half.rodata_size)
                  for name, half in ((stem, first_half), (new_stem, second_half)) if half.rodata_size]
        data_halves = [(name, half.data_address, half.data_size)
                       for name, half in ((stem, first_half), (new_stem, second_half)) if half.data_size]
        placements = rewrite_split_rodata_placements(
            script, stem, halves, comment=f"Two original objects: {page}.")
        owner_sources = {stem: source, new_stem: new_source}
        owner_rows = rewrite_split_data_owners(
            owners_path.read_text(encoding="utf-8"), source,
            [(owner_sources[name], address) for name, address, _ in halves])
        if data_placed:
            if sum(size for _, _, size in data_halves) != data_placed[2]:
                raise ProjectStateError(
                    f"the halves' .data sections hold 0x{sum(size for _, _, size in data_halves):X} bytes, "
                    f"not the 0x{data_placed[2]:X} of the unit's reviewed .data placement at "
                    f"0x{data_placed[1]:08X}; define every variable of that range in one of the halves")
            placements = rewrite_split_data_placements(placements, stem, data_halves)
            owner_rows = rewrite_split_data_owners(
                owner_rows, source, [(owner_sources[name], address) for name, address, _ in data_halves],
                section=".data")
        script_path.write_text(placements, encoding="utf-8")
        owners_path.write_text(owner_rows, encoding="utf-8")
        map_path.write_text(map_content, encoding="utf-8")
        validate_source_units(updated_units, validated_functions)
        validate_deferred_candidate_sources(validated_functions)
        validate_blocked_raw_sources(validated_functions)
        write_json(FUNCTIONS_FILE, updated_functions)
        write_json(SOURCE_UNITS_FILE, updated_units)
        render_progress(validated_functions)
    except BaseException:
        for path, snapshot in snapshots.items():
            if snapshot is None:
                path.unlink(missing_ok=True)
            else:
                path.write_bytes(snapshot)
        raise
    print(
        f"Split completed source unit {source} at us=0x{split:X}: "
        f"{source}={format_range(start, split)} ({len(retained)} functions, "
        f".rodata 0x{first_half.rodata_address:08X}+0x{first_half.rodata_size:X}); "
        f"{new_source}={format_range(split, end)} ({len(moved)} functions, "
        f".rodata 0x{second_half.rodata_address:08X}+0x{second_half.rodata_size:X}). "
        + "".join(f"{name} .data 0x{address:08X}+0x{size:X}. " for name, address, size in data_halves)
        + (f"Not copied to {new_source}, as {stem} defines them: {', '.join(dropped)}. " if dropped else "")
        + f"Each half equals the ROM as a whole object. Prune the copied declarations in both files "
        f"and record the boundary in {page}."
    )


def split_source_unit(args: argparse.Namespace) -> None:
    """Split one reviewed raw-ASM or mixed unit at a proven original object boundary.

    A mixed unit is already mapped as C, so the split inserts the new unit's C
    map entry at the boundary in the same transaction; both halves stay mixed.
    """

    source = args.source
    new_source = args.new_source
    functions_data = load_json(FUNCTIONS_FILE)
    units_data = load_json(SOURCE_UNITS_FILE)
    functions = validate_functions(functions_data)
    units = validate_source_units(units_data, functions)
    unit = next((unit for unit in units if unit["source"] == source), None)
    if unit is None:
        raise ProjectStateError(f"source unit not registered: {source}")
    integration = unit.get("integration")
    completed_evidence = getattr(args, "completed_evidence", None)
    if integration == "c" and completed_evidence:
        split_completed_source_unit(args, functions_data, units_data, functions, units, unit)
        return
    if completed_evidence:
        raise ProjectStateError("--completed-evidence applies to completed C units only")
    if integration not in {"raw_asm", "mixed"}:
        raise ProjectStateError(
            "split requires a raw-ASM or mixed source unit; completed C units keep their mapped extent"
        )
    evidence = unit.get("boundary_evidence")
    if not isinstance(evidence, dict) or "us" not in evidence:
        raise ProjectStateError("split requires reviewed US boundary evidence")
    if set(unit["regions"]) != {"us"}:
        raise ProjectStateError("split supports source units with US regions only")
    members = [entry for entry in functions if entry["symbol"] in unit["functions"]]
    overlays = {member.get("overlay", "main") for member in members}
    if len(overlays) != 1:
        raise ProjectStateError(f"{source} cannot span multiple overlays")
    overlay = overlays.pop()
    validate_registration_source(new_source, overlay)
    if new_source == source or any(unit["source"] == new_source for unit in units):
        raise ProjectStateError(f"source unit already registered: {new_source}")
    new_path = ROOT / new_source
    if new_path.exists() or new_path.is_symlink():
        raise ProjectStateError(f"refusing to overwrite existing source: {new_source}")
    source_path = ROOT / source
    if source_path.is_symlink() or not source_path.is_file():
        raise ProjectStateError(f"source unit file is missing or symlinked: {source}")

    try:
        split = int(args.us_split, 0)
    except ValueError as error:
        raise ProjectStateError("--us-split must be a hexadecimal offset") from error
    start = int(unit["regions"]["us"]["start"], 0)
    end = int(unit["regions"]["us"]["end"], 0)
    alignment = source_unit_alignment(overlay)
    if split % alignment:
        raise ProjectStateError(
            f"split offset 0x{split:X} must be {alignment}-byte aligned"
        )
    if not start < split < end:
        raise ProjectStateError(
            f"split offset 0x{split:X} must lie strictly inside {format_range(start, end)}"
        )
    offsets = {offset for offset, _, _ in mapped_subsegments("us", overlay)}
    map_path = profile_map_path("us", overlay)
    map_content = None
    if integration == "raw_asm" and split not in offsets:
        raise ProjectStateError(
            f"split offset 0x{split:X} must already exist in "
            f"{map_path.relative_to(ROOT)}"
        )
    if integration == "mixed":
        if split in offsets:
            raise ProjectStateError(
                f"mixed unit already has a map boundary at 0x{split:X} in "
                f"{map_path.relative_to(ROOT)}"
            )
        old_name = source.removeprefix("src/").removesuffix(".c")
        new_name = new_source.removeprefix("src/").removesuffix(".c")
        content = map_path.read_text(encoding="utf-8")
        pattern = (rf"(?m)^([ \t]*-[ \t]*\[)0x{start:X}(,[ \t]*c,[ \t]*)"
                   rf"{re.escape(old_name)}(\][ \t]*)$")
        matches = list(re.finditer(pattern, content, flags=re.IGNORECASE))
        if len(matches) != 1:
            raise ProjectStateError(f"could not identify one exact C mapping for {source}")
        line = matches[0]
        inserted = f"\n{line[1]}0x{split:X}{line[2]}{new_name}{line[3]}"
        map_content = content[:line.end()] + inserted + content[line.end():]
    by_regional_symbol = {
        function.symbol: function for function in parse_assembly_functions("us", overlay)
    }
    member_offsets: dict[str, int] = {}
    for member in members:
        regional_symbol = member["regions"]["us"]["symbol"]
        function = by_regional_symbol.get(regional_symbol)
        if function is None:
            raise ProjectStateError(f"{regional_symbol} is missing from the US reference assembly")
        member_offsets[member["symbol"]] = function.offset
    if split not in member_offsets.values():
        starts = ", ".join(f"0x{offset:X}" for offset in sorted(member_offsets.values()))
        raise ProjectStateError(
            f"split offset 0x{split:X} is not a member start (members begin at {starts})"
        )
    ordered = sorted(members, key=lambda member: member_offsets[member["symbol"]])
    retained = [member for member in ordered if member_offsets[member["symbol"]] < split]
    moved = [member for member in ordered if member_offsets[member["symbol"]] >= split]
    if not retained or not moved:
        raise ProjectStateError("split must leave members on both sides of the boundary")

    content = source_path.read_text(encoding="utf-8")
    reference = evidence["us"]["reference"]
    head, tail = split_source_unit_content(
        content, source, new_source, reference, retained, moved
    )

    moved_ids = [member["symbol"] for member in moved]
    retained_ids = [member["symbol"] for member in retained]
    updated_entries = [
        {**entry, "source": new_source} if entry["symbol"] in moved_ids else entry
        for entry in functions
    ]
    updated_functions = {**functions_data, "functions": updated_entries}
    by_id = {entry["symbol"]: entry for entry in updated_entries}
    first_unit = {
        **unit,
        "functions": retained_ids,
        "regions": {
            "us": {
                **unit["regions"]["us"],
                "end": f"0x{split:X}",
                "state": source_unit_work_state([by_id[identifier] for identifier in retained_ids]),
            }
        },
    }
    second_unit = {
        "source": new_source,
        "functions": moved_ids,
        "integration": integration,
        "boundary_evidence": json.loads(json.dumps(evidence)),
        "regions": {
            "us": {
                "state": source_unit_work_state([by_id[identifier] for identifier in moved_ids]),
                "start": f"0x{split:X}",
                "end": f"0x{end:X}",
            }
        },
    }
    position = units.index(unit)
    updated_units = {
        **units_data,
        "source_units": [*units[:position], first_unit, second_unit, *units[position + 1 :]],
    }
    validated_functions = validate_functions(updated_functions)

    paths = (source_path, new_path, FUNCTIONS_FILE, SOURCE_UNITS_FILE, SUMMARY_FILE, DOCUMENT_FILE,
             map_path)
    snapshots = {path: path.read_bytes() if path.exists() else None for path in paths}
    try:
        source_path.write_text(head, encoding="utf-8")
        with new_path.open("x", encoding="utf-8") as output:
            output.write(tail)
        if map_content is not None:
            map_path.write_text(map_content, encoding="utf-8")
        validate_source_units(updated_units, validated_functions)
        validate_deferred_candidate_sources(validated_functions)
        validate_blocked_raw_sources(validated_functions)
        write_json(FUNCTIONS_FILE, updated_functions)
        write_json(SOURCE_UNITS_FILE, updated_units)
        render_progress(validated_functions)
    except BaseException:
        for path, snapshot in snapshots.items():
            if snapshot is None:
                path.unlink(missing_ok=True)
            else:
                path.write_bytes(snapshot)
        raise
    print(
        f"Split reviewed source unit {source} at us=0x{split:X}: "
        f"{source}={format_range(start, split)} ({len(retained)} functions); "
        f"{new_source}={format_range(split, end)} ({len(moved)} functions, skeleton=created). "
        f"Review shared declarations in both files and record the boundary in {reference}."
    )


def split_reviewed_source(
    source: str, content: str, reference: str, pending: list[str]
) -> tuple[str, list[str], str]:
    """Return a unit file's prelude, include lines and text after its header.

    A header with extra notes or a per-file compiler directive describes one
    object only, so it is refused rather than dropped or applied to the others.
    """

    if "\r" in content:
        raise ProjectStateError(f"{source} uses CRLF line endings; merge supports LF only")
    span = source_unit_header_span(content)
    if span is None:
        raise ProjectStateError(f"{source} lacks a reviewed source-unit header")
    # Completed units keep the header they had before moving to src/done/.
    names = dict.fromkeys((source, "src/" + source.removeprefix("src/").removeprefix("done/")))
    if content[slice(*span)] not in {
        source_unit_header_comment(name, reference, pending).rstrip("\n") for name in names
    }:
        raise ProjectStateError(
            f"{source} header differs from the generated reviewed header; "
            "move extra notes out of it first"
        )
    body = content[span[1] :]
    if "Reviewed source unit:" in body:
        raise ProjectStateError(f"{source} has more than one reviewed source-unit header")
    if "CONKER_COMPILE_WITH" in content:
        raise ProjectStateError(
            f"{source} has its own compiler flags, which cannot apply to a merged unit"
        )
    top = content[: span[0]].splitlines()
    includes = [line.rstrip() for line in top if line.startswith("#include ")]
    first = next((i for i, line in enumerate(top) if line.startswith("#include ")), len(top))
    if any(line.strip() and not line.startswith("#include ") for line in top[first:]):
        raise ProjectStateError(f"{source} has other text inside its include block")
    return "\n".join(top[:first]).strip("\n"), includes, body.strip("\n")


def merge_source_unit_content(
    target: str, evidence_reference: str, units: list[dict[str, Any]],
    members: list[list[dict[str, Any]]], contents: list[str],
) -> str:
    """Join reviewed unit files in address order into one reviewed C file."""

    preludes: list[str] = []
    texts: list[source_unit_merge.Member] = []
    for unit, owned, content in zip(units, members, contents):
        source = unit["source"]
        listed = {member["symbol"]: member for member in owned}
        pending = [name for name in unit["functions"] if not is_complete(listed[name])]
        prelude, includes, body = split_reviewed_source(
            source, content, unit["boundary_evidence"]["us"]["reference"], pending
        )
        for member in owned:
            for name in dict.fromkeys((member["symbol"], member["regions"]["us"]["symbol"])):
                body = body.replace(global_asm_pragma(source, name), global_asm_pragma(target, name))
        preludes.append(prelude)
        texts.append(source_unit_merge.Member(source, includes, body))
    if len(set(preludes)) != 1:
        raise ProjectStateError(
            "the merged files have different text above their includes, "
            "which would change what the shared headers declare"
        )
    try:
        includes, bodies = source_unit_merge.merge(ROOT, texts)
    except source_unit_merge.MergeConflict as error:
        raise ProjectStateError(f"cannot merge into one file: {error}") from error

    ordered = [member for owned in members for member in owned]
    pending = [member["symbol"] for member in ordered if not is_complete(member)]
    top = "\n".join(filter(None, (preludes[0], "\n".join(includes))))
    header = source_unit_header_comment(target, evidence_reference, pending)
    merged = "\n".join(filter(None, (
        f"{top}\n" if top else "", header,
        "\n\n".join(filter(None, (body.strip("\n") for body in bodies))) + "\n",
    )))

    expected = []
    for member in ordered:
        names = dict.fromkeys((member["symbol"], member["regions"]["us"]["symbol"]))
        present = [pragma for name in names
                   if (pragma := global_asm_pragma(target, name)) in merged]
        if len(present) != (0 if is_complete(member) else 1):
            raise ProjectStateError(
                f"{member['symbol']} must "
                + ("not use GLOBAL_ASM" if is_complete(member)
                   else "keep exactly one GLOBAL_ASM; finish or defer its active C first")
            )
        expected.extend(present)
    if re.findall(r"(?m)^[ \t]*(#[ \t]*pragma[ \t]+GLOBAL_ASM\([^\n]*?)[ \t]*$", merged) != expected:
        raise ProjectStateError(
            "GLOBAL_ASM placeholders do not match the unfinished members in address order"
        )
    previous = 0
    for member in ordered:
        start, end = member_source_item_span(merged, target, member)
        if start < previous:
            raise ProjectStateError(f"{member['symbol']} is not in address order in its source file")
        previous = end
    if not source_unit_header_follows_includes(merged):
        raise ProjectStateError("the merged header would not follow its includes")
    return merged


def merge_map_entries(
    content: str, entries: list[tuple[int, str, str | None]], units: list[dict[str, Any]],
    end: int, target: str, map_name: str,
) -> str:
    """Replace the units' consecutive map lines with one entry for the target."""

    raw = units[0]["integration"] == "raw_asm"
    names = [unit["source"].removeprefix("src/").removesuffix(".c") for unit in units]
    expected = [
        (int(unit["regions"]["us"]["start"], 0), "asm" if raw else "c", None if raw else name)
        for unit, name in zip(units, names)
    ]
    start = expected[0][0]
    if [entry for entry in entries if start <= entry[0] < end] != expected:
        raise ProjectStateError(
            f"{map_name} does not hold exactly one "
            f"{'raw-ASM' if raw else 'C'} entry for each merged unit, so one entry cannot replace them"
        )
    lines = content.splitlines(keepends=True)
    patterns = [
        re.compile(
            rf"([ \t]*-[ \t]*\[0x)0*{offset:X}(,[ \t]*"
            + ("asm" if raw else rf"c,[ \t]*{re.escape(name)}")
            + r"[ \t]*\][ \t]*\n?)",
            re.IGNORECASE,
        )
        for (offset, _, _), name in zip(expected, names)
    ]
    found = [[i for i, line in enumerate(lines) if pattern.fullmatch(line)] for pattern in patterns]
    first = found[0][0] if found[0] else -1
    if found != [[first + index] for index in range(len(units))]:
        raise ProjectStateError(f"{map_name} entries for the merged units are not consecutive plain lines")
    replacement = lines[first]
    if not raw:
        # The offset cannot contain a unit name, so only the name field changes.
        head, tail = replacement.rsplit(names[0], 1)
        replacement = head + target.removeprefix("src/").removesuffix(".c") + tail
    merged = "".join([*lines[:first], replacement, *lines[first + len(units) :]])
    for name in names:
        if f"src/{name}.c" != target and re.search(rf"(?<![\w/]){re.escape(name)}(?![\w/])", merged):
            raise ProjectStateError(f"{map_name} names {name} in another entry; review it first")
    return merged


def merge_source_units(args: argparse.Namespace) -> None:
    """Merge adjacent reviewed units proven to be one original object.

    This is the inverse of split_source_unit. The merged unit takes the first
    unit's name. Nothing is built here, so integrated units always become one
    mixed unit outside src/done/; ``progress integrate`` completes it again
    after building the merged object.
    """

    sources = [args.source, *args.merge_sources]
    reference = args.evidence_reference
    if len(sources) < 2 or len(set(sources)) != len(sources):
        raise ProjectStateError("merge requires two or more distinct source units")
    if (not reference.startswith("docs/evidence/") or not reference.endswith(".md")
            or ".." in Path(reference).parts or not (ROOT / reference).is_file()):
        raise ProjectStateError(
            f"--evidence-reference must be an existing docs/evidence/ Markdown file: {reference}"
        )
    functions_data = load_json(FUNCTIONS_FILE)
    units_data = load_json(SOURCE_UNITS_FILE)
    functions = validate_functions(functions_data)
    units = validate_source_units(units_data, functions)
    validate_deferred_candidate_sources(functions)
    validate_blocked_raw_sources(functions)
    by_source = {unit["source"]: unit for unit in units}
    by_id = {entry["symbol"]: entry for entry in functions}
    selected: list[dict[str, Any]] = []
    overlays: set[str] = set()
    contents: list[str] = []
    for source in sources:
        unit = by_source.get(source)
        if unit is None:
            raise ProjectStateError(f"source unit not registered: {source}")
        evidence = unit.get("boundary_evidence")
        if not isinstance(evidence, dict) or "us" not in evidence:
            raise ProjectStateError(f"merge requires reviewed US boundary evidence: {source}")
        if set(unit["regions"]) != {"us"} or set(evidence) != {"us"}:
            raise ProjectStateError(f"merge supports source units with US regions only: {source}")
        path = ROOT / source
        if not path.is_file() or path.resolve() != ROOT.resolve() / source:
            raise ProjectStateError(f"source unit file is missing or symlinked: {source}")
        overlays.update(by_id[name].get("overlay", "main") for name in unit["functions"])
        selected.append(unit)
        contents.append(path.read_bytes().decode("utf-8"))
    if len(overlays) != 1:
        raise ProjectStateError("merged source units must belong to one overlay")
    overlay = overlays.pop()

    ranges = [(int(unit["regions"]["us"]["start"], 0), int(unit["regions"]["us"]["end"], 0))
              for unit in selected]
    for index, (first, second) in enumerate(zip(ranges, ranges[1:])):
        if first[1] != second[0]:
            raise ProjectStateError(
                f"{sources[index]} ({format_range(*first)}) and {sources[index + 1]} "
                f"({format_range(*second)}) are not adjacent in address order"
            )
    alignment = source_unit_alignment(overlay)
    if any(offset % alignment or start >= end for start, end in ranges for offset in (start, end)):
        raise ProjectStateError(f"merged ranges must be non-empty and {alignment}-byte aligned")
    start, end = ranges[0][0], ranges[-1][1]

    integrations = {unit["integration"] for unit in selected}
    if "raw_asm" in integrations and len(integrations) > 1:
        raise ProjectStateError(
            "raw-ASM units are mapped as asm and integrated units as C, so one map entry "
            "cannot express both; integrate the raw units first"
        )
    integration = "raw_asm" if integrations == {"raw_asm"} else "mixed"
    target = sources[0]
    if target.startswith("src/done/"):
        # An unverified unit lives outside src/done/, as after reopen-match.
        target = "src/" + target.removeprefix("src/done/")
        validate_registration_source(target, overlay)
    target_path = ROOT / target
    if target not in sources and (
        target in by_source or target_path.exists() or target_path.is_symlink()
        or target_path.resolve() != ROOT.resolve() / target
    ):
        raise ProjectStateError(f"merged source destination already exists: {target}")

    offsets = {function.symbol: function.offset for function in parse_assembly_functions("us", overlay)}
    ordered: list[list[dict[str, Any]]] = []
    for unit, (unit_start, unit_end) in zip(selected, ranges):
        owned = [by_id[name] for name in unit["functions"]]
        for member in owned:
            symbol = member["regions"]["us"]["symbol"]
            if symbol not in offsets:
                raise ProjectStateError(f"{symbol} is missing from the US reference assembly")
            if not unit_start <= offsets[symbol] < unit_end:
                raise ProjectStateError(f"{symbol} lies outside its unit {unit['source']}")
        ordered.append(sorted(owned, key=lambda member: offsets[member["regions"]["us"]["symbol"]]))

    merged_content = merge_source_unit_content(target, reference, selected, ordered, contents)
    map_path = profile_map_path("us", overlay)
    map_content = merge_map_entries(
        map_path.read_bytes().decode("utf-8"), mapped_subsegments("us", overlay), selected, end,
        target, str(map_path.relative_to(ROOT)),
    )

    identifiers = [member["symbol"] for owned in ordered for member in owned]
    updated_functions = {
        **functions_data,
        "functions": [
            {**entry, "source": target} if entry["symbol"] in identifiers else entry
            for entry in functions
        ],
    }
    kinds = {unit["boundary_evidence"]["us"]["kind"] for unit in selected}
    merged_unit = {
        **selected[0],
        "source": target,
        "functions": identifiers,
        "integration": integration,
        "boundary_evidence": {
            "us": {
                # Differing kinds leave only the review itself as common evidence.
                "kind": kinds.pop() if len(kinds) == 1 else "structural_analysis",
                "reference": reference,
                "reviewed": True,
            }
        },
        "regions": {
            "us": {
                **selected[0]["regions"]["us"],
                "start": f"0x{start:X}",
                "end": f"0x{end:X}",
                "state": source_unit_work_state([by_id[identifier] for identifier in identifiers]),
            }
        },
    }
    updated_units = {
        **units_data,
        "source_units": [
            merged_unit if unit is selected[0] else unit
            for unit in units
            if unit is selected[0] or unit["source"] not in sources
        ],
    }
    validated_functions = validate_functions(updated_functions)

    source_paths = [ROOT / source for source in sources]
    paths = dict.fromkeys((*source_paths, target_path, map_path, FUNCTIONS_FILE,
                           SOURCE_UNITS_FILE, SUMMARY_FILE, DOCUMENT_FILE))
    snapshots = {path: path.read_bytes() if path.exists() else None for path in paths}
    created_directories: list[Path] = []
    try:
        parent = target_path.parent
        while not parent.exists():
            created_directories.append(parent)
            parent = parent.parent
        target_path.parent.mkdir(parents=True, exist_ok=True)
        target_path.write_bytes(merged_content.encode("utf-8"))
        for path in source_paths:
            if path != target_path:
                path.unlink()
        map_path.write_bytes(map_content.encode("utf-8"))
        validate_source_units(updated_units, validated_functions)
        validate_deferred_candidate_sources(validated_functions)
        validate_blocked_raw_sources(validated_functions)
        for entry in validated_functions:
            if entry["symbol"] in identifiers and entry.get("original_asm"):
                try:
                    original_asm.validate_source(ROOT, entry)
                except ValueError as error:
                    raise ProjectStateError(f"{entry['symbol']}: {error}") from error
        write_json(FUNCTIONS_FILE, updated_functions)
        write_json(SOURCE_UNITS_FILE, updated_units)
        render_progress(validated_functions)
    except BaseException:
        for path, snapshot in snapshots.items():
            if snapshot is None:
                path.unlink(missing_ok=True)
            else:
                path.write_bytes(snapshot)
        for directory in created_directories:
            if directory.is_dir():
                directory.rmdir()
        raise
    old_references = dict.fromkeys(
        unit["boundary_evidence"]["us"]["reference"] for unit in selected
    )
    print(
        f"Merged {len(selected)} source units into {target}={format_range(start, end)} "
        f"({len(identifiers)} functions, integration={integration}); "
        f"removed {', '.join(source for source in sources if source != target)}.\n"
        "Not updated; review by hand every mention of the old units in config/data/us.json, "
        "config/game/us-rodata.ld, config/type-audit-pinned.json, Makefile object lists "
        "and the boundary evidence: "
        f"{', '.join(dict.fromkeys((reference, *old_references)))}.\n"
        + (
            "Every member is matched, but the merged object is unverified: after those updates run "
            f"progress integrate {identifiers[0]} to build it and move it under src/done/.\n"
            if merged_unit["regions"]["us"]["state"] == "candidate" else ""
        )
        + "Then recheck the merged matches with diff and run verify-batch."
    )


def register_source_unit(args: argparse.Namespace) -> None:
    """Register one separately reviewed US source/object boundary."""

    overlay = getattr(args, "overlay", "game")
    source = args.source
    validate_registration_source(source, overlay)
    try:
        start = int(args.us_start, 0)
        end = int(args.us_end, 0)
    except ValueError as error:
        raise ProjectStateError("--us-start and --us-end must be hexadecimal offsets") from error
    alignment = source_unit_alignment(overlay)
    if start < 0 or end <= start or start % alignment or end % alignment:
        raise ProjectStateError(f"reviewed source-unit boundaries must be a non-empty {alignment}-byte-aligned range")

    functions_data = load_json(FUNCTIONS_FILE)
    source_units_data = load_json(SOURCE_UNITS_FILE)
    functions = validate_functions(functions_data)
    units = validate_source_units(source_units_data, functions)
    replaced_sources = list(getattr(args, "replace_unreviewed_sources", None) or [])
    if len(set(replaced_sources)) != len(replaced_sources):
        raise ProjectStateError("--replace-unreviewed-source values must be unique")
    if replaced_sources:
        functions_by_id = {entry["symbol"]: entry for entry in functions}
        units_by_source = {unit["source"]: unit for unit in units}
        missing = [item for item in replaced_sources if item not in units_by_source]
        if missing:
            raise ProjectStateError(
                "unreviewed source units are not registered: " + ", ".join(missing)
            )
        for replaced_source in replaced_sources:
            replaced = units_by_source[replaced_source]
            if replaced.get("boundary_evidence") is not None:
                raise ProjectStateError(
                    f"refusing to replace reviewed source unit: {replaced_source}"
                )
            if replaced.get("integration") != "raw_asm":
                raise ProjectStateError(
                    f"refusing to replace integrated source unit: {replaced_source}"
                )
            replaced_region = replaced.get("regions", {}).get("us", {})
            replaced_start = int(replaced_region.get("start", "-1"), 0)
            replaced_end = int(replaced_region.get("end", "-1"), 0)
            if not (start <= replaced_start < replaced_end <= end):
                raise ProjectStateError(
                    f"replacement range does not contain {replaced_source}/us"
                )
            if any(
                functions_by_id[identifier].get("overlay", "main") != overlay
                for identifier in replaced["functions"]
            ):
                raise ProjectStateError(
                    f"replacement overlay does not match {replaced_source}"
                )
        units = [unit for unit in units if unit["source"] not in replaced_sources]
    if any(unit["source"] == source for unit in units):
        raise ProjectStateError(f"source unit already registered: {source}")

    entries = mapped_subsegments("us", overlay)
    offsets = {offset for offset, _, _ in entries}
    code_start, code_end = validate_code_ranges(load_json(OVERLAYS_FILE))[overlay]["us"]
    if not code_start <= start < end <= code_end:
        raise ProjectStateError(f"reviewed source-unit range is outside the {overlay} code range")
    if start not in offsets or (end != code_end and end not in offsets):
        raise ProjectStateError(
            f"reviewed range 0x{start:X}:0x{end:X} must already exist in "
            f"{profile_map_path('us', overlay).relative_to(ROOT)}"
        )

    # Debugger scaffolds already link as C/ASM but have no reviewed ownership.
    # An explicit boundary registration may adopt exactly one such map entry.
    integration = "raw_asm"
    if overlay == "debugger":
        at_start = [(kind, name) for offset, kind, name in entries if offset == start]
        next_offset = min((offset for offset, _, _ in entries if offset > start), default=code_end)
        mapped_name = source.removeprefix("src/").removesuffix(".c")
        if any(kind == "c" for kind, _ in at_start):
            if at_start != [("c", mapped_name)] or next_offset != end:
                raise ProjectStateError("debugger scaffold adoption requires its exact C source and mapped extent")
            integration = "mixed"

    functions_in_range = [
        function
        for function in parse_assembly_functions("us", overlay)
        if start <= function.offset < end
    ]
    explicit_ids = list(getattr(args, "functions", None) or [])
    register_members = bool(getattr(args, "register_members", False))
    if register_members == bool(explicit_ids):
        raise ProjectStateError(
            "use exactly one of repeated --function values or --register-members"
        )

    assigned_to_unit = {
        identifier: unit["source"]
        for unit in units
        for identifier in unit["functions"]
    }
    updated_function_entries = list(functions)
    newly_registered: list[str] = []
    reassigned: list[str] = []

    if register_members:
        by_us_symbol = {
            entry["regions"]["us"]["symbol"]: entry
            for entry in updated_function_entries
            if "us" in entry["regions"]
        }
        identifiers = {entry["symbol"] for entry in updated_function_entries}
        replacements: dict[str, dict[str, Any]] = {}
        for function in functions_in_range:
            member = by_us_symbol.get(function.symbol)
            if member is None:
                if function.symbol in identifiers:
                    raise ProjectStateError(
                        f"cannot use {function.symbol} as a work-item ID because it is already registered"
                    )
                member = {
                    "overlay": overlay,
                    "source": source,
                    "symbol": function.symbol,
                    "regions": {
                        "us": {
                            "state": "raw_asm",
                            "symbol": function.symbol,
                            "vram": f"0x{function.vram:X}",
                            "size_bytes": function.end - function.offset,
                        }
                    },
                }
                updated_function_entries.append(member)
                identifiers.add(function.symbol)
                newly_registered.append(function.symbol)
                continue

            identifier = member["symbol"]
            if member.get("overlay", "main") != overlay:
                raise ProjectStateError(f"{identifier} is not a {overlay} function")
            owner = assigned_to_unit.get(identifier)
            if owner is not None:
                raise ProjectStateError(f"{identifier} is already assigned to source unit {owner}")
            if member.get("source") != source:
                replacements[identifier] = {**member, "source": source}
                reassigned.append(identifier)

        if replacements:
            updated_function_entries = [
                replacements.get(entry["symbol"], entry) for entry in updated_function_entries
            ]
        requested_ids = [
            next(
                entry["symbol"]
                for entry in updated_function_entries
                if entry["regions"]["us"]["symbol"] == function.symbol
            )
            for function in functions_in_range
        ]
    else:
        requested_ids = explicit_ids

    if len(set(requested_ids)) != len(requested_ids):
        raise ProjectStateError("--function values must be unique")
    functions_by_id = {entry["symbol"]: entry for entry in updated_function_entries}
    unknown = [identifier for identifier in requested_ids if identifier not in functions_by_id]
    if unknown:
        raise ProjectStateError(f"unknown work-item IDs: {', '.join(unknown)}")
    members = [functions_by_id[identifier] for identifier in requested_ids]
    if any(member.get("overlay", "main") != overlay for member in members):
        raise ProjectStateError(
            f"every source-unit member must use the {overlay} overlay"
        )
    if any(member.get("source") != source for member in members):
        raise ProjectStateError("every source-unit member must use the same --source path")
    already_assigned = {
        identifier for identifier in requested_ids if identifier in assigned_to_unit
    }
    if already_assigned:
        raise ProjectStateError(
            f"functions already assigned to a source unit: {', '.join(sorted(already_assigned))}"
        )

    regional_to_id = {
        entry["regions"]["us"]["symbol"]: entry["symbol"]
        for entry in updated_function_entries
        if "us" in entry["regions"]
    }
    missing_registration = [
        function.symbol for function in functions_in_range if function.symbol not in regional_to_id
    ]
    if missing_registration:
        raise ProjectStateError(
            "reviewed source unit still contains unregistered functions: "
            + ", ".join(missing_registration)
        )
    expected_ids = [regional_to_id[function.symbol] for function in functions_in_range]
    if set(expected_ids) != set(requested_ids):
        omitted = [identifier for identifier in expected_ids if identifier not in requested_ids]
        outside = [identifier for identifier in requested_ids if identifier not in expected_ids]
        details = []
        if omitted:
            details.append("omitted: " + ", ".join(omitted))
        if outside:
            details.append("outside range: " + ", ".join(outside))
        raise ProjectStateError("source-unit membership does not match reviewed range (" + "; ".join(details) + ")")

    state = source_unit_work_state(members)
    source_unit = {
        "source": source,
        "functions": expected_ids,
        "integration": integration,
        "boundary_evidence": {
            "us": {
                "kind": args.evidence_kind,
                "reference": args.evidence_reference,
                "reviewed": True,
            }
        },
        "regions": {
            "us": {
                "state": state,
                "start": f"0x{start:X}",
                "end": f"0x{end:X}",
            }
        },
    }
    updated_units = {**source_units_data, "source_units": [*units, source_unit]}
    updated_functions = {**functions_data, "functions": updated_function_entries}
    validated_functions = validate_functions(updated_functions)
    validate_source_units(updated_units, validated_functions)
    pending_functions = [member["symbol"] for member in members if not is_complete(member)]
    created_skeleton = create_source_unit_skeleton(
        source,
        args.evidence_reference,
        pending_functions,
    )
    try:
        if register_members:
            write_json(FUNCTIONS_FILE, updated_functions)
        write_json(SOURCE_UNITS_FILE, updated_units)
        render_progress(validated_functions)
    except Exception:
        if created_skeleton:
            (ROOT / source).unlink(missing_ok=True)
        raise
    registration_detail = ""
    if register_members:
        registration_detail = (
            f"; registered={len(newly_registered)}; reassigned={len(reassigned)}"
        )
    if replaced_sources:
        registration_detail += f"; replaced_unreviewed={len(replaced_sources)}"
    skeleton_detail = "created" if created_skeleton else "preserved"
    print(
        f"Registered reviewed source unit {source}: us=0x{start:X}:0x{end:X}; "
        f"functions={len(expected_ids)}; evidence={args.evidence_kind}; "
        f"skeleton={skeleton_detail}{registration_detail}"
    )


def rom_info(path_argument: str) -> None:
    path = Path(path_argument).expanduser().resolve()
    if not path.is_file():
        raise ProjectStateError(f"ROM does not exist or is not a file: {path}")
    print(json.dumps({"path": str(path), "size_bytes": path.stat().st_size, "sha1": file_sha1(path)}, indent=2))


def setup(args: argparse.Namespace) -> None:
    roms, _ = validate_project()
    supplied = {"us": Path(args.us).expanduser().resolve()}
    if args.eu:
        supplied["eu"] = Path(args.eu).expanduser().resolve()
    local: dict[str, Any] = {"schema_version": 1, "profiles": {}}
    for region, path in supplied.items():
        if not path.is_file():
            raise ProjectStateError(f"{REGION_NAMES[region]} ROM does not exist: {path}")
        profile = roms["profiles"][region]
        expected = profile["sha1"]
        if expected is None:
            raise ProjectStateError(
                f"{REGION_NAMES[region]} is not pinned yet. Run ./conker rom-info on the maintainer ROM, "
                "record the reviewed SHA-1 in config/roms.json, then retry setup."
            )
        actual = file_sha1(path)
        if actual != expected:
            raise ProjectStateError(
                f"{REGION_NAMES[region]} SHA-1 mismatch: expected {expected}, got {actual}"
            )
        if path.stat().st_size != profile["size_bytes"]:
            raise ProjectStateError(
                f"{REGION_NAMES[region]} size mismatch: expected {profile['size_bytes']}, got {path.stat().st_size}"
            )
        link_path = ROM_LINKS[region]
        link_target = Path(os.path.relpath(path, start=link_path.parent))
        if link_path.exists() or link_path.is_symlink():
            if link_path.resolve() != path:
                raise ProjectStateError(
                    f"{link_path.relative_to(ROOT)} already points to a different ROM; "
                    "remove it or rerun setup with that ROM"
                )
            if link_path.is_symlink() and link_path.readlink() != link_target:
                link_path.unlink()
                link_path.symlink_to(link_target)
        else:
            link_path.parent.mkdir(parents=True, exist_ok=True)
            link_path.symlink_to(link_target)
        local["profiles"][region] = {
            "path": str(link_path.relative_to(ROOT)),
            "sha1": actual,
        }
    write_json(LOCAL_SETUP_FILE, local)
    if "eu" in supplied:
        print("US ROM and optional future EU/PAL ROM were validated and saved in .conker/roms.json.")
    else:
        print("US ROM was validated and saved in .conker/roms.json.")
    print("Ignored project-local ROM paths are available under roms/ for Docker builds.")


def setup_check(args: argparse.Namespace) -> None:
    refresh = getattr(args, "reverify_original_asm", None)
    if refresh is not None and (args.all or args.profile != "us"):
        raise ProjectStateError("original assembly refresh setup requires --profile us")
    roms, _ = (validate_project(original_asm_refresh=refresh) if refresh else validate_project())
    local = load_json(LOCAL_SETUP_FILE)
    profiles = local.get("profiles", {})
    regions = TARGET_REGIONS if args.all else (args.profile,)
    for region in regions:
        local_profile = profiles.get(region, {})
        path = Path(local_profile.get("path", ""))
        if not path.is_absolute():
            path = ROOT / path
        if not path.is_file():
            raise ProjectStateError("US ROM path is not configured; run ./conker setup --us <path>")
        if local_profile.get("sha1") != roms["profiles"][region]["sha1"]:
            raise ProjectStateError(f"{REGION_NAMES[region]} local setup is stale; rerun ./conker setup")


def active_function_sizes(
    functions: list[dict[str, Any]], source_units: list[dict[str, Any]], region: str = "us"
) -> dict[str, int]:
    """Return exact function byte spans for one active region."""

    functions_by_symbol = {entry["symbol"]: entry for entry in functions}
    sizes: dict[str, int] = {}
    for unit in source_units:
        if region not in unit["regions"]:
            continue
        members = sorted(
            (functions_by_symbol[symbol] for symbol in unit["functions"]),
            key=lambda entry: int(entry["regions"][region]["vram"], 0),
        )
        unit_region = unit["regions"][region]
        unit_size = int(unit_region["end"], 0) - int(unit_region["start"], 0)
        first_vram = int(members[0]["regions"][region]["vram"], 0)
        unit_end_vram = first_vram + unit_size
        for index, entry in enumerate(members):
            start_vram = int(entry["regions"][region]["vram"], 0)
            end_vram = (
                int(members[index + 1]["regions"][region]["vram"], 0)
                if index + 1 < len(members)
                else unit_end_vram
            )
            size_bytes = end_vram - start_vram
            if size_bytes <= 0:
                raise ProjectStateError(
                    f"cannot derive a positive size for {entry['symbol']}/{region}"
                )
            recorded_size = entry["regions"][region].get("size_bytes")
            sizes[entry["symbol"]] = recorded_size or size_bytes

    for entry in functions:
        region_record = entry["regions"].get(region)
        if region_record is None:
            continue
        recorded_size = region_record.get("size_bytes")
        if recorded_size is not None:
            sizes.setdefault(entry["symbol"], recorded_size)
    return sizes


def git_path_dirty(source: str) -> str:
    """Return yes/no for a repository path, or unknown outside a Git checkout."""

    try:
        result = subprocess.run(
            ["git", "status", "--porcelain", "--", source],
            cwd=ROOT,
            check=False,
            capture_output=True,
            text=True,
        )
    except OSError:
        return "unknown"
    if result.returncode:
        return "unknown"
    return "yes" if result.stdout.strip() else "no"


def next_source_unit_guidance(
    entry: dict[str, Any],
    functions: list[dict[str, Any]],
    source_units: list[dict[str, Any]],
) -> tuple[str, str]:
    """Return the integration state and required action after this item matches."""

    source = entry.get("source")
    unit = next(
        (
            candidate
            for candidate in source_units
            if candidate["source"] == source and entry["symbol"] in candidate["functions"]
        ),
        None,
    )
    if unit is None:
        return "not-reviewed", "stop"

    integration = unit["integration"]
    functions_by_symbol = {function["symbol"]: function for function in functions}
    unfinished_after_match = [
        symbol
        for symbol in unit["functions"]
        if symbol != entry["symbol"] and not is_complete(functions_by_symbol[symbol])
    ]
    if integration == "raw_asm" and (
        entry.get("overlay", "main") in {"game", "debugger"} or not unfinished_after_match
    ):
        return integration, "integrate"
    if integration == "mixed" and not unfinished_after_match:
        return integration, "integrate"
    return integration, "stop"


def raw_us_call_sites(
    entry: dict[str, Any], limit: int = 8
) -> list[tuple[Path, int, list[str]]]:
    """Return bounded direct-call snippets from the separately generated US assembly."""

    root = (
        ROOT / "reference" / "game" / "us" / "asm"
        if entry.get("overlay", "main") == "game"
        else ROOT / "reference" / "us" / "asm"
    )
    if not root.is_dir():
        return []
    symbol = entry["regions"]["us"]["symbol"]
    direct_call = re.compile(rf"\bjal\s+{re.escape(symbol)}(?:\s|$)")
    results: list[tuple[Path, int, list[str]]] = []
    for path in sorted(root.rglob("*.s")):
        try:
            lines = path.read_text(encoding="utf-8").splitlines()
        except OSError:
            continue
        for index, line in enumerate(lines):
            if not direct_call.search(line):
                continue
            snippet = lines[max(0, index - 3) : min(len(lines), index + 2)]
            results.append((path.relative_to(ROOT), index + 1, snippet))
            if len(results) == limit:
                return results
    return results


def print_next_details(
    entry: dict[str, Any],
    size_bytes: int,
    functions: list[dict[str, Any]],
    source_units: list[dict[str, Any]],
) -> None:
    """Print bounded local context for one work item without network lookups."""

    identifier = entry["symbol"]
    source = entry.get("source")
    region = entry["regions"]["us"]
    print(f"work-item: {identifier}")
    print(f"overlay: {entry.get('overlay', 'main')}")
    print(f"source: {source or 'not assigned'}")
    print(f"allowed-edit: {source or 'none'}")
    print(f"target-file-dirty: {git_path_dirty(source) if source else 'unknown'}")
    source_unit_state, post_match_action = next_source_unit_guidance(
        entry, functions, source_units
    )
    print(f"source-unit-state: {source_unit_state}")
    print(f"post-match-action: {post_match_action}")
    print(f"us-symbol: {region['symbol']}")
    print(f"us-vram: {region['vram']}")
    print(f"size: {size_bytes} bytes")
    issue = entry.get("issue")
    print(f"issue: {issue or 'none recorded; do not query GitHub'}")
    print(f"standalone-starter: ./conker m2c {identifier} > /tmp/{identifier}.c")
    print(f"finish: ./conker finish {identifier}")

    call_sites = raw_us_call_sites(entry)
    if call_sites:
        print("raw-us-call-sites:")
        for path, line_number, snippet in call_sites:
            print(f"  {path}:{line_number}")
            for line in snippet:
                print(f"    {line}")
    else:
        print("raw-us-call-sites: none found")

    if not source:
        return
    source_path = ROOT / source
    assembly_relative = nonmatching_asm_path(source, region["symbol"])
    assembly_path = ROOT / assembly_relative
    print(f"assembly: {assembly_relative}")
    if assembly_path.is_file():
        assembly_lines = assembly_path.read_text(encoding="utf-8").splitlines()
        print("assembly-body:")
        for line in assembly_lines[:80]:
            print(f"  {line}")
        if len(assembly_lines) > 80:
            print(f"  ... ({len(assembly_lines) - 80} more lines)")
    else:
        print("assembly-body: not generated; run the starter command")

    if not source_path.is_file():
        print("source-context: source file is not present")
        return
    source_lines = source_path.read_text(encoding="utf-8").splitlines()
    pragma = global_asm_pragma(source, identifier)
    target_index = next(
        (index for index, line in enumerate(source_lines) if line.strip() == pragma),
        None,
    )
    declaration_end = next(
        (
            index
            for index, line in enumerate(source_lines)
            if "Reviewed source unit:" in line
        ),
        min(len(source_lines), 40),
    )
    selected = set(range(min(declaration_end, 40)))
    if target_index is not None:
        selected.update(
            range(max(0, target_index - 2), min(len(source_lines), target_index + 3))
        )
        print(f"source-line: {target_index + 1}")
    else:
        print("source-line: target pragma not found")
    print("source-context:")
    previous = -2
    for index in sorted(selected):
        if index > previous + 1:
            print("  ...")
        print(f"  {index + 1:>5}  {source_lines[index]}")
        previous = index


def next_function(args: argparse.Namespace | None = None) -> None:
    one = bool(args and args.one)
    details = bool(args and args.details)
    id_only = bool(args and getattr(args, "id_only", False))
    excluded_sources = set(getattr(args, "exclude_source", []) or [])
    requested_function = getattr(args, "function", None)
    if details and not one:
        raise ProjectStateError("--details requires --one to keep output bounded")
    if id_only and not one:
        raise ProjectStateError("--id-only requires --one")
    if id_only and details:
        raise ProjectStateError("--id-only and --details cannot be combined")
    if excluded_sources and not one:
        raise ProjectStateError("--exclude-source requires --one to keep selection bounded")
    if requested_function is not None and not one:
        raise ProjectStateError("--function requires --one to keep selection bounded")
    _, functions = validate_project()
    source_units = validate_source_units(load_json(SOURCE_UNITS_FILE), functions)
    sizes = active_function_sizes(functions, source_units)
    available = [
        entry
        for entry in functions
        if not is_complete(entry)
        and all(entry["regions"][region]["state"] == "raw_asm" for region in TARGET_REGIONS)
        and not entry.get("issue")
        and not entry.get("deferred")
    ]
    if not available:
        if id_only or excluded_sources or requested_function is not None:
            raise ProjectStateError("no unclaimed raw-ASM functions are registered yet")
        print("No unclaimed raw-ASM functions are registered yet.")
        return
    missing_sizes = [entry["symbol"] for entry in available if entry["symbol"] not in sizes]
    if missing_sizes:
        raise ProjectStateError(
            "cannot determine function size for: "
            + ", ".join(sorted(missing_sizes))
            + "; register a reviewed source unit or record size_bytes during function registration"
        )
    if excluded_sources:
        available = [entry for entry in available if entry.get("source") not in excluded_sources]
        if not available:
            raise ProjectStateError("no unclaimed raw-ASM functions remain after source exclusions")
    if requested_function is not None:
        available = [entry for entry in available if entry["symbol"] == requested_function]
        if not available:
            raise ProjectStateError(
                f"requested function {requested_function!r} is not an eligible unclaimed raw-ASM item "
                "after source exclusions; no alternative was selected"
            )
    available.sort(key=lambda entry: (sizes[entry["symbol"]], entry["symbol"]))
    import attempt_history
    try:
        history = attempt_history.load(ROOT)
    except (ValueError, OSError) as error:
        raise ProjectStateError(f"cannot read attempt history: {error}") from error
    if history:
        import automate
        import automation_common
        import call_signatures
        seeds = automate.stage_fingerprint_seeds(automate.parse_args([]))
        prototypes = call_signatures.signature_index(ROOT)
        objects = automate.declaration_facts.object_evidence_index(ROOT)
        saved = {item["symbol"]: item for item in history.get("functions", [])}
        fresh = []
        for entry in available:
            prior = saved.get(entry["symbol"], {})
            stage = prior.get("stage")
            if prior.get("outcome") in attempt_history.REUSABLE and stage in seeds:
                candidate = automation_common.RawCandidate(
                    entry["symbol"], entry["regions"]["us"]["symbol"],
                    entry["source"], sizes[entry["symbol"]])
                fingerprint = automate.candidate_fingerprint(candidate, seeds[stage], prototypes=prototypes, objects=objects)
                if prior.get("pool") == "raw" and prior.get("fingerprint") == fingerprint:
                    continue
            fresh.append(entry)
            if one:
                break
        available = fresh
        if not available:
            if requested_function is not None:
                raise ProjectStateError(
                    f"requested function {requested_function!r} has an unchanged failed attempt; "
                    "inspect saved evidence and the attempt budget; no alternative was selected"
                )
            raise ProjectStateError("no fresh raw candidates; inspect ./conker blockers or explicitly retry with automate --function ID --restart")
    if one:
        available = available[:1]
    if id_only:
        print(available[0]["symbol"])
        return
    if details:
        print_next_details(
            available[0], sizes[available[0]["symbol"]], functions, source_units
        )
        return
    print("# Start any listed work item with:")
    print("# ./conker m2c <work-item-id> > /tmp/<work-item-id>.c")
    for entry in available:
        print(
            f"{entry['symbol']} ({entry.get('source', 'source not assigned')}; "
            f"us={entry['regions']['us']['symbol']}; size={sizes[entry['symbol']]} bytes)"
        )


def batch_plan(symbols: list[str]) -> None:
    """Validate a matched work-item batch and print the required build overlays."""

    _, functions = validate_project()
    functions_by_symbol = {entry["symbol"]: entry for entry in functions}
    unknown = [symbol for symbol in symbols if symbol not in functions_by_symbol]
    if unknown:
        raise ProjectStateError(f"unknown work-item ID(s): {', '.join(unknown)}")
    unfinished = [
        symbol for symbol in symbols if not is_complete(functions_by_symbol[symbol])
        and not functions_by_symbol[symbol].get("original_asm")
    ]
    if unfinished:
        raise ProjectStateError(
            "verify-batch requires matched active work items or verified original assembly: " + ", ".join(unfinished)
        )
    overlays = {
        functions_by_symbol[symbol].get("overlay", "main") for symbol in symbols
    }
    print(" ".join(overlay for overlay in OVERLAYS if overlay in overlays))


def integration_plan(args: argparse.Namespace) -> None:
    """Report only the images a requested integration can affect."""

    functions = validate_functions(load_json(FUNCTIONS_FILE))
    units = validate_source_units(load_json(SOURCE_UNITS_FILE), functions)
    by_id = {entry["symbol"]: entry for entry in functions}
    if args.all_reviewed:
        overlays = set()
        for unit in units:
            members = [by_id[symbol] for symbol in unit["functions"]]
            overlay = members[0].get("overlay", "main")
            complete = all(is_complete(member) for member in members)
            if (unit["integration"] in {"raw_asm", "mixed"}
                    and (complete or (unit["integration"] == "raw_asm" and overlay != "main"))):
                overlays.add(overlay)
    else:
        if args.symbol not in by_id:
            raise ProjectStateError(f"unknown work-item ID: {args.symbol}")
        overlays = {by_id[args.symbol].get("overlay", "main")}
    print(" ".join(overlay for overlay in OVERLAYS if overlay in overlays))


def batch_fingerprint() -> str:
    """Hash current build inputs so an unchanged integration failure is not rerun."""

    paths: list[Path] = []
    for relative in BATCH_FINGERPRINT_INPUTS:
        candidate = ROOT / relative
        if candidate.is_file():
            paths.append(candidate)
        elif candidate.is_dir():
            paths.extend(
                path
                for path in candidate.rglob("*")
                if path.is_file()
                and "__pycache__" not in path.parts
                and path.suffix != ".pyc"
            )
    digest = hashlib.sha256()
    for path in sorted(paths):
        digest.update(str(path.relative_to(ROOT)).encode("utf-8"))
        digest.update(b"\0")
        digest.update(path.read_bytes())
        digest.update(b"\0")
    return digest.hexdigest()


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(add_help=False)
    subparsers = parser.add_subparsers(dest="command", required=True)
    subparsers.add_parser("validate")
    subparsers.add_parser("normalize-source-headers")
    subparsers.add_parser("normalize-done-sources")
    rom_info_parser = subparsers.add_parser("rom-info")
    rom_info_parser.add_argument("path")
    setup_parser = subparsers.add_parser("setup")
    setup_parser.add_argument("--us", required=True)
    setup_parser.add_argument("--eu", help="optional future EU/PAL ROM; not required by active work")
    setup_check_parser = subparsers.add_parser("setup-check")
    setup_check_parser.add_argument("--reverify-original-asm", action="append", help=argparse.SUPPRESS)
    setup_check_parser.add_argument("--profile", choices=TARGET_REGIONS)
    setup_check_parser.add_argument("--all", action="store_true")
    progress_parser = subparsers.add_parser("progress")
    progress_parser.add_argument("--show", action="store_true")
    progress_parser.add_argument("--render", action="store_true")
    progress_parser.add_argument("--check", action="store_true")
    progress_parser.add_argument("--inventory-only", action="store_true")
    mark_matched_parser = subparsers.add_parser("mark-matched")
    mark_matched_parser.add_argument("--profile", choices=TARGET_REGIONS, required=True)
    mark_matched_parser.add_argument("symbol")
    defer_parser = subparsers.add_parser("defer")
    defer_parser.add_argument("symbol")
    defer_parser.add_argument("--reason", required=True)
    defer_parser.add_argument("--score", required=True, type=int)
    defer_parser.add_argument("--layout-failure-proof")
    block_raw_parser = subparsers.add_parser("block-raw")
    block_raw_parser.add_argument("symbol")
    block_raw_parser.add_argument("--reason", required=True)
    unblock_raw_parser = subparsers.add_parser("unblock-raw")
    unblock_raw_parser.add_argument("symbol")
    original_parser = subparsers.add_parser("verify-original-asm")
    original_parser.add_argument("symbol")
    original_modes = original_parser.add_mutually_exclusive_group()
    original_modes.add_argument("--check", action="store_true")
    original_modes.add_argument("--refresh", action="store_true")
    original_parser.add_argument("--reason")
    original_parser.add_argument("--evidence-reference")
    original_parser.add_argument("--proof-output")
    original_parser.add_argument("--proof")
    # Other items in the same multi-item refresh; only these may also be stale.
    original_parser.add_argument("--refresh-with", action="append", help=argparse.SUPPRESS)
    original_list_parser = subparsers.add_parser("original-asm-items")
    original_list_parser.add_argument("symbols", nargs="+")
    resume_parser = subparsers.add_parser("resume")
    resume_parser.add_argument("symbol")
    update_deferred_parser = subparsers.add_parser("update-deferred")
    update_deferred_parser.add_argument("symbol")
    update_deferred_parser.add_argument("--candidate", required=True)
    update_deferred_parser.add_argument("--reason", required=True)
    update_deferred_parser.add_argument("--score", required=True, type=int)
    apply_permutation_parser = subparsers.add_parser("apply-permutation")
    apply_permutation_parser.add_argument("symbol")
    apply_permutation_parser.add_argument("--candidate", required=True)
    rollback_permutation_parser = subparsers.add_parser("rollback-permutation")
    rollback_permutation_parser.add_argument("symbol")
    clear_permutation_parser = subparsers.add_parser("clear-permutation")
    clear_permutation_parser.add_argument("symbol")
    recover_deferred_parser = subparsers.add_parser("recover-deferred")
    recover_deferred_parser.add_argument("symbol")
    recover_deferred_parser.add_argument("--reason", required=True)
    reopen_parser = subparsers.add_parser("reopen-match")
    reopen_parser.add_argument("--profile", choices=TARGET_REGIONS, default="us")
    reopen_parser.add_argument("symbol")
    reopen_parser.add_argument("--reason", required=True)
    next_parser = subparsers.add_parser("next")
    next_parser.add_argument(
        "--one",
        action="store_true",
        help="print only the first available work item",
    )
    next_parser.add_argument(
        "--details",
        action="store_true",
        help="with --one, print bounded local source and assembly context",
    )
    next_parser.add_argument(
        "--id-only",
        action="store_true",
        help=argparse.SUPPRESS,
    )
    next_parser.add_argument(
        "--exclude-source",
        action="append",
        default=[],
        metavar="PATH",
        help="with --one, exclude an exact repository-relative source path (repeatable)",
    )
    next_parser.add_argument(
        "--function",
        metavar="ID",
        help="with --one, select this exact eligible raw work item without falling back to another",
    )
    batch_plan_parser = subparsers.add_parser("batch-plan")
    batch_plan_parser.add_argument("symbols", nargs="+")
    integration_plan_parser = subparsers.add_parser("integration-plan")
    integration_plan_parser.add_argument("symbol", nargs="?")
    integration_plan_parser.add_argument("--all-reviewed", action="store_true")
    subparsers.add_parser("batch-fingerprint")
    subparsers.add_parser("game-index")
    register_game_parser = subparsers.add_parser("register-game")
    register_game_parser.add_argument("--id", dest="identifier", required=True)
    register_game_parser.add_argument("--us", required=True)
    register_game_parser.add_argument("--source", required=True)
    register_main_parser = subparsers.add_parser("register-main")
    register_main_parser.add_argument("--id", dest="identifier", required=True)
    register_main_parser.add_argument("--us", required=True)
    register_main_parser.add_argument("--source", required=True)
    register_debugger_parser = subparsers.add_parser("register-debugger")
    register_debugger_parser.add_argument("--id", dest="identifier", required=True)
    register_debugger_parser.add_argument("--us", required=True)
    register_debugger_parser.add_argument("--source", required=True)
    split_parser = subparsers.add_parser("split-game-function")
    split_parser.add_argument("--parent", required=True)
    split_parser.add_argument("--id", dest="identifier", required=True)
    split_parser.add_argument("--us", required=True)
    correct_span_parser = subparsers.add_parser("correct-game-span")
    correct_span_parser.add_argument("symbol")
    record_size_parser = subparsers.add_parser("record-region-size")
    record_size_parser.add_argument("symbol")
    record_size_parser.add_argument("--profile", choices=KNOWN_REGIONS, required=True)
    record_size_parser.add_argument("--size", required=True)
    register_unit_parser = subparsers.add_parser("register-source-unit")
    register_unit_parser.add_argument(
        "--overlay", choices=sorted(OVERLAYS), default="game"
    )
    register_unit_parser.add_argument("--source", required=True)
    membership = register_unit_parser.add_mutually_exclusive_group(required=True)
    membership.add_argument("--function", dest="functions", action="append")
    membership.add_argument(
        "--register-members",
        action="store_true",
        help="register every recovered US function in the reviewed range",
    )
    register_unit_parser.add_argument("--us-start", required=True)
    register_unit_parser.add_argument("--us-end", required=True)
    register_unit_parser.add_argument(
        "--evidence-kind", choices=sorted(BOUNDARY_EVIDENCE_KINDS), required=True
    )
    register_unit_parser.add_argument("--evidence-reference", required=True)
    register_unit_parser.add_argument(
        "--replace-unreviewed-source",
        dest="replace_unreviewed_sources",
        action="append",
        help="replace a contained legacy raw source-unit record that has no reviewed boundary evidence",
    )
    withdraw_unit_parser = subparsers.add_parser("withdraw-source-unit")
    withdraw_unit_parser.add_argument("--source", required=True)
    split_unit_parser = subparsers.add_parser("split-source-unit")
    split_unit_parser.add_argument("--source", required=True)
    split_unit_parser.add_argument("--new-source", dest="new_source", required=True)
    split_unit_parser.add_argument(
        "--us-split",
        dest="us_split",
        required=True,
        help="aligned member start that begins the new unit",
    )
    split_unit_parser.add_argument(
        "--completed-evidence",
        dest="completed_evidence",
        help="evidence page for splitting a completed C unit into two whole original objects",
    )
    split_unit_parser.add_argument(
        "--rodata-start",
        dest="rodata_start",
        help="address of the first half's .rodata when the unit has no reviewed placement there",
    )
    merge_units_parser = subparsers.add_parser("merge-source-units")
    merge_units_parser.add_argument("--source", required=True, help="first unit in address order")
    merge_units_parser.add_argument(
        "--merge-source",
        dest="merge_sources",
        action="append",
        required=True,
        help="next adjacent unit in address order; repeat for each further unit",
    )
    merge_units_parser.add_argument("--evidence-reference", required=True)
    retire_library_parser = subparsers.add_parser("retire-library-units")
    retire_library_parser.add_argument("--evidence-reference", required=True)
    retire_library_parser.add_argument("--source", dest="sources", action="append")
    retire_library_parser.add_argument(
        "--preserved-source",
        help="retire one fully matched Rare unit only when an identical source copy exists in its archive path",
    )
    return parser.parse_args()


def main() -> int:
    args = parse_args()
    try:
        if args.command == "validate":
            validate_project()
            print("Project metadata is valid.")
        elif args.command == "normalize-source-headers":
            normalize_source_unit_headers()
        elif args.command == "normalize-done-sources":
            normalize_done_sources()
        elif args.command == "rom-info":
            rom_info(args.path)
        elif args.command == "setup":
            setup(args)
        elif args.command == "setup-check":
            if args.all == bool(args.profile):
                raise ProjectStateError("use exactly one of --profile or --all")
            setup_check(args)
        elif args.command == "progress":
            progress(args)
        elif args.command == "mark-matched":
            mark_matched(args)
        elif args.command == "defer":
            defer_function(args)
        elif args.command == "block-raw":
            block_raw_function(args)
        elif args.command == "unblock-raw":
            unblock_raw_function(args)
        elif args.command == "verify-original-asm":
            verify_original_asm(args)
        elif args.command == "original-asm-items":
            _, functions = validate_project()
            for function in functions:
                if function["symbol"] in args.symbols and function.get("original_asm"):
                    print(function["symbol"])
        elif args.command == "resume":
            resume_function(args)
        elif args.command == "update-deferred":
            update_deferred_function(args)
        elif args.command == "apply-permutation":
            apply_permutation_function(args)
        elif args.command == "rollback-permutation":
            rollback_permutation_function(args)
        elif args.command == "clear-permutation":
            clear_permutation_transaction(args)
        elif args.command == "recover-deferred":
            recover_deferred_function(args)
        elif args.command == "reopen-match":
            reopen_match(args)
        elif args.command == "next":
            next_function(args)
        elif args.command == "batch-plan":
            batch_plan(args.symbols)
        elif args.command == "integration-plan":
            if args.all_reviewed == bool(args.symbol):
                raise ProjectStateError("provide one work-item ID or --all-reviewed")
            integration_plan(args)
        elif args.command == "batch-fingerprint":
            print(batch_fingerprint())
        elif args.command == "game-index":
            game_index()
        elif args.command == "register-game":
            register_game(args)
        elif args.command == "register-main":
            register_main(args)
        elif args.command == "register-debugger":
            register_debugger(args)
        elif args.command == "split-game-function":
            split_game_function(args)
        elif args.command == "correct-game-span":
            correct_game_span(args)
        elif args.command == "record-region-size":
            record_region_size(args)
        elif args.command == "register-source-unit":
            register_source_unit(args)
        elif args.command == "withdraw-source-unit":
            withdraw_source_unit(args)
        elif args.command == "split-source-unit":
            split_source_unit(args)
        elif args.command == "merge-source-units":
            merge_source_units(args)
        elif args.command == "retire-library-units":
            retire_library_units(args)
    except ProjectStateError as error:
        print(f"error: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
