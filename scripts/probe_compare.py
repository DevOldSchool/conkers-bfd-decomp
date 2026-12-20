"""Differential evidence between two explicitly supplied, compiled C variants."""
from __future__ import annotations

import difflib
import re
from dataclasses import dataclass

import frame_plan
import probe_explain
import probe_report


@dataclass
class Snapshot:
    label: str
    score: int
    asm: list[str]
    rows: list[probe_report.Instruction]
    sections: dict[str, probe_report.Section]
    body: str
    plan: frame_plan.FramePlan | None
    account: frame_plan.LocalAccount | None


def compiler_rows(lines: list[str]) -> list[tuple[str, str]]:
    """Keep operands and local control flow, ignoring renumbered IDO labels and comments."""
    labels = {line.strip()[:-1]: f"L{i}" for i, line in enumerate(
        line for line in lines if re.fullmatch(r"\s*\$\d+:\s*", line))}
    source = ""
    result = []
    for line in lines:
        line = line.strip()
        if re.match(r"#\s*\d+\b", line):
            source = " ".join(line[1:].split())[:110]
        if not line or line.startswith(("#", ".")):
            continue
        if line.endswith(":"):
            source = ""
            continue
        fields = line.split(None, 1)
        op = fields[0]
        operands = re.sub(r"\s+", "", fields[1]) if len(fields) > 1 else ""
        if op.startswith("b") or op == "j":
            first, sep, last = operands.rpartition(",")
            operands = first + sep + labels.get(last, last)
        result.append((f"{op} {operands}".strip(), source))
    return result


def changes(old: list[str], new: list[str]):
    for tag, a, b, c, d in difflib.SequenceMatcher(None, old, new, autojunk=False).get_opcodes():
        if tag != "equal":
            yield a, b, c, d


def first_change(stage, old, new, left, right):
    hunk = next(changes(old, new), None)
    if not hunk:
        return f"{stage}: unchanged"
    i, end, j, stop = hunk
    a = left(i) if i < end else "(no instruction)"
    b = right(j) if j < stop else "(no instruction)"
    return f"{stage}: {a} -> {b}"


def expression_lines(body: str) -> list[str]:
    text = frame_plan.C_NOISE.sub(lambda m: "\n" * m[0].count("\n") + " ", body)
    return [" ".join(line.split()) for line in text.splitlines() if line.strip()]


def budget(snap: Snapshot) -> dict[str, int | None]:
    a = snap.account
    if a is None:
        return {}
    other = a.other_words
    return {"local area": a.words, "named": a.named_words, "argument": a.call_arg_words,
            "extra spill": a.extra_spill_words, "alignment": a.alignment,
            "unassigned": other if other is not None and other >= 0 else None}


def temp_lines(base: Snapshot, trial: Snapshot) -> list[str]:
    """Report measured differences separately from source-level hypotheses."""
    old, new = expression_lines(base.body), expression_lines(trial.body)
    edits = list(changes(old, new))
    lines = []
    for i, end, j, stop in edits[:3]:
        before = " ".join(old[i:end])[:130] or "(none)"
        after = " ".join(new[j:stop])[:130] or "(none)"
        lines.append(f"  C edit: {before} -> {after}")
    if len(edits) > 3:
        lines.append(f"  {len(edits)-3} additional C edits omitted")
    left, right = budget(base), budget(trial)
    if not left or not right:
        return lines + ["temporary budget unavailable (missing frame or local data)"]

    def value(n):
        return "?" if n is None else str(n)

    lines.append("stack words, base -> trial: " + ", ".join(
        f"{k} {value(v)}->{value(right[k])}" for k, v in left.items()))
    if base.account.materialized and trial.account.materialized:
        def homes(snap):
            return {(h.name, h.offset - snap.plan.frame_size) for h in snap.account.homes}
        left_homes, right_homes = homes(base), homes(trial)
        for label, diff in (("base", left_homes-right_homes), ("trial", right_homes-left_homes)):
            if diff:
                lines.append(f"  changed {label} homes from top: " + ", ".join(
                    f"{name} {offset:+#x}" for name, offset in sorted(diff)[:10]))
    for snap in (base, trial):
        a = snap.account
        if a.call_arg_statements:
            for st in a.call_arg_statements[:3]:
                lines.append(f"  {snap.label} nested argument words {st.count}: {st.text[:110]}")
        lookup = probe_explain.Listing(snap.asm, snap.rows)
        by_pc = {r.offset: r for r in snap.rows}
        for word in a.spill_words[:5]:
            refs = [access for slot in snap.plan.word_slots(word)
                    for access in slot.accesses if access.kind == "store"]
            for access in refs[:2]:
                pc = 4 * access.index
                note = lookup.note(by_pc[pc]) if pc in by_pc else ""
                lines.append(f"  {snap.label} possible spill sp+{word:#x} from {access.register} at +{pc:#x}{note}")
    x, y = left["unassigned"], right["unassigned"]
    if x is None or y is None:
        lines.append("  Unknown alignment or inconsistent budget, no temporary delta inferred")
    elif x != y:
        span = "one changed C region" if len(edits) == 1 else f"{len(edits)} changed C regions"
        lines.append(f"  Inferred temporary change {y-x:+d} word{'s' if abs(y-x) != 1 else ''} over {span}. "
                     "No individual compiler temporary names available.")
    else:
        lines.append("  No net change in inferred temporary words")
    return lines


def compare(base: Snapshot, trial: Snapshot) -> list[str]:
    result = [f"--- comparison {base.label} -> {trial.label}, probe scores "
              f"{base.score} -> {trial.score} ({trial.score-base.score:+d})"]
    result.extend(temp_lines(base, trial))
    pre, post = compiler_rows(base.asm), compiler_rows(trial.asm)

    def describe(items, i):
        op, source = items[i]
        return f"#{i+1} {op}" + (f" near C {source}" if source else "")
    a, b = [x for x, _ in pre], [x for x, _ in post]
    result.append(first_change("first IDO -S change", a, b,
                               lambda i: describe(pre, i), lambda j: describe(post, j)))
    # A later added label can renumber the target of an early branch.
    def without_labels(ops):
        return [re.sub(r"(?<=[, ])L\d+$", "LABEL", row) for row in ops]
    if a != b:
        raw = next(changes(a, b))
        left, right = without_labels(a), without_labels(b)
        if next(changes(left, right), None) != raw:
            result.append(first_change("first -S change ignoring local destinations", left, right,
                                       lambda i: describe(pre, i), lambda j: describe(post, j)))
    old, new = probe_report.aligned(base.rows, trial.rows, base.sections, trial.sections)
    result.append(first_change("first object change", old, new,
                               lambda i: f"+{base.rows[i].offset:#x} {old[i]}",
                               lambda j: f"+{trial.rows[j].offset:#x} {new[j]}"))
    if old != new:
        result.append(probe_report.summary(probe_report.classify(old, new)))
        listing = probe_explain.Listing(trial.asm, trial.rows)
        mapping = probe_report.register_summary(probe_report.register_map(old, new))
        if mapping:
            result.append(mapping.replace("reference->candidate", "base->trial"))
        for i, end, j, stop in changes(old, new):
            if end - i != stop - j:
                continue
            for n, m in zip(range(i, end), range(j, stop)):
                if (old[n] != new[m] and probe_report.REGISTER.sub("R", old[n]) ==
                        probe_report.REGISTER.sub("R", new[m])):
                    result.append(f"first aligned register change +{base.rows[n].offset:#x} {old[n]} "
                                  f"-> +{trial.rows[m].offset:#x} {new[m]}{listing.note(trial.rows[m])}")
                    break
            else:
                continue
            break
        base_listing = probe_explain.Listing(base.asm, base.rows)
        result.extend(probe_explain.scheduling(old, new, base.rows, trial.rows, listing, base_listing))
    return result
