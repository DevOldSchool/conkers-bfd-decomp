# US game_1B9210 trail emitter scale constant

`func_1518BD60` stores one scale value in the motion block of every trail it
spawns. Its raw HI16/LO16 pair (`1518BDA4`/`1518BDBC`) loads the word
`0x800A7440` into `$f28` before the loop. No other reference function touches
it. The checksum-validated US game-data archive (ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds
`3F276C8B` there, exactly `0.654f`. The other float constants of the unit are
built from immediates and need no rodata.

The generated `game_1B9210.o` has 0x10 bytes of `.rodata`: the constant and 12
zero alignment bytes, with no data relocations. The ROM is also zero at
`0x800A7444..0x800A744F`. `config/game/us-rodata.ld` maps the pool as an INFO
section at `0x800A7440` and asserts the 0x4 payload; `config/data/us.json`
records the owner. The pool lies between the `game_1B8F40` range, which ends at
`0x800A7440`, and the `game_1BA1D0` constants at `0x800A7450`, in link order. No
reference assembly, compiler flag or verifier change is involved.
