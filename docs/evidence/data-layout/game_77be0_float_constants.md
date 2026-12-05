# US game_77BE0 actor update loop constants

`func_1504A730` runs the per-frame actor update loop. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_77BE0/func_1504A730.s` address `0x800991A8`
(`1504A980`/`1504A984`), `0x800991AC` (`1504A9A0`/`1504A9A4`) and `0x800991B0`
(`1504A98C`/`1504A9C4`). No other reference function touches these words. The
checksum-validated US game-data archive holds `4479C000 43360B61 43360B61` there:
`999.0f` (the "no target angle" sentinel) and `182.04445f` (65536 / 360, degrees to
binary angle) twice, once per branch of the angle conversion.

The matched C writes them as literals, and IDO emits them as the object's whole
`.rodata` in function order, since every other member is still a placeholder.
`config/game/us-rodata.ld` maps `game_77BE0.o(.rodata)` at `0x800991A8` and asserts
the 0xC payload; `scripts/trim_game_rodata.py` drops the four zero alignment bytes.
The next word, `0x800991B4` (`C61C4000`, -10000.0f), and the later externs
`D_800991D4`/`D_800991D8` stay with the unmatched members and the game-data archive.
`config/data/us.json` records the owner. No reference assembly, compiler flag or
verifier change is involved.
