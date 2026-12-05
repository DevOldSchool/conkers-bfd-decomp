# US game_EE710 footstep dust constants

`func_150C1260` drops a shadow and a decal under one of its owner's feet and spawns five to twelve dust particles. Its
raw HI16/LO16 pairs in `asm/nonmatchings/game_EE710/func_150C1260.s` address five words at `0x800A01D0..0x800A01E3`,
and no other reference function touches them. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds these big-endian words, and each one
round trips as the literal used in the C source:

| Address | Word | Literal |
| --- | --- | --- |
| `0x800A01D0` | `3ECCCCCD` | `0.4f` |
| `0x800A01D4` | `BF666666` | `-0.9f` |
| `0x800A01D8` | `3DCCCCCD` | `0.1f` |
| `0x800A01DC` | `3F666666` | `0.9f` |
| `0x800A01E0` | `400EB852` | `2.23f` |

`0x800A01E4..0x800A01EF` are zero, which matches IDO's 16-byte padding of the unit's `.rodata`. `0.5f`, `80.0f`,
`4.0f`, `2.0f`, `1.0f`, `18.0f`, `360.0f`, `25.0f` and `50.0f` are `lui` immediates and need no rodata.

The generated `game_EE710.o` has 0x20 bytes of `.rodata`: the five constants in this order and 12 zero alignment
bytes, with no data relocations. `config/game/us-rodata.ld` maps it as an INFO section at `0x800A01D0` with a 0x14
payload assertion; `config/data/us.json` records the owner. No reference assembly, compiler flag or verifier change
is involved.
