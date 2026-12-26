# Decompilation workflow

This guide explains the supported command flow for turning a reviewed raw
assembly work item into matched C. Contribution policy and review requirements
remain in [CONTRIBUTING.md](../CONTRIBUTING.md); the clean-room baseline and ROM
setup live in [the bootstrap guide](bootstrap.md).

The active target is US. Contributor commands use that profile by default, and
EU/PAL remains non-gating future metadata.

## Toolchain lifecycle

Local builds use Docker; managed executors may use the supported
[cloud namespace adapter](cloud-matching.md). The first build-tool command starts a repository-scoped, network-disabled container using the pinned image.
Source changes are visible through the existing workspace mounts, so later
`m2c`, `diff`, and build commands reuse the warm container.

`next --ready` starts the container before editing. Keep it running across
consecutive functions and follow-up work; use `./conker stop` only for explicit
cleanup or when the broader contribution is finished. If the pinned image
changes, the wrapper replaces the stale container automatically.

The pinned `mips_to_c` files are copied into the ignored `build/host-tools/`
cache and run with the existing host Python. This avoids repeated amd64
emulation without installing an additional host dependency. The cache is keyed
by the copied checkout's Git revision; when the locked image predates a pin
update, the wrapper warns and uses the image's revision until the image digest
is updated.

For an optional second opinion, `./conker objdiff compare <id> [<id>...]` runs
the pinned native objdiff CLI alongside the existing diff adapter. See the
[objdiff comparison guide](objdiff.md) for setup, saved evidence, and limitations.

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

## Shared function declarations

Use `include/<overlay>_functions.h` for reviewed cross-source function
prototypes, starting with `include/game_functions.h`. Include it in each owning
definition and every source that uses a covered function; remove their local
prototype copies, including declarations retained for deferred callers. Keep
shared type definitions in focused headers such as `include/game_command.h`,
which the overlay header includes as needed. Private or partial structures stay
in their owning C file. These headers are maintained source, not generated m2c
output, and are seeded incrementally as interfaces are reviewed.

### Shared type definitions

A source-local structure may be promoted into a focused shared header (for
example `include/game_vec.h`, which `game_functions.h` includes) only when
`./conker struct-layouts` shows at least three copies with an identical MIPS
o32 layout, every promoted copy spells the same field names in the same order,
and the matched functions that name a copy use it consistently (the same
pointer, parameter and member roles; no copy is a partial or padded view of a
larger owner). Copies with the same layout but different field names are not
promoted; renaming fields in a matched body is separate review work. Promotion
only deletes the local definition and spells the shared name; every matched
body in the file stays otherwise unchanged. Sources that do not yet include the
overlay header receive `#include "game_functions.h"` directly after
`#include "types.h"` for initial shared-prototype discovery. The fast m2c
context path inlines `*_functions.h` headers from that block; direct type-header
includes or other unsupported directives select pinned-IDO preprocessing,
which also includes those headers. Afterwards recheck every matched
function in the edited files with full-span US `finish`, confirm a sample of
`#if 0` deferred candidates still compiles with `diagnose-diff`, and finish
with a clean `verify-batch`; a match that changes is reported, not repaired by
editing its body. Record the batches and rechecked counts in the pull request.

**Ruling of 2026-12-23, objects behind shared globals.** When units describe
the object behind one global through different private structures, one merged
structure may go into `include/types.h` without three identical copies,
provided that:

- the size or stride, and each member's offset, width and sign, come from ROM
  loads, stores and index arithmetic in matched code;
- the private views agree when merged by offset, and an offset with two proven
  widths becomes a union, never a cast in the bodies;
- the merged structure replaces every private view of that object reached
  through the global, and a unit that still needs its own view stays local and
  is reported;
- untouched ranges are padding, and members are `unk_<HEX>` unless two views
  agree on a name or the use proves it;
- every unit still compiles to identical code. Each object gets its own commit.

Use the registered matched C definition as the starting evidence, then audit
all declaration sites and callers before adopting its signature. A matched body
can omit unused parameters, so a self-contained signature alone is insufficient
proof of the full call contract. Review argument count, return use, conversions,
signedness and o32 argument locations; unresolved families remain separate ABI
review work. Never add casts or remove arguments simply to satisfy a header.

Adding a header makes every one of its prototypes visible from the top of each
including translation unit. Audit all references to its functions across those
files, including earlier implicit calls and address-taking. Recheck the affected
matched definitions and callers with full-span US `finish`, then run a clean
`verify-batch`; retain pending IDs until `BATCH_COMPLETE`. The overlay-header
ownership test rejects duplicate local prototypes and missing includes for
active C references; compiler and matching gates still establish type agreement
and instruction preservation.

The m2c starter and `prepare_starter` never redeclare a function owned by a
reviewed `*_functions.h` header. If the source does not already include that
header in its initial include block, `next --ready` lists it under
`required-includes` and automation adds the include after that block; add it
the same way when editing by hand. Initially included header prototypes seed
call recovery as local declarations, and the flattened source context inlines
guarded reviewed headers, so sources need no IDO preprocessing just for them.
A recovered signature that disagrees with the header is omitted and reported as
an ABI review note. Other prototypes are reused only when the IDO
preprocessor proves they come from the initial include block; recovered
declarations are otherwise retained when visibility or type agreement is
uncertain, or source context falls back. The call-context evidence records the
recovered, emitted and header-conflicting declarations and required includes; header reuse does not
change the signature supplied to the decompiler.

#### Converting fixed offsets to members

`./conker r4-convert` finds pointers whose object already has a structure in
`include/`, gives the parameter or local that type, and rewrites its R4
accesses to members:

```sh
./conker r4-convert                               # every function with R4 findings
./conker r4-convert src/game/game_1E9A30.c   # one unit, a directory or a function
./conker r4-convert --verbose                     # list every function that is left
./conker r4-convert --apply                       # write what passed the gate
```

It follows structure types over the whole program: from callers to parameters,
through assignments, pointer members and returns, and through the ROM's
callback tables. A pointer keeps a type only when one shared structure reaches
it and that structure has a member of the same width at every offset the code
uses. A variable's own declaration outranks what reaches it; casts, callers and
prototypes that disagree leave the pointer as it is. Structures private to a
unit and plain vectors do not count as reaching it.

Copies of the touched units, and of every unit that names a function whose
prototype changed, are then compiled in the toolchain container. A conversion
is reported, and written by `--apply`, only when they all give identical code,
data and variable positions without a new warning. `--apply` writes all files
or none, also when it is interrupted.

- The report gives a reason for every function that is left. "No shared
  structure reaches it" means the structure has to be described first, under
  the rules above. The tool adds no structure or member. Effect objects are
  recognised but left until shared effect types are ruled on.
- A filter chooses where conversion starts. Callees and callers of those
  functions still change where the new type needs it.
- Identical code does not prove a type. Read the diff, the notes about members
  of another sign or kind, and the listed comments that name an old offset.
  Then run `./conker build`, `./conker game-build` and `./conker rules`.
- The unit, and the header with the prototype, must include the header that
  defines the structure: `game_functions.h` does not see `game_objects.h`.
- `--skip` leaves a function as it is. Functions and types that earlier reviews
  doubted are held back; naming the function, or `--include-type`, tries them.
- It needs clang on the host (`CONKER_CLANG` names another one). The callback
  tables need the ROM, `./conker host-setup` (PyYAML) and `./conker game-asm`
  (reference assembly). Only they tell effect objects apart, so `--apply`
  refuses to run without them, and a dry run warns that some types are wrong.
- `--no-compile` plans without the gate and cannot be combined with `--apply`.
  Facts read from each unit, a few MB in all, are kept in
  `build/r4-convert/cache`; working copies of a killed run go at the next start.

## Match one function

Replace only the selected function's `GLOBAL_ASM` pragma, at the same source
position, then run the authoritative focused gate:

```sh
./conker finish <work-item-id>
```

`finish` compiles the focused candidate, then compiles its complete reviewed
mixed source object and checks every member offset plus the aligned object
extent. A nonzero focused result or a shifted mixed layout leaves the
inventories unchanged. Only `CURRENT (0)` with preserved layout records the
match, regenerates progress, and checks generated output and whitespace.

On a focused mismatch, `finish` reuses the same JSON evidence to print the raw
`CURRENT` score, four mismatch-category counts, a recommendation, and at most
five differing rows. It saves the complete plain-text comparison and original
JSON under `build/<profile>/diff/<regional-symbol>/mismatch.{txt,json}` and
prints their paths. These files describe the last focused mismatch and are
overwritten by the next one. `./conker diff <work-item-id>` still displays the
full live diff. Classification is a conservative search hint, not proof of
equivalent control flow or stack layout; it never starts permutation or changes
the match gates. A failure to read or save diagnostic evidence reports
`BLOCKED_TOOLING`.

The terminal action states describe the next step:

- `AGENT_ACTION: STOP_MATCHED` means the function matched. Follow the previously
  emitted post-match action.
- `AGENT_ACTION: FIX_COMPILE` means only the reported C or declaration problem
  should be corrected before rerunning `finish`.
- `AGENT_ACTION: CONTINUE_MISMATCH` means the candidate compiled but still
  differs.
- `AGENT_ACTION: FIX_INTEGRATION` means the source or unit layout must change
  before a batch gate is retried.
- `AGENT_ACTION: BLOCKED_TOOLING` is a tooling stop rather than a C mismatch.

`./conker diff --record` and `./conker progress match` remain compatibility
paths. Do not run `progress match` after a successful `finish`, and do not edit
the progress inventories manually.

### Switch tables and linked data

At instruction zero, US game switches receive an additional check in
`diagnose-diff`, `permute` and authoritative focused diffs. Candidate-object switch
relocations are resolved and case targets compared with the checksum-validated
ROM. Unsupported dispatches fail closed; layout and clean-batch verification
remain required.

US game candidates that spell one data address in two ways (two `D_<address>`
labels, or a label and a reviewed name such as `gLevel`) may use linked comparison.
This includes a raw reference that spells the address as a bare `lui`/`addiu`
literal pair (splat loses the pairing across a branch) where the candidate has a
relocation against a `D_<address>` label, a reviewed data name or the unit's own
`.rodata`, which the proof places only at its reviewed address and compares with the ROM.
Both original objects are linked independently at the registered address; their
entire registered spans must equal each other and the checksum-validated ROM before
those bytes enter the same bounded asm-differ gate. Same-unit functions may be
`jal` targets or exact `lui`/`addiu` callback addresses with no in-place addend;
the linker resolves them at their registered member offsets. HI16/LO16 references to
external original tables (`jtbl_<address>_game`, typically from sibling
`GLOBAL_ASM`) resolve to their named addresses and are covered by the same
complete-unit ROM check. A unit's own `.rodata` (C float literals and jump tables)
is linked only at its single reviewed `config/game/us-rodata.ld` placement; its
HI16/LO16 references and table pointers into the unit's text are resolved there,
and the linked rodata must equal checksum-validated ROM game data in addition to
the complete text. The placement's `ASSERT(SIZEOF(...))` states the exact
`.rodata` size: the original link packed each object's `.rodata` on a 4-byte
boundary, so the integrated compile step trims IDO's 16-byte padding to that size
(`scripts/trim_game_rodata.py`; evidence in
`docs/evidence/data-layout/game_rodata_word_packing.md`). An uninitialised global
the unit defines itself (IDO puts it in the object's `.bss`, and as1 shares a
`lui` only for symbols defined in the unit) is admitted only when
`config/game/us-defined-globals.json` lists the global, its size and the unit;
it then resolves to its reviewed address in the proof and in the integrated
link (`scripts/game_defined_globals.py`; evidence in
`docs/evidence/data-layout/game_unit_defined_globals.md`). A `static`, file-scope or
function-local, is reached through the `.bss` section symbol, so it needs a reviewed
`static_storage` entry in the same manifest that accounts for every byte of the unit's
`.bss` and lists exactly the statics in the object's `-g3` table; the proof and the integrated link place that section at the entry's address.
asm-differ ignores `.bss` operands, so a probe score of 0 says nothing about a static's
address, and `finish` reports `BLOCKED_TOOLING` until the linked proof covers it. Units without such a placement,
split-rodata units and other data sections stay symbolic. Unsupported relocations, and member spans that cannot
be proven (such as an unregistered symbol inside one), retain symbolic
comparison; original objects still supply switch-table evidence. Watch
mode remains symbolic and requires a fresh `finish` afterward.

The proof needs one address for every external symbol of the candidate object and
of the raw reference (`scripts/linked_aliases.py`):

- A name that states its address resolves to it: `D_<address>`, `func_<address>`
  and, in a GAME HI16/LO16 pair, `jtbl_<address>_game`. The symbol file is never
  consulted for such a name.
- Any other name (`gLevel`, `osSendMesg`, `actor_update`) resolves only through the
  overlay's reviewed symbol file, the one its raw reference is split with and its
  link reads: `config/symbols/us.txt` for main and the debugger,
  `config/symbols/game-us.txt` for GAME. The two files give main's functions
  different addresses (GAME calls them at `0x1000xxxx`), so an overlay never
  reads the other's file.
- A name gets no address, and the proof is declined, when the file does not
  record it, records it twice (the build would silently use the later line), or
  records it at another address than `progress/functions.json` registers for that
  function. So is a label the file records at another address than it spells.
  A declined proof leaves the symbolic comparison, which keeps the mismatch.
- A member of the unit under proof is placed by its registered `vram`, whatever
  it is called. The member intervals must still tile the reviewed unit exactly, a
  member named `func_<address>` must be named for its own address, and a defined
  callee must stand where the inventory registers it; the linker resolves it, and
  no name assigns it. The debugger path is narrower: a same-unit callee there
  must still be named `func_<address>` (no debugger function is renamed).
- Alias eligibility treats a reviewed name without `type:func` as a data address,
  like a `D_<address>` label.

The symbol file only says which address a name means; it cannot produce a match.
The raw reference linked with those addresses must equal the checksum-validated ROM
(the gate stops with `BLOCKED_TOOLING` otherwise), and the candidate must equal
both. Every address bit a relocation encodes is therefore compared with the ROM.
A `jal` encodes a word address within the caller's 256 MB region: the proof refuses
an unaligned target, and `ld` rejects one in another region. Record a renamed
symbol once, as the [naming ruling](code-rules.md#naming) describes; a proof that
a rename leaves declined shows as `CURRENT (n)` or `BLOCKED_TOOLING` when the
matched function is put through `./conker diff` or `finish` again.

Reviewed GAME units also support terminal alignment padding when a focused
compilation omits ASM siblings and therefore produces fewer padding bytes. The
complete unit is freshly compiled; every member offset, the exact object
extent, and all linked unit bytes must match their reviewed boundaries and the
checksum-validated ROM. The final 4–12 zero bytes must already exist in that
object, without another symbol or relocation. The comparison retains the full
registered reference span. See the [five-case evidence](evidence/data-layout/us_focused_text_padding.md).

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
unchanged. Follow the [manual attempt rules](../CONTRIBUTING.md#match-a-function)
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
`automate` does not use it.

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
  game_1E37D0, two functions stop reloading a pointer local before each store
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
./conker type-audit src/game/game_AEB40.c        # one unit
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
  (`func_15163B98`; matched siblings `func_151BC580`, `func_151C9B30`).
- **Display-list commands.** `or v1,a0,zero ... addiu a0,a0,8 ... or v0,a0,zero`
  is a GBI-style block on `arg0++` with a `u64`-aligned command union:
  `{ Cmd *command = arg0++; command->words.word0 = ...; } return arg0;`
  (`func_1501A680`, sibling `func_1517EA4C`).
- **Local types and -g3 slots.** Widening an m2c `u8` temporary to `s32` can fix
  register allocation (`func_15113180`). When only byte-local stack offsets
  differ, compare `probe --layout` with the raw offsets and reorder the named
  locals or change their widths (`func_151B2100`). Declaring the loop pointer
  inside the loop body opens a -g3 scope that keeps stores before the
  induction-variable increments (`func_151B1918`).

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
  was written with the constants apart (`func_151CC524`; `probe --asm` shows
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

If an older focused match is invalidated by mixed-object layout evidence, do
not edit progress JSON. Reopen it transactionally:

```sh
./conker reopen-match <work-item-id> --reason "<layout evidence>"
```

The command preserves the old C body as a deferred candidate, restores its
canonical `GLOBAL_ASM` pragma and TODO entry, removes invalid match evidence,
and regenerates progress. For a completed unit, it also changes integration to
mixed C/ASM while preserving sibling matches; the source path and the C mapping
stay as they are. Source, inventories and progress reports roll back together if the
transaction fails. Run a clean `verify-batch` before handoff.

### Per-object compiler flags

Every C object uses the pinned flags in `scripts/compile_c.py`. A reviewed
source unit whose original object provably used different flags may carry one
`/* CONKER_COMPILE_WITHOUT: -g3 */` directive below its evidence comment.
`compile_c` then drops that flag for the file and for every focused, probe,
layout and CI copy made from its text, so all builds of the unit agree. Only
`-g3` may be dropped. The directive needs maintainer approval and recorded raw
evidence in the unit's boundary document; `src/main/init_3920.c` carries one
because its single-statement leaf fills the `jr $ra` delay slot, which `-g3`
never produces. It is never a matching tactic for an ordinary residual.

A unit may likewise carry one `/* CONKER_COMPILE_WITH: -Olimit <N> */` directive
(1001 to 10000). IDO's `uopt` leaves a function over its default threshold of
1000 unoptimised and warns; when the ROM code of such a function is optimised,
the original object was built with a raised limit. `uopt` output does not change
for functions under its default, but `as1` has a lower default (below), so the
flag can also change a function that `uopt` already optimises. The unit's other
matched functions must stay byte-identical (`./conker probe --unit`). It needs
the same maintainer approval and boundary-document evidence: the `uopt` warning
at the default limit and the optimised reference code.

`as1` applies `-Olimit` too, with its own lower default of about 500: generated
test functions that need a limit of 500 or less are filled without the flag, and
one that needs 502 is not. In a function over that limit `as1` stops filling
delay slots across blocks and prints no warning, although `uopt` has optimised
the function. The evidence is then of another class: `uopt` and `ugen`
output that is identical with and without the flag, an `as1` object that changes
at a measured limit, and reference code that has the cross-block fills. Suspect it
when a large function's draft has the right frame and registers but plain
branches and `nop`s where the ROM has filled slots.

Three units carry the directive, all with `-Olimit 2000`:
`src/game/game_79F10.c` (for `func_1504CB98`) and `src/game/game_90840.c`
(for `func_15065A5C`), approved by the maintainer on 2026-12-17 on the `uopt`
warning, and `src/game/game_50D80.c` (for `func_1502460C` and `func_150265CC`),
approved on 2026-12-22 on the `as1` limit. Their evidence is in the units'
boundary documents. A probe variant that includes the directive is compiled with it.

## Automation

For authorized automated work, use the [automation reference](automation.md).
It covers bounded runs, declaration recovery, saved outcomes, interruption recovery,
full scans and experimental search. Automation retains the same focused and clean
batch gates; manual-only tasks must not use it.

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

## Source-unit boundaries and integration

Register a source unit only after independently establishing its original
object boundary and complete membership. Either name every registered member:

```sh
./conker register-source-unit \
  --overlay game \
  --source src/game/<unit>.c \
  --function <first-id> --function <second-id> \
  --us-start <offset> --us-end <offset> \
  --evidence-kind object_symbols \
  --evidence-reference docs/evidence/<record>.md
```

Or deliberately derive all members from a reviewed range:

```sh
./conker register-source-unit \
  --overlay game \
  --source src/game/<unit>.c \
  --register-members \
  --us-start <offset> --us-end <offset> \
  --evidence-kind structural_analysis \
  --evidence-reference docs/evidence/<record>.md
```

`--overlay game` is the compatibility default; specify `--overlay main` for
main-executable work or `--overlay debugger` for the US debugger image.
Accepted evidence kinds are `linker_map`,
`object_symbols`, and `structural_analysis`.

Registration preserves existing sources and otherwise creates a minimal
skeleton with one ordered pragma per unmatched member. Put a reviewed raw unit
into the canonical mixed C/ASM build with:

```sh
./conker progress integrate <work-item-id>
```

Run integration when a reviewed raw unit first enters mixed mode. Run it again
only after every function in that mixed unit matches; successful verification
then records the assembly-free source as `integration: c` with state
`complete` in `progress/source_units.json`. The file keeps its path: that
record, not a directory, says which units are completed. The rule is the same
for main, game and debugger sources. Use
`./conker progress integrate --all-reviewed` to promote eligible reviewed
units transactionally, building the full ROM and/or game image as needed.
Incomplete raw main units remain pending until fully matched.

For an individual debugger function, use `./conker register-debugger --id <id>
--us <symbol> --source src/debugger/<file>.c`, then the normal `next --ready`,
`m2c`, `finish` and `verify-batch` commands. Reference extraction and build
verification use the full ROM; debugger code is never read from the compressed
game overlay. Full-span US ROM bytes and debugger jump tables remain required
focused-match evidence. There is no reviewed EU/PAL debugger range.

Debugger source-unit offsets are absolute ROM offsets within
`0x19EA88:0x1A2178`; virtual addresses begin at `0x16000000`. The image uses
8-byte boundary alignment. Existing C collections are provisional scaffolds,
so registering a function does not establish a source-unit boundary. Only an
explicit `register-source-unit --overlay debugger` with reviewed evidence may
adopt an exact existing C mapping as mixed C/ASM. Once every member matches,
integration verifies the full ROM and records the unit as complete.
Keep the loaded data and privileged TLB routine raw unless separately reviewed.

If later evidence invalidates an untouched game boundary, use
`./conker withdraw-source-unit --source src/game/<unit>.c`. It restores the
range to raw assembly while retaining its function work items and refuses to
discard modified or matched C work.

When reviewed evidence proves that a registered raw-ASM span contains an
original object boundary (for example, end-of-object `.text` padding after a
member's `jr $ra` delay slot), split the unit instead of withdrawing it:

```sh
./conker split-source-unit \
  --source src/main/<unit>.c \
  --new-source src/main/<unit_tail>.c \
  --us-split <offset>
```

The offset must be 16-byte aligned (8 for the debugger), lie strictly inside
the unit, start a registered member and, for a raw-ASM unit, already exist in
the checked-in map.
Members from that offset onward move to the new file with their matched C,
preserved deferred candidates and raw pragmas; the new unit inherits the same
boundary evidence reference and integration, both inventories update
and progress re-renders in one transaction that rolls back on any failure.
Declarations above the first member are copied into the new file so both
compile; prune unused copies, recheck moved matches with `diff`, and record
the padding evidence in the referenced boundary document before
`verify-batch`. A mixed unit can be split too: the offset must not already be
a map boundary, and the transaction inserts the new unit's `c` map entry after
the original one, so both halves stay mixed. `withdraw-source-unit` remains
game-only.

A completed C unit keeps its mapped extent, and the command refuses it, unless
the split names a reviewed evidence page:

```sh
./conker split-source-unit \
  --source src/game/<unit>.c \
  --new-source src/game/<unit_tail>.c \
  --us-split <offset> \
  --completed-evidence docs/evidence/<page>.md
```

This form is for a completed GAME unit whose `.rodata` shows two original
objects (the compiler's order and padding rules are on
[GAME `.rodata` tables](evidence/data-layout/game_rodata_tables.md); the
registered boundaries are on
[original object boundaries inside completed GAME units](evidence/boundaries/game/game_object_seams.md)).
Before running it, write the unit's tables and literals as the two objects
would hold them and remove the unit from `LAYOUTS` in
`scripts/split_game_rodata.py` and from `GAME_SPLIT_RODATA_OBJS` in the
`Makefile`: two whole objects need no split layout. The command then compiles
each half alone and applies its relocations at its ROM addresses. It records
the split only
if both halves are whole objects: each half's `.text`, `.rodata` and `.data`
start on a 16-byte address and equal the ROM over their whole length, padding
included; the halves' `.data` sections together fill the unit's reviewed
`.data` placement; neither half has `.bss` or small-data sections, a
split-layout section, a payload that would have to be trimmed, or an `extern`
that reaches into its own `.rodata` or `.data` or into the range around the
unit's `.rodata` where no unit has a placement (the other half's `.rodata`
excepted). Otherwise it puts
every file back and reports which half failed. `--rodata-start <address>`
gives the first half's data address when the unit has no placement yet.

Variables defined above the unit's first function stay with the first half and
are not copied into the new file; write a variable of the second object
between the two objects' functions first. Where the bytes allow a variable in
either half (a zero variable at the end of the unit's `.data`), the check
cannot decide, and the evidence page has to say how it was decided.

A recorded split moves the functions from the offset onward, with their
records and source text unchanged, to the new file; rewrites the unit's
placements in `config/game/us-rodata.ld` and its owner rows in
`config/data/us.json` as one whole placement per half and section; inserts the map entry;
and names the page as the new unit's boundary evidence. The function total
does not change. Passing the check shows that the halves are possible objects,
not that the boundary is the original one, so the page must carry the evidence
for the function chosen. Prune the copied declarations afterwards and run
`verify-batch` over both units.

When reviewed evidence proves the opposite, that adjacent registered units were
one original object (for example, one literal pool shared across a boundary
that has no end-of-object padding), merge them. Write the evidence document
first; the command requires it:

```sh
./conker merge-source-units \
  --source src/game/<first>.c \
  --merge-source src/game/<next>.c \
  --evidence-reference docs/evidence/<review>.md
```

Name the units in address order and repeat `--merge-source` for each further
one; each must start where the previous one ends. The merged unit takes the
first unit's name. The command builds nothing, so integrated units, including
completed ones, always become one mixed unit.
When every member is matched, `progress integrate <id>` builds the merged object
and records it as complete again. Raw-ASM units stay raw.

Match records, deferred candidates, blocked state and notes keep their contents
and only change source path. The file bodies are joined in address order under
one include block and one reviewed header, later copies of an identical type or
`#pragma intrinsic` line are dropped, and one map entry replaces the old ones.
Everything is one transaction that rolls back on any failure.

The command changes nothing and names the reason when it refuses. It refuses:

- Units that are not adjacent, not reviewed, or have non-US regions, and raw-ASM
  units combined with integrated ones (one map entry cannot be both `asm` and `c`).
- An unfinished member with active C: finish or defer it first.
- A file with declarations or comments inside its include block (the most common
  refusal: move them below the reviewed header), files with different text above
  their includes, extra notes in the reviewed header, per-file compiler flags or
  CRLF line endings.
- Conditional compilation other than `#if 0`, or a repeated type with a
  directive inside it.
- A file-scope name the files declare differently, or that a header new to a
  file declares differently.
- A call without a declaration in one file when another file, or a header new to
  it, declares that function. The declaration replaces the implicit prototype
  and can change matched code: add it to the calling file and recheck that first.

The comparison is textual and does not compile. The command does not edit
`config/data/us.json`, `config/game/us-rodata.ld`,
`config/type-audit-pinned.json`, the Makefile object lists or evidence
documents: update their mentions of the old units by hand, recheck the merged
matches with `diff`, then run `verify-batch`.

## Verified original assembly

Reviewed handwritten main/game/debugger routines may remain unchanged `GLOBAL_ASM` bodies
with independent full-span ROM proof (for example, routines with a custom ABI):

```sh
./conker verify-original-asm <id> --reason "reviewed custom ABI" --evidence-reference docs/evidence/<review>.md
./conker verify-original-asm <id> --check
./conker verify-original-asm <id> [<id>...] --refresh
```

The command assembles/links the original body, verifies its entire registered ROM
span including embedded data, and records proof transactionally. The `original_asm`
state excludes the item from C-candidate selection and reports it separately. It
contributes no C matches/matched bytes and cannot complete a C source unit.
`verify-batch` accepts these items alongside C matches and revalidates their proofs.
A fully covered debugger ASM unit with reviewed maintained `.s` source may earn
native matching and linked completion after fresh candidate, full-span ROM and
allocated runtime-image verification. The report labels it `Original assembly`.
It still earns no C-only inventory credit and does not complete a C source unit;
see [TLB evidence](evidence/debugger/us_debugger_tlb.md).

Use `--refresh` when regenerated assembly text changes but the routine's recorded
ROM bytes remain identical. It reassembles the complete span and updates the text
hash transactionally, preserving the existing classification. Changed ROM/span
hashes are rejected; normal validation and `--check` continue to reject stale
evidence. Name every stale item in one refresh: only the named items may carry a
stale text hash while each is re-verified in turn. Materialization preserves existing verified original assembly.

Main proofs use the checksum-validated CPU interval, excluding the boot blob and
RSP payloads. Main and debugger batches require full-ROM equality; game batches require the
independently rebuilt game overlay. This does not enable mixed main C/ASM integration
or turn internal branch labels into ordinary C-function entries.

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

Follow the [edit and recheck rules](../CONTRIBUTING.md#match-a-function).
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
how the change addresses the remaining mismatch. Existing automation and
permutation caches complement this ledger; they do not record every manual
hypothesis. Never edit inventory JSON or automatic cache records to maintain it.

Follow the [manual attempt limits](../CONTRIBUTING.md#match-a-function) when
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

## Builds and batch verification

`./conker build` targets US and uses original ROM asset banks by default. This
is the normal C-matching path, including main/debugger integration and
`verify-batch`. It still compiles the integrated C, links the full image, audits
loaded data and requires byte-for-byte equality with the checked ROM. It does
not prove asset reconstruction. GAME has its separate `game-build` gate.

Use `./conker build --assets` when working on assets. This rebuilds reviewed
textures, fonts and MP3 inputs and validates the audio splits. ROM-backed CI
uses `./conker build --all --assets`; `--all` means all active profiles, currently
US. Native data reports explicitly build their reconstructed targets regardless
of the default build mode.

Default ROM/ELF/linker outputs live under `build/us/original-assets/`.
Reconstructed outputs retain `build/us/`. Both share C/SDK objects, but original
bank objects have distinct names from reconstructed asset objects. Use
`./conker first-diff --assets` to inspect the reconstructed ROM and plain
`./conker first-diff` for the default ROM. Low-level Make callers opt into
reconstruction with `ASSETS=1`.

Preparation is cached by the materialized profile, ROM, symbol/relocation maps,
toolchain inputs and generated file contents. Missing or changed generated
files invalidate it. `--refresh` forces a new split; it does not delete editable
asset inputs or force unchanged asset encoders to run. An interrupted split
cannot retain a successful cache stamp. Switching modes preserves separate
linker scripts and checks that the shared assembly still matches.

`CONKER_JOBS` controls Make jobs and objdiff worker pools across builds,
preparation, batch verification and integration (default: 4). For serial runs,
use `CONKER_JOBS=1 ./conker verify-batch <ids...>` or
`CONKER_JOBS=1 ./conker objdiff report`. `build` and `prepare` also accept
`--jobs N`, which overrides the environment for that invocation. The setting
is forwarded into both warm and disposable toolchain containers.

Builds print stage durations and append timestamped results, commands and exit
codes to `build/timings/us-original.jsonl` or `us-rebuilt.jsonl`. SDK, preparation,
asset encoding (when needed), compile/link/verification and build totals are
reported. Nested stage durations overlap; do not sum them. The final shell
summary also includes setup and Docker overhead. For a comparison, use the
same checkout, job count and cache conditions, run modes sequentially, and
label refreshed versus warm builds. These are command timings, not total
interactive workflow time.

Local comparison on 2026-10-10, using the same checkout and pinned Docker
image with four jobs, run sequentially after tests:

| Command | Preparation | Command wall time |
| --- | --- | ---: |
| `./conker build --refresh` | Refreshed, original asset banks | 25.22 s |
| `./conker build` | Cached, original asset banks | 18.86 s |
| `./conker build --assets --refresh` | Refreshed, asset encoders executed | 445.83 s |

All three produced the byte-identical US ROM. The asset run spent 69.28 s in
texture reconstruction (6,865 streams), 1.50 s in fonts and 7.18 s in MP3
packing. Existing SDK objects and editable asset inputs were retained; these
are not fresh-checkout/bootstrap timings. The remaining asset-build cost
includes Make's large dependency graph, object creation, linking and verification.
The refreshed default pathway was 17.7 times faster in this comparison.

The wrapper defaults to four Make jobs. Use `--jobs 1` or `CONKER_JOBS=1` for a
serial build; `--jobs` takes precedence. Reuse the same isolated worktree for a
related batch so unchanged SDK objects, asset parts and report candidates stay
available. Do not share mutable build directories between implementation
checkouts.

US ROM builds also run `data-splits-check`. The ownership manifest
`config/data/us.json` names the `src/<overlay>/...` file of each source owner,
which must exist. The normal `next --ready` / `finish` / integration flow never
moves a source, so it needs no edit of the manifest.

Adding or removing a reviewed linker/private-data placement requires updating its
owner entry in the same change. The key is the loaded hex address plus the input
section; source owners name their file, while SDK owners identify the archive and
member. An extent-only change at the same address/section needs no owner edit.
`next` and `finish` do not infer owners or grant permission to change shared linker
placements. After an authorized placement change, run `./conker objdiff data-audit`
for a focused check before the normal build/integration gates. A mismatch lists
missing or extra keys in `config/data/us.json`; resolve the ownership evidence
rather than disabling the audit. The audit decompresses the checked GAME archive
and currently takes about 0.4 seconds locally.

**Header dependencies.** A C object is rebuilt when a header its source
includes changes, in the main build and in the goals that compile GAME objects
(`game-build`, `game-data-link`). IDO cannot list the files it reads, so
[`scripts/c_dependencies.py`](../scripts/c_dependencies.py) reads the
`#include` lines of each source and of every header it reaches, and writes one
makefile per build directory (`build/us/c-headers.d`,
`build/game-integrated/us/c-headers.d`). No `#if` is evaluated, so the list can
name a header the compiler skips. It misses only what is not a plain
`#include "name"` or `<name>` line (none exist in the tree) and files generated
during the build, which have their own rules (the debugger's `ui.inc.c`). For
the sources of this tree the list equals a preprocessor's. Make remakes the list
when a source or a listed header changes and when the set of sources differs
from the one the list records; a scanner that fails stops the build. Before
this, a change to `globals.h` alone recompiled nothing: objects kept debug
information of the old header (the report then refused a stale debugger
object), and a unit whose static storage order depends on the declarations it
sees could go stale. `init_2E50`, `init_49E0` and `init_11FA0` are still
recompiled on every build, by their own rules.

`./conker game-build` incrementally rebuilds the canonical game overlay and
verifies mixed or completed source units against the decompressed payload. Use
`./conker game-build --refresh` before a pull request, after shared build or
configuration changes, or while diagnosing stale generated state.

After the final function in a logical group, run one composed clean gate.
During sustained matching, aim for 5–10 focused matches per group. Flush a
smaller pending group at about 45 minutes after its first match, before stopping,
handoff, commit/PR, or at a required integration boundary. Follow
`post-match-action` immediately; batch scheduling does not postpone required
source-unit transitions. Avoid singleton full batches merely because a function
matched, and do not run empty batches. Record pending IDs durably and clear them
only after clean success. If blocked, report the pending group and its blocker.

```sh
./conker verify-batch <work-item-id> [<work-item-id>...]
```

It accepts matched C and verified `original_asm` items, selects the required
main/game builds, revalidates original-assembly proofs, runs the Python suite, and
checks metadata, generated progress and whitespace. `--incremental` is available for repeated local iteration, but the
default clean form is required before committing, handing off, or opening a
pull request.

Do not rerun an unchanged failed clean batch. The command records the build
input fingerprint and rejects an identical retry; change the source or layout
first.

#### Test scope for a batch

`verify-batch` classifies the checkout's changes before the build: the working
tree (`git status --porcelain`) plus every commit since the merge base with the
base branch (`CONKER_BASE_BRANCH`, else `origin/main`, else `main`). When every
changed path is under `src/`, `include/`, `progress/`, `docs/`,
`asm/nonmatchings/` or is `config/game/us.yaml`, the batch is **C-only** and runs
only the matching-relevant test modules; it prints
`tests: C-only batch -> matching subset (N modules) (<reason>)` and, after the
run, the module count and elapsed time. Any change under `scripts/`, `tests/`,
`Makefile`, `Dockerfile`, `toolchain/`, `lib/`, the rest of `config/` or any
other path runs the full suite and prints the path that caused it. Pass
`--full-tests` to force the full suite; `--host-tests` and `CONKER_TEST_RUNNER`
still choose where the tests run. Public CI always runs the full suite in
Docker, so the subset only shortens local batches.

`scripts/test_selection.py` builds the subset by scanning `tests/test_*.py` for
the scripts each module imports, loads by file or runs: a module that uses one
of the matching, integration, inventory, data-ownership, rodata-verification,
progress or shell helpers listed in `MATCHING_SCRIPTS` is selected, unless it
also exercises an asset, model, audio, texture or soundtrack script. A new
matching test module is picked up automatically; `ALWAYS_SELECTED_MODULES`
keeps the shell, defer and finish tests whatever the scan finds. Inspect the
decision with `./conker test-selection classify` and
`./conker test-selection modules --explain`, and run the subset by itself with
`./conker test --host --matching`.

Measured on 2026-10-17 with `CONKER_JOBS=1` on the Mac (pinned arm64 image,
warm container; host figures from `./conker test --host`):

| Scope | Modules | Tests | Docker test time | Host test time | `verify-batch` wall time |
| --- | ---: | ---: | ---: | ---: | ---: |
| Matching subset (C-only batch) | 66 | 970 | 35 s | 28 s | 2 min 40 s |
| Full suite (tooling change or `--full-tests`) | 247 | 2779 | 175 s | 176 s | 4 min 27 s |

Both batches verified the same two matched game functions and ended in
`BATCH_COMPLETE`; the rest of the wall time is the single-job game build.

### Asset reconstruction batches

The [asset acceptance rules](../CONTRIBUTING.md#asset-and-build-changes) also
apply when changing existing reconstruction code: selectors (including
`texture_cpu_*`), packers and their model helpers, encoder contracts, asset
layouts or shared build/preparation dependencies affecting reconstruction.
Run `./conker build --assets` once after the related changes are ready, before
handoff/commit/PR, and record the tested commit and byte-identical US ROM result.
Default builds, `finish`, `verify-batch` and public PR CI do not provide this
asset gate. Without a ROM, mark verification pending for a maintainer to complete
before merge. C-only and documentation-only changes do not require this gate.

After proving a new format with one pilot, work on a cohesive group of assets
using that format; start with 10–25 entries where the existing encoder supports
them. Per asset, verify reconstruction against the independent ROM bytes,
including compression when stored bytes are the report unit. Keep focused
tests around the changed packer, boundaries and reporting contract. Host tests
are useful for iteration; Docker remains the full-suite acceptance runner.

Run the full US ROM build (`./conker build --assets`), Docker suite and native
objdiff report once after the group is ready. Generate the report after the build
and tests finish so its source/link-input checks see stable files. Flush a smaller pending group around
45 minutes, before stopping/handoff/commit/PR, or when a change needs an earlier
integration check. Until the final gates pass, label assets as individually
verified with batch integration pending; do not claim published matching credit.

Avoid a full project report or the complete test suite after every
asset. Rerun affected checks when inputs change or failures require it. For a
small tooling-only follow-up, use the tests appropriate to that change; also run
`./conker build --assets` if it can affect reconstruction. Keep the earlier asset
report explicitly historical if its fingerprint is now stale.
Do not rerun it merely to refresh a progress display during an ongoing batch.

## Regional and progress rules

See [progress reports](progress.md) for reading progress locally. Rendered
reports live in ignored `build/progress/`; commit inventory and evidence only.

`progress/functions.json` is the canonical instruction-match inventory.
`progress/source_units.json` separately tracks reviewed C-file boundaries and
integration state. A registered function may be matched before its containing
source unit is complete.

The generated [progress report](progress.md) counts exact US function bytes and
fully matched source-unit bytes separately. EU/PAL records remain future
metadata and do not gate active work.
