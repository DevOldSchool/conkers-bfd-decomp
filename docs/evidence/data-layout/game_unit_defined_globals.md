# US GAME unit-defined globals

[Data and section layout](README.md) · [Evidence index](../README.md)

Reviewed manifest: `config/game/us-defined-globals.json`. Tool:
`scripts/game_defined_globals.py`. Tests: `tests/test_game_defined_globals.py`.

## What the assembly shows

Several GAME functions store to neighbouring words or bytes of one global
through a single `lui $at`:

| Function | Unit | Shared `lui` | Stores through it |
| --- | --- | --- | --- |
| `func_151DD970` | `game_20AE20` | `0x151DD988` | `D_800E0BE2`, `D_800E0BE1`, `D_800E0BE0` at `0x151DD9A4`–`0x151DD9AC` |
| `func_151E50C8` | `game_20F9A0` | `0x151E50E8` | `D_800E0BE2`, `D_800E0BE1`, `D_800E0BE0` at `0x151E5104`–`0x151E510C` |
| `func_151E81EC` | `game_20F9A0` | `0x151E81EC`, `0x151E81F8` | `D_800E0BA4`/`D_800E0BA0`, then `D_800E0BA8`/`D_800E0BAC` |
| `func_15007778` | `game_33990` | `0x150077FC` | `D_800BE3DB` down to `D_800BE3D8` at `0x15007810`–`0x1500781C` |
| `func_15020EC4` | `game_49D30` | `0x150212EC`, `0x15021380` | `D_800C3620`, `D_800C3624` at `0x150212F0`, `0x15021324` and at `0x15021390`, `0x150213C4` |
| `func_1503A830` | `game_64120` | `0x1503A850`, `0x1503ADA0` | `D_800C3FE8`, `D_800C3FEC` at `0x1503A860`, `0x1503A870` and at `0x1503ADA4`, `0x1503ADAC` |
| `func_1509BE40` | `game_C8950` | `0x1509BE8C` | `D_800D2F60`, `D_800D2F64` at `0x1509BEA0`, `0x1509BEB0` |
| `func_1509BFB0` | `game_C8950` | `0x1509BFFC` | `D_800D2F60`, `D_800D2F64` at `0x1509C010`, `0x1509C020` |
| `func_150A00F0` | `game_CD5A0` | `0x150A0128` | `D_800D3020`, `D_800D3024` |
| `func_150B6C90` | `game_E4070` | `0x150B6CF0` | `D_800D9898`, `D_800D989C` at `0x150B6D04`, `0x150B6D08` |

## What the compiler does

IDO 5.3 (`-G 0 -non_shared -O2 -g3 -mips2`, the project flags) compiles an
uninitialised file-scope definition such as `s8 D_800E0BE0[23];` to
`.globl D_800E0BE0` plus `.lcomm D_800E0BE0 23`: a global object in the
object's own `.bss`, not a COMMON symbol. An `extern` declaration compiles to
`.extern D_800E0BE0 23`.

as1 expands each unrolled store to a symbol-plus-offset address. It reuses one
`lui` for consecutive stores only when the symbol is defined in the same
object. With the `extern` declaration every store gets its own `lui`; the
round-35 and round-36 ledgers record natural C scoring between 435 and 1145
for these functions. With the definition in the unit each function differs
from the reference only in relocation spelling (`D_800E0BE0 + 2` against
`D_800E0BE2`), and the linked bytes equal the ROM.

`static` storage is not the same thing: it is reached through the `.bss`
section symbol and scored 40 for `func_151DD970`, against 65 for the global
definition.

## More than one defining unit

`D_800E0BE0` needs the definition in two units, `game_20AE20` and
`game_20F9A0`. `game_20AE20` ends with an alignment word after
`func_151DDB94` (12 bytes for an 8-byte body), so it is an object of its own.
Each object therefore carried its own `.bss` copy
of the array, as a header that defines the global would produce, and the
original link accepted the duplicate. Which object's copy was the live one is
not recoverable from the ROM: `.bss` has no ROM bytes, and both functions
address `0x800E0BE0`.

This is an inference from the generated code. No original header, map file or
linker log supports it directly.

## How the build models it

The integrated GAME link has no `.bss` layout. Every `D_<address>` label is an
absolute address taken from its name. A unit-defined global follows the same
rule:

1. The manifest lists the global, its address, its size and the units allowed
   to define it. Entries are sorted, disjoint and inside the startup-cleared
   interval `[0x800B0DC0, 0x800E9D00)`.
2. After compiling a listed unit, `scripts/game_defined_globals.py OBJECT`
   checks the object's `.bss` against the manifest and makes the reviewed
   definitions weak, so two defining units do not collide at link time.
3. The generated `build/game-integrated/us/defined-globals.ld` assigns each
   address outright (`D_800E0BE0 = 0x800E0BE0;`). The assignment replaces the
   weak definitions. `PROVIDE` would not: GNU ld keeps a weak object definition
   over a `PROVIDE`, and the symbol would land in the unit's `.bss`.
4. `game-integrated-raw` runs `--verify` over every linked C object. It fails
   on any allocated storage the manifest does not cover: an unlisted global, a
   wrong size, a unit that is not listed, a `static` or function-local object,
   an unweakened definition, or a listed unit that no longer defines the
   global.

The units' `.bss` sections still link, after the image, as dead storage
(`game_BSS_SIZE`); nothing refers to them and the image bytes are unchanged.

The focused proof (`scripts/linked_aliases.py`, `prepare_game`) applies the
same manifest check to the candidate object, resolves a reviewed global to its
reviewed address, and still requires the linked function and the complete
unit text to equal the ROM. Storage that fails the check leaves the ordinary
symbolic comparison in place.

## Entries

Sizes come from the C type that reproduces the reference code and are bounded
by the next directly referenced label.

| Global | Size | Type | Units | Extent evidence |
| --- | ---: | --- | --- | --- |
| `D_800BE3D8` | 4 | `s8[4]` | `game_33990` | `func_15007778` stores `-1` to four bytes; `D_800BE3DC` (`s16`) follows. |
| `D_800C3600` | 56 | `Game49D30Event` | `game_49D30` | `func_15020EC4` fills the record from offset 0 to the float at 0x34 and passes its address to `func_1512D560`; `D_800C3638` is the next referenced label. |
| `D_800C3FE8` | 12 | `f32[3]` | `game_64120` | `func_1503A830` copies three floats into it from `D_800C3FD0` and passes its address to `func_150379DC`, which fills three floats; `D_800C3FF4` (`s16`) is the next referenced label. |
| `D_800D2F60` | 80 | `s32[20]` | `game_C8950` | `func_1509BE40` and `func_1509BFB0` store a descriptor, a first argument and `count` further words; `D_800D2FB0` is the next referenced label. |
| `D_800D3010` | 120 | `GameCD5A0Record[10]` | `game_CD5A0` | `func_150A00F0` clears ten 12-byte records up to `D_800D3088`; `func_150A019C` loops over the same ten. |
| `D_800D9898` | 40 | `void *[10]` | `game_E4070` | `func_150B6C90` clears ten words and `func_150B6D78` walks them; both stop at `D_800D98C0`. The unit's other functions index slots 0 to 9. |
| `D_800E0BA0` | 16 | `Game20F9A0Actor *[4]` | `game_20F9A0` | `func_151E81EC` clears four words; `D_800E0BB0` is the next referenced label. |
| `D_800E0BE0` | 23 | `s8[23]` | `game_20AE20`, `game_20F9A0` | Both copy loops move 23 bytes from `D_8008FE54` (limit `D_8008FE6B`); `func_151DD9E4` range-checks indices 0 to 22. The next referenced label is `D_800E0BFC`. |

## Limits

- The manifest records an address and a size, not an original `.bss` order or
  an owning object. It makes no claim about either.
- Only uninitialised globals in the GAME startup-cleared interval are covered.
  Initialised data keeps the reviewed `.data` placements.
- Other units still declare some of these globals `extern`, which is
  consistent with the header reading but not evidence for it.
- A definition added to help one function can change `lui` sharing in every
  other function of the unit. `finish` compares the complete unit text with
  the ROM, so such a change cannot land unnoticed.
