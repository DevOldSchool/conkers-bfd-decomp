"""Turns fixed-offset accesses into member accesses, for `r4_convert`.

Given the structure each pointer variable designates, `Conversion` rewrites a
function's text: declarations take the new type, `*(s16 *)(arg0 + 0x2A)` becomes
`arg0->unk_2A`, `arg0 + 0x40` becomes the address of a member, and casts that
only bridged the old byte pointer go. Everything else keeps its spelling.

The rewriter works on clang's tree and edits byte ranges of the source. Whatever
it cannot express as a member raises `Refused`, and the whole function is left as
it was: pointer arithmetic whose scale the new type would change, an offset
without a member of the right width, a comment or a macro inside the expression.
"""
from __future__ import annotations

from collections import Counter
from collections.abc import Iterator
from dataclasses import dataclass, field
import re
from typing import NamedTuple

from r4_facts import (FUNCTION, VALUE_CASTS, Member, TypeTable, Unit, body_of, called_function, constant, is_expression,
                      key_function, local_key, normalize, spell)

BYTE_TYPES = ("u8", "s8", "void")
FLOATS = ("f32", "f64")
NUMBER_SIZES = {"s8": 1, "u8": 1, "s16": 2, "u16": 2, "s32": 4, "u32": 4, "f32": 4, "ptr": 4,
                "f64": 8, "s64": 8, "u64": 8}
CAST_RE = re.compile(rb"\((?:struct )?[A-Za-z]\w* \*+\)(?=[\w(&*])")
CAST_CONTEXT_RE = re.compile(rb"[^\n;]{0,45}\((?:struct )?[A-Za-z]\w* \*+\)[\w(&*][^\n;]{0,30}")
BYTE_CAST = r"\((?:u8|s8|void) \*\)"
# After one of these characters a parenthesis around a primary expression says nothing.
BEFORE_PRIMARY = b" (!-~\n,[*&)"

Edit = tuple[int, int, str]


class Refused(Exception):
    """The function cannot be rewritten as it stands."""


class Text(NamedTuple):
    """An expression's new spelling."""
    text: str
    type: str
    changed: bool = False
    primary: bool = False  # needs no parentheses in front of `->`


class Target(NamedTuple):
    """An address as `offset` bytes into the record that `base` designates."""
    arrow: bool  # `base` is a pointer, not the record itself
    base: dict
    record: str | None
    offset: int


class Sum(NamedTuple):
    """An address with one variable index: `target + offset + index * scale`."""
    target: Target
    offset: int
    indexes: list[tuple[dict, int]]


@dataclass
class Result:
    """What happened to one function."""
    edits: list[Edit] = field(default_factory=list)
    refused: str | None = None
    accesses: int = 0  # accesses and addresses that became members
    notes: list[str] = field(default_factory=list)  # members of another type than the old cast
    passed: list[tuple[str | None, int]] = field(default_factory=list)  # (callee, argument) that lost the new type
    needed: list[tuple[str, str]] = field(default_factory=list)  # (variable, record) whose own type would save a cast
    integer_casts: int = 0


def apply_edits(source: bytes, edits: list[Edit]) -> bytes:
    pieces, position = [], 0
    for begin, end, text in sorted(set(edits)):
        if begin < position:
            raise Refused("overlapping edits")
        pieces += [source[position:begin], text.encode()]
        position = end
    return b"".join(pieces) + source[position:]


def type_spelling(types: TypeTable, label: str) -> str:
    """How C names a shared structure: by its typedef, else by its tag."""
    if label in types.typedefs or label in types.records:
        return label
    return f"union {label}" if f"union {label}" in types.records else f"struct {label}"


def parameter_types(text: str) -> list[str]:
    """Parameter types of a function pointer's spelling."""
    begin = text.rfind("(")
    inside = text[begin + 1:-1] if begin >= 0 and text.endswith(")") else ""
    return [part.strip() for part in inside.split(",")] if inside else []


class FunctionRewriter:
    """Rewrites one function; see `Conversion` for the unit."""

    def __init__(self, conversion: Conversion, node: dict, assigned: dict[str, str], whole: bool):
        self.unit, self.types = conversion.unit, conversion.unit.types
        self.source = self.unit.source
        self.conversion, self.node = conversion, node
        self.assigned, self.whole = assigned, whole
        self.result = Result()
        self.keys = {parameter["id"]: f"P|{node['name']}|{index}"
                     for index, parameter in enumerate(parameters_of(node))}
        self._rendered: dict[int, Text] = {}
        self._objects: dict[int, Target | None] = {}
        self._pointers: dict[int, Target | None] = {}
        self._lost_type = False  # set when a cast hides a structure again

    def run(self) -> Result:
        try:
            self.statement(body_of(self.node))
            self.result.edits += self.conversion.parameter_edits(self.node, self.assigned)
            return self.result
        except Refused as reason:
            return Result(refused=str(reason))

    # ---- source text
    def span(self, node: dict) -> tuple[int, int, bool]:
        if node.get("range") is None:
            raise Refused("an expression without a source position")
        return node["range"]

    def raw(self, node: dict) -> str:
        begin, end, _ = self.span(node)
        return self.source[begin:end].decode()

    def require_plain_text(self, node: dict) -> None:
        """Rewriting must not lose a comment or reach into a macro."""
        if re.search(r"/\*|//|\n\s*#", self.raw(node)):
            raise Refused("a comment inside a rewritten expression")
        if self.span(node)[2]:
            raise Refused("an access inside a macro")

    def splice(self, node: dict, children: list[dict], texts: list[Text] | None = None) -> str:
        """The node's own text around its rewritten children."""
        begin, end, _ = self.span(node)
        parts = []
        for index, child in enumerate(children):
            if "range" not in child:
                continue
            text = texts[index] if texts else self.render(child)
            if not text.changed:
                continue
            child_begin, child_end, macro = self.span(child)
            if macro:
                raise Refused("a rewritten expression inside a macro")
            parts.append((child_begin, child_end, text.text))
        pieces = []
        for child_begin, child_end, text in sorted(parts):
            if child_begin < begin:
                raise Refused("overlapping edits")
            pieces += [self.source[begin:child_begin].decode(), text]
            begin = child_end
        return "".join(pieces) + self.source[begin:end].decode()

    # ---- types
    def key(self, node: dict) -> str | None:
        return self.keys.get(node["referencedDecl"]["id"])

    def assigned_type(self, node: dict) -> str | None:
        """New structure of a variable reference."""
        return self.assigned.get(self.key(node) or "")

    def same(self, a: str, b: str) -> bool:
        return self.types.canonical(a) == self.types.canonical(b)

    def compatible(self, a: str, b: str) -> bool:
        """Whether a value of one type passes as the other without a cast."""
        (kind_a, target_a, _), (kind_b, target_b, _) = self.types.resolve(spell(a)), self.types.resolve(spell(b))
        if kind_a != "pointer" and kind_b != "pointer":
            return True
        if kind_a != "pointer" or kind_b != "pointer":
            return kind_a == "array" or kind_b == "array" and self.same(target_a, target_b)
        a, b = spell(a), spell(b)
        return "void *" in (a, b) and a.count("*") < 2 and b.count("*") < 2 or self.same(a, b)

    @staticmethod
    def decay(text: str) -> str:
        text = spell(text)
        return text.split("[")[0].strip() + " *" if text.endswith("]") and text.count("[") == 1 else text

    # ---- members
    def member(self, record: str, offset: int, text: str) -> tuple[bool, Member] | None:
        """The member a load or store of type `text` names, and whether its type is the same."""
        scalar, best = self.types.scalar(text), None
        for member in self.types.members(record).get(offset, ()):
            if member.type.endswith("]") or member.padding:
                continue
            other = self.types.scalar(member.type)
            if self.same(member.type, text):
                rank = 0
            elif scalar == other == "ptr":
                rank = 1
            elif self.same_width(scalar, other):
                rank = 3 if "ptr" in (scalar, other) else 2
            else:
                continue
            if best is None or (rank, member.depth) < best[0]:
                best = (rank, member.depth), member
        return best and (best[0][0] == 0, best[1])

    @staticmethod
    def same_width(a: str, b: str) -> bool:
        """Two integers or pointers of one size; a float member never stands for an integer."""
        size = NUMBER_SIZES.get(a)
        return size is not None and size == NUMBER_SIZES.get(b) and a not in FLOATS and b not in FLOATS

    # ---- addresses
    @staticmethod
    def peel(node: dict) -> dict:
        while (node["kind"] in ("ParenExpr", "ConstantExpr")
               or node["kind"] == "ImplicitCastExpr" and node["castKind"] in (*VALUE_CASTS, "LValueToRValue")):
            node = node["inner"][0]
        return node

    def pointed_record(self, node: dict) -> str | None:
        """Record a peeled pointer expression designates once the variables have their new types."""
        kind = node["kind"]
        if kind == "DeclRefExpr":
            assigned = self.assigned_type(node)
            return self.types.record(assigned) if assigned else self.types.pointed_record(node["type"])
        if kind in ("CStyleCastExpr", "CallExpr"):
            return self.types.pointed_record(node["type"])
        if kind in ("MemberExpr", "ArraySubscriptExpr", "UnaryOperator"):
            return self.types.pointed_record(self.render(node).type)
        return None

    def object(self, node: dict) -> Target | None:
        """Where the lvalue `node` lies."""
        if id(node) not in self._objects:
            self._objects[id(node)] = self._object(node)
        return self._objects[id(node)]

    def _object(self, node: dict) -> Target | None:
        kind, inner = node["kind"], node.get("inner", [])
        if kind == "ParenExpr":
            return self.object(inner[0])
        if kind == "DeclRefExpr":
            record = self.types.record(node["type"])
            return Target(False, node, record, 0) if record else None
        if kind == "UnaryOperator" and node["opcode"] == "*":
            return self.pointer(inner[0])
        if kind == "ArraySubscriptExpr":
            index = constant(inner[1])
            target = self.pointer(inner[0]) if index is not None else None
            return target and target._replace(offset=target.offset + index * self.types.size(node["type"]))
        if kind == "MemberExpr":
            member = self.unit.member_decls.get(node.get("referencedMemberDecl"))
            if member is None or member.bitfield:
                return None
            target = self.pointer(inner[0]) if node.get("isArrow") else self.object(inner[0])
            return target and target._replace(offset=target.offset + member.offset)
        return None

    def pointer(self, node: dict) -> Target | None:
        """Where the pointer `node` points."""
        if id(node) not in self._pointers:
            self._pointers[id(node)] = self._pointer(node)
        return self._pointers[id(node)]

    def _pointer(self, node: dict) -> Target | None:
        kind, inner = node["kind"], node.get("inner", [])
        if kind in ("ParenExpr", "ConstantExpr"):
            return self.pointer(inner[0])
        if kind == "ImplicitCastExpr":
            if node["castKind"] == "ArrayToPointerDecay":
                return self.object(inner[0])
            if node["castKind"] == "LValueToRValue":
                return self.whole_record(self.peel(inner[0]))
            return self.pointer(inner[0]) if node["castKind"] in VALUE_CASTS else None
        if kind == "CStyleCastExpr":
            if not self.types.is_pointer(node["type"]) and self.types.size(node["type"]) != 4:
                return None
            return self.pointer(inner[-1]) or self.whole_record(node)
        if kind == "UnaryOperator" and node["opcode"] == "&":
            return self.object(inner[0])
        if kind == "BinaryOperator" and node["opcode"] in ("+", "-"):
            amount, scale = constant(inner[1]), self.scale(node["type"])
            target = self.pointer(inner[0]) if amount is not None and scale else None
            sign = 1 if node["opcode"] == "+" else -1
            return target and target._replace(offset=target.offset + sign * amount * scale)
        return self.whole_record(node) if kind == "CallExpr" else None

    def whole_record(self, node: dict) -> Target | None:
        record = self.pointed_record(node)
        if record is None or self.defined_later(record, node):
            return None
        return Target(True, node, record, 0)

    def defined_later(self, record: str, node: dict) -> bool:
        begin = self.unit.record_begins.get(self.types.records[record])
        return begin is not None and begin > self.span(node)[0]

    def scale(self, text: str) -> int:
        """Bytes that adding 1 to a value of this type advances; 0 when unknown."""
        kind, target, _ = self.types.resolve(text)
        if kind == "pointer":
            return 1 if target == FUNCTION else self.types.size(target)
        return 1 if kind == "scalar" and target not in ("float", "double") else 0

    def is_member_already(self, node: dict) -> bool:
        """A member access through its own structure, whose base keeps its type."""
        while node["kind"] in ("MemberExpr", "ArraySubscriptExpr", "ParenExpr", "ImplicitCastExpr"):
            inner = node["inner"][0]
            if node["kind"] == "MemberExpr" and node.get("isArrow"):
                base = self.peel(inner)
                record = None if base["kind"] == "CStyleCastExpr" else self.pointed_record(base)
                return record is not None and record == self.types.pointed_record(inner["type"])
            if (node["kind"] == "ArraySubscriptExpr" and inner["kind"] == "ImplicitCastExpr"
                    and inner["castKind"] != "ArrayToPointerDecay"):
                base = self.peel(inner)
                return base["kind"] == "DeclRefExpr" and not self.assigned_type(base)
            node = inner
        return node["kind"] == "DeclRefExpr"

    def is_address_already(self, node: dict) -> bool:
        while node["kind"] in ("CStyleCastExpr", "ImplicitCastExpr", "ParenExpr"):
            node = node["inner"][-1]
        return (node["kind"] == "UnaryOperator" and node["opcode"] == "&"
                and self.is_member_already(node["inner"][0]))

    def may_rewrite(self, target: Target) -> bool:
        """Outside the functions being cleaned only uses of a retyped variable change."""
        return self.whole or target.base["kind"] == "DeclRefExpr" and bool(self.assigned_type(target.base))

    def access(self, target: Target) -> str:
        """`base->` or `base.`"""
        base = self.render(target.base)
        text = base.text
        if target.arrow and target.base["kind"] in ("CStyleCastExpr", "UnaryOperator") and not base.primary:
            text = f"({text})"
        return text + ("->" if target.arrow else ".")

    # ---- variable indexes
    def sum(self, node: dict) -> Sum | None:
        """Flatten a pointer sum that has variable terms."""
        while (node["kind"] in ("ParenExpr", "ConstantExpr")
               or node["kind"] == "ImplicitCastExpr" and node["castKind"] in VALUE_CASTS[:-1]
               or node["kind"] == "CStyleCastExpr" and self.keeps_pointer(node) and not self.pointer(node)):
            node = node["inner"][-1]
        target = self.pointer(node)
        if target and target.record:
            return Sum(target, 0, [])
        if (node["kind"] != "BinaryOperator" or node["opcode"] != "+"
                or not self.types.is_pointer(node["type"])):
            return None
        scale = self.scale(node["type"])
        base, index = node["inner"]
        if not self.types.is_pointer(base["type"]):
            base, index = index, base
        inner = self.sum(base)
        if not inner or not scale:
            return None
        amount = constant(index)
        if amount is not None:
            return inner._replace(offset=inner.offset + amount * scale)
        index, amount = split_constant(index)
        return inner._replace(offset=inner.offset + amount * scale, indexes=inner.indexes + [(index, scale)])

    def keeps_pointer(self, node: dict) -> bool:
        return (self.types.is_pointer(node["type"]) or self.types.size(node["type"]) == 4
                and self.types.is_pointer(node["inner"][-1]["type"]))

    def element_index(self, index: dict, scale: int, size: int) -> str | None:
        """Text of the element number `index * scale / size`."""
        index = strip_parentheses(index)
        if scale == size:
            return self.render(index).text
        if index["kind"] == "BinaryOperator" and index["opcode"] in ("*", "<<"):
            factor = constant(index["inner"][1])
            if factor is not None:
                factor = factor if index["opcode"] == "*" else 1 << factor
                if factor * scale == size:
                    return self.render(strip_parentheses(index["inner"][0])).text
        return None

    def elements(self, total: Sum) -> Iterator[tuple[str, str]]:
        """(element type, text) of every array member a variable index can walk."""
        if len(total.indexes) != 1:
            return
        index, scale = total.indexes[0]
        target = total.target
        for member in self.types.members(target.record).get(target.offset + total.offset, ()):
            if not member.type.endswith("]") or member.padding:
                continue
            element = self.types.resolve(member.type).target
            size = self.types.size(element)
            text = self.element_index(index, scale, size) if size else None
            if text is not None:
                yield element, f"{self.access(target)}{member.text}[{text}]"

    def record_element(self, total: Sum) -> tuple[str, str] | None:
        """(record, `base[index]`) when the index walks whole records."""
        target = total.target
        if not target.arrow or target.offset + total.offset != 0 or len(total.indexes) != 1:
            return None
        text = self.element_index(*total.indexes[0], self.types.size(target.record))
        if text is None:
            return None
        return target.record, f"{self.access(target)[:-2]}[{text}]"

    def indexed_access(self, node: dict) -> Text | None:
        """`*(T *)(base + offset + i * size)` as `base->member[i]`."""
        inner, text = node["inner"], node["type"]
        total = self.sum(inner[0])
        if node["kind"] == "ArraySubscriptExpr":
            if not total or total.indexes:
                return None
            index, amount = split_constant(inner[1])
            scale = self.types.size(text)
            total = Sum(total.target, total.offset + amount * scale, [(index, scale)])
        if not total or not total.indexes or not self.may_rewrite(total.target):
            return None
        where = place(total.target.record, total.target.offset + total.offset)
        for element, spelling in self.elements(total):
            if self.same(element, text) or self.same_width(self.types.scalar(element), self.types.scalar(text)):
                self.require_plain_text(node)
                if not self.same(element, text):
                    self.note(where + "[]", text, element)
                self.result.accesses += 1
                return Text(spelling, element, True, True)
            record = self.types.record(element)
            found = self.member(record, 0, text) if record else None
            if found and found[0]:
                self.require_plain_text(node)
                self.result.accesses += 1
                return Text(f"{spelling}.{found[1].text}", found[1].type, True, True)
        whole = self.record_element(total)
        if whole and self.same(whole[0], text):
            return Text(whole[1], whole[0], True, True) if self.render(total.target.base).changed else None
        raise Refused(f"no array at {where} for {text}")

    def indexed_address(self, node: dict) -> Text | None:
        total = self.sum(node)
        if not total or not total.indexes or not self.may_rewrite(total.target):
            return None
        pointee = self.types.resolve(node["type"]).target
        if pointee != FUNCTION:
            for element, spelling in self.elements(total):
                first = element.split("[")[0].strip()
                if element.endswith("]") and self.same(first, pointee):
                    self.require_plain_text(node)
                    return Text(spelling, first + " *", True, True)
                if self.same(element, pointee):
                    self.require_plain_text(node)
                    return Text("&" + spelling, element + " *", True)
            whole = self.record_element(total)
            if whole and self.same(whole[0], pointee):
                changed = self.render(total.target.base).changed
                return Text("&" + whole[1], whole[0] + " *", True) if changed else None
        where = place(total.target.record, total.target.offset + total.offset)
        raise Refused(f"no array at {where} for the address {spell(node['type'])}")

    # ---- expressions
    def note(self, where: str, old: str, new: str) -> None:
        self.result.notes.append(f"{where}: was {spell(old)}, the member is {spell(new)}")

    def render(self, node: dict) -> Text:
        if id(node) not in self._rendered:
            self._rendered[id(node)] = self._render(node)
        return self._rendered[id(node)]

    def _render(self, node: dict) -> Text:
        kind = node["kind"]
        children = [child for child in node.get("inner", []) if child.get("kind")]
        if kind in ("ImplicitCastExpr", "ConstantExpr"):
            return self.implicit(node, children[0])
        if kind == "ParenExpr":
            return self.parentheses(node, children)
        if kind == "DeclRefExpr":
            return self.variable(node)
        found = self.as_member(node) or self.as_member_address(node)
        if found:
            return found
        if kind == "CStyleCastExpr":
            return self.cast(node, children)
        if kind in ("BinaryOperator", "CompoundAssignOperator"):
            return self.assignment(node, children) if node["opcode"] == "=" else self.binary(node, children)
        if kind == "UnaryOperator":
            return self.unary(node, children)
        if kind == "ConditionalOperator":
            return self.conditional(node, children)
        if kind == "CallExpr":
            return self.call(node, children)
        text = node.get("type", "")
        if kind == "ArraySubscriptExpr":
            base, index = (self.render(child) for child in children)
            if base.changed and "[" not in base.type and not self.same(base.type, children[0]["type"]):
                raise Refused("an index into a retyped pointer")
            return Text(self.splice(node, children, [base, index]), text, base.changed or index.changed, True)
        if kind == "MemberExpr":
            base = self.render(children[0])
            return Text(self.splice(node, children, [base]), text, base.changed, True)
        texts = [self.render(child) if "range" in child else Text("", "") for child in children]
        return Text(self.splice(node, children, texts), text, any(part.changed for part in texts),
                    kind.endswith("Literal"))

    def implicit(self, node: dict, child: dict) -> Text:
        inner, cast = self.render(child), node.get("castKind")
        if cast == "FunctionToPointerDecay" or cast == "ArrayToPointerDecay" and not inner.changed:
            return inner._replace(type=node["type"])
        if cast in ("LValueToRValue", "NoOp", "BitCast", "ArrayToPointerDecay") or inner.changed:
            return inner
        return inner._replace(type=node["type"])

    def parentheses(self, node: dict, children: list[dict]) -> Text:
        inner = self.render(children[0])
        if not inner.changed:
            return Text(self.splice(node, children), inner.type, False, True)
        begin = self.span(node)[0]
        if inner.primary and begin and self.source[begin - 1:begin] in BEFORE_PRIMARY:
            return inner
        return Text(f"({inner.text})", inner.type, True, True)

    def variable(self, node: dict) -> Text:
        assigned = self.assigned_type(node)
        if not assigned:
            return Text(self.raw(node), node["type"], False, True)
        if self.span(node)[2]:
            raise Refused("a retyped variable used in a macro")
        text = f"{assigned} *"
        return Text(self.raw(node), text, spell(node["type"]) != spell(text), True)

    def as_member(self, node: dict) -> Text | None:
        """A load or store as a member access."""
        kind, text = node["kind"], node["type"] if "type" in node else ""
        if not (kind in ("ArraySubscriptExpr", "MemberExpr") or kind == "UnaryOperator" and node["opcode"] == "*"):
            return None
        if self.is_member_already(node):
            return None
        target = self.object(node)
        if target is None:
            return self.indexed_access(node) if kind != "MemberExpr" else None
        if not target.record or not self.may_rewrite(target):
            return None
        where = place(target.record, target.offset)
        found = self.member(target.record, target.offset, text)
        if found:
            _, member = found
            self.require_plain_text(node)
            self.result.accesses += 1
            if self.types.scalar(member.type) != self.types.scalar(text):
                self.note(where, text, member.type)
            return Text(self.access(target) + member.text, member.type, True, True)
        whole = self.same(text, target.record)
        base = self.render(target.base)
        if target.offset == 0 and whole and kind != "MemberExpr" and base.changed:
            if target.arrow:
                return Text(f"*{base.text}", text, True)
            return Text(self.access(target)[:-1], text, True, True)
        if target.offset > 0 or target.arrow and kind != "MemberExpr" and not whole:
            raise Refused(f"no member at {where} for {spell(text)}")
        return None

    def as_member_address(self, node: dict) -> Text | None:
        """`base + offset` as the address of a member."""
        kind = node["kind"]
        if not (kind in ("CStyleCastExpr", "BinaryOperator") or kind == "UnaryOperator" and node["opcode"] == "&"):
            return None
        if not self.types.is_pointer(node["type"]) or self.is_address_already(node):
            return None
        target = self.pointer(node)
        if target is None:
            return self.indexed_address(node)
        if not target.record or target.offset == 0 or not self.may_rewrite(target):
            return None
        pointee = self.types.resolve(node["type"]).target
        want = self.types.canonical(pointee) if pointee != FUNCTION else None
        where = place(target.record, target.offset)
        best = None
        for member in self.types.members(target.record).get(target.offset, ()):
            rank = self.address_rank(member, pointee, want)
            if rank is not None and (best is None or (rank, member.depth) < best[0]):
                best = (rank, member.depth), member
        if best is None:
            raise Refused(f"no member at {where} for the address {spell(node['type'])}")
        (rank, _), member = best
        array = member.type.endswith("]")
        element = member.type.split("[")[0].strip()
        if rank == 5 and not self.types.record(member.type):
            raise Refused(f"the scalar {where} is passed as bytes")
        self.require_plain_text(node)
        self.result.accesses += 1
        text = ("" if array else "&") + self.access(target) + member.text
        if rank < 2:
            return Text(text, element + " *", True, array)
        if want == "void":
            return Text(text, element + " *", True, array)
        return Text(f"({spell(node['type'])}){text}", node["type"], True)

    def address_rank(self, member: Member, pointee: str, want: str | None) -> float | None:
        """How well a member's address serves as a pointer to `pointee`; lower is better."""
        array = member.type.endswith("]")
        if member.padding or array and member.type.count("[") > 1:
            return None
        element = member.type.split("[")[0].strip()
        if self.types.canonical(element) == want:
            rank = 0 if array else 1
        elif want in BYTE_TYPES:
            rank = 4 if array else 5
        elif self.types.scalar(element) in ("s8", "u8") and self.types.scalar(pointee) in ("s8", "u8"):
            rank = 3
        else:
            return None
        return rank + 0.5 if not array and member.path[-1].endswith("]") else rank

    def cast(self, node: dict, children: list[dict]) -> Text:
        inner, text = self.render(children[-1]), node["type"]
        if not inner.changed:
            return Text(self.splice(node, children), text)
        if self.same(inner.type, text):
            return inner
        operand = inner.text
        if self.types.resolve(text).kind == "scalar":  # (s32)(u8 *)p: the inner cast says nothing
            operand = re.sub(rf"^{BYTE_CAST}(?=[A-Za-z_&][\w>.\[\]-]*$)", "", operand)
        if (not re.match(r"[\w&(*]", operand)
                or re.search(r"[^>]\s[-+*/%|^<>=?]+\s", operand) and not operand.startswith("(")):
            operand = f"({operand})"
        return Text(f"({self.cast_text(node)}){operand}", text, True)

    def cast_text(self, node: dict) -> str:
        """The type as the source spells it."""
        text, depth = self.raw(node), 0
        for index, character in enumerate(text):
            depth += (character == "(") - (character == ")")
            if depth == 0:
                return text[1:index].strip()
        raise Refused("an unbalanced cast")

    def assignment(self, node: dict, children: list[dict]) -> Text:
        left, right = (self.render(child) for child in children)
        changed = left.changed or right.changed
        if changed:
            right = self.convert(left.type, right, children[1])
        return Text(self.splice(node, children, [left, right]), left.type, changed)

    def binary(self, node: dict, children: list[dict]) -> Text:
        operator, texts = node["opcode"], [self.render(child) for child in children]
        for index, (text, child) in enumerate(zip(texts, children)):
            if not text.changed:
                continue
            if not self.types.is_pointer(text.type):
                if self.types.is_pointer(child["type"]):
                    raise Refused("an integer member used as a pointer")
                continue
            if self.same(text.type, child["type"]):
                continue
            if operator in ("+", "-", "+=", "-="):
                raise Refused("pointer arithmetic on a retyped pointer")
            if operator in ("==", "!=", "<", ">", "<=", ">="):
                other = 1 - index
                if constant(children[other]) != 0 and not self.compatible(text.type, texts[other].type):
                    raise Refused("a comparison of different pointers")
            elif operator not in ("&&", "||", ","):
                raise Refused(f"operator {operator} on a retyped pointer")
        return Text(self.splice(node, children, texts), texts[1].type if operator == "," else node["type"],
                    any(text.changed for text in texts))

    def unary(self, node: dict, children: list[dict]) -> Text:
        operand, operator = self.render(children[0]), node["opcode"]
        if operand.changed:
            if operator == "&":
                pointee = operand.type.split("[")[0].strip()
                return Text("&" + operand.text, pointee + " *", True)
            if operator == "*":
                raise Refused("a dereference of a retyped pointer")
            if (operator in ("++", "--") and self.types.is_pointer(operand.type)
                    and not self.same(operand.type, node["type"])):
                raise Refused("pointer arithmetic on a retyped pointer")
        return Text(self.splice(node, children, [operand]), node["type"], operand.changed)

    def conditional(self, node: dict, children: list[dict]) -> Text:
        texts = [self.render(child) for child in children]
        text = node["type"]
        if (texts[1].changed or texts[2].changed) and self.types.is_pointer(text):
            null = [constant(child) == 0 for child in children]
            if not null[1] and not null[2] and not self.compatible(texts[1].type, texts[2].type):
                raise Refused("a conditional of different pointers")
            text = texts[2].type if null[1] else texts[1].type
        return Text(self.splice(node, children, texts), text, any(part.changed for part in texts))

    def call(self, node: dict, children: list[dict]) -> Text:
        name, texts = called_function(node), [self.render(child) for child in children]
        declared = (self.conversion.parameters.get(name, ()) if name
                    else parameter_types(normalize(children[0]["type"])))
        for index, parameter in enumerate(declared[:len(children) - 1]):
            argument = texts[index + 1]
            assigned = self.assigned.get(f"P|{name}|{index}") if name else None
            changed = assigned is not None and self.conversion.follows(name, parameter)
            wanted = f"{assigned} *" if changed else parameter
            if not argument.changed and wanted == parameter:
                continue
            self._lost_type = False
            texts[index + 1] = self.convert(wanted, argument, children[index + 1])
            if self._lost_type:
                self.result.passed.append((name, index))
        return Text(self.splice(node, children, texts), node["type"], any(text.changed for text in texts), True)

    # ---- conversions
    def convert(self, wanted: str, value: Text, node: dict) -> Text:
        """Give `value`, spelled by `node`, the type `wanted`: drop a cast, or add one."""
        if constant(node) is not None:
            return value
        if spell(wanted) == "void *":
            plain = re.match(r"\((?:u8|s8) \*\)(&?[A-Za-z_][\w>.\[\]-]*)$", value.text)
            if plain:
                return Text(plain[1], wanted, True)
        operand = self.cast_operand(node)
        inner = self.render(operand) if operand is not None else None
        current = self.decay(value.type)
        if self.compatible(wanted, current):
            if inner is not None:
                bare = self.decay(inner.type)
                if (self.types.is_pointer(wanted) and self.same(bare, wanted)
                        or spell(bare) == "void *" and self.types.pointed_record(wanted)):
                    return inner._replace(changed=True)
            return value
        if inner is not None:
            if self.compatible(wanted, self.decay(inner.type)):
                return inner._replace(changed=True)
            value = inner
        return self.add_cast(wanted, value, operand if operand is not None else node, current)

    def add_cast(self, wanted: str, value: Text, node: dict, current: str) -> Text:
        while node["kind"] == "ImplicitCastExpr":
            node = node["inner"][0]
        text = value.text
        if (node["kind"] in ("BinaryOperator", "ConditionalOperator", "CompoundAssignOperator")
                and not value.primary and not text.startswith("&")):
            text = f"({text})"
        record, held = self.types.pointed_record(wanted), self.types.pointed_record(value.type)
        if held and not record and self.types.is_pointer(wanted):
            self._lost_type = True
        if record and held:
            for member in self.types.members(held).get(0, ()):  # the wanted record heads the one it is in
                if self.types.record(member.type) == record and re.match(r"[\w>.\[\]-]+$", text):
                    return Text(f"&{text}->{member.text}", wanted, True)
        through = re.match(r"\*\((?:u8|s8|void) \*\*\)", text)
        if through and record:
            return Text(f"*({spell(wanted)}*){text[through.end():]}", wanted, True)
        if not self.types.is_pointer(wanted) and self.types.is_pointer(current):
            self.result.integer_casts += 1
        origin = self.peel(node)
        while origin["kind"] == "CStyleCastExpr":
            origin = self.peel(origin["inner"][-1])
        if origin["kind"] == "DeclRefExpr" and record and self.key(origin):
            self.result.needed.append((self.key(origin), record))
        return Text(f"({spell(wanted)}){text}", wanted, True)

    def cast_operand(self, node: dict) -> dict | None:
        """What a chain of casts that keep a pointer's 32 bits starts from."""
        while node["kind"] in ("ImplicitCastExpr", "ParenExpr"):
            node = node["inner"][0]
        if node["kind"] != "CStyleCastExpr" or not self.keeps_word(node):
            return None
        last = node
        while (node["kind"] in ("ImplicitCastExpr", "ParenExpr")
               or node["kind"] == "CStyleCastExpr" and self.keeps_word(node)):
            last, node = node, node["inner"][-1]
        return last["inner"][-1] if last["kind"] == "CStyleCastExpr" else last

    def keeps_word(self, node: dict) -> bool:
        return (self.types.is_pointer(node["type"]) or self.types.canonical(node["type"]) in ("s32", "u32")
                and self.types.is_pointer(node["inner"][-1]["type"]))

    # ---- statements
    def replace(self, node: dict, text: str) -> None:
        begin, end, _ = self.span(node)
        self.result.edits.append((begin, end, text))

    def statement(self, node: dict) -> None:
        kind = node.get("kind")
        if kind is None or "range" not in node:
            return
        if kind == "DeclStmt":
            self.declaration(node)
        elif kind == "ReturnStmt":
            for value in node.get("inner", []):
                text = self.render(value)
                if text.changed:
                    returned = self.node["type"].split("(")[0].strip()
                    self.replace(value, self.convert(returned, text, value).text)
        elif is_expression(node):
            text = self.render(node)
            if text.changed:
                self.replace(node, text.text)
        else:
            for child in node.get("inner", []):
                self.statement(child)

    def declaration(self, node: dict) -> None:
        variables = [child for child in node["inner"] if child["kind"] == "VarDecl"]
        new_type: dict[str, str] = {}
        initial: dict[str, Text] = {}
        for variable in variables:
            key = self.keys[variable["id"]] = local_key(self.unit.path, self.node["name"], variable)
            assigned = self.assigned.get(key)
            if assigned and spell(variable["type"]) != spell(f"{assigned} *"):
                new_type[variable["id"]] = assigned
            if variable.get("init"):
                value = variable["inner"][-1]
                text = self.render(value)
                if value["kind"] != "InitListExpr" and (assigned or text.changed):
                    text = self.convert(f"{assigned} *" if assigned else variable["type"], text, value)
                initial[variable["id"]] = text
        if any("]" in variable["type"] for variable in variables if variable["id"] in new_type):
            raise Refused("a retyped array")
        shared = len(variables) > 1 and len({self.span(variable)[0] for variable in variables}) == 1
        if new_type and any(self.span(variable)[2] for variable in variables):
            raise Refused("a declaration inside a macro")
        if new_type and shared:
            self.split_declaration(node, variables, new_type, initial)
            return
        for variable in variables:
            value = initial.get(variable["id"])
            if variable["id"] in new_type:
                storage = re.match(r"(?:static |register )*", self.raw(variable))[0]
                text = f"{storage}{new_type[variable['id']]} *{variable['name']}"
                self.replace(variable, text + (f" = {value.text}" if value else ""))
            elif value and value.changed:
                self.replace(variable["inner"][-1], value.text)

    def split_declaration(self, node: dict, variables: list[dict], new_type: dict[str, str],
                          initial: dict[str, Text]) -> None:
        """One declarator per line, in the same order: they no longer share a type."""
        self.require_plain_text(node)
        begin = self.span(node)[0]
        base = re.match(r"(?:register |static |const )*(?:struct |unsigned |signed )*\w+", self.raw(node))[0]
        indent = re.search(rb"[ \t]*$", self.source[:begin])[0].decode()
        position, lines = begin + len(base), []
        for variable in variables:
            end = self.span(variable)[1]
            declarator = self.source[position:end].decode().lstrip(" ,\t\n").rstrip()
            position = end
            value = initial.get(variable["id"])
            if variable["id"] in new_type:
                declarator = f"{new_type[variable['id']]} *{variable['name']}"
            else:
                declarator = f"{base} {declarator[:declarator.index('=')].rstrip() if value else declarator}"
            lines.append(declarator + (f" = {value.text};" if value else ";"))
        self.replace(node, f"\n{indent}".join(lines))


def place(record: str, offset: int) -> str:
    """`Name+0x1C`, for messages."""
    return f"{record.removeprefix('struct ')}{'-' if offset < 0 else '+'}0x{abs(offset):X}"


def parameters_of(node: dict) -> list[dict]:
    return [child for child in node.get("inner", []) if child["kind"] == "ParmVarDecl"]


def strip_parentheses(node: dict) -> dict:
    while node["kind"] == "ParenExpr":
        node = node["inner"][0]
    return node


def split_constant(index: dict) -> tuple[dict, int]:
    """`i + 4` -> (i, 4)."""
    inner = index
    while inner["kind"] == "ParenExpr" or inner["kind"] == "ImplicitCastExpr" and inner["castKind"] == "NoOp":
        inner = inner["inner"][0]
    if inner["kind"] == "BinaryOperator" and inner["opcode"] == "+":
        amount = constant(inner["inner"][1])
        if amount is not None:
            return inner["inner"][0], amount
    return inner, 0


class Conversion:
    """One parsed unit, converted repeatedly with different assignments."""

    def __init__(self, unit: Unit):
        self.unit = unit
        self.defined = {node["name"] for node in unit.functions}
        self.parameters: dict[str, tuple[str, ...]] = {}
        self.declared_here: set[str] = set()  # functions this unit declares itself
        for prototype, _ in unit.declarations:
            self.parameters[prototype.name] = prototype.parameters
            if prototype.in_unit:
                self.declared_here.add(prototype.name)

    def follows(self, name: str, parameter: str) -> bool:
        """Whether a visible prototype takes the definition's new type.

        A unit's own `void *` prototype of a function defined elsewhere stays: it
        accepts any object.
        """
        return spell(parameter) != "void *" or name in self.defined or name not in self.declared_here

    def sees(self, label: str) -> bool:
        """Whether the unit includes the header that defines a structure."""
        kind, record, _ = self.unit.types.resolve(type_spelling(self.unit.types, label))
        return kind == "record" and self.unit.types.layout(record) is not None

    def spelled(self, assignment: dict[str, str]) -> dict[str, str]:
        """The assignment with each structure as this unit names it, without those it does not see."""
        return {key: type_spelling(self.unit.types, label) for key, label in assignment.items() if self.sees(label)}

    def run(self, assignment: dict[str, str], whole: set[str], refuse_casts: bool = False) -> dict[str, Result]:
        """Results by function; the key "" holds the edits outside functions.

        `whole` names the functions whose every access is rewritten; elsewhere only
        the uses of retyped variables and of retyped callees change.
        """
        assigned = self.spelled(assignment)
        unseen = {key_function(key): label for key, label in assignment.items() if key not in assigned}
        results = {}
        for node in self.unit.functions:
            name = node["name"]
            if name in unseen:
                results[name] = Result(refused=f"its unit does not include the header that defines {unseen[name]}")
                continue
            result = FunctionRewriter(self, node, assigned, name in whole).run()
            if result.edits and refuse_casts:
                reason = self.added_cast(node, result, name in whole)
                if reason:
                    result = Result(refused=reason)
            if result.edits or result.refused:
                results[name] = result
        outside = [edit for prototype, node in self.unit.declarations
                   if prototype.in_unit and not body_of(node)
                   for edit in self.parameter_edits(node, assigned, optional=True)]
        outside += self.table_edits(assigned)
        if outside:
            results[""] = Result(edits=outside)
        return results

    def added_cast(self, node: dict, result: Result, whole: bool) -> str | None:
        """Why a function that would end with more casts than it has now is left alone."""
        if result.integer_casts and not whole:
            return "it would add an integer cast"
        begin, end, _ = node["range"]
        old = self.unit.source[begin:end]
        new = apply_edits(old, [(a - begin, b - begin, text) for a, b, text in result.edits])
        if len(CAST_RE.findall(new)) <= len(CAST_RE.findall(old)):
            return None
        added = Counter(CAST_CONTEXT_RE.findall(new)) - Counter(CAST_CONTEXT_RE.findall(old))
        where = " ".join(next(iter(added), b"").decode(errors="replace").split())
        return f"it would add a cast: {where}"

    def parameter_edits(self, node: dict, assigned: dict[str, str], optional: bool = False) -> list[Edit]:
        edits = []
        for index, parameter in enumerate(parameters_of(node)):
            new = assigned.get(f"P|{node['name']}|{index}")
            if not new or spell(parameter["type"]) == spell(f"{new} *"):
                continue
            if body_of(node) is None and not self.follows(node["name"], parameter["type"]):
                continue
            span = parameter.get("range")
            if span is None or span[2] or "]" in parameter["type"]:
                if optional:
                    continue
                raise Refused("a parameter declaration that cannot be retyped")
            edits.append((span[0], span[1], f"{new} *{parameter.get('name', '')}".rstrip()))
        return edits

    # ---- callback tables
    def table_edits(self, assigned: dict[str, str]) -> list[Edit]:
        """Casts for retyped functions in file-scope tables of callbacks."""
        retyped = {key.split("|")[1] for key in assigned if key.startswith("P|")}
        edits: list[Edit] = []

        def walk(text: str, node: dict) -> None:
            if node["kind"] == "InitListExpr":
                array = re.search(r"\(\*((?:\[\d*\])+)\)", text)  # void (*[4])(s32)
                kind, target, _ = self.unit.types.resolve(text)
                children = node.get("inner", [])
                if array:
                    for child in children:
                        walk(text.replace(array[0], "(*)", 1), child)
                elif kind == "array":
                    for child in children:
                        walk(target, child)
                elif kind == "record":
                    fields = self.unit.types.layout(target).fields
                    if len(fields) == len(children):
                        for item, child in zip(fields, children):
                            if item.record is None:
                                walk(item.type, child)
                return
            while node["kind"] in ("ImplicitCastExpr", "ParenExpr"):
                node = node["inner"][0]
            if node["kind"] != "DeclRefExpr" or not node.get("range") or node["range"][2]:
                return
            name = node["referencedDecl"]["name"]
            if name in retyped and self.table_differs(text, name, assigned):
                begin = node["range"][0]
                edits.append((begin, begin, f"({spell(text)})"))

        for table in self.unit.tables:
            if table["inner"][-1]["kind"] == "InitListExpr":
                walk(table["type"], table["inner"][-1])
        return edits

    def table_differs(self, text: str, name: str, assigned: dict[str, str]) -> bool:
        while "(*" not in text and text in self.unit.types.typedefs:
            text = self.unit.types.typedefs[text]
        expected = parameter_types(normalize(text)) if "(*" in text else []
        return any(new and not self.unit.types.canonical(parameter) == self.unit.types.canonical(f"{new} *")
                   for index, parameter in enumerate(expected)
                   if (new := assigned.get(f"P|{name}|{index}")))

    # ---- text
    def edits(self, results: dict[str, Result]) -> list[Edit]:
        edits = [edit for result in results.values() for edit in result.edits]
        return edits + unused_structures(self.unit.source, edits)

    def text(self, results: dict[str, Result]) -> bytes:
        return apply_edits(self.unit.source, self.edits(results))


STRUCTURE_RE = re.compile(
    rb"(?:^/\*(?:[^*]|\*(?!/))*\*/\n|(?:^//[^\n]*\n)+)?"
    rb"^typedef (?:struct|union)(?: (\w+))? \{\n(?:[^{}]|\{[^{}]*\})*\n\} (\w+);[^\n]*\n\n?", re.MULTILINE)


def unused_structures(source: bytes, edits: list[Edit]) -> list[Edit]:
    """Deletions of private structures whose last user the edits converted."""
    if not edits:
        return []
    removed: list[Edit] = []
    remaining = [match for match in STRUCTURE_RE.finditer(source)
                 if not any(begin < match.end() and end > match.start() for begin, end, _ in edits)]

    def uses(text: bytes, name: bytes) -> int:
        return len(re.findall(rb"\b" + name + rb"\b", text))

    while True:
        text = apply_edits(source, edits + removed)
        for match in remaining:
            names = {name for name in match.groups() if name}
            if (all(uses(text, name) == uses(match[0], name) for name in names)
                    and any(uses(source, name) > uses(match[0], name) for name in names)):
                removed.append((match.start(), match.end(), ""))
                remaining.remove(match)
                break
        else:
            return removed


COMMENT_RE = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"', re.DOTALL)
NAME_RE = re.compile(r"[A-Za-z_]\w{2,}|\+ ?0x[0-9A-F]+")


def stale_comments(before: str, after: str) -> list[tuple[int, list[str], str]]:
    """(line, names, text) of comments that use a name or offset the code no longer has."""
    gone = set(NAME_RE.findall(COMMENT_RE.sub(" ", before))) - set(NAME_RE.findall(COMMENT_RE.sub(" ", after)))
    found = []
    for match in COMMENT_RE.finditer(after):
        if match[0].startswith('"'):
            continue
        first = after.count("\n", 0, match.start()) + 1
        for number, line in enumerate(match[0].split("\n"), first):
            names = sorted(set(NAME_RE.findall(line)) & gone)
            if names:
                found.append((number, names, line.strip()))
    return found
