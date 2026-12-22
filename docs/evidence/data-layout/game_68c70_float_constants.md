# US game_68C70 chain float constants

`func_1503B9BC` moves a character's five-point chain. Its raw HI16/LO16 pairs
address ten consecutive words at 0x80098838..0x8009885F; no other reference
function touches them. The checksum-validated US game-data archive (ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base 0x80082B20) holds,
in load order:

| Address | Word | Value |
| --- | --- | --- |
| `0x80098838` | `3C8EFA35` | `0.017453292f` |
| `0x8009883C` | `3C8EFA35` | `0.017453292f` |
| `0x80098840` | `42652EE0` | `57.295776f` |
| `0x80098844` | `3F19999A` | `0.6f` |
| `0x80098848` | `3C8EFA35` | `0.017453292f` |
| `0x8009884C` | `3F490FDB` | `0.7853982f` |
| `0x80098850` | `3C23D70A` | `0.01f` |
| `0x80098854` | `3C8EFA35` | `0.017453292f` |
| `0x80098858` | `3C8EFA35` | `0.017453292f` |
| `0x8009885C` | `42652EE0` | `57.295776f` |

The generated `game_68C70.o` has these 0x28 bytes of `.rodata`, padded by the
assembler to 0x30, with no data relocations. `scripts/trim_game_rodata.py`
drops the zero tail: the ROM has `game_6A3D0`'s byte lists at 0x80098860.
`config/game/us-rodata.ld` maps the section as an INFO section at 0x80098838
with a 0x28 extent assertion; `config/data/us.json` records the owner. The
tables this unit reads before the pool (0x800986F0..0x80098837) are still
`extern` declarations.
