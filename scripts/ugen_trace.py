#!/usr/bin/env python3
"""Show why IDO 5.3 ugen picks each scratch register, from an instrumented ugen.

uopt colours the values that live across statements; ugen gives everything else
(expression temporaries, copies, reloads) a register from its own free lists while
it walks each statement's tree. ``build`` rebuilds ugen from the toolchain's
ido-static-recomp release (the source ``uopt-listing`` fetches), wraps a few of its
functions with trace calls (``tools/ugen-trace/ugen_trace_runtime.c``) into ignored
``build/tools/ugen-trace``, and ``verify`` checks that the result writes the same
``.G``/``.s`` as the image's ugen, with and without tracing. The build never uses it.

``show`` compiles a work item's unit with the US flags through a copy of the image
toolchain whose ugen is the traced one and prints, per emitted instruction of one
function, the temporaries ugen handed out, the free list at that moment and the
load/store cache; with the reference assembly it marks the first instruction, in
ugen's emission order, whose registers differ. ``nodes`` prints per-function tree
node counts and checks which functions' code depends on node memory left by earlier
functions.
"""

from __future__ import annotations

import argparse
from collections import Counter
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
import uopt_listing

ROOT = compile_c.ROOT
RUNTIME = ROOT / "tools" / "ugen-trace" / "ugen_trace_runtime.c"
TOOL_DIR = ROOT / "build" / "tools" / "ugen-trace"
BINARY = TOOL_DIR / "ugen"
RECEIPT = TOOL_DIR / "ugen.json"
OUTPUT_DIR = ROOT / "build" / "us" / "ugen-trace"
IMAGE_IDO = uopt_listing.IMAGE_IDO
SOURCE_DIR = uopt_listing.SOURCE_DIR
DEFAULT_VERIFY_SOURCES = (uopt_listing.DEFAULT_VERIFY_SOURCE,)


class TraceError(Exception):
    """The trace tool could not complete."""


# ---------------------------------------------------------------------------
# Instrumenting the recompiled ugen

# Wrapped functions: argument kinds (T tree node, R register, I integer), the
# result kind ("" for none) and whether entry is announced. Changes to the free
# lists, the load/store cache and the instruction buffer are reported at every
# wrapper boundary, under the innermost wrapped call that made them.
HOOKS: dict[str, tuple[str, str, bool]] = {
    # register lists
    "get_free_reg": ("TI", "R", True),
    "get_one_free_reg": ("TI", "R", True),
    "get_two_free_regs": ("TI", "R", True),
    "get_free_fp_reg": ("TII", "R", True),
    "get_reg": ("RTI", "", True),
    "get_reg1": ("RTI", "", True),
    "get_fp_reg": ("RTII", "", True),
    "get_fp_reg1": ("RTII", "", True),
    "get_two_regs": ("RTI", "", True),
    "free_reg": ("R", "", True),
    "free_fp_reg": ("RI", "", True),
    "force_free_reg": ("R", "", True),
    "add_to_free_list": ("R", "", True),
    "add_to_fp_free_list": ("RI", "", True),
    "remove_from_free_list": ("R", "", True),
    "remove_from_fp_free_list": ("RI", "", True),
    "move_to_end_gp_list": ("R", "", True),
    "move_to_end_fp_list": ("R", "", True),
    "spill_to_temp": ("RI", "", True),
    "fill_reg": ("RTII", "", True),
    "content_of": ("R", "T", False),
    "init_regs": ("", "", True),
    # load/store cache
    "add_store": ("T", "", True),
    "check_loads_exprs": ("T", "I", True),
    "load_cse": ("T", "I", True),
    "free_tree_and_cse": ("T", "", False),
    "cse": ("T", "T", False),
    "translate": ("T", "T", False),
    "translate_tree": ("T", "T", True),
    # trees and output
    "new_tree": ("", "T", False),
    "build_tree": ("I", "T", True),
    "eval": ("TR", "", False),
    "output_inst_bin": ("IIII", "", True),
    # A procedure that needed spill temporaries is generated again from the
    # saved buffer position, with the larger frame.
    "save_i_ptrs": ("", "", True),
    "restore_i_ptrs": ("", "", True),
}
KIND_CODES = {"I": 0, "T": 1, "R": 2}
DEFINITION = re.compile(r"^static (\w+) f_(\w+)\(uint8_t \*mem, uint32_t sp((?:, uint32_t a\d)*)\) \{$", re.MULTILINE)
INSTRUMENTED_MARK = "/* ugen-trace instrumented */"


def wrapper(name: str, result_type: str, parameters: list[str]) -> str:
    kinds, result_kind, announce = HOOKS[name]
    if len(kinds) != len(parameters):
        raise TraceError(f"ugen f_{name} takes {len(parameters)} arguments, the hook table says {len(kinds)}")
    packed = sum(KIND_CODES[kind] << (index * 2) for index, kind in enumerate(kinds))
    arguments = ["mem", "sp", *parameters]
    padded = (parameters + ["0", "0", "0", "0"])[:4]
    call = f"f_{name}__orig({', '.join(arguments)})"
    signature = ", ".join(["uint8_t *mem", "uint32_t sp", *(f"uint32_t {item}" for item in parameters)])
    common = f'mem, "{name}", {len(parameters)}, {", ".join(padded)}, {packed}u'
    returns = result_type != "void"
    lines = [f"static {result_type} f_{name}({signature}) {{"]
    if returns:
        lines.append(f"    {result_type} result;")
    lines.append(f"    if (!ugt_active()) {{ {'return ' if returns else ''}{call};{'' if returns else ' return;'} }}")
    lines.append(f"    ugt_enter({common}, {int(announce)});")
    lines.append(f"    {'result = ' if returns else ''}{call};")
    if name == "new_tree":
        lines.append("    ugt_new_node(mem, result);")
    if name == "build_tree":
        lines.insert(-1, "    ugt_left_behind(mem);")
    result_code = KIND_CODES.get(result_kind, 0) if result_kind else 0
    lines.append(f"    ugt_exit({common}, {int(returns and bool(result_kind))}, "
                 f"{'(uint32_t)result' if returns else '0'}, {result_code});")
    if name == "output_inst_bin":
        lines.append("    ugt_flushed(mem, a1);")
    if returns:
        lines.append("    return result;")
    lines.append("}")
    return "\n".join(lines)


def instrument(text: str) -> str:
    """Rename the hooked definitions and append the runtime and the wrappers."""

    if INSTRUMENTED_MARK in text:
        raise TraceError("ugen.c is already instrumented")
    found: dict[str, tuple[str, list[str]]] = {}

    def rename(match: re.Match[str]) -> str:
        name = match.group(2)
        if name not in HOOKS:
            return match.group(0)
        if name in found:
            raise TraceError(f"f_{name} is defined twice")
        parameters = re.findall(r"a\d", match.group(3))
        found[name] = (match.group(1), parameters)
        return match.group(0).replace(f" f_{name}(", f" f_{name}__orig(", 1)

    renamed = DEFINITION.sub(rename, text)
    missing = sorted(set(HOOKS) - set(found))
    if missing:
        raise TraceError(f"ugen.c defines no {', '.join('f_' + name for name in missing)}")
    prototypes = [f"static {found[name][0]} f_{name}__orig(uint8_t *mem, uint32_t sp"
                  + "".join(f", uint32_t {item}" for item in found[name][1]) + ");" for name in HOOKS]
    wrappers = [wrapper(name, *found[name]) for name in HOOKS]
    return "\n".join([
        renamed.rstrip("\n"), "", INSTRUMENTED_MARK, *prototypes, "",
        f'#include "{RUNTIME.name}"', "", *wrappers, "",
    ])


# ---------------------------------------------------------------------------
# Building and verifying


def sha256(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def run_make(*arguments: str) -> None:
    jobs = os.environ.get("CONKER_JOBS", "1")
    result = subprocess.run(["make", "-j", jobs, "-C", str(SOURCE_DIR), *arguments], capture_output=True, text=True)
    if result.returncode:
        sys.stderr.write(result.stdout[-4000:] + result.stderr[-4000:])
        raise TraceError(f"make {' '.join(arguments)} failed")


def build(verify_sources: list[str]) -> int:
    """Instrument the recompiled ugen and build it (container side), then verify it."""

    if not (SOURCE_DIR / "Makefile").is_file():
        raise TraceError("no recomp source; run ./conker ugen-trace build (it fetches first)")
    run_make("setup", "RELEASE=1")
    generated = SOURCE_DIR / "build" / "5.3" / "ugen.c"
    run_make("VERSION=5.3", "RELEASE=1", str(generated.relative_to(SOURCE_DIR)),
             "build/5.3/libc_impl.o", "build/5.3/version_info.o")
    TOOL_DIR.mkdir(parents=True, exist_ok=True)
    source = TOOL_DIR / "ugen.c"
    source.write_text(instrument(generated.read_text(encoding="utf-8")), encoding="utf-8")
    shutil.copy2(RUNTIME, TOOL_DIR / RUNTIME.name)
    objects = [TOOL_DIR / "ugen.o", SOURCE_DIR / "build" / "5.3" / "libc_impl.o",
               SOURCE_DIR / "build" / "5.3" / "version_info.o"]
    # The release Makefile's flags for the recompiled programs.
    flags = ["-std=c11", "-Os", "-fno-strict-aliasing", "-I", str(SOURCE_DIR), "-I", str(TOOL_DIR)]
    for command in (["gcc", "-c", *flags, "-w", "-o", str(objects[0]), str(source)],
                    ["gcc", *flags, "-o", str(BINARY), *map(str, objects), "-lm"]):
        result = subprocess.run(command, capture_output=True, text=True)
        if result.returncode:
            sys.stderr.write(result.stderr[-4000:])
            raise TraceError(f"{command[0]} failed")
    RECEIPT.write_text(json.dumps({
        "release": uopt_listing.RELEASE, "commit": uopt_listing.RELEASE_COMMIT,
        "runtime_sha256": sha256(RUNTIME), "hooks": sorted(HOOKS),
        "ugen_sha256": sha256(BINARY), "image_ugen_sha256": sha256(IMAGE_IDO / "ugen"),
        "verified": False,
    }, indent=2) + "\n", encoding="utf-8")
    print(f"built {BINARY.relative_to(ROOT)}")
    return verify(verify_sources)


def receipt() -> dict[str, object]:
    if not BINARY.is_file() or not RECEIPT.is_file():
        raise TraceError("no traced ugen; run ./conker ugen-trace build")
    data = json.loads(RECEIPT.read_text(encoding="utf-8"))
    if (data.get("ugen_sha256") != sha256(BINARY) or data.get("image_ugen_sha256") != sha256(IMAGE_IDO / "ugen")
            or data.get("runtime_sha256") != sha256(RUNTIME) or data.get("hooks") != sorted(HOOKS)):
        raise TraceError("traced ugen receipt is stale; run ./conker ugen-trace build")
    return data


def trace_toolchain() -> Path:
    """A copy of the image IDO whose ugen is the traced build, cached per binary."""

    data = receipt()
    if not data.get("verified"):
        print("warning: the traced ugen has not passed ./conker ugen-trace verify", file=sys.stderr)
    directory = TOOL_DIR / f"ido-{str(data['ugen_sha256'])[:16]}"
    if not (directory / "cc").is_file():
        staging = Path(tempfile.mkdtemp(prefix="ido-staging-", dir=TOOL_DIR))
        shutil.rmtree(staging)
        shutil.copytree(IMAGE_IDO, staging, symlinks=True)
        shutil.copy2(BINARY, staging / "ugen")
        try:
            staging.rename(directory)
        except OSError:
            shutil.rmtree(staging, ignore_errors=True)
    return directory / "cc"


UGEN_STAGES = (".G", ".s")


def replay_ugen(arguments: str, work: Path, out: Path, scratch: Path) -> list[str]:
    """Rewrite cc's ugen command line to read ``work``'s ucode and write into ``out``."""

    replayed: list[str] = []
    for token in arguments.split():
        if token == "-v":
            continue
        if token.startswith("/tmp/ctm"):
            token = str(scratch / Path(token).name)
        elif token.endswith((".G", ".s")):
            token = str(out / token)
        elif not token.startswith("-") and (work / token).is_file():
            token = str(work / token)
        replayed.append(token)
    return replayed


def verify(sources: list[str]) -> int:
    """Check on real units that the traced ugen writes what the image ugen writes."""

    receipt()
    sources = sources or list(DEFAULT_VERIFY_SOURCES)
    for relative in sources:
        source = (ROOT / relative).resolve()
        with tempfile.TemporaryDirectory(prefix="conker-ugen-verify-") as scratch_name:
            scratch = Path(scratch_name)
            staged = scratch / source.name
            staged.write_text(uopt_listing.GLOBAL_ASM_LINE.sub("", source.read_text(encoding="utf-8")),
                              encoding="utf-8")
            image = scratch / "image"
            image.mkdir()
            command = uopt_listing.compile_command(staged, image / "unit.o", IMAGE_IDO / "cc",
                                                   ["-K", "-v", "-I", str(source.parent)])
            result = subprocess.run(command, cwd=image, capture_output=True, text=True)
            if result.returncode:
                raise TraceError(f"{relative}: compile failed:\n{result.stderr[-3000:]}")
            phases = dict(uopt_listing.PHASE.findall(result.stderr))
            if "ugen" not in phases:
                raise TraceError(f"{relative}: cc -v printed no ugen command line")
            outcomes = []
            for mode in ("plain", "traced"):
                out = scratch / mode
                out.mkdir()
                replayed = replay_ugen(phases["ugen"], image, out, scratch)
                environment = dict(os.environ)
                environment.pop("UGEN_TRACE", None)
                environment.pop("UGEN_POISON_MTYPE", None)
                if mode == "traced":
                    environment["UGEN_TRACE"] = str(scratch / "trace.txt")
                completed = subprocess.run([str(BINARY), *replayed], cwd=image, capture_output=True,
                                           text=True, env=environment)
                if completed.returncode:
                    raise TraceError(f"{relative}: traced ugen ({mode}) failed:\n{completed.stderr[-3000:]}")
                for path in sorted(image.iterdir()):
                    if path.suffix in UGEN_STAGES:
                        other = out / path.name
                        if not other.is_file() or sha256(other) != sha256(path):
                            raise TraceError(f"{relative}: traced ugen ({mode}) output differs: {path.name}")
                        outcomes.append(f"{mode} {path.name}")
            trace_lines = sum(1 for _ in (scratch / "trace.txt").open(encoding="utf-8", errors="replace"))
        print(f"{relative}: identical {', '.join(outcomes)} (trace {trace_lines} lines)")
    data = json.loads(RECEIPT.read_text(encoding="utf-8"))
    data["verified"] = True
    data["verified_sources"] = sorted(set(data.get("verified_sources", [])) | set(sources))
    RECEIPT.write_text(json.dumps(data, indent=2) + "\n", encoding="utf-8")
    return 0


# ---------------------------------------------------------------------------
# Tracing a unit


def traced_compile(source: Path, directory: Path, poison: int | None = None,
                   include: Path | None = None) -> tuple[Path, Path]:
    """Compile ``source`` as the build does with the traced ugen; return the trace and object."""

    compiler = trace_toolchain()
    directory.mkdir(parents=True, exist_ok=True)
    suffix = "" if poison is None else f".poison{poison}"
    trace = directory / f"{source.stem}{suffix}.trace"
    unit = directory / f"{source.stem}{suffix}.o"
    trace.unlink(missing_ok=True)
    environment = dict(os.environ)
    environment.pop("UGEN_POISON_MTYPE", None)
    environment["UGEN_TRACE"] = str(trace)
    if poison is not None:
        environment["UGEN_POISON_MTYPE"] = str(poison)
    pragmas = re.findall(r'GLOBAL_ASM\("([^"]+)"\)', source.read_text(encoding="utf-8"))
    if any(not (ROOT / item).is_file() for item in pragmas):
        # A fresh checkout has not materialised the raw members' assembly yet.
        subprocess.run(["python3", "scripts/prepare_nonmatching_asm.py", "--profile", "us"], cwd=ROOT,
                       check=True, capture_output=True, text=True)
    command = compile_c.compile_command("us", source, unit)
    command = [str(compiler) if part == str(compile_c.IDO_CC) else part for part in command]
    for index in range(1, len(command)):
        if command[index - 1] == "-I" and not os.path.isabs(command[index]):
            command[index] = str(ROOT / command[index])
    if include is not None:
        split = len(command) - 1 - command[::-1].index("-o")
        command[split:split] = ["-I", str(include)]
    result = subprocess.run(command, cwd=ROOT, capture_output=True, text=True, env=environment)
    if result.returncode:
        messages = [line for line in (result.stdout + result.stderr).splitlines() if "Warning" not in line]
        raise TraceError("compile failed:\n" + "\n".join(messages[-30:]))
    if not trace.is_file():
        raise TraceError("the traced ugen wrote no trace")
    return trace, unit


# ---------------------------------------------------------------------------
# Reading a trace

CALL = re.compile(r"^(\s*)([<>]) (\w+)\((.*?)\)(?: = (\S+))?(?: <- .*)?\s*$")
RECORD = re.compile(r"^  I (\d+) (\S+) form=(\d+) (\S+) (\S+) (\S+) imm=(-?\d+) sym=(\d+)$")
DIRECTIVE = re.compile(r"^  D (\d+) form=(\d+) op=(\d+) sym=(\d+) value=(-?\d+)$")
LIST = re.compile(r"^  (gp-free|gp-used|fp-free|fp-used)((?: \S+)*)$")
CACHE = re.compile(r"^  cache (\d+):(.*)$")
NODE_LINE = re.compile(r"^N (\d+) ([0-9a-f]+) (\S\S)$")
NODE_TEXT = re.compile(r"#(\d+):(\S+?)/(\S)(\S)\[(-?\d+),(-?\d+)\]")
ALLOCATORS = {"get_one_free_reg": "gp", "get_two_free_regs": "gp", "get_free_fp_reg": "fp"}


@dataclass
class Allocation:
    register: str
    kind: str  # gp or fp
    free_before: list[str]
    node: str
    spilled: bool = False


@dataclass
class Record:
    seq: int
    name: str
    form: int
    registers: tuple[str, str, str]
    immediate: int
    allocations: list[Allocation] = field(default_factory=list)
    frees: list[str] = field(default_factory=list)
    cache: str | None = None
    node: str = ""

    def text(self) -> str:
        used = [register for register in self.registers if register not in ("zero", "r72")]
        operands = ",".join(used)
        return f"{self.name} {operands}{'' if self.immediate == 0 else f' [{self.immediate}]'}"


@dataclass
class TraceProcedure:
    ordinal: int
    nodes_built: int = 0
    nodes_total: int = 0
    stale: dict[int, str] = field(default_factory=dict)  # node number -> stale mtype/dtype
    addresses: dict[int, int] = field(default_factory=dict)
    records: list[Record] = field(default_factory=list)
    cache_events: list[tuple[str, str]] = field(default_factory=list)
    name: str = ""
    line: int = 0  # the first statement's source line
    rewinds: int = 0  # times ugen regenerated the body (it needed spill temporaries)


def parse_trace(text: str) -> list[TraceProcedure]:
    """Split a trace into procedures (one ``build_tree`` each) with their records."""

    procedures: list[TraceProcedure] = []
    current: TraceProcedure | None = None
    lists: dict[str, list[str]] = {"gp-free": [], "gp-used": [], "fp-free": [], "fp-used": []}
    pending_alloc: list[Allocation] = []
    pending_free: list[str] = []
    pending_cache: str | None = None
    calls: list[tuple[str, list[str]]] = []  # announced calls: name, free list at entry
    eval_node = ""
    for line in text.splitlines():
        match = CALL.match(line)
        if match:
            direction, name, arguments, result = match.group(2), match.group(3), match.group(4), match.group(5)
            if name == "build_tree" and direction == ">":
                current = TraceProcedure(len(procedures))
                procedures.append(current)
                continue
            if name == "build_tree":
                if result == "-" and current is not None:
                    procedures.pop()  # end of the ucode file
                    current = None
                elif current is not None:
                    current.nodes_built = current.nodes_total
                    first = NODE_TEXT.search(result or "")
                    if first and first.group(2) == "loc":
                        current.line = int(first.group(5))
                continue
            if current is not None and not current.line:
                found = re.search(r"#\d+:loc/\S\S\[(\d+),", line)
                if found:
                    current.line = int(found.group(1))
            if current is None:
                continue
            if direction == ">" and name in ALLOCATORS:
                kind = ALLOCATORS[name]
                calls.append((name, list(lists[f"{kind}-free"])))
            elif direction == "<" and name in ALLOCATORS and result:
                kind = ALLOCATORS[name]
                free = calls.pop()[1] if calls and calls[-1][0] == name else []
                pending_alloc.append(Allocation(result, kind, free, arguments.split(",")[0],
                                                spilled=not free))
            elif direction == ">" and name in ("free_reg", "free_fp_reg"):
                pending_free.append(arguments.split(",")[0])
            elif direction == "<" and name == "eval":
                eval_node = arguments.rsplit(",", 1)[0]
            elif direction == "<" and name in ("add_store", "load_cse", "check_loads_exprs", "translate",
                                               "free_tree_and_cse"):
                pending_cache = f"{name}({arguments})"
            continue
        match = NODE_LINE.match(line)
        if match and current is not None:
            number = int(match.group(1))
            current.nodes_total += 1
            current.stale[number] = match.group(3)
            current.addresses[number] = int(match.group(2), 16)
            continue
        match = LIST.match(line)
        if match:
            lists[match.group(1)] = match.group(2).split()
            continue
        match = CACHE.match(line)
        if match and current is not None:
            current.cache_events.append((pending_cache or "?", match.group(0).strip()))
            continue
        match = RECORD.match(line)
        if match and current is not None:
            seq = int(match.group(1))
            if current.records and seq <= current.records[-1].seq:
                # restore_i_ptrs rewound the buffer: the earlier pass is not output.
                current.rewinds += 1
                current.records = [item for item in current.records if item.seq < seq]
            record = Record(int(match.group(1)), match.group(2), int(match.group(3)),
                            (match.group(4), match.group(5), match.group(6)), int(match.group(7)))
            record.allocations, pending_alloc = pending_alloc, []
            record.frees, pending_free = pending_free, []
            record.node = eval_node
            current.records.append(record)
    return procedures


# ---------------------------------------------------------------------------
# Instructions of the compiled and reference functions

OBJDUMP_FUNCTION = re.compile(r"^[0-9a-f]+ <([^>]+)>:$")
OBJDUMP_INSTRUCTION = re.compile(r"^\s*[0-9a-f]+:\s+(\S+)\s*(.*?)\s*$")
REGISTER = re.compile(r"\$?\b(zero|at|v[01]|a[0-3]|t[0-9]|s[0-8]|k[01]|gp|sp|fp|ra|f\d{1,2})\b")


@dataclass
class Instruction:
    mnemonic: str
    operands: str

    @property
    def registers(self) -> list[str]:
        return [("s8" if name == "fp" else name) for name in REGISTER.findall(self.operands)]

    def text(self) -> str:
        return f"{self.mnemonic} {self.operands}".strip()


def object_functions(path: Path) -> dict[str, list[Instruction]]:
    import probe

    functions: dict[str, list[Instruction]] = {}
    current: list[Instruction] | None = None
    for line in probe.object_disassembly(path).splitlines():
        header = OBJDUMP_FUNCTION.match(line)
        if header:
            current = functions.setdefault(header.group(1), [])
            continue
        if current is None:
            continue
        instruction = OBJDUMP_INSTRUCTION.match(line)
        if instruction and not line.rstrip().endswith(":"):
            current.append(Instruction(instruction.group(1), instruction.group(2)))
    return functions


def reference_instructions(symbol: str, game_reference: bool) -> list[Instruction] | None:
    import diff

    try:
        assembly = diff.ensure_reference_function("us", symbol, game_reference=game_reference)
        reference = diff.reference_object("us", symbol, game_reference=game_reference, assembly=assembly)
    except Exception as error:  # noqa: BLE001 - reported, the trace is still useful
        print(f"warning: no reference for {symbol}: {error}", file=sys.stderr)
        return None
    functions = object_functions(reference)
    return functions.get(symbol) or next(iter(functions.values()), None)


Key = tuple[str, tuple[str, ...], int | None]
IMMEDIATE = re.compile(r"(?<![\w.$])(-?(?:0x[0-9a-f]+|\d+))(?![\w.])")
NO_IMMEDIATE = re.compile(r"^(?:j|jal|jr|jalr|b\w*)$")


# ugen names that as1 writes differently with the same operands.
RECORD_ALIASES = {"l.s": "lwc1", "s.s": "swc1", "l.d": "ldc1", "s.d": "sdc1"}


def record_key(record: Record) -> Key:
    registers = tuple(sorted(register for register in record.registers if register not in ("zero", "r72")))
    immediate = None if NO_IMMEDIATE.match(record.name) else record.immediate
    return RECORD_ALIASES.get(record.name, record.name), registers, immediate


def instruction_key(instruction: Instruction) -> Key:
    registers = tuple(sorted(register for register in instruction.registers if register != "zero"))
    immediate = None
    if not NO_IMMEDIATE.match(instruction.mnemonic):
        numbers = IMMEDIATE.findall(instruction.operands)
        immediate = int(numbers[-1], 0) if numbers else 0
    return instruction.mnemonic, registers, immediate


def map_records(records: list[Record], instructions: list[Instruction]) -> dict[int, int]:
    """Map final instruction indexes to ugen records with the same name and registers.

    as1 schedules within blocks and expands macros, so the k-th final instruction
    with a given key is taken to be the k-th ugen record with that key.
    """

    queues: dict[Key, list[int]] = {}
    for index, record in enumerate(records):
        queues.setdefault(record_key(record), []).append(index)
    mapping: dict[int, int] = {}
    for index, instruction in enumerate(instructions):
        queue = queues.get(instruction_key(instruction))
        if queue:
            mapping[index] = queue.pop(0)
    return mapping


def register_rows(candidate: list[Instruction], reference: list[Instruction]) -> list[tuple[int, int]]:
    """Pairs (candidate, reference) of same-mnemonic rows whose registers differ."""

    import difflib

    matcher = difflib.SequenceMatcher(a=[item.mnemonic for item in candidate],
                                      b=[item.mnemonic for item in reference], autojunk=False)
    rows: list[tuple[int, int]] = []
    for tag, a0, a1, b0, b1 in matcher.get_opcodes():
        if tag == "equal":
            for offset in range(a1 - a0):
                if candidate[a0 + offset].registers != reference[b0 + offset].registers:
                    rows.append((a0 + offset, b0 + offset))
    return rows


# ---------------------------------------------------------------------------
# show and nodes


@dataclass
class Staged:
    source: Path
    symbol: str
    include: Path
    game_reference: bool = False


def stage_source(target: str, variant: Path | None, raw: bool) -> Staged:
    """The unit to compile as the build does (GLOBAL_ASM kept), its symbol and source directory."""

    path = (ROOT / target) if not os.path.isabs(target) else Path(target)
    if path.suffix == ".c" and path.is_file():
        return Staged(path, "", path.parent)
    import diff
    import probe
    import project_state

    source, symbol, game_reference = diff.find_work_item_by_id(target, "us")
    content = source.read_text(encoding="utf-8")
    relative = source.relative_to(ROOT).as_posix()
    if variant is not None:
        content = probe.splice_variant(content, target, symbol, relative, variant.read_text(encoding="utf-8"))
    elif not raw and (diff.work_item_is_deferred(target)
                      or f"{project_state.DEFERRED_CANDIDATE_TAG} {symbol}" in content):
        content = diff.activate_deferred_candidate(content, source, symbol)
    elif project_state.global_asm_pragma(relative, target) in content:
        raise TraceError(f"{target} has no C definition; pass --variant FILE")
    staged = OUTPUT_DIR / symbol / Path(relative).name
    staged.parent.mkdir(parents=True, exist_ok=True)
    staged.write_text(content, encoding="utf-8")
    return Staged(staged, symbol, source.parent, game_reference)


def compile_and_trace(source: Path, include: Path, directory: Path,
                      poison: int | None = None) -> tuple[list[TraceProcedure], dict[str, list[Instruction]]]:
    trace, unit = traced_compile(source, directory, poison, include)
    procedures = parse_trace(trace.read_text(encoding="utf-8", errors="replace"))
    functions = object_functions(unit)
    definitions = definition_lines(source.read_text(encoding="utf-8"))
    for procedure in procedures:
        before = [name for line, name in definitions if line <= procedure.line]
        procedure.name = before[-1] if before else f"procedure{procedure.ordinal + 1}"
    return procedures, functions


DECLARATOR = re.compile(r"^(?!(?:if|for|while|switch|return|else|typedef|struct|union|enum)\b)[A-Za-z_][\w \t\*]*?\b(\w+)\s*\(")
PRAGMA_NAME = re.compile(r"GLOBAL_ASM\(\"[^\"]*?(\w+)\.s\"\)")


def definition_lines(text: str) -> list[tuple[int, str]]:
    """(line, name) of each top-level function definition and GLOBAL_ASM member."""

    found: list[tuple[int, str]] = []
    depth = 0
    pending: tuple[int, str] | None = None
    for number, line in enumerate(text.splitlines(), 1):
        code = line.split("//", 1)[0]
        if depth == 0:
            pragma = PRAGMA_NAME.search(code)
            if pragma:
                found.append((number, pragma.group(1)))
                pending = None
            elif pending is None:
                match = DECLARATOR.match(code)
                if match:
                    pending = (number, match.group(1))
            if pending is not None:
                if "{" in code:
                    found.append(pending)
                    pending = None
                elif ";" in code:
                    pending = None
        depth = max(depth + code.count("{") - code.count("}"), 0)
    return found


def free_text(allocation: Allocation) -> str:
    if allocation.spilled:
        return f"{allocation.register} (free list empty: spilled the oldest used)"
    order = " ".join(allocation.free_before[:8]) + (" ..." if len(allocation.free_before) > 8 else "")
    head = "head" if allocation.free_before and allocation.free_before[0] == allocation.register else "NOT head"
    return f"{allocation.register} ({head} of [{order}])"


def implied_order(procedure: TraceProcedure, wrong: dict[int, tuple[int, int]],
                  reference: list[Instruction]) -> str:
    """The free-list order the reference's first allocations imply, against ours.

    Each allocation takes the head of its free list; until a register is freed and
    handed out again, the reference's allocation order is its free-list order.
    """

    lines = []
    for kind in ("gp", "fp"):
        ours: list[str] = []
        theirs: list[str] = []
        start: list[str] | None = None
        for index, record in enumerate(procedure.records):
            for allocation in record.allocations:
                if allocation.kind != kind or allocation.spilled:
                    continue
                if start is None:
                    start = allocation.free_before
                if allocation.register in ours:
                    break
                ours.append(allocation.register)
                if index in wrong:
                    registers = [item for item in reference[wrong[index][1]].registers
                                 if item in (INT_TEMPS if kind == "gp" else FP_TEMPS)]
                    theirs.append(registers[0] if registers else "?")
                else:
                    theirs.append(allocation.register)
            else:
                continue
            break
        if start is not None and ours != theirs:
            lines.append(f"{kind} free list at the first {kind} allocation: [{' '.join(start)}]; "
                         f"allocation order ours [{' '.join(ours)}], reference [{' '.join(theirs)}]")
    return "\n".join(lines)


def relabel_break(procedure: TraceProcedure, wrong: dict[int, tuple[int, int]],
                  reference: list[Instruction], mapping: dict[int, int],
                  candidate: list[Instruction]) -> str:
    """The first record where no consistent renaming of our temporaries gives the reference's.

    When the reference made the same allocations and frees in the same order from
    a differently ordered free list, its temporaries are a fixed renaming of ours
    (the first divergence is then only the starting order). Every temporary
    operand of every record mapped to a final instruction is checked, in ugen's
    order; the first contradiction is where the allocation structure differs.
    """

    rows = dict(wrong.values())
    by_record = {record: final for final, record in mapping.items()}
    lines = []
    for kind, temps in (("gp", INT_TEMPS), ("fp", FP_TEMPS)):
        forward: dict[str, str] = {}
        backward: dict[str, str] = {}
        broken = None
        for index, record in enumerate(procedure.records):
            final = by_record.get(index)
            if final is None:
                continue
            ours_list = candidate[final].registers
            theirs_list = reference[rows[final]].registers if final in rows else ours_list
            if len(ours_list) != len(theirs_list):
                continue
            for ours, theirs in zip(ours_list, theirs_list):
                if ours not in temps and theirs not in temps:
                    continue
                if (ours in temps) != (theirs in temps) or forward.get(ours, theirs) != theirs \
                        or backward.get(theirs, ours) != ours:
                    broken = (index, record, ours, theirs)
                    break
                forward[ours] = theirs
                backward[theirs] = ours
            if broken:
                break
        renaming = " ".join(f"{key}->{value}" for key, value in forward.items() if key != value) or "identity"
        if broken:
            index, record, ours, theirs = broken
            lines.append(f"{kind}: renaming breaks at record {index} {record.text()} (our {ours}, reference {theirs});"
                         f" renaming before it: {renaming}")
        elif forward:
            lines.append(f"{kind}: one renaming explains every mapped temporary: {renaming}")
    return "\n".join(lines)


def show(arguments: argparse.Namespace) -> int:
    staged = stage_source(arguments.target, arguments.variant, arguments.raw)
    source, symbol, include = staged.source, staged.symbol, staged.include
    function = arguments.function or symbol
    if not function:
        raise TraceError("a C file needs --function NAME")
    directory = OUTPUT_DIR / (symbol or function)
    procedures, functions = compile_and_trace(source, include, directory)
    procedure = next((item for item in procedures if item.name == function), None)
    if procedure is None:
        raise TraceError(f"no traced procedure named {function}")
    candidate = functions.get(function, [])
    reference = None if arguments.no_reference else reference_instructions(symbol or function, staged.game_reference)
    mapping = map_records(procedure.records, candidate)
    by_record = {record: final for final, record in mapping.items()}
    wrong: dict[int, tuple[int, int]] = {}
    if reference is not None:
        for final, ref in register_rows(candidate, reference):
            if final in mapping:
                wrong.setdefault(mapping[final], (final, ref))
    first = min(wrong) if wrong else None
    print(f"{function}: procedure {procedure.ordinal + 1} of {len(procedures)}, "
          f"{procedure.nodes_built} nodes from ucode, {procedure.nodes_total} in all, "
          f"{len(procedure.records)} ugen instructions, {len(candidate)} final"
          + (f", body generated {procedure.rewinds + 1} times (spill temporaries)" if procedure.rewinds else ""))
    if reference is not None:
        rows = register_rows(candidate, reference)
        print(f"register-only rows against the reference: {len(rows)} "
              f"({len(wrong)} mapped to ugen records)")
        if first is not None:
            final, ref = wrong[first]
            record = procedure.records[first]
            print(f"first divergence in ugen order: record {first} {record.text()} "
                  f"(final {final}: {candidate[final].text()}; reference: {reference[ref].text()})")
        implied = implied_order(procedure, wrong, reference)
        if implied:
            print(implied)
        broken = relabel_break(procedure, wrong, reference, mapping, candidate)
        if broken:
            print(broken)
    print()
    start = 0
    stop = len(procedure.records)
    if arguments.around is not None and first is not None:
        start, stop = max(0, first - arguments.around), min(stop, first + arguments.around + 1)
    for index in range(start, stop):
        record = procedure.records[index]
        mark = ">>" if index == first else ("!!" if index in wrong else "  ")
        final = by_record.get(index)
        expected = ""
        if index in wrong:
            expected = f"   ref: {reference[wrong[index][1]].text()}"
        location = f"@{final}" if final is not None else "@-"
        print(f"{mark} {index:4d} {location:>5} {record.text():34s}{expected}")
        for allocation in record.allocations:
            print(f"            alloc {free_text(allocation)} for {allocation.node}")
        if record.frees and arguments.frees:
            print(f"            freed {' '.join(record.frees)}")
    if arguments.cache:
        print("\nload/store cache changes:")
        for cause, state in procedure.cache_events:
            print(f"  {cause}: {state}")
    return 0


def nodes(arguments: argparse.Namespace) -> int:
    """Per-function node counts, and which functions' code depends on stale node memory."""

    staged = stage_source(arguments.target, arguments.variant, arguments.raw)
    source, symbol, include = staged.source, staged.symbol, staged.include
    directory = OUTPUT_DIR / (symbol or source.stem) / "nodes"
    procedures, _functions = compile_and_trace(source, include, directory)
    changed: dict[int, set[int]] = {}
    for value in arguments.poison:
        poisoned, _ = compile_and_trace(source, include, directory, value)
        for normal, other in zip(procedures, poisoned):
            if [record_key(item) for item in normal.records] != [record_key(item) for item in other.records]:
                changed.setdefault(normal.ordinal, set()).add(value)
    print(f"{'#':>3} {'function':40s} {'ucode':>6} {'all':>6}  fresh  carried-state")
    for procedure in procedures:
        fresh = sum(1 for value in procedure.stale.values() if value == "ZA")
        tested = changed.get(procedure.ordinal)
        verdict = ("differs with memtype " + ",".join(str(item) for item in sorted(tested))) if tested else "same"
        print(f"{procedure.ordinal + 1:3d} {procedure.name:40s} {procedure.nodes_built:6d} {procedure.nodes_total:6d}"
              f"  {fresh:5d}  {verdict}")
    return 0


# ---------------------------------------------------------------------------
# Checking the allocation and cache rules over whole units

TRANSLATE_EXIT = re.compile(r"^\s*< translate\((#\S+)\) = (#\S+)(?: <- (\S+) (\S+))?$")
LEFT_LINE = re.compile(r"^L (\d+) ([0-9a-f]+) (\S\S)$")
INT_TEMPS = ("t6", "t7", "t8", "t9", "t0", "t1", "t2", "t3", "t4", "t5")
FP_TEMPS = ("f4", "f6", "f8", "f10", "f16", "f18")


def check_trace(text: str, totals: dict[str, int], cache_rules: dict[str, list[int]],
                examples: list[str]) -> None:
    """Accumulate rule counts for one unit's trace."""

    lists: dict[str, list[str]] = {}
    before_call: dict[str, list[str]] = {}
    last_call = ""
    cache_count = 0
    pending_store: tuple[str, str] | None = None
    procedure = -1
    left: dict[int, tuple[int, str]] = {}  # address -> (procedure, value left)
    first_init = True
    for line in text.splitlines():
        if line.startswith("> build_tree"):
            procedure += 1
            continue
        match = NODE_LINE.match(line)
        if match:
            address, stale = int(match.group(2), 16), match.group(3)
            if address in left:
                totals["stale_checked"] += 1
                if left[address][1] == stale:
                    totals["stale_from_last_writer"] += 1
            else:
                totals["fresh_memory"] += 1
                totals["fresh_zero"] += stale == "ZA"
            continue
        match = LEFT_LINE.match(line)
        if match:
            left[int(match.group(2), 16)] = (procedure, match.group(3))
            continue
        match = LIST.match(line)
        if match:
            name, registers = match.group(1), match.group(2).split()
            previous = lists.get(name)
            if name in ("gp-free", "fp-free") and previous is not None and last_call:
                if last_call.startswith(("free_reg", "free_fp_reg")):
                    if registers[:-1] == previous and registers:
                        totals["free_appends_tail"] += 1
                    elif registers != previous:
                        totals["free_other"] += 1
            if name == "fp-free" and registers and first_init and len(registers) == 6:
                totals["fp_initial_" + "_".join(registers)] += 1
                first_init = False
            lists[name] = registers
            continue
        match = CALL.match(line)
        if match:
            direction, name, arguments, result = match.group(2), match.group(3), match.group(4), match.group(5)
            if direction == ">":
                last_call = name
                if name in ALLOCATORS:
                    before_call[name] = list(lists.get(f"{ALLOCATORS[name]}-free", []))
                if name == "init_regs":
                    first_init = True
            elif name in ALLOCATORS and result and name != "get_two_free_regs":
                free = before_call.get(name, [])
                kind = ALLOCATORS[name]
                if not free:
                    totals[f"{kind}_spill"] += 1
                elif free[0] == result:
                    totals[f"{kind}_head"] += 1
                else:
                    totals[f"{kind}_not_head"] += 1
                    if len(examples) < 12:
                        examples.append(f"{name} -> {result}, free {free}")
            exit = TRANSLATE_EXIT.match(line)
            if exit:
                node = NODE_TEXT.search(exit.group(2))
                if node and node.group(2) in ("istr", "isst", "str", "irst", "mov"):
                    address = NODE_TEXT.search(exit.group(3) or "")
                    shape = address.group(2) if address else "-"
                    pending_store = (node.group(2), f"{node.group(2)} addr {shape}/{address.group(3) if address else '-'}"
                                     f" store-mtype {node.group(3)}")
                    if cache_count:
                        cache_rules.setdefault(pending_store[1], [0, 0])
                        cache_rules[pending_store[1]][1] += 1
                else:
                    pending_store = None
            continue
        match = CACHE.match(line)
        if match:
            count = int(match.group(1))
            if pending_store and count < cache_count and pending_store[1] in cache_rules:
                cache_rules[pending_store[1]][0] += 1
            cache_count = count
            pending_store = None


def rules(sources: list[str]) -> int:
    totals: Counter[str] = Counter()
    cache_rules: dict[str, list[int]] = {}
    examples: list[str] = []
    for relative in sources:
        source = (ROOT / relative).resolve()
        trace, _unit = traced_compile(source, OUTPUT_DIR / "rules" / source.stem, None, source.parent)
        check_trace(trace.read_text(encoding="utf-8", errors="replace"), totals, cache_rules, examples)
    print(f"integer temporaries: head of the free list {totals['gp_head']}, not head {totals['gp_not_head']}, "
          f"free list empty (spill) {totals['gp_spill']}")
    print(f"float temporaries: head {totals['fp_head']}, not head {totals['fp_not_head']}, spill {totals['fp_spill']}")
    print(f"frees appending at the tail: {totals['free_appends_tail']}, other changes {totals['free_other']}")
    for key in sorted(key for key in totals if key.startswith("fp_initial_")):
        print(f"initial float free list {key[11:].replace('_', ' ')}: {totals[key]} procedures")
    print(f"node memory: {totals['stale_checked']} reused nodes, {totals['stale_from_last_writer']} hold the memory "
          f"type the last procedure left there; {totals['fresh_memory']} fresh ({totals['fresh_zero']} zero)")
    print("stores with a non-empty load cache: cleared/seen, by address operand and store memory type")
    for key, (cleared, seen) in sorted(cache_rules.items(), key=lambda item: -item[1][1]):
        print(f"  {cleared:5d}/{seen:<5d} {key}")
    for example in examples:
        print(f"  not head: {example}")
    return 0


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    commands = parser.add_subparsers(dest="command", required=True)
    commands.add_parser("fetch", help="clone and patch the pinned ido-static-recomp source (host)")
    build_parser = commands.add_parser("build", help="build the traced ugen and verify it (container)")
    build_parser.add_argument("--verify-source", action="append", default=[], metavar="PATH")
    verify_parser = commands.add_parser("verify", help="check traced ugen output equals the image ugen's")
    verify_parser.add_argument("sources", nargs="*", metavar="PATH")
    trace_parser = commands.add_parser("trace", help="compile a C file and keep the raw trace")
    trace_parser.add_argument("source", type=Path)
    trace_parser.add_argument("--poison", type=int, choices=range(8), metavar="MTYPE")
    show_parser = commands.add_parser("show", help="explain one function's scratch registers")
    show_parser.add_argument("target", help="work-item ID or C file")
    show_parser.add_argument("--function", help="function to report (default: the work item's symbol)")
    show_parser.add_argument("--variant", type=Path, help="splice this C variant in, as probe does")
    show_parser.add_argument("--raw", action="store_true", help="do not activate a deferred candidate")
    show_parser.add_argument("--no-reference", action="store_true", help="do not compare with the reference")
    show_parser.add_argument("--around", type=int, metavar="N", help="print N records each side of the divergence")
    show_parser.add_argument("--frees", action="store_true", help="also print registers freed before each record")
    show_parser.add_argument("--cache", action="store_true", help="also print the load/store cache changes")
    rules_parser = commands.add_parser("rules", help="check the temporary and cache rules over whole units")
    rules_parser.add_argument("sources", nargs="+", metavar="PATH")
    nodes_parser = commands.add_parser("nodes", help="per-function node counts and carried-state check")
    nodes_parser.add_argument("target", help="work-item ID or C file")
    nodes_parser.add_argument("--variant", type=Path)
    nodes_parser.add_argument("--raw", action="store_true")
    nodes_parser.add_argument("--poison", type=int, action="append", choices=range(8), default=None,
                              help="memory types to give every new node (default 0 = Z and 1 = M)")
    arguments = parser.parse_args(argv)
    if arguments.command == "nodes" and arguments.poison is None:
        arguments.poison = [0, 1]
    try:
        if arguments.command == "fetch":
            return uopt_listing.fetch()
        if arguments.command == "build":
            return build(arguments.verify_source)
        if arguments.command == "trace":
            trace, unit = traced_compile(arguments.source.resolve(), OUTPUT_DIR / "trace" / arguments.source.stem,
                                         arguments.poison)
            print(f"trace: {trace.relative_to(ROOT)}\nobject: {unit.relative_to(ROOT)}")
            return 0
        if arguments.command == "show":
            return show(arguments)
        if arguments.command == "nodes":
            return nodes(arguments)
        if arguments.command == "rules":
            return rules(arguments.sources)
        return verify(arguments.sources)
    except (TraceError, uopt_listing.ListingError, subprocess.CalledProcessError) as error:
        print(f"ugen-trace: {error}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
