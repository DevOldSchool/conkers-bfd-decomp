# Conker decompilation agents

Use `./conker` from the repository root. US is active; EU/PAL does not gate work.
Every tracked US function and data byte matches the ROM. The work now is to name,
type and document the source, and to clear exceptions, without changing a byte.
Read [CONTRIBUTING.md](CONTRIBUTING.md) once per task for source-edit rules and
acceptance requirements. Read the [workflow reference](docs/decompilation-workflow.md)
only as needed. Fresh/reset cloud executors first follow [cloud recovery](docs/cloud-matching.md).

## Changing matched code

1. Run `git status --short` once and preserve existing work. Use an isolated worktree
   unless the user directs the current branch; never share an implementation checkout.
   Stop on unclear overlapping ownership.
2. Find the evidence before you name or type something: SDK headers, ROM strings,
   callers, and the loads and stores in matched code. Record it as the
   [naming ruling](docs/code-rules.md#naming) and the
   [shared type rules](docs/decompilation-workflow.md#shared-type-definitions) ask.
   Leave a thing under its address name when the evidence is only a guess.
3. Make one kind of change at a time and follow
   [change matched C](docs/decompilation-workflow.md#change-matched-c). Renames go in
   their own commits.
4. Check each function the change can reach with `./conker diff <id>`; it must report
   `CURRENT (0)`. A shared header or prototype can move code in every unit that
   includes it.
5. If a function no longer matches, undo the part that moved it. Never alter assembly,
   compiler flags or shared dependencies to force a match, and never edit inventory
   JSON by hand, except `regions.us.symbol` in a rename.

## Matching work

`MATCH-PENDING` functions, and functions reopened by a change or new evidence, follow
the [matching reference](docs/matching-reference.md). It owns selection, attempt
limits, probes, permutation and the attempt ledger.

- For a `MATCH-PENDING` function, read the
  [record of the last pass](docs/evidence/matching/pending_functions_20261225.md) first
  and start only with new evidence.
- `./conker next --ready` selects nothing while every function matches. When it does
  select one, obey `allowed-edit`, `target-file-dirty`, `source-unit-state` and
  `post-match-action`, and read or claim only recorded issues.
- Replace only the target `GLOBAL_ASM` at its current position, inspect the edit's
  diff, then run `./conker finish <id>` in a separate tool call and follow its
  terminal action:
  - `STOP_MATCHED`: follow `post-match-action` (`stop` or `integrate`). Do not repeat
    `progress match` or progress rendering.
  - `FIX_COMPILE`: fix only the reported C/declaration problem, then rerun `finish`.
  - `CONTINUE_MISMATCH`: use the latest diagnosis and saved full diff, make one
    targeted revision within the [attempt limits](docs/matching-reference.md#match-a-function)
    and rerun `finish`. Permutation needs an eligible, untried hypothesis and task
    permission; honor manual-only restrictions.
  - `FIX_INTEGRATION`: fix source/layout before retrying; never rerun an unchanged failure.
  - `BLOCKED_TOOLING`, unavailable required declarations or unapproved shared changes:
    stop and report `blocked`. Terminal actions remain authoritative if the process ends.
- On a stack, frame or float-register residual, follow the
  [diagnosis checklist](docs/matching-reference.md#diagnosis-checklist) and compare
  hypotheses with `./conker probe` before reshaping statements by hand.
- Use `defer <id> --reason <text>` only when moving on is authorized; recover with
  `resume` or `reopen-match`. Never reproduce transactions by hand.
- Keep task reasoning and pending IDs under `build/us/manual-attempts/<task-id>/`.
  Keep model settings unchanged unless requested.

## Acceptance and scope

- Require independent full-span US `CURRENT (0)`, layout, progress and whitespace gates.
  Follow [integration rules](CONTRIBUTING.md#acceptance-and-integration), including
  progress/whitespace checks after integration.
- Finish each group of changed functions with a clean `verify-batch`; success is
  `BATCH_COMPLETE`. Follow the
  [batch schedule](docs/decompilation-workflow.md#builds-and-batch-verification), and
  flush before stopping/handoff/commit/PR or required integration. Persist pending IDs
  until clean success; report blocked batches.
- For changes affecting asset reconstruction, run `./conker build --assets` once
  per completed batch before handoff/commit/PR, following the
  [asset acceptance rules](CONTRIBUTING.md#asset-and-build-changes). Default builds,
  `finish`, `verify-batch` and public PR CI do not verify reconstructed assets.
  Record the tested commit and result; if no ROM is available, report verification
  pending and require a maintainer to complete it before merge.
- Use `diff --watch` only with interactive stdin/stdout; exit before `finish`. Keep the
  container warm across functions; stop it only for requested cleanup or finished work
  with no likely follow-up.
- Consult the workflow for registration, regional aliases and reference caching.
  Use [runtime tracing](docs/runtime-tracing.md) when static evidence is insufficient;
  distinguish positive hits from bounded negative traces.

## Code rules

- Matched C must also read like source: follow the [code-rule profile](docs/code-rules.md).
  A function counts as matched under the rules only when its bytes match and it
  passes every [match] rule (R1 conflicting type definitions, R2 externs, R4
  offsets, R17 fake code, R18 assembly, NOTE an exception note marked
  `MATCH-PENDING`). Byte-identical but failing is
  `MATCH-PENDING`: keep it, report it.
- Run `./conker rules [--findings] <changed sources>` before handoff and report
  both numbers: bytes matched and matched under the rules. Do not introduce new
  R1, R4, R17 or R18 findings; add new `extern`s under the R2 ruling in the
  code-rule profile. A trick that closes a diff is a clue, not the answer.
- Follow the profile's [naming ruling](docs/code-rules.md#naming); it is
  advisory, and renames go in their own commits through the byte gates.
- Globals already in `include/globals.h` need no local `extern`. Hand-added ones
  go outside its generated section. After a batch,
  `./conker hoist-externs --apply` moves new agreeing declarations there; run
  the byte gates afterwards.
- When a style rule and the bytes disagree, keep the bytes and write
  `// RULE-EXCEPTION: <rule>, <reason>`. Rule changes are maintainer rulings,
  recorded in the profile with the checker change in the same commit.
- Write new standalone tools in C where practical; keep existing Python tooling.

## Reporting

Commit inventories and evidence, never rendered `build/progress/` reports. See
[progress reports](docs/progress.md).

Give one brief start update; then report failures, blockers or commands over 60 seconds.
For changes to matched code report the functions/sources, whether a shared header or
prototype changed, the batch result and both `./conker rules` numbers. For matching
work report function/source, changed files, shared dependency (yes/no),
US focused diff, whitespace, status (`matched`/`candidate`/`blocked`) and attempts.
For timed work, follow the [timing and validation-scope rules](docs/matching-reference.md#measuring-improvement).
