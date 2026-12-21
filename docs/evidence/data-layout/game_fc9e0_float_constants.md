# US game_FC9E0 burst spawn constants

`func_150CF800` advances its owner's rise phase and, when the phase reaches 1, spawns two to five particles. Its raw
HI16/LO16 pairs in `asm/nonmatchings/game_FC9E0/func_150CF800.s` address six words at `0x800A0860..0x800A0877`, and
no other reference function touches them. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds these big-endian words, and each one
round trips as the literal used in the C source:

| Address | Word | Literal |
| --- | --- | --- |
| `0x800A0860` | `3E428F5D` | `0.19000001f` |
| `0x800A0864` | `3FD99999` | `1.6999999f` |
| `0x800A0868` | `3FE51EB8` | `1.79f` |
| `0x800A086C` | `3ECED917` | `0.404f` |
| `0x800A0870` | `3EAA7EFA` | `0.333f` |
| `0x800A0874` | `40490FDB` | `3.1415927f` |

The four loop constants sit in the order IDO hoists them out of the spawn loop. `1.0f`, `15.0f`, `2.5f`, `-17.5f` and
`72.0f` are `lui` immediates and need no rodata. The next word, `0x800A0878` (`0.3f`), is read by `game_FD110` through an extern.

The generated `game_FC9E0.o` has 0x20 bytes of `.rodata`: the six constants in this order and 8 zero alignment bytes,
with no data relocations. `config/game/us-rodata.ld` maps it as an INFO section at `0x800A0860` with a 0x18 payload
assertion (the zero tail is trimmed by `scripts/trim_game_rodata.py`); `config/data/us.json` records the owner. No
reference assembly, compiler flag or verifier change is involved.
