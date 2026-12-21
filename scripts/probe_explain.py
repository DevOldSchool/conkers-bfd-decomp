"""Read-only IDO evidence for a scored probe. No candidate generation or scoring."""
from __future__ import annotations

import difflib
import re
from collections import Counter, defaultdict
from dataclasses import dataclass

import frame_plan
import probe_flow
from probe_report import Instruction, REGISTER, register_map

GPR = ("zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 "
       "s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp s8 ra").split()
WRITE_FIRST = frozenset(("move li lui addiu addi addu add subu sub or and xor nor ori andi xori "
                         "slt slti sltu sltiu sll srl sra sllv srlv srav mflo mfhi "
                         "lb lbu lh lhu lw ld lwc1 ldc1 mfc1").split())


def key(op: str, args: str) -> str:
    """Match simple IDO -S operands with objdump. Never discard memory offsets."""
    args = re.sub(r"\s+", "", args)
    args = re.sub(r"\$(\d+)\b", lambda m: GPR[int(m[1])] if int(m[1]) < 32 else m[0], args)
    args = args.replace("$", "")
    op = {"s.s": "swc1", "l.s": "lwc1", "s.d": "sdc1", "l.d": "ldc1"}.get(op, op)
    if op in ("addu", "subu") and re.fullmatch(r"\w+,\w+,-?\d+", args):
        a, b, n = args.split(",")
        op, args = "addiu", f"{a},{b},{int(n) * (-1 if op == 'subu' else 1)}"
    if op in ("beq", "bne") and re.match(r"\w+,(0|zero),", args):
        op, args = op + "z", args.split(",")[0] + ",?"
    if op.startswith("b") and "," in args:
        args = args.rsplit(",", 1)[0] + ",?"
    return f"{op} {args}".strip()


def insn_key(inst: Instruction) -> str:
    return key(inst.mnemonic, inst.operands)


@dataclass(frozen=True)
class Origin:
    order: int
    source: str


class Listing:
    """Only attribute instructions with a unique simple match in both streams."""

    def __init__(self, asm: list[str], final: list[Instruction]):
        self.matches = {}
        counts = Counter(insn_key(row) for row in final)
        source = ""
        for order, line in enumerate(asm):
            line = line.strip()
            if re.match(r"#\s*\d+\b", line):
                source = " ".join(line[1:].split())[:112]
            if line.endswith(":") and not line.startswith("#"):
                source = ""
                continue
            if not line or line.startswith((".", "#")):
                continue
            fields = line.split(None, 1)
            name = key(fields[0], fields[1] if len(fields) > 1 else "")
            if counts[name] == 1:
                self.matches[name] = None if name in self.matches else Origin(order, source)

    def find(self, row: Instruction) -> Origin | None:
        return self.matches.get(insn_key(row))

    def note(self, row: Instruction) -> str:
        origin = self.find(row)
        return f" | near C {origin.source}" if origin and origin.source else ""


def stack(reference: frame_plan.FramePlan, candidate: frame_plan.FramePlan,
          account: frame_plan.LocalAccount, final: list[Instruction], listing: Listing,
          old: list[str], new: list[str]) -> list[str]:
    """Pair accesses in aligned replacement runs. Motion can shift whole stretches of code."""
    def accesses(plan):
        return {(a.index, a.mnemonic, a.kind, a.register, a.size): a
                for slot in plan.slots if slot.area == "local" for a in slot.accesses}

    groups = defaultdict(list)
    expected = accesses(reference)
    changed = {}
    for tag, i, end, j, stop in difflib.SequenceMatcher(None, old, new, autojunk=False).get_opcodes():
        if tag == "replace" and end - i == stop - j:
            changed.update((j + k, i + k) for k in range(end - i))
    for signature, a in accesses(candidate).items():
        b = expected.get((changed.get(a.index), *signature[1:]))
        if b and b.offset != a.offset:
            groups[a.offset, b.offset].append(a)
    if not groups and candidate.frame_size == reference.frame_size:
        return []
    lines = [f"stack: candidate {candidate.frame_size:#x}, reference {reference.frame_size:#x} "
             "(aligned accesses)"]
    by_offset = {i.offset: i for i in final}
    for (src, dst), rows in sorted(groups.items())[:8]:
        delta = (dst - reference.frame_size) - (src - candidate.frame_size)
        names = [h.name for h in account.homes if account.materialized and
                 (h.offset == src or h.offset < src < h.offset + (h.size or 0))]
        home = "/".join(names) or ("possible spill" if (src & ~3) in account.spill_words
                                   and account.materialized else "unattributed")
        flags = " across call" if any(a.call_crossing for a in rows) else ""
        lines.append(f"  sp+{src:#x} -> sp+{dst:#x} ({home}{flags}, top-relative change {delta:+d} B)")
        for a in rows[:6]:
            offset = a.index * 4
            note = listing.note(by_offset[offset]) if offset in by_offset else ""
            lines.append(f"    +{offset:#x} {a.mnemonic} {a.register}{note}")
        if delta == 0:
            lines.append("    Same distance from frame top. Inspect frame growth before declaration order.")
        elif names:
            lines.append("    Inspect declaration order and scopes above this home. Keep address-taken slots fixed.")
            if delta < 0 and account.materialized and candidate.frame_size == reference.frame_size:
                bottom = min(h.offset for h in account.homes)
                lines.append(f"    Need {-delta} more bytes above this home, "
                             f"{src-bottom} bytes between it and the lowest named home. "
                             "Adding locals alone may grow the frame.")
        elif home == "possible spill":
            lines.append("    Inspect call-crossing expressions and temporary lifetimes below named homes.")
        projected = dst - reference.frame_size + candidate.frame_size
        slot = candidate.slot_at(projected)
        if delta and slot:
            lines.append(f"    Desired top-relative slot overlaps candidate {slot.area} at sp+{slot.offset:#x}.")
    if len(groups) > 8:
        lines.append(f"  {len(groups)-8} further offset pairs omitted")
    return lines


def address_home(row: Instruction, homes: list[frame_plan.NamedHome]) -> str:
    """Resolve an SP address to a unique containing named local, in bytes."""
    if row.mnemonic not in ("addiu", "addi") or row.relocations:
        return ""
    match = re.fullmatch(r"\w+,sp,(\d+)", row.operands)
    if not match:
        return ""
    offset = int(match[1])
    matches = [h for h in homes if h.offset <= offset < h.offset + (h.size or 1)]
    if len(matches) != 1:
        return ""
    home = matches[0]
    return f" ({home.name}+{offset - home.offset:#x} bytes)"


def allocation(old: list[str], new: list[str], final: list[Instruction], listing: Listing,
               homes: list[frame_plan.NamedHome] | None = None) -> list[str]:
    """Trace consistent renames between a definition and its uses in linear order."""
    pairs = register_map(old, new)
    if not pairs:
        return []
    mapping = {a: b for a, b, _ in pairs}
    if (len(mapping) != len(pairs) or len(set(mapping.values())) != len(pairs)
            or len(old) != len(new) or any(REGISTER.sub("R", a) != REGISTER.sub("R", b)
                                          for a, b in zip(old, new))):
        return ["register allocation: mixed changes or conflicting renames, no isolated range inferred"]
    lines = ["register allocation: reference -> candidate, linear spans and possible paths through delay slots"]
    graph = probe_flow.successors(final)
    spans = {}
    for a, b, count in pairs[:8]:
        hits = [i for i, (x, y) in enumerate(zip(old, new))
                if (a, b) in zip(REGISTER.findall(x), REGISTER.findall(y))]
        if not hits:
            continue
        start, end = hits[0], hits[-1]
        first = final[start]
        lines.append(f"  {a} -> {b}, {count} operands at " +
                     ", ".join(f"+{final[i].offset:#x}" for i in hits[:10]))
        mentions = [i for i in range(start, end + 1)
                    if b in REGISTER.findall(new[i]) or a in REGISTER.findall(old[i])]
        writes = [i for i in hits if final[i].mnemonic in WRITE_FIRST
                  and final[i].operands.split(",")[0] == b]
        if writes != [start] or mentions != hits or start == end:
            lines.append("    Multiple definitions, unchanged uses or no clear definition/use pair")
            continue
        spans[a] = (start, end)
        lines.extend(probe_flow.trace(final, start, b, graph))
        calls = sum(row.mnemonic in ("jal", "jalr", "bal") for row in final[start:end])
        lines.append(f"    def {insn_key(first)}{address_home(first, homes or [])}, "
                     f"{calls} lexical call{'s' if calls != 1 else ''}{listing.note(first)}")
        lines.append(f"    last observed use {insn_key(final[end])}{listing.note(final[end])}")
    for a, (start, end) in spans.items():
        b = mapping[a]
        if b in spans and mapping[b] == a and start < spans[b][0] <= end:
            lines.append(f"  overlapping swap {a}/{b}: inspect the two producer expressions, "
                         "their first evaluation order and reuse across the overlap")
    return lines


def scheduling(old: list[str], new: list[str], reference: list[Instruction],
               final: list[Instruction], listing: Listing, baseline: Listing | None = None) -> list[str]:
    """Locate isolated motion and test for order inversion against a stable -S anchor."""
    matcher = difflib.SequenceMatcher(None, old, new, autojunk=False)
    common = {j + n: i + n for i, j, size in matcher.get_matching_blocks() for n in range(size)}
    kept = set(common.values())
    before, after = Counter(old), Counter(new)
    unique = {s: i for i, s in enumerate(old) if before[s] == after[s] == 1}
    result = []
    for j, text in enumerate(new):
        i = unique.get(text)
        if j in common or i is None or i in kept or i == j:
            continue
        crosses = [k for k, v in common.items() if (j - k) * (i - v) < 0]
        if not crosses:
            continue
        row = final[j]
        origin = listing.find(row)
        branches = [k for k in crosses if final[k].branch_target is not None
                    or final[k].mnemonic in ("jr", "jal", "jalr", "bal")]
        source, dest = ("trial", "base") if baseline else ("candidate", "reference")
        result.append(f"schedule: {insn_key(row)} {source} +{row.offset:#x} -> {dest} "
                      f"+{reference[i].offset:#x}, crosses {len(crosses)} aligned rows "
                      f"({len(branches)} control transfer{'s' if len(branches) != 1 else ''}){listing.note(row)}")
        anchors = sorted(crosses, key=lambda k: (k not in branches, abs(common[k] - i)))
        traced = False
        for k in anchors:
            anchor = listing.find(final[k])
            if origin and anchor:
                relation = "after" if origin.order > anchor.order else "before"
                stage = ("order reversed during assembly" if (origin.order-anchor.order)*(j-k) < 0
                         else "order already present before assembly")
                result.append(f"  -S {relation} {insn_key(final[k])} at object +{final[k].offset:#x}, "
                              f"{stage}{listing.note(final[k])}")
                if baseline:
                    base_insn = baseline.find(reference[i])
                    base_anchor = baseline.find(reference[common[k]])
                    if base_insn and base_anchor:
                        reversed_order = (base_insn.order - base_anchor.order) * (i - common[k]) < 0
                        base_stage = "reversed" if reversed_order else "preserved"
                        result.append(f"  base assembler {base_stage} the same pair relative to base -S")
                    else:
                        result.append("  base -S pair ambiguous or absent")
                traced = True
                break
        if not traced:
            result.append("  No unique -S pair, scheduling stage uncertain")
        if len(result) >= 8:
            break
    return result
