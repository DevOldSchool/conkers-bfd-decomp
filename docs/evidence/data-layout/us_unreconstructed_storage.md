# US asset storage that was still unreconstructed

Map of the 131,325 bytes in the ten `assets/storage/*/unreconstructed` units at
`f8d461e6` (2026-12-23). Every range has one label. Offsets, sizes and reasons are in
[us_unreconstructed_storage.json](us_unreconstructed_storage.json); it stores no content.

| Label | Bytes |
| --- | ---: |
| Explained and rebuildable (now rebuilt) | 103,683 |
| Read by no code we can find | 18,332 |
| Explained but blocked | 8,709 |
| Unknown | 601 |
| **Total** | **131,325** |

27,642 bytes stay unreconstructed and uncredited. The tables below show the state
before the ruling of 2026-12-23; its six items (5,537 bytes) are rebuilt since.

## Rebuilt

58 flat textures; see [us_texture_row_pitch.md](us_texture_row_pitch.md).

## Read by no code we can find

"No reader" means that no loader, table or descriptor reaches the bytes in the
matched US code. The table is the static result. A run-time read watch was taken
afterwards; see [the follow-up](#follow-up-of-2026-12-23).

| Group | Bytes | Content | Trace |
| --- | ---: | --- | --- |
| bank0C child 4, bytes `0C..17` | 6,132 | group reference slots 2-7, all zero | `func_150174C0` indexes up to the member count, which never exceeds 2 |
| bank0C child 2, bytes `1C..1F` | 2,044 | all zero in 511 records | `func_150039E0` loads 24 other members |
| bank0C child 8, bytes `06..0B` | 2,022 | `06..09` zero; `0A..0B` vary | `func_15096A68` reads `0/2/4` and `0C/10/14` |
| bank0C child 4, halfword `0` | 1,022 | 66 values | only cleared, at `1508EE00` |
| bank0C child 7 | 240 | ten equal records of five floats and a zero word | C loads children 2, 3, 4, 5, 6, 8, 9 and 10 by literal number, never 7 |
| bank16 title residue | 3,297 | 151 equal copies of 21 bytes after an ID3v1 title, plus six mirrored copies | `mp3main_read_frame` stops at the first tag byte |
| bank02 clips 82/0 and 83/18 | 2,080 | two clips with unusual descriptors | no route names them; `func_150A8A18` contradicts the layout |
| bank02 clips 124/36 and 146/21, tails | 735 | 14 + 1 stored frames after the last played one, and alignment | `func_1505E0C4` sets the limit that stops `func_1502D824` |
| bank15 scene headers | 804 | bytes `04`, `15`, `20`, `22..28`, `47`, `48` of 67 headers; most are constant, `23..28` look like two presets | no access through `D_800B0DF0`; the matched C uses none of these members |
| bank09 entry 447 | 738 | 54 emission points; `model_emission_points` decodes and re-encodes it | `func_151D2AB0` loads through `D_800AB140`, which names 432-452 except 447 |
| bank17 marker lists | 656 | lists in the external sound bank | no reader found |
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

Work after the ruling, from `5ab84c3b`. Nothing below is credited, so the total stays
**27,642 bytes** unreconstructed.

| Group | Bytes | Result | Record |
| --- | ---: | --- | --- |
| bank15 scene headers | 804 | documented negative: all 335 ranges loaded and watched in 67 scenes; 1,229,644 loads of the other header bytes, none of these | [run-time reads](us_unreconstructed_runtime_reads.md) |
| bank0C child 8, bytes `06..0B` | 2,022 | documented negative: all 337 records loaded; 3,498 loads by the position reader on nine records, none of these; the float reader did not run | same |
| bank0C child 4, halfword `0` and bytes `0C..17` | 7,154 | documented negative: 481 of 511 records loaded; 862,235 loads of halfwords `2`, `8`, `A`, none of these | same |
| bank0C child 2, bytes `1C..1F` | 2,044 | documented negative: 481 of 511 records loaded; the loader reads the words it uses and not this one (nor a few credited bytes that its other branch reads) | same |
| bank0C child 7 | 240 | documented negative: not touched by any transfer in any run | same |
| bank0C entry 62 (30 child 2 and 30 child 4 records) | 540 of the above | the entry's scene has no bank 15 header (slot 62 is empty); a forced load stopped in `func_15002FB4` before any bank 0C request; not shown to be unreachable | same |
| bank16 title residue | 3,297 | seven residues loaded with their stream buffers; no read and no copy covers them | same |
| bank17 marker lists; bank02 clips 82/0 and 83/18 | 2,736 | not touched by any transfer in any run | same |
| flat 2873 | 100 | **reader found**: descriptor 120 at `80091100`, drawn by `func_150D4300` and `func_151B7C38`; inflated at run time from `func_150950D4` in scene 51. Needs a ruling on the source form | [follow-up](us_unreconstructed_followup.md#flat-2873-has-a-reader-100-bytes) |
| flat 1208 (and 1035, 1036, 3062, 4018) | 35 | **map corrected**: descriptor 32 at `80090CE0` names 1208; no selector of it is known; at run time game code did not read the descriptor and the flat was not inflated. 4018-4020 repeat 1208-1210 | [follow-up](us_unreconstructed_followup.md#flat-1208-is-named-by-a-descriptor-7-stored-bytes) |
| flat 2-6, 184, 3312 | 601 | **still unknown**: no ID route at any of the 64 loader call sites and none inflated at run time. 3312 reads as six RGBA5551 colour bands; 2-6 share an 88-byte part shaped like 184 | [follow-up](us_unreconstructed_followup.md#flats-2-6-184-and-3312-601-bytes) |
| undecided flat pictures (without 2873) | 6,891 | **no further reader**; measured readings for 3775, 1706, 2951, 4679, 304, 4245, 4179, 3352, 1692 and 3580, each re-derived by a second agent; 890, 1759, 3811, 2687, 2647 and 1586 stay open. All need rulings | [follow-up](us_unreconstructed_followup.md#undecided-flat-pictures-6991-bytes) |
| bank0F entries 21, 40, 119 | 1,718 | **firmer negative**: nothing in 32 branching opcodes over 1,054 programs reaches the second program; the 24 bytes of entry 21 duplicate the action tables of entries 7, 8 and 10 and no reader gets a base to them | [follow-up](us_unreconstructed_followup.md#bank-0f-entries-21-40-and-119-1718-bytes) |
| bank16 title residue | 3,297 | **rule with one typed constant**: all 157 ranges are the tail of a 30-byte title buffer holding a tagging command line; an 11-byte literal plus the first ten artist characters; the six mirrors follow from the block-residue rule | [follow-up](us_unreconstructed_followup.md#bank-16-title-residue-3297-bytes) |
| flat 1035, 1036, 1208, 3062, 4018: stored bytes | 35 | **reader for 20 bytes**: the boot scan `func_15003570` (`150035F8..15003604`) reads each 4-byte size prefix, seen at run time; the other 15 bytes are the level-9 deflate of one zero byte | [follow-up](us_unreconstructed_followup.md#the-placeholder-flats-size-prefix-read-stream-derived-35-bytes) |
