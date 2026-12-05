# US game_77BE0 actor update loop and fall-state constants

`func_1504A730` runs the per-frame actor update loop. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_77BE0/func_1504A730.s` address `0x800991A8`
(`1504A980`/`1504A984`), `0x800991AC` (`1504A9A0`/`1504A9A4`) and `0x800991B0`
(`1504A98C`/`1504A9C4`). No other reference function touches these words. The
checksum-validated US game-data archive holds `4479C000 43360B61 43360B61` there:
`999.0f` (the "no target angle" sentinel) and `182.04445f` (65536 / 360, degrees to
binary angle) twice, once per branch of the angle conversion.

`func_1504B0FC` (the falling/swimming state update) follows with eight words at
`0x800991B4..0x800991D0`, first addressed at `1504B23C`/`1504B248` (`D_800991B4`) and
last at `1504B9BC`/`1504B9C8` (`D_800991D0`): `C61C4000 3B446951 3D4CCCCD 3F266666
3E4CCCCD 402CCCCD C02CCCCD C61C4000`, i.e. `-10000.0f` (the "no floor" sentinel),
`0.002997f`, `0.05f`, `0.65f`, `0.2f`, `2.7f`, `-2.7f` and `-10000.0f` again (the
sentinel test at the end of the function gets its own word).

The matched C writes all of them as literals, and IDO emits them as the object's
whole `.rodata` in function order, since every other member is still a placeholder.
`config/game/us-rodata.ld` maps `game_77BE0.o(.rodata)` at `0x800991A8` and asserts
the 0x2C payload; `scripts/trim_game_rodata.py` drops the four zero alignment bytes.
The next words, the externs `D_800991D4`/`D_800991D8`, stay with the unmatched
members and the game-data archive. `config/data/us.json` records the owner. No
reference assembly, compiler flag or verifier change is involved.
