# US display-list opcode switch tables for game_6D800

`func_150403C8` walks a display list and switches on each command's signed opcode
byte. The US code adds `0x2D` to the opcode, bounds the result below 77 and loads
the target through the HI16/LO16 pair at `0x15040474`/`0x1504047C`, which addresses
`0x80098960` in the separately loaded US game-data archive. The table therefore
covers opcodes `-0x2D` (`0xD3`) through `0x1F`: 77 words, 308 bytes (`0x134`),
`0x80098960`-`0x80098A93`. Every word is an address inside `func_150403C8`:

| Target | Opcodes (signed) | Action |
| --- | --- | --- |
| `0x15040488` | `-0x22` (`G_DL`) | follow the called list |
| `0x15040598` | `-0x19` (`G_RDPPIPESYNC`) | clear the primitive-since-sync flag |
| `0x150405A0` | `-0x1C`, `-0x1B`, `-0x0A`, 6, 7, 16-31 | set the primitive-since-sync flag |
| `0x150405AC` | 5 | check triangle indices, set the flag |
| `0x150405C4` | 1 | check the vertex load |
| `0x150405D4` | `-0x03` (`G_SETTIMG`) | remember the texture address |
| `0x150405E4` | `-0x01` | needs a sync |
| `0x150405EC` | `-0x1E`, `-0x1D`, `-0x14` to `-0x12`, `-0x09` to `-0x07`, `-0x05`, `-0x04`, `-0x02` | needs a sync |
| `0x150405F4` | `-0x16`, `-0x15` | needs a sync |
| `0x150405FC` | `-0x25` (`G_MOVEWORD`) | record a segment base |
| `0x15040640` | 9-15 | default: report an unknown opcode |
| `0x15040648` | all others | no action |

`func_15040A78` replays a display list from its start, tracks segment bases and calls
the unit's handler table between two given commands. It switches on the unsigned
opcode byte: opcodes below 2 are tested directly (`0x15040B54`-`0x15040B90`), and for
the rest the code subtracts `0xDA`, bounds the result below 6 and loads the target
through the HI16/LO16 pair at `0x15040B6C`/`0x15040B74`, which addresses `0x80098A94`,
the word after the first table. That table is 6 words, 24 bytes (`0x18`),
`0x80098A94`-`0x80098AAB`, all addresses inside `func_15040A78`:

| Target | Opcode | Action |
| --- | --- | --- |
| `0x15040C88` | `0xDA` (`G_MTX`) | next command |
| `0x15040C04` | `0xDB` (`G_MOVEWORD`) | record a segment base |
| `0x15040C90` | `0xDC` (`G_MOVEMEM`) | next command |
| `0x15040C98` | `0xDD` | default: next command |
| `0x15040BA8` | `0xDE` (`G_DL`) | push the return address, follow the called list |
| `0x15040B94` | `0xDF` (`G_ENDDL`) | pop the return address |

The two C switches reproduce all 83 words in the unit's `.rodata`, in function order.
`config/game/us-rodata.ld` maps the section at `0x80098960` as informational data and
asserts the exact `0x14C`-byte extent (`0x134` + `0x18`). The assembler pads the section
to `0x150`; the ROM word under that padding, `0x80098AAC`, is zero, and
`game_6EA90`'s first table starts at `0x80098AB0`. `config/data/us.json` records the
owner. The words before `0x80098960` are the end of a string and zeros.
