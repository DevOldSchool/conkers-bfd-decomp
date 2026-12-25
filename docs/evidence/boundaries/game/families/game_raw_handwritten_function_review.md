# US handwritten GAME routines: per-function review

Evidence kind: `structural_analysis`. This review covers every US function that
was `raw_asm` in 26 units from `game_D0F20` to `game_DAFA0` and in
`game_DF260`, the handwritten low-level block described in
[US handwritten alternate-entry families](game_raw_handwritten_entry_families.md),
plus `func_150183D0` in `game_45880`. Each routine was read in the regenerated
reference assembly (`asm/nonmatchings/<unit>/<function>.s`, generated from
`reference/game/us/asm`); no assembly was edited. A routine is classified as
verified original assembly only when its own instructions carry at least one
marker that IDO 5.3 at the GAME flags (`-O2 -g3`, `-mips2`, o32) does not
produce. A routine with no marker stays `raw_asm`, however odd its unit.

## Markers

| Code | Marker | Why the compiler does not produce it |
| --- | --- | --- |
| T | Trapping integer arithmetic (`add`, `addi`, `sub`, `neg`), tagged `/* handwritten instruction */` by the disassembler | IDO emits only `addu`, `addiu`, `subu` and `negu` for C integer arithmetic. |
| D | 64-bit integer instruction (`ld`, `sd`, `ldl`, `dsll`, `dsrl32`, `daddiu`, `dmult`, ...) | Not emitted under `-mips2`. IDO does emit them under `-mips3 -32` (libultra's `ll.c`); no GAME unit is built that way, so D alone shows only that the routine is outside the uniform GAME flags. |
| S | `syscall` | No C construct produces it. |
| X | Exit that is not `jr $ra`: a tail `j` or branch into another registered routine, fall-through into the next entry, or an indirect `jr` through a register that no compiler jump table loaded | IDO ends every function with `jr $ra` and keeps branches inside the function. |
| J | Absolute `j` to a label inside the routine (the disassembler names each target as an interior `func_` entry) | IDO emits PC-relative branches for control flow inside a function. GCC 2.7.2 emits `j` for loops, so J excludes IDO only. |
| R | Register contract outside o32: a `$t`, `$v`, `$at`, `$s` or FP register read with no definition on a path from the entry; a value left in a `$t` register for the next routine; a caller-saved register kept live across a `jal`; a callee-saved register overwritten without a save | o32 passes arguments in `$a0`-`$a3`, `$f12`, `$f14` and the stack, returns in `$v0`/`$v1`/`$f0`, and preserves `$s0`-`$s7`, `$fp`, `$f20`-`$f30`. |
| F | Odd-numbered FP registers used as independent single-precision registers | IDO allocates even FP registers only; the odd ones are the upper halves of doubles. GCC does use odd registers at `-mfp64`, so F excludes IDO only. |
| K | Stack discipline: a store below `$sp` before the frame is allocated, `$sp` moved in the middle of the body, or `$ra` rewritten to redirect a return | IDO allocates the frame once in the prologue and releases it once before `jr $ra`. |
| U | Unfilled delay slot directly after a movable instruction | Supporting only; never used alone. |

T, D, S, X, J and R are the markers the review was asked to accept. F and K
are used alone for four routines only; they follow the recorded precedents
(`func_150A5378`: individual odd FP registers; `func_150A7360`: stack
restoration after incrementing `$sp`) and are marked "extended marker" so they
can be revisited separately. Register findings come from a liveness pass over
each routine's control-flow graph (delay slots modelled; `jal` treated as
clobbering every caller-saved register) and were then read by hand; reads that
are only reachable on an infeasible path were dropped.

## Reviewed functions

"State" is the inventory state after this pass. `raw_asm (cross-span label)`
means the routine qualifies but `verify-original-asm` refused it; see
[Refused by the tool](#refused-by-the-tool).

| Function | Unit | US address | Bytes | Markers found | Verdict | State |
| --- | --- | --- | ---: | --- | --- | --- |
| `func_150183D0` | `game_45880` | `0x150183D0` | 304 | J ×2 (`j func_150184B8` at `0x1501847C`, 2 interior targets); caller half of `func_15018500`'s private contract (`$a3` stored to its home slot at `0x15018404` for the frameless callee; `$s4`-`$s7` saved though never written here); `addiu $reg, $zero, 0x0` zeroing (`0x15018430`), which 60 matched C functions also contain and is not evidence; U at `0x1501840C` | handwritten | `original_asm` |
| `func_150A3A70` | `game_D0F20` | `0x150A3A70` | 1364 | T ×15 (`sub` `0x150A3D04`, `sub` `0x150A3D0C`); X: `beqz` to `.L150A4A94` outside the span at `0x150A3A78`; J ×5 (`j func_150A3B20` at `0x150A3B60`, 3 interior targets); interior entries used from outside: `func_150A3BAC`, `func_150A3F5C`; R: reads `$v1`/`$s0`/`$s1`/`$s2`/`$s3`/`$s4`/`$s5`/`$s6`/`$s7`/`$fp`/`$gp` with no definition (first `0x150A3A88`); overwrites `$s0`/`$s1`/`$s2`/`$s3`/`$s4`/`$s5`/`$s6`/`$s7`/`$fp`/`$gp` without saving; K: `$ra` rewritten at `0x150A3AEC` | handwritten | `raw_asm` (cross-span label) |
| `func_150A3FC4` | `game_D0F20` | `0x150A3FC4` | 1052 | T ×15 (`sub` `0x150A4164`, `sub` `0x150A416C`); D ×4 (`ldl` `0x150A4044`, `ldr` `0x150A4048`); X: `beqz` to `.L150A3FBC` outside the span at `0x150A404C`; `beqz` to `.L150A3FBC` outside the span at `0x150A405C`; J ×2 (`j func_150A40A8` at `0x150A403C`, 2 interior targets); R: reads `$s5`/`$s6`/`$s7`/`$fp` with no definition (first `0x150A3FE8`); overwrites `$s5`/`$s6`/`$s7`/`$fp` without saving; F ×2 (first `0x150A4390`) | handwritten | `raw_asm` (cross-span label) |
| `func_150A43E0` | `game_D0F20` | `0x150A43E0` | 272 | X: `j func_150A3BAC` at `0x150A44E8`; `beqz` to `.L150A43D8` outside the span at `0x150A43E4`; `beq` to `func_150A3F5C` outside the span at `0x150A4460`; no `jr $ra`; R: reads `$s0`/`$s1`/`$s2`/`$s3`/`$s4`/`$s5`/`$s6`/`$s7`/`$fp`/`$gp` with no definition (first `0x150A43EC`); overwrites `$s0`/`$s1`/`$s2`/`$s3`/`$gp` without saving; leaves `$t2`/`$t3`/`$t4` set and unread (`0x150A4450`); K: `$ra` rewritten at `0x150A4444` | handwritten | `raw_asm` (deferred; cross-span label) |
| `func_150A44F0` | `game_D0F20` | `0x150A44F0` | 1556 | T ×3 (`add` `0x150A48E0`, `add` `0x150A48FC`); X: `j func_150A3BAC` at `0x150A4AFC`; `beq` to `func_150A3F5C` outside the span at `0x150A4AF4`; J ×4 (`j func_150A4898` at `0x150A45FC`, 4 interior targets); interior entries used from outside: `func_150A49F4`; R: FPR `$ft0` live across `jal func_150AD780` at `0x150A46D0`; F ×48 (first `0x150A46D8`); K: `$ra` rewritten at `0x150A4AC0` | handwritten | `original_asm` |
| `func_150A4B04` | `game_D0F20` | `0x150A4B04` | 1180 | J ×2 (`j func_150A4F5C` at `0x150A4C04`, 2 interior targets); F ×21 (first `0x150A4BBC`) | handwritten | `original_asm` |
| `func_150A4FA0` | `game_D0F20` | `0x150A4FA0` | 288 | X: `j func_150A3BAC` at `0x150A5078`; R: reads `$s0`/`$s1`/`$s2`/`$s3`/`$s4`/`$s5`/`$s6`/`$s7`/`$fp`/`$gp` with no definition (first `0x150A4FA0`); overwrites `$s0`/`$s1`/`$s2`/`$s3`/`$s4`/`$s5`/`$s6`/`$s7`/`$fp`/`$gp` without saving; leaves `$t2`/`$t3` set and unread (`0x150A4FD8`); K: `$ra` rewritten at `0x150A4FCC` | handwritten | `original_asm` |
| `func_150A50C0` | `game_D2570` | `0x150A50C0` | 156 | X: `j func_150A5174` at `0x150A5154`; no `jr $ra`; R: leaves `$t7`/`$t8`/`$t9` set and unread (`0x150A5128`) | handwritten | `original_asm` |
| `func_150A5AB8` | `game_D2570` | `0x150A5AB8` | 216 | R: reads `$t0`/`$t1`/`$t2`/`$t9`, FPR `$fs0`/`$fs1`/`$fs2`/`$fs3`/`$fs4`/`$ft0`/`$ft1`/`$ft2`/`$fv0`/`$fv1` with no definition (first `0x150A5AB8`); overwrites FPR `$fs5` without saving; leaves `$t3` set and unread (`0x150A5B6C`); F ×20 (first `0x150A5AD0`) | handwritten | `original_asm` |
| `func_150A613C` | `game_D3040` | `0x150A613C` | 212 | R: reads `$t4`/`$s2`, FPR `$fs0`/`$fs1`/`$fs2`/`$fs3`/`$fs4`/`$fs5`/`$ft4`/`$ft5` with no definition (first `0x150A613C`); overwrites `$s2` without saving; F ×27 (first `0x150A6150`) | handwritten | `original_asm` |
| `func_150A6210` | `game_D36C0` | `0x150A6210` | 324 | X: `j func_150A6354` at `0x150A6344`; `j func_150A6354` at `0x150A634C`; no `jr $ra`; R: reads FPR `$fs0` with no definition (first `0x150A6214`); overwrites FPR `$fs0` without saving; leaves `$t1`/`$t2` set and unread (`0x150A6214`); F ×30 (first `0x150A6254`) | handwritten | `original_asm` |
| `func_150A6354` | `game_D36C0` | `0x150A6354` | 12 | R: reads `$t1`/`$t2` with no definition (first `0x150A6354`); overwrites FPR `$fs0` without saving | handwritten | `original_asm` |
| `func_150A6360` | `game_D36C0` | `0x150A6360` | 416 | J ×1 (`j func_150A64B8` at `0x150A64AC`); interior entries used from outside: `func_150A64C8`; F ×26 (first `0x150A6390`); second entry `func_150A64C8` (two outside `jal`s) has an unfilled `jal` delay slot at `0x150A64EC` after a movable `or` | handwritten | `original_asm` |
| `func_150A6760` | `game_D36C0` | `0x150A6760` | 256 | J ×1 (`j func_150A67D0` at `0x150A6804`) | handwritten | `original_asm` |
| `func_150A6FA0` | `game_D4450` | `0x150A6FA0` | 288 | T ×10 (`sub` `0x150A6FEC`, `sub` `0x150A7014`); J ×4 (`j func_150A7068` at `0x150A7020`, 2 interior targets) | handwritten | `original_asm` |
| `func_150A70C0` | `game_D4450` | `0x150A70C0` | 264 | T ×10 (`sub` `0x150A7108`, `sub` `0x150A7128`); J ×3 (`j func_150A717C` at `0x150A7134`); R: reads `$t2` with no definition (first `0x150A7188`); F ×1 (first `0x150A717C`) | handwritten | `original_asm` |
| `func_150A71C8` | `game_D4450` | `0x150A71C8` | 408 | T ×13 (`sub` `0x150A7240`, `sub` `0x150A7260`); J ×3 (`j func_150A72B4` at `0x150A726C`); R: reads `$t2` with no definition (first `0x150A72C8`); F ×1 (first `0x150A72B4`) | handwritten | `original_asm` |
| `func_150A76F0` | `game_D4450` | `0x150A76F0` | 128 | T ×7 (`sub` `0x150A770C`, `add` `0x150A7714`); X: indirect `jr $v0` ×4 with no compiler jump table (first `0x150A7718`); R: reads `$v0`/`$t4`/`$t9`/`$s6`/`$s7` with no definition (first `0x150A76F0`) | handwritten | `original_asm` |
| `func_150A7770` | `game_D4C20` | `0x150A7770` | 32 | T ×2 (`addi` `0x150A7774`, `addi` `0x150A7778`) | handwritten | `original_asm` |
| `func_150A7960` | `game_D4E10` | `0x150A7960` | 160 | R (by contract only; no marker in its own body): `func_150A7A00` sets `$ra` to `func_150A7A14` (`0x150A7A04`–`0x150A7A08`) and enters here by `j` (`0x150A7A0C`), so this routine returns into `func_150A7A14`, which reads `$fv0`/`$fv1`/`$ft0` and `$a0` with no definition (`0x150A7A14`–`0x150A7A2C`); the body keeps those four registers intact and uses `$fa0`/`$fa1` as scratch | handwritten (extended marker) | `original_asm` |
| `func_150A7A00` | `game_D4E10` | `0x150A7A00` | 20 | X: `j func_150A7960` at `0x150A7A0C`; no `jr $ra`; R: leaves `$t9` set and unread (`0x150A7A00`); K: `$ra` rewritten at `0x150A7A04` | handwritten | `original_asm` |
| `func_150A7A14` | `game_D4E10` | `0x150A7A14` | 52 | X: indirect `jr $t9` ×1 with no compiler jump table (first `0x150A7A40`); R: reads `$t9`, FPR `$ft0`/`$fv0`/`$fv1` with no definition (first `0x150A7A1C`) | handwritten | `original_asm` |
| `func_150A7A48` | `game_D4E10` | `0x150A7A48` | 312 | F ×26 (first `0x150A7A98`: sixteen matrix elements held in `$f0`–`$f15`, odd registers included); K: `swc1 $fs0, -0x20($sp)` at `0x150A7A48` stores below `$sp` before `addiu $sp, $sp, -0x20` at `0x150A7A4C`; callee-saved `$f20`–`$f27` saved as eight single words in a 0x20 frame with no o32 argument area | handwritten (extended marker) | `original_asm` |
| `func_150A7B80` | `game_D5030` | `0x150A7B80` | 64 | D ×8 (`sd` `0x150A7B84`, `sd` `0x150A7B88`); `sd $zero` clears a table of 16-bit fields | handwritten | `original_asm` |
| `func_150A7BC0` | `game_D5070` | `0x150A7BC0` | 80 | none. Leaf, o32 arguments only, `jr $ra` with filled delay slot; stores 1.0f at 0x0/0x14/0x28/0x3C and integer zero elsewhere (identity matrix) | not proven handwritten | `raw_asm` |
| `func_150A7C10` | `game_D50C0` | `0x150A7C10` | 160 | D ×8 (`sd` `0x150A7C20`, `sd` `0x150A7C28`); `sd $zero` clears a table of 16-bit fields; arguments `$a1`–`$a3` are overwritten as scratch (`0x150A7C34`) | handwritten | `original_asm` |
| `func_150A7CB0` | `game_D5160` | `0x150A7CB0` | 80 | none. Leaf, o32 arguments only, `jr $ra` with filled delay slot; stores `$a1`–`$a3` raw on the diagonal (scale matrix) | not proven handwritten | `raw_asm` |
| `func_150A7D00` | `game_D51B0` | `0x150A7D00` | 160 | D ×8 (`sd` `0x150A7D10`, `sd` `0x150A7D18`); `sd $zero` clears a table of 16-bit fields; arguments `$a1`–`$a3` are overwritten as scratch (`0x150A7D24`) | handwritten | `original_asm` |
| `func_150A7DA0` | `game_D5250` | `0x150A7DA0` | 80 | none. Leaf, o32 arguments only, `jr $ra` with filled delay slot; identity plus `$a1`–`$a3` raw at 0x30–0x38 (translation matrix) | not proven handwritten | `raw_asm` |
| `func_150A8050` | `game_D5500` | `0x150A8050` | 336 | K: `swc1 $fs2, -0x14($sp)` at `0x150A8050` stores below `$sp` before `addiu $sp, $sp, -0x30` at `0x150A8054`; `$sp` is raised by 0x10 mid-body at `0x150A80E0` and by 0x20 at `0x150A8190`, so `$ra` is saved at `0x10($sp)` (`0x150A806C`) and reloaded from `0x0($sp)` (`0x150A8174`); `$f20`–`$f30` saved as single words only | handwritten (extended marker) | `original_asm` |
| `func_150A81A0` | `game_D5650` | `0x150A81A0` | 48 | D ×2 (`ld` `0x150A81A4`, `sd` `0x150A81A8`); U at `0x150A81B4`; entered by `beqz` from `func_150A81D0` (`0x150A81FC`); file tagged `Handwritten function` by the disassembler | handwritten | `original_asm` |
| `func_150A81D0` | `game_D5650` | `0x150A81D0` | 4876 | T ×4 (`sub` `0x150A8C58`, `sub` `0x150A8CB4`); D ×50 (`ldl` `0x150A8B48`, `ldr` `0x150A8B4C`); X: `j func_150A956C` at `0x150A94D4`; `beqz` to `func_150A81A0` outside the span at `0x150A81FC`; J ×28 (`j func_150A8414` at `0x150A83C4`, 19 interior targets); R: reads FPR `$fs1`/`$fs2` with no definition (first `0x150A83D8`); `$t1`/`$t5` live across `jal func_150A8A18` at `0x150A82F8`; F ×160 (first `0x150A8324`) | handwritten | `original_asm` |
| `func_150A94DC` | `game_D5650` | `0x150A94DC` | 1192 | J ×2 (`j func_150A956C` at `0x150A9530`, 2 interior targets); interior entries used from outside: `func_150A956C`; R: reads `$at`/`$v0`/`$t0`/`$t1`/`$t2`/`$t3`/`$t4`/`$t5`/`$t6`/`$t7`/`$t8`/`$t9`/`$s0`/`$s2`/`$s5`/`$s6`, FPR `$fs0`/`$fs1`/`$ft4`/`$ft5` with no definition (first `0x150A94DC`); F ×58 (first `0x150A953C`); K: `$sp` written 7 times (e.g. `0x150A9744`) | handwritten | `original_asm` |
| `func_150A9984` | `game_D5650` | `0x150A9984` | 392 | F ×16 (first `0x150A9998`; `$fv0f` holds the 65536.0 scale from `0x150A9988`, `$fv1f`/`$ft0f` hold separate vertex components) | handwritten (extended marker) | `original_asm` |
| `func_150A9B0C` | `game_D5650` | `0x150A9B0C` | 308 | X: indirect `jr $t7` ×1 with no compiler jump table (first `0x150A9C34`); interior entries used from outside: `D_150A9C3C`; R: FPR `$ft0` live across `jal func_150AD780` at `0x150A9B28`; F ×28 (first `0x150A9B24`) | handwritten | `original_asm` |
| `func_150AA470` | `game_D7920` | `0x150AA470` | 96 | R: reads FPR `$ft0`/`$fv0`/`$fv1` with no definition (first `0x150AA474`); F ×9 (first `0x150AA474`) | handwritten | `original_asm` |
| `func_150AA4D0` | `game_D7980` | `0x150AA4D0` | 216 | R: reads FPR `$ft0`/`$fv0`/`$fv1` with no definition (first `0x150AA4D4`); F ×17 (first `0x150AA4D4`) | handwritten | `original_asm` |
| `func_150AA5A8` | `game_D7980` | `0x150AA5A8` | 156 | R: reads FPR `$ft0`/`$fv0`/`$fv1` with no definition (first `0x150AA5A8`); F ×13 (first `0x150AA5A8`) | handwritten | `original_asm` |
| `func_150AA9A0` | `game_D7980` | `0x150AA9A0` | 128 | R: reads `$f23`–`$f31` with no definition (`0x150AA9A0`–`0x150AA9BC`) and leaves results in `$f19`–`$f22`, none saved or restored; F: odd `$f3`/`$f5`/`$f7`/`$f9`/`$f19`/`$f21` hold independent singles. The disassembler emits this span as 32 `.word` lines; the words decode to `sub.s`/`mul.s`/`add.s`, four `lui $at`+`swc1` stores and `jr $ra` at `0x150AAA18` | handwritten | `original_asm` |
| `func_150AAD98` | `game_D7980` | `0x150AAD98` | 1112 | X: indirect `jr $t7` ×2 with no compiler jump table (first `0x150AB198`); J ×6 (`j func_150AB1A0` at `0x150AAE30`); R: reads FPR `$fs0`/`$fs1` with no definition (first `0x150AB004`); `$t7` live across `jal func_150AA9A0` at `0x150AAE28`; F ×69 (first `0x150AAE10`); K: `$ra` rewritten at `0x150AB194` | handwritten | `original_asm` |
| `func_150AB1F0` | `game_D86A0` | `0x150AB1F0` | 4596 | T ×7 (`add` `0x150AB314`, `add` `0x150AB6B8`); X: indirect `jr $t0`/`$t1` ×5 with no compiler jump table (first `0x150AB404`); J ×21 (`j func_150AC2D8` at `0x150AB39C`, 18 interior targets); interior entries used from outside: `func_150AB228`, `D_150AB40C`, `D_150AB60C`, `func_150AB6F0` …; R: `$t0`, FPR `$ft0`/`$ft5` live across `jal func_150ABD20` at `0x150ABC90`; F ×223 (first `0x150AB2EC`) | handwritten | `original_asm` |
| `func_150AC3E4` | `game_D86A0` | `0x150AC3E4` | 1484 | X: `j func_150AB228` at `0x150AC478`; `j func_150AB6F0` at `0x150AC9A8`; `bnez` to `func_150AB6F0` outside the span at `0x150AC4E4`; `bc1t` to `func_150AB6F0` outside the span at `0x150AC52C`; J ×8 (`j func_150AC5FC` at `0x150AC5C0`, 4 interior targets); R: overwrites FPR `$fs0`/`$fs1`/`$fs2` without saving; F ×88 (first `0x150AC4B8`) | handwritten | `original_asm` |
| `func_150AC9B0` | `game_D86A0` | `0x150AC9B0` | 16 | X: the whole routine is `j func_150AC2D8` at `0x150AC9B0` (an interior entry of `func_150AB1F0`) | handwritten | `original_asm` |
| `func_150AC9C0` | `game_D9E70` | `0x150AC9C0` | 2468 | T ×1 (`add` `0x150ACEF4`); J ×15 (`j func_150ACB28` at `0x150ACAFC`, 8 interior targets); R: reads `$s5`/`$s7`, FPR `$fs4`/`$fs5` with no definition (first `0x150AD1E0`); `$t1`/`$t3` live across `jal func_150AD364` at `0x150ACCFC`; F ×127 (first `0x150ACA28`) | handwritten | `original_asm` |
| `func_150AD364` | `game_D9E70` | `0x150AD364` | 1036 | J ×3 (`j func_150AD6E8` at `0x150AD650`, 2 interior targets); R: reads `$t2`/`$fp`, FPR `$fs0`/`$fs1`/`$fs2`/`$fs3`/`$fs4`/`$fv0` with no definition (first `0x150AD364`); overwrites `$s0`/`$s5`/`$s7`/`$gp`, FPR `$fs0`/`$fs3`/`$fs4`/`$fs5` without saving; F ×123 (first `0x150AD3A4`) | handwritten | `original_asm` |
| `func_150AD770` | `game_DAC20` | `0x150AD770` | 16 | S: `syscall` at `0x150AD770` (disassembler-tagged); X: no return instruction in the 16-byte span | handwritten | `original_asm` |
| `func_150AD780` | `game_DAC30` | `0x150AD780` | 12 | X: three instructions and no return; falls through into `func_150AD78C` (`0x150AD788` is followed by the next entry) | handwritten | `original_asm` |
| `func_150AD78C` | `game_DAC30` | `0x150AD78C` | 292 | J ×1 (`j func_150AD89C` at `0x150AD7F8`) | handwritten | `original_asm` |
| `func_150AD8B0` | `game_DAD60` | `0x150AD8B0` | 80 | none. Leaf, o32 pointer arguments, even FPRs only, `jr $ra` with filled delay slot (cross product) | not proven handwritten | `raw_asm` |
| `func_150AD900` | `game_DADB0` | `0x150AD900` | 48 | none. Leaf, o32 pointer arguments, result in `$fv0`, even FPRs only (dot product) | not proven handwritten | `raw_asm` |
| `func_150AD930` | `game_DADB0` | `0x150AD930` | 48 | none. Leaf, o32 pointer argument, result in `$fv0`, even FPRs only (vector length); the `nop` at `0x150AD944` between two `mul.s` is not by itself a listed marker | not proven handwritten | `raw_asm` |
| `func_150AD960` | `game_DAE10` | `0x150AD960` | 64 | T ×6 (`sub` `0x150AD960`, `sub` `0x150AD968`); J ×1 (`j func_150AD990` at `0x150AD984`) | handwritten | `original_asm` |
| `func_150AD9A0` | `game_DAE50` | `0x150AD9A0` | 128 | T ×5 (`sub` `0x150AD9A8`, `sub` `0x150AD9B4`) | handwritten | `original_asm` |
| `func_150ADA20` | `game_DAE50` | `0x150ADA20` | 72 | D ×11 (`ld` `0x150ADA24`, `dsll32` `0x150ADA28`). Only marker class is D; the first 15 instructions are identical to those of `func_150ADA68` (`0x150ADA68`–`0x150ADAA0`) | handwritten | `original_asm` |
| `func_150ADA68` | `game_DAE50` | `0x150ADA68` | 100 | D ×11 (`ld` `0x150ADA6C`, `dsll32` `0x150ADA70`); U: `jr $ra`/`nop` at `0x150ADAC4` after a movable `mul.s` | handwritten | `original_asm` |
| `func_150ADACC` | `game_DAE50` | `0x150ADACC` | 36 | D ×2 (`daddiu` `0x150ADACC`, `sd` `0x150ADAD4`); `daddiu` applied directly to the o32 argument register at `0x150ADACC`; U at `0x150ADADC` | handwritten | `original_asm` |
| `func_150ADAF0` | `game_DAFA0` | `0x150ADAF0` | 1936 | T ×11 (`add` `0x150ADE24`, `sub` `0x150ADE30`); D ×4 (`dmult` `0x150AE1C8`, `dsrlv` `0x150AE1D8`); R: `$t2` live across `jal func_150ADA20` at `0x150AE198`; K: `$sp` written 6 times (e.g. `0x150ADFF8`); `$ra` rewritten at `0x150AE158` | handwritten | `original_asm` |
| `func_150AE280` | `game_DAFA0` | `0x150AE280` | 220 | X: `b .L150AE0AC` at `0x150AE290` branches into the body of `func_150ADAF0`; K: delay slot `or $sp, $t2, $zero` at `0x150AE294` loads `$sp` from `D_800D3858`. **The registered span is mixed**: after two `nop`s an unlabelled routine starts at `0x150AE2A0` with an ordinary o32 prologue (`addiu $sp, $sp, -0x28`, `sw $s0, 0x18($sp)`), filled delay slots and `jr $ra`; nothing in the reference assembly refers to `0x150AE2A0` | mixed span; not classified | `raw_asm` |
| `func_150B1DB0` | `game_DF260` | `0x150B1DB0` | 112 | T ×2 (`addi` `0x150B1E08`, `addi` `0x150B1E14`); D ×10 (`ld` `0x150B1DBC`, `ld` `0x150B1DC4`); file tagged `Handwritten function` by the disassembler | handwritten | `original_asm` |

## Corrections of 2026-12-23

The [audit of all `original_asm` routines](../../original_asm_audit.md) counted
every marker over the 5,406 matched C functions and over IDO at 14 option sets.
It leaves the states on this page as they are and corrects these claims:

- **D** (`func_150A7B80`, `func_150A7C10`, `func_150A7D00`, `func_150ADA20`,
  `func_150ADA68`, `func_150ADACC`): "IDO cannot emit these under the unit's
  `-mips2` flags" is true and does not exclude a `-mips3` unit. These six are
  likely, not proven. `func_150A81A0` is proven by the branch into it from
  `func_150A81D0`.
- **J alone** (`func_150A6760`): proof against IDO, not against GCC. Likely,
  not proven. `func_150AD78C` is proven by the fall-through from
  `func_150AD780` and a bare `cvt.w.s`; `func_150183D0` by its contract with
  `func_15018500`.
- **F alone** (`func_150A9984`): the routine is proven by twelve bare
  `cvt.w.s`, not by its odd FP registers.
- **`func_150A7960`**: likely, not proven. It rests on the register contract
  and on failed C attempts.
- **Since 2026-12-24** `func_150A6760`, `func_150ADA20`, `func_150ADA68` and
  `func_150ADACC` are proven, by two markers the maintainer accepted; see
  [the audit](../../original_asm_audit.md#two-markers-added-2026-12-24). The two points
  above that call them likely are superseded.
- **U and `addiu`-from-zero** occur in matched C (1,256 and 60 functions) and
  support nothing. A dead `addiu`-from-zero is the exception, marker ZD.

## Not proven handwritten

These seven routines stayed `raw_asm` after this review, as the tables on this
page record. None of them is `raw_asm` now.

`func_150AE280` was later classified after splitting off `func_150AE2A0`; see
[`func_150A43E0` and `func_150AE280`](game_handwritten_branch_out_routines.md).

On 2026-12-22 the maintainer decided to record `func_150A7BC0`, `func_150A7DA0`,
`func_150AD8B0`, `func_150AD900` and `func_150AD930` provisionally as `original_asm`,
without an accepted marker. Since 2026-12-24 they count as original assembly, likely
rather than proven, by maintainer decision; see
[float matrix and vector leaves](game_float_leaf_function_review.md). The markers
above are unchanged. `func_150A7CB0` is now matched C (`MATCH-PENDING`).

| Function | What was checked | Result |
| --- | --- | --- |
| `func_150A7BC0`, `func_150A7CB0`, `func_150A7DA0` | Every marker above; argument and result registers; delay slots | Leaf matrix initialisers using `$a0`-`$a3` only, one even FP temporary, `jr $ra` with a filled delay slot. Nothing excludes compiled C. |
| `func_150AD8B0`, `func_150AD900`, `func_150AD930` | Every marker above; argument and result registers; delay slots | Leaf vector helpers with o32 pointer arguments, even FP registers and a `$f0` result. Nothing excludes compiled C. |
| `func_150AE280` | Every marker above; the whole registered span | The first six instructions are a handwritten stack switch (X, K), but the span also contains an unlabelled routine at `0x150AE2A0` that looks like ordinary compiled C. Classifying the span would bury that routine; the routine at `0x150AE2A0` must be registered as its own function first. |

## Dropped deferred candidates

`./conker verify-original-asm` accepts only retained, non-deferred raw
assembly. Forty of the routines above carried a `deferred` record with a
preserved `CONKER_DEFERRED_CANDIDATE` block in their source, and the command
first answered:

```text
error: original assembly classification requires retained, non-deferred raw ASM
```

No command clears `deferred` while keeping the `GLOBAL_ASM`. On 2026-12-09 the
maintainer decided to drop the preserved candidates of these routines (the
route commit `81828b79` took for `func_80006240` and `func_80005BE0`). For 39
of them `./conker resume` cleared the record and the source was then returned
to its `GLOBAL_ASM` pragma without the candidate block; no inventory file was
edited by hand. The dropped candidates and their deferral notes remain in the
history at commit `fac69e12`. The routines classified on an extended marker
(`func_150A7960`, `func_150A7A48`, `func_150A8050`, `func_150A9984`) and the
one classified on 64-bit instructions alone (`func_150ADA20`) are part of that
decision.

## Refused by the tool

Three routines qualify but cannot be verified. Each branches to a local label
inside another registered routine, and the GAME verifier resolves only
`func_`, `D_` and `jtbl_` names:

```text
error: func_150A3A70: original assembly verification failed: unsupported original assembly external symbol: .L150A4A94
error: func_150A3FC4: original assembly verification failed: unsupported original assembly external symbol: .L150A3FBC
```

`func_150A43E0` references `.L150A43D8` in the same way, so it was left
deferred with its candidate preserved rather than dropped for a refusal. These
three need the verifier to resolve cross-span `.L` labels in GAME as it
already does for main, or the target labels registered as entries.

The verifier has since been extended that way. `func_150A3A70` and
`func_150A3FC4` are classified in
[US handwritten GAME routines: blocked and refused spans](game_blocked_handwritten_function_review.md);
`func_150A43E0` remains deferred.

## Blocked members of the same units

Six further members were `blocked`, not `raw_asm`, and this pass left them
untouched. The same scan shows handwritten markers in each. They were read by
hand afterwards in
[US handwritten GAME routines: blocked and refused spans](game_blocked_handwritten_function_review.md),
which classifies all six.

| Function | Unit | Bytes | Markers seen (not reviewed by hand) |
| --- | --- | ---: | --- |
| `func_150A515C` | `game_D2570` | 540 | D ×4; J ×5 (`0x150A51A0`); R: callee-saved registers overwritten without a save |
| `func_150A5B90` | `game_D3040` | 692 | T ×4; J ×1 (`0x150A5CB8`); F ×12 |
| `func_150A5E44` | `game_D3040` | 760 | T ×4; J ×2 (`0x150A5F80`); F ×12 |
| `func_150A6500` | `game_D36C0` | 608 | J ×1 (`0x150A66E8`); R: callee-saved registers overwritten without a save |
| `func_150A751C` | `game_D4450` | 468 | T ×6; X: `j func_150A76F0` at `0x150A75B4`; J ×1 (`0x150A7684`); F ×9 |
| `func_150AA644` | `game_D7980` | 464 | X: indirect `jr $t9` at `0x150AA670`; F ×43 |

## Reproduction

```sh
./conker game-asm --profile us
./conker verify-original-asm <id> --check
./conker verify-batch <classified ids>
```

Each classified record cites this document and stores the full-span US ROM
proof written by `verify-original-asm`. The classification gives no C-match
credit and cannot complete a C source unit.
