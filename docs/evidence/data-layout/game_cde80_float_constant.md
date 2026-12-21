# US game_CDE80 zone edge float constant

`func_150A0D8C` walks the active zones of kind 6 and, for each of the 25 actor slots of kind 0 or 1 inside a zone,
calls `func_15035808` with a fade band derived from the zone radius. Its raw HI16/LO16 pair in
`asm/nonmatchings/game_CDE80/func_150A0D8C.s` addresses the word `0x8009F5A8`, loaded once before the zone loop.
No other reference function touches it. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds `3E4CCCCD` there, the single-precision
value of the literal `0.2f` in `zone->radius * 0.2f`. `100.0f`, `150.0f` and `255.0f` are built with `lui`. With
`extern f32 D_8009F5A8` the candidate scored CURRENT 1208; with the literal (and the actor's leading `active`, `model`
and `kind` fields named in `GameCDE80Actor`, replacing a 0x14-byte pad with the same layout) the function is
`CURRENT (0)`.

The generated `game_CDE80.o` has 0x10 bytes of `.rodata`: the constant and 12 zero alignment bytes, with no data
relocations. `config/game/us-rodata.ld` maps it as an INFO section at `0x8009F5A8` with a 0x10 extent assertion and a
0x4 payload; `config/data/us.json` records the owner. The preceding words `0x8009F5A0`/`0x8009F5A4` stay extern reads
of a matched member, and the informational alignment bytes `0x8009F5AC..0x8009F5B7` cover the extern `D_8009F5AC` and
the start of the following data; they do not describe ROM contents and only the payload is compared. Converting the
earlier member's constants to literals would place them ahead of this one and requires a literal-pool split as
described in [game rodata literal sub-pools](game_rodata_literal_sub_pools.md). No reference assembly, compiler flag
or verifier change is involved.

## func_150A25D4 switch table (round-42)

`func_150A25D4` dispatches on the event sub-type byte through the raw table `jtbl_8009F648_game` (11 words,
`sltiu 0xB`, no index bias). Its matched C switch (cases 0..3, 6, 8..10) compiles to a 0x2C-byte table that IDO
places after the `0.2f` literal, so the object's `.rodata` is now 0x30 bytes: the literal at 0x0 and the table at
0x4. `scripts/split_game_rodata.py` splits it as `game_CDE80: (0x30, [(0, 0x4), (0x4, 0x2C, 0x1C30, 0x1C38)])`
into `.rodata.cde80_0` at `0x8009F5A8` and `.rodata.cde80_4` at `0x8009F648`; `config/game/us-rodata.ld` maps both
with 0x4 and 0x2C extent assertions and `config/data/us.json` records both owners. The table's object words
`1DA8 1C44 1C68 1CA4 1DA8 1DA8 1CCC 1DA8 1D74 1D88 1D9C` plus the unit text base `0x150A09D0` give
`150A2778 150A2614 150A2638 150A2674 150A2778 150A2778 150A269C 150A2778 150A2744 150A2758 150A276C`, the case
blocks of the reference dispatch (`0x150A2778` is the shared exit for 0, 4, 5 and 7). The words between
(`0x8009F5AC..0x8009F647`: `D_8009F5AC`, `jtbl_8009F5B0_game`, `jtbl_8009F618_game`, `D_8009F640`, `D_8009F644`)
stay extern reads of the unit's `GLOBAL_ASM` members. No reference assembly, compiler flag or verifier change is
involved.
