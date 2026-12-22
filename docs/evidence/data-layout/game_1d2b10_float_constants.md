# US game_1D2B10 effect float constants

Two functions of `game_1D2B10` share one eight-word literal pool at `0x800A8D80..0x800A8D9F`. Raw HI16/LO16 pairs
in `reference/game/us/asm/1A5660.s` and `1A5F70.s` address each word once, in the order the code first uses them; no
other reference function touches them. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds:

| Address | Word | Literal | Reader |
| --- | --- | --- | --- |
| `0x800A8D80` | `3F360B61` | `0.7111111f` | `func_151A5660` |
| `0x800A8D84` | `41B4CCCD` | `22.6f` | `func_151A5660` |
| `0x800A8D88` | `415C9375` | `13.786f` | `func_151A5660` |
| `0x800A8D8C` | `4267E042` | `57.969f` | `func_151A5660` |
| `0x800A8D90` | `422ADB23` | `42.714f` | `func_151A5660` |
| `0x800A8D94` | `42ED86A8` | `118.763f` | `func_151A5660` |
| `0x800A8D98` | `44A28000` | `1300.0f` | `func_151A6068` |
| `0x800A8D9C` | `4528C000` | `2700.0f` | `func_151A6068` |

`func_151A5660` accumulates a spawn budget for a region emitter and spawns particles inside the region's rotated
shape. `func_151A6068` spawns an effect for a triggered object and picks its scale as 2700 plus a random share of
1300. Both functions are `CURRENT (0)` with these literals.

The generated `game_1D2B10.o` has 0x20 bytes of `.rodata`, all of it payload, with no data relocations; no other
member of the unit emits rodata. `config/game/us-rodata.ld` maps it as an INFO section at `0x800A8D80` with a 0x20
extent assertion, and `config/data/us.json` records the owner. The range ends where the `game_1D3AB0` pool
starts, at `0x800A8DA0`.

The last two words were first read through extern symbols, when `func_151A6068` was in a separate unit. They start at
`0x800A8D98`, which is not 16-byte aligned, so they cannot start another object's pool; that is part of the
[evidence for merging the units](../boundaries/game/families/game_raw_pointer_selected_segments_extended.md#merged-object-at-0x1a56600x1a6600).
No reference assembly, compiler flag or verifier change is involved.
