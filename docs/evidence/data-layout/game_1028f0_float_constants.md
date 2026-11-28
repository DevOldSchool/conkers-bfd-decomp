# US game_1028F0 dust particle float constants

`func_150D54C8` accumulates a spawn counter while its owner is on low ground and, for each whole unit, emits a dust
particle on a random side of the owner with a randomised speed, size and spin. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_1028F0/func_150D54C8.s` address ten consecutive words in IDO's per-function literal order. The
checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds:

| Address | Word | Literal | Use |
| --- | --- | --- | --- |
| `0x800A0A3C` | `40400001` | 3.0000002f | counter rate base |
| `0x800A0A40` | `3C8EFA35` | 0.017453292f | yaw degrees to radians |
| `0x800A0A44` | `403A0C4A` | 2.907f | speed range |
| `0x800A0A48` | `40C00001` | 6.0000005f | speed base |
| `0x800A0A4C` | `40C00001` | 6.0000005f | speed base (second load) |
| `0x800A0A50` | `3F10624E` | 0.564f | wind X drag |
| `0x800A0A54` | `4049FBE8` | 3.1560001f | vertical speed scale |
| `0x800A0A58` | `3F10624E` | 0.564f | wind Z drag |
| `0x800A0A5C` | `3E20C49C` | 0.157f | spin range |
| `0x800A0A60` | `C0071AA0` | -2.111f | spin base |

The repeated words are separate literal slots in the reference assembly and in the generated object. The remaining
operands (8.0f, 1.0f, 35.0f, 180.0f, 0.5f, 111.0f, 364.0f) are built with `lui`. With the literals the function is
`CURRENT (0)`.

The generated `game_1028F0.o` has 0x30 bytes of `.rodata`: the ten constants in ROM order and 8 zero alignment bytes,
with no data relocations. `config/game/us-rodata.ld` maps it as an INFO section at `0x800A0A3C` with a 0x30 extent
assertion and a 0x28 payload; `config/data/us.json` records the owner. The neighbouring words belong to the raw member
`func_150D5A6C` of the same unit and stay extern reads: it copies the 12-byte block `0x800A0A30..0x800A0A3B`
(`0000006C 0000006D 0000006E`) and loads the literals from `0x800A0A64` onwards. The informational alignment bytes
`0x800A0A64..0x800A0A6B` do not describe ROM contents and only the payload is compared. The words before
`0x800A0A30` end the [game_100810 spawn effect constants](game_100810_float_constants.md). Converting
`func_150D5A6C`'s block to source data would place it ahead of these literals in the object and requires a
literal-pool split as described in [game rodata literal sub-pools](game_rodata_literal_sub_pools.md). No reference
assembly, compiler flag or verifier change is involved.
