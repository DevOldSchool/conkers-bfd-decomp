# Original object boundaries inside completed GAME units

Some mapped GAME units hold two original objects. This page records each such
boundary that has been registered, the evidence for it, and what the evidence
does not show. The splits were registered with
`./conker split-source-unit --completed-evidence` (see the
[workflow](../../../decompilation-workflow.md#source-unit-boundaries-and-integration)).
Extending that command to completed units and registering these boundaries was
decided by the coordinating session on 2026-12-24 under the user's mandate; it
is not a maintainer ruling. The boundary of `game_B21B0` came later and is one
(2026-12-25).

## Rule

The rule and its compile tests are on
[GAME `.rodata` tables](../../data-layout/game_rodata_tables.md):

- IDO 5.3 writes an object's `.rodata` as its `const` objects and strings in
  source order, then its float literals and switch tables. A `const` table
  cannot follow a literal inside one object; a switch table can.
- Each object's `.text` and `.rodata` are 16-byte aligned sections, padded with
  zero bytes to a multiple of 16. An object begins only on a 16-byte address in
  both. The GAME image keeps this: the count on that page finds no object that
  follows another off a 16-byte address where the code between them is padded.
  (The docstring of `scripts/trim_game_rodata.py` used to read the unpadded
  cases as 4-byte packing by a later build step; they are objects mapped as two
  units.)
- A float literal exists only where a function of the object loads it, and the
  literals of one object stand next to each other.

So a unit's `.rodata` that reads literal, eight or more zero bytes up to a
16-byte address, then more tables or literals, is the `.rodata` of two
objects: the zero bytes are the first object's section padding. (Four zero
bytes alone can stand inside one object, in front of an 8-byte aligned
`double`.) The second object's code starts at a function on a 16-byte code
address after the last function that loads a literal of the first part and no
later than the first function that reads the second part. A `const` table says
less about the functions than a literal does: another object can read it.

The code does not show these boundaries. Mapped units were already cut where
the code has padding between two objects; in each case below the first
object's code ends exactly on a 16-byte address, so no padding stands there.
The word in front of each boundary function is the delay slot of the previous
function's `jr $ra`, whether it is zero or not.

## What registering a boundary checks

The command compiles each half alone with the project's flags and applies its
relocations at its ROM addresses. It keeps nothing it wrote unless, for both
halves, the whole `.text` section equals the ROM at the half's code address and
the whole `.rodata` section, its padding included, equals the ROM at the half's
data address. The same holds for `.data` where the unit has a reviewed
placement for it: each half's whole `.data` section equals the ROM, the second
half's follows the first's, and together they fill the placement. A half that
would need a section trimmed or a split layout is refused. So is an `extern`
that stands for the unit's own data: one that reaches, with its offset, into
the half's own `.rodata` or `.data`, or into the range around the unit's
`.rodata` in which no unit has a placement: from the end of the nearest
placement below to the start of the nearest one above (the end of the data
image for the last unit), less the other half's own `.rodata`. The second case
is needed because a half whose literals are all read through `extern` has no
`.rodata` of its own to compare. It also refuses an `extern` for a neighbour's
table that has no placement yet: that table needs its owner first.

A variable defined above the unit's first function is taken as the first
object's: its definition is not copied into the new file. One that belongs to
the second object has to be written between the two objects' functions before
the split is run.

That check shows the two halves are possible objects. It does not show they
are the original ones: two objects joined at a different function could pass
it too. A boundary is registered here only where one function start fits, as
the table shows.

## Registered boundaries

| Unit | New unit | Boundary function | First object's `.rodata` | Second object's `.rodata` | Function starts that fit |
| --- | --- | --- | --- | --- | --- |
| `game_111670` (`0xE41C0:0xE4550`, 3 functions) | `game_111A00` (`0xE4550:0xE5AE0`, 6 functions) | `func_150E4550` | `0x800A1060`, 0x10: the literal `-10000.0f` that `func_150E42F8` loads, then twelve zero bytes | `0x800A1070`, 0x100: three tables (`0x800A1070`-`0x800A1128`), seventeen literals, then four zero bytes up to `game_112F90`'s data at `0x800A1170` | `func_150E4550` only: `func_150E42F8` is the last function that loads the first object's literal, `func_150E4550` the first that reads the second object's data (the table at `0x800A1070`), and the one function between them, `func_150E4514`, does not start on a 16-byte address |
| `game_156160` (`0x128CB0:0x1298C0`, 1 function) | `game_156D70` (`0x1298C0:0x129C30`, 2 functions) | `func_151298C0` | `0x800A35D0`, 0x40: two literals, a switch table of ten targets and the literal `-10000.0f`, all of `func_15128CB0`, then twelve zero bytes | `0x800A3610`, 0x10: four literals that `func_151298C0` and `func_15129934` load, with no padding; `game_1570E0`'s data follows at `0x800A3620` | `func_151298C0` only: it follows `func_15128CB0` directly and loads the first literal of the second object |
| `game_B21B0` (`0x84D00:0x84D70`, 1 function) | `game_B2220` (`0x84D70:0x85B70`, 7 functions) | `func_15084D70` | `0x8009D920`, 0x40: eight `const u8` tables that only `func_15084D00` reads, then four zero bytes | `0x8009D960`: two literals of `func_15084D70`, eight zero bytes, two switch tables. Not one object, see below | `func_15084D70`, as `func_15084D00` is the only reader of the tables |

Notes on the rows:

- `game_111670`: the strongest case. `0x800A1060` is a literal of
  `func_150E42F8` and `0x800A112C` to `0x800A113C` are literals of
  `func_150E4E04`, the next eleven words those of `func_150E5558` and
  `func_150E5810` (the `extern` form of each of the two named functions gives
  other code; see [the unit's
  literals](../../data-layout/game_111670_float_constants.md)), and zero bytes
  and `const` tables stand between them, so the two functions are in different
  objects whatever holds the tables, and `func_150E4550` is the one 16-byte
  start between them. `func_150E42F8` of the first object calls `func_150E4550`
  of the second. Not shown: that `game_111A00` is one object. `func_150E5810`,
  its last function, starts on a 16-byte address and its three literals start
  on one too (`0x800A1160`), after 0xF0 bytes of data, so a third object
  holding that function alone would leave the same bytes. The counts of the
  tables come from exact fit, not from a check in the code: 20 materials (two
  of the three callers mask the index with `0x1F`; the third passes a stored
  byte) and 3 strengths (the three callers pass 0 or 1; nothing known reads the
  third row of `D_800A1110` or `D_800A111C[2]`).
- `game_156160`: also a literal on each side. `0x800A3600` is a literal of
  `func_15128CB0` and `0x800A3614` onward are literals of `func_15129934`, with
  twelve zero bytes and the word `0x800A3610` between, so these two functions
  are in different objects, and `func_151298C0` is the one 16-byte start
  between them. The word `0x800A3610` itself gives the same code as a literal
  and as an `extern`, so it is not shown to be a literal of `func_151298C0`;
  the boundary does not rest on it. The unit also has `.data`,
  `0x80089520`-`0x80089560`: a counter, two `s32[4]` and a `Vec3f` that
  `func_15128CB0` alone reads in this unit (0x30 bytes), then an `s16` that
  only the two functions of the second object read, with fourteen zero bytes.
  The split gives the `s16` to the second object as its whole `.data` (0x10 at
  `0x80089550`). The bytes do not decide this: the first object could define
  the `s16` itself, and its `.data` would then be 0x32 bytes padded to 0x40,
  the same bytes. It is given to the second object because that object's
  functions are its only readers in the pair; `game_32740` writes it from
  outside either way.

- `game_B21B0`: registered on the maintainer's ruling of 2026-12-25, not by the
  command, which refuses it. The first half passes the check as a whole object:
  `func_15084D00` compiled alone gives 0x70 bytes of `.text`, 0x20 of `.data` at
  `0x80087240` and 0x40 of `.rodata` at `0x8009D920`, all equal to the ROM with
  their padding. The second half does not. Its literals end at `0x8009D968` and
  its first switch table stands at `0x8009D970`, a gap no single object leaves,
  so it holds at least one more object and keeps a split layout
  (`scripts/split_game_rodata.py`). That later seam is in the table below; the
  ruling does not cover it.

  For the seam: a compiled object with the tables and the literals in one file
  puts the first literal at `0x8009D95C`, and the ROM has it at `0x8009D960`, a
  16-byte address. One object could leave that gap only with a word of zeros in
  its constants that nothing reads; the bytes cannot exclude that, but the later
  gap shows that the old unit held more than one object. The second object holds `func_15084D70`, which loads those
  literals. That it does not also hold `func_15084D00` rests on that function
  being the only reader of the tables and of `D_80087240`, not on the bytes: a
  data-only object with the tables would leave the same image, and the four zeros
  at `0x8009D95C` would be its end padding as well.

## Seams not registered

The ROM shows these by the same reading. None is registered; a seam whose
halves link is not registered for that reason alone.

| Unit | First object's `.rodata` ends | Function starts that fit | Why not registered |
| --- | --- | --- | --- |
| `game_14EE80` | `0x800A3428`, zero bytes to `0x800A3430` | `func_15121C00` | both halves pass the check, but the word after the zero bytes gives the same code as a literal and as an `extern`, so it is not shown to be a literal of the second part; held for a decision (local branch `claude/game-unit-splits-weak`) |
| `game_14F580` | `0x800A3464`, zero bytes to `0x800A3470` | `func_15122170` | as `game_14EE80`: the word before the zero bytes is not shown to be a literal; held for a decision (local branch `claude/game-unit-splits-weak`) |
| `game_11D830` | `0x800A18B8`, zero bytes to `0x800A18C0` | `func_150F1A00` | the first half is not a whole object: its `.rodata` starts at `0x800A1838`, off a 16-byte address, and continues the data of the units before it |
| `game_EF410` | `0x800A0294`, zero bytes to `0x800A02A0` | `func_150C29F0` | the literal of `func_150C2424` that stood in the way is written since 2026-12-24; the split itself is not registered |
| `game_EF410` | `0x800A0318`, zero bytes to `0x800A0320` | `func_150C3160`, `func_150C3230` | two starts fit |
| `game_3F820` | `0x80096564`, zero bytes to `0x80096570` | `func_15012470`, `func_150124A0` | two starts fit |
| `game_13F9D0` | `0x800A2F58`, zero bytes to `0x800A2F60` | `func_15112A80`, `func_15113180`, `func_15114050` | three starts fit |
| `game_18A8F0` | `0x800A6528`, zero bytes to `0x800A6530` | `func_1515F170`, `func_1515F1B0`, `func_1515F270`, `func_1515F850` | four starts fit |
| `game_16EE20` | `0x800A5478`, zero bytes to `0x800A5480` | `func_151422C0`, `func_15142600`, `func_151429E0`, `func_15142A80` | four starts fit |
| `game_B2220` (part of `game_B21B0` until 2026-12-25) | `0x8009D968`, zero bytes to `0x8009D970` | `func_15085410`, `func_15085420`, `func_15085430`, `func_15085710` | four starts fit; the second part starts with a switch table, so this seam rests on the eight zero bytes alone |

An object whose `.rodata` is already a multiple of 16 bytes long leaves no
zero bytes, so this reading does not find every boundary. One such candidate
is known: `game_14F8F0` has seven literals at `0x800A3480`, four zero bytes,
then one literal at `0x800A34A0`, on a 16-byte address, loaded by
`func_15122980`, which starts on a 16-byte address and is the second of the
unit's two functions. Four zero bytes are below the eight this page asks for,
so it is listed here and not registered.
