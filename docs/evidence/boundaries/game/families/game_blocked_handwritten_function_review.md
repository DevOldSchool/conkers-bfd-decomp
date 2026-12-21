# US handwritten GAME routines: blocked and refused spans

Evidence kind: `structural_analysis`. This review continues
[US handwritten GAME routines: per-function review](game_raw_handwritten_function_review.md).
It covers the 15 US spans that review left behind: twelve recorded as `blocked`
with a reason saying the routine is handwritten or uses a private register
contract, and three `raw_asm` spans of the same block. Each routine was read in
the regenerated reference assembly (`asm/nonmatchings/<unit>/<function>.s`,
generated from `reference/game/us/asm`); no assembly and no source was edited.
The acceptance rule is unchanged: a span is classified as verified original
assembly only when its own instructions carry at least one marker that IDO 5.3
at the GAME flags (`-O2 -g3`, `-mips2`, o32) does not produce. The recorded
`blocked` reason was treated as a lead, not as evidence.

Thirteen spans are classified here: ten in the first pass, and three
(`func_150A3A70`, `func_150A3FC4`, `func_150A6500`) once the GAME verifier
resolved cross-span `.L` labels (see
[Cross-span labels](#cross-span-labels)). Two are left as they were; see
[Left unclassified](#left-unclassified).

## Markers

T, D, X, J, R, F, K and U are the markers defined in the
[earlier review](game_raw_handwritten_function_review.md#markers). One marker
is added:

| Code | Marker | Why the compiler does not produce it |
| --- | --- | --- |
| C | Bare `cvt.w.s`: a float-to-integer conversion in the current FCSR rounding mode, with no `cfc1`/`ctc1` around it | At `-mips2` IDO converts a C cast to a signed integer with `trunc.w.s`. It emits `cvt.w.s` only inside the float-to-unsigned sequence, which saves FCSR with `cfc1`, sets it with `ctc1`, converts, tests the cause bits and restores FCSR. No C construct yields a `cvt.w.s` that depends on the caller's rounding mode. |

The C marker was checked against the whole US GAME reference assembly, not
only reasoned from the compiler. Counting `cvt.w.s`/`cvt.w.d` with no `ctc1`
within eight instructions either side:

| Inventory state before this pass | Functions with a bare `cvt.w` | Functions with a guarded `cvt.w` |
| --- | ---: | ---: |
| `matched` (4,988 C functions) | 0 | 120 |
| `original_asm` | 12 | 0 |
| `blocked` (this review) | 4 | 0 |
| `raw_asm` (`func_150A3FC4`, this review) | 1 | 0 |
| other `raw_asm` | 0 | 12 |

Every one of the 120 matched C functions that contain `cvt.w` has it inside
the guarded sequence (for example `func_15178268` at `0x151785BC`–`0x151785C8`:
`cfc1 $t3, $31`, `ctc1 $a0, $31`, `nop`, `cvt.w.s`). `trunc.w.s` appears in 512
matched functions. A bare `cvt.w.s` occurs in 17 functions, all of them in the
handwritten block.

## Classified spans

Each note lists the markers found in the span's own instructions. Addresses
are US CPU addresses.

### `func_15018500` (`game_45880`, `0x15018500`, 464 bytes)

- X: the routine returns with `jr $s4` at `0x150186C0`. The return address is
  parked in `$s4` by `or $s4, $ra, $zero` at `0x15018500` and is never saved
  to the stack.
- K: no frame is allocated, yet the routine calls `func_10003C40`
  (`0x15018510`) and then reads `0x44($sp)`, a slot of its caller's frame
  (`0x15018520`).
- R: `$s0`–`$s4` are overwritten and never saved or restored (`0x15018500`,
  `0x15018528`, `0x150185C4`, `0x150185CC`, `0x150185D4`).
- J ×5: absolute `j` to labels inside the routine (`j func_150186B0` at
  `0x150185B0`, `j func_150185D4` at `0x1501863C`; four interior targets).

Verdict: handwritten. Sibling of `func_150183D0`, classified in the earlier
review on the same J pattern.

### `func_150A3A70` (`game_D0F20`, `0x150A3A70`, 1364 bytes)

- R/F: with no stack frame, the entry parks `$s0`–`$s7`, `$fp` and `$gp` in
  `$f0`–`$f9` by `mtc1` (`0x150A3A88`–`0x150A3AD0`) and `$ra` in `$f15`
  (`0x150A3AD8`). The exit at `func_150A3F5C` moves all eleven back by `mfc1`
  (`0x150A3F5C`–`0x150A3FAC`). Odd FPRs hold independent integer words.
- K: `$ra` is rewritten to `D_150A3B88`, a label inside the routine's own loop
  (`lui`/`addiu` at `0x150A3AEC`/`0x150A3AF0`). The `jr $ra` at `0x150A3F54`
  therefore returns into the loop, not to the caller; the span has no `jal`.
- X: `beqz $t0, .L150A4A94` at `0x150A3A78` selects an alternative body in
  the middle of `func_150A44F0`, which parks the same registers itself.
- T ×15: trapping `sub` (`0x150A3D04`, `0x150A3D0C`, `0x150A3D18`, ...).
- J ×5: absolute `j` to the interior global labels `func_150A3B20`
  (`0x150A3B60`, `0x150A3B7C`), `func_150A3F5C` (`0x150A3B74`) and
  `func_150A3CBC` (`0x150A3C7C`, `0x150A3CB4`).
- `$gp` is cleared at `0x150A3AE0` and stored as data at `0x150A3F38`.

Verdict: handwritten. The redirected `$ra`, the FPR register parking and the
branch into another routine's body are each outside o32 compiler output.

### `func_150A3FC4` (`game_D0F20`, `0x150A3FC4`, 1052 bytes)

- C ×2: bare `cvt.w.s` on the incoming `$f12` and `$f14` (`0x150A3FC8`,
  `0x150A3FD4`); the span has no `cfc1`, `ctc1` or `trunc.w.s`.
- D ×4: `ldl`/`ldr` pairs at `0x150A4044`–`0x150A4048` and
  `0x150A4054`–`0x150A4058` test eight bytes at a time for zero.
- R/F: with no stack frame, `$s5`–`$s7` and `$fp` are parked in `$f1`–`$f4`
  by `mtc1` (`0x150A3FE8`–`0x150A4008`, again at `0x150A4064`–`0x150A407C`)
  and restored by `mfc1` at `0x150A43B0`–`0x150A43C8`. `$f11` is used as an
  independent single at `0x150A4388`–`0x150A43A0`.
- X: `beqz $t0, .L150A3FBC` at `0x150A404C` and `0x150A405C` returns through
  the `jr $ra` that ends the preceding span, `func_150A3A70`.
- T ×15: trapping `sub` (`0x150A4164`, `0x150A416C`, `0x150A4178`, ...).
- J ×2: absolute `j` to the interior global labels `func_150A40A8`
  (`0x150A403C`) and `func_150A411C` (`0x150A40E4`).

Verdict: handwritten. Bare `cvt.w.s`, 64-bit loads and FPR register parking
are independent markers.

### `func_150A515C` (`game_D2570`, `0x150A515C`, 540 bytes)

- K: the span releases a 0x40 frame it never allocates. It has no prologue;
  the epilogue at `0x150A532C`–`0x150A536C` reloads `$f20`–`$f30`, `$s0`–`$s7`,
  `$ra` and `$gp` and ends `addiu $sp, $sp, 0x40`. The frame belongs to
  `func_150A50C0`, which exits with `j func_150A5174` (`0x150A5154`) into this
  span's second entry.
- R: `$v0` and `$t7` are read with no definition anywhere in the span
  (`0x150A5178`, `0x150A51B4`); they are set by `func_150A50C0`.
- D ×4: `ld`/`sd` copy eight bytes at a time (`0x150A5164`, `0x150A516C`,
  `0x150A5198`, `0x150A51A4`).
- J ×5: `j func_150A5174` at `0x150A51A0`; three interior targets. Three
  conditional branches go back to the span's own first instruction
  (`0x150A5210`, `0x150A5218`, `0x150A5220`).

Verdict: handwritten continuation of `func_150A50C0`.

### `func_150A5B90` (`game_D3040`, `0x150A5B90`, 692 bytes)

- T ×4: `add` at `0x150A5C20`, `0x150A5D04`, `0x150A5D08`; `addi` at
  `0x150A5DBC`.
- K: two frames. `addiu $sp, $sp, -0x30` saves `$ra`, `$s0`–`$s7`, `$fp`,
  `$gp` and `$ra` again (`0x150A5B94`–`0x150A5BC0`), then
  `addiu $sp, $sp, -0x38` at `0x150A5BC4` saves `$ra` a third time and twelve
  FP registers as single words. Neither frame has an o32 argument area;
  `$ra` sits at `0x0($sp)`.
- F ×37: `$f21`, `$f23`, `$f25`, `$f27`, `$f29`, `$f31` are saved separately
  from their even partners and loaded as independent singles from distinct
  matrix elements (`0x150A5C24`–`0x150A5C54`).
- R: the three `jal func_150A613C` calls (`0x150A5D10`, `0x150A5D28`,
  `0x150A5D40`) pass their argument in `$t4` (set in the delay slot) and take
  results from `$t3`, `$f13`, `$f14`, `$f15` (`0x150A5D18`–`0x150A5D3C`);
  `$t2`, `$t5`, `$t6`, `$t8`, `$t9` and `$a0`–`$a3` stay live across the calls.
- J ×1: `j func_150A5C88` at `0x150A5CB8`.

Verdict: handwritten. `func_150A613C`, the callee, is already classified.

### `func_150A5E44` (`game_D3040`, `0x150A5E44`, 760 bytes)

- T ×4: `add` at `0x150A5F70`, `0x150A5FE8`, `0x150A5FEC`; `addi` at
  `0x150A60B4`.
- K: the same two-frame prologue as `func_150A5B90` (`0x150A5E44`,
  `0x150A5E78`), with `$ra` saved three times.
- F ×37: the same independent odd FP registers.
- R: three `jal func_150A613C` calls (`0x150A5FF8`, `0x150A6014`,
  `0x150A6030`) with the argument in `$t4` and results in `$t3`/`$f13`–`$f15`.
  `$gp` is used as a general base register: it is loaded from a table at
  `0x150A5F5C`–`0x150A5F60` and added to `$t4` in each call's delay slot.
- J ×2: `j func_150A5FA4` at `0x150A5F80`, `j func_150A60C4` at `0x150A5F9C`.

Verdict: handwritten twin of `func_150A5B90`.

### `func_150A6500` (`game_D36C0`, `0x150A6500`, 608 bytes)

The span holds two wrappers (`0x150A6500` and an unlabelled one at
`0x150A6538`) and the worker `func_150A6568` they both call.

- K: the wrapper at `0x150A6538` allocates `0x20` bytes and saves `$ra` at
  `0x20($sp)` (`0x150A6544`), which is the first word of its caller's frame,
  and reloads it from there at `0x150A6558`. IDO saves `$ra` inside the frame
  it allocates.
- R/F: `func_150A6568` has no stack frame and parks `$s0`–`$s7` and `$fp` in
  `$f0`–`$f8` by `mtc1` (`0x150A6580`–`0x150A65C0`), restoring them by `mfc1`
  at `0x150A6710`–`0x150A6750`. Odd FPRs hold independent integer words.
- X: `beqz $t6, .L150A64C0` at `0x150A6578` returns through a `jr $ra` inside
  the preceding span, `func_150A6360`.
- J ×1: absolute `j func_150A66FC` at `0x150A66E8`; `func_150A66FC` is the
  loop-continue point, a global label that nine conditional branches inside
  the loop also target.

Supporting only: the wrapper at `0x150A6500` keeps `$ra` at `0x20($sp)` of a
`0x28` frame and leaves the `jal` delay slot empty although the argument
stores before it could fill it; neither `mtc1` nor `mflo` hazards are handled
the `-mips2` way (a `nop` follows each `mtc1`, two follow the `mflo` at
`0x150A6614`).

Verdict: handwritten. `$ra` saved outside the allocated frame and
callee-saved registers parked in caller-saved FPRs are not o32 compiler
output. The recorded `blocked` reason named the same register parking and the
cross-span branch.

### `func_150A6860` (`game_D3D10`, `0x150A6860`, 1856 bytes)

- D ×16: `dsll32`, `dsll` and `sd` build 64-bit words from three 16-bit
  fields and store them (`0x150A6BD8`–`0x150A6BFC` and three more groups).
- C ×12: twelve consecutive bare `cvt.w.s` at `0x150A6B98`–`0x150A6BC4`.
- F ×85: twelve FP registers `$f0`–`$f11`, odd ones included, each hold one
  matrix element; `$f21` and `$f23` are saved as single words (`0x150A687C`,
  `0x150A6884`) and hold values separate from `$f20`/`$f22` (`0x150A6994`).
- J ×8: `j func_150A6A5C` at `0x150A6A20`, `j func_150A6E3C` at `0x150A6D3C`,
  `j func_150A6F2C` at `0x150A6F04`; three interior targets.

Verdict: handwritten.

### `func_150A751C` (`game_D4450`, `0x150A751C`, 468 bytes)

- X ×6: the body reaches `func_150A76F0` by `j`, not `jal`, after loading a
  continuation address into `$v0` (`lui`/`addiu $v0` of `D_150A75BC` at
  `0x150A75AC`–`0x150A75B0`, `j func_150A76F0` at `0x150A75B4`; five more at
  `0x150A75E8`–`0x150A764C`). `func_150A76F0`, already classified, returns
  with `jr $v0`. The six continuation points are the exported labels
  `D_150A75BC`–`D_150A7654` in the middle of the span.
- T ×6: `sub` at `0x150A75A0`; `add` at `0x150A75DC`, `0x150A7610`,
  `0x150A7640`, `0x150A76A0`, `0x150A76BC`.
- C ×6: bare `cvt.w.s` at `0x150A75C0`, `0x150A75CC`, `0x150A75F4`,
  `0x150A7660`, `0x150A7668`, `0x150A7670`.
- F ×13: `$f1`, `$f3`, `$f5`, `$f7`, `$f9` hold independent singles (first
  `0x150A7590`).
- R: `$f8` is read at each continuation point with no definition in the span;
  it is the helper's result.
- K: the frame is released first (`addiu $sp, $sp, 0x20` at `0x150A76C8`) and
  `$s0`–`$s7` are then reloaded from below `$sp` (`lw $s0, -0x20($sp)` at
  `0x150A76CC` to the `jr $ra` delay slot). The frame has no argument area and
  `$s0` is saved at `0x0($sp)`.

Verdict: handwritten.

### `func_150A7790` (`game_D4C40`, `0x150A7790`, 464 bytes)

- C ×16: every one of the sixteen conversions is a bare `cvt.w.s`
  (`0x150A77A4`, `0x150A77B4`, ... `0x150A793C`). The routine has no `cfc1`
  or `ctc1` and no `trunc.w.s`.

Supporting only: the integer temporaries are `$t0`/`$t1` throughout and the
FP temporaries are `$f2`/`$f4`, with the 65536.0 scale held in `$f18`.

Verdict: handwritten, on the C marker alone. This is the only span in this
review that rests on a single marker class; the corpus count above is the
evidence that the marker separates compiled from handwritten code here.

### `func_150A7DF0` (`game_D52A0`, `0x150A7DF0`, 608 bytes)

- K: `$sp` is moved fourteen times inside the body. After the 0x20 frame is
  allocated (`0x150A7DF0`), `addiu $sp, $sp, -0x8` at `0x150A7E1C` pushes
  `$a0`, and each of the six calls to `func_15047C00`/`func_15047D60` is
  bracketed by its own `addiu $sp, $sp, -0x8` / `addiu $sp, $sp, 0x8`
  (`0x150A7E30`–`0x150A7EA8`); `$a0` is popped at `0x150A7EB0`–`0x150A7EB4`.
- K: the frame has no o32 argument area. `$ra` is saved at `0x0($sp)`, and
  during each call the pushed `$a0` sits at `0x8($sp)`, inside the sixteen
  bytes an o32 callee may use as argument homes.
- K: `$f20`–`$f30` are saved as six single words at `0x4`–`0x18($sp)`
  (`0x150A7DF8`–`0x150A7E0C`), not as doubles at 8-byte-aligned offsets.

Verdict: handwritten (extended marker: K alone, as for `func_150A8050`, which
uses the same single-word FP saves and mid-body `$sp` moves).

### `func_150AA644` (`game_D7980`, `0x150AA644`, 464 bytes)

The span holds three routines.

- `0x150AA644`: X: returns with `jr $t9` (`0x150AA670`); `$ra` is parked in
  `$t9` at `0x150AA664` and kept there across `jal func_150AA470`. R: reads
  `$f6`–`$f11` and `$f12` with no definition (`0x150AA644`–`0x150AA650`).
- `func_150AA678`: X: returns with `jr $t8` (`0x150AA770`); `$ra` is parked
  in `$t8` at `0x150AA680` and kept across six `jal func_150AA644`. R: reads
  `$v1` and `$f0`–`$f2`, `$f6`–`$f11` with no definition (first `0x150AA684`).
- `0x150AA778` (unlabelled, after the `jr $t8`): R: reads `$t8`, `$f3`–`$f11`,
  `$f12`, `$f18` with no definition and narrows `$t8` in branch-likely delay
  slots (`0x150AA7E8`, `0x150AA7F8`, `0x150AA808`); returns with `jr $ra`.
  Nothing in the reference assembly names this address. It is not compiled C,
  so classifying the span hides no C routine.
- F ×43: odd FP registers hold independent singles throughout (first
  `0x150AA644`).

Verdict: handwritten.

### `func_150FB4C0` (`game_128970`, `0x150FB4C0`, 1024 bytes)

This span lies outside the `game_D0F20`–`game_DAFA0` block, so it was read
without the block's context.

- D ×19: `dsll32`, `dsubu` and `sd` build and store 64-bit display-list words
  (`0x150FB5FC`, `0x150FB600`, `0x150FB614`, `0x150FB64C`, ...).
- C ×4: bare `cvt.w.s` at `0x150FB798`, `0x150FB7CC`, `0x150FB7F0`,
  `0x150FB80C`. The same routine uses `trunc.w.s` at `0x150FB720` and
  `0x150FB724`, so the rounding-mode conversions are deliberate.
- T ×1: `add` at `0x150FB59C`.
- F ×76: `$f21`–`$f31` are saved as single words next to their even partners
  (`0x150FB4EC`–`0x150FB518`) and odd registers hold independent singles
  (first `0x150FB524`).
- R: `$gp` is saved and then used as a scratch register holding a colour
  constant (`0x150FB5E0`–`0x150FB61C`).

Verdict: handwritten.

## Cross-span labels

`func_150A3A70`, `func_150A3FC4` and `func_150A6500` each branch to a local
label inside a neighbouring registered span (`.L150A4A94`, `.L150A3FBC`,
`.L150A64C0`). The first pass could not verify them: the GAME verifier
resolved only `func_`, `D_` and `jtbl_` names and answered
`unsupported original assembly external symbol`. `scripts/original_asm.py`
now resolves the disassembler's exact `.L<address>` form for GAME as it
already did for main, and only for addresses inside the GAME text. The
resolution supplies an address and nothing else: the span is still assembled,
linked and compared word for word with the US ROM, so a wrong branch target
fails the proof.

## Left unclassified

| Function | Unit | Bytes | State | Why it was left |
| --- | --- | ---: | --- | --- |
| `func_150A43E0` | `game_D0F20` | 272 | `raw_asm`, deferred | Markers hold (X: `j func_150A3BAC` at `0x150A44E8`, no `jr $ra`; `$ra` rewritten at `0x150A4444`). The item carries a `deferred` record with a preserved candidate, which the command rejects. Its branch to `.L150A43D8` in `func_150A3FC4` is no longer an obstacle. |
| `func_150AE280` | `game_DAFA0` | 220 | `raw_asm`, deferred | Mixed span, unchanged from the earlier review: six instructions of handwritten stack switch (`b .L150AE0AC` into `func_150ADAF0`), then an unlabelled routine at `0x150AE2A0` with an ordinary o32 prologue, filled delay slots and `jr $ra`. Classifying the span would bury a routine that may be compiled C. |

Both need their `deferred` records cleared, which drops a preserved candidate
and is a maintainer decision. `func_150AE280` also needs `0x150AE2A0`
registered as its own function first.

Both are now classified: their placeholder candidates were dropped,
`0x150AE2A0` was registered as `func_150AE2A0` and split from
`func_150AE280`, and both are classified in
[`func_150A43E0` and `func_150AE280`](game_handwritten_branch_out_routines.md).

## Reproduction

```sh
./conker game-asm --profile us
./conker verify-original-asm <id> --check
./conker verify-batch func_15018500 func_150A3A70 func_150A3FC4 func_150A515C func_150A5B90 func_150A5E44 func_150A6500 func_150A6860 func_150A751C func_150A7790 func_150A7DF0 func_150AA644 func_150FB4C0
```

Each classified record cites this document and stores the full-span US ROM
proof written by `verify-original-asm`. The classification gives no C-match
credit and cannot complete a C source unit.
