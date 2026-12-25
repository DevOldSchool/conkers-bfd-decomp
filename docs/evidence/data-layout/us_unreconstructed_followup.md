# US unreconstructed storage: follow-up findings

Follow-up to [the storage map](us_unreconstructed_storage.md), started 2026-12-23 at
`5ab84c3b`. It records what was learned about the 27,642 bytes that stay
unreconstructed. Nothing here is credited: each section says what a maintainer ruling
would have to accept. The run-time watch of bank 0C and bank 15 is in
[its own record](us_unreconstructed_runtime_reads.md).

Corrected 2026-12-24: an independent check found errors in this record. They are marked
"Correction" where they stand. The maintainer ruled on these findings on 2026-12-24; see
[the storage map](us_unreconstructed_storage.md#ruling-of-2026-12-24-maintainer).

Each finding was derived by one agent and then re-derived by a second agent that was
asked to refute it. "Review" lines give that second result. IDs are runtime flat
resource IDs; instruction addresses are debugger addresses of the US game.

## Flat 2873 has a reader (100 bytes)

Result: **reader found, statically and at run time.** The map held it back because
"the only descriptor declares twice the payload".

- CPU texture descriptor 120 at `80091100` is `{frame list 8009087C, 1 frame, flags 0,
  256x1, format 4 (I), size 1 (8-bit)}`. The word at `8009087C` is 2873, and it is the
  only word in game data with that value.
- `func_150D4300` (address taken at `150D4458`, call `150D4478`) and `func_151B7C38`
  (`151B7D08`, call `151B7D2C`) pass that descriptor and index `0x78` to
  `func_15142E24`. They are entries 13 and 14 of the effect draw table `D_8008A2A4`,
  dispatched by `func_15147C4C`, the draw callback of node classes 34 and 77.
- `func_150950D4` uploads `(1 + 256) >> 1 = 128` 16-bit units, 256 bytes, from the
  128-byte payload.
- The class start list `D_8008A1D0` holds `gsSPTexture(0x8000, 0x8000, ...)` at
  `8008A1E0`, and the vertex S values are 5, `0xFFA` and `0x1FA4` (`150D43DC..150D43E4`,
  `151B7F08/0C`): texels 0.08, 63.9 and 126.6 at scale 0.5. The draws address texels
  0-127, the 128 stored bytes. The other 128 uploaded bytes are never addressed.
- Run time: in forced scene 51 the flat loader's miss path (`1510D1D8`) was entered with
  `a0 = 0xB39` from `func_150950D4` (return address `15095194`, the call at `1509518C`).
  See the run-time record.

The stored bytes read as 256 4-bit texels: the nibble sequence is an exact palindrome
(0 mismatches), rising 0 to 15 and falling in steps of one, while the 128 bytes are not
(14 mismatches). That the picture was authored as I4 256x1 is inference; the descriptor
samples it as I8 128x1.

Review: survives. Not excluded: a scale change through an indirect call or a display
list edited at run time. No function that emits `G_TEXTURE` is reachable by direct calls
(depth 6) from the 18 table entries.

Ruling needed: the source form (I4 256x1 as stored, or I8 128x1 as sampled), and that a
descriptor which uploads more than the payload holds is acceptable, as for the
`cpu-source-strip` class (1956/1957).

## Flat 1208 is named by a descriptor (7 stored bytes)

Result: **correction to the map; no reader.** The map said no literal, table or
descriptor names the five one-byte flats. For 1208 that is wrong, as
[us_texture_ci8_factored.md](us_texture_ci8_factored.md) already notes.

- Record 32 of the CPU texture descriptor table `D_80090B60`, at `80090CE0`, points to
  the frame list at `80090840` and declares one IA8 64x64 frame. The first list word is
  `0x4B8` = 1208. Records 33-36 use the next four words, 1209-1212, which are 4,096-byte
  frames.
- The payload of 1208 is one zero byte, so the descriptor declares 4,096 bytes that the
  flat does not hold.
- No code takes the address `80090CE0`, and the only pointer to `80090840` is the
  descriptor's own word. 21 code sites index the table with a value from object bytes,
  arguments, callbacks or data records. Among the constant indices (66 of 82 calls of
  the `func_15130280` family, 30 of 51 of the `func_1513D2F0` family) none is 32-36.
  That covers about 75 of 207 descriptors, so it does not show that 32 is never used.
- Run time: a read watch on `80090CE0..80090CEB` and `80090840..80090843` saw no load
  from game code in any traced run, and flat 1208 was never inflated.
- Flats 4018, 4019 and 4020 equal 1208, 1209 and 1210 byte for byte (stored and
  decoded); 4021 and 4022 do not equal 1211 and 1212. Nothing names 4018-4020.

Review: survives. Whether any object selects descriptor 32 cannot be closed statically.

The other placeholders (1035, 1036, 3062, 4018) stay as before: no literal (all 53
`lui r,0` pairs in game code give 45 literal IDs, none a target or within 30 below one),
no game-data word outside the size table, the glyph tables and one coordinate table, no
preload base (all 35 are 4811 or more) and no `FD` command in the scanned banks. The
boot walk `func_15003570` reads the first 16 bytes of every flat entry and keeps only the
4-byte length, so the stored header of each placeholder is read and its payload is not.

## Flats 2-6, 184 and 3312 (601 bytes)

Result: **no reader.** Two structural facts are new.

Correction (2026-12-24): "still unknown" and the layout list below were wrong for 573 of
the 601 bytes. Flats 2-6 are I8 pictures, 8x15, of a capital A with grave, acute,
circumflex, tilde and dieresis, and flat 184 is an I8 picture, 8x11, of a capital C with
cedilla. They read when odd rows exchange the 16-bit halves of each 32-bit word; the
usual exchange of the two halves of a 64-bit word and the linear reading both give broken
glyphs, which is why the "images with 8-byte rows" attempt failed. The equal byte pairs
noted below are the repeated last column (column 7 equals column 6 in every row). Only
flat 3312 (28 bytes) stayed unknown; it counts since 2026-12-25 in an inferred form.

Loader: `func_1510D0EC` is the only code that fetches a flat payload (64 `jal` sites, no
pointer to it in data; its miss path at `1510D1D8` is the only caller of
`func_1510D374`). None of the 64 sites can pass 2-6, 184 or `0xCF0`: literals are
`0x508..0x1673`, computed IDs start at 4811, static table values at `0x102`, the 207
descriptors name 237 frame IDs with minimum 287, the bank 01 texture tables hold 971 IDs
without a target, and no texture command in the scanned banks names one. Limit: a small
value such as 2-6 cannot be searched as a plain data word, so an asset-driven byte field
outside those formats is not excluded. At run time none of the seven was inflated.

Flat 3312 (256 decoded bytes): read as 128 big-endian RGBA5551 texels it is six uniform
bands of 8, 24, 24, 24, 24 and 24 texels: grey with alpha 0, then green, lime, yellow,
orange and red with alpha 1. Rows are uniform at widths 1, 2, 4 and 8 and not at 16, so
the bytes do not fix a width. Its neighbours 3313 and 3314 are loaded as literals at
`15093150` and 3315 at `15093C68`; `0xCF0` is loaded nowhere. Reading it as an unused
meter strip is a guess.

Flats 2-6 (120 bytes each) and 184 (88 bytes):

- every 16-byte record has byte 6 equal to byte 7 and byte 12 equal to byte 13;
- flats 2-6 differ only at offsets `09, 12, 13, 14, 15, 18, 1B, 1E, 1F`, all inside
  their first 32 bytes, and are identical from byte 32 on;
- that shared 88-byte part has the same equal-pair positions as flat 184, so 184 and the
  common part of 2-6 look like one record type;
- 120 and 88 are not multiples of 32. Correction (2026-12-24): the first text called
  them the only such flat sizes apart from the one-byte entries. That is false; flats
  123, 146, 631, 719, 721, 1070, 1381, 1651, 2364, 2365, 3298, 3394, 3929, 3979, 7678
  and 7699 are others.

Layouts that failed: images with 8-byte rows at 4, 8, 16 and 32 bits; a mip chain (later
levels are not averages; 88 fits no chain); CI4 with a 32-byte palette at either end;
1-bit bitmaps; `Vtx` records (the flag word is non-zero); display-list commands;
PNG-style filtered rows; a copy of other data (no 6-byte window with four or more
distinct bytes occurs elsewhere in the ROM).

Review: the loader and band facts survive; "no ID route" survives a bounded attack; the
layout list could not be checked independently beyond the facts above.

## Undecided flat pictures (6,991 bytes)

Result: **no further reader; measured readings that need a ruling.** The consumer search
covered code literals, the `a0` source at all 64 loader call sites, every word and
halfword of game data outside the size table, descriptor-shaped records, `FD` commands
in all banks except 02, 16 and 17, the preload groups and segmented LoadBlocks. Only
2873 (above) and 3775 are named by data. At run time, across all 67 scenes, only 2873
was inflated.

| Flat | Stored bytes | Reading | Evidence | Review |
| ---: | ---: | --- | --- | --- |
| 3775 | 632 | I4 64x128, one picture | descriptor at `80091858` (`D_8008CA4C[66]`) is I4 64x64 and uploads 2,048 of 4,096 bytes; all five callers of `func_150950D4` pass frame 0; rows 64-127 continue the same picture (row join 63/64 ranks 19 of 127; neither half tiles alone) | survives; no caller that selects index 66 was found |
| 1706 | 638 | CI8 32x16, 3 levels | same picture as consumer-proven 1707 with one element recoloured: equal colour at 430 of 512 positions (24 expected by histogram, 38 the most in 2,000 shuffles), 106 of 128 and 26 of 32 in the lower levels; only 8 of 256 palette words equal | survives |
| 2951 | 306 | CI8 16x32 | equal colour with consumer-proven 3064 at 405 of 512 positions (21 expected, 38 the shuffle maximum) | survives |
| 4679 | 441 | CI8 32x16 | row pitch 32 is the clear best (0.482 against 0.068, 14 of 16 rows); CI8 palette rule holds (48 indices, one filler) | width survives; it is **not** a positional twin of 4678 (28 of 512, no better than an unrelated texture) |
| 304 | 1,519 | RGBA32 32x32 | row-swap fit 28 good and 2 bad at width 32 (12/15 at 16, 1/13 at 64); the test picks the true width on 73 of 73 proven RGBA32 textures; byte-lag correlation 0.907 at lag 4 | survives; the landed sign test gives 23 of 32 rows (p = 0.010). Correction (2026-12-24): an earlier review had already refused 304 on a layout margin of 1.267 against the required 1.3 ([TMEM structure review](us_tmem_structure_textures_review.md)); this row left that out |
| 4245 | 289 | I4 128x64 | landed row pitch admits it (22 of 23 rows, 0.708, next 0.221); nibble order 107 to 0; I8/IA8 64x64 and I4 64x128 are refused | survives; I4 over IA4 is plausible, not shown |
| 4179 | 486 | I8 64x64 | rim texels: rank correlation of the byte value with radius 0.932, never reached when low nibbles are shuffled within their high nibble (maximum 0.910 in 2,000 trials); nibble order 71 to 1,134, so 8-bit | survives, on a test specific to this picture |
| 3352 | 51 | CI4 16x16 | indices exactly 0-4, TLUT slots 5-15 equal to the filler; that prefix rule holds on 1,579 of 1,627 proven CI4 with fewer than 16 indices and on 0 of 4,965 whole proven payloads of other formats; one connected shape at 16 wide | survives; the landed palette-order test cannot apply (11 of 16 slots are zero) |
| 1692 | 466 | 4-bit 64x128, one-bit silhouette | nibble order 202 to 0; row pitch 126 of 126; every nibble is 0 or 1 | 4-bit and width survive; IA4 against I4 **cannot be decided from the bytes**. Counted as IA4 since 2026-12-25, on the textures the game draws the same figure with ([record](us_texture_row_pitch.md#flat-1692-ruling-of-2026-12-25)) |
| 3580 | 346 | 4-bit 64x64, I4 leaning | nibble order 118 to 0 (53 proven I4 score 0.81-1.00, 17 proven I8/IA8 0.21-0.76); pitch 0.934, 49 of 51 rows | survives as worded |
| 1586 | 59 | RGBA16, width open | 16 uniform 32-byte blocks stepping by at most one per 5-bit field; widths 4, 8 and 16 give the same picture | not reviewed separately |
| 1759 | 240 | 4-bit 64x62; I4 or IA4 | edge test 74 of 74; pitch 50 of 50; three nested regions of nibbles F, E, D fit both formats | still unknown |
| 890 | 426 | RGBA16 32x32, 5 levels | see below | see below |
| 3811 | 53 | CI8, geometry open | TLUT byte-identical to proven 3436 and 3264; seven chain tables fit 1,216 bytes and none regenerates | still unknown. Since 2026-12-25 counted [in an inferred form](us_texture_row_pitch.md#3811-ci8-32x16-with-four-levels-inferred) |
| 2687 | 915 | partly CI8 32x32 x5 | bytes 0-1391 fit the chain exactly; bytes 1392-1519 are unexplained; the rest is zero | still unknown. Since 2026-12-25 the 128 bytes are [explained](#flat-2687-has-a-layout-from-the-ects-build-915-bytes) |
| 2647 | 24 | none | three non-zero bytes in 1,024 | still unknown; since 2026-12-25 counted [as unidentified](us_texture_row_pitch.md#2647-an-unidentified-resource-fourth-ruling-of-2026-12-25) |

The map's phrase "the rows do not measure one width" overstates 1706, 2951 and 4679:
each measures its claimed width as the clear best and only misses the 2^-10 limit, which
16 rows can hardly reach. Proven 1707 itself scores 14 of 16.

Flat 890: the `rgba16-32x32-5` layout fits (2,736 pixel bytes plus 16 zero bytes; level 0
pitch 32 on 30 of 32 rows). The eight proven chains of the same size, 1112-1119,
regenerate exactly with the SDK filter; 890 does not: 168 of 256, 36 of 64 and 6 of 16
texels match at levels 1-3, and the best of 384 other filters matches 50 of 124 opaque
texels. Level 4 does equal the SDK reduction of stored level 3. The alpha planes are
consistent with any reduction, not specifically the SDK one, and level 2 has one texel
that the SDK filter gets wrong. So 890 would be a class of one: authored RGBA16 levels
with no proven precedent. Extending RULING 6 to it needs a format rule in place of the
TLUT rule (`rgba16-opaque-alpha` fails, 348 of 1,024 alpha bits are set), a forced level
table (five and six levels both fit the size) and an image review of each level.

Rulings needed: whether a near-twin (same picture, same positions, different bytes)
fixes geometry (1706, 2951); whether the measures used here are acceptable (row-swap fit
for 304, the palette-prefix rule for 3352, the radial test for 4179, nibble order for
3580 and 4245); the `bank-split-full-image` reading for 3775; and RGBA16 authored levels
for 890.

## bank 0F entries 21, 40 and 119 (1,718 bytes)

Result: **firmer negative.** Each entry decodes completely once the one unlinked item is
given a link, and nothing in the code can supply that link.

Entries 40 and 119 (identical 1,280-byte payloads): the map-bounded region 620..744
holds the key-16 program (instructions to 681, record-rule extent to 688) and then a
second well-formed program at 688..744 that no map record names.

- No map record, header word or aligned value in the entry equals 688.
- The command pointer (actor `+0x218`) is written at 92 sites: 49 store zero; the rest
  store the result of the map lookup `func_1507BB28`, the interpreter's `+1`/`+5`, the
  branch resolver `func_15075400`, or a rewind of 5.
- 32 opcodes branch: 31 call `func_15075400` directly and opcode `0xB6`
  (`func_150798F8`) branches through opcode `0xA1`'s function. Modelling all 32 with both
  outcomes, the 100-step marker scan, relative skips and run-on through fill, over 1,054
  map-located programs in 121 entries, nothing reaches 688..744.
- Unreachable instructions alone do not set these entries apart: the same audit finds
  them inside 52 regions, credited ones included. What is unique is fill between two
  programs in one region: of 1,054 regions only these two hold more than one program.
- The second program's first nine instructions equal the start of the entry's own
  programs 1 and 16; its tenth occurs nowhere else in the bank.

Entry 21: the 24 bytes at decoded 1196..1220 sit where an action table would, after the
last event stream and before the collision table, while header words 2 and 3 are zero.

- They equal the one-record action tables of entries 7, 8 and 10 byte for byte, and
  occur nowhere else in the bank.
- The four action readers (`func_150562FC` at `1505656C`, `func_1505959C` at `15059750`,
  `func_1505E7CC` at `1505E7F8`, `func_1505E874` at `1505E8B8`) take their base from
  header word 2, which the loader `func_1503D660` relocates only when it is non-zero.
- The event reader cannot run over the last sentinel into them: the one index-advancing
  event of the entry lands on its own stream's sentinel.

Run time: both entry 21 and one of 40/119 were loaded during the scene tour. They are
compressed streams, so the watch cannot say which decoded bytes were used.

Side finding, a reader for one stream documented as unreferenced: in entries 0 and 128,
record 0 of stream 314 has event id 161 (`func_1507488C`) with parameter `0x0200FF00`.
When the actor flag at `+0x2E4` is non-zero it adds 2 to the event index, and
`func_1506AD30` then increments, so the reader lands on record 0 of stream 315, one of
the seven streams of each entry that no route points to. That path is static, not
traced.

Review: all of the above survives; the review supplied the count of 32 and the remark on
unreachable instructions.

Ruling needed: a named unreferenced program pinned to entries 40 and 119, and a named
unlinked action record pinned to entry 21. The codec refuses both today.

## bank 16 title residue (3,297 bytes)

Result: **a rule for all 157 ranges, with one typed constant.**

- 151 ranges are identical. Each is bytes 12..32 of an ID3v1 tag whose title is
  `untitled` followed by NUL; all 151 tags are identical over their 128 bytes.
- The six mirrored ranges (entries 21, 212, 219, 221, 302, 313) are the exact byte
  reversal, and the accepted block-residue rule already produces them:
  `mp3_residue_codec.sources` maps each onto tag offsets 32..12 of the same stream. They
  depend on where the stream ends in the 1,020-byte grid, not on the title. If the 151
  were regenerated the six would follow without new code.
- Bytes 11..20 of the residue equal the first ten characters of the tag's own artist
  field. Because the tags are identical this is one comparison, not 151.
- Bytes 0..10 are the literal ` /c:"" /a:"`, which occurs nowhere else in the ROM,
  the decoded code and data, the banks or the flats.

So the 30-byte title field reads as 30 characters of a tagging command line: the title,
its closing quote overwritten by NUL, then the comment and artist options up to the
field end. The five other tagged streams (118, 119, 141, 142, 175) are space-padded and
carry no residue. No tool with `/t:`, `/a:` and `/c:` switches was identified.

The rule `remainder = (K + artist)[:30 - len(title) - 1]` reproduces 157 of 157, but only
with K as a typed 11-byte constant. Nothing reads the bytes: `mp3main_read_frame` stops
at the tag. In the play run seven residues were loaded with their stream buffers, and
no load and no `bcopy` covered them ([run-time reads](us_unreconstructed_runtime_reads.md)).

Review: survives.

Ruling needed: a typed argument-template constant, the same kind of exception as RULING
4's fill character.

## bank 17 marker lists and bank 02 clips 82/0 and 83/18 (2,736 bytes)

Added 2026-12-24: the first version of this record had no section on these three items,
and the map repeated "no reader found" for the marker lists without the relations below.
The facts were found by the independent check and re-derived when the items were built.

bank 17 marker lists (656 bytes, 25 ranges): no reader of the contents is known, but
credited data locates every list. Exactly 25 of the 2,786 wave records hold 112 at
`+0x14`; taken from the sound's own base that word is the first byte of the list, eight
zero bytes into the range, in 25 of 25 cases. The size byte of the credited sound pointer
(size minus one) ends at the range end in 25 of 25. Every list is a run of rising
`{position, 0x42, flag}` records closed by `FFFF 0000`: 22 lists of two records, two of
four and one of six, 448 list bytes and 208 zeros. One position, 11,488, exceeds the
11,168 samples of its wave, so "sample position" is not shown. The native patcher clears
the `+0x14` word. Details: [sound bank](us_sound_bank_reconstruction.md#marker-lists-ruling-of-2026-12-24).

bank 02 clip 82/0 (1,344 bytes): with the ordinary ten-byte header the 64-byte descriptor
runs out of words after 23 of the 24 rotation words (the 24th would start at offset 64). Without the step and reserved bytes,
an eight-byte header, everything closes: descriptor end 64, 82 channel bits, stride 17,
75 frames equal to the duration byte, the six spare bits zero in all 75 frames, and five
zero bytes after the last frame. No code reads an eight-byte header; `func_150A8A18`
would misread the clip, and no route selects it. Details:
[residual clips](us_residual_animation_clips.md#entry-82-pair-0-1344-bytes-credited-by-the-ruling-of-2026-12-24).

bank 02 clip 83/18 (736 bytes): the ordinary header parses to the descriptor end at 246
with 39 joints, duration 27 and step 4. The channels then need 471 bits per frame against
a stored stride of 61 bytes (488 bits): 16 bits and one spare bit per frame are
unaccounted for. A 16-bit root Z would close the stride, but its place is chosen by fit,
nearby places fit almost as well, and there are only eight frames. It stays unknown and
uncredited.

Superseded later on 2026-12-24: "chosen by fit" holds for the smoothness test only. Read
with the 16 bits between root Y and the first rotation, frame 0 is the starting pose of
the credited clips 83/2 and 83/6 in 55 of 55 moving rotation channels; at the frame end
it is 1 of 55. A second ruling credits the clip. Details:
[residual clips](us_residual_animation_clips.md#entry-83-pair-18-736-bytes-credited-by-the-second-ruling-of-2026-12-24).

## The placeholder flats: size prefix read, stream derived (35 bytes)

Correction (2026-12-24): [us_texture_ci8_factored.md](us_texture_ci8_factored.md) had
already withdrawn a rebuild of these five flats after review, as the byte under a name.
The ruling request below would therefore reverse a withdrawal, which this section did
not say. The maintainer did not approve it; the five flats stay uncredited.

Result: **reader for 20 bytes, rule for the other 15.** Each of flats 1035, 1036, 1208,
3062 and 4018 is stored as seven bytes.

- Bytes 0-3 are the decoded size, 1. The boot scan `func_15003570` reads 16 bytes at
  the start of every flat entry and stores this prefix in `D_800B87A0[id]`:
  `150035F8 lbu t8,0(v0)`, `15003600 lbu t1,1(v0)`, `15003604 lbu t4,2(v0)`,
  `150035FC lbu t7,3(v0)`.
- Run time: with the group watched (`--watch-groups flat-placeholder`, with `--include-credited` since the group is credited), those four
  instructions read bytes 0, 1, 2 and 3 of each of the five stored ranges, once each, 20
  reads, during the boot scan. These are the only reads of uncredited bytes that any
  traced run reported.
- Bytes 4-6 equal the raw deflate stream of one zero byte at zlib level 9, in 5 of 5.
  The same encoder setting reproduces the stored stream of flats 2-6.

So the stored bytes follow from "decoded size 1, payload one zero byte". What stays
unproven is the payload itself: no run inflated any of the five, and only 1208 is named
by data (above).

Review: the boot scan and the run-time reads were found by the review of the run-time
record; the stream equality was run once and not reviewed again.

Ruling needed: whether a one-byte zero payload that nothing inflates may be a generated
value, as the generated zeros under RULING 4 are.

## Follow-up of 2026-12-25

Each finding was derived by one reader and then attacked by a second one with their own
unpackers and scans. The findings credit nothing by themselves. The
[second ruling of 2026-12-25](us_unreconstructed_storage.md#second-ruling-of-2026-12-25-maintainer)
counts bank 0C child 7, the five placeholders and flats 2687, 1759 and 1586, in the forms
named here under "Ruling needed". The
[third ruling of that day](us_unreconstructed_storage.md#third-ruling-of-2026-12-25-maintainer) counts flats 3811 and
3312, marked as inferred, and the
[fourth](us_unreconstructed_storage.md#fourth-ruling-of-2026-12-25-maintainer) flat 2647 as unidentified.

### bank 0C child 7 had a loader (240 bytes)

The map said no loader, stride or reader is known. The ECTS build has the loader, and it
gives the stride; a reader still does not exist in any build.

- ECTS `func_15014B54`, called once from `15006EC8`, loads the path
  `{0xD, scene, 7}` (the scene bank is `0D` there), stores the pointer at `800B9310`
  and `size / 0x18` as a byte at `800B9314`. So child 7 is a list of 24-byte records
  and its length gives the count.
- Those two addresses are used by that function only. The debug build has the path
  loader but neither the call nor the two variables, and the EU and US builds are the
  same in that respect.
- 44 of 65 ECTS scenes, 12 debug scenes and the ten US and EU scenes (3, 8, 13, 21, 22,
  24, 33, 34, 37, 42) hold it. Every one is a single record with the same 24 bytes:
  -263, 1007, -371, 100 and 0.8 as `f32`, then a zero word. No copy of them exists
  elsewhere in the four ROMs.

Not known: what the members mean. That they are five floats and a word is read from the
values, not from code. The zero word can be a float, an integer or padding.

Ruling needed: a typed list with `f32 unconsumed_00` to `unconsumed_10` and a zero word
`unconsumed_14`, pinned to the ten scenes, with the count taken from the loader's rule.

### The placeholder flats in the other builds (35 bytes)

The same seven bytes stand in all four builds. IDs in this order are US 1035, 1036, 1208,
3062, 4018; EU 1035, 1036, 1208, 3064, 4020; debug 1044, 1045, 1225, 3097, 4056; ECTS 990,
991, 1162, 2980, 3946. ECTS has five more: 2902, 2904, 2913, 2914 and 3530. They are the
only flats that decode to one byte.

Five ECTS stubs are named by texture descriptors that declare whole pictures: 1162 as IA8
64x64 (the counterpart of US 1208), 2902 and 2904 as RGBA16 32x64, 2913 and 2914 as RGBA32
32x32. So a stub stands in the slot of a picture that is not there. No reference to those
five descriptors was found, so "drawn" is not shown.

Against a simple rule: flats 1767 and 1768 are empty in another way, with a stored size
of 0, so the tool had two forms and nothing says when it wrote which.

Ruling needed: a named "empty texture slot" for these five IDs, whose one zero byte the
builder generates and whose seven stored bytes follow from the pinned encoder.

### Flat 2687 has a layout, from the ECTS build (915 bytes)

The table above calls bytes 1392-1519 unexplained. They are a detail plane, and ECTS
model bank 5 shows it. US 2687 is ECTS 2622, equal in stored and decoded bytes; IDs in the
other builds come from each build's own flat size table (ECTS ROM `0x220030`).

- Bank 5 entry 3 (stream `0xFDBD90`, commands `0x15C0..0x1640`) loads 2622 with dxt 0, so
  TMEM offsets are payload offsets. Tiles 1-5 are CI8 at words 0, 128, 160, 168 and 172:
  32x32 and four smaller levels. Tile 0 is `F56002AE 00013C4F`: IA4, line 1, word 174 =
  byte 1392, masks 4/4, 16x16. That is exactly the 128 bytes. Triangles follow.
- The same class as credited 2689. Of 133 flats with the five-level row padding only these
  two have data directly behind byte 1392.
- Entry 9 names the same ID with the same sizes and detail tile, but as RGBA16, which reads
  3,248 of 3,072 bytes: stale in format, in agreement on the geometry. Entry 13 loads only
  level 0. Neither the debug nor the US build has a consumer.

Against: 1,040 zeros stand between the detail plane and the palette (2689 has 16) and
912 of them are explained by nothing. The palette is all zero, so ECTS would draw it
invisible unless code replaces the palette, which was not searched. Levels 1-4 hold only
index 57. The 128 bytes show no 16x16 picture of their own; the size rests on the tile.

Ruling needed: geometry from a consumer that only the ECTS build has, and a pinned fill of
1,040 zeros with a zero palette. Source: five CI8 PNGs and one IA4 PNG. A rebuild from
these reproduces the 915 stored bytes.

### Flats 1759, 1586, 3312, 3811 and 2647

| Flat | Bytes | Best reading | For | Against |
| ---: | ---: | --- | --- | --- |
| 1759 | 240 | I4, stored 64 wide, the picture 62x62 | all 322 value changes are one step (204 F/E, 118 E/D), a soft spot; read as IA4, 36.6% of the edges would change alpha and intensity in a step of one, against at most 9.1% in 25 credited IA4 images and 5.0% in 164 IA8; 44 of the 82 other I4 images reach 30% (numbers [corrected](us_texture_row_pitch.md#1759-and-1586-supported-not-proven)) | no credited I4 texture stays at 8 or above; no consumer |
| 1586 | 59 | RGBA16 16x16 | 33 credited RGBA16 textures have this size; 8x32 would double every row, which one of 6,967 credited pictures does | other widths are unlikely, not excluded; no consumer |
| 3312 | 28 | RGBA16 8x16 | bands of 1, 3, 3, 3, 3, 3 rows; 4x32 would double every row; stands before the HUD pictures 3313-3315 | no RGBA16 texture or tile that narrow is known; no consumer |
| 3811 | 53 | CI8 32x16, four levels | level 2 resembles level 1 reduced, but no simple filter gives it; the four credited 32x16 chains of 1,216 bytes have four levels; the common 16x32 layout is excluded by its row padding | level 0 (three lines) is another picture than level 1 (two blobs): correlation 0.06, no credited chain is below 0.4; bytes 672-703 are zero, so the level count is convention |
| 2647 | 24 | none; I8 32x32 is a guess | three credited I8 32x32 grid tiles are nearly as empty | three non-zero bytes in 1,024, which lie apart; I8 32x32 and CI8 16x32 with a palette both fit |

For 1759, 1586, 3312 and 3811 a rebuild from PNGs in that reading reproduces the stored
bytes. That does not choose the reading: 1759 rebuilds from IA4 as well.
