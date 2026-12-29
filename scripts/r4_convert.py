#!/usr/bin/env python3
"""Turn fixed-offset accesses into members of the shared structures (rule R4).

R4 forbids reaching an object through a byte pointer and an offset
(`*(s16 *)(arg0 + 0x2A)`). This tool finds which structure of `include/` arrives
in each parameter and local over the whole program, gives the declaration that
type, and rewrites the accesses to members:

1. `r4_facts` reads every unit with the host's clang;
2. `r4_infer` follows the structures through calls, assignments, pointer members
   and the ROM's callback tables;
3. `r4_rewrite` edits the functions with R4 findings, and in other functions the
   uses of what was retyped. A function is left alone when one of its accesses
   to a retyped object has no member, or when it would end with more casts;
4. `r4_gate` compiles copies of all touched units. A conversion stays only when
   each of them gives identical code and data and no new warning.

Without `--apply` nothing in the tree changes: the report lists the conversions
that passed and why the rest is left. The tool adds no structure and no member;
an object no shared structure describes needs one first (see "Shared type
definitions" in docs/decompilation-workflow.md). Identical code does not prove
that a pointer has the right type, so read the result before keeping it.
"""
from __future__ import annotations

import argparse
from collections import Counter, defaultdict
from collections.abc import Callable, Iterator
from concurrent.futures import ProcessPoolExecutor
import contextlib
from dataclasses import dataclass, field
import json
import os
from pathlib import Path
import re
import shutil
import signal
import subprocess
import sys
from typing import NoReturn

import build_jobs
from r4_facts import FactsError, Reader, find_clang, key_function, spell
from r4_gate import Candidate, Gate, GateError, Problem, container_compiler
from r4_infer import (Labels, Program, assignable, load_callback_tables, plan, shared_type_names,
                      structure_names, usable_types)
from r4_rewrite import Conversion, Refused, Result, stale_comments, type_spelling

ROOT = Path(__file__).resolve().parent.parent
WORK = "build/r4-convert"
CHECKER = "build/tools/rules_check"
FINDING_RE = re.compile(r"^(\S+?):(\d+): (\w+): R4 \[match\]", re.MULTILINE)
INCLUDE_RE = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.MULTILINE)
COMMENT_RE = re.compile(r"/\*.*?\*/|//[^\n]*", re.DOTALL)
STORAGE_MARKER = b"hoist-externs: leave"  # headers in view move this unit's variables
PROTOTYPE_RE = re.compile(r"\b(\w+)\s*\(([^;{}]*)\)\s*;")
NEW, OLD = ".r4-new", ".r4-old"  # suffixes of the files --apply prepares; not sources, so no build reads them
ENDING = (signal.SIGINT, signal.SIGTERM, signal.SIGHUP)
EXPANSIONS = 6  # rounds that type callees of a converted pointer
CACHED_UNITS = 6  # parsed units each worker process keeps

# Functions where a review found the inferred type wrong or doubtful. Naming one on the command line tries it again.
HELD_FUNCTIONS = frozenset({
    "action_dialogue_open", "placed_object_update_proximity_tilt", "func_150EEE00",
    "actor_save_platform_matrices", "actor_start_pulsing_tint", "func_1519F48C", "func_151CE6D0",
    "func_150139AC", "swinging_lamp_mesh_event", "func_15105548", "func_15135480", "func_150F739C"})


def log(message: str) -> None:
    print(message, file=sys.stderr, flush=True)


# ---------------------------------------------------------------- worker processes
_reader: Reader | None = None
_conversions: dict[str, Conversion] = {}


def start_worker(directory: Path | None, clang: str, tree: Path) -> None:
    global _reader
    _reader = Reader(directory, clang, tree)


@contextlib.contextmanager
def worker_pool(jobs: int, directory: Path | None, clang: str, tree: Path) -> Iterator[ProcessPoolExecutor]:
    """Workers with a reader each. An error or a signal drops the jobs that have not started."""
    pool = ProcessPoolExecutor(jobs, initializer=start_worker, initargs=(directory, clang, tree))
    try:
        yield pool
    except BaseException:
        pool.shutdown(cancel_futures=True)
        raise
    pool.shutdown()


def read_facts(unit: str):
    try:
        return _reader.facts(unit)
    except FactsError as error:
        return str(error)


@dataclass
class UnitResult:
    functions: dict[str, Result]
    candidate: Candidate


def convert_unit(job: tuple[str, dict[str, str], set[str], bool]) -> tuple[str, UnitResult]:
    unit, assignment, whole, refuse_casts = job
    if unit not in _conversions:
        if len(_conversions) >= CACHED_UNITS:
            _conversions.clear()
        _conversions[unit] = Conversion(_reader.unit(unit))
    conversion = _conversions[unit]
    results = conversion.run(assignment, whole, refuse_casts)
    source = conversion.unit.source
    functions = [(*node["range"][:2], node["name"]) for node in conversion.unit.functions if node.get("range")]
    return unit, UnitResult(results, Candidate(source, conversion.text(results), conversion.edits(results), functions))


# ---------------------------------------------------------------- headers
def parameter_name(text: str) -> str:
    """Name in one parameter of a prototype, or an empty string."""
    pointer = re.search(r"\*\s*(\w+)\s*$", text)
    if pointer:
        return pointer[1]
    words = [word for word in re.findall(r"\w+", text)
             if word not in ("const", "volatile", "register", "struct", "union", "unsigned", "signed")]
    return words[-1] if len(words) > 1 and "*" not in text else ""


def retype_prototypes(text: str, types: dict[str, dict[int, str]]) -> tuple[str, set[str]]:
    """A header with new parameter types, and the functions whose prototype cannot be edited."""
    failed: set[str] = set()

    def rewrite(match: re.Match) -> str:
        name, parameters = match[1], match[2].split(",")
        if name not in types:
            return match[0]
        if "(" in match[2] or max(types[name]) >= len(parameters):
            failed.add(name)
            return match[0]
        for index, spelling in types[name].items():
            old = parameters[index]
            if spell(old).startswith(f"{spelling} *"):
                continue
            indent = re.match(r"\s*", old)[0]
            parameters[index] = f"{indent}{spelling} *{parameter_name(old)}"
        begin, end = match.start(2) - match.start(), match.end(2) - match.start()
        return match[0][:begin] + ",".join(parameters) + match[0][end:]

    return PROTOTYPE_RE.sub(rewrite, text), failed


class Headers:
    """The headers of include/ by path: what each includes, and which structures it can name."""

    def __init__(self, texts: dict[str, bytes]):
        self.texts = texts
        self.defined: dict[str, set[str]] = {}
        self.forward: dict[str, set[str]] = {}
        self.closure: dict[str, set[str]] = {}
        for path, data in texts.items():
            text = data.decode()
            self.defined[path] = structure_names(text)
            self.forward[path] = set(re.findall(r"^(?:struct|union) (\w+);", text, re.MULTILINE))
        for path in texts:
            self.closure[path] = self.reached(texts[path]) | {path}

    def reached(self, text: bytes) -> set[str]:
        """Headers a source includes, directly or not."""
        found: set[str] = set()
        pending = [text]
        while pending:
            for name in INCLUDE_RE.findall(pending.pop().decode(errors="replace")):
                path = f"include/{name}"
                if path in self.texts and path not in found:
                    found.add(path)
                    pending.append(self.texts[path])
        return found

    def spelling(self, path: str, label: str, spelling: str) -> str | None:
        """How a prototype in this header names a structure; None when it cannot."""
        if any(label in self.defined[header] for header in self.closure[path]):
            return spelling
        if any(label in self.forward[header] for header in self.closure[path]):
            return f"struct {label}"
        return None


# ---------------------------------------------------------------- conversion
@dataclass
class Session:
    """The conversion as it stands: what is retyped, and why the rest was given up."""
    program: Program
    labels: Labels
    usable: set[str]
    held: set[str]
    convert: Callable[[list[tuple]], list[tuple[str, UnitResult]]]
    headers: Headers
    sources: dict[str, bytes]  # every unit, also those clang could not read
    assignment: dict[str, str] = field(default_factory=dict)
    whole: set[str] = field(default_factory=set)  # functions whose every access is rewritten
    reasons: dict[str, str] = field(default_factory=dict)  # function -> why it was given up
    results: dict[str, UnitResult] = field(default_factory=dict)

    def __post_init__(self):
        # clang leaves out what it cannot parse, so the gate goes by the text.
        functions = set(self.program.unit_of)
        self.named = {unit: functions.intersection(re.findall(r"\w+", COMMENT_RE.sub(" ", text.decode(errors="replace"))))
                      for unit, text in self.sources.items()}

    # ---- what a change touches
    def retyped_functions(self) -> set[str]:
        """Functions with a retyped parameter."""
        return {key_function(key) for key in self.assignment if key.startswith("P|")}

    def affected(self, keys: set[str] | dict[str, str]) -> set[str]:
        """Units that declare one of the variables or mention one of the functions."""
        functions = {key_function(key) for key in keys if key.startswith("P|")}
        units = {self.program.variable_unit[key] for key in keys}
        return units | {path for path, unit in self.program.units.items() if not functions.isdisjoint(unit.mentions)}

    def drop_keys(self, wanted: Callable[[str], bool]) -> bool:
        gone = [key for key in self.assignment if wanted(key)]
        for key in gone:
            del self.assignment[key]
        return bool(gone)

    def give_up(self, function: str, reason: str) -> bool:
        """Leave a function as it is; whether that changed anything."""
        self.reasons.setdefault(function, reason)
        changed = function in self.whole
        self.whole.discard(function)
        return self.drop_keys(lambda key: key_function(key) == function) or changed

    def give_up_callees(self, function: str, reason: str) -> bool:
        """Restore the parameters of what a function calls: the new types do not suit it."""
        unit = self.program.units[self.program.unit_of[function]]
        callees = unit.calls.get(function, set()) & self.retyped_functions()
        return any([self.give_up(callee, f"its caller {function}: {reason}") for callee in sorted(callees)])

    def give_up_unit(self, unit: str, reason: str) -> bool:
        """Undo everything that touches a unit."""
        facts = self.program.units.get(unit)
        functions = set(facts.functions if facts else ()) | self.named[unit] & self.retyped_functions()
        return any([self.give_up(function, reason) for function in sorted(functions)])

    # ---- rewriting
    def settle(self, refuse_casts: bool = False) -> None:
        """Rewrite, and give functions up, until everything left can be rewritten."""
        pending: set[str] | None = None
        while True:
            units = self.affected(self.assignment)
            units |= {self.program.unit_of[function] for function in self.whole}
            for unit in set(self.results) - units:
                del self.results[unit]
            jobs = [(unit, self.assignment, self.whole, refuse_casts)
                    for unit in sorted(units if pending is None else units & pending)]
            self.results.update(self.convert(jobs))
            refused = {function: result.refused for unit in self.results.values()
                       for function, result in unit.functions.items() if result.refused}
            before, pending, changed = dict(self.assignment), set(), False
            for function, reason in sorted(refused.items()):
                if self.give_up(function, reason) or self.give_up_callees(function, reason):
                    changed = True
                    pending.add(self.program.unit_of[function])
            log(f"  {len(jobs)} units rewritten, {len(refused)} functions refused, "
                f"{len(self.assignment)} variables retyped")
            if not changed:
                return
            pending |= self.affected({key for key in before if key not in self.assignment})
            pending |= {unit for unit, result in self.results.items()
                        if any(function in refused for function in result.functions)}

    def expand(self) -> bool:
        """Retype what a converted pointer is passed to, or comes from, when only its declaration is missing."""
        wanted: dict[str, str] = {}
        for unit in self.results.values():
            for result in unit.functions.values():
                keys = [f"P|{callee}|{index}" for callee, index in result.passed]
                for key in keys + [key for key, _ in result.needed]:
                    label = self.labels.of.get(key)
                    if (label in self.usable and key in self.program.variables and key not in self.assignment
                            and self.program.current(key) is None and assignable(self.program, key)
                            and key_function(key) not in self.reasons and key_function(key) not in self.held):
                        wanted[key] = label
        self.assignment.update(wanted)
        return bool(wanted)

    def rewrite(self) -> None:
        self.settle()
        for _ in range(EXPANSIONS):
            if not self.expand():
                break
            self.settle()
        self.settle(refuse_casts=True)

    # ---- the gate
    def new_headers(self) -> tuple[dict[str, bytes], dict[str, str]]:
        """The headers with new parameter types, and why a function's prototype cannot take them."""
        labels: dict[str, dict[int, str]] = defaultdict(dict)
        for key, label in self.assignment.items():
            if key.startswith("P|"):
                _, function, index = key.split("|")
                labels[function][int(index)] = label
        texts, failed = {}, {}
        for path, old in self.headers.texts.items():
            types: dict[str, dict[int, str]] = {}
            for function in {name for name, _ in PROTOTYPE_RE.findall(old.decode())} & set(labels):
                types[function] = {}
                for index, label in labels[function].items():
                    spelling = self.headers.spelling(path, label, type_spelling(self.program.home[label][0], label))
                    if spelling is None:
                        failed[function] = f"its prototype is in {path}, which does not include {label}"
                    else:
                        types[function][index] = spelling
            text, bad = retype_prototypes(old.decode(), {name: new for name, new in types.items() if name not in failed})
            texts[path] = text.encode()
            failed |= dict.fromkeys(bad, "its prototype cannot be edited")
        return texts, failed

    def candidates(self, headers: dict[str, bytes]) -> dict[str, Candidate]:
        """Converted units, those a new prototype reaches, and those whose storage a changed header can move."""
        retyped = self.retyped_functions()
        changed = {path for path, text in headers.items() if text != self.headers.texts[path]}
        found = {}
        for unit, source in self.sources.items():
            result = self.results.get(unit)
            if (result and result.candidate.text != source or not retyped.isdisjoint(self.named[unit])
                    or changed and STORAGE_MARKER in source and not changed.isdisjoint(self.headers.reached(source))):
                found[unit] = result.candidate if result else Candidate(source, source, [], [])
        return found

    def check(self, gate: Gate) -> None:
        """Give up what does not compile to the same code, until every unit does."""
        while True:
            headers, failed = self.new_headers()
            problems = {function: Problem(self.program.unit_of.get(function, ""), reason)
                        for function, reason in failed.items()}
            candidates = self.candidates(headers)
            problems = problems or gate.check(headers, candidates)
            log(f"  gate: {len(candidates)} units, {len(problems)} problems")
            if not problems:
                return
            blamed = self.blame_callees(problems)
            for name, problem in sorted(blamed.items()):
                function = name if name in self.program.unit_of else None
                if function and (self.give_up(function, problem.reason)
                                 or self.give_up_callees(function, problem.reason)):
                    continue
                if not self.give_up_unit(problem.unit, problem.reason):
                    raise GateError(f"{problem.unit}: {problem.reason}, and nothing in it is converted")
            self.settle(refuse_casts=True)

    def blame_callees(self, problems: dict[str, Problem]) -> dict[str, Problem]:
        """A callee whose new type several callers cannot follow is given up, not its callers."""
        retyped = self.retyped_functions()
        callers: dict[str, list[str]] = defaultdict(list)
        for function, problem in problems.items():
            for callee in set(re.findall(r"\b(\w+)\s*\(", problem.code)) & retyped:
                callers[callee].append(function)
        blamed = dict(problems)
        for callee, functions in callers.items():
            if len(functions) > 1:
                for function in functions:
                    blamed.pop(function, None)
                blamed[callee] = Problem(self.program.unit_of[callee], f"{len(functions)} callers pass another type")
        return blamed


# ---------------------------------------------------------------- report
def findings(tree: Path, checker: Path) -> Counter:
    """R4 findings per (unit, function)."""
    result = subprocess.run([str(checker), "--findings", "src"], cwd=tree, capture_output=True, text=True)
    if result.returncode:
        raise SystemExit(f"error: {checker.name} failed: {result.stderr.strip()[-300:]}")
    return Counter((path, function) for path, _, function in FINDING_RE.findall(result.stdout))


def explain(session: Session, function: str) -> str:
    """Why a function keeps fixed offsets."""
    if function in session.reasons:
        return session.reasons[function]
    if function in session.held:
        return "given up by an earlier review; name it to try again"
    program, reasons = session.program, []
    for key, variable in program.variables.items():
        if variable.function != function or key in session.assignment or not program.accesses.get(key):
            continue
        reasons.append(f"{variable.name}: {session.labels.explain(key)}")
    return "; ".join(reasons) or "its offsets are not on a parameter or local"


def build_report(session: Session, targets: Counter, after: Counter) -> dict:
    program, converted, callers = session.program, [], []
    for path, unit in sorted(session.results.items()):
        for name, result in unit.functions.items():
            if not name or not result.edits:
                continue
            retyped = [{"name": program.variables[key].name, "from": spell(program.variables[key].type),
                        "to": f"{label} *"}
                       for key, label in sorted(session.assignment.items()) if key_function(key) == name]
            row = {"unit": path, "function": name, "retyped": retyped, "accesses": result.accesses,
                   "notes": sorted(set(result.notes)), "findings_left": after[path, name]}
            (converted if retyped or result.accesses else callers).append(row)
    left = [{"unit": path, "function": function, "findings": after[path, function],
             "reason": explain(session, function)}
            for path, function in sorted(targets) if after[path, function]]
    comments = [{"unit": path, "line": line, "names": names, "text": text}
                for path, unit in sorted(session.results.items())
                if unit.candidate.text != unit.candidate.source
                for line, names, text in stale_comments(unit.candidate.source.decode(), unit.candidate.text.decode())]
    return {"findings": {"before": sum(targets.values()), "after": sum(after[key] for key in targets)},
            "converted": converted, "callers": callers, "left": left, "comments": comments}


def print_report(report: dict, everything: bool) -> None:
    for warning in report["warnings"]:
        print(f"WARNING: {warning}")
    path = None
    for row in report["converted"]:
        if row["unit"] != path:
            path = row["unit"]
            print(path)
        changes = [f"{item['name']} {item['from']} -> {item['to']}" for item in row["retyped"]]
        changes += [f"{row['accesses']} accesses"] if row["accesses"] else []
        changes += [f"{row['findings_left']} findings left"] if row["findings_left"] else []
        print(f"  {row['function']}: {'; '.join(changes)}")
        for note in row["notes"]:
            print(f"      {note}")
    if report["callers"]:
        print("changed only where they call a converted function: "
              + ", ".join(row["function"] for row in report["callers"]))
    for row in report["comments"]:
        print(f"comment to check: {row['unit']}:{row['line']}: {', '.join(row['names'])} | {row['text'][:120]}")
    print(f"left ({len(report['left'])} functions):")
    shown = report["left"] if everything else report["left"][:40]
    for row in shown:
        print(f"  {row['unit']}: {row['function']} ({row['findings']} findings): {row['reason']}")
    if len(shown) < len(report["left"]):
        print(f"  ... {len(report['left']) - len(shown)} more (--verbose shows all)")
    before, after = report["findings"]["before"], report["findings"]["after"]
    print(f"r4-convert: {len(report['converted'])} functions converted, R4 findings {before} -> {after}"
          f" in the selected functions; gate {report['gate']}")
    for note in report["notes"]:
        print(f"note: {note}")
    if report["applied"]:
        print(f"written: {len(report['files'])} files. Review them, then run ./conker build, ./conker game-build "
              "and ./conker rules.")
    elif report["files"]:
        print(f"nothing written; --apply changes {len(report['files'])} files")


# ---------------------------------------------------------------- the tree
def copy_tree(root: Path, target: Path) -> None:
    """A private copy of the sources; the other inputs of a compile are links."""
    target.mkdir(parents=True)
    for name in ("src", "include"):
        shutil.copytree(root / name, target / name)
    up = Path(os.path.relpath(root, target))
    for name in ("lib", "asm"):
        (target / name).symlink_to(up / name)


def source_units(tree: Path) -> list[str]:
    return sorted(path.relative_to(tree).as_posix() for path in (tree / "src").rglob("*.c")
                  if not path.name.endswith(".inc.c"))


def files_of(tree: Path) -> dict[str, bytes]:
    return {path.relative_to(tree).as_posix(): path.read_bytes()
            for name in ("src", "include") for path in sorted((tree / name).rglob("*")) if path.is_file()}


@contextlib.contextmanager
def signals(numbers: tuple[signal.Signals, ...], handler) -> Iterator[None]:
    previous = {number: signal.signal(number, handler) for number in numbers}
    try:
        yield
    finally:
        for number, old in previous.items():
            signal.signal(number, old)


def stop(number: int, _frame) -> NoReturn:
    """A handler that ends the run through its `finally` and `except` blocks."""
    raise SystemExit(128 + number)


def beside(path: Path, suffix: str) -> Path:
    return path.with_name(path.name + suffix)


def write_changes(root: Path, before: dict[str, bytes], changes: dict[str, bytes]) -> None:
    """Write all files or none; refuse when the tree is no longer the one that was checked.

    Every new text is first written beside its file, so a full disk stops the run
    before a source changes. The files are then renamed into place, and the old
    ones stay as links until all are, so that undoing needs no space either.
    """
    if files_of(root) != before:
        raise SystemExit("error: src/ or include/ changed during the run; nothing written")
    paths = [root / path for path in sorted(changes)]
    leftover = [str(copy) for path in paths for copy in (beside(path, NEW), beside(path, OLD)) if copy.exists()]
    if leftover:
        raise SystemExit("error: files of a run that was killed; check them, then delete them: " + ", ".join(leftover))
    replaced: list[Path] = []
    lost: list[str] = []
    try:
        for path in paths:
            beside(path, NEW).write_bytes(changes[path.relative_to(root).as_posix()])
            shutil.copymode(path, beside(path, NEW))
            os.link(path, beside(path, OLD))
        for path in paths:
            replaced.append(path)  # first: a signal may arrive right after the rename
            os.replace(beside(path, NEW), path)
    except BaseException as error:
        with signals(ENDING, signal.SIG_IGN):
            for path in replaced:
                try:
                    os.replace(beside(path, OLD), path)
                except OSError:
                    lost.append(path.relative_to(root).as_posix())
        if lost:
            raise SystemExit(f"error: {error!r}; not restored, the old text is beside each in *{OLD}: "
                             + ", ".join(lost)) from error
        if isinstance(error, OSError):
            raise SystemExit(f"error: {error}; nothing written") from error
        raise
    finally:
        with signals(ENDING, signal.SIG_IGN):
            for path in paths:
                with contextlib.suppress(OSError):
                    beside(path, NEW).unlink(missing_ok=True)
                    if path.relative_to(root).as_posix() not in lost:
                        beside(path, OLD).unlink(missing_ok=True)


def remove_stale_runs(directory: Path) -> None:
    """Delete the working copies of runs that were killed."""
    for path in directory.glob("run-*"):
        number = path.name.removeprefix("run-")
        if not number.isdigit():
            continue
        try:
            os.kill(int(number), 0)
        except ProcessLookupError:
            shutil.rmtree(path, ignore_errors=True)
        except OSError:
            pass  # another user's process


def select(filters: list[str], targets: Counter) -> tuple[Counter, set[str]]:
    """Functions with findings that the filters name, and the function names among the filters."""
    if not filters:
        return targets, set()
    paths = {Path(item).as_posix().rstrip("/") for item in filters if "/" in item or item.endswith(".c")}
    names = set(filters) - {item for item in filters if "/" in item or item.endswith(".c")}
    chosen = Counter({(path, function): count for (path, function), count in targets.items()
                      if function in names or any(path == item or path.startswith(item + "/") for item in paths)})
    return chosen, names


def parse_arguments(argv: list[str] | None) -> argparse.Namespace:
    parser = argparse.ArgumentParser(prog="./conker r4-convert", description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("filters", nargs="*", metavar="path|function",
                        help="convert only the functions of these units, directories or names; what they call, "
                             "and what calls them, still changes where a new type needs it")
    parser.add_argument("--apply", action="store_true", help="write the conversions that passed the gate")
    parser.add_argument("--no-compile", action="store_true", help="plan without the byte and warning gate")
    parser.add_argument("--json", action="store_true", help="print the report as JSON")
    parser.add_argument("--verbose", action="store_true", help="list every function that is left")
    parser.add_argument("--skip", action="append", default=[], metavar="FUNCTION", help="leave a function as it is")
    parser.add_argument("--include-type", action="append", default=[], metavar="TYPE",
                        help="use a shared type that is held back by default")
    parser.add_argument("--jobs", type=int, help="parallel workers (default: CONKER_JOBS, else 4)")
    parser.add_argument("--no-cache", action="store_true", help=f"do not keep the facts of each unit in {WORK}/cache (a few MB)")
    arguments = parser.parse_args(argv)
    if arguments.apply and arguments.no_compile:
        parser.error("--apply needs the gate; drop --no-compile")
    if arguments.jobs is None:
        arguments.jobs = build_jobs.job_count()
    if arguments.jobs < 1:
        parser.error("--jobs must be positive")
    return arguments


def run(root: Path, work: Path, arguments: argparse.Namespace, clang: str, checker: Path,
        make_compiler: Callable[[], Callable] | None) -> dict | None:
    """Convert in private copies under `work`; the report, or None when nothing is selected."""
    base, trial = work / "base", work / "trial"
    copy_tree(root, base)
    copy_tree(base, trial)
    before = files_of(base)
    targets, named = select(arguments.filters, findings(base, checker))
    if not targets:
        return None
    notes = [f"{item}: no function with R4 findings" for item in arguments.filters
             if not select([item], targets)[0]]
    warnings: list[str] = []
    units = source_units(base)
    directory = None if arguments.no_cache else root / WORK / "cache"
    log(f"reading {len(units)} units")
    with worker_pool(arguments.jobs, directory, clang, base) as pool:
        facts = []
        for unit, read in zip(units, pool.map(read_facts, units, chunksize=4)):
            if isinstance(read, str):
                notes.append(f"not analysed: {read}")
            else:
                facts.append(read)
                if read.error:
                    notes.append(f"{unit}: clang reads it only partly ({read.error})")
        if directory:
            Reader(directory, clang, base).prune(units)
        try:
            tables = load_callback_tables(root, facts)
        except (ImportError, OSError, ValueError) as error:
            # They alone say which functions receive effect objects. The gate cannot see a wrong type.
            if arguments.apply:
                raise SystemExit(f"error: --apply needs the ROM's callback tables ({error}); nothing written. "
                                 "Run ./conker host-setup and ./conker game-asm first") from error
            tables = None
            warnings.append(f"without the ROM's callback tables ({error}) effect objects are not recognised, "
                            "and some of the types below are wrong for that reason")
        program = Program(facts, shared_type_names(base), tables)
        labels = Labels(program)
        usable = usable_types(program, labels, set(arguments.include_type))
        held = (HELD_FUNCTIONS - named) | set(arguments.skip)
        headers = Headers({path: text for path, text in before.items() if re.fullmatch(r"include/[^/]+\.h", path)})
        session = Session(program, labels, usable, held,
                          lambda jobs: list(pool.map(convert_unit, jobs)), headers,
                          {unit: before[unit] for unit in units})
        session.whole = {function for path, function in targets
                         if function not in held and program.unit_of.get(function) == path}
        session.assignment = plan(program, labels, session.whole, usable)
        log(f"{len(session.assignment)} variables to retype in {len(session.whole)} functions")
        session.rewrite()
        gate = Gate(base, trial, make_compiler() if make_compiler else None)
        if make_compiler:
            session.check(gate)
    new_headers, _ = session.new_headers()
    if not make_compiler:
        gate.write(new_headers, session.candidates(new_headers))
    report = build_report(session, targets, findings(trial, checker))
    changes = {path: text for path, text in files_of(trial).items() if text != before.get(path)}
    if arguments.apply:
        write_changes(root, before, changes)
    return report | {"gate": "passed" if make_compiler else "not run", "applied": arguments.apply,
                     "files": sorted(changes), "notes": notes, "warnings": warnings}


def main(argv: list[str] | None = None) -> int:
    arguments = parse_arguments(argv)
    clang = find_clang()
    if clang is None:
        log("r4-convert needs clang on the host to read the sources (set CONKER_CLANG to its path); nothing done")
        return 1
    checker = ROOT / CHECKER
    if not checker.exists():
        log(f"error: {CHECKER} is missing; run this through ./conker r4-convert")
        return 1
    container = os.environ.get("CONKER_WARM_CONTAINER")
    if not container and not arguments.no_compile:
        log("error: no toolchain container; run this through ./conker r4-convert, or use --no-compile")
        return 1
    compiler = None if arguments.no_compile else lambda: container_compiler(ROOT, container, arguments.jobs)
    remove_stale_runs(ROOT / WORK)
    work = ROOT / WORK / f"run-{os.getpid()}"
    with signals((signal.SIGTERM, signal.SIGHUP), stop):
        try:
            report = run(ROOT, work, arguments, clang, checker, compiler)
        except (GateError, Refused) as error:
            log(f"error: {error}; nothing written")
            return 1
        finally:
            shutil.rmtree(work, ignore_errors=True)
    if report is None:
        log("no selected function has R4 findings")
        return 0
    print(json.dumps(report, indent=1)) if arguments.json else print_report(report, arguments.verbose)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
