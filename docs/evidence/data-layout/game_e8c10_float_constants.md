# US game_E8C10 particle float constants

`func_150BCBBC` randomly spawns at most one debris particle around an object of
kind `0x20`. The raw function loads five float constants through one HI16/LO16 pair
each: `D_8009FEE4` for the initial particle scale and two `0.03f * rand + 0.01f`
size draws inside the spawn loop (`D_8009FEE8`/`D_8009FEEC`,
`D_8009FEF0`/`D_8009FEF4`).

With `extern f32` symbols IDO hoists the loop-invariant loads out of the loop
and the register allocation diverges (CURRENT 60 at best). Writing the
constants as C literals gives each use its own function-local pool entry, as
IDO emits for repeated literals, and reproduces the raw schedule exactly.

The checksum-validated US game-data archive (game-data base 0x80082B20)
contains big-endian `3E99999A 3CF5C28F 3C23D70A 3CF5C28F 3C23D70A` at
0x8009FEE4, exactly the literals `0.3f`, `0.03f`, `0.01f`, `0.03f`, `0.01f`.

The generated `build/us/src/game/game_E8C10.o` has a 32-byte `.rodata` section:
the same 20 payload bytes followed by 12 zero alignment bytes, with no data
relocations. The neighbouring ROM words (0x8009FEE0 `BFCCCCCD`, 0x8009FEF8
`3F8CCCCD`) belong to other functions still referenced through externs or
assembly and stay outside this mapping's owned payload.

The INFO mapping in `config/game/us-rodata.ld` places the section at
`0x8009FEE4` with `SUBALIGN(4)`, a 0x20 size assertion and a 0x14 payload-size
symbol, so the existing verifier compares every payload byte with the ROM and
checks that the alignment bytes are zero. `config/data/us.json` records the
`.rodata` owner. The function reached full registered CURRENT (0) with focused
layout, progress and whitespace checks; the clean verify-batch result is
recorded with the commit that adds this mapping. No reference assembly,
compiler flag or verifier changes are involved.

## Spray constants (func_150BC488)

`func_150BC488`, the member before `func_150BCBBC` in text order, loads ten
literals in first-use order: `0.4f`, `0.05f`, `0.04f`, `0.02f`, `0.04f`,
`0.02f`, `0.2f`, `1.6f`, `0.6f` and `-1.6f` (repeated values are separate
words, one per use). As externs IDO schedules their loads differently; as
literals the function reaches CURRENT (0). The checksum-validated archive
holds big-endian `3ECCCCCD 3D4CCCCD 3D23D70A 3CA3D70A 3D23D70A 3CA3D70A
3E4CCCCD 3FCCCCCD 3F19999A BFCCCCCD` at 0x8009FEBC..0x8009FEE3, immediately
before the 0x8009FEE4 words above. The mapping now starts at 0x8009FEBC: the
object `.rodata` is 0x40 bytes, 0x3C of payload and 4 zero alignment bytes.

## Burst constants (func_150BBB5C)

`func_150BBB5C`, the member before `func_150BC488` in text order, loads five
pooled literals in first-use order: `0.4f`, `0.03f`, `0.2f`, `0.6f` and
`-1.6f` (its other float constants are materialised with `lui`). As literals
the function reaches CURRENT (0). The checksum-validated archive holds
big-endian `3ECCCCCD 3CF5C28F 3E4CCCCD 3F19999A BFCCCCCD` at
0x8009FEA8..0x8009FEBB, immediately before the 0x8009FEBC words above. The
neighbouring word at 0x8009FEA4 (`3E4CCCCD`) is still referenced by
`func_150BB760` through `D_8009FEA4` and stays outside the mapping. The mapping
now starts at 0x8009FEA8: the object `.rodata` is 0x50 bytes of payload
(0x8009FEA8..0x8009FEF7) with no alignment padding, and the size assertion is
0x50. `config/data/us.json` records the owner at the new start.

## Whole-unit pool (func_150BB760, func_150BCFB8, func_150BD070)

`func_150BD070` copies a two-byte `const u8` initializer (`0x4C 0x4D`) to its
frame with `lhu`/`sh` and loads sixteen pooled float literals in first-use
order: `-22.733002f`, `45.466003f`, `0.24700001f`, `0.20300001f`,
`21.800001f`, `30.2f`, `1.1290001f`, `-1.909f`, `1.012537f`, `0.917015f`,
`45.600002f`, `1262.0f`, `755.0f`, `18.800001f`, `0.559f`, `-0.777f` (the
shortest spellings that round to the ROM words; the short decimals round one
ulp lower). IDO emits the aggregate initializer at the start of the object
`.rodata`, ahead of every function's literal pool, so the unit owns
0x8009FE90 onward. With `func_150BB760`'s five literals (`0.05f`, `0.01f`,
`0.05f`, `0.01f`, `0.2f`) and `func_150BCFB8`'s `1.1f` written as literals
too (both stay byte-identical), the object `.rodata` is
`4C4D0000 3D4CCCCD 3C23D70A 3D4CCCCD 3C23D70A 3E4CCCCD`, the 0x50 bytes
above, `3F8CCCCD`, then `C1B5DD30 4235DD30 3E7CED92 3E4FDF3C 41AE6667
41F1999A 3F908313 BFF45A1D 3F819AD0 3F6AC17F 42366667 449DC000 443CC000
41966667 3F0F1AA0 BF46E979` and one zero alignment word: 0xB0 bytes matching
the checksum-validated archive at 0x8009FE90..0x8009FF3F. The mapping now
starts at 0x8009FE90 with a 0xB0 size assertion; `config/data/us.json`
records the owner at the new start.
