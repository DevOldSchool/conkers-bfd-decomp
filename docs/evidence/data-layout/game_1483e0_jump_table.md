# US sound-event selector table

`func_1511DD98` in `placed_object_mesh_and_sway.c` matches its complete 468-byte raw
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

## The 22 extern words become literals (2026-12-24)

The sections above describe the split layout as it stood. The unit read 21 more constants (22 words) through
externs, all of them words between its placed ranges:

| Address | Words | Literals | Function |
| --- | --- | --- | --- |
| `0x800A3188` | `3C23D70A 3B03126F 3C23D70A 3ECCCCCD` | `0.01f`, `0.002f`, `0.01f`, `0.4f` | `func_1511AF30` |
| `0x800A31BC` | `3EE66666 3D4CCCCD 3C23D70A 3C23D70A` | `0.45f`, `0.05f`, `0.01f`, `0.01f` | `func_1511B51C` |
| `0x800A31D0` | `45438000 C5125000 4089999A 4089999A` | `3128.0f`, `-2341.0f`, `4.3f`, `4.3f` | `func_1511BB04` |
| `0x800A31E0` | `42652EE0` | `57.295776f` | `func_1511BE5C` |
| `0x800A31E4` | `C4364000 3FA66666` | `-729.0f`, `1.3f` | `func_1511BEBC` |
| `0x800A31EC` | `3D958106 3D851EB8` | `0.073f`, `0.065f` | `func_1511C548` |
| `0x800A31F4` | `46ABE000` | `22000.0f` | `func_1511CB2C` |
| `0x800A3208` | `3F847AE1 47AE147B` | `0.01` (a double: the ROM loads it with `ldc1` and multiplies in double) | `func_1511D9E4` |
| `0x800A3210` | `3CCCCCCD 3C8EFA35` | `0.025f`, `0.017453292f` | `func_1511DBC4` |

Order check: only this unit's code reads the words, each has one reading function, every function's words are
contiguous, and the functions stand in code order around the ranges the unit already owned (`func_1511B07C`'s
table and literal, `func_1511B7D4`'s literal, `func_1511CB44`'s four, `func_1511DD98`'s table, `func_1511DF6C`'s
eleven). The first word `0.01f` is used three times by `func_1511AF30` in one product, `75.0f * scale * 0.01f`,
and the compiler emits it once, as the ROM has it. The double stands on an 8-byte address in the ROM and at
object offset 0x80.

With the literals no function's code changes, and the object's `.rodata` is 0x1A0 bytes: 0x194 of payload equal
to the ROM from `0x800A3188` to `0x800A331C`, then zero padding. The unit therefore leaves the split tool and has
one whole placement at `0x800A3188` with a 0x194 extent assertion. The placement does not start on a 16-byte
address: the words before it belong to the units placed at `0x800A3170` and `0x800A3180`, which this change does
not touch.
