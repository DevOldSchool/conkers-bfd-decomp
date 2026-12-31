# US game_144C70 door-trigger level switch table

`func_15117F3C` in `placed_object_doors_and_vertices.c` selects per-level door geometry with a
`switch` on `D_800BE9F0` covering cases 1 through 65. IDO subtracts one, checks
the index with `sltiu 0x41` and dispatches through the 65-word table that
starts at `0x800A3004`. The function's float literals sit on either side of
the table: `D_800A3000` (40000.0f) before it and `D_800A3108` through
`D_800A3134` after it. These stay external symbols and are not owned by this
mapping.

The ROM words were read from the checksum-validated US ROM (normalized SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`):

| Cases | Original target |
| --- | --- |
| 1, 41 | `0x15117F9C` |
| 11 | `0x15117FCC` |
| 23 | `0x15117FFC` |
| 40 | `0x15118020` |
| 47 | `0x15118050` |
| 53 | `0x1511807C` |
| 60 | `0x151180B4` |
| 64 | `0x15118128` |
| 65 | `0x151180F0` |
| other 55 cases | `0x15118958` (default return) |

The source object emits a `0x110`-byte `.rodata` section: the `0x104`-byte
table of relocated target words, followed by twelve zero bytes of assembler
alignment. That padding would overlap the live literals at `0x800A3108`, so
the INFO placement `.game_rodata_144c70` in `config/game/us-rodata.ld` asserts
the `0x104` payload. `scripts/trim_game_rodata.py` then drops the zero tail.
The unit owns no other rodata. `config/data/us.json` records the owner.

`finish` passes with full-span `CURRENT (0)` and all table targets matching.
It also confirms the source-unit layout, progress and whitespace gates. The
switch bound recognizer in `scripts/candidate_tables.py` was extended to
accept the scheduled `andi` instructions between the bound check and its
branch.
