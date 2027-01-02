# US scene cylinder-table terminators

Status: accepted in round 43 (batch small-lanes); acceptance results are at
the end.

This unit regenerates **96 bytes** of bank `0C`: the `count` and `id` members
of the terminator record that closes each of the 24 scene cylinder tables
(child 9). The [scene structure record](us_scene_structures.md) already
generates the same record's zero `offset` and excluded these four bytes per
table. That exclusion rested on the statement that native code reads only the
zero offset. The statement is wrong: the collision search loads the
terminator's identifier.

| Unit | Generated | Tables | Bytes |
| --- | --- | ---: | ---: |
| `assets/scenes/cylinder-terminators` | `count` (2) and `id` (2) of each terminator record | 24 | 96 |

No other storage is claimed. The rest of the bank-`0C` remainder (17,676 bytes)
stays in `assets/storage/bank0C/unreconstructed`.

## The terminator is a record of the live group type

A cylinder table is an array of eight-byte records followed by ten-byte
cylinders:

| Offset | Width | Member | Native load |
| --- | ---: | --- | --- |
| 0 | 32-bit | `offset` of the group's cylinders, relative to the table | `15016414`, `15016424`, `15055F2C`, `15055F58` |
| 4 | unsigned 16-bit | `count` of cylinders | `15055F54` |
| 6 | unsigned 16-bit | `id` | `15055F14`, `15055F38` |

`func_150163D0` loads child 9 of bank `0C` into `D_800D18B0`, then walks
eight-byte records until one has a zero offset (`lw 0x8($v0)` at `15016424`,
`addiu $v0, 8` at `1501642C`, `bnel` at `15016430`) and relocates the offsets of
the records before it. The record with the zero offset is therefore the last
element of the array, not a gap after it. Its size is fixed twice over:

- the walk advances by eight bytes and the search below indexes records with
  `sll 3` (`15055F4C`);
- in all 24 tables the first group's cylinders start at `(groups + 1) * 8`,
  directly after the terminator record. The accepted cylinder encoder already
  derives that offset from the typed group count, and the decoder of this unit
  refuses a table where it does not hold.

## The search reads the terminator's identifier

`func_15055E50(actor, wanted)` selects a group (compiled C at
`func_15055E50` in `src/game/actors/actor_movement_combat_and_animation.c`; the instructions below are from the US ROM):

| Address | Instruction | Meaning |
| --- | --- | --- |
| `15055EF0` | `beqz $a1` | a wanted identifier of zero leaves the function |
| `15055F14` | `lhu $t8, 0x6($a2)` | identifier of record 0 |
| `15055F20` | `beq $a1, $t8` | record 0 selected |
| `15055F2C`, `15055F48` | `lw $t9, 0x0($t0)` | offset of the current record |
| `15055F30` | `beql $t9, $zero` | zero offset: leave the function |
| `15055F38` | `lhu $t2, 0xE($t0)` | identifier of the **next** record |
| `15055F40` | `addiu $t0, $t0, 8` | advance |
| `15055F44` | `bnel $a1, $t2` | loop until the identifier matches |
| `15055F54` | `lhu $t1, 0x4($t0)` | count of the selected record |
| `15055F58` | `lw $a1, 0x0($t0)` | cylinder pointer of the selected record |

The loop compares the wanted identifier with the next record's identifier
before it tests that record's offset. When the current record is the last live
group and it does not match, the "next record" is the terminator: `15055F38`
loads the terminator's `id`, the comparison fails, and only then does the next
iteration see the terminator's zero offset and leave. In C:
`while (zone != D_800D18B0[i].id) { if (D_800D18B0[i].pillars == NULL) return; i++; }`.

So the terminator's `id` is a consumed native field, and its value matters. If
it equalled a wanted identifier that no live group uses, the search would
select the terminator, load its `count` at `15055F54` and iterate that many
cylinders from its unrelocated zero pointer. Zero is the one identifier that
cannot be wanted (`15055EF0`), which is why a correct table must store zero
there. `native_audit.py` replays this selection block over the 24 original
tables for every one-byte identifier (both direct call sites, `1504FD6C` and
`150591B4`, pass `lbu 0x1E4` of the actor):

| Replay | Result |
| --- | ---: |
| searches (24 tables x 256 identifiers) | 6,144 |
| searches that load the terminator `id` | 6,064 |
| searches that load the terminator `count` | 0 |
| searches that select the terminator | 0 |
| counterfactual: terminator `id` set to an unused nonzero identifier, searches that then select the terminator and load its `count` | 6,064 of 6,064 |

Live identifiers in the ROM are 1 to 5.

### Limit of the claim: `count` (48 of the 96 bytes)

The terminator's `count` has the same proved type, width and position as the
count of every live record, and the search would consume it if the terminator
were selected. With the stored zero identifier that never happens, so the
stored count is **not dynamically read** in the US game. It is generated here
as a member of a record whose type, extent and participation in the search are
proved, with the value an empty terminator has (no cylinders). A reader who
credits only dynamically read bytes should narrow the unit to the identifier:
change `OWNED = (4, 8)` to `(6, 8)` in `scene_layout_codec.py` (48 bytes,
24 ranges). Nothing else depends on that constant.

## Representation

The unit owns no source file and stores no value. `scene_layout_inputs.encode`
reads only two existing typed sources under `build/assets/scene-fields/us/`:

- `scene-directories/directories.json`: the typed directory tree that places
  child 9 of each scene;
- `scene-cylinders/cylinders.json`: the typed group lists; the number of groups
  places the terminator at `groups * 8` inside the table.

The directory tree is validated by the directory encoder and each group list
by the cylinder encoder. The table owners must equal the scenes whose directory
has a stored child 9, each table must sit at its directory offset, and
`(groups + 1) * 8 + cylinders * 10` must equal the directory extent. The
terminator record is then packed with the live record layout
(`struct '>IHH'` from `{'offset': 0, 'count': 0, 'id': 0}`) and its last four
bytes are emitted; the first four stay with `assets/scenes/cylinders`.

Decoding walks to the zero offset as the loader does and fails when no
terminator lies inside the child, when the first group's cylinders do not
start right after an eight-byte terminator, or when `count` or `id` is not
zero. The unit reads no other scene child and constrains no other storage: with
all 17,676 other unreconstructed bytes of the bank inverted, it decodes and
generates the same 24 spans.

## Authenticated consumers

| Function | Size | SHA-1 |
| --- | ---: | --- |
| `150163D0` | 304 | `5d42be01ef96501de4cbd04700429767b3cc0aa9` |
| `15055E50` | 768 | `f534477307c96c3a7024254c3b6b6a410972d6ae` |

Both spans are already authenticated by the scene structure unit. A scan of the
decompressed GAME code for instruction pairs that form `D_800D18B0` finds two
references, `150163DC` and `15055EF8`, one in each function.

## Verification performed in the research lane

All with the host Python, read-only outside the lane directory
(`build/us/manual-attempts/round-43/bank0C/`; the lane tools named here are not
part of the integration patch):

- `verify.py`: recovers the two typed sources from the ROM, writes them as
  JSON, re-reads only those files, regenerates 24 spans and compares each with
  the ROM and with the bank's unreconstructed ranges: **96 bytes**, exit 0. The
  two recovered files are byte-identical to the published ones.
- `audit.py`: derives the same 96 bytes by direct offset arithmetic over the
  raw directories (no scene codec); 288 of 288 single-byte mutations (three
  values per byte) are rejected by the decoder; 144 source mutations (added or
  removed group, added cylinder, moved or dropped owner, changed directory
  extent, 24 each) are rejected; inverting every other unreconstructed byte of
  the bank changes nothing.
- `native_audit.py`: decodes the instructions above from the decompressed GAME
  code, checks the two span hashes, the reference scan, the call sites and the
  replay table; zero failures.
- `run_tests.py`: 8 unit tests pass.
- `integration/run_overlay_tests.py`: the edited tracked files of the
  integration patch, loaded as an overlay, pass the scene test modules.

## Acceptance

Tested on branch `claude/matching-round-43` on the batch small-lanes tree
(scene cylinder terminators, the bank-08/12/19/17 tables, the bank-04
unreferenced normal models and the small storage remainders, integrated
together) just before this acceptance text was added; the committed code
differs from the tested tree only by a trailing blank line removed from
`scripts/sequence_table_codec.py`. US ROM SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`:

- `./conker build --assets`: `build/us/conker.us.z64: OK`, byte-identical
  US ROM (216 s), with every new or changed builder run by Make;
- `./conker objdiff report`: 0 compile errors; Data matched 64,388,070 ->
  64,396,142 of 65,120,512 (+8,072 for the batch; total unchanged), report
  SHA-256 `b25f694f19f101131943e39e83d54d21f739189421a4fe3d3fa23e6e6a16eaf1`;
- `./conker progress check` valid; `git diff --check` (cr-at-eol) clean;
- focused Docker tests: `test_[ab]*.py` 303, `test_objdiff*.py` 228
  (1 skipped), `test_[rs]*.py` 328 and the new modules' tests pass. The full
  Docker suite was not run.

`assets/scenes/cylinder-terminators`: 96 of 96 bytes in 24 ranges matched;
`assets/storage/bank0C/unreconstructed` 17,772 -> 17,676 bytes;
`assets/scenes/directories` and `assets/scenes/cylinders` unchanged.
