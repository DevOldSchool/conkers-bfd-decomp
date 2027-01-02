# Matching reference

How to turn a raw assembly function into matching C, and how to find out why C
that is close does not match. Every tracked US function matches, so
`./conker next` selects nothing until one is reopened. Use this guide for:

- a function that is still `MATCH-PENDING` under the [code rules](code-rules.md)
  (`./conker rules --pending` lists them);
- a function reopened because a change or new evidence broke its match;
- a future EU/PAL target.

Everyday work on matched C is in the [decompilation workflow](decompilation-workflow.md),
which also owns `finish`, shared declarations and types, source-unit boundaries
and batch verification. The rules under
[match a function](#match-a-function) apply to all work in this guide.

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
`reopen-match` for recovery. See the [manual ledger and sustained workflow](#sustained-manual-matching).
Carry exhausted hypotheses and task/function budgets across continuations; a lower
score alone does not reset them. Record the expected assembly change and distinguish
real snapshots/cursors from recomputable addresses in the [ledger](#durable-manual-attempt-ledger).
Immediately [annotate correctness-rejected attempts](#durable-manual-attempt-ledger)
as invalid with a concrete reason, also recorded in the ledger, before restoring
or deferring. For continued groups, follow [sibling selection and reuse](#selection-and-reuse).

## Select and inspect a work item

Use the bounded ready path for ordinary source-local work:

```sh
./conker next --ready
```

It selects the smallest available function, prewarms the toolchain, and emits
the local inventory, issue metadata, allowed source, source-unit state, nearby
declarations, generated assembly, bounded raw US call sites, and an m2c starter.
Treat its `allowed-edit`, `target-file-dirty`, `source-unit-state`, and
`post-match-action` fields as authoritative.

To prioritise one already identified sibling within the task's scope, use:

```sh
./conker next --ready --function <known-work-item-id>
```

`--function` selects only that ID through the usual eligibility, attempt-freshness,
ownership and readiness checks. Unknown, unavailable, deferred, claimed, excluded
or unchanged-failed items fail before toolchain preparation, without fallback.
It does not discover siblings, reopen candidates, reset budgets or expand scope.
Read-only `next --one` modes also accept it; default selection remains by size.

For parallel workers in isolated worktrees, omit sources owned by another worker:

```sh
./conker next --ready --exclude-source src/game/first.c --exclude-source src/game/second.c
```

Each exclusion matches only the exact repository-relative inventory source path,
not a directory, prefix, or glob. It also works with `next --one`, including
`--details`. Selection still validates the project, skips ineligible and unchanged
failed attempts, and emits the same readiness context. If no eligible source
remains, selection fails before toolchain preparation. Exclusions do not claim or
lock files; coordinate source ownership and keep one integrator.

`./conker next` lists the broader queue in ascending US byte size. Use
`./conker next --one --details` only when bounded read-only context is wanted
without prewarming and generating the starter. When the output says
`issue: none recorded`, no GitHub lookup is required.

For an already selected work item, generate a starter directly:

```sh
./conker m2c <work-item-id> > /tmp/<work-item-id>.c
```

The output is a starting point, not type-correct or match evidence. Replace
guessed declarations and placeholder types with project declarations before
testing the candidate.

The command also generates a preprocessed context from `include/types.h` and
the work item's canonical source file, then supplies it to `mips_to_c`. Context
and parser caches remain under ignored `build/m2c/context/` output. Keep private
or partial structures in their owning C file; promote them to a real header only
when recovered cross-source use requires one. This improves starter field names
and type propagation without creating a second maintained copy of declarations.
When the lightweight context extraction cannot handle includes, macros or
conditionals, the wrapper uses the pinned IDO preprocessor with the profile's
actual compiler flags. This follows active conditional branches and included
headers; it does not import disabled candidate bodies. Unknown pragmas that
could affect layout fail closed. A failed recovery reports its reason and
keeps the untyped starter. Inspect this path with
`./conker m2c-context --profile us src/game/<source>.c`.
Context-informed output is still not match evidence.

Context artifacts live under `build/m2c/context/<profile>/`, with a JSON sidecar
recording the extraction method, content hash and any failure. Compiler-backed
context is regenerated on each invocation so header and macro changes cannot
silently reuse old declarations; unchanged content retains the m2c parser cache.

To explicitly use a local fork for host generation:

```sh
CONKER_MIPS_TO_C=/absolute/path/to/m2c-conker/m2c.py ./conker next --ready
```

The wrapper validates that path and uses its package directory for Python
imports. Invalid overrides fail rather than falling back to another generator.
Without an override it retains the pinned cached tool. The call-evidence JSON
records the selected generator path, requested options, Python-source hash,
Git revision when available, and source-context hash. The content hash captures
uncommitted generator changes as well as committed versions.

Call context prefers active declarations in the allowed source, then reviewed
SDK aliases. When those are absent, a unique active definition in the registered
US matched source can supply a scalar/pointer signature despite conflicting
prototypes in unrelated callers. The owning source must agree with its definition;
ambiguous definitions and private types cannot override conflicts. Otherwise the
project declarations must agree. Recovery records the selected evidence in
`build/m2c/calls/<work-item-id>.json`. Local declarations are never overwritten,
and candidates still require the ordinary focused and integration gates.

The pinned `mips_to_c` files are copied into the ignored `build/host-tools/`
cache and run with the existing host Python. This avoids repeated amd64
emulation without installing an additional host dependency. The cache is keyed
by the copied checkout's Git revision; when the locked image predates a pin
update, the wrapper warns and uses the image's revision until the image digest
is updated.

## Focused iteration

In an interactive terminal, a persistent watcher avoids restarting the focused
compiler and differ:

```sh
./conker diff --watch <work-item-id>
```

The watcher detects main versus game-overlay work from the inventory, rebuilds
the candidate after C or header changes, and keeps the previous result for a
three-way comparison. Exit it and run `finish` once for authoritative evidence.
Noninteractive callers receive `AGENT_ACTION: USE_FINISH_LOOP` and should edit
and rerun `finish` instead.

Focused comparison always uses an independently generated raw-assembly object.
The reference map converts canonical C ranges back to raw assembly so a
candidate is never compared with an object compiled from the same source.

To preserve a useful nonzero candidate while advancing the automatic queue,
use the supported deferral flow after agreeing to move past it:

```sh
./conker defer <work-item-id> --reason "<remaining mismatch>"
./conker next --ready

# Restore the candidate later.
./conker resume <work-item-id>
```

`defer` measures and records the current score, preserves the C in a disabled
source block, restores the canonical pragma, and excludes the item from
automatic selection. `resume` restores the candidate byte-for-byte.

An exact focused candidate that fails its reviewed source-unit layout may also
be deferred. This path reruns the exact comparison and layout check, then
archives the candidate source, mixed object, comparison log and fingerprinted
failure receipt under `build/us/deferred-layout/` before restoring assembly.
Only a measured member-offset or extent mismatch permits this recovery;
successful layout, compilation/tool failures and stale evidence do not. The
item remains raw assembly with preserved C, receives no match credit, and must
pass the unchanged `finish` and clean-batch gates after genuine layout recovery.

If a raw item cannot enter the C candidate loop at all (for example, its
registered span is `.word`-only and the starter finds no instructions), use a
separate, reversible blocker transaction after reviewing the evidence:

```sh
./conker block-raw <work-item-id> --reason "<specific tooling or registration blocker>"
./conker next --ready
# Once the underlying blocker is resolved:
./conker unblock-raw <work-item-id>
```

`block-raw` requires an untouched canonical `GLOBAL_ASM`, records the reason,
and changes only the inventory state and derived progress. It does not claim a
match or fabricate a C candidate. Do not use it for a compiling nonzero C
candidate; use `defer` for that case.

Two bounded helpers reduce blind source-shaping work:

```sh
./conker diagnose-diff <work-item-id>
./conker permute <work-item-id> --budget 32
```

`diagnose-diff` works with active and preserved deferred candidates and reports
register-only, operand/constant, control-flow, and missing/extra categories.
For relative branches, classification compares the displacement using validated
instruction/target addresses, so relocation within an object is not an operand
change. Different displacements and absolute jump targets remain differences.
Nonzero results include a five-row excerpt and save the full text and JSON
under `build/us/diff/<work-item-id>/`, using the same comparison evidence.
Reuse the latest `finish` diagnosis when its source and compile inputs are
unchanged. Follow the [manual attempt rules](#match-a-function)
for revision/search budgets, task permission and plateau stopping. Diagnosis is a
search hint, not behavior proof. A focused zero with failed layout needs layout
recovery, not permutation.

`permute` searches deterministic declaration-order and first-assignment
lifetime variants with the pinned compiler. A nonzero best result is written
below `build/us/permute/` while project source remains untouched. An exact
variant is restored to source and immediately sent through `finish`.
Each search initializes its own differ settings. Compiler-rejected variants may
be skipped; scorer failures stop with `BLOCKED_TOOLING` and diagnostic evidence,
preserving any already scored best candidate. If no candidate was scored, the
command reports that explicitly and does not claim a saved best file.
An unchanged nonmatching search reuses its saved result until source or search
settings change.

`permute --stack-shapes` is an opt-in search for a `stack-rows` residual, where
`diagnose-diff` finds only stack-pointer-relative offsets that differ. It tries up
to eight suffix scopes and scalar wrappers without inventing padding, and stops at
the first compiled shape that does not improve. The September 2026 pilot produced no
accepted match.

`permute <work-item-id> --randomized [--seconds N] [--seed S]` is an opt-in
alternative that drives the pinned `decomp-permuter` from the toolchain image
(`/opt/tools/decomp-permuter`, revision in `toolchain/tools.lock.json`) for a
wall-clock bound (default 60 seconds). It builds `build/us/permute/<id>/randomized/`
with `base.c` (the focused candidate expanded by the pinned IDO preprocessor with
other definitions reduced to prototypes), `target.o` (the independent raw reference
object), `compile.sh` (the pinned IDO flags) and `settings.toml`, scores the base
once with the permuter's own metric, then runs its single-threaded randomized
search with `--stop-on-zero --better-only --stack-diffs`. Every output the permuter
reports as improved is rescored with the project's focused asm-differ comparison,
so `best.c` and `search-report.json` keep their `CURRENT` meaning; the permuter's
scores are recorded only as hints. Outputs whose regenerated text differs outside
the target function are rejected, because permutation may change only that
function. An exact rescored output goes through the same host `apply-permutation`,
`finish` and rollback transaction as the deterministic mode; nothing is applied
on a nonzero result. The applied text is pycparser's regeneration of the
preprocessed function (macros expanded, two-space indentation widened to four),
so restyle it afterwards while keeping `finish` at `CURRENT (0)`. An omitted
`--seed` is drawn and recorded in the report; the same seed, seconds, source and
tooling reuse the saved nonmatch like the deterministic search. The mode needs
task permission like any permutation search and does not change the manual
attempt ceilings; a plateaued randomized search is one exhausted hypothesis.

Two options narrow the randomized search:

- `--natural` writes a `[weight_overrides]` table into `settings.toml` that
  switches off the permuter passes whose results review rejects on sight:
  `x ^ 0` and other no-op arithmetic, redundant masks and casts, empty
  statements, empty `if (variable) {}` reads, inserted `if (1)` and
  `do {} while (0)` blocks, self- and duplicate assignments, padding
  declarations, array aliases, statement removal, and retyping of declarations
  the function shares with others (`NATURAL_WEIGHT_OVERRIDES` in
  `scripts/permute.py`). The remaining passes change how the source is written:
  temporaries, expression and statement order, declaration order, local types,
  conditions and assignment forms. With the default weights every exact output
  of the round-30 sweep was one of the rejected forms, so prefer `--natural`
  and still review an exact result against the [code rules](code-rules.md)
  before keeping it.
- `--variant <file>` searches from a saved probe variant (a function body or a
  complete source file, as `probe` accepts) instead of the source's own
  candidate, so a raw item whose best attempt lives under
  `build/us/manual-attempts/` can be searched without `resume`. It is
  search-only: an exact result is saved to `best.c` and reported, exits with
  status 1 and is never applied. `best_source.c` beside it is the whole
  searched source with the best function in place, ready for `probe` or for a
  further `--variant` search from the improved candidate.

### Fast probing

Use `probe` to compare several hypotheses without editing source. Recording
probe results is optional and separate from finish attempts.

```sh
./conker probe <work-item-id> build/us/manual-attempts/<task>/a.c build/us/manual-attempts/<task>/b.c
./conker probe <work-item-id> --layout [<variant.c>]
./conker probe <work-item-id> --diff [--context N] --unit <variant.c>...
./conker probe <work-item-id> --asm <variant.c>
./conker probe <work-item-id> --explain --diff --unit <variant.c>
```

Each variant file holds the function definition, optionally preceded by the
declarations it needs; a file containing `#include` is used as the complete
source. Define the function under its regional symbol or the source's profile
macro alias; a differing work-item ID would not emit the scored symbol. Variants are spliced in memory, compiled with the pinned flags under
`build/us/probe/<symbol>/`, and scored with the same focused asm-differ
comparison as `diff`, in one warm-container pass. The table also reports each
frame size against the reference. `--layout` prints the frame size and every
named local's stack offset read from IDO's `.mdebug` symbols beside the
reference [frame plan](#diagnosis-checklist), aligned by offset from each
side's frame top. When the frames differ it adds a `local-area account:` that
counts the candidate's local words (see the checklist) and ends with a one-line
delta such as `candidate +2 words: 1 named, 1 alignment`.

`--diff` explains the best-scoring variant instead of leaving the residual to a
hand-written objdump script: it prints the target function's instruction diff
against the reference object (`-` reference, `+` candidate, offsets relative to
the function). Branch targets are shown as `.L<n>` labels and each relocation
is folded into its instruction (`%hi(D_x)`, `%call(func_x)`), so one inserted
instruction does not turn every later line into a difference. A load from the
candidate's own `.rodata` or `.data` is named by the word it reads
(`%lo(.rodata:3f800000)`). A summary line counts the differing lines by kind
(`register-only`, `relocation-only`, `branch-target`, `inserted`, `deleted`,
`other`); `branch-target` is a branch that is otherwise identical but lands on
a different instruction, shown with its real target (`.L3 -> +0x1c`). A
`register map` line lists which
reference register became which candidate register and how often: one
consistent rotation (`f0->f2 x3, f18->f0 x3, f2->f18 x3`) is a single
allocation decision, usually the order in which values are first referenced;
scattered pairs are several. A `relocation-only` row is the same instruction
with a different symbol spelling or addend: the alias-symbol case that `finish`
proves through the linked bytes, or a named reference symbol against the
candidate's literal. Such rows also remain under a `CURRENT (0)` score, where
the scorer has already resolved them.

`--unit` reports, for every variant, what it changed besides the target. The
current source is compiled once as it stands and each variant object is
compared with it: other functions are compared position-independently and
without their trailing alignment, with literal loads named by content, so a
function that only moved, or whose literal only moved inside the pool, is
identical. `.rodata`, `.data` and `.bss` are compared by size and bytes;
relocated words (jump-table entries) are left out, because their values move
with the code before their target. Use it with every complete-source variant that
edits a struct, prototype, extern or literal:

- `N other functions identical` is the evidence that a shared edit left the
  unit's matched functions alone;
- `CHANGED`, `missing` or `only in the variant object` rows mean the edit moved
  another function, or that the variant is a stale copy of a source that has
  changed since (regenerate it from the current file);
- `.rodata: size 0x10 -> 0x20; appended words: c61c4000` lists the literal
  words a variant adds. `probe` scores text only, so this line is the cue to
  [map the unit's rodata](#diagnosis-checklist) before `verify-batch`; decode
  the words against the ROM first.

`--asm` prints IDO's own assembly (`cc -S`) for the best-scoring variant, cut
to the target function. Each group of instructions follows a
`# <line> <source text>` comment naming the statement that produced it, and the
listing is the code generator's output before the assembler schedules it:
temporaries appear in the order they were assigned (`$14`, `$15`, `$24`, `$25`,
`$8`... are `t6`, `t7`, `t8`, `t9`, `t0`...), delay slots are not yet filled,
and immediates that the assembler later merges are still separate
instructions. Read it when the final object hides the cause of a residual: a
temporary that is numbered one too high or too low (some earlier expression
used a temporary that left no instruction behind, such as an unfolded constant
or a narrowing conversion), or an instruction that sits on the other side of a
statement boundary. It is evidence about the variant only; there is no such
listing for the reference.

Use `--explain` for diagnostic leads on the lowest-scoring compiled variant.
It combines the reference and candidate object listings with IDO's `-S` output
and, when available, the candidate's `.mdebug` homes.

- **Stack.** The report groups matching access roles in aligned replacement
  runs, including when the frame sizes agree. It gives the candidate and
  expected offsets, the change relative to the frame top, and the relevant
  names or possible spill slots. A zero top-relative change points to frame
  growth. For a displaced home, check the other homes and the temporary word
  budget before adding locals. The local-area account can use the same extra
  alignment compile as `--layout`. Runs with unequal lengths are skipped.
- **Registers.** For consistent isolated renames, follow the candidate's
  definition and last observed use. The report marks overlapping swaps and
  names stack address expressions when a single home contains the offset.
  These are linear instruction ranges. Branches, aliases, implicit clobbers
  and later loop iterations can affect actual liveness.
- **Scheduling.** For unique moved instructions, compare the order relative
  to a common anchor, preferring a crossed branch. An inversion from `-S` to
  the object indicates reordering during assembly. A preserved order puts
  the difference earlier for that pair. Repeated or unmatched instructions
  can leave the stage uncertain. Crossed rows count aligned instructions,
  excluding unmatched rows such as changed relocations.

Source snippets are nearby IDO comments for uniquely identified instructions.
Optimization can move an operation away from its original source line.
Check the full `--asm` and `--diff` before revising C. These diagnostics do
not generate variants or grant credit. Combine `--explain` with `--record`
when testing a new hypothesis, or omit recording for a diagnostic recheck.

The four reports combine (`--diff --unit --asm --explain`) and preserve the
scores. A probe score is search evidence only: apply the chosen body and run
`finish`. One probe batch
counts as one manual revision for the attempt limits; record its hypothesis and
best score in the ledger.

### Comparing hand-written variants

```sh
./conker probe <work-item-id> --compare retained.c trial.c another.c --unit --diff --explain
```

Use the retained C variant as a separate baseline. Each trial and the baseline
compile with the normal probe pipeline against the same target. Only the trials
enter the ranking and optional probe history. A baseline compile failure
stops the comparison. The usual `--unit` report checks each trial against the
current unit. The usual `--diff` and `--explain` still compare the best trial to
the independent reference. Use `--layout` separately.

Each comparison includes three kinds of evidence.

* **Compiler and object differences.** Compare the first instruction edit in
  the IDO `-S` listing with the first change in the assembled function.
  Instruction numbers in the compiler listing are one-based and object
  offsets are relative to the function. If a local destination changes,
  the report can also show the first difference ignoring destination names.
  Check the real branch targets before drawing conclusions. A unique moved
  instruction and anchor can reveal whether assembly reversed their order
  in the baseline, the trial or both.
* **Temporary storage.** Contrast the local-area word budgets with the C edits,
  changed named homes (relative to frame top), expressions containing nested
  calls and candidate spill stores. The alignment measurement can require
  one extra diagnostic compile per input. An unknown measurement is shown as
  `?`. Unassigned words are the inferred remainder after named homes,
  argument temporaries, extra spills and alignment. Change one expression at
  a time to isolate its effect. Changes to several expressions do not identify
  a unique cause. An unchanged total can still hide different lifetimes.
* **Register provenance.** For a consistent rename, `--explain` follows the
  producing instruction to possible reads along direct control-flow edges.
  The report includes delay slots, branch-likely annulment, loop back edges,
  and calls on paths to later uses. An ordinary call stops a caller-saved
  register after the delay slot. A saved register can remain live through a
  call that occurs after its last textual use if a loop goes back to a read.
  These are possible paths. Indirect jumps, implicit operands, unusual calling
  conventions and data-dependent branch feasibility limit the analysis.
  The compiler's internal allocation decisions remain unknown.

### Typed starter and storage checks

Save the output from the one normal selection. Use either that log or an
existing C probe as the input. Review the emitted draft before compiling it.
The tool writes C to stdout and diagnostic leads to stderr. It never edits
the unit or selects a target.

```sh
./conker typed-starter func_A selection.ready --fields arg0 --vector sp180 > draft.c
./conker typed-starter func_A draft.c --array sp94:sp98 --stack sp118:sp14C > grouped.c
./conker typed-starter func_A grouped.c --check --stride cursor=8 --extent colors=3
./conker typed-starter func_A draft.c --advance cursor=8 --stride cursor=8 > stepped.c
```

Choose one evidence-backed change at a time. The examples illustrate the syntax.
Offsets in sp names are hexadecimal. Ranges include both endpoints.
`--stack` builds a padded record from simple declarations and `--array`
requires consecutive elements of one type. `--vector` requires three consecutive
f32 locals. `--fields` combines direct scalar M2C_FIELD accesses and simple
one-field padded views for one base. Check alignment, aliasing, scope, padding
and the callee's actual read/write span. A field view describes only observed
offsets. Do not infer a full object size from its last field. The ready log
already includes call evidence. `--signatures FILE` can supply reviewed active
C declarations for missing calls with one supported signature and consistent
arity. Verify each ABI independently. Context preprocessing retries an IDO
unterminated-quote error on a temporary copy with line comments removed.

Contracts are explicit byte counts. Use the raw instructions to establish the
expected advance and minimum storage. Supply `--element cursor=8` for a pointer
to a reviewed eight-byte structure. `--advance` can convert one simple pointer
`+=` to an integral element count. A contract mismatch or unknown measurement
exits 1 and suppresses the draft. Unsupported rewrites exit 2. These lightweight
checks cover plain declarations, constant advances and simple index additions.
They do not follow arbitrary casts, macros, conditional compilation, alias chains
or control flow. Inspect the full compiled source for later declarations.
Uncontracted warnings, including those printed by `probe --explain`, require
manual review. No diagnostic certifies semantics.

### US IDO idiom controls

Run `./conker ido-lab` to compare nine pairs in `scripts/ido_idioms.c` with the
US compiler flags. `--json` includes the flags, words, call targets and stack
observations. The lab checks the call sequence, instruction equality through
the return delay slot and both frame sizes. The measured expectations live in
`scripts/ido_lab.py`. Inspect any drift before changing them. The pressure
example shrinks from 40 to 32 bytes when a temporary is reused. Across a
branch join both frames are 40 bytes and the words differ. Check the actual
target with `probe --compare` before adopting an idiom.

### uopt and ugen diagnostics

IDO 5.3 assigns registers in two places. The global optimiser (`uopt`) colours
values that live across statements; the code generator (`ugen`) then picks the
scratch temporaries inside each statement. When a residual is only registers,
two diagnostics show which stage chose them and why. Both rebuild their stage
from the toolchain's pinned ido-static-recomp source into ignored
`build/tools/` and check its output byte-identical to the image's. Builds,
`finish` and `probe` never use them, and they are never committed. Start with
`uopt-listing`; once every coloured range agrees with the reference, the rest
is ugen's and `ugen-trace` applies.

#### uopt register-allocation listings

`./conker uopt-listing` shows how uopt chose its registers. It reads uopt's own
listings, not a model of them.

```sh
./conker uopt-listing build          # once per checkout; fetches, builds, verifies
./conker uopt-listing show <id> [--variant FILE] [--name M-8=sum]... [--section units]
./conker uopt-listing show path/to/unit.c --function func_XXXXXXXX
./conker uopt-listing verify [PATH...]
./conker uopt-listing rules PATH...
```

The image's `uopt` aborts in its listing modes because its recompiled C
library stubs `ecvt`/`fcvt` assert. `build` clones the pinned ido-static-recomp
release source on the host. It applies `tools/uopt-listing/ecvt-fcvt.patch` and
builds `uopt` alone in the container into ignored `build/tools/uopt-listing/`.
Then it checks the result. `verify` replays `cc -K -v`'s own uopt and ugen
command lines on the same cfe output with both binaries. It requires the
optimised ucode (`.O`), the ugen output (`.G`) and the assembly (`.s`) to be
byte-identical. The listing binary runs only from a copy of the image
toolchain.

`show` compiles the work item's source with the US flags. Like `probe`, it uses
the deferred candidate or a `--variant`. It passes `-Wo,-l,FILE,-zdbug:5` (live
ranges) and `-zdbug:6` (colouring order) to uopt and keeps both listings under
`build/us/uopt-listing/<symbol>/`. It prints three sections:

- The expression table in bit order. `M`/`P` are frame and parameter
  locations, `R` dedicated registers.
- Live ranges by uopt's priority (`adjsave`), with a recomputation, the
  register (`mem` means memory-resident) and forbidden registers.
- The colouring order, with a priority-order check and the register-choice
  outcome.

`--section units` adds each range's blocks, loop depth, use and store counts and
load/store flags. Names come from the `-g3` symbol table in declaration order.
cfe lays locals out downward from `M-0` in declaration order, and its own
temporaries come after them. Correct a wrong guess with
`--name M-24=temp` (or `-24=temp`, `P4=count`); `--no-guess` keeps raw locations.
Address and literal ranges uopt creates after the table print as `&local`,
`&blockN` (a global) or the literal.

Rules checked by `rules` on 402 procedures in five units:

- Priority holds: the sum over the range's referenced blocks of
  `(uses + stores) × 10^(loop depth − 1)`, minus one move per needed entry load
  and per needed exit store, divided by `n` blocks (referenced plus
  live-through) compressed to `2 + (n − 2) div 4` from `n = 3`. It recomputed
  3345 of 3444 ranges exactly. A further 88 had an entry load uopt judged
  movable (no cost) and 4 were doubled (double precision). Dedicated-register
  values (call results) are not prioritised.
- Order holds per register class. Integer ranges are all coloured before
  floating-point ones. Within a class, constrained ranges go highest priority
  first (781 of 797), and ties go to the lower range number (288 of 288). The
  exceptions follow live-range splits, which add ranges with new priorities.
- Register choice holds only as a default. A range takes the lowest free
  colour in its class (v0, v1, a0–a3, t0–t5; f0, f2, f12–f18) (904 of 1237),
  or its parameter/result hint (151). A range crossing calls often takes a
  callee-saved register (s0–s7, f20–f30) over a free caller-saved one (132),
  48 took a caller-saved register above the lowest free one, and 2 took a
  callee-saved register with no caller-saved one free. The cost comparison
  decides those.

uopt colours only global ranges. When every coloured range already agrees with
the reference, the residual is in ugen's temporaries, not in uopt: work on
expression order and statement shape, not on range priorities, with
`ugen-trace`.

#### ugen temporary traces

`./conker ugen-trace` shows the scratch registers ugen picks inside each
statement: `t6`–`t9`/`t0`–`t5` and `f4`–`f18` temporaries.

```sh
./conker ugen-trace build            # once per checkout; fetches, builds, verifies
./conker ugen-trace show <id> [--variant FILE] [--around N] [--frees] [--cache]
./conker ugen-trace nodes <id> [--variant FILE] [--poison MTYPE]...
./conker ugen-trace rules PATH...
./conker ugen-trace trace FILE.c [--poison MTYPE]   # raw trace only
./conker ugen-trace verify [PATH...]
```

`build` regenerates `ugen.c` from the same pinned ido-static-recomp source as
`uopt-listing` and renames a few of its functions (the free-list, spill, tree,
load-cache and buffer functions). It appends a wrapper for each that calls
`tools/ugen-trace/ugen_trace_runtime.c` around the original, then compiles the
result into ignored `build/tools/ugen-trace/`. Without `UGEN_TRACE` in the
environment, each wrapper only calls the original. `verify` replays `cc -K -v`'s
ugen command line and requires `.G` and `.s` byte-identical to the image ugen's,
with and without tracing. Like the listing uopt, it runs only from a copy of
the image toolchain.

`show` compiles the unit the way the build does, with the `GLOBAL_ASM`
placeholders that asm-processor turns into dummy functions, so node memory is
as in the build. It prints the function's instruction records in ugen's
emission order (before as1 schedules them), each with its final position, and
each temporary with the free list it was taken from. Records are matched to the
final instructions by name, registers and immediate; macros as1 expands (`la`,
`li.s`, `mul`, branches) stay unmatched (`@-`). Against the reference it marks
the first record whose registers differ (`>>`) and two checks:

- **Allocation order**: the free list at the first allocation and the order the
  reference's first allocations imply.
- **Renaming**: if the reference made the same allocations and frees from a
  differently ordered list, its temporaries are a fixed renaming of ours. The
  first record that contradicts the renaming built so far is where the
  structure differs. A divergence before it is only a different starting order.
  Fix the break, not the first mismatch.

A body marked `generated 2 times (spill temporaries)` is one where ugen needed
spill temporaries. It ran its code generator over the procedure once, sized
the temporary area, rewound its instruction buffer and generated the body
again. The free lists are not reset, so the output pass starts with the order
the first pass ended with. Its first temporaries therefore depend on code
anywhere in the function. Score alone can then go up while the structure
improves. func_1503A830 needed a stride change that scored 40 worse before the
next fix brought it from 2265 to 900.

Rules checked by `rules` on 245 procedures in eight units:

- Every temporary is the head of its free list (3647 integer, 2579 float) and
  every free appends at the tail (6234 of 6234). Temporaries are therefore
  handed out in the order they were freed. A statement frees its operands
  before it allocates its result. The integer list starts `t6 t7 t8 t9 t0 t1 t2
  t3 t4 t5` less uopt's registers. The float list starts `f4 f6 f8 f10 f16 f18`
  (245 of 245).
- Some records take a scratch register that never reaches the output:
  `trunc.w.s` takes an integer temporary for a MIPS I rounding sequence that
  as1 drops under `-mips2`, and a block copy takes three. They still rotate the
  list.
- The load cache (`--cache`) holds up to ten recent `lod`/`str` nodes of
  named memory variables, which `load_cse` looks loads up in; a label clears
  it. A store through a pointer (`istr`) never cleared it when the address
  operand's memory type was P (0 of 57). It always cleared it when the type was
  R or Z (279 of 279), and usually when it was M (64 of 68; the four exceptions
  are unexplained).
- ugen's tree nodes live in memory that every procedure reuses. `new_tree` does
  not clear the memory type (node byte +33), so a node that its builder never
  types keeps the type an earlier procedure left at that address (38163 of
  38163 reused nodes). `nodes --poison 0 --poison 1` regenerates the unit with
  every new node typed Z or M and lists the functions whose code changes. In
  projectile_and_linked_trails, two functions stop reloading a pointer local before each store
  through it when the type is M. Earlier functions, asm-processor's dummies
  included, can therefore change a later function's reloads. None of the six
  deferred residuals studied depended on it.
- Node counts: one node per ucode record, including one `loc` per statement,
  `bgnb`/`endb` for a block that declares, and one `comm` in the next function
  for each initialised file-scope definition. Blank lines, prototypes,
  `extern`s and uninitialised definitions add none.

### Recording probe results

Use `--record` on a scored US batch to retain the focused sources, scores,
frames and instruction diffs in ignored `build/us/probe-history/<id>/`.
`--hypothesis` and `--expected` also enable recording. Each invocation counts
as one batch. The separate `--layout` report does not support recording.

```sh
./conker probe <id> --record --unit --diff a.c b.c
./conker probe <id> --hypothesis "scope the cursor" --expected "drop its spill" c.c
./conker matching-history show <id>
./conker matching-history exhaust <id> --hypothesis "scope the cursor" --reason "same spill across both scopes"
```

Use the full compiled-source SHA-256 printed by `probe --explain` or
`matching-history show` to exclude a confirmed incorrect probe. Retain
the reason and raw evidence in the manual ledger too.

```sh
./conker matching-history reject-probe <id> <sha256> --reason "Expected 8 bytes, s32 cursor advances 32"
./conker matching-history restore-probe <id> <sha256>
```

Exclusions apply to that exact translation unit for the target across contexts.
Local history keeps the original rows and repeat counts. Ranking and plateau
tracking ignore rejected sources. An explicit `--compare` control can still
be measured, and its score and hash are reported separately. A different
source with identical instructions remains independently reviewable.
`matching-history recover` copies rejection records with the probe snapshots.

Recording compares every compiled variant, even when `--diff` prints only
the winner. A repeat means the same score, frame, diff classification and
changed instruction rows at the same offsets. Unchanged context lines are
ignored. Identical compiled input source is reported separately. Recording
never skips compilation. Different source semantics or sibling changes can
produce identical target diffs. Inspect `--unit` and the source before reuse.

The comparison uses the finish history's checkout fingerprint, including
the raw reference, declarations, headers and tooling. Two consecutive
batches without a lower best score in that context prompt a plateau review.
This is a diagnostic. The manual attempt limits and correctness rules still
apply across changes of context. `exhaust` preserves a probe hypothesis as a
lead for future sessions. Use `note` for actual finish attempts, especially
when rejecting one as invalid.

### Planning a GAME literal pool or switch table

```sh
./conker rodata-plan <id> --variant build/us/manual-attempts/<task>/candidate.c
./conker rodata-plan <id> --object path/to/saved.o
```

The first form compiles a probe in Docker and compares siblings and sections.
Omit the variant for an active or deferred definition. The object form runs
on the host and cannot compare siblings. Use an unsplit big-endian MIPS REL
object. Both forms require the checksum-validated US ROM.

The planner resolves table words targeting the selected function relative
to its object symbol, pairs HI16/LO16 in relocation order and checks aligned
instruction operands against GAME code. Reviewed pools that occur uniquely
in the candidate can anchor moved subranges. The report lists ROM-equal
ranges, proposed addresses, hashes, changes from reviewed placement and
unresolved instruction sites. A short zero tail can be alignment even when
the next ROM word happens to be zero. Review its extent and ownership.
Unsupported relocations, external cases, conflicting anchors and unequal
payloads can prevent a plan. The report cannot establish ownership, dispatch
bounds or match credit. No linker or manifest edits are applied. Review
shared changes separately and keep the normal finish and integration gates.

### Diagnosis checklist

Check these before reshaping statements:

- Frame size or every stack offset differs: run `probe --layout` and read its
  `local-area account:` before changing expressions. It counts the candidate's
  local area from the top down:
  - **named homes**: every named local takes a home in declaration order from
    the frame top, unused, register-only and `register` ones included, packed
    by natural alignment (aggregates word-aligned). Block-scoped locals count
    too, and sibling blocks do not share space. Homes cost nothing until some
    named local needs memory (address taken, aggregate or stored across a call);
  - **call-arg temps**: each argument expression that contains a call reserves
    one word even when nothing spills: `f(g(x))` costs one, a three-deep chain
    three, and RNG calls passed inline one each. The words are reused across
    statements, so the area holds the largest statement's count, and a spilled
    argument value reuses its word;
  - **spill words** used below the named homes beyond the call-arg temps;
  - **alignment**: one word or none, found by recompiling with an extra unused
    block-scoped `int`;
  - **other uopt temps**: the remainder, which follows code shape. In
    `func_150DE7C0`, a variable array index (`array[i]`) reserved one and
    pointer arithmetic (`*(array + i)`) did not.

  The delta line names the fewest changes that reach the reference's
  local-area word count without moving a home that already lines up with a
  reference access, e.g. `candidate +2 words: 3 call-arg temps, -1 alignment`
  (`func_1508FD38`: split the nested chain into one call per statement) or
  `candidate +2 words: 1 named, 1 alignment` (`func_1503D804`: reuse a
  parameter as the loop index; `func_15153CCC`: pass the literal instead of a
  named copy). Treat it as the next hypothesis to probe, not proof, and
  then probe declaration orders.
- **Frame plan.** `diagnose-diff` prints a `frame-plan:` block whenever the
  diagnosis has stack rows or the frames differ, and `probe --layout` prints the
  same reference plan beside the candidate's `.mdebug` homes. Both come from
  `scripts/frame_plan.py`, which decodes the raw reference words: the prologue
  frame size, the saved registers and their slots, and every sp-relative slot
  classified as incoming-argument home (`arg-in`, at or above the frame size),
  `local`, `saved` or outgoing argument (`arg-out`, below the saved area), with
  its accesses (`&->` address taken, `(delay)` stored in a call's delay slot,
  `call-crossing` reloaded only after a call, `sub-word` byte/halfword access).
  The `inferred:` line applies the IDO -O2 -g3 convention: named locals take
  homes in declaration order from the frame top, unused and register-allocated
  ones included, and call-crossing temporaries are spilled below the lowest
  named home, with one unused alignment word allowed at the bottom. Every word
  at or above an address-taken anchor is a named home. A named local that lives
  across a call is stored exactly like a spilled temporary, so the named count
  is a lower bound: compare the reference's local-area words with the
  candidate's named homes, add real locals (or remove padding) until the
  counts agree, then probe declaration orders. Standalone:
  `python3 scripts/frame_plan.py <work-item-id> [--candidate build/us/.../unit.o]`.
- A float register differs on a rodata constant load: IDO's FP temporaries
  rotate through `$f4`, `$f6`, `$f8`, `$f10`, `$f16` and `$f18`, never `$f12`
  or `$f14`, so `$f12`/`$f14` mean a register-allocated value. An `extern f32`
  symbol is promoted as a global, whereas a float literal competes as a constant
  with different allocation priority. Read the value from the checksum-validated
  ROM and try the literal; owned literals need a reviewed
  `config/game/us-rodata.ld` mapping and
  [data-layout evidence](evidence/data-layout/README.md).
- Only a few register rows remain and nothing structural differs: try one
  bounded `permute` before more manual passes.

After one failed sweep of a hypothesis family, such as statement orders, change
the hypothesis instead of repeating that family.

### Diagnose persistent storage and address near-misses

The [matching conversion audit](evidence/matching/matching_conversion_audit.md) records
storage/address cases worth consulting before retrying a stable frame or
temporary mismatch:

- Preserve source/object hashes, compiler settings, raw span, full diff and
  failed forms. Map each differing stack access; a larger frame need not shift
  every object uniformly.
- Separate loop-carried values and aggregate storage from recomputable
  expressions/addresses. Debug homes can describe pre-optimization storage;
  distinguish them from runtime spills and predict the instruction/home change.
- Test the proposed source exactly, one relation at a time. Equivalent spellings
  can change register allocation; inspect the predicted change as well as score.
  Check control-flow form and declared storage separately: recovering one can
  disturb the other, and identical declared homes do not prove identical frames.
- Retain informative experiments and the best valid candidate under the normal
  ledger/acceptance rules. Never add padding, dummy values, volatile accesses or
  declaration permutations merely to consume bytes or force a frame. Stop when
  source/assembly evidence supports no new hypothesis.

These cases establish a diagnostic method, not a universal allocation formula
or measured throughput guarantee.

### Type audit

A declared type that disagrees with the ROM is a matching lever, and it hides
in units that are otherwise matched. A byte the ROM only reads with `lbu`
cannot be `s8`: with the wrong signedness a stored constant takes its own `li`
and every later temp shifts (`func_15083AC8`). A caller prototype that
contradicts the callee's definition converts arguments differently.
`./conker type-audit` reads the US reference assembly and the C sources
(read-only, no compile) and reports, for each unit that still has unmatched
functions:

```sh
./conker type-audit                              # every unit with unmatched functions
./conker type-audit src/game/actors/actor_spawning_and_shots.c        # one unit
./conker type-audit --write-variants build/us/manual-attempts/<task>/variants
```

- **Struct members and globals against the loads.** `disagree`: every
  same-width load has the other signedness (`lb`/`lh` against `lbu`/`lhu`).
  `unconfirmed`: the same, but every such load is in an unmatched function, a
  deferred candidate or a function whose C casts pointers. `mixed`: most loads
  disagree. `wide-load`: a narrow declaration read by a wider load (a struct
  copied word by word through a register other than `$at` also lands here). `kind`: an
  integer word only ever loaded with `lwc1`. Quiet classes (JSON, or
  `--verbose`): `mixed-agree` (IDO loads `(u8)field` of an `s8` with `lbu`, so
  a cast explains the minority), `placeholder` (a byte array read by wider
  loads) and `indexed-only` (a scalar global read only through an index
  register, which may be a neighbour's negative index).
- **Prototypes against the callee's C definition**: parameter count, scalar
  class and return type; struct pointer names are ignored. A callee with no C
  definition is listed only when units declare it differently.
- **Externs declared differently elsewhere**, with the declaration the loads
  at the symbol's address support.

Each line carries its evidence (load counts and `function@address` sites).
`build/reports/type-audit.json` holds the same findings with a `proposed`
type or prototype; `--write-variants DIR` writes one corrected copy of the
unit per editable finding and `all.c` with all of them, each a complete source
for `./conker probe <id> --unit <variant.c>`.

What it attributes, and what it does not. A global is attributed by address,
so a load of a symbol inside a declared struct or array counts for that
member. A struct member is attributed only through a register whose C type is
known: a pointer parameter of a function with a C definition (a deferred
candidate counts, marked `candidate`), a typed global pointer or array of
structs, a typed pointer member loaded through one of those, or a typed call
result; the type follows register copies, stack homes and constant member
offsets through the function's control flow, and a struct copy through `$at`
is not evidence. It does not attribute loads through locals, through pointer
arithmetic with a variable index, through pointers to scalars, or through a
struct that another unit declares under a different name; the report counts
the loads it left out. SDK types from `lib/ultralib` are opaque.

A finding is a hypothesis: apply it in a variant and keep it only if every
matched function of the unit stays byte-identical (`probe --unit`). Matched
bytes are never traded for declaration agreement.

- A global is retyped in every unit that declares it or not at all, so it
  keeps one type across units.
- A prototype correction that changes a matched caller means the caller was
  matched against the contradicting prototype. Try the other direction under
  the shared-callee rule: give the callee's definition the types its callers
  declare (or the trailing parameters every caller passes), and keep it only
  if the callee and every caller in every unit stay byte-identical. Do not add
  casts at call sites, and do not declare `...` for a callee whose definition
  is not variadic.
- When both sides are held by matched bytes the declaration is pinned: the
  source stays as it is and the case gets a row in
  `config/type-audit-pinned.json`.

Globals declared in a header, such as `include/globals.h`, are audited once and
reported under "Shared headers"; a pinned row for one names the header as its
`unit`.

**Pinned declarations.** Each row of `config/type-audit-pinned.json` names
the `check` (`prototype` or `global`), the `unit`, the `subject`, the
`declared` type, the `supported` type (the callee's definition for a
prototype, the type the ROM loads show for a global) and the `evidence`: the
matched function that changes, or the compile error. The audit reports a
finding with a matching row as pinned, outside the open counts (`--verbose`
and the JSON show it with its evidence), and `--write-variants` skips it. A
row applies only while both the declared and the supported type are the ones
recorded; once either changes the audit lists the row as stale, and it should
be removed. The list covers already-matched code only: a new caller prototype
that contradicts a callee's C definition is still rejected. Two examples from
the list: every ROM load of `D_80041FD8` is `lbu`, but matched `func_8000F248`
needs it `s8` (constant stores, `(u8)` casts at the loads); the definition of
`func_1505E650` takes parameter 2 as `u16`, but its matched callers in six units
need it `s32`.

### IDO source idioms

m2c output reproduces what IDO emitted, not what the programmer wrote. These
rewrites turned stuck deferred candidates into exact matches. Each one names a
matched example to compare against.

- **Strength-reduced loops.** m2c shows a counter plus a byte cursor stepped by
  the element size (`var_s1 += 0xC`). Write the natural indexed loop instead
  (`for (i = 0; i < n; i++)` over `table[i]`), and IDO redoes the reduction
  itself. A dead `or vN,zero,zero` before a pointer-compared loop is the
  eliminated counter of such a loop (`func_1517CFC4`, `func_150227BC`,
  `func_15074980`, `func_1509B704`). Index the actor array by its shared type,
  `D_800CC2D0[i]` (`Actor`, 0x32C bytes), rather than with integer address
  arithmetic (`func_150228E4`).
- **Pointer-range traversal.** A raw `bne` against an end symbol can come from
  an indexed loop over the blocks before it. In `func_15155FD4` and
  `func_1515C158`, `for (i = 0; i < 2; i++)` over 0x1A0-byte blocks matched; the
  end pointer spelled `D_800DCE50+0x340` resolves to `D_800DD190` in `finish`.
  This works only when nothing else in the unit defines that symbol: in
  `func_1518BA90` the end address is a separate `s8` variable and the reloc row
  remains.
- **Guarded do/while.** `if (c) { do { ... } while (c); }` compiles identically
  to `while (c) { ... }`; prefer the `while` form (`func_15048758`,
  `func_15085DA8`). Keep an m2c `goto` loop when the structured form makes IDO
  unroll it: structured search loops with an early `return` are unrolled
  fourfold (`func_1502225C`).
- **Compiler unrolling.** A short scalar prologue followed by a four-store
  `goto` loop is IDO's unrolling of one simple loop, with the remainder peeled
  first. Rewrite it as one loop over the whole range before tuning its schedule.
- **Named pointer in v0.** `lw v0,X(a0)` used as a base, followed by
  `li v0,1` for the return value, comes from a named pointer local
  (`data = state->field_28;`) rather than a chained expression
  (`func_15163B98`; matched siblings `func_151BC580`, `light_effect_joint_test_neutral_expression`).
- **Display-list commands.** `or v1,a0,zero ... addiu a0,a0,8 ... or v0,a0,zero`
  is a GBI-style block on `arg0++` with a `u64`-aligned command union:
  `{ Cmd *command = arg0++; command->words.word0 = ...; } return arg0;`
  (`func_1501A680`, sibling `func_1517EA4C`).
- **Local types and -g3 slots.** Widening an m2c `u8` temporary to `s32` can fix
  register allocation (`func_15113180`). When only byte-local stack offsets
  differ, compare `probe --layout` with the raw offsets and reorder the named
  locals or change their widths (`reins_update`). Declaring the loop pointer
  inside the loop body opens a -g3 scope that keeps stores before the
  induction-variable increments (`bite_blood_clear_points`).

- **Typed members instead of offset casts.** `arg0->count` and
  `*(s16 *)(arg0 + 2)` load the same halfword but are different expression
  trees, and IDO orders the operands of the address arithmetic that uses the
  value differently: with the cast `func_151A7950` kept `addu t3,t2,a2` where
  the reference has `addu t3,a2,t2`, and `func_150A24C0` kept a four-register
  temporary rotation; both match with a struct member (a cast to the struct
  type on a `u8 *` parameter is enough). Convert a candidate's offset casts to
  members of an existing or source-local struct before tuning anything else;
  the [code rules](code-rules.md) require it anyway (R4). A word that the
  reference reads both whole and by bytes is a union of the word and its bytes
  (`Zone.unk_1C`). The same sensitivity makes a rename unsafe: an element
  of a padding array and a scalar member at the same offset are different trees
  too and can change the code. Name a pad member only through the byte gate,
  one struct at a time.
- **Callee declarations.** A residual next to a call is often a wrong
  prototype rather than a wrong statement. A `void` prototype for a callee
  that returns a value moves the caller's values between `v0` and `v1`
  (`func_150C7E00`: `func_1509BFB0` returns `s32` like its twin
  `func_1509BE40`). An `s32` parameter that receives `(s32)&object` builds the
  address in a different register than a pointer parameter (`func_15005818`:
  `lui v0; addiu a2,v0` against `lui a2; addiu a2,a2`, fixed by the
  `void *` third parameter of `func_1512D560`). A manual `& 0xFF` on an
  argument means the parameter is `u8` (`func_151C6A28`). Check every callee
  against its definition, its [twin](#sibling-twins) and
  `./conker declaration-conflicts`; a definition that changes needs every
  caller's object compared (`probe --unit`).
- **Statements that must share a line.** The build is `-g3`: a source-line
  boundary is a scheduling barrier, like the end of a block that declares
  locals. If a variant matches only with two statements on one line, the
  original had a macro there. Write the macro when it recurs
  (`func_15196748`: a ring-buffer advance `index++; if (index == capacity)
  index = 0` at two sites and its reverse at three) or the comma form a matched
  sibling already uses (`func_150DAE70` beside `func_150DB518`). Other functions
  of the same file match with the advance written across lines, so this is
  evidence for one function, not a rule for the construct.
- **Unfolded flag constants.** `x | 0x10 | 0x80 | 0x100 | 0x200` takes one
  temporary per constant even though the assembler merges them into a single
  `ori`. A reference whose temporaries skip numbers around a flag expression
  was written with the constants apart (`sight_create_angle_scales`; `probe --asm` shows
  the separate instructions).
- **Direct re-reads.** m2c names every loaded value. Each named local takes a
  `-g3` home and a register for its whole scope, so a reference that reloads a
  field or global at every use was written with the expression repeated, not
  cached (`func_15114188`, `func_151E7F60` and `func_15084044` match once the
  `entry`, `slot` and `count` locals of their old candidates are gone). The
  reverse also holds: a value the reference keeps in one register across a
  block is a named local.
- **Block-scoped locals.** A local that is really used only inside one branch
  or between two calls belongs in that block; the block end keeps the stores
  before it from moving past it (`func_15075650`: `s32 current`,
  `func_1512B1B8`: `entry` between the load and the call, `func_1515FDA0`:
  `u8 enabled = 1;` in the `else if`). A bare block must declare a local the
  code uses.
- **Packed words.** A word split into fields is written field by field:
  `hi = flags >> 24; mid = flags >> 16;` with a `u8 mid`, and
  `(s16)(flags & 0xFFFF)` for the low half; the mask before the cast decides
  which register holds the word (`func_1511D9E4`).
- **Loops bounded by a parameter.** IDO unrolls `for (i = 0; i < count; i++)`
  only when the bound is the parameter itself, not a local copy; halve or
  adjust the parameter in place (`func_15165C80`: `arg7 = arg7 >> 1;`).

These raw patterns have no known source form yet. Record new hypotheses for
them in the ledger:

- A loaded value lands in `v0` and is then moved to `a0`/`a1` for a call, where
  IDO normally loads it straight into the argument register (`func_151D5E30`,
  `func_150E33CC`, `func_1513C92C` and five near-identical resource-release
  loops). Named and unnamed temporaries, pointer and integer types, K&R
  declarations, dead stores and a shared return variable all leave it unchanged.
- A global's address stays in `v0` for the whole function and `li v0,1` is
  scheduled last. IDO assigns the address to `v1` and loads the constant early,
  or with a named pointer local gives `v0` back to the return value partway
  through (`func_150CB008` and four identical rate-update functions).
- A call result is stored to a named local's home and never read
  (`sw v0,0x18(sp)`): IDO drops the store for every natural form. It survives
  only if the local is read after the join (`func_15007360`, and the same idiom
  in `func_15007558` and `func_15006BEC`).
- A two-table `switch` whose `addiu tN,v0,-<low bound>` sits in the delay slot
  of the range-test branch instead of at the jump-table dispatch
  (`func_15072B44`, raw `func_15031FC8`; both switch on the `u16` at +0x84).
  Operand types, wrappers, default position and optimisation flags leave the
  subtract at the dispatch.
- A `u16` load kept in a compiler temporary and used twice, as high and low
  byte (`lhu t6; andi t7,t6,0xFF00; sra t8,t7,8; sb t8; sb t6`): every C form
  tried puts the value in `v0`/`v1` (`func_151564F8`, `func_1513DB00`).
  `func_15130A9C` had the same residual and matched with the low byte written
  first and masked: `preset = modes & 0xFF; combine = (modes & 0xFF00) >> 8;`.
- A leaf function colours its values in order of first reference, so a
  parameter that must take the earlier register has to be referenced before
  the statement that the reference emits first (`func_1505A3A8`: `arg3` before
  `arg2 *= ...`). Only a dead read or once-used copies do that so far.

## Game reference assembly and work registration

The US profile has reviewed raw-assembly boundaries for the complete
decompressed game overlay:

```sh
./conker game-asm
```

Generated output is ignored under `reference/game/<profile>/asm/`. These splits
make the assembly manageable; they do not by themselves add C sources, match
evidence, or original source-unit boundaries.

For game work, `m2c` first reuses an existing ROM-derived split and then a
validated raw per-function block under `asm/nonmatchings/`. It prepares the
complete game reference only when neither exists. `game-m2c` and `game-diff`
remain compatibility aliases.

Review US proposals before registering a function:

```sh
./conker game-index
./conker register-game \
  --id <work-item-id> \
  --us <us-symbol> \
  --source src/game/<source>.c
```

Use `./conker register-main` for a reviewed main-executable function.
`game-index` is a shortlist, not match evidence. Function registration creates
a work item but does not claim that one function equals one original source
file.

When a registered game span is found to contain a second routine that the
accepted C already defines separately (typically an unreferenced `jr $ra; nop`
stub after the parent's own epilogue), add the canonical `func_<vram>` label to
`config/symbols/game-us.txt`, regenerate the reference, and split the span:

```sh
./conker split-game-function --parent <parent-id> --id <new-id> --us <new-symbol>
```

The regenerated reference must partition the parent span exactly at the new
symbol. The new member joins the parent's source unit as raw ASM, the parent
span shrinks to the split point and a matched parent loses its evidence; rerun
`finish` for both. Record the reasoning in an evidence note, as in
[the return-stub splits](evidence/boundaries/game/mapping/game_unreferenced_return_stub_splits.md).

Some early registrations kept the parent's pre-split size after the stub was
registered, so the parent's span overlaps the next unit member and `finish`
reports that member spans are not contiguous. Correct the parent with:

```sh
./conker correct-game-span <parent-id>
```

The corrected span ends where the next registered member starts and must equal
the parent's label in the regenerated reference; a matched parent loses its
evidence until `finish` re-proves it.

After a default build, locate the first differing word with (add `--assets`
for the reconstructed-assets output):

```sh
./conker first-diff
```

## Sustained manual matching

Use this workflow for an authorized continuing group of functions. Keep the
normal `next --ready`, source ownership, immediate `finish`, and transactional
`defer`/`resume` rules. It does not authorize broader scans, tooling changes,
shared declarations, model changes, or concurrent writers in one checkout.

### Selection and reuse

Prefer a short registered span with a concrete hypothesis: a successful sibling
pattern, an evidence-backed declaration/type correction, or an identifiable
expression/lifetime mismatch. Do not rank solely by `CURRENT`: a small register
mismatch may resist many changes, while a larger structural mismatch may have
a direct fix. Refresh diagnostics when relevant inputs have changed.

For a family-wide hypothesis (one mechanical rewrite that may fit many
deferred candidates), run a [transform sweep](#transform-sweeps) before
reshaping items by hand.

After a match, make at most one bounded sibling lookup within scope. Record a
concrete ASM/ABI hypothesis and prioritise an eligible result with
`next --ready --function <id>`; untouched-only tasks require an untouched sibling.
If rejected, record the blocker and return to ordinary selection. Never clear
history or construct queue-wide exclusions to bypass the selector.

Useful hypotheses demonstrated in prior manual work include returning
a floating-point comparison directly, restoring an evidence-backed unused
parameter that produces an argument-home store, naming mask/offset locals,
correcting pointer types, and shortening local lifetimes. Check each sibling's
assembly and ABI independently. Neither a similar body nor a reused source
pattern establishes a match.

### Sibling twins

The game overlay repeats many small bodies. `siblings` normalises every
per-function block of the US reference assembly (`reference/game/us/asm` and
`reference/us/asm`) and groups identical instruction streams:

- level 0 strips `%hi`/`%lo`, `.L` labels and `func_`/`D_`/`jtbl_` names;
- level 1 additionally strips registers;
- level 2 additionally strips immediates.

```sh
./conker siblings <work-item-id> [--level 0|1|2] [--limit N]
./conker siblings --all-deferred [--unmatched] [--level 0|1|2] [--limit N]
```

The first form reports the lowest level at which the raw or deferred item has a
`matched` twin, with the twin's source, its C definition, the instruction count
and the level-0 instruction differences (register or immediate renames to carry
into the copied body). `unmatched-twins` lists raw/deferred items with the same
stream: one match serves the whole group. `--level` caps the loosest level
searched; `--limit` bounds the twins printed. `--all-deferred` ranks every raw
and deferred item that has a matched twin by level and then size as a queue;
`--unmatched` instead ranks items whose twins are all still raw or deferred.
`next --ready` prints the same lead as a one-line `sibling-twin:` field, or
`none` when no twin or no reference assembly exists.

The index is cached under ignored `build/reference-index/siblings-<level>.json`
and keyed by the reference directory mtimes; `--refresh` rebuilds it. It needs
`./conker game-asm` and the main reference split from `_prepare-reference`.
A twin is a lead within the task's scope, not match evidence: copy the body,
adapt the reported differences, declare the item's own data, and run the
ordinary `finish` gates against its own assembly.

### Transform sweeps

`sweep` applies one mechanical source transform to every preserved deferred
candidate and rescores the results in one warm-container process. It is
read-only: nothing under `src/` or `progress/` changes.

```sh
./conker sweep unchanged --max-score 300
./conker sweep literals [--source src/game/<unit>.c]... [--function <id>]... [--reason REGEX]
./conker sweep literals-inline
```

- `unchanged` rescores each `#if 0 /* CONKER_DEFERRED_CANDIDATE ... */` body as
  written, which finds stored scores that later declaration changes moved;
- `literals` replaces each `extern f32 D_800[9A]xxxx` game rodata use with the
  shortest float literal that round-trips to its ROM word (skipping
  address-taken symbols), so the function gets its own literal pool;
- `literals-inline` also inlines `f32` locals written once from a float literal,
  because a named copy costs a `-g3` frame word. A plain declaration's single
  assignment must sit at the declaration's block level, before every other use.

Transforms other than `unchanged` select only candidates they change. Filters
combine: `--max-score` bounds the stored inventory score, `--source` takes a file
or directory (repeatable), `--function` names deferred IDs and `--reason` matches
the recorded deferral reason. The literal transforms need the checksum-validated
US ROM.

The output is a TSV on stdout and in `build/us/sweep/<transform>.tsv`: stored
score, new score, candidate frame, reference frame, function, source and the
transform detail. Exact zeros come first, then the largest improvements; rows
that fail to build show `ERR` with the compiler's first error. Each candidate
is built in its own unit exactly as `probe <id> <variant>` builds it, and scored
with the same focused asm-differ comparison, so the scores equal probe's.
The sweep loads the pinned differ once and parses the inventories once, which
removes probe's per-item container, start-up and differ-process costs. For the
240 candidates at `--max-score 300` the sweep took 29 s and gave the same scores
as a loop of 240 `./conker probe` calls, which took 578 s. `--probe-baseline`
keeps probe's in-process costs (a differ process per score) for comparison: 114 s.

`--batched` compiles one unit per source file with every selected candidate
active, isolating any candidate the compiler blames for an error. It saves
about a fifth of the time but is only a screen: other active functions shift
IDO's register-allocation tie-breaks, so a function can score differently than it
does alone (3 of 240 in the measurement above). Batched zeros and
improvements are rescored on their own before they are reported (`[confirmed]`
or `[batched N]`). Other rows keep the batched score (`[batched]`), so the screen
can miss an improvement.

A sweep zero is a lead, not a match: copy the transformed body (the transform
detail lists the substitutions), then run `finish`. Owned literals still need
the reviewed `config/game/us-rodata.ld` mapping and data-layout evidence from the
[diagnosis checklist](#diagnosis-checklist) before `verify-batch`. If the unit's
`.rodata` is already mapped and the new pool lies elsewhere in ROM, give the unit
a `LAYOUTS` entry in `scripts/split_game_rodata.py` with a literal-pool range,
add it to `GAME_SPLIT_RODATA_OBJS` and map each range separately
([example](evidence/data-layout/game_rodata_literal_sub_pools.md)).

Two further single-transform sweeps were measured in round-30 over every
deferred candidate and are not sweep transforms, because neither produced an
exact result on its own:

- **Alternative declarations.** Each `func_`/`D_` symbol a candidate uses was
  redeclared with every type another compiled file gives it
  (`./conker declaration-conflicts`), and `void` callees whose definition is
  still raw were tried as `s32`: 1,266 variants over 219 candidates. 686 did
  not compile (types local to another unit), 417 scored the same, 150 worse
  and 13 better, all on candidates above 800; none reached zero.
- **Typed members.** Every fixed-offset access through a byte pointer or
  integer base was rewritten as a member of a generated struct
  (`((T *)p)->unk_58`): 2,285 accesses in 195 candidates, every rewrite
  compiled. 133 of 185 scored candidates were unchanged, 24 improved and 28
  got worse; none reached zero.

Both facts still matter for manual work. A wrong declaration or an offset
cast is rarely the only thing between a candidate and a match, but each
changed the code of the two functions it was toggled in during the same round
(see [IDO source idioms](#ido-source-idioms)), and the typed rewrite changes
codegen in about a quarter of functions, so it belongs at the start of a
rewrite, not in a cleanup pass after the bytes match.

### Edit completion before verification

Follow the [edit and recheck rules](#match-a-function).
Caller checks, changed compiler/declaration inputs and recovery may justify an
unchanged rerun; record its reason separately from new hypotheses.

### Durable manual attempt ledger

Each `finish` saves source, the extractable target definition, input fingerprints,
output, fresh mismatch evidence, command duration, score and terminal action under
`build/us/matching-attempts/<id>/<attempt>/`. Interrupted starts remain visible.
These ignored records do not establish acceptance: focused zero with failed layout
is unaccepted, and `STOP_MATCHED` does not establish `BATCH_COMPLETE`.

Keep reasoning and pending batch IDs in a task-owned Markdown/JSONL ledger under
`build/us/manual-attempts/<task-id>/`; existing ledgers are not parsed automatically.
`next --ready` shows recent history and bounded leads, then checks main reference
assembly and the SDK pin before prewarming. Missing inputs are reported without
changing a submodule or building.

Record one compact entry per tested hypothesis:

| Field | What to retain |
| --- | --- |
| Target | Function ID, source path, timestamp, and task ID |
| Inputs | Hashes of candidate body and relevant declarations, headers, raw reference, compiler/tool inputs; profile and search settings |
| Hypothesis | Expected instruction, operand, control-flow, or lifetime change |
| Attempt | Exact source change or saved candidate artifact and attempt number |
| Result | Full-span `CURRENT` score, diagnostic classes, terminal action, and evidence paths |
| Best and exhausted | Best candidate artifact/hash, tried source shapes, and why further work stopped |
| Verification | Pending batch IDs, time the first pending match was added, and clean batch outcome |

Save enough context to recover the hypothesis after compaction. Shared diff and
permutation output paths may be overwritten; copy useful best candidates and
diagnostics into the task-owned directory before that happens. Keep pending
batch IDs in a small checkpoint updated after each match and clean batch.

```sh
./conker matching-history show <id>
./conker matching-history note <id> <attempt> --hypothesis "real cursor" --expected "smaller frame" --assessment structural
./conker matching-history note <id> <attempt> --exhausted
./conker matching-history note <id> <rejected-attempt> --assessment invalid --hypothesis "Unsupported memory access; raw code does not read this field"
./conker matching-history export <id> /private/tmp/attempts.zip
./conker matching-history import /private/tmp/attempts.zip
./conker matching-context <id> --mechanism real-state
./conker matching-callers <changed-callee>
```

Assessments (`unreviewed`, `valid`, `invalid`, `structural`) are reviewer notes,
not correctness checks. Immediately mark each attempt rejected for incorrect
behavior, unsupported accesses or insufficient storage `invalid`, before restoring
or deferring. Put the concrete reason in both its hypothesis annotation and the
task ledger; ledger text alone does not update automatic history. A worse score
or plateau is not an invalidity finding.

The lowest observed score includes only compatible, unchanged, non-invalid
candidates; it does not establish validity. The latest `finish` result remains
visible when context changes exclude it from comparison. Neither is fresh or batch
verification. Deferral warns of a lower compatible score but never restores source.
Review saved `function.c` and its context; restore only the allowed target region.

Export/import verifies snapshot integrity without changing C, inventory, pending
batches or match credit. Carry ledgers separately: ignored evidence does not move
with Git. Changed source, headers, references or tools can invalidate comparisons.
Command duration is separate from workflow wall time.

Ready/finish snapshots distinguish changed or removed local declarations from
additions, including definitions. Caller-review reminders cover changes/removals
and additions referenced by pre-existing active C. Headers or macros may already
provide declarations, so additions are leads, not proof of implicit calls; other
additions are only recorded. Ambiguous/missing bodies and alternatives after
literal `#if 0` retain reminders labelled as uncertain coverage. This comparison
uses local snapshots, not a repository-wide scan.

`matching-callers` searches registered matched C definitions on demand. Direct
spellings omit indirect, macro-expanded and raw ASM callers. Review actual caller
contracts and recheck affected matches; typedef and macro changes need manual review.

Consult the ledger before `resume` or another search. Unchanged inputs and an
exhausted hypothesis should be skipped. A changed fingerprint permits review,
but does not by itself justify repeating the same failed approach: identify
how the change addresses the remaining mismatch. The permutation cache
complements this ledger; it does not record every manual
hypothesis. Never edit inventory JSON or automatic cache records to maintain it.

Follow the [manual attempt limits](#match-a-function) when
consulting exhausted hypotheses. Preserve candidates transactionally when moving
on is authorized.

#### Recovering evidence across local worktrees

From the destination checkout, point to a trusted local source worktree.
Use `--function <id>` to restrict recovery. Omit it for all known US IDs.

```sh
./conker matching-history recover --from /path/to/other/checkout --function <id>
./conker matching-history recover --from /path/to/other/checkout --task <task-name> --revision <local-ref>
./conker matching-history show <id>
```

Recovery uses the existing validated finish export and import per function,
and copies recorded probe batches, source snapshots and notes. The optional
Git revision supplies differing deferred reasons and preserved C snapshots
from that checkpoint. These snapshots include the old translation unit.
Review them against current declarations and restore only permitted changes
through the normal workflow. Repeating an identical recovery is safe.
Conflicting finish records stop the import. Already imported items remain.

Each optional `--task` reads a named directory under `build/us/manual-attempts/`.
It indexes historical ledger excerpts and replays saved `.log` instruction
diffs up to 3 MB with an attributable target and a surviving variant file.
Only the displayed winner of a multi-variant diff is attributable. Missing
files, ambiguous results and score-only logs cannot establish repeats.
Legacy sources are copied as found and grouped separately from fresh probes.
No recovery updates active C, pending batches, progress or acceptance.
Keep original ledgers for unindexed observations and approval context.
`next --ready` includes a compact summary. `show` gives local evidence paths.
The ordinary ZIP export remains limited to finish records.

### Low-usage manual m2c mode

When minimizing model/tool-output usage, use one candidate cycle per ready function:
`next --ready`, inspect the emitted starter/assembly, make one narrow source-only
replacement, then `finish`. Prefer small functions. Do not repeat context commands,
rerun unchanged `finish`, or search broadly after context is available. Inspect more
diffs or make further variants only when additional effort is authorized and a
narrow, promising hypothesis exists. Defer nonzero candidates when moving on is
authorized; all focused, layout, progress, whitespace and batch gates still apply.

### Measuring improvement

Measure new clean-batch-verified matches per wall-clock hour, separately from
rechecks and candidate improvements. Report actual model tokens when available;
output bytes are not token usage, and command duration is not workflow time.

Record these milestones:

- Original workflow start and each excluded setup/recovery interval; retain them across restarts.
- Measured matching start and deadline.
- Clean-batch completion and report creation, separately.
- Final audit, handoff and delivery; label unobservable endpoints unavailable.

State the throughput denominator and report measured-window and end-to-end time
separately. Include late audit/handoff work in overruns: an early report timestamp
does not prove completion or zero overrun. Restarts do not erase attempts or effort.

Describe the validation scope accurately: GAME batches verify the rebuilt US GAME
image and mapped data; main/debugger gates require full-ROM equality.

Compare workflow changes on a small, comparable cohort with all acceptance gates.
Keep model settings unchanged unless an experiment is explicitly requested.

### Historical US replay

Use `./conker historical-benchmark plan SNAPSHOT --base BASE --seed INTEGER`
in a checkout with the US reference and both inventory revisions. Save stdout
before inspecting starters. The plan draws 15 pairs of distinct mixed GAME
units with historical assembly slots, stratifies by later state and size,
matches indirect dispatch shapes and balances calls, branches and bytes.
It omits later state from the assignments. Keep the seed, plan and source
hashes. A replay of previously solved functions measures recovery efficiency
and earns no new project credit.

Use disposable clones at BASE. Reopen matched items with `reopen-match` and
restore deferred slots through `resume` before replacing just each selected
body with its historical pragma. Check progress and preflight the GAME build
before attempting candidates. A removed definition can affect other code in
its unit or invalidate pinned literal or jump table relocations. Isolate such
cases and record them even if blocked. Keep the same source fixture and
acceptance checks for both arms. Alternate which arm goes first by pair.
Do not inspect removed bodies or share attempts between arms.

Run `./conker historical-benchmark report PLAN RECORDS` with both paths
relative to the checkout or absolute. RECORDS is JSON containing
`targets` (ID to matched, blocked or candidate), `seconds` (A and B wall
time), `finish` and `rules` (each byte-matched ID to its finish and
`rules --findings` log paths respectively) and `batches` (A and B
lists of objects with ordered `ids`, `returncode` and `log` path). Retain the
actual logs and audit the measured intervals. Incremental, incomplete or
repeated batch evidence does not earn credit. Report the clean batch byte
rate separately from the verified rate, which excludes MATCH-PENDING.

The m2c starter uses the same ROM and control flow checks as switch
verification. An unsupported dispatch leaves tables unresolved. ABI review
comments and `build/m2c/calls/<symbol>.json` flag local declaration order,
argument counts and nearby result register reads after calls declared void.
These are prompts to inspect the allowed source and raw calls. A register
read alone cannot establish a signature or authorize a shared change.
