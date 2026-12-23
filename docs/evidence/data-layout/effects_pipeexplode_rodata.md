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
`CURRENT (1832)`; with the literals it is `CURRENT (0)`. These two runs
are the two id tables (0x18) and 19 literals (0x4C), with no data relocations.

The words between the runs (`0x8009F968..0x8009FB3F`) are the string arguments
of `func_150B3188`'s nine tuning calls to `func_151422DC`: each passes a name and
a copy of `../Effects/PipeExplode/pipeexplode.c`, the unit's own file name. The ten words after them (`0x8009FB8C..0x8009FBB3`) are the
literals of the later functions. With both written as strings and literals the
object's `.rodata` is one run, so it needs no split. `config/data/us.json` records the owner. The origin table at
`0x8009F920..0x8009F94F` is this unit's first constant: `game_DF930`, linked directly
before, ends its literals at `0x8009F918`, eight zero bytes reach the 16-byte
boundary, and by the order rule in [game rodata tables](game_rodata_tables.md) a
table in front of an object's own constants is that object's. `game_3F820`, which
reads it too, links far earlier. The object's `.rodata` is `0x8009F920..0x8009FBB4`
(0x294 bytes). No
reference assembly, compiler flag or verifier change is involved.
