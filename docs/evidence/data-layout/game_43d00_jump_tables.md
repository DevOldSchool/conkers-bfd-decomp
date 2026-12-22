# US game_43D00 switch tables and scale constants

`func_150169A0` is the only function that reads this pool, `0x80096760`-`0x800968AB` in the separately loaded US
game-data archive (checksum-validated US ROM, SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`). It holds two switch
tables with four float words between them.

The first switch selects the ROM range of the slot records from the function's argument. The code subtracts `0x1A`,
bounds the result below 38 and loads the target through the HI16/LO16 pair at `0x150169CC`/`0x150169D4`. The table is 38
words, 152 bytes (`0x98`), `0x80096760`-`0x800967F7`:

| Target | Argument | Action |
| --- | --- | --- |
| `0x150169E0` | `0x1A`, `0x24`, `0x2B`, `0x2D`, `0x30`, `0x33`, `0x34`, `0x3F` | records at `0x1A34E0`-`0x1A37DF` |
| `0x150169F8` | all others | default: records at `0x1A33F0`-`0x1A34DF` |

The four float words follow:

| Address | Word | Value | First HI16/LO16 pair |
| --- | --- | --- | --- |
| `0x800967F8` | `3F333333` | `0.7f` | none |
| `0x800967FC` | `3F19999A` | `0.6f` | none |
| `0x80096800` | `3F19999A` | `0.6f` | `0x15016B98`/`0x15016BA4` |
| `0x80096804` | `3F333333` | `0.7f` | `0x15016BA8`/`0x15016BAC` |

The compiler keeps `0.6f` and `0.7f` in registers over the player loop. It loads both before the loop and reloads them
after the `func_150859AC` call, and the assembler emits a literal word for each load. It then drops the unused first
pair of loads but keeps their words, so `0x800967F8` and `0x800967FC` have no reader. The compiled object has the same
four words in the same order.

The second switch acts on the value `func_150859AC` returns. The code bounds it below 41 and loads the target through
the pair at `0x15016BF0`/`0x15016BF8`. The table is 41 words, 164 bytes (`0xA4`), `0x80096808`-`0x800968AB`, one word
per value from 0 to 40; values 5, 6 and 7 go to the code after the switch, `0x15016F78`.

The C reproduces all 83 words in the unit's `.rodata`. `config/game/us-rodata.ld` maps the section at `0x80096760` as
informational data and asserts the exact `0x14C`-byte extent; `config/data/us.json` records the owner. The assembler
pads the section to `0x150`, and the ROM word under that padding, `0x800968AC`, is zero.
