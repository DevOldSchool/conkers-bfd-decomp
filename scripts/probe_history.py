"""Local, non-authoritative US probe evidence and replay of older manual logs."""
from __future__ import annotations

from collections import Counter, defaultdict
from contextlib import redirect_stdout
import io
import json
from pathlib import Path
import re
import subprocess
import tempfile
import time
import uuid

import matching_history as history


MAX_SOURCE_BYTES = 8 * 1024 * 1024


def directory(root, identifier):
    path = root / "build/us/probe-history" / history.safe_id(identifier)
    history.no_symlinks(root, path)
    return path


def signature(score, frame, lines):
    """Compare changed rows, including their offsets. Ignore context and hunk padding."""
    rows = [line for line in lines if line.startswith(("instruction diff:", "- ", "+ "))]
    if not rows or not rows[0].startswith("instruction diff:"):
        raise ValueError("missing instruction diff")
    if len(rows) == 1 and rows[0] != "instruction diff: identical":
        raise ValueError("incomplete instruction diff")
    return history.sha(json.dumps([score, frame, rows]).encode())


def read_source(root, path):
    history.no_symlinks(root, path)
    if not path.is_file() or path.stat().st_size > MAX_SOURCE_BYTES:
        raise ValueError(f"missing or oversized probe source {path}")
    return path.read_bytes()


def read_batches(root, identifier):
    path = directory(root, identifier)
    batches = []
    for file in path.glob("*.json"):
        history.no_symlinks(root, file)
        data = file.read_bytes()
        batch = json.loads(data)
        if (not isinstance(batch, dict) or batch.get("version") != 1 or batch.get("identifier") != identifier
                or file.stem != history.sha(data) or not isinstance(batch["rows"], list) or not batch["rows"]
                or type(batch["time_ns"]) is not int
                or not all(isinstance(batch[k], str) for k in ("context", "id", "hypothesis", "expected"))
                or (not batch.get("legacy") and not re.fullmatch("[0-9a-f]{64}", batch["context"]))):
            raise ValueError(f"invalid probe record {file}")
        for row in batch["rows"]:
            if (not isinstance(row, dict) or type(row["score"]) is not int or row["score"] < 0
                    or not isinstance(row["diff"], list) or not all(isinstance(s, str) for s in row["diff"])
                    or not isinstance(row["label"], str) or not isinstance(row["frame"], str)
                    or row["signature"] != signature(row["score"], row["frame"], row["diff"])
                    or not re.fullmatch("[0-9a-f]{64}", row["source"])):
                raise ValueError(f"invalid probe evidence {file}")
        batches.append(batch)
    return sorted(batches, key=lambda b: (b["time_ns"], b["id"]))


def store(root, batch, sources):
    path = directory(root, batch["identifier"])
    path.mkdir(parents=True, exist_ok=True)
    for row in batch["rows"]:
        key = row["source"]
        data = sources[key]
        if len(data) > MAX_SOURCE_BYTES or history.sha(data) != key:
            raise ValueError("probe source checksum mismatch")
        file = path / (key + ".c")
        history.no_symlinks(root, file)
        if not file.exists():
            history.write_bytes_atomic(file, data)
        elif file.read_bytes() != data:
            raise ValueError("existing probe snapshot changed")
    data = json.dumps(batch, sort_keys=True).encode()
    file = path / (history.sha(data) + ".json")
    history.no_symlinks(root, file)
    if not file.exists():
        history.write_bytes_atomic(file, data)


def exclusions(root, identifier):
    """Local assessments attach to exact translation units, never residuals."""
    result = {}
    for file in directory(root, identifier).glob("*.invalid"):
        history.no_symlinks(root, file)
        reason = file.read_text()
        if (not re.fullmatch("[0-9a-f]{64}", file.stem) or not reason.strip()
                or len(reason) > 512 or not reason.isprintable()):
            raise ValueError("malformed probe rejection")
        result[file.stem] = reason
    return result


def assess(root, identifier, digest, reason):
    if not re.fullmatch("[0-9a-f]{64}", digest) or not any(
            row["source"] == digest for batch in read_batches(root, identifier) for row in batch["rows"]):
        raise ValueError("expected a recorded full probe source SHA-256")
    base = directory(root, identifier)
    if history.sha(read_source(root, base / (digest + ".c"))) != digest:
        raise ValueError("changed probe snapshot")
    file = base / (digest + ".invalid")
    history.no_symlinks(root, file)
    if reason is None:
        file.unlink(missing_ok=True)
    elif not reason.strip() or len(reason) > 512 or not reason.isprintable():
        raise ValueError("expected a printable reason of 1 to 512 characters")
    else:
        history.write_bytes_atomic(file, reason.encode())


def stats(batches, rejected=()):
    seen = Counter()
    best = None
    idle = 0
    for batch in batches:
        prior = best
        eligible = False
        for row in batch["rows"]:
            seen[row["signature"]] += 1
            if row["source"] in rejected:
                continue
            eligible = True
            if best is None or row["score"] < best["score"]:
                best = row
        if eligible:
            idle = idle + 1 if prior and prior["score"] == best["score"] else 0
    return seen, best, idle


def record(root, identifier, results, hypothesis, expected):
    """One invocation is one experiment, regardless of the number of variants."""
    entry = history.work_item(root, identifier)
    meta, _, _ = history.snapshot(root, entry)
    if not meta["reference_files"]:
        raise ValueError("no unique raw reference for probe history")
    context = meta["context_fingerprint"]
    previous = [b for b in read_batches(root, identifier) if b["context"] == context]
    counts, _, _ = stats(previous)
    sources_seen = {row["source"] for batch in previous for row in batch["rows"]}
    rows, sources = [], {}
    for score, label, frame, data, lines in results:
        key = history.sha(data)
        sources[key] = data
        sig = signature(score, frame, lines)
        if counts[sig]:
            print(f"probe-history: {label}: repeated residual {sig[:12]} ({counts[sig]} prior)")
        if key in sources_seen:
            print(f"probe-history: {label}: repeated compiled source {key[:12]}")
        sources_seen.add(key)
        counts[sig] += 1
        rows.append(dict(score=score, label=label, frame=frame, source=key, diff=lines, signature=sig))
    batch = dict(version=1, identifier=identifier, id=uuid.uuid4().hex, time_ns=time.time_ns(),
                 context=context, hypothesis=hypothesis, expected=expected, rows=rows)
    store(root, batch, sources)
    describe(root, identifier, previous + [batch], "same inputs")


def describe(root, identifier, batches, status, detail=False):
    invalid = exclusions(root, identifier)
    counts, best, idle = stats(batches, invalid)
    excluded = {r["source"] for b in batches for r in b["rows"] if r["source"] in invalid}
    ranking = f"lowest observed {best['score']} (unverified)" if best else "no eligible drafts"
    total = sum(counts.values())
    print(f"probe-history: {identifier} [{status}] {total} variants, {len(counts)} distinct residuals, "
          f"{total - len(counts)} repeats; {ranking}")
    for digest in sorted(excluded):
        print(f"  excluded {digest}: {invalid[digest]}")
    if not batches[0].get("legacy") and idle:
        print(f"  {idle} consecutive batches without score improvement"
              + ("; plateau: review the hypothesis before continuing" if idle >= 2 else ""))
    if detail and best:
        file = directory(root, identifier) / (best["source"] + ".c")
        history.no_symlinks(root, file)
        if history.sha(read_source(root, file)) != best["source"]:
            raise ValueError("changed probe snapshot")
        print(f"  {best['label']} -> {file.relative_to(root)}")
        for sig, n in counts.most_common(3):
            if n > 1:
                examples = [r for b in batches for r in b["rows"] if r["signature"] == sig]
                names = ", ".join(Path(r["label"]).name for r in examples[:3])
                print(f"  {sig[:12]} x{n} (score {examples[0]['score']}): {names}")
        for b in batches[-5:]:
            if b["hypothesis"] or b["expected"]:
                print(f"  {b['id'][:24]}: {b['hypothesis']} (expected: {b['expected']})")


def show(root, identifier, detail=False):
    notes = sorted(recovered_notes(root, identifier))
    for note in notes:
        # Compact output is also part of next --ready. Never emit unprefixed
        # lines from an old ledger into the terminal-action stream.
        lines = note.splitlines()
        if detail and len(note) > 1600:
            saved = directory(root, identifier) / (history.sha(note.encode()) + ".note")
            print(f"historical lead: {lines[0]} (full excerpt: {saved.relative_to(root)})")
        elif detail:
            for line in lines:
                print(f"historical lead: {line}")
        else:
            print(f"historical lead: {lines[0][:220]}")
    if detail:
        for file in sorted(directory(root, identifier).glob("deferred-*.c")):
            check_deferred(root, file)
            print(f"saved checkpoint candidate (historical): {file.relative_to(root)}")
    groups = defaultdict(list)
    for batch in read_batches(root, identifier):
        groups[batch["context"]].append(batch)
    current = None
    if any(not group[0].get("legacy") for group in groups.values()):
        meta, _, _ = history.snapshot(root, history.work_item(root, identifier))
        if meta["reference_files"]:
            current = meta["context_fingerprint"]
    items = list(groups.items())
    for context, group in (items if detail else items[-2:]):
        status = "same inputs" if current == context else "historical " + context[:32]
        describe(root, identifier, group, status, detail)
        if not detail and not group[0].get("legacy") and group[-1]["hypothesis"]:
            print(f"  last hypothesis: {group[-1]['hypothesis'][:160]}")
    if groups or notes:
        print("Probe results are leads only. Check correctness and run finish and all acceptance gates.")


HEADER = re.compile(r"^(\w+): reference frame ", re.M)
SCORE = re.compile(r"^CURRENT \((\d+)\)\s+frame\s+(\S+)\s+(.+\.c)$", re.M)


def replay(source, task, known):
    """Only attribute a diff to an unambiguous scored variant inside this task."""
    if not re.fullmatch(r"[A-Za-z0-9_-]+", task):
        raise ValueError("invalid manual task name")
    base = source / "build/us/manual-attempts" / task
    history.no_symlinks(source, base)
    if not base.is_dir():
        raise ValueError(f"missing manual task {task}")
    found = defaultdict(dict)
    for log in sorted(base.rglob("*.log")):
        history.no_symlinks(source, log)
        if log.stat().st_size > 3_000_000:
            continue
        text = log.read_text(errors="replace")
        ids = HEADER.findall(text)
        scores = SCORE.findall(text)
        if len(ids) != 1 or ids[0] not in known or not scores or text.count("instruction diff:") != 1:
            continue
        # Multi-variant probes print a diff for the winner only.
        winners = re.findall(r"^--- diff of (.+\.c) \(CURRENT (\d+)\):", text, re.M)
        if winners:
            scores = [s for s in scores if (s[2], s[0]) in winners]
        if len(scores) != 1:
            continue
        score, frame, label = scores[0]
        path = source / label
        if ".." in path.parts or not path.is_relative_to(base) or not path.is_file():
            continue
        history.no_symlinks(source, path)
        lines = [s for s in text.split("--- compiler assembly of ")[0].splitlines()
                 if s.startswith(("instruction diff:", "- ", "+ ", "@@ "))]
        try:
            sig = signature(int(score), frame, lines)
        except ValueError:
            continue
        row = dict(score=int(score), frame=frame, label=label, signature=sig, diff=lines)
        found[ids[0], path][sig] = row
    grouped = defaultdict(list)
    for (identifier, path), variants in found.items():
        if len(variants) == 1:
            grouped[identifier].append((next(iter(variants.values())), path))
    return grouped, sum(len(v) > 1 for v in found.values())


def import_task(root, source, task, known):
    grouped, ambiguous = replay(source, task, known)
    total = unique = 0
    for identifier, items in grouped.items():
        rows, sources = [], {}
        for row, path in items:
            data = read_source(source, path)
            row["source"] = history.sha(data)
            sources[row["source"]] = data
            rows.append(row)
        batch = dict(version=1, identifier=identifier, id="legacy-" + task, time_ns=0,
                     context="legacy-" + task, legacy=True, hypothesis="legacy log replay",
                     expected="unknown; source as found, original inputs unverified", rows=rows)
        store(root, batch, sources)
        counts, _, _ = stats([batch])
        total += len(rows)
        unique += len(counts)
        describe(root, identifier, [batch], "legacy " + task)
    print(f"{task}: {len(grouped)} targets, {total} variants, {unique} distinct residuals, "
          f"{total - unique} repeats, {ambiguous} ambiguous paths excluded")
    return set(grouped)


def recovered_notes(root, identifier):
    for path in directory(root, identifier).glob("*.note"):
        history.no_symlinks(root, path)
        data = read_source(root, path)
        if history.sha(data) != path.stem or not data.strip():
            raise ValueError("corrupt recovery note")
        yield data.decode()


def exhaust(root, identifier, hypothesis, reason):
    for value in (hypothesis, reason):
        if not value.strip() or len(value) > 2000 or not value.isprintable():
            raise ValueError("provide a non-empty, single-line hypothesis and reason (max 2000 characters each)")
    save_note(root, identifier, f"exhausted: {hypothesis} — {reason}")
    print(f"{identifier}: exhausted hypothesis recorded; finish assessments unchanged")


def save_note(root, identifier, note):
    path = directory(root, identifier)
    path.mkdir(parents=True, exist_ok=True)
    data = note.encode()
    file = path / (history.sha(data) + ".note")
    history.no_symlinks(root, file)
    history.write_bytes_atomic(file, data)


def check_deferred(root, file):
    data = read_source(root, file)
    if not re.fullmatch(r"deferred-[0-9a-f]{12}-" + history.sha(data) + r"\.c", file.name):
        raise ValueError(f"invalid deferred snapshot {file}")
    return data


def save_deferred(root, key, name, data):
    path = directory(root, key)
    path.mkdir(parents=True, exist_ok=True)
    out = path / name
    history.no_symlinks(root, out)
    if out.exists():
        check_deferred(root, out)
    else:
        history.write_bytes_atomic(out, data)


def checkpoint(root, source, revision, known, entries):
    import diff

    rev = subprocess.check_output(
        ["git", "-C", str(source), "rev-parse", "--verify", "--end-of-options",
         revision + "^{commit}"], text=True).strip()

    def blob(name):
        return subprocess.check_output(["git", "-C", str(source), "show", rev + ":" + name])

    current = {e["symbol"]: e.get("deferred") for e in entries}
    found = set()
    for entry in json.loads(blob("progress/functions.json"))["functions"]:
        key = entry["symbol"]
        deferred = entry.get("deferred")
        if key not in known or not deferred or deferred == current[key]:
            continue
        if deferred.get("candidate_preserved"):
            relative = Path(entry["source"])
            if relative.is_absolute() or ".." in relative.parts or relative.suffix != ".c":
                raise ValueError("invalid checkpoint source")
            data = diff.activate_deferred_candidate(blob(str(relative)).decode(), diff.ROOT / relative, key).encode()
            save_deferred(root, key, f"deferred-{rev[:12]}-{history.sha(data)}.c", data)
        save_note(root, key, f"{rev[:12]} {entry['source']} saved score "
                  f"{deferred.get('current_score')}: {deferred['reason']}")
        found.add(key)
    return found


def recover(root, source, tasks, revision=None, identifier=None):
    """Copy historical evidence only, using the normal validated finish handoff."""
    source = source.resolve()
    if not (source / "build/us").is_dir() and not revision:
        raise ValueError("no US evidence directory in source worktree")
    if source == root.resolve():
        raise ValueError("choose another evidence worktree")
    entries = json.loads((root / "progress/functions.json").read_text())["functions"]
    known = {e["symbol"] for e in entries if "us" in e["regions"]}
    if identifier:
        if identifier not in known:
            raise ValueError("unknown US work item")
        known = {identifier}
    touched = set()
    finishes = probes = blockers = 0
    for task in tasks:
        symbols = import_task(root, source, task, known)
        touched.update(symbols)
        ledger = source / "build/us/manual-attempts" / task / "ledger.md"
        history.no_symlinks(source, ledger)
        if ledger.is_file():
            # Preserve reasoning separately from machine assessments and pending IDs.
            text = ledger.read_text()
            lines = text.splitlines()
            for symbol in symbols:
                # A task can use numbered sections with the ID only in the
                # heading. Include nearby blocker and approval lines as leads.
                hits = {i for i, line in enumerate(lines) if symbol in line}
                for i in sorted(hits):
                    for j in range(i + 1, min(len(lines), i + 6)):
                        if lines[j].startswith("#") or not lines[j].strip():
                            break
                        hits.add(j)
                if hits:
                    excerpt = "\n".join(f"{i + 1}: {lines[i]}" for i in sorted(hits))
                    save_note(root, symbol, f"{task}/ledger.md (historical excerpt)\n" + excerpt)
    if revision:
        saved = checkpoint(root, source, revision, known, entries)
        touched.update(saved)
        blockers = len(saved)
    with tempfile.TemporaryDirectory() as tmp:
        for key in sorted(known):
            if history.history_dir(source, key).is_dir() and history.records(source, key):
                archive = Path(tmp) / (key + ".zip")
                with redirect_stdout(io.StringIO()):
                    history.export_bundle(source, key, archive)
                    history.import_bundle(root, archive)
                finishes += len(history.records(source, key))
                touched.add(key)
            if not (source / "build/us/probe-history" / key).is_dir():
                continue
            for file in directory(source, key).glob("deferred-*.c"):
                save_deferred(root, key, file.name, check_deferred(source, file))
                touched.add(key)
            for batch in read_batches(source, key):
                sources = {}
                for row in batch["rows"]:
                    file = directory(source, key) / (row["source"] + ".c")
                    sources[row["source"]] = read_source(source, file)
                store(root, batch, sources)
                touched.add(key)
                probes += len(batch["rows"])
            local = exclusions(root, key)
            for digest, reason in exclusions(source, key).items():
                if digest not in local:
                    assess(root, key, digest, reason)
            for note in recovered_notes(source, key):
                save_note(root, key, note)
                touched.add(key)
    print(f"Recovered evidence for {len(touched)} targets: {finishes} finish records, "
          f"{probes} recorded probes, {blockers} differing deferrals; no source or inventory changes.")
