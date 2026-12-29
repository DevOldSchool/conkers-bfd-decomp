# US game_476D0 view angle constants

`func_1501B0A0` converts two view scales to half-angles in radians and two
arctangent results back to full angles in degrees. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_476D0/func_1501B0A0.s` address three words at
`0x800968F4..0x800968FF` (`1501B0A4`/`1501B0A8`, `1501B18C`/`1501B190` and
`1501B1D8`/`1501B1DC`; unit text offsets 0xE84/0xE88, 0xF6C/0xF70 and
0xFB8/0xFBC). No other reference function touches them; `func_1501B22C` owns
the two words after them (below). The checksum-validated
US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base
`0x80082B20`) holds these big-endian words, and each round trips as the literal
used in the C source:

| Address | Word | Literal |
| --- | --- | --- |
| `0x800968F4` | `3C0EFA35` | `0.008726646f` (pi / 360) |
| `0x800968F8` | `42E52EE0` | `114.59155f` (360 / pi) |
| `0x800968FC` | `42E52EE0` | `114.59155f` |
| `0x80096900` | `3C8EFA35` | `0.017453292f` (pi / 180) |
| `0x80096904` | `3C8EFA35` | `0.017453292f` |

`func_1501B0A0` uses each of its literals twice. The compiled object holds
`0.008726646f` once (both uses share the one load at 0xE84/0xE88) and
`114.59155f` twice (one load per use, with calls in between), which is the ROM
layout. With `extern f32 D_800968F4/F8/FC` the same body scores CURRENT 275:
the first load is scheduled after the prologue stores instead of directly after
`addiu sp`. As literals the function is `CURRENT (0)`.

`func_1501B22C` builds two view rotation rows from half the view angles. Its
raw HI16/LO16 pairs in `asm/nonmatchings/game_476D0/func_1501B22C.s` address
`0x80096900` and `0x80096904`, the two words directly after the three above;
no other reference function touches them. The source converts each half-angle
with `0.017453292f` once per `cos`/`sin` call (four uses); the compiler shares
the product within each pair, so the object holds the literal twice, one per
axis, in ROM order. With `extern f32 D_80096900/D_80096904` the body does not
match; as literals the function is `CURRENT (0)`.

`func_1501A8C0` sets a view's two field-of-view values and converts their halves to radians. Its
raw HI16/LO16 pairs address the four words `0x800968E4`-`0x800968F4`, directly before the five above;
the reference map names no other unit for them, and no other function of this unit reads them.

| Address | Word | Literal |
| --- | --- | --- |
| `0x800968E4` | `42CE0A3D` | `103.02f` |
| `0x800968E8` | `42726666` | `60.6f` |
| `0x800968EC` | `3C8EFA35` | `0.017453292f` (pi / 180) |
| `0x800968F0` | `3C8EFA35` | `0.017453292f` |

The source read them through `extern f32 D_800968E4`..`D_800968F0`. With the four literals in place
of the symbols the function keeps the ROM's code, and the object emits `0.017453292f` once per use,
as the ROM has it. The words stand in order of use and before the literals of `func_1501B0A0` and
`func_1501B22C`, which follow `func_1501A8C0` in the source.

`func_1501A220`, the unit's first function, multiplies by the word at `0x800968E0` (`3F4CCCCD`,
`0.8f`), which stands directly before these. It read it through `extern f32 D_800968E0` until
the form at the end of this section was found: with the literal `0.8f` in place of the symbol the function does not
keep the ROM's code. The ROM holds the product in
`$f2` (`mul.s $f2,$f0,$f10; trunc.w.s $f16,$f2`); the literal form computes it in `$f16` and
shifts the registers of the five float instructions after it (seven words differ, no other
change). Three spellings were compiled, all with that result: the literal in place of the symbol;
the product kept in the local and converted twice,
`(f32)((s32)scaled - ((s32)scaled % 4)) / temp_fv0`; and the product written out twice without the
local.

The word is not defined as a const object either: a scratch `const f32 D_800968E0 = 0.8f;` before
the functions leaves the function's code as it is, but the compiler puts a const scalar in `.data`
(the object then has 0x10 bytes of `.data` and no such word in `.rodata`).

A second pass compiled twelve spellings of the literal form (the literal on either side, `*=`, the
local reassigned, `(f32)0.8`, block-scope declarations with and without initialisers, a nested
block, a chained assignment, an integer quotient): each differs in the same seven words, the
nested block in eleven. A one-element `const` array differs in one word (the operands of `mul.s`
are exchanged). A `const` struct that holds the one value gives the ROM's code and bytes, which
shows that the word behaves as an object at the head of the object's `.rodata`; a struct around
one scalar is not a form the source is likely to have had, and it is not used.

The form in use has no local for `gTwoPlayerLayoutWidth - 2.0f`: the expression is written in the product and in the quotient,
the compiler computes it once, and the function compiles to the ROM's code with `0.8f` ([form](game_rodata_extern_float_literals.md#words-that-needed-another-source-form)). The word is the
unit's first literal.

The generated `game_476D0.o` has 0x30 bytes of `.rodata`: the ten constants in this order and 8
zero alignment bytes, with no data relocations. `config/game/us-rodata.ld` maps it as an INFO
section at `0x800968E0` with a 0x28 extent assertion; `config/data/us.json` records the owner. Only
the 0x28 payload bytes are claimed: the ROM words at `0x80096908..0x8009690F` are zero, and
`0x80096910` holds `3DCCCCCD` (`0.1f`), which belongs to the next unit (`func_1501B320` in
`game_487D0` loads it with the HI16/LO16 pair at `1501B374`/`1501B378`). No reference assembly, compiler flag or verifier change is
involved.

Checked per object, no link: all eleven functions of the unit equal the ROM's code with every
relocation resolved at the placement, and the `.rodata` equals the ROM at `0x800968E0`
(`romcheck`).
