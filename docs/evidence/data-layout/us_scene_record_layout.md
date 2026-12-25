# US scene record alignment, group slots and unread members (RULING 4 and the ruling of 2026-12-24)

Accepted under **RULING 4 (2026-12-20, maintainer)**. The round-43 bank-`0C`
review declined these three families because none meets the ordinary credit
standard: the bytes are zero in the US ROM, but no native code reads them.
After being shown the ruling-gated round-43 items and told that accepting them
loosens the credit standard, the maintainer directed that they be integrated.
Credit for the bytes below rests on that ruling, not on a native proof of
their role. Machine-readable facts: [us_scene_record_layout.json](us_scene_record_layout.json).

**Update, maintainer ruling of 2026-12-24.** Later sections marked "2026-12-24"
credit bytes that RULING 4 left raw. Those credits reverse the exclusions
recorded here on 2026-12-20; the older text did not allow them. After them, the
only bytes of bank `0C` without a typed source were the 240 bytes of child 7.

**Update, maintainer ruling of 2026-12-25.** [Child 7](#child-7-approved-2026-12-25)
is credited too. Every byte of bank `0C` now has a typed source.

RULING 4 covers exactly candidates A, B1 and C of the round-43 request
(`build/us/manual-attempts/round-43/bank0C/ruling-candidates/RULING-REQUESTS.md`,
untracked lane notes). Candidate B2 and the 5,328 bytes that never had a
candidate stayed raw.

| Candidate | Unit | Ranges | Bytes | Representation |
| --- | --- | ---: | ---: | --- |
| A. alignment-shaped gaps | `assets/scenes/record-alignment` | 1,971 | 3,504 | generated zero, refused if nonzero |
| B1. group reference slot 1 of one-member groups | `assets/scenes/group-reference-slot` | 334 | 668 | generated zero, refused if nonzero |
| C. group word 4 | `assets/scenes/fields` (grows by 2,044) | 511 | 2,044 | typed field `unconsumed_state_04` |
| **Total** | | | **6,216** | |

All bytes lie in the bank-`0C` scene children, which are stored raw.

## A. Alignment-shaped gaps

Members proved by native loads (width and offset):

- child 2 (model transform, 68-byte stride): 24 members loaded through `$t0`
  in `func_150039E0` (`15003BA8..15004204`), last ones `u8` at `34`, `u32` at
  `38`, `u8` at `3C`, `u16` at `3E` and `40`;
- child 6 (spawn, 24-byte stride): members loaded in `func_15084D70`, the last
  three `u8` at `14`, `15`, `16`.

`scripts/scene_layout_codec.py` (`padding_lanes`) walks the member list and
keeps a gap only if it equals the minimum C alignment of the next member (or
of the record): child 2 `35..37` (3 bytes), `3D` (1), `42..43` (2, record tail
to a 4-byte stride); child 6 `17` (1, record tail). A gap that alignment does
not explain (child 2 `1C..1F`) is never emitted by this family; since
2026-12-24 a named zero member covers it (below). 511 child-2 records x 6 +
438 child-6 records x 1 = 3,504 bytes.

**Not proved:** that no unread 1- or 2-byte member occupies a gap. The
statement is conditional: *if* the gaps hold no member, C layout of the proved
members inserts exactly these gaps. An unread narrow member would look
identical, and unread members do exist in this game's authored records
(child 2 `1C..1F`, child 8 `A..B`, scene header `04`, `20`, `47`, `48`). The
precedent this ruling overrides for these lanes only: `us_scene_headers.md`
declines byte `15` of the scene header (same shape); `us_scene_fields.md`
declined spawn byte 23. The scene header byte stayed
uncredited under RULING 4; the ruling of 2026-12-24 reverses that and names it as
an unread field, not as alignment.

## B1. Group reference slot 1

`func_150174C0` reads the member count at halfword 2 (`150174F4`) and indexes
16-bit references from offset 8 (`1501751C`, store at `15017530`);
`func_15017578` walks the child with a 24-byte stride. In the 177 two-member
records bytes `10..11` are element 1 of that array and already belong to
`assets/scenes/fields`. In the 334 one-member records the same element is
unread; it is generated as zero. Editing a group's member list in
`records.json` moves the ownership: a group that gains a member owns its
element as a scene field, and the generated zero span then starts at the next
slot (under RULING 4 alone the slot-1 span disappeared). The reviewed ranges
then no longer match and the build stops, as for any field-extent change.

**Not proved:** that the unread element must be zero. **Not covered:** bytes
`12..23` (B2, 6,132 bytes): no record uses more than two members and no code
bounds the count or touches them, so the eight-slot capacity is inferred from
stride minus base. RULING 4 kept them raw until native evidence exists; the
ruling of 2026-12-24 reverses that, without such evidence.

### Slots 2 to 7, bytes `0C..17` (approved 2026-12-24)

The unit `assets/scenes/group-reference-slot` grows from 334 ranges and 668 bytes
to 511 ranges and 6,800 bytes (+6,132). Approved 2026-12-24; this reverses the
exclusion of candidate B2 recorded here on 2026-12-20. Every reference slot after
the used ones is generated as zero from the member count (1 in 334 records, 2 in
177), and a nonzero slot is refused. The bytes are zero in all 511 records.

**The capacity of eight slots is inferred, not proved.** It is the 24-byte stride
minus the array base 8, divided into 16-bit references. No code bounds the count,
no record uses more than two members, and a run-time watch saw no read of these
bytes in the 481 records that a run loaded; the 30 records of entry 62 were never
loaded ([run-time reads](us_unreconstructed_runtime_reads.md)). No native evidence
was added since RULING 4.

## C. Group word 4

`func_1508EDBC` stores `sh $zero, 2` (`1508EDE8`), `sw $zero, 4` (`1508EDF4`)
and `sh $zero, 0` (`1508EE00`). No US code reads word 4. The member is
therefore a proved 4-byte store-only member; its stored value is observed to
be zero in all 511 records. The runtime reset does not predict the stored
value (the same function clears halfword 0, which is nonzero in all 511
stored records), so the value is **not** generated: following the RULING 3
precedent (audited unconsumed bytes as explicitly named `unconsumed_*` typed
fields, see [us_mp3_cue_fields.md](us_mp3_cue_fields.md)), it enters the group
record as the typed field `unconsumed_state_04` (unsigned 32-bit,
`0..0xFFFFFFFF`). The record format becomes
`conker-scene-group-references-v2`. An edit round-trips and changes only that
record's bytes `4..7` in the codec; the build accepts only the reviewed value
(the field digest refuses any other).

**Not proved:** any reader, hence any role for the stored value. Halfword 0
(1,022 bytes, 66 values, only cleared at `1508EE00`) stayed raw under RULING 4;
the next section replaces that.

## Group halfword 0 (approved 2026-12-24)

Unit `assets/scenes/group-model-halfword`: 511 ranges, 1,022 bytes. Approved
2026-12-24; this reverses the exclusion recorded here on 2026-12-20.

The halfword is derived and no value is stored for it. Each of the 511 groups
has exactly one kind-2 member. That member selects a child 2 record of the same
scene, whose `model_source` index is already a typed scene field. The halfword is
that index plus 23, except for four indexes:

| Model index | Halfword 0 | Records |
| --- | --- | ---: |
| `01` | `0E` | 12 |
| `03` | `02` | 165 |
| `59` | `71` | 1 |
| `5A` | `70` | 1 |
| 62 others | index + 23 | 332 |

The rule reproduces 511 of 511 records. The map from index to halfword is
one-to-one over the 66 indexes in use; 27 of them occur once. The four
exceptions are observed constants with no explanation. The encoder refuses a
group without exactly one kind-2 member, a member with no child 2 record, a
model source kind other than 0 (all 511 are 0) and a stored halfword that does
not follow the rule.

**Not proved:** what the halfword means. No code reads it; `func_1508EDBC` only
clears it. That it is a second numbering of the models is inference from the
values.

## Child 2 word `1C` (approved 2026-12-24)

Part of unit `assets/scenes/unconsumed-zero-members`: 511 ranges of 4 bytes,
2,044 bytes.
Approved 2026-12-24; this reverses the exclusion recorded here on 2026-12-20,
which kept bytes `1C..1F` raw and said they were never emitted.

The bytes are the named member `unconsumed_word_1C`. It is zero in all 511
records. It is generated and never stored in a source, and a nonzero value is
refused. `func_150039E0` loads 24 members of the record and never these bytes.
`scripts/model_placement_codec.py` already constrained the same lane to zero for
the 727 bank-`0B` records of the same type. It does so through its zero-filled
record buffer and a round-trip comparison, without naming the member; only its
list of constrained offsets, which the bank-`0B` test reads, now takes the member
from `scene_field_codec.ZERO_MEMBERS`. Bank `0B` behaviour is unchanged.

**Not proved:** its purpose, which is unknown. It is not called padding: the next
member (`20`) is four-byte aligned, so alignment does not explain the gap. That it
is one 32-bit word rather than narrower members is inference from its position.

## Child 8 bytes `06..0B` (approved 2026-12-24)

2,022 bytes in 337 view-position records. Approved 2026-12-24; this reverses the
exclusion recorded here on 2026-12-20. `func_15096A68` reads halfwords `0/2/4` and
floats `C/10/14` of the record and nothing between them.

- `unconsumed_0A`: a 16-bit value stored per record in `records.json` (674 bytes in
  `assets/scenes/fields`, 44,411 -> 45,085). 69 distinct values, 100 to 4,080; 100
  occurs 59 times and 800 occurs 34 times. No derivation is known. The record
  format becomes `conker-scene-view-pose-fields-v2`.
- `unconsumed_06` and `unconsumed_08`: named zero members (1,348 bytes in
  `assets/scenes/unconsumed-zero-members`), zero in all 337 records, generated,
  and refused if nonzero.

**Not proved:** any reader, hence the purpose of these bytes, which is unknown.
The width is open: that the value is a `u16` at `0A` and not a `u32` at `08` is
inference, because bytes `08..09` are always zero. The bytes are the same under
both readings.

## Child 7 (approved 2026-12-25)

240 bytes: one 24-byte record in each of ten scenes (3, 8, 13, 21, 22, 24, 33, 34, 37 and
42), all ten equal. Approved 2026-12-25; until then the record said that no loader,
stride or reader was known.

No US code loads the child. The ECTS build has the loader: `func_15014B54` loads the
path `{0xD, scene, 7}` (the scene bank is `0D` there), stores the pointer at
`800B9310` and `size / 0x18` as a byte at `800B9314`. That gives the record size
and the rule for the count. Both addresses are used by that function only, and no
build reads the members.

- `unconsumed_00`, `_04`, `_08`, `_0C`, `_10`: five `f32` stored per record in
  `records.json` (-263, 1007, -371, 100 and 0.8; 200 bytes in
  `assets/scenes/fields`, 45,085 -> 45,285). Format `conker-scene-unread-records-v1`.
- `unconsumed_14`: a named zero member (40 bytes in
  `assets/scenes/unconsumed-zero-members`, 3,392 -> 3,432), generated, and refused
  if nonzero.

The count comes from the extent of the child, as in the ECTS loader. The credit is
pinned to the ten scenes: a child 7 in another scene, or a missing one, is refused.

**Not proved:** any reader, hence the purpose of the members. That they are five
floats and a word is read from the values, not from code; the zero word can be a
float, an integer or padding. Evidence:
[follow-up of 2026-12-25](us_unreconstructed_followup.md#bank-0c-child-7-had-a-loader-240-bytes).

## Reconstruction

- `scripts/scene_field_codec.py`: child-4 records carry
  `{"members": [...], "unconsumed_state_04": int}`; the field is packed big
  endian at record offset 4 between the count and the references.
- `scripts/scene_layout_codec.py` / `scene_layout_inputs.py`: under RULING 4,
  two derived families, `record-alignment` and `group-reference-slot`, with no
  source file of their own (four since the ruling of 2026-12-24; see below). They read `scene-directories/directories.json` (where each
  child is) and `records.json` (record counts; member counts for B1), validate
  them with the scene-field encoder and emit zero spans. Their input hashes are
  the same keys and digests the scene bank already contributes, so receipts
  and `SCENE_VOLUME_INPUTS` are unchanged. `recovered_records` refuses a
  backing with a nonzero byte in any described lane.
- Consumers pinned in the family manifests: `150039E0`/`15084D70`
  (alignment), `150174C0`/`15017578` (slot 1); `scene_field_build.CODE_SPANS`
  gains `1508EDBC` (80 bytes, word 4 store).
- Ruling of 2026-12-24: `group-reference-slot` covers slots 1 to 7 (format
  `scene-group-reference-slots-v2`). The derived family `group-model-halfword` follows the same
  pattern. It reads only `records.json` and the directory tree, so existing input
  folders need no recovery for it.
  The same holds for `unconsumed-zero-members`, whose zeros need only the record
  counts.
- The derived units are prepared with the scene structure units
  (`prepare_scene_structures`).

Migration: the v1 group schema and the old manifest field ranges are refused;
`./conker scene-fields recover` backs up the folder and restores reviewed
`records.json`/`manifest.json`; the next build re-publishes the structure and
placement children byte-identically (checked: all six child files equal their
backups).

The ruling of 2026-12-24 needs the same recovery once more: the child 8 format and
its field ranges changed, so an existing `build/assets/scene-fields/us/` is refused
until `./conker scene-fields recover` has run. Only `records.json` and
`manifest.json` change. The ruling of 2026-12-25 adds child 7 to the same two files
and needs the same recovery.

## Verification

- RULING 4 record (2026-12-20), before the ruling of 2026-12-24 widened the
  slot unit: `build/host-python/bin/python3` against the US ROM: `record-alignment`
  1,971 ranges / 3,504 bytes and equal to the round-43 `spans-alignment.json`;
  `group-reference-slot` 334 ranges / 668 bytes, each a prefix of a round-1
  slot span; the 511 new word-4 field ranges equal the round-1
  `spans-group-state.json`; observed `unconsumed_state_04` values `{0}`.
- `tests/test_scene_layout.py`: lane widths, per-byte refusal of every lane,
  slot ownership moves with member-count edits, unconstrained neighbours
  (members owned by other units), the named zero members, the halfword 0 derivation and its
  refusals, schema refusals, ROM totals. `tests/test_scene_field_build.py`: the word-4 field round-trips and
  changes only its own four bytes, out-of-range/legacy values are refused.

## Acceptance (round 44, batch 5)

`assets/scenes/record-alignment` 3,504/3,504 and `assets/scenes/group-reference-slot` 668/668 matched; `assets/scenes/fields` 42,367 -> 44,411; `assets/storage/bank0C/unreconstructed` 17,676 -> 11,460 (-6,216).
Gates on the batch-5 tree (the three batch-5 commits): test_scene* 44 OK, test_mp3* 117 OK, test_asset_build* 55 OK, test_objdiff* 228 OK (1 skipped); `./conker build --assets` byte-identical US ROM (`build/us/conker.us.z64: OK`, 305 s); native objdiff report 0 compile errors, data matched 64,778,545 -> 64,796,972 / 65,120,512 (+18,427 for the batch), report sha256 `4141a1eae955530b2162ae1ab526356fb78e0905f8f5d08bdc0a57570632c96a`; progress check valid; diff --check clean.
