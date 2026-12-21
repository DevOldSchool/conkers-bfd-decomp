# US game_AC030 animation switch and float constants

The reviewed text interval for `game_AC030` runs from `0x1507EB80` up to
`0x15080200`. Two functions emit one contiguous read-only section in the
same order as their instructions. The checksum-validated US ROM has SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a` and GAME data base `0x80082B20`.

## Switch table

At `0x1507F7F4` and `0x1507F7F8`, `func_1507F640` subtracts two from the
animation kind and checks the unsigned result against 64. The load at
`0x1507F804` and `0x1507F80C` uses `jtbl_8009BBFC_game`. The resulting 64
words cover `0x8009BBFC` through `0x8009BCFB` inclusive.

The compiled object emits 64 consecutive `R_MIPS_32` relocations against
its text section. Resolving each at `0x1507EB80` reproduces all 64 original
ROM entries. Their 19 distinct destinations lie between `0x1507F818` and
`0x1507F8A4`, including the default path at the latter address.

## Literal pool

| Address | Original word | C literal | Original load |
| --- | --- | --- | --- |
| `0x8009BCFC` | `3C23D70A` | `0.01f` | `func_1507F640` at `0x1507FBA4` |
| `0x8009BD00` | `3DCCCCCD` | `0.1f` | `func_1507F640` at `0x1507FBDC` |
| `0x8009BD04` | `49742400` | `1000000.0f` | `func_1507FFD8` at `0x150800BC` |

The first two words scale the frame parameters. The third initializes
the squared-distance limit in the target search. The earlier mapping
covered only this last word while the switch still came from assembly.
The external byte array at `0x8009BBF0` remains outside this section.

The compiled section occupies `0x110` bytes before trimming. Its last
four bytes are zero alignment padding. The INFO placement and owner
start at `0x8009BBFC` and the size assertion covers exactly `0x10C`
bytes, ending just before `0x8009BD08`. The relocated payload equals
the decoded ROM range byte for byte. Its SHA-256 is
`984fee888b85a57addf654c50de78c027158a79b0ea889914c114f9721321354`.
