#!/usr/bin/env python3
"""Generate semantics-preserving source variants."""

from __future__ import annotations

import re

import candidate_syntax


SIMPLE_OPERAND = r"(?:[A-Za-z_]\w*|(?:0x[0-9A-Fa-f]+|\d+)(?:[uUlL]+)?)"
ASSIGNMENT = re.compile(
    rf"(?m)^(?P<indent>\s*)(?P<name>[A-Za-z_]\w*)\s*=\s*"
    rf"(?P=name)\s*(?P<op>[|&^+*])\s*(?P<rhs>{SIMPLE_OPERAND})\s*;\s*$"
)
COMPOUND_ASSIGNMENT = re.compile(
    rf"(?m)^(?P<indent>\s*)(?P<name>[A-Za-z_]\w*)\s*"
    rf"(?P<op>[|&^+*])=\s*(?P<rhs>{SIMPLE_OPERAND})\s*;\s*$"
)


def swap_commutative_expressions(function: str) -> list[str]:
    return candidate_syntax.commutative_variants(function)


def assignment_form_variants(function: str) -> list[str]:
    tokens = candidate_syntax.tokens(function)
    if any(t.text == "volatile" for t in tokens):
        return []
    active_positions = {t.start for t in tokens}
    variants: list[str] = []
    for match in ASSIGNMENT.finditer(function):
        if match.start("name") not in active_positions:
            continue
        replacement = (
            f"{match.group('indent')}{match.group('name')} "
            f"{match.group('op')}= {match.group('rhs')};"
        )
        variants.append(function[: match.start()] + replacement + function[match.end() :])
    for match in COMPOUND_ASSIGNMENT.finditer(function):
        if match.start("name") not in active_positions:
            continue
        replacement = (
            f"{match.group('indent')}{match.group('name')} = {match.group('name')} "
            f"{match.group('op')} {match.group('rhs')};"
        )
        variants.append(function[: match.start()] + replacement + function[match.end() :])
    return variants


def rewrite_variants(seeds: list[str], budget: int) -> list[str]:
    """Expand candidates deterministically with bounded, local rewrite rules."""

    variants: list[str] = []
    seen: set[str] = set()
    queue = list(dict.fromkeys(seeds))
    queued = set(queue)
    index = 0
    while index < len(queue) and len(variants) < budget:
        candidate = queue[index]
        index += 1
        if candidate in seen:
            continue
        seen.add(candidate)
        variants.append(candidate)
        generated = assignment_form_variants(candidate)
        generated.extend(swap_commutative_expressions(candidate))
        for variant in generated:
            if variant not in queued:
                queued.add(variant)
                queue.append(variant)
    return variants
