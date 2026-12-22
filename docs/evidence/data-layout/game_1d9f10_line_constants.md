# US game_1D9F10 line id table and motion constants

The unit owns one `.rodata` pool at `0x800A9270..0x800A9297`: the two object ids that `func_151AE590` searches,
then the literals of three functions in function order. The checksum-validated US game-data archive (ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds:

| Address | Word | Constant | Function and use |
| --- | --- | --- | --- |
| `0x800A9270` | `0000002F 0000004E` | `{ 0x2F, 0x4E }` | `func_151AE590`, the two line object ids `func_151ACBD4` allocates |
| `0x800A9278` | `3FF33333` | 1.9f | `func_151AD174`, scales the rider's swing speed |
| `0x800A927C` | `3F666666` | 0.9f | `func_151AD174`, decays the release force at `+0x4C` |
| `0x800A9280` | `3F75C28F` | 0.96f | `func_151AD174`, damps each point's velocity |
| `0x800A9284` | `448FC000` | 1150.0f | `func_151AD174`, x limit when `D_800BE9F0` is `0x39` |
| `0x800A9288` | `3FF3D70A 3D70A3D7` | 1.24 (double) | `func_151AD174`, pull toward the neighbouring points |
| `0x800A9290` | `461C4000` | 10000.0f | `func_151AE0E4`, squared attach distance |
| `0x800A9294` | `3F63D70A` | 0.89f | `func_151AE264`, scales the rider's speed on release |

`func_151AD174` loads its words through `%hi`/`%lo` pairs from `0x151AD1F8` to `0x151AD4A0`; the 1.24 load is an
`ldc1`, so the constant is a double. No reference assembly outside `func_151AD174` reads its five words. The table is a
`const` definition and the rest are source literals; `func_151AE0E4`, `func_151AE264` and `func_151AE590` read the same
words through externs before this pool was placed.

The generated `game_1D9F10.o` has 0x30 bytes of `.rodata`: these 0x28 bytes and 8 zero assembler padding bytes, with no
data relocations. `config/game/us-rodata.ld` maps it as an INFO section at `0x800A9270` and asserts the 0x28 payload, so
`scripts/trim_game_rodata.py` drops the padding at compile time; the ROM is zero there too (`0x800A9298..0x800A929F`).
`config/data/us.json` records the owner. The words before the pool (`0x800A9268..0x800A926F`) are zero, and the pointers
of the emitter records at `0x8008FA70` start at `0x800A92A0` (see [game unit data](game_unit_data.md)). No reference
assembly, compiler flag or verifier change is involved.
