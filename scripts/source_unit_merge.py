#!/usr/bin/env python3
"""Join the text of adjacent C source units, refusing any file-scope conflict.

``project_state.merge_source_units`` owns the transaction; this module only
answers whether several files can become one translation unit. It compares
file-scope names textually and fails closed: text it cannot read, or two files
that give one name different meanings, is an error rather than a best effort.
"""

from __future__ import annotations

import re
from dataclasses import dataclass, field
from pathlib import Path

import declaration_conflicts as dc


INCLUDE_DIRECTORIES = ("include", "lib/ultralib/include")
MASKED = re.compile(
    r"/\*.*?\*/|//[^\n]*|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'", re.DOTALL
)
TOKEN = re.compile(r"\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'|" + dc.TOKEN_RE.pattern)
DIRECTIVE = re.compile(r"[ \t]*#[ \t]*(\w*)[ \t]*(.*)")
INCLUDE = re.compile(r"[ \t]*#[ \t]*include[ \t]*[<\"]([^>\"]+)[>\"]")
CALL_KEYWORDS = {"if", "while", "for", "switch", "return", "sizeof", "do", "else", "case"}


class MergeConflict(ValueError):
    """Raised when separate files cannot be one translation unit."""


@dataclass
class Statement:
    """One file-scope declaration or function definition."""

    words: tuple[str, ...]
    start: int
    end: int
    types: set[str] = field(default_factory=set)
    # name -> (type key, whether this statement defines storage or code)
    values: dict[str, tuple[tuple, bool]] = field(default_factory=dict)
    is_function: bool = False


@dataclass
class Unit:
    """The file-scope names one source body declares and uses."""

    source: str
    body: str
    statements: list[Statement]
    macros: dict[str, str]
    intrinsics: dict[str, tuple[int, int]]
    locals: dict[str, tuple]
    words: set[str]
    calls: set[str]
    # Calls made where neither the file nor the function has declared the name yet.
    undeclared: set[str]


@dataclass
class Member:
    """One source file in address order: its headers and the text after them."""

    source: str
    includes: list[str]
    body: str


def blank(text: str) -> str:
    return re.sub(r"[^\n]", " ", text)


def mask_comments(text: str) -> str:
    """Blank comments without moving any offset; literals stay in place."""

    return MASKED.sub(
        lambda match: blank(match[0]) if match[0].startswith("/") else match[0], text
    )


def mask_directives(
    text: str, source: str
) -> tuple[str, dict[str, str], dict[str, tuple[int, int]]]:
    """Blank directives and ``#if 0`` blocks; return the macros and intrinsics."""

    lines = text.splitlines(keepends=True)
    output: list[str] = []
    macros: dict[str, str] = {}
    intrinsics: dict[str, tuple[int, int]] = {}
    disabled = 0
    offset = 0
    index = 0
    while index < len(lines):
        first = index
        match = DIRECTIVE.match(lines[index])
        while match and lines[index].rstrip().endswith("\\") and index + 1 < len(lines):
            index += 1
        index += 1
        chunk = "".join(lines[first:index])
        start, offset = offset, offset + len(chunk)
        if not match:
            output.append(blank(chunk) if disabled else chunk)
            continue
        output.append(blank(chunk))
        name = match[1]
        rest = " ".join(chunk.replace("\\\n", " ").split("#", 1)[1].split())
        rest = rest.removeprefix(name).strip()
        if disabled:
            if name.startswith("if"):
                disabled += 1
            elif name == "endif":
                disabled -= 1
            elif name in {"else", "elif"} and disabled == 1:
                raise MergeConflict(f"{source} has an #if 0 block with an #{name} branch")
        elif name == "if" and rest == "0":
            disabled = 1
        elif name == "define" and re.match(r"[A-Za-z_]\w*", rest):
            macro = re.match(r"[A-Za-z_]\w*", rest)[0]
            if macros.setdefault(macro, rest) != rest:
                raise MergeConflict(f"{source} defines macro {macro} more than once")
        elif name == "pragma" and rest.startswith("GLOBAL_ASM("):
            pass
        elif name == "pragma" and (
            pragma := re.fullmatch(r"intrinsic\s*\(\s*(\w+)\s*\)\s*;?", rest)
        ):
            intrinsics[pragma[1]] = (start, offset)
        else:
            raise MergeConflict(
                f"{source} uses a preprocessor directive the merge does not understand: "
                f"#{name} {rest}".rstrip()
            )
    if disabled:
        raise MergeConflict(f"{source} has an unterminated #if 0 block")
    return "".join(output), macros, intrinsics


def nested_types(words: list[str]) -> set[str]:
    """Struct, union and enum tags plus enumerators defined by a statement."""

    names: set[str] = set()
    for index, word in enumerate(words):
        if isinstance(word, dc.Body):
            names |= nested_types(word.tokens)
            keyword = words[index - 1] if index else ""
            if index > 1 and words[index - 2] in dc.TAGS:
                names.add(f"{words[index - 2]} {keyword}")
                keyword = words[index - 2]
            if keyword == "enum":
                names.update(part[0] for part in dc.split_commas(word.tokens) if part)
    return names


def read_declaration(
    words: list[str], is_function: bool, source: str
) -> tuple[set[str], dict[str, tuple[tuple, bool]]]:
    """Return the type names and typed values one file-scope statement declares."""

    context = dc.Context()
    base, storage, quals, position = dc.parse_specifiers(words, 0, context)
    types = nested_types(words)
    values: dict[str, tuple[tuple, bool]] = {}
    parts = [words[position:]] if is_function else dc.split_commas(words[position:])
    if parts == [[]]:
        return types, values
    for part in parts:
        initialized = "=" in part
        if initialized:
            part = part[: part.index("=")]
        name, wrap, end = dc.parse_declarator(part, 0, context)
        if not name or end != len(part):
            raise MergeConflict(
                f"{source} has a file-scope declaration the merge cannot read: "
                + " ".join(words[:12])
            )
        if "typedef" in storage:
            types.add(name)
            continue
        declared = wrap(dc.with_quals(base, quals))
        function = declared[0] == "fn"
        key = ("static" in storage, dc.type_key(declared))
        defines = is_function or (not function and (initialized or "extern" not in storage))
        values[name] = (key, defines)
    return types, values


def read_statements(masked: str, source: str) -> tuple[list[Statement], list[tuple[str, ...]]]:
    """Split masked text into file-scope statements and function bodies."""

    tokens = [(match[0], match.start(), match.end()) for match in TOKEN.finditer(masked)]
    pairs = [(word, 0) for word, _, _ in tokens]
    statements: list[Statement] = []
    bodies: list[tuple[str, ...]] = []
    words: list[str] = []
    start = 0
    index = 0

    def finish(end: int, is_function: bool) -> None:
        if words:
            if not is_function and dc.knr_header_end(words) is not None:
                raise MergeConflict(
                    f"{source} has an old-style definition the merge cannot read: "
                    + " ".join(words[:12])
                )
            types, values = read_declaration(words, is_function, source)
            statements.append(Statement(
                tuple(flatten(words)), start, end, types, values, is_function
            ))
        words.clear()

    while index < len(tokens):
        word, token_start, token_end = tokens[index]
        if not words:
            start = token_start
        if word == "{":
            close = dc.matching_brace(pairs, index)
            if close >= len(tokens) or not words:
                raise MergeConflict(f"{source} has unbalanced file-scope braces")
            inner = [token for token, _, _ in tokens[index + 1 : close]]
            if words[-1] == ")" and "=" not in words:
                bodies.append(tuple(inner))
                finish(tokens[close][2], True)
            else:
                words.append(dc.Body(dc.collapse_braces(inner)))
            index = close + 1
            continue
        if word == "}":
            raise MergeConflict(f"{source} has unbalanced file-scope braces")
        if word == ";":
            finish(token_end, False)
        else:
            words.append(word)
        index += 1
    if words:
        raise MergeConflict(f"{source} ends inside a declaration: {' '.join(words[:12])}")
    return statements, bodies


def flatten(words: list[str]) -> list[str]:
    result: list[str] = []
    for word in words:
        if isinstance(word, dc.Body):
            result.extend(["{", *flatten(word.tokens), "}"])
        else:
            result.append(word)
    return result


def local_declarations(bodies: list[tuple[str, ...]], source: str) -> dict[str, tuple]:
    """Block-scope ``extern`` declarations, which must agree with file scope too."""

    found: dict[str, tuple] = {}
    for body in bodies:
        for index, word in enumerate(body):
            if word != "extern":
                continue
            end = body.index(";", index) if ";" in body[index:] else len(body)
            _, values = read_declaration(list(body[index:end]), False, source)
            found.update({name: key for name, (key, _) in values.items()})
    return found


def called_names(body: tuple[str, ...]) -> set[str]:
    return {
        body[index]
        for index in range(len(body) - 1)
        if body[index + 1] == "(" and dc.is_ident(body[index])
        and body[index] not in CALL_KEYWORDS
    }


def undeclared_calls(
    statements: list[Statement], bodies: list[tuple[str, ...]], source: str
) -> set[str]:
    """Names some function calls before the file declares them.

    C89 gives such a call an implicit prototype, so a declaration that a merge
    puts in front of it can change how its arguments are passed.
    """

    remaining = iter(bodies)
    declared: set[str] = set()
    found: set[str] = set()
    for item in statements:
        declared |= set(item.values)
        if item.is_function:
            body = next(remaining)
            found |= called_names(body) - declared - set(local_declarations([body], source))
    return found


def read_unit(source: str, body: str) -> Unit:
    masked, macros, intrinsics = mask_directives(mask_comments(body), source)
    statements, bodies = read_statements(masked, source)
    names = {match[0] for match in re.finditer(r"[A-Za-z_]\w*", masked)}
    for replacement in macros.values():
        names.update(re.findall(r"[A-Za-z_]\w*", replacement))
    calls = {name for tokens in bodies for name in called_names(tokens)}
    return Unit(source, body, statements, macros, intrinsics,
                local_declarations(bodies, source), names, calls,
                undeclared_calls(statements, bodies, source) - set(macros))


def compatible(first: tuple, second: tuple) -> bool:
    """Same linkage and type, allowing one side to leave an array bound out."""

    if first == second:
        return True
    (first_static, first_type), (second_static, second_type) = first, second
    return (
        first_static == second_static
        and first_type[0] == second_type[0] == "arr"
        and first_type[1] == second_type[1]
        and "" in (first_type[2], second_type[2])
    )


def compare(earlier: Unit, later: Unit) -> list[Statement]:
    """Refuse conflicts; return the later copies that must be dropped to compile."""

    def refuse(name: str, reason: str) -> None:
        raise MergeConflict(f"{earlier.source} and {later.source} {reason}: {name}")

    for name, text in earlier.macros.items():
        if later.macros.get(name, text) != text:
            refuse(name, "define the same macro differently")
        if name in later.words and name not in later.macros:
            refuse(name, "disagree on a name that only the first defines as a macro")
    earlier_types = {name: item for item in earlier.statements for name in item.types}
    earlier_values: dict[str, list[tuple[tuple, bool]]] = {}
    for item in earlier.statements:
        for name, value in item.values.items():
            earlier_values.setdefault(name, []).append(value)
    copies: list[Statement] = []
    for item in later.statements:
        mixed = (set(item.values) & set(earlier_types)) | (item.types & set(earlier_values))
        if mixed:
            refuse(min(mixed), "use the same file-scope name for a type and a value")
        for name, (key, defines) in item.values.items():
            for other_key, other_defines in earlier_values.get(name, ()):
                if not compatible(other_key, key):
                    refuse(name, "declare the same file-scope name differently")
                if defines and other_defines:
                    refuse(name, "both define the same file-scope name")
            if not earlier_values.get(name) and name in earlier.locals:
                if not compatible(earlier.locals[name], key):
                    refuse(name, "declare the same name differently")
        repeated = sorted(name for name in item.types if name in earlier_types)
        if repeated:
            if any(name not in earlier_types or earlier_types[name].words != item.words
                   for name in item.types):
                refuse(repeated[0], "define the same file-scope type differently")
            copies.append(item)
    for name, key in later.locals.items():
        known = [value[0] for value in earlier_values.get(name, ())]
        known += [earlier.locals[name]] if name in earlier.locals else []
        if any(not compatible(other, key) for other in known):
            refuse(name, "declare the same name differently")
    for name in earlier.intrinsics:
        if name in later.words and name not in later.intrinsics:
            refuse(name, "disagree on an intrinsic pragma that only the first enables")
    return copies


def included_text(root: Path, names: list[str], seen: dict[str, str]) -> dict[str, str]:
    """Read headers and everything they include, keyed by repository path."""

    for name in names:
        path = next(
            (root / directory / name for directory in INCLUDE_DIRECTORIES
             if (root / directory / name).is_file()),
            None,
        )
        if path is None:
            seen[f"missing:{name}"] = ""
            continue
        key = str(path.resolve())
        if key in seen:
            continue
        seen[key] = path.read_text(encoding="utf-8")
        included_text(
            root,
            [match[1] for line in mask_comments(seen[key]).splitlines()
             if (match := INCLUDE.match(line))],
            seen,
        )
    return seen


def header_words(headers: dict[str, str]) -> set[str]:
    """Every identifier the headers contain outside comments."""

    return {word for text in headers.values()
            for word in re.findall(r"[A-Za-z_]\w*", mask_comments(text))}


def header_names(includes: list[str]) -> list[str]:
    names = []
    for line in includes:
        match = INCLUDE.match(line)
        if match is None:
            raise MergeConflict(f"the merge cannot read this include: {line}")
        names.append(match[1])
    return names


def check_headers(root: Path, member: Member, unit: Unit, merged: list[str]) -> None:
    """Refuse headers from a neighbour that change names this file already uses."""

    own = included_text(root, header_names(member.includes), {})
    everything = included_text(root, header_names(merged), {})
    implicit = unit.undeclared - header_words(own)
    for path, text in everything.items():
        if path in own:
            continue
        if path.startswith("missing:"):
            raise MergeConflict(
                f"{member.source} would newly include a header that cannot be read: "
                + path.removeprefix("missing:")
            )
        label = Path(path).name
        macros = set(re.findall(r"(?m)^[ \t]*#[ \t]*define[ \t]+(\w+)", mask_comments(text)))
        clash = sorted(macros & (unit.words | set(unit.macros)))
        if clash:
            raise MergeConflict(
                f"{member.source} would newly include {label}, which defines a macro "
                f"it already names: {clash[0]}"
            )
        statements, _ = read_statements("\n".join(dc.preprocess(text)), label)
        header = Unit(label, text, statements, {}, {}, {}, set(), set(), set())
        exposed = sorted(implicit & {name for item in statements for name in item.values})
        if exposed:
            raise MergeConflict(
                f"{member.source} calls {exposed[0]} without a declaration, but would "
                f"newly include {label}, which declares it"
            )
        if compare(header, unit):
            raise MergeConflict(
                f"{member.source} would newly include {label}, which repeats one of its types"
            )


def check_implicit_calls(root: Path, members: list[Member], units: list[Unit]) -> None:
    """Refuse a call without a declaration when a neighbouring file declares it.

    A later declaration makes the merged file an error. An earlier one replaces
    the implicit prototype, which can change the code of a matched function.
    """

    def refuse(unit: Unit, name: str, other: Unit) -> None:
        raise MergeConflict(
            f"{unit.source} calls {name} without a declaration, but "
            f"{other.source} declares it; declare it in {unit.source} and recheck that file first"
        )

    values = [{name for item in unit.statements for name in item.values} for unit in units]
    for index, unit in enumerate(units):
        visible = header_words(included_text(root, header_names(members[index].includes), {}))
        for earlier, names in zip(units[:index], values):
            for name in sorted((unit.undeclared - visible) & names):
                refuse(unit, name, earlier)
        undeclared = unit.calls - values[index] - set(unit.locals) - set(unit.macros) - visible
        for later, names in zip(units[index + 1 :], values[index + 1 :]):
            for name in sorted(undeclared & names):
                refuse(unit, name, later)


def without(body: str, spans: list[tuple[int, int]]) -> str:
    """Delete whole statements, taking the line they leave empty with them."""

    for start, end in sorted(spans, reverse=True):
        line_start = body.rfind("\n", 0, start) + 1
        line_end = body.find("\n", end)
        line_end = len(body) if line_end < 0 else line_end + 1
        if not body[line_start:start].strip() and not body[end:line_end].strip():
            start, end = line_start, line_end
            if body[:start].endswith("\n\n") and body[end:].startswith("\n"):
                end += 1
        body = body[:start] + body[end:]
    return body


def repeated_type_span(unit: Unit, item: Statement) -> tuple[int, int]:
    """The text of a repeated type, unless dropping it would lose a directive."""

    text = mask_comments(unit.body)
    line_start = text.rfind("\n", 0, item.start) + 1
    for line in text[line_start : item.end].splitlines():
        if DIRECTIVE.match(line):
            raise MergeConflict(
                f"{unit.source} repeats a type that has a preprocessor directive inside it: "
                + line.strip()
            )
    return item.start, item.end


def merge(root: Path, members: list[Member]) -> tuple[list[str], list[str]]:
    """Return the shared include list and each body without repeated types."""

    includes: list[str] = []
    for member in members:
        for line in member.includes:
            if line not in includes:
                includes.append(line)
    units = [read_unit(member.source, member.body) for member in members]
    for member, unit in zip(members, units):
        if len(member.includes) != len(includes):
            check_headers(root, member, unit, includes)
    check_implicit_calls(root, members, units)
    bodies: list[str] = []
    for index, unit in enumerate(units):
        spans: set[tuple[int, int]] = set()
        for earlier in units[:index]:
            spans.update(repeated_type_span(unit, item) for item in compare(earlier, unit))
            spans.update(span for name, span in unit.intrinsics.items()
                         if name in earlier.intrinsics)
        bodies.append(without(unit.body, sorted(spans)))
    return includes, bodies
