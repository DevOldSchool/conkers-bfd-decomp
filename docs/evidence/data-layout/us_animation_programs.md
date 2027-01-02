# US animation programs (bank 0F, record-granular behavior storage)

Bank `0F` holds 152 stored entries. The [animation-control](us_animation_control_reconstruction.md)
and [collision-control](us_collision_controls.md) families rebuild 98 of them.
This family rebuilds the other **54 entries / 61,224 stored bytes** from the same
native records. No bank-0F entry stays unreconstructed.

| Group | Entries | Stored bytes |
| --- | ---: | ---: |
| Record fill only | 37 | 26,480 |
| Record fill + event streams no route points at | 10 | 12,141 |
| Present, empty behavior map | 2 | 64 |
| Record fill + unreferenced streams + unconsumed collision byte `+33` + interior event records (entries 0, 128) | 2 | 20,821 |
| One action record the header does not link (entry 21) | 1 | 712 |
| One behavior program no map record names (entries 40, 119, identical) | 2 | 1,006 |
| **Rebuilt** | **54** | **61,224** |

The first batch credited 49 entries (38,685 bytes); entries 0 and 128 were
added in a second commit (see [Entries 0 and 128](#entries-0-and-128)), and
entries 21, 40 and 119 under a later ruling (see [Entry 21](#entry-21) and
[Entries 40 and 119](#entries-40-and-119)). Unless
a section says otherwise, the validation figures below are those of the first
49 entries.

## Credit ruling (maintainer, 2026-12-20)

Ruling 3 of the round-43 data reconstruction: stored bytes with no native
consumer may be exposed as explicitly named fields when a pointer-flow audit
shows no load. The ruling names the bank-0F unreferenced event streams, so the
ten entries that hold them (16, 52, 56, 58, 75, 81, 83, 88, 96, 165; 12,141
stored bytes) are credited with the rest of the family. Those streams stay in
the record's `events` list with no route index pointing at them; the inputs
module pins the fact per entry (`unreferenced_event_stream`), so no other
entry can gain one by editing. The same ruling covers collision byte `+33`,
which entries 0 and 128 expose as the named field `unconsumed_33`; it amends
the [collision-control record](us_collision_controls.md)'s earlier rule that
the byte is not exposed.

The earlier "complete zero instructions remain explicit" reading of the
[animation-control record](us_animation_control_reconstruction.md) is
superseded for this family's own entries only; the 98 earlier entries keep
their explicit instructions.

**Ruling of 2026-12-24.** The maintainer approved a named unlinked action
record pinned to entry 21 and a named unreferenced behavior program pinned to
entries 40 and 119. This is a change: until then this record left the three
entries unreconstructed, because the header of 21 says there is no action table
and no map record locates the second program of 40 and 119, and the answer of
2026-12-23 had left them uncounted. The rule covers those three entries only.

What the earlier codec could not express is how stored behavior programs are
filled, that the event area can hold a complete stream no route points at,
and that a behavior map can be present but empty. Nothing else is new: the
record layouts, field names and limits are those of the two earlier families.

The lane scripts named below (`verify.py`, `audit.py`, `byte33_flow.py`) ran
from the round-43 working directory and are not tracked; the production modules
are `scripts/animation_program_codec.py` and `scripts/animation_program_inputs.py`,
and the audit figures are in `us_animation_programs.json` (in Git history).
That JSON is the round-43 snapshot: it predates the later rulings and still lists entries
21, 40 and 119 as excluded.

## Native consumers

Every function below is guarded by SHA-1 in one of the three families.

- `func_1503D660` (`0x1503D660`, [`model_load_animation_routes`](../../../src/game/models/model_resources.c#L244)) loads a
  bank-`0F` entry, relocates header words 0, 1 and 2 when nonzero and stores
  the route base (`+16`) in `D_800D1588`. `func_1503D45C` (`:156`) relocates
  eight-byte behavior-map records until a zero pointer. `func_1503D484`
  (`:174`) walks eight-byte routes to descriptor 999 and relocates every
  nonzero event pointer.
- `func_1505E0C4` (`src/game/actors/actor_movement_combat_and_animation.c:3500`) copies a route's event
  pointer to the actor. `func_1506AD30` (`0x1506AD30`,
  [`actor_run_animation_events`](../../../src/game/animation/actor_animation_events.c#L119)) indexes twelve-byte records from that pointer:
  float time at `+0`, id byte at `+7`, parameter word at `+8`. It handles a
  record only while its time is below `900.0`, calls `D_800863FC[id]` only for
  a nonzero id, and stops at the first record whose time exceeds the requested
  time. The stored terminator is time `999.0` with zero id and parameter.
- `func_1507BC14` (`0x1507BC14`, `src/game/actors/actor_script_commands.c:2383`) is the behavior
  interpreter: a byte `>= 0xF7` is a one-byte marker (`command++`); any other
  byte is an opcode followed by four parameter bytes, dispatched through
  `D_80086730`, then `command += 5`. `func_15075400` (`0x15075400`, `:31`)
  resolves branch operands over the same grammar.
- `func_15075DE8` (`0x15075DE8`, `src/game/actors/actor_script_commands.c:271`) is slot 8 of
  `D_80086730`. It sets the command pointer to `func_1507BB28(0, key) - 5`,
  which the interpreter's `+= 5` turns into the start of the selected
  program: opcode 8 is an **unconditional jump to another program**. Slot 0 is
  `func_1507735C` (`:726`), an empty function. `verify_dispatch` checks both
  table slots against the ROM data section.
- `func_1507BB28` (`0x1507BB28`, `src/game/actors/actor_script_commands.c:2343`) selects a
  program. If the map pointer at route base `-0x10` is null it returns the
  built-in `gActorDefaultScript`; if the map is present but has no record with the
  requested key it searches the built-in table `gActorFallbackScriptEntries`. An absent map
  (header word 0) and a present map whose first record is the zero sentinel
  are therefore different native states.
- `func_1505E7CC` (`src/game/actors/actor_movement_combat_and_animation.c:3703`) and `func_1505959C` (`:1475`)
  read the action table through header words 2 and 3.
- Collision records are reached only through `func_1505C1A4`
  (`src/game/actors/actor_movement_combat_and_animation.c:2683`), called by `func_1505D024` (`:3086`) and
  `func_1505C7D8`, which pass the table to `func_1505B9C4` (`:2478`) and
  `func_1505C1E4`.

| Function | Size | SHA-1 | Guarded by |
| --- | ---: | --- | --- |
| `0x1505C1E4` | 1,524 | `6c1a611855d77324c703fd0a9d47932094e18333` | this family |
| `0x1505D024` | 416 | `85eed7d2c7be1c6e9941c600ad732353fb8dbd5a` | this family |
| `0x1507BC14`, `0x15075400`, `0x15075DE8`, `0x1507735C`, `0x1507BB28`, `0x1506AD30`, `0x1503D45C`, `0x1503D484`, `0x1503D660`, `0x1505E0C4`, `0x1505E7CC`, `0x1505959C` | — | unchanged | animation controls |
| `0x1505B9C4`, `0x1505C1A4`, `0x1505C7D8` | — | unchanged | collision controls |
| `D_80086730[0]`, `D_80086730[8]` | 4 each | `0x1507735C`, `0x15075DE8` | this family (`verify_dispatch`) |

## Record-granular program fill (47 of the 49 entries)

The earlier codec ends a program with 0..3 alignment bytes and rejects a
four-byte zero run as an "incomplete instruction tail". The stored rule is:

> a program's instructions and markers occupy `L` bytes; storage is zero-filled
> to `5 * ceil(L / 5)` bytes — a whole number of the interpreter's five-byte
> records — and then to the four-byte boundary.

Markers are one byte, so a program with markers usually ends inside a record.
The extent each program occupies is independently fixed by the behavior map:
it runs from its own map pointer to the next larger map pointer, or to the map
itself for the last program.

`audit.py` applies the rule, without using the codec, to **every map-bounded
program region of all 152 bank-0F entries**:

| Regions | Rule gives the exact extent | Fill exceeds four-byte alignment | Exceptions |
| ---: | ---: | ---: | ---: |
| 1,054 | 1,052 | 339 | 2 |

The rule has no free parameter. Of the 339 programs whose fill exceeds minimal
alignment, 244 are in the entries rebuilt here, 44 are in the 98 entries the
earlier families rebuild, and the rest are in the five entries the first batch
left unreconstructed. The two exceptions are one region each in entries 40 and 119
(identical entries), where the region holds a second program; each of the two
programs follows the rule by itself (see
[Entries 40 and 119](#entries-40-and-119)).

**No native code computes the fill, and none executes it.** 1,047 of the 1,052
conforming programs, including all 339 whose fill exceeds alignment, end with
opcode 8, the unconditional jump above, so control never falls through the
last instruction into the fill. The other five are a one-instruction program
(opcode `0x31`) in entries 16 and 56 and the shifted program described below;
their fill is three bytes and one byte, which is plain four-byte alignment.

This supersedes, for these entries, the reading in the animation-control
record that "complete zero instructions therefore remain explicit
instructions": a run of five to seven zero bytes after a final opcode-8 jump is
storage fill of fixed, derivable length, not an authored opcode-0 instruction.
The 98 earlier entries are not changed by this family; the codec here decodes
and re-encodes all of them, reading their 44 explicit final all-zero
instructions as fill.

Consequences in the codec: the fill is derived, never stored. A program may
not end with an all-zero instruction (it would be indistinguishable from
fill); none does in the ROM, and no program contains one anywhere else. A fill
of any other length is rejected on decode.

One program (index 5 of entries 32, 140 and 147, identical bytes) is stored
with a four-byte group `6B 00 00 00` where every other use of opcode `0x6B`
has five bytes. The interpreter grammar is the only authority, so the codec
decodes what `func_1507BC14` would read: shifted instructions ending in
`{opcode 0, parameters 4,0,4,0}`. These are the only opcode-0 instructions in
the family. The region is 96 bytes under either reading. Nothing is
re-interpreted or repaired.

## Event streams no route points at (entries 16, 52, 56, 58, 75, 81, 83, 88, 96, 165)

The event area starts after the route sentinel and ends at the next stored
section. The earlier decoder walked only route-referenced streams and reported
anything else as "unexplained event gaps"; its encoder cannot emit a stream
without a route.

`audit.py` tiles the event area of every bank-0F entry, again without the
codec, with twelve-byte records closed by the `999.0` record:

| Entries | Exactly tiled | Streams | Nonzero route event pointers | On a stream's first record | Inside a stream | Elsewhere |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 152 | 151 | 1,316 | 1,464 | 1,460 | 4 | 0 |

The untiled entry is 21, whose unlinked action record follows the last stream
(see [Entry 21](#entry-21)), and the four interior pointers are in entries 0 and
128, which are rebuilt with
the named `event_record` (see [Entries 0 and 128](#entries-0-and-128)). In the other 149 entries the event
area is nothing but complete streams, and every route pointer is the start of
one. 31 streams in 12 entries have no route; 17 of them (53 events) are in the
ten entries of the first batch, the rest in entries 0 and 128.

The codec therefore decodes the area as consecutive sentinel-terminated
streams and lets routes reference them by index. For the 17 streams:

- each is closed by the same `999.0` record, and all records satisfy the same
  limits as referenced ones (finite time in `[0, 900)`, zero bytes `+4..+6`);
- times are non-decreasing in every one;
- every nonzero id selects a game-code address in `D_800863FC`, whose 165
  slots are code addresses or null (`audit.py` checks this for all 1,816
  events with a nonzero id in the 49 entries);
- every id they use (7, 53, 70, 82, 85, 97, 103, 110, 122, 141) is also used by
  route-referenced streams;
- one is empty (a lone sentinel, entry 96).

What is **not** proven: that any code reaches these streams. Statically none
does — only route pointers lead into the event area. They are authored event
data without a route, typed like their live neighbours. This is accepted on
structure, not on a native reader, and is credited under the 2026-12-20 ruling
above.

Correction of 2026-12-23: one of them is reached statically. In entries 0 and
128, record 0 of stream 314 has event id 161 (`func_1507488C`) with parameter
`0x0200FF00`, which adds 2 to the event index when the actor flag at `+0x2E4`
is set; `func_1506AD30` then increments, so the reader lands on record 0 of
stream 315, which has no route pointer. It is the only skip past a sentinel
among the bank's index-writing events. See
[the follow-up](us_unreconstructed_followup.md#bank-0f-entries-21-40-and-119-1718-bytes).

Entries 83 and 165 (identical, 5,462 of the 12,141 bytes) are the weakest
part: their one unreferenced stream begins with four all-zero records
(time 0.0, id 0, parameter 0) before five real events. `func_1506AD30` treats
id 0 as "no callback", so these are valid native records on the record grid
inside a terminated stream, but the only route-referenced all-zero records in
the bank are in entries 0 and 128 (rebuilt in the second commit). The
inputs module pins this as its own reviewed fact (`zero_event_record`), so no
other entry may contain such a record.

## Present, empty behavior map (entries 36 and 48)

Header word 0 is nonzero and points at a map whose first record is the zero
sentinel; there are no programs. The earlier encoder writes header word 0 as
zero whenever the binding list is empty. `behaviors` is therefore `null`
(absent, header 0) or a list (present, possibly empty); `func_1507BB28`
distinguishes the two as described above.

## Representation and compression

Each entry is one JSON object: `routes` (`descriptor`, `duration_index`,
`event`), `events` (lists of `frame`, `opcode`, `argument`), `actions`
(`selector`, `sound`, `response`, three `phases`), `collisions` (the 15 fields
of the collision-control record), `programs` (lists of
`{opcode, parameters[4]}` or `{marker}`) and `behaviors` (`selector`,
`program`). These are the field names and granularity of the two existing
families. Header words, pointers, sentinels, fill and alignment are derived.
Every program must be referenced by the map, because only a map pointer
locates a program in native storage; the one exception is the program pinned to
entries 40 and 119.

Decoding fails closed: every accepted payload must re-encode to itself, so no
byte can be accepted without being explained by a field or a derived rule.
The stored unit is the native four-byte decoded length plus raw DEFLATE; the
fresh output of `rzip_bounded.encode_payload` (the repository's own bounded
DEFLATE encoder, [evidence](us_independent_deflate.md)) equals all 49 stored
streams. zlib level 6 produces the same 49 streams. No compressed byte, token
sequence or per-entry recipe is an input.

## Independent validation

`verify.py` writes the typed inputs, rebuilds all 49 streams in a child
process that reads only those JSON files, and compares them with the ROM:
49 spans, 38,685 bytes, all equal, all inside the lane's unreconstructed
ranges; SHA-256 of the claimed bytes
`f7b7e970ca8fa354ee15b24594cd93cc045681334088ff06c0cb409aa538aaf5`. It also
checks that the codec refuses each of the five entries the first batch left unreconstructed
and that claim plus remainder is the whole lane (61,224 bytes).

`audit.py` uses a reader written separately from the codec that follows the
native pointers and checks each typed value at its native offset:

| Routes | Streams | Events | Actions | Collisions | Programs | Instructions | Markers | Bindings |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 1,261 | 517 | 1,824 | 111 | 98 | 651 | 8,530 | 691 | 672 |

- 54,809 scalars checked; 54,809 single-field mutations each changed only the
  bytes of that native field.
- Each of the 56,159 zero bytes of the 49 decoded payloads set to one: 22,824
  payloads rejected, 33,335 decoded as a changed typed field that re-encodes
  to exactly the changed bytes.
- One bit flipped in each of the 97,296 decoded bytes: 27,817 rejected, 69,479
  decoded as a changed typed field. No byte changes without either a
  rejection or a visible field change.

14 unit tests (`tests/test_animation_programs.py`) cover the fill rule, stream bounds, map presence, the
rejected native facts, invalid values, dispatch-table evidence and bank
composition (49 + 5 + 16 + 82 = 152 entries).

## Entry 21

712 stored bytes, 2,032 decoded; credited by the ruling of 2026-12-24.

The six event streams end exactly at decoded 1196 and the collision table that
header word 1 names starts at 1220. The 24 bytes between them have the size,
position and layout of a one-record action table, but header words 2 and 3
(table offset and size) are zero, so the header does not link them.

- With words 2 and 3 set to 1196 and 24, the ordinary codec decodes the whole
  entry with one action record. Writing the two words back as zero gives the
  stored payload, and the bounded DEFLATE encoder gives the 712 stored bytes.
- The record equals the complete action tables of entries 7, 8 and 10 byte for
  byte and occurs in no other bank-0F payload.
- **No code was found that reads it.** The four action readers
  (`func_150562FC`, `func_1505959C`, `func_1505E7CC`, `func_1505E874`,
  `src/game/actors/actor_movement_combat_and_animation.c`) take the table from header word 2, which
  `func_1503D660` relocates only when it is nonzero. That the record is a
  leftover whose link was removed is an inference.

The typed record is the ordinary one with its action in `actions` and the key
`unlinked_action_table: true`; the encoder then writes header words 2 and 3 as
zero. Both codec directions refuse this form unless the caller names the fact
`unlinked_action_table`, the inputs module names it for entry 21 only, and the
form is limited to one record directly between the last event sentinel and the
next section. Any other entry with that shape is still refused. The manifest's
`notes` repeat that nothing was found that reads the record.

## Entries 40 and 119

Two identical 503-byte streams (1,006 bytes; 1,280 decoded each); credited by
the ruling of 2026-12-24.

The map-bounded region 620..744 holds two programs. The key-16 program ends
with the unconditional jump at 681 and its derived fill ends at 688. A second
well-formed program follows: ten instructions and one marker (51 bytes), also
ending with the jump, whose derived fill closes exactly at 744.

- **No code was found that reaches the second program.** No map record names it,
  and no halfword or word in the entry holds 688 or 672, its offsets from the
  file start and from the route base. The control-flow audit in
  [the follow-up](us_unreconstructed_followup.md#bank-0f-entries-21-40-and-119-1718-bytes)
  models all 32 branching opcodes over the 1,054 map-located programs and finds
  no path into 688..744. That audit is static; no run-time trace shows which
  decoded bytes are used.
- The typed entry has 17 programs; the unreferenced one is index 2 of
  `programs`, and no `behaviors` record points at it. This is how the
  unreferenced event streams are represented too.

Both codec directions refuse a program without a map record unless the caller
names the fact `unreferenced_program`, and the inputs module names it for these
two entries only. Even then an entry may hold only one, the two programs must be
separated by the jump and nonempty fill, and exactly one boundary may satisfy
that; a region that also reads as one ordinary program is not split. The
manifest's `notes` repeat that nothing was found that reaches the program.

## Entries 0 and 128

The two entries are identical (10,405 and 10,416 stored bytes; 20,821 in all).
Besides record fill and unreferenced event streams, each has two native facts
no other bank-0F entry has, both now typed:

- Collision record 7 stores 14 at byte `+33`. The codec exposes it as
  `unconsumed_33` on that record, a key written only when the byte is nonzero,
  so every stored form has one typed form; an explicit zero, a value outside
  `0..255` or any other extra key is refused. The 40-byte collision layout of
  the [collision-control codec](us_collision_controls.md) is otherwise reused
  unchanged, and that family still rejects a nonzero `+33` for its own entries.
- Routes 237 and 718 point six records into their stream. The consumer reads a
  route's event pointer as the first record to process, so the pointer is
  consumer-defined; the codec writes it as `event_record: 6` (a key written
  only when nonzero). Pointers off the twelve-byte record grid, past the
  stream's sentinel or between streams are refused.
  An `event_record` equal to the stream's record count points at the sentinel,
  the native empty-run form, and is accepted.

The inputs module pins both facts (`unconsumed_collision_byte`,
`interior_event_record`) to entries 0 and 128 only, together with
`unreferenced_event_stream` and `zero_event_record`, so no other entry can
gain them by editing. Both entries re-encode to the stored bytes and the
bounded DEFLATE encoder reproduces both stored streams.

The credit rests on maintainer ruling 3 (2026-12-20) and on this pointer-flow
audit: `byte33_flow.py` follows the collision table pointer through the machine code of the five
functions that can hold it (`0x1505C1A4`, `0x1505D024`, `0x1505C7D8`,
`0x1505C1E4`, `0x1505B9C4`). The pointer is only copied, added to a register,
spilled to the function's own frame and passed among those five functions; it
is read at exactly the 15 fields of the collision-control record, with the
reviewed widths, and never at `+33`. The audit is static: the index added to
the pointer (`x * 40`) was read by hand at nine sites, and an out-of-bounds read
through a callback's one-byte local argument is not excluded.

## Not established

- No runtime trace was taken; nothing here says which routes, events or
  programs the game activates.
- The fill rule is a storage rule inferred from uniform storage and the
  interpreter's record size. No native code computes it.
- The 17 unreferenced event streams are stored data without a native reader.
- Field names follow the existing families and describe native accesses, not
  gameplay meaning.

## Accepted batch

Integrated in round 43 on base `f219b838` (2026-12-20). Focused Docker tests
passed (`test_animation_programs` 14, `test_collision_control*` 7,
`test_animation_control*` 7, `test_[ab]*` 281 including the real-Makefile
scheduling test with edits and deletions of both new source files,
`test_objdiff*` 228 with one skip). `./conker build --assets` reproduced the US
ROM byte for byte; the generated `animation-programs/{manifest,controls}.json`
equal the lane's reviewed inputs. Native objdiff added exactly 38,685 matched
and complete Data bytes (`assets/animation-programs/bank0F`), producing
**64,295,624 / 65,120,512** matched Data; bank 0F unreconstructed storage fell
from 61,224 to 22,539 bytes, and the Data denominator and Code measures were
unchanged. Progress and whitespace checks passed.

Entries 0 and 128 were integrated in a second commit on the same day under
ruling 3. Focused Docker tests passed (`test_animation_programs` 14 with the
`unconsumed_33` and `event_record` round-trip and refusal cases,
`test_collision_control*` 7, `test_animation_control*` 7, `test_objdiff*` 228
with one skip). After `./conker animation-control recover --bank 0F` the next
build republished the children; the parent, collision-control and bank-index
inputs were byte-identical to the backup and the 49 earlier program records
unchanged. `./conker build --assets` reproduced the US ROM byte for byte.
Native objdiff added exactly 20,821 matched and complete Data bytes
(`assets/animation-programs/bank0F` 59,506), producing **64,316,445 /
65,120,512** matched Data; bank 0F unreconstructed storage fell to 1,718 bytes
(entries 21, 40 and 119). Progress and whitespace checks passed.

Entries 21, 40 and 119 were added under the ruling of 2026-12-24. The family
builder reproduces the whole bank with no unreconstructed entry left. The
manifest gained a `notes` object and three rows, so an existing checkout must run
`./conker animation-control recover --bank 0F` once; the build refuses the
older child inputs and names that command.
