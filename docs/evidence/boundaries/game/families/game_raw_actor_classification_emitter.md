# US actor-state and descriptor-emitter groups

Evidence type: `structural_analysis`

These working families use older local `mkst/conker` navigation ranges
(commit `3adf229175c037c771f251f169f9dd80ca306924`,
`conker/conker.us.yaml`) as context. Original filenames and exact historical
compilation units remain unknown. The emitter range was first narrowed from
the older `0xE68B0:0xE9890` interval; the data shows that the whole interval
is one object after all, and it is one unit again
([merge evidence](#merged-object-at-0xe68b00xe9890)).

## Actor-state group: `0x3B7C0:0x3CF20`

`1503B9BC` obtains actor state through `+0x31C`, then `+0x11C`.
It calls local `1503B7C0` when this state is absent, and the initializer
allocates and clears its `0x50` bytes and seeds state at `+0x44/+0x4C`.
The main routine then calls local `1503B95C` at `0x3BA44` and its final
geometry helper `1503CB98` at `0x3CB70`.

The otherwise isolated-looking classifier `1503B840` sets actor byte
`+0x2FB` bits 1 or 2 according to actor type and IDs from the tables
`8009877C:80098836`. `1503B95C` reads these exact bits from indexed
address `800CC5CB + actor_index * 0x32C`: `800CC5CB` equals the actor
array base `800CC2D0` plus `0x2FB`. It suppresses the state path according
to those bits and clears state byte `+0x4E` for bit 2. This concrete writer/
reader relationship connects the classifier to the rest of the five-member
family. The last helper returns and pads to the existing aligned end.

## Descriptor-driven emitter: `0xE68B0:0xE7290`

`150E68B0` derives position and emission parameters through three tables,
with signed descriptor selectors and `-1` as the absent value:

| Owned US table | Local callbacks | Dispatch instructions |
| --- | --- | --- |
| `80088A20` | `150E6E34`, `150E6ED8`, `150E6F18` | `0xE6988:0xE69AC` |
| `80088A2C` | `150E6FAC`, `150E70CC` | `0xE693C:0xE6960` |
| `80088A34` | `150E70EC`, `150E71E4` | `0xE6A20:0xE6A44` |

The constructor then calls `151491F4` with update selector `0xF` and
copies `0x44` custom bytes to object `+0x28`. That wrapper forwards the
update selector to `15149130`, which stores it at object `+0x11`.
The emitter engine's table `8008A4E8` therefore selects `150E6B84` at
owned slot `8008A524`. That update consumes the custom parameters and
spawns effects. This accounts for all nine entries through actual dispatch
paths, beyond their contiguous table addresses. The following `150E7290`
begins a separate composite factory and is excluded.

## Merged object at `0xE68B0:0xE9890`

The first review ended `game_113D60` at `0xE7290` and registered the next four
ranges as units of their own: `game_114740` (`0xE7290:0xE76D0`, 2 entries),
`game_114B80` (`0xE76D0:0xE88C0`, 9), `game_115D70` (`0xE88C0:0xE8A80`, 2) and
`game_115F30` (`0xE8A80:0xE9890`, 7). Those four boundaries are not object
boundaries. The five ranges are one original object and are now one unit,
`src/game/game_113D60.c`: 29 entries, 12,256 bytes, range SHA-1
`9a1a34f17b9c46d9b81c02820b7b85a32e175d8e`.

An object's `.rodata` and `.data` each start on a 16-byte address, and data
that does not start on one is in the object of the data directly before it
([the rule and its test](../../../data-layout/game_rodata_tables.md#which-object-a-table-that-the-unit-does-not-read-belongs-to)).
Every one of the five ranges is tied to a neighbour by that rule. Addresses
are the US ROM's; "reads" is every reference of the reference assembly.

| Range | Its `.rodata` | Its `.data` | What ties it to the others |
| --- | --- | --- | --- |
| `game_113D60` | table `0x800A1190`-`0x800A11D0` (`func_150E68B0`), eight line segments `0x800A11D0`-`0x800A1290` (through its pointers in `.data`), literals `0x800A12F8`-`0x800A1340` | `0x80088A20`-`0x80088A5C`: three callback tables and eight segment pointers | its first literal, `0x800A12F8`, follows two tables of `game_115F30` off a 16-byte address; its `.data` runs on into `game_114740`'s at `0x80088A5C` |
| `game_114740` | literals `0x800A1340`-`0x800A1350` | `0x80088A5C`-`0x80088A68`: the eight bytes `func_150E7290` copies and the byte `func_150E75A0` copies | `0x80088A5C` is not a 16-byte address and follows `game_113D60`'s pointer table directly; its `.data` ends at `0x80088A68`, where `game_114B80`'s begins |
| `game_114B80` | table `0x800A1290`-`0x800A12F0` (`func_150E81A8`), literals `0x800A1350`-`0x800A1378` | `0x80088A68`-`0x80088A80`: the two twelve-byte lists `func_150E76D0` copies | `0x80088A68` is not a 16-byte address and follows `game_114740`'s byte directly; its table stands between `game_113D60`'s segments and `game_113D60`'s literals |
| `game_115D70` | literal `0x800A1378` | `0x80088A80`-`0x80088A88`: the eight bytes `func_150E8930` copies | `0x800A1378` is not a 16-byte address and follows `game_114B80`'s last literal directly |
| `game_115F30` | tables `0x800A12F0` and `0x800A12F4` (`func_150E93DC`), literals `0x800A137C`-`0x800A13E8` | none | `0x800A137C` is not a 16-byte address and follows `game_115D70`'s literal directly; its two tables stand directly before `game_113D60`'s first literal, off a 16-byte address |

So `0x80088A5C` and `0x80088A68` join the first three ranges, `0x800A1378`
and `0x800A137C` the last three, and `0x800A12F4` and `0x800A12F8` the last
with the first. No range is covered only by standing between the others.

The `.data` bytes from `0x80088A5C` on are read as initializers of local
arrays: each of the four functions copies its bytes to the stack and reads
only the copy, and the functions compile to the ROM's code with the arrays
written as `s32 pair[2] = { 4, 5 };` and the like. An initializer of a local
can only stand in the object of its function. The bytes do not prove that
reading: a global of a wrapper struct type, defined in another object and
copied into the local, gives the same code, which is how these units matched
before. What speaks for the reader's object is that four independent items
(`0x80088A5C`, `0x80088A68`, `0x800A1290`, `0x800A12F0`/`0x800A12F4`) would
otherwise each be exported for one foreign reader, and that the array copies
need a wrapper type as globals. Three of the five units are tied without the
premise: the literals of `game_114B80`, `game_115D70` and `game_115F30`
follow one another off 16-byte addresses.

The order agrees with one object as well. IDO writes an object's `const`
tables first, in source order, and then every float literal in function order
([order inside one object](../../../data-layout/game_rodata_tables.md#order-inside-one-object)).
The ROM has the tables of three of the ranges together at
`0x800A1190`-`0x800A12F8` and then the literals of all five in function order
up to `0x800A13E8`; eight zero bytes end the object at `0x800A13F0`, where
`game_116D40`'s literals start. In `.data` the five ranges' bytes stand in
function order from `0x80088A20` to `0x80088A88`, with eight zero bytes up to
`0x80088A90`, where `game_118670`'s `.data` starts.

The code neither adds to this nor contradicts it. Each of the four inner
boundaries is the word after the delay slot of a `jr $ra` (`0x150E7288`,
`0x150E76C8`, `0x150E88B8`, `0x150E8A78`), with no padding word, but each
function before a boundary ends on a 16-byte address by itself, so no padding
would stand there between two objects either. Two padding words stand before
`0x150E68B0` and two after the last function's delay slot at `0x150E9884`.
The older navigation ranges named at the top of this page also had
`0xE68B0:0xE9890` as one range; that is context, not evidence.

Compiled as one object with the project's compiler and flags, the unit's
`.text` (12,256 bytes), its whole `.rodata` (`0x260` bytes with the
assembler's padding) and its whole `.data` (`0x70` bytes) equal the ROM at
`0x150E68B0`, `0x800A1190` and `0x80088A20`, with every relocation resolved.
That is a per-object comparison. The merged object and the GAME image were then built with `./conker progress integrate`: the integrated image is byte-identical to the ROM's and every placed range verified.

What the merge does not decide: `game_113480` and `game_1136E0` link between
`game_112F90` and this object and have no `.rodata` of their own, and
`0x800A1190`, `0x800A11D0` and `0x800A1290` are 16-byte addresses. The bytes
therefore do not exclude that one of those two units, or an object that holds
only data, defined the tables at `0x800A1190`-`0x800A12F0`. None of them reads
the tables; every reader is in this object, the tables run on into this
object's literals without a gap, and `0x800A12F0` and `0x800A12F4` are this
object's by alignment. The tables are defined here on that ground
([GAME constant tables](../../../data-layout/game_rodata_tables.md)).

The dispatch evidence of the section above still describes the first nine
entries. The start at `0xE68B0` and the end at `0xE9890` are unchanged and
rest on the first reviews; both have padding words in the code and zero bytes
that end an object in the data.

## Mechanical review

All raw instruction words equal the owned US code image. An independent
US beta-index CSV check confirms every member and span. Both ranges are
16-byte aligned, with no missing/overlapping words or conditional branches
crossing their boundaries. The emitter has nine strong debug correlations
and eight strong ECTS correlations; the actor group has only one weak debug
correlation, so its grouping rests on the US structural evidence above.
All members remain `raw_asm`; these mappings claim no matched C.

### `src/game/game_68C70.c`

Range `0x3b7c0:0x3cf20`; 5 entries, 5,984 bytes.
SHA-1: `98c05bf3066a13d83df5d67a4e979bae28a5004a`.
debug: 1 correlations, 0 strong.
ects: 0 correlations, 0 strong.

| Entry | Raw span |
| --- | ---: |
| `func_1503B7C0` | `0x80` |
| `func_1503B840` | `0x11c` |
| `func_1503B95C` | `0x60` |
| `func_1503B9BC` | `0x11dc` |
| `func_1503CB98` | `0x388` |

### `src/game/game_113D60.c`

The first nine entries of the unit, which now runs to `0xE9890`
([merge evidence](#merged-object-at-0xe68b00xe9890)).

Range `0xe68b0:0xe7290`; 9 entries, 2,528 bytes.
SHA-1: `04bfcf676967959266bc38f2dde3381965c7276a`.
debug: 9 correlations, 9 strong.
ects: 9 correlations, 8 strong.

| Entry | Raw span |
| --- | ---: |
| `func_150E68B0` | `0x2d4` |
| `func_150E6B84` | `0x2b0` |
| `func_150E6E34` | `0xa4` |
| `func_150E6ED8` | `0x40` |
| `func_150E6F18` | `0x94` |
| `func_150E6FAC` | `0x120` |
| `func_150E70CC` | `0x20` |
| `func_150E70EC` | `0xf8` |
| `func_150E71E4` | `0xac` |

## Integration result

Both groups integrated on the first attempt. The complete US game overlay
is byte-identical: 2,072,880 bytes, SHA-1
`90d7bf2f61e5fd4e2e6b72ea4d21ce9447382fe5`. All 14 entries remain
raw ASM; this validates layout preservation.
