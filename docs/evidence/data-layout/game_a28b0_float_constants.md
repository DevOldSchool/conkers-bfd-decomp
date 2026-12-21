# US game_A28B0 scale float constant

`func_15076D3C` initializes its `scale` local from the per-function rodata constant `D_8009A144`.

With the extern symbol IDO allocates the function differently (CURRENT 180); the `0.01f` literal reproduces the raw function (CURRENT 0). The checksum-validated US game-data archive contains big-endian `3C23D70A` (0.01) at 0x8009A144. The surrounding words (`3DAAAA7E` before, `4B18967F` = 9999999.0 after, which `func_15077C38` still loads through `D_8009A148`) stay outside this mapping. ROM SHA1 is `4cbadd3c4e0729dec46af64ad018050eada4f47a`; game-data base 0x80082B20.

The generated `game_A28B0.o` has rodata `3c23d70a000000000000000000000000`: the constant followed by 12 zero alignment bytes, with no data relocations. The verifier compares only the 4-byte payload with ROM. At the time no other function in the unit produced rodata.

The INFO mapping retains linked bytes for verification without appending to the code-only payload. A size assertion detects unexpected constant-pool growth. No reference assembly, compiler flag or verifier changes are involved.

## func_15078A60 condition switch (round-35)

`func_15078A60` dispatches on `D_800D1892` through the 19-entry table at 0x8009A14C (`jtbl_8009A14C_game`; raw HI16/LO16 at 0x15078A7C/0x15078A84) and its heading case loads `40.743664f` (`4222F983`, 256/2pi) from 0x8009A198 (raw 0x15078C5C/0x15078C60). The archive words 0x8009A14C..0x8009A194 are the case addresses 0x15078A90..0x15078F24 and 0x8009A198 holds `4222F983`. The matched C uses a `switch` and the float literal, so the compiled `game_A28B0.o` has rodata `3c23d70a`, the 19 table words (`R_MIPS_32` against `.text`), `4222f983` and 12 zero alignment bytes (0x60 in all).

The ROM word 0x8009A148 (`4B18967F`, 9999999.0) between the two owned ranges is still read by `func_15077C38` through `D_8009A148`, so a single mapping would place the table over it. game_A28B0 is therefore a split unit: `scripts/split_game_rodata.py` splits the object into `.rodata.a28b0_0` (0x4 at 0x8009A144), `.rodata.a28b0_4` (table, 0x4C at 0x8009A14C; dispatch sites 0x367C/0x3684 in `.text`) and `.rodata.a28b0_50` (0x4 at 0x8009A198), each with an exact linker size assertion as described in [game rodata literal sub-pools](game_rodata_literal_sub_pools.md). `config/data/us.json` records the three owners. The following word 0x8009A19C belongs to a later function's table and stays outside these mappings.

## func_1507AA48 heading switch (round-35)

`func_1507AA48` dispatches on `D_800D1892` through the 9-entry table at 0x8009A1E8 (`jtbl_8009A1E8_game`; raw HI16/LO16 at 0x1507AA84/0x1507AA8C, `.text` offsets 0x5684/0x568C) and its case 4 scales the `func_150484A0` angle by `10430.378f` (`4622F983`, 65536/2pi) from 0x8009A20C (raw 0x1507AB64/0x1507AB68). The archive words 0x8009A1E8..0x8009A208 are the case addresses 0x1507AA98..0x1507AC90 and 0x8009A20C holds `4622F983`. The matched C uses a `switch` and the float literal, so the compiled object appends the 9 table words (`R_MIPS_32` against `.text`) and `4622f983` after the existing 0x54-byte payload (0x80 with alignment).

The words 0x8009A19C..0x8009A1E4 between the func_15078A60 literal and this table belong to other functions and stay outside these mappings, as does 0x8009A210. `scripts/split_game_rodata.py` therefore adds `.rodata.a28b0_54` (table, 0x24 at 0x8009A1E8) and `.rodata.a28b0_78` (literal, 0x4 at 0x8009A20C), each with an exact linker size assertion; `config/data/us.json` records both owners. The former extern `D_8009A20C` is removed from the source.

## func_15079B30 selection switches (round-44)

`func_15079B30` dispatches on `D_800D1892 - 1` through the 11-entry table at 0x8009A19C (`jtbl_8009A19C_game`; raw HI16/LO16 at 0x15079B9C/0x15079BA4, `.text` offsets 0x479C/0x47A4) and on `D_800D1893` through the 7-entry table at 0x8009A1C8 (`jtbl_8009A1C8_game`; raw 0x15079C00/0x15079C08, `.text` offsets 0x4800/0x4808). The archive words 0x8009A19C..0x8009A1C4 are the case addresses 0x15079BB0..0x15079E6C (0x8009A1A8 and 0x8009A1AC both 0x15079C8C for the shared case 4/5 body) and 0x8009A1C8..0x8009A1E0 are 0x15079E88..0x15079F00. The matched C places both tables between the func_15078A60 literal and the func_1507AA48 table in function order, so the object rodata becomes 0xC4 bytes of payload (0xD0 with alignment).

The word 0x8009A1E4 (`3F333333`, 0.7f) stays outside these mappings; matched C reads it through `D_8009A1E4`. `scripts/split_game_rodata.py` now tiles the object as `.rodata.a28b0_0`, `_4`, `_50`, `_54` (table, 0x2C at 0x8009A19C), `_80` (table, 0x1C at 0x8009A1C8), `_9c` (the func_1507AA48 table, formerly `_54`) and `_c0` (its literal, formerly `_78`), each with an exact linker size assertion; `config/data/us.json` records the owners under the new section names.
