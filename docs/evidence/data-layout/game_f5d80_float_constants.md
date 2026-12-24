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

## The 25 extern words (2026-12-24)

The paragraphs above describe the placement as it stood. The unit read 25 more float words through
`extern f32`: `0x800A0528` (`func_150C88D0`), `0x800A0570`-`0x800A057C` (`func_150C99B4`),
`0x800A0580`-`0x800A059C` (`func_150C9DC4`), `0x800A05AC`-`0x800A05B8` (`func_150CAA04`) and
`0x800A05BC`-`0x800A05D8` (`func_150CADD0`). Order check: only this unit's code reads them, each word has one
reading function, every function's words are contiguous, and the groups stand in code order around the literals
the unit already owned (`func_150C8A68` and `func_150C8DB8` at `0x800A052C`, `func_150CA150` at `0x800A05A0`).
With all 25 as literals the object's `.rodata` equals the ROM from `0x800A0500` to `0x800A05DC`; the word
`0x800A05DC` is zero and no code reads it, and `0x800A05E0` onward is read only by `game_F8590`.

All 25 are literals now. Three functions took the shortest literal with no change to their code
(`func_150C88D0`, `func_150C99B4`, `func_150C9DC4`). The other two:

- `func_150CADD0`: with `fraction = ((func_150ADA68() * 601.0f) + 200.0f) * 0.001f;` followed by the two stores
  of `fraction`, the frame is 176 bytes instead of 168 and every stack offset is 8 higher (47 code words), with
  no other instruction change; either constant left as an extern gives the ROM's frame. The function is written
  as `func_150C9DC4` of this unit writes its two sizes, a chained store of the whole expression followed by the
  two zero stores: `packet.field8 = packet.fieldC = ((func_150ADA68() * 601.0f) + 200.0f) * 0.001f;`. That
  compiles to the ROM's code. Other spellings that do: the random value or its product kept in the local and
  the rest written in a chained store after the zero stores. Spellings that do not: the whole product in the
  local and then a chained store or two stores of it (the 176-byte frame);
  `packet.fieldC = packet.field8 = ...` and `packet.field8 = ...; packet.fieldC = packet.field8;` (the ROM's
  frame with the two stores exchanged, 2 words).
- `func_150CAA04`: with `size = (func_150ADA68() * 401.0f) + 800.0f;` followed by the three position copies and
  then the two stores of `size`, ten code words change (`0x150CAACC` and `0x150CAAD4`-`0x150CAAF4`): the same
  instructions, but the position copies take `$f4`, `$f6`, `$f8` and the product and sum `$f10`, `$f16`, `$f18`,
  where the ROM numbers the product and sum first. With `packet.size0 = size; packet.size1 = size;` directly
  after the assignment and the position copies after them, the function compiles to the ROM's code; that is the
  order in which the sibling `func_150C99B4` fills the same packet type. The order of the ROM's store
  instructions decides nothing here (the former order with the extern read, the moved order with the extern
  read and the moved order with the literal all give the same instructions); the register numbering does, because it shows that the size
  expression was evaluated before the copies. In the moved order `packet.size0 = packet.size1 = size` and the
  two stores exchanged differ in 2 words.

The object's `.rodata` is 0xE0 bytes: 0xDC equal to the ROM at `0x800A0500`-`0x800A05DC` and four zero bytes, zero
in the ROM too (`0x800A05DC`, which no code reads, is the object's padding). The unit left the split tool and has
one whole placement at `0x800A0500` with a 0xDC assertion.
