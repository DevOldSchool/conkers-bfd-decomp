# US game_1E6260 float constants

The unit's `.rodata` is one literal pool at `0x800AA540..0x800AA567`, in
function order. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`)
holds these big-endian words, and each one round trips as the C literal:

| Address | Word | Literal | User |
| --- | --- | --- | --- |
| `0x800AA540` | `418A872B` | `17.316f` | `func_151B8DB0` oscillator amplitude |
| `0x800AA544` | `3DB43958` | `0.088f` | `func_151B8DB0` oscillator speed |
| `0x800AA548` | `40C90FDB` | `6.2831855f` | `func_151B8DB0` random phase scale |
| `0x800AA54C` | `422D3333` | `43.3f` | `func_151B8DB0` light extent |
| `0x800AA550` | `41F1999A` | `30.2f` | `func_151B8DB0` light extent |
| `0x800AA554` | `3E4CCCCD` | `0.2f` | `func_151B8DB0` light parameter |
| `0x800AA558` | `3F4CCCCD` | `0.8f` | `func_151B8DB0` light parameter |
| `0x800AA55C` | `3F19999A` | `0.6f` | `func_151B8DB0` light parameter |
| `0x800AA560` | `358637BD` | `0.000001f` | `func_151B8DB0` light parameter |
| `0x800AA564` | `3CBFB15B` | `0.0234f` | `func_151B9214` oscillator blend |

The raw HI16/LO16 pairs in `asm/nonmatchings/game_1E6260/func_151B8DB0.s` and
`func_151B9214.s` address exactly these words. `func_151B9214` loads its
constant once and uses it for both products. The words before `0x800AA540`
(`D_800AA4E0`, `D_800AA528`) stay extern tables; the following words belong
to other units. Constants that IDO builds with `lui` (`1.0f`, `0.25f`,
`100.0f`, `500.0f`) are not in the pool.

The generated `game_1E6260.o` has 0x30 bytes of `.rodata`: the 0x28-byte
payload and 8 zero alignment bytes, with no data relocations.
`config/game/us-rodata.ld` maps it as an INFO section at `0x800AA540` and
asserts the 0x28-byte payload; `config/data/us.json` records the owner. No
reference assembly, compiler flag or verifier change is involved.
