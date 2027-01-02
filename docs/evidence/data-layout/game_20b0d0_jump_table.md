# US switch tables and literals for game_20B0D0

The unit's `.rodata` (named `game_20BDA0` before its
[merge](../boundaries/game/families/game_raw_reconciled_empty_stub_splits.md#merged-object-at-0x1ddc200x1e84b0)) starts with its
tables and string literals at `0x800AB570` ([rows](game_rodata_tables.md)); the strings of
`func_151E3344` stand among them at `0x800AB89C`. The constants and jump tables follow
in function order from `0x800AB960`: two six-entry word tables of
`func_151DE8F0`, the `func_151E0424` constant `0.05f`, the ten-entry tables of
`func_151E22BC` (`jtbl_800AB994_game`) and `func_151E2404`, two constants, two
six-entry tables and four constants of `func_151E3344`, the eleven-entry
table of `func_151E565C`, ten constants of `func_151E6C1C` and one of `func_151E7DC0`.

## func_151DE8F0

`func_151DE8F0` runs the menu handlers once the menu has faded in. With menu
mode 0 it dispatches the page (`0x2C` in the menu record) less one through
`jtbl_800AB960_game`; with mode 1 it dispatches the byte at `0x3F` through
`jtbl_800AB978_game`.

| Table | Selector | Target | Body |
| --- | --- | --- | --- |
| `0x800AB960` | page 1 | `0x151DF058` | `func_151DF1BC()` |
| `0x800AB960` | page 2 | `0x151DF068` | `func_151DF574()` |
| `0x800AB960` | pages 3, 4, 5 | `0x151DF078` | `func_151DFF38()` |
| `0x800AB960` | page 6 | `0x151DF1AC` | none (function exit) |
| `0x800AB978` | 0 | `0x151DF0B4` | `func_151E0424()` |
| `0x800AB978` | 1 | `0x151DF0F4` | `func_151E1744()` |
| `0x800AB978` | 2 | `0x151DF0C4` | `func_151E09DC()` |
| `0x800AB978` | 3 | `0x151DF0D4` | `func_151E2284()` |
| `0x800AB978` | 4 | `0x151DF0E4` | `func_151E0B70()` |
| `0x800AB978` | 5 | `0x151DF104` | `func_151E1214()` |

## func_151E22BC

`func_151E22BC` copies a ten-byte profile record into `D_800E0BE0` and
dispatches the record index 0 through 9 through `jtbl_800AB994_game`.

| Selector | Target | Body |
| --- | --- | --- |
| 0 | `0x151E2384` | `state[4] = record[5]` |
| 1, 2 | `0x151E2390` | `state[0xD..0xE] = record[5..6]` |
| 3, 4, 6 | `0x151E23E0` | none (shared tail) |
| 5 | `0x151E23B0` | `state[0x11] = 0`, `state[0x12] = record[5]` |
| 7 | `0x151E23A4` | `state[0x12] = record[5]` |
| 8, 9 | `0x151E23C0` | `state[7]`, `state[0x13]`, `state[0x11]`, `state[3]` |

## func_151E2404

`func_151E2404` copies a ten-byte record and dispatches the record index 0
through 9 through ten word-sized jump targets. The raw HI16/LO16 address pair
(`0x151E247C`/`0x151E2484`) identifies the table at `0x800AB9BC`.

| Selector | Target | Body |
| --- | --- | --- |
| 0 | `0x151E2490` | `record[5] = source[4]` |
| 1, 2 | `0x151E249C` | `record[5..6] = source[0xD..0xE]` |
| 3, 4, 6 | `0x151E24CC` | none (shared tail) |
| 5, 7 | `0x151E24B0` | `record[5] = source[0x12]` |
| 8, 9 | `0x151E24BC` | `record[5] = source[7]`, `record[6] = source[0x13]` |

## func_151E3344

`func_151E3344` draws the option menu and applies the pad input to the selected
option. The option type is the second byte of each `D_800AB64C` entry. Types
`0x7A` through `0x7F` select how the value is printed, through
`jtbl_800AB9EC_game` (HI16/LO16 at `0x151E3AB0`/`0x151E3AB8`). A second switch on
the same types, `jtbl_800ABA04_game` (`0x151E3C24`/`0x151E3C2C`), steps to the next
entry; all six of its targets are `0x151E3C38`, the two-byte step.

| Selector | Target | Body |
| --- | --- | --- |
| `0x7A` | `0x151E3AFC` | `"%s"` with text `0x73` if the value is 0, else `"%d"` |
| `0x7B` | `0x151E3B34` | `"%s"` with text `0x2D` if `D_800E0BE0[3] >= 3`, else `"%d"` |
| `0x7C` | `0x151E3B7C` | `"%d"` with the value times 1000 |
| `0x7D` | `0x151E3BA4` | `"%d %s"` with text `0x72` if the value is at least 3, else text `0x73` |
| `0x7E` | `0x151E3AE4` | `"%d"` with the value |
| `0x7F` | `0x151E3AC4` | text 0 or 1 |

The eleven strings fill `0x800AB89C`..`0x800AB8CB`, each padded to four bytes:
`"#"` twice, `"%d"`, `"%s"`, `"%d"`, `"%s"`, `"%d"`, `"%d"`, `"%d %s"` and `"#"`
twice. The constants are `3.14159f` and `1.570795f` at `0x800AB9E4` (carousel
phase) and `0.075f`, `-0.075f`, `3.1415f` and `0.1f` at `0x800ABA1C`.

## func_151E565C

`func_151E565C` decides whether a multiplayer round has ended and ranks the
teams. It dispatches the game mode (`s8` at `0x42` in the menu record), 0 through
10, through `jtbl_800ABA38_game` (HI16/LO16 at `0x151E5B94`/`0x151E5B9C`).

| Selector | Target | Body |
| --- | --- | --- |
| 0 | `0x151E5BA8` | threshold `D_800E0BE0[4]` |
| 2, 8, 10 | `0x151E5BB0` | threshold `D_800E0BE0[0x12]` |
| 9 | `0x151E5BB8` | rank by totals row 4 if `D_800E0BE0[3] < 3`, else row 0 |
| 1, 3, 4, 5, 6, 7 | `0x151E5BD4` | none (shared tail) |

## func_151E6C1C and func_151E7DC0

`func_151E6C1C` moves the camera between the menu pages and has no jump table. Its
ten constants fill `0x800ABA64`..`0x800ABA8B`: `-0.05f`, `0.05f`, `0.6f`, `3.14159f`,
`1.570795f`, `3.14159f`, `1.570795f`, `0.85f`, `0.01f` and `0.99f`. The word after
them, `0x800ABA8C`, is `0.8f`, the page fade `func_151E7DC0` waits for. Both
functions are in this unit and nothing else reads these words, so they form one
range that ends where the data of `game_215960` starts (`0x800ABA90`).

## Placement

All fifty-five relocated words, the strings and the constants were compared with the checksum-validated US ROM
(game-data base `0x80082B20`). The word at `0x800AB990` is `0x3D4CCCCD`
(`0.05f`), the step factor `func_151E0424` multiplies by `D_800BE9E4`
(`lwc1` at `0x151E085C`); the compiler emits the tables and strings first, in
source order, then every constant and jump table in function order. The object's
`.rodata` is 1,312 bytes (`0x520`), all payload.

The tables and strings are one block in ROM, `0x800AB570`..`0x800AB95F`, directly
before the first jump table. Since 2026-12-24 the unit defines the tables and writes
every string as a literal, so nothing in the block is reached through `extern`
any more (before that, the strings `0x800AB8CC`..`0x800AB907` and the data words
`0x800AB908`..`0x800AB95F` were).

`func_151E4EE8` reads the three floats at `0x800ABA2C`..`0x800ABA37`
(`3F5EB852 358637BD 3C360B61`; `lwc1` at `0x151E4F5C`, `0x151E4F90` and `0x151E4FA4`),
and no other reference function touches them. They stand between the last pool of
`func_151E3344` and the table of `func_151E565C`, where the object puts the literals
of a function between those two, in the function's order of use. Until 2026-12-24
the unit reached them through `extern f32` declarations, and the object was split
into twelve ranges around them. They are now the literals `0.87f`, `0.000001f` and
`0.011111111f` of `func_151E4EE8` (`D_800DDDC8[0] > 0.87f`; the constant-first
order `0.87f < D_800DDDC8[0]` gives the same code), the function's code is unchanged,
and the three declarations, which nothing else used, are removed from
`include/globals.h`. The compiled `.rodata` then equals ROM
`0x800AB570`..`0x800ABA8F` as one piece (the 55 relocated table words resolved at
the unit's code), so the unit left `scripts/split_game_rodata.py`:
`config/game/us-rodata.ld` places the whole section at `0x800AB570` with a `0x520`
size assertion and `config/data/us.json` records one owner. This was checked on
the object alone (code and whole `.rodata` against the ROM); no link has run on
this placement.

| Object offset | Size | Runtime address | Contents |
| --- | --- | --- | --- |
| `0x0` | `0x3F0` | `0x800AB570` | tables and string literals; the `func_151E3344` strings are at object offset `0x32C` |
| `0x3F0` | `0x18` | `0x800AB960` | `func_151DE8F0`, page table |
| `0x408` | `0x18` | `0x800AB978` | `func_151DE8F0`, mode 1 table |
| `0x420` | `0x4` | `0x800AB990` | `func_151E0424`, `0.05f` |
| `0x424` | `0x28` | `0x800AB994` | `func_151E22BC` table |
| `0x44C` | `0x28` | `0x800AB9BC` | `func_151E2404` table |
| `0x474` | `0x8` | `0x800AB9E4` | `func_151E3344`, `3.14159f` and `1.570795f` |
| `0x47C` | `0x18` | `0x800AB9EC` | `func_151E3344`, print table |
| `0x494` | `0x18` | `0x800ABA04` | `func_151E3344`, step table |
| `0x4AC` | `0x10` | `0x800ABA1C` | `func_151E3344`, `0.075f`, `-0.075f`, `3.1415f`, `0.1f` |
| `0x4BC` | `0xC` | `0x800ABA2C` | `func_151E4EE8`, `0.87f`, `0.000001f`, `0.011111111f` |
| `0x4C8` | `0x2C` | `0x800ABA38` | `func_151E565C` table |
| `0x4F4` | `0x2C` | `0x800ABA64` | `func_151E6C1C` ten constants, `func_151E7DC0` `0.8f` |

Every member of the unit is C.

## Dispatch shape

IDO schedules the bound check (`sltiu at,v1,10`) and the index shift
(`sll t5,v1,2`) ahead of ten record-copy loads and stores, leaving only
`beqz at` and its `sb` delay slot before `lui`/`addu`/`lw`/`jr`.
`scripts/candidate_tables.py` accepts this distant form only when the guard
immediately precedes the shift, at most eleven stores, loads, `addu`/`subu`/`or`
or `mflo`/`mfhi` instructions (and the delay slot) separate them from the
branch, none writes the index, guard or shift register, the guard is not in a
delay slot, and no direct edge or table target enters the guarded region.
`tests/test_candidate_tables.py` covers the US words and each rejection.

## Recognizer audit

The old and new recognizers were run over all 87 raw game functions with a
jump table, against the checksum-validated US ROM. Two results changed:

- `func_150538CC` (game_80B80) is now accepted. Its second dispatch is
  `sltiu at,t7,15; sll t7,t7,2; beqz at` with a `swc1` delay slot: the guard
  reads the index before the shift overwrites it, and the ROM table has 15
  entries. Its first dispatch was already in the supported form.
- `func_15007168` (game_33990) still fails, now as "switch bound is missing
  or ambiguous" instead of "unsupported switch dispatch shape".

No previously accepted function changed. No debugger-overlay raw assembly with
a jump table is present under `asm/`, so none was compared.

## Call argument

The raw function loads `&D_800E0BE0` into `a0` and never writes `a0` again
before calling `func_150076A0`. About thirty source forms without an argument
(local or global source, declaration and assignment orders, `volatile` or
not, index and record types) all allocate the pointer to `v1`; passing it
reproduces the original `a0`. The callee (save_slots_and_settings.c) cannot take a
parameter: an unused named parameter makes IDO store `a0` to its home
(CURRENT 200), which the original does not. So the original caller passed an
argument that the parameterless callee ignores. `func_151E2404` is the only
caller, called itself without arguments from `func_151E09DC`.

As with `func_150ADA20` ([shared RNG prototype](../matching/rng_shared_prototype.md)),
the caller's declaration is deliberately unprototyped, `void func_150076A0();`,
and passes `D_800E0BE0` without a cast. The callee definition keeps `(void)`.
