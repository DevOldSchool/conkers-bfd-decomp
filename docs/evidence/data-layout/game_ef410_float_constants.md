# US game_EF410 emitter float constants

`func_150C2C00` spawns particles at random angles while a tracked position lies
outside a squared radius of `2500000.0f`. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_EF410/func_150C2C00.s` address the twenty words
`0x800A02C0..0x800A030F` in first-use order; no other reference function
touches them. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds
these big-endian words, and each round trips as the literal used in the C
source:

| Address | Word | Literal |
| --- | --- | --- |
| `0x800A02C0` | `3089705F` | `1.0e-09f` |
| `0x800A02C4` | `4C0B0985` | `36447764.0f` |
| `0x800A02C8` | `4A189680` | `2500000.0f` |
| `0x800A02CC` | `3D3851EC` | `0.045f` |
| `0x800A02D0` | `3F333333` | `0.7f` |
| `0x800A02D4` | `3ECCCCCD` | `0.4f` |
| `0x800A02D8` | `3F750B52` | `0.957204f` |
| `0x800A02DC` | `40BBB5CD` | `5.8659425f` |
| `0x800A02E0` | `3A83126F` | `0.001f` |
| `0x800A02E4` | `449FC000` | `1278.0f` |
| `0x800A02E8` | `4573C000` | `3900.0f` |
| `0x800A02EC` | `44F8E000` | `1991.0f` |
| `0x800A02F0` | `44F82000` | `1985.0f` |
| `0x800A02F4` | `41B4CCCD` | `22.6f` |
| `0x800A02F8` | `415C9375` | `13.786f` |
| `0x800A02FC` | `44BAA000` | `1493.0f` |
| `0x800A0300` | `453B8000` | `3000.0f` |
| `0x800A0304` | `4267E042` | `57.969f` |
| `0x800A0308` | `422ADB23` | `42.714f` |
| `0x800A030C` | `42ED86A8` | `118.763f` |

The `0.001f` scale is loaded once and reused for all three products, so it
occupies a single word. The preserved candidate read the pool through
`extern f32 D_800A02C0..D_800A030C`; the accepted source uses the literals and
reaches `CURRENT (0)`.

The generated `game_EF410.o` has exactly 0x50 bytes of `.rodata`: the twenty
constants, no alignment bytes and no data relocations; `func_150C3230`, the
other member, is still a `GLOBAL_ASM` placeholder and emits none.
`config/game/us-rodata.ld` maps it as an INFO section at `0x800A02C0` with a
0x50 extent assertion; `config/data/us.json` records the owner. The words from
`0x800A0310` belonged to `func_150C308C` and stayed extern reads; the words through
`0x800A02BF` stay extern reads of the unit's other matched functions. No
reference assembly, compiler flag or verifier change is involved.

## The unit's other 42 float words (2026-12-24)

The sections above describe the first placement. The words `0x800A0230`-`0x800A0294`, `0x800A02A0`-`0x800A02C0`,
`0x800A0310`-`0x800A0318` and `0x800A0320`-`0x800A033C` are literals of the unit's other functions now, one reading
function each, contiguous per function and in function order. All are plain replacements except `0x800A0268`, whose
address `func_150C2424` took to pass the word twice; with `8500.0f` in both arguments the function keeps the ROM's
code ([form](game_rodata_extern_float_literals.md#words-that-needed-another-source-form)).

| Object range | Address | Functions |
| --- | --- | --- |
| `0x0`-`0x64` | `0x800A0230` | `func_150C1F60`, `func_150C2290`, `func_150C2424`, `func_150C2558`, `func_150C2700`, `func_150C2804`, `func_150C2898` |
| `0x64`-`0xDC` | `0x800A02A0` | `func_150C29F0`, `func_150C2C00`, `func_150C308C` |
| `0xDC`-`0xF8` | `0x800A0320` | `func_150C3574`, `func_150C3994`, `func_150C3D5C` |

Zero words stand between the ranges up to a 16-byte address, so the unit holds more than one original object
([boundaries](../boundaries/game/game_object_seams.md)). It gets a split layout and no code boundary changes. The
object's `.rodata` is 0x100 bytes, the last eight of them alignment.
