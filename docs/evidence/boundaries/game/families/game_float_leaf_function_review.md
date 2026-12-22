# US float matrix and vector leaves: provisional original assembly

Evidence kind: `structural_analysis`.

**These five functions are recorded as `original_asm` provisionally, by maintainer
decision of 2026-12-22, and are to be rechecked.** None of them carries a marker
accepted in the [per-function review](game_raw_handwritten_function_review.md#markers).
That review left them as `raw_asm`, and its marker list is unchanged. The register
use described below is an observation, not a marker or a rule. The decision covers
these five only and sets no precedent for any other function.

| Function | Unit | US address | Bytes | Role | Observation |
| --- | --- | --- | ---: | --- | --- |
| `func_150A7BC0` | `game_D5070` | `0x150A7BC0` | 80 | identity matrix | literal 1.0 held in `$f4` for four stores |
| `func_150A7DA0` | `game_D5250` | `0x150A7DA0` | 80 | translation matrix | literal 1.0 held in `$f4` for four stores |
| `func_150AD900` | `game_DADB0` | `0x150AD900` | 48 | dot product | in-place `mul.s` on `$f4` and `$f8` |
| `func_150AD930` | `game_DADB0` | `0x150AD930` | 48 | vector length | in-place `mul.s` on `$f4` |
| `func_150AD8B0` | `game_DAD60` | `0x150AD8B0` | 80 | cross product | four pointer loads in `$f4`-`$f10`, each read twice; weaker |

The tool's ROM proof shows that each listing assembles to the ROM's bytes. It does
not show who wrote the code. The classification gives no C-match credit and cannot
complete a C source unit.

## Observations

In IDO 5.3, uopt gives variables `$f0`, `$f2` and `$f12`-`$f18` among the
caller-saved float registers. `$f4`-`$f10` are ugen's expression temporaries, and a
freed one goes to the back of its list. as1 can rename registers afterwards.

- **Matrix leaves.** `mtc1 $at, $f4` (`0x150A7BC4`, `0x150A7DA4`) is the only
  definition of `$f4`, which is then stored through `$a0` at `+0x0`, `+0x14`,
  `+0x28` and `+0x3C`, the last in the `jr $ra` slot. `$f0`, `$f2` and `$f12`-`$f18`
  stay free. Every C form tried at `-O2` or `-O3` that kept one copy of the literal
  put it in `$f0` or `$f2`.
- **Vector leaves.** `mul.s $f4, $f4, $f6` (`0x150AD918`), `mul.s $f8, $f8, $f10`
  (`0x150AD924`) and `mul.s $f4, $f4, $f4` (`0x150AD948`) overwrite a register they
  read, although neither function names `$f12`-`$f18`.
- **Cross product.** `$f4`, `$f6`, `$f8` and `$f10` are loaded through pointers at
  `0x150AD8B8`-`0x150AD8CC` and each is read twice, with no reload and no stack store.

Counts over the ROM words of all 5,406 matched US functions, for context:

| Pattern | Matched functions |
| --- | ---: |
| In-place single-precision arithmetic on `$f4`-`$f10` | 281 |
| The same, with no `cvt` and `$f12`-`$f18` never named (as in the vector leaves) | 0 |
| Literal in `$f4`-`$f10` read twice or more in a block | 1 (`func_150265CC`) |
| The same, with `$f12`-`$f18` never named (as in the matrix leaves) | 0 |
| Pointer load in `$f4`-`$f10` read twice or more in a block | 4 |
| Four such loads in one block (as in the cross product) | 0 |

The zeros are weak evidence. Only 31 matched functions compute into `$f4`-`$f10` with
no `cvt` and no high register named, and only 35 shared literals occur in matched
functions without a high register.

## Limits

- **Only IDO 5.3 was tested.** Another compiler is not excluded.
- **as1's renaming order was measured, not read from its source.** In the traced runs
  it took the highest free register first. The case for the vector and matrix leaves
  depends on that.
- **`func_150AD8B0` is the weakest.** It names every even register up to `$f18`, so
  as1 renaming is not excluded. Two matched functions (`func_15020388`,
  `func_15166268`) also read such a register twice without a stack store.
- **For the matrix leaves the register is the whole case.** A C form with a volatile
  matrix, at `-O2` without `-g3`, gives the ROM's instructions in order and differs
  only in using `$f0`. At `-O1`, C does share a literal in `$f4`, with a visible stack
  store.
- **The filled last `jr $ra` slot proves nothing.** Three matched functions have one
  that does more than release the frame: `func_151733D8`, `func_80003920` and
  `func_150A7CB0`.
- **The neighbours are context only.** 65 routines from `0x150A3A70` to `0x150AE2A0`
  were already `original_asm`, but `func_150A7CB0`, the scale matrix between the two
  matrix leaves, has byte-identical C. That C needs an invented
  unreachable tail, so it is `MATCH-PENDING` under the code rules and does not settle
  the origin of the others.

## What a recheck should look at

- as1's register renaming in its source or binary: is the highest free register really
  always first, and can it produce the in-place operations here?
- Whether renaming can give the register assignment of `func_150AD8B0`.
- A C form that shares a literal in `$f4` without a stack store. One example would
  remove the case for both matrix leaves.
- Other compilers and flags: other IDO versions, and per-unit flags without `-g3`.
- Whether the invented tail of `func_150A7CB0` points to a construct that also explains
  the matrix leaves.
- The last C candidates and their scores. They were removed from the active sources
  with this classification and remain in Git at `3cfed773`: `func_150A7BC0` 145,
  `func_150A7DA0` 145, `func_150AD8B0` 490, `func_150AD900` 660, `func_150AD930` 320.
  Later trials without `-g3` reached 420, 315 and 260 for the last three.

If a recheck finds matching C, or decides the evidence is too weak, the function goes
back to `raw_asm` or matched C.

## Reproduction

```sh
./conker game-asm --profile us
./conker verify-original-asm <id> --check
```
