# US game_1368C0 emitter tables and constants

`game_1368C0` defines the whole of `0x800A24B0`-`0x800A2698` (488 bytes): nine `const` tables and the
float literals of four of its functions. The compiled object has 0x1F0 bytes of `.rodata` with no
relocation: 0x1E8 bytes that equal the checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) word for word in ROM order,
and eight zero bytes of end-of-object padding. `config/game/us-rodata.ld` places the section whole at
`0x800A24B0` with a 0x1E8 extent assertion; `config/data/us.json` records the owner.

Only this unit's reference code addresses the range (`scripts/data_owners.py` reference map: every
referenced address in it is named by unit offset `0x109410` alone), and no word of the GAME data image
points into it.

## Tables, `0x800A24B0`-`0x800A2634`

| Address | Definition | Readers |
| --- | --- | --- |
| `0x800A24B0` | `const Vec3f gLineEmitterJointPoints[7]`, a line of seven points | `func_151094FC` |
| `0x800A2504` | `const f32 gLineEmitterWeights[7]`, six weights and their total | `func_151094FC`, `func_15109FB8` |
| `0x800A2520` | `const Vec3f gLineEmitterJointCorners[6]`, one more point per segment | `func_151094FC` |
| `0x800A2568` | `const Vec3f gLineEmitterObjectPoints[7]`, a second line | `func_15109FB8` |
| `0x800A25BC` | `const Vec3f gLineEmitterObjectCorners[6]`, its points per segment | `func_15109FB8` |
| `0x800A2604`, `0x800A2610`, `0x800A261C`, `0x800A2628` | `const Vec3f` each | `func_1510A40C` |

The bounds are the readers': both functions walk the six weights (the loop index stays below 6
because the seventh weight is their sum) and read rows `index` and `index + 1` of the line and row
`index` of the other table, so seven and six rows. The weights are the lengths of the six segments
of `gLineEmitterJointPoints` (five equal the rounded length exactly, the first is three units in the last place
below it) and the seventh (`43AFEE94`) is their single-precision sum taken in order, two units in
the last place below the sum of the exact lengths; `func_15109FB8` uses the same weights
for `gLineEmitterObjectPoints`, whose segments have other lengths. Each table ends where the next referenced
address begins, and the last ends at the unit's first literal.

The values are written as the shortest literal that rounds to the ROM word
(`sweep.shortest_f32_literal`). Seven words are one unit in the last place away from a short decimal
(`7.6670003f`, `-7.6670003f`, `78.600006f`, `102.00001f`, `99.00001f` in the tables, `-0.81500006f`
and `0.20400001f` among the literals). Products give all of them. In `gLineEmitterObjectPoints` and `gLineEmitterObjectCorners`
every y is a whole number times `0.451f` and every z a whole number times `0.6f` in single
precision: (15, -5), (24, 133), (17, 153), (0, 160), (-19, 153), (-24, 131), (-17, 0) for the
first and (39, 133), (24, 158), (-2, 170), (-23, 165), (-33, 135), (-30, 1) for the second; with
the initialisers written as those products (`15 * 0.451f`, `-5 * 0.6f`) the unit compiles to the
same code and bytes. The two literals are `-815.0f * 0.001f` and `204.0f * 0.001f`. The source
keeps the folded values, as the rest of the tree does.

Not defined: the eight zero bytes `0x800A24A8`-`0x800A24B0`, which pad the end of `game_135D00`'s
object to the 16-byte address, and the eight zero bytes `0x800A2698`-`0x800A26A0` that pad this
object's end.

## Literals, `0x800A2634`-`0x800A2698`

| Range | Function | Words |
| --- | --- | --- |
| `0x800A2634`-`0x800A2650` | `func_15109848` | 7 |
| `0x800A2650`-`0x800A2684` | `func_15109C20` | 13 |
| `0x800A2684`-`0x800A268C` | `func_1510A344` | 2 |
| `0x800A268C`-`0x800A2698` | `func_1510A40C` | 3 (owned before) |

The first 22 words were read through `extern f32 D_800A2634`..`D_800A2688` and are float literals
now. The words stand in function order and, inside each function, in order of use.
`func_15109C20` holds `0.001f` four times and `24546.0f` and `-12273.0f` twice each; the object
emits one word per use there, as the ROM has them.

`func_15109848` and `func_1510A344` compile to the ROM's code with the literals put in place of the
symbols. `func_15109C20` does not in that form: with all three constants of

```c
size = (func_150ADA68() * 3522.0f + 4599.0f) * 0.000001f;
burst.width = size;
burst.height = size;
```

written as literals the frame is 176 bytes where the ROM has 168 (every stack offset moves by 8;
no other instruction changes), while any one of the three left as a symbol gives 168. The function
is written

```c
size = func_150ADA68();
burst.width = burst.height = (size * 3522.0f + 4599.0f) * 0.000001f;
```

which compiles to the ROM's code and the ROM's pool and keeps the `(random * range + base) * scale`
shape of the function's other statements. The ROM fixes a first-declared four-byte local and one
chained store, not where the expression is cut: `size = func_150ADA68() * 3522.0f + 4599.0f;` with
`size * 0.000001f` stored, and `size = func_150ADA68() * 3522.0f;` with
`(size + 4599.0f) * 0.000001f` stored, give the same code. Every form in which `size` holds the
final value does not. Other forms tried: the chained store of the whole
expression without the local gives a 168-byte frame but moves every local by 4; the same store in
the other order and `burst.height = burst.width`, also without the local, give 168 and were not
compared further; `size` scaled in a second statement (`size *= 0.000001f`) and a chained store
through `size` give 176.

## Checks

Per object, no link: all eight functions of the unit equal the ROM's code with every relocation
resolved at the placements, the `.rodata` equals the ROM at `0x800A24B0` and the `.data` at
`0x80088C60` (`romcheck`). The code rules count 8 functions, 4 matched under the rules and 4
`MATCH-PENDING`, as before.
