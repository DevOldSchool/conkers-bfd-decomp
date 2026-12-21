# US game_1028F0 particle float constants

`func_150D54C8` accumulates a spawn counter while its owner is on low ground and, for each whole unit, emits a dust
particle on a random side of the owner with a randomised speed, size and spin. `func_150D5A6C` handles a hard landing:
it plays the impact sounds, traces the owner's last movement against the collision mesh and sprays two rounds of
fragments along the hit surface. Their raw HI16/LO16 pairs in `asm/nonmatchings/game_1028F0/func_150D54C8.s` and
`asm/nonmatchings/game_1028F0/func_150D5A6C.s` address 29 consecutive words in IDO's per-function literal order. The
checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds:

| Address | Word | Literal | Use |
| --- | --- | --- | --- |
| `0x800A0A3C` | `40400001` | 3.0000002f | `func_150D54C8` counter rate base |
| `0x800A0A40` | `3C8EFA35` | 0.017453292f | yaw degrees to radians |
| `0x800A0A44` | `403A0C4A` | 2.907f | speed range |
| `0x800A0A48` | `40C00001` | 6.0000005f | speed base |
| `0x800A0A4C` | `40C00001` | 6.0000005f | speed base (second load) |
| `0x800A0A50` | `3F10624E` | 0.564f | wind X drag |
| `0x800A0A54` | `4049FBE8` | 3.1560001f | vertical speed scale |
| `0x800A0A58` | `3F10624E` | 0.564f | wind Z drag |
| `0x800A0A5C` | `3E20C49C` | 0.157f | spin range |
| `0x800A0A60` | `C0071AA0` | -2.111f | spin base |
| `0x800A0A64` | `43C68000` | 397.0f | `func_150D5A6C` hit distance limit |
| `0x800A0A68` | `3C5844D0` | 0.0132f | first round speed range |
| `0x800A0A6C` | `3CF41F21` | 0.0298f | first round speed base |
| `0x800A0A70` | `443DC000` | 759.0f | first round spread |
| `0x800A0A74` | `4219C6A8` | 38.444f | first round spin X range |
| `0x800A0A78` | `C199C6A8` | -19.222f | first round spin X base |
| `0x800A0A7C` | `4219C6A8` | 38.444f | first round spin Z range |
| `0x800A0A80` | `C199C6A8` | -19.222f | first round spin Z base |
| `0x800A0A84` | `3F25E354` | 0.648f | first round fall range |
| `0x800A0A88` | `BFB2D0E6` | -1.3970001f | first round fall base |
| `0x800A0A8C` | `3CA3D70A` | 0.02f | second round speed range |
| `0x800A0A90` | `3BAA64C3` | 0.0052f | second round speed base |
| `0x800A0A94` | `4434C000` | 723.0f | second round spread |
| `0x800A0A98` | `4221CCCD` | 40.45f | second round spin X range |
| `0x800A0A9C` | `C1A1CCCD` | -20.225f | second round spin X base |
| `0x800A0AA0` | `4221CCCD` | 40.45f | second round spin Z range |
| `0x800A0AA4` | `C1A1CCCD` | -20.225f | second round spin Z base |
| `0x800A0AA8` | `3F20418A` | 0.62600005f | second round fall range |
| `0x800A0AAC` | `BF8B645B` | -1.0890001f | second round fall base |

The repeated words are separate literal slots in the reference assembly and in the generated object. The remaining
operands (8.0f, 1.0f, 35.0f, 180.0f, 0.5f, 111.0f, 364.0f, 50.0f, 1000.0f, 360.0f) are built with `lui`. With the
literals both functions are `CURRENT (0)`.

The generated `game_1028F0.o` has 0x80 bytes of `.rodata`: the 29 constants in ROM order and 12 zero assembler
padding bytes, with no data relocations. `config/game/us-rodata.ld` maps it as an INFO section at `0x800A0A3C` and
asserts a 0x74 extent, so `scripts/trim_game_rodata.py` drops the padding at compile time and the linked section ends
at `0x800A0AB0`; `config/data/us.json` records the owner. The padding cannot be kept: the ROM holds the extern
literals of the unit's later members from `0x800A0AB0` onwards (`3ECE5605` 0.40300003f, `3FA70A3E` 1.3050001f,
`449DE000` 1263.0f, ...), which `func_150D6434` and `func_150D64E8` read as `D_800A0AB0`..`D_800A0AC8` and the data
link copies from the ROM as a gap range. `func_150D5A6C` also copies the 12-byte block `0x800A0A30..0x800A0A3B`
(`0000006C 0000006D 0000006E`), which stays an extern read (`D_800A0A30`) ahead of this section; the words before it
end the [game_100810 spawn effect constants](game_100810_float_constants.md). No reference assembly, compiler flag or
verifier change is involved.
