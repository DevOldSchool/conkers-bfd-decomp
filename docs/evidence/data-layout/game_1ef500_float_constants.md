# US game_1EF500 float constants

`func_151C436C` eases three current components at `arg1 + 0x10` toward the targets at `arg1 + 0x1C` once per remaining step, multiplying each difference by one constant. The raw function loads that constant from `D_800AAA7C` before the loop and keeps it in `$f20` together with the three hoisted targets.

With an `extern f32` symbol the loop needs explicit target and step snapshots and still allocates the invariants and current components in different registers (CURRENT 100 to 110; the natural loop with the extern scores 1916). A float literal lets IDO hoist the constant and the targets itself, and the natural `while (arg2 > 0)` loop with three `+=` updates reproduces the raw allocation exactly.

The checksum-validated US game-data archive contains big-endian `3E6A2596` at 0x800AAA7C, exactly 0.2286590039730072, reproduced by the shortest round-trip literal `0.228659f`. ROM SHA1 is `4cbadd3c4e0729dec46af64ad018050eada4f47a`; game-data base 0x80082B20.

## func_151C2734 constant (round-28)

`func_151C2734` picks a listener in front of its owner and plays a sound for it. The raw function loads one word through a HI16/LO16 pair: `D_800AAA38`, `3F666666` in the same ROM, the single-precision value of `0.9f`, compared against the normalised dot product. With the extern symbol its deferred candidate scored CURRENT 1884; with the literal and a natural `for` loop over the listeners it is `CURRENT (0)`. The neighbouring words `D_800AAA30`/`D_800AAA34` and `D_800AAA3C`..`D_800AAA78` stay externs of other members or functions still in assembly. Once `func_151C2734` was C, the preserved `func_151C2AD0` candidate (with each `vertices++` written as its own statement) compiled to the full original size in file context, so its recorded 20-byte layout failure is gone and it is also `CURRENT (0)`; it emits no rodata.

## Object layout

The generated `game_1EF500.o` has rodata `3f666666 3e6a2596 00000000 00000000`: the `func_151C2734` word at object offset 0, the `func_151C436C` word at offset 4 and 8 zero alignment bytes, with no data relocations. The neighbouring ROM words (0x800AAA74 `3E85A1CB`, 0x800AAA78 `3F5EC5E3`, 0x800AAA80 `40C90FDB`) belong to other functions and stay outside the owned payload; they are not treated as padding or replaced. Because the two words lie 0x44 bytes apart in ROM, `scripts/split_game_rodata.py` cuts the object pool into `.rodata.1ef500_0` and `.rodata.1ef500_4` (four bytes each), and `config/game/us-rodata.ld` maps them as INFO sections at `0x800AAA38` and `0x800AAA7C` with exact extent assertions and per-range base symbols, as described in [game rodata literal sub-pools](game_rodata_literal_sub_pools.md). `config/data/us.json` records both owners. No reference assembly, compiler flag or verifier changes are involved.

## func_151C3B0C tables and constants (round-35)

`func_151C3B0C` copies five initialised local tables onto its stack (word copies from `D_800AA9D0`, `D_800AA9E8`, `D_800AAA00`, `D_800AAA14` and a word plus halfword from `D_800AAA28`) and loads six float literals from `D_800AAA64`..`D_800AAA78`. In the same ROM the tables read `6F 6F 70 70 4F 76` and `6D 6D 6E 6E 6D 6D` (`s32` each), `B7 77 34 B7 77 34 AA 52 1E AA 52 1E 98 92 79 FF C0 00`, `5C 30 00 5C 30 00 00 00 00 00 00 00 00 00 00 8D 8D 00` and `FF FF FF FF A7 A7`, followed by two zero bytes at 0x800AAA2E. The literals are `3FA28F5C 426347AE 3F866666 3C03126F 3E85A1CB 3F5EC5E3` (1.27, 56.82, 1.05, 0.008, 0.261, 0.870207).

Non-const initialised auto arrays make IDO emit the templates in `.data`, which would not land in this ROM range; declared `const`, IDO emits them at the start of the object's `.rodata`, ahead of every literal pool, which is exactly the ROM order (tables at 0x800AA9D0, before `func_151C2734`'s word at 0x800AAA38). The object rodata is now `0x80` bytes: tables `0x0..0x60`, `func_151C2734` word at `0x60`, the `func_151C3B0C` pool at `0x64..0x7C`, `func_151C436C` word at `0x7C`. `scripts/split_game_rodata.py` cuts it into `.rodata.1ef500_0` (0x60), `_60` (0x4), `_64` (0x18) and `_7c` (0x4), placed at `0x800AA9D0`, `0x800AAA38`, `0x800AAA64` and `0x800AAA7C` with exact extent assertions. The words `D_800AAA30`/`D_800AAA34` and `D_800AAA3C`..`D_800AAA60` stay externs of other members.

## 13 of the 14 extern words become literals (2026-12-24)

The sections above describe the split layout as it stood. The unit read 14 more float words through
`extern f32`: `0x800AAA30` and `0x800AAA34` (`func_151C2050`, the unit's first function), `0x800AAA3C` and
`0x800AAA40` (`func_151C2F48`), `0x800AAA44`-`0x800AAA50` (`func_151C329C`), `0x800AAA54`-`0x800AAA60`
(`func_151C36D8`) and `0x800AAA80`, `0x800AAA84` (`func_151C4644`). Order check: only this unit's code reads
them, each has one reading function, every function's words are contiguous, and the functions stand in code order
around the literals the unit already owned (`func_151C2734` at `0x800AAA38`, `func_151C3B0C` at `0x800AAA64`,
`func_151C436C` at `0x800AAA7C`). With all 14 as literals the object's `.rodata` equals the ROM from
`0x800AA9D0` to `0x800AAA88` in one piece; the two words `0x800AAA88` and `0x800AAA8C` are zero and no code
reads them.

Thirteen are literals now, the shortest that give the ROM words, with no change to any function's code. The
fourteenth is `0x800AAA30` (`0.1f`): with `intensity = 255.0f - arg4 * 0.1f;` the frame of `func_151C2050` is
88 bytes instead of 80 and every stack offset is 8 higher (18 code words), with no other instruction change;
`40.743664f` in the same function has no such effect. Forms measured with the same 18 words:
`255.0f - 0.1f * arg4`, `(f32)0.1`, a compound `-=`, the assignment inside the `if`, and the product and the
difference as two statements; `arg4 *= 0.1f` first gives 36, a local for the product 20, `/ 10.0f` 42 (the ROM
multiplies, `mul.s` at `0x151C2188`). With the literal the compiler keeps the value in a temporary below the
locals, so the home of `intensity` is unused weight in the frame. Two forms without the local do give the ROM's
code, and with them the object's `.rodata` would be one piece equal to the ROM at `0x800AA9D0`-`0x800AAA88`: the
expression `255.0f - arg4 * 0.1f` written in both of its uses (the comparison and the shifted cast), with either
one scene local for both branches or the two scene locals declared next to each other. They are
recorded and not used: each repeats a calculation the source needs only once, while the form below takes locals
away. That is the only ground. Writing an expression twice or moving a declaration does not rule a form out:
`func_15172B20` and `func_1501A220` do the first, and the form in use does the second.

The form in use keeps `intensity` and drops the two scene locals instead: each comparison reads
`D_800B0DF0->music.tracks[0].id`, which the compiler loads once per branch, as the ROM does. With `intensity`
declared between `volume` and `direction` the function has the ROM's frame and code with `0.1f` ([form](game_rodata_extern_float_literals.md#words-that-needed-another-source-form)). The
object's `.rodata` is then one piece equal to the ROM at `0x800AA9D0`-`0x800AAA88`, 0xB8 bytes of payload, and the
unit left the split tool.
