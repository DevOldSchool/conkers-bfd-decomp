# Audit of the US routines recorded as original assembly

Evidence kind: `structural_analysis`. Audited at `f8d461e6` on 2026-12-23. This
note tests, routine by routine, the claim that each of the 100 US functions
recorded as `original_asm` in `progress/functions.json` was assembly in the
original game. The recorded reasons were treated as claims to test. The audit
changed no state, boundary, hash or checker. With the maintainer's approval of
2026-12-23 the reasons it found too strong were then reworded, in
`progress/functions.json` and in the two notes that repeated them; see
[Recorded reasons that did not hold as written](#recorded-reasons-that-did-not-hold-as-written).

## Result

| Verdict | Routines | Bytes | Meaning |
| --- | ---: | ---: | --- |
| proven | 90 | 52,000 | A marker that no compiler tested produces for any C, or membership of an assembly object, or identity with a known assembly source |
| likely | 9 | 880 | For four, every marker found is impossible for IDO at the game's flags, but another option set or GCC can produce it. The five float helpers have no marker and are likely by maintainer decision of 2026-12-24 |
| not proven | 0 | 0 | The five float helpers (336 bytes) until 2026-12-24 |
| padding | 1 | 64 | `func_151EF000`: sixteen zero words, not a routine. Retired on 2026-12-24: the range is the text of SDK `parameters.o`, placed from the archive ([record](../data-layout/main_text_zero_tail_226b0.md)) |

Bytes are registered spans, padding included. The 336 bytes of the float helpers hold 16
bytes of zero padding, and the progress report counts the other 320.

No routine was matched in C, so no flag is shown to be wrong. The nine routines
below "proven" are listed in [Doubtful routines](#doubtful-routines) with what is
missing and what is proposed.

## Method

`scripts/original_asm_audit.py` decodes the ROM words of every registered span
(not the disassembler's text and not the recorded reason) and looks for the
markers below. It first checks each `original_asm` span against the SHA-256 in
its recorded proof. The same pass runs over three controls:

- **Matched C:** all 5,406 US functions in state `matched`.
- **IDO 5.3 at other options:** 90 completed source units picked at random
  (551 functions), recompiled at 14 option sets: `-O0`, `-O1`, `-O2` at
  `-mips1`; `-O0`, `-O1`, `-g`, `-O2`, `-O2 -g3`, `-O3` at `-mips2`; `-O0`,
  `-O1`, `-O2`, `-O2 -g3`, `-O3` at `-mips3`. All other flags are the project's.
- **GCC 2.7.2** (the `decompals/mips-gcc-2.7.2` build): 130 functions from three
  test files at `-O0` to `-O3`, `-mips1` to `-mips3`, with and without `-mfp64`.
  This sample is small. It shows what GCC can emit, not what it never emits.

A marker counts as proof only if it is absent from all three.

On 2026-12-24 the maintainer accepted two more markers, JA and ZD. They move four routines
from "likely" to "proven": see [Two markers added](#two-markers-added-2026-12-24). The counts of
86, 13 and "100 routines" further down, and the sections on those four routines, are the audit
as first written.

### Markers

"Matched" is the number of the 5,406 matched C functions that show the marker.
"Routines" is the number of the 100 audited spans that show it.

| Code | Marker | Matched | Routines | IDO at other options | GCC sample |
| --- | --- | ---: | ---: | --- | --- |
| P | CP0, TLB, `cache` or `eret` instruction | 0 | 10 | none | none |
| S | `syscall` | 0 | 2 | none | none |
| T | Trapping `add`, `addi`, `sub` | 0 | 27 | none | none |
| C | `cvt.w` with no `ctc1` within eight instructions | 0 | 17 | none | none |
| NR | No `jr $ra` in the span (the zero padding span not counted) | 0 | 19 | none | none |
| XJ | Absolute `j` out of the span | 0 | 14 | none | none |
| XB | Relative branch out of the span | 0 | 10 | none | none |
| XR | `jr` through a register that is neither `$ra` nor a loaded jump-table entry | 0 | 15 | none | none |
| FM | Entry value of a callee-saved GPR moved to an FP register by `mtc1` | 0 | 5 | none | none |
| R | Register read that no path defines (not an argument, `$sp`, `$ra`, or a save to the stack) | 0 | 29 | 1 of 551 at `-mips3` | none |
| RC | Caller-saved register read after a call with no new definition | 0 | 15 | 15 or 16 of 551 at `-mips3` | none |
| W | Callee-saved register written and never stored | 0 | 24 | none | none |
| WG | `$gp` written | 0 | 26 | none | none |
| WK | `$k0` or `$k1` used | 0 | 4 | none | none |
| KA | `$ra` saved below `0x10($sp)` in a routine that makes a call | 0 | 8 | none | none |
| KB | Store below `$sp` | 0 | 3 | none | none |
| J | Absolute `j` to an address inside the span | 0 | 38 | none | **10 of 130** |
| F | Single-precision arithmetic on an odd FP register | 0 | 32 | none | **5 of 14 at `-mfp64`** |
| KM | `$sp` changed other than by one allocation and its releases | 0 | 14 | none | **all 14 at `-O0`** (`move $sp, $fp`) |
| GO | `$t0`-`$t5` used while `$t6`-`$t9` and at least one of `$v0`, `$v1`, `$a0`-`$a3` are never named | 0 | 24 | **2 of 551 at `-O3`** | **21 of 130** |
| D | 64-bit integer instruction | 0 | 21 | **298 to 307 of 551 at `-mips3`** | at `-mips3` |

The first sixteen are treated as proof. Notes on them:

- **R and RC at `-mips3`** are one `dsrl32` in IDO's unsigned-to-float sequence,
  which reads a register the compiler never set. No audited routine has that
  form, and every routine with R or RC has several other proof markers.
- **C** holds at every option set. IDO and GCC at `-mips1` convert through
  `cfc1`/`ctc1`; at `-mips2` and `-mips3` they emit `trunc.w`. C has no
  conversion that uses the current rounding mode.
- **T** holds at every option set and for GCC: both emit only `addu`, `addiu`
  and `subu`.
- **NR, XJ, XB, XR** were checked against the boundaries. Each jump or branch
  out of a span lands on an address inside another registered routine, and no
  span boundary can be moved to bring the target inside without splitting a
  routine that has its own callers.

The last five are **not** proof on their own:

- **J:** IDO never emits it, at any option set. GCC does, for loops, at every
  level. A routine resting on J alone is proven only against IDO.
- **F:** IDO never uses an odd FP register for single arithmetic. (At `-mips1`
  it loads and stores odd registers with `lwc1`/`swc1` as halves of doubles;
  those are not counted.) GCC does at `-mfp64`.
- **KM:** GCC at `-O0` restores `$sp` from `$fp`. No audited routine with KM
  uses `$fp` that way; each moves `$sp` in the middle of its body.
- **GO:** IDO's expression temporaries are `$t6`-`$t9`. Two functions at `-O3`
  show it, and GCC shows it freely.
- **D:** IDO emits these at `-mips3 -32`, as libultra's `ll.c` shows. D proves
  only that the routine was not built at the GAME flags.

Seven further patterns named in the recorded reasons occur in matched C and
were dropped: `addiu rX, $zero, 0` (60 matched functions), a dead register
write (118), `$ra` written by an instruction other than a call or reload (75),
an unfilled delay slot with a movable instruction before it (1,256), a
callee-saved register saved but never used (30), a callee-saved register stored
above the frame (20), and `$t6`-`$t9` live across blocks (2,101).

### The object rule

All 706 completed C units start on a 16-byte boundary, and all 270 objects
compiled for the control have a `.text` aligned to 16 or 32 bytes whose size is
a multiple of 16. So a C object starts and ends on a 16-byte boundary; the
rule needs the first of these, that no C object starts off a boundary. A
routine that starts **off** such a boundary directly after another routine is
therefore in the same object as that routine. IDO has no inline assembly, so an
object holding one routine with a proof marker is an assembly file, and every
routine chained to it this way is assembly too.

`--groups` lists the chains. No chain mixes matched C with `original_asm`. The
rule settles seven routines that have no proof marker of their own:
`func_80005BE0`, `func_8000692C`, `func_8000709C`, `func_800079D8`,
`func_80007A24`, and (with a marker of their own as well) `func_80006240` and
`func_150AD78C`.

`func_150AD78C` does not depend on the rule. `func_150AD780` is three
instructions with no return that fall through into it, and matched C calls both
entries. No compiler emits two entry points joined by fall-through.

### Known assembly sources

- **libultra:** `func_800079D8` and `func_80007A24` are, instruction for
  instruction, `__osEnqueueThread` and `__osPopThread` of
  `lib/ultralib/src/os/exceptasm.s` (`blt`/`bge` expanded to `slt` and a
  branch, delay slots left as `nop`, `ta2`/`ta3` as `$t6`/`$t7`).
- **Other Rare games:** the public decompilations of Perfect Dark
  (`n64decomp/perfect_dark`: `src/lib/vm.s`, `rzip.s`, `rng.s`) and GoldenEye
  (`n64decomp/007`: `src/random.s`, `src/game/math_sincos.s`) keep the same
  routines as assembly. Their files were assembled and compared word by word
  with address fields masked (`lui` immediates, `j`/`jal` targets, offsets of
  memory operands not based on `$sp`). Matches of 77% or more are in the table.
  This is corroboration: those projects also judged the code to be assembly,
  and the same register-for-register code in three games is not the output of
  one game's compiler flags. It is not an original source.
- **libultra `mgu`:** `guMtxIdentF`, `guTranslateF`, `guScale` and `guMtxF2L`
  are hand-written in the 1999 SDK but use different instructions from the
  routines here. They show only that such helpers were written by hand.

## Verdicts

Markers are given as code × count, with the first address for the first three.
"Same object as" refers to [the object rule](#the-object-rule). Word matches
with other games are after masking address fields.

| Function | Bytes | Verdict | Evidence |
| --- | ---: | --- | --- |
| `func_80005AB0` | 84 | proven | P×6 (`0x80005AB8`), NR×1 (`0x80005AB0`), XR×1 (`0x80005AFC`); also GO×1; 20 of 20 words match Perfect Dark `vm_boot` |
| `func_80005B04` | 220 | proven | P×2 (`0x80005B10`); also J×1 |
| `func_80005BE0` | 76 | proven | GO×1 (`0x80005BE0`); same object as `80005C2C`, `800061F8`; 15 of 18 words match Perfect Dark `vm_init_vacant` |
| `func_80005C2C` | 1484 | proven | P×32 (`0x80005C3C`), XJ×1 (`0x800061F0`), WG×2 (`0x80006000`), KA×1; also J×3, KM×7; same object as `80005BE0`, `800061F8` |
| `func_800061F8` | 72 | proven | P×7 (`0x800061F8`), T×1 (`0x80006224`); also GO×1; same object as `80005BE0`, `80005C2C`; 14 of 14 words match Perfect Dark `vm_unmap_range` |
| `func_80006240` | 28 | proven | KA×1 (`0x80006244`); same object as `8000625C`, `8000632C` |
| `func_8000625C` | 208 | proven | RC×1 (`0x800062EC`), WG×1 (`0x80006314`); also J×1, GO×1; same object as `80006240`, `8000632C` |
| `func_8000632C` | 84 | proven | W×3 (`0x80006338`), WG×1 (`0x80006334`); also GO×1; same object as `80006240`, `8000625C`; 19 of 20 words match Perfect Dark `rzip_inflate_body` |
| `func_80006380` | 164 | proven | R×2 (`0x80006384`), W×3 (`0x80006394`), WG×2 (`0x8000639C`); also J×3, GO×1; same object as `80006424`, `80006828`, `8000692C`, `8000696C`; 40 of 40 words match Perfect Dark `rzip_inflate_block` |
| `func_80006424` | 1028 | proven | R×6 (`0x80006430`), W×25 (`0x80006440`), WG×12 (`0x80006448`); also J×4; same object as `80006380`, `80006828`, `8000692C`, `8000696C`; 248 of 256 words match Perfect Dark `rzip_inflate_dynamic` |
| `func_80006828` | 260 | proven | R×7 (`0x80006828`), W×10 (`0x8000683C`), WG×7 (`0x80006838`); same object as `80006380`, `80006424`, `8000692C`, `8000696C`; 65 of 65 words match Perfect Dark `rzip_inflate_stored` |
| `func_8000692C` | 64 | proven | same object as `80006380`, `80006424`, `80006828`, `8000696C`; 16 of 16 words match Perfect Dark `rzip_inflate_fixed` |
| `func_8000696C` | 1172 | proven | FM×10 (`0x80006970`), R×15 (`0x80006970`), W×86 (`0x80006998`), WG×4; also J×6, D×8; same object as `80006380`, `80006424`, `80006828`, `8000692C`; 290 of 293 words match Perfect Dark `rzip_build_hufts` |
| `func_80006E00` | 668 | proven | R×5 (`0x80006E00`), W×41 (`0x80006E08`), WG×12 (`0x80006E50`); also J×2; same object as `8000709C`; 162 of 167 words match Perfect Dark `rzip_inflate_codes` |
| `func_8000709C` | 308 | proven | same object as `80006E00`; 75 of 75 words match Perfect Dark `rzip_init` |
| `func_800071D0` | 1452 | proven | P×9 (`0x800071EC`), T×1 (`0x80007454`), NR×1 (`0x800071D0`), XJ×4, XB×2, XR×1, WK×105; also D×42; same object as `8000777C`, `800079D8`, `80007A24`, `80007A38`, `80007C74` |
| `func_8000777C` | 604 | proven | P×2 (`0x80007794`), NR×1 (`0x8000777C`), XJ×2 (`0x800077B0`), XB×1, XR×1, WK×29; also D×12, GO×1; same object as `800071D0`, `800079D8`, `80007A24`, `80007A38`, `80007C74` |
| `func_800079D8` | 76 | proven | same object as `800071D0`, `8000777C`, `80007A24`, `80007A38`, `80007C74`; word-for-word `__osEnqueueThread` of `lib/ultralib/src/os/exceptasm.s` |
| `func_80007A24` | 20 | proven | same object as `800071D0`, `8000777C`, `800079D8`, `80007A38`, `80007C74`; word-for-word `__osPopThread` of `lib/ultralib/src/os/exceptasm.s` |
| `func_80007A38` | 572 | proven | P×3 (`0x80007A88`), T×1 (`0x80007C2C`), XR×1 (`0x80007C64`), RC×1, W×33, WG×1, WK×91; also KM×1, D×31; same object as `800071D0`, `8000777C`, `800079D8`, `80007A24`, `80007C74` |
| `func_80007C74` | 300 | proven | T×7 (`0x80007C74`), XR×2 (`0x80007CBC`), RC×2 (`0x80007CA8`); same object as `800071D0`, `8000777C`, `800079D8`, `80007A24`, `80007A38` |
| `func_80007DA0` | 12 | proven | S×1 (`0x80007DA0`) |
| `func_80007DAC` | 884 | proven | P×1 (`0x800080CC`), T×10 (`0x80007E44`), R×7 (`0x80007E38`), W×10, WK×7; also J×1, KM×3, D×1 |
| `func_80008120` | 96 | proven | P×8 (`0x80008120`); also GO×1 |
| `func_16003650` | 160 | proven | P×6 (`0x16003674`), T×5 (`0x160036C4`); also GO×1 |
| `func_150183D0` | 304 | proven | J×2 (`0x1501847C`); caller half of `func_15018500`'s private contract: stores `$a3` to its home slot at `0x15018404`, which only the callee reads (`0x44($sp)` with no frame), and saves `$s4`-`$s7` it never writes while the callee overwrites `$s0`-`$s4` |
| `func_15018500` | 464 | proven | NR×1 (`0x15018500`), XR×1 (`0x150186C0`), W×15 (`0x15018500`); also J×5 |
| `func_150A3A70` | 1364 | proven | T×15 (`0x150A3D04`), XB×1 (`0x150A3A78`), FM×10 (`0x150A3A88`), R×11, W×69, WG×2; also J×5 |
| `func_150A3FC4` | 1052 | proven | T×15 (`0x150A4164`), C×2 (`0x150A3FC8`), XB×2 (`0x150A404C`), FM×8, R×8, W×29; also J×2, F×2, D×4 |
| `func_150A43E0` | 272 | proven | NR×1 (`0x150A43E0`), XJ×1 (`0x150A44E8`), XB×2 (`0x150A43E4`), FM×10, R×10, W×10, WG×1 |
| `func_150A44F0` | 1556 | proven | T×3 (`0x150A48E0`), C×3 (`0x150A4840`), XJ×1 (`0x150A4AFC`), XB×1, RC×17, WG×4; also J×4, F×48 |
| `func_150A4B04` | 1180 | proven | C×3 (`0x150A4D54`), WG×1 (`0x150A4F18`); also J×2, F×21 |
| `func_150A4FA0` | 288 | proven | XJ×1 (`0x150A5078`), FM×10 (`0x150A4FA0`), R×10 (`0x150A4FA0`), W×10, WG×3 |
| `func_150A50C0` | 156 | proven | NR×1 (`0x150A50C0`), XJ×1 (`0x150A5154`), WG×1 (`0x150A512C`) |
| `func_150A515C` | 540 | proven | R×17 (`0x150A5178`), W×19 (`0x150A51B4`), WG×1 (`0x150A5368`); also J×5, KM×1, D×4 |
| `func_150A5378` | 912 | proven | NR×1 (`0x150A5378`), XJ×1 (`0x150A5700`), RC×43 (`0x150A54C8`), WG×1; also J×4, F×1, D×15 |
| `func_150A5708` | 944 | proven | R×8 (`0x150A571C`), W×22 (`0x150A5844`), WG×1 (`0x150A5A74`); also J×13, KM×1, D×31 |
| `func_150A5AB8` | 216 | proven | R×20 (`0x150A5AB8`), W×2 (`0x150A5ABC`); also F×20 |
| `func_150A5B90` | 692 | proven | T×4 (`0x150A5C20`), RC×32 (`0x150A5D1C`), WG×1 (`0x150A5E30`), KA×2; also J×1, F×12, KM×4 |
| `func_150A5E44` | 760 | proven | T×4 (`0x150A5F70`), RC×32 (`0x150A6004`), WG×3 (`0x150A5F5C`), KA×2; also J×2, F×12, KM×4 |
| `func_150A613C` | 212 | proven | R×20 (`0x150A613C`), W×1 (`0x150A620C`); also F×27, GO×1 |
| `func_150A6210` | 324 | proven | C×1 (`0x150A6340`), NR×1 (`0x150A6210`), XJ×2 (`0x150A6344`), R×2, W×2; also F×30, GO×1 |
| `func_150A6354` | 12 | proven | R×2 (`0x150A6354`), W×2 (`0x150A6354`); also GO×1 |
| `func_150A6360` | 416 | proven | C×1 (`0x150A6494`); also J×1, F×26, GO×1 |
| `func_150A6500` | 608 | proven | XB×1 (`0x150A6578`), W×18 (`0x150A65C8`); also J×1, KM×4 |
| `func_150A6760` | 256 | proven | JA×1 (`slt $at` with `j` at `0x150A6804`); also J×1 |
| `func_150A6860` | 1856 | proven | C×12 (`0x150A6B98`); also J×8, F×70, D×16 |
| `func_150A6FA0` | 288 | proven | T×10 (`0x150A6FEC`), C×1 (`0x150A706C`); also J×4 |
| `func_150A70C0` | 264 | proven | T×10 (`0x150A7108`), C×1 (`0x150A7180`), KB×1 (`0x150A70C0`); also J×3, F×1 |
| `func_150A71C8` | 408 | proven | T×13 (`0x150A7240`), C×2 (`0x150A72B8`); also J×3, F×1 |
| `func_150A7360` | 444 | proven | T×13 (`0x150A73E0`), C×2 (`0x150A7460`); also J×4 |
| `func_150A751C` | 468 | proven | T×6 (`0x150A75A0`), C×6 (`0x150A75C0`), XJ×6 (`0x150A75B4`); also J×1, F×9 |
| `func_150A76F0` | 128 | proven | T×7 (`0x150A770C`), NR×1 (`0x150A76F0`), XR×4 (`0x150A7718`), R×11 |
| `func_150A7770` | 32 | proven | T×2 (`0x150A7774`) |
| `func_150A7790` | 464 | proven | C×16 (`0x150A77A4`); also GO×1 |
| `func_150A7960` | 160 | likely | GO×1 (`0x150A7960`); no marker of its own beyond GO; `func_150A7A14` reads the `$f0`/`$f2`/`$f4`/`$a0` this body leaves intact |
| `func_150A7A00` | 20 | proven | NR×1 (`0x150A7A00`), XJ×1 (`0x150A7A0C`) |
| `func_150A7A14` | 52 | proven | NR×1 (`0x150A7A14`), XR×1 (`0x150A7A40`), R×4 (`0x150A7A1C`) |
| `func_150A7A48` | 312 | proven | KB×1 (`0x150A7A48`); also F×26, GO×1 |
| `func_150A7B80` | 64 | likely | D×8 (`0x150A7B84`), GO×1 (`0x150A7B80`); D needs only `-mips3`; GO is 2 of 551 at `-O3` |
| `func_150A7BC0` | 80 | likely | no marker; maintainer decision of 2026-12-24 |
| `func_150A7C10` | 160 | likely | D×8 (`0x150A7C20`), GO×1 (`0x150A7C10`); D needs only `-mips3`; GO is 2 of 551 at `-O3` |
| `func_150A7D00` | 160 | likely | D×8 (`0x150A7D10`), GO×1 (`0x150A7D00`); D needs only `-mips3`; GO is 2 of 551 at `-O3` |
| `func_150A7DA0` | 80 | likely | no marker; maintainer decision of 2026-12-24 |
| `func_150A7DF0` | 608 | proven | KA×1 (`0x150A7DF4`); also KM×16, GO×1 |
| `func_150A8050` | 336 | proven | KB×1 (`0x150A8050`); also KM×3 |
| `func_150A81A0` | 48 | proven | D×2 (`0x150A81A4`); entered by `beqz` from `func_150A81D0` at `0x150A81FC`, so both are one assembly unit |
| `func_150A81D0` | 4876 | proven | T×4 (`0x150A8C58`), C×1 (`0x150A8AE4`), XJ×1 (`0x150A94D4`), XB×1, R×12, RC×38, KA×2; also J×28, F×160, KM×2, D×50 |
| `func_150A94DC` | 1192 | proven | XR×1 (`0x150A997C`), WG×1 (`0x150A9964`), KA×2 (`0x150A9770`); also J×2, F×58, KM×7 |
| `func_150A9984` | 392 | proven | C×12 (`0x150A99A8`); also F×16 |
| `func_150A9B0C` | 308 | proven | NR×1 (`0x150A9B0C`), XR×1 (`0x150A9C34`), RC×20 (`0x150A9B38`); also F×28 |
| `func_150AA470` | 96 | proven | R×12 (`0x150AA474`); also F×9 |
| `func_150AA4D0` | 216 | proven | R×18 (`0x150AA4D4`); also F×17 |
| `func_150AA5A8` | 156 | proven | R×11 (`0x150AA5A8`); also F×13 |
| `func_150AA644` | 464 | proven | XR×2 (`0x150AA670`), R×9 (`0x150AA644`), RC×1 (`0x150AA670`); also F×43 |
| `func_150AA814` | 396 | proven | T×1 (`0x150AA994`), NR×1 (`0x150AA814`), XR×2 (`0x150AA97C`), R×54, RC×6, W×1; also F×44 |
| `func_150AA9A0` | 128 | proven | R×15 (`0x150AA9A0`); also F×18 |
| `func_150AAA20` | 888 | proven | NR×1 (`0x150AAA20`), XR×2 (`0x150AAD7C`), R×49 (`0x150AAA28`), RC×28, W×9; also J×6, F×69 |
| `func_150AAD98` | 1112 | proven | NR×1 (`0x150AAD98`), XR×2 (`0x150AB198`), R×4 (`0x150AB004`), RC×28; also J×6, F×69 |
| `func_150AB1F0` | 4596 | proven | T×7 (`0x150AB314`), C×4 (`0x150AB2E8`), XR×5 (`0x150AB404`), RC×6, WG×3; also J×21, F×223 |
| `func_150AC3E4` | 1484 | proven | XJ×2 (`0x150AC478`), XB×9 (`0x150AC4E4`), W×2 (`0x150AC4B0`); also J×8, F×88, GO×1 |
| `func_150AC9B0` | 16 | proven | NR×1 (`0x150AC9B0`), XJ×1 (`0x150AC9B0`) |
| `func_150AC9C0` | 2468 | proven | T×1 (`0x150ACEF4`), R×8 (`0x150AD1E0`), WG×2 (`0x150AD244`); also J×15, F×127 |
| `func_150AD364` | 1036 | proven | R×28 (`0x150AD364`), W×38 (`0x150AD438`), WG×3 (`0x150AD370`); also J×3, F×123 |
| `func_150AD770` | 16 | proven | S×1 (`0x150AD770`), NR×1 (`0x150AD770`) |
| `func_150AD780` | 12 | proven | NR×1 (`0x150AD780`); same object as `150AD78C`; 3 of 3 words match GoldenEye `cosf` |
| `func_150AD78C` | 292 | proven | C×1 (`0x150AD818`); also J×1, GO×1; same object as `150AD780`; 63 of 69 words match GoldenEye `sinf` |
| `func_150AD8B0` | 80 | likely | no marker; maintainer decision of 2026-12-24 |
| `func_150AD900` | 48 | likely | no marker; maintainer decision of 2026-12-24 |
| `func_150AD930` | 48 | likely | no marker; maintainer decision of 2026-12-24 |
| `func_150AD960` | 64 | proven | T×6 (`0x150AD960`); also J×1, GO×1 |
| `func_150AD9A0` | 128 | proven | T×5 (`0x150AD9A8`) |
| `func_150ADA20` | 72 | proven | same object as `150ADA68`, `150ADACC`, which has ZD; also D×11 (`0x150ADA24`); 14 of 18 words match Perfect Dark `random`; D needs only `-mips3`; `func_150ADAF0` keeps `$t2` live across its call (`0x150AE198`-`0x150AE1A0`) |
| `func_150ADA68` | 100 | proven | same object as `150ADA20`, `150ADACC`, which has ZD; also D×11 (`0x150ADA6C`); first 16 words match `func_150ADA20` |
| `func_150ADACC` | 36 | proven | ZD×1 (`0x150ADAD8`, dead `addiu $a0, $zero, 0`); same object as `150ADA20`, `150ADA68`; also D×2 (`0x150ADACC`); 4 of 5 words match Perfect Dark `rng_set_seed` |
| `func_150ADAF0` | 1936 | proven | T×11 (`0x150ADE24`), RC×1 (`0x150AE1A0`), WG×1 (`0x150AE0D0`), KA×1; also KM×6, D×4 |
| `func_150AE280` | 32 | proven | NR×1 (`0x150AE280`), XB×1 (`0x150AE290`); also KM×1, GO×1 |
| `func_150B1DB0` | 112 | proven | T×2 (`0x150B1E08`); also D×10 |
| `func_150FB4C0` | 1024 | proven | T×1 (`0x150FB59C`), C×4 (`0x150FB798`), WG×5 (`0x150FB5E0`); also F×43, D×19 |
| `func_151EF000` | 64 | padding | sixteen zero words; not a routine; retired 2026-12-24, SDK `parameters.o` |

## Can a span be split to leave less assembly?

No. Splitting helps only where an ordinary C function sits inside a span. None
does.

`--pieces` cuts every span after each unconditional exit (`jr`, `eret`, a `j`
or `b` out of the span) that no branch inside the span crosses, and runs the
markers over each piece as if it were a routine of its own. Fourteen spans
have more than one piece, 40 pieces in all. The other 86 spans are one piece
each, so the [verdict table](#verdicts) already covers them. "Calls" counts
`jal` sites anywhere in the code.

| Span | Piece | Bytes | Calls | Verdict | Evidence |
| --- | --- | ---: | ---: | --- | --- |
| `func_150A3A70` | `0x150A3A70` | 1356 | 6 | assembly | T×15, XB×1, FM×10, R×11, W×69, WG×2 |
| `func_150A3A70` | `0x150A3FBC` | 8 | 0 | assembly | shared `jr $ra` that `func_150A3FC4` branches back to (`0x150A404C`); off boundary |
| `func_150A3FC4` | `0x150A3FC4` | 1044 | 9 | assembly | T×15, C×2, XB×2, FM×8, R×8, W×29 |
| `func_150A3FC4` | `0x150A43D8` | 8 | 0 | assembly | shared `jr $ra` that `func_150A43E0` branches back to (`0x150A43E4`); off boundary |
| `func_150A44F0` | `0x150A44F0` | 1284 | 12 | assembly | T×3, C×3, RC×17, WG×4 |
| `func_150A44F0` | `0x150A49F4` | 160 | 1 | assembly | off boundary, so in the object of `func_150A44F0`; C differs in 35 of 40 words at best |
| `func_150A44F0` | `0x150A4A94` | 112 | 0 | assembly | NR×1, XJ×1, XB×1, FM×10, R×10, W×1 |
| `func_150A6360` | `0x150A6360` | 352 | 7 | assembly | C×1 |
| `func_150A6360` | `0x150A64C0` | 8 | 0 | assembly | shared `jr $ra` that `func_150A6568` branches back to (`0x150A6578`) |
| `func_150A6360` | `0x150A64C8` | 56 | 2 | assembly | off boundary, so in the object of `func_150A6360`; `$ra` at `0x20($sp)` of a 0x28 frame where IDO uses `0x24`; C differs in 7 of 14 words at best |
| `func_150A6500` | `0x150A6500` | 56 | 1 | assembly | same object as `0x150A6538` and `func_150A6568`, which start off boundary; C differs in 8 of 14 words at best |
| `func_150A6500` | `0x150A6538` | 48 | 0 | assembly | off boundary; saves `$ra` at `0x20($sp)` of a 0x20 frame, outside the frame; C differs in 8 of 12 |
| `func_150A6500` | `0x150A6568` | 504 | 4 | assembly | XB×1, FM×9, R×9, W×18 |
| `func_150AA644` | `0x150AA644` | 52 | 6 | assembly | NR×1, XR×1, R×9, RC×1 |
| `func_150AA644` | `0x150AA678` | 256 | 6 | assembly | NR×1, XR×1, R×6 |
| `func_150AA644` | `0x150AA778` | 156 | 3 | assembly | R×16 |
| `func_150AA814` | `0x150AA814` | 376 | 8 | assembly | NR×1, XR×2, R×54, RC×6 |
| `func_150AA814` | `0x150AA98C` | 16 | 0 | assembly | T×1, NR×1, R×3, W×1 |
| `func_150AB1F0` | `0x150AB1F0` | 4436 | 1 | assembly | T×7, C×4, XR×5, RC×6, WG×3 |
| `func_150AB1F0` | `0x150AC344` | 160 | 2 | assembly | R×9, W×9 |
| `func_150AC3E4` | `0x150AC3E4` | 156 | 1 | assembly | XJ×1 |
| `func_150AC3E4` | `0x150AC480` | 1328 | 0 | assembly | NR×1, XJ×1, XB×9, R×15, W×2 |
| `func_150ADAF0` | `0x150ADAF0` | 160 | 5 | assembly | NR×1 |
| `func_150ADAF0` | `0x150ADB90` | 1384 | 0 | assembly | T×9, W×25, WG×1 |
| `func_150ADAF0` | `0x150AE0F8` | 156 | 0 | assembly | W×1 |
| `func_150ADAF0` | `0x150AE194` | 28 | 0 | assembly | RC×1, W×1 |
| `func_150ADAF0` | `0x150AE1B0` | 16 | 0 | likely assembly | table handler between two marked handlers; address built with `lui`/`addiu` in `$t2` for one load; C differs in 3 of 4 words at every option set; starts on a boundary, so the object rule is silent |
| `func_150ADAF0` | `0x150AE1C0` | 28 | 0 | assembly | `dmult`, `dsrlv`; same object as `0x150AE1DC` to `0x150AE234`, which start off boundary and hold trapping `add` |
| `func_150ADAF0` | `0x150AE1DC` | 24 | 0 | assembly | `dsll`, `ddiv`; off boundary |
| `func_150ADAF0` | `0x150AE1F4` | 64 | 0 | assembly | T×1 |
| `func_150ADAF0` | `0x150AE234` | 76 | 0 | assembly | T×1 |
| `func_800071D0` | `0x800071D0` | 16 | 0 | assembly | NR×1, XR×1, WK×3 |
| `func_800071D0` | `0x800071E0` | 1436 | 0 | assembly | P×9, T×1, NR×1, XJ×4, XB×2, R×82, WK×102 |
| `func_8000777C` | `0x8000777C` | 312 | 0 | assembly | P×1, NR×1, XJ×1, XB×1, XR×1, W×1, WK×8 |
| `func_8000777C` | `0x800078B4` | 292 | 0 | assembly | P×1, NR×1, XJ×1, R×34, WK×21 |
| `func_80007A38` | `0x80007A38` | 448 | 0 | assembly | P×3, NR×1, W×33, WG×1, WK×91 |
| `func_80007A38` | `0x80007BF8` | 124 | 0 | assembly | T×1, XR×1, RC×1 |
| `func_80007C74` | `0x80007C74` | 80 | 9 | assembly | T×4, NR×1, XR×1, RC×2 |
| `func_80007C74` | `0x80007CC4` | 100 | 6 | assembly | T×3, NR×1, XR×1 |
| `func_80007C74` | `0x80007D28` | 120 | 2 | assembly | R×5 |

Ten pieces have no proof marker of their own. Each was checked on its own:

- **`0x150A49F4`** (160 bytes, one argument in `$a0`, called once from matched
  C) was the best lead. It starts at an address that is not a multiple of 16,
  directly after the body of `func_150A44F0`, so by
  [the object rule](#the-object-rule) it is in that assembly object. Four C
  forms were compiled with IDO at 15 option sets and GCC at 6. The best
  differs in 35 of 40 words: IDO folds each address into the access
  (`lui`, then `lw` with the low half) and uses `$t6`-`$t9`, where the ROM
  builds every address with `lui`/`addiu` and reuses `$t1`-`$t3` in place.
- **`0x150A64C8`, `0x150A6500`, `0x150A6538`** (the wrappers round
  `func_150A6568`): all three pass their fifth to eighth arguments on the
  stack as C would, but none keeps `$ra` where a compiler does, and two start
  off boundary inside assembly objects. `0x150A6500` alone cannot be C: it
  starts on a boundary, but `0x150A6538` and `func_150A6568` follow it off
  boundary, so all three are one object, and `func_150A6568` parks `$s0`-`$s7`
  in FP registers. Compiled C differs in 7 or 8 words of 12 to 14.
- **`0x150AE1B0`** (16 bytes) is the only one the object rule does not reach.
  It is one of the handlers that `func_150ADAF0` calls through a table with
  `jalr $v1`. No C form gives its words. It is counted as likely assembly;
  splitting it out would add a 16-byte span, not a C function.
- **`0x150AE1C0`, `0x150AE1DC`** have 64-bit instructions and share an object
  with handlers that use trapping `add`.
- **`0x150A3FBC`, `0x150A43D8`, `0x150A64C0`** are each a bare `jr $ra`, `nop`
  that the following routine branches back to. As bytes they equal an empty C
  function. They are shared return points of assembly routines, off boundary,
  and registering them as C would be a false match.

Interior entries that are called but are not cut out as pieces
(`0x150A5828`, `0x150A8918`, `0x150A8A18`, `0x150ABD20`, `0x150AC1C4`,
`0x800077B8`) are called only from assembly routines and sit inside bodies
that branches cross.

### Boundaries I would change

None of these reduces assembly. They only make the inventory describe the
routines that exist. Nothing was applied.

| Span today | Proposed starts | Why |
| --- | --- | --- |
| `func_150AA644` (464) | `0x150AA644`, `0x150AA678`, `0x150AA778` | Three routines with three return registers (`$t9`, `$t8`, `$ra`); 6, 6 and 3 call sites |
| `func_150A6500` (608) | `0x150A6500`, `0x150A6538`, `0x150A6568` | Two wrappers and the worker; the worker has 4 call sites |
| `func_150A6360` (416) | `0x150A6360`, `0x150A64C8` | `0x150A64C8` is a wrapper called from matched C |
| `func_150A44F0` (1556) | `0x150A44F0`, `0x150A49F4`, `0x150A4A94` | `0x150A49F4` is called from matched C; `0x150A4A94` is the body `func_150A3A70` branches into |
| `func_80007C74` (300) | `0x80007C74`, `0x80007CC4`, `0x80007D28` | Three helpers with 9, 6 and 2 call sites |
| `func_8000777C` (604) | `0x8000777C`, `0x800078B4` | Fatal path, then the scheduler entry libultra calls |
| `func_80007A38` (572) | `0x80007A38`, `0x80007BF8` | Dispatcher, then the thread-return trampoline |

`func_150ADAF0`'s handlers and the three shared return points are better left
inside their spans: they are reached only by branches and table jumps from the
routine that owns them.

## Can a routine be built from a known source?

Not as things stand.

- **`func_800079D8`, `func_80007A24`:** their instructions are those of
  `__osEnqueueThread` and `__osPopThread` in `lib/ultralib/src/os/exceptasm.s`,
  in source order. The library object built from that file
  (`lib/ultralib/build/G/libultra_rom/src/os/exceptasm.o`) is not the same
  bytes: the library's assembler pass reorders it and fills the delay slots
  (`jr $ra` with the last `sw` in its slot), so only 13 of 18 and 2 of 4 words
  are identical. The ROM has the unscheduled form, with `nop` in every slot.
- **They cannot be linked as an object of their own.** Both start off boundary
  inside one object that runs from `0x800071D0` to `0x80007DA0`. The rest of
  that object is Rare's changed copy of the same file: 59% of
  `func_800071D0`'s words match the library's `__osException`, 60% of
  `func_80007A38`'s match `__osDispatchThread`, 33% of `func_8000777C`'s match
  `__osEnqueueAndYield`.
- **What would work** is a maintained assembly file for that whole object,
  written from `exceptasm.s` with Rare's changes and assembled without
  reordering, in the way `src/debugger/tlb.s` is maintained. That is a rewrite
  to be proven against the ROM, not a library build, and it needs a decision
  on whether maintained assembly is wanted for main.
- **No other routine has an original source.** The Perfect Dark and GoldenEye
  files are other projects' extracted assembly. The libultra `mgu` routines
  are different code.

## Doubtful routines

Four routines in this part are proven since 2026-12-24 by the
[two markers added](#two-markers-added-2026-12-24): `func_150A6760`, `func_150ADA20`,
`func_150ADA68` and `func_150ADACC`. Their sections and proposals below are kept as written.

### Likely: `func_150A6760` (256 bytes)

- **Found:** one absolute `j` loop back-edge at `0x150A6804`. IDO never emits
  one (0 of 5,406 matched; 0 of 551 at each of 14 option sets).
- **Missing:** a marker GCC cannot produce. GCC 2.7.2 emits `j` for loops.
- **Context:** it reads the three globals that `func_150183D0` (proven) sets
  up, and repeats that routine's bit-walk loop: the last eight instructions
  (`0x150A67EC`-`0x150A6808` and `0x15018498`-`0x150184B4`) are the same but for
  registers and the `j` target; the ones before differ in instructions and order.
  It doubles an index with two `addu` (`0x150A678C`, `0x150A6790`). This is no
  sign of assembly: GCC adds twice when the C does (corrected 2026-12-24).
- **C attempt:** one form. IDO differs in 57 of 62 words at best; GCC at
  `-O2` in 58 of 62 (26 by mnemonic).
- **Proposal:** keep `original_asm`. Add to its reason that J is proof against
  IDO only.

### Likely: `func_150A7960` (160 bytes)

- **Found:** GO only. It loads three stack arguments into `$t0`-`$t2` while
  `$t6`-`$t9`, `$v0` and `$v1` are never named. The last `jr $ra` slot is
  filled, which the GAME flags (`-g3`) do not do.
- **Contract:** `func_150A7A00` (proven: XJ, NR) sets `$ra` to
  `func_150A7A14` and jumps here. `func_150A7A14` (proven: XR, R) then reads
  `$f0`, `$f2`, `$f4` and `$a0`, which this body leaves intact. That shows the
  author relied on this routine's register use; it is not a marker in its own
  words. 86 matched C functions also call it through the plain o32 interface.
- **Missing:** a marker of its own that holds at every option set.
- **C attempt:** three forms, IDO at 15 option sets and GCC at 8. The best
  differs in 34 of 40 words (11 by mnemonic) for IDO and 34 of 40 for GCC.
  IDO puts the three float parameters in `$f12`, `$f14` and `$f16`, never in
  `$f0`, `$f2`, `$f4`.
- **Proposal:** keep `original_asm`. Record it as resting on the register
  contract and the failed C attempts.

### Likely: `func_150A7B80`, `func_150A7C10`, `func_150A7D00` (384 bytes)

- **Found:** D ×8 each (`sd $zero` clearing a table of 16-bit fields) and GO.
- **Missing:** a marker that survives `-mips3`. At `-O3 -mips3`, 1 of 551
  control functions has D and GO together.
- **C attempt at `-mips3`:** the identity form differs from `func_150A7B80` in
  6 of 14 words: IDO holds the constant in `$v0`, not `$t0`, and moves the four
  `sh` stores ahead of half the `sd` stores. The scale form differs from
  `func_150A7C10` in 28 of 37.
- **Context:** `func_150A7C10` and `func_150A7D00` write integer results back
  into `$a1`-`$a3`. Their sibling `func_150A7DF0` (proven: KA) uses the same
  idioms.
- **Proposal:** keep `original_asm`. Change the reasons from "IDO cannot emit
  these" to "IDO emits these only at `-mips3`, and no C at `-mips3` gives the
  register use".

### Likely: `func_150ADA20`, `func_150ADA68`, `func_150ADACC` (208 bytes)

The random-number routines. `func_150ADA20` is called from 2,074 sites in
matched C.

- **Found:** D only. The three share one object by
  [the object rule](#the-object-rule), but none has a proof marker. Their
  in-place shift pairs are no marker either: 22 of 551 control functions have
  one at `-mips3`.
- **For assembly:**
  - GoldenEye `randomGetNext`/`randomSetSeed` and Perfect Dark
    `random`/`rng_set_seed` have the same instructions on the same registers
    (`$a0`-`$a2` rewritten in place, no temporaries). Both projects keep them
    as assembly. They differ from Conker's only in instruction order.
  - C at `-mips3` with IDO: 15 forms at 5 levels. The best differs in 15 of 18
    words for `func_150ADA20`, because IDO routes every step through
    `$t6`-`$t9`. GCC comes much closer; see the
    [second look](#second-look-at-the-eight-older-routines-2026-12-24).
  - `func_150ADAF0` (proven) keeps `$t2` live across its call to
    `func_150ADA20` (`0x150AE198`-`0x150AE1A0`), so its author knew which
    registers the routine touches.
  - `func_150ADACC` ends with a dead `addiu $a0, $zero, 0` (`0x150ADAD8`).
    Optimised C drops a dead assignment. IDO 5.3 at `-O0`, `-O1` and `-O2 -g` can keep one, as
    `move $a0, $zero`, but then the addition is not done in `$a0`.
- **Against:** `dsll32 $v0, $a0, 0` then `dsra32 $v0, $v0, 0` is exactly how
  IDO at `-mips3` narrows a 64-bit value to `s32`. The routine may have started
  as compiler output that was then edited by hand.
- **Missing:** a marker that survives `-mips3`.
- **Proposal:** keep `original_asm`. Correct the reasons: "cannot emit under
  the unit's `-mips2` flags" is true but does not exclude a `-mips3` unit.

### Likely by decision: the five float helpers (336 bytes)

`func_150A7BC0`, `func_150A7DA0`, `func_150AD8B0`, `func_150AD900`,
`func_150AD930`. None has any marker in this audit. The compiler tests in the
[float leaf review](game/families/game_float_leaf_function_review.md) were not
repeated for the audit, which put them under "not proven". Its new evidence only:

- **The object rule says nothing about them.** Each starts and ends on a 16-byte
  boundary; all but `func_150AD900`, which fills its 48 bytes, are padded to
  it. `func_150AD900` and `func_150AD930` share the source unit `game_DADB0`;
  whether they shared an object is not known. The other three are each alone
  in their unit.
- **Callers:** 16, 6, 5, 7 and 6 `jal` words, all in matched C, all through the
  plain o32 interface. No assembly routine calls them.
- **Perfect Dark has the identity helper as assembly:** `mtx4_load_identity` in
  `src/lib/mtxasm.s` uses the same idiom as `func_150A7BC0` (`lui $at`, `mtc1`,
  twelve `sw $zero`, four `swc1`, the last in the `jr $ra` slot). It keeps
  1.0 in `$f0` and groups the stores differently, so only 10 of 19 words
  match. It supports hand-writing as Rare's practice for this helper; it is
  not the same code.
- **No sibling was found** for the cross product, dot product or vector length
  in the Perfect Dark or GoldenEye assembly files.
- **Decision of 2026-12-24:** they count as original assembly, likely rather than
  proven. It rests on the float leaf review: the assembly routines around them, no
  C form tried that matches with one compiler's own tools, and a register use that
  further IDO trials showed only for the dot product and only with changed register
  options. Other compilers are not excluded, so they are not proven. The decision covers
  these five only and adds no marker.

### Second look at the eight older routines, 2026-12-24

The eight routines above were compiled again from new C forms. **No plain C form gives the
ROM's words for any of them, and no class was changed.** GNU C with the registers named by
hand gives those of `func_150ADA20`. 31,690 single-file objects were
compiled, with 3,247 different instruction sequences: IDO 5.3 (6,506), IDO 7.1 (1,328),
GCC 2.7.2 through GNU as (8,928) and GCC 2.7.2 through IDO 5.3's assembler (14,928). The
levels were `-O0` to `-O3` for IDO 5.3 and for GCC through GNU as (binutils 2.42), `-O1`
to `-O3` for IDO 7.1, and `-O1` and `-O2`, always with `-fno-delayed-branch`, for GCC
through IDO's assembler. 21 of the random-number forms were compiled only with IDO 7.1 and
with GCC through IDO's assembler. The 64-bit forms were compiled at `-mips3` with 32-bit
pointers, and with GCC at `-mips2` too. IDO 5.3 and the 7.1 driver used here refuse
64-bit pointers.

| Routine | Forms | Objects | Words not matched, IDO / GCC | The same ignoring register numbers |
| --- | ---: | ---: | --- | --- |
| `func_150ADA20` | 36 | 3,592 | 16 / 8 of 18 | 4 / **0** |
| `func_150ADA68` | 88 | 9,320 | 21 / 12 of 24 | 3 / 2 |
| `func_150ADACC` | 57 | 5,712 | 2 / **1** of 5 | 1 / 1 |
| `func_150A7B80` | 40 | 4,240 | 5 / 5 of 14 | 1 / **0** |
| `func_150A7C10` | 28 | 2,968 | 29 / 25 of 37 | 23 / 16 |
| `func_150A7D00` | 28 | 2,968 | 37 / 29 of 37 | 26 / 16 |
| `func_150A7960` | 15 | 1,884 | 34 / 35 of 40 | 10 / 8 |
| `func_150A6760` | 8 | 1,006 | 67 / 53 of 61 | 35 / 17 |

Closing `nop` words are left out. A form longer than the routine can score above its size.

**Random numbers.**

- GCC at `-mips3` with 64-bit registers gives all 18 operations of `func_150ADA20` in the
  ROM's order, in 92 objects from 11 plain forms. Only registers differ: the ROM works in
  `$a0`, `$a2` and `$a1`, GCC in `$a0`, `$v1` and `$v0` or another order of `$v0`, `$v1`
  and `$a0`.
- With the three variables bound to `$4`, `$5` and `$6` by GNU C's `register ... asm`, GCC
  gives **every word** of `func_150ADA20` (address fields masked), at 8 of 32 option sets.
  The registers were taken from the ROM, so this is weak evidence for C. It does show that
  the in-place steps are no sign of hand-writing against GCC.
- For `func_150ADACC` GCC gives everything but the dead `addiu $a0, $zero, 0`. No object
  from plain C has that instruction, and none that clears `$a0` also adds in place.
- **The return slots prove nothing.** `func_150ADA20` has its `jr $ra` slot filled, while
  `func_150ADACC` has a `nop` there after an instruction that could move into it. One
  compile of C can mix the two: in one file at `-mips3 -O2 -g3`, IDO 5.3 fills the slot of
  the step with `dsra32` when unreachable code follows its `return`, and leaves the slot of
  a plain leaf empty.
- **Proposal:** keep "likely" for the three. The case for `func_150ADA20` is weaker than
  before. The dead `addiu` in `func_150ADACC` is the best evidence left for the object.

**Fixed-point matrices.**

- `func_150A7B80`: GCC at `-mips3` gives the ROM's operations in order from plain C (504
  objects), with the constant 1 in `$v0`, not `$t0`. No object of the three routines has
  the constant in `$t0` while `$t6`-`$t9` are unnamed (0 of 10,176).
- GO came from C for `func_150A7B80` only, in 48 GCC objects at `-O0`, and never for the
  other two (0 of 5,936).
- `func_150A7C10` and `func_150A7D00` move all three float arguments into `$f0` and
  truncate in place, `trunc.w.s $f0, $f0`. No object for them does either (0 of 5,936).
  `func_150A7DF0` (proven) truncates in place too. That is no marker: 11 of the 601
  matched GAME functions with `trunc.w.s` do so.
- Nothing in the GAME code calls `func_150A7C10` by `jal` or `j`.
- **Proposal:** keep "likely". The case for `func_150A7B80` alone is weaker than before.

**Point transform, `func_150A7960`.**

- `func_150A7A14` (proven) computes the fourth component with the same eleven
  instructions as this routine's first (`0x150A796C`-`0x150A7994`). Only the offsets, the
  register of the stack argument and that of the result differ. It uses `$f0`, `$f2` and
  `$f4` as this body left them.
- No object holds x, y and z in `$f0`, `$f2` and `$f4` (0 of 1,884). No matched GAME
  function moves an incoming `$a1`-`$a3` to `$f0` or `$f2` in its first 14 instructions
  (0 of 5,163).
- **Proposal:** keep "likely"; it is the best supported of the eight. "Proven" would need
  the register contract to count as a marker.

**Visibility decoder, `func_150A6760`.**

- J stays its only marker, and GCC produces it: all 640 GCC objects have an absolute `j`,
  none of the 366 IDO objects has.
- The routine compares with a 7 kept in `$t9` and doubles the player number by adding it
  twice. All 1,006 objects compare with the constant itself, and none adds twice. The C
  given to them did not ask for either, and it shifted signed values (`srav`) where the
  ROM has `srlv`, so the scores in the table are not a fair lower bound.
- Neither detail points to assembly (corrected 2026-12-24). In 1,188 later objects from C that
  asks for them, 180 of 648 from GCC add twice, and 72 of 540 from IDO compare two registers.
- **Proposal:** keep "likely". It has the weakest evidence of the eight.

### Two markers added, 2026-12-24

Accepted as proof by maintainer decision of 2026-12-24.

| Code | Marker | Matched | Routines |
| --- | --- | ---: | ---: |
| JA | Absolute `j` inside the span together with a compare into `$at` (`slt`, `slti`) | 0 of 5,414 | 27 |
| ZD | `addiu rX, $zero, 0` whose value is never read | 0 of 5,414 | 7 |

**JA.** IDO never emits the `j`; GCC never compares into `$at`, which belongs to the assembler.

- GCC 2.7.2: no compare into `$at` in 2,581 functions of this project's sources at three option
  sets, nor in samples of 443 to 683 at ten, from `-O0` to `-O3` and `-mips1` to `-mips3`.
- IDO 5.3: no absolute `j` in samples of 162 to 770 functions at twelve option sets.
- 108 C forms written for `func_150A6760`: all 648 GCC objects have the `j` and all 540 IDO
  objects compare into `$at`; none has both.

**ZD.** Each compiler writes a dead clear another way: IDO as `or`, GCC as `addu`.

- 13 dead clears in matched C, all `or`. 624 forms written for `func_150ADACC` gave 408 in IDO
  objects, all `or`, and 12 in GCC objects, all `addu`.
- No case in IDO samples of 323 and 770 functions at seven option sets, or in 683 GCC functions
  at four.
- The instruction alone is no marker: 61 matched functions have it with a value that is used.
- It rests on one instruction, so it is thinner evidence than JA. Six routines proven by other
  markers have it too.

**What follows.** `func_150A6760` has JA and `func_150ADACC` has ZD. `func_150ADA20` and
`func_150ADA68` share the object of `func_150ADACC` by [the object rule](#the-object-rule). In 1,215
more GCC objects from 135 plain forms of `func_150ADA20`, 675 have its operations in order and none
its registers.

**Limits.** The samples overlap. Other GCC releases and other compilers were not tested. GNU C with
inline assembly could give any instruction; nothing in the game points to it.

### Padding: `func_151EF000` (64 bytes)

The words are explained since 2026-12-24: they are the text of the SDK member
`parameters.o`, which ends with `.space 0x40` before 2.0I, and the GAME link
now takes them from the archive. `func_151EF000` is no longer a function of
the inventory. The coordinating session decided this under the user's mandate;
see [the record](../data-layout/main_text_zero_tail_226b0.md). The points
below are the audit as written.

- All sixteen words are zero. `func_151EEFF0` ends at `0x151EF000` with
  `jr $ra`, `nop`; libultra `piread` starts at `0x151EF040`.
- No word of the game code points into `0x151EF000`-`0x151EF03F`, and no `j`
  or `jal` targets it. Three words elsewhere in the ROM have a value in that
  range (ROM `0x1A5D960`, `0x2B321FC`, `0x393990C`); one is an odd address and
  all three lie in asset data, so they are taken as coincidence.
- The record is correct that this is not a routine. `original_asm` is the
  nearest state the inventory has; if a padding state is ever added, this span
  belongs in it.

## Recorded reasons that did not hold as written

These did not change a verdict; each routine is proven or likely on other
evidence. All were reworded on 2026-12-23 (32 inventory records, wording
only): the reasons now name each routine's own markers, say "likely rather
than proven" for the eight likely routines, and no longer rest on the
patterns below.

- **Eighteen main routines share one sentence** ("privileged or shared-frame/
  custom-register ABI"). The table gives each its own markers.
  `func_8000692C` and `func_8000709C` have none of their own and rest on the
  object rule and the Perfect Dark match.
- **`func_80005BE0`:** the recorded reason ("no IDO expression temporaries") is
  GO, which is not proof. It is proven by the object rule: `func_80005C2C`,
  which starts at `0x80005C2C` in the same object, has 32 CP0 instructions.
- **"IDO cannot emit these under the unit's `-mips2` flags"** (seven records):
  true, and not sufficient. See the two D groups above.
- **"Absolute `j` ... where a compiler would emit a PC-relative branch":** true
  for IDO, false for GCC.
- **"`addiu`-from-zero register clears where IDO emits `or`"**
  (`func_150183D0`): 60 matched C functions contain `addiu rX, $zero, 0`.
- **"Odd FP registers ... IDO never allocates"** (`func_150A9984`): true for
  IDO; GCC does at `-mfp64`. That routine is proven by its twelve bare
  `cvt.w.s`.

## Second reading

A second reader was given the doubtful verdicts and asked to break them, from
the listings and the inventory only. None changed. The reader confirmed the
object rule against the inventory (no off-boundary pair mixes the two states),
the `func_150183D0` and `func_15018500` contract (`sw $a3, 68($sp)` at
`0x15018404`, read by the frameless callee at `0x15018520`), and the branch
into `func_150A81A0`. It found no option-independent marker in any of the 13
doubtful routines, and supplied the fall-through argument for
`func_150AD78C`.

## Limits

- **The IDO control is a sample:** 551 of 5,406 functions per option set.
  `-O3` was run on single files, without the whole-program step.
- **GCC was tested on 130 functions** of test code, not on the project's
  sources. Other compilers and other GCC versions were not tested.
- **The register analysis is a liveness pass** over each span with delay slots
  modelled and jump tables followed. Its misses are on the side of reporting
  fewer R, RC and W findings in routines with computed jumps.
- **The other-game comparison uses decompilation projects**, not original
  sources.
- **C attempts stayed within the limits in `CONTRIBUTING.md`:** an initial form
  and at most two revisions per routine. None was landed or registered. The
  [second look](#second-look-at-the-eight-older-routines-2026-12-24) went beyond that.

## Reproduction

```sh
./conker game-asm --profile us
python3 scripts/original_asm_audit.py                # control counts and all 100 routines
python3 scripts/original_asm_audit.py --groups       # object chains
python3 scripts/original_asm_audit.py --pieces       # spans cut at uncrossed exits
python3 scripts/original_asm_audit.py --detail func_150A6760
python3 scripts/original_asm_audit.py --control J    # matched C functions showing a marker
python3 scripts/original_asm_audit.py --elf build/x/*.o   # the same markers over test objects
```

The option-set control compiles each picked source in the toolchain container
with the flags of `scripts/compile_c.py`, replacing `-O2 -g3 -mips2`, and
passes the objects to `--elf`. The picked sources were the first 90 of
`random.Random(100).sample` over the completed main and game units without a
`CONKER_COMPILE_WITH` directive and under 120,000 bytes.
