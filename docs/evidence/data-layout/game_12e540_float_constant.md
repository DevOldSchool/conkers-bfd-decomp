# US game_12E540 beam length clamp float constant

`func_151019C4` builds the four vertices of a camera-facing beam quad. When the beam's maximum length exceeds a
fixed limit it scales the start-to-end direction down to that limit and uses the limit as the texture span length.
Its raw HI16/LO16 pair in `asm/nonmatchings/game_12E540/func_151019C4.s` loads the word `0x800A2288` once and keeps it
in a register for the comparison, the scale division and the clamped length. The raw member `func_15101378` reads no
rodata. The checksum-validated US game-data archive (game-data base `0x80082B20`), read with `rom_game_data` from
`scripts/verify_game_rodata.py`, holds `455B4000` (`3508.0f`) at `0x800A2288`. With the literal the function is
`CURRENT (0)`.

The generated `game_12E540.o` has 0x10 bytes of `.rodata`: the constant and 12 zero alignment bytes, with no data
relocations. `config/game/us-rodata.ld` maps it as an INFO section at `0x800A2288` with a 0x10 extent assertion and a
0x4 payload; `config/data/us.json` records the owner. The payload ends at `0x800A228C`, where the
[game_12F400 literals and switch table](game_12f400_jump_table.md) begin; the informational alignment bytes
`0x800A228C..0x800A2297` do not describe ROM contents, and only the payload is compared. The preceding word
`0x800A2284` (`358637BD`) is not referenced by this unit. The layout mirrors
[game_1EC390 counter placement scale float constant](game_1ec390_float_constant.md). No reference assembly, compiler
flag or verifier change is involved.
