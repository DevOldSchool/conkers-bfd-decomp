"""Conservative MIPS register evidence for read-only probe reports."""
from __future__ import annotations

import re
from collections import defaultdict

from probe_report import Instruction, REGISTER

CALLS = {"jal", "jalr", "bal", "bgezal", "bltzal"}
LIKELY = {"beql", "bnel", "beqzl", "bnezl", "blezl", "bgtzl", "bltzl", "bgezl", "bc1tl", "bc1fl"}
VOLATILE = re.compile(r"(?:at|v[01]|a[0-3]|t\d|ra|f(?:\d|1\d))$")


def successors(rows: list[Instruction]) -> dict[int, set[int]]:
    """Instruction indices. Model a MIPS delay slot, including annulled fall-through."""
    offsets = {row.offset: i for i, row in enumerate(rows)}
    graph = {i: {i + 1} if i + 1 < len(rows) else set() for i in range(len(rows))}
    for i, row in enumerate(rows[:-1]):
        op = row.mnemonic
        if op in CALLS:
            continue  # return to the word after the slot
        if row.branch_target is None and op not in ("j", "jr", "b"):
            continue
        slot = i + 1
        target = offsets.get(row.branch_target)
        graph[slot] = {target} if target is not None else set()
        if op not in ("j", "jr", "b") and i + 2 < len(rows):
            graph[i if op in LIKELY else slot].add(i + 2)
    return graph


def roles(row: Instruction, reg: str) -> tuple[bool, bool]:
    """Explicit register operands. Default to the common destination-first convention."""
    args = row.operands.split("<")[0].replace("$", "").split(",")
    op = row.mnemonic
    if not any(reg in REGISTER.findall(arg) for arg in args):
        return False, False
    if (op in {"sw", "sd", "sh", "sb", "swc1", "sdc1", "swl", "swr", "j", "jr", "mult",
               "multu", "mthi", "mtlo"} or op.startswith(("b", "c."))):
        return True, False
    if op in ("mtc1", "dmtc1"):
        return args[0] == reg, args[-1] == reg
    if op in ("movn", "movz", "lwl", "lwr", "sc"):
        return True, args[0] == reg
    return any(reg in REGISTER.findall(a) for a in args[1:]), args[0] == reg


def trace(rows: list[Instruction], start: int, reg: str, graph: dict[int, set[int]]) -> list[str]:
    """Follow this definition up to each kill, then prune paths that never use its value."""
    incoming = defaultdict(set)
    pending = [start]
    seen, reads, kills, calls = set(), set(), set(), set()
    while pending:
        i = pending.pop()
        if i in seen:
            continue
        seen.add(i)
        if i != start:
            read, write = roles(rows[i], reg)
            if read:
                reads.add(i)
            if write:
                kills.add(i)
                continue
        if i and rows[i - 1].mnemonic in CALLS:
            if VOLATILE.fullmatch(reg):
                kills.add(i)
                continue
            calls.add(i)
        for j in graph[i]:
            if j != start:
                incoming[j].add(i)
                pending.append(j)
    live = set()
    pending = list(reads)
    while pending:
        i = pending.pop()
        if i not in live:
            live.add(i)
            pending.extend(incoming[i])
    loops = sorted((i, j) for j in live for i in incoming[j] if i >= j)

    def sites(indices):
        return ", ".join(f"+{rows[i].offset:#x}" for i in sorted(indices)[:8]) or "none"

    lines = [f"    {reg} reachable reads {sites(reads)}, path stops {sites(kills)}"]
    if calls & live:
        lines.append("    live across calls at " + sites(i - 1 for i in calls & live))
    if loops:
        lines.append("    loop-carried over " + ", ".join(
            f"+{rows[i].offset:#x} -> +{rows[j].offset:#x}" for i, j in loops[:4]))
    return lines
