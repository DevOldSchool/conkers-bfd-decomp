# US switch table for game_2D540

`func_150000B0` dispatches the scene's music mode (0 through 4) through five
word-sized jump targets. The raw HI16/LO16 address pair at `0x15000198` and
`0x150001A0` identifies the table at `0x80091A30` in the separately loaded US
game-data archive.

| Selector | Target |
| --- | --- |
| 0 | `0x150001B0` |
| 1 | `0x150001C4` |
| 2 | `0x150001AC` |
| 3 | `0x150001C0` |
| 4 | `0x150001B0` |

The checksum-validated US ROM holds these five words there, followed by twelve
zero bytes up to `game_2DF70`'s tables at `0x80091A50`. The compiler emits 20
payload bytes and twelve zero alignment bytes in a 32-byte `.rodata` section;
no other member of the unit emits rodata.

`config/game/us-rodata.ld` maps `game_2D540.o(.rodata)` to `0x80091A30` as an
informational section with `SUBALIGN(4)` and an exact 20-byte payload
assertion; `config/data/us.json` records the owner. The game data link
compares every relocated payload byte with the ROM and requires the alignment
bytes to be zero. No reference assembly, compiler flag or verifier change is
involved.
