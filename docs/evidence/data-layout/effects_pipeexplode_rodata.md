# US effects/pipeexplode burst constants

[Data layout index](README.md)

`func_150B2740` spawns the pipe-explosion smoke, sparks, burst and debris
emitters at one of three origins. Its raw HI16/LO16 pairs address two runs of
the checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`,
game-data base `0x80082B20`), and no other reference function reads them:

- `0x8009F950..0x8009F967` (`lui`/`addiu` at `150B2D48`/`150B2D4C` and
  `150B2D54`/`150B2D58`): `00000000 00000002 00000004` and
  `00000001 00000003 00000005`, the initializers of the function's two local
  `const s32[3]` id tables, copied to the stack before the
  `func_151494E0` messages.
- `0x8009FB40..0x8009FB8B` (19 `lui`/`lwc1` pairs from `150B280C` to
  `150B2CCC`): `4181999A 418CCCCD 419A6667 41AA6667 3EEF1AA0 3F039581
  C0266667 3C1D89D9 40233333 402CCCCD 405AE147 40847AE1 409B851E C06D70A4
  3ECCCCCD 3FEB851F 40533333 3F333333 3E99999A`, exactly the literals
  `16.2f 17.6f 19.300001f 21.300001f 0.467f 0.514f -2.6000001f 0.009615385f
  2.55f 2.7f 3.4199998f 4.14f 4.8599997f -3.71f 0.4f 1.84f 3.3f 0.7f 0.3f`
  in first-use order.

With `extern f32` symbols for the 19 words the function scores
`CURRENT (1832)`; with the literals it is `CURRENT (0)`. The generated
`pipeexplode.o` has 0x70 bytes of `.rodata`: the two id tables (0x18), the 19
literals (0x4C) and 12 zero alignment bytes, with no data relocations. The
words between the runs (`0x8009F968..0x8009FB3F`, debug strings and range
tables) and after them (`0x8009FB8C` on) are read through externs by the
other members, so `scripts/split_game_rodata.py` splits the object into
`.rodata.pipeexplode_0` (0x18 at `0x8009F950`) and `.rodata.pipeexplode_18`
(0x4C at `0x8009FB40`), each with an exact linker size assertion, as described
in [game rodata literal sub-pools](game_rodata_literal_sub_pools.md).
`config/data/us.json` records the owner of both sections. The origin table at
`0x8009F920..0x8009F94F` stays an extern (`game_3F820` reads it too). No
reference assembly, compiler flag or verifier change is involved.
