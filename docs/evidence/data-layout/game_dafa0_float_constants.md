# US game_DAFA0 phase constants

`func_150AE2A0` loads four single-precision words from `0x8009F750..0x8009F75F`, one `lui`/`lwc1` pair each:

| Address | Word | C literal |
| --- | --- | --- |
| `0x8009F750` | `3D851EB8` | `0.065f` |
| `0x8009F754` | `3D463F14` | `0.0484f` |
| `0x8009F758` | `40458107` | `3.0860002f` |
| `0x8009F75C` | `40BD3F7E` | `5.9140005f` |

The words match the US GAME data image. No other function in the unit is compiled from C literals into this range, so the
object's whole `.rodata` section is mapped at `0x8009F750` with a 0x10-byte assertion in `config/game/us-rodata.ld`, and
`config/data/us.json` records the owner.
