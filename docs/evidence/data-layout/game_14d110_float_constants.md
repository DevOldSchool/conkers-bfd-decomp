# US game_14D110 camera turn constants

Three functions of the unit read 39 consecutive words at `0x800A3380..0x800A341B`. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds the words below, each reached through one
HI16/LO16 pair. The words follow the order of the literals in the source, one word per use, so equal values repeat.

| Addresses | ROM words | C literals | Function | Use |
| --- | --- | --- | --- | --- |
| `0x800A3380` | `3C8EFA35` | `0.017453292f` | `func_1511FC60` | degrees to radians (LO16 at `15120098`) |
| `0x800A3384`, `0x800A3388` | `3F99999A` `3F2AAA9F` | `1.2f`, `0.666666f` | `func_1511FC60` | distance limit scales (`151200D0`, `151200E8`) |
| `0x800A338C` | `C61C4000` | `-10000.0f` | `func_15120158` | floor probe depth (`151201A4`) |
| `0x800A3390` | `3B3B3EE7` | `0.0028571428f` | `func_15120158` | pitch scale, 1/350 (`151202A8`) |
| `0x800A3394..0x800A339C` | `3C8EFA35` x3 | `0.017453292f` | `func_15120158` | degrees to radians, mode 1 (`15120420`, `1512044C`, `151204F4`) |
| `0x800A33A0` | `3C23D70A` | `0.01f` | `func_15120158` | angle error compare (`15120530`) |
| `0x800A33A4` | `3C8EFA35` | `0.017453292f` | `func_15120158` | degrees to radians, mode 1 (`1512069C`) |
| `0x800A33A8`, `0x800A33AC` | `3C51B717` `3CCCCCCD` | `0.0128f`, `0.025f` | `func_15120158` | stick speeds (`151206CC`, `151206D4`) |
| `0x800A33B0` | `3C8EFA35` | `0.017453292f` | `func_15120158` | degrees to radians, mode 2 (`15120724`) |
| `0x800A33B4` | `3EB33333` | `0.35f` | `func_15120158` | actor angle scale (`1512098C`) |
| `0x800A33B8`, `0x800A33BC` | `3F8CA000` x2 | `1.0986328f` | `func_15120158` | model pitch scale (`15120AC4`, `15120B0C`) |
| `0x800A33C0..0x800A33CC` | `41035C29` x4 | `8.21f` | `func_15120158` | easing rate (`15120D70`, `15120DA4`, `15120DD0`, `15120DFC`) |
| `0x800A33D0`, `0x800A33D4` | `40E9999A` x2 | `7.3f` | `func_15120158` | easing rate (`15120E30`, `15120E60`) |
| `0x800A33D8`, `0x800A33DC` | `3C8EFA35` x2 | `0.017453292f` | `func_15120158` | degrees to radians for reach and rise (`15120F70`, `15120F94`) |
| `0x800A33E0..0x800A33F4` | `3C8EFA35` `40490FDB`, three times | `0.017453292f`, `3.1415927f` | `func_15120158` | eye position angles (`15120FC8` to `15121040`) |
| `0x800A33F8` | `3D4CCCCD` | `0.05f` | `func_15120158` | angle error limit, mode 3 (`151211FC`) |
| `0x800A33FC` | `3C8EFA35` | `0.017453292f` | `func_15120158` | degrees to radians, all modes (`15121250`) |
| `0x800A3400`, `0x800A3404` | `3FC90FDB` x2 | `1.5707964f` | `func_15120158` | quarter turn for the side shift (`151212D0`, `151212F0`) |
| `0x800A3408` | `3C8EFA35` | `0.017453292f` | `func_15121490` | degrees to radians (`15121524`) |
| `0x800A340C..0x800A3418` | `BC8EFA35` x4 | `-0.017453292f` | `func_15121490` | negated yaw and pitch (`15121628`, `15121648`, `15121678`, `15121698`) |

The unit's other two functions own no literal here, and its remaining float constants need no rodata.

The generated `game_14D110.o` has 0xA0 bytes of `.rodata`: the 0x9C-byte payload and one zero alignment word, with no
data relocations. The ROM word at `0x800A341C` is also zero. `config/game/us-rodata.ld` maps the pool as an INFO section
at `0x800A3380` and asserts its 0x9C-byte extent; `config/data/us.json` records the owner. The pool of `game_14C3F0`
is the word at `0x800A3378`, and that of [game_14EE80](game_14ee80_float_constants.md) starts at `0x800A3420`.
