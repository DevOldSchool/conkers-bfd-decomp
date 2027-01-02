# US asset storage that was still unreconstructed

Map of the 131,325 bytes in the ten `assets/storage/*/unreconstructed` units at
`f8d461e6` (2026-12-23). Every range has one label. Offsets, sizes and reasons are in
[us_unreconstructed_storage.json](us_unreconstructed_storage.json); it stores no content.

| Label | Bytes at `f8d461e6` | After the ruling of 2026-12-23 | After the ruling of 2026-12-24 | After the second ruling of 2026-12-24 | After the first ruling of 2026-12-25 | After the second ruling of 2026-12-25 | After the third ruling of 2026-12-25 | After the fourth ruling of 2026-12-25 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Explained and rebuildable (now rebuilt) | 98,146 | 103,683 | 128,529 | 129,265 | 129,731 | 131,220 | 131,301 | 131,301 |
| Read by no code we can find | 20,037 | 18,332 | 1,011 | 275 | 275 | 0 | 0 | 0 |
| Explained but blocked | 12,541 | 8,709 | 1,757 | 1,757 | 1,291 | 77 | 24 | 0 |
| Unknown | 601 | 601 | 28 | 28 | 28 | 28 | 0 | 0 |
| Counted as unidentified (rebuilt from a description) | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 24 |
| **Total** | **131,325** | **131,325** | **131,325** | **131,325** | **131,325** | **131,325** | **131,325** | **131,325** |

The [follow-up of 2026-12-25](us_unreconstructed_followup.md#follow-up-of-2026-12-25) found a
loader for bank 0C child 7, a layout for flat 2687 and better readings for four more flats. Where
it differs from the tables below, it is the newer state.

**No byte stays uncredited.** The last 24, flat 2647, count as unidentified since the
[fourth ruling of 2026-12-25](#fourth-ruling-of-2026-12-25-maintainer): their source describes them and
explains nothing (105 were open before the
[third ruling of 2026-12-25](#third-ruling-of-2026-12-25-maintainer), 1,594 before the
[second ruling of 2026-12-25](#second-ruling-of-2026-12-25-maintainer), 2,060 before the
[first](#ruling-of-2026-12-25-maintainer-flat-1692), 2,796 before the
[second ruling of 2026-12-24](#second-ruling-of-2026-12-24-maintainer-clip-8318), 27,642
before the first). The group tables below show the state before the ruling of 2026-12-23.
Its six items (5,537 bytes), the six groups of the
[ruling of 2026-12-24](#ruling-of-2026-12-24-maintainer) (24,846 bytes), animation
clip 83/18 (736 bytes, second ruling), flat 1692 (466 bytes), the nine items of the
second ruling of 2026-12-25 (1,489 bytes), flats 3811 and 3312 (81 bytes) and flat 2647 (24) are rebuilt since. A range that a ruling credited keeps the label that describes it in the JSON
only as history: there it is labelled rebuilt and names its ruling.

Corrections of 2026-12-24 are marked in the tables. An independent check found that
this record understated what was known about four groups.

## Rebuilt

58 flat textures; see [us_texture_row_pitch.md](us_texture_row_pitch.md).

## Read by no code we can find

"No reader" means that no loader, table or descriptor reaches the bytes in the
matched US code. The table is the static result. A run-time read watch was taken
afterwards; see [the follow-up](#follow-up-of-2026-12-23).

| Group | Bytes | Content | Trace |
| --- | ---: | --- | --- |
| bank0C child 4, bytes `0C..17` | 6,132 | group reference slots 2-7, all zero | `func_150174C0` indexes up to the member count, which never exceeds 2 |
| bank0C child 2, bytes `1C..1F` | 2,044 | all zero in 511 records. Correction: `scripts/model_placement_codec.py` already constrained the same lane to zero in the 727 credited bank 0B records of the same type, which this row did not say | `func_150039E0` loads 24 other members |
| bank0C child 8, bytes `06..0B` | 2,022 | `06..09` zero; `0A..0B` vary | `func_15096A68` reads `0/2/4` and `0C/10/14` |
| bank0C child 4, halfword `0` | 1,022 | 66 values. Correction: "66 values" was incomplete; the halfword is an exact function of the credited model index of the child 2 record that the group's one kind-2 member names (index + 23, with four exceptions), in 511 of 511 records | only cleared, at `1508EE00` |
| bank0C child 7 | 240 | ten equal records of five floats and a zero word | C loads children 2, 3, 4, 5, 6, 8, 9 and 10 by literal number, never 7 |
| bank16 title residue | 3,297 | 151 equal copies of 21 bytes after an ID3v1 title, plus six mirrored copies | `mp3main_read_frame` stops at the first tag byte |
| bank02 clips 82/0 and 83/18 | 2,080 | two clips with unusual descriptors | no route names them; `func_150A8A18` contradicts the layout |
| bank02 clips 124/36 and 146/21, tails | 735 | 14 + 1 stored frames after the last played one, and alignment | `func_1505E0C4` sets the limit that stops `func_1502D824` |
| bank15 scene headers | 804 | bytes `04`, `15`, `20`, `22..28`, `47`, `48` of 67 headers; most are constant. Correction: "`23..28` look like two presets" fits 63 of 67 headers; the other four hold four other values (six patterns in all: 57, 6, 1, 1, 1, 1) | no access through `D_800B0DF0`; the matched C uses none of these members |
| bank09 entry 447 | 738 | 54 emission points; `model_emission_points` decodes and re-encodes it | `func_151D2AB0` loads through `D_800AB140`, which names 432-452 except 447 |
| bank17 marker lists | 656 | lists in the external sound bank | no reader of the contents found. Correction: this row missed that credited data locates every list: the wave word at `+0x14` (112 in exactly 25 of 2,786 records) points at the list start and the size byte of the credited sound pointer ends at the range end, both in 25 of 25 |
| bank17 sequence gaps | 232 | 1 to 3 bytes up to a four-byte boundary | sequence lengths end before them; all 114 repeat the start of the sequence's own last 1,024-byte block |
| flat 1035, 1036, 1208, 3062, 4018 | 35 | one zero byte each | no literal or table names the IDs; descriptor 32 names 1208 (corrected in the follow-up) |

## Explained but blocked

| Group | Bytes | Blocked by |
| --- | ---: | --- |
| flat 304, 1706, 2951, 4679 | 2,904 | the rows do not measure one width |
| flat 3425 | 2,673 | maintainer RULING 5; it measures RGBA16 32x64 |
| flat 1692, 1759, 3580, 4179 | 1,538 | format undecided between I4/IA4 or I8/IA8 |
| flat 1586, 2647, 2687, 3811, 4245 | 1,340 | nearly blank images or sparse specks: several readings fit |
| flat 2873, 3775 | 732 | the only descriptor declares twice or half the payload |
| flat 890 | 426 | an RGBA16 chain whose levels do not regenerate; authored levels support CI4 and CI8 only |
| flat 3352 | 51 | fails the CI4 palette-order test |
| bank0F entries 40 and 119 | 1,006 | each holds a second program that no map record locates |
| bank0F entry 21 | 712 | 24 bytes shaped like an action record that its own header disowns |
| bank18 | 785 | `func_1509093C` reads bytes 0-5 of each ten-byte record; bytes 6-9 equal the vertex colours of model 9/B9 in all 232 records |
| bank0E entry 14 | 374 | byte `12` of record 19 is 50, and no code reads that byte |

The bank0E, bank0F and bank18 items are single compressed streams, so one
unexplained field keeps the whole stream out.

## Unknown

601 bytes: flat 2-6 (120-byte tables), 184 (88-byte table) and 3312 (256 bytes with
ten values). No literal, table or descriptor names them and no layout fits.

Correction (2026-12-24): "no layout fits" was wrong for 573 of the 601 bytes. Flats 2-6
are I8 8x15 pictures of a capital A with five accents and flat 184 is an I8 8x11 capital
C with cedilla; they read when odd rows exchange the 16-bit halves of each 32-bit word.
Only flat 3312 (28 bytes) was still unknown then; it counts since 2026-12-25 in an inferred form.

## Checks repeated for this map

- The labelled ranges are disjoint and equal the unit ranges in the coverage report.
- bank0C lanes were re-derived from the scene directories; no byte falls outside them.
- The bank17 relation holds for 114 of 114 gaps. The bank18 colours match for 232
  of 232 records, and zlib level 6 reproduces the stream.
- The reader traces for bank0E and bank15 were repeated in the matched C source.
  The other traces come from the round-43 audits and the linked family records.

## Ruling of 2026-12-23 (maintainer)

Asked with the table of this record, the maintainer approved counting six
items, 5,537 bytes, relayed through the coordinating session. It covers these
items only; the other 20,050 bytes that were put to the maintainer (unread, or
held out by one unread field) stay uncounted. Each item must build
from sources that state what is known, and a value whose purpose is unknown is
named as such.

| Item | Bytes | Reason it may count | Source form |
| --- | ---: | --- | --- |
| flat 3425 | 2,673 | RULING 5 held it because its double-width reading also looked plausible ([structured sources](us_texture_structured_sources.md)); the stored rows measure 32 texels in 63 of 63 rows | PNG, RGBA16 32x64 |
| bank18 morph target | 785 | bytes 6-9 of each record equal the vertex colours of model 9/B9 in 232 of 232 records | typed vertices: `position`, which the game reads, and `unconsumed_color`, bytes 6-9, which no code reads; the build checks ROM against ROM that they equal the model's colours, it does not derive them |
| bank09 entry 447 | 738 | same format as the 20 neighbouring emission-point entries; the codec round-trips it | typed points; no selector names the entry |
| bank02 clip tails | 735 | same frame format as the played frames of the same two clips | typed frames; the game never fetches these 14 + 1 frames, which the manifest states as stored and runtime frame counts |
| bank0E spawn list 14 | 374 | the list uses the record format of the 68 credited lists; one byte of one record kept it out | typed records; byte `12` is the named field `unconsumed_12`, which no code reads |
| bank17 sequence gaps | 232 | all 114 repeat the start of the sequence's own last 1,024-byte block | derived from the typed sequence; nothing reads them |

All six are implemented, one commit each, and were accepted by an independent
adversarial review.

Validation on 2026-12-23: `./conker build --assets` at `5ab84c3b` reproduces the
ROM (SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`; the two later commits
change tests only). At `a3f88670` the full suite passes (4,057 tests, 44
skipped) and `./conker objdiff report` has 0 compile errors and Data matched
64,985,942 of 65,120,512 (99.791%), report SHA-256
`75edbbd3c9699c3c24338d3f61c6b946fd5f4d344acb5cf794ff666560d5eb3b`. Unreconstructed
asset storage fell from 131,325 to 27,642 bytes: flat 7,627, bank0C 11,460, bank16
3,297, bank02 2,080, bank0F 1,718, bank15 804, bank17 656.

## Follow-up of 2026-12-23

Work after the ruling, from `5ab84c3b`. Nothing below was credited by this follow-up,
so the total stayed **27,642 bytes** unreconstructed until the
[ruling of 2026-12-24](#ruling-of-2026-12-24-maintainer).

| Group | Bytes | Result | Record |
| --- | ---: | --- | --- |
| bank15 scene headers | 804 | documented negative: all 335 ranges loaded and watched in 67 scenes; 1,236,562 loads of the other header bytes over all ten runs (corrected 2026-12-24; the first text gave 1,229,644, the tour and play runs only), none of these | [run-time reads](us_unreconstructed_runtime_reads.md) |
| bank0C child 8, bytes `06..0B` | 2,022 | documented negative: all 337 records loaded; 3,498 loads by the position reader on nine records, none of these; the float reader did not run | same |
| bank0C child 4, halfword `0` and bytes `0C..17` | 7,154 | documented negative: 481 of 511 records loaded; 862,235 loads of halfwords `2`, `8`, `A`, none of these | same |
| bank0C child 2, bytes `1C..1F` | 2,044 | documented negative: 481 of 511 records loaded; the loader reads the words it uses and not this one (nor a few credited bytes that its other branch reads) | same |
| bank0C child 7 | 240 | documented negative: not touched by any transfer in any run | same |
| bank0C entry 62 (30 child 2 and 30 child 4 records) | 540 of the above | the entry's scene has no bank 15 header (slot 62 is empty); a forced load stopped in `func_15002FB4` before any bank 0C request; not shown to be unreachable | same |
| bank16 title residue | 3,297 | seven residues loaded with their stream buffers; no read and no copy covers them | same |
| bank17 marker lists; bank02 clips 82/0 and 83/18 | 2,736 | not touched by any transfer in any run | same |
| flat 2873 | 100 | **reader found**: descriptor 120 at `80091100`, drawn by `func_150D4300` and `func_151B7C38`; inflated at run time from `func_150950D4` in scene 51. Needs a ruling on the source form | [follow-up](us_unreconstructed_followup.md#flat-2873-has-a-reader-100-bytes) |
| flat 1208 (and 1035, 1036, 3062, 4018) | 35 | **map corrected**: descriptor 32 at `80090CE0` names 1208; no selector of it is known; at run time game code did not read the descriptor and the flat was not inflated. 4018-4020 repeat 1208-1210 | [follow-up](us_unreconstructed_followup.md#flat-1208-is-named-by-a-descriptor-7-stored-bytes) |
| flat 2-6, 184, 3312 | 601 | no ID route at any of the 64 loader call sites and none inflated at run time. 3312 reads as six RGBA5551 colour bands and is **still unknown**. Corrected 2026-12-24: 2-6 and 184 are I8 pictures of accented letters, not unknown tables | [follow-up](us_unreconstructed_followup.md#flats-2-6-184-and-3312-601-bytes) |
| undecided flat pictures (without 2873) | 6,891 | **no further reader**; measured readings for 3775, 1706, 2951, 4679, 304, 4245, 4179, 3352, 1692 and 3580, each re-derived by a second agent; 890, 1759, 3811, 2687, 2647 and 1586 stay open. All need rulings | [follow-up](us_unreconstructed_followup.md#undecided-flat-pictures-6991-bytes) |
| bank0F entries 21, 40, 119 | 1,718 | **firmer negative**: nothing in 32 branching opcodes over 1,054 programs reaches the second program; the 24 bytes of entry 21 duplicate the action tables of entries 7, 8 and 10 and no reader gets a base to them | [follow-up](us_unreconstructed_followup.md#bank-0f-entries-21-40-and-119-1718-bytes) |
| bank16 title residue | 3,297 | **rule with one typed constant**: all 157 ranges are the tail of a 30-byte title buffer holding a tagging command line; an 11-byte literal plus the first ten artist characters; the six mirrors follow from the block-residue rule | [follow-up](us_unreconstructed_followup.md#bank-16-title-residue-3297-bytes) |
| flat 1035, 1036, 1208, 3062, 4018: stored bytes | 35 | **reader for 20 bytes**: the boot scan `func_15003570` (`150035F8..15003604`) reads each 4-byte size prefix, seen at run time; the other 15 bytes are the level-9 deflate of one zero byte | [follow-up](us_unreconstructed_followup.md#the-placeholder-flats-size-prefix-read-stream-derived-35-bytes) |

## Ruling of 2026-12-24 (maintainer)

Asked with the follow-up above and an independent check of it, the maintainer approved
counting six groups, 24,846 bytes ("Yes, approved"), relayed through the coordinating
session. **This ruling changes earlier answers.** On 2026-12-23 the maintainer left
these bytes uncounted, and RULING 4, RULING 6 and several family records excluded some
of them in writing. None of the older texts allowed these credits; each record below
that held an exclusion now says that this ruling reverses it.

Conditions of the ruling: every item reproduces its stored bytes exactly with the pinned
encoder, in the source form named here, or it stays out; a wider rule is pinned to its
named IDs and no global check is loosened; a value whose purpose is unknown is named
`unconsumed` plus its offset (or as below), and a guess about meaning is marked as
inference; game bytes, traces and extracted assets stay out of git.

| Group | Item | Bytes | Source form | Basis, and what is not known | Exclusion it changes |
| ---: | --- | ---: | --- | --- | --- |
| 1 | flats 2-6 and 184 | 573 | six I8 PNGs (8x15 capital A with grave, acute, circumflex, tilde, dieresis; 8x11 capital C with cedilla); odd rows exchange the 16-bit halves of each 32-bit word, a storage rule pinned to these six IDs | the pictures read only under that rule; no consumer is known | "unknown" in this map |
| 1 | bank17 marker lists | 656 | typed `{position, unknown_42, flag}` records; terminator, gap and alignment derived; start checked against the credited `+0x14` word and end against the credited size byte | both relations hold in 25 of 25; no reader of the contents is known, the patcher clears the word, and one position exceeds its wave | [sound bank](us_sound_bank_reconstruction.md#marker-lists-ruling-of-2026-12-24): "separate exclusions" |
| 1 | bank0C child 4, halfword `0` | 1,022 | derived, nothing stored per record: model index of the child 2 record that the one kind-2 member names, plus 23; four exceptions named as unexplained (1 to 14, 3 to 2, `0x59` to `0x71`, `0x5A` to `0x70`); a mismatch is refused | 511 of 511; the plain rule covers 332 records, and 177 rest on the two constants for types 1 and 3; nothing reads the value, so its meaning is inference | [scene records](us_scene_record_layout.md): "without candidate" under RULING 4 |
| 1 | flat 2873 | 100 | I4 256x1 PNG | descriptor `80091100` and two draw functions read it; the game samples the same bytes as I8 128x1 and uploads past the payload | "descriptor declares twice the payload" |
| 1 | flats 4679, 304, 3352 | 2,011 | CI8 32x16, RGBA32 32x32 (colour kept under low alpha) and CI4 16x16 PNGs | image review per ID (RULING 7); each misses a landed numeric gate, which stays as it is; no consumer is known | texture row-pitch holds |
| 1 | flat 3775 | 632 | I4 64x128 PNG | descriptor `80091858` gives I4 and declares only the first 64 rows; the lower half has no known reader | "descriptor declares half the payload" |
| 1 | flats 4245, 4179 | 775 | I4 128x64 and I8 64x64 PNGs | both meet the landed row-pitch rules; only the image review had held them; I4 over IA4 for 4245 is not proved; no consumer is known | `HELD` rows of the row-pitch record |
| 2 | flats 1706, 2951 | 944 | 1706: three CI8 PNGs (32x16, 16x8, 8x4) with one palette as authored levels; 2951: CI8 16x32 PNG | geometry taken from a near-twin (credited 1707 and 3064): a new basis, pinned to these two IDs; 2951 is the weakest row | row-pitch gate; RULING 6 needed a fixed level table |
| 2 | flat 3580 | 346 | I4 64x64 PNG | nibble order and the rim test, named as the basis; the landed nibble check prefers a wrong I8 32x64 reading, which the module now refuses for this ID | `HELD` row |
| 2 | flat 890 | 426 | five RGBA16 PNGs (32 to 2 wide) as authored levels, plus 16 zero alignment bytes | authored levels extended to RGBA16 for this ID only; the levels do not regenerate with the SDK filter | RULING 6 covered CI4 and CI8 only |
| 3 | bank0F entry 21 | 712 | the typed entry with its one action record and the fact `unlinked_action_table`, pinned to entry 21 | the record equals the action tables of entries 7, 8 and 10; the header does not link it and no reader gets a base to it | [animation programs](us_animation_programs.md): refused entry |
| 3 | bank0F entries 40, 119 | 1,006 | the typed entries with the extra program in their list, no map record, and the fact `unreferenced_program`, pinned to these two | a well-formed program at 688..744; no code was found that reaches it | same record |
| 3 | bank02 clip 82/0 | 1,344 | the typed clip with an eight-byte header variant pinned to this clip | derived from the data: descriptor end, stride, 75 frames and zero spare bits all close; nothing plays the clip and the game's parser `func_150A8A18` contradicts the layout; "older header version" is inference | [residual clips](us_residual_animation_clips.md#entry-82-pair-0-1344-bytes-credited-by-the-ruling-of-2026-12-24): refused in round 43 |
| 4 | bank0C child 2, bytes `1C..1F` | 2,044 | generated zero member `unconsumed_word_1C`; nonzero refused | the lane bank 0B already constrains to zero; purpose unknown; not called padding | [scene records](us_scene_record_layout.md): "never emitted" |
| 4 | bank0C child 8, bytes `06..0B` | 2,022 | `unconsumed_0A` (u16) stored per record; `06..09` generated zero members that refuse nonzero | 69 values of unknown purpose (674 bytes) and 1,348 zeros; the width of `0A` is open | same record |
| 4 | bank15 header bytes `04`, `15`, `20`, `22..28`, `47`, `48` | 804 | twelve u8 fields named `unconsumed_XX` | no code reads them; a colour reading of `23..28` is inference and stays in a comment; `47` and `48` are not called padding | [scene headers](us_scene_headers.md): "receive no credit" |
| 5 | bank0C child 4, bytes `0C..17` | 6,132 | reference slots 2-7, generated as zero from the member count; nonzero refused | **the capacity of eight slots is inferred** from the 24-byte stride minus the array base 8; no code bounds the count and no native evidence was added since RULING 4 | RULING 4 candidate B2 ("stays raw") |
| 6 | bank16 title residue | 3,297 | one shared 11-character constant plus the leading characters of the typed artist field, up to the 30-byte title width; the six mirrored copies follow from the existing block-residue rule | holds for 151 of 151 identical tags; the constant is transcribed, and its reading as a tagging command line is inference (no tool identified) | [MP3 metadata fill](us_mp3_metadata_fill.md): "still holds for every other remainder" |

Group totals: 5,769 + 1,716 + 3,062 + 4,870 + 6,132 + 3,297 = 24,846 bytes.

### Still out (2,796 bytes)

This table is the state of this ruling. The
[second ruling](#second-ruling-of-2026-12-24-maintainer-clip-8318) of the same day credits
its first row and restates the reason for each other row.

| Item | Bytes | Why it stays out |
| --- | ---: | --- |
| bank02 clip 83/18 | 736 | 16 bits and one spare bit per frame are unexplained; a 16-bit root Z fits, but its place is chosen by fit and there are only eight frames (superseded: credited by the second ruling) |
| bank0C child 7 | 240 | ten equal records whose layout would be guessed from their values; no loader, stride or reader is known |
| flats 1035, 1036, 1208, 3062, 4018 | 35 | one unread zero byte each; an earlier rebuild was withdrawn as the byte under a name |
| flat 3312 | 28 | six colour bands; the width is open |
| flat 1586 | 59 | a colour ramp; the width is open |
| flats 1692, 1759 | 706 | 4-bit pictures; I4 against IA4 is undecided |
| flat 3811 | 53 | level count and geometry open |
| flat 2687 | 915 | holds an unexplained 128-byte block |
| flat 2647 | 24 | three non-zero bytes in 1,024; no format can be measured |

By unit: flat 1,820, bank02 736, bank0C 240.

### Checks

Each item was written by one agent and then reviewed by another that had not written
it and was asked to refute it: re-deriving the facts from the ROM with its own parser,
mutating inputs to test every refusal and pin, and rebuilding the bytes through the
family builders. All items were accepted; the fixes from those reviews are separate
commits.

### Validation (2026-12-24)

Run once at `348c6271` (the code state; this section was added afterwards and changes
no code), in the pinned toolchain container, one job at a time:

| Check | Result |
| --- | --- |
| `./conker build --all --assets` | pass: every family builder reproduced its bytes and the rebuilt ROM checks (`build/us/conker.us.z64: OK`) |
| `./conker build` and `./conker game-build --refresh` | pass |
| `./conker test`, in four parts | 4,144 tests pass, 44 skipped, none failed |
| `./conker objdiff report` | pass: Data matched 65,042,660 of 65,120,512 (99.88045%); Code 2,246,000 of 2,246,388 and 5,912 of 5,919 functions, unchanged |
| unit comparison with the report of main (`abb0ed44`) | Data matched +24,846 (65,017,814 before); no unit lower in any measure; 159 units changed, 44 added (25 marker lists, 17 textures, 2 scene units) and 4 remainder units gone (bank0F, bank15, bank16, bank17) |
| bytes left | 2,796 in three remainder units: flat 1,820, bank02 736, bank0C 240 |
| `./conker rules` | 5,415 functions with matching C bodies, 4,214 matched under the rules, 1,201 `MATCH-PENDING`; no function source changed on this branch |

The first report attempt stopped before measuring anything: 23 objects in the build
tree predated a change to `include/globals.h` that the Make rules do not track, and
the report refuses a candidate that differs from the linker input. Removing those
objects and rebuilding cleared it; nothing in git changed.

## Second ruling of 2026-12-24 (maintainer): clip 83/18

After the validation above, the last 2,796 bytes were studied once more, read-only, to
give the maintainer a better basis: for each item what it most probably is, whether a
source form reproduces its bytes without copying them, what would settle it, and a
recommendation. Four researchers worked on the items, and a second reader with parsers
of their own then tried to refute every recommendation to count. The study put two
items forward: clip 83/18 and flat 1692.

**Answer, relayed through the coordinating session: count animation clip 83/18 (736
bytes); leave everything else out.** Flat 1692 (466 bytes) and the other 1,594 bytes stay
uncounted.

### Counted: bank02 clip 83/18 (736 bytes)

Source form: the ordinary typed clip with the header variant `five_bit_root_z_width`,
pinned to entry 83 pair 18, in the checked form of the other approved groups (hash of
the rebuilt bytes; a changed value is refused). This changes two earlier answers: the
round-43 exclusion in the residual-clip record, and the row "its place is chosen by
fit" in the table above. The new basis is that frame 0, read with 16 bits between root Y
and the first rotation, equals frame 0 of the credited clips 83/2 and 83/6 in the 55
rotation channels that move in this clip and in root X and Y; at the frame end it is 1
of 55. For frames 1 to 7 the place of the 16 bits is not measured.

The ruling has six conditions. The evidence and the place where each is met are in
[residual clips](us_residual_animation_clips.md#entry-83-pair-18-736-bytes-credited-by-the-second-ruling-of-2026-12-24):

1. The source does not state the separate-decode flag (`0x10` of header byte 7) as true
   or false. Its value is the string `unknown`: the bit is set by the width, and whether
   the flag is also meant cannot be recovered.
2. The width rule is inferred: five bits for this clip only. The game reads four bits
   and would misread the clip. No exporter behaviour is stated as fact.
3. Measured (16 bits at bits 21 to 36 of each frame) is kept apart from inferred (one
   field, and that it is travel).
4. The travel value of frame 6 is 0 as stored, and nothing explains it.
5. No route reaches the clip and no game code parses this layout.
6. The form is pinned to entry 83 pair 18; root Z widths stay 0 to 15 for every other
   clip.

### Still out (2,060 bytes at that ruling)

This is the state of 2026-12-24. All of it is counted since
(rulings of 2026-12-25, below), flat 2647 as unidentified and the rest on evidence that was not known when the reasons were written.

| Item | Bytes | What it most probably is | Why it stays out |
| --- | ---: | --- | --- |
| flat 1692 | 466 | a 4-bit 64x128 silhouette next to the textures of model 1/112 | the bytes read as I4 and as IA4, and no stored byte depends on the choice; IA4 is inferred from the neighbouring IDs only. The maintainer left a format that is only inferred uncounted (superseded: counted by the [ruling of 2026-12-25](#ruling-of-2026-12-25-maintainer-flat-1692)) |
| flat 1586 | 59 | a 16-step colour ramp, RGBA16 | every width from 1 to 16 and 256x1 reads cleanly; a pair test that seemed to favour 16x16 was refuted by the second reader. Not decidable |
| flat 3312 | 28 | a six-colour strip, RGBA16 | 4x32, 8x16 and 128x1 fit equally; the same refuted test was its only support |
| flat 1759 | 240 | two concentric discs, 62x62 stored 64 wide | I4 and IA4 give different pictures and nothing chooses between them. Not decidable |
| bank0C child 7 | 240 | one 24-byte record copied unchanged into ten scenes | no archive loader call can ask for child 7 (all 61 call sites read, see below); a layout of five floats and a zero word would be guessed from the values alone |
| flats 1035, 1036, 1208, 3062, 4018 | 35 | stubs that keep an ID after a texture was removed | the only decoded-size-1 flats; a source would be "decoded size 1, one zero byte", a record of the container and nothing else. Counting it is a policy question, and the answer was no |
| flat 3811 | 53 | a four-level CI8 chain | the best layout is 32x16 with four levels, but level 1 agrees with level 0 at 0.056, against a minimum of 0.802 over the 293 credited chains |
| flat 2687 | 915 | an unfinished export | bytes 0 to 1023 are a recoloured copy of the credited flats 2684, 2685 and 2777, the lower levels hold one index, there is no palette, and 128 bytes at 1392 to 1519 are unexplained and occur nowhere else. No source form exists that does not store those 128 bytes as they are |
| flat 2647 | 24 | 1,024 zero bytes with three stray values | CI8 is excluded and no format can be measured. Raw bytes we do not understand |

By unit: flat 1,820 and bank0C 240. `assets/storage/bank02/unreconstructed` no longer
exists. No consumer was found for any item, and no run-time trace is expected to settle
one: the static code already excludes every direct reader a trace could show.

### Statements of this record that the study corrects

* bank02 clip 83/18, "its place is chosen by fit" (the table of the first ruling and the
  [follow-up](us_unreconstructed_followup.md#bank-17-marker-lists-and-bank-02-clips-820-and-8318-2736-bytes)):
  this holds for the smoothness test only. The starting pose fixes place and width.
* bank0C child 7, "C loads children 2, 3, 4, 5, 6, 8, 9 and 10 by literal number, never
  7": two loader call sites were open when that was written. Both are closed now. The
  call at `0x1513B63C` builds a path of depth 2 and its callers pass bank 9; the load at
  `src/game/actors/actor_movement_combat_and_animation.c:3556` uses bank 2 or bank 10. The statement is now checked
  for all 61 path-loader call sites.
* flat 2687, "bytes 0-1391 fit the chain exactly" in the follow-up: they fit the sizes of
  a five-level chain, but only bytes 0 to 1023 are a picture (the recoloured copy named
  above); the lower levels are one index each.

### Checks

The change was written by one agent and then read by a second that had not written it
and was asked to refute it. The second reader re-derived the frame 0 comparison with a
parser of their own, decoded all 2,682 clips of bank 02 under the new variant (only
83/18 is accepted), compared the old and the new codec on 600,000 inputs (no
difference outside the variant), and made 1,334 single edits to the clip's source (none
accepted). It did not refute the change. Its fixes are a separate commit: the variant
accepts a width of exactly 16, the second-parser check now reads the stored bytes, a
field given twice in the source is refused, the route table of model 165 has its own
test, and several sentences say more exactly what was measured.

### Validation (2026-12-24)

At the code state of `d22b1dc1` (the commit before this section), in the pinned toolchain
container, one job at a time. The checks ran before the branch was moved onto main
`7b159f05`; the commit was `547f5a32` then, and the first commit `e9ad969b`. The move
changed no file of the clip's builder, and the changed test files were run again after it.

| Check | Result |
| --- | --- |
| `./conker build --all --assets` | pass: every family builder reproduced its bytes and the rebuilt ROM checks (`build/us/conker.us.z64: OK`); the animation-clip builder verified 268,232 bytes, all of its three objects |
| animation tests (`test_animation*.py`), in the container | 75 pass |
| the two changed test files on the host | 30 pass with the ROM; without ROM, `lib/ultralib` and build tree 19 pass and the 11 ROM tests skip |
| evidence-path and read-watch tests | pass |
| `./conker objdiff report` | not completed. One run, at the first commit, was stopped during preparation because free disk fell below the 4 GB limit of this machine; it was not repeated |
| units that run had prepared | remainder units for flat (1,820 bytes) and bank0C (240) only, none for bank02; base and target objects of the three animation-clip units equal over all their bytes (`00D3CBA0` 52,624, `00E86CF8` 44,392, `00EEC120` 171,216) |
| native report totals | open: Data matched is expected to rise by 736 against the report of `348c6271` (65,042,660), with nothing else moved; this is to be confirmed by a report of the combined branches |

## Ruling of 2026-12-25 (maintainer): flat 1692

**Answer: count flat 1692 (466 bytes) as IA4.** The earlier reason to leave it out was
that its bytes read as I4 and as IA4 and only neighbouring IDs spoke for IA4. New
evidence: a trace of the scene that shows the same figure found that the game draws it
from 4035 and 4036, two IA8 textures that are black with the shape in the alpha alone.
Mirrored, they are the picture of 1692, and read as IA4 it is built the same way. 1692
itself was not loaded in the traced scene. The
[record](us_texture_row_pitch.md#flat-1692-ruling-of-2026-12-25) holds the measurements, the trace
and what stays unknown: no loader of 1692 is known, so IA4 is strongly supported, not
proven.

This also corrects "no run-time trace is expected to settle one" above. That held for
readers of the items themselves; here the trace showed other textures of the same picture.

**1,594 bytes stayed out** until the [second ruling of that day](#second-ruling-of-2026-12-25-maintainer): flat 1,354 (1035, 1036, 1208, 3062, 4018, 1586, 1759, 2647, 2687,
3312 and 3811) and bank0C child 7, 240. This ruling did not change the reasons above.

### Validation (2026-12-25)

At `ef39af14`, in the pinned toolchain container; the commit after it changes only this
record.

| Check | Result |
| --- | --- |
| `./conker build --assets` | pass; the rebuilt US ROM has SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, equal to the original. Run on the same files just before they were committed |
| full test suite, in three parts | 4,330 run, 44 skipped, none failed |
| `./conker objdiff report` | no compile error; Data matched 65,116,666 of 65,120,512, up 466 from main `f57c1de1` (65,116,200); `assets/flat/textures/1692` 466 of 466; code 100% |
| uncredited asset units | flat 1,354 and bank0C 240 bytes |

## Second ruling of 2026-12-25 (maintainer)

Asked with a table of twelve items, each with the best reading, what supports it and what
speaks against it, the maintainer answered "Count 1 to 8". Items 1 to 3 are
[GAME data](game_unread_data.md#state-after-the-second-ruling-of-2026-12-25). Items 4 to 8 are
1,489 bytes of asset storage:

| Item | Bytes | Source form | What is not known |
| --- | ---: | --- | --- |
| bank0C child 7 | 240 | typed records, five `unconsumed` `f32` and a zero member, pinned to ten scenes ([record](us_scene_record_layout.md#child-7-approved-2026-12-25)) | what the members mean; no build reads them |
| flat 2687 | 915 | five CI8 PNGs, one IA4 PNG, a pinned zero fill and zero palette | its only consumer is an ECTS model; 912 zeros in the middle are unexplained |
| flat 1759 | 240 | I4 PNG, 64x62 | no consumer; IA4 is unlikely, not excluded |
| flat 1586 | 59 | RGBA16 PNG, 16x16 | **format and size are inferred**: no consumer was found and other widths are not excluded. The maintainer made this mark a condition |
| flats 1035, 1036, 1208, 3062, 4018 | 35 | empty texture slots, nothing stored | when the original tool wrote this form and when a size of 0 (flats 1767 and 1768) |

The evidence is in the [follow-up](us_unreconstructed_followup.md#follow-up-of-2026-12-25). The
ruling covers these resources only. For the last row it reverses the answer of 2026-12-24.

**105 bytes stayed out** until the [third ruling of that day](#third-ruling-of-2026-12-25-maintainer): flat 3811 (53; level 0 is another picture than
level 1), flat 3312 (28; no RGBA16 texture that narrow is known) and flat 2647 (24; three
non-zero bytes, two formats fit).

## Third ruling of 2026-12-25 (maintainer)

Asked about the last 109 open bytes, the maintainer answered "All but 2647". It splits
[one GAME unit](game_unread_data.md#state-after-the-third-ruling-of-2026-12-25) (4 bytes) and counts
two flats, marked as inferred:

| Item | Bytes | Source form | What is not known |
| --- | ---: | --- | --- |
| flat 3811 | 53 | four CI8 PNGs, 32x16 and three smaller levels, one palette | **format, size and number of levels are inferred**; level 0 is another picture than level 1; no consumer |
| flat 3312 | 28 | RGBA16 PNG, 8x16 | **format and size are inferred**; no other RGBA16 texture is this narrow; no consumer |

The [record](us_texture_row_pitch.md#two-resources-in-an-inferred-form-third-ruling-of-2026-12-25) holds what speaks
for and against each. The ruling covers these two IDs only.

**24 bytes stayed out** until the fourth ruling: flat 2647, for which nothing chooses a format.

## Fourth ruling of 2026-12-25 (maintainer)

Asked "Count flat 2647 as an unidentified texture?", the maintainer answered "Count as unidentified".
The source says that the resource holds 1,024 bytes, all zero except three, and that its format and
purpose are unknown ([record](us_texture_row_pitch.md#2647-an-unidentified-resource-fourth-ruling-of-2026-12-25)).
It claims no picture, and the form is limited to this ID.
