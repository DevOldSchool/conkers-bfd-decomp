"""Typed facts of a C unit for `r4_convert`, read from clang's syntax tree.

The host's clang parses each unit with the target's sizes and the US build's
macros; nothing is compiled. A `Unit` holds the parsed tree with its type table
and is what `r4_rewrite` edits. `extract` reduces it to the facts that
`r4_infer` joins over the whole program: which pointer flows where, and what is
read or written at which offset of it.

Pointer values are named by node keys:

    P|function|index            a parameter
    L|unit|function|name|pos    a local variable (pos: where it is declared)
    G|name                      a global, `&G|name` its address
    R|function                  a return value
    F|node|offset               the pointer stored at `offset` of the object `node`

A call through a table of callbacks names the callee `@table` or `@table+offset`.
"""
from __future__ import annotations

from collections import defaultdict
from dataclasses import dataclass, field
import functools
import gc
import hashlib
import json
import os
from pathlib import Path
import pickle
import re
import shutil
import subprocess
import sys
from typing import NamedTuple
import zlib

INCLUDE_DIRECTORIES = ("include", "lib/ultralib/include")
FLAGS = (
    "-target", "mips-unknown-elf", "-fsyntax-only", "-std=gnu89", "-nostdinc",
    *(f"-I{directory}" for directory in INCLUDE_DIRECTORIES),
    "-D_LANGUAGE_C", "-D_FINALROM", "-D_MIPS_SZLONG=32", "-DPROFILE_US=1",
    "-w", "-Wno-everything", "-Wno-error=int-conversion",
    "-Wno-error=incompatible-function-pointer-types", "-Wno-error=return-mismatch",
    "-include", "types.h", "-Xclang", "-ast-dump=json",
)
CACHE_VERSION = "1"

# C type -> (size, alignment) under o32, and its project spelling
SCALARS = {
    "char": (1, "s8"), "signed char": (1, "s8"), "unsigned char": (1, "u8"),
    "short": (2, "s16"), "unsigned short": (2, "u16"), "int": (4, "s32"), "unsigned int": (4, "u32"),
    "long": (4, "s32"), "unsigned long": (4, "u32"), "long long": (8, "s64"),
    "unsigned long long": (8, "u64"), "float": (4, "f32"), "double": (8, "f64"),
    "long double": (8, "f64"), "void": (1, "void"), "_Bool": (1, "u8"),
}
FUNCTION = "()"  # the pointee of a function pointer
MAX_ELEMENTS = 2048  # array elements a member table lists
MAX_DEPTH = 6  # nested structures a member table lists

QUALIFIER_RE = re.compile(r"\b(?:const|volatile|register|restrict)\b")
TYPE_NAME_RE = re.compile(r"\b(struct |union )?([A-Za-z_]\w*)")
KEPT_KEYS = ("kind", "id", "name", "opcode", "castKind", "value", "referencedMemberDecl", "isArrow",
             "init", "storageClass", "tagUsed", "completeDefinition", "isBitfield")
VALUE_CASTS = ("BitCast", "NoOp", "IntegralToPointer", "PointerToIntegral", "IntegralCast")


class FactsError(Exception):
    """A unit clang gives no syntax tree for."""


def find_clang() -> str | None:
    return shutil.which(os.environ.get("CONKER_CLANG") or "clang")


def clang_identity(clang: str) -> str:
    """Path and version of a clang: another one may read a unit differently."""
    try:
        version = subprocess.run([clang, "--version"], capture_output=True, text=True).stdout
    except OSError:
        version = ""
    return f"{clang}\n{version}"


# ---------------------------------------------------------------- syntax tree
def trim(node: dict) -> dict:
    """The parts of a clang node the analysis reads: about a tenth of the tree."""
    kept = {key: node[key] for key in KEPT_KEYS if key in node}
    if "type" in node:
        kept["type"] = sys.intern(node["type"]["qualType"])
    if "referencedDecl" in node:
        kept["referencedDecl"] = {key: node["referencedDecl"].get(key) for key in ("id", "kind", "name")}
    for key in ("decl", "ownedTagDecl"):
        if key in node:
            kept[key] = node[key].get("id")
    if "range" in node:
        kept["range"] = source_range(node["range"])
    location = node.get("loc") or {}
    if "includedFrom" in location or "includedFrom" in location.get("expansionLoc", {}):
        kept["header"] = True
    if node.get("inner"):
        kept["inner"] = [trim(child) for child in node["inner"]]
    return kept


def source_range(span: dict) -> tuple[int, int, bool] | None:
    """(begin, end, comes from a macro) as byte offsets of the source."""
    begin, end, macro = span["begin"], span["end"], False
    if "expansionLoc" in begin:
        begin, macro = begin["expansionLoc"], True
    if "expansionLoc" in end:
        end, macro = end["expansionLoc"], True
    if "offset" not in begin or "offset" not in end:
        return None
    return begin["offset"], end["offset"] + end["tokLen"], macro


def parse(clang: str, root: Path, unit: str) -> tuple[list[dict], str]:
    """Top-level declarations of one unit, and the first error clang recovered from.

    IDO accepts a few things clang does not. What clang leaves out of the tree is
    not analysed; the byte gate still judges every change to such a unit.
    """
    result = subprocess.run([clang, *FLAGS, unit], cwd=root, capture_output=True)
    try:
        gc.disable()  # millions of small acyclic objects
        tree = json.loads(result.stdout)
        nodes = [trim(node) for node in tree["inner"]]
    except (json.JSONDecodeError, KeyError) as error:
        raise FactsError(f"{unit}: clang gave no syntax tree: {result.stderr.decode()[:300]}") from error
    finally:
        gc.enable()
    errors = [line for line in result.stderr.decode(errors="replace").splitlines() if " error: " in line]
    return nodes, errors[0].split(" error: ", 1)[1] if errors else ""


class Reader:
    """Parses units of a tree, and keeps their facts on disk.

    An entry is keyed by the unit's text, every header a unit can include, this
    file and the clang that read it. Only the facts are kept, a few kilobytes
    each: a syntax tree is a thousand times larger, so `unit` parses again.
    """

    def __init__(self, directory: Path | None, clang: str, root: Path):
        self.directory, self.clang, self.root = directory, clang, root
        digest = hashlib.sha256(CACHE_VERSION.encode())
        digest.update(Path(__file__).read_bytes())
        digest.update(clang_identity(clang).encode())
        for directory in INCLUDE_DIRECTORIES:
            for path in sorted((root / directory).rglob("*")):
                if path.is_file():
                    digest.update(path.relative_to(root).as_posix().encode() + b"\0" + path.read_bytes())
        self.headers = digest.digest()

    def path(self, unit: str) -> Path:
        digest = hashlib.sha256(self.headers + unit.encode() + (self.root / unit).read_bytes())
        return self.directory / f"{digest.hexdigest()[:32]}.facts"

    def unit(self, unit: str) -> Unit:
        return Unit(self.root, unit, *parse(self.clang, self.root, unit))

    def facts(self, unit: str) -> UnitFacts:
        if self.directory is None:
            return extract(self.unit(unit))
        path = self.path(unit)
        if path.exists():
            return pickle.loads(zlib.decompress(path.read_bytes()))
        facts = extract(self.unit(unit))
        path.parent.mkdir(parents=True, exist_ok=True)
        partial = path.with_suffix(f".{os.getpid()}")
        partial.write_bytes(zlib.compress(pickle.dumps(facts, -1), 9))
        partial.replace(path)
        return facts

    def prune(self, units: list[str]) -> None:
        """Delete the entries of sources that no longer exist."""
        if self.directory is None:
            return
        current = {self.path(unit) for unit in units}
        for path in self.directory.glob("*"):
            if path not in current:
                path.unlink(missing_ok=True)


# ---------------------------------------------------------------- types
@functools.lru_cache(None)
def normalize(text: str) -> str:
    """A type's spelling without qualifiers."""
    return re.sub(r"\s+", " ", QUALIFIER_RE.sub("", text)).strip()


@functools.lru_cache(None)
def spell(text: str) -> str:
    """A type's spelling in the project's style: `T *`, `T **`."""
    text = normalize(text)
    return re.sub(r"\s*\*\s*", "*", text).strip().replace("*", " *", 1) if "*" in text else text


class Resolved(NamedTuple):
    kind: str  # pointer, array, record, function, scalar or unknown
    target: str  # pointee, element, record name or C scalar
    count: int = 0


class Field(NamedTuple):
    offset: int
    name: str | None
    type: str
    size: int
    record: str | None  # id of an unnamed structure or union
    bitfield: bool = False


class Layout(NamedTuple):
    size: int
    align: int
    fields: tuple[Field, ...]


class Member(NamedTuple):
    type: str
    path: tuple[str, ...]
    depth: int

    @property
    def text(self) -> str:
        return ".".join(self.path)

    @property
    def padding(self) -> bool:
        return any(re.match(r"pad|unknown", part) for part in self.path)


@dataclass
class TypeTable:
    """The type names one unit sees."""
    typedefs: dict[str, str] = field(default_factory=dict)
    records: dict[str, str] = field(default_factory=dict)  # spelling -> record id
    layouts: dict[str, Layout] = field(default_factory=dict)  # record id -> layout

    def __post_init__(self):
        self.forget()

    def __getstate__(self):
        return self.typedefs, self.records, self.layouts

    def __setstate__(self, state):
        self.typedefs, self.records, self.layouts = state
        self.forget()

    def forget(self) -> None:
        """Drop what was derived from an incomplete table."""
        self._resolved: dict[str, Resolved] = {}
        self._members: dict[str, dict[int, list[Member]]] = {}

    def resolve(self, text: str) -> Resolved:
        found = self._resolved.get(text)
        if found is None:
            found = self._resolved[text] = self._resolve(normalize(text))
        return found

    def _resolve(self, text: str) -> Resolved:
        if "(*" in text:
            return Resolved("pointer", FUNCTION)
        if text.endswith("]"):
            begin, end = text.index("["), text.index("]")
            count = text[begin + 1:end]
            return Resolved("array", (text[:begin] + text[end + 1:]).strip(), int(count) if count else 0)
        if text.endswith("*"):
            return Resolved("pointer", text[:-1].strip())
        if "(" in text and "unnamed" not in text and "anonymous" not in text:
            return Resolved("function", FUNCTION)
        if text in SCALARS:
            return Resolved("scalar", text)
        if text in self.records:
            return Resolved("record", text)
        if text in self.typedefs:
            return self.resolve(self.typedefs[text])
        if text.startswith("enum"):
            return Resolved("scalar", "int")
        return Resolved("unknown", text)

    def reduced(self, texts: list[str]) -> TypeTable:
        """The part of the table that these types name, directly or through members."""
        part, pending = TypeTable(), list(texts)
        while pending:
            for tag, name in TYPE_NAME_RE.findall(normalize(pending.pop())):
                for spelling in {name, tag + name}:
                    if spelling in self.typedefs and spelling not in part.typedefs:
                        part.typedefs[spelling] = self.typedefs[spelling]
                        pending.append(self.typedefs[spelling])
                    if spelling in self.records and spelling not in part.records:
                        part.records[spelling] = self.records[spelling]
                        layouts = [self.records[spelling]]
                        while layouts:
                            record = layouts.pop()
                            part.layouts[record] = self.layouts[record]
                            for item in self.layouts[record].fields:
                                pending.append(item.type) if item.record is None else layouts.append(item.record)
        return part

    def layout(self, record: str) -> Layout | None:
        return self.layouts.get(self.records.get(record, ""))

    def extent(self, text: str) -> tuple[int, int]:
        """(size, alignment); size 0 when unknown."""
        kind, target, count = self.resolve(text)
        if kind == "pointer":
            return 4, 4
        if kind == "array":
            size, align = self.extent(target)
            return size * count, align
        if kind == "record":
            layout = self.layout(target)
            return (layout.size, layout.align) if layout else (0, 1)
        if kind == "scalar":
            return SCALARS[target][0], SCALARS[target][0]
        return 0, 1

    def size(self, text: str) -> int:
        return self.extent(text)[0]

    def scalar(self, text: str) -> str:
        """`s16`, `ptr`, `record <name>`, or the kind of anything else."""
        kind, target, _ = self.resolve(text)
        if kind == "scalar":
            return SCALARS[target][1]
        if kind == "pointer":
            return "ptr"
        return f"record {target}" if kind == "record" else kind

    def record(self, text: str) -> str | None:
        kind, target, _ = self.resolve(text)
        return target if kind == "record" else None

    def pointed_record(self, text: str) -> str | None:
        """Record a single-level pointer designates."""
        text = spell(text)
        return self.record(text[:-1]) if text.endswith("*") and text.count("*") == 1 else None

    def is_pointer(self, text: str) -> bool:
        return self.resolve(text).kind == "pointer"

    def canonical(self, text: str) -> str:
        """Equal for two spellings of one type."""
        text = spell(text)
        if "(" in text:
            return text
        base, stars = text.replace("*", "").strip(), text.count("*")
        kind, target, _ = self.resolve(base)
        if kind == "record":
            base = f"record {self.records[target]}"
        elif kind == "scalar":
            base = SCALARS[target][1]
        return base + "*" * stars

    def members(self, record: str) -> dict[int, list[Member]]:
        """Offset -> every member, array element and nested member that starts there."""
        if record in self._members:
            return self._members[record]
        table: dict[int, list[Member]] = defaultdict(list)

        def walk(base: int, layout: Layout, path: tuple[str, ...], depth: int) -> None:
            for item in layout.fields:
                if item.bitfield:
                    continue
                inner = path + ((item.name,) if item.name else ())
                if item.record is None:
                    place(base + item.offset, item.type, item.size, inner, depth)
                elif "[" not in item.type:
                    walk(base + item.offset, self.layouts[item.record], inner, depth)

        def place(offset: int, text: str, size: int, path: tuple[str, ...], depth: int) -> None:
            text = normalize(text)
            table[offset].append(Member(text, path, depth))
            if text.endswith("]") and "(*" not in text:
                _, element, count = self.resolve(text)
                if count:
                    step = size // count
                    for i in range(min(count, MAX_ELEMENTS)):
                        place(offset + i * step, element, step, path[:-1] + (f"{path[-1]}[{i}]",), depth)
                return
            nested = self.record(text)
            if nested and depth < MAX_DEPTH and self.layout(nested):
                walk(offset, self.layout(nested), path, depth + 1)

        layout = self.layout(record)
        if layout:
            walk(0, layout, (), 0)
        self._members[record] = dict(table)
        return self._members[record]


# ---------------------------------------------------------------- units
class MemberDecl(NamedTuple):
    offset: int
    type: str
    bitfield: bool


class Prototype(NamedTuple):
    name: str
    type: str
    parameters: tuple[str, ...]
    in_unit: bool  # written in the unit itself, not in a header


class Unit:
    """One parsed unit: its source, tree, types and top-level declarations."""

    def __init__(self, root: Path, path: str, tree: list[dict], error: str = ""):
        self.path, self.error = path, error
        self.source = (root / path).read_bytes()
        self.types = TypeTable()
        self.member_decls: dict[str, MemberDecl] = {}
        self.functions: list[dict] = []  # definitions
        self.declarations: list[tuple[Prototype, dict]] = []
        self.globals: dict[str, str] = {}
        self.tables: list[dict] = []  # initialised file-scope variables
        self.record_begins: dict[str, int] = {}  # record id -> where the unit defines it
        self._records: dict[str, dict] = {}
        for node in tree:
            self.declare(node)
        self.types.forget()

    def declare(self, node: dict) -> None:
        kind = node["kind"]
        if kind == "RecordDecl":
            self.define_record(node)
        elif kind == "TypedefDecl":
            tag = owned_record(node)
            if tag in self.types.layouts and not self._records[tag].get("name"):
                self.types.records[node["name"]] = tag
            else:
                self.types.typedefs[node["name"]] = node["type"]
        elif kind == "FunctionDecl":
            children = node.get("inner", [])
            parameters = tuple(child["type"] for child in children if child["kind"] == "ParmVarDecl")
            in_unit = not node.get("header")
            self.declarations.append((Prototype(node["name"], node["type"], parameters, in_unit), node))
            if in_unit and body_of(node):
                self.functions.append(node)
        elif kind == "VarDecl":
            self.globals[node["name"]] = node["type"]
            if node.get("init") and not node.get("header"):
                self.tables.append(node)

    def define_record(self, node: dict) -> None:
        self._records[node["id"]] = node
        if not node.get("completeDefinition"):
            return
        self.types.layouts[node["id"]] = self.lay_out(node)
        if node.get("range") and not node.get("header"):
            self.record_begins[node["id"]] = node["range"][0]
        if node.get("name"):
            self.types.records[f"{node.get('tagUsed', 'struct')} {node['name']}"] = node["id"]
        self.types.forget()

    def lay_out(self, node: dict) -> Layout:
        union = node.get("tagUsed") == "union"
        position = end = 0  # `position` counts bits
        align = 1
        fields: list[Field] = []
        unnamed: str | None = None
        for child in node.get("inner", []):
            if child["kind"] == "RecordDecl":
                self.define_record(child)
                unnamed = child["id"]
                continue
            if child["kind"] != "FieldDecl":
                continue
            text, record = child["type"], None
            if unnamed and ("unnamed" in text or "anonymous" in text):
                record = unnamed
                size, field_align = self.types.layouts[record][:2]
                for count in re.findall(r"\[(\d+)\]", text[text.rindex(")"):]):
                    size *= int(count)
            else:
                size, field_align = self.types.extent(text)
            bitfield = bool(child.get("isBitfield"))
            if union:
                position = 0
            if bitfield:
                width, unit = constant(child["inner"][0]) or 0, size * 8
                if width == 0 or position % unit + width > unit:
                    position = align_up(position, unit)
                start = position // unit * size
                position += width
            else:
                start = align_up(align_up(position, 8) // 8, field_align)
                position = (start + size) * 8
            self.member_decls[child["id"]] = MemberDecl(start, text, bitfield)
            fields.append(Field(start, child.get("name"), text, size, record, bitfield))
            end = max(end, align_up(position, 8) // 8)
            align = max(align, field_align)
        return Layout(align_up(end, align), align, tuple(fields))


def align_up(value: int, align: int) -> int:
    return (value + align - 1) // align * align


def body_of(node: dict) -> dict | None:
    return next((child for child in node.get("inner", []) if child["kind"] == "CompoundStmt"), None)


def owned_record(node: dict) -> str | None:
    """Id of the record a typedef defines or names."""
    while node.get("inner"):
        node = node["inner"][0]
        if "ownedTagDecl" in node:
            return node["ownedTagDecl"]
        if node["kind"] == "RecordType":
            return node.get("decl")
        if node["kind"] != "ElaboratedType":
            return None
    return None


# ---------------------------------------------------------------- expressions
def strip_casts(node: dict) -> dict:
    while node["kind"] in ("ParenExpr", "ImplicitCastExpr", "CStyleCastExpr", "ConstantExpr") and node.get("inner"):
        node = node["inner"][-1]
    return node


def constant(node: dict) -> int | None:
    """Value of an integer constant expression."""
    node = strip_casts(node)
    if node["kind"] in ("IntegerLiteral", "CharacterLiteral"):
        return int(node["value"])
    if node["kind"] == "UnaryOperator" and node["opcode"] == "-":
        value = constant(node["inner"][0])
        return None if value is None else -value
    if node["kind"] == "BinaryOperator":
        left, right = (constant(child) for child in node["inner"])
        if left is None or right is None:
            return None
        if node["opcode"] == "<<":
            return left << right if 0 <= right < 32 else None
        return {"+": left + right, "-": left - right, "*": left * right}.get(node["opcode"])
    return None


def is_expression(node: dict) -> bool:
    return "Expr" in node["kind"] or node["kind"].endswith(("Operator", "Literal"))


def called_function(node: dict) -> str | None:
    """Name of the function a call names directly."""
    callee = strip_casts(node["inner"][0])
    if callee["kind"] == "DeclRefExpr" and callee["referencedDecl"]["kind"] == "FunctionDecl":
        return callee["referencedDecl"]["name"]
    return None


def local_key(unit: str, function: str, node: dict) -> str:
    return f"L|{unit}|{function}|{node['name']}|{(node.get('range') or (0,))[0]}"


def key_function(key: str) -> str | None:
    """Function that declares a parameter or local."""
    parts = key.split("|")
    return parts[1] if parts[0] == "P" else parts[2] if parts[0] == "L" else None


# ---------------------------------------------------------------- facts
class Access(NamedTuple):
    offset: int | None  # None: behind a variable index
    type: str
    scalar: str
    size: int


GLOBAL_KEY_RE = re.compile(r"G\|\w+")


class Edge(NamedTuple):
    """Two nodes that hold the same pointer."""
    left: str
    right: str


class Variable(NamedTuple):
    function: str
    name: str
    type: str


@dataclass
class UnitFacts:
    path: str
    types: TypeTable
    functions: list[str]
    calls: dict[str, set[str]]  # function -> functions it calls
    variables: dict[str, Variable]
    edges: list[Edge]
    accesses: list[tuple[str, Access]]
    casts: list[tuple[str, str]]  # (node, record pointer it is cast to)
    globals: dict[str, str]
    prototypes: list[Prototype]
    mentions: set[str]  # functions the unit defines, declares itself, calls or takes the address of
    error: str = ""  # what clang could not parse


Place = tuple[str, "int | None"]  # (node, offset into the object it points to)


class FunctionReader:
    """Collects the facts of one function into its unit's."""

    def __init__(self, unit: Unit, node: dict, facts: UnitFacts):
        self.unit, self.types, self.facts = unit, unit.types, facts
        self.name = node["name"]
        self.keys: dict[str, str] = {}
        self.roots: dict[str, tuple[str, int]] = {}  # variable -> table its value was read from
        self.calls = facts.calls.setdefault(self.name, set())
        parameters = [child for child in node["inner"] if child["kind"] == "ParmVarDecl"]
        for index, parameter in enumerate(parameters):
            self.variable(parameter, f"P|{self.name}|{index}")
        self.statement(body_of(node))

    def variable(self, node: dict, key: str) -> None:
        self.keys[node["id"]] = key
        self.facts.variables[key] = Variable(self.name, node.get("name", ""), node["type"])

    def edge(self, left: Place, right: Place | None) -> None:
        if right and left[1] == 0 and right[1] == 0:
            self.facts.edges.append(Edge(left[0], right[0]))

    # ---- statements
    def statement(self, node: dict) -> None:
        kind = node.get("kind")
        if kind is None:
            return
        if kind == "VarDecl":
            self.local(node)
        elif kind == "ReturnStmt":
            if node.get("inner"):
                self.edge((f"R|{self.name}", 0), self.value(node["inner"][0]))
        elif is_expression(node):
            self.value(node)
        else:
            for child in node.get("inner", []):
                self.statement(child)

    def local(self, node: dict) -> None:
        if node.get("storageClass") == "extern":
            return
        key = local_key(self.unit.path, self.name, node)
        self.variable(node, key)
        if not node.get("init"):
            return
        initial = node["inner"][-1]
        if initial["kind"] == "InitListExpr":
            for child in initial.get("inner", []):
                self.statement(child)
            return
        self.edge((key, 0), self.value(initial))
        self.remember_root(key, initial)

    # ---- callback tables
    def remember_root(self, key: str, node: dict) -> None:
        root = self.root(node)
        if root:
            self.roots[key] = root

    def root(self, node: dict) -> tuple[str, int] | None:
        """(global, offset) a function pointer was read from."""
        node = strip_casts(node)
        kind = node["kind"]
        if kind == "UnaryOperator" and node["opcode"] in ("*", "&") or kind == "ArraySubscriptExpr":
            return self.root(node["inner"][0])
        if kind == "BinaryOperator" and node["opcode"] == "+":
            return self.root(node["inner"][0]) or self.root(node["inner"][1])
        if kind == "MemberExpr":
            root = self.root(node["inner"][0])
            member = self.unit.member_decls.get(node.get("referencedMemberDecl"))
            return (root[0], root[1] + member.offset) if root and member else root
        if kind == "DeclRefExpr":
            key = self.key(node)
            if key and key.startswith("G|"):
                return key[2:], 0
            return self.roots.get(key)
        return None

    # ---- expressions
    def key(self, node: dict) -> str | None:
        declared = node["referencedDecl"]
        if declared["id"] in self.keys:
            return self.keys[declared["id"]]
        return None if declared["kind"] == "FunctionDecl" else f"G|{declared['name']}"

    def access(self, node: dict, place: Place) -> None:
        text = node["type"]
        self.facts.accesses.append(
            (place[0], Access(place[1], text, self.types.scalar(text), self.types.size(text))))

    def address(self, node: dict) -> tuple[str, Place] | None:
        """("variable", (key, 0)) for a plain variable, ("object", place) for memory behind a pointer."""
        kind = node["kind"]
        if kind == "ParenExpr":
            return self.address(node["inner"][0])
        if kind == "DeclRefExpr":
            if node["referencedDecl"]["kind"] == "FunctionDecl":
                self.facts.mentions.add(node["referencedDecl"]["name"])
            key = self.key(node)
            return ("variable", (key, 0)) if key else None
        if kind == "UnaryOperator" and node["opcode"] == "*":
            return as_object(self.value(node["inner"][0]))
        if kind == "ArraySubscriptExpr":
            base, index = self.value(node["inner"][0]), constant(node["inner"][1])
            if index is None:
                self.value(node["inner"][1])
                return as_object((base[0], None) if base else None)
            if base is None or base[1] is None:
                return as_object(base)
            return as_object((base[0], base[1] + index * self.types.size(node["type"])))
        if kind == "MemberExpr":
            if node.get("isArrow"):
                base = self.value(node["inner"][0])
            else:
                base = storage(self.address(node["inner"][0]))
            member = self.unit.member_decls.get(node.get("referencedMemberDecl"))
            if base is None or base[1] is None:
                return as_object(base)
            return as_object((base[0], base[1] + member.offset)) if member else None
        self.value(node)
        return None

    def load(self, node: dict) -> Place | None:
        """The pointer an lvalue holds."""
        found = self.address(node)
        if found is None:
            return None
        kind, place = found
        if kind == "variable":
            return place
        self.access(node, place)
        return None if place[1] is None else (f"F|{place[0]}|{place[1]}", 0)

    def value(self, node: dict) -> Place | None:
        """The pointer an expression yields."""
        kind, inner = node["kind"], node.get("inner", [])
        if kind == "ImplicitCastExpr":
            cast = node["castKind"]
            if cast == "LValueToRValue":
                return self.load(inner[0])
            if cast == "ArrayToPointerDecay":
                return storage(self.address(inner[0]))
            place = self.value(inner[0])
            return place if cast in VALUE_CASTS else None
        if kind == "CStyleCastExpr":
            return self.cast(node, self.value(inner[-1]))
        if kind in ("ParenExpr", "ConstantExpr"):
            return self.value(inner[0])
        if kind == "UnaryOperator":
            return self.unary(node)
        if kind in ("BinaryOperator", "CompoundAssignOperator"):
            return self.binary(node)
        if kind == "ConditionalOperator":
            self.value(inner[0])
            left, right = self.value(inner[1]), self.value(inner[2])
            if left:
                self.edge(left, right)
            return left or right
        if kind == "CallExpr":
            return self.call(node)
        if kind in ("DeclRefExpr", "ArraySubscriptExpr", "MemberExpr"):
            if kind == "DeclRefExpr" and node["referencedDecl"]["kind"] == "FunctionDecl":
                self.facts.mentions.add(node["referencedDecl"]["name"])
            found = self.address(node)  # used without conversion: sizeof, a structure copy
            if found and found[0] == "object":
                self.access(node, found[1])
            return None
        for child in inner:
            self.statement(child)
        return None

    def cast(self, node: dict, place: Place | None) -> Place | None:
        kind, target, _ = self.types.resolve(node["type"])
        if kind == "pointer":
            if place and place[1] == 0 and self.types.record(target):
                self.facts.casts.append((place[0], node["type"]))
            return place
        word = kind == "scalar" and self.types.size(node["type"]) == 4 and target != "float"
        return place if word else None

    def unary(self, node: dict) -> Place | None:
        operand, operator = node["inner"][0], node["opcode"]
        if operator == "&":
            return storage(self.address(operand))
        if operator == "*":
            return self.load(node)
        if operator in ("++", "--"):
            found = self.address(operand)
            if found and found[0] == "object":
                self.access(operand, found[1])
            return None
        self.value(operand)
        return None

    def binary(self, node: dict) -> Place | None:
        (left, right), operator = node["inner"], node["opcode"]
        if operator == "=":
            return self.assign(left, right)
        if node["kind"] == "CompoundAssignOperator":
            self.value(right)
            found = self.address(left)
            if found and found[0] == "object":
                self.access(left, found[1])
            return None
        if operator in ("+", "-"):
            return self.offset(node)
        a, b = self.value(left), self.value(right)
        if operator == ",":
            return b
        if operator in ("==", "!=") and a:
            self.edge(a, b)
        return None

    def assign(self, left: dict, right: dict) -> Place | None:
        value, found = self.value(right), self.address(left)
        if found is None:
            return value
        kind, place = found
        if kind == "variable":
            self.edge(place, value)
            self.remember_root(place[0], right)
            return value or place
        self.access(left, place)
        if place[1] is not None:
            self.edge((f"F|{place[0]}|{place[1]}", 0), value)
        return value

    def offset(self, node: dict) -> Place | None:
        """`pointer + constant`, in bytes."""
        left, right = node["inner"]
        kind, target, _ = self.types.resolve(node["type"])
        if node["opcode"] == "+" and constant(right) is None and constant(left) is not None:
            left, right = right, left
        amount, base = constant(right), self.value(left)
        if amount is None:
            other = self.value(right)
            if kind != "pointer":
                return None
            base = base if self.types.is_pointer(left["type"]) else other
            return (base[0], None) if base else None
        if base is None or base[1] is None:
            return base
        if kind == "pointer":
            step = 1 if target == FUNCTION else self.types.size(target)
            if step == 0:
                return base[0], None
            amount *= step
        elif kind != "scalar" or target in ("float", "double"):
            return None
        return base[0], base[1] + (amount if node["opcode"] == "+" else -amount)

    def call(self, node: dict) -> Place | None:
        callee, *arguments = node["inner"]
        name = called_function(node)
        if name:
            self.calls.add(name)
            self.facts.mentions.add(name)
        else:
            self.value(callee)
            root = self.root(callee)
            if root:
                name = f"@{root[0]}" + (f"+{root[1]}" if root[1] else "")
        for index, place in enumerate([self.value(argument) for argument in arguments]):
            if name:
                self.edge((f"P|{name}|{index}", 0), place)
        return (f"R|{name}", 0) if name else None


def as_object(place: Place | None) -> tuple[str, Place] | None:
    return ("object", place) if place else None


def storage(found: tuple[str, Place] | None) -> Place | None:
    """Address of what `FunctionReader.address` found: a variable's own storage is `&key`."""
    if found is None:
        return None
    kind, place = found
    return (f"&{place[0]}", 0) if kind == "variable" else place


def extract(unit: Unit) -> UnitFacts:
    facts = UnitFacts(unit.path, unit.types, [node["name"] for node in unit.functions], {}, {}, [], [], [], {}, [],
                      {prototype.name for prototype, _ in unit.declarations if prototype.in_unit}, unit.error)
    for node in unit.functions:
        FunctionReader(unit, node, facts)
    for table in unit.tables:
        pending = [table]
        while pending:
            node = pending.pop()
            if node.get("kind") == "DeclRefExpr" and node["referencedDecl"]["kind"] == "FunctionDecl":
                facts.mentions.add(node["referencedDecl"]["name"])
            pending.extend(node.get("inner", []))
    # Headers declare thousands of names; keep what the unit uses or defines.
    used = {key.lstrip("&") for edge in facts.edges for key in edge} | {key.lstrip("&") for key, _ in facts.accesses}
    used |= {key.lstrip("&") for key, _ in facts.casts}
    used |= {root for key in used for root in GLOBAL_KEY_RE.findall(key)}
    own = {table["name"] for table in unit.tables}
    facts.globals = {name: text for name, text in unit.globals.items() if name in own or f"G|{name}" in used}
    facts.prototypes = [prototype for prototype, _ in unit.declarations if prototype.name in facts.mentions]
    facts.types = unit.types.reduced(
        [variable.type for variable in facts.variables.values()] + [text for _, text in facts.casts]
        + list(facts.globals.values()) + [prototype.type for prototype in facts.prototypes])
    return facts
