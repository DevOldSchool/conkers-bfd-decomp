# US game_1E9A30 burst float constants

`func_151BD828` spawns a burst effect with two sparks and two glows around its owner. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_1E9A30/func_151BD828.s` address the thirteen words `0x800AA868..0x800AA89B` in first-use
order; no other reference function touches them. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds `4170B96F 40BBC3D6 4141C87A 3ECAD752
3DD58454 3F050D7E 3EB026C8 434F8000 42493333 41F73333 3DCCCCCD 3F333333 358637BD` there, the single-precision values
of `15.045272f`, `5.8676558f`, `12.111444f`, `0.396174f`, `0.1042563f`, `0.5197371f`, `0.34404588f`, `207.5f`,
`50.3f`, `30.9f`, `0.1f`, `0.7f` and `0.000001f`. The raw function had no C candidate; with these literals (and its
local burst packet typedefs) it is `CURRENT (0)`.

The eight words in front of them, `0x800AA848..0x800AA867`, are literals of four earlier members of the unit. The
reference assembly (`1BC580.s`) reads each of them from one function only, and no other unit reads them:

| Address | ROM word | Literal | Function | Load |
| --- | --- | --- | --- | --- |
| `0x800AA848` | `3D47820A` | `0.048708f` | `func_151BC794` | `151BC858` |
| `0x800AA84C` | `411B5764` | `9.708836f` | `func_151BC794` | `151BC894` |
| `0x800AA850` | `3E99E98E` | `0.30061f` | `func_151BD2F8` | `151BD354` |
| `0x800AA854` | `3A83126F` | `0.001f` | `func_151BD43C` | `151BD4B8` |
| `0x800AA858` | `3F6F49BF` | `0.934719f` | `func_151BD43C` | `151BD51C` |
| `0x800AA85C` | `3F8465D8` | `1.034358f` | `func_151BD43C` | `151BD534` |
| `0x800AA860` | `3A83126F` | `0.001f` | `func_151BD750` | `151BD764` |
| `0x800AA864` | `3D23D70B` | `0.040000003f` | `func_151BD750` | `151BD770` |

The words stand in address order in the order of their functions, each function's words together, directly before
the `func_151BD828` pool. They were `extern f32` reads until 2026-12-24. Each literal is the shortest spelling that
rounds to the ROM word; whether the original source wrote these spellings or expressions that fold to the same
words is not known (`3D23D70B` is one unit above `0.04f`). `func_151BC794`, `func_151BD2F8` and `func_151BD43C`
compile to the same code with the literals. `func_151BD750` does not in its former shape: with a local copy of the
counter and two literals, the compiler forwards the result into the return, loads the literals after the store and
drops the `mov.s $fv0, $fv1` of the ROM. It compiles to the ROM's code when the counter is read from the object in
the expression and advanced with `+=`, so that the store separates the result from the return.

The generated `game_1E9A30.o` now has 0x60 bytes of `.rodata`: the 0x54-byte payload (21 words) and 12 zero
alignment bytes, with no data relocations. `config/game/us-rodata.ld` maps it as an INFO section at `0x800AA848`
with a 0x54 extent assertion; `config/data/us.json` records the owner. Checked per object: the unit's code equals
the ROM with every relocation resolved at this placement, and the 0x54 payload equals ROM
`0x800AA848..0x800AA89B`. The alignment bytes cover the following ROM words (`3EB33333`, 0.35f, at `0x800AA89C`,
which belongs to `game_1EB6C0`); they do not describe ROM contents and only the payload is compared. No reference
assembly, compiler flag or verifier change is involved.
