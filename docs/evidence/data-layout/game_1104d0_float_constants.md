# US game_1104D0 homing projectile float constants

`func_150E3020` initialises a projectile slot with a `-10000.0f` vertical
motion, and `func_150E3738` steps the slot towards its target, jitters its
motion, spawns a trail segment through `func_151C229C` and emits sparks through
`func_15103254`. The constants that do not fit a `lui` are IDO per-function
literals, one pool word per use site in source order. The raw function in
`asm/nonmatchings/game_1104D0/func_150E3738.s` addresses each of its seven
words with its own HI16/LO16 pair.

| Address | Word | Literal | Use |
| --- | --- | --- | --- |
| `0x800A1030` | `C61C4000` | -10000.0f | `func_150E3020` initial vertical motion |
| `0x800A1034` | `44038000` | 526.0f | horizontal jitter base |
| `0x800A1038` | `44998000` | 1228.0f | horizontal jitter range |
| `0x800A103C` | `3A83126F` | 0.001f | horizontal jitter scale |
| `0x800A1040` | `3BAC7692` | 1.0f / 190.0f | `func_151C229C` inverse length argument |
| `0x800A1044` | `3A83126F` | 0.001f | vertical jitter scale |
| `0x800A1048` | `4488A000` | 1093.0f | `func_15103254` spark size base |
| `0x800A104C` | `44C18000` | 1548.0f | `func_15103254` spark size range |

The words were read from the checksum-validated US ROM (normalized SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`). No
other reference function reads them: the pool of game_10E510 ends at `0x800A1028`, the two
words at `0x800A1028` are zero alignment padding and the pool of game_1114C0
starts at `0x800A1050`.

The generated `game_1104D0.o` has exactly 0x20 bytes of `.rodata`, the eight
words above in this order, with no data relocations. `config/game/us-rodata.ld`
maps it as an INFO section at `0x800A1030` with a 0x20 extent assertion;
`config/data/us.json` records the owner. The unit's other functions read no
rodata.
