# US switch table for game_11F780

`func_150F22D0` dispatches byte values 3 through 8 through six word-sized
jump targets. The raw HI16/LO16 address pair identifies the table at
`0x800A192C` in the separately loaded US game-data archive.

| Selector | Target |
| --- | --- |
| 3 | `0x150F2310` |
| 4 | `0x150F2318` |
| 5 | `0x150F2320` |
| 6 | `0x150F2328` |
| 7 | `0x150F2330` |
| 8 | `0x150F2338` |

All six words were independently checked using the checksum-validated ROM
loader in `scripts/verify_game_rodata.py`.

## The vector before the table

`func_150F22D0` passes the address `0x800A1920` (`lui`/`addiu` at `0x150F234C`
and `0x150F2358`) as the first argument of `func_15143134`, which reads three
`f32` through it. The ROM has `0.0`, `-45.0`, `0.0` there, and the three words
fill the space from the end of `game_11F5A0`'s literal (`0x800A1920`) to the
switch table (`0x800A192C`) exactly. No other reference code names an address
in `0x800A1920`-`0x800A192C`. The unit therefore defines
`const f32 D_800A1920[3] = { 0.0f, -45.0f, 0.0f };` before its functions (it
was an `extern f32` before 2026-12-24); the compiler writes a `const` object in
front of the switch table, as the ROM has it. The count of three is the
callee's and is also the exact fit.

The compiler emits 36 payload bytes (the vector, then the six targets) and
twelve zero alignment bytes in a 48-byte `.rodata` section.
`config/game/us-rodata.ld` maps `game_11F780.o(.rodata)` to `0x800A1920`
as an informational section with `SUBALIGN(4)` and a 36-byte extent assertion.
Measured on the compiled object (`romcheck`): the code equals the ROM with the
`lui`/`addiu` pair and the table load resolved at this placement, and the 36
bytes equal ROM `0x800A1920`-`0x800A1944` with the six targets resolved at the
unit's code address. The link, the full build and the report have not been run
with this change.

Without this placement, the linker appended the section at `0x151FA130`,
expanded the game-code payload by 32 bytes and changed the two address-bearing
instructions at code offsets `0xF22FC` and `0xF2304`.

This mapping preserves the reviewed source boundary documented in
`docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md`. Focused instruction
matches, source-unit integration and clean batch verification remain separate
required checks.
