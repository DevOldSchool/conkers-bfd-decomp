# US handwritten GAME routines: `func_150A43E0` and `func_150AE280`

Evidence kind: `structural_analysis`. This note classifies the two spans that
[US handwritten GAME routines: blocked and refused spans](game_blocked_handwritten_function_review.md#left-unclassified)
left unclassified, and splits the second routine out of `func_150AE280`. The
acceptance rule is the one in the
[per-function review](game_raw_handwritten_function_review.md): a span is
verified original assembly only when its own instructions carry a marker that
IDO 5.3 at the GAME flags (`-O2 -g3`, `-mips2`, o32) does not produce. Both
spans carry marker X: a branch or jump that leaves the span. IDO keeps every
branch inside its function and does not tail-call.

Owned retail game code SHA-1: `90d7bf2f61e5fd4e2e6b72ea4d21ce9447382fe5`.

## `func_150A43E0` (`src/game/game_D0F20.c`, 272 bytes)

| Address | Instruction | Marker |
| --- | --- | --- |
| `0x150A43E4` | `beqz $a2, .L150A43D8` (inside `func_150A3FC4`) | X |
| `0x150A43EC` | `mtc1 $s0, $f0`: reads the caller's `$s0` before any write or save; `$s1`-`$s7`, `$fp` and `$gp` are read the same way | R |
| `0x150A4460` | `beq $a2, $a3, func_150A3F5C` (interior entry of `func_150A3FC4`) | X |
| `0x150A44E8` | `j func_150A3BAC` (interior entry of `func_150A3A70`); the span has no `jr $ra` | X, J |

The item was deferred with an empty placeholder candidate (`CURRENT (7000)`,
recorded as compiled only to satisfy the defer transaction). `./conker resume`
cleared the record and the source was returned to its `GLOBAL_ASM` pragma, as
for the 39 routines in the
[earlier review](game_raw_handwritten_function_review.md#dropped-deferred-candidates).
The GAME verifier now resolves the cross-span `.L150A43D8` label.

## `func_150AE280` (`src/game/game_DAFA0.c`, now 32 bytes)

| Address | Instruction | Marker |
| --- | --- | --- |
| `0x150AE290` | `b .L150AE0AC` (into the body of `func_150ADAF0`) | X |
| `0x150AE294` | delay slot `or $sp, $t2, $zero`, with `$t2` loaded from `D_800D3858` | K |

The registered span was 220 bytes: these six instructions, two padding `nop`s,
then a separate routine at `0x150AE2A0` with an ordinary o32 prologue
(`addiu $sp, $sp, -0x28`, `sw $s0, 0x18($sp)`), filled delay slots and
`jr $ra`. The earlier reviews refused to classify the span because that would
bury the second routine. That routine is a real function: the matched
`src/done/game/game_15F680.c` declares `func_150AE2A0` and stores its address
in a callback table.

### Split at `0x150AE2A0`

`func_150AE2A0 = 0x150AE2A0; // type:func size:0xBC` was added to
`config/symbols/game-us.txt`, the reference was regenerated, and the span was
split:

```sh
./conker split-game-function --parent func_150AE280 --id func_150AE2A0 --us func_150AE2A0
```

The regenerated reference partitions the old span exactly at the new label.
`func_150AE280` is now 0x20 bytes (six instructions and two padding `nop`s);
`func_150AE2A0` (0xBC bytes) joins `src/game/game_DAFA0.c` and its source unit
as a `raw_asm` C candidate. No instruction word, map entry or unit boundary
changed. (On 2026-12-23 the unit itself was split at this address by a
maintainer ruling; `func_150AE2A0` is now in `src/done/game/game_DB750.c`.
See [the unit's boundary evidence](game_raw_exception_entry_family.md#split-at-0xae2a0-maintainer-ruling-2026-12-23).)
The deferred placeholder (`void func_150AE280(void) {}`,
`CURRENT (5435)`) was dropped the same way as for `func_150A43E0`.

## Reproduction

```sh
./conker game-asm --profile us
./conker verify-original-asm func_150A43E0 --check
./conker verify-original-asm func_150AE280 --check
./conker verify-batch func_150A43E0 func_150AE280
```

Each classified record cites this note and stores the full-span US ROM proof
written by `verify-original-asm`. The classification gives no C-match credit
and cannot complete a C source unit.
