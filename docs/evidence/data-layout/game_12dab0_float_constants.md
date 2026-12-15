# US game_12DAB0 beam spawner float constants

`func_15100600` builds a beam effect and its glow, light, spark, ring and puff children. Its raw
assembly loads fourteen per-function constants with the `lui`/`lwc1` literal-pool pattern from the
consecutive words 0x800A2250..0x800A2284: the beam state's 0.102, 0.45 and 0.4; the spark's
10.250001 and 2.7500002 sizes, two 6.2831855 angle scales, and two 0.59999996 / -0.29999998
wobble-speed pairs (IDO emits a separate literal for each use); and the ring's 60.000004, 0.3 and
0.000001. The checksum-validated US game-data archive (game-data base 0x80082B20, read with
`rom_game_data` from `scripts/verify_game_rodata.py`; ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`) holds
`3DD0E560 3EE66666 3ECCCCCD 41240001 40300001 40C90FDB 40C90FDB 3F199999 BE999999 3F199999
BE999999 42700001 3E99999A 358637BD` there, exactly the single-precision values of `0.102f`,
`0.45f`, `0.4f`, `10.250001f`, `2.7500002f`, `6.2831855f` (twice), `0.59999996f`, `-0.29999998f`,
`0.59999996f`, `-0.29999998f`, `60.000004f`, `0.3f` and `0.000001f`. With those literals in source
the function is `CURRENT (0)`.

The generated `game_12DAB0.o` `.rodata` holds the fourteen constants in load order (0x38 bytes) plus
assembler alignment padding, with no data relocations. `config/game/us-rodata.ld` maps it as an
INFO section at 0x800A2250 and asserts a 0x38 extent, so `scripts/trim_game_rodata.py` drops the
padding; `config/data/us.json` records the owner. The pool ends at 0x800A2288, where the
[game_12E540 beam length clamp constant](game_12e540_float_constant.md) begins. The preceding words
(0x800A2240..0x800A224F) are not referenced by this unit. No reference assembly, compiler flag or
verifier change is involved.
