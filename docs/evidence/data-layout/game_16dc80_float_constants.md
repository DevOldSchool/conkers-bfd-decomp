# US game_16DC80 billboard float constants

`func_151408A4` builds the four vertices of a camera-facing billboard for one
player view. Its raw HI16/LO16 pairs address two consecutive words: 0x800A51F8
at 0x15140C18/0x15140C1C and 0x800A51FC at 0x15140E28/0x15140E2C. No other
reference function touches them. The checksum-validated US game-data archive
(ROM SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base
0x80082B20) holds `38D1B717 3B03126F` there, exactly `0.0001f` (the X or Z
offset to the target must exceed it for the billboard to be drawn) and `0.002f`
(the scale of the projected distance, the reciprocal of the 500-unit direction
length), in load order. `1.0f`, `32.0f`, `255.0f` and `500.0f` are built with `lui`.

The generated `game_16DC80.o` has 0x10 bytes of `.rodata`: the two constants and
8 zero bytes of object alignment, with no data relocations. The zero tail is not
in the ROM, where the next word, 0x800A5200, is `game_16EE20` data
(`D_800A5200`, `0000402E`), so the build trims it and only the 0x8 payload is
mapped. `config/game/us-rodata.ld` places it as an INFO section at 0x800A51F8
with a 0x8 extent assertion; `config/data/us.json` records the owner. No
reference assembly, compiler flag or verifier change is involved.
