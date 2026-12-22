# US game_142A70 mover and heading constants

Two functions of the unit read four consecutive words at `0x800A2F98..0x800A2FA7`; no other reference function reads
them. The checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`)
holds:

| Address | ROM word | C literal | Function | HI16/LO16 pair | Use |
| --- | --- | --- | --- | --- | --- |
| `0x800A2F98` | `3B808081` | `0.003921569f` | `func_1511575C` | `15115A34`/`15115A48` | travel fraction (1/255) while returning home |
| `0x800A2F9C` | `3B808081` | `0.003921569f` | `func_1511575C` | `15115D10`/`15115D14` | travel fraction (1/255) while moving out or holding |
| `0x800A2FA0` | `3C8EFA35` | `0.017453292f` | `func_15115E0C` | `15115E18`/`15115E1C` | degrees to radians for `func_150AD780` |
| `0x800A2FA4` | `3C8EFA35` | `0.017453292f` | `func_15115E0C` | `15115E38`/`15115E3C` | degrees to radians for `func_150AD78C` |

`255.0f`, `4.0f` and `0.0f` need no rodata. The unit's other functions own no literal here.

The generated `game_142A70.o` has 0x10 bytes of `.rodata`, all payload in source order, with no alignment tail and no
data relocations. Both functions must own their literals: with only those of `func_1511575C` the object would end in 8
zero alignment bytes where the ROM holds the two degree factors. `config/game/us-rodata.ld` maps the pool as an INFO
section at `0x800A2F98` and asserts its 0x10-byte extent; `config/data/us.json` records the owner. The pool of
[game_142560](game_142560_float_constants.md) ends at `0x800A2F98` and that of `game_1435C0` starts at `0x800A2FA8`.
