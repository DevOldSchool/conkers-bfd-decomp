# US flat RGBA textures read from their own TMEM structure (no recovered consumer)

Round-44 lane `flat-tmem`. Module `scripts/texture_tmem_structure.py` (family
`tmem-structure-source-image`), run last by `texture_catalog.load_extended`;
tests `tests/test_texture_tmem_structure.py`; per-record image review
[us_tmem_structure_textures_review.md](us_tmem_structure_textures_review.md).
Scripts and files named without a repository path (`verify.py`,
`calibrate.py`, `consumer_search.py`, `extension_consumer_search.py` and their
JSON outputs, `review_sheets.py`, `zoom.py`, `compose_pairs.py`, `review/`)
were working files of the lane and are not committed. US ROM SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Resource IDs are
runtime size-table IDs (`0x80091D20`); the physical stream ordinal is the ID
below 1767 and ID − 2 above 1768.

Seventy-four flat RZIP entries are rebuilt from PNG sources: 70 from the
round-43 parked family and 4 from a second pass (the extension group) under
the same rule and image review:

| Class | Records | Stored bytes | Decoded bytes | Encoder |
| --- | ---: | ---: | ---: | --- |
| zlib-certain, parked family | 61 | 123,336 | 205,312 | zlib level 9 (reproduced on the host) |
| zlib-certain, extension (round-44 second pass: 735, 4390, 7702, 7703) | 4 | 7,352 | 14,336 | zlib level 9 (reproduced on the host) |
| gzip-class (parked family) | 9 | 18,586 | 32,768 | GNU gzip 1.12 `-9`; all nine reproduced by the pinned encoder in the toolchain container |
| **Total** | **74** | **149,274** | **252,416** | |

The extension is one marked group (`texture_tmem_structure.EXTENSION`).

The nine gzip-class records are runtime IDs 781, 782, 2021, 2080, 2093, 3572,
4712, 4713 and 7209. All nine were confirmed before integration: in the
toolchain container (GNU gzip 1.12) `rzip_gzip.encode_payload(payload, 9)`
returned each stored stream exactly (see Integration and acceptance).

**No consumer was recovered** for any of the seventy-four. This is a storage contract
in the scope of `hud_additional_artwork.ARTWORK`: format, width, height and TMEM
row layout of the complete payload. It claims no consumer, no runtime placement,
no rendered appearance and no name. The contract's scope string says
`no-recovered-consumer` and `source-origin-is-unproven-presentation`. It must
keep saying both.

## Credit ruling

Maintainer RULING 1 (2026-12-20): a flat texture that rebuilds byte-exact from
a PNG plus manifest under a reviewed format contract earns credit even when no
game consumer is located (precedent: `hud_additional_artwork`). All round-43 flat
lanes are treated alike. The seventy-four records are credited under this ruling.
The ruling does not apply automatically. Round 43 parked this family because
its reading was not yet defensible (in-sample margins, a per-record relaxation,
unconfirmed gzip streams, an origin chosen by analogy, and the check living
outside the build path). This record fixes each of those defects, below.

## What kind of evidence this is

| Statement | Status |
| --- | --- |
| Each entry is one whole flat RZIP entry (4-byte length + raw DEFLATE) whose decoded payload is the record's `width × height` texels exactly | Verified (`verify.py`) |
| Fresh compression of the PNG-decoded payload equals the stored bytes | Verified for the 65 zlib entries on the host and for the nine gzip-class entries with the pinned GNU gzip 1.12 in the toolchain container; `./conker build --assets` re-verifies all 74 |
| Format RGBA16/RGBA32, width, height and the TMEM odd-row swap | Measured: the payload's own structure singles out this reading by a margin set on consumer-proven payloads (an in-sample threshold; see below for what was tested out of sample). Repeated by `load()` on every build, which also checks that the emitted contract equals the measured reading |
| The decoded picture is coherent and every alternative reading is visibly wrong | Image review of every record ([review table](us_tmem_structure_textures_review.md)) |
| The game loads or draws these IDs | **Not shown.** No reference found (negative search below) |
| `source_origin` (`top-left` for 12, `bottom-left` for 62) | **Unproven presentation.** Chosen to match the families of neighbouring IDs; it only decides which way up the PNG is written and changes no stored byte |
| Names, groups, animation order | Not claimed. The review text in `REVIEW` is descriptive |

## Storage

The flat loader `func_1510D0EC` (`asm/nonmatchings/game_139FC0/func_1510D0EC.s`)
bounds the ID with `slti 0x1E52`, indexes the halfword size table `D_80091D20` by
`id << 1` and returns the decompressed entry. It takes only the ID. The
consumer that asks for the payload decides what it means. For these seventy-four,
that is exactly what is missing. The reading below comes from the payload.

## The measurement (checked in the build path)

A flat texture is stored in LoadBlock order: odd rows exchange the two 32-bit
halves of every 64-bit TMEM word (16-byte groups for 32-bit texels; the same
rule as `texture_native.convert_row_layout`). For every palette-less reading
(RGBA32, RGBA16, IA16, I8, IA8, I4, IA4 per `gbi.h`; every row length of whole
TMEM words with width ≥ 8 and height ≥ 4; with and without the swap),
`texture_tmem_structure.readings` measures the mean absolute difference between
vertically and horizontally adjacent decoded channel values. The arithmetic is
exact rational (`fractions.Fraction`), so the result does not depend on the
platform. `identify` returns the smoothest reading and two margins:

- `alt_margin`: roughness of the best reading of another format or width ÷ best;
- `layout_margin`: roughness of the same format and width under the other row
  layout ÷ best.

`load()` admits a record only if, recomputed on the payload with the pinned
SHA-1:

1. the smoothest reading is the record's format, width and height, with the swap;
2. the format is RGBA16 or RGBA32;
3. the shape is one that at least two consumer-backed resources of the tracked
   catalog use (`SHAPES`, 14 shapes, re-derived by a ROM test);
4. `alt_margin ≥ 13/10` and `layout_margin ≥ 13/10` (`MARGIN`, one constant,
   no per-record exception; an in-sample threshold, see below);
5. no other catalog has classified the ID (if one has, `load()` raises, and the
   record must be reviewed and removed; it is never silently skipped);
6. the contract `load()` emits (format, width, height, row layout) equals the
   measured reading, so a contract built differently from the record cannot slip
   an unswapped layout through;
7. the ID is not in `DROPPED` (the 25 refused entries, with reasons);
8. the PNG codec reproduces the payload (`texture_cpu_descriptors.reversible`).

Any failure raises. A forged record (any other RGBA16/RGBA32 shape of the same
bytes, even with that shape added to `SHAPES`) raises: the ROM test tries every
such shape for every record.

### How the margin was fixed (in-sample threshold, split check)

`calibrate.py` uses the tracked catalog as ground truth: 6,802 labelled
payloads, that is 6,098 contracts of consumer-backed families plus the 704
square CI4 textures (the 678 contracts of the consumer-less RULING 1 families,
including `hud-additional-artwork`, are left out). That gives 6,752 distinct
payloads. The population for the margin is the
852 distinct payloads whose smoothest reading is RGBA16 or RGBA32, which are the
only ones the rule can admit. A reading is *wrong* if its format, width, height
or row layout differs from the payload's single-image contract. Layered and
indexed payloads are always wrong. There are 168 wrong readings: mip chains
read as one tall image, CI8 index planes read as narrow RGBA16, and so on. The
statistic is `min(alt_margin, layout_margin)`. The shape gate is **not**
applied in calibration, so the margin is a safeguard on its own.

Payloads were split by the parity of the first byte of their SHA-1. On each half
the margin is the smallest multiple of 1/20 above every wrong reading of that
half. It was then applied to the other half:

| Fixed on | Wrong readings there (worst) | Margin | Held-out half | Admitted | Wrong (no shape gate) | Wrong (with gate) |
| --- | --- | ---: | --- | ---: | ---: | ---: |
| half 0 (440) | 88 (3375: model-storage mip chain read as RGBA32 16×21, 1.282) | 13/10 | half 1 (412) | 293 | 0 | 0 |
| half 1 (412) | 80 (1117: model-storage-extended chain read as RGBA16 32×43, 1.214) | 5/4 | half 0 (440) | 329 | **1** (3375) | 0 |

**What this does and does not show.** The round-44 review repeated the split by
ID parity, by ID median and with 20 seeded shuffles. Every split gives 13/10 to
whichever half holds resource 3375 and 5/4 to the other. Taking the larger
margin therefore always reproduces the smallest step above the worst wrong
reading of the *whole* calibration set:

- **13/10 is an in-sample threshold.** At 13/10 the population admits 606
  payloads with no wrong reading (605 within the shape gate). That figure is
  in-sample and is not an error-rate estimate.
- **The out-of-sample evidence is the 5/4 half.** A margin fixed without 3375
  lets about one wrong reading in 270–330 held-out payloads through without the
  shape gate, and none with it.
- **Headroom.** 13/10 lies 1.4% above the worst calibration error (3375,
  1.2819). Within the shape gate the whole population holds only three wrong
  readings, the worst at 1.058 (4499, I4 64×16 read as RGBA16 16×16).
- **What the calibration cannot see.** It contains no stochastic or
  homogeneous texture and no width-doubling ambiguity between two gated shapes.
  These are exactly the errors this family is exposed to: a 32×32 image read at
  64×16 looks like two squashed copies, and for sand or fur that can still look
  like a plausible picture. **The image review alone guards against them.**
  That is why six records the measurement admits were dropped.
- **Not pre-registered.** The statistic (equal channel weights including alpha,
  L1 neighbour difference, 8-byte row steps, width ≥ 8, height ≥ 4,
  `min(alt, layout)`, step 1/20, "≥ 2 consumers" for `SHAPES`) is inherited
  unchanged from the round-43 module, which was written with this family in
  view. The review found no sign that the claimed records steered the
  threshold. 13/10 cuts through the blueprint group, keeping 131 and 139
  (1.311, 1.314) and dropping 134, 135 and 142 (1.285–1.291).

Known confusions this rule does not need to handle, recorded so that a reviewer
can check them:

- All twelve consumer-proven IA16 payloads read as IA16 (or, for 7212, as IA16 of
  another width), never as RGBA16. The reverse confusion (RGBA16 read as IA16,
  e.g. 1659 and 4238 at 1.57) cannot admit anything, since IA16 is not admitted.
- The smallest per-record ratio of a same-row-bytes alternative is IA16 for
  RGBA16 records (1.74, 812) and I8 for RGBA32 records (1.75, 7209).
- Indexed readings with an embedded TLUT need decoded sizes of 768, 1056, 1536,
  2560 or 4608 bytes for consumer-proven siblings. The records are 1024, 2048,
  4096 and 5632 bytes. An index plane with an external palette is not excluded
  by the measurement. The image review excludes it: every record decodes to a
  coherent colour picture with a clean alpha silhouette.

Round 43 also admitted three records (133, 140, 3381) at a relaxed 1.10 margin
because their neighbours passed. That relaxation is gone. All three fail 13/10
and are dropped.

## Image review

Every record was decoded and inspected (`review_sheets.py` → `review/sheet_NN.png`
with eight cells per record: measured reading composited, colour only, alpha
plane, unswapped, best alternative, other RGBA format, IA16 and I8 over the same
row bytes; `zoom.py` for close-ups; `compose_pairs.py` → `review/pairs.png` for
seams). The [review table](us_tmem_structure_textures_review.md) gives, per record, what the picture shows, what the
alternatives look like and any already classified same-shape neighbours.

- Kept pictures include blueprint drawings, a cobblestone wall, an orb, ten
  smoke-puff frames, a B button, droplets, a splat, a riveted frame, bark, the
  HAY / UG / WAR / WINDY chapter headings, a scene thumbnail, a leaf, eleven
  cartoon-figure sprite frames, sockets and plates, player labels, a meander
  border, a glow panel, a flag, a medallion, straws, three small-figure frames,
  a chrome blob and four stone-ring quadrants.
- Seams confirm geometry where tiles belong together: 3227|3228 form one
  red-cross plate, 3229|3230 one pictogram plate, 4226|4227 one stone cross
  medallion, and 2020–2022, 2080–2081, 2089–2091 and 2092–2094 spell HAY, UG,
  WAR and WINDY with continuous strokes across the seams. 3572 is 3571 plus four
  markers that are exact squares only in the measured geometry.
- Consumer-proven neighbours with the same contract: 1028 next to the RGBA32
  16×64 droplets 1025/1027; 3201 next to the RGBA32 32×32 socket 3202 (3203 its
  proven twin); the heading tiles between RGBA32 32×32 HUD artwork and selector
  tiles; 3000 between the RGBA16 64×44 thumbnail grids 2998/2999/3001–3003.
- **Records near the margin stand on the image review.** Twelve records of
  the parked family (plus the extension record 735, at 1.374) have `min(alt, layout)` within 10% of 13/10 (below 1.43; 31,854
  stored bytes): 3572 (layout 1.304, gzip-class), 139 (1.311), 131 (1.314),
  4273 (1.319), 137 (layout 1.336), 3000 (1.352), 812 (1.368), 132 (1.372),
  3349 (1.377), 3230 (1.380), 3600 (1.386) and 3571 (layout 1.410). Four of
  them are within 1.5%. The measurement alone would not carry them. They are
  kept because their pictures single out the reading: line work, lettering,
  alpha silhouettes or seams that tear in every alternative. Both the lane
  and the independent review checked this. 3571/3572 are the weakest (abstract glow;
  3572's markers prove the width but not the layout). They are marked in
  the [review table](us_tmem_structure_textures_review.md).
- **Dropped by review although the measurement admits them** (6 records,
  15,003 bytes): 865 (grass strip), 3379, 3380, 3382 (floor tiles), 4642 (fur)
  and 4643 (sand). In each, the best alternative reading is also a plausible
  picture of a homogeneous texture.

## Negative consumer search

Round 43 (lane working file `round-43/flat-native/parked/tmem-structure/consumer_search.py`,
not committed; run on all 105 lane IDs, a superset of these 70) found nothing in: GAME code
`lui 0` + `addiu/ori` resource immediates, GAME data words (hits are incidental
small integers in unrelated tables), the CPU descriptor table `0x80090B60` and its
frame arrays, the HUD selector table, the heading tables `D_80090060`,
`D_80090074`, `D_800900BC`, `D_800900D8`, `D_800900FC` (+0..2), the bank-1D
thumbnail list (3000 is the one 5,632-byte entry of 2998–3042 that it omits),
model-bank SetTextureImage scans, payload twins against the catalog, and
`func_150918EC` next to 3349.

Round 44 searched once more (one bounded negative pass), along the lead round
43 left open (`consumer_search.py`, `consumer_search.json`): halfword and byte-packed ID lists
outside the model banks. It scanned the GAME data segment and 1,257 decoded
entries of every asset bank except the model banks (0x01, 0x03, 0x04, 0x09) and
the audio sample banks (0x16, 0x17): 7,071,029 halfword positions. The same
scan ran with a control ID set (every ID + 5):

| Signature | Records | Control |
| --- | ---: | ---: |
| any halfword equal to an ID (aligned or not) | 14,552 | 12,969 |
| 32-bit word equal to an ID | 437 | 643 |
| ≥ 2 distinct IDs within 16 bytes (loose) | 729 | 520 |
| halfword base + ≥ 3 offset bytes within one ID group (loose) | 956 | 488 |
| **strict list**: ≥ 3 consecutive halfwords/words that are IDs, an ID followed by its successor, or a group's first ID followed by its size | **12** | **37** |

The loose excess is in GAME data. It comes from the small values 0x0305–0x030E
(IDs 773–782), which are frequent in dense small-integer data, and it shows no
order. The twelve strict hits are fill patterns (`0x0404 0x0404 0x0404` = 1028
three times) or a small value followed by 1 or 2 (`0x0083 0x0001`). The strict
count is below the control. **Result: no consumer found.** The search does not
cover IDs computed at run time from other state, or lists in the model and audio
banks beyond round 43's display-list scans.

## Not reconstructed

**Scope.** The claim covers the round-43 parked tmem-structure family (95
entries) plus the reviewed extension below, not every flat entry the rule admits.

25 of the 95 parked entries (58,304 bytes) are not claimed by this module: 19
fail the 13/10 margin, among them the three former run records 133, 140 and
3381, and 6 were dropped by the image review. `texture_tmem_structure.DROPPED`
lists all 25 with reasons. `load()` refuses them even if a record with a review
line is re-added.

**Margin refusals credited elsewhere (RULING 5, maintainer, 2026-12-21).** A
margin refusal refuses this module's measurement, not the reading. Ten of the
margin refusals (24,322 bytes) are credited by `texture_structured_sources`
([record](us_texture_structured_sources.md)): the blueprint tiles 133, 134,
135, 136, 138, 140, 141, 142 and the RGBA16 images 1587 and 2367. The
statistic above measures each of them with the committed reading ranked first,
but below 13/10 on at least one ratio:

| ID | Reading | Alternative ratio | Layout ratio |
| ---: | --- | ---: | ---: |
| 133 | RGBA32 32×32 | 1.156 | 1.404 |
| 134 | RGBA32 32×32 | 1.285 | 1.467 |
| 135 | RGBA32 32×32 | 1.289 | 1.379 |
| 136 | RGBA32 32×32 | 1.261 | 1.253 |
| 138 | RGBA32 32×32 | 1.270 | 1.441 |
| 140 | RGBA32 32×32 | 1.243 | 1.203 |
| 141 | RGBA32 32×32 | 1.272 | 1.279 |
| 142 | RGBA32 32×32 | 1.291 | 1.617 |
| 1587 | RGBA16 64×32 | 1.447 | 1.257 |
| 2367 | RGBA16 32×64 | 1.286 | 2.019 |

They are admitted by the structured-source rule (every RGBA32 alpha byte 0xFF,
or every RGBA16 alpha bit set; the committed TMEM geometry is the strict
minimum of the geometry guard) plus, for the eight tiles, seam continuity with
the four landed blueprint tiles 131, 132, 137 and 139 (one 4×3 chalk drawing,
"S = Rodent / 2"), and for 1587 and 2367 an image review in which every
alternative is torn or doubled; 2367 is the weaker of the two. The other
margin refusals stay unreconstructed: 3381 and 7220-7222 because an
alternative picture is also plausible, 3425 likewise (its double-width
reading), and 304, 2832, 3300 and 7259 have no format property (the ruling of
2026-12-24 credits 304 on its picture, [record](us_texture_row_pitch.md#rows-of-the-ruling-of-2026-12-24);
this module still refuses it). The
image-review refusals of this module, and
3381, 3425 and 7220-7222, are listed in
`texture_structured_sources.REVIEW_REJECTED`, so neither module admits them.

**Extension, round-44 second pass.** Seven further entries (16,064 bytes)
outside the parked family pass the same measurement. All seven are zlib,
unreconstructed at `7d5503e1` (no catalog module classifies them), and outside
the claimed and conditional spans of round-44 lanes flat-native2 and flat-ref2
(`verify.py` checks this). Round 43 placed them in other sub-lanes
(flat-ci8-2560, and flat-ci-small for 4390) and set them aside as
"palette-less, format unproven". They were reviewed under exactly the same rule
and image review as the seventy, with no relaxation (`review/leads_00.png`,
`review/zoom_extension.png`, `review/zoom_795.png`, `zoom_797.png`,
`zoom_4262.png`):

| ID | Stored | Measured | alt / layout | Picture | Decision |
| ---: | ---: | --- | --- | --- | --- |
| 735 | 987 | RGBA16 32×32 | 1.374 / 1.780 | blue round button with an embossed A (companion of the claimed 812 B button) | **added**. The alternative shows the button twice and the unswapped reading tears the A. Near the margin, so it stands on the image review |
| 4390 | 2,403 | RGBA16 32×64 | 1.670 / 1.784 | left half of a blue/red/white target with a gold rim | **added**. The 64×32 alternative shows the half target twice, right copy torn |
| 7702 | 1,759 | RGBA32 32×32 | 1.588 / 1.687 | red blob, pink ribbed centre, blob alpha | **added**. The alternative is doubled and torn |
| 7703 | 2,203 | RGBA32 32×32 | 1.542 / 1.601 | red blob with pink stripes | **added**. The alternative is doubled and torn |
| 795 | 3,062 | RGBA16 64×32 | 1.385 / 1.422 | opaque wall strip, lamp glow over three dark arches | **left out**. The 128×16 alternative is a plausible longer strip of arches (as with the dropped 3379) |
| 797 | 2,742 | RGBA16 64×32 | 1.322 / 1.340 | the same strip without the glow | **left out**, as 795 |
| 4262 | 2,908 | RGBA16 64×32 | 1.503 / 1.386 | opaque orange pebble strip with a green top | **left out**. Homogeneous texture; the 128×16 alternative is also plausible (as with 4643) |

The three refused IDs are in `DROPPED`. The round-43 consumer search, re-run for
the four added IDs (`extension_consumer_search.py` →
`extension_consumer_search.json`), finds no code immediate, GAME data word,
CPU descriptor, HUD selector, heading-table or bank-1D hit. The round-44
packed-list search (`consumer_search.json`, re-run with all 74 IDs) still finds
12 strict hits against 37 for the control, all of them fill patterns. With 735,
13 claimed records (32,841 bytes) are within 10% of the margin.

## Integration and acceptance (round 44, batch 4)

**gzip-class confirmations.** Before wiring, each of the nine gzip-class
records was re-encoded in the toolchain container (`conker-toolchain`, GNU
gzip 1.12) with `rzip_gzip.encode_payload(payload, 9)`. Every fresh stream
equals the stored ROM bytes, so all nine are credited and none was dropped:

| Runtime | Physical | ROM span | Stored | Result |
| ---: | ---: | --- | ---: | --- |
| 781 | 0781 | 0x2E7ABF..0x2E7EBD | 1,022 | equal |
| 782 | 0782 | 0x2E7EBD..0x2E82CF | 1,042 | equal |
| 2021 | 2019 | 0x4850D8..0x485A6B | 2,451 | equal |
| 2080 | 2078 | 0x4A2BF3..0x4A34D2 | 2,271 | equal |
| 2093 | 2091 | 0x4AA7BE..0x4AB2DC | 2,846 | equal |
| 3572 | 3570 | 0x6ADE04..0x6AEBBF | 3,515 | equal |
| 4712 | 4710 | 0x81A11E..0x81A756 | 1,592 | equal |
| 4713 | 4711 | 0x81A756..0x81AD53 | 1,533 | equal |
| 7209 | 7207 | 0xA34605..0xA34F0F | 2,314 | equal |

**Wiring.** The module was moved unchanged except one docstring figure
(review nit: "270-330", previously "300-330"); the test was moved with its
`CONSUMER_LESS` tuple extended by the three round-44 consumer-less families
that landed before it (`cpu-glyph-twin`, `menu-heading-artwork`,
`structured-source-image`): without that, the four C-button glyph twins
(RGBA16 32x30, no located consumer) made the shape re-derivation count a
fifteenth shape. `SHAPES` is unchanged. The pass is the last one in
`texture_catalog.load_extended`, after the structured sources, and receives
every classified ID. `flat.yaml` rows and encoder keys were regenerated by the
lane's row script against the tracked tree after batch 3 (which had split the
shared raw rows at 0x60C83A, 0x63B6DE and 0x6ACF62): 34 raw rows replaced,
74 texture rows (65 `zlib`, 9 `gzip` keys); rows 7,666 -> 7,714, textures
7,539 -> 7,613, raw 127 -> 101.

**Cost.** One `load_extended` call measured 18.6 s without the pass and
24.0 s with it on the host (cold), so about 5.3 s per process; a repeated call
in the same process costs nothing extra (measurements are cached by payload
digest). The sibling late modules keep no cross-process cache either.

**Focused gates on this commit.** `tests.test_texture_catalog` and
`tests.test_texture_tmem_structure` 13 OK (host, 47 s);
`texture_build.reviewed_textures` selects 7,613 textures.

**Batch gates.** Run once on the batch-4 tree (this module plus the seven I8
mip chains of the next commit): `./conker test -p 'test_texture*'` 319 OK, `-p 'test_objdiff*'` 228 OK
(1 skipped), `-p 'test_asset_build*'` 54 OK; `./conker build --assets`
byte-identical US ROM (395 s); `./conker objdiff report` 0 compile errors,
Data matched 64,625,456 -> 64,778,545 / 65,120,512 (+153,089 = 149,274 +
3,815), total Data unchanged, all 81 new `flat/textures` units fully matched,
`assets/storage/flat/unreconstructed` 338,362 -> 185,273 bytes;
`./conker progress check` valid; `git diff --check` clean. Every built bundle
under `build/assets/texture-build/us/runtime/` for the 74 records equals the
lane's reviewed bundle (74 of 74).
