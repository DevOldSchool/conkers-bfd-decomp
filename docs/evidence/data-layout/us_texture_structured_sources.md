# US structured flat source images

Round-44 lane `flat-native2`. Module `scripts/texture_structured_sources.py`
(family `structured-source-image`, 39 rows: 31 property records, 21 under
RULING 1 and ten under RULING 5, plus eight image-review-only rows under
RULING 7; 49,141 stored / 105,216 decoded bytes, 39 PNGs, all zlib), run by `texture_catalog.load_extended` after the
proven-twin pass; tests `tests/test_texture_structured_sources.py`. US ROM
SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Runtime IDs are
compressed-size-table IDs. Scripts and files named without a repository path
(`calibrate.py`, `calibration.json`, `verify.py`, `review_table.md`,
`review/`) were working files of the lane and are not committed.

## Credit ruling (maintainer, 2026-12-20)

RULING 1: a flat texture that rebuilds byte-exact from a PNG plus manifest
under a reviewed format contract earns Data credit even when no game consumer
is located (precedent: `hud_additional_artwork`). All 21 rows are credited
under this ruling and were independently reviewed under it (adversarial
review: accept, with the two documentation fixes in "Source origin" and
"What admits a row" below). The image-only readings of 84-89, 811, 2865 and
739 (a separate ruling question), the 120-byte entries 2-6 and entry 184 are
not credited under it (the ruling of 2026-12-24 credits those six elsewhere). The ten rows of "RULING 5 rows" below are credited under
maintainer RULING 5 (2026-12-21); 84-89, 811 and 2865 are credited under
maintainer RULING 7 (2026-12-21) as a separate image-review-only table (see
"RULING 7 image-review-only rows" below); 739 was held here and is
   credited later by its [row pitch](us_texture_row_pitch.md).

## What kind of evidence this is

**No consumer is known for any record.** No GAME code immediate, CPU
descriptor or frame array, HUD selector, preload list or model-bank
SetTextureImage names these IDs (round-43 survey indexes under
`build/us/manual-attempts/round-43/flat/`; nothing in them names a record:
the only hits are GAME data words equal to the small integer 0 / 303 /
2688, which are not resource words, and raw `FD` matches for ID 0 inside data
runs of `FDxx0000:00000000` words). The claim rests on maintainer RULING 1
(2026-12-20): a flat texture that rebuilds byte-exact from a PNG and a
manifest under a reviewed format contract earns Data credit without a
consumer. The contract claims no runtime placement or appearance.

A record is admitted only when three things hold, and `load()` re-proves the
first two on every build (it raises, it never skips):

1. **A storage property fixes the format.** Each is a plain property of the
   bytes, not a score with a threshold. `calibrate.py` applies all five to
   every texture the tracked catalog classifies (7,352 extended contracts plus
   the 64x64 CI4 family) and records which formats they hold on
   (`calibration.json`):

   | Property | Holds on classified textures of its format | Holds on another format |
   | --- | --- | --- |
   | `ci8-palette-prefix`: pixel indices exactly 0..N-1 (2 <= N < 256); TLUT slots 0..N-1 are N distinct words; slots N..255 hold one filler that differs from slot N-1 | 2,504 of 3,185 single-level CI8 (+147 layered) | **none**; also none of 485,008 windows of 768/1,536/2,560/4,608 bytes (16-byte steps) cut from every classified non-CI8 payload |
   | `ia8-maximum-intensity`: every byte 0xF0..0xFF, alpha nibble varies | 20 IA8 (4 reviewed HUD labels, 16 consumer-backed) | 1: runtime 52, RGBA32 64x16 (a near-white texture) |
   | `ia4-maximum-intensity`: nibbles only 0xE and 0xF | 10 IA4 (model bindings 4525-4534) | 1: the same runtime 52 |
   | `rgba32-opaque-alpha`: every alpha byte 0xFF, colour bytes vary | 29 RGBA32 | none |
   | `rgba16-opaque-alpha`: every alpha bit set, high bytes not all odd, both byte planes vary | 123 RGBA16 | none |

   The two intensity properties are not exclusive (runtime 52), so their rows
   need more: each IA8 row has a pinned sibling among the reviewed
   `hud_additional_artwork` IA8 64x32 labels (2173, 2174, 2200, 2217; same
   property, same size) with only interface resources (`hud-selector`,
   `hud-additional-artwork`) between them in ID order; the IA4 row pins the ten
   consumer-backed IA4 textures with the same nibble domain. `load()` checks
   both against the classified contracts. Read as RGBA32, all six are
   near-white speckled plates (`review/intensity_as_rgba32.png`).

   The CI8 rule couples the TLUT to the pixels: the filler run starts exactly
   where the index domain ends. Bytes of any other format would have to use
   exactly the values 0..N-1 *and* end in a run of one 16-bit word that begins
   at the word index N. The TLUT position is the `func_1510CE60` mode-one rule
   (payload end - 0x200); `load()` authenticates that code through
   `texture_indexed_sources.verified_resolver`. In 3 of the 12 rows the filler
   equals slot 0 (0, 2657, 3080), in the others it is a word no used slot holds.

2. **The geometry is reviewed and the bytes do not contradict it.** Width and
   height come from looking at every candidate reading (`review_table.md`,
   sheets in `review/`). As a guard, `geometry_guard` requires the committed
   geometry in the TMEM row layout to give strictly the smallest mean vertical
   neighbour difference among all geometries of the same texel count (widths
   8-256 with whole TMEM words, height >= 4) in both row layouts. It has no
   margin, so it cannot admit anything; it only rejects. On classified
   single-level TMEM textures it agrees with 1,052 of 1,095 consumer-backed and
   178 of 183 reviewed contracts (`calibration.json`, CI8 sampled every 10th
   ID), so it is a consistency check, not an identification rule. All 31
   property rows pass, and so do the eight RULING 7 rows; 3185 and 1586 (same RGBA16 property) fail it and are not claimed here
   (1586 is credited on [its own basis](us_texture_row_pitch.md#1759-and-1586-supported-not-proven) since 2026-12-25).

3. **An image review** of the committed reading and its alternatives,
   recorded per row in `REVIEW` (module) and `review_table.md` (with the
   rejected readings). Every committed picture is coherent: five text labels,
   two banknotes, a brick wall, window bays that come in lit/unlit pairs, a
   stone ring, rivets. Every alternative geometry or row layout shows row
   tearing or doubling.

## What admits a row

The storage property plus the geometry guard is **not a classifier**. The
adversarial review built 17,504 forged records for other unclassified,
unclaimed IDs and `load()`'s checks admitted 119 of them for 73 IDs,
including readings the image review rejects (3185 at 8x256), non-power-of-two
heights (1691 32x43, 3568 8x264, 7699 16x23, 3018 64x63, 3000 64x44) and
most of the flat-tmem RGBA16/RGBA32 set and the flat-ref2 CI8 IDs. Admission
therefore rests on the per-row image review recorded in the module's `REVIEW`
table; the property and guard only stop a reviewed row that the bytes
contradict. A new row needs its own image review.

## Source origin

Source origin is a **convention only and cannot be proven from the bytes**.
`bottom-left` (the default of the model and native families) is used for 16
rows. `load()` does not prove it: the review's forged records that flip 833,
1622, 2410 and 3377 to `top-left` were admitted and rebuild byte-identically,
because an origin flip changes only the PNG presentation, not the stored
bytes. The five IA8 labels use `top-left` like their sibling labels and are
pinned there by the label contract; the interface rows read upright only in
that orientation (as does 84 of the ruling set, whose "A" is inverted under
`bottom-left`).

## Byte round trip

`verify.py` takes the contracts from `load()` against the tracked catalog,
writes the texture family's own bundles (`texture_build.describe_texture` +
`initialize_inputs`: `manifest.json` and one PNG), then rebuilds every stream
from the bundle alone (`texture_build.packed_texture`) and compares it with the
ROM: 21 of 21 equal, all through the family's fixed zlib-9 contract
(`rzip_pack.encode_rzip_chunk` gives the same bytes). A valid PNG edit (two
different neighbouring pixels swapped) is rejected for every bundle.
`dryrun_integration.py` applies the INTEGRATION.md wiring to scratch copies and
runs `texture_build.reviewed_textures` over the whole flat partition: accepted,
7,491 textures, the 21 rebuild through the build path, the patched
`tests/test_texture_catalog.py` passes.

## Runtime 305 (544 bytes, mip-chain family)

1,408 bytes that `texture_mip_chain` regenerates under exactly one layout,
`i8-32x32-5` (levels 1-4 from level 0 with the SDK filter; level 0 is a white
serif "H"; the `ia8-32x32-5` reading fails). Its stream is GNU gzip class
(zlib-9 differs). At integration `rzip_gzip.encode_payload(payload, 9)` in
the pinned toolchain container (GNU gzip 1.12) returned the 544 stored bytes
exactly, so 305 is listed in `texture_mip_chain.RESOURCES` as an
`i8-32x32-5` row with encoder `gzip` (family `mip-chain-storage`, see the
[mip chain record](us_texture_mip_chains.md)), credited under RULING 1. It is
not a `structured-source-image` record.

## Entries 2-6 and 184 (not claimed here)

**Approved 2026-12-24; this reverses the exclusion recorded here.** "Not texture
sizes" below was wrong: these are I8 pictures, 8x15 and 8x11, of accented capital
letters with a row layout of their own
([row pitch record](us_texture_row_pitch.md#rows-of-the-ruling-of-2026-12-24)).
The text of the earlier search follows.

Five 120-byte entries and one 88-byte entry with a 16-byte period, equal byte
pairs at offsets 6/7 and 12/13, signed-byte-like values (0x01, 0xFE, 0xFF);
2-6 differ only in bytes 0x09-0x1F, by 0x01/0xFE flips. Not texture sizes. No
consumer found: none of the round-43 indexes names them, and small integers
in GAME data are not evidence. One unexplored lead: `func_150311C4`
(`src/game/actors/actor_attachments.c`) loads flat resources named by u16 fields at +0x18
and +0x1A of runtime attachment objects into segment 6 (`DB060018`,
`DB06001C`); where those fields come from was not traced. 184 also needs GNU
gzip. One-byte entries 4018 (and 1035, 1036): unchanged since round 43; credited since
2026-12-25 ([record](us_texture_row_pitch.md#the-five-one-byte-resources-empty_texture_slot)).

## RULING 5 rows (maintainer, 2026-12-21)

Ten rows, 24,322 bytes, all zlib: the blueprint tiles 133, 134, 135, 136, 138,
140, 141, 142 (`rgba32-opaque-alpha`, 32×32) and 1587 (`rgba16-opaque-alpha`,
64×32) and 2367 (32×64). `texture_tmem_structure.DROPPED` lists all ten as
margin refusals: its statistic ranks the committed reading first but below its
13/10 margin ([tmem record](us_tmem_structure_textures.md), table of ratios).
Here they pass the storage property and the geometry guard unchanged. The
eight tiles complete one 4×3 chalk drawing on a blue board ("S = Rodent / 2",
a mouse figure, a table, dimension arrows) whose other four tiles 131, 132,
137 and 139 are landed tmem-structure records; the edges join across every
seam. For 1587 (hazard chevron strips) and 2367 (wood board beside a green
ribbed strip) every rendered alternative is torn or doubled; 2367 is the
weaker row. 3425 (vertical wood grain) is not credited: its double-width
reading is also a plausible picture.

**Refusal list.** `REVIEW_REJECTED` names every reading an image review
refused because an alternative picture is also plausible: 795, 797, 865,
3379, 3380, 3382, 4262, 4642, 4643 (flat-tmem), 3185 (flat-native2), 3381,
3425, 7220, 7221, 7222 (flat-rest). The property and guard admit each of them
from a single added row (adversarial review of the flat-rest lane), so
`validate_records()` and `load()` raise for any record with one of these IDs,
review line or not. A test replays the reviewer's forged rows.

## Honest limits

- No consumer, no runtime placement, no rendered appearance, no proof of the
  source origin.
- The storage properties are measured as format-exclusive on the classified
  set; that set is large (7,352 + 2,450) but it is the same data the
  properties were checked on. They were defined from the format layouts, not
  fitted: there is no tuned parameter to overfit.
- The geometry rests on image review. The guard only says the bytes do not
  contradict it; 2688 (a speckled grass field) is the weakest picture.
- The IA8 rows lean on reviewed artwork siblings that themselves have no game
  consumer (`hud_additional_artwork`, reviewed against reference sheets).
- The property and guard admit readings of 73 other unclassified IDs (see
  "What admits a row"); they are not a classifier.

## Integration (round 44, batch 3)

The module runs after the proven-twin pass of
`texture_catalog.load_extended` with the classified contracts; `flat.yaml`
rows and encoder keys were regenerated against the tracked tree by the lane's
row script (18 raw rows replaced by 30 rows: 21 textures and 9 raw
remainders; 21 zlib keys), plus one row and one `gzip` key for runtime 305.
Moved unchanged except the module docstring (review fix F2) and the test's
draft import fallback (removed).

Gates, run once on the combined batch-3 tree (flat-ref2 + flat-native2 +
runtime 305): `./conker test -p 'test_texture*'` 309 OK, `-p 'test_objdiff*'`
228 OK (1 skipped), `-p 'test_asset_build*'` 54 OK; `./conker build --assets`
byte-identical US ROM, and every built bundle under
`build/assets/texture-build/us/runtime/` equals the lane's reviewed bundle
(47 + 21); `./conker objdiff report` 0 compile errors, Data matched
64,540,370 -> 64,625,456 / 65,120,512 (+85,086 = 66,080 + 18,462 + 544),
total Data unchanged, every new unit fully matched; `./conker progress check`
valid; `git diff --check` clean.

## RULING 7 image-review-only rows (round 44)

Maintainer RULING 7 (2026-12-21): a consumer-less flat texture may be admitted
on image review alone, only where every alternative reading is visibly wrong.
These 8 rows (6,357 stored bytes, `IMAGE_REVIEW_TABLE`) have **no
consumer** and **no storage property that singles out the format**; the
opaque-alpha properties fail on their transparent pixels and IA16 has none.
Their credit rests on the image review alone. For each, every texel format of
the same decoded size at every TMEM-row width, swapped and unswapped, was
rendered and inspected (lane material `build/us/manual-attempts/round-44/flat-native2/ruled/renders/`),
and an independent reviewer accepted the row. `load()` admits only rows of
`IMAGE_REVIEW_TABLE` listed in `IMAGE_REVIEW_ADMITTED`, with the table's exact
contract, a pinned payload SHA-1, the no-margin geometry guard and an exact PNG
inverse; `IMAGE_REVIEW_SEAL` binds the table to its review text, and the tests
pin every row and replay forged rows.

| ID | phys | Reading | Stored | Committed picture | Alternatives (all judged visibly wrong) |
| --- | --- | --- | ---: | --- | --- |
| 84 | 0084 | RGBA16 16x18, top-left | 415 | blue N64 controller A button, letter upright with top-left origin | IA16 16x18 keeps a faint grey button in its intensity plane but its alpha is noise; 8/4-bit readings at 32/64x18 are stretched striped ovals; every other width and the unswapped rows are torn |
| 85 | 0085 | RGBA16 16x18, top-left | 444 | green N64 controller B button, letter upright with top-left origin | as 84 (IA16 intensity plane shows a grey B, alpha noise) |
| 86 | 0086 | RGBA16 16x18, top-left | 381 | yellow N64 C button, triangle pointing down | as 84 (IA16 intensity plane shows a white button with the triangle, alpha noise) |
| 87 | 0087 | RGBA16 16x18, top-left | 393 | yellow N64 C button, triangle pointing left | as 86 |
| 88 | 0088 | RGBA16 16x18, top-left | 377 | yellow N64 C button, triangle pointing right | as 86 |
| 89 | 0089 | RGBA16 16x18, top-left | 378 | yellow N64 C button, triangle pointing up | as 86 |
| 811 | 0811 | RGBA16 32x30, top-left | 1,157 | large green N64 B button with highlight | IA16 32x30 intensity plane shows a dark grey button with B, alpha mostly near zero; 8/4-bit readings are striped ovals; unswapped rows: ragged comb edge |
| 2865 | 2863 | RGBA32 32x44, top-left | 2,812 | red blood splash with drops beside a blue object at the left edge | IA16 64x44 and IA8/I8 128x44: grey splash silhouette under vertical stripes; RGBA16 64x44: striped colour noise; unswapped rows: drops and streaks combed |

Where an alternative keeps a recognisable silhouette (IA16 readings of the
16-bit buttons keep a grey button in the intensity plane; 8-bit readings keep
a stretched striped outline) it is listed above. The origin is top-left: the A and B letters and the
arrows read upright only there, and the splash 2865 matches its consumer-proven
neighbour 2864 rendered top-left (reviewer's verdict; the lane had proposed
bottom-left for 2865, and an origin flip rebuilds byte-identically).

**Held: 739** (IA16 32x32 cloud puff, 1,536 bytes). The independent reviewer
found its RGBA32 16x32 reading also a readable soft puff, so an alternative is
not visibly wrong; it has no table row, encoder key or `flat.yaml` texture row,
and `test_739_is_not_loaded_here` keeps it out of this module. The measured
[row pitch](us_texture_row_pitch.md) settled it on 2026-12-23.

**Refusals and limits.** `validate_image_review()` and
`image_review_contract()` raise for any `REVIEW_REJECTED` ID, as the property
path does. `load()` re-checks digest, size, geometry guard and PNG inverse, but
a same-size format change that is re-sealed together with its review text
would pass `load()` alone; `test_table_is_exactly_the_reviewed_readings` pins
every row's format, dimensions and origin against that.
