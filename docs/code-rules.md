# Code rules

A matching function proves the source is faithful to the ROM; it does not prove
the source is readable. This guide is the project's code-rule profile: what
matched C must look like before it counts as matched under the rules, and how
`./conker rules` checks it.

## Two laws

1. **The bytes win.** A change made for readability must not change the
   compiled output. When a style rule and the bytes disagree, keep the bytes and
   write `// RULE-EXCEPTION: <rule>, <reason the bytes give>` at the code.
2. **Identical bytes alone are not a match.** A function counts as matched
   under the rules only when its bytes match *and* it passes every [match] rule
   below. A byte-identical function that fails one is `MATCH-PENDING`: keep its
   source, because it is the best-known state, and treat it as open work.

Progress therefore has two numbers: **bytes matched** (what
`progress/functions.json` and objdiff already report) and **matched under the
rules** (the subset that `./conker rules` passes).

## [match] rules

| rule | requirement | what the checker flags |
| --- | --- | --- |
| R1 | One type name, one definition: the same type name must not have conflicting definitions. A type used by one unit may stay at the top of that unit. | The same type name defined with different bodies in two files, used by the function. Identical copies are not flagged; they are left to the R1 cleanup pass. |
| R2 | Each global is declared `extern` once, in a header, and defined in its owning unit. A unit may keep an `extern` when its struct type, or its callback type with a struct of the unit in the signature, and the global are used by that unit only. New `extern`s follow the R2 rulings under Rule changes. | A global the unit declares `extern` at file scope that the function uses, or a block-scope `extern` in the function itself. A file-scope `extern` is accepted, and counted on a line of its own, when the checker has [verified](#externs-with-a-private-type-r2) that its type and the global are private to the unit. |
| R4 | Access goes through typed members, not fixed offsets. | A constant added to a byte-pointer cast (`(u8 *)arg0 + 0x58`, `(u8 *)&D_x + 4`), a byte-pointer cast indexed by a constant (`((u8 *)arg0)[0x58]`), or a pointer cast of a byte pointer plus a constant (`*(s32 *)(arg0 + 0x2C)`). A byte view of a plain scalar inside its own size is exempt (`((u8 *)&word)[3]` for a 32-bit `word`); pointers, arrays and offsets past the scalar's size are not. |
| R17 | No fake code: nothing that exists only to steer the compiler. | `volatile` on parameters, locals, casts or members without a `// volatile: <evidence>` note on the same line (only a `volatile` inside a cast of a literal or KSEG1 hardware address is exempt; a volatile member counts where it is accessed through the struct that declares it, or by member name where the access's base type cannot be resolved, as in `(*pp)->m` or `a->b->m`), empty `if`/`else` blocks, bare `;` statements, `do { } while (0)` in a body, self-assignment, `+ 0` and `* 1` (zero offsets inside casts are reported as R4, and stride indexing such as `k * 3 + 0` is exempt). An empty `if` and a self-assignment are exempt when a `// rom-evidence: <what the ROM does>` note sits on the same line or the line above (see the 2026-12-17 ruling under Rule changes). An empty `if` or `else` block is exempt when a `// rom-leftover: <US address> <what the ROM does there>` note sits on the line above, the same line or inside the block (see [Ruling of 2026-12-25](#ruling-of-2026-12-25)). |
| R18 | No assembly bodies. | `asm`, `__asm`, `__asm__` in a C body. GLOBAL_ASM functions are unmatched, not graded. |
| NOTE | A ruling that keeps a function `MATCH-PENDING` is written at the code: `// RULE-EXCEPTION: <reason> (maintainer ruling <date>, MATCH-PENDING): <evidence>`. It covers tricks the other rules do not see, such as variable reuse or a test the compiler deletes. | A `RULE-EXCEPTION` note that contains `MATCH-PENDING`, inside the body or in the comments directly above the function. The note may wrap over several lines; it ends where the next `RULE-EXCEPTION` or code begins. A preprocessor line ends the comments above a function. `--pending` prints the reasons in brackets, and a marked note that belongs to no function is always printed as `[stray]`. |

The checks are deliberately narrow: hardware `volatile`, the stride-indexing
idiom and other genuine code pass. Where the checker flags genuine original
code, fix the checker, not the source.

## Advisory rules

These never block a match; they list open readability work.

| rule | what the checker reports |
| --- | --- |
| R7 | Placeholder names, as the [naming ruling](#naming) defines them: `func_`, `D_`, `B_`, `jtbl_` and the m2c names `temp_`, `var_`, `phi_`, `spXX`, `argN`, plus legacy `unkXX` members. `unk_<HEX>` is the ruling's name for an unknown member, not a placeholder. Keep a placeholder until evidence names the thing; never invent a confident name. |
| R25 | Prototypes outside a header: file-scope prototypes of functions defined elsewhere, and block-scope prototypes. |
| R27 | Struct members named `pad*`, which the project uses for untouched ranges. Name them `unk_<HEX>` (uppercase hex, no `0x`) when touched; `--strict-padding` counts them under R17 instead. |
| R33 | A function without a header comment directly above it. |
| R35 | An `if`/`else`/loop body without braces. |
| R37 | `#if 0` outside the parking form below. |

## Project profile

| item | this project |
| --- | --- |
| Compiler and dialect | IDO 5.3 (static recompilation), `-O2 -g3 -mips2 -signed -Xcpluscomm`. C89: declarations at the top of a block, no `for`-loop declarations, `stdint.h` or `stdbool.h`. `//` comments are accepted. Plain `char` is signed under the default flags; use the `types.h` aliases (`s8`, `u8`, ...). |
| Types | `types.h` aliases and the pinned SDK's headers (`lib/ultralib`), never local copies. Shared game types live in `include/`; unit-private types may stay in their unit (see the [shared type rules](decompilation-workflow.md#shared-type-definitions)). |
| Naming | The maintainers' ruling in [Naming](#naming) below: project conventions, advisory; SDK names keep their spelling. |
| Layout | K&R braces, four-space indent, no spaces inside parentheses. |
| Line information | The ROM bytes never change. The ROM carries no line information and no source uses `__LINE__`, so comments, indentation and blank lines cannot affect them. Which statements share a source line can affect what the compiler emits: the build is `-g3`, where a line boundary limits instruction scheduling, and `func_1501EA18`, `func_150DAE70` and `func_15196748` only reproduce the ROM with certain statements on one line (see [IDO source idioms](matching-reference.md#ido-source-idioms)). A layout change that fails the byte gate is reverted, and the lines it would have split carry a `// RULE-EXCEPTION: layout` note. Layout and comment changes go through the byte gate once per batch, in their own commits. |
| Parking | Unmatched functions are `GLOBAL_ASM`. Unfinished C candidates are parked in `#if 0 /* CONKER_DEFERRED_CANDIDATE <function> CURRENT (<score>) */` blocks, which the checker skips and R37 exempts. |
| Byte gates | `./conker build` (full ROM, main and debugger) and `./conker game-build` (game overlay); `verify-batch` for function batches. |
| Rule checker | `./conker rules` |
| Globals | Globals that matched C uses are declared in `include/globals.h`, maintained by `./conker hoist-externs`. Units that define storage of their own (file-scope variables or `static` locals) include it too. **Ruling of 2026-12-23:** such a unit is excluded only when the byte gates show that the header moves its storage; it then carries a `hoist-externs: leave` comment with the reason, and its `extern`s stay local as R2 work. |
| Rule changes | Padding members (`pad*`) are advisory R27 rather than R17, because they name untouched ranges, the honest form R27 allows; `--strict-padding` restores R17. R2 is not relaxed: no surviving source shows the original declared externs in units. **R2 ruling for new `extern`s:** when the global's owning module is clear, adding its `extern` to that module's header is a pre-approved shared change, as long as the edit only adds the declaration; it still goes through `finish` / the byte gates as usual. Until modules have their own headers, that header is `include/globals.h`. Otherwise a unit-local `extern` is allowed and recorded as R2 debt for the R2 cleanup pass, which `./conker hoist-externs` runs. **R2 ruling of 2026-12-23:** a unit may keep an `extern` whose struct type only that unit uses; the checker must verify it (see [Externs with a private type](#externs-with-a-private-type-r2)). Never move, rename or copy a type to make an `extern` qualify: two units that describe one global with two private types are a conflict to settle, not two exceptions. **Later R2 rulings of 2026-12-23:** the same holds for an `extern` whose type is a callback type private to the unit, only when the callback's signature names a private struct of that unit; a struct around a single scalar stays refused, and an `extern` inside a function body stays a finding. **R17 ruling of 2026-12-17:** an empty `if` whose test (and any call in it) the ROM really performs, and a self-assignment whose reload and store the ROM really performs, are accepted with a `// rom-evidence:` note naming the ROM instructions; `|= 0`, `if (1)` and other code-neutral forms stay R17. **R17 ruling of 2026-12-23:** `volatile` with a `// volatile:` note naming the ROM addresses is accepted in `func_80004074`, `func_8000FA64`, `func_150C5F40` and `func_150C6870`, where the ROM stores a value and loads it back, or loads one word twice; besides these and the write-only results in `save_slots_and_settings.c` (ruling of 2026-12-17) every function needs its own ruling; the checker only looks for the note. In `func_1515FB70` a `// rom-evidence:` note is accepted although the ROM performs only half of the empty test. `text_measure` may keep a test the compiler deletes, because a sibling runs the same test. `func_1506E46C` reuses a variable without ROM evidence and stays `MATCH-PENDING`. **Ruling of 2026-12-25:** 21 functions are accepted by name in [their own section](#ruling-of-2026-12-25); two of its grounds, a leftover ROM instruction and a twin function, still need a ruling for every new function. |
| Tooling | New standalone tools are written in C where practical (as `tools/rules/rules_check.c` is); the existing Python tooling stays. |

## Naming

This is the maintainers' ruling. It sets project conventions, not claims
about the original source. It is **advisory**: a naming rule never makes a
function `MATCH-PENDING`.

**Our conventions come first (ruling of 2026-12-26).** Every name for Conker's
own code follows the table below. A ROM string is evidence of what something
is, not a spelling to copy: the debug ROM's label `ClampYTop` gives
`clampYTop`, `pssd_waist_wobble` gives `drunkWaistWobble`, and a descriptive
name that is already good stays. Cite the string where the name is not obvious
from the code.

**SDK names keep the SDK's spelling** (`osSendMesg`, `OSThread`), including the
parameters and locals in our copies of SDK functions, so that calls and types
agree with the headers.

**Placeholders stay until evidence names them.** These are `func_`, `D_`,
`B_`, `jtbl_` and m2c names (`temp_`, `var_`, `phi_`, `spXX`, `argN`). Never invent a
confident name (R7).

| Kind | Convention | Example |
| --- | --- | --- |
| Functions | `snake_case` with a module prefix | `player_update`, `camera_set_target` |
| Types (struct/union/enum/typedef) | `PascalCase`. In new or touched types, the struct tag and its typedef share the name. Existing anonymous typedefs are not retagged just for this. | `typedef struct PlayerState { ... } PlayerState;` |
| Struct members, locals, parameters | `lowerCamel` | `animFrame`, `targetPos` |
| Globals | `g` + module word + `PascalCase`. Never `gSP`, `gDP` or `gs`, which are GBI macro namespaces. | `gCameraTarget`, `gPlayerState` |
| File-local statics | `s` + module word + `PascalCase`. Adding `static` changes symbol binding, so it still goes through the byte gates. | `sBloodSpawnTable` |
| Macros, `#define` constants | `UPPER_SNAKE` | `MAX_ACTORS` |
| Enum constants | `UPPER_SNAKE`, prefixed with the enum's name | `ANIM_STATE_IDLE` |
| Unknown struct members | `unk_` + uppercase hex offset, no `0x`; arrays for unknown ranges. Existing `unkXX` and `pad*` names are legacy, normalised when touched. | `unk_7C`, `unk_70[0x10]` |

Renaming happens in its own commits and passes the byte gates once per batch.
A rename alone never counts as a match.

**What a rename touches.** `func_80003330` states its address and
`osSpTaskLoad` does not, so the symbol file has to:

- Rename the word in `src/` and `include/`, and keep each declaration in its
  place: the order in a header can move a unit's storage.
- Add `name = 0x<address>;` to `config/symbols/us.txt` (main) or
  `config/symbols/game-us.txt` (GAME), and to both for a global that both use.
  The split, the link, the linked comparison proof, `objdiff` and rule R2 take
  the address from there, so record the name once. Give a
  function `// type:func` and no size: the inventory's size includes trailing
  alignment, which `objdiff` would count as code.
- In `progress/functions.json` change `regions.us.symbol` only. The work-item
  id, `symbol`, keeps `func_<ADDRESS>`: commands, attempt records and evidence
  use it.
- One function has a name for each address it is linked at. In main,
  `func_80024770` is `osGetCount`; the `0x1000xxxx` name of the same code is
  another symbol there, and the debugger links with main. In GAME the
  `0x1000xxxx` name is the only one, and `config/game/us-sdk.ld` binds it.
- The line in the symbol file is the declaration that cites the evidence: put it
  under a comment that names the header, source or string.
- Leave the maintained assembly (`src/main/*.s`, `src/game/*.s`) as it is. It keeps
  the address labels, and the bootstrap symbols define them: for `init_71D0.s` in
  main and for all of the GAME's files.
- Compare the objects before and after. Only symbol names may differ.
- A name that original assembly uses changes the text a fresh split makes, and the
  recorded hash of that routine goes stale. A worktree that keeps the old text does
  not show it: refresh the split, then run
  `./conker verify-original-asm <id>... --refresh` for the routines concerned.

[Names](evidence/names/README.md) lists the names, their evidence and
the ones that are not applied.

## Running the checker

```sh
./conker rules                       # summary: both numbers and per-rule counts
./conker rules --pending             # one line per MATCH-PENDING function, its rules and note reasons
./conker rules --findings src/game/levels/path_racing_and_bots.c
./conker rules --accepted            # list the externs R2 accepts by the ruling of 2026-12-23
./conker rules --advisory --max-lines 200
```

The checker is read-only and needs no ROM. It lexes C without expanding
macros and treats every live C function definition under `src/` as
bytes-matched. Unmatched code is `GLOBAL_ASM`, and parked candidates are
skipped. It reads one branch of every conditional chain. `#if 0`/`1`,
`#ifdef`, `#ifndef` and `defined` are evaluated against the US build's `-D`
flags (the Makefile's `CFLAGS` and `PROFILE_CFLAGS_us`, mirrored in the
checker), the file's own `#define`s and `#undef`s, and the macros of the
`include/` headers it includes, followed transitively. SDK headers under
`lib/ultralib` are not read, so their macros count as undefined. Any other
condition counts as true, so its `#else` is skipped. It always reads `include/` for shared types. R1 compares
only the files it reads, so run it over all of `src/` (the default) for the
full count. It builds with the host `cc`, or inside the toolchain image when
the host has none. `--fail-on-pending` exits 1 when any function is
`MATCH-PENDING` or a marked note is stray; nothing in CI uses it yet.

## Externs with a private type (R2)

By the ruling of 2026-12-23 an `extern` may stay in its unit when its struct
type is used by that unit only. A later ruling of the same day adds callback
types, described after the list. The checker accepts an `extern` only when it
has verified all of this from the files it reads:

- It has read every `.c` and `.h` file of `src/` and `include/`. A run over part
  of `src/` accepts nothing. SDK headers and library sources under `lib/` are
  not read.
- The declared type is a struct or union whose body stands at file scope in
  the same `.c` file, named directly or through typedefs of that file, or a
  pointer to or an array of one. Scalars, enums, functions and types from
  headers do not qualify; for function pointers see below.
- The struct is not another type in disguise: a wrapper around one scalar, one
  pointer or one type that another file names, a union of members of one type, or a copy of a
  header's type with the same member types and names. A struct around an array
  of several elements, such as `{ s32 values[4]; }`, does qualify.
- No other file names the type, its tag or a typedef on the way to it.
- No other file names the global, the address in its name, or an address
  inside it, and the global does not lie inside one that another file declares
  or defines. The checker works with the least size it can prove: an array whose
  bound is missing or not one plain number counts as one element, and a type it
  cannot size counts as nothing.
- The address of the global is known: its name states it, or
  `config/symbols/us.txt` or `config/symbols/game-us.txt` records it. Without
  either it is refused, because it cannot be compared with the others.
- No `name = 0x...;` line of `config/game/us-sdk.ld` gives a symbol an address
  inside the global: the libraries use those symbols.
- The unit declares the global `extern` once, at file scope, and no macro of the
  unit replaces it or the type. The unit may also define the global.
- No file pastes tokens with `##`, which could build the name.

A file names a word when the word stands anywhere in it outside a comment, also
in code the preprocessor drops, so a second unit that starts to use the global
or the type brings the finding back. The generated assembly of a `GLOBAL_ASM`
function counts for its unit when it is there; the summary says how many of
these files were not. Other assembly is not read, and a name in another file
whose address is not known cannot be compared by address.

**Callback types.** An `extern` whose type is a callback type of the unit is
accepted under the same conditions, with the callback type in the place of the
struct, when the signature names a private struct of that unit:

- The callback type is a typedef of the form `typedef R (*Name)(P, ...);` in
  the same `.c` file, used directly, through further typedefs, or as a pointer
  to or an array of it. A function pointer written out in the `extern` line and
  a function typedef (`typedef R Name(P);`) do not qualify.
- The return type or at least one parameter is a struct or union of that file,
  or a pointer to one, that meets the conditions above: its body stands at file
  scope there, before the callback type, no other file names it, and it is no
  type in disguise. A parameter that is itself a function or a function pointer,
  or that holds a struct body, does not count.
- No other file names the callback type. A signature of scalars, `void *` or
  shared types does not qualify, whoever else uses it.

The summary counts the accepted externs, and `./conker rules --accepted` lists
them, each callback one with its type, and each with the header type that has
the same member types as its struct under other names, if there is one: use
that type when it describes the same thing. A refused extern
says why at the end of its finding. The checker cannot see two more things, so
a reader must: whether two units have private types of the same shape that
describe the same kind of object, and whether one unit describes one object
through several globals of its own.

## Hoisting extern globals (R2)

```sh
./conker hoist-externs               # report what would move and why the rest stays
./conker hoist-externs --apply       # move it, then run the byte gates
```

The tool moves a global into `include/globals.h` when every unit declares it
alike (an unbounded array agrees with one bounded form, which the header
takes), every type it names is one the tool knows (the base types and those of
`types.h`, `game_vec.h` and the project headers that the hand-written part of
`globals.h` includes), no macro is another name for it, and no function (in C
or still `GLOBAL_ASM`) or other header has the name. A macro that only uses the
global inside a larger replacement does not hold it back. The tool removes the
moved declarations from their units and adds `#include "globals.h"`. A block-scope `extern` stays in its block,
because with `-g3` the declaration opens a scope that changes the emitted code
(`func_150B963C`). A global that stays is reported with its reason: declared
with different types, or naming a type the tool does not know. Run it after
matching new functions; it needs a host `cc`. With `--apply` it builds every file first and
writes them only when all succeed, so an error changes nothing.

A unit with a `hoist-externs: leave` comment is left alone. Seeing thousands
more declarations can move the storage a unit defines itself: in
`game_main_loop.c` the `static` locals land at other `.bss` offsets. When the byte
gates fail for such a unit after a hoist, restore its declarations and add the
comment with what moved. Such a unit can still share its globals through a small
header of its own that `globals.h` includes: `game_main_loop.h` for
`game_main_loop.c`, `main_vi.h` for `init_34E0.c`, `main_sched.h` for
`init_50A0.c`, `game_157840.h` for `camera_obstacle_scan.c`. New shared structures go into
`include/game_objects.h`, because the number of types in `types.h` moves the
storage of `init_34E0.c` as well. Types shared by a few units of `main` that do
not use the game's objects can have a header of their own, such as
`main_audio.h`.

The tool rewrites only the header's generated section, between its
`BEGIN hoist-externs generated section` and `END hoist-externs generated
section` lines. Add hand-written declarations, and any `#include` they need,
outside that section: the tool keeps them as written and never generates a
global declared there.

Globals of SDK types (`Gfx`, `Mtx`, `OSMesgQueue`, `OSContPad` and others) are
in the hand-written part. It selects `F3DEX_GBI_2` before the first GBI include
and includes the SDK headers those types need. The tool does not recognize SDK
types by itself, so add such a global there by hand; `--apply` then removes the
agreeing unit declarations.

A global declared with different types can often take one declaration
without changing any code:

```sh
./conker unify-externs               # try candidates; report what unifies
./conker unify-externs --apply       # write them, re-check every retyped unit
./conker hoist-externs --apply       # then move them, and run the byte gates
```

For each such global the tool proposes a variant the header can name that
keeps every declaration's information. Named types outrank sized scalars,
which outrank byte and `void` placeholders, so `struct OSThread_s` is never
rewritten to `u8`. A pointer stays a pointer, and an array stays an array or
becomes a named type; only an unbounded byte array (`u8 D_X[]`), a
placeholder for data of unknown type, may become a scalar. Among equals it prefers the variant most units use. It
rewrites the other units, compiles each of them in the toolchain container
and keeps the global only when every retyped unit's code (with relocations),
data, rodata and section sizes are identical. Globals that share a retyped
unit are retried apart, and failures try the next candidate. No build
compiles a parked `#if 0` candidate, so a unit whose parked candidate uses
the global keeps its type; the other units may still be retyped to match it. Only a compiler
diagnostic or a changed object counts against a candidate. If the container
cannot read a source (Docker Desktop bind mounts can briefly fail after a
file is replaced), the compile is retried, and a persistent failure stops the
run without deciding anything, so the result does not depend on the host.
Sources are restored by rewriting them in place, and each compile first waits
until the container sees the host's exact file contents. `src/` and
`include/` must match `HEAD` before a run (no staged, unstaged or untracked
files), and any exit before a successful `--apply`, Ctrl-C included, puts
them back. A prior
`./conker game-build` supplies the GLOBAL_ASM inputs that game units need.
What remains has no information-preserving candidate (a unit uses a private
named type) or changes code under every candidate. It needs a reader's
judgement about which type the original used.

## Ruling of 2026-12-25

The maintainer went through the 65 functions then pending, sorted by what the
ROM shows, and accepted 21 of them. The other 44 stay `MATCH-PENDING`. Every
accepted form keeps its `RULE-EXCEPTION` note with the evidence. The wording of
a form the ROM does not show stays a guess, and the note says so.

| Ground | Functions |
|---|---|
| **Reused variable with stack evidence.** A separate local grows the ROM's stack frame, or the ROM uses one home for both values. A shared register alone is not enough. | `func_1503B9BC`, `func_15087350`, `func_1517BBAC`, `func_151AD174`, `menu_update_in_play`, `func_151E565C` |
| **Form already accepted elsewhere:** a mask without effect, a second constant spelling, a `goto` the ROM jumps, an untouched stack home, integer zeros for floats, a dead store the compiler deletes. | `func_150169A0`, `func_150265CC`, `func_15038620`, `func_1509093C`, `func_150C8730`, `text_box_draw`, `menu_update_title` |
| **Statement of a twin function.** The compiler deletes it here, and the twin named in the note runs it. | `head_burst_create_profile_4`, `func_15195AA8`, `func_80010630` |
| **Leftover instruction.** An empty `if` or `else` explains a ROM instruction that has no other use, such as a store nothing reads or a branch to the next instruction. | `func_150538CC`, `func_150E1D14`, `camera_update_floor`, `func_15175958`, `func_151ACB60` |

The last ground is marked with a note that starts with the instruction's
address:

```c
// rom-leftover: 0x1512A3B8 swc1 $ft0,0x7C($sp) stores the target height, which nothing reads
if (targetHeight == 0.0f) {
}
```

It is separate from `rom-evidence:`, which says that the ROM performs the test.
The checker looks for the note and an eight-digit address only. It cannot tell
whether the instruction is really unused or whether the function has a ruling,
so check both in review. The note covers an empty block, not invented code:
`camera_move_aim`, `func_15145740`, `func_15077508`,
`actor_get_size` and `placed_object_free_vertices` have a leftover instruction too, but stay
pending because the code written for it is made up.

The [second pass](evidence/matching/pending_functions_20261225.md) records what was
tried on the 44, and new ROM evidence for seven of them. The
[ruling of 2026-12-26](#ruling-of-2026-12-26) accepts three of those seven.

## Ruling of 2026-12-26

The maintainer accepted three of the 44 functions left pending on 2026-12-25; 41
stay `MATCH-PENDING`. Each accepted form keeps its `RULE-EXCEPTION` note with the
evidence.

| Function | Ground |
|---|---|
| `func_1506E46C` | **Reused variable, shown by the debug build's code.** `id` holds the masked id and then the table entry. With `chance` rolled first, this source gives the debug function's code (0x1506E334), apart from linked addresses and one member offset, only when `id` is reused; a separate local grows its stack frame from 48 to 56 bytes. |
| `func_1516D738` | **Unused image lookup that `func_151720C4` runs before it draws.** |
| `func_15167C58` | **Unused image lookup that `func_15168118` runs before the same call.** |

The ruling covers these three functions only. Any further dead statement needs a
ruling of its own, also where another build or a twin function runs it.

`func_15168118` stayed pending because its unused lookup needs an index, and the 0
written there was a guess. The [ruling of 2026-12-28](#ruling-of-2026-12-28) accepts it
with the index corrected. `camera_move_swim`, `func_150379DC` and `func_150A7CB0`
stayed pending too.

## Ruling of 2026-12-28

The maintainer accepted three of the 33 functions then pending; 30 stay
`MATCH-PENDING`. Each accepted form keeps its `RULE-EXCEPTION` note with the
evidence.

| Function | Ground |
|---|---|
| `func_15168118` | **Unused image lookup, the same as in `func_15167C58`.** Its index is now the current frame, copied from the live lookup after it (0x151681AC). The compiler deletes the unused lookup in both functions, so the ROM shows neither. |
| `func_15099C14` | **Two reused variables.** In case 0xCF the ROM uses one stack home, `sp+0x13C`, for the loop bound and the result. In case 0xE7 the x delta becomes the squared distance. Only a shared register shows that one, so it rests on the same reuse in `bot_update_sight`, where a separate local grows the stack frame, and in `respawn_choose_point`. |
| `func_151AECA0` | **Deleted arm that the debug build runs.** Debug throws body pieces there (0x151B23F8-0x151B2954). With the debug condition this source gives the debug function's code (0x151B1E20), apart from linked addresses and two member offsets. US always takes the other arm but keeps traces of this one: six unused vectors on the stack and the choice of saved registers. The `NULL` test and the final 1 in the US condition are guesses that give the ROM's bytes. |

The ruling covers these three functions only. A shared register alone is still not
enough for any other function.

## Ruling of 2027-01-01

The maintainer accepted the empty `if (active)` in the `G_MTX` case of
`func_15040A78` (`display_list_call_handlers_in_range`). ECTS tests the
dispatch flag there. A [reconstruction of the ECTS walker](evidence/matching/pending_functions_20270101.md#matrix-command-in-func_15040a78)
reproduces all 156 instructions and all six switch destinations. The US
compiler deletes the test. The decision accepted the reconstruction.
The test only appears in ECTS, so the US function remains `MATCH-PENDING`
under R17.

The maintainer also accepted the disabled yaw lock in
`func_15122440` (`camera_move_swim`). The [ECTS reconstruction](evidence/matching/pending_functions_20270101.md#swim-camera-yaw-in-func_15122440)
reproduces the movement, button and actor tests and both yaw paths.
US always takes the update path. A plain `if (1)` without the other arm
also matches. The three tests and the idle arm come from ECTS. The
leading `1 ||` is inferred. This ruling is specific to this branch.

In `func_1519FE6C` (`wake_trail_draw`) the maintainer accepted the
empty texture-wrap test and the copy of the next S coordinate under
the twin-function ruling. The [comparison with missile smoke](evidence/matching/pending_functions_20270101.md#texture-wrap-in-func_1519fe6c)
identifies both operations in the corresponding strip loop. Neither
operation survives in the wake loop. The copy has a ruling, but the
empty test still leaves the function `MATCH-PENDING` under R17.

These decisions do not extend the [2026-12-25 note convention](#ruling-of-2026-12-25).
Neither the ECTS check nor the test in a different US function is a
`rom-evidence:` exemption for these two empty blocks.

## Ruling of 2027-01-02

The maintainer accepted three more functions. These decisions apply
only to the named cases.

* In `func_150379DC` (`actor_look_select_target`), the empty effect
  arm accounts for a [branch and duplicate return-address load](evidence/matching/pending_functions_20270101.md#effect-selection-in-func_150379dc).
  All 439 debug instructions agree after mapping. The state 3 comparison
  remains an inference.
* In `func_1504BE2C` (`player_update_drunk_movement`), the disabled
  update uses the [signed sine swing from the bitten path](evidence/matching/pending_functions_20270101.md#heading-update-in-func_1504be2c).
  All three builds save the heading pointer across the sine call.
  The former unscaled update also matches US.
  The drunk path's amplitude, heading write and means of disabling the
  update are inferred. This ruling covers that calculation specifically.
* In `func_151700D8` (`particle_sprite_scatter_on_square`), the empty
  index test accounts for a [reload and unchanged store](evidence/matching/pending_functions_20270101.md#edge-index-in-func_151700d8).
  That pattern at `sp+0x18C` is unique in the US, debug and ECTS
  searches described there. The condition is unknown.

The two empty arms use the existing `rom-leftover:` convention.
`func_15077508` (`actor_script_choose_path_node`) remains
`MATCH-PENDING`. The [previous-node differences](evidence/matching/pending_functions_20270101.md#previous-path-direction-in-func_15077508)
do not establish normalization.

## Clearing MATCH-PENDING functions

A [match] finding is a clue to the real source, not something to hide:

- **R4:** declare or extend the struct the offsets belong to and use its
  members. This is the usual shape of a structural pass over one unit. Where a
  shared struct already describes the object, `./conker r4-convert`
  [does it](decompilation-workflow.md#converting-fixed-offsets-to-members).
- **R2:** run `./conker unify-externs --apply`, then
  `./conker hoist-externs --apply`. A global left behind either changes code
  under every candidate type (settle the type the original used, which is type
  recovery through the byte gates) or names a type that is not in a header. If
  other units use the type or the global too, promote the type first; if none
  does, the ruling on [private types](#externs-with-a-private-type-r2) covers
  it. New `extern`s follow the R2 ruling under Rule changes.
- **R1:** promote the shared layout to one header type under the
  [shared type rules](decompilation-workflow.md#shared-type-definitions), or
  give unit-private copies distinct names.
- **R17:** find what the original wrote: a missing helper or macro (an
  open-coded GBI macro is the usual cause of `+ 0` and `* 1`), a wrong type,
  or two merged variables.
- **NOTE:** find the natural form and delete the whole note with the trick, or
  get a ruling that accepts the form. Never delete the mark alone.

Every such change is a source change: it goes through `finish` or the byte
gates like any other C edit, and a change that breaks a match is reverted.
