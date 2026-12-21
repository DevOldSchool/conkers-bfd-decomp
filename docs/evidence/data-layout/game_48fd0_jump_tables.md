# US switch tables for game_48FD0

`func_1501C57C` dispatches on `D_80082BB4` (cases 1
through 7) through two seven-word tables. The raw HI16/LO16 pairs at
`0x1501C5F0`/`0x1501C5F8` and `0x1501C664`/`0x1501C66C` identify
`jtbl_80096964_game` and `jtbl_80096980_game` in the separately loaded US
game-data archive.

| Table | Runtime address | Entries |
| --- | --- | --- |
| first switch (no case bodies) | `0x80096964` | `0x1501C604` seven times |
| second switch | `0x80096980` | `0x1501C678`, `0x1501C68C`, `0x1501C6A0`, `0x1501C6B4`, `0x1501C6C4`, `0x1501C6D4`, `0x1501C6E4` |

Every entry of the first table targets the code after the switch: the
original switch keeps its bounds check and dispatch while none of its cases
has a body. The two tables are contiguous; the compiled `game_48FD0.o`
`.rodata` holds the 0x38-byte payload followed by eight bytes of zero
assembler padding, which `scripts/trim_game_rodata.py` drops. The word before
(`0x80096960`, a float) and the zero word after (`0x8009699C`) belong to
other units. All fourteen words were checked against the checksum-validated
US ROM. `config/game/us-rodata.ld` maps `game_48FD0.o(.rodata)` to
`0x80096964` as an informational section with `SUBALIGN(4)` and an exact
0x38-byte size assertion, and `config/data/us.json` records the owner.
