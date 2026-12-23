#!/usr/bin/env python3
"""The byte and warning gate of `r4_convert`.

A converted unit passes when the pinned compiler turns it into the same code,
data, relocations, section sizes and variable positions as before and prints no
new warning. `Gate`
runs on the host. It compiles copies of the sources under a scratch directory
through a compiler function, normally `container_compiler`, which runs this
file inside the warm toolchain container:

    python3 scripts/r4_gate.py <tree> < request.json

The request names the units and the SHA-256 of every file they may read. A bind
mount can briefly show the container an old file, so nothing is compiled until
the container reads exactly the host's contents.
"""
from __future__ import annotations

import bisect
from collections import Counter
from collections.abc import Callable
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass, field
import hashlib
import json
from pathlib import Path
import re
import subprocess
import sys
import tempfile
import time
from typing import NamedTuple

ROOT = Path(__file__).resolve().parent.parent
VISIBLE_SECONDS = 20
DATA_SECTIONS = (".data", ".rodata", ".sdata", ".rdata")
STORAGE_SECTIONS = DATA_SECTIONS + (".bss", ".sbss", "*COM*")
DEBUG_SECTION_RE = re.compile(r"mdebug|comment|gptab|reginfo|options|pdr|note")
FUNCTION_LABEL_RE = re.compile(r"^[0-9a-f]+ <(\w+)>:")
DIAGNOSTIC_RE = re.compile(
    r"^\w+: (Warning|Error)(?: \d+)?: ([^\n,]+?)(?:, line |: ?)(\d+): ([^\n]*)(?:\n([^\n]*))?", re.MULTILINE)


class GateError(Exception):
    """The gate could not decide anything."""


class Compiled(NamedTuple):
    """One unit's object: a digest of all that is loaded, and one per function."""
    digest: str | None  # None when the unit did not compile
    functions: dict[str, str]
    log: str


# ---------------------------------------------------------------- inside the container
def function_digests(disassembly: str) -> dict[str, str]:
    """Digest of each function, independent of where in the section it lies."""
    functions: dict[str, list[str]] = {}
    current: list[str] | None = None
    for line in disassembly.splitlines():
        label = FUNCTION_LABEL_RE.match(line)
        if label:
            current = functions.setdefault(label[1], [])
        elif line.startswith("Disassembly"):
            current = None
        elif current is not None:
            line = re.sub(r"^\s*[0-9a-f]+:", "", line)
            current.append(re.sub(r"\b[0-9a-f]+ <(\w+(?:\+0x[0-9a-f]+)?)>", r"<\1>", line))
    return {name: hashlib.sha256("\n".join(lines).encode()).hexdigest() for name, lines in functions.items()}


def storage_symbols(table: str) -> list[str]:
    """The lines of a symbol table that place variables: .bss has no contents that would show a move."""
    return sorted(line for line in table.splitlines()
                  if "\t" in line and line.split("\t")[0].split()[-1] in STORAGE_SECTIONS)


def read_object(path: Path) -> tuple[str, dict[str, str]]:
    def objdump(*arguments: str) -> str:
        result = subprocess.run(["mips-linux-gnu-objdump", *arguments, str(path)], capture_output=True, text=True)
        return "\n".join(line for line in result.stdout.splitlines() if "file format" not in line)

    sections = [argument for name in DATA_SECTIONS for argument in ("-j", name)]
    code = objdump("-drz")
    sizes = [" ".join(line.split()[1:3]) for line in objdump("-h").splitlines()
             if re.match(r"\s*\d+ ", line) and not DEBUG_SECTION_RE.search(line)]
    listing = "\n".join((code, objdump("-s", *sections), objdump("-r", *sections), *sizes,
                         *storage_symbols(objdump("-t"))))
    return hashlib.sha256(listing.encode()).hexdigest(), function_digests(code)


def compile_unit(unit: str) -> Compiled:
    import compile_c

    with tempfile.TemporaryDirectory() as directory:
        output = Path(directory) / "unit.o"
        result = subprocess.run(compile_c.compile_command("us", Path(unit), output),
                                stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        log = result.stdout.decode(errors="replace").replace(directory, "")
        if result.returncode or not output.exists():
            return Compiled(None, {}, log)
        return Compiled(*read_object(output), log)


def wait_until_visible(files: dict[str, str]) -> None:
    deadline = time.monotonic() + VISIBLE_SECONDS
    pending = dict(files)
    while True:
        for name, digest in list(pending.items()):
            try:
                if hashlib.sha256(Path(name).read_bytes()).hexdigest() == digest:
                    del pending[name]
            except OSError:
                pass
        if not pending:
            return
        if time.monotonic() > deadline:
            raise GateError(f"the container does not see the host's {next(iter(pending))}")
        time.sleep(0.25)


def worker(tree: str) -> int:
    import os

    request = json.load(sys.stdin)
    os.chdir(ROOT / tree)
    try:
        wait_until_visible(request["files"])
    except GateError as error:
        print(error, file=sys.stderr)
        return 1
    with ThreadPoolExecutor(request["jobs"]) as pool:
        for unit, compiled in zip(request["units"], pool.map(compile_unit, request["units"])):
            print(json.dumps([unit, *compiled]), flush=True)
    return 0


# ---------------------------------------------------------------- on the host
Compiler = Callable[[Path, list[str]], dict[str, Compiled]]


def container_compiler(root: Path, container: str, jobs: int) -> Compiler:
    """Compiles units of a tree under `root`/build in the toolchain container."""

    def compile_units(tree: Path, units: list[str]) -> dict[str, Compiled]:
        inputs = [path for path in (tree / "include").rglob("*") if path.is_file()]
        inputs += [tree / unit for unit in units]
        request = {"units": units, "jobs": jobs,
                   "files": {path.relative_to(tree).as_posix(): hashlib.sha256(path.read_bytes()).hexdigest()
                             for path in inputs}}
        result = subprocess.run(
            ["docker", "exec", "-i", "-w", "/workspace", container,
             "python3", "scripts/r4_gate.py", tree.relative_to(root).as_posix()],
            input=json.dumps(request), capture_output=True, text=True)
        if result.returncode:
            raise GateError(f"compiling in {container} failed: {result.stderr.strip()[-500:]}")
        rows = [json.loads(line) for line in result.stdout.splitlines()]
        return {unit: Compiled(*compiled) for unit, *compiled in rows}

    return compile_units


@dataclass
class Problem:
    """Why a function's conversion cannot stay."""
    unit: str
    reason: str
    code: str = ""  # the source line a warning quotes


@dataclass
class Candidate:
    """A converted unit: its old source, the edits, and where its functions lie in the old source."""
    source: bytes
    text: bytes
    edits: list[tuple[int, int, str]]
    functions: list[tuple[int, int, str]]  # (begin, end, name)

    def lines(self) -> list[tuple[int, int, str]]:
        """(first line, last line, name) of each function in the new text."""
        edits, shift, position = sorted(set(self.edits)), 0, 0
        found = []
        for begin, end, name in sorted(self.functions):
            bounds = []
            for offset in (begin, end):
                while position < len(edits) and edits[position][1] <= offset:
                    old_begin, old_end, text = edits[position]
                    shift += text.count("\n") - self.source.count(b"\n", old_begin, old_end)
                    position += 1
                bounds.append(self.source.count(b"\n", 0, offset) + 1 + shift)
            found.append((*bounds, name))
        return found


def function_at(lines: list[tuple[int, int, str]], line: int) -> str | None:
    index = bisect.bisect_right([first for first, _, _ in lines], line) - 1
    return lines[index][2] if index >= 0 and line <= lines[index][1] else None


def diagnostics(log: str, unit: str, lines: list[tuple[int, int, str]]) -> dict[tuple[str | None, str], list[str]]:
    """(function, message) -> the source lines quoted with it."""
    found: dict[tuple[str | None, str], list[str]] = {}
    for kind, path, line, message, code in DIAGNOSTIC_RE.findall(log):
        function = function_at(lines, int(line)) if path.strip() == unit else None
        text = f"{kind.lower()}: {' '.join(message.split())}"
        found.setdefault((function, text), []).append(code.strip())
    return found


@dataclass
class Gate:
    """Compares converted units with the unchanged ones.

    `base` and `trial` are copies of the tree. `trial` receives the converted
    headers and units and afterwards holds the last state checked.
    """
    base: Path
    trial: Path
    compile_units: Compiler | None
    baseline: dict[str, Compiled] = field(default_factory=dict)
    written: set[str] = field(default_factory=set)  # units `trial` holds converted

    def write(self, headers: dict[str, bytes], candidates: dict[str, Candidate]) -> None:
        """Bring `trial` to one state of the conversion."""
        for path, text in headers.items():
            (self.trial / path).write_bytes(text)
        for unit in self.written - set(candidates):
            (self.trial / unit).write_bytes((self.base / unit).read_bytes())
        for unit, candidate in candidates.items():
            (self.trial / unit).write_bytes(candidate.text)
        self.written = set(candidates)

    def check(self, headers: dict[str, bytes], candidates: dict[str, Candidate]) -> dict[str, Problem]:
        """Problems by function; a unit's own path stands for what no function explains."""
        units = sorted(candidates)
        missing = [unit for unit in units if unit not in self.baseline]
        if missing:
            self.baseline.update(self.compile_units(self.base, missing))
        self.write(headers, candidates)
        compiled = self.compile_units(self.trial, units) if units else {}
        problems: dict[str, Problem] = {}
        for unit in units:
            problems.update(self.compare(unit, candidates[unit], self.baseline[unit], compiled[unit]))
        return problems

    @staticmethod
    def compare(unit: str, candidate: Candidate, old: Compiled, new: Compiled) -> dict[str, Problem]:
        if old.digest is None:
            return {unit: Problem(unit, "the unit does not compile before the conversion: "
                                        + (" ".join(old.log.split())[:200] or "no message"))}
        problems: dict[str, Problem] = {}
        if new.digest is not None:
            for name in sorted(set(old.functions) | set(new.functions)):
                if old.functions.get(name) != new.functions.get(name):
                    problems[name] = Problem(unit, "it would compile to other code")
        before = diagnostics(old.log, unit, Candidate(candidate.source, b"", [], candidate.functions).lines())
        after = diagnostics(new.log, unit, candidate.lines())
        added = Counter({key: len(quoted) for key, quoted in after.items()})
        added.subtract({key: len(quoted) for key, quoted in before.items()})
        unexplained = ""
        for (function, message), count in added.items():
            if count <= 0:
                continue
            if function is None:
                unexplained = unexplained or message
            else:
                quoted = " ".join(after[function, message][-count:])
                problems.setdefault(function, Problem(unit, f"new {message}", quoted))
        if not problems:
            if unexplained:
                problems[unit] = Problem(unit, f"new {unexplained}")
            elif new.digest is None:
                problems[unit] = Problem(unit, "it would not compile: " + " ".join(new.log.split())[-200:])
            elif new.digest != old.digest:
                problems[unit] = Problem(unit, "its data, section sizes or variable positions would change")
        return problems


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit("usage: r4_gate.py <tree> < request.json (run by scripts/r4_convert.py)")
    sys.exit(worker(sys.argv[1]))
