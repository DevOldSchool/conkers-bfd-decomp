#!/usr/bin/env python3
"""Readable evidence for a probe variant: where it differs and what else it changed.

`probe` scores a variant; these helpers explain the score without leaving the
read-only probe workflow:

* an instruction diff of the target function against the reference object,
  with branch targets as position-independent labels and relocations folded
  into the instruction, so an inserted instruction does not turn every later
  line into noise, plus a one-line classification of the residual;
* a comparison of every other function and of the data sections against an
  object built from the current source, which shows whether a struct,
  prototype or literal edit in a complete-source variant changed anything
  besides the target;
* a table of uopt's register-allocation live ranges for the target, parsed from
  the debug listings of the diagnostic uopt (`scripts/diagnostic_uopt.py`):
  what each range is, its priority and the counts behind it, the order in which
  ranges were coloured and the register each received.

Everything here is search evidence only; `finish` remains the authoritative gate.
"""

from __future__ import annotations

import difflib
import re
import struct
from collections.abc import Callable
from dataclasses import dataclass, field

FUNCTION_HEADER = re.compile(r"^([0-9a-f]+) <([^>]+)>:\s*$")
INSTRUCTION = re.compile(r"^\s*([0-9a-f]+):\t(\S+)(?:\s+(.*\S))?\s*$")
RELOCATION = re.compile(r"^\s*([0-9a-f]+):\s+(R_MIPS_\w+)\s+(\S+)\s*$")
BRANCH_TARGET = re.compile(r"\b([0-9a-f]+) <[^>]+>")
# `zero` is not listed: it is never an allocation, so a line that differs in it is not register-only.
REGISTER = re.compile(r"\b(?:at|v[01]|a[0-3]|t[0-9]|s[0-8]|k[01]|gp|sp|fp|ra|f\d{1,2})\b")
RELOCATION_NAMES = {"R_MIPS_HI16": "%hi", "R_MIPS_LO16": "%lo", "R_MIPS_26": "%call", "R_MIPS_32": "%word"}
DATA_SECTIONS = (".rodata", ".data", ".bss")
SYMBOL_NOTE = re.compile(r"%\w+\([^)]*\)")
ADDEND = re.compile(r"(?<=[,\t])-?(?:0x[0-9a-f]+|\d+)(?=(?:\(\w+\))? %sym)")
LOW_ADDEND = re.compile(r"(?<=[,\t])(-?\d+)(?=\(\w+\)$|$)")
RETARGETED = " -> +0x"
SHT_NOBITS, SHT_REL = 8, 9


@dataclass
class Instruction:
    offset: int  # relative to the function start
    mnemonic: str
    operands: str
    relocations: list[tuple[str, str]] = field(default_factory=list)
    target: int | None = None  # branch target relative to the function start

    @property
    def branch_target(self) -> int | None:
        """The local branch target; a relocated operand is a link-time placeholder."""

        return None if self.relocations else self.target


@dataclass(frozen=True)
class Section:
    """One data section: its bytes and the offsets of the words a relocation patches."""

    data: bytes = b""
    relocated: frozenset[int] = frozenset()

    def comparable(self) -> bytes:
        """The bytes with every relocated word zeroed.

        A relocated word (a jump-table entry) holds an offset into another
        section, which moves whenever the code before its target changes size.
        """

        data = bytearray(self.data)
        for offset in self.relocated:
            data[offset:offset + 4] = bytes(len(data[offset:offset + 4]))
        return bytes(data)


def function_listings(disassembly: str) -> dict[str, list[Instruction]]:
    """Instructions of every function in ``objdump -d -r -z --no-show-raw-insn`` text."""

    listings: dict[str, list[Instruction]] = {}
    current: list[Instruction] | None = None
    start = 0
    for line in disassembly.splitlines():
        header = FUNCTION_HEADER.match(line)
        if header:
            start = int(header.group(1), 16)
            current = listings.setdefault(header.group(2), [])
            continue
        if current is None:
            continue
        relocation = RELOCATION.match(line)
        if relocation:
            if current:
                current[-1].relocations.append((relocation.group(2), relocation.group(3)))
            continue
        instruction = INSTRUCTION.match(line)
        if instruction:
            operands = instruction.group(3) or ""
            target = BRANCH_TARGET.search(operands)
            current.append(Instruction(int(instruction.group(1), 16) - start, instruction.group(2), operands,
                                       target=int(target.group(1), 16) - start if target else None))
        elif line.startswith("Disassembly of section"):
            current = None
    return listings


def label_lines(instructions: list[Instruction]) -> dict[int, str]:
    """Offsets inside the function that a branch targets, with their label names."""

    targets = sorted({instruction.branch_target for instruction in instructions
                      if instruction.branch_target is not None})
    return {target: f".L{number}" for number, target in enumerate(targets, start=1)}


def _section_note(instruction: Instruction, kind: str, symbol: str,
                  sections: dict[str, Section] | None) -> tuple[str, str]:
    """(operands, note) for one relocation; section-relative loads are named by content."""

    name = RELOCATION_NAMES.get(kind, kind)
    section = (sections or {}).get(symbol)
    addend = LOW_ADDEND.search(instruction.operands) if kind == "R_MIPS_LO16" else None
    if section is None or symbol == ".bss" or addend is None:
        return instruction.operands, f"{name}({symbol})"
    offset = int(addend.group(1))
    if offset in section.relocated:
        content = "relocated"
    elif 0 <= offset and offset + 4 <= len(section.data):
        content = section.data[offset:offset + 4].hex()
    else:
        return instruction.operands, f"{name}({symbol})"
    # The offset inside the section moves when an earlier literal is added; the word does not.
    operands = instruction.operands[:addend.start()] + "0" + instruction.operands[addend.end():]
    return operands, f"{name}({symbol}:{content})"


def render(instructions: list[Instruction], sections: dict[str, Section] | None = None) -> list[str]:
    """One comparable text line per instruction.

    Branch targets inside the function become ``.L<n>`` labels numbered in
    address order, each relocation replaces the link-time operand it patches,
    and a load from the object's own ``.rodata``/``.data`` is named by the
    word it reads, so equal code at different offsets renders equally.
    """

    labels = label_lines(instructions)
    lines: list[str] = []
    for instruction in instructions:
        operands = instruction.operands
        if instruction.relocations:
            notes = []
            for kind, symbol in instruction.relocations:
                operands, note = _section_note(Instruction(instruction.offset, instruction.mnemonic, operands),
                                               kind, symbol, sections)
                notes.append(note)
            if any(kind == "R_MIPS_26" for kind, _ in instruction.relocations):
                operands = notes[0]  # the printed call target is a link-time placeholder
            else:
                operands = f"{operands} {' '.join(notes)}"
        elif instruction.target is not None:
            operands = BRANCH_TARGET.sub(labels[instruction.target], operands)
        lines.append(f"{instruction.mnemonic}\t{operands}".rstrip())
    return lines


def _pairs(reference: list[str], candidate: list[str]) -> dict[int, int]:
    """reference index -> candidate index for equal lines and position-paired replacements."""

    mapping: dict[int, int] = {}
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, reference, candidate, autojunk=False).get_opcodes():
        if tag in ("equal", "replace"):
            for index in range(min(i2 - i1, j2 - j1)):
                mapping[i1 + index] = j1 + index
    return mapping


def aligned(reference: list[Instruction], candidate: list[Instruction],
            reference_sections: dict[str, Section] | None = None,
            candidate_sections: dict[str, Section] | None = None) -> tuple[list[str], list[str]]:
    """Rendered lines of both listings, with retargeted branches made visible.

    Labels are numbered by rank, so a branch whose target moved to a different
    instruction can still render as the same ``.L<n>``. Each pair of equal
    branch lines is therefore checked against the alignment of the two
    listings: when the targets do not correspond, both lines get their real
    target offset appended and no longer compare equal.
    """

    old, new = render(reference, reference_sections), render(candidate, candidate_sections)
    mapping = _pairs(old, new)
    mapped = set(mapping.values())
    old_index = {instruction.offset: index for index, instruction in enumerate(reference)}
    new_index = {instruction.offset: index for index, instruction in enumerate(candidate)}
    for i, j in mapping.items():
        before, after = reference[i].branch_target, candidate[j].branch_target
        if old[i] != new[j] or before is None or after is None:
            continue
        ti, tj = old_index.get(before), new_index.get(after)
        if (ti in mapping and mapping[ti] != tj) or (ti not in mapping and tj in mapped):
            old[i] += f"{RETARGETED}{before:x}"
            new[j] += f"{RETARGETED}{after:x}"
    return old, new


def _shape(line: str) -> str:
    return REGISTER.sub("R", line)


def _without_symbols(line: str) -> str:
    """``line`` without the symbol a relocation names or the addend it carries."""

    return ADDEND.sub("N", SYMBOL_NOTE.sub("%sym", line))


def _without_target(line: str) -> str:
    return line.split(RETARGETED)[0]


KINDS = ("register-only", "relocation-only", "branch-target", "other", "inserted", "deleted")


def classify(reference: list[str], candidate: list[str]) -> dict[str, int]:
    """Count differing lines by kind (see ``KINDS``)."""

    counts = dict.fromkeys(KINDS, 0)
    matcher = difflib.SequenceMatcher(None, reference, candidate, autojunk=False)
    for tag, i1, i2, j1, j2 in matcher.get_opcodes():
        if tag == "equal":
            continue
        paired = min(i2 - i1, j2 - j1)
        for index in range(paired):
            old, new = reference[i1 + index], candidate[j1 + index]
            if _without_target(old) == _without_target(new):
                counts["branch-target"] += 1
            elif _shape(old) == _shape(new):
                counts["register-only"] += 1
            elif _without_symbols(old) == _without_symbols(new):
                counts["relocation-only"] += 1
            else:
                counts["other"] += 1
        counts["deleted"] += (i2 - i1) - paired
        counts["inserted"] += (j2 - j1) - paired
    return counts


def register_map(reference: list[str], candidate: list[str]) -> list[tuple[str, str, int]]:
    """(reference register, candidate register, uses) for register-only line pairs, most used first.

    A consistent rotation (``v0 -> v1``, ``v1 -> a0``) usually means one
    allocation decision; scattered pairs mean several.
    """

    pairs: dict[tuple[str, str], int] = {}
    matcher = difflib.SequenceMatcher(None, reference, candidate, autojunk=False)
    for tag, i1, i2, j1, j2 in matcher.get_opcodes():
        if tag != "replace":
            continue
        for index in range(min(i2 - i1, j2 - j1)):
            old, new = reference[i1 + index], candidate[j1 + index]
            if _shape(old) != _shape(new):
                continue
            for before, after in zip(REGISTER.findall(old), REGISTER.findall(new)):
                if before != after:
                    pairs[(before, after)] = pairs.get((before, after), 0) + 1
    return [(before, after, count) for (before, after), count in
            sorted(pairs.items(), key=lambda item: (-item[1], item[0]))]


def register_summary(mapping: list[tuple[str, str, int]], limit: int = 8) -> str:
    if not mapping:
        return ""
    shown = ", ".join(f"{before}->{after} x{count}" for before, after, count in mapping[:limit])
    more = f", +{len(mapping) - limit} more" if len(mapping) > limit else ""
    return f"register map (reference->candidate): {shown}{more}"


def _transfers_control(mnemonic: str) -> bool:
    return mnemonic != "break" and mnemonic[:1] in ("j", "b")


def trim_padding(instructions: list[Instruction]) -> list[Instruction]:
    """Drop the alignment nops that follow a function's final delay slot."""

    end = len(instructions)
    while end > 0 and instructions[end - 1].mnemonic == "nop" and not instructions[end - 1].relocations:
        end -= 1
    # A nop directly after the last jump or branch is its delay slot, not padding.
    if 0 < end < len(instructions) and _transfers_control(instructions[end - 1].mnemonic):
        end += 1
    return instructions[:end]


def summary(counts: dict[str, int]) -> str:
    total = sum(counts.values())
    if not total:
        return "instruction diff: identical"
    parts = [f"{value} {name}" for name, value in counts.items() if value]
    return f"instruction diff: {total} lines differ ({', '.join(parts)})"


def _offset_at(instructions: list[Instruction], index: int) -> int:
    if index < len(instructions):
        return instructions[index].offset
    return instructions[-1].offset + 4 if instructions else 0


def diff_lines(reference: list[Instruction], candidate: list[Instruction], *, context: int = 2,
               lines: tuple[list[str], list[str]] | None = None) -> list[str]:
    """Unified diff of two listings: ``-`` reference, ``+`` candidate, with function offsets.

    ``lines`` are the rendered lines from ``aligned`` when the caller already has them.
    """

    old, new = lines if lines is not None else aligned(reference, candidate)
    old_labels, new_labels = label_lines(reference), label_lines(candidate)

    def shown(prefix: str, instructions: list[Instruction], rendered: list[str], labels: dict[int, str],
              index: int) -> str:
        offset = instructions[index].offset
        label = labels.get(offset, "")
        return f"{prefix} {offset:4x}: {label + ':' if label else '':6}{rendered[index]}"

    output: list[str] = []
    matcher = difflib.SequenceMatcher(None, old, new, autojunk=False)
    for group in matcher.get_grouped_opcodes(context):
        first = group[0]
        output.append(f"@@ reference +0x{_offset_at(reference, first[1]):x}, "
                      f"candidate +0x{_offset_at(candidate, first[3]):x} @@")
        for tag, i1, i2, j1, j2 in group:
            if tag == "equal":
                output += [shown(" ", candidate, new, new_labels, index) for index in range(j1, j2)]
                continue
            output += [shown("-", reference, old, old_labels, index) for index in range(i1, i2)]
            output += [shown("+", candidate, new, new_labels, index) for index in range(j1, j2)]
    return output


def compare_functions(base: dict[str, list[Instruction]], candidate: dict[str, list[Instruction]],
                      skip: set[str], base_sections: dict[str, Section] | None = None,
                      candidate_sections: dict[str, Section] | None = None) -> tuple[int, list[str]]:
    """(identical count, problems) for every function other than ``skip``.

    Listings are compared after rendering and without their trailing alignment
    nops, so a function that only moved, whose literals only moved inside
    ``.rodata``, or whose padding changed because a neighbour changed size
    counts as identical.
    """

    identical = 0
    problems: list[str] = []
    for name in base:
        if name in skip:
            continue
        if name not in candidate:
            problems.append(f"{name}: missing from the variant object")
            continue
        old, new = aligned(trim_padding(base[name]), trim_padding(candidate[name]),
                           base_sections, candidate_sections)
        if old == new:
            identical += 1
        else:
            counts = classify(old, new)
            problems.append(f"{name}: CHANGED ({summary(counts).removeprefix('instruction diff: ')})")
    problems += [f"{name}: only in the variant object" for name in candidate
                 if name not in base and name not in skip]
    return identical, problems


def words(data: bytes, limit: int = 16) -> str:
    shown = " ".join(data[index:index + 4].hex() for index in range(0, min(len(data), limit * 4), 4))
    return shown + (" ..." if len(data) > limit * 4 else "")


def data_sections(data: bytes) -> dict[str, Section]:
    """The data sections of a 32-bit big-endian ELF object (``.bss`` as zeros)."""

    if data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 2:
        raise ValueError("expected a 32-bit big-endian ELF object")
    offset = struct.unpack_from(">I", data, 0x20)[0]
    entry_size, count, names_index = struct.unpack_from(">HHH", data, 0x2E)
    headers = [struct.unpack_from(">10I", data, offset + index * entry_size) for index in range(count)]
    names = headers[names_index][4]

    def name_of(header: tuple[int, ...]) -> str:
        start = names + header[0]
        return data[start:data.index(b"\0", start)].decode()

    contents: dict[str, bytes] = {}
    relocated: dict[str, set[int]] = {}
    for header in headers:
        name = name_of(header)
        if name in DATA_SECTIONS:
            contents[name] = bytes(header[5]) if header[1] == SHT_NOBITS else data[header[4]:header[4] + header[5]]
        elif header[1] == SHT_REL and name.removeprefix(".rel") in DATA_SECTIONS:
            entries = data[header[4]:header[4] + header[5]]
            relocated[name.removeprefix(".rel")] = {struct.unpack_from(">I", entries, index)[0]
                                                    for index in range(0, len(entries) - 7, 8)}
    return {name: Section(content, frozenset(relocated.get(name, ()))) for name, content in contents.items()}


def payload(data: bytes) -> bytes:
    """``data`` without its trailing zero words (object alignment padding)."""

    end = len(data.rstrip(b"\0"))
    return data[:(end + 3) & ~3]


def compare_sections(base: dict[str, Section], candidate: dict[str, Section]) -> list[str]:
    """One line per data section whose size or bytes differ from the current-source object.

    Relocated words (jump-table entries) are compared as zero: their values
    are offsets into the text, which a changed function size moves.
    """

    lines: list[str] = []
    for name in DATA_SECTIONS:
        before, after = base.get(name, Section()), candidate.get(name, Section())
        old, new = before.comparable(), after.comparable()
        if old == new:
            continue
        detail = f"{name}: size 0x{len(old):x} -> 0x{len(new):x}"
        if name == ".bss":
            lines.append(detail)
            continue
        # Padding is judged on the real bytes: a zeroed jump-table word is not padding.
        kept = len(payload(before.data))
        if new[:kept] == old[:kept] and len(new) >= kept:
            added = payload(after.data)[kept:]
            detail += f"; appended words: {words(added) or '(zero padding only)'}"
        else:
            first = next((index for index in range(0, min(len(old), len(new)), 4)
                          if old[index:index + 4] != new[index:index + 4]), min(len(old), len(new)))
            detail += f"; differs from +0x{first:x}, variant words there: {words(after.data[first:]) or '(none)'}"
        lines.append(detail)
    return lines


# --- uopt register allocation (probe --regalloc) -----------------------------------------
#
# The parsers below read uopt's own debug listings (-Wo,-zdbug:<n>,-l,<file>):
# level 5 prints every live range after colouring (printregs), level 6 the
# colouring decisions in the order they were made, level 4 the code-motion
# regions that receive spill temporaries. Each listing covers the whole source
# file; `function_section` cuts out one function.

# uopt numbers the registers it allocates from 1: caller-saved integer registers
# first, then callee-saved, then the float registers in the same two groups.
# `ra` appears twice: it is tried last among the caller-saved registers of a
# function that makes calls and last among the callee-saved ones of a leaf.
UOPT_REGISTERS = (
    "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4", "t5", "ra",
    "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7", "fp", "ra",
    "f0", "f2", "f12", "f14", "f16", "f18",
    "f20", "f22", "f24", "f26", "f28", "f30",
)
MIPS_REGISTERS = (
    "zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7",
    "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7", "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra",
)
FIRST_USE_COST = (0.25, 4.0, 60.0)  # per block, minimum, maximum (uopt globalcolor)

LISTING_START = "OPTIMIZATION OF {}\n"
LISTING_END = "REEMISSION OF {}\n"
ICHAIN = r"\{\s*(\d+)\|(\d+)\}"
ICHAIN_ROW = re.compile(rf"^{ICHAIN}\s+(\d+) (is\w+)\s*(.*?)\s*$", re.MULTILINE)
VARIABLE = re.compile(r"^(\S)\s+(\d+)\s+(-?\d+)(vreg)?$")
OPERATION = re.compile(rf"^(\w+?)((?:\s*{ICHAIN})*)$")
ACTIVE = re.compile(rf"^>>>active<<<{ICHAIN}\s+(-?\d+)\s+(-?\d+)\s*$", re.MULTILINE)
ADJSAVE = re.compile(r"^adjsave, hasstore:\s*(\S+)\s+(true|false)", re.MULTILINE)
FORBIDDEN = re.compile(r"^forbidden: \[([^\]]*)\]", re.MULTILINE)
INTERFERES = re.compile(r"^:::interfere with:::([^\n]*)", re.MULTILINE)
LIVE_UNIT = re.compile(
    r"^- live bb -\s+(\d+)\s+(\d+)\s+(\d+)\s+(-?\d+)\s*\n"
    r"firstisstr deadout needreglod needregsave\s+(true|false)\s+(true|false)\s+(true|false)\s+(true|false)",
    re.MULTILINE)
REACHING = re.compile(r"^- live bb \(default\) \(\s*\d+\) \[([^\]]*)\]", re.MULTILINE)
CONSTANT = re.compile(r"^const------>\s*\n\s*(\S+)(?:[ \t]+(-?\d+))?\s*$", re.MULTILINE)
NODE = re.compile(r"^% % % node\s+(\d+) loopdepth\s+(\d+)(not)?loopfirstbb", re.MULTILINE)
DECISION = re.compile(r"^\s*(\d+):\s+(\d+) (assigned \((constrained|unconstrained)\)\s+(\d+)|not colored.*?)\s*$",
                      re.MULTILINE)
SPLIT = re.compile(r"^live range\s+(\d+):\s+(\d+) split out\s+(\d+)\s*$", re.MULTILINE)
REGION = re.compile(r"^! ! ! ! ! node\s+(\d+) ! ! ! ! !(.*?)^region --\(\s*\d+\) \[([^\]]*)\]",
                    re.MULTILINE | re.DOTALL)
COLORED_ITEMS = re.compile(r"^coloreditems \*\*\*\*\(\s*\d+\) \[([^\]]*)\]", re.MULTILINE)


def uopt_register(index: int) -> str:
    """MIPS name of uopt register ``index``; empty when the range has no register."""

    if index <= 0:
        return ""
    return UOPT_REGISTERS[index - 1] if index <= len(UOPT_REGISTERS) else f"r{index}"


def function_section(listing: str, symbol: str) -> str:
    """The part of a uopt debug listing that belongs to ``symbol``."""

    start = listing.find(LISTING_START.format(symbol))
    if start < 0:
        raise ValueError(f"{symbol} is not in the uopt listing")
    end = listing.find(LISTING_END.format(symbol), start)
    if end < 0:
        raise ValueError(f"the uopt listing ends inside {symbol}")
    return listing[start:end]


def bit_set(text: str) -> list[int]:
    """Members of a uopt set such as ``[   2,   7..   9]``."""

    members: list[int] = []
    for part in text.split(","):
        part = part.strip()
        if not part:
            continue
        low, _, high = part.partition("..")
        members.extend(range(int(low), int(high or low) + 1))
    return members


def compressed_blocks(blocks: int) -> int:
    """The divisor of a range's priority: its block count, compressed above two."""

    return blocks if blocks <= 2 else ((blocks - 2) >> 2) + 2


@dataclass(frozen=True)
class Ichain:
    """One row of uopt's expression table: a variable or an operation on other rows."""

    key: str  # "<index>|<occurrence>"
    bit: int
    kind: str  # isvar, isop, ...
    text: str


@dataclass(frozen=True)
class LiveUnit:
    """A live range's presence in one basic block."""

    block: int
    loads: int
    stores: int
    hint: int = 0  # uopt register the block wants the value in (parameter, call argument), 0 for none
    first_is_store: bool = False
    dead_out: bool = False
    reload: bool = False  # needs a load on entry, which can cost one weighted reference
    save: bool = False  # needs a store on exit, which can cost one weighted reference


@dataclass
class LiveRange:
    ichain: str
    bit: int
    register: int  # uopt register index; 0 or -1 without one
    priority: float  # adjsave as uopt printed it
    has_store: bool = False
    forbidden: list[int] = field(default_factory=list)
    interferes: list[int] = field(default_factory=list)
    units: list[LiveUnit] = field(default_factory=list)
    reaching: list[int] = field(default_factory=list)  # blocks the value passes through unreferenced
    constant: str | None = None

    @property
    def references(self) -> int:
        return sum(unit.loads + unit.stores for unit in self.units)

    @property
    def blocks(self) -> int:
        return len(self.units) + len(self.reaching)

    @property
    def divisor(self) -> int:
        return compressed_blocks(self.blocks)


@dataclass(frozen=True)
class Decision:
    """One colouring decision, in the order uopt made them."""

    order: int  # 1-based among all decisions of the function
    origin: int  # bit of the range the piece was split from (its own bit when unsplit)
    bit: int
    register: int  # 0 when the range stays in memory
    constrained: bool = True
    reason: str = ""  # why it was not coloured


def ichain_table(section: str) -> dict[str, Ichain]:
    """uopt's expression table for one function, keyed by ``index|occurrence``."""

    return {f"{int(index)}|{int(occurrence)}": Ichain(f"{int(index)}|{int(occurrence)}", int(bit), kind, text)
            for index, occurrence, bit, kind, text in ICHAIN_ROW.findall(section)}


def live_ranges(section: str) -> list[LiveRange]:
    """Every live range uopt printed for one function (zdbug level 5), in listing order."""

    headers = list(ACTIVE.finditer(section))
    limit = NODE.search(section, headers[-1].end()) if headers else None
    ranges: list[LiveRange] = []
    for number, header in enumerate(headers):
        end = (headers[number + 1].start() if number + 1 < len(headers)
               else limit.start() if limit else len(section))
        body = section[header.end():end]
        saving = ADJSAVE.search(body)
        if saving is None:
            raise ValueError(f"live range at bit {header.group(3)} has no adjsave line")
        index, occurrence, bit, register = (int(value) for value in header.groups())
        entry = LiveRange(f"{index}|{occurrence}", bit, register, float(saving.group(1)),
                          has_store=saving.group(2) == "true")
        forbidden = FORBIDDEN.search(body)
        entry.forbidden = [int(value) for value in forbidden.group(1).split()] if forbidden else []
        interferes = INTERFERES.search(body)
        entry.interferes = [int(value) for value in interferes.group(1).split()] if interferes else []
        entry.units = [LiveUnit(int(block), int(loads), int(stores), int(hint), *(flag == "true" for flag in flags))
                       for block, loads, stores, hint, *flags in LIVE_UNIT.findall(body)]
        reaching = REACHING.search(body)
        entry.reaching = bit_set(reaching.group(1)) if reaching else []
        constant = CONSTANT.search(body)
        if constant:
            entry.constant = " ".join(part for part in constant.groups() if part is not None)
        ranges.append(entry)
    return ranges


def loop_depths(section: str) -> dict[int, int]:
    """Loop depth of every basic block (1 outside any loop), from the level 5 node dump."""

    return {int(block): int(depth) for block, depth, _ in NODE.findall(section)}


def colouring_decisions(section: str) -> tuple[list[Decision], dict[int, int]]:
    """(decisions in order, split piece bit -> bit it was split from) from zdbug level 6."""

    decisions: list[Decision] = []
    for order, match in enumerate(DECISION.finditer(section), start=1):
        origin, bit, outcome, kind, register = match.groups()
        if register is not None:
            decisions.append(Decision(order, int(origin), int(bit), int(register), kind == "constrained"))
        else:
            decisions.append(Decision(order, int(origin), int(bit), 0,
                                      reason=outcome.removeprefix("not colored").strip(" ,()")))
    splits = {int(piece): int(origin) for origin, _, piece in SPLIT.findall(section)}
    return decisions, splits


def spill_slots(section: str) -> list[tuple[int, int, list[int]]]:
    """(bit, slot, blocks) for every spill temporary, predicted from zdbug level 4.

    uopt gives each expression that code motion keeps in a region a stack
    temporary before colouring, in ascending bit order: the first existing slot
    that no lower-bit expression sharing a block holds, otherwise a new one.
    Slot 0 is the word directly below the lowest named home and later slots lie
    below it. An expression that ends up in a register still holds its slot.
    The simulation treats every temporary as one word.
    """

    items = COLORED_ITEMS.search(section)
    if items is None:
        return []
    regions = [(int(block), set(bit_set(members))) for block, _, members in REGION.findall(section)]
    assigned: dict[int, int] = {}
    slots = 0
    result: list[tuple[int, int, list[int]]] = []
    for bit in sorted(bit_set(items.group(1))):
        held = {assigned[other] for _, members in regions if bit in members
                for other in members if other < bit and other in assigned}
        slot = next((index for index in range(slots) if index not in held), slots)
        slots = max(slots, slot + 1)
        assigned[bit] = slot
        result.append((bit, slot, [block for block, members in regions if bit in members]))
    return result


VariableNames = Callable[[str, int, int], "str | None"]


def describe_constant(text: str, symbols: dict[int, str], variables: VariableNames | None = None) -> str:
    """A constant live range: an integer, a real, or ``<block> <offset>`` for an address."""

    parts = text.split()
    if len(parts) == 2:
        block, offset = int(parts[0]), int(parts[1])
        local = variables("M", block, offset) if variables is not None else None
        if local:
            return f"&{local}"
        return f"&{symbols.get(block, f'sym{block}')}" + (f"{offset:+#x}" if offset else "")
    try:
        value = int(parts[0])
    except ValueError:
        return f"const {parts[0]}"
    return f"const {value:#x}" if abs(value) > 9 else f"const {value}"


def describe(key: str, table: dict[str, Ichain], constants: dict[str, str], variables: VariableNames,
             depth: int = 2) -> str:
    """Source-level reading of expression ``key``: a named variable where one resolves.

    Variables are named through ``variables(memory type, block, offset)``;
    operations are shown as ``op(operands)`` two levels deep; everything else is
    the expression id ``e<index>``.
    """

    index, _, occurrence = key.partition("|")
    fallback = f"e{index}" + (f".{occurrence}" if occurrence != "0" else "")
    if key in constants:
        return constants[key]
    row = table.get(key)
    if row is None:
        return fallback
    if row.kind == "isvar":
        match = VARIABLE.match(row.text)
        if match is None:
            return fallback
        memory, block, offset = match.group(1), int(match.group(2)), int(match.group(3))
        name = variables(memory, block, offset)
        if name:
            return name
        if memory == "R":
            # Register variables: 0-31 are the integer registers, 32-63 the float registers.
            return f"${MIPS_REGISTERS[offset]}" if 0 <= offset < 32 else f"$f{offset - 32}"
        return f"{memory}{offset:+d}"
    if row.kind == "isop":
        match = OPERATION.match(row.text)
        if match is None:
            return fallback
        operands = [f"{int(i)}|{int(o)}" for i, o in re.findall(ICHAIN, match.group(2))]
        name = match.group(1).removeprefix("u")
        if depth <= 0:
            return fallback
        return f"{name}({', '.join(describe(operand, table, constants, variables, depth - 1) for operand in operands)})"
    return fallback


def _compact(blocks: list[int]) -> str:
    """``[2, 4, 5, 6]`` as ``2,4-6``."""

    parts: list[str] = []
    for block in sorted(blocks):
        if parts and parts[-1][1] == block - 1:
            parts[-1][1] = block
        else:
            parts.append([block, block])
    return ",".join(str(low) if low == high else f"{low}-{high}" for low, high in parts)


def _amount(value: float) -> str:
    return f"{value:.2f}".rstrip("0").rstrip(".") if abs(value - round(value)) > 5e-3 else str(round(value))


def unit_text(unit: LiveUnit, depth: int) -> str:
    """``block:loads/stores`` with loop weight, register hint and the reload and save it needs."""

    text = f"{unit.block}:{unit.loads}" + (f"/{unit.stores}" if unit.stores else "")
    if depth > 1:
        text += f"x{10 ** (depth - 1)}"
    if unit.hint > 0:
        text += f"@{uopt_register(unit.hint)}"
    return text + ("!r" if unit.reload else "") + ("!s" if unit.save else "")


def first_use_cost(blocks: int) -> float:
    """Cost uopt charges the first range that takes a callee-saved register not yet in use."""

    per_block, low, high = FIRST_USE_COST
    return min(max(blocks * per_block, low), high)


def regalloc_lines(ranges: list[LiveRange], decisions: list[Decision], splits: dict[int, int],
                   table: dict[str, Ichain], depths: dict[int, int], variables: VariableNames,
                   symbols: dict[int, str] | None = None) -> list[str]:
    """The ``probe --regalloc`` report: one row per live range, then its per-block counts.

    Rows follow the colouring order; ranges left in memory come last, highest
    priority first. Every number is uopt's own: nothing is re-derived except the
    ``= sum/n`` reading of the priority, which is the printed priority times the
    compressed block count. Single-reference ranges that stayed in memory
    (constants, addresses, members of aggregates) are counted, not listed,
    unless they are parameters or took part in a split.
    """

    constants = {entry.ichain: describe_constant(entry.constant, symbols or {}, variables)
                 for entry in ranges if entry.constant is not None}
    by_bit = {decision.bit: decision for decision in decisions}
    coloured = [decision for decision in decisions if decision.register]
    position = {decision.bit: number for number, decision in enumerate(coloured, start=1)}
    names = {entry.bit: describe(entry.ichain, table, constants, variables) for entry in ranges}
    split_related = set(splits) | set(splits.values())

    def memory_type(entry: LiveRange) -> str:
        row = table.get(entry.ichain)
        return row.text[:1] if row is not None and row.kind == "isvar" else ""

    def listed(entry: LiveRange) -> bool:
        return (entry.register > 0 or entry.references > 1 or entry.bit in split_related
                or memory_type(entry) == "P" or entry.bit in position)

    ordered = sorted(ranges, key=lambda entry: (position.get(entry.bit, len(position) + 1),
                                                -entry.priority, entry.bit))
    shown = [entry for entry in ordered if listed(entry)]
    blocks = len(depths)
    deepest = max(depths.values(), default=1)
    unconstrained = sum(1 for decision in coloured if not decision.constrained)
    lines = [
        f"blocks: {blocks}, deepest loop nesting {deepest - 1}; the first use of a callee-saved "
        f"register costs {_amount(first_use_cost(blocks))}",
        f"coloured: {len(coloured) - unconstrained} by priority (constrained), "
        f"{unconstrained} in bit order (unconstrained); "
        f"{sum(1 for entry in ranges if entry.register <= 0 and memory_type(entry) != 'R')} left in memory"
        + (f"; {len(splits)} split, counts are those after splitting" if splits else ""),
    ]
    width = max([len(names[entry.bit]) for entry in shown] + [5])
    lines.append(f"{'order':>5} {'reg':4} {'bit':>4}  {'value':{width}}  {'refs':>4} {'blocks':>7} {'n':>3}  "
                 f"{'priority':16} {'intf':>4}  note".rstrip())
    for entry in shown:
        decision = by_bit.get(entry.bit)
        order = str(position[entry.bit]) if entry.bit in position else "-"
        if entry.bit in position and not decision.constrained:
            order += "u"
        # A register variable (the return value, an outgoing argument) is not a candidate.
        register = uopt_register(entry.register) or ("-" if memory_type(entry) == "R" else "mem")
        priority = f"{entry.priority:.2f}"
        if entry.units:
            priority += f" = {_amount(entry.priority * entry.divisor)}/{entry.divisor}"
        notes = []
        if entry.bit in splits:
            notes.append(f"split from bit {splits[entry.bit]}")
        if entry.register <= 0 and decision is not None and decision.reason:
            notes.append(decision.reason)
        lines.append(
            f"{order:>5} {register:4} {entry.bit:>4}  {names[entry.bit]:{width}}  {entry.references:>4} "
            f"{len(entry.units):>3}+{len(entry.reaching):<3} {entry.divisor:>3}  {priority:16} "
            f"{len(entry.interferes):>4}  {'; '.join(notes)}".rstrip())
    hidden = len(ordered) - len(shown)
    if hidden:
        lines.append(f"not listed: {hidden} single-reference range{'s' if hidden != 1 else ''} left in memory "
                     "(constants, addresses, aggregate members)")
    lines.append("per block (block:loads/stores, xN loop weight, @reg register hint, "
                 "!r needs an entry reload, !s an exit save):")
    for entry in shown:
        if not entry.units:
            continue
        units = sorted(entry.units, key=lambda unit: unit.block)
        detail = " ".join(unit_text(unit, depths.get(unit.block, 1)) for unit in units)
        if entry.reaching:
            detail += f" | through {_compact(entry.reaching)}"
        if entry.forbidden:
            detail += " | not " + " ".join(dict.fromkeys(uopt_register(index) for index in entry.forbidden))
        lines.append(f"  bit {entry.bit} {names[entry.bit]}: {detail}")
    return lines


def spill_slot_lines(slots: list[tuple[int, int, list[int]]], names: dict[int, str]) -> list[str]:
    """Predicted spill-temporary slots, in the bit order uopt assigns them."""

    if not slots:
        return ["spill temporaries: none"]
    count = max(slot for _, slot, _ in slots) + 1
    lines = [f"spill temporaries (predicted, {count} slot{'s' if count != 1 else ''}; "
             "slot 0 is directly below the named homes, one word assumed each):"]
    lines += [f"  slot {slot}: bit {bit} {names.get(bit, '?')} (blocks {_compact(blocks)})"
              for bit, slot, blocks in slots]
    return lines
