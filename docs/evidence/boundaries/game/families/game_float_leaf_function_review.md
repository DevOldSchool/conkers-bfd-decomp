# US float matrix and vector leaves: likely original assembly

Evidence kind: `structural_analysis`.

**These five functions count as original assembly, in the class "likely", not "proven",
by maintainer decision of 2026-12-24.** The decision rests on this page. It replaces the
provisional record of 2026-12-22.

- **For it:** they sit among 65 reviewed assembly routines. No C form tried gives the ROM's
  words with one compiler's own tools. No [new IDO trial](#new-ido-trials-of-2026-12-24)
  used `$f4`-`$f10` as they do, except for the dot product with changed register options.
- **Against "proven":** none carries a marker accepted in the
  [per-function review](game_raw_handwritten_function_review.md#markers), and compilers
  other than the IDO releases tested are not excluded. One C form of `func_150AD930` gives
  its words through
  [GCC and IDO's assembler together](#gcc-output-through-idos-assembler-2026-12-24).

The marker list is unchanged. The register use described below is an observation, not a
marker or a rule. The decision covers these five only and sets no precedent for any other
function.

| Function | Unit | US address | Bytes | Role | Observation |
| --- | --- | --- | ---: | --- | --- |
| `func_150A7BC0` | `game_D5070` | `0x150A7BC0` | 80 | identity matrix | literal 1.0 held in `$f4` for four stores |
| `func_150A7DA0` | `game_D5250` | `0x150A7DA0` | 80 | translation matrix | literal 1.0 held in `$f4` for four stores |
| `func_150AD900` | `game_DADB0` | `0x150AD900` | 48 | dot product | in-place `mul.s` on `$f4` and `$f8` |
| `func_150AD930` | `game_DADB0` | `0x150AD930` | 48 | vector length | in-place `mul.s` on `$f4` |
| `func_150AD8B0` | `game_DAD60` | `0x150AD8B0` | 80 | cross product | four pointer loads in `$f4`-`$f10`, each read twice |

Together they span 336 bytes. 16 of those are zero padding, so the progress report counts
320. Their maintained source is `src/game/<unit>.s`
([route](../game_maintained_assembly.md)).

The tool's ROM proof shows that each listing assembles to the ROM's bytes. It does
not show who wrote the code. The classification gives no C-match credit and cannot
complete a C source unit.

## Recheck of 2026-12-23

No natural C matches any of the five, and none was changed. The result is narrower than
"handwritten": **the register use excludes the IDO 5.3 C tested here, not every
compiler.** Hand assembly is inferred from the neighbouring routines.

## Observations

Every statement about IDO below is a count over C compiled for this page or over the
matched functions, not a general rule about the compiler.

### Matrix leaves: `func_150A7BC0`, `func_150A7DA0`

- `mtc1 $at, $f4` (`0x150A7BC4`, `0x150A7DA4`) is the only definition of `$f4`, which
  is then stored through `$a0` at `+0x0`, `+0x14`, `+0x28` and `+0x3C`, the last in the
  `jr $ra` slot. `$f0`, `$f2` and `$f12`-`$f18` stay free.
- In the C compiled for the recheck, a literal kept for all four stores was in `$f0` or
  `$f2`, or in `$f12` or `$f14` with a stack store. It was never in `$f4`. At `-O1`
  with a local variable, `$f4` fed a stack store and the first store only, and the value
  was then loaded again.
- **The register is most of the case.** An earlier C form with a volatile matrix, at `-O2`
  without `-g3`, gives the ROM's instructions in order and differs only in using `$f0`.
- Without `-g3`, simple C also loses the ROM's store order: the integer stores move ahead
  of the float stores. With `-g3`, adding the unreachable tail used for `func_150A7CB0`
  fills the last slot but keeps `$f0` and leaves a `nop` after `mtc1`, where the ROM has
  a store. That tail therefore does not explain these two.
- The zeros are stored with `sw $zero`. IDO stored `0.0f` to a float field with `swc1` in
  every form tried, so C would need integer zeros beside float ones in one matrix.
- `func_150A7DA0` stores `$a1`-`$a3` as they arrive. Its callers pass floats: 4 of 6 call
  sites fill at least one of the three with `mfc1`, and the other 2 load them from memory.
  With `f32` parameters no form tried stored all three raw.

### Vector leaves: `func_150AD900`, `func_150AD930`

- `mul.s $f4, $f4, $f6` (`0x150AD918`), `mul.s $f8, $f8, $f10` (`0x150AD924`) and
  `mul.s $f4, $f4, $f4` (`0x150AD948`) overwrite a register they read, although neither
  function names `$f12`-`$f18`. No C form of the recheck did that; for the later
  trials see [the counts below](#new-ido-trials-of-2026-12-24).
- For `func_150AD930`, plain assembly text (three loads, three multiplies, two adds,
  square root) gives the ROM's bytes through IDO's own assembler, including the `nop` at
  `0x150AD944`. That needs `-mips1 -Wab,-r4300_mul`; the GAME units use `-mips2`, where no
  order tried did. Those flags do not reproduce the other four from the text orders tried.

### Cross product: `func_150AD8B0`

- `$f4`, `$f6`, `$f8` and `$f10` are loaded through pointers at `0x150AD8B8`-`0x150AD8CC`
  and each is read twice, with no reload and no stack store. The products use
  `$f12`-`$f18`.
- With the six inputs in locals, IDO at `-O2` and `-O3` did the opposite: they took `$f0`,
  `$f2` and `$f12`-`$f18`, and the products took `$f4`-`$f10`. Without locals it used
  `$f4`-`$f10` for inputs too, but loaded them again for later products.

### Assembler renaming does not explain the registers

The compiler's assembly text was compared with the finished object for 5,349 compiled
functions, of which 2,377 use float registers. The finer comparison covered the 6,515
blocks that could be aligned.

- as1 renamed about 260 values in some 40 functions. **It can create in-place
  operations:** 18 arithmetic results reused a source register although a higher one was
  free, as in `func_15107B78`.
- Renamed loads and literals took the highest free register in 150 of 151 cases. The
  exception was an alignment error.
- All five functions load or create values in `$f4` and up while higher registers are
  free, so renaming does not give their assignments. This also covers `func_150AD8B0`,
  which the first version of this note left open.

### Counts over the ROM words of the matched US functions, for context

| Pattern | Matched functions |
| --- | ---: |
| In-place single-precision arithmetic on `$f4`-`$f10` | 281 |
| The same, with no `cvt` and `$f12`-`$f18` never named (as in the vector leaves) | 0 |
| Literal in `$f4`-`$f10` read twice or more in a block | 1 (`func_150265CC`) |
| The same, with `$f12`-`$f18` never named (as in the matrix leaves) | 0 |
| Pointer load in `$f4`-`$f10` read twice or more in a block | 4 |
| Four such loads in one block (as in the cross product) | 0 |

Among the 95 other `original_asm` functions one has the vector leaves' pattern:
`func_150AA5A8`, a reviewed handwritten routine in the same region.

The zeros are weak evidence. Only 31 matched functions compute into `$f4`-`$f10` with
no `cvt` and no high register named, and only 35 shared literals occur in matched
functions without a high register.

## The last `jr $ra` slot

All five fill it, and so does `func_150A7CB0`. Of the other 1,216 matched GAME functions
without a frame, 1,215 have a `nop` there and one, `func_151733D8`, does not. At least
158 of the `nop`s say nothing, because those functions are empty or end in a block that
is only the return.

This shows that the six are not normal C at the GAME flags (`-O2 -g3`). It is not evidence
against C in general:

- Without `-g3`, 681 of the 1,214 GAME functions without a frame that were recompiled
  fill the slot.
  `init_3920.c` is a MAIN unit built that way; no GAME unit is.
- With `-g3`, a function with an unreachable exit also fills it. The C recorded for
  `func_151733D8` and `func_150A7CB0` has one.

## `func_150A7CB0`

The scale matrix sits between the two matrix leaves and is recorded as matched C
(`MATCH-PENDING`), because its bytes need an invented unreachable tail. The recheck did not
change that. No natural C was found, with or without `-g3`.

- **For assembly:** the filled last slot, integer zeros beside a float one, and
  `$a1`-`$a3` stored raw although 5 of its 10 call sites pass all three from float
  registers. Its form follows the two matrix leaves. The fixed-point versions on either
  side, `func_150A7C10` and `func_150A7D00`, are accepted handwritten routines.
- **Against:** nothing in its registers. The literal in `$f4` is used once, which is what
  IDO does. Its case is context, and weaker than that of the other five.

## Other compilers

GCC 2.7.2 (the `decompals/mips-gcc-2.7.2` v0.2 build, tuned to KMC output) and IDO 7.1
(`decompals/ido-static-recomp` v1.2) were run on all six routines. Neither gives the
ROM's words for any of them. The least differences, counted by position up to the return slot:

| Function | GCC 2.7.2 | IDO 7.1 |
| --- | --- | --- |
| `func_150AD8B0` | 14 of 19 | 17 of 19 |
| `func_150AD900` | 4 of 12 | 10 of 12 |
| `func_150AD930` | 5 of 11 | 9 of 11 |
| `func_150A7BC0` | 5 of 19 | 16 of 19 |
| `func_150A7CB0` | 2 of 19 | 2 of 19 |
| `func_150A7DA0` | 5 of 19 | 16 of 19 |

- **Some signs count against IDO C only.** Ordinary C under this GCC stores `0.0f` as
  `sw $zero`, stores `$a1`-`$a3` raw, fills the return slot and multiplies in place on
  `$f4` and `$f8`.
- **What GCC does not give:** for the matrix leaves, 1.0 in `$f4` (it uses `$f0`) and the
  order of two stores; for the vector length, assembled with the GNU assembler, the ROM's
  order and registers together. In another form it has all ten instructions of that
  routine, with one pair swapped and the `nop` missing.
- **Control:** the same GCC gives none of 342 matched functions with float code and no
  frame, so a match here would have meant something. No library or unit points to GCC.
- **IDO 7.1 is no independent alternative:** at the GAME flags it gives the ROM's words
  for 295 of 346 matched float functions without a frame.

### GCC output through IDO's assembler (2026-12-24)

GCC's text was also assembled with IDO's `as1` instead of the GNU assembler. For one
routine, `func_150AD930`, that gives the ROM's words. **This is not a match, and none is
claimed:** the function stays "likely", not matched C.

- **What gives the words:** `x`, `y` and `z` loaded into locals and
  `return sqrtf(x * x + y * y + z * z);`, `nop` included. It needs two compilers' tools at
  two `-mips` levels: GCC 2.7.2's `cc1` at
  `-O1 -mips2 -ffast-math -fno-delayed-branch` (or `-O2` with `-fno-schedule-insns`), then
  IDO 5.3's `as1` at `-mips1 -Wab,-r4300_mul`. `as1 -mips2` does not give them.
- **Why it is not a match:** that GCC is not in this project's toolchain, no build is known
  that pairs the two at different `-mips` levels, and no other function points to one. It
  does mean that this routine's registers no longer count against C in general.
- **Where the GCC came from:** it is the Linux binary of the `decompals/mips-gcc-2.7.2`
  v0.2 build named above, already present from the 2026-12-23 test. Nothing was downloaded
  for this one. It ran in a container without network access. SHA-256 of `cc1`:
  `fb79cb82b2de2437d7cf11feb4a6a6415f8b375d79bbbf1d7a9eb935331c9f7b`.
- **The other four stay unmatched.** The least instructions not matched are 5 of 19 for each
  matrix leaf, 14 of 19 for `func_150AD8B0` and 4 of 12 for `func_150AD900`. In every
  form tried GCC kept the matrix leaves' 1.0 in `$f0` or `$f2`.

### Was the code scheduled by IDO's assembler?

`as1` at `-O2` reordered none of 118 small functions when its own output was fed back to
it. The words of the five were tested the same way at `-O1` and `-O2`, `-mips1` to
`-mips3`, with and without `-r4300_mul`:

- `func_150AD930` comes back unchanged, only at `-mips1 -Wab,-r4300_mul`.
- The other four are reordered at every setting.

This is a hint that `as1` did not schedule those four, not proof. In a larger control, 38 of
45 functions from GAME sources compiled without `-g3` came back unchanged. With `-g3` the
test says little: 106 of 194 matched functions kept their order.

## New IDO trials of 2026-12-24

10,019 single-file objects were compiled from new C forms and compiler settings. They hold
4,002 different instruction sequences, because many forms and settings give the same code.
**None has the ROM's words for any of the five.** The least instructions not matched were
5 of 19 for each matrix leaf, 16 of 19 for `func_150AD8B0`, 8 of 12 for `func_150AD900`
and 8 of 11 for `func_150AD930`.

- **Forms:** one-expression macros, static functions at `-O3`, struct copies, unions, K&R
  definitions, and later 1.0s copied from a stored one. For the vector routines, every
  choice of which loads are locals was compiled.
- **Settings:** IDO 5.3 at `-O0` to `-O3` and `-mips1` to `-mips3`, and IDO 7.1's C and
  C++ front ends. `-O0` was used for the matrix leaves only. 6,538 vector and 354 matrix
  objects also changed the float register options (`-Wc,-freg...`), which nothing in the
  game is known to use. 6,624 of the vector objects are at `-O2 -g3 -mips2` only.
- **Pascal**, not in the total: versions of all but `func_150A7DA0`, at three levels. None
  had the ROM's registers.

One script read the registers in all objects and, as a check, in the ROM's words.
"Changed" means the float register options:

| What the ROM does | Trial objects that do it |
| --- | --- |
| Matrix leaves: one value in `$f4`-`$f10` stored in all four diagonal places | 0 of 1,505. None stores one in two places. Where one value serves all four, it is in `$f0` (839) or `$f12` (40) |
| `func_150AD8B0`: three pointer loads in `$f4`-`$f10` read after a store through a pointer | 0 of 2,027 has even one |
| `func_150AD900`: `mul.s` over an operand in two of `$f4`-`$f10`, without `$f12`-`$f18` or the stack | 0 of 822 with the normal options; 59 of 4,360 with changed ones |
| `func_150AD930`: a register of `$f4`-`$f10` squared in place, without `$f12`-`$f18` or the stack | 0 of 1,305 |

A small test shows the same for stores. At `-O1` a constant in `$f4` served five direct
stores, four to globals and one to the stack. When the stores to memory went through a
pointer, the value was loaded again for each one after the first.

These counts describe the C that was tried. They do not show that no C could do it.

## Limits

- **Other compilers are not excluded.** This is why the five are "likely" and not "proven".
- **One GCC build and one other IDO were tested, on 2026-12-23 and 2026-12-24.** See
  [Other compilers](#other-compilers). A GCC that schedules for the R4300 was not tested;
  that matters mainly for `func_150AD930`.
- **as1's renaming order was measured, not read from its source.** 676 functions whose
  block counts differ between text and object were left out of the finer comparison.
- **At `-O1`, C can hold twice-read pointer loads in some of `$f4`-`$f10`.** The statement
  on the cross product is limited to `-O2` and `-O3`.
- **The neighbours are context only.** 65 routines from `0x150A3A70` to `0x150AE2A0` were
  already `original_asm`.
- **No caller helps.** None of the six is called from a handwritten routine, so no caller
  shows a register contract outside o32.

## What a later recheck should look at

- A GCC with its own R4300 scheduling, on `func_150AD930` first. Nothing found so far
  points to one.
- The last C candidates and their scores. They were removed from the active sources
  with this classification and remain in Git at `3cfed773`: `func_150A7BC0` 145,
  `func_150A7DA0` 145, `func_150AD8B0` 490, `func_150AD900` 660, `func_150AD930` 320.
  Later trials without `-g3` reached 420, 315 and 260 for the last three.

If a recheck finds matching C, the function becomes matched C. If the evidence turns out
too weak, it goes back to `raw_asm`. Both take the function out of the "likely" class.

## Reproduction

```sh
./conker game-asm --profile us
./conker verify-original-asm <id> --check
```
