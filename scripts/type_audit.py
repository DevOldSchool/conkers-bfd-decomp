#!/usr/bin/env python3
"""Audit declared C types against the ROM's load instructions (read-only).

A declared type that disagrees with the ROM is a matching lever: a byte the ROM
only loads with `lbu` cannot be `s8`, and a caller prototype that contradicts
the callee's C definition makes the caller convert its arguments differently.
For each source unit that still has unmatched functions this reports, with the
evidence for every line:

1. field and global signedness/width: the `lb`/`lbu`/`lh`/`lhu`/`lw`/`lwc1`
   loads the US reference assembly performs on each declared global and on each
   struct member it can attribute, against the declared type;
2. prototype disagreements: a file-scope prototype against the callee's C
   definition (parameter count, scalar class, return type);
3. global type disagreements: an `extern` against the other declarations of the
   same symbol, and the declaration the ROM's loads support.

Attribution is deliberately narrow. Globals are attributed by address. Struct
members are attributed only through a register whose C type is known: a pointer
parameter of a function that has a C definition, a typed global pointer or
array, a typed pointer member loaded through one of those, or a typed call
result. Locals, pointer arithmetic with a variable index, pointers to scalars
and structs that two units declare under different names are not attributed.
The tool never compiles or edits a source file and never changes progress
state; `--write-variants` writes corrected copies under a scratch directory for
`./conker probe --unit`.

`config/type-audit-pinned.json` lists declarations that matched bytes pin to a
type the evidence contradicts (a caller that only matches with its own
prototype, a global a matched store needs signed). A finding the list covers is
reported as pinned, not open; a row that no longer covers a finding is stale.
"""
from __future__ import annotations

import argparse
import bisect
from collections import Counter, defaultdict
from dataclasses import dataclass, field
import json
from pathlib import Path
import re
import subprocess

import declaration_conflicts as dc
import struct_layouts as sl

ROOT = Path(__file__).resolve().parent.parent
HEADER_DIR = "include"
REFERENCE_GLOBS = ("reference/game/us/asm/*.s", "reference/us/asm/*.s", "asm/us/**/*.s",
                   "asm/nonmatchings/**/*.s")
SYMBOL_FILES = ("config/symbols/game-us.txt", "config/symbols/us.txt")
PINNED_FILE = "config/type-audit-pinned.json"
PIN_FIELDS = ("check", "unit", "subject", "declared", "supported", "evidence")
UNMATCHED_STATES = ("raw_asm", "blocked")
MAX_SITES = 6

# Opaque SDK types (lib/ultralib is not read): (size, alignment).
SDK_SIZES = {
    "Mtx": (0x40, 8), "Gfx": (8, 8), "Vtx": (0x10, 8), "Vp": (0x10, 8), "OSMesg": (4, 4),
    "OSMesgQueue": (0x18, 4), "OSTime": (8, 8), "OSContPad": (6, 2), "OSThread": (0x1B0, 8),
    "OSIoMesg": (0x18, 4), "OSTimer": (0x20, 8), "OSTask": (0x40, 8),
}

# ---------------------------------------------------------------- assembly
INSTRUCTION_RE = re.compile(
    r"^\s*/\*\s*[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s+[0-9A-Fa-f]{8}\s*\*/\s+([a-z][\w.]*)\s*(.*?)\s*$")
GLABEL_RE = re.compile(r"^\s*glabel\s+(\w+)")
LABEL_RE = re.compile(r"^\s*(\.?\w+):")
MEMORY_RE = re.compile(
    r"^(?:%lo\((\w+)(?:\s*([+-])\s*(0x[0-9A-Fa-f]+|\d+))?\)|(-?(?:0x[0-9A-Fa-f]+|\d+)))?\((\$\w+)\)$")
RELOC_RE = re.compile(r"^%(hi|lo)\((\w+)(?:\s*([+-])\s*(0x[0-9A-Fa-f]+|\d+))?\)$")
ADDRESS_NAME_RE = re.compile(r"^[A-Za-z]+_([0-9A-F]{8})(?:_\w+)?$")
SYMBOL_LINE_RE = re.compile(r"^\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)\s*;")

# mnemonic -> (bytes, class): class is "s"/"u" for sign-/zero-extending loads,
# "w" for a word load and "f" for a float-register load.
LOADS = {"lb": (1, "s"), "lbu": (1, "u"), "lh": (2, "s"), "lhu": (2, "u"), "lw": (4, "w"),
         "lwc1": (4, "f"), "ldc1": (8, "f"), "lwl": (4, "x"), "lwr": (4, "x"), "ld": (8, "x"),
         "ldl": (8, "x"), "ldr": (8, "x")}
STORES = {"sb": 1, "sh": 2, "sw": 4, "swc1": 4, "sdc1": 8, "swl": 4, "swr": 4, "sd": 8, "sdl": 8, "sdr": 8}
CONDITIONAL = {"beq", "bne", "beqz", "bnez", "blez", "bgtz", "bltz", "bgez", "bc1t", "bc1f"}
LIKELY = {name + "l" for name in CONDITIONAL}
UNCONDITIONAL = {"b", "j"}
NO_DESTINATION = (set(STORES) | CONDITIONAL | LIKELY | UNCONDITIONAL
                  | {"jr", "jal", "jalr", "mtc1", "dmtc1", "ctc1", "mthi", "mtlo", "mult", "multu",
                     "div", "divu", "dmult", "ddiv", "break", "syscall", "nop", "mtc0"})
CALLER_SAVED = {"$at", "$v0", "$v1", "$a0", "$a1", "$a2", "$a3", "$t0", "$t1", "$t2", "$t3", "$t4",
                "$t5", "$t6", "$t7", "$t8", "$t9", "$ra"}


@dataclass
class Instruction:
    address: int
    op: str
    args: tuple[str, ...]


@dataclass
class AsmFunction:
    name: str
    instructions: list[Instruction] = field(default_factory=list)
    labels: dict[str, int] = field(default_factory=dict)  # label -> index of the next instruction


def parse_number(text: str) -> int:
    return int(text, 0)


def parse_memory(operand: str) -> tuple[str | None, int, str] | None:
    """`0x18($sp)` -> (None, 0x18, "$sp"); `%lo(D_1 + 4)($at)` -> ("D_1", 4, "$at")."""
    match = MEMORY_RE.match(operand.replace(" ", "")) if "(" in operand else None
    if not match:
        return None
    symbol, sign, addend, offset, base = match.groups()
    if symbol:
        value = parse_number(addend) if addend else 0
        return symbol, -value if sign == "-" else value, base
    return None, parse_number(offset) if offset else 0, base


def parse_reloc(operand: str) -> tuple[str, str, int] | None:
    """`%hi(D_1)` -> ("hi", "D_1", 0)."""
    match = RELOC_RE.match(operand.replace(" ", ""))
    if not match:
        return None
    kind, symbol, sign, addend = match.groups()
    value = parse_number(addend) if addend else 0
    return kind, symbol, -value if sign == "-" else value


def parse_assembly(text: str) -> list[AsmFunction]:
    """Functions of one spimdisasm listing; local labels index the next instruction."""
    functions: list[AsmFunction] = []
    current: AsmFunction | None = None
    for line in text.splitlines():
        glabel = GLABEL_RE.match(line)
        if glabel:
            current = AsmFunction(glabel.group(1))
            functions.append(current)
            continue
        if current is None:
            continue
        instruction = INSTRUCTION_RE.match(line)
        if instruction:
            operands = tuple(part.strip() for part in instruction.group(3).split(",")) if instruction.group(3) else ()
            current.instructions.append(Instruction(int(instruction.group(1), 16), instruction.group(2), operands))
            continue
        label = LABEL_RE.match(line)
        if label:
            current.labels[label.group(1)] = len(current.instructions)
    return functions


def symbol_addresses(texts: list[str]) -> dict[str, int]:
    """Addresses from `name = 0x...;` symbol files."""
    addresses: dict[str, int] = {}
    for text in texts:
        for line in text.splitlines():
            match = SYMBOL_LINE_RE.match(line)
            if match:
                addresses[match.group(1)] = int(match.group(2), 16)
    return addresses


def symbol_address(name: str, table: dict[str, int]) -> int | None:
    if name in table:
        return table[name]
    match = ADDRESS_NAME_RE.match(name)
    return int(match.group(1), 16) if match else None


# ---------------------------------------------------------------- C model
@dataclass
class Member:
    name: str
    offset: int
    size: int
    type: tuple
    sub: "list[Member] | None" = None  # members of an inline anonymous struct/union


@dataclass
class StructDef:
    name: str
    file: str
    line: int
    members: list[Member]
    size: int | None  # None when a member's layout is unknown (the known prefix is kept)
    align: int
    union: bool


@dataclass
class GlobalDecl:
    name: str
    file: str
    line: int
    type: tuple
    extern: bool
    definition: bool
    static: bool = False
    block_scope: bool = False


@dataclass
class FunctionDecl:
    name: str
    file: str
    line: int
    type: tuple
    parameters: list[tuple[str | None, tuple]] = field(default_factory=list)
    definition: bool = False
    candidate: bool = False
    pointer_casts: bool = False


@dataclass
class Hit:
    owner: StructDef | None
    path: str
    leaf: tuple
    inner: int  # byte offset inside the leaf; 0 is an access at the leaf's own address
    offset: int  # offset of the leaf inside `owner`


DEFERRED_RE = re.compile(
    r"^#if 0 /\* CONKER_DEFERRED_CANDIDATE (\w+).*?\*/\n(.*?)^#endif /\* CONKER_DEFERRED_CANDIDATE \1 \*/",
    re.MULTILINE | re.DOTALL)
INCLUDE_RE = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.MULTILINE)
POINTER_CAST_RE = re.compile(r"\( (?:(?:struct|union|const|volatile|unsigned|signed) )*\w+ (?:\* )+\)")


class Unit:
    """Types, globals and functions visible in one translation unit."""

    def __init__(self, path: str):
        self.path = path
        self.ctx = dc.Context()
        self.structs: dict[str, StructDef] = {}
        self.globals: dict[str, list[GlobalDecl]] = defaultdict(list)
        self.prototypes: dict[str, list[FunctionDecl]] = defaultdict(list)
        self.functions: dict[str, FunctionDecl] = {}
        self.candidates: dict[str, FunctionDecl] = {}
        self.headers: list[str] = []

    # ---- layout
    def size_align(self, t: tuple, sub: list[Member] | None = None) -> tuple[int, int] | None:
        t = dc.strip(t)
        kind = t[0]
        if kind in ("i", "f"):
            return t[1], t[1]
        if kind == "ptr":
            return 4, 4
        if kind == "arr":
            count = dc.eval_bound(t[2])
            element = self.size_align(t[1], sub)
            if count is None or element is None:
                return None
            return element[0] * count, element[1]
        if kind == "agg":
            definition = self.structs.get(t[1]) if t[1] != "<anon>" else None
            if definition is not None:
                return (definition.size, definition.align) if definition.size is not None else None
            if t[2] is not None:
                return t[2][0], t[2][1]
            if sub is not None:
                return aggregate_extent(sub)
            return SDK_SIZES.get(t[1])
        return None

    def layout(self, words: list[str], is_union: bool, file: str, line: int
               ) -> tuple[list[Member], int | None, int]:
        """Named members of a struct/union body; stops at the first unknown member."""
        members: list[Member] = []
        offset, alignment, complete = 0, 1, True
        for decl in dc.split_on(words, ";"):
            if not decl:
                continue
            if ":" in decl:
                complete = False
                break
            sub = self.inline_members(decl, file, line)
            base, _, _, i = dc.parse_specifiers(decl, 0, self.ctx)
            declarators = dc.split_commas(decl[i:]) if i < len(decl) else [[]]
            for part in declarators:
                name, wrap, _ = dc.parse_declarator(part, 0, self.ctx)
                t = wrap(base)
                extent = self.size_align(t, sub)
                if extent is None:
                    complete = False
                    break
                size, align = extent
                start = 0 if is_union else dc.align_up(offset, align)
                members.append(Member(name or "<anon>", start, size, t, sub))
                offset = max(offset, size) if is_union else start + size
                alignment = max(alignment, align)
            if not complete:
                break
        return members, (dc.align_up(offset, alignment) if complete else None), alignment

    def inline_members(self, decl: list[str], file: str, line: int) -> list[Member] | None:
        """Members of a struct/union body written inside a member declaration."""
        for k, word in enumerate(decl):
            if word not in ("struct", "union"):
                continue
            tag = decl[k + 1] if k + 1 < len(decl) and dc.is_ident(decl[k + 1]) else None
            index = k + (2 if tag else 1)
            if index < len(decl) and isinstance(decl[index], dc.Body):
                members, size, align = self.layout(decl[index].tokens, word == "union", file, line)
                if tag:
                    self.structs[tag] = StructDef(tag, file, line, members, size, align, word == "union")
                return members
            return None
        return None

    def resolve(self, t: tuple, offset: int, owner: StructDef | None = None, path: str = "",
                base: int = 0, sub: list[Member] | None = None) -> Hit | None:
        """The scalar leaf at `offset` inside a value of type `t`, or None."""
        t = dc.strip(t)
        kind = t[0]
        if offset < 0:
            return None
        if kind in ("i", "f", "ptr"):
            size = 4 if kind == "ptr" else t[1]
            return Hit(owner, path, t, offset, base) if offset < size else None
        if kind == "arr":
            element = self.size_align(t[1], sub)
            if element is None or element[0] == 0:
                return None
            count = dc.eval_bound(t[2])
            if count is not None and offset >= element[0] * count:
                return None
            index = offset // element[0]
            return self.resolve(t[1], offset - index * element[0], owner, path + "[]", base, sub)
        if kind == "agg":
            definition = self.structs.get(t[1]) if t[1] != "<anon>" else None
            members = definition.members if definition is not None else sub
            if members is None:
                return None
            hits: list[Hit] = []
            for member in members:
                if not member.offset <= offset < member.offset + member.size:
                    continue
                if definition is not None:
                    hit = self.resolve(member.type, offset - member.offset, definition, member.name,
                                       member.offset, member.sub)
                else:
                    hit = self.resolve(member.type, offset - member.offset, owner,
                                       f"{path}.{member.name}" if path else member.name,
                                       base + member.offset, member.sub)
                if hit is not None:
                    hits.append(hit)
            if not hits:
                return None
            if len({(dc.type_key(hit.leaf), hit.inner) for hit in hits}) > 1:
                return None  # union members disagree at this offset
            return hits[0]
        return None

    # ---- globals
    def global_type(self, name: str) -> tuple | None:
        decls = self.globals.get(name)
        return decls[0].type if decls else None

    def return_type(self, name: str) -> tuple | None:
        declared = self.functions.get(name) or (self.prototypes.get(name) or [None])[0]
        return dc.strip(declared.type)[1] if declared else None


def aggregate_extent(members: list[Member]) -> tuple[int, int] | None:
    if not members:
        return None
    end = max(member.offset + member.size for member in members)
    return end, 4 if end % 4 == 0 else (2 if end % 2 == 0 else 1)


def pointee_of(t: tuple) -> tuple | None:
    """The aggregate a pointer (or pointer-like array) designates, else None."""
    t = dc.strip(t)
    if t[0] != "ptr":
        return None
    target = dc.strip(t[1])
    return target if target[0] == "agg" else None


def scan_statements(unit: Unit, text: str, file: str, candidate: bool = False) -> None:
    """Add the declarations of one preprocessed text to `unit`."""
    for kind, words, line, knr, body in sl.statements(dc.tokenize(dc.preprocess(text))):
        if kind == "decl":
            record_structs(unit, words, line, file)
        base, storage, quals, i = dc.parse_specifiers(words, 0, unit.ctx)
        if kind == "fndef":
            name, wrap, _ = dc.parse_declarator(words, i, unit.ctx)
            if not name:
                continue
            t = wrap(base)
            if knr:
                t = dc.knr_function_type(words, t, knr, unit.ctx)
            decl = FunctionDecl(name, file, line, t, parameter_names(words, t, unit.ctx), True, candidate,
                                bool(POINTER_CAST_RE.search(" ".join(body))))
            (unit.candidates if candidate else unit.functions)[name] = decl
            if not candidate:
                block_scope_externs(unit, body, line, file)
            continue
        if candidate:
            continue
        for part in dc.split_commas(words[i:]):
            initialized = "=" in part
            if initialized:
                part = part[:part.index("=")]
            name, wrap, _ = dc.parse_declarator(part, 0, unit.ctx)
            if not name:
                continue
            t = wrap(base)
            if "typedef" in storage:
                if t[0] == "agg" and t[1] == "<anon>":
                    t = ("agg", name, t[2])
                unit.ctx.typedefs[name] = dc.with_quals(t, quals)
                target = dc.strip(t)
                if target[0] == "agg" and target[1] in unit.structs and name not in unit.structs:
                    unit.structs[name] = unit.structs[target[1]]
            elif t[0] == "fn":
                unit.prototypes[name].append(FunctionDecl(name, file, line, t))
            else:
                unit.globals[name].append(GlobalDecl(
                    name, file, line, dc.with_quals(t, quals), "extern" in storage,
                    initialized or "extern" not in storage, "static" in storage))


def record_structs(unit: Unit, words: list[str], line: int, file: str) -> None:
    """Register the struct/union body of one top-level statement under its tag and typedef names."""
    for k, word in enumerate(words):
        if word not in ("struct", "union"):
            continue
        tag = words[k + 1] if k + 1 < len(words) and dc.is_ident(words[k + 1]) else None
        index = k + (2 if tag else 1)
        if index >= len(words) or not isinstance(words[index], dc.Body):
            continue
        names = [tag] if tag else []
        if "typedef" in words[:k]:
            for part in dc.split_commas(words[index + 1:]):
                name, _, _ = dc.parse_declarator(part, 0, dc.Context())
                if name:
                    names.append(name)
        members, size, align = unit.layout(words[index].tokens, word == "union", file, line)
        definition = StructDef(names[-1] if names else "<anon>", file, line, members, size, align, word == "union")
        for name in names:
            unit.structs[name] = definition
        return


def parameter_names(header: list[str], fn: tuple, ctx: dc.Context) -> list[tuple[str | None, tuple]]:
    """(name, type) per prototype parameter of a function definition header."""
    fn = dc.strip(fn)
    if fn[0] != "fn" or not fn[2]:
        return []
    start = next((p for p in range(1, len(header)) if header[p] == "(" and dc.is_ident(header[p - 1])), None)
    if start is None:
        return [(None, t) for t in fn[2]]
    close = dc.matching_close(header, start + 1, "(", ")")
    names: list[str | None] = []
    for part in dc.split_commas(header[start + 1:close - 1]):
        if part == ["..."]:
            continue
        _, _, _, i = dc.parse_specifiers(part, 0, ctx)
        name, _, _ = dc.parse_declarator(part, i, ctx)
        names.append(name)
    if len(names) != len(fn[2]):
        names = [None] * len(fn[2])
    return list(zip(names, fn[2]))


def block_scope_externs(unit: Unit, body: list[str], line: int, file: str) -> None:
    index = 0
    while index < len(body):
        if body[index] != "extern":
            index += 1
            continue
        end = index
        while end < len(body) and body[end] != ";":
            end += 1
        words = body[index:end]
        base, _, quals, i = dc.parse_specifiers(words, 0, unit.ctx)
        for part in dc.split_commas(words[i:]):
            name, wrap, _ = dc.parse_declarator(part, 0, unit.ctx)
            if name and wrap(base)[0] != "fn":
                unit.globals[name].append(GlobalDecl(name, file, line, dc.with_quals(wrap(base), quals),
                                                     True, False, False, True))
        index = end + 1


def header_closure(text: str, headers: dict[str, str], seen: list[str]) -> None:
    """Project headers a text includes, depth first in include order."""
    for name in INCLUDE_RE.findall(text):
        path = f"{HEADER_DIR}/{name}"
        if path in headers and path not in seen:
            header_closure(headers[path], headers, seen)
            if path not in seen:
                seen.append(path)


def build_unit(path: str, text: str, headers: dict[str, str]) -> Unit:
    unit = Unit(path)
    header_closure(text, headers, unit.headers)
    for header in unit.headers:
        scan_statements(unit, headers[header], header)
    scan_statements(unit, text, path)
    for match in DEFERRED_RE.finditer(text):
        scan_statements(unit, match.group(2), path, candidate=True)
    return unit


# ---------------------------------------------------------------- evidence
@dataclass
class Site:
    function: str
    address: int
    op: str
    provenance: str  # "matched", "candidate" or "unmatched": how the base register was typed
    clean: bool      # the function's C has no pointer cast
    direct: bool = True  # global loads: the base register is exactly %hi(symbol)

    def text(self) -> str:
        flags = [self.provenance] if self.provenance != "matched" else []
        if not self.clean:
            flags.append("pointer cast in function")
        if not self.direct:
            flags.append("indexed")
        return f"{self.function}@0x{self.address:08X} {self.op}" + (f" ({', '.join(flags)})" if flags else "")


class Evidence:
    """Load sites keyed by struct member and by absolute address."""

    def __init__(self) -> None:
        self.fields: dict[tuple[str, str, str], dict[int, Site]] = defaultdict(dict)
        self.field_meta: dict[tuple[str, str, str], Hit] = {}
        self.addresses: dict[int, dict[int, Site]] = defaultdict(dict)
        self.unattributed: Counter = Counter()

    def add_field(self, hit: Hit, site: Site) -> None:
        if hit.owner is None:
            return
        key = (hit.owner.file, hit.owner.name, hit.path)
        self.fields[key][site.address] = site
        self.field_meta.setdefault(key, hit)

    def add_address(self, address: int, site: Site) -> None:
        self.addresses[address][site.address] = site


class Tracker:
    """Forward dataflow of register C types over one reference function."""

    def __init__(self, unit: Unit | None, declared: FunctionDecl | None, provenance: str,
                 evidence: Evidence, symbols: dict[str, int],
                 global_index: "GlobalIndex | None" = None):
        self.unit = unit
        self.declared = declared
        self.provenance = provenance
        self.evidence = evidence
        self.symbols = symbols
        self.global_index = global_index
        self.clean = not (declared.pointer_casts if declared else False)

    # ---- typing helpers
    def named(self, target: tuple) -> tuple:
        """One spelling per struct: a self-referential member sees its tag before the layout exists."""
        if self.unit is not None and target[0] == "agg" and target[1] in self.unit.structs:
            return ("agg", target[1], None)
        return target

    def typed_pointer(self, leaf: tuple | None) -> tuple | None:
        target = pointee_of(leaf) if leaf is not None else None
        return ("ptr", self.named(target), 0) if target is not None else None

    def global_leaf(self, symbol: str, addend: int) -> tuple[tuple, int] | None:
        """(declared type, offset) of the unit's object that contains symbol+addend."""
        if self.unit is None:
            return None
        declared = self.unit.global_type(symbol)
        if declared is not None:
            return declared, addend
        if self.global_index is None:
            return None
        address = symbol_address(symbol, self.symbols)
        return self.global_index.locate(self.unit, address + addend) if address is not None else None

    def global_value(self, symbol: str, addend: int) -> tuple | None:
        located = self.global_leaf(symbol, addend)
        if located is None:
            return None
        hit = self.unit.resolve(located[0], located[1])
        return self.typed_pointer(hit.leaf) if hit is not None and hit.inner == 0 else None

    def element_pointer(self, symbol: str, addend: int) -> tuple | None:
        """&array[variable] typed as a pointer into the element when the object is an array of structs."""
        located = self.global_leaf(symbol, addend)
        if located is None:
            return None
        t = dc.strip(located[0])
        if t[0] != "arr":
            return None
        element = dc.strip(t[1])
        extent = self.unit.size_align(element)
        if element[0] != "agg" or extent is None or extent[0] == 0:
            return None
        return ("ptr", self.named(element), located[1] % extent[0])

    # ---- initial state
    def entry_state(self, frame: int) -> tuple[dict, dict]:
        registers: dict[str, tuple] = {}
        slots: dict[int, tuple] = {}
        if self.declared is None:
            return registers, slots
        fn = dc.strip(self.declared.type)
        for (name, t), location in zip(self.declared.parameters, dc.o32_argument_locations(fn)):
            value = self.typed_pointer(t)
            if value is None or location is None:
                continue
            if location[0].startswith("$a"):
                registers[location[0]] = value
            elif location[0].startswith("sp+"):
                slots[frame + int(location[0][3:], 16)] = value
        return registers, slots

    # ---- transfer
    def record(self, value: tuple | None, offset: int, instruction: Instruction, emit: bool) -> Hit | None:
        """Record a load through a typed pointer; return the member it reads."""
        hit = self.unit.resolve(value[1], value[2] + offset)
        if emit:
            if hit is None or hit.owner is None:
                self.evidence.unattributed["typed pointer, offset outside the known layout"] += 1
            else:
                self.evidence.add_field(hit, Site(self.function, instruction.address, instruction.op,
                                                  self.provenance, self.clean))
        return hit

    def step(self, instruction: Instruction, registers: dict, slots: dict, emit: bool) -> None:
        op, args = instruction.op, instruction.args
        if op in LOADS and len(args) == 2:
            memory = parse_memory(args[1])
            value = None
            # IDO copies structs word by word through $at; such a load says nothing about a member's type.
            if args[0] == "$at":
                emit = False
            if memory is not None:
                symbol, offset, base = memory
                held = registers.get(base)
                if symbol is not None:
                    if emit:
                        address = symbol_address(symbol, self.symbols)
                        if address is not None:
                            self.evidence.add_address(address + offset, Site(
                                self.function, instruction.address, op, "matched", True,
                                held == ("hi", symbol)))
                    if op == "lw":
                        value = self.global_value(symbol, offset)
                elif base == "$sp":
                    if op == "lw":
                        value = slots.get(offset)
                elif held is not None and held[0] == "ptr":
                    hit = self.record(held, offset, instruction, emit)
                    if op == "lw" and hit is not None and hit.inner == 0:
                        value = self.typed_pointer(hit.leaf)
                elif held is not None and held[0] == "gaddr":
                    if emit:
                        address = symbol_address(held[1], self.symbols)
                        if address is not None:
                            self.evidence.add_address(address + held[2] + offset, Site(
                                self.function, instruction.address, op, "matched", True, True))
                    if op == "lw":
                        value = self.global_value(held[1], held[2] + offset)
                elif emit and base != "$gp":
                    self.evidence.unattributed["base register of unknown type"] += 1
            if args[0].startswith("$f"):
                return
            if value is not None:
                registers[args[0]] = value
            else:
                registers.pop(args[0], None)
            return
        if op in STORES and len(args) == 2:
            memory = parse_memory(args[1])
            if memory is not None and memory[0] is None and memory[2] == "$sp":
                held = registers.get(args[0])
                if op == "sw" and held is not None and held[0] == "ptr":
                    slots[memory[1]] = held
                else:
                    for word in range(memory[1] & ~3, memory[1] + STORES[op], 4):
                        slots.pop(word, None)
            return
        if op == "move" and len(args) == 2:
            self.copy(registers, args[0], args[1])
            return
        if op in ("or", "addu") and len(args) == 3 and "$zero" in args[1:]:
            self.copy(registers, args[0], args[1] if args[2] == "$zero" else args[2])
            return
        if op == "lui" and len(args) == 2:
            reloc = parse_reloc(args[1])
            if reloc is not None and reloc[0] == "hi" and reloc[2] == 0:
                registers[args[0]] = ("hi", reloc[1])
            else:
                registers.pop(args[0], None)
            return
        if op == "addiu" and len(args) == 3:
            held = registers.get(args[1])
            reloc = parse_reloc(args[2])
            value = None
            if reloc is not None:
                if reloc[0] == "lo" and held == ("hi", reloc[1]):
                    value = ("gaddr", reloc[1], reloc[2])
            elif held is not None and held[0] in ("ptr", "gaddr"):
                try:
                    value = (held[0], held[1], held[2] + parse_number(args[2]))
                except ValueError:
                    value = None
            if value is not None and args[0] != "$sp":
                registers[args[0]] = value
            else:
                registers.pop(args[0], None)
            return
        if op == "addu" and len(args) == 3:
            left, right = registers.get(args[1]), registers.get(args[2])
            value = None
            for one, other in ((left, right), (right, left)):
                if one is not None and one[0] == "gaddr" and (other is None or other[0] == "hi"):
                    value = self.element_pointer(one[1], one[2])
            if value is not None:
                registers[args[0]] = value
            else:
                registers.pop(args[0], None)
            return
        if op not in NO_DESTINATION and args and args[0].startswith("$") and not args[0].startswith("$f"):
            registers.pop(args[0], None)

    @staticmethod
    def copy(registers: dict, destination: str, source: str) -> None:
        held = registers.get(source)
        if held is not None:
            registers[destination] = held
        else:
            registers.pop(destination, None)

    def call(self, instruction: Instruction, registers: dict) -> None:
        for register in CALLER_SAVED:
            registers.pop(register, None)
        if instruction.op == "jal" and instruction.args and self.unit is not None:
            value = self.typed_pointer(self.unit.return_type(instruction.args[0]))
            if value is not None:
                registers["$v0"] = value

    # ---- driver
    def run(self, function: AsmFunction, *, assembly_entries: bool = False) -> None:
        self.function = function.name
        instructions = function.instructions
        if not instructions:
            return
        frame = 0
        for instruction in instructions[:4]:
            if instruction.op == "addiu" and instruction.args[:2] == ("$sp", "$sp"):
                try:
                    frame = -parse_number(instruction.args[2])
                except ValueError:
                    frame = 0
                break
        count = len(instructions)
        leaders = {0} | {index for index in function.labels.values() if index < count}
        for index, instruction in enumerate(instructions):
            if instruction.op in CONDITIONAL | LIKELY | UNCONDITIONAL | {"jr"} and index + 2 < count:
                leaders.add(index + 2)
        starts = sorted(leaders)
        block_of = {start: number for number, start in enumerate(starts)}
        label_blocks = sorted({block_of[index] for index in function.labels.values() if index in block_of})
        states: list[tuple[dict, dict] | None] = [None] * len(starts)
        states[0] = self.entry_state(frame)

        def flow(number: int, emit: bool) -> list[tuple[int, tuple[dict, dict]]]:
            registers, slots = dict(states[number][0]), dict(states[number][1])
            start = starts[number]
            end = starts[number + 1] if number + 1 < len(starts) else count
            edges: list[tuple[int, tuple[dict, dict]]] = []
            pending_call: Instruction | None = None
            index = start
            while index < end:
                instruction = instructions[index]
                op = instruction.op
                if op in CONDITIONAL | LIKELY | UNCONDITIONAL | {"jr"}:
                    before = (dict(registers), dict(slots))
                    if index + 1 < end:
                        self.step(instructions[index + 1], registers, slots, emit)
                    after = (registers, slots)
                    target = function.labels.get(instruction.args[-1]) if instruction.args else None
                    if op == "jr":
                        if instruction.args != ("$ra",):
                            edges.extend((block, after) for block in label_blocks)
                    else:
                        if target is not None and target in block_of:
                            edges.append((block_of[target], after))
                        if op not in UNCONDITIONAL and number + 1 < len(starts):
                            edges.append((number + 1, before if op in LIKELY else after))
                    return edges
                self.step(instruction, registers, slots, emit)
                if pending_call is not None:
                    self.call(pending_call, registers)
                    pending_call = None
                if op in ("jal", "jalr"):
                    pending_call = instruction
                index += 1
            if number + 1 < len(starts):
                edges.append((number + 1, (registers, slots)))
            return edges

        work = [0]
        # Naming an interior glabel in retained assembly can turn it into
        # a local label. Keep auditing indirect returns and external entries
        # at those addresses, with no assumptions about registers or slots.
        if assembly_entries:
            for name, index in function.labels.items():
                if 0 < index < count and self.symbols.get(name) == instructions[index].address:
                    block = block_of[index]
                    if states[block] is None:
                        states[block] = ({}, {})
                        work.append(block)
        while work:
            number = work.pop()
            for successor, (registers, slots) in flow(number, False):
                current = states[successor]
                if current is None:
                    merged = (dict(registers), dict(slots))
                else:
                    merged = ({k: v for k, v in current[0].items() if registers.get(k) == v},
                              {k: v for k, v in current[1].items() if slots.get(k) == v})
                    if merged == current:
                        continue
                states[successor] = merged
                if successor not in work:
                    work.append(successor)
        for number in range(len(starts)):
            if states[number] is not None:
                flow(number, True)


class GlobalIndex:
    """Per unit: declared objects with a known address and extent, for address lookups."""

    def __init__(self, symbols: dict[str, int]):
        self.symbols = symbols
        self.cache: dict[str, tuple[list[int], list[tuple[int, int, str, tuple]]]] = {}

    def table(self, unit: Unit) -> tuple[list[int], list[tuple[int, int, str, tuple]]]:
        if unit.path not in self.cache:
            rows: list[tuple[int, int, str, tuple]] = []
            for name, decls in unit.globals.items():
                address = symbol_address(name, self.symbols)
                if address is None:
                    continue
                extent = unit.size_align(decls[0].type)
                size = extent[0] if extent else element_size(unit, decls[0].type)
                if size:
                    rows.append((address, size, name, decls[0].type))
            rows.sort(key=lambda row: row[:3])
            self.cache[unit.path] = ([row[0] for row in rows], rows)
        return self.cache[unit.path]

    def locate(self, unit: Unit, address: int) -> tuple[tuple, int] | None:
        starts, rows = self.table(unit)
        index = bisect.bisect_right(starts, address) - 1
        if index >= 0:
            start, size, _, t = rows[index]
            if start <= address < start + size:
                return t, address - start
        return None


def element_size(unit: Unit, t: tuple) -> int | None:
    """Size of one element of an unbounded array, so its first element can be attributed."""
    t = dc.strip(t)
    if t[0] == "arr":
        extent = unit.size_align(t[1])
        return extent[0] if extent else element_size(unit, t[1])
    return None


# ---------------------------------------------------------------- classification
def summarise(sites: list[Site]) -> dict[str, int]:
    return dict(sorted(Counter(site.op for site in sites).items()))


def classify_integer(size: int, signed: bool, sites: list[Site], array: bool = False
                     ) -> tuple[str, str | None, str] | None:
    """(class, proposed type, reason) for an integer leaf of 1 or 2 bytes, or None when the loads agree.

    Only loads at the leaf's own address are passed in. Classes: `disagree`
    (every same-width load has the other signedness), `unconfirmed` (the same,
    but every such load is in an unmatched function, a deferred candidate or a
    function whose C casts pointers, so the attribution rests on unproven C),
    `mixed` (most disagree),
    `mixed-agree` (most agree; IDO loads `(u8)field` of an `s8` with `lbu`, so
    a cast explains the minority), `wide-load` (a wider load reads this
    address, which a narrower declaration never produces), `placeholder` (the
    same for a byte array, the project's spelling of an untyped range) and
    `indexed-only` (a scalar global read only through an index register, which
    may be a neighbour's negative index).
    """
    same = [site for site in sites if LOADS[site.op][0] == size and LOADS[site.op][1] in ("s", "u")]
    wide = [site for site in sites if LOADS[site.op][0] > size and LOADS[site.op][1] in ("s", "u", "w", "f")]
    name = {(1, True): "s8", (1, False): "u8", (2, True): "s16", (2, False): "u16"}
    if same:
        signed_loads = sum(1 for site in same if LOADS[site.op][1] == "s")
        unsigned_loads = len(same) - signed_loads
        agreeing, other = (signed_loads, unsigned_loads) if signed else (unsigned_loads, signed_loads)
        proposed = name[(size, not signed)]
        loads = f"{signed_loads} sign-extending, {unsigned_loads} zero-extending"
        if agreeing == 0:
            if not array and not any(site.direct for site in same):
                return "indexed-only", proposed, f"only indexed loads ({loads}); may be a neighbour's index"
            if not any(site.clean and site.provenance == "matched" for site in same):
                return "unconfirmed", proposed, (f"every load disagrees, but none is in matched C without "
                                                 f"a pointer cast ({loads})")
            return "disagree", proposed, f"declared {name[(size, signed)]}, every load disagrees ({loads})"
        if other > agreeing:
            return "mixed", proposed, f"mixed loads, most disagree ({loads})"
        if other:
            return "mixed-agree", None, f"mixed loads, most agree ({loads})"
    if wide:
        if array and size == 1:
            return "placeholder", None, f"byte array read by wider loads ({summarise(wide)})"
        return "wide-load", None, f"declared {size} byte(s) but read by a wider load ({summarise(wide)})"
    return None


def classify_word(kind: str, sites: list[Site]) -> tuple[str, str | None, str] | None:
    """Integer/float disagreement for a 4-byte leaf."""
    floats = sum(1 for site in sites if site.op == "lwc1")
    words = sum(1 for site in sites if site.op == "lw")
    if kind == "i" and floats and not words:
        return "kind", "f32", f"declared integer, every load is lwc1 ({floats})"
    return None


def integer_leaf(t: tuple) -> tuple[int, bool] | None:
    t = dc.strip(t)
    while t[0] == "arr":
        t = dc.strip(t[1])
    return (t[1], bool(t[2])) if t[0] == "i" else None


# ---------------------------------------------------------------- comparisons
def scalar_class(t: tuple) -> tuple:
    """A parameter's comparison class: pointers compare equal whatever they point to."""
    t = dc.strip(t)
    if t[0] in ("ptr", "arr", "fn"):
        return ("ptr",)
    if t[0] == "i":
        return ("i", t[1], bool(t[2]))
    if t[0] == "f":
        return ("f", t[1])
    if t[0] == "agg":
        return ("agg", t[1])
    return (t[0],)


def class_text(value: tuple) -> str:
    if value[0] == "i":
        return f"{'s' if value[2] else 'u'}{value[1] * 8}"
    if value[0] == "f":
        return f"f{value[1] * 8}"
    return {"ptr": "pointer"}.get(value[0], " ".join(str(part) for part in value))


def prototype_differences(prototype: tuple, definition: tuple) -> list[tuple[str, str]]:
    """(class, text) differences between a prototype and a definition's type."""
    prototype, definition = dc.strip(prototype), dc.strip(definition)
    differences: list[tuple[str, str]] = []
    declared, actual = scalar_class(prototype[1]), scalar_class(definition[1])
    if declared != actual:
        severity = "pointer-integer" if {declared, actual} in ({("ptr",), ("i", 4, True)},
                                                               {("ptr",), ("i", 4, False)}) else "return"
        differences.append((severity, f"return {class_text(declared)} vs definition {class_text(actual)}"))
    if prototype[2] is None:
        if definition[2]:
            differences.append(("unprototyped", f"declared `()` but the definition takes {len(definition[2])}"))
        return differences
    if definition[2] is None:
        return differences
    if prototype[3] != definition[3]:
        differences.append(("arity", "variadic vs fixed"))
    if len(prototype[2]) != len(definition[2]):
        differences.append(("arity", f"{len(prototype[2])} parameters vs definition {len(definition[2])}"))
    for index, (one, other) in enumerate(zip(prototype[2], definition[2])):
        declared, actual = scalar_class(one), scalar_class(other)
        if declared == actual:
            continue
        pair = {declared, actual}
        if pair in ({("ptr",), ("i", 4, True)}, {("ptr",), ("i", 4, False)}):
            severity = "pointer-integer"
        elif pair == {("i", 4, True), ("i", 4, False)}:
            severity = "word-signedness"
        else:
            severity = "parameter"
        differences.append((severity, f"parameter {index + 1} {class_text(declared)} vs definition "
                                      f"{class_text(actual)}"))
    return differences


PROTOTYPE_RANK = {"arity": 0, "parameter": 1, "return": 2, "word-signedness": 3, "pointer-integer": 4,
                  "unprototyped": 5}


def object_class(t: tuple) -> tuple:
    """A global's comparison class: element class plus whether it is an array."""
    t = dc.strip(t)
    if t[0] == "arr":
        return ("arr",) + scalar_class(t[1] if dc.strip(t[1])[0] != "arr" else dc.strip(t[1])[1])
    return scalar_class(t)


# ---------------------------------------------------------------- project model
@dataclass
class Project:
    units: dict[str, Unit]
    functions: dict[str, AsmFunction]
    owners: dict[str, tuple[str, str]]  # ROM symbol -> (source path, state)
    symbols: dict[str, int]
    names: dict[str, str] = field(default_factory=dict)  # ROM symbol -> C name where they differ

    def unmatched(self, path: str) -> list[str]:
        return sorted(symbol for symbol, (source, state) in self.owners.items()
                      if source == path and state in UNMATCHED_STATES)


def collect_evidence(project: Project) -> Evidence:
    evidence = Evidence()
    index = GlobalIndex(project.symbols)
    for name, function in project.functions.items():
        source, state = project.owners.get(name, (None, None))
        unit = project.units.get(source) if source else None
        declared, provenance = None, "unmatched"
        if unit is not None:
            c_name = project.names.get(name, name)
            if state == "matched" and (c_name in unit.functions or name in unit.functions):
                declared, provenance = unit.functions.get(c_name) or unit.functions[name], "matched"
            elif c_name in unit.candidates or name in unit.candidates:
                declared, provenance = unit.candidates.get(c_name) or unit.candidates[name], "candidate"
        tracker = Tracker(unit, declared, provenance, evidence, project.symbols, index)
        # Split glabels inside a retained span have no inventory row of their own.
        tracker.run(function, assembly_entries=state == "original_asm" or source is None)
    attribute_global_structs(project, evidence, index)
    return evidence


def attribute_global_structs(project: Project, evidence: Evidence, index: GlobalIndex) -> None:
    """Loads at absolute addresses inside a struct-typed global become member evidence."""
    addresses = sorted(evidence.addresses)
    for unit in project.units.values():
        for start, size, _, t in index.table(unit)[1]:
            element = dc.strip(t)
            while element[0] == "arr":
                element = dc.strip(element[1])
            if element[0] != "agg":
                continue
            low = bisect.bisect_left(addresses, start)
            high = bisect.bisect_left(addresses, start + size)
            for address in addresses[low:high]:
                hit = unit.resolve(t, address - start)
                if hit is None or hit.owner is None or hit.inner:
                    continue
                for site in evidence.addresses[address].values():
                    evidence.add_field(hit, site)


def member_line(lines: list[str], definition: StructDef, path: str) -> int:
    """Best-effort source line of a member: first line after the struct's start that declares it."""
    name = re.escape(path.split(".")[-1].replace("[]", ""))
    pattern = re.compile(rf"\b{name}\b\s*(?:\[[^\]]*\]\s*)*[;,:]")
    for number in range(definition.line - 1, min(len(lines), definition.line + 2000)):
        if pattern.search(lines[number]):
            return number + 1
    return definition.line


def site_list(sites: list[Site]) -> list[str]:
    ordered = sorted(sites, key=lambda site: (site.provenance != "matched", not site.clean, site.address))
    return [site.text() for site in ordered[:MAX_SITES]] + (
        [f"... {len(ordered) - MAX_SITES} more"] if len(ordered) > MAX_SITES else [])


def field_findings(project: Project, evidence: Evidence, texts: dict[str, str]) -> list[dict]:
    """Struct-member findings for every struct with attributed loads."""
    findings: list[dict] = []
    lines_of: dict[str, list[str]] = {}
    for key, by_address in sorted(evidence.fields.items()):
        file, struct, path = key
        hit = evidence.field_meta[key]
        leaf = dc.strip(hit.leaf)
        exact = list(by_address.values())
        if leaf[0] == "i" and leaf[1] in (1, 2):
            verdict = classify_integer(leaf[1], bool(leaf[2]), exact, array="[]" in path)
            if verdict is not None and verdict[0] == "indexed-only":
                verdict = ("unconfirmed", verdict[1], verdict[2])
        elif leaf[0] == "i" and leaf[1] == 4:
            verdict = classify_word("i", exact)
        else:
            verdict = None
        if verdict is None:
            continue
        lines = lines_of.setdefault(file, texts.get(file, "").split("\n"))
        findings.append({
            "check": "field", "class": verdict[0], "file": file,
            "line": member_line(lines, hit.owner, path), "subject": f"{struct}.{path}",
            "struct": struct, "member": path, "offset": hit.offset,
            "declared": dc.render(hit.leaf), "proposed": verdict[1], "reason": verdict[2],
            "loads": summarise(exact),
            "clean_matched_loads": summarise([s for s in exact if s.clean and s.provenance == "matched"]),
            "functions": sorted({site.function for site in exact}),
            "sites": site_list(exact),
        })
    return findings


def address_sites(evidence: Evidence, address: int, size: int) -> list[tuple[int, Site]]:
    return [(offset, site) for offset in range(size) for site in evidence.addresses.get(address + offset, {}).values()]


def global_findings(project: Project, evidence: Evidence, unit: Unit, file: str | None = None) -> list[dict]:
    """Signedness/width findings for the scalar globals `file` declares, by default the unit's own file.

    `file` may name a header the unit includes, which is how hoisted globals are audited.
    """
    file = file or unit.path
    findings: list[dict] = []
    for name, decls in sorted(unit.globals.items()):
        decl = next((d for d in decls if d.file == file), None)
        address = symbol_address(name, project.symbols)
        if decl is None or address is None:
            continue
        t = dc.strip(decl.type)
        leaf = integer_leaf(t)
        if leaf is None or leaf[0] not in (1, 2, 4):
            continue
        array = t[0] == "arr"
        extent = unit.size_align(t)
        size = extent[0] if extent else leaf[0]
        sites = [site for offset, site in address_sites(evidence, address, size) if offset % leaf[0] == 0]
        if leaf[0] == 4:
            verdict = classify_word("i", sites) if not array else None
        else:
            verdict = classify_integer(leaf[0], leaf[1], sites, array=array)
        if verdict is None:
            continue
        proposed = verdict[1]
        findings.append({
            "check": "global", "class": verdict[0], "file": decl.file, "line": decl.line, "subject": name,
            "declared": dc.render(decl.type), "proposed": proposed, "reason": verdict[2],
            "loads": summarise(sites), "functions": sorted({site.function for site in sites}),
            "sites": site_list(sites),
        })
    return findings


def prototype_findings(project: Project, unit: Unit, definitions: dict[str, tuple[str, FunctionDecl]],
                       variants: dict[str, dict[tuple, list[str]]]) -> list[dict]:
    findings: list[dict] = []
    for name, decls in sorted(unit.prototypes.items()):
        local = [decl for decl in decls if decl.file == unit.path]
        if not local:
            continue
        defined = definitions.get(name)
        if defined is not None and defined[0] != unit.path:
            for decl in local:
                differences = prototype_differences(decl.type, defined[1].type)
                if not differences:
                    continue
                worst = min(differences, key=lambda item: PROTOTYPE_RANK[item[0]])[0]
                changes = (prototype_changes(unit, decl.type, defined[1].type)
                           if worst in PROTOTYPE_CLASSES else None)
                findings.append({
                    "check": "prototype", "class": worst, "file": decl.file, "line": decl.line,
                    "subject": name, "declared": dc.render(decl.type), "changes": changes,
                    "proposed": proposed_prototype(name, decl.type, changes) if changes else None,
                    "definition": dc.render(defined[1].type),
                    "definition_site": f"{defined[0]}:{defined[1].line}",
                    "reason": "; ".join(text for _, text in differences),
                })
        elif defined is None and len(variants.get(name, {})) > 1:
            mine = prototype_key(local[0].type)
            others = {key: files for key, files in variants[name].items() if key != mine}
            findings.append({
                "check": "prototype", "class": "undefined-callee", "file": local[0].file, "line": local[0].line,
                "subject": name, "declared": dc.render(local[0].type),
                "reason": "no C definition; other units declare it differently",
                "variants": [{"type": text, "units": len(files), "example": files[0]}
                             for (_, text), files in sorted(others.items(), key=lambda item: -len(item[1]))],
            })
    return findings


def prototype_key(t: tuple) -> tuple:
    fn = dc.strip(t)
    parameters = None if fn[2] is None else tuple(scalar_class(p) for p in fn[2])
    signature = (scalar_class(fn[1]), parameters, fn[3])
    return signature, signature_text(fn)


def signature_text(fn: tuple) -> str:
    parameters = "" if fn[2] is None else ", ".join(class_text(scalar_class(p)) for p in fn[2]) or "void"
    return f"{class_text(scalar_class(fn[1]))} ({parameters}{', ...' if fn[3] else ''})"


def extern_findings(project: Project, evidence: Evidence, unit: Unit,
                    declarations: dict[str, list[GlobalDecl]]) -> list[dict]:
    findings: list[dict] = []
    for name, decls in sorted(unit.globals.items()):
        mine = next((d for d in decls if d.file == unit.path and d.extern), None)
        if mine is None:
            continue
        groups: dict[tuple, list[GlobalDecl]] = defaultdict(list)
        for other in declarations.get(name, []):
            groups[object_class(other.type)].append(other)
        own_class = object_class(mine.type)
        if len(groups) < 2 or all(variant_compatible(own_class, key) for key in groups):
            continue
        address = symbol_address(name, project.symbols)
        sites = [site for _, site in address_sites(evidence, address, 1)] if address is not None else []
        loads = summarise(sites)
        variants = []
        for key, members in sorted(groups.items(), key=lambda item: -len(item[1])):
            definition = next((d for d in members if d.definition), None)
            variants.append({
                "type": dc.render(members[0].type),
                "class": ("array of " + class_text(key[1:])) if key[0] == "arr" else class_text(key),
                "units": len({d.file for d in members}), "example": f"{members[0].file}:{members[0].line}",
                "definition": f"{definition.file}:{definition.line}" if definition else None,
                "rom_supports": loads_support(key, sites),
                "own": key == own_class,
            })
        findings.append({
            "check": "extern", "class": "type-conflict", "file": mine.file, "line": mine.line, "subject": name,
            "declared": dc.render(mine.type), "loads": loads, "sites": site_list(sites), "variants": variants,
            "reason": f"{len(groups)} declared types across units",
        })
    return findings


def variant_compatible(one: tuple, other: tuple) -> bool:
    """Classes that cannot change a load: equal, or scalar vs array of the same element."""
    strip_array = lambda key: key[1:] if key[0] == "arr" else key  # noqa: E731
    return strip_array(one) == strip_array(other)


def loads_support(key: tuple, sites: list[Site]) -> bool | None:
    """Whether the loads at the symbol's own address fit a declaration class (None: no evidence)."""
    element = key[1:] if key[0] == "arr" else key
    relevant = [site for site in sites if LOADS[site.op][1] in ("s", "u", "w", "f")]
    if not relevant:
        return None
    if element[0] == "i" and element[1] in (1, 2):
        want = "s" if element[2] else "u"
        return all(LOADS[site.op] == (element[1], want) for site in relevant)
    if element[0] == "i" and element[1] == 4 or element[0] == "ptr":
        return all(site.op == "lw" for site in relevant)
    if element[0] == "f" and element[1] == 4:
        return all(site.op == "lwc1" for site in relevant)
    return None


# ---------------------------------------------------------------- analysis
def load_pins(path: Path) -> list[dict]:
    """The rows of the tracked pinned list; an absent file is an empty list."""
    if not path.exists():
        return []
    rows = json.loads(path.read_text()).get("pinned", [])
    for number, row in enumerate(rows):
        missing = [name for name in PIN_FIELDS if not isinstance(row.get(name), str) or not row[name]]
        if missing:
            raise ValueError(f"{path.name}: row {number + 1} lacks {', '.join(missing)}")
    return rows


def pin_target(finding: dict) -> str | None:
    """The type the evidence supports, as a pinned row records it."""
    return finding.get("definition") if finding["check"] == "prototype" else finding.get("proposed")


def apply_pins(units: list[dict], pins: list[dict]) -> list[dict]:
    """Mark each finding a pinned row covers; return the rows of audited units that cover none.

    A row covers a finding of the same check, file, subject and declared type
    whose supported type is still the one recorded, so a row stops applying
    as soon as either declaration changes.
    """
    index: dict[tuple, list[int]] = defaultdict(list)
    for number, pin in enumerate(pins):
        index[(pin["check"], pin["unit"], pin["subject"], pin["declared"])].append(number)
    used: set[int] = set()
    for entry in units:
        for finding in entry["findings"]:
            key = (finding["check"], finding["file"], finding["subject"], finding["declared"])
            for number in index.get(key, []):
                if pins[number]["supported"] == pin_target(finding):
                    finding["pinned"] = pins[number]["evidence"]
                    used.add(number)
    audited = {entry["unit"] for entry in units}
    return [pin for number, pin in enumerate(pins) if number not in used and pin["unit"] in audited]


def analyze(project: Project, targets: list[str], texts: dict[str, str], pins: list[dict] | None = None) -> dict:
    """The full report for `targets` (source paths); `pins` are the rows of the pinned list."""
    evidence = collect_evidence(project)
    definitions: dict[str, tuple[str, FunctionDecl]] = {}
    variants: dict[str, dict[tuple, list[str]]] = defaultdict(lambda: defaultdict(list))
    declarations: dict[str, list[GlobalDecl]] = defaultdict(list)
    seen_declarations: set[tuple[str, str, int]] = set()
    for path, unit in sorted(project.units.items()):
        for name, decl in unit.functions.items():
            definitions.setdefault(name, (path, decl))
        for name, decls in unit.prototypes.items():
            for decl in decls:
                if decl.file == path:
                    variants[name][prototype_key(decl.type)].append(f"{path}:{decl.line}")
        for name, decls in unit.globals.items():
            for decl in decls:
                if decl.static or (decl.file, name, decl.line) in seen_declarations:
                    continue
                seen_declarations.add((decl.file, name, decl.line))
                declarations[name].append(decl)
    fields = field_findings(project, evidence, texts)
    fields_by_file: dict[str, list[dict]] = defaultdict(list)
    for finding in fields:
        fields_by_file[finding["file"]].append(finding)
    units = []
    number = 0
    for path in targets:
        unit = project.units.get(path)
        if unit is None:
            continue
        unmatched = project.unmatched(path)
        findings = ([dict(finding) for finding in fields_by_file.get(path, [])]
                    + global_findings(project, evidence, unit)
                    + prototype_findings(project, unit, definitions, variants)
                    + extern_findings(project, evidence, unit, declarations))
        for finding in findings:
            number += 1
            finding["id"] = f"T{number:04d}"
            finding["unit"] = path
            if finding["check"] in ("field", "global"):
                finding["in_unmatched"] = sorted(set(finding["functions"]) & set(unmatched))
        units.append({"unit": path, "unmatched": unmatched, "findings": findings})
    # A header's globals are the same in every unit that includes it: audit each header once.
    header_units: dict[str, Unit] = {}
    for path in targets:
        unit = project.units.get(path)
        for file in {decl.file for decls in unit.globals.values() for decl in decls} if unit else ():
            if file.startswith(HEADER_DIR + "/"):
                header_units.setdefault(file, unit)
    shared = []
    for file in sorted(set(fields_by_file) | set(header_units)):
        if file.startswith(HEADER_DIR + "/"):
            shared_globals = global_findings(project, evidence, header_units[file], file) if file in header_units else []
            for finding in fields_by_file.get(file, []) + shared_globals:
                number += 1
                shared.append(dict(finding, id=f"T{number:04d}", unit=file))
    header_entries = [{"unit": file, "findings": [f for f in shared if f["unit"] == file]} for file in sorted(header_units)]
    stale = apply_pins(units + header_entries, pins or [])
    counts: Counter = Counter()
    pinned: Counter = Counter()
    distinct: dict[str, set] = defaultdict(set)
    for entry in units:
        for finding in entry["findings"]:
            if "pinned" in finding:
                pinned[f"{finding['check']}/{finding['class']}"] += 1
                continue
            counts[f"{finding['check']}/{finding['class']}"] += 1
            distinct[f"{finding['check']}/{finding['class']}"].add((finding["subject"], finding["declared"]))
    for finding in shared:
        if "pinned" in finding:
            pinned[f"shared-{finding['check']}/{finding['class']}"] += 1
            continue
        counts[f"shared-{finding['check']}/{finding['class']}"] += 1
    summary = {
        "units_audited": len(units),
        "unmatched_functions": sum(len(entry["unmatched"]) for entry in units),
        "reference_functions": len(project.functions),
        "struct_members_with_attributed_loads": len(evidence.fields),
        "attributed_member_loads": sum(len(sites) for sites in evidence.fields.values()),
        "global_addresses_with_loads": len(evidence.addresses),
        "unattributed_loads": dict(evidence.unattributed),
        "findings": dict(sorted(counts.items())),
        "distinct_subjects": {name: len(subjects) for name, subjects in sorted(distinct.items())},
        "pinned": dict(sorted(pinned.items())),
        "stale_pins": [{name: pin[name] for name in ("check", "unit", "subject", "declared")} for pin in stale],
    }
    return {"summary": summary, "units": units, "shared_headers": shared}


# ---------------------------------------------------------------- variants
TYPE_TOKEN = {"s8": "u8", "u8": "s8", "s16": "u16", "u16": "s16"}
PROTOTYPE_CLASSES = {"arity", "parameter", "return", "word-signedness"}


def struct_body_span(text: str, name: str) -> tuple[int, int] | None:
    """Character span of the braces of `struct name { ... }` or `typedef struct { ... } name;`."""
    tagged = re.search(rf"\b(?:struct|union)\s+{re.escape(name)}\s*\{{", text)
    if tagged:
        start = tagged.end() - 1
        depth = 0
        for index in range(start, len(text)):
            depth += {"{": 1, "}": -1}.get(text[index], 0)
            if depth == 0:
                return start, index
        return None
    for closing in re.finditer(rf"\}}\s*{re.escape(name)}\s*;", text):
        depth = 0
        for index in range(closing.start(), -1, -1):
            depth += {"}": 1, "{": -1}.get(text[index], 0)
            if depth == 0:
                return index, closing.start()
    return None


def retype(text: str, finding: dict) -> str | None:
    """`text` with one field/global signedness correction applied, or None when it cannot be done safely.

    Only a single-declarator declaration spelled with the `types.h` alias is
    rewritten; the member must be unique in its struct body. The edit is found
    by name, so it also applies to a saved full-source variant of the unit.
    """
    proposed = finding.get("proposed")
    if finding.get("check") not in ("field", "global") or proposed not in TYPE_TOKEN:
        return None
    old = TYPE_TOKEN[proposed]
    tail = r"[ \t]*(?:\[[^\]\n]*\][ \t]*)*(?:=[^,;\n]*)?;)"
    if finding["check"] == "global":
        pattern = re.compile(rf"^([ \t]*(?:extern[ \t]+|static[ \t]+)?(?:volatile[ \t]+|const[ \t]+)?){old}"
                             rf"([ \t]+{re.escape(finding['subject'])}" + tail, re.MULTILINE)
        result, count = pattern.subn(rf"\g<1>{proposed}\g<2>", text)
        return result if count else None
    span = struct_body_span(text, finding["struct"])
    if span is None:
        return None
    member = finding["member"].split(".")[-1].replace("[]", "")
    pattern = re.compile(rf"^([ \t]*(?:/\*.*?\*/[ \t]*)?(?:volatile[ \t]+|const[ \t]+)?){old}"
                         rf"([ \t]+{re.escape(member)}" + tail, re.MULTILINE)
    body = text[span[0]:span[1]]
    result, count = pattern.subn(rf"\g<1>{proposed}\g<2>", body)
    return text[:span[0]] + result + text[span[1]:] if count == 1 else None


def split_parameters(text: str) -> list[str]:
    """Parameter texts of a prototype's parenthesised list, split at top-level commas."""
    parts, depth, current = [], 0, ""
    for character in text:
        depth += {"(": 1, "[": 1, ")": -1, "]": -1}.get(character, 0)
        if character == "," and depth == 0:
            parts.append(current.strip())
            current = ""
        else:
            current += character
    parts.append(current.strip())
    return [] if parts in ([""], ["void"]) else parts


def parameter_name(text: str) -> str | None:
    """The declared name in one parameter text, or None for an abstract declarator."""
    words = re.findall(r"[A-Za-z_]\w*", text)
    if len(words) < 2 or words[-1] in dc.KEYWORDS or words[-1] in dc.BASE_TYPEDEFS or words[-2] in dc.TAGS:
        return None
    if all(word in dc.QUALS | dc.STORAGE for word in words[:-1]):
        return None
    return words[-1] if re.search(rf"\b{words[-1]}\s*(?:\[[^\]]*\]\s*)*$", text) else None


def edit_prototype(declaration: str, name: str, changes: dict) -> str | None:
    """One prototype declaration with `changes` applied; unchanged positions keep their spelling and names."""
    match = re.match(rf"^(?P<head>.*?)\b{re.escape(name)}\s*\((?P<parameters>.*)\)\s*;\s*$", declaration, re.DOTALL)
    if not match:
        return None
    head = match.group("head")
    parts = split_parameters(match.group("parameters"))
    if parts and parts[-1] == "...":
        parts.pop()
    for index, spelling in changes["parameters"]:
        if index < len(parts):
            named = parameter_name(parts[index])
            parts[index] = spelling if named is None else spelling + ("" if spelling.endswith("*") else " ") + named
        elif index == len(parts):
            parts.append(spelling)
        else:
            return None
    parts = parts[:changes["count"]]
    if len(parts) != changes["count"]:
        return None
    if changes["return"]:
        storage = re.match(r"\s*((?:(?:extern|static)\s+)*)", head).group(1)
        head = storage + changes["return"] + ("" if changes["return"].endswith("*") else " ")
    listing = ", ".join(parts + (["..."] if changes["variadic"] else [])) or "void"
    return f"{head}{name}({listing});"


def reprototype(text: str, finding: dict) -> str | None:
    """`text` with every file-scope prototype of the finding's function corrected."""
    changes = finding.get("changes")
    if finding.get("check") != "prototype" or not changes:
        return None
    pattern = re.compile(rf"^(?:[A-Za-z_]\w*[ \t\*]+)+{re.escape(finding['subject'])}[ \t]*"
                         r"\((?:[^;{}()]|\([^()]*\))*\)[ \t]*;", re.MULTILINE)
    count = 0

    def replace(match: re.Match) -> str:
        nonlocal count
        edited = edit_prototype(match.group(0), finding["subject"], changes)
        if edited is None or edited == match.group(0):
            return match.group(0)
        count += 1
        return edited

    result = pattern.sub(replace, text)
    return result if count else None


def correct(text: str, finding: dict) -> str | None:
    """Apply one finding's proposal to a unit's text (or to a full-source variant of it)."""
    return reprototype(text, finding) if finding.get("check") == "prototype" else retype(text, finding)


def pointer_integer(one: tuple, other: tuple) -> bool:
    return {one, other} in ({("ptr",), ("i", 4, True)}, {("ptr",), ("i", 4, False)})


def prototype_changes(unit: Unit, local: tuple, definition: tuple) -> dict | None:
    """The edits that make a unit's prototype agree with the callee's definition.

    Scalar classes, the parameter count, variadic-ness and a `void`/value
    return follow the definition. A position where one side is a pointer and
    the other a 32-bit integer keeps the unit's spelling: neither declaration
    proves which the callee takes. Returns None when nothing changes or a
    type cannot be spelled in the unit (a struct passed by value).
    """
    local, definition = dc.strip(local), dc.strip(definition)
    if definition[2] is None or local[2] is None:
        return None

    def visible(text: str) -> bool:
        return all(word in dc.BASE_TYPEDEFS or word in dc.KEYWORDS or word in unit.ctx.typedefs
                   or word in unit.structs for word in re.findall(r"[A-Za-z_]\w*", text))

    def spell(target: tuple) -> str | None:
        wanted = scalar_class(target)
        if wanted[0] in ("i", "f"):
            return class_text(wanted)
        if wanted[0] == "void":
            return "void"
        if wanted[0] == "ptr":
            text = dc.render(target)
            return text if "(" not in text and "[" not in text and visible(text) else "void *"
        return None

    changes: dict = {"return": None, "parameters": [], "count": len(definition[2]), "variadic": definition[3]}
    declared, actual = scalar_class(local[1]), scalar_class(definition[1])
    if declared != actual and not pointer_integer(declared, actual):
        changes["return"] = spell(definition[1])
        if changes["return"] is None:
            return None
    for index, target in enumerate(definition[2]):
        if index < len(local[2]):
            declared, actual = scalar_class(local[2][index]), scalar_class(target)
            if declared == actual or pointer_integer(declared, actual):
                continue
        spelling = spell(target)
        if spelling is None:
            return None
        changes["parameters"].append([index, spelling])
    if (changes["return"] is None and not changes["parameters"] and len(local[2]) == len(definition[2])
            and local[3] == definition[3]):
        return None
    return changes


def proposed_prototype(name: str, local: tuple, changes: dict) -> str | None:
    """The corrected prototype as the unit would declare it, without parameter names."""
    local = dc.strip(local)
    result = dc.render(local[1])
    listing = ", ".join([dc.render(p) for p in local[2]] + (["..."] if local[3] else [])) or "void"
    return edit_prototype(f"{result}{'' if result.endswith('*') else ' '}{name}({listing});", name, changes)


def write_variants(report: dict, texts: dict[str, str], directory: Path, classes: set[str]) -> list[dict]:
    """One corrected copy of the unit per editable finding, plus `all.c` with every one applied."""
    written: list[dict] = []
    for entry in report["units"]:
        path = entry["unit"]
        base = texts[path]
        combined = base
        folder = directory / Path(path).stem
        for finding in entry["findings"]:
            if finding["class"] not in classes or finding["file"] != path or "pinned" in finding:
                continue
            single = correct(base, finding)
            if single is None or single == base:
                continue
            folder.mkdir(parents=True, exist_ok=True)
            (folder / f"{finding['id']}.c").write_text(single)
            written.append({"id": finding["id"], "unit": path, "variant": str(folder / f"{finding['id']}.c"),
                            "subject": finding["subject"], "proposed": finding["proposed"]})
            merged = correct(combined, finding)
            if merged is not None:
                combined = merged
        if combined != base:
            (folder / "all.c").write_text(combined)
    return written


# ---------------------------------------------------------------- output
def finding_lines(finding: dict) -> list[str]:
    head = f"- `{finding['id']}` **{finding['subject']}** ({finding['class']}) {finding['file']}:{finding['line']}"
    lines = [head]
    if finding["check"] in ("field", "global"):
        proposed = f" -> `{finding['proposed']}`" if finding.get("proposed") else ""
        offset = f" at 0x{finding['offset']:X}" if "offset" in finding else ""
        lines.append(f"  - declared `{finding['declared']}`{offset}{proposed}: {finding['reason']}")
        lines.append(f"  - loads {finding['loads']}; {'; '.join(finding['sites'])}")
        if finding.get("in_unmatched"):
            lines.append(f"  - read in unmatched: {', '.join(finding['in_unmatched'])}")
    elif finding["check"] == "prototype":
        lines.append(f"  - declared `{finding['declared']}`")
        if "definition" in finding:
            lines.append(f"  - definition `{finding['definition']}` at {finding['definition_site']}")
        lines.append(f"  - {finding['reason']}")
        if finding.get("proposed"):
            lines.append(f"  - proposed `{finding['proposed']}`")
        for variant in finding.get("variants", [])[:4]:
            lines.append(f"  - other: `{variant['type']}` in {variant['units']} unit(s), e.g. {variant['example']}")
    else:
        lines.append(f"  - declared `{finding['declared']}`; ROM loads at the symbol: {finding['loads'] or 'none'}")
        for variant in finding["variants"]:
            support = {True: "ROM loads agree", False: "ROM loads disagree", None: "no load evidence"}[variant["rom_supports"]]
            where = f", defined {variant['definition']}" if variant["definition"] else ""
            mark = " (this unit)" if variant["own"] else ""
            lines.append(f"  - `{variant['type']}`{mark}: {variant['units']} file(s), e.g. {variant['example']}{where}; {support}")
    if "pinned" in finding:
        lines.append(f"  - pinned: {finding['pinned']}")
    return lines


SECTIONS = (
    ("field", "Struct members against the ROM's loads"),
    ("global", "Globals against the ROM's loads"),
    ("prototype", "Prototypes against the callee's definition"),
    ("extern", "Externs declared differently elsewhere"),
)
QUIET_CLASSES = {"pointer-integer", "unprototyped", "undefined-callee", "word-signedness", "indexed-only",
                 "mixed-agree", "placeholder"}


def render_markdown(report: dict, verbose: bool = False) -> str:
    summary = report["summary"]
    out = ["# Type audit", "",
           f"{summary['units_audited']} unit(s) with {summary['unmatched_functions']} unmatched function(s); "
           f"{summary['reference_functions']} reference functions read; "
           f"{summary['attributed_member_loads']} loads attributed to {summary['struct_members_with_attributed_loads']} "
           f"struct members; {summary['global_addresses_with_loads']} global addresses with loads.", "",
           "| finding | count |", "| --- | --- |"]
    out += [f"| {name} | {count} ({summary['distinct_subjects'].get(name, count)} distinct) |"
            for name, count in summary["findings"].items()]
    if summary.get("pinned"):
        out += ["", f"Pinned by matched bytes (`{PINNED_FILE}`), not counted above: "
                + ", ".join(f"{count} {name}" for name, count in summary["pinned"].items()) + "."]
    if summary.get("stale_pins"):
        out += ["", "Stale pinned rows (no finding left to cover; remove them): "
                + ", ".join(f"{pin['subject']} in {pin['unit']}" for pin in summary["stale_pins"]) + "."]
    out += ["", "Not attributed: " + (", ".join(f"{count} loads with a {reason}" for reason, count
                                                 in summary["unattributed_loads"].items()) or "nothing counted")
            + ". Locals, variable-index pointer arithmetic, pointers to scalars and structs declared under "
              "different names in two units are never attributed.", ""]
    for entry in report["units"]:
        shown = [f for f in entry["findings"]
                 if verbose or (f["class"] not in QUIET_CLASSES and "pinned" not in f)]
        if not shown:
            continue
        out += [f"## {entry['unit']}", "", f"Unmatched: {', '.join(entry['unmatched']) or 'none'}", ""]
        for check, title in SECTIONS:
            group = [f for f in shown if f["check"] == check]
            if not group:
                continue
            out += [f"### {title}", ""]
            for finding in group:
                out += finding_lines(finding)
            out.append("")
        quiet = Counter("pinned" if "pinned" in f else f["class"] for f in entry["findings"]
                        if f["class"] in QUIET_CLASSES or "pinned" in f)
        if quiet and not verbose:
            out += ["Also (JSON, or `--verbose`): " + ", ".join(f"{count} {name}" for name, count in sorted(quiet.items())), ""]
    if report["shared_headers"]:
        out += ["## Shared headers", ""]
        for finding in report["shared_headers"]:
            if verbose or (finding["class"] not in QUIET_CLASSES and "pinned" not in finding):
                out += finding_lines(finding)
        out.append("")
    return "\n".join(out)


# ---------------------------------------------------------------- loading
def load_project(root: Path) -> tuple[Project, dict[str, str]]:
    inventory = json.loads((root / "progress/functions.json").read_text())["functions"]
    owners: dict[str, tuple[str, str]] = {}
    names: dict[str, str] = {}
    sources: set[str] = set()
    for entry in inventory:
        us = entry.get("regions", {}).get("us")
        if not us:
            continue
        owners[us["symbol"]] = (entry["source"], us.get("state"))
        if entry["symbol"] != us["symbol"]:
            names[us["symbol"]] = entry["symbol"]
        sources.add(entry["source"])
    headers = {p.relative_to(root).as_posix(): p.read_text(errors="ignore")
               for p in sorted((root / HEADER_DIR).glob("*.h"))}
    texts = dict(headers)
    units: dict[str, Unit] = {}
    for path in sorted(sources):
        file = root / path
        if not file.exists():
            continue
        texts[path] = file.read_text(errors="ignore")
        units[path] = build_unit(path, texts[path], headers)
    functions: dict[str, AsmFunction] = {}
    for pattern in REFERENCE_GLOBS:
        for file in sorted(root.glob(pattern)):
            for function in parse_assembly(file.read_text(errors="ignore")):
                if function.instructions:
                    functions.setdefault(function.name, function)
    symbols = symbol_addresses([(root / name).read_text(errors="ignore")
                                for name in SYMBOL_FILES if (root / name).exists()])
    return Project(units, functions, owners, symbols, names), texts


def git_revision(root: Path) -> str:
    try:
        return subprocess.run(["git", "rev-parse", "--short", "HEAD"], cwd=root, capture_output=True,
                              text=True, check=True).stdout.strip()
    except (OSError, subprocess.CalledProcessError):
        return "unknown"


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("paths", nargs="*", help="source units to audit (default: every unit with unmatched functions)")
    parser.add_argument("--all", action="store_true", help="audit every unit, matched or not")
    parser.add_argument("--out", default="build/reports", help="report directory (default: build/reports)")
    parser.add_argument("--json", action="store_true", help="print the JSON report instead of the summary")
    parser.add_argument("--verbose", action="store_true",
                        help="list the low-signal classes too (pointer-integer, unprototyped, undefined-callee, ...)")
    parser.add_argument("--write-variants", metavar="DIR",
                        help="write corrected unit copies for editable field/global findings under DIR")
    parser.add_argument("--variant-classes", default="disagree,unconfirmed,arity,parameter,return",
                        help="comma-separated finding classes --write-variants applies "
                             "(default: disagree,unconfirmed,arity,parameter,return)")
    arguments = parser.parse_args()

    project, texts = load_project(ROOT)
    if not project.functions:
        parser.error("no reference assembly found; run ./conker game-asm (US ROM required)")
    if arguments.paths:
        targets = [Path(p).as_posix() for p in arguments.paths]
        missing = [p for p in targets if p not in project.units]
        if missing:
            parser.error(f"not a source unit in progress/functions.json: {', '.join(missing)}")
    elif arguments.all:
        targets = sorted(project.units)
    else:
        targets = sorted(path for path in project.units if project.unmatched(path))
    try:
        pins = load_pins(ROOT / PINNED_FILE)
    except (ValueError, json.JSONDecodeError) as error:
        parser.error(f"{PINNED_FILE}: {error}")
    report = analyze(project, targets, texts, pins)
    report["revision"] = git_revision(ROOT)
    out = ROOT / arguments.out
    out.mkdir(parents=True, exist_ok=True)
    (out / "type-audit.json").write_text(json.dumps(report, indent=1) + "\n")
    (out / "type-audit.md").write_text(render_markdown(report, arguments.verbose) + "\n")
    if arguments.write_variants:
        written = write_variants(report, texts, ROOT / arguments.write_variants,
                                 set(arguments.variant_classes.split(",")))
        (ROOT / arguments.write_variants).mkdir(parents=True, exist_ok=True)
        (ROOT / arguments.write_variants / "variants.json").write_text(json.dumps(written, indent=1) + "\n")
        print(f"variants: {len(written)} written under {arguments.write_variants}")
    if arguments.json:
        print(json.dumps(report, indent=1))
    else:
        summary = report["summary"]
        print(f"type-audit: {summary['units_audited']} units, {summary['unmatched_functions']} unmatched functions")
        for name, count in summary["findings"].items():
            print(f"  {name}: {count} ({summary['distinct_subjects'].get(name, count)} distinct)")
        for name, count in summary["pinned"].items():
            print(f"  pinned {name}: {count}")
        for pin in summary["stale_pins"]:
            print(f"  stale pinned row: {pin['subject']} in {pin['unit']} (declared `{pin['declared']}`)")
        print(f"report: {arguments.out}/type-audit.md, {arguments.out}/type-audit.json")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
