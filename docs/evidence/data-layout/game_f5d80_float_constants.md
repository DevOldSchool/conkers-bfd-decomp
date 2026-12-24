# US game_F5D80 radial emitter float constants

`func_150C8A68` updates a radial effect ring. Its emission step multiplies
the ring radius by a full turn, and its emit loop scales the stage value at
`D_800DBFF0[D_80082FA4].viewYaw` into a byte angle bias and rejects positions
whose squared horizontal distance reaches a fixed bound. The three values are
per-function rodata literals, loaded in source order.

| Address | Word | Literal | Use |
| --- | --- | --- | --- |
| `0x800A052C` | `40C90FDB` | 6.2831855f | circumference factor of the emission rate |
| `0x800A0530` | `4B263BD7` | 10894295.0f | squared distance bound |
| `0x800A0534` | `3F360B61` | 0.7111111f | angle bias scale |

The words were read from the checksum-validated US ROM with
`build/us/manual-attempts/nov02/lit.py` (the `rom_game_data` view of
`scripts/verify_game_rodata.py`). `0x800A0528` (`40C90FDB`) is the separate
literal of `func_150C88D0`, which still reads it through the extern
`D_800A0528`; `0x800A0538` (`4B263BD7`) starts the literals of
`func_150C8DB8` (matched in round-40). No other reference function reads the three words. `1.0f` is
built with `lui`/`mtc1` and adds no rodata.

The generated `game_F5D80.o` has rodata `40c90fdb4b263bd73f360b61` followed
by 4 zero alignment bytes, with no data relocations. With the extern symbols
the function scores 3467 and a 0x88 frame, because IDO reloads the bound and
the scale inside the loop; the literals give the reference's hoisted
`$f26`/`$f24` loads.

The mapping in `config/game/us-rodata.ld` places the range at `0x800A052C`
as informational data with `SUBALIGN(4)` and a section-size
assertion (0xC bytes at first; 0x44 since round-40, when `func_150C8DB8`'s 14 words joined
the range; since round-39 it is a range of the split described in
[game_rodata_literal_sub_pools.md](game_rodata_literal_sub_pools.md): `.rodata.f5d80_0`, the first range,
until the unit's table was defined on 2026-12-24, and `.rodata.f5d80_28`, the second, since then); `scripts/trim_game_rodata.py` drops the zero tail. Focused
matching, source-unit integration and clean batch verification remain
separate required checks.
