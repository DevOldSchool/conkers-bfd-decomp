# US game_1A5C00 emitter culling distance literal

`func_151787AC` passes three float distances to the view culling test
`func_150A6360`. `100.0f` is built with `lui`; the third, `2500.0f`, is loaded
with `lui`/`lwc1` from 0x800A71E4, the only literal of this unit.

The checksum-validated US game-data archive contains big-endian `451C4000` at
0x800A71E4. ROM SHA1 is `4cbadd3c4e0729dec46af64ad018050eada4f47a`; game-data
base 0x80082B20. The preceding word, `0.7111111f` at 0x800A71E0, belongs to the
`game_1A5440` mapping; the next two words are zero alignment before the
`game_1A6360` pool at 0x800A71F0.

The generated `build/us/src/game/game_1A5C00.o` has a `.rodata` whose payload
is those 4 ROM bytes followed by object alignment, with no data relocations;
only `func_151787AC` references it. `config/game/us-rodata.ld` maps it as an
INFO section at 0x800A71E4 and asserts the 4-byte payload;
`config/data/us.json` records the owner. No reference assembly, compiler flag
or verifier changes are involved.
