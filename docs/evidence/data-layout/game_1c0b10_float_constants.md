# US game_1C0B10 smoke packet constants

`func_15193660` fills a `func_15152520` particle packet. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_1C0B10/func_15193660.s` address the nine words 0x800A81C0..0x800A81E3;
no other reference function touches them. The checksum-validated US game-data archive (ROM
SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base 0x80082B20) holds
`C14DC28F 41CB0A3D 414672B1 40A13F7D 3F68ABC5 BF34FDF4 3E85A1CB 3FFAE148 3E9D2F1B` there:
exactly `-12.86f`, `25.38f`, `12.403001f`, `5.039f`, `0.908871f`, `-0.707f`, `0.261f`,
`1.96f` and `0.307f`. With `extern f32` symbols the body stopped at CURRENT 315 (the four
packet values kept in `$f0/$f2/$f12/$f14` were coloured in the wrong order); as literals the
function is `CURRENT (0)`.

The generated `game_1C0B10.o` has 0x24 payload bytes of `.rodata` (the nine constants in ROM
order, no data relocations) padded to a 0x30 object extent. `config/game/us-rodata.ld` maps
it as an INFO section at 0x800A81C0 with a 0x24 payload assertion; the zero tail is trimmed,
and the archive word at 0x800A81E4 (read by `func_151937F4` through `extern f32 D_800A81E4`)
and the later words used by `func_151938E4` and `func_151938FC` stay outside the mapping.
`config/data/us.json` records the owner. No reference assembly, compiler flag or verifier
change is involved.

## The ten words after the packet constants (2026-12-24)

The paragraphs above describe the first placement. The ten words that follow, `0x800A81E4`-`0x800A820C`, are now
literals as well. Each has one reader, a function of this unit; the words stand in the order of their functions
and, inside `func_151938FC`, in the order of use:

| Address | Word | Literal | Function | Load at |
| --- | --- | --- | --- | --- |
| `0x800A81E4` | `3E9F861A` | `0.31157f` | `func_151937F4` | `0x15193860` |
| `0x800A81E8` | `3ECDD2F2` | `0.402f` | `func_151938E4` | `0x151938E8` |
| `0x800A81EC` | `4101999A` | `8.1f` | `func_151938FC` | `0x15193960` |
| `0x800A81F0` | `3A83126F` | `0.001f` | `func_151938FC` | `0x15193B78` |
| `0x800A81F4` | `3C23D70A` | `0.01f` | `func_151938FC` | `0x15193BA0` |
| `0x800A81F8` | `3C23D70A` | `0.01f` | `func_151938FC` | `0x15193BD8` |
| `0x800A81FC` | `3A83126F` | `0.001f` | `func_151938FC` | `0x15193C04` |
| `0x800A8200` | `3F7B9E38` | `0.982883f` | `func_151938FC` | `0x15193C0C` |
| `0x800A8204` | `44E2C000` | `1814.0f` | `func_151938FC` | `0x15193C40` |
| `0x800A8208` | `3A83126F` | `0.001f` | `func_151938FC` | `0x15193C48` |

The unit stood among the units not converted because the plain literal form changed the code size: the source
had `func_150ADA68(); motion.speed = 340.0f * D_800A81F0;`, and `340.0f * 0.001f` folds into the single constant
`0.34f` (`3EAE147B`), so the multiply at `0x15193B7C` disappears (76 code words differ, the pool has `3EAE147B` at
`0x800A81F0`). The ROM calls `func_150ADA68` at `0x15193B64`, drops the result, and multiplies `340.0f` by the
`0.001f` word at run time. The statements around it scale a random value: `(func_150ADA68() * 1000.0f + -500.0f)
* 0.01f`, `(func_150ADA68() * 121.0f + -135.0f) * 0.001f`. Written the same way with a range of zero,
`(func_150ADA68() * 0.0f + 340.0f) * 0.001f`, the compiler removes the multiply by zero and the addition, keeps
the call and the run-time multiply, and the function compiles to the ROM's code. That form replaces the bare call.
It is not the only form that does: with the bare call kept, a local that holds `0.001f` or the base, and
`motion.speed = 340.0f; motion.speed *= 0.001f;`, give the same code. The range of zero is used because it accounts
for the dropped call and the unfolded product in one statement of the neighbours' form. `* 0`, `* 0.0`, a
block-scope local and `/ 1000.0f` do not give the ROM's code.

The object's `.rodata` is now `0x50` bytes: `0x4C` bytes equal to the ROM at `0x800A81C0`-`0x800A820C` and four
zero padding bytes, zero in the ROM too, up to `game_1C1150`'s placement at `0x800A8210`. The extent assertion is
`0x4C`. The equal constants of `func_151938FC` (`0.001f` three times, `0.01f` twice) are separate words in the
compiled object as in the ROM.

Measured on the object alone. No link, integrated build or report has run on this state.
