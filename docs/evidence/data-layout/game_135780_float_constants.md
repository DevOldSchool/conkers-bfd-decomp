# US game_135780 emitter and timer constants

## func_151082D0 emitter constants

`func_151082D0` advances an emitter's spawn accumulator and emits particles while it exceeds one. Its raw
HI16/LO16 pairs in `asm/nonmatchings/game_135780/func_151082D0.s` address the four words directly before the timer
pool, in IDO's per-function literal order:

| Address | Word | Literal | Use |
| --- | --- | --- | --- |
| `0x800A2450` | `3CF5C290` | 0.030000001f | base accumulator rate |
| `0x800A2454` | `3C23D70B` | 0.010000001f | random accumulator rate |
| `0x800A2458` | `3E19999A` | 0.15f | link size factor (loaded once before the loop into `$f28`) |
| `0x800A245C` | `40490FDB` | 3.1415927f | spawn angle scale |

The other constants (1.0, 0.5, 20.0, 30.0, 500.0, 600.0, 2.0 and 0.0) are built with `lui`/`mtc1` or `add.s`
and add no rodata. As extern floats the four words are promoted to saved registers and the frame grows to 0x110;
as literals the function is `CURRENT (0)`.

## func_15108658 timer constants

`func_15108658` updates an effect's timer state. The raw function loads two
per-function rodata literals through HI16/LO16 pairs:

| Address | Word | Literal | Use |
| --- | --- | --- | --- |
| `0x800A2460` | `3FC95811` | 1.5730001f | fade margin at both ends of the 11-unit countdown (loaded once, compared twice) |
| `0x800A2464` | `3D50E561` | 0.051000003f | chance of starting the countdown |

The function's other constants (11 and 0) are built with `lui` or `mtc1` and add no rodata. With extern symbols the
deferred body scored CURRENT 1491; as literals the function is `CURRENT (0)`.

## Placement

The words were read from the checksum-validated US ROM (normalized SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`) with `build/us/manual-attempts/nov02/lit.py`. The generated
`game_135780.o` has rodata `3cf5c2903c23d70b3e19999a40490fdb3fc958113d50e5610000000000000000`: the four
`func_151082D0` words, the two `func_15108658` words and eight zero alignment bytes, with no data relocations. The
ROM words at `0x800A2468` and `0x800A246C` are also zero. `config/game/us-rodata.ld` maps the section at
`0x800A2450` as informational data with `SUBALIGN(4)` and asserts the 0x18 payload extent; the preceding
[game_1355D0 pool](game_1355d0_float_constants.md) ends at `0x800A2448`. `config/data/us.json` records the owner.
Focused matching, source-unit integration and clean batch verification remain separate required checks.
