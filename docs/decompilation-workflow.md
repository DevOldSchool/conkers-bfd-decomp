# Decompilation workflow

Every tracked US function and data byte matches the ROM. This guide is the
command reference for the work that continues from there: naming, typing and
documenting the C, correcting unit boundaries, and proving after each change
that the bytes are still the same. Contribution policy and review requirements
remain in [CONTRIBUTING.md](../CONTRIBUTING.md); the clean-room baseline and ROM
setup live in [the bootstrap guide](bootstrap.md).

Turning raw assembly into C, and searching for C that gives certain bytes, has
its own [matching reference](matching-reference.md). It is needed for the
functions that are still `MATCH-PENDING`, for a match that a change has broken,
and for a future EU/PAL target.

The active target is US. Contributor commands use that profile by default, and
EU/PAL remains non-gating future metadata.

## Toolchain lifecycle

Builds use Docker. The first build-tool command starts a repository-scoped,
network-disabled container using the pinned image.
Source changes are visible through the existing workspace mounts, so later
`diff` and build commands reuse the warm container.

Keep the container running across related work; use `./conker stop` only for
explicit cleanup or when the contribution is finished. If the pinned image
changes, the wrapper replaces the stale container automatically.

For an optional second opinion, `./conker objdiff compare <id> [<id>...]` runs
the pinned native objdiff CLI alongside the existing diff adapter. See the
[objdiff comparison guide](objdiff.md) for setup, saved evidence, and limitations.

## Change matched C

1. Make one kind of change at a time. Renames go in their own commits and follow
   [what a rename touches](code-rules.md#naming); shared types and prototypes
   follow the rules below.
2. Check the functions you changed. A header change can move code in any unit
   that includes it, so check its other users too:

   ```sh
   ./conker diff <work-item-id>      # must report CURRENT (0)
   ./conker rules --findings <changed sources>
   ```

3. Build both images. Each build ends by comparing its result with the ROM:

   ```sh
   ./conker build
   ./conker game-build
   ```

4. Finish the group with one clean `./conker verify-batch <id>...` over the
   functions concerned; see
   [builds and batch verification](#builds-and-batch-verification).

If a function no longer matches, undo the part of the change that moved it, or
keep the old form with a `RULE-EXCEPTION` note as the
[code rules](code-rules.md#two-laws) describe. Do not reshape a matched body to
make room for a new type or name.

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

The m2c starter never redeclares a function owned by a
reviewed `*_functions.h` header. If the source does not already include that
header in its initial include block, `next --ready` lists it under
`required-includes`; add the include after that block. Initially included header prototypes seed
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
./conker r4-convert src/game/weapons/projectile_trails_and_twin_jets.c   # one unit, a directory or a function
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

### Declaration and layout reports

Two read-only reports help plan shared prototypes and types.

```sh
./conker declaration-conflicts
./conker declaration-conflicts --json
```

The declaration conflict report lists externally visible symbols that compiled C
declares differently in different files. It skips `#if 0` deferred candidates,
macro bodies and `static` symbols, and writes
`build/reports/declaration-conflicts.{md,json}`. Typedefs are resolved before
comparison, so one name with different definitions still conflicts. K&R
definitions keep their parameter declarations and are compared by their
default-promoted calling contract (`u8`/`s16` become `s32`, `f32` becomes `f64`). Each symbol
gets the weakest severity that reconciles its variants: qualifier, aggregate name,
aggregate unverified, pointee, signedness, byte placeholder or incompatible.
Differently named structs count as the same shape only when their computed MIPS
o32 layouts match; otherwise compatibility is reported as unknown.

Treat the report as an investigation aid. Its risk shortlist (MIPS o32 argument
or return location changes, float/int values sharing a register, argument counts,
array-vs-pointer, access or element widths) is a heuristic for review, not a
verified or exhaustive defect count. Only leading floating-point arguments use
`$f12`/`$f14`; a float after an integer argument travels in a general register.
Whether a
disagreement matters depends on how each site uses the symbol. A matched C
definition is the strongest signature evidence; other conflicts need caller or
assembly evidence before a shared declaration is chosen. The report is read-only
and does not gate matching.

```sh
./conker struct-layouts
./conker struct-layouts --json --min-copies 5
```

The struct layout report clusters live `struct`/`union` definitions under
`src/game` and `include/` by identical MIPS o32 layout, using
the same member rules as the declaration conflict report, and writes
`build/reports/struct-layouts.{md,json}`. Field names never affect clustering;
each cluster lists its copies, the names that agree or conflict at each offset,
the matched functions whose parameters or locals spell a copy's type name (plus
a looser count that includes casts), pad-only variants and layouts that begin
with the cluster's shape. `--min-copies` (default 3) selects the clusters
detailed in Markdown; the JSON keeps every cluster. Limits: `#if 0` deferred
candidates are skipped, so counts differ from a raw grep; definitions with
bitfields or member types the file cannot resolve have no layout and are listed
separately; a type used only through another struct's member or by pointer
arithmetic is not counted as a use; and a recurring layout (three floats,
three words) is evidence for a shared header, not proof that the copies name
the same game concept. The report is read-only and does not gate matching.

## Check one function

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

### Reopening a match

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
`src/game/players/player_movement_and_slopes.c` (for `func_1504CB98`) and `src/game/players/player_aim_and_actions.c`
(for `func_15065A5C`), approved by the maintainer on 2026-12-17 on the `uopt`
warning, and `src/game/cutscenes/cutscene_events.c` (for `func_1502460C` and `func_150265CC`),
approved on 2026-12-22 on the `as1` limit. Their evidence is in the units'
boundary documents. A probe variant that includes the directive is compiled with it.

## Source-unit boundaries and integration

### Rename reviewed GAME files

Use one transaction for a group of reviewed US GAME units. Give the C path
even for a unit implemented entirely in maintained assembly. Use a name that
describes the full unit. It records our reading of the code unless evidence
establishes an original filename.

```sh
./conker rename-source-units --dry-run \
  --move src/game/<first>.c src/game/camera/<first>.c \
  --move src/game/<second>.c src/game/<new_second>.c
```

Review the plan, then remove `--dry-run` to apply it. A folder move keeps the
basename and object selectors. Use lower_snake_case for new names and folders
below `src/game/`. The separate `data/` tree holds data-only sources. The command
creates missing folders on apply and refuses duplicate object names, ambiguous
maps and conflicting data selectors. It updates the source comments, member
and unit paths, map, ownership records, type pins and object lists together.
A maintained assembly sibling moves unchanged. Its Makefile entry and the
scaffold's generated assembly paths follow the directory. If its text ends in
a mapped data table, the second map entry must name the same unit at the end of the
last routine. Both entries move together. The linker keeps its original
section names, split offsets and base symbols. A failed validation or progress
render restores the prior files and removes the directories it created.

Review active documentation links, header comments and tests that expect
specific paths. Keep historical evidence intact. Confirm that the same work
IDs cover the same US ranges, compare native code and data by old and new
path, and follow [change matched C](#change-matched-c). Include every member
of each moved unit in the clean batch, including retained assembly.

### Register a boundary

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
