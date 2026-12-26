#!/usr/bin/env python3
"""Read declarations and active C text from project sources and headers."""

from __future__ import annotations

import re
import candidate_syntax
from pathlib import Path


ROOT = Path(__file__).resolve().parent.parent
TYPE_TEXT = (
    r"(?:(?:const|volatile|signed|unsigned)\s+)*"
    r"(?:struct\s+[A-Za-z_]\w*|[A-Za-z_]\w*)(?:\s*\*)*"
)
FUNCTION_EVIDENCE = re.compile(
    rf"(?m)^\s*(?:extern\s+|static\s+)?(?P<return>{TYPE_TEXT})(?:\s+|(?<=\*))"
    r"(?P<symbol>[A-Za-z_]\w*)\((?P<args>[^(){};]*)\)\s*(?:;|\{)"
)
OBJECT_EVIDENCE = re.compile(
    rf"(?m)^\s*(?P<storage>extern\s+|static\s+)?(?P<type>{TYPE_TEXT})(?:\s+|(?<=\*))"
    r"(?P<symbol>[A-Za-z_]\w*)\s*(?P<array>(?:\[[^\]\n]*\]\s*)*)(?:;|=)"
)
PREPROCESSOR_IF_ZERO = re.compile(r"^\s*#\s*if\s+0(?:\s|$)")
PREPROCESSOR_IF = re.compile(r"^\s*#\s*if(?:def|ndef)?\b")
PREPROCESSOR_ENDIF = re.compile(r"^\s*#\s*endif\b")


def split_arguments(arguments: str) -> list[str]:
    parts: list[str] = []
    start = 0
    depth = 0
    for index, character in enumerate(arguments):
        if character in "([{":
            depth += 1
        elif character in ")]}":
            depth -= 1
        elif character == "," and depth == 0:
            parts.append(arguments[start:index].strip())
            start = index + 1
    tail = arguments[start:].strip()
    if tail:
        parts.append(tail)
    return parts


def active_text(text: str) -> str:
    """Remove disabled preprocessor regions so preserved candidates are not evidence."""

    output: list[str] = []
    disabled_depth = 0
    conditional_depth = 0
    for line in text.splitlines(keepends=True):
        if PREPROCESSOR_IF_ZERO.match(line):
            disabled_depth += 1
            conditional_depth += 1
            continue
        if PREPROCESSOR_IF.match(line):
            conditional_depth += 1
            if disabled_depth:
                disabled_depth += 1
            elif not PREPROCESSOR_IF_ZERO.match(line):
                output.append(line)
            continue
        if PREPROCESSOR_ENDIF.match(line):
            if disabled_depth:
                disabled_depth -= 1
            conditional_depth = max(0, conditional_depth - 1)
            if not disabled_depth:
                output.append(line)
            continue
        if not disabled_depth:
            output.append(line)
    return "".join(output)


def evidence_files(root: Path = ROOT) -> list[Path]:
    files: list[Path] = []
    for directory, suffixes in ((root / "src", {".c", ".h"}), (root / "include", {".h"})):
        if directory.is_dir():
            files.extend(
                path
                for path in directory.rglob("*")
                if path.is_file() and path.suffix in suffixes
            )
    return sorted(set(files))


def file_scope_matches(pattern: re.Pattern, source: str):
    """Yield declarations at file scope, excluding comments and disabled C."""
    active = active_text(re.sub(r"/\*.*?\*/|//[^\n]*", "", source, flags=re.S))
    depth = 0
    top_level = set()
    for token in candidate_syntax.tokens(active):
        if depth == 0:
            top_level.add(token.start)
        depth += (token.text == "{") - (token.text == "}")
    for match in pattern.finditer(active):
        if match.start("symbol") in top_level:
            yield match
