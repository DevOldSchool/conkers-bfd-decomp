"""Prepare a review-only typed m2c draft. All offsets and contracts are in US bytes."""
import argparse
from pathlib import Path
import re
import sys

import call_signatures
import candidate_syntax
import declaration_facts
import project_state

WIDTH = {"u8": 1, "s8": 1, "u16": 2, "s16": 2, "s32": 4, "u32": 4, "f32": 4, "Vec3f": 12}
TYPE = "(?:" + "|".join(WIDTH) + ")"
NUMBER = r"(?:0[xX][\da-fA-F]+|[1-9]\d*|0)"
NAME = r"[A-Za-z_]\w*"
SLOT = r"sp[A-Fa-f0-9]+"
LOCAL = re.compile(rf"(?m)^([ \t]+)({TYPE}) +({SLOT});[ \t]*$")


def mask(text):
    return candidate_syntax.TOKEN.sub(
        lambda m: re.sub(r"[^\n]", " ", m[0]) if m[0].startswith(("/*", "//", "#", "'", '"')) else m[0],
        text)


def replace(text, edits):
    limit = len(text)
    for start, end, value in sorted(edits, reverse=True):
        if end > limit:
            raise ValueError("overlapping edits")
        text = text[:start] + value + text[end:]
        limit = start
    return text


def members(fields, base):
    lines = []
    offset = base
    for pos, typ, name in sorted(fields):
        if pos < offset or (pos - base) % min(WIDTH[typ], 4):
            raise ValueError(f"overlap or unaligned field at {pos:#x}")
        if pos != offset:
            lines.append(f"u8 pad{offset:X}[0x{pos - offset:X}];")
        lines.append(f"{typ} {name};")
        offset = pos + WIDTH[typ]
    return lines


def group(body, spec, vector=False, array=False):
    if vector and re.fullmatch(SLOT, spec):
        start = int(spec[2:], 16)
        end = start + 8
    elif not vector and re.fullmatch(f"{SLOT}:{SLOT}", spec):
        start, end = (int(s[2:], 16) for s in spec.split(":"))
    else:
        raise ValueError("expected spHEX or spHEX:spHEX")
    code = mask(body)
    matches = [m for m in LOCAL.finditer(code) if start <= int(m[3][2:], 16) <= end]
    fields = sorted((int(m[3][2:], 16), m[2], m[3]) for m in matches)
    if len(fields) < 2 or fields[0][0] != start or fields[-1][0] != end:
        raise ValueError(f"{spec}: missing boundary declarations")
    region = code[matches[0].start():matches[-1].end()]
    if any(not start <= int(m[3][2:], 16) <= end for m in LOCAL.finditer(region)):
        raise ValueError(f"{spec}: interleaved unrelated locals")
    if code[:matches[-1].end()].count("{") != 1 or any(
            line.strip() and not LOCAL.fullmatch(line)
            for line in region.splitlines()):
        raise ValueError(f"{spec}: unsupported or nested declarations")
    name = ("vec" if vector else "record") + f"{start:X}"
    if re.search(rf"\b{name}\b", code):
        raise ValueError(f"{name} already exists")
    indent = matches[0][1]
    if vector or array:
        typ = "f32" if vector else fields[0][1]
        count = 3 if vector else len(fields)
        if [(p, t) for p, t, _ in fields] != [(start + i * WIDTH[typ], typ) for i in range(count)]:
            raise ValueError("expected sequential locals of one type")
        decl = f"{typ} {name}[{count}];"
        mapped = {slot: f"{name}[{i}]" for i, (_, _, slot) in enumerate(fields)}
    else:
        lines = members(fields, start)
        decl = "struct {\n" + "".join(indent + "    " + line + "\n" for line in lines)
        decl += indent + "} " + name + ";"
        mapped = {slot: name + "." + slot for _, _, slot in fields}
    edits = []
    for i, m in enumerate(matches):
        if body[m.start():m.end()] != m[0]:
            raise ValueError("comment within declaration")
        edits.append((m.start(), m.end() + (i != 0), "" if i else indent + decl))
    for token in candidate_syntax.tokens(body):
        if token.text in mapped and token.start > matches[-1].end():
            if re.search(r"(?:\.|->)\s*$", code[:token.start]):
                continue
            edits.append((token.start, token.end, mapped[token.text]))
    return replace(body, edits)


def fields_for(prefix, body, symbol, base):
    """Recognize direct M2C_FIELD and saved one-field padded views only."""
    if not re.fullmatch(NAME, base):
        raise ValueError("expected a simple base name")
    code = mask(body)
    accesses = [(m, m[1], int(m[2], 0)) for m in re.finditer(
        rf"\bM2C_FIELD\(\s*{base},\s*({TYPE})\s*\*,\s*({NUMBER})\s*\)", code)]
    views = {}
    for pos, typ, name in re.findall(
            rf"typedef\s+struct\s*\{{\s*u8 pad\[({NUMBER})\];\s*({TYPE}) value;\s*\}}\s*(\w+);",
            mask(prefix)):
        views[name] = (typ, int(pos, 0))
    for m in re.finditer(rf"\(\((\w+) \*\)\({base}\)\)->value", code):
        if m[1] in views:
            accesses.append((m, *views[m[1]]))
    if not accesses:
        raise ValueError(f"no supported fields for {base}")
    name = f"View_{symbol}_{base}"
    if re.search(rf"\b{name}\b", prefix + body):
        raise ValueError(f"{name} already exists")
    lines = members({(pos, typ, f"field{pos:X}") for _, typ, pos in accesses}, 0)
    decl = "typedef struct {\n" + "".join("    " + line + "\n" for line in lines)
    edits = [(m.start(), m.end(), f"(({name} *){base})->field{pos:X}") for m, _, pos in accesses]
    if any(body[m.start():m.end()] != m[0] for m, _, _ in accesses):
        raise ValueError("comment within field access")
    return prefix + decl + "} " + name + ";\n\n", replace(body, edits)


def file_scope(text):
    """Retain declarations outside peer functions and record bodies only."""
    code = mask(text)
    chunks = []
    depth = start = 0
    for brace in re.finditer(r"[{}]", code):
        if brace[0] == "{":
            if not depth:
                chunks.append(code[start:brace.start()])
            depth += 1
        elif depth:
            depth -= 1
            if not depth:
                start = brace.end()
        else:
            return ""  # unbalanced conditional source, no reliable file scope
    if depth:
        return ""
    chunks.append(code[start:])
    return " {} ".join(chunks)


def declarations(text):
    facts = {}
    pattern = rf"\b({TYPE})\s+(\*{{0,2}}\s*)({NAME})\s*(?:\[\s*({NUMBER})?\s*\])?\s*;"
    for m in re.finditer(pattern, text):
        size = WIDTH[m[1]]
        array = "[" in m[0]
        if "**" in m[2] or (array and "*" in m[2]):
            size = 4
        if "*" in m[2] or array:
            facts.setdefault(m[3], set()).add((size, size * int(m[4], 0) if m[4] else None))
        else:
            facts.setdefault(m[3], set()).add((None, size))
    result = {}
    for name, options in facts.items():
        # A later sized extern can complete a previously unsized array.
        if len(options) > 1:
            options -= {(width, None) for width, extent in options if extent is not None}
        if len(options) == 1:
            result[name] = next(iter(options))
    return result


def advances(code):
    """Match updates to a simple variable, never *p, p->field or obj.field."""
    literal = rf"(?P<paren>\(\s*)?(?P<count>{NUMBER})(?:[uU][lL]{{0,2}}|[lL]{{1,2}}[uU]?)?"
    pattern = rf"\b({NAME})\s*\+=\s*(?:{literal}\s*(?(paren)\))\s*;)?"
    for m in re.finditer(pattern, code):
        if not code[:m.start()].rstrip().endswith(("*", ".", "->", "]")):
            yield m


def checks(prefix, body, strides, extents, elements=None):
    code = mask(body)
    outer = file_scope(prefix)
    facts = declarations(outer)
    facts.update(declarations(code))
    for key, width in (elements or {}).items():
        if key in facts and facts[key][0] != width:
            raise ValueError(f"{key}: conflicting element width")
        if not re.search(rf"\b{NAME}\s+\*\s*{key}\s*;", code):
            raise ValueError(f"{key}: no pointer declaration")
        facts[key] = (width, None)
    steps = {}
    incomplete = set()
    for m in advances(code):
        if m["count"] is None:
            incomplete.add(m[1])
        else:
            steps.setdefault(m[1], set()).add(int(m["count"], 0))
    for key in re.findall(rf"(?:\+\+\s*\b({NAME})\b|\b({NAME})\s*\+\+)", code):
        steps.setdefault(key[0] or key[1], set()).add(1)
    measured = {}
    for key, counts in steps.items():
        width = facts.get(key, (None,))[0]
        if width:
            measured.setdefault(key, set()).update(n * width for n in counts)
    for lhs, rhs in re.findall(rf"\b({NAME})\s*\+\s*({NAME})\b", code):
        for pointer, index in ((lhs, rhs), (rhs, lhs)):
            width = facts.get(pointer, (None,))[0]
            if width and index in incomplete:
                incomplete.add(pointer)
            if width and index in steps:
                measured.setdefault(pointer, set()).update(n * width for n in steps[index])
    for key, count in re.findall(rf"(?<![.)])\b({NAME})\s*\+\s*({NUMBER})\b", code):
        width = facts.get(key, (None,))[0]
        if width and (key in (elements or {}) or key in strides):
            measured.setdefault(key, set()).add(int(count, 0) * width)
    for key in sorted(measured.keys() | strides.keys()):
        values = sorted(measured.get(key, ()))
        if key in strides:
            if key in incomplete:
                yield f"{key}: byte stride unknown (unsupported update), expected {strides[key]}"
            elif values != [strides[key]]:
                yield f"{key}: byte stride {values or 'unknown'}, expected {strides[key]}"
        elif any(n > 1 for n in values) and facts[key][0] > 1:
            yield f"{key}: review scaled byte stride {values}"
    for key, minimum in extents.items():
        size = facts.get(key, (None, None))[1]
        if size is None or size < minimum:
            yield f"{key}: storage {size or 'unknown'} bytes, need at least {minimum}"
    scope = outer + code
    for name, index in re.findall(rf"\(\s*&\s*({NAME})\s*\)\s*\[([^\]]+)\]", code):
        if index.strip() != "0" and re.search(rf"\b{TYPE}\s+\**{name}\s*;", scope):
            yield f"{name}: indexed from a single declared object, review array storage"
    escaped = re.findall(rf"(?:^|[=(,?:])\s*&\s*({SLOT})\b", code)
    for key in sorted(set(escaped) - extents.keys()):
        size = facts.get(key, (None, None))[1]
        if size and size <= 4:
            yield f"{key}: address taken, only {size} declared bytes, review callee extent"


def advance(prefix, body, key, step):
    code = mask(body)
    size = (declarations(file_scope(prefix)) | declarations(code)).get(key, (None,))[0]
    matches = [m for m in advances(code) if m[1] == key]
    if not size or step % size or len(matches) != 1 or matches[0]["count"] is None:
        raise ValueError(f"{key}: expected one typed pointer advance and a whole element stride")
    m = matches[0]
    return replace(body, [(m.start("count"), m.end("count"), str(step // size))])


def add_signatures(prefix, body, evidence):
    wanted = set(re.findall(r"\b(func_\w+)\s*\(", mask(body).split("{", 1)[1]))
    known = call_signatures.source_signatures(prefix, wanted)
    code = mask(body)
    for name, choices in sorted(call_signatures.source_signatures(evidence, wanted).items()):
        if len(choices) != 1 or None in choices or name in known:
            continue
        sig = next(iter(choices))
        for m in re.finditer(rf"\b{name}\s*\(", code):
            end = project_state.matching_delimiter(code, m.end()-1, "(", ")")
            args = code[m.end():end].strip()
            if len(declaration_facts.split_arguments(args) if args else []) != len(sig.arguments):
                break
        else:
            prefix += sig.declaration(name) + "\n"
    return prefix


def contract(spec):
    if not re.fullmatch(rf"{NAME}={NUMBER}", spec):
        raise argparse.ArgumentTypeError("expected NAME=BYTES")
    key, value = spec.split("=")
    if not int(value, 0):
        raise argparse.ArgumentTypeError("expected positive byte count")
    return key, int(value, 0)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("symbol")
    parser.add_argument("input", type=Path, help="saved C draft or next --ready output")
    parser.add_argument("--signatures", type=Path, help="reviewed active C declarations")
    for flag in ("vector", "stack", "array", "fields"):
        parser.add_argument("--" + flag, action="append", default=[])
    for flag in ("stride", "extent", "advance", "element"):
        parser.add_argument("--" + flag, type=contract, action="append", default=[], metavar="NAME=BYTES")
    parser.add_argument("--check", action="store_true", help="check contracts only and suppress C output")
    args = parser.parse_args()
    try:
        if not re.fullmatch(NAME, args.symbol):
            raise ValueError("expected a C function name")
        text = args.input.read_text()
        if text.startswith("work-item:"):
            text = text.split("\nc-starter:\n")[-1].split("\nMatching context:")[0]
        a, b = project_state.c_function_span(mask(text), args.symbol)
        prefix, body = text[:a], text[a:b]
        if args.signatures:
            evidence = args.signatures.read_text()
            if evidence.startswith("work-item:"):
                evidence = evidence.split("\nc-starter:\n")[-1].split("\nMatching context:")[0]
            prefix = add_signatures(prefix, body, evidence)
        for base in args.fields:
            prefix, body = fields_for(prefix, body, args.symbol, base)
        for key, size in args.advance:
            body = advance(prefix, body, key, size)
        for vector in args.vector:
            body = group(body, vector, True)
        for region in args.array:
            body = group(body, region, array=True)
        for region in args.stack:
            body = group(body, region)
        findings = list(checks(prefix + text[b:], body, dict(args.stride),
                               dict(args.extent), dict(args.element)))
        errors = [f for f in findings if ": byte stride" in f or ": storage" in f]
        for line in findings:
            print(line, file=sys.stderr)
        if not errors and not args.check:
            print(prefix + body + text[b:], end="")
        return int(bool(errors))
    except (ValueError, OSError, project_state.ProjectStateError) as error:
        parser.exit(2, f"typed-starter: {error}\n")


if __name__ == "__main__":
    raise SystemExit(main())
