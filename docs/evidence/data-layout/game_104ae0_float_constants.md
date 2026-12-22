# US game_104AE0 actor follow constants

`func_150D7928` is the only function of the unit that reads literals from game rodata. It reads the seven consecutive
words at `0x800A0AF0..0x800A0B0B`, each once, through one HI16/LO16 pair, in the order of the literals in the source. The
checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds:

| Address | ROM word | C literal | Use (LO16 instruction) |
| --- | --- | --- | --- |
| `0x800A0AF0` | `3EE66666` | `0.45f` | turn offset from the followed actor's `unk_54` (`150D7A50`) |
| `0x800A0AF4` | `3FACCCCD` | `1.35f` | minimum speed from the followed actor's `unk_44` (`150D7B04`) |
| `0x800A0AF8` | `3F4CCCCD` | `0.8f` | turn offset when not following (`150D7C50`) |
| `0x800A0AFC` | `BF8CCCCD` | `-1.1f` | fifth argument of `func_15058EA4` (`150D7DF0`) |
| `0x800A0B00` | `3D4CCCCD` | `0.05f` | `unk_150` step up to 1 (`150D8034`) |
| `0x800A0B04` | `3F333333` | `0.7f` | `unk_C4` scale for `unk_C8` (`150D8104`) |
| `0x800A0B08` | `3E4CCCCD` | `0.2f` | speed threshold for the movement sound (`150D81A0`) |

The function's other float constants need no rodata.

The generated `game_104AE0.o` has 0x20 bytes of `.rodata`: the 0x1C-byte payload and one zero alignment word, with no
data relocations. The ROM word at `0x800A0B0C` is also zero. `config/game/us-rodata.ld` maps the pool as an INFO section
at `0x800A0AF0` and asserts its 0x1C-byte extent; `config/data/us.json` records the owner. The pool of `game_1045D0`
ends at `0x800A0AEB`, before a zero word, and that of `game_105760` starts at `0x800A0B10`. The unit's `.data` is
described in [game_unit_data.md](game_unit_data.md).
