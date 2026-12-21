#!/usr/bin/env python3
"""Show why IDO 5.3 uopt gives each value its register, from uopt's own listings.

The image's uopt aborts in its listing modes: the recompiled C library stubs
``ecvt``/``fcvt`` assert, and the listings print priorities as reals. ``fetch``
and ``build`` rebuild uopt alone from the toolchain's ido-static-recomp release
with working replacements (``tools/uopt-listing/ecvt-fcvt.patch``) into ignored
``build/tools/uopt-listing``. That binary is for listings only: the build never
uses it, ``build`` checks that its ucode equals the image uopt's, and it is never
committed.

``show`` compiles a unit with the US flags through a copy of the image toolchain
whose uopt is the rebuilt one, asks uopt for listing levels 5 (live ranges) and 6
(colouring order), and prints, for one function, the expression table in bit
order, live ranges by priority and the colouring order with registers.
"""

from __future__ import annotations

import argparse
from dataclasses import dataclass, field
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

import compile_c

ROOT = compile_c.ROOT
LOCK = ROOT / "toolchain" / "tools.lock.json"
PATCH = ROOT / "tools" / "uopt-listing" / "ecvt-fcvt.patch"
TOOL_DIR = ROOT / "build" / "tools" / "uopt-listing"
SOURCE_DIR = TOOL_DIR / "src"
BINARY = TOOL_DIR / "uopt"
RECEIPT = TOOL_DIR / "uopt.json"
OUTPUT_DIR = ROOT / "build" / "us" / "uopt-listing"
IMAGE_IDO = Path("/opt/ido")
# The ido-static-recomp release the toolchain image installs (tools.lock.json
# records the version and binary digests; this is that tag's source commit).
RELEASE = "v1.2"
RELEASE_COMMIT = "9c242adc890beef098020149d9554f48208f699d"
# A reviewed unit with plain C only (no GLOBAL_ASM), loops, calls and floats.
DEFAULT_VERIFY_SOURCE = "src/done/game/camera/camera_camera.c"

# uopt's colour -> machine register table (``coloroffset``, read from the
# binary's data at 0x10001AE0). Colours 1-12 are the caller-saved scan range,
# 14-23 the callee-saved one; 24-35 are the floating-point registers.
COLOUR_REGISTERS = (
    2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 31, 16, 17, 18, 19, 20, 21, 22, 23, 30, 31,
    32, 34, 44, 46, 48, 50, 52, 54, 56, 58, 60, 62,
)
GPR_NAMES = (
    "zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7",
    "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7", "t8", "t9", "k0", "k1", "gp", "sp", "s8", "ra",
)
# Caller-saved colours: v0-t5 (1-12) and, for floating point, f0 f2 f12 f14 f16
# f18 (24-29). f20-f30 (30-35) are callee-saved like s0-s8.
CALLER_SAVED_COLOURS = frozenset([*range(1, 13), *range(24, 30)])
GLOBAL_ASM_LINE = re.compile(r"(?m)^[ \t]*#pragma[ \t]+GLOBAL_ASM\([^)]*\)[ \t]*\n?")


class ListingError(Exception):
    """The listing tool could not complete."""


# ---------------------------------------------------------------------------
# Registers


def register_name(colour: int) -> str:
    """Name uopt colour ``colour``; 0 is no register and -1 a memory-resident range."""

    if colour == 0:
        return "-"
    if colour < 0:
        return "mem"
    if colour > len(COLOUR_REGISTERS):
        return f"c{colour}"
    machine = COLOUR_REGISTERS[colour - 1]
    return GPR_NAMES[machine] if machine < 32 else f"f{machine - 32}"


def register_class(colour: int) -> int:
    return 2 if colour >= 24 else 1


# ---------------------------------------------------------------------------
# Listing parsers


@dataclass
class Entry:
    """One expression-table row: a bit and what it stands for."""

    key: str
    bit: int
    kind: str
    text: str
    memtype: str | None = None
    block: int | None = None
    offset: int | None = None
    opcode: str | None = None
    operands: tuple[str, ...] = ()
    extra_bits: list[int] = field(default_factory=list)


@dataclass
class LiveUnit:
    block: int
    uses: int
    stores: int
    hint: int
    firstisstr: bool = False
    deadout: bool = False
    needreglod: bool = False
    needregsave: bool = False


@dataclass
class LiveRange:
    key: str
    index: int
    colour: int
    priority: float | None = None
    hasstore: bool | None = None
    forbidden: list[int] = field(default_factory=list)
    interferes: list[int] = field(default_factory=list)
    units: list[LiveUnit] = field(default_factory=list)
    through: list[int] = field(default_factory=list)
    constant: str | None = None  # a rematerialisable value: "block offset" or a literal


@dataclass
class ColourEvent:
    bit: int
    index: int
    status: str
    colour: int | None


@dataclass
class Procedure:
    name: str
    entries: list[Entry] = field(default_factory=list)
    ranges: dict[int, LiveRange] = field(default_factory=dict)
    loop_depth: dict[int, int] = field(default_factory=dict)
    order: list[ColourEvent] = field(default_factory=list)


def is_register_value(procedure: "Procedure", live: "LiveRange") -> bool:
    entry = next((item for item in procedure.entries if item.key == live.key), None)
    return entry is not None and entry.memtype == "R"


PROC_END = re.compile(r"SECONDS IN REEMISSION OF (\S+)")
ITAB_HEADER = re.compile(r"^\s*index\s+bit\s+kind\s+op\s+l\s+r")
ITAB_ROW = re.compile(r"^\{\s*(\d+)\|\s*(\d+)\}\s+(\d+)\s+(\w+)\s*(.*?)\s*$")
ITAB_MORE = re.compile(r'^"""\s+(\d+)\s*$')
KEY = re.compile(r"\{\s*(\d+)\|\s*(\d+)\}")
ACTIVE = re.compile(r"^>>>active<<<\{\s*(\d+)\|\s*(\d+)\}\s+(\d+)\s+(-?\d+)")
ADJSAVE = re.compile(r"^adjsave, hasstore:\s*(\S+)\s+(true|false)")
LIVE_UNIT = re.compile(r"^- live bb -\s+(\d+)\s+(\d+)\s+(\d+)\s+(-?\d+)")
LIVE_FLAGS = re.compile(r"^firstisstr deadout needreglod needregsave\s+(\w+)\s+(\w+)\s+(\w+)\s+(\w+)")
LIVE_THROUGH = re.compile(r"^- live bb \(default\)\s*\(\s*\d+\)\s*(\[.*)")
NODE = re.compile(r"^% % % node\s+(\d+) loopdepth\s+(\d+)")
ORDER = re.compile(
    r"^\s*(\d+):\s*(\d+)\s+(assigned \((?:un)?constrained\)|not colored \([^)]*\)|"
    r"impossible to color|split outlive range not colored, not splittable)\s*(-?\d+)?\s*$"
)


def key_text(match: re.Match[str]) -> str:
    return f"{int(match.group(1))}|{int(match.group(2))}"


def parse_set(text: str) -> list[int]:
    """Parse a uopt set such as ``[ 1.. 2, 4]`` or ``[  1  3 14]``."""

    body = text[text.index("[") + 1 : text.rindex("]")]
    values: list[int] = []
    for start, end in re.findall(r"(-?\d+)(?:\s*\.\.\s*(-?\d+))?", body):
        if end:
            values.extend(range(int(start), int(end) + 1))
        else:
            values.append(int(start))
    return values


def split_procedures(text: str) -> list[tuple[str, list[str]]]:
    """Split a listing at each procedure's reemission line."""

    procedures: list[tuple[str, list[str]]] = []
    current: list[str] = []
    for line in text.splitlines():
        match = PROC_END.search(line)
        if match:
            procedures.append((match.group(1), current))
            current = []
        else:
            current.append(line)
    return procedures


def joined_lines(lines: list[str]) -> list[str]:
    """Join a bracketed set that a long write continued on the next lines."""

    joined: list[str] = []
    pending = ""
    for line in lines:
        if pending:
            pending += " " + line.strip()
            if "]" in line:
                joined.append(pending)
                pending = ""
            continue
        if "[" in line and "]" not in line:
            pending = line
            continue
        joined.append(line)
    if pending:
        joined.append(pending)
    return joined


def parse_entries(lines: list[str]) -> list[Entry]:
    """Return the last expression table printed in a procedure's lines."""

    tables: list[list[Entry]] = []
    current: list[Entry] | None = None
    for line in lines:
        if ITAB_HEADER.match(line):
            current = []
            tables.append(current)
            continue
        if current is None:
            continue
        more = ITAB_MORE.match(line)
        if more and current:
            current[-1].extra_bits.append(int(more.group(1)))
            continue
        row = ITAB_ROW.match(line)
        if not row:
            current = None
            continue
        key = f"{int(row.group(1))}|{int(row.group(2))}"
        entry = Entry(key, int(row.group(3)), row.group(4), row.group(5))
        if entry.kind == "isvar":
            variable = re.match(r"(\w)\s+(-?\d+)\s+(-?\d+)", entry.text)
            if variable:
                entry.memtype = variable.group(1)
                entry.block = int(variable.group(2))
                entry.offset = int(variable.group(3))
        elif entry.kind == "isop":
            opcode = re.match(r"(\w+)", entry.text)
            entry.opcode = opcode.group(1) if opcode else None
            entry.operands = tuple(key_text(match) for match in KEY.finditer(entry.text))
        current.append(entry)
    return tables[-1] if tables else []


def parse_ranges(lines: list[str]) -> tuple[dict[int, LiveRange], dict[int, int]]:
    ranges: dict[int, LiveRange] = {}
    depths: dict[int, int] = {}
    current: LiveRange | None = None
    in_interference = False
    in_constant = False
    for line in joined_lines(lines):
        stripped = line.strip()
        if in_constant and current is not None:
            current.constant = " ".join(stripped.split())
            in_constant = False
            continue
        active = ACTIVE.match(stripped)
        if active:
            current = LiveRange(f"{int(active.group(1))}|{int(active.group(2))}",
                                int(active.group(3)), int(active.group(4)))
            ranges[current.index] = current
            in_interference = False
            continue
        node = NODE.match(stripped)
        if node:
            depths[int(node.group(1))] = int(node.group(2))
            current = None
            continue
        if current is None:
            continue
        if in_interference and re.fullmatch(r"[-\d\s]+", stripped or "x"):
            current.interferes.extend(int(value) for value in stripped.split())
            continue
        in_interference = False
        if stripped.startswith("const------>"):
            in_constant = True
        elif adjsave := ADJSAVE.match(stripped):
            current.priority = float(adjsave.group(1))
            current.hasstore = adjsave.group(2) == "true"
        elif stripped.startswith("forbidden:"):
            current.forbidden = parse_set(stripped)
        elif stripped.startswith(":::interfere with:::"):
            current.interferes = [int(value) for value in stripped.split(":::")[-1].split()]
            in_interference = True
        elif unit := LIVE_UNIT.match(stripped):
            current.units.append(LiveUnit(*(int(value) for value in unit.groups())))
        elif flags := LIVE_FLAGS.match(stripped):
            if current.units:
                values = [value == "true" for value in flags.groups()]
                unit = current.units[-1]
                unit.firstisstr, unit.deadout, unit.needreglod, unit.needregsave = values
        elif through := LIVE_THROUGH.match(stripped):
            current.through = parse_set(through.group(1))
        elif stripped.startswith("* *"):
            current = None
    return ranges, depths


def parse_order(lines: list[str]) -> list[ColourEvent]:
    events: list[ColourEvent] = []
    for line in lines:
        match = ORDER.match(line)
        if match:
            colour = int(match.group(4)) if match.group(4) is not None else None
            events.append(ColourEvent(int(match.group(1)), int(match.group(2)), match.group(3), colour))
    return events


def parse_procedure(name: str, ranges_text: str, order_text: str | None) -> Procedure:
    """Parse one procedure from a level-5 listing and, optionally, a level-6 one."""

    lines = procedure_lines(ranges_text, name)
    procedure = Procedure(name, parse_entries(lines))
    procedure.ranges, procedure.loop_depth = parse_ranges(lines)
    if order_text is not None:
        procedure.order = parse_order(procedure_lines(order_text, name))
    return procedure


def procedure_lines(text: str, name: str) -> list[str]:
    found = [lines for proc, lines in split_procedures(text) if proc == name]
    if not found:
        names = ", ".join(proc for proc, _ in split_procedures(text)) or "none"
        raise ListingError(f"{name} is not in the listing (optimised procedures: {names})")
    return found[-1]


# ---------------------------------------------------------------------------
# Names and explanations


def default_name(entry: Entry) -> str:
    if entry.memtype == "P" and entry.offset is not None:
        return f"arg{entry.offset // 4}" if entry.offset % 4 == 0 else f"P{entry.offset}"
    if entry.memtype == "R" and entry.offset is not None:
        return f"${GPR_NAMES[entry.offset] if 0 <= entry.offset < 32 else entry.offset}"
    if entry.memtype is not None and entry.offset is not None:
        return f"{entry.memtype}{entry.offset}"
    return entry.key


def name_key(entry: Entry) -> str | None:
    if entry.memtype is None or entry.offset is None:
        return None
    return f"{entry.memtype}{entry.offset}"


def parse_names(values: list[str]) -> dict[str, str]:
    """``M-8=s``, ``-8=s`` (M implied), ``P4=count`` or ``R2=result`` into a name map."""

    names: dict[str, str] = {}
    for value in values:
        location, separator, name = value.partition("=")
        if not separator or not name:
            raise ListingError(f"--name expects LOCATION=NAME, got {value!r}")
        location = location.strip()
        if re.fullmatch(r"-?\d+", location):
            location = "M" + location
        if not re.fullmatch(r"[A-Z]-?\d+", location):
            raise ListingError(f"--name location must look like M-8, -8, P4 or R2; got {location!r}")
        names[location] = name.strip()
    return names


class Namer:
    def __init__(self, entries: list[Entry], names: dict[str, str],
                 ranges: dict[int, LiveRange] | None = None):
        self.by_key = {entry.key: entry for entry in entries}
        self.names = names
        blocks = [entry.block for entry in entries if entry.memtype == "M"]
        self.frame_block = max(set(blocks), key=blocks.count) if blocks else None
        self.constants = {live.key: live.constant for live in (ranges or {}).values() if live.constant}

    def constant(self, text: str) -> str:
        """Name a rematerialised constant: a local or global address, or a literal."""

        address = re.fullmatch(r"(-?\d+) (-?\d+)", text)
        if not address:
            return text
        block, offset = int(address.group(1)), int(address.group(2))
        if block == self.frame_block:
            location = f"M{offset}"
            return "&" + self.names.get(location, location)
        return f"&block{block}" + (f"{offset:+d}" if offset else "")

    def entry_name(self, entry: Entry) -> str:
        key = name_key(entry)
        return self.names.get(key, default_name(entry)) if key else default_name(entry)

    def describe(self, key: str, depth: int = 0) -> str:
        entry = self.by_key.get(key)
        if entry is None:
            if key in self.constants:
                return self.constant(self.constants[key])
            return f"{{{key}}}"
        if entry.kind in ("isvar", "issvar") and entry.memtype is not None:
            return self.entry_name(entry)
        if entry.kind == "isop" and entry.opcode:
            if depth >= 3:
                return f"{entry.opcode}(...)"
            arguments = ", ".join(self.describe(operand, depth + 1) for operand in entry.operands)
            return f"{entry.opcode}({arguments})"
        return f"{entry.kind} {entry.text}".strip()


# Priority as uopt's compute_save forms it: each live unit (a block where the
# range is referenced) saves (uses + stores) x block weight, less a move cost
# (1.0 by default) x weight for a needed entry load and for a needed exit store;
# the sum is divided by the unit plus live-through block count n, compressed to
# 2 + (n - 2) div 4 once n reaches 3. Block weight is 10 per loop level.
MOVE_COST = 1.0


def close(value: float, listed: float) -> bool:
    """Equal to the listing's single-precision value as printed."""

    return abs(value - listed) <= 1e-5 * max(1.0, abs(listed))


def block_weight(depth: int) -> float:
    return 10.0 ** max(depth - 1, 0)


def recompute_priority(live: LiveRange, depths: dict[int, int],
                       register_value: bool = False) -> tuple[float, float, int, list[str]]:
    if register_value:
        # A dedicated-register value (ucode R memory, such as a call result in
        # v0) keeps its register; uopt does not prioritise it.
        return 0.0, 0.0, 0, ["register value"]
    total = 0.0
    notes: list[str] = []
    for unit in live.units:
        weight = block_weight(depths.get(unit.block, 1))
        saving = (unit.uses + unit.stores) * weight
        if unit.needreglod:
            saving -= MOVE_COST * weight
        if (live.hasstore and not unit.deadout and unit.needregsave
                and (unit.stores != 0 or not unit.needreglod)):
            saving -= MOVE_COST * weight
        total += saving
    count = len(live.units) + len(live.through)
    divisor = count if count < 3 else 2 + (count - 2) // 4
    priority = total / divisor if divisor else 0.0
    if live.priority is not None and not close(priority, live.priority):
        if close(priority * 2, live.priority):
            notes.append("x2 (double-precision range)")
        elif any(unit.needreglod for unit in live.units):
            notes.append("entry load judged movable")
        else:
            notes.append("differs")
    return priority, total, divisor, notes


@dataclass
class Explained:
    procedure: Procedure
    namer: Namer

    def range_text(self, live: LiveRange) -> str:
        return self.namer.describe(live.key)

    def index_text(self, index: int) -> str:
        live = self.procedure.ranges.get(index)
        if live is not None:
            return self.range_text(live)
        for entry in self.procedure.entries:
            if entry.bit == index:
                return self.namer.describe(entry.key)
        return f"#{index}"


def colour_checks(procedure: Procedure) -> list[dict[str, object]]:
    """Replay the colouring order against the priority and register-choice rules."""

    checks: list[dict[str, object]] = []
    coloured: dict[int, int] = {}
    # Integer ranges are coloured before floating-point ones: order is per class.
    previous: dict[int, tuple[float, int]] = {}
    for event in procedure.order:
        live = procedure.ranges.get(event.index)
        priority = live.priority if live else None
        record: dict[str, object] = {
            "bit": event.bit, "range": event.index, "status": event.status,
            "colour": event.colour, "priority": priority,
        }
        constrained = event.status == "assigned (constrained)"
        if constrained and priority is not None and event.colour:
            cls = register_class(event.colour)
            last = previous.get(cls)
            if last is not None:
                ok = priority < last[0] - 1e-6 or (abs(priority - last[0]) <= 1e-6 and event.index > last[1])
                record["priority_order"] = "ok" if ok else "out of order"
            previous[cls] = (priority, event.index)
        if event.colour and event.colour > 0 and live is not None:
            neighbours = set(live.interferes)
            earlier = {coloured[index] for index in neighbours if index in coloured}
            neighbour_colours = {
                procedure.ranges[index].colour for index in neighbours
                if index in procedure.ranges and procedure.ranges[index].colour > 0
            }
            fixed = set(live.forbidden) - neighbour_colours
            blocked = earlier | fixed
            cls = register_class(event.colour)
            scan = [colour for colour in range(1, len(COLOUR_REGISTERS) + 1)
                    if register_class(colour) == cls and colour != 13]
            free = [colour for colour in scan if colour not in blocked]
            record["lowest_free"] = free[0] if free else None
            caller_free = [colour for colour in free if colour in CALLER_SAVED_COLOURS]
            hints = {unit.hint for unit in live.units if unit.hint > 0}
            if event.colour in hints:
                record["choice"] = "register hint (parameter or result)"
            elif event.colour == (free[0] if free else None):
                record["choice"] = "lowest free"
            elif event.colour in CALLER_SAVED_COLOURS:
                record["choice"] = "caller-saved, not lowest free"
            elif caller_free:
                record["choice"] = "callee-saved over free caller-saved (call cost)"
            else:
                record["choice"] = "callee-saved"
            coloured[event.index] = event.colour
        checks.append(record)
    return checks


# ---------------------------------------------------------------------------
# Reports


def report(procedure: Procedure, names: dict[str, str], sections: set[str]) -> list[str]:
    namer = Namer(procedure.entries, names, procedure.ranges)
    explained = Explained(procedure, namer)
    lines: list[str] = [f"uopt listing for {procedure.name}"]
    if "itab" in sections:
        lines += ["", "Expression table (bit order)", "  bit  kind   key        meaning"]
        for entry in sorted(procedure.entries, key=lambda item: item.bit):
            bits = ",".join(str(bit) for bit in [entry.bit, *entry.extra_bits])
            meaning = namer.describe(entry.key)
            if entry.kind == "isvar" and entry.memtype is not None:
                meaning += f"  ({entry.memtype} block {entry.block} offset {entry.offset})"
            lines.append(f"  {bits:<8} {entry.kind:<6} {{{entry.key}}}{'':<{max(0, 9 - len(entry.key))}} {meaning}")
    if "ranges" in sections:
        lines += ["", "Live ranges by priority (uopt adjsave; recomputed from the live units)",
                  "  range  priority  recomputed  units+thru  reg   forbidden            value"]
        ordered = sorted(procedure.ranges.values(),
                         key=lambda item: (-(item.priority if item.priority is not None else -1e9), item.index))
        for live in ordered:
            recomputed, _total, divisor, notes = recompute_priority(
                live, procedure.loop_depth, is_register_value(procedure, live))
            forbidden = ",".join(register_name(colour) for colour in live.forbidden) or "-"
            priority = f"{live.priority:9.3f}" if live.priority is not None else "        ?"
            lines.append(
                f"  {live.index:<5} {priority}  {recomputed:9.3f}  "
                f"{len(live.units)}+{len(live.through)}/{divisor:<4}   {register_name(live.colour):<5} "
                f"{forbidden:<20} {explained.range_text(live)}"
                + (f"  [{'; '.join(notes)}]" if notes else "")
            )
    if "units" in sections:
        lines += ["", "Live units (block, loop depth, uses, stores, flags)"]
        for live in sorted(procedure.ranges.values(), key=lambda item: item.index):
            lines.append(f"  range {live.index} {explained.range_text(live)}")
            for unit in live.units:
                flags = [name for name, value in (("firstisstr", unit.firstisstr), ("deadout", unit.deadout),
                         ("needreglod", unit.needreglod), ("needregsave", unit.needregsave)) if value]
                hint = f" hint {register_name(unit.hint)}" if unit.hint > 0 else ""
                lines.append(f"    bb {unit.block:<3} depth {procedure.loop_depth.get(unit.block, '?')}  "
                             f"uses {unit.uses} stores {unit.stores}{hint}  {' '.join(flags)}")
            if live.through:
                lines.append(f"    live through: {', '.join(str(block) for block in live.through)}")
            if live.interferes:
                lines.append(f"    interferes: {', '.join(str(index) for index in live.interferes)}")
    if "order" in sections:
        lines += ["", "Colouring order (priority check; register choice)", "  #   bit  range  reg   priority  value"]
        if not procedure.order:
            lines.append("  (no level-6 listing)")
        for number, check in enumerate(colour_checks(procedure), 1):
            colour = check["colour"]
            register = register_name(colour) if isinstance(colour, int) else "-"
            priority = check["priority"]
            priority_text = f"{priority:9.3f}" if isinstance(priority, float) else "        ?"
            notes = [str(check[key]) for key in ("priority_order", "choice") if key in check]
            status = str(check["status"]).replace("assigned ", "")
            lines.append(
                f"  {number:<3} {check['bit']:<4} {check['range']:<6} {register:<5} {priority_text}  "
                f"{explained.index_text(int(check['range']))}"
            )
            lines.append(f"{'':<34}{status}{'; ' + '; '.join(notes) if notes else ''}")
    return lines


def procedure_json(procedure: Procedure, names: dict[str, str]) -> dict[str, object]:
    namer = Namer(procedure.entries, names, procedure.ranges)
    return {
        "function": procedure.name,
        "entries": [
            {"bit": entry.bit, "extra_bits": entry.extra_bits, "kind": entry.kind, "key": entry.key,
             "meaning": namer.describe(entry.key)}
            for entry in sorted(procedure.entries, key=lambda item: item.bit)
        ],
        "ranges": [
            {"range": live.index, "key": live.key, "value": namer.describe(live.key),
             "priority": live.priority,
             "recomputed": recompute_priority(live, procedure.loop_depth, is_register_value(procedure, live))[0],
             "register": register_name(live.colour), "colour": live.colour,
             "forbidden": [register_name(colour) for colour in live.forbidden],
             "interferes": live.interferes, "through": live.through,
             "units": [unit.__dict__ for unit in live.units]}
            for live in sorted(procedure.ranges.values(), key=lambda item: item.index)
        ],
        "order": colour_checks(procedure),
        "loop_depth": procedure.loop_depth,
    }


# ---------------------------------------------------------------------------
# Building the listing uopt


def lock_source() -> str:
    data = json.loads(LOCK.read_text(encoding="utf-8"))["ido_static_recomp"]
    if data["version"] != RELEASE:
        raise ListingError(
            f"tools.lock.json pins ido-static-recomp {data['version']}, this tool {RELEASE}; "
            "update RELEASE and RELEASE_COMMIT together with the image")
    return data["source"]


def git(*arguments: str, cwd: Path | None = None) -> str:
    result = subprocess.run(["git", *arguments], cwd=cwd, check=True, capture_output=True, text=True)
    return result.stdout.strip()


def fetch() -> int:
    """Clone the pinned release source (host side: needs the network) and patch it."""

    url = lock_source()
    if (SOURCE_DIR / ".git").is_dir():
        if git("rev-parse", "HEAD", cwd=SOURCE_DIR) == RELEASE_COMMIT and patched():
            print(f"uopt-listing source ready: {SOURCE_DIR.relative_to(ROOT)} ({RELEASE})")
            return 0
        raise ListingError(f"{SOURCE_DIR.relative_to(ROOT)} holds another checkout; remove it and fetch again")
    SOURCE_DIR.parent.mkdir(parents=True, exist_ok=True)
    git("clone", "--quiet", "--no-checkout", "--filter=blob:none", url, str(SOURCE_DIR))
    # The 7.1 tree holds names that differ only in case; it is not needed here.
    git("sparse-checkout", "set", "--no-cone", "/*", "!/ido/7.1/", cwd=SOURCE_DIR)
    git("checkout", "--quiet", "--detach", RELEASE_COMMIT, cwd=SOURCE_DIR)
    tag = git("rev-parse", f"{RELEASE}^{{commit}}", cwd=SOURCE_DIR)
    if tag != RELEASE_COMMIT:
        raise ListingError(f"{RELEASE} resolves to {tag}, expected {RELEASE_COMMIT}")
    git("apply", str(PATCH), cwd=SOURCE_DIR)
    print(f"uopt-listing source: {SOURCE_DIR.relative_to(ROOT)} at {RELEASE} with {PATCH.relative_to(ROOT)}")
    return 0


def patched() -> bool:
    return "cvt_to_mem" in (SOURCE_DIR / "libc_impl.c").read_text(encoding="utf-8")


def sha256(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def build(verify_sources: list[str]) -> int:
    """Build uopt alone with the release Makefile (container side), then verify it."""

    if not (SOURCE_DIR / "Makefile").is_file() or not patched():
        raise ListingError("no patched source; run ./conker uopt-listing build (it fetches first)")
    jobs = os.environ.get("CONKER_JOBS", "1")
    for arguments in (["setup", "RELEASE=1"], ["VERSION=5.3", "RELEASE=1", "build/5.3/out/uopt"]):
        result = subprocess.run(["make", "-j", jobs, "-C", str(SOURCE_DIR), *arguments],
                                capture_output=True, text=True)
        if result.returncode:
            sys.stderr.write(result.stdout[-4000:] + result.stderr[-4000:])
            raise ListingError(f"make {' '.join(arguments)} failed")
    shutil.copy2(SOURCE_DIR / "build" / "5.3" / "out" / "uopt", BINARY)
    RECEIPT.write_text(json.dumps({
        "release": RELEASE, "commit": RELEASE_COMMIT, "patch_sha256": sha256(PATCH),
        "uopt_sha256": sha256(BINARY), "image_uopt_sha256": sha256(IMAGE_IDO / "uopt"),
        "verified": False,
    }, indent=2) + "\n", encoding="utf-8")
    print(f"built {BINARY.relative_to(ROOT)}")
    return verify(verify_sources)


def listing_toolchain() -> Path:
    """A copy of the image IDO whose uopt is the listing build, cached per binary."""

    if not BINARY.is_file():
        raise ListingError("no listing uopt; run ./conker uopt-listing build")
    receipt = json.loads(RECEIPT.read_text(encoding="utf-8")) if RECEIPT.is_file() else {}
    if receipt.get("uopt_sha256") != sha256(BINARY) or receipt.get("image_uopt_sha256") != sha256(IMAGE_IDO / "uopt"):
        raise ListingError("listing uopt receipt is stale; run ./conker uopt-listing build")
    if not receipt.get("verified"):
        print("warning: the listing uopt has not passed ./conker uopt-listing verify", file=sys.stderr)
    # Not under /tmp: the container mounts it noexec.
    directory = TOOL_DIR / f"ido-{receipt['uopt_sha256'][:16]}"
    if not (directory / "cc").is_file():
        staging = Path(tempfile.mkdtemp(prefix="ido-staging-", dir=TOOL_DIR))
        shutil.rmtree(staging)
        shutil.copytree(IMAGE_IDO, staging, symlinks=True)
        shutil.copy2(BINARY, staging / "uopt")
        try:
            staging.rename(directory)
        except OSError:
            shutil.rmtree(staging, ignore_errors=True)
    return directory / "cc"


def compile_command(source: Path, output: Path, compiler: Path, extra: list[str]) -> list[str]:
    """The project's compile command with another ``cc``, absolute paths and extra flags."""

    command = compile_c.compile_command("us", source, output)
    command = [str(compiler) if part == str(compile_c.IDO_CC) else part for part in command]
    for index in range(1, len(command)):
        if command[index - 1] == "-I" and not os.path.isabs(command[index]):
            command[index] = str(ROOT / command[index])
    split = len(command) - 1 - command[::-1].index("-o")
    return command[:split] + extra + command[split:]


def run(command: list[str], cwd: Path) -> None:
    result = subprocess.run(command, cwd=cwd, capture_output=True, text=True)
    if result.returncode:
        messages = [line for line in (result.stdout + result.stderr).splitlines() if "Warning" not in line]
        raise ListingError("compile failed:\n" + "\n".join(messages[-30:]))


# The image cc runs once with -K -v; the uopt and ugen command lines it prints
# are replayed with the listing uopt on the same kept cfe output (.B, .T), so
# cfe's timestamp cannot differ. Compared: uopt's ucode (.O), ugen's binary
# assembly (.G) and listing (.s).
UOPT_STAGES = (".O", ".G", ".s")
PHASE = re.compile(r"^/usr/lib/(uopt|ugen)\s+(.*?)\s*$", re.MULTILINE)


def replay(phase: str, arguments: str, work: Path, out: Path, scratch: Path) -> list[str]:
    """Rewrite one cc-printed phase command to read ``work`` and write ``out``."""

    replayed: list[str] = []
    for token in arguments.split():
        if token == "-v":
            continue
        if token.startswith("/tmp/ctm"):
            token = str(scratch / Path(token).name)
        elif phase == "uopt" and token.endswith(".O"):
            token = str(out / token)
        elif phase == "ugen" and token.endswith((".O", ".G", ".s")):
            token = str(out / token)
        elif not token.startswith("-") and (work / token).is_file():
            token = str(work / token)
        replayed.append(token)
    return replayed


def verify(sources: list[str]) -> int:
    """Check, on real units, that the listing uopt's output equals the image uopt's."""

    compiler = listing_toolchain()
    sources = sources or [DEFAULT_VERIFY_SOURCE]
    for relative in sources:
        source = (ROOT / relative).resolve()
        with tempfile.TemporaryDirectory(prefix="conker-uopt-verify-") as scratch_name:
            scratch = Path(scratch_name)
            # Raw members are dropped, as probe does: their pragmas name paths
            # relative to the checkout, and -K writes into the working directory.
            staged = scratch / source.name
            staged.write_text(GLOBAL_ASM_LINE.sub("", source.read_text(encoding="utf-8")), encoding="utf-8")
            image, listing = scratch / "image", scratch / "listing"
            image.mkdir()
            listing.mkdir()
            command = compile_command(staged, image / "unit.o", IMAGE_IDO / "cc",
                                      ["-K", "-v", "-I", str(source.parent)])
            result = subprocess.run(command, cwd=image, capture_output=True, text=True)
            if result.returncode:
                raise ListingError(f"{relative}: compile failed:\n{result.stderr[-3000:]}")
            phases = dict(PHASE.findall(result.stderr))
            if set(phases) != {"uopt", "ugen"}:
                raise ListingError(f"{relative}: cc -v printed no uopt/ugen command lines")
            for phase, binary in (("uopt", compiler.parent / "uopt"), ("ugen", IMAGE_IDO / "ugen")):
                replayed = replay(phase, phases[phase], image, listing, scratch)
                completed = subprocess.run([str(binary), *replayed], cwd=image, capture_output=True, text=True)
                if completed.returncode:
                    raise ListingError(f"{relative}: listing {phase} failed:\n{completed.stderr[-3000:]}")
            compared = {}
            for path in sorted(image.iterdir()):
                if path.suffix in UOPT_STAGES:
                    other = listing / path.name
                    compared[path.name] = other.is_file() and sha256(other) == sha256(path)
        if sorted(Path(name).suffix for name in compared) != sorted(UOPT_STAGES):
            raise ListingError(f"{relative}: expected kept {', '.join(UOPT_STAGES)} files, got {sorted(compared)}")
        changed = [name for name, same in compared.items() if not same]
        if changed:
            raise ListingError(f"{relative}: listing uopt output differs from the image's: {', '.join(changed)}")
        print(f"{relative}: identical {', '.join(compared)}")
    if RECEIPT.is_file():
        receipt = json.loads(RECEIPT.read_text(encoding="utf-8"))
        receipt["verified"] = True
        receipt["verified_sources"] = sorted(set(receipt.get("verified_sources", [])) | set(sources))
        RECEIPT.write_text(json.dumps(receipt, indent=2) + "\n", encoding="utf-8")
    return 0


# ---------------------------------------------------------------------------
# Producing listings


def resolve_source(target: str, variant: Path | None, raw: bool) -> tuple[Path, str]:
    """Return the unit to compile and the function to report.

    ``target`` is a work-item ID (its source, with a deferred candidate or a
    variant spliced in as probe does) or a C file followed by ``--function``.
    """

    path = (ROOT / target) if not os.path.isabs(target) else Path(target)
    if path.suffix == ".c" and path.is_file():
        return path, ""
    import diff
    import probe
    import project_state

    source, symbol, _game_reference = diff.find_work_item_by_id(target, "us")
    content = source.read_text(encoding="utf-8")
    relative = source.relative_to(ROOT).as_posix()
    if variant is not None:
        content = probe.splice_variant(content, target, symbol, relative, variant.read_text(encoding="utf-8"))
    elif not raw and diff.work_item_is_deferred(target):
        content = diff.activate_deferred_candidate(content, source, target)
    elif project_state.global_asm_pragma(relative, target) in content:
        raise ListingError(f"{target} has no C definition; pass --variant FILE")
    content = diff.GLOBAL_ASM_LINE.sub("", content)
    staged = OUTPUT_DIR / symbol / Path(relative).name
    staged.parent.mkdir(parents=True, exist_ok=True)
    staged.write_text(content, encoding="utf-8")
    return staged, symbol


def produce_listings(source: Path, directory: Path) -> tuple[dict[int, Path], Path]:
    compiler = listing_toolchain()
    listings: dict[int, Path] = {}
    directory.mkdir(parents=True, exist_ok=True)
    unit = directory / f"{source.stem}.o"
    for level in (5, 6):
        listing = directory / f"{source.stem}.level{level}.lst"
        listing.unlink(missing_ok=True)
        run(compile_command(source, unit, compiler, [f"-Wo,-l,{listing},-zdbug:{level}"]), ROOT)
        if not listing.is_file():
            raise ListingError(f"uopt wrote no listing for level {level}")
        listings[level] = listing
    return listings, unit


def declared_names(unit: Path, function: str) -> dict[str, str]:
    """Guess ucode locations from the -g3 symbol table, in declaration order.

    cfe gives parameters P offsets by argument word (a narrow argument's byte
    sits at the word's end: P7 is the low byte of the second argument) and lays
    locals out downward from M-0 in declaration order, each aligned to its size
    (at most 8). Compiler temporaries follow the declared locals. Override a
    wrong guess with --name.
    """

    import probe

    try:
        locals_ = probe.mdebug_locals(unit, function)
    except probe.ProbeError:
        return {}
    names: dict[str, str] = {}
    parameters = [item for item in locals_ if item.kind == "param"]
    for index, parameter in enumerate(parameters):
        size = parameter.size if parameter.size in (1, 2, 4) else 4
        names[f"P{index * 4}"] = parameter.name
        if size < 4:
            names[f"P{index * 4 + 4 - size}"] = parameter.name
    offset = 0
    for local in (item for item in locals_ if item.kind == "local"):
        size = local.size or 4
        align = 4 if local.aggregate else min(max(size, 1), 8)
        offset = -((-offset + size + align - 1) // align * align)
        names[f"M{offset}"] = local.name
        if local.aggregate:
            for inner in range(offset + 1, offset + size):
                names.setdefault(f"M{inner}", f"{local.name}+{inner - offset}")
    return names


def show(arguments: argparse.Namespace) -> int:
    names = parse_names(arguments.name)
    if arguments.listing:
        ranges_path, order_path = arguments.listing[0], (arguments.listing[1] if len(arguments.listing) > 1 else None)
        function = arguments.function
        if not function:
            raise ListingError("--listing needs --function")
    else:
        source, symbol = resolve_source(arguments.target, arguments.variant, arguments.raw)
        function = arguments.function or symbol
        if not function:
            raise ListingError("a C file needs --function NAME")
        directory = OUTPUT_DIR / (symbol or function)
        listings, unit = produce_listings(source, directory)
        ranges_path, order_path = listings[5], listings[6]
        print(f"listings: {listings[5].relative_to(ROOT)}, {listings[6].relative_to(ROOT)}", file=sys.stderr)
        if not arguments.no_guess:
            names = {**declared_names(unit, function), **names}
    procedure = parse_procedure(function, ranges_path.read_text(encoding="utf-8", errors="replace"),
                                order_path.read_text(encoding="utf-8", errors="replace") if order_path else None)
    if arguments.json:
        print(json.dumps(procedure_json(procedure, names), indent=2))
        return 0
    sections = set(arguments.section or ["itab", "ranges", "order"])
    print("\n".join(report(procedure, names, sections)))
    return 0


def rule_summary(sources: list[str]) -> int:
    """Check the priority, order and register-choice rules over every procedure."""

    totals = {"procedures": 0, "ranges": 0, "priority_exact": 0, "register_values": 0,
              "constrained": 0, "order_ok": 0, "assigned": 0}
    notes: dict[str, int] = {}
    choices: dict[str, int] = {}
    exceptions: list[str] = []
    for relative in sources:
        source = (ROOT / relative).resolve()
        staged = OUTPUT_DIR / "rules" / source.name
        staged.parent.mkdir(parents=True, exist_ok=True)
        staged.write_text(GLOBAL_ASM_LINE.sub("", source.read_text(encoding="utf-8")), encoding="utf-8")
        listings, _unit = produce_listings(staged, staged.parent)
        ranges_text = listings[5].read_text(encoding="utf-8", errors="replace")
        order_text = listings[6].read_text(encoding="utf-8", errors="replace")
        for name, _lines in split_procedures(ranges_text):
            procedure = parse_procedure(name, ranges_text, order_text)
            totals["procedures"] += 1
            for live in procedure.ranges.values():
                register_value = is_register_value(procedure, live)
                _value, _total, _divisor, found = recompute_priority(live, procedure.loop_depth, register_value)
                totals["ranges"] += 1
                if register_value:
                    totals["register_values"] += 1
                elif not found:
                    totals["priority_exact"] += 1
                for note in found:
                    if note != "register value":
                        notes[note] = notes.get(note, 0) + 1
                        if note == "differs" and len(exceptions) < 10:
                            exceptions.append(f"{relative} {name} range {live.index}: "
                                              f"listed {live.priority}, recomputed {_value:.3f}")
            for check in colour_checks(procedure):
                if "priority_order" in check:
                    totals["constrained"] += 1
                    totals["order_ok"] += check["priority_order"] == "ok"
                if "choice" in check:
                    totals["assigned"] += 1
                    choices[str(check["choice"])] = choices.get(str(check["choice"]), 0) + 1
    prioritised = totals["ranges"] - totals["register_values"]
    print(f"procedures {totals['procedures']}, live ranges {totals['ranges']} "
          f"({totals['register_values']} dedicated-register values)")
    print(f"priority recomputed exactly: {totals['priority_exact']}/{prioritised}")
    for note, count in sorted(notes.items()):
        print(f"  {note}: {count}")
    print(f"constrained colouring in priority order (ties to the lower range): "
          f"{totals['order_ok']}/{totals['constrained']}")
    print(f"register choices ({totals['assigned']}):")
    for choice, count in sorted(choices.items(), key=lambda item: -item[1]):
        print(f"  {choice}: {count}")
    for line in exceptions:
        print(f"  exception: {line}")
    return 0


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    commands = parser.add_subparsers(dest="command", required=True)
    commands.add_parser("fetch", help="clone and patch the pinned ido-static-recomp source (host)")
    build_parser = commands.add_parser("build", help="build the listing uopt and verify it (container)")
    build_parser.add_argument("--verify-source", action="append", default=[], metavar="PATH")
    verify_parser = commands.add_parser("verify", help="check listing uopt output equals the image uopt's")
    verify_parser.add_argument("sources", nargs="*", metavar="PATH")
    rules_parser = commands.add_parser("rules", help="check the allocation rules over whole units")
    rules_parser.add_argument("sources", nargs="+", metavar="PATH")
    show_parser = commands.add_parser("show", help="explain one function's register allocation")
    show_parser.add_argument("target", nargs="?", default="", help="work-item ID or C file")
    show_parser.add_argument("--function", help="function to report (default: the work item's symbol)")
    show_parser.add_argument("--variant", type=Path, help="splice this C variant in, as probe does")
    show_parser.add_argument("--raw", action="store_true", help="do not activate a deferred candidate")
    show_parser.add_argument("--name", action="append", default=[], metavar="LOC=NAME",
                             help="name a ucode location: M-8=s (or -8=s), P4=count, R2=result")
    show_parser.add_argument("--no-guess", action="store_true",
                             help="do not name locations from the symbol table's declaration order")
    show_parser.add_argument("--section", action="append", choices=("itab", "ranges", "units", "order"),
                             help="sections to print (default: itab, ranges, order)")
    show_parser.add_argument("--listing", nargs="+", type=Path, metavar="LST",
                             help="parse saved level-5 (and level-6) listings instead of compiling")
    show_parser.add_argument("--json", action="store_true")
    arguments = parser.parse_args(argv)
    try:
        if arguments.command == "fetch":
            return fetch()
        if arguments.command == "build":
            return build(arguments.verify_source)
        if arguments.command == "verify":
            return verify(arguments.sources)
        if arguments.command == "rules":
            return rule_summary(arguments.sources)
        return show(arguments)
    except (ListingError, subprocess.CalledProcessError) as error:
        detail = error.stderr if isinstance(error, subprocess.CalledProcessError) and error.stderr else ""
        print(f"uopt-listing: {error}{(': ' + detail.strip()) if detail else ''}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
