# US game_EB020 degree-to-angle constant

`func_150BDB70` scales the linked actor's heading from degrees to 16-bit angle
units before storing it in two actor fields. Its raw HI16/LO16 pair
(`150BDC4C`/`150BDC5C`) addresses the word `0x8009FFF0`. No other reference
function touches it. The checksum-validated US game-data archive (ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds
`43360B61` there, exactly `182.04445f` (65536 / 360). The function's other float
constants are built from immediates and need no rodata.

The generated `game_EB020.o` has 0x10 bytes of `.rodata`: the constant and 12
zero alignment bytes, with no data relocations. The ROM is also zero at
`0x8009FFF4..0x8009FFFF`. `config/game/us-rodata.ld` maps the pool as an INFO
section at `0x8009FFF0` and asserts the 0x4 payload; `config/data/us.json`
records the owner. The preceding constant, `0x8009FFE4`, is read by
`shed_pieces_and_edge_trails.c` and is followed by eight zero bytes; the next one, `0x800A0000`,
is read by `effects_sfx_w1_bee_cavern.c`. No reference assembly, compiler flag or verifier
change is involved.
