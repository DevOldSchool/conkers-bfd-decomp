# US game_19A8B0 particle lifetime constant

`func_151700D8` emits particles along the four edges of a quad. It addresses one word at `0x800A6E84`; no other
reference function reads it. The checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data
base `0x80082B20`) holds:

| Address | ROM word | C literal | HI16/LO16 pair | Use |
| --- | --- | --- | --- | --- |
| `0x800A6E84` | `4436C000` | `731.0f` | `1517025C`/`15170298` | base particle lifetime, scaled by the fifth argument |

`836.0f`, `143.0f`, `0.5f`, `1.0f` and `2.0f` need no rodata. The unit's other functions own no literal here. The word
must be the function's own literal: read through an extern, the function scores 6124.

The generated `game_19A8B0.o` has 0x10 bytes of `.rodata`: the 4-byte payload and 12 zero alignment bytes, with no data
relocations. `config/game/us-rodata.ld` maps the payload as an INFO section at `0x800A6E84` and asserts its 0x4-byte
extent; `config/data/us.json` records the owner. The ROM holds zero at `0x800A6E88` and `0x800A6E8C`, and the next
object is the vector table at `0x800A6E90` that `game_19E040` reads through an extern, so the last 4 alignment bytes
are not part of the placement.

The match also narrows the ninth parameter to `u8`: the ROM reads its argument home with `lbu 0x1B3($sp)`. The
prototypes in the callers, `game_981E0` (`func_1506E0EC`, `func_1506E2CC`) and `game_19EAB0` (`func_151717FC`), follow.
