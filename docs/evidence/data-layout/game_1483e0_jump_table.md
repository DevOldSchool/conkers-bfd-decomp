# US sound-event selector table

`func_1511DD98` in `game_1483E0.c` matches its complete 468-byte raw
instruction span and preserves the reviewed source-unit layout. It chooses
sound events from an unsigned halfword selector and the actor type. The
source cases were reconstructed manually from the checksum-validated owned
ROM because the generic starter did not have the switch table.

The first C candidate scored 440. Swapping the actual sound/volume local
declaration order and assigning the final cases' sound before volume produced
the exact instruction shape. The scheduled-boolean bound required the
separate correctness fix documented in `scheduled_boolean_switch_bounds.md`.
After that fix, authoritative `finish` passed `CURRENT (0)`, layout, candidate
table contents, progress and whitespace gates. No assembly or compiler
settings changed.

The raw guard admits 54 selectors, `0x39:0x6E`, from the table at
`0x800A3218`. The integrated `game_1483E0.o` emits one `.rodata` section:
216 bytes of relocated targets followed by eight zero alignment bytes, for
an exact object extent of `0xE0`. All 54 target relocations in that full-layout
object independently agree with the original ROM table; its targets range
from `0x1511DDF0` through `0x1511DF3C`.

Before mapping, the complete integrated image was 224 bytes too long and
only the raw HI16/LO16 table-address instructions at `0x1511DDDC` and
`0x1511DDE4` differed within the code payload. The reviewed informational
section in `config/game/us-rodata.ld` places only this object's table at its
original game-data address. Exact object and payload extents remain asserted.
The existing rodata verifier compares every relocated payload word with the
owned ROM and separately requires all eight object-alignment bytes to be
zero. It does not claim ownership of the following ROM data.

The source unit remains mixed. The clean batch ended in `BATCH_COMPLETE`: the
entire 2,072,880-byte US game-code image and all mapped external rodata are
byte-identical to the owned ROM. All 1,075 tests passed (12 skipped), with
progress and whitespace gates passing.

## Round-32 literal split

Matching `func_1511CB44` adds its four literals (`0.453f`, `0.1f`, `0.81f`,
`12000.0f`; ROM words `3EE7EF9E 3DCCCCCD 3F4F5C29 463B8000` at `0x800A31F8`)
ahead of this table, so the object `.rodata` grows to `0xF0` (0x10 literals,
0xD8 table, eight zero alignment bytes). `scripts/split_game_rodata.py` now
splits it into `.rodata.1483e0_0` at `0x800A31F8` and `.rodata.1483e0_10` at
the original table address, with the dispatch HI16/LO16 sites at text offsets
`0x2EAC` / `0x2EB4` (`0x1511DDDC` / `0x1511DDE4`). The ROM words between the
two placements (`0x800A3208..0x800A3217`) stay unowned. See
`game_rodata_literal_sub_pools.md`.

## Round-35 hatch switch

Matching `func_1511B07C` puts its eight-entry mode table (`0x800A3198`,
targets `0x1511B1BC..0x1511B244`, dispatch HI16/LO16 at text offsets
`0x278` / `0x280`) and its `0.03f` literal (`3CF5C28F` at `0x800A31B8`)
ahead of the flame literals, so the object `.rodata` grows to `0x110`
(0x20 table, 0x4 literal, 0x10 flame literals, 0xD8 table, four zero
alignment bytes). The split sections are now `.rodata.1483e0_0`
(`0x800A3198`), `_20` (`0x800A31B8`), `_24` (`0x800A31F8`) and `_34`
(`0x800A3218`). ROM words `0x800A31BC..0x800A31F7` and
`0x800A3208..0x800A3217` belong to other members and stay extern reads or unowned.

## Round-36 rotation literal

Matching `func_1511B7D4` adds its degree-to-radian literal (`0.017453292f`,
ROM word `3C8EFA35` at `0x800A31CC`, formerly the extern `D_800A31CC`) after
the hatch literal, so the object `.rodata` holds 0x20 table, 0x4 literal,
0x4 literal, 0x10 flame literals, 0xD8 table and the 0x2C `func_1511DF6C`
pool. The split sections are now `.rodata.1483e0_0` (`0x800A3198`), `_20`
(`0x800A31B8`), `_24` (`0x800A31CC`), `_28` (`0x800A31F8`), `_38`
(`0x800A3218`) and `_110` (`0x800A32F0`). ROM words `0x800A31BC..0x800A31CB`
and `0x800A31D0..0x800A31F7` stay extern reads of other members.
