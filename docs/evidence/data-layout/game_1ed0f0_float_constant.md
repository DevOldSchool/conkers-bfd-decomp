# US game_1ED0F0 literal pool

`func_151C0698`, `func_151C196C` and `func_151C1D5C` own one contiguous literal pool at
`0x800AA99C..0x800AA9C7` in the checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`). The raw HI16/LO16 pairs in
`asm/nonmatchings/game_1ED0F0/func_151C0698.s` address `D_800AA99C..D_800AA9BC`; `func_151C196C` reads
`0x800AA9C0`; `func_151C1D5C` (`151C1DD0`/`151C1DD4`) reads `0x800AA9C4`. No other reference function touches
these words.

| Address | Word | Literal | Function |
| --- | --- | --- | --- |
| `0x800AA99C` | `3C8EFA35` | `0.017453292f` | `func_151C0698` |
| `0x800AA9A0` | `3A83126F` | `0.001f` | `func_151C0698` |
| `0x800AA9A4` | `3D408313` | `0.047000002f` | `func_151C0698` |
| `0x800AA9A8` | `3BA3D70A` | `0.005f` | `func_151C0698` |
| `0x800AA9AC` | `3BA3D70A` | `0.005f` | `func_151C0698` |
| `0x800AA9B0` | `3F8126EA` | `1.0090001f` | `func_151C0698` |
| `0x800AA9B4` | `4000D4FE` | `2.013f` | `func_151C0698` |
| `0x800AA9B8` | `44164000` | `601.0f` | `func_151C0698` |
| `0x800AA9BC` | `44164000` | `601.0f` | `func_151C0698` |
| `0x800AA9C0` | `459C4000` | `5000.0f` | `func_151C196C` |
| `0x800AA9C4` | `3DCCCCCD` | `0.1f` | `func_151C1D5C` |

IDO emits each function's literals in source order without merging duplicates, so the generated
`game_1ED0F0.o` `.rodata` holds exactly these eleven words followed by four zero alignment bytes, with no data
relocations. `config/game/us-rodata.ld` maps it as an INFO section at `0x800AA99C` with a 0x2C payload
assertion; `config/data/us.json` records the owner. The alignment word `0x800AA9C8` is zero in the ROM.
`func_151C196C` now spells `5000.0f` as a literal instead of an extern read of `D_800AA9C0`; its instruction
words are identical and only the relocation target changes from the symbol to the unit's `.rodata`.

`func_151C1D5C` declares its ninth parameter `s8` and passes it straight on to `func_15081690`. The file-local
prototype used by the matched caller `func_151C196C` says `s8` as well.
