# US character defaults and expression records (bank 11)

Bank `11` stores 186 compressed two-child containers indexed by character model
ID: a 64-byte defaults record and zero to 90 ten-byte expression records. The
186 stored streams occupy **12,271 bytes**. The 1,496-byte directory and 665
alignment and tail bytes already have separate ownership.

All 186 streams (**12,271 bytes**) are rebuilt from typed inputs under
maintainer **RULING 3 (2026-12-20)**: stored bytes with no native consumer may
be exposed as explicitly named `unconsumed_*` fields when a pointer-flow audit
shows no load. Named native fields reproduce 59 of the 64 defaults bytes and 9
of the 10 expression bytes; two further defaults bytes and one expression byte
are constrained zero lanes. Three defaults bytes (`16`, `31`, `32`) are stored
nonzero and have no native consumer (audit below); they are exposed as
`unconsumed_u8_16`, `unconsumed_u8_31` and `unconsumed_u8_32`. Before the
ruling, the rule that a compressed stream with unexplained nonzero storage
stays backing (spawn-record precedent) kept all 186 streams uncredited; the
ruling replaces that rule for this bank only. It does not extend to other
families' unexplained bytes.

## Native ownership

`1503D774` (`src/game/models/model_resources.c`) is the only loader. It returns early
when `D_800D1C90[model]` is set, then calls `1502B6BC` at `1503D7C8` with
relocation count 2 (`1503D7A0`), path depth 2 (`1503D7C0`), bank `0x11`
(`1503D7B8`) and the model index. `1502B6BC` walks the indexed table at
`0xAB1950` through `1502AC88`, expands the stream through `1502B350` and
relocates two eight-byte child records through `1502B4A8`, which masks each
size word to 28 bits and turns a zero-sized child into a null pointer.
`1503D7E8..1503D7F0` then replaces the table slot with the first child pointer.
No other call passes bank `0x11` to the loader family.

`15004F30` clears the 748-byte table (187 pointers). `15084558` frees
`D_800D1C90[model] - 0x10`, the start of the decoded container, which confirms
the 16-byte directory in front of child 0.

The expression child is reached only through the relocated directory:
`1507E908` reads the child-1 pointer at defaults `-8` (`1507E93C`) and returns
`pointer + index * 10`; `1507E968` reads the masked child-1 size at defaults
`-4` (`1507E9C4`) and divides by 10 (`1507E9C8..1507E9D0`). The selector is the
actor's unsigned byte `6F`, so at most 255 records are addressable.

## Defaults record: native loads

Every row is a load whose base register holds `D_800D1C90[model]` on every path
(checked by `tools/taint.py`, a forward dataflow over the complete US
disassembly, and by `verify.py`, which re-decodes each cited instruction word
from the checksum-validated ROM).

| Offset (hex) | Storage | Representative loads | Use |
| --- | --- | --- | --- |
| `00` | s16 | `lh` `1503A1E0`, `1503A52C` | converted to float, times actor scale `150` (`1503A08C`) |
| `02` | s16 | `lh` `15083A60` | copied to actor halfword `160` (`150839B8`) |
| `04`, `05` | u8 | `lbu` `15083A68`, `15083A74`; also `150844D8`, `150844E0`, `1506BF9C`, `1506BFAC` | model-list count and `D_80086CAC` list selector |
| `06` | s16 | `lh` `1508386C`, `15026400` | converted to float, actor `C8` |
| `08..0D` | u8 × 6 | `lbu 8(base)` `1502F0D8`, `lbu 10(base)` `1502F130` | two three-byte blink rows; base is `defaults + 3*channel (+ blink code)` |
| `0E` | u16 | `lhu` `1502E5FC`, `1503574C`, `15080E68`, `1508126C`, `15083C60`, main `800110A8` | converted to float and scaled; `radius` in `src/game/actors/actor_hit_spheres.c` |
| `10` | s16 | `lh` `1502E63C`, `15035768`, `1506260C`, `15080E8C`, `15081230` | converted to float and scaled; `height` in `src/game/actors/actor_hit_spheres.c` |
| `12` | u8 | `lbu` `15083A48`, `15083894` | copied to actor byte `05` |
| `14` | s16 | `lh` `15060C2C` | float, times actor scale `150` (`15060BE0`) |
| `17` | u8 | `lbu` `150573B4`, `15057824`, `15076A2C` | multiplied by three in `15056B08` |
| `18` | u8 | `lbu` `15057580` | converted to float (`15056B08`) |
| `19` | u8 | `lbu` `15057E08` | compared with a local byte (`15056B08`) |
| `1A`, `1C`, `1E` | s16 | `lh` `15062C84`, `15062CA8`, `15062CCC`; also `15184308`, `1518433C`, `15184338`, `151C8824` | scaled by actor `14C`/`150` (`15062BDC`) |
| `20`, `22`, `24` | s16 | `lh` `15062C18`, `15062C3C`, `15062C60` | scaled by actor `14C`/`150` (`15062BDC`) |
| `26` | u8 | `lbu` `1503A100` | 64-byte matrix slot index |
| `27` | u8 | `lbu` `15060C30` | 64-byte matrix slot index |
| `28` | u8 | `lbu` `1505347C`, `15053634` | `flags` in `src/game/actors/actor_death.c` |
| `29` | u8 | `lbu` `15083AA4`, `1502DD14`, `1502DD44` | `D_80084230` selector, counted from 1 (0 for none) |
| `2A` | u16 | `lhu` `150839F0` | default for actor halfword `10` |
| `2C..2F` | s8 × 4 | `lb` `1503B3C0`, `1503B3C4`, `1503B46C`, `1503B468` | converted to float factors (`1503A830`) |
| `30` | s8 | `lb` `1503A284` | float, times actor scale `150` |
| `33` | s8 | `lb` `15083A38` | copied to actor byte `2CB` |
| `34` | 32-bit | `lw` `15083A40` | copied to actor word `2CC` |
| `38` | u8 | `lbu` `15083A98`, `15084500` | added to the model-list count |
| `39` | u8 | `lbu` `15083A30` (`15083A20`) | copied to actor byte `13B` |
| `3A` | u8 | `lbu` `1503A108` | float, times actor scale `150` |
| `3B`, `3C` | u8 | `lbu` `15083A50`, `15083A58`; `1507E670`, `1507E6A0` | texture selectors, actor bytes `68`, `69` |
| `3E` | u16 | `lhu` `1502E6A4` | override tested against zero |

The blink rows need one remark. `1502F01C` loops over two channels
(`1502F15C`, `bne` against 2), multiplies the channel by three
(`1502F0C4..1502F0C8`) and adds the actor's blink code when it is below ten
(`1502F0A8`, `slti 0xA` on the `lbu` code). The second load uses displacement
10 with no code, that is, the third byte of the row. Stride three and two
channels define the six row bytes `08..0D`, the matched C view
`u8 choices[2][3]` (`src/game/actors/actor_draw_and_pose.c`). The indexed load
(`lbu 8(t3)` at `1502F0D8`, address `defaults + 3*channel + code`) is bounded
only by the code being below ten, so it can address `defaults+08..+14`: channel
0 reaches `08..11` and channel 1 `0B..14`. That reach includes the zero lane
`13` but cannot reach `16`, `31` or `32`.

Names keep native offsets and widths, as in the spawn-record precedent. The
"use" column is context, not a claim about gameplay meaning.

## Expression record: native loads

| Offset | Storage | Loads | Use |
| --- | --- | --- | --- |
| `0`, `1` | u8 | `lbu` `1507E630`, `1507E63C`; `1502F100`, `1502F110` | plus ten, actor blink codes `6C`, `6D` |
| `2` | u8 | `lbu` `1507E608` | actor morph selector `134` |
| `3` | u8 | `lbu` `1507E620`, `1507E5AC` | actor morph duration `135` |
| `4` | u8 | `lbu` `1507E5E8`, `1507E53C`, `1507E898` | action selector for `1507EA44` |
| `6` | u16 | `lhu` `1507E5EC` | third argument of `1507EA44` |
| `8`, `9` | u8 | `lbu` `1507E648`, `1507E678` | nonzero overrides actor selectors `68`, `69` |

Byte `5` is zero in all 258 records and has no load. It is a constrained zero
lane: not exposed, not called padding.

## Generated structure

The directory is generated from the record count: `(16, 64)` and
`(80, 0x80000000 | 10*N)`, or `(0, 0x80000000)` when `N` is zero, matching the
null-pointer rule of `1502B4A8`. The decoded container ends with the minimum
zero padding to a 16-byte boundary (188 bytes over the bank). The decoder
rejects any other directory, extra padding or nonzero padding. All 186
containers satisfy these rules. Decoded sizes total 17,648 bytes: 2,976
directory, 11,904 defaults, 2,580 expression and 188 padding bytes.

## Bytes with no native consumer

`tools/taint.py` follows the table base, each loaded element pointer, stack
spills, register copies and constant or variable offsets through every basic
block of every function in the game, main and debugger disassemblies. It
reports 33 reference sites (32 game, 1 main) in 30 functions, no store of the
pointer to memory, no arithmetic on it other than constant or indexed field
addressing (it is otherwise only compared with null or another table element),
and one call that receives it (`100043B4`, the free in `15084558`). No other
symbol lies inside the 748-byte table. A raw scan of the game code for
`lui 0x800D` followed by a displacement in `1C90..1F7C` finds the table base
and five unrelated constants, never another element. A variant that never
kills a tainted register and a variant that keeps taints across calls add no
further record offsets. (`tools/taint.py` and its saved output are round-43
research aids kept outside the tree under
`build/us/manual-attempts/round-43/bank11/`.)

| Offset | Stored values | Neighbouring loads that bound the width |
| --- | --- | --- |
| `13` | 0 in 186 records | `12` u8, `14` s16 |
| `16` | 1 in eight records, else 0 | `14` s16, `17` u8 |
| `31` | 0xFF in 186 records | `30` s8, `33` s8 |
| `32` | 100 in 184 records, 200 in two | `30` s8, `33` s8 |
| `3D` | 0 in 186 records | `3C` u8, `3E` u16 |

`13` and `3D` are constrained zero lanes. `13` is not free of native loads: it
lies inside the indexed blink-row reach above (channel 1, code 8), and it stays
a constrained zero lane. `16`, `31` and `32` cannot be: they
are nonzero storage with no load. This is a bounded static negative, not proof
that no execution reads them; a computed address outside the modelled pointer
flow would escape it. No runtime trace was taken. RULING 3 (2026-12-20)
accepts this pointer-flow audit as sufficient to expose them as named
`unconsumed_*` fields; their gameplay meaning is not claimed.

## Representation and compression

`character_defaults_codec.py` accepts only the named integers above with
native range checks; `bool`, floats, extra and missing keys fail. Strict mode
has no key for bytes `16`, `31`, `32` and rejects records that store them
nonzero. `unconsumed=True` (the default, `UNCONSUMED_RULING = True` in
`character_defaults_inputs.py` under RULING 3) adds `unconsumed_u8_16`, `unconsumed_u8_31` and
`unconsumed_u8_32`. With those three values, a fresh big-endian decoded-size
prefix and level-six raw DEFLATE reproduce all 186 stored streams, 12,271
bytes, from JSON alone. No compressed byte array, token sequence, patch table
or raw record enters the encoder.

## Integration

`scripts/character_defaults_codec.py` and `scripts/character_defaults_inputs.py`
form a child of the `bank11` asset-directory part (spawn-record precedent):
`asset_directory_build.py` validates the 33 consumer spans, splices each fresh
stream into the packed bank object and records the child's input hashes.
Editable sources are `manifest.json` and `defaults.json` in
`build/assets/asset-directories/us/bank11/character-defaults/`; recovery is
`./conker asset-directories recover --part bank11`. The objdiff family
`character defaults` reports `assets/character-defaults/bank11` with one range
per stream after whole linked-bank verification. The directory unit (1,496
bytes), the alignment ranges (665 bytes) and the parent sources are unchanged.

## Validation

`verify.py` (round-43 review aid) authenticates 33 complete native consumer
spans by SHA-1, re-decodes 50 cited load instructions and ten further
instruction words, writes the JSON inputs, re-reads only them and compares
fresh streams with the checksum-validated ROM (SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`).

- Strict mode (no ruling): 0 streams, 186 excluded for unexplained storage.
- Under RULING 3: 186 streams, 12,271 bytes, exactly the 164 former
  unreconstructed spans of bank 11; 10,434 single-field mutations each change
  the fresh decoded bytes, and only within that field's own byte range.
- Inputs hold only named integers; no byte array, hex string or token list.

Acceptance at integration (2026-12-20): `tests/test_character_defaults.py` 16
OK (ROM-backed tests ran), `test_objdiff*` 228 OK, `test_asset_build*` 53 OK;
`./conker build --assets` byte-identical US ROM; `./conker objdiff report`
0 compile errors, `assets/character-defaults/bank11` 12,271 / 12,271,
`assets/storage/bank11/unreconstructed` removed, total data unchanged at
65,120,512; progress check valid; whitespace clean.
