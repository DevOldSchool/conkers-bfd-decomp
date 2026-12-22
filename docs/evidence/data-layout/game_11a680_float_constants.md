# US game_11A680 launch arc constants

`func_150ED298` loads seven single-precision words from `0x800A1590..0x800A15AB`, one `lui`/`lwc1` pair each:

| Address | Word | C literal |
| --- | --- | --- |
| `0x800A1590` | `42652EE0` | `57.29577637f` |
| `0x800A1594` | `459C4000` | `5000.0f` |
| `0x800A1598` | `3C8EFA35` | `0.01745329238f` |
| `0x800A159C` | `43144000` | `148.25f` |
| `0x800A15A0` | `43144000` | `148.25f` |
| `0x800A15A4` | `3BDD0834` | `0.006745362654f` |
| `0x800A15A8` | `42652EE0` | `57.29577637f` |

The words match the US GAME data image. No other function reads them, and no other function in the unit is compiled from
C literals. The object's `.rodata` is 0x20 bytes: the seven constants and 4 zero alignment bytes. Those alignment bytes
would fall over `D_800A15AC` (`3F23D70A`), which stays an extern reference, so `scripts/split_game_rodata.py` splits the
object into `.rodata.11a680_0` (0x1C at `0x800A1590`), with an exact size assertion in `config/game/us-rodata.ld`;
`config/data/us.json` records the owner.
