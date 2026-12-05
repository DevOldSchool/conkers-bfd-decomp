# US game_EE710 foot-effect constants

`func_150C1260`, the only member of `game_EE710`, spawns the foot-dust
particles. Its five non-`lui` float literals are emitted in use order:
`0.4f` and `-0.9f` for the descriptor's fixed fields, then `0.1f`, `0.9f`
and `2.23f` for the random speed and size scales inside the spawn loop.
IDO hoists the loop-invariant `0.1f` and `0.9f` loads into `$f30`/`$f28`,
which is why these are C literals and not extern globals: an extern read
cannot be hoisted past the loop's calls. Constants with zero low halfwords
(`0.5f`, `80.0f`, `4.0f`, `2.0f`, `1.0f`, `18.0f`, `360.0f`, `25.0f`,
`50.0f`) are built with `lui` and need no pool.

The checksum-validated US game-data archive (game-data base `0x80082B20`)
holds `3ECCCCCD BF666666 3DCCCCCD 3F666666 400EB852` at `0x800A01D0`, read
with `scripts/rom_span.game_data`. The word before it (`0x800A01C0` to
`0x800A01CF`) belongs to the preceding unit and the next placed pool,
`game_EEB70`, starts at `0x800A01F0`. The compiled `game_EE710.o` has a
0x20-byte `.rodata` section with exactly these five words followed by twelve
zero alignment bytes, and five HI16/LO16 pairs at text offsets `0x174`,
`0x17C`, `0x21C`, `0x224` and `0x2FC`, matching the raw `D_800A01D0` to
`D_800A01E0` references; it has no data relocations.

`config/game/us-rodata.ld` places the pool at `0x800A01D0` as informational
data with `SUBALIGN(4)` and an exact 0x14-byte size assertion;
`config/data/us.json` records the owner. No assembly, compiler flag or
verifier change is involved.
