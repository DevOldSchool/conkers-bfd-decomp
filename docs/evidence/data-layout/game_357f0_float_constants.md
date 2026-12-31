# US game_357F0 region sample constants

`func_15008340` picks a random point inside a region descriptor: a rotated box (case 2) or a disc (cases 0 and 1), using
the yaw-to-radians factor, the 1/65535 random scale and pi. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_357F0/func_15008340.s` address nine consecutive words in IDO's per-function literal order. The
checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds:

| Address | Word | Literal | Use |
| --- | --- | --- | --- |
| `0x80095B10` | `3C8EFA35` | 0.017453292f | box yaw degrees to radians |
| `0x80095B14` | `37800080` | 0.000015259022f | box X random scale |
| `0x80095B18` | `37800080` | 0.000015259022f | box Z random scale |
| `0x80095B1C` | `37800080` | 0.000015259022f | disc angle random scale |
| `0x80095B20` | `40490FDB` | 3.1415927f | disc angle pi |
| `0x80095B24` | `37800080` | 0.000015259022f | disc distance random scale |
| `0x80095B28` | `37800080` | 0.000015259022f | second disc angle random scale |
| `0x80095B2C` | `40490FDB` | 3.1415927f | second disc angle pi |
| `0x80095B30` | `37800080` | 0.000015259022f | second disc distance random scale |

The repeated words are separate literal slots in the reference assembly and in the generated object. The 2.0f operands
are built with `lui`. With the literals the function is `CURRENT (0)`, and the unit's former
`extern f32 D_80095B10..D_80095B30` declarations are removed.

The generated `game_357F0.o` has 0x30 bytes of `.rodata`: the nine constants in ROM order and 12 zero alignment bytes,
with no data relocations. `config/game/us-rodata.ld` maps it as an INFO section at `0x80095B10` with a 0x30 extent
assertion and a 0x24 payload; `config/data/us.json` records the owner. The ROM words `0x80095B34..0x80095B3F` are also
zero, and `0x80095B40` starts the [game_360A0 descriptor constants](game_360a0_float_constants.md). The preceding
[game_34F20 switch table](game_34f20_jump_table.md) ends at `0x80095B04`. `func_15009A38` in `zone_lights_and_ground_sprites.c` reads bytes
through the absolute base `D_80095B27[arg1]`; that is an index base for a table after this pool, not a reference to
these literals, and it is unaffected. No reference assembly, compiler flag or verifier change is involved.
