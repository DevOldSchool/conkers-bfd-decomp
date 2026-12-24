# US game_14EE80 camera bounds constants

`func_151219D0` frames the camera around every active actor. It seeds the
running X and Z minima with `D_800A3420` and the maxima with `D_800A3424`,
per-function rodata literals reached through HI16/LO16 pairs.

| Address | Word | Value |
| --- | --- | --- |
| `0x800A3420` | `461C4000` | 10000.0f |
| `0x800A3424` | `C61C4000` | -10000.0f |

The words were read from the checksum-validated US ROM (normalized SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`) using `rom_game_data` from
`scripts/verify_game_rodata.py` (game-data base `0x80082B20`). Writing the
seeds as literals reproduces the raw function (CURRENT 0). The other constants
in the function (0.5, 150, 300, 100 and 2) are built with `lui` and add no
rodata, so the generated `game_14EE80.o` has rodata
`461c4000c61c40000000000000000000`: eight payload bytes followed by eight zero
alignment bytes, with no data relocations. The ROM words at `0x800A3428` and
`0x800A342C` are also zero.

The preceding pool (`0x800A3380` to `0x800A341B`, then a zero word) belongs to
[game_14D110](game_14d110_float_constants.md). `D_800A3430` (`3C8EFA35`), read by the matched
`func_15121C00` in this source file, stayed an external reference until
2026-12-24 ([below](#the-second-literal-2026-12-24)) and is not owned by this mapping; the zero words between the two show it starts a
separate 16-byte-aligned section rather than continuing this object's pool.

The mapping in `config/game/us-rodata.ld` places this section at `0x800A3420`
as informational data with `SUBALIGN(4)`, an exact 16-byte size assertion and
an 8-byte payload-size symbol. The existing verifier compares every payload
byte with the ROM and checks that the alignment bytes are zero. Focused
matching, source-unit integration and clean batch verification remain separate
required checks.

## The second literal (2026-12-24)

`func_15121C00` multiplies `field_37C` by the word at `0x800A3430`, `3C8EFA35` (`0.017453292f`, degrees to
radians). Only this function's HI16/LO16 pair names the word in the reference assembly. Written as a literal it
leaves the function's code as the ROM has it, and the object's `.rodata` becomes
`461c4000 c61c4000 3c8efa35 00000000`: the three words in one run. The ROM has eight zero bytes between the second
and the third (`0x800A3428`-`0x800A342F`), and the third starts on a 16-byte address, which is what two objects
give and one does not. The unit therefore holds two original objects, `func_151219D0` in the first and
`func_15121C00` in the second; this does not show to which of them `func_15121C64`, the unit's last function,
belongs (it has no `.rodata`). No unit boundary is changed. The unit has a split layout instead of the whole
mapping described above: `.rodata.14ee80_0` at `0x800A3420` (8 bytes) and `.rodata.14ee80_8` at `0x800A3430`
(4 bytes), each with a base symbol and an extent assertion in `config/game/us-rodata.ld`
([placements](game_rodata_literal_sub_pools.md)). The zero bytes `0x800A3428`-`0x800A342F` and
`0x800A3434`-`0x800A343F` are read by no code and are not defined.

Measured on the compiled object alone: the code of the three functions with every relocation resolved at the two
placements, and both pieces, equal the ROM. No link has run on it.
