# US game_CDE80 zone constants and switch tables

The unit's `.rodata` is one contiguous 0xCC payload at `0x8009F5A8..0x8009F673`: four float constants and three
switch tables. The current placement is described in
[func_150A11C4 tables and single pool](#func_150a11c4-tables-and-single-pool-round-45); the sections before it
record how the first two parts were placed.

## func_150A0D8C literal

`func_150A0D8C` walks the active zones of kind 6 and, for each of the 25 actor slots of kind 0 or 1 inside a zone,
calls `func_15035808` with a fade band derived from the zone radius. Its raw HI16/LO16 pair in
`asm/nonmatchings/game_CDE80/func_150A0D8C.s` addresses the word `0x8009F5A8`, loaded once before the zone loop.
No other reference function touches it. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds `3E4CCCCD` there, the single-precision
value of the literal `0.2f` in `zone->radius * 0.2f`. `100.0f`, `150.0f` and `255.0f` are built with `lui`. With
`extern f32 D_8009F5A8` the candidate scored CURRENT 1208; with the literal (and the actor's leading `active`, `model`
and `kind` fields named in the then-local `GameCDE80Actor`, now the shared `struct127`, replacing a 0x14-byte pad with
the same layout) the function is `CURRENT (0)`.

With only this literal the generated `game_CDE80.o` had 0x10 bytes of `.rodata`: the constant and 12 zero alignment
bytes. The preceding words `0x8009F5A0`/`0x8009F5A4` stay extern reads and are not owned by this unit's object.

## func_150A25D4 switch table (round-42)

`func_150A25D4` dispatches on the event sub-type byte through the raw table `jtbl_8009F648_game` (11 words,
`sltiu 0xB`, no index bias). Its matched C switch (cases 0..3, 6, 8..10) compiles to a 0x2C-byte table that IDO
places after the `0.2f` literal. The words between them in ROM (`0x8009F5AC..0x8009F647`) belonged to members that
still read them through externs, so the object was split into two ranges until round-45. The table's object words
`1DA8 1C44 1C68 1CA4 1DA8 1DA8 1CCC 1DA8 1D74 1D88 1D9C` plus the unit text base `0x150A09D0` give
`150A2778 150A2614 150A2638 150A2674 150A2778 150A2778 150A269C 150A2778 150A2744 150A2758 150A276C`, the case
blocks of the reference dispatch (`0x150A2778` is the shared exit for 0, 4, 5 and 7).

## func_150A11C4 tables and single pool (round-45)

`func_150A11C4` runs the action of every zone that contains an actor. It switches on `zone->kindAndShape >> 2` through
`jtbl_8009F5B0_game` (26 words, cases 0..25) and, for zone class 1, on `zone->mode` through `jtbl_8009F618_game`
(10 words, cases 0..9). It also loads one constant from `0x8009F640`, which the ROM holds as `43360B61`, the value of
`182.04445f` (65536 / 360, degrees to a 16-bit angle).

Two other matched members read the remaining words. `func_150A104C` loads `0x8009F5AC` (`C61C4000`, `-10000.0f`) and
`func_150A1DA0` loads `0x8009F644` (`3C23D70A`, `0.01f`). Both now use literals, and their instructions are unchanged.

IDO emits the constants and tables in function order, which is also their ROM order:

| Object offset | Size | Address | Contents |
| --- | --- | --- | --- |
| 0x0 | 0x4 | 0x8009F5A8 | `0.2f` (`func_150A0D8C`) |
| 0x4 | 0x4 | 0x8009F5AC | `-10000.0f` (`func_150A104C`) |
| 0x8 | 0x68 | 0x8009F5B0 | `zone->kindAndShape >> 2` table (`func_150A11C4`) |
| 0x70 | 0x28 | 0x8009F618 | `zone->mode` table (`func_150A11C4`) |
| 0x98 | 0x4 | 0x8009F640 | `182.04445f` (`func_150A11C4`) |
| 0x9C | 0x4 | 0x8009F644 | `0.01f` (`func_150A1DA0`) |
| 0xA0 | 0x2C | 0x8009F648 | event switch table (`func_150A25D4`) |

The object `.rodata` is 0xD0 bytes: this 0xCC payload and one zero alignment word. The word at `0x8009F674` in the ROM
is `3C8EFA35`, the first constant of `game_D0960`, so the alignment word is trimmed and not compared there.
`config/game/us-rodata.ld` maps the whole section at `0x8009F5A8` with a 0xCC extent assertion,
`config/data/us.json` records one owner, and `game_CDE80.o` is no longer in `GAME_SPLIT_RODATA_OBJS` or
`scripts/split_game_rodata.py`. The integrated build compares all 204 linked payload bytes with the ROM. No reference
assembly, compiler flag or verifier change is involved.

`func_150A11C4` calls `func_15080500` (`src/game/players/context_action_dialogue.c`) at `0x150A1C10` with five arguments: the delay slot
at `0x150A1C14` stores `zone->value.word` to `0x10($sp)`. This is the only `jal` to that function in the game code, so
its definition now has a fifth parameter, `s32 arg4`, which the body does not read. The function and the rest of its
unit keep their ROM bytes.
