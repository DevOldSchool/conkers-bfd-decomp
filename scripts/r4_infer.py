"""Which shared structure arrives in each pointer of the program, for `r4_convert`.

A label is the structure a pointer node (see `r4_facts`) designates. Declared
types and casts give the first labels. They then spread along every
assignment, argument, return, comparison and callback table of all units at
once, and through the pointer members of labelled structures. A label is
accepted only when every access through the pointer hits a member of the same
width. A node that two different labels reach gets none: a type is never
chosen by vote. Only a variable's own declaration outranks what reaches it.
Structures private to a unit and generic ones (`Vec3f`) are not labels: they do
not say which shared structure the object is.
"""
from __future__ import annotations

from collections import Counter, defaultdict
from pathlib import Path
import re
import struct

import create_bootstrap_symbols
from r4_facts import Access, TypeTable, UnitFacts, Variable, key_function, spell

# Vectors and list links sit inside many objects: a pointer to one says nothing
# about the object, so these types never spread.
GENERIC_TYPES = frozenset({"Vec3f", "Vec3i", "EffectLink"})

# Shared types the reviewed batches left out: other objects fit them as well.
# `--include-type` uses one of them after all.
HELD_TYPES = frozenset({"struct17", "struct37", "struct197", "struct225", "struct226", "struct255",
                        "BotTable", "SpatialNode", "SpawnRecord"})

ROUNDS = 9  # labels further than this from a declared type are not trusted

# ---------------------------------------------------------------- effects
# The effect frameworks have no shared structures: those wait for a maintainers'
# ruling. Their callbacks get a label of their own, so that no other shared type
# spreads into an effect object. The rows of the class table name the callbacks;
# classes run by one unit share their object, hence one label.
EFFECT = "effect "
EFFECT_TABLE = 0x8008B4A8
EFFECT_CLASSES, EFFECT_STRIDE = 0x68, 0x34
EFFECT_OBJECT_CALLBACKS = {0: 0, 1: 0, 2: 1, 3: 0, 7: 0, 10: 0, 11: 0}  # word of a row -> index of the object argument
EFFECT_EVENT_CALLBACK = 7  # its argument 1 is the event message
EFFECT_GROUPS = {
    "1A7490": (0x08, 0x09, 0x0C, 0x59),
    "1A20A0": (0x0A, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x44, 0x45),
    "19F150": (0x0F, 0x43),
    "19A8B0": (0x11, 0x12, 0x66, 0x67),
    "15F680": (0x19, 0x48),
    "169510": (0x1C, 0x49, 0x56),
    "quad": (0x1B, 0x4A),
    "174BF0": (0x22, 0x4D),
    "1765E0": (0x23, 0x5F),
    "15D730": (0x2B, 0x47, 0x52),
    "183640": (0x2C, 0x53),
    "1D9F10": (0x2F, 0x30, 0x4E),
    "1844C0": (0x36, 0x4C, 0x5B),
    "185560": (0x37, 0x55),
    "168A90": (0x38, 0x54),
    "1FFF60": (0x3D, 0x3E),
    "182140": (0x57, 0x5D),
}
# The framework's own classes use callbacks that serve every class.
EFFECT_GENERIC_CLASSES = frozenset({0x00, 0x01, 0x03, 0x05, 0x10, 0x42})

# Tables whose callbacks do not all take the same arguments: rows of structures,
# or one array that several dispatchers share.
MIXED_TABLES = frozenset({"D_80082BFC", "D_80086730", "D_80088C90", "D_8008B4D4", "D_8008C9C8", "D_16005958"})
FUNCTION_ADDRESS_RE = re.compile(r"func_([0-9A-F]{8})$")
DATA_ADDRESS_RE = re.compile(r"D_([0-9A-F]{8})$")
MAX_CALLBACK_ARGUMENTS = 6


class CallbackTables:
    """Function pointers in the ROM's game data, by the symbol they follow."""

    def __init__(self, data: bytes, base: int, functions: dict[int, str], symbols: dict[int, str]):
        self.data, self.base, self.functions = data, base, functions
        self.tables: dict[str, set[str]] = defaultdict(set)
        name = None
        for offset in range(0, len(data) - 3, 4):
            name = symbols.get(base + offset, name)
            function = self.function(base + offset)
            if name and function:
                self.tables[name].add(function)

    def function(self, address: int) -> str | None:
        offset = address - self.base
        if not 0 <= offset <= len(self.data) - 4:
            return None
        return self.functions.get(struct.unpack_from(">I", self.data, offset)[0])

    def effect_labels(self) -> dict[str, set[str]]:
        """Argument nodes of the effect class callbacks -> their effect labels."""
        group_of = {number: group for group, numbers in EFFECT_GROUPS.items() for number in numbers}
        labels: dict[str, set[str]] = defaultdict(set)
        generic: set[str] = set()
        for number in range(EFFECT_CLASSES):
            for word, argument in EFFECT_OBJECT_CALLBACKS.items():
                function = self.function(EFFECT_TABLE + number * EFFECT_STRIDE + word * 4)
                if function is None:
                    continue
                key = f"P|{function}|{argument}"
                if number in EFFECT_GENERIC_CLASSES:
                    generic.add(key)
                else:
                    labels[key].add(EFFECT + group_of.get(number, f"class {number:02X}"))
                if word == EFFECT_EVENT_CALLBACK:
                    labels[f"P|{function}|1"].add(EFFECT + "event")
        for key in generic & set(labels):
            labels[key].add(EFFECT + "framework")
        return labels


def load_callback_tables(root: Path, facts: list[UnitFacts]) -> CallbackTables:
    """Raises OSError, ValueError or ImportError when the US ROM or its reference assembly is missing."""
    import rom_span

    reference = root / "reference/game/us/asm"
    if not reference.is_dir():
        raise ValueError("no reference assembly; run ./conker game-asm")
    data, base, _ = rom_span.game_data(root)
    # Every symbol bounds the table before it, so take them from the assembly as well.
    # The assembly also names elements of a table; a size declared in C covers those.
    symbols = {address: name for name, address in create_bootstrap_symbols.collect_symbols(reference).items()}
    symbols = {address: name for address, name in symbols.items() if name == f"D_{address:08X}"}
    sizes: dict[int, int] = {}
    for unit in facts:
        for name, text in unit.globals.items():
            if match := DATA_ADDRESS_RE.match(name):
                address = int(match[1], 16)
                sizes[address] = max(sizes.get(address, 0), unit.types.size(text))
    end = 0
    for address in sorted(set(symbols) | set(sizes)):
        if address in sizes:
            symbols[address] = f"D_{address:08X}"
            end = max(end, address + sizes[address])
        elif address < end:
            del symbols[address]
    functions = {int(match[1], 16): name for unit in facts for name in (*unit.functions, *unit.mentions)
                 if (match := FUNCTION_ADDRESS_RE.match(name))}
    return CallbackTables(data, base, functions, symbols)


# ---------------------------------------------------------------- program
def shared_type_names(root: Path) -> set[str]:
    """Structures the project's headers define."""
    names: set[str] = set()
    for path in sorted((root / "include").glob("*.h")):
        names |= structure_names(path.read_text(errors="replace"))
    return names


def structure_names(text: str) -> set[str]:
    """Structures a header's text defines, by tag and by typedef."""
    return set(re.findall(r"\}\s*(\w+)\s*;", text)) | set(re.findall(r"(?:struct|union)\s+(\w+)\s*\{", text))


def fits(types: TypeTable, record: str, accesses: list[Access]) -> Access | None:
    """The first access that no member of the same width explains."""
    members, size = types.members(record), types.layout(record).size
    for access in accesses:
        if access.offset is None:
            continue
        if access.scalar.startswith("record "):
            if access.offset + access.size > size:
                return access
            continue
        found = [(types.scalar(member.type), types.size(member.type))
                 for member in members.get(access.offset, ())]
        if not any(scalar == access.scalar or width == access.size and is_number(scalar) and is_number(access.scalar)
                   for scalar, width in found):
            return access
    return None


def is_number(scalar: str) -> bool:
    return scalar in ("s8", "u8", "s16", "u16", "s32", "u32", "f32", "ptr")


class Program:
    """The facts of every unit, joined by node."""

    def __init__(self, units: list[UnitFacts], shared: set[str], tables: CallbackTables | None = None):
        self.units = {unit.path: unit for unit in units}
        self.shared = shared
        self.unit_of: dict[str, str] = {}
        self.variables: dict[str, Variable] = {}
        self.variable_unit: dict[str, str] = {}
        self.neighbours: dict[str, list[str]] = defaultdict(list)
        self.accesses: dict[str, list[Access]] = defaultdict(list)
        self.declared: dict[str, set[str]] = defaultdict(set)  # labels a node's own declarations give
        self.suggested: dict[str, set[str]] = defaultdict(set)  # labels that casts and prototypes give
        self.home: dict[str, tuple[TypeTable, str]] = {}  # label -> where its layout is known
        for unit in units:
            self.add(unit)
        for table, functions in (tables.tables if tables else {}).items():
            if table in MIXED_TABLES:
                continue
            for function in sorted(functions):
                for index in range(MAX_CALLBACK_ARGUMENTS):
                    if f"P|{function}|{index}" in self.variables:
                        self.join(f"P|@{table}|{index}", f"P|{function}|{index}")
        self.effects = tables.effect_labels() if tables else {}

    def add(self, unit: UnitFacts) -> None:
        self.unit_of.update(dict.fromkeys(unit.functions, unit.path))
        for record in unit.types.records:
            if unit.types.layout(record):
                self.home.setdefault(self.label(unit, record), (unit.types, record))
        for key, variable in unit.variables.items():
            self.variables[key], self.variable_unit[key] = variable, unit.path
            self.declare(self.declared, key, self.pointed(unit, variable.type))
        for name, text in unit.globals.items():
            self.declare(self.declared, f"G|{name}", self.pointed(unit, text))
            record = unit.types.record(text.split("[")[0])
            self.declare(self.declared, f"&G|{name}", self.label(unit, record) if record else None)
        for prototype in unit.prototypes:
            for index, text in enumerate(prototype.parameters):
                self.declare(self.suggested, f"P|{prototype.name}|{index}", self.pointed(unit, text))
            self.declare(self.suggested, f"R|{prototype.name}", self.pointed(unit, prototype.type.split("(")[0]))
        for key, text in unit.casts:
            self.declare(self.suggested, key, self.pointed(unit, text))
        for edge in unit.edges:
            self.join(edge.left, edge.right)
        for key, access in unit.accesses:
            self.accesses[key].append(access)

    def join(self, left: str, right: str) -> None:
        self.neighbours[left].append(right)
        self.neighbours[right].append(left)

    @staticmethod
    def declare(labels: dict[str, set[str]], key: str, label: str | None) -> None:
        if label:
            labels[key].add(label)

    def label(self, unit: UnitFacts, record: str) -> str:
        """A shared structure's own name; another one's is qualified by its unit."""
        name = re.sub(r"^(?:struct|union) ", "", record)
        return name if name in self.shared else f"{unit.path}:{name}"

    def pointed(self, unit: UnitFacts, text: str) -> str | None:
        text = spell(text)
        if text.endswith("]") and "*" not in text:
            text = spell(text.split("[")[0] + "*")
        record = unit.types.pointed_record(text)
        return self.label(unit, record) if record else None

    def current(self, key: str) -> str | None:
        """Label of a variable's declared type."""
        return self.pointed(self.units[self.variable_unit[key]], self.variables[key].type)

    def is_number(self, key: str) -> bool:
        """Declared as a number and never used as a pointer."""
        variable = self.variables.get(key)
        return (variable is not None and "*" not in variable.type and "[" not in variable.type
                and all(access.offset is None for access in self.accesses.get(key, ())))

    def pointer_members(self, label: str, offset: int) -> list[str]:
        """Shared structures the pointer member at `offset` of a structure designates."""
        if label not in self.home:
            return []
        types, record = self.home[label]
        found = []
        for member in types.members(record).get(offset, ()):
            target = types.pointed_record(member.type)
            name = re.sub(r"^(?:struct|union) ", "", target) if target else None
            if name in self.shared and name in self.home:
                found.append(name)
        return found


class Labels:
    """The structures inferred for the program's pointers, and why a pointer has none."""

    def __init__(self, program: Program):
        self.program = program
        self.of: dict[str, str] = {}
        self.refused: dict[str, str] = {}  # node -> reason
        self.private: dict[str, str] = {}  # node -> structure that does not spread
        self.fixed: set[str] = set()  # nodes whose label is their own declaration or the ROM's class table
        # Labels that meet only after they have spread refuse the nodes where
        # they meet. What spread from those nodes is then wrong too: start again.
        conflicts: dict[str, str] = {}
        while True:
            self.infer(conflicts)
            found = self.conflicts()
            if not found:
                break
            conflicts.update(found)

    def infer(self, conflicts: dict[str, str]) -> None:
        self.of, self.refused, self.private, self.fixed = {}, dict(conflicts), {}, set()
        self.seed()
        for _ in range(ROUNDS):
            if not self.spread():
                break

    def seed(self) -> None:
        program = self.program
        for key, labels in program.effects.items():
            if len(labels) == 1:
                self.of[key] = next(iter(labels))
                self.fixed.add(key)
            else:
                self.refused[key] = "called for several effect classes"
        for key in sorted(set(program.declared) | set(program.suggested)):
            if key in self.of or key in self.refused:
                continue
            labels = program.declared.get(key) or program.suggested[key]
            shared = {label for label in labels if ":" not in label and label not in GENERIC_TYPES}
            if len(shared) > 1:
                self.refused[key] = reached_by(shared)
            elif labels == shared:
                self.of[key] = next(iter(shared))
                if key in program.declared:
                    self.fixed.add(key)
            else:
                self.private[key] = min(labels - shared)
        for key in program.variables:
            if program.is_number(key):
                self.refused[key] = "a number"
        for key in self.refused:
            self.of.pop(key, None)

    def field_labels(self) -> dict[str, Counter]:
        """Labels for pointers stored in labelled objects: one member holds one type."""
        members: dict[tuple[str, str], list[str]] = defaultdict(list)
        for key in self.nodes():
            if key.startswith("F|"):
                base, offset = key[2:].rsplit("|", 1)
                if base in self.of:
                    members[self.of[base], offset].append(key)
        found: dict[str, Counter] = defaultdict(Counter)
        for (label, offset), keys in members.items():
            labels = Counter(self.of[key] for key in keys if key in self.of)
            labels.update(self.program.pointer_members(label, int(offset)))
            for key in keys:
                if key not in self.of:
                    found[key].update(labels)
        return found

    def nodes(self) -> set[str]:
        return set(self.program.neighbours) | set(self.program.accesses)

    def spread(self) -> bool:
        """One step along every edge; whether anything new was labelled."""
        found: dict[str, str] = {}
        by_field = self.field_labels()
        for key in set(self.program.neighbours) | set(by_field):
            if key in self.of or key in self.refused or key.startswith("&"):
                continue
            labels = {self.of[other] for other in self.program.neighbours.get(key, ())
                      if other in self.of and other not in self.refused}
            labels.update(by_field.get(key, ()))
            if len(labels) > 1:
                self.refused[key] = reached_by(labels)
            elif labels:
                label = labels.pop()
                misfit = self.misfit(key, label)
                if misfit:
                    self.refused[key] = misfit
                else:
                    found[key] = label
        self.of.update(found)
        return bool(found)

    def conflicts(self) -> dict[str, str]:
        """Labelled nodes that another label reaches as well."""
        found = {}
        for key, label in self.of.items():
            if key in self.fixed or key.startswith("&"):
                continue
            labels = {self.of[other] for other in self.program.neighbours.get(key, ()) if other in self.of}
            if labels - {label}:
                found[key] = reached_by(labels | {label})
        return found

    def misfit(self, key: str, label: str) -> str | None:
        if label not in self.program.home:
            return None
        types, record = self.program.home[label]
        access = fits(types, record, self.program.accesses.get(key, []))
        return f"{label} has no {access.type} at 0x{access.offset:X}" if access else None

    def explain(self, key: str) -> str:
        """Why a pointer variable keeps its type."""
        if key in self.refused:
            return self.refused[key]
        label = self.of.get(key) or self.private.get(key)
        if label is None:
            return "no shared structure reaches it"
        if label.startswith(EFFECT):
            return f"an effect object ({label}); shared effect types wait for a ruling"
        if label in GENERIC_TYPES:
            return f"{label} says nothing about the object"
        if ":" in label:
            return f"private structure {label.split(':', 1)[1]}"
        return f"{label} is held back" if label in HELD_TYPES else f"already {label}"


def reached_by(labels: set[str]) -> str:
    return "reached by " + " and ".join(sorted(labels))


def assignable(program: Program, key: str) -> bool:
    """Whether a variable's declaration can become `T *name`."""
    text = spell(program.variables[key].type)
    return not ("[" in text or "(" in text or text.count("*") > 1
                or text in ("f32", "f64", "u8", "s8", "u16", "s16", "char"))


def plan(program: Program, labels: Labels, functions: set[str], usable: set[str]) -> dict[str, str]:
    """Variables of `functions` to retype: node key -> shared structure."""
    chosen = {}
    for key, label in labels.of.items():
        if (key in program.variables and label in usable and key_function(key) in functions
                and program.current(key) is None and assignable(program, key)):
            chosen[key] = label
    return chosen


def usable_types(program: Program, labels: Labels, included: set[str]) -> set[str]:
    """Shared structures a variable may be given."""
    return {label for label in set(labels.of.values()) - (HELD_TYPES - included)
            if ":" not in label and not label.startswith(EFFECT) and label in program.home}
