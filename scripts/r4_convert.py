#!/usr/bin/env python3
"""Rewrite rule-R4 fixed-offset accesses in matched C as struct member accesses.

`./conker rules` reports R4 where matched code reaches a member through a byte
pointer and a constant (`*(s32 *)(arg0 + 0x2C)`, `(u8 *)p + 0x58`,
`((u8 *)p)[0x58]`). This tool rewrites those accesses for one source file:

- where the base already has a struct type with a member at that offset, as
  that member (`p->timer`, `&p->pos`, `p->table[2]`);
- otherwise as a member of a generated unit-local struct whose members are
  named `unk_<HEX>` after their offsets (`((Func1512317CArg0 *)arg0)->unk_2C`).

A generated struct describes one pointer of one function, or one global of the
unit. Generated structs of one unit that come out with the same members (three
or more, same offsets and types) are emitted once, under the name of the first
function that uses them; nothing else is inferred across functions, so two
functions that read different members of one object get two structs until a
reviewer merges them.

Matched bytes never change. The unit is compiled before and after, one function
at a time, and a function keeps its rewrite only if the unit's object is
identical in every loaded section, relocation and symbol; otherwise that
function is reverted and the reason recorded. Passes repeat while they change
the source, and a base that the source already casts to a struct of the unit
keeps that struct, so the tool can be run again on its own output. `--plan`
needs no compiler: it prints the planned rewrites and the accesses it leaves
alone.

What it leaves alone, with the reason in the report: negative or misaligned
offsets, accesses that overlap another member of the same struct, `volatile`
casts, bases whose type it cannot resolve, bases with an incomplete struct
type, struct bases with no member at the offset (extend the struct by hand),
address-of-local bases and globals that another declaration already gives a
struct type.
"""
from __future__ import annotations

import argparse
from collections import Counter, defaultdict
from dataclasses import dataclass, field
import hashlib
import json
from pathlib import Path
import re
import struct
import subprocess
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import declaration_conflicts as dc  # noqa: E402
import struct_layouts as sl  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
WORK = ROOT / "build" / "us" / "r4-convert"
BYTE_TYPES = {"u8", "s8", "char"}
STATEMENT_KEYWORDS = {
    "return", "goto", "case", "default", "else", "do", "sizeof", "break", "continue", "if", "for",
    "while", "switch", "typedef",
}
STORAGE = {"static", "const", "volatile", "register", "extern", "auto"}
BUILTIN = {"void", "char", "short", "int", "long", "float", "double", "signed", "unsigned"}
SKIPPED_SECTIONS = {".reginfo", ".mdebug", ".MIPS.abiflags", ".pdr", ".comment", ".gptab.sdata",
                    ".gptab.sbss", ".gptab.data", ".gptab.bss"}

TOKEN_RE = re.compile(
    r"""(?P<skip>\s+|/\*.*?\*/|//[^\n]*)
      | (?P<str>"(?:\\.|[^"\\\n])*")
      | (?P<chr>'(?:\\.|[^'\\\n])*')
      | (?P<num>(?:0[xX][0-9A-Fa-f]+|\d+\.?\d*(?:[eE][+-]?\d+)?|\.\d+)[uUlLfF]*)
      | (?P<id>[A-Za-z_]\w*)
      | (?P<op>->|\+\+|--|<<=|>>=|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^]=|\.\.\.|.)
    """,
    re.S | re.X,
)
DIRECTIVE_RE = re.compile(r"^[ \t]*#[ \t]*(\w+)(.*(?:\\\n.*)*)$", re.M)


@dataclass(frozen=True)
class Tok:
    kind: str
    text: str
    start: int
    end: int


# ---------------------------------------------------------------- lexing
def dead_ranges(text: str) -> list[tuple[int, int]]:
    """Character ranges the compiler never sees as C: directives and `#if 0` blocks."""
    ranges: list[tuple[int, int]] = []
    stack: list[tuple[bool, int]] = []  # (skipping, start of the skipped range)
    for match in DIRECTIVE_RE.finditer(text):
        word, rest = match.group(1), match.group(2)
        ranges.append((match.start(), match.end()))
        if word in ("if", "ifdef", "ifndef"):
            dead = word == "if" and re.fullmatch(r"\s*0\s*(?:/\*.*\*/\s*|//.*)?", rest, re.S) is not None
            stack.append((dead, match.end()))
        elif word in ("else", "elif") and stack:
            dead, start = stack.pop()
            if dead:
                ranges.append((start, match.start()))
            stack.append((False, match.end()))
        elif word == "endif" and stack:
            dead, start = stack.pop()
            if dead:
                ranges.append((start, match.start()))
    return sorted(ranges)


def lex(text: str) -> list[Tok]:
    dead = dead_ranges(text)
    tokens: list[Tok] = []
    position, index = 0, 0
    while position < len(text):
        while index < len(dead) and dead[index][1] <= position:
            index += 1
        if index < len(dead) and dead[index][0] <= position:
            position = dead[index][1]
            continue
        match = TOKEN_RE.match(text, position)
        if match is None:
            raise ValueError(f"cannot lex at offset {position}")
        kind = match.lastgroup
        if kind != "skip":
            tokens.append(Tok(kind, match.group(), match.start(), match.end()))
        position = match.end()
    return tokens


def match_pairs(tokens: list[Tok]) -> dict[int, int]:
    pairs: dict[int, int] = {}
    stack: list[int] = []
    closers = {")": "(", "]": "[", "}": "{"}
    for i, token in enumerate(tokens):
        if token.kind != "op":
            continue
        if token.text in "([{":
            stack.append(i)
        elif token.text in closers:
            if not stack or tokens[stack[-1]].text != closers[token.text]:
                raise ValueError(f"unbalanced '{token.text}' at offset {token.start}")
            opener = stack.pop()
            pairs[opener] = i
            pairs[i] = opener
    if stack:
        raise ValueError(f"unclosed '{tokens[stack[-1]].text}' at offset {tokens[stack[-1]].start}")
    return pairs


# ---------------------------------------------------------------- declarations
@dataclass
class Decl:
    base: str          # type words without declarator stars
    stars: int
    array: bool
    scope: str         # "param", "local" or "global"
    ambiguous: bool = False

    @property
    def pointer_text(self) -> str:
        return self.base + (" " + "*" * self.stars if self.stars else "")


def is_op(token: Tok, text: str) -> bool:
    return token.kind == "op" and token.text == text


def parse_declaration(tokens: list[Tok], pairs: dict[int, int], i: int, limit: int, scope: str
                      ) -> tuple[dict[str, Decl], int] | None:
    """Parse `type declarator[, declarator]...;` at i; returns names and the index after `;`."""
    start = i
    while i < limit and tokens[i].kind == "id" and tokens[i].text in STORAGE:
        i += 1
    words: list[str] = []
    if i < limit and tokens[i].kind == "id" and tokens[i].text in ("struct", "union", "enum"):
        if i + 1 >= limit or tokens[i + 1].kind != "id":
            return None
        words = [tokens[i].text, tokens[i + 1].text]
        i += 2
    else:
        while i < limit and tokens[i].kind == "id" and tokens[i].text in BUILTIN:
            words.append(tokens[i].text)
            i += 1
        if not words:
            if i >= limit or tokens[i].kind != "id" or tokens[i].text in STATEMENT_KEYWORDS:
                return None
            words = [tokens[i].text]
            i += 1
    while i < limit and tokens[i].kind == "id" and tokens[i].text in ("const", "volatile"):
        i += 1
    found: dict[str, Decl] = {}
    while True:
        stars = 0
        while i < limit and (is_op(tokens[i], "*")
                             or (tokens[i].kind == "id" and tokens[i].text in ("const", "volatile"))):
            stars += is_op(tokens[i], "*")
            i += 1
        if i >= limit or tokens[i].kind != "id" or tokens[i].text in STATEMENT_KEYWORDS | BUILTIN | STORAGE:
            return None
        name = tokens[i].text
        i += 1
        array = False
        while i < limit and is_op(tokens[i], "["):
            array = True
            i = pairs[i] + 1
        if i < limit and is_op(tokens[i], "="):
            depth_end = i + 1
            while depth_end < limit and not (is_op(tokens[depth_end], ",") or is_op(tokens[depth_end], ";")):
                depth_end = pairs[depth_end] + 1 if tokens[depth_end].kind == "op" and tokens[depth_end].text in "([{" \
                    else depth_end + 1
            i = depth_end
        if i >= limit:
            return None
        found[name] = Decl(" ".join(words), stars, array, scope)
        if is_op(tokens[i], ";"):
            return found, i + 1
        if not is_op(tokens[i], ","):
            return None
        i += 1
        if i <= start:
            return None


def parameter_declarations(tokens: list[Tok], pairs: dict[int, int], open_: int) -> dict[str, Decl]:
    found: dict[str, Decl] = {}
    close = pairs[open_]
    i = open_ + 1
    while i < close:
        end = i
        while end < close and not is_op(tokens[end], ","):
            end = pairs[end] + 1 if tokens[end].kind == "op" and tokens[end].text in "([" else end + 1
        part = tokens[i:end]
        idents = [t for t in part if t.kind == "id" and t.text not in STORAGE]
        if len(idents) >= 2 and not any(is_op(t, "(") for t in part):
            name = idents[-1].text
            words = [t.text for t in idents[:-1]]
            found[name] = Decl(" ".join(words), sum(is_op(t, "*") for t in part),
                               any(is_op(t, "[") for t in part), "param")
        i = end + 1
    return found


def merge_declarations(target: dict[str, Decl], new: dict[str, Decl]) -> None:
    for name, decl in new.items():
        old = target.get(name)
        if old is not None and (old.base, old.stars, old.array) != (decl.base, decl.stars, decl.array):
            decl.ambiguous = True
        target[name] = decl


def body_declarations(tokens: list[Tok], pairs: dict[int, int], lo: int, hi: int) -> dict[str, Decl]:
    found: dict[str, Decl] = {}
    i = lo
    statement_start = True
    while i < hi:
        token = tokens[i]
        if statement_start and token.kind == "id":
            parsed = parse_declaration(tokens, pairs, i, hi, "local")
            if parsed is not None:
                merge_declarations(found, parsed[0])
                i = parsed[1]
                continue
        if token.kind == "op" and token.text in "([":
            i = pairs[i] + 1
            statement_start = False
            continue
        statement_start = token.kind == "op" and token.text in "{};"
        i += 1
    return found


@dataclass
class Function:
    name: str
    first: int        # first token of the definition (return type)
    open_: int        # '{'
    close: int        # '}'
    decls: dict[str, Decl]


def scan_unit(tokens: list[Tok], pairs: dict[int, int]) -> tuple[list[Function], dict[str, Decl]]:
    """Function definitions and file-scope object declarations."""
    functions: list[Function] = []
    globals_: dict[str, Decl] = {}
    i = 0
    statement = 0
    while i < len(tokens):
        token = tokens[i]
        if is_op(token, "{"):
            close = pairs[i]
            if i >= 2 and is_op(tokens[i - 1], ")"):
                open_paren = pairs[i - 1]
                name = tokens[open_paren - 1] if open_paren >= 1 else None
                if name is not None and name.kind == "id" and name.text not in STATEMENT_KEYWORDS:
                    decls = parameter_declarations(tokens, pairs, open_paren)
                    merge_declarations(decls, body_declarations(tokens, pairs, i + 1, close))
                    functions.append(Function(name.text, statement, i, close, decls))
                    i = close + 1
                    statement = i
                    continue
            i = close + 1
            continue
        if is_op(token, ";"):
            parsed = parse_declaration(tokens, pairs, statement, i + 1, "global")
            if parsed is not None and parsed[1] == i + 1:
                merge_declarations(globals_, parsed[0])
            i += 1
            statement = i
            continue
        if token.kind == "op" and token.text in "([":
            i = pairs[i] + 1
            continue
        i += 1
    return functions, globals_


# ---------------------------------------------------------------- types
class Types:
    """Struct definitions and typedefs of the shared headers and one unit."""

    def __init__(self, headers: dict[str, str], unit_text: str, unit_path: str):
        self.ctx = dc.Context()
        self.definitions: dict[str, sl.Definition] = {}
        self.header_globals: dict[str, Decl] = {}
        order = sorted(headers, key=lambda p: (sl.HEADER_ORDER.index(Path(p).name)
                                               if Path(p).name in sl.HEADER_ORDER else len(sl.HEADER_ORDER), p))
        for path in order:
            self._scan(headers[path], path, True)
            try:
                tokens = lex(headers[path])
                merge_declarations(self.header_globals, scan_unit(tokens, match_pairs(tokens))[1])
            except ValueError:
                pass
        self._scan(unit_text, unit_path, False)

    def _scan(self, text: str, path: str, shared: bool) -> None:
        try:
            definitions, _, _ = sl.scan_file(text, path, self.ctx, shared)
        except Exception:  # a header the declaration parser cannot read contributes no types
            return
        for definition in definitions:
            for name in definition.names:
                self.definitions[name] = definition

    def parse(self, text: str) -> tuple | None:
        words = dc.TOKEN_RE.findall(text)
        if not words:
            return None
        try:
            base, _, _, i = dc.parse_specifiers(words, 0, self.ctx)
            if i >= len(words):
                return base
            _, wrap, _ = dc.parse_declarator(words[i:], 0, self.ctx)
            return wrap(base)
        except Exception:
            return None

    def canon(self, text: str) -> str:
        parsed = self.parse(text)
        return dc.render(parsed) if parsed is not None else " ".join(text.split())

    def size_align(self, text: str) -> tuple[int, int] | None:
        parsed = self.parse(text)
        if parsed is None:
            return None
        layout = dc.type_layout(parsed)
        return (layout[0], layout[1]) if layout else None

    def definition(self, name: str) -> sl.Definition | None:
        found = self.definitions.get(name)
        if found is None and not name.startswith(("struct ", "union ")):
            alias = self.ctx.typedefs.get(name)
            stripped = dc.strip(alias) if alias is not None else None
            if stripped is not None and stripped[0] == "agg":
                found = self.definitions.get(stripped[1]) or self.definitions.get("struct " + stripped[1])
        return found

    def is_type_name(self, word: str) -> bool:
        return (word in BUILTIN or word in dc.BASE_TYPEDEFS or word in self.ctx.typedefs
                or word in self.definitions)

    def is_plain(self, text: str) -> bool:
        """True for a pointer or arithmetic type: something one load or store moves."""
        return text.rstrip().endswith("*") or self.is_scalar(text)

    def is_scalar(self, name: str) -> bool:
        """True when `name` is void or an arithmetic type (not a struct, union or unknown name)."""
        parsed = self.parse(name)
        if parsed is None:
            return False
        return dc.strip(parsed)[0] in ("void", "i", "f")


# ---------------------------------------------------------------- access model
@dataclass
class Base:
    lo: int
    hi: int            # token span of the operand (inclusive), without a leading '&'
    address_of: bool
    cast_byte: str | None = None   # byte type of the `(u8 *)` cast in front, when there is one
    extra: bool = False            # a base form the rule checker does not report


@dataclass
class Node:
    kind: str          # "deref", "addr" or "bare"
    lo: int
    hi: int            # token span replaced (inclusive)
    base: Base
    offset: int
    type_text: str     # pointee type for deref/addr; byte element type for bare
    function: str
    postfix: bool = False        # the original is a postfix expression (`((u8 *)p)[4]`, `p[4]`)
    companion: bool = False      # not an R4 finding on its own (`p[4]` on a byte-pointer variable)
    extra: bool = False          # a fixed-offset access the checker does not report (`*(T *)(*pp + 4)`)
    arrow: bool = False          # `((T *)(p + N))->member`: span runs through the `->`
    outer_cast: str | None = None  # `(void *)(p + N)`: cast kept in front of the member
    reason: str | None = None    # why it stays as written
    target: object = None        # resolved struct key or existing-struct accessor
    failure: str | None = None   # why the current selection cannot place it
    member: object = None        # the existing struct member it resolves to
    replacement: str | None = None
    postfix_result: bool = True  # the replacement is a postfix expression


def text_of(tokens: list[Tok], lo: int, hi: int) -> str:
    return " ".join(t.text for t in tokens[lo:hi + 1])


def integer(token: Tok) -> int | None:
    if token.kind != "num" or re.search(r"[.fF]", token.text) and not token.text.lower().startswith("0x"):
        return None
    try:
        return int(token.text.rstrip("uUlL"), 0)
    except ValueError:
        return None


class Matcher:
    """Finds fixed-offset accesses in one function body."""

    def __init__(self, tokens: list[Tok], pairs: dict[int, int], function: Function, globals_: dict[str, Decl],
                 types: "Types"):
        self.tokens = tokens
        self.pairs = pairs
        self.function = function
        self.globals = globals_
        self.types = types
        self.nodes: list[Node] = []

    # -- token helpers
    def op(self, i: int, text: str) -> bool:
        return 0 <= i < len(self.tokens) and is_op(self.tokens[i], text)

    def ends_operand(self, i: int) -> bool:
        token = self.tokens[i]
        if token.kind == "id":
            return token.text not in ("return", "case", "sizeof", "else", "goto")
        if is_op(token, ")"):
            return not self.is_cast_group(self.pairs[i])
        return token.kind in ("num", "chr", "str") or is_op(token, "]")

    def is_cast_group(self, open_: int) -> bool:
        """`(type)` or `(type *)`: what follows it is a unary operand."""
        inner = self.tokens[open_ + 1:self.pairs[open_]]
        if not inner or any(t.kind != "id" and not is_op(t, "*") for t in inner):
            return False
        if is_op(inner[-1], "*"):
            return True
        words = [t.text for t in inner if t.text not in ("const", "volatile", "struct", "union", "enum")]
        if len(inner) == 1 and (inner[0].text in self.function.decls or inner[0].text in self.globals):
            return False
        return bool(words) and all(self.types.is_type_name(word) for word in words[:1]) \
            and (len(inner) > 1 or self.types.is_type_name(inner[0].text))

    def cast_at(self, i: int, limit: int) -> tuple[int, str, bool, bool] | None:
        """`( type * )` at i: (close index, pointee type text, byte pointer, volatile)."""
        if not self.op(i, "(") or self.pairs[i] > limit:
            return None
        close = self.pairs[i]
        words: list[str] = []
        stars = 0
        volatile = False
        for token in self.tokens[i + 1:close]:
            if is_op(token, "*"):
                stars += 1
            elif token.kind == "id" and token.text in ("const", "volatile"):
                volatile |= token.text == "volatile"
            elif token.kind == "id" and not stars and token.text not in STATEMENT_KEYWORDS | STORAGE:
                words.append(token.text)
            else:
                return None
        if not stars or not words:
            return None
        named = [w for w in words if w not in ("struct", "union", "enum", "unsigned", "signed")]
        if len(named) > 1 and not set(named) <= BUILTIN:
            return None
        pointee = " ".join(words) + (" " + "*" * (stars - 1) if stars > 1 else "")
        is_byte = stars == 1 and len(named) == 1 and named[0] in BYTE_TYPES
        return close, pointee, is_byte, volatile

    def postfix_end(self, i: int, limit: int) -> int | None:
        """Last token of the postfix operand starting at i (limit inclusive)."""
        if i > limit:
            return None
        if self.op(i, "("):
            i = self.pairs[i]
        elif self.tokens[i].kind != "id" or self.tokens[i].text in STATEMENT_KEYWORDS:
            return None
        while i < limit:
            nxt = i + 1
            if (self.op(nxt, "->") or self.op(nxt, ".")) and nxt + 1 <= limit and self.tokens[nxt + 1].kind == "id":
                i = nxt + 1
            elif self.op(nxt, "[") or self.op(nxt, "("):
                i = self.pairs[nxt]
            else:
                break
        return i if i <= limit else None

    def is_byte_pointer(self, name: str, with_globals: bool = False) -> str | None:
        decl = self.function.decls.get(name)
        if decl is None and with_globals:
            decl = self.globals.get(name)
        if decl is not None and not decl.ambiguous and decl.stars == 1 and not decl.array \
                and decl.base in BYTE_TYPES:
            return decl.base
        return None

    def cast_operand(self, i: int, limit: int) -> tuple[Base, int] | None:
        """`(u8 *)operand` at i: the operand and the index after it."""
        cast = self.cast_at(i, limit)
        if cast is None or not cast[2] or cast[3]:
            return None
        start = cast[0] + 1
        address_of = self.op(start, "&")
        if address_of:
            start += 1
        end = self.postfix_end(start, limit)
        if end is None:
            end = None if address_of else self.deref_end(start, limit)
            if end is None:
                return None
            return Base(start, end, False, cast[1], extra=True), end + 1
        return Base(start, end, address_of, cast[1]), end + 1

    def deref_end(self, i: int, limit: int) -> int | None:
        """Last token of `*(T *)(...)` starting at i."""
        if not self.op(i, "*"):
            return None
        cast = self.cast_at(i + 1, limit)
        if cast is None or not self.op(cast[0] + 1, "(") or self.pairs[cast[0] + 1] > limit:
            return None
        return self.pairs[cast[0] + 1]

    def sum_in(self, lo: int, hi: int) -> tuple[Base, int] | None:
        """Tokens lo..hi are exactly `base + N` or `base - N`: the base and the signed offset."""
        if hi - lo < 2:
            return None
        value = integer(self.tokens[hi])
        if value is None or not (self.op(hi - 1, "+") or self.op(hi - 1, "-")):
            return None
        if self.op(hi - 1, "-"):
            value = -value
        if hi - lo == 2 and self.tokens[lo].kind == "id" and self.is_byte_pointer(self.tokens[lo].text, True):
            # the rule checker reports this form for parameters and locals only
            return Base(lo, lo, False, extra=self.tokens[lo].text not in self.function.decls), value
        # *(u8 **)(...) + N: a byte pointer loaded from memory
        if self.deref_end(lo, hi - 2) == hi - 2:
            cast = self.cast_at(lo + 1, hi - 2)
            words = cast[1].split()
            if len(words) == 2 and words[0] in BYTE_TYPES and words[1] == "*" and not cast[3]:
                return Base(lo, hi - 2, False, extra=True), value
        operand = self.cast_operand(lo, hi - 2)
        if operand is not None and operand[1] == hi - 1:
            return operand[0], value
        return None

    # -- patterns
    def match(self, i: int, limit: int) -> Node | None:
        name = self.function.name
        token = self.tokens[i]
        unary_position = i == 0 or not self.ends_operand(i - 1)
        # *(T *)(base + N)   and   *((u8 *)base + N)
        if is_op(token, "*") and unary_position and self.op(i + 1, "("):
            cast = self.cast_at(i + 1, limit)
            if cast is not None and self.op(cast[0] + 1, "(") and self.pairs[cast[0] + 1] <= limit:
                group = cast[0] + 1
                close = self.pairs[group]
                found = self.sum_in(group + 1, close - 1)
                if found is not None and not self.continues_postfix(close + 1):
                    node = Node("deref", i, close, found[0], found[1], cast[1], name)
                    if cast[3]:
                        node.reason = "volatile cast"
                    return node
            elif cast is None and self.pairs[i + 1] <= limit:
                close = self.pairs[i + 1]
                found = self.sum_in(i + 2, close - 1)
                if found is not None and found[0].cast_byte and not self.continues_postfix(close + 1):
                    return Node("deref", i, close, found[0], found[1], found[0].cast_byte, name)
        # ((u8 *)base)[N]
        if is_op(token, "(") and self.pairs[i] <= limit and self.op(self.pairs[i] + 1, "["):
            close = self.pairs[i]
            operand = self.cast_operand(i + 1, close - 1)
            bracket = close + 1
            if operand is not None and operand[1] == close and self.pairs[bracket] == bracket + 2 \
                    and self.pairs[bracket] <= limit:
                value = integer(self.tokens[bracket + 1])
                if value is not None:
                    return Node("deref", i, bracket + 2, operand[0], value, operand[0].cast_byte, name,
                                postfix=True)
        # (T *)(base + N)
        if is_op(token, "("):
            cast = self.cast_at(i, limit)
            if cast is not None and self.op(cast[0] + 1, "(") and self.pairs[cast[0] + 1] <= limit:
                group = cast[0] + 1
                close = self.pairs[group]
                found = self.sum_in(group + 1, close - 1)
                if found is not None and not self.continues_postfix(close + 1):
                    words = cast[1].split()
                    if cast[2] or words == ["void"]:
                        element = cast[1] if cast[2] else (found[0].cast_byte or self.declared_byte(found[0]))
                        node = Node("bare", i, close, found[0], found[1], element or "u8", name)
                        if not cast[2] or cast[1] != node.type_text:
                            node.outer_cast = f"({cast[1]} *)"
                    else:
                        node = Node("addr", i, close, found[0], found[1], cast[1], name)
                        # ((T *)(p + N))->member
                        if self.op(i - 1, "(") and self.pairs[i - 1] == close + 1 and self.op(close + 2, "->") \
                                and close + 2 <= limit:
                            node.lo, node.hi, node.arrow = i - 1, close + 2, True
                    if cast[3]:
                        node.reason = "volatile cast"
                    return node
                # (T *)(p + N + i * 2): reported by the rule, not a plain member
                first = group + 1
                if first + 2 <= close - 1 and self.tokens[first].kind == "id" \
                        and self.is_byte_pointer(self.tokens[first].text) \
                        and (self.op(first + 1, "+") or self.op(first + 1, "-")) \
                        and integer(self.tokens[first + 2]) is not None:
                    return Node("unsupported", i, close, Base(first + 3, close - 1, False), 0, cast[1], name,
                                reason=UNSUPPORTED)
            # (u8 *)base + N, not followed by a higher-precedence operator
            operand = self.cast_operand(i, limit)
            if operand is not None and operand[1] + 1 <= limit \
                    and (self.op(operand[1], "+") or self.op(operand[1], "-")):
                value = integer(self.tokens[operand[1] + 1])
                after = operand[1] + 2
                if value is not None and self.starts_expression(i) \
                        and not (after < len(self.tokens) and self.tokens[after].kind == "op"
                                 and self.tokens[after].text in ("*", "/", "%", "[", "(", ".", "->")):
                    if self.op(operand[1], "-"):
                        value = -value
                    return Node("bare", i, operand[1] + 1, operand[0], value, operand[0].cast_byte, name)
                if value is not None and not operand[0].extra:
                    return Node("unsupported", i, operand[1] + 1, operand[0], value, operand[0].cast_byte, name,
                                reason=UNSUPPORTED)
        # p[N] on a byte-pointer variable: converted only alongside R4 findings on the same pointer
        if token.kind == "id" and self.op(i + 1, "[") and self.pairs[i + 1] == i + 3 and i + 3 <= limit \
                and not (self.op(i - 1, ".") or self.op(i - 1, "->")):
            byte = self.is_byte_pointer(token.text)
            value = integer(self.tokens[i + 2])
            if byte and value is not None and not self.continues_postfix(i + 4, index_only=True):
                return Node("deref", i, i + 3, Base(i, i, False), value, byte, name, postfix=True,
                            companion=True)
        return None

    def declared_byte(self, base: Base) -> str | None:
        if base.lo == base.hi and self.tokens[base.lo].kind == "id":
            return self.is_byte_pointer(self.tokens[base.lo].text)
        return None

    def continues_postfix(self, i: int, index_only: bool = False) -> bool:
        if i >= len(self.tokens) or self.tokens[i].kind != "op":
            return False
        return self.tokens[i].text in (("[",) if index_only else ("[", "(", ".", "->", "++", "--"))

    def starts_expression(self, i: int) -> bool:
        """True when a cast at i begins an additive expression (nothing binds tighter in front)."""
        if i == 0:
            return True
        previous = self.tokens[i - 1]
        if previous.kind == "id":
            return previous.text == "return"
        return previous.kind == "op" and previous.text in {
            "(", ",", "=", ";", "{", "}", "?", ":", "[", "==", "!=", "<", ">", "<=", ">=", "&&", "||",
            "+=", "-=", "<<", ">>",
        }

    def scan(self, lo: int, hi: int) -> None:
        i = lo
        while i <= hi:
            node = self.match(i, hi)
            if node is None:
                i += 1
                continue
            node.extra = node.base.extra
            self.nodes.append(node)
            self.scan(node.base.lo, node.base.hi)
            i = node.hi + 1


# ---------------------------------------------------------------- planning
def pascal(name: str) -> str:
    parts = [p for p in re.split(r"[^A-Za-z0-9]+", name) if p]
    return "".join(p[0].upper() + p[1:] for p in parts)


@dataclass
class Member:
    offset: int
    type_text: str | None   # canonical type; None: byte array for an unknown range
    element: str            # byte element type of an array member
    size: int
    count: int = 1          # array length
    spelling: str = ""      # the type as the source spells it

    @property
    def name(self) -> str:
        return f"unk_{self.offset:02X}"


@dataclass
class Struct:
    key: tuple
    name: str
    first_function: str
    members: dict[int, Member] = field(default_factory=dict)


@dataclass
class Existing:
    definition: sl.Definition
    accessor: str   # "->" or "."
    cast: str | None = None   # the base is not declared with this type: cast it


def member_declarator(type_text: str, name: str) -> str | None:
    if "(" in type_text:
        return None
    type_text = " ".join(type_text.split())
    if type_text.endswith("*"):
        stars = len(type_text) - len(type_text.rstrip("*"))
        return f"{type_text[:-stars].rstrip()} {'*' * stars}{name}"
    return f"{type_text} {name}"


class Planner:
    """Plans and renders the rewrite of one unit."""

    def __init__(self, text: str, path: str, headers: dict[str, str],
                 foreign_globals: dict[str, str] | None = None, types: Types | None = None):
        self.text = text
        self.path = path
        self.tokens = lex(text)
        self.pairs = match_pairs(self.tokens)
        self.functions, self.globals = scan_unit(self.tokens, self.pairs)
        self.types = types or Types(headers, text, path)
        for name, decl in self.types.header_globals.items():
            self.globals.setdefault(name, decl)
        self.foreign_globals = foreign_globals or {}
        self.merge_shapes = True
        self.nodes: dict[str, list[Node]] = {}
        self.matchers: dict[str, Matcher] = {}
        self.taken_names = set(self.types.definitions) | set(self.types.ctx.typedefs)
        self.struct_names: dict[tuple, str] = {}
        self.function_lines = {function.name: text.count("\n", 0, self.tokens[function.first].start) + 1
                               for function in self.functions}
        # ((X *)base)->member already in the source: X is the struct of that base
        self.prior: dict[tuple, str] = {}
        for function in self.functions:
            matcher = Matcher(self.tokens, self.pairs, function, self.globals, self.types)
            for i in range(function.open_ + 1, function.close - 3):
                if not (is_op(self.tokens[i], "(") and is_op(self.tokens[i + 1], "(")):
                    continue
                cast = matcher.cast_at(i + 1, self.pairs[i])
                close = self.pairs[i]
                if cast is None or cast[0] + 1 >= close or not is_op(self.tokens[close + 1], "->"):
                    continue
                definition = self.types.definition(cast[1])
                if definition is None or definition.members is None or definition.file != path:
                    continue
                base_text = text_of(self.tokens, cast[0] + 1, close - 1)
                single = cast[0] + 2 == close and self.tokens[cast[0] + 1].kind == "id"
                scope = function.name if not single or base_text in function.decls else None
                self.prior.setdefault((scope, base_text), cast[1])
            matcher.scan(function.open_ + 1, function.close - 1)
            self.matchers[function.name] = matcher
            self.nodes[function.name] = matcher.nodes
            for node in matcher.nodes:
                self.resolve_base(function, node)
            # `((u8 *)&word)[3]` inside a plain scalar is a byte view, which R4 exempts
            matcher.nodes[:] = [node for node in matcher.nodes if node.reason != EXEMPT]

    # -- base resolution
    def expression_type(self, function: Function, lo: int, hi: int) -> str | None:
        """Type text of a simple expression, or None when it is not resolved."""
        tokens = self.tokens
        while is_op(tokens[lo], "(") and self.pairs[lo] == hi:
            lo, hi = lo + 1, hi - 1
        for node in self.matchers[function.name].nodes:
            if node.lo == lo and node.hi == hi and node.kind == "deref" and not node.arrow:
                return node.type_text
        matcher = self.matchers[function.name]
        if is_op(tokens[lo], "(") and self.pairs[lo] < hi and matcher.cast_at(lo + 1, self.pairs[lo]) is not None:
            # ((S *)x)->member: the group is a cast expression
            current = " ".join((matcher.cast_at(lo + 1, self.pairs[lo])[1] + " *").split())
            is_array = False
            i = self.pairs[lo] + 1
        elif tokens[lo].kind != "id":
            cast = matcher.cast_at(lo, hi) if is_op(tokens[lo], "(") else None
            if cast is not None and cast[0] < hi:
                return cast[1] + " *"
            return None
        else:
            decl = function.decls.get(tokens[lo].text) or self.globals.get(tokens[lo].text)
            if decl is None or decl.ambiguous:
                return None
            current = decl.pointer_text
            is_array = decl.array
            i = lo + 1
        while i <= hi:
            if is_op(tokens[i], "[") and self.pairs[i] <= hi:
                if is_array:
                    is_array = False
                elif current.endswith("*"):
                    current = current[:-1].rstrip()
                else:
                    return None
                i = self.pairs[i] + 1
                continue
            if (is_op(tokens[i], "->") or is_op(tokens[i], ".")) and i + 1 <= hi and not is_array:
                owner = current
                if is_op(tokens[i], "->"):
                    if not owner.endswith("*"):
                        return None
                    owner = owner[:-1].rstrip()
                definition = self.types.definition(owner)
                if definition is None or not definition.members:
                    return None
                member = next((m for m in definition.members if m.name == tokens[i + 1].text), None)
                if member is None:
                    return None
                current = member.type_text
                is_array = "[" in current
                if is_array:
                    current = current.split("[")[0].strip()
                i += 2
                continue
            return None
        return None if is_array else current

    def resolve_base(self, function: Function, node: Node) -> None:
        tokens = self.tokens
        base = node.base
        lo, hi = base.lo, base.hi
        if base.address_of and lo == hi and tokens[lo].kind == "id":
            decl = function.decls.get(tokens[lo].text) or self.globals.get(tokens[lo].text)
            size = self.types.size_align(decl.base) if decl is not None and self.types.is_scalar(decl.base) else None
            if decl is not None and not decl.stars and not decl.array and size and 0 <= node.offset < size[0]:
                node.reason = EXEMPT
                return
        if node.reason:
            return
        while is_op(tokens[lo], "(") and self.pairs[lo] == hi:
            lo, hi = lo + 1, hi - 1
        single = lo == hi and tokens[lo].kind == "id"
        name = tokens[lo].text if single else None
        if node.offset < 0:
            node.reason = "negative offset"
            return
        if single:
            decl = function.decls.get(name)
            if decl is None:
                decl = self.globals.get(name)
                if decl is None:
                    node.reason = f"'{name}' is not declared in this unit or its headers"
                    return
            if decl.ambiguous:
                node.reason = f"'{name}' is declared with two types"
                return
            local = decl.scope != "global"
            if base.address_of:
                if decl.stars or decl.array or self.types.is_scalar(decl.base):
                    if local:
                        node.reason = f"address of local '{name}'"
                        return
                    node.target = ("gobj", name)
                else:
                    self.use_existing(node, decl.base, ".")
                    return
            elif decl.array:
                if local:
                    node.reason = f"local array '{name}'"
                    return
                if not self.types.is_scalar(decl.base) and not decl.stars:
                    node.reason = f"'{name}' is an array of {decl.base}"
                    return
                node.target = ("gobj", name)
            elif decl.stars == 1 and not self.types.is_scalar(decl.base):
                self.use_existing(node, decl.base, "->")
                return
            elif decl.stars > 1:
                node.reason = f"'{name}' is a pointer to a pointer"
                return
            elif decl.stars == 0 and not self.types.is_scalar(decl.base):
                node.reason = f"'{name}' is a {decl.base} object"
                return
            else:
                node.target = ("var", function.name, name) if local else ("gptr", name)
            if not local and name in self.foreign_globals:
                node.reason = f"'{name}' is declared as {self.foreign_globals[name]} elsewhere"
                node.target = None
            elif not base.address_of:
                self.use_prior(node, function.name if local else None, name)
            return
        if base.address_of:
            node.reason = "address of an expression"
            return
        resolved = self.expression_type(function, lo, hi)
        if resolved is None:
            node.reason = "base type not resolved"
            return
        resolved = " ".join(resolved.split())
        if not resolved.endswith("*"):
            if self.types.is_scalar(resolved):
                node.target = ("expr", function.name, text_of(tokens, lo, hi))
                self.use_prior(node, function.name, text_of(tokens, lo, hi))
            else:
                node.reason = f"base is a {resolved} object"
            return
        pointee = resolved[:-1].rstrip()
        if pointee.endswith("*"):
            node.reason = "base is a pointer to a pointer"
        elif self.types.is_scalar(pointee):
            node.target = ("expr", function.name, text_of(tokens, lo, hi))
            self.use_prior(node, function.name, text_of(tokens, lo, hi))
        else:
            self.use_existing(node, pointee, "->")

    def use_prior(self, node: Node, scope: str | None, base_text: str) -> None:
        """A base the source already casts to a struct of this unit keeps that struct."""
        name = self.prior.get((scope, base_text))
        if name is not None:
            self.use_existing(node, name, "->")
            if isinstance(node.target, Existing):
                node.target.cast = name

    def invisible(self, type_text: str, function_name: str) -> str | None:
        """Why a type cannot be named in a struct placed above the function, or None."""
        words = [w for w in re.findall(r"[A-Za-z_]\w*", type_text)
                 if w not in ("struct", "union", "enum", "const", "volatile", "signed", "unsigned")]
        for word in words:
            if not self.types.is_type_name(word) and f"struct {word}" not in self.types.definitions \
                    and f"union {word}" not in self.types.definitions:
                return f"type {word} is not declared at file scope"
            definition = self.types.definition(word) or self.types.definitions.get(f"struct {word}")
            if definition is not None and definition.file == self.path \
                    and definition.line >= self.function_lines[function_name]:
                return f"{word} is defined after {function_name}"
        return None

    def use_existing(self, node: Node, type_name: str, accessor: str) -> None:
        definition = self.types.definition(type_name)
        if definition is None or definition.members is None:
            node.reason = f"base has incomplete type {type_name}"
            return
        if definition.file == self.path and definition.line >= self.function_lines[node.function]:
            node.reason = f"{type_name} is defined after {node.function}"
            return
        if definition.kind == "union":
            node.reason = f"base is union {type_name}"
            return
        node.target = Existing(definition, accessor)

    # -- struct naming
    def struct_name(self, key: tuple, first_function: str) -> str:
        if key in self.struct_names:
            return self.struct_names[key]
        if key[0] == "var":
            stem = pascal(key[1]) + pascal(key[2])
        elif key[0] in ("gptr", "gobj"):
            stem = pascal(first_function) + pascal(key[1])
        else:
            words = []
            for token in lex(key[2]):
                if token.kind == "id" and token.text not in BUILTIN and not re.fullmatch(r"[us](8|16|32|64)|f32|f64",
                                                                                           token.text):
                    words.append(pascal(token.text))
                elif token.kind == "num":
                    value = integer(token)
                    words.append(f"Unk{value:X}" if value is not None else "")
            stem = pascal(key[1]) + "".join(words[:4])
        name, suffix = stem, 2
        while name in self.taken_names:
            name = f"{stem}{suffix}"
            suffix += 1
        self.taken_names.add(name)
        self.struct_names[key] = name
        return name

    # -- member decisions
    def decide(self, selected: dict[str, bool]) -> dict[tuple, Struct]:
        """Fix each access of the selected functions to a member, or give the reason it stays.

        `selected` maps function name to whether its companion accesses are converted,
        or to the set of access positions to leave as written (companions then stay too).
        """
        by_key: dict[tuple, list[Node]] = defaultdict(list)
        self.struct_names = {}
        self.taken_names = set(self.types.definitions) | set(self.types.ctx.typedefs)
        for function in self.functions:
            for node in self.nodes[function.name]:
                node.replacement = None
                node.failure = None
                node.member = None
                if isinstance(node.target, Existing):
                    if function.name in selected and not node.reason:
                        self.decide_existing(node)
                elif node.target is not None and function.name in selected and not node.reason \
                        and not self.excluded(selected, node):
                    by_key[node.target].append(node)
        structs: dict[tuple, Struct] = {}
        for key, nodes in by_key.items():
            flagged = [n for n in nodes if not n.companion]
            if not flagged:
                continue  # companions alone are not R4 findings
            active = [n for n in nodes if self.wanted(selected, n)]
            struct_ = Struct(key, "", "")
            self.place_members(struct_, active)
            # named after the first function that ends up using it
            users = [n.function for n in active if n.failure is None]
            if struct_.members and users:
                struct_.first_function = users[0]
                struct_.name = self.struct_name(key, users[0])
                structs[key] = struct_
        return structs

    @staticmethod
    def wanted(selected: dict, node: Node) -> bool:
        """Whether the selection converts this kind of access: True takes all, "extras" leaves
        `p[N]` companions, anything else takes only what the rule reports."""
        choice = selected.get(node.function)
        if node.companion:
            return choice is True
        return not node.extra or choice is True or choice == "extras"

    @staticmethod
    def excluded(selected: dict, node: Node) -> bool:
        choice = selected.get(node.function)
        return isinstance(choice, frozenset) and node.lo in choice

    def place_members(self, struct_: Struct, nodes: list[Node]) -> None:
        typed: dict[int, Counter] = defaultdict(Counter)
        sizes: dict[str, tuple[int, int] | None] = {}
        spelling: dict[str, str] = {}
        bare: dict[int, str] = {}
        for node in nodes:
            if node.kind == "bare":
                bare.setdefault(node.offset, node.type_text)
                continue
            canon = self.types.canon(node.type_text)
            hidden = self.invisible(node.type_text, node.function)
            if hidden is not None:
                node.failure = hidden
                continue
            if canon not in sizes:
                sizes[canon] = self.types.size_align(node.type_text)
                spelling[canon] = " ".join(node.type_text.split())
                if member_declarator(spelling[canon], "x") is None:
                    sizes[canon] = None
            typed[node.offset][canon] += 1
        candidates = []
        for offset, counter in typed.items():
            known = [(sizes[t][0], count, t) for t, count in counter.items() if sizes[t]]
            if not known:
                continue
            # the widest type read at the offset is the member; narrower reads go through a cast
            # a byte pointer wins a tie: casting to one would read as another offset access
            size, _, type_text = max(known, key=lambda item: (item[0], item[1], item[2].split()[0] in BYTE_TYPES,
                                                               item[2]))
            candidates.append((-sum(counter.values()), offset, type_text, size, sizes[type_text][1]))
        placed: dict[int, Member] = {}

        def overlaps(offset: int, size: int) -> Member | None:
            return next((m for m in placed.values() if offset < m.offset + m.size and m.offset < offset + size), None)

        failures: dict[int, str] = {}
        for _, offset, type_text, size, align in sorted(candidates):
            other = overlaps(offset, size)
            if offset % align:
                failures[offset] = f"offset 0x{offset:X} is misaligned for {type_text}"
            elif other is not None:
                failures[offset] = f"overlaps {other.name}"
            else:
                placed[offset] = Member(offset, type_text, "u8", size, spelling=spelling[type_text])
        for offset, element in sorted(bare.items()):
            if offset in placed or offset in failures:
                continue
            other = overlaps(offset, 1)
            if other is not None:
                failures[offset] = f"inside {other.name}"
            else:
                placed[offset] = Member(offset, None, element, 1)
        struct_.members = placed
        self.extend_arrays(struct_)
        for node in nodes:
            if node.failure is not None:
                continue
            member = placed.get(node.offset)
            if member is None:
                node.failure = failures.get(node.offset) or (
                    f"size of {node.type_text} is not known" if node.kind != "bare" else "no member")
                continue
            if node.kind != "bare" and member.type_text is not None:
                canon = self.types.canon(node.type_text)
                size = sizes.get(canon)
                if canon == member.type_text:
                    continue
                if size is None or size[0] > member.size:
                    node.failure = f"{node.type_text} is wider than {member.name}"
                elif not (self.types.is_plain(canon) and self.types.is_plain(member.type_text)):
                    node.failure = f"{node.type_text} and {member.type_text} share offset 0x{node.offset:X}"

    def decide_existing(self, node: Node) -> None:
        node.failure = None
        definition: sl.Definition = node.target.definition
        member = next((m for m in definition.members
                       if m.offset <= node.offset < m.offset + max(m.size, 1) and m.name != "<anon>"), None)
        if member is None:
            node.failure = f"{definition.name} has no member at 0x{node.offset:X}"
            return
        if member.pad:
            node.failure = f"0x{node.offset:X} is in padding member {member.name} of {definition.name}"
            return
        if member.name == f"unk_{member.offset:02X}" and re.fullmatch(r"[us]8 \[.*\]", member.type_text) \
                and not (node.kind == "bare" and node.offset == member.offset):
            # an array named after its own offset stands for an unknown range, not for a byte array
            node.failure = f"0x{node.offset:X} is in the unknown range {member.name} of {definition.name}"
            return
        node.member = member

    # -- rendering
    def render_base(self, function: str, base: Base, converted: dict[int, Node]) -> tuple[str, bool]:
        """Rendered base operand and whether it is a postfix expression."""
        lo, hi = base.lo, base.hi
        text = self.render_span(lo, hi, converted, self.tokens[lo].start).strip()
        node = converted.get(lo)
        if node is not None and node.replacement is not None:
            postfix = node.postfix_result
        elif self.tokens[lo].kind == "id":
            postfix = True
        else:
            # `(T *)(x)` reads as a call to the operand scanner; it is a cast expression
            postfix = self.matchers[function].cast_at(lo, hi) is None
        return text, postfix

    def render_node(self, node: Node, structs: dict[tuple, Struct], converted: dict[int, Node]) -> str:
        base = node.base
        base_text, postfix = self.render_base(node.function, base, converted)
        canon = self.types.canon(node.type_text)
        byte_pointer = f"({node.type_text} *)"
        if isinstance(node.target, Existing):
            member = node.member
            owner = base_text if postfix else f"({base_text})"
            if node.target.cast:
                owner = f"(({node.target.cast} *){owner})"
            access = f"{owner}{'.' if base.address_of else '->'}{member.name}"
            is_array = "[" in member.type_text
            element_type = member.type_text.split("[")[0].strip()
            element_size = None
            if is_array:
                leaf = member.leaves[0][1] if member.leaves else None
                element_size = leaf[2] if leaf and leaf[0] == "arr" else None
        else:
            struct_ = structs[node.target]
            member = struct_.members[node.offset]
            operand = ("&" if base.address_of else "") + base_text
            if not postfix and not base.address_of:
                operand = f"({operand})"
            access = f"(({struct_.name} *){operand})->{member.name}"
            is_array = member.type_text is None
            element_type = member.element if is_array else member.type_text
            element_size = 1
        delta = node.offset - member.offset
        node.postfix_result = True
        if node.kind == "bare":
            if is_array and element_size and delta % element_size == 0:
                index = delta // element_size
                pointer = access if index == 0 else f"&{access}[{index}]"
                if index:
                    node.postfix_result = False
                if element_type != canon or node.outer_cast:
                    node.postfix_result = False
                    return f"{node.outer_cast or byte_pointer}{pointer}"
                return pointer
            if delta:
                raise Unconvertible(f"0x{node.offset:X} is inside member {member.name}")
            node.postfix_result = False
            return f"{node.outer_cast or byte_pointer}&{access}"
        if is_array:
            if not element_size or delta % element_size:
                raise Unconvertible(f"0x{node.offset:X} is inside an element of {member.name}")
            access = f"{access}[{delta // element_size}]"
        elif delta:
            raise Unconvertible(f"0x{node.offset:X} is inside member {member.name}")
        if element_type == canon:
            if node.kind == "deref":
                return access
            if node.arrow:
                return f"{access}."
            node.postfix_result = False
            return f"&{access}"
        if isinstance(node.target, Existing):
            size = self.types.size_align(node.type_text)
            own = self.types.size_align(element_type)
            if size is None or own is None or size[0] > own[0]:
                raise Unconvertible(f"{node.type_text} does not fit member {member.name} ({element_type})")
            if not (self.types.is_plain(canon) and self.types.is_plain(element_type)):
                raise Unconvertible(f"member {member.name} is a {element_type}; name its field by hand")
        byte_cast = canon.split() == [canon.split()[0], "*"] and canon.split()[0] in BYTE_TYPES
        if node.kind == "deref" and canon.endswith("*") and element_type.endswith("*") and not byte_cast \
                and not self.is_lvalue(node):
            node.postfix_result = False
            return f"({node.type_text}){access}"
        if node.kind == "deref":
            text = f"*({node.type_text} *)&{access}"
            if node.postfix:
                return f"({text})"
            node.postfix_result = False
            return text
        if node.arrow:
            return f"(({node.type_text} *)&{access})->"
        node.postfix_result = False
        return f"({node.type_text} *)&{access}"

    def is_lvalue(self, node: Node) -> bool:
        """True when the access is assigned to, stepped or has its address taken."""
        before = self.tokens[node.lo - 1]
        after = self.tokens[node.hi + 1]
        if before.kind == "op" and before.text in ("&", "++", "--") and not (
                before.text == "&" and node.lo >= 2 and self.matchers[node.function].ends_operand(node.lo - 2)):
            return True
        return after.kind == "op" and after.text in ("=", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=",
                                                     ">>=", "++", "--", ".", "[")

    def render_span(self, lo: int, hi: int, converted: dict[int, Node], start: int) -> str:
        out: list[str] = []
        position = start
        i = lo
        while i <= hi:
            node = converted.get(i)
            if node is not None and node.replacement is not None:
                out.append(self.text[position:self.tokens[node.lo].start])
                out.append(node.replacement)
                position = self.tokens[node.hi].end
                i = node.hi + 1
                continue
            token = self.tokens[i]
            out.append(self.text[position:token.end])
            position = token.end
            i += 1
        return "".join(out)

    def absorb_parentheses(self, node: Node, function: Function) -> None:
        """`(*(T *)(p + N))[i]` becomes `x->unk_N[i]`: the group around a postfix replacement goes."""
        before, after = node.lo - 1, node.hi + 1
        if before <= function.open_ or not is_op(self.tokens[before], "(") or self.pairs[before] != after:
            return
        previous = self.tokens[before - 1]
        if previous.kind == "id" or (previous.kind == "op" and previous.text in (")", "]")):
            return  # a call, `if (...)`, `sizeof(...)` or the operand of a cast keeps its parentheses
        if any(other.lo <= before and other.hi >= after and other is not node
               and (other.base.lo == before or other.lo == before)
               for other in self.nodes[function.name]):
            return  # the group itself is another access's operand
        node.lo, node.hi = before, after

    def struct_text(self, struct_: Struct) -> str:
        members = sorted(struct_.members.values(), key=lambda m: m.offset)
        width = 2 if members[-1].offset < 0x100 else 3 if members[-1].offset < 0x1000 else 4
        lines = [f"typedef struct {struct_.name} {{"]
        cursor = 0
        for member in members:
            if member.offset > cursor:
                lines.append(f"    /* 0x{cursor:0{width}X} */ u8 unk_{cursor:02X}[0x{member.offset - cursor:X}];")
            if member.type_text is None:
                lines.append(f"    /* 0x{member.offset:0{width}X} */ {member.element} {member.name}"
                             f"[0x{member.count:X}];")
            else:
                lines.append(f"    /* 0x{member.offset:0{width}X} */ "
                             f"{member_declarator(member.spelling, member.name)};")
            cursor = member.offset + member.size
        lines.append(f"}} {struct_.name};")
        return "\n".join(lines) + "\n\n"

    def insertion_point(self, function: Function) -> int:
        """Start of the function's definition, above a comment block that sits directly on it."""
        start = self.text.rfind("\n", 0, self.tokens[function.first].start) + 1
        while True:
            before = self.text[:start]
            match = re.search(r"(?:^|\n)([ \t]*(?:/\*(?:(?!\*/).)*\*/|//[^\n]*)[ \t]*\n)\Z", before, re.S)
            if match is None:
                return start
            start = match.start(1)

    def build(self, selected: dict[str, bool]) -> tuple[str, dict[str, dict]]:
        """The unit with the selected functions rewritten, and a per-function account."""
        structs = self.decide(selected)
        converted: dict[int, Node] = {}
        account: dict[str, dict] = {}
        used: dict[tuple, str] = {}
        for function in self.functions:
            nodes = self.nodes[function.name]
            if not nodes:
                continue
            entry = {"converted": 0, "companions": 0, "left": [], "positions": []}
            account[function.name] = entry
            if function.name not in selected:
                continue
            # innermost first, so a base renders with its own accesses already converted
            for node in sorted(nodes, key=lambda n: (n.hi - n.lo, n.lo)):
                reason = node.reason or node.failure
                if (node.companion or node.extra) and (not self.wanted(selected, node)
                                                       or (not isinstance(node.target, Existing)
                                                           and node.target not in structs)):
                    continue
                if reason is None and self.excluded(selected, node):
                    reason = BYTES_CHANGE
                if reason is None and node.target is None:
                    reason = "base type not resolved"
                if reason is None and not isinstance(node.target, Existing) and node.target not in structs:
                    reason = "no member"
                if reason is None:
                    try:
                        node.replacement = self.render_node(node, structs, converted)
                    except Unconvertible as error:
                        reason = str(error)
                if reason is None and node.postfix_result and not node.arrow:
                    self.absorb_parentheses(node, function)
                if reason is not None:
                    node.replacement = None
                    if not (node.companion or node.extra):
                        entry["left"].append({"offset": node.offset, "reason": reason, "at": node.lo,
                                              "text": text_of(self.tokens, node.lo, node.hi)})
                    continue
                converted[node.lo] = node
                entry["companions" if node.companion or node.extra else "converted"] += 1
                if not (node.companion or node.extra):
                    entry["positions"].append(node.lo)
                if not isinstance(node.target, Existing):
                    used.setdefault(node.target, function.name)
        inserts: dict[int, list[str]] = defaultdict(list)
        by_name = {function.name: function for function in self.functions}
        shapes: dict[tuple, str] = {}
        renames: dict[str, str] = {}
        for function in self.functions:
            for key, first in used.items():
                if first != function.name:
                    continue
                # only the members the converted accesses use
                offsets = {n.offset for n in converted.values() if n.target == key}
                struct_ = structs[key]
                struct_.members = {o: m for o, m in struct_.members.items() if o in offsets}
                self.extend_arrays(struct_)
                shape = tuple(sorted((m.offset, m.type_text, m.element, m.count) for m in struct_.members.values()))
                if self.merge_shapes and len(shape) >= MERGE_MEMBERS and shape in shapes:
                    renames[struct_.name] = shapes[shape]
                    continue
                shapes.setdefault(shape, struct_.name)
                inserts[self.insertion_point(by_name[first])].append(self.struct_text(struct_))
        if renames:
            pattern = re.compile(r"\b(" + "|".join(map(re.escape, renames)) + r")\b")
            for node in converted.values():
                node.replacement = pattern.sub(lambda match: renames[match.group(1)], node.replacement)
        out: list[str] = []
        position = 0
        points = sorted(inserts)
        i = 0
        while i < len(self.tokens):
            token = self.tokens[i]
            while points and points[0] <= token.start:
                point = points.pop(0)
                out.append(self.text[position:point])
                out.extend(inserts[point])
                position = point
            node = converted.get(i)
            if node is not None:
                out.append(self.text[position:self.tokens[node.lo].start])
                out.append(node.replacement)
                position = self.tokens[node.hi].end
                i = node.hi + 1
                continue
            i += 1
        out.append(self.text[position:])
        return "".join(out), account

    @staticmethod
    def extend_arrays(struct_: Struct) -> None:
        ordered = sorted(struct_.members)
        for index, offset in enumerate(ordered):
            member = struct_.members[offset]
            if member.type_text is None:
                end = ordered[index + 1] if index + 1 < len(ordered) else (offset & ~3) + 4
                member.count = member.size = end - offset


class Unconvertible(Exception):
    pass


# Generated structs of one unit with the same members (at least this many) are one struct.
MERGE_MEMBERS = 3
EXEMPT = "byte view of a scalar"
UNSUPPORTED = "offset expression is not a plain base plus constant"
BYTES_CHANGE = "bytes change when rewritten"


# ---------------------------------------------------------------- object comparison
def object_view(data: bytes) -> dict[str, object]:
    """Everything of a relocatable object that reaches the ROM: loaded sections,
    their relocations by symbol name, and the defined symbols."""
    if data[:6] != b"\x7fELF\x01\x02":
        raise ValueError("expected a 32-bit big-endian ELF object")
    shoff = struct.unpack_from(">I", data, 0x20)[0]
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", data, 0x2E)
    headers = [struct.unpack_from(">10I", data, shoff + i * shentsize) for i in range(shnum)]

    def string(table: tuple, offset: int) -> str:
        start = table[4] + offset
        return data[start:data.index(b"\0", start)].decode("latin-1")

    names = [string(headers[shstrndx], h[0]) for h in headers]
    view: dict[str, object] = {}
    symbols: list[tuple] = []
    symtab = next((h for h in headers if h[1] == 2), None)
    if symtab is not None:
        strtab = headers[symtab[6]]
        for offset in range(symtab[4], symtab[4] + symtab[5], 16):
            name, value, size, info, _, shndx = struct.unpack_from(">IIIBBH", data, offset)
            symbols.append((string(strtab, name), value, size, info, shndx))
    for index, header in enumerate(headers):
        name = names[index]
        if name in SKIPPED_SECTIONS:
            continue
        if header[2] & 2:  # SHF_ALLOC
            content = b"" if header[1] == 8 else data[header[4]:header[4] + header[5]]
            view[f"section {name}"] = (header[5], content)
        elif header[1] == 9 and names[header[7]] not in SKIPPED_SECTIONS:  # SHT_REL
            entries = []
            for offset in range(header[4], header[4] + header[5], 8):
                where, info = struct.unpack_from(">II", data, offset)
                symbol = symbols[info >> 8]
                target = symbol[0] or (names[symbol[4]] if symbol[4] < len(names) else str(symbol[4]))
                entries.append((where, info & 0xFF, target))
            view[f"relocations {names[header[7]]}"] = entries
    view["symbols"] = sorted(
        (name, value, size, info, names[shndx] if shndx < len(names) else str(shndx))
        for name, value, size, info, shndx in symbols if name and shndx != 0)
    return view


def view_digest(view: dict[str, object]) -> str:
    return hashlib.sha256(repr(sorted(view.items())).encode()).hexdigest()


def view_difference(before: dict[str, object], after: dict[str, object]) -> str | None:
    """None when the objects are identical; otherwise one line naming what differs."""
    # sections first: a changed instruction also moves relocations and symbols
    for key in sorted(set(before) | set(after), key=lambda k: (not k.startswith("section "), k)):
        old, new = before.get(key), after.get(key)
        if old == new:
            continue
        if key == "section .text" and old is not None and new is not None:
            functions = sorted((value, name) for name, value, _, info, section in before["symbols"]
                               if section == ".text" and info & 0xF == 2)
            if old[0] != new[0]:
                detail = f".text size 0x{old[0]:X} -> 0x{new[0]:X}"
            else:
                detail = ".text differs"
            changed = []
            new_starts = {name: value for name, value, _, info, section in after["symbols"]
                          if section == ".text" and info & 0xF == 2}
            for index, (start, name) in enumerate(functions):
                end = functions[index + 1][0] if index + 1 < len(functions) else old[0]
                new_start = new_starts.get(name)
                if new_start is None or old[1][start:end] != new[1][new_start:new_start + end - start]:
                    changed.append(name)
            return detail + (f" (first changed: {', '.join(changed[:3])})" if changed else "")
        return f"{key} differs"
    return None


class Gate:
    """Compiles variants of one unit with the project compiler and compares objects."""

    def __init__(self, path: Path, text: str):
        import compile_c
        self.compile_c = compile_c
        self.directory = WORK / path.relative_to(ROOT).with_suffix("").as_posix().replace("/", "__")
        self.directory.mkdir(parents=True, exist_ok=True)
        self.compiles = 0
        self.base_view, self.base_warnings = self.compile("base", text)

    def compile(self, stem: str, text: str) -> tuple[dict[str, object], int]:
        source = self.directory / f"{stem}.c"
        output = self.directory / f"{stem}.o"
        source.write_text(text, encoding="utf-8")
        output.unlink(missing_ok=True)
        self.compiles += 1
        result = self.compile_c.run_compile("us", source, output, cwd=ROOT, capture_output=True, text=True)
        lines = result.stdout.splitlines() + result.stderr.splitlines()
        if result.returncode or not output.exists():
            errors = [line.strip() for line in lines if "rror" in line]
            raise CompileError(errors[0] if errors else "compile failed")
        return object_view(output.read_bytes()), sum("arning" in line for line in lines)

    def check(self, text: str) -> str | None:
        """None when `text` compiles to the baseline object; otherwise the reason."""
        try:
            view, warnings = self.compile("candidate", text)
        except CompileError as error:
            return f"does not compile: {error}"
        if warnings > self.base_warnings:
            return f"adds {warnings - self.base_warnings} compiler warning(s)"
        return view_difference(self.base_view, view)


class CompileError(Exception):
    pass


# ---------------------------------------------------------------- driver
def read_headers(root: Path) -> dict[str, str]:
    return {p.relative_to(root).as_posix(): p.read_text(errors="ignore")
            for p in sorted((root / "include").glob("*.h"))}


FOREIGN_RE = re.compile(r"^\s*extern\s+((?:struct\s+|union\s+)?\w+)\s*\**\s*(\w+)\s*(?:\[[^;]*\])?\s*;", re.M)


def struct_typed_globals(root: Path, headers: dict[str, str]) -> dict[str, str]:
    """Globals that some declaration gives a struct type: {name: `Type in file`}.

    A unit that declares such a global as bytes must not get a second, generated
    struct for the same object.
    """
    types = Types(headers, "", "")
    found: dict[str, str] = {}
    for directory in ("src", "include"):
        for path in sorted((root / directory).rglob("*.[ch]")):
            text = path.read_text(errors="ignore")
            if "extern" not in text:
                continue
            for match in FOREIGN_RE.finditer(text):
                type_name, name = match.group(1), match.group(2)
                if name not in found and not types.is_scalar(type_name):
                    found[name] = f"{type_name} in {path.relative_to(root).as_posix()}"
    return found


def flagged_names(planner: Planner, only: set[str] | None = None) -> list[str]:
    return [f.name for f in planner.functions
            if any(not (n.companion or n.extra) for n in planner.nodes[f.name]) and (only is None or f.name in only)]


def convert_pass(planner: Planner, check, companions: bool, names: list[str], partial: bool
                 ) -> tuple[str, dict[str, dict]]:
    """One pass over a unit: the kept source and a record per function in `names`."""
    text = planner.text
    widest = True if companions else "extras"
    solo = {name: planner.build({name: widest})[1][name] for name in names}

    def failure_of(selection: dict) -> str | None:
        candidate, _ = planner.build(selection)
        return None if candidate == text else check(candidate)

    kept: dict = {name: widest for name in names if solo[name]["converted"]}
    reverted: dict[str, str] = {}
    if failure_of(kept) is not None:
        kept = {}
        for name in names:
            if not solo[name]["converted"]:
                continue
            # all accesses; then without `p[N]` companions; then only what the rule reports
            ladder = [widest] + (["extras"] if widest is True and solo[name]["companions"] else []) \
                + ([False] if solo[name]["companions"] else [])
            failure = None
            for choice in ladder:
                trial = dict(kept)
                trial[name] = choice
                failure = failure_of(trial)
                if failure is None:
                    kept = trial
                    break
            if failure is not None:
                reverted[name] = failure
                if partial:
                    positions = solo[name]["positions"]
                    keep: set[int] = set()

                    def add(group: list[int]) -> None:
                        if not group:
                            return
                        trial = dict(kept)
                        trial[name] = frozenset(positions) - keep - set(group)
                        if failure_of(trial) is None:
                            keep.update(group)
                        elif len(group) > 1:
                            add(group[:len(group) // 2])
                            add(group[len(group) // 2:])

                    add(positions[:len(positions) // 2])
                    add(positions[len(positions) // 2:])
                    if keep:
                        kept[name] = frozenset(positions) - keep
    final, account = planner.build(kept)
    records: dict[str, dict] = {}
    for name in names:
        entry = account[name] if name in kept else solo[name]
        if name in reverted:
            status = "bytes-partial" if name in kept else "reverted"
        elif name not in kept:
            status = "untouched"
        else:
            status = "partial" if entry["left"] else "converted"
        records[name] = {"status": status, "accesses": entry["converted"] if name in kept else 0,
                         "companions": entry["companions"] if name in kept else 0,
                         "left": [{k: v for k, v in left.items() if k != "at"} for left in entry["left"]]}
        if name in reverted:
            records[name]["reason"] = reverted[name]
    return final, records


def convert_unit(path: Path, text: str, headers: dict[str, str], check, foreign: dict[str, str] | None = None,
                 companions: bool = True, only: set[str] | None = None, partial: bool = False
                 ) -> tuple[str, dict]:
    """Rewrite one unit. `check(candidate text)` returns None when the bytes are unchanged.

    A function whose complete rewrite changes the object is reverted. With
    `partial`, the accesses that can be rewritten without changing it are kept
    and the others are left as written. Passes repeat while they change the
    source, because a rewritten inner access can turn the expression around it
    into one the rule reports (`(u8 *)*(void **)(p + 4) + 8`).
    """
    functions: dict[str, dict] = {}
    settled: set[str] = set()
    for _ in range(4):
        planner = Planner(text, path.as_posix(), headers, foreign)
        names = [name for name in flagged_names(planner, only) if name not in settled]
        final, records = convert_pass(planner, check, companions, names, partial)
        for name, record in records.items():
            earlier = functions.get(name)
            if not record["accesses"] and not record["companions"]:
                settled.add(name)
            if earlier is None:
                functions[name] = record
            elif name in settled:
                # nothing more could be rewritten: the earlier record stands, but a function
                # the first pass cleared now has an access that pass exposed
                if earlier["status"] == "converted":
                    earlier["status"] = "partial"
                    earlier["left"] = record["left"] or [{"offset": -1, "text": "an access the rewrite exposed",
                                                          "reason": record.get("reason", BYTES_CHANGE)}]
            else:
                record["accesses"] += earlier["accesses"]
                record["companions"] += earlier["companions"]
                functions[name] = record
        if final == text:
            break
        text = final
    report: dict = {"functions": functions, "converted": [], "partial": [], "bytes-partial": [], "reverted": [],
                    "untouched": []}
    for name, record in functions.items():
        report[record["status"]].append(name)
    return text, report


def rules_binary() -> Path | None:
    """The rule checker, built where this process can run it."""
    source = ROOT / "tools" / "rules" / "rules_check.c"
    binary = ROOT / "build" / ("tools-container" if Path("/.dockerenv").exists() else "tools") / "rules_check"
    if not binary.exists() or source.stat().st_mtime > binary.stat().st_mtime:
        binary.parent.mkdir(parents=True, exist_ok=True)
        built = subprocess.run(["cc", "-std=c99", "-D_POSIX_C_SOURCE=200809L", "-O2", "-o", str(binary), str(source)],
                               capture_output=True, text=True)
        if built.returncode:
            return None
    return binary


def rules_counts(binary: Path | None, path: Path) -> dict[str, int] | None:
    """R4 findings, functions with R4 and functions matched under the rules for one file."""
    if binary is None:
        return None
    relative = path.relative_to(ROOT).as_posix()
    findings = subprocess.run([str(binary), "--findings", "--max-lines", "1000000", relative], cwd=ROOT,
                              capture_output=True, text=True).stdout
    summary = subprocess.run([str(binary), relative], cwd=ROOT, capture_output=True, text=True).stdout
    r4 = [line for line in findings.splitlines() if re.search(r": R4 \[match\]", line)]
    matched = re.search(r"matched under the rules:\s+(\d+)", summary)
    bodies = re.search(r"functions with C bodies \(bytes matched\):\s+(\d+)", summary)
    return {
        "r4_findings": len(r4),
        "r4_functions": len({line.split(": ")[1] for line in r4}),
        "matched_under_rules": int(matched.group(1)) if matched else -1,
        "functions": int(bodies.group(1)) if bodies else -1,
    }


def plan_lines(path: Path, text: str, headers: dict[str, str], foreign: dict[str, str]) -> list[str]:
    planner = Planner(text, path.as_posix(), headers, foreign)
    names = flagged_names(planner)
    _, account = planner.build({name: True for name in names})
    lines = []
    for name in names:
        entry = account[name]
        lines.append(f"{name}: {entry['converted']} accesses to rewrite, {entry['companions']} companion "
                     f"accesses, {len(entry['left'])} left")
        for left in entry["left"]:
            lines.append(f"    left: {left['text']}  ({left['reason']})")
    return lines


def stage(arguments: argparse.Namespace) -> tuple[dict[str, dict], int]:
    """Run the byte gate for each unit and leave the proven source beside its objects."""
    headers = read_headers(ROOT)
    foreign = struct_typed_globals(ROOT, headers)
    staged: dict[str, dict] = {}
    status = 0
    for argument in arguments.paths:
        path = Path(argument).resolve()
        relative = path.relative_to(ROOT).as_posix()
        text = path.read_text(encoding="utf-8")
        try:
            gate = Gate(path, text)
        except CompileError as error:
            print(f"{relative}: baseline does not compile ({error}); skipped")
            status = 1
            continue
        final, unit = convert_unit(path, text, headers, gate.check, foreign, not arguments.no_companions,
                                   set(arguments.function) if arguments.function else None, arguments.partial)
        proof = None if final == text else gate.check(final)
        if proof is not None:
            print(f"{relative}: final source failed the byte gate ({proof}); nothing written")
            status = 1
            continue
        proven = gate.directory / "final.c"
        proven.write_text(final, encoding="utf-8")
        unit["object_sha256"] = view_digest(gate.base_view)
        unit["compiles"] = gate.compiles
        unit["source_sha256"] = hashlib.sha256(text.encode()).hexdigest()
        unit["final"] = proven.relative_to(ROOT).as_posix()
        staged[relative] = unit
    return staged, status


def apply(staged: dict[str, dict], arguments: argparse.Namespace) -> int:
    """Write the proven sources, grade them, and print and save the report."""
    binary = rules_binary()
    status = 0
    for relative, unit in staged.items():
        path = ROOT / relative
        text = path.read_text(encoding="utf-8")
        final = (ROOT / unit.pop("final")).read_text(encoding="utf-8")
        if hashlib.sha256(text.encode()).hexdigest() != unit["source_sha256"]:
            print(f"{relative}: the source changed while the byte gate ran; nothing written")
            status = 1
            continue
        before = rules_counts(binary, path)
        after = None
        if not arguments.dry_run and final != text:
            path.write_text(final, encoding="utf-8")
            after = rules_counts(binary, path)
        unit["rules_before"], unit["rules_after"] = before, after
        print(f"{relative}: converted {len(unit['converted'])}, partial {len(unit['partial'])}, "
              f"reverted {len(unit['reverted'])}"
              + (f", kept in part {len(unit['bytes-partial'])}" if arguments.partial else "")
              + f", untouched {len(unit['untouched'])}; "
              f"object identical ({unit['object_sha256'][:12]}), {unit['compiles']} compiles")
        if before and after:
            print(f"  R4 findings {before['r4_findings']} -> {after['r4_findings']}; matched under the rules "
                  f"{before['matched_under_rules']} -> {after['matched_under_rules']} of {before['functions']}")
        for name in unit["reverted"]:
            print(f"  reverted {name}: {unit['functions'][name]['reason']}")
        for name in unit["bytes-partial"]:
            kept_count = unit["functions"][name]["accesses"]
            changed = [left["text"] for left in unit["functions"][name]["left"] if left["reason"] == BYTES_CHANGE]
            print(f"  kept {kept_count} accesses of {name}; bytes need {len(changed)} as written: "
                  + "; ".join(changed[:3]))
        for name in unit["partial"] + unit["untouched"]:
            reasons = Counter(left["reason"] for left in unit["functions"][name]["left"])
            print(f"  {unit['functions'][name]['status']} {name}: "
                  + "; ".join(f"{count}x {reason}" for reason, count in reasons.most_common(3)))
    target = arguments.json or WORK / "report.json"
    target.parent.mkdir(parents=True, exist_ok=True)
    merged = {}
    if arguments.json is None and target.exists():
        try:
            merged = json.loads(target.read_text())
        except ValueError:
            merged = {}
    merged.update(staged)
    target.write_text(json.dumps(merged, indent=1, sort_keys=True) + "\n")
    return status


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("paths", nargs="+", help="C source files")
    parser.add_argument("--plan", action="store_true", help="print the planned rewrites; compile nothing")
    parser.add_argument("--show", action="store_true", help="with --plan: print the rewritten source instead")
    parser.add_argument("--dry-run", action="store_true", help="run the byte gate but leave the sources unchanged")
    parser.add_argument("--no-companions", action="store_true",
                        help="leave `p[N]` on a converted byte pointer as written")
    parser.add_argument("--partial", action="store_true",
                        help="where a function's complete rewrite changes bytes, keep the accesses that do not")
    parser.add_argument("--function", action="append", metavar="NAME",
                        help="convert only this function (repeatable)")
    parser.add_argument("--json", type=Path, help="write the report as JSON (default build/us/r4-convert/report.json)")
    # ./conker runs the gate in the toolchain container, where the sources are read-only,
    # and the write on the host: --stage FILE, then --apply FILE.
    parser.add_argument("--stage", type=Path, help=argparse.SUPPRESS)
    parser.add_argument("--apply", type=Path, help=argparse.SUPPRESS)
    arguments = parser.parse_args()
    if arguments.plan:
        headers = read_headers(ROOT)
        foreign = struct_typed_globals(ROOT, headers)
        for argument in arguments.paths:
            path = Path(argument).resolve()
            relative = path.relative_to(ROOT).as_posix()
            text = path.read_text(encoding="utf-8")
            if arguments.show:
                planner = Planner(text, relative, headers, foreign)
                names = flagged_names(planner)
                sys.stdout.write(planner.build({name: True if not arguments.no_companions else "extras"
                                                for name in names})[0])
                continue
            print(relative)
            for line in plan_lines(path, text, headers, foreign):
                print("  " + line)
        return 0
    if arguments.apply:
        return apply(json.loads(arguments.apply.read_text()), arguments)
    staged, status = stage(arguments)
    if arguments.stage:
        arguments.stage.parent.mkdir(parents=True, exist_ok=True)
        arguments.stage.write_text(json.dumps(staged, indent=1, sort_keys=True) + "\n")
        return status
    return apply(staged, arguments) or status


if __name__ == "__main__":
    raise SystemExit(main())
