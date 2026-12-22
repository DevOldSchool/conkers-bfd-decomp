# US literal and switch tables for game_15D730

The raw dispatches in `func_1513137C` and `func_15131514` identify adjacent
tables at `0x800A3800` and `0x800A3820`. They cover selectors 1 through 8
and 0 through 8 respectively. All 17 relocated target words were independently
compared against the checksum-validated US ROM. The candidate table gate also
verified both complete raw instruction spans and their dispatch bounds.

The compiler emits 0x44 payload bytes and 12 existing zero alignment bytes in
an 0x50-byte `.rodata` section. The linker maps that existing section at
`0x800A3800` with `INFO`, `SUBALIGN(4)`, an exact 0x50 size assertion and a
0x44 payload-size symbol. The existing verifier compares every payload byte
with the ROM and separately verifies all alignment bytes are zero. No padding
is added and no verifier, compiler option or instruction is changed.

Without this mapping the integrated binary differs only at the four table
address instruction words and grows by the object's 80 rodata bytes. The
unchanged game-data archive supplies the tables at runtime. Existing reviewed
mappings, including game_11F780 and game_16EE20, are unaffected.

Clean batch verification remains required after applying this mapping.

## func_15130A9C literal (round-45)

`func_15130A9C` is now matched in C with its one float literal written in
place. The checksum-validated US game-data archive holds `4187978E`
(16.949001f) at `0x800A37FC`, directly before the first switch table. The
function loads it once and scales the sprite's half width and half height by it.
The word before it, `0x800A37F8`, is the last member of the `D_800A37F0`
constant that `func_15131D4C` copies.

The compiler emits the literal at offset 0x0 of the object's `.rodata` and the
two tables at offsets 0x4 and 0x24. The mapping in `config/game/us-rodata.ld`
therefore moves from `0x800A3800` to `0x800A37FC` and the payload assertion
grows from 0x44 to 0x48. The tables still link at `0x800A3800` and
`0x800A3820`, the section still ends at `0x800A3844`, and
`config/data/us.json` records the owner at the new start address.
