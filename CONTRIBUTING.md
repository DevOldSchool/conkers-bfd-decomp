# Contributing

Human and AI-assisted contributions follow the same clean-room rules and
acceptance gates. Use `./conker` from the repository root. Read this guide once
per task; consult the [workflow reference](docs/decompilation-workflow.md) for
command details.

## Setup

Run `./conker host-setup` once with Python 3.12 or newer. Host helpers such as
`project_state.py` need the pinned PyYAML; setup installs it, together with the
host-mode test packages, into ignored `build/host-python`, which `./conker`
selects automatically. Setup never changes global Python. `doctor`, matching
readiness and batch verification reject a missing or stale PyYAML before
Docker/build work.

`./conker test` and `verify-batch` run the Python suite in the pinned toolchain
container, which already has every test package. To run the suite directly on
the host instead (as the Mac and Codex cloud setups do), use
`./conker test --host`, `verify-batch --host-tests`, or set
`CONKER_TEST_RUNNER=host`; host mode also requires the full pinned package set
from `host-setup`. A `verify-batch` whose only changes are C, headers,
inventories, the game source map, docs or nonmatching assembly runs just the
matching-relevant test modules; any tooling, asset or build-input change, or
`--full-tests`, runs the full suite (see the
[batch test scope](docs/decompilation-workflow.md#test-scope-for-a-batch)). Host mode skips tests that need the container's MIPS binutils
or asm-differ, so CI always also runs the full suite in Docker. Docker mode
never falls back to the host.

1. For local work, install Docker and run `./conker doctor`.
2. Supply your own reviewed US ROM at `roms/baserom.us.z64`, then run
   `./conker setup --us roms/baserom.us.z64`. Setup checks `config/roms.json`.
3. Follow [bootstrap](docs/bootstrap.md) to establish the raw baseline. Fresh or
   reset cloud executors use [cloud setup and recovery](docs/cloud-matching.md).

US is the active target; EU/PAL does not gate progress. Read [LEGAL.md](LEGAL.md)
for provenance requirements. ROMs, extracted assets and build outputs stay ignored.
Inspect `git status --short` once and preserve unrelated staged and unstaged work.
Use an isolated worktree unless the user directs work on the current checkout;
never share an implementation checkout between workers.

## Match a function

```sh
./conker next --ready
# Replace only the selected GLOBAL_ASM pragma with C at the same position.
./conker finish <work-item-id>
```

Obey the emitted `allowed-edit`, `target-file-dirty`, `source-unit-state`, required
declarations and `post-match-action`. Stop when overlapping ownership is unclear.
Read/claim an issue only when recorded; `issue: none recorded` needs no GitHub lookup.

Confirm the edit succeeded and inspect its diff before running `finish` in a
separate tool call. Shell preparation must stop on failure (`&&` or equivalent);
inspect partial writes before retrying a failed helper. Record the reason for
unchanged rechecks, and count them, compilation repairs and accidental duplicates
separately from new hypotheses.

Use `types.h` aliases (the pinned SDK's `PR/ultratypes.h`) and existing structures;
stock SDK types come from `lib/ultralib` headers such as `PR/os_message.h`, not
local copies. Use reviewed shared game types such as `Vec3f` from
`include/game_vec.h` (included by `game_functions.h`) where they apply. For
incomplete local evidence, use a typed pointer or source-local partial
structure; a local structure is promoted to a shared header only under the
[shared type rules](docs/decompilation-workflow.md#shared-type-definitions)
(identical layout and field names, three or more copies, consistent use), and
promotion never edits a matched body beyond the type name. Resolve unknown types from
project evidence and add concrete required declarations before `finish`. Keep
`sb`/`sh` parameters as `s32` unless existing declarations prove otherwise. Never
copy `M2C_FIELD`/`M2C_UNK`, invent an ABI, add inline or handwritten assembly, or
change assembly, compiler flags, shared tooling or headers to force a match.
A [per-object flag directive](docs/decompilation-workflow.md#per-object-compiler-flags)
needs maintainer approval and recorded raw evidence before any match attempt.
Extra argument homes, conversions or union spills justify reviewing the callee
contract and its caller family. After an approved declaration change, recheck
affected existing matches; a same-source caller sample is not a complete impact audit.

Matched C must also pass the [code rules](docs/code-rules.md): no fixed-offset
casts, unit-local `extern` globals, conflicting definitions of one type name,
fake code or assembly. A byte-identical function that fails one is
`MATCH-PENDING`, kept and reported as open work. New `extern`s follow the R2
ruling in the profile: add the declaration to the owning module's header when
the owner is clear (a pre-approved shared change; until modules have their own
headers that is `include/globals.h`, outside its generated section), otherwise keep it in the unit as R2 debt.
`./conker hoist-externs --apply` later moves agreeing unit-local `extern`s into
`include/globals.h`. Check changed sources with `./conker rules --findings <path>`;
the checker is report-only and does not gate CI.

Use the latest `finish` diagnosis; run `diagnose-diff` only if evidence is stale
or missing. After the initial candidate, the default ceiling is two targeted
manual revisions and one eligible `permute --budget 32` search per distinct
candidate/settings. Permutation requires task permission and an untried supported
transformation that plausibly addresses a purely register-only diff. Classification
alone does not justify search. Honor manual-only restrictions.

Stop after two non-improving revisions unless a concrete new evidence-backed hypothesis and the
task budget justify more. Never repeat an equivalent exhausted search; larger
budgets require evidence or improvement. Exhaustion means `candidate`. When moving
on is authorized, preserve the best candidate with `defer <id> --reason ...`; use `resume` or
`reopen-match` for recovery. See the [manual ledger and sustained workflow](docs/decompilation-workflow.md#sustained-manual-matching).
Carry exhausted hypotheses and task/function budgets across continuations; a lower
score alone does not reset them. Record the expected assembly change and distinguish
real snapshots/cursors from recomputable addresses in the [ledger](docs/decompilation-workflow.md#durable-manual-attempt-ledger).
Immediately [annotate correctness-rejected attempts](docs/decompilation-workflow.md#durable-manual-attempt-ledger)
as invalid with a concrete reason, also recorded in the ledger, before restoring
or deferring. For continued groups, follow [sibling selection and reuse](docs/decompilation-workflow.md#selection-and-reuse).

## Acceptance and integration

- A C match requires US `CURRENT (0)` over the **full registered span** against
  independent raw assembly, plus layout, progress and whitespace gates. Compilation,
  generated candidate assembly and register-insensitive comparisons are not proof.
- `progress/functions.json` owns function matches; `progress/source_units.json`
  owns reviewed boundaries and integration. A function match does not complete its
  source unit. Use supported transactions; never hand-edit inventory or generated
  assembly/progress reports. Progress reports render to ignored `build/progress/`;
  never commit them. See the [progress guide](docs/progress.md).
- Review original object boundaries and every member before source-unit registration.
  Alignment, a standalone build or a matching function does not prove ownership.
  Keep the evidence comment below the include block. Use `withdraw-source-unit` for
  invalidated boundaries, `split-source-unit` when a reviewed raw span proves to
  contain an original object boundary (a completed GAME unit only with
  `--completed-evidence`, which records the split when each half alone equals
  the ROM as a whole object) and `merge-source-units` when adjacent units
  prove to be one original object. See [registration and transitions](docs/decompilation-workflow.md#source-unit-boundaries-and-integration).
- Follow `post-match-action` immediately: integrate when a reviewed raw unit enters
  mixed mode, then again when all members match. After integration run
  `./conker progress check` and `git -c core.whitespace=cr-at-eol diff --check`.
- A focused zero followed by layout failure requires layout recovery. Fix failed
  source/layout before retrying; never rerun an unchanged failed batch. Keep focused
  matching, data/rodata proof and boundary confidence separate. External data mappings
  require checksum-validated ROM evidence and cannot hide an incorrect boundary.
  See [reviewed initialized data](docs/main-private-data.md) for the manifest
  contract and the separate shared-integration scope requirement.
- GAME initialized data is defined in the source unit that owns it, including
  units that still hold `GLOBAL_ASM`, never in a standalone data file or as
  per-function float literals. A unit's `.data` needs a fixed extent
  (`./conker data-owners` reports `ready` or `bounded`, then `placed`; a `bounded` unit also
  defines the globals other units read inside its extent), definitions whose types agree with
  every declaration and use, a `.game_rodata_<unit>_data` INFO placement in
  `config/game/us-rodata.ld` asserting the exact payload, an owner in
  `config/data/us.json` and a row in [unit-owned data](docs/evidence/data-layout/game_unit_data.md).
  `make game-integrated-raw` must then link the GAME data image and verify it
  against the ROM. See the [linked GAME data image](docs/objdiff.md#linked-game-data-image).

Finish each requested group with one clean gate; success is `BATCH_COMPLETE`:

```sh
./conker verify-batch <work-item-id> [<work-item-id>...]
```

For sustained work, follow the [batch schedule](docs/decompilation-workflow.md#builds-and-batch-verification).
Persist pending IDs until clean success and report blocked batches as pending.
[Verified original assembly](docs/decompilation-workflow.md#verified-original-assembly)
can join a batch, but contributes no C matches or completed C source units.

## Asset and build changes

Changes that can affect asset reconstruction require a successful local US
`./conker build --assets` once per completed batch before handoff, commit or PR,
plus the relevant focused tests. This includes texture selectors and packers
(`scripts/texture_*.py`, including `texture_cpu_*`), model helpers used by texture
packing, font/audio packers, encoder contracts, asset layout fragments and shared
build/preparation dependencies that affect reconstruction. This requirement also
applies to fixes in existing asset tooling, not just newly mapped assets.

Record the tested commit, command and byte-identical US ROM result in the PR.
If you lack a ROM, mark this verification pending and arrange for a maintainer
to complete it before merge. Recheck after changes affecting the result.
Default builds, `finish`, `verify-batch` and public PR CI do not establish asset
reconstruction; the main-branch ROM workflow runs after merge. C-only and
documentation-only changes do not need this additional asset gate.

Follow the [asset batch workflow](docs/decompilation-workflow.md#asset-reconstruction-batches)
for new reconstruction coverage and report validation. Batch related edits
before running the full build; do not repeat it after every asset or selector.

## Review and handoff

Before handoff, commit or PR, complete the clean batch for function changes.
Before merge, record the tested commit and local US results in the PR; contributors
without a ROM can ask a maintainer to verify. Public CI checks do not establish
matching or enforce this local ROM evidence. The owner-approved main workflow
verifies the US build after merge. See [CI and review policy](docs/ci.md).

Keep changes narrow, reproducible and independently verified by the maintainer.
For function work,
report function/source, changed files, shared dependency required (yes/no), US
focused diff, whitespace, status (`matched`/`candidate`/`blocked`) and attempts.
For tooling or documentation changes, report the relevant checks instead.
For timed work, report measured matching and end-to-end durations, including final
audit/handoff; follow the [timing rules](docs/decompilation-workflow.md#measuring-improvement).

## Task references

- [Automation](docs/automation.md): bounded runs, saved outcomes, recovery and pilots;
  use it only when the task permits automation.
- [Library reconstruction](docs/library-track.md): prove text, relocations, data/rodata,
  BSS, archive ownership and full-image equality before `retire-library-units`;
  preserve the source evidence.
- [Runtime tracing](docs/runtime-tracing.md): investigate consumers when static evidence
  is insufficient; distinguish positive hits from bounded negative traces.
- [Beta research](docs/beta-evidence.md): correlations are not US match or boundary proof.
- [Documentation index](docs/README.md): asset workflows and other task-specific guides.
