# US residual bank-02 animation clips

Two bank-02 clips that `scripts/animation_clips_build.py` excludes through `SELECTION` have an
ordinary descriptor and ordinary fixed-stride frames; they were excluded only because their frame
segment is longer than the runtime duration reaches. This record rebuilds, from typed fields, the
**descriptor and the frames the game can fetch**: 43,817 bytes. The frames stored past the runtime
limit — **1 frame of entry 146 pair 21 and 14 frames of entry 124 pair 36, which the game does not
play** — and their segment alignment (735 bytes) were first left as backing storage. **The
maintainer ruling of 2026-12-23 credits them** ([record](us_unreconstructed_storage.md)): the
contract now rebuilds both whole segments, 44,552 bytes, and the manifest still records which
frames the game never fetches (see "Unplayed frames").

A third clip, entry 82 pair 0 (1,344 bytes), is rebuilt since the maintainer ruling of 2026-12-24
with a header variant derived from its data and pinned to it (see "Entry 82 pair 0"). The contract
then rebuilt 45,896 bytes. The last excluded clip, entry 83 pair 18 (736 bytes), is rebuilt
since a second maintainer ruling of 2026-12-24, with a second header variant pinned to it (see
"Entry 83 pair 18"). The contract now rebuilds 46,632 bytes, and all three linked objects are
complete.

| ROM span | Bytes | Entry / pair | Linked object | Content | Status |
| --- | ---: | --- | --- | --- | --- |
| `0xF07840:0xF11867` | 40,999 | 146 / 21 | `models/raw/00EEC120` | 272-byte descriptor + frames 0–292 (139 bytes each) | rebuilt |
| `0xE8ED48:0xE8F84A` | 2,818 | 124 / 36 | `models/raw/00E86CF8` | 88-byte descriptor + frames 0–64 (42 bytes each) | rebuilt |
| `0xF11867:0xF118F8` | 145 | 146 / 21 | `models/raw/00EEC120` | frame 293 + 6 zero bytes | rebuilt (ruling of 2026-12-23); never fetched by the game |
| `0xE8F84A:0xE8FA98` | 590 | 124 / 36 | `models/raw/00E86CF8` | frames 65–78 + 2 zero bytes | rebuilt (ruling of 2026-12-23); never fetched by the game |
| `0xD3CC80:0xD3D1C0` | 1,344 | 82 / 0 | `models/raw/00D3CBA0` | 64-byte descriptor + 75 frames (17 bytes each) + 5 zero bytes | rebuilt (ruling of 2026-12-24); nothing plays it, layout derived from the data |
| `0xD42D88:0xD43068` | 736 | 83 / 18 | `models/raw/00D3CBA0` | 248-byte descriptor + 8 frames (61 bytes each) | rebuilt (second ruling of 2026-12-24); nothing plays it; a 16-bit field is measured, its width rule is inferred, and one header bit is named unknown |

The original US ROM SHA-1 is `4cbadd3c4e0729dec46af64ad018050eada4f47a`. The research audit
script reproduces every number below and wrote the JSON record (`us_residual_animation_clips.json`, in Git history);
the research verification script rebuilt the spans from the JSON inputs (both scripts stayed in the
round's scratch workspace; the production checks are in the modules and tests named below). The
JSON record is the round-43 snapshot: it predates the rulings of 2026-12-23 and 2026-12-24 and
still lists 82/0 and 83/18 among its unreviewed clips.

## Consumers

The descriptor/frame layout is the one the accepted animation families already use
([reconstruction](us_animation_reconstruction.md), [single pairs](us_single_pair_animations.md),
[partial clips](us_partial_animation_clips.md)). The descriptor consumer is the
hand-written unit at `0x150A81D0` (`reference/game/us/asm/A81A0.s`,
`asm/nonmatchings/game_D5650/func_150A81D0.s`); the field reads used by the codec are:

| Field | Instruction(s) in `func_150A8A18` and its continuations |
| --- | --- |
| joint count + 1, descriptor byte 1 | `0x150A8A40` `lbu $t6, 0x1($a3)` |
| channel table starts ten bytes in | `0x150A8A3C` `addiu $t3, $a3, 0xA` |
| keyframe step, byte 8 plus one | `0x150A8A80:0x150A8A84` |
| flag `0x10`: decode the two frames separately | `0x150A8AF0:0x150A8AF8`, `.L150A8A00` |
| flags `0x40`, `0x20`: one optional halfword each | `0x150A8B00:0x150A8B18` |
| flag `0x80`: joint translation mask, six bytes per set bit | `0x150A8B1C:0x150A8B80` |
| root X/Y width nibbles (byte 6), signed bases (bytes 0, 2) `<< 12` | `0x150A8C30:0x150A8CD4` |
| root Z width = low nibble of byte 7, base byte 4 | `0x150A8CF4:0x150A8D08` |
| flag `0x40` word at `+0xA` in the root-Z path | `0x150A8D24`, `0x150A8D5C`, `0x150A8D88` |
| rotation word: base `& 0xFFF0`, width `& 0xF`, bit `0x10` adds a scale word (typed `base` is a multiple of 32; bit `0x10` is derived from the presence of a scale channel) | `0x150A8DFC:0x150A8E98` |

**Frame fetch.** `func_1502D824` (`0x1502D824`, [`animation_read_frame_data`](../../../src/game/actors/actor_draw_and_pose.c#L765)) reads the limit `L`
from state `+0x18`, the position `p` from `+0x08`, the stride from descriptor byte 5 and the
keyframe step `s` from descriptor byte 8 (`+1`). With `f = (int)p` clamped to `L - 1`:

* when `L <= p + 1` it fetches the single frame `(L - 1 + s - 1) / s`, i.e. `ceil((L - 1) / s)`,
  and then frame 0 (the wrap branch);
* otherwise `f <= L - 2` and it fetches frames `f / s` and `f / s + 1`.

Both branches give the same highest index `ceil((L - 1) / s)`; the layout of a frame does not
depend on its index (`source = stream + stride * frame`). `codec.runtime_frame_count` is this
formula. For transfers of 200 bytes or more the function rounds the copy length up to a multiple
of 16 (`func_10004514`), so for 146/21 (two frames = 278 bytes) up to 15 bytes beyond frame 292
can be copied to RAM; `func_150A8A18` never reads past the stride of the frames it was given, and
this record takes no credit from that rounding.

**Limit.** `func_1505E0C4` (`0x1505E0C4`, `src/game/actors/actor_movement_combat_and_animation.c:3500`, lines 3615–3630;
`reference/game/us/asm/55E50.s`) copies the descriptor to state `+0x40` and stores descriptor
byte 3 as the limit at `+0x18` (`0x1505E484:0x1505E4AC`). Only when that byte is `0xFF` and the
actor's model index is `0x92` (`0x1505E4E8:0x1505E51C`, `D_80099420[logical ID - 20]`) or `0xB7..0xB9`
(`0x1505E520:0x1505E528`, `D_8009953C`) is it replaced.

**Segments.** `func_1502AF04`/`func_1502B110` read the eight-byte segment records that bound
every descriptor and frame segment; the accepted `model_animation_build.animation_segments`
requires eight-byte alignment of each offset and size.

**Routes.** `func_1503D660` → `func_1503D5F0` → `func_1503D484` load the bank-0F route table and
`func_1505E650` maps a logical animation ID to a descriptor pair (see
[partial clips](us_partial_animation_clips.md)). `verify_runtime` re-derives from the ROM that
pair 36 of entry 124 is selected by logical ID 37 only and pair 21 of entry 146 by logical ID 23
only.

| Clip | Duration byte | Step | Runtime limit and source | Frames fetched | Stored frames | Frame segment |
| --- | ---: | ---: | --- | ---: | ---: | --- |
| 146/21 | `0xFF` | 2 | 585 = `D_80099420[23 - 20]` at `0x80099426` (model `0x92`, logical ID 23) | 0–292 (293) | 294 | 294 × 139 + 6 zero bytes = 40,872 |
| 124/36 | `0xFF` | 4 | 255 = descriptor byte 3; model `0x7C` has no override | 0–64 (65) | 79 | 79 × 42 + 2 zero bytes = 3,320 |

## What is rebuilt (43,817 bytes)

For each clip the typed record holds the descriptor fields and the runtime-reached frames, and the
encoder emits `encode_descriptor(record) + encode_frames(record)`:

* the descriptor (88 and 272 bytes) is parsed exactly as `func_150A8A18` reads it — ten-byte
  header, optional words, translation mask, three rotation words per joint with optional scale
  words — and its trailing bytes are the zero alignment to the eight-byte segment boundary that
  `animation_segments` requires (derived, not stored);
* every credited frame is one that `func_1502D824` can fetch under the limit `func_1505E0C4`
  stores, decoded with the widths of that descriptor; the packed alignment bits at the end of each
  frame are zero (7 bits × 65 frames and 6 bits × 293 frames) and are derived.

The credited range of a clip therefore ends at `descriptor + runtime_frames × stride`, an
unaligned offset inside the frame segment (`0xE8F84A`, `0xF11867`). `REVIEWED` pins
`descriptor_size`, `frame_stride`, `stored_frames`, `runtime_duration` and `runtime_frames`;
`reviewed()` re-derives each of them from the descriptor, the segment record and the route/duration
data and fails if any differs.

Independent agreement: the accepted native pose decoder
(`model_assets.decode_character_animation_frame`) agrees with the typed records on all 294 and all
79 stored frames (root, rotation, scale and joint-translation values), and the accepted clip codec
(`model_animation_build.clip_records`), told the stored extent, yields the same frames and
re-encodes the same bytes. As a regression the residual codec was run over every accepted nonempty
bank-02 clip: **2,634 clips, 58,209 frames, 3,958,840 bytes** re-encode byte-identically and decode
to the same frames and channel descriptors as the accepted codec. Header byte 9 is zero in all
2,682 clips of the bank and is treated as reserved (nonzero fails).

Bytes in the credit that no consumer reads are all regenerated zeros with a format-proven extent:

| Bytes | Where | What proves the extent |
| --- | --- | --- |
| 6 bytes | 146/21 descriptor, offsets 266 to 272 | the channel table ends at 266; the eight-byte segment record gives 272 |
| 2 bytes | header byte 9 of each descriptor | the consumer starts the channel table at `+10` and never reads `0x9($a3)` |
| 7 bits × 65, 6 bits × 293 | end of each credited frame | stride byte 5 against the channel bit sum |

The accepted clip family credits the same three kinds of zero storage in 2,634 clips.

## Unplayed frames (735 bytes, credited by the ruling of 2026-12-23)

The remainder of each frame segment is not arbitrary: `stored_frame_count` divides the segment
size by the stride (unique because the stride exceeds the eight-byte alignment), the result is 294
and 79 frames, and what is left must be exactly the zero alignment (6 and 2 bytes). `reviewed()`
decodes the **whole** segment on every run and fails if the tail is anything but frames of the same
descriptor plus zero alignment — so the backing bytes are validated even though they earn nothing.

Evidence that the tail frames are frames of the same clip (all reproduced by the reviewer):

* **Duration byte `0xFF` is a saturation marker.** Exactly eight clips in the bank carry it, and
  every one stores more frames than 255 ticks reach. For six of them the code-supplied duration
  equals the stored extent: 146/18 (267 frames, table 533), 146/19 (136, 270), 146/20 (133, 264)
  and 183/0, 184/0, 185/0 (161, 161, 321 frames, constant 641). 146/21 stores 294 frames (586–587
  ticks) while the table holds 585, and 124/36 stores 79 frames (310–313 ticks) while model `0x7C`
  has no override.
* **The descriptor ranges of 124/36 were computed over all 79 frames.** With all stored frames, 39
  of 39 nonzero-width channels use their top bit and 30 have a zero minimum; restricted to the 65
  fetched frames only 30 use their top bit and 19 reach zero. 23 of 39 channels have their minimum
  or maximum only in frames 65–78. (For 146/21 the single extra frame changes no channel range.)
* **Packed alignment is zero in every stored frame**, including the unplayed ones.
* **Motion is continuous across the runtime boundary.** Sum of absolute channel differences between
  consecutive frames: 124/36 boundary 163 (fetched-frame mean 447, random frame pairs about 3,400);
  146/21 boundary 2,357 (mean 3,144, random pairs about 12,900).

What that does not establish: no code path fetches frame 293 of 146/21 or frames 65–78 of 124/36.
`func_1505E0C4` is the only writer of the limit found (a bounded search of
`reference/game/us/asm`, not a proof of absence). Three accepted records state that these tails
stay raw (`us_animation_reconstruction.md`: "not permission to decode the entire remaining segment
as frames", "Entry 124's post-duration bytes remain raw"; `us_partial_animation_clips.md`: "The
unexplained tail of pair 21 stays excluded"; the Exclusions of `us_single_pair_animations.md`).
This record first left those statements true. `CREDIT_UNPLAYED_FRAMES = True` in
`animation_residual_inputs.py` extends each credited range to the whole segment (44,552 bytes,
both objects then completely regenerated). It was set on 2026-12-23, after the maintainer ruled
that these stored-but-unplayed frames are creditable; the three statements above are superseded
for these two clips only.
The single extra frame of 146/21 is the thinner of the two cases (continuity, zero alignment bits
and exact closure, but no range evidence).

## Entry 82 pair 0 (1,344 bytes, credited by the ruling of 2026-12-24)

This reverses the exclusion recorded here in round 43. The clip was refused because no game code
backs its layout; that is still so. The maintainer accepted a header variant that is derived from
the stored data and pinned to this one clip.

**Nothing plays the clip.** The bank-0F route table of entry 82 has 15 routes. They select pairs 1
to 13, all of the entry's clips except pair 0, and `verify_runtime` fails if a route ever names it.
No transfer touched its bytes in the scene tour ([runtime reads](us_unreconstructed_runtime_reads.md)).

**The game's parser contradicts the layout.** `func_150A8A18` starts the channel table at `+10`
(`0x150A8A3C`) and reads byte 8 as the keyframe step (`0x150A8A80`). Read that way, the 64-byte
descriptor runs out of words after 23 of the 24 rotation words: the 24th would start at offset 64,
the end of the descriptor. So the game would misread this clip if it ever loaded it.

**With an eight-byte header everything closes.** The variant is the ordinary header without its
last two bytes, the step and the reserved byte. Every other field keeps its ordinary meaning:

| Check | Value |
| --- | --- |
| Joints; optional words; translation mask | 8; none; joint 4 |
| Descriptor end after 24 rotation words, 3 of them with a scale word | 64, the size in the segment record |
| Channel bits per frame | 82, i.e. 11 bytes, plus 6 bytes of joint translation |
| Stride from the channels / stored in byte 5 | 17 / 17 |
| Whole frames in the 1,280-byte segment / duration byte 3 | 75 / 75 |
| Six packed alignment bits per frame | zero in all 75 frames |
| Rest of the segment | 5 zero bytes, the derived alignment |
| Sum of absolute rotation and scale differences | 103 on average between consecutive frames, 1,208 between any two frames |

The eight-byte header also agrees with the frame count: 75 frames for a duration of 75 is what a step of
one gives. `reviewed()` puts a step of one and a zero reserved byte into the descriptor and requires
the accepted clip codec to read the same 75 frames from the same segment.

**What is not known.** That the clip has an older version of the header is an inference from this
one clip. The field meanings are carried over from the ordinary layout, not read from code. Every
stored byte is a typed value or a derived zero, so no unknown field remains.

The typed record has no `keyframe_step` and carries `header_variant:
"without_step_and_reserved"`. The codec accepts that form only when the caller names the variant,
and only the `REVIEWED` row of entry 82 does. A clip the ordinary layout explains is refused under
the variant. `residual/manifest.json` repeats in a `note` that nothing plays the clip and that the
layout comes from the data. `CREDIT_UNPLAYED_FRAMES` does not concern it.

With clip 82/0 the family builder regenerated 51,888 of the 52,624 bytes of object `00D3CBA0`;
with clip 83/18 (next section) it regenerates all of them.

## Entry 83 pair 18 (736 bytes, credited by the second ruling of 2026-12-24)

This reverses the exclusion recorded here in round 43 and kept by the first ruling of 2026-12-24.
The earlier text said that a sixteen-bit root Z would close the stride, "but nothing consumes such
a width and eight frames are too few to carry the claim", and the storage map said the place of the
16 bits was "chosen by fit". A later study found evidence that does not rest on fit, a second
reader with a parser of their own could not refute it, and the maintainer accepted the clip
([record](us_unreconstructed_storage.md#second-ruling-of-2026-12-24-maintainer-clip-8318)).
No game code backs the layout; that is still so.

**The game's reading does not close.** Byte 7 is `0x50`. `func_150A8A18` takes the root Z width
from its low nibble (`0x150A8CFC andi $s0, $s1, 0xF`): width 0, with flags `0x40` and `0x10`. The
ordinary header then parses to the descriptor end at 246 (39 joints, duration 27, step 4), and the
channels need 471 bits per frame, 59 bytes, against a stored stride of 61. If the game loaded the
clip it would report no travel and read every rotation 16 bits early.

**Measured from the stored data.**

| Check | Value |
| --- | --- |
| Bits per frame with 16 bits between root Y and the first rotation | 7 + 14 + 16 + 450 = 487, i.e. 61 bytes, the stored stride |
| Spare bit | zero in 8 of 8 frames |
| Frames | 488 / 61 = 8, no tail; duration 27 at step 4 also gives 8 |
| Frame 0 against frame 0 of the credited clips 83/2 and 83/6 | equal in 55 of 55 rotation channels that have a nonzero width, and in root X and Y |
| The same comparison with the 16 bits at the frame end (the earlier reading) | 1 of 55 |
| The same comparison with another width at that place (8 to 17 tried) | 0 to 3 of 55 |
| Largest value of the 16-bit series | needs exactly 16 bits |
| Rebuild from the typed values | all 736 bytes equal |

The pose comparison is between the values the game would compute (base plus offset, as
`model_assets.decode_character_animation_frame` does), not between stored words: the channel words
of the three clips differ. It covers the 55 channels that move in 83/18, and root X and Y. The
clip holds its other 62 rotation channels at zero; 30 of those equal the siblings and 32 (joints
22 to 32) differ, so 85 of all 117 channels are equal. Root Z differs too: it is the field.

The comparison fixes the place and the width of the field in frame 0 only. For frames 1 to 7 the
place is not measured: they hold 16 bits more than their channels need (fixed stride, zero spare
bit), resemble no sibling pose, and the layout puts the field at the same place in every frame.
83/18 is the only one of 2,637 parsed bank-02 clips whose channel widths do not give its stride.

**Inferred, not measured.**

* That the 16 bits are one field, that it is root Z (travel), and that it lies at the same place
  in the frames after the first. The header sets the travel flag `0x40` and gives a total of
  31,248; the series runs 32,256 from the first to the last frame.
* The width rule: byte 7 would store the width in five bits, so that 16 is `0x10` and
  `0x40 | 16 = 0x50`. The game reads four bits. No exporter is known; that a tool overflowed the
  field is a guess and is stated nowhere as fact.

**What is not known.**

* Whether flag `0x10` (decode the two frames separately) is also meant. `0x50` results either way,
  and the frames rebuild identically with the flag taken as set or as clear.
* Why the travel value of frame 6 is 0, between the two largest values of the series. None of
  the 54 travelling clips the ordinary layout reads has a zero between nonzero neighbours (five
  have an interior value below half of both neighbours). The rotations of frame 6 are continuous
  with their neighbours.

**The six conditions of the ruling, and where each is met.**

| # | Condition | Where |
| ---: | --- | --- |
| 1 | The source does not state flag `0x10` as true or false | `separate_frame_decode` is the string `"unknown"` in `residual/clips.json`; the codec refuses `true`, `false` and any other value under this variant |
| 2 | The width rule is called inferred: five bits, for this clip only; the game reads four and would misread the clip | codec docstring, the `note` in `residual/manifest.json`, this section |
| 3 | Measured and inferred are kept apart | the two lists above; the `note` has a "Measured:" and an "Inferred:" sentence |
| 4 | The travel value of frame 6 is 0 as stored, unexplained | the `note`; the value is an ordinary typed number in frame 6, and a test pins that it is 0 |
| 5 | No route reaches the clip and no game code parses the layout | `verify_runtime` reads the route tables of both models that use entry 83 (83 and 165, by the groups of `func_15084D00`) and fails if one names pair 18; the `note` |
| 6 | The form is pinned to entry 83 pair 18; widths stay 0 to 15 everywhere else | only the `REVIEWED` row of entry 83 names the variant; the codec accepts a root Z width above 15 only under it, and then only 16; of the 2,682 descriptor and frame pairs of bank 02 only 83/18 decodes under it |

**Source form.** The ordinary typed clip with `header_variant: "five_bit_root_z_width"`,
`root_bit_widths: [7, 14, 16]` and `separate_frame_decode: "unknown"`. Every stored byte is a typed
value or a derived zero. The encoder writes byte 7 as the flags `0x80`, `0x40`, `0x20` plus the
width; under this variant the width must be exactly 16, the one width that was measured, so it
always supplies bit `0x10`. A field given twice in `clips.json` is refused.

**Checks in `reviewed()`.** Besides the exact rebuild: the ordinary layout must refuse the
descriptor; the header's duration and step must give the stored frame count; the travel total must
be nonzero; with the 16 bits cut out of every stored frame by bit arithmetic, the accepted clip
codec, a second parser, must read the same root X, root Y and rotations from the stored bytes (this
does not test the place of the field in frames 1 to 7); and frame 0 must equal frame 0 of pairs 2
and 6 as described above. A changed value in `clips.json` fails the hash of the rebuilt bytes.

**Reach.** The bank-0F route tables of models 83 and 165 have 58 routes each and select pairs 0 to
17 and 19 to 36. `func_1505E650` bounds the animation number by the route count. Not excluded:
run-time writes to the route tables, and a stale cached clip address in a reused actor slot
(`func_150837D4` leaves the address at `+0x58` unchanged when the new model has no routes). No
transfer touched the clip's bytes in the scene tour ([runtime reads](us_unreconstructed_runtime_reads.md)).

An existing checkout needs one recovery step, because the `residual/` child of object `00D3CBA0`
already exists without this clip: `./conker animation-clips recover --part 00D3CBA0`. The build
says so when it meets the old inputs. The inputs of the other two objects are unchanged.

## Representation and validation

`residual/clips.json` holds, per clip: `joint_count`, `root_base`, `duration`, `keyframe_step` (for
82/0 `header_variant` instead; 83/18 has both),
`root_bit_widths`, `optional_words` (`flag_40`/`flag_20`), `translation_joints`,
`separate_frame_decode` (`"unknown"` for 83/18), `rotation_channels` (`base`, `bit_width`, `scale_base`,
`scale_bit_width`) and `frames` (`joint_translations`, `root_offsets`, `rotation_offsets`,
`scale_offsets`). Stride, flag byte, mask words, descriptor alignment and packed alignment bits are
derived. There is no stored bitstream, tail, token list or patch table; the bank entries are
uncompressed, so no compressor is involved. `residual/manifest.json` records, per clip,
`stored_frames`, `runtime_frames`, `credited_frames`, the credited range and `uncredited_tail`.

Decoding fails closed on: nonzero reserved byte, mask bits beyond the joint count, descriptor or
stream bytes beyond the derived zero alignment, declared stride different from the channels, frame
count different from the segment, nonzero packed alignment bits, and any record that does not
re-encode to the same bytes. Encoding rejects unknown or missing fields (including a `layout`,
`raw` or `tail` field), out-of-width offsets, undeclared scale values and non-integer values.
`packed_spans` refuses any `clips.json` whose frame count differs from `credited_frames` or whose
bytes differ from the reviewed hash, without replacing the file.

Guards: the consumers `0x1502AF04` (284 bytes), `0x1502B110` (276), `0x150A81D0` (4,876),
`0x1502D824` (764), `0x1505E0C4` (1,420), `0x1503D484` (140), `0x1503D5F0` (112),
`0x1503D660` (276), `0x1505E650` (380) and the two bytes at `0x80099426`
(SHA-1 `a84ff83a4730bab984a037e75f131b74e9c5fcdd`, value 585) are hash-pinned; `verify_runtime`
re-derives the logical routes from the bank-0F route tables and fails if a reviewed entry loses
its route or becomes a shared route representative. All 20 endpoint mutations of those spans are
rejected. Since the second ruling of 2026-12-24 the model selector `0x15084D00` (112 bytes), its
pointer table at `0x80087240` (28 bytes), the seven groups at `0x8009D920` (52) and their sizes at
`0x8009D954` (7) are hash-pinned too: for a clip no route selects, `verify_runtime` reads the route
table of every model that takes its clips from that entry.

The research verification script recovers the records, writes the JSON, re-reads only the JSON,
re-encodes and compares
both credited spans with the ROM; it then rebuilds the three linked objects from index records,
ordinary clips and residual spans and checks that exactly the four ranges above stay outside the
typed spans (2,080 + 590 + 145 bytes). The audit additionally records, for the credited prefix,
290 first/last-frame field mutations that change bytes and reparse to the edited record (286
rotation, 4 scale) plus 30 translation and 4 descriptor mutations, 290 out-of-width rejections,
and single-bit flips of all 2,818 credited bytes of 124/36 and 1,024 sampled credited bytes of
146/21: every flip either changes the typed record or is rejected.

Accepted checkpoint (round 43): `tests/test_animation_residual_codec.py`,
`tests/test_animation_residual_inputs.py` and `tests/test_animation_clips_residual_build.py`
(24 tests) pass, the five tests of `tests/test_animation_clips_build.py` and the four of
`tests/test_animation_index_inputs.py` pass unchanged, and the Make-driven
`tests/test_asset_build.py` (53 tests, Docker) passes with the `residual/` children of
`00E86CF8` and `00EEC120` only. `./conker build --assets` regenerates both `residual/` children
and links the byte-identical US ROM. The native objdiff report gains exactly 43,817 matched Data
bytes with the Data denominator unchanged; `animations/partial/00D3CBA0`, `00E86CF8` and
`00EEC120` match fully and `assets/storage/bank02/unreconstructed` keeps 2,815 bytes in the
four ranges above.

That checkpoint is history. The rulings of 2026-12-23 and 2026-12-24 credited all four ranges
(590 + 145, then 1,344, then 736 bytes), and the bank02 remainder unit no longer exists.
