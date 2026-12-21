# US game_1570E0 free camera float constants

`func_15129C30` moves a free camera from the controller: it scales the yaw and
pitch to radians, accelerates the height, pitch, roll and strafe rates by fixed
steps and passes a `-10000.0f` floor to `func_1510E7A4`. The constants that do
not fit a `lui` are IDO per-function literals, one pool word per use site in
source order. The raw function in `asm/nonmatchings/game_1570E0/func_15129C30.s`
addresses each word with its own HI16/LO16 pair.

| Address | Word | Literal | Use |
| --- | --- | --- | --- |
| `0x800A3620` | `3C8EFA35` | 0.017453292f | yaw and pitch to radians (uopt shares the load) |
| `0x800A3624` | `3E4CCCCD` | 0.2f | height rate step, descend |
| `0x800A3628` | `3E4CCCCD` | 0.2f | height rate step, ascend |
| `0x800A362C` | `3E4CCCCD` | 0.2f | roll rate step (loaded on the third height path) |
| `0x800A3630` | `3C4CCCCD` | 0.0125f | pitch rate step, down |
| `0x800A3634` | `3C4CCCCD` | 0.0125f | pitch rate step, up |
| `0x800A3638` | `3DCCCCCD` | 0.1f | roll scale, left |
| `0x800A363C` | `3DCCCCCD` | 0.1f | roll scale, right |
| `0x800A3640` | `3ECCCCCD` | 0.4f | strafe rate step, left |
| `0x800A3644` | `3ECCCCCD` | 0.4f | strafe rate step, right |
| `0x800A3648` | `3C8EFA35` | 0.017453292f | final yaw to radians |
| `0x800A364C` | `C61C4000` | -10000.0f | `func_1510E7A4` floor argument |

The words were read from the checksum-validated US ROM (normalized SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`). No
other reference function reads them: the preceding words up to `0x800A361C`
belong to game_156160 and the pool of game_157840 starts at `0x800A3650`.

The generated `game_1570E0.o` has exactly 0x30 bytes of `.rodata`, the twelve
words above in this order, with no data relocations. `config/game/us-rodata.ld`
maps it as an INFO section at `0x800A3620` with a 0x30 extent assertion;
`config/data/us.json` records the owner. The unit's other function,
`func_1512A360`, reads no rodata.
