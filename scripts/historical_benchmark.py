"""Build a solution-blind, paired US GAME benchmark from two inventory revisions."""
from __future__ import annotations

import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path
import random
import re
import struct
import subprocess

import project_state
import rom_span


ROOT = Path(__file__).resolve().parents[1]
# (minimum bytes, maximum bytes, pairs, inventory state at the later checkpoint)
STRATA = ((24, 52, 3, 'matched'), (56, 96, 4, 'matched'),
          (100, 160, 3, 'matched'), (164, 288, 2, 'matched'),
          (24, 800, 3, 'raw_asm'))


def revision(name):
    return subprocess.check_output(
        ['git', 'rev-parse', '--verify', '--end-of-options', name + '^{commit}'],
        cwd=ROOT, text=True).strip()


def read_at(commit, path):
    return subprocess.check_output(['git', 'show', f'{commit}:{path}'], cwd=ROOT, text=True)


def features(code):
    """Count calls, conditional branches and distinguish switch schedules."""
    words = [w for w, in struct.iter_unpack('>I', code)]
    calls = sum(w >> 26 == 3 or (w & 0xfc00003f) == 9 for w in words)
    branches = sum(w >> 26 in (1, 4, 5, 6, 7, 20, 21, 22, 23) for w in words)
    switches = []
    for i, w in enumerate(words):
        if w & 0xfc1fffff == 8 and (w >> 21) & 31 != 31:
            switches.append(tuple(v >> 26 for v in words[max(i - 6, 0):i]))
    return calls, branches, tuple(switches)


def candidates(snapshot, base):
    def functions(commit):
        return {x['symbol']: x for x in json.loads(read_at(commit, 'progress/functions.json'))['functions']}

    old = functions(snapshot)
    current = functions(base)
    units = json.loads(read_at(base, 'progress/source_units.json'))['source_units']
    sizes = project_state.active_function_sizes(list(current.values()), units, 'us')
    mixed = {unit['source'] for unit in units if unit['integration'] == 'mixed'}
    code, start, _ = rom_span.game_code(ROOT)
    sources = {}
    for name, row in sorted(current.items()):
        before = old.get(name, {})
        src = row.get('source')
        if (row.get('overlay') != 'game' or src not in mixed or before.get('source') != src
                or row.get('issue') or before.get('issue') or before.get('deferred')):
            continue
        raw = before['regions'].get('us', {})
        us = row['regions'].get('us', {})
        size = sizes.get(name, 0)
        if (raw.get('state') != 'raw_asm' or raw.get('symbol') != name or us.get('symbol') != name
                or raw.get('vram') != us.get('vram') or not 0 < size <= 800 or size % 4
                or us['state'] not in {'raw_asm', 'matched'}):
            continue
        if src not in sources:
            sources[src] = set(read_at(snapshot, src).splitlines())
        if project_state.global_asm_pragma(src, name) not in sources[src]:
            continue
        off = int(us['vram'], 0) - start
        if off < 0 or off + size > len(code):
            raise ValueError(f'invalid span for {name}')
        span = code[off:off + size]
        calls, branches, switches = features(span)
        yield dict(id=name, source=src, size=size, calls=calls, branches=branches,
                   switches=switches, state=us['state'], sha256=hashlib.sha256(span).hexdigest())


def allocate(rows, seed, strata=STRATA):
    """Use distinct translation units and blind the operator to later outcomes."""
    rng = random.Random(seed)
    used = set()
    pairs = []
    for low, high, count, state in sorted(strata, key=lambda s: s[3] != 'raw_asm'):
        pool = [r for r in rows if low <= r['size'] <= high and r['state'] == state]
        for _ in range(count):
            available = [r for r in pool if r['source'] not in used]
            rng.shuffle(available)
            for left in available:
                others = [r for r in available if r['source'] != left['source']
                          and r['switches'] == left['switches']]
                if others:
                    break
            else:
                raise ValueError(f'insufficient independent pairs for {low}..{high} bytes ({state})')

            def distance(r):
                return (abs(r['size'] - left['size']) / left['size']
                        + abs(r['calls'] - left['calls']) * .25
                        + abs(r['branches'] - left['branches']) * .1)

            right = min(others, key=distance)
            used.update((left['source'], right['source']))
            pairs.append((left, right))
    rng.shuffle(pairs)
    # Randomize within size pairs, keeping the total byte imbalance small.
    options = []
    for _ in range(1024):
        groups = [pair[::rng.choice((-1, 1))] for pair in pairs]
        cost = sum(abs(sum(a[k] - b[k] for a, b in groups)) / scale
                   for k, scale in [('size', 50), ('calls', 2), ('branches', 4)])
        options.append((cost, groups))
    chosen = rng.choice(sorted(options, key=lambda x: x[0])[:32])[1]
    return [dict({k: v for k, v in r.items() if k != 'state'}, arm=arm, pair=i)
            for i, group in enumerate(chosen, 1) for arm, r in zip('AB', group)]


def summarize(rows, records):
    """One recorded disposition per target. Fail closed on incomplete verification."""
    index = {r['id']: r['arm'] for r in rows}
    if (len(index) != len(rows) or set(index) != set(records['targets'])
            or set(index.values()) != {'A', 'B'}):
        raise ValueError('incomplete or duplicate cohort')
    report = {}
    for arm in ('A', 'B'):
        ids = {s for s in index if index[s] == arm}
        selected = {s: records['targets'][s] for s in ids}
        if not ids or any(v not in ('candidate', 'blocked', 'matched') for v in selected.values()):
            raise ValueError('missing target or unsupported disposition')
        expected = {s for s, v in selected.items() if v == 'matched'}
        verified = set()
        pending = set()
        seconds = records['seconds'][arm]
        if type(seconds) not in (float, int) or not 0 < seconds < float('inf'):
            raise ValueError('invalid elapsed time')
        for b in records['batches'][arm]:
            log = Path(b['log']).read_text()
            if (not b['ids'] or len(set(b['ids'])) != len(b['ids']) or b['returncode'] != 0
                    or log.strip().splitlines()[-1:] != ['AGENT_ACTION: BATCH_COMPLETE']):
                raise ValueError('missing clean batch gate')
            clean = re.findall(r'^Verified batch \(clean\): (.+)$', log, re.M)
            if len(clean) != 1 or clean[0].split() != b['ids']:
                raise ValueError('clean batch membership mismatch')
            for s in b['ids']:
                if s not in expected or s in verified:
                    raise ValueError('unassigned or repeated batch credit')
                finish = Path(records['finish'][s]).read_text()
                if (f'{s}: CURRENT (0)' not in finish.splitlines()
                        or re.findall(r'^AGENT_ACTION: (.+)$', finish, re.M) != ['STOP_MATCHED']):
                    raise ValueError('missing focused or batch evidence for ' + s)
                findings = Path(records['rules'][s]).read_text()
                if not re.search(r'^functions with C bodies \(bytes matched\): [1-9]\d*$', findings, re.M):
                    raise ValueError('missing rules report for ' + s)
                if re.search(r': ' + re.escape(s) + r': R\d+ \[match\]', findings):
                    pending.add(s)
                verified.add(s)
        if expected != verified:
            raise ValueError('pending batch')
        accepted = verified - pending
        counts = Counter(selected.values())
        report[arm] = dict(candidate=counts['candidate'], blocked=counts['blocked'],
                           seconds=seconds, batch_verified=len(verified),
                           batch_per_hour=len(verified) * 3600 / seconds,
                           match_pending=sorted(pending), verified=len(accepted),
                           per_hour=len(accepted) * 3600 / seconds)
    return report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    actions = parser.add_subparsers(required=True, dest='action')
    plan = actions.add_parser('plan')
    plan.add_argument('snapshot')
    plan.add_argument('--base', default='HEAD')
    plan.add_argument('--seed', type=int, required=True)
    result = actions.add_parser('report')
    result.add_argument('plan', type=Path)
    result.add_argument('records', type=Path)
    args = parser.parse_args()
    try:
        if args.action == 'plan':
            snapshot, base = revision(args.snapshot), revision(args.base)
            rows = allocate(list(candidates(snapshot, base)), args.seed)
            output = dict(snapshot=snapshot, base=base, seed=args.seed, rows=rows)
        else:
            output = summarize(json.loads(args.plan.read_text())['rows'], json.loads(args.records.read_text()))
    except (OSError, ValueError, KeyError, project_state.ProjectStateError, subprocess.CalledProcessError) as exc:
        parser.error(str(exc))
    print(json.dumps(output, indent=2))


if __name__ == '__main__':
    main()
