# US game_19F150 combine switch table

`func_151720C4` draws one animated emission quad and picks its colour combiner with a six-case switch on
`wantCombine` (0x10, 0x20, ..., 0x60). The raw code subtracts 0x10, bounds the selector with `sltiu 0x51`
(0x1517238C) and loads the target from `jtbl_800A7000_game` (HI16/LO16 at `15172398` and `151723A0`), so the
table holds 81 word-sized targets for selectors 0 through 0x50 in the separately loaded US game-data archive
(ROM SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`).

| Selector (wantCombine - 0x10) | Target |
| --- | --- |
| 0x00 | `0x151723AC` |
| 0x10 | `0x151723D4` |
| 0x20 | `0x151723FC` |
| 0x30 | `0x15172424` |
| 0x40 | `0x1517244C` |
| 0x50 | `0x15172474` |
| the other 75 | `0x15172490` (no case; the common tail) |

All 81 words were checked against the ROM. The compiler emits 0x144 payload bytes; no other matched function in
the unit produces rodata. `config/game/us-rodata.ld` maps `game_19F150.o(.rodata)` to `0x800A7000` as an
informational section with `SUBALIGN(4)` and an exact 0x144-byte payload assertion (`scripts/trim_game_rodata.py`
drops the zero assembler padding), and `config/data/us.json` records the owner. The word at `0x800A7144`
(`3A83126F`) is a literal of the still-unmatched `func_151725FC` and stays external. No reference assembly,
compiler flag or verifier change is involved.

## Literals after the table (2026-12-24)

The paragraph above describes the first placement. The unit's `.rodata` now starts with its three coordinate
tables at `0x800A6FD0` ([tables](game_rodata_tables.md)), and `func_151725FC` is matched. Six float words follow
the switch table, one reader each, in function order:

| Address | Word | Value | Reader | State |
| --- | --- | --- | --- | --- |
| `0x800A7144` | `3A83126F` | `0.001f` | `func_151725FC` | literal |
| `0x800A7148` | `4CBEBC20` | `100000000.0f` | `func_151725FC` | literal |
| `0x800A714C` | `4CBEBC20` | `100000000.0f` | `func_151725FC` | literal |
| `0x800A7150` | `3C8EFA35` | `0.017453292f` | `func_151725FC` | literal |
| `0x800A7154` | `3C8EFA35` | `0.017453292f` | `func_15172B20` | literal |
| `0x800A7158` | `C61C4000` | `-10000.0f` | `func_15172B20` | literal |

With only the first three written as literals the unit compiled to the ROM's code and its `.rodata` was `0x180` bytes,
equal to the ROM at `0x800A6FD0`-`0x800A7150`. That was the state before the fourth word; the extent now is `0x18C`
(end of this section).

The fourth word does not convert by replacement alone. `func_151725FC` computes `(yaw - 225.0f) * 0.017453292f` once, saves it at
`0x40($sp)` across the first of two calls and reloads it for the second; that slot is the home of the last local,
`angle`. Forms tried:

- `angle = yawDelta * 0.017453292f` and `angle = yawDelta * (3.1415927f / 180.0f)`: the compiler carries the
  product to both calls and saves it in a temporary at `0x3C($sp)`, one slot under the unused home of `angle`
  (two words differ; the same two words differ in `func_15172B20`, `0x38($sp)` for `0x3C($sp)`);
- no `angle` local, the product written at both calls: the temporary takes the ROM's place under the 25 remaining
  locals, but the frame is `0xA0` instead of `0xA8` (33 words differ). The same form does compile
  `func_15172B20` to the ROM's code.

A reading that fits these three results, not a measurement of the compiler's reasons: with the `extern` the value
reads a global that the first call could change, so `angle` stays a variable and is saved in its own home; with a
literal the product is carried to both calls and saved in the first temporary slot. Under that reading the ROM
frame, taken with a literal, needs 25 local words, the product's temporary and one more word below it than this
source produces; where that word would come from is not established.
The word below it comes from the loop that scales the axes. The source multiplied by a float copy of `size`; with
`size` itself in both products the compiler adds its own temporary for the converted value. The local for the angle
then stands where the copy was declared, every local of the function has a use, and the function compiles to the
ROM's code with the literal ([form](game_rodata_extern_float_literals.md#words-that-needed-another-source-form)). The ROM's
`0xA8` frame still depends on `found`, `yawDelta` and `maxLenSq`, whose homes no instruction touches: without any one of
them it is `0xA0`, without all three `0x98` (measured 2026-12-25). `func_15172B20` writes the conversion in both calls, as measured above. The
unit's `.rodata` is `0x18C` bytes at `0x800A6FD0`-`0x800A715C`.

Measured on the object alone. No link, integrated build or report has run on this state.
