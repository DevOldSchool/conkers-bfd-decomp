# US CI8 source images without a recovered consumer

Evidence record for `scripts/texture_ci8_sources.py` (round 43, lane
`flat-ci8-2560`). US ROM SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
Lane-local scripts and outputs named below (`verify.py`, `calibrate.py`,
`dryrun.py`, `research/`, `review/`) live under the ignored
`build/us/manual-attempts/round-43/flat-ci8-2560/` directory and are not
committed.

271 flat RZIP entries are complete single-level CI8 images: one index byte per
pixel followed by a 256-entry RGBA5551 TLUT in the last `0x200` bytes. 265 hold
2,048 pixels (2,560 decoded bytes), four hold 1,024 (1,536 bytes) and two hold
256 (768 bytes). Together they occupy **459,635 stored bytes**. 261 of them
(439,218 bytes) are compressed with zlib level 9 and were rebuilt and compared
on the host. Ten (20,417 bytes) need GNU gzip 1.12 `-9`, which the host lacks;
round 43 left them unclaimed. Round 44 batch 6 wires them after the pinned
GNU gzip 1.12 of the toolchain container reproduced each stream, and adds two
more 32x64 rows, 1880 and 1881 (3,414 bytes, zlib): the table now has 273
rows, all 273 claimed (463,049 stored bytes). See
[Round 44 batch 6](#round-44-batch-6-flat-rest) below.

No game code or asset data that the reviewed catalogs read names these
resources. The contract is therefore a **storage contract**: it states the
format and source geometry of the complete payload and claims no consumer,
runtime placement or rendered appearance. This is the same scope as
`hud_additional_artwork.ARTWORK`.

## Credit ruling (maintainer, 2026-12-20)

A flat texture that rebuilds byte-exact from a PNG plus manifest under a
reviewed format contract earns credit even when no game consumer is located
(precedent: `hud_additional_artwork`). All round-43 flat lanes are treated
alike. Under this ruling all 261 zlib rows of the table (439,218 bytes),
including the twenty rows that rest on a bound review entry, are integrated and
credited. The adversarial review found no technical defect in any of them; it
had held 253 rows only for this ruling. The ten GNU gzip rows stayed
unclaimed in round 43 for the encoder alone; round 44 batch 6 credits them and
1880/1881 under the same ruling.
The contract scope remains "no-recovered-consumer": these entries are not
proven model or HUD textures.

## How a row is admitted

**Admission is by the reviewed table `IMAGES`, not by a rule.** Each of the 271
rows was decoded under its committed format, geometry and row layout and
inspected as an image (lane contact sheets `research/sheet_*.png`; the
adversarial review rendered all 261 claimed rows again from the input PNGs,
`review/all_*.png`). Every one is coherent artwork: signs, faces, wall and
floor tiles, machinery.

The module's rules are **guards**. Each table row must keep passing them at
load time, so a changed ROM, a changed table row or a wrong geometry is
rejected. They are not classifiers: each rule alone also accepts data of other
formats, as measured below. No payload is admitted because it passes them.

Twenty rows miss one guard's margin or have nothing for it to measure. Each has
an explicit review entry that is bound to what was reviewed (a geometry, a
colour count) and fails for anything else.

## Native evidence

`func_1510CE60` (`asm/nonmatchings/game_139FC0/func_1510CE60.s`, 652 bytes,
SHA-1 `9a12376e197e0ae05d6d351d5d538865aa7dcc68`) resolves resource words in
display lists. For a flat resource it calls the loader `func_1510D0EC` at
`0x1510CF4C`, which returns the decoded size at `0x424($sp)`. With mode bit 0
set (`0x1510CFBC: andi t9, t1, 1`; `0x1510CFCC: beqz t9`) it stores
payload + size - `0x200` (`0x1510CFD4..0x1510CFE4`). Mode bit 1 selects
size - `0x20` for 16-entry TLUTs. This is the resolver's only rule for a
256-entry palette, and all 2,626 reviewed single-level CI8 textures of these
three sizes keep their TLUT in the last `0x200` bytes. The module authenticates
the function hash and the six rule instructions before admitting anything.

`func_15000AD0` preloads seven ranges of 360 consecutive resources through
`func_1510D0EC` (`scripts/texture_assets.py`, `PRELOAD_CODE_SIGNATURES`,
`0x15000BF4..0x15000C38`, pointer table `0x800891BC`). Twenty admitted
resources lie in those ranges: 16 in group 2 (7371..7730) and four in group 5
(6833..7192). All 20 are in the 72 resources that the preload reads past the
tiled views, so the tiled renderer's 64x32 contract does not apply to them. The
preload shows that the loader reads them; it declares no format and no
renderer, and it is recorded only as `preload_group`.

### Consumer search (negative)

The flat survey (`build/us/manual-attempts/round-43/flat/SURVEY.md`) found no
SetTextureImage or TLUT command in model banks 01/03/04/09, no character
descriptor, CPU descriptor, HUD selector, tiled-view base or code immediate
for these IDs. This lane added a scan of every decoded entry of every
non-audio bank (00..15, 18..1D), GAME code and data and the main segment, at
every byte alignment, for image words `FD?????? 00{00,40,80,C0}<id>` and
palette words `0040<id>` (`research/bankscan.py`, `research/refscan.py`).
For the 271 admitted IDs it finds 15 image-word candidates (banks 02, 04 and
10); none is eight-byte aligned and one is four-byte aligned (`FD460000` in an
animation entry, not an image command). The densest cluster (bank 0x10 entry
60) is a table of s16 coordinate quadruples. Of 144 palette-word candidates 29
are word-aligned and none follows an `FD` word: they are `nor v0, v0, zero`
instructions (`0x00401027`, ID 4135), vertex records in banks 01 and 04 (IDs
789 and 1004) and animation-bank data (IDs 416 and 7149). IDs computed at
run time and lists built on the stack remain unexamined.

## Guards and what they do not prove

All measurements are reproduced by `calibrate.py` (`calibration.json`) against
every already reviewed texture, treated as if it had no consumer.

### TLUT filler

Authored palettes fill every slot that no pixel uses with one word (`0x0000`,
`0x0842`, `0x210B`, ...). `tlut_coupling` requires at least two used colours
and two or more unused slots that all hold one word. 267 table rows pass.

| Tested data | Count | Pass |
| --- | ---: | ---: |
| Reviewed single-level CI8 textures of the three sizes (2,103 / 438 / 85) | 2,626 | 2,622 |
| Reviewed whole textures of other formats with one of the three sizes (85 CI4 mip chains, 31 IA8 images, 3 two-plane RGBA16) | 119 | 0 |
| Windows of the three sizes at the start, middle and end of every reviewed texture of another format | 18,149 | **466** |
| The same, every 64 bytes | 134,321 | **4,010** |

The four CI8 siblings that fail are resource 4725 (255 used colours, one of
them transparent) and the one-colour images 1525, 2784 and 4747.

The rule is **not a classifier**. An earlier version of this record said that
unused slots sharing one word "cannot be explained by another format", on the
strength of the 0-of-119 row. That row has only three 2,560-byte members and
understated the false accepts. Any data whose last `0x200` bytes are nearly
constant passes trivially: 466 of the review's windows do (85 of 450 RGBA16
windows at 2,560 bytes, for example).

### Palette order

If the bytes are indices into the trailing TLUT, neighbouring pixels select
similar colours. `palette_order` sums the RGBA5551 difference over every
horizontally or vertically adjacent pair of pixels with different indices, for
the stored palette, and computes the exact mean and variance of that sum over
all assignments of the used palette words to the used indices. The moments are
closed forms (no sampling); the unit tests check them against a full
enumeration for two to six colours. The guard requires the stored sum to be at
least **2 standard deviations** below the mean.

| Tested data | Count | Reach 2 s.d. |
| --- | ---: | ---: |
| Table rows that pass the filler rule | 267 | 266 (2.36 to 34.58, median 9.0) |
| Table rows with a full palette | 4 | 4 (10.71, 14.68, 14.94, 19.37) |
| Reviewed CI8 siblings that pass the filler rule, at their reviewed geometry | 2,622 | 2,574 |
| Filler-passing windows of other formats, start/middle/end, at any candidate geometry | 466 | 1 |
| Filler-passing windows of other formats, every 64 bytes, at any candidate geometry | 4,010 | 3 |

The margin of 2 was fixed after these measurements. It is a guard threshold,
not a significance level: the weakest table row without a review entry
scores 2.36 and the strongest other-format window 3.20, so the rule is useful
only together with the other two.

This rule is not a classifier either. 48 consumer-proven CI8 siblings fail it
(seven have a negative value; palettes need not be ordered by colour), so
failing it is not evidence against CI8. Three I8 windows reach it (resource
3616 at 3.20 and 2.62, resource 2967 at 2.09), and ten table rows score below
3.2. The seeded 300-shuffle version of the same test in `review/perm.py`
agrees: 270 of 271 rows beat every shuffle.

### Geometry

`row_difference` is the mean RGBA5551 difference between vertically adjacent
pixels after the TMEM odd-row word swap. It is evaluated for every geometry
that consumer-proven siblings of that size use (64x32, 32x64, 128x16, 16x128;
32x32, 64x16, 16x64; 16x16, 32x8, 8x32). The committed geometry is
`calibrated-row-coherence` when its value is at most 2/3 of every other
candidate's.

| Single-level CI8 siblings | Count |
| --- | ---: |
| Margin reached, geometry equals the reviewed contract | 2,390 |
| Margin reached, geometry differs | 0 |
| Margin not reached, same geometry | 218 |
| Margin not reached, different geometry | 18 |

The smallest margin at which a sibling's measured geometry differs from its
reviewed contract is 0.708 (resource 813, 32x8); for 2,560-byte textures it is
0.770 (resource 4433). 255 table rows reach the 2/3 margin.

### The three guards together

| Tested data | Pass filler and geometry | Pass filler and palette order | Pass all three |
| --- | ---: | ---: | ---: |
| 466 filler-passing windows (start/middle/end) | **6** | 1 | **0** |
| 4,010 filler-passing windows (every 64 bytes) | 34 | 3 | **0** |
| 2,626 CI8 siblings at their reviewed geometry | | | 2,334 |
| 271 table rows, with no review entry | | | 251 |

The six windows in the first row are the false accepts of the previous
two-rule contract that the adversarial review found: RGBA16 2535 (offset 768)
and 2608 (offset 0) at 64x32, I8 2967 (offset 1536) at 128x16, I8 2557
(offset 0) and CI4 6866 (offset 0) at 32x8, and I8 2967 (offset 3328) at 8x32.
Their palette-order values are -2.29, -7.29, -1.07, -0.16, -2.87 and -1.07, so
all six now fail. `calibrate.py` pins them and fails if that changes. No
other-format window in either control passes the complete contract, and no CI8
sibling passes it at a second geometry. That is a measurement on about 134,000
windows, not a proof that none exists.

## Rows that rest on review

Twenty rows (33,524 claimed bytes) carry a review entry. A review entry never
replaces a guard that the row does pass, and the module rejects an entry for a
row that passes the measured rule ("a review entry must not shadow measured
evidence").

**Geometry, 16 rows, 26,818 bytes** (`REVIEWED_GEOMETRY`): 531, 620, 2319,
2395, 2397, 2758, 3365, 3870, 3876, 3957, 4263, 4264, 4629, 4630, 7674, 7675.
The row measure prefers the committed geometry to its transpose but misses the
2/3 margin against 16x128 or 128x16. Each entry stores the reviewed
`(width, height)` and a description of the decoded image; any other geometry
is rejected for that resource, and `image_table` fails if the entry and the
table row differ. For 620 and 2395 the measure is nearly indifferent (0.96 and
0.94 against the transpose) and the geometry rests on the image alone. This is
the same kind of evidence as `texture_ci8.TRANSPOSED_PREVIEW_INDICES`.
Row layout: the TMEM odd-row swap is smoother than a linear layout for 260 of
the 261 claimed rows. Resource 620 is horizontal bands and is indifferent to
the swap (linear 56.72 against 57.65); its row layout follows the family
convention, which its neighbour 619 visibly confirms.

**Full palette, 4 rows, 8,945 bytes** (`REVIEWED_FULL_PALETTE`): 1670 (255
used colours), 2739, 3063 and 3870 (256 each). There is no unused slot to hold
a filler. The remaining storage property, "every used colour is opaque", holds
for any 256 words with bit 0 set and gives almost no discrimination. These
four rest on **image review plus the palette-order statistic** (10.71 to 19.37
standard deviations): hazard-striped ring around a lamp, metal cone, stained
plaster panel, rock wall of the 3868-3891 series. Both are required; a full
palette without a review entry, or with one but below the margin, is rejected.

**Palette order, 1 row, 213 bytes** (`REVIEWED_PALETTE_ORDER`): 116, a black
pointer with a round pivot on a transparent ground. It uses four colours: one
transparent and three near-black opaque words (`0x0801`, `0x0841`, `0x0001`).
Those three are interchangeable under the statistic (-0.01 standard
deviations; the stored order ranks 9th of the 24 assignments), so the test has
no power. The row rests on the image, the filler rule (252 unused slots hold
`0x0000`), the used indices being exactly 0..3, and the calibrated geometry
(0.28 against 1.82 for the next candidate). The entry is bound to four used
colours at indices 0..3.

Width and height do not change any stored byte: the same payload is produced
from a 64x32 or a 32x64 PNG of the same pixels. They are part of the editable
source description, not of the byte proof.

## Byte-identical siblings

Eight admitted payloads equal a resource whose consumer contract is already
reviewed (358=1832, 359=1833, 732=895, 733=3104, 1143=1142, 1150=1154,
3607=1111, 4513=4572; all CI8 32x64, `ci8-proven` or `model-material`). For
these the format and geometry are the consumer-derived ones. `load` fails if a
pair ever differs. They hold 12,805 claimed bytes
(`fallback_consumer_derived_entries.json`) and are the only rows whose format
does not depend on the ruling about consumer-less admission. The resource IDs
themselves have no recovered consumer. `load` compares the payloads but does
not check that the twin still holds a CI8 32x64 consumer contract; under the
2026-12-20 ruling these eight rows earn credit as storage contracts in their
own right, so the twin is supporting evidence, not the basis of credit.

**Degenerate payloads.** A one-colour plane gives no rule anything to measure
and is rejected.

## Representation and compression

Inputs are those of the texture family:
`build/assets/texture-build/us/runtime/<ordinal>/manifest.json` and
`<ordinal>.ci8.png`, an eight-bit indexed PNG whose `PLTE`/`tRNS` hold all 256
RGBA5551 entries (bottom-left source origin, TMEM odd-row layout).
`texture_assets.decode_ci8_png` rejects any other size, depth, palette length,
non-representable colour or trailing data. The source contract in the manifest
carries `storage_evidence`: pixel and TLUT offsets, the filler rule with its
word, the palette-order statistic, the row measure for every candidate
geometry, which rule or review entry applied, `admission`, `scope` and, where
applicable, `byte_identical_resource` and `preload_group`.

`texture_build.packed_texture` decodes the PNG, checks the payload and
compresses it with the encoder named in `config/texture_encoders.us.json`:
`zlib` (level 9, raw, window 15, memLevel 8) for 263 entries and `gzip`
(GNU gzip 1.12 `-9`, pinned toolchain container) for the ten round-44 rows
listed below. No original compressed byte is read.

## Verification performed (host, not Docker)

- `verify.py`: writes the inputs for all 271 rows, reads only those files
  back, re-encodes and compares with the ROM. 261 zlib entries equal the ROM
  (439,218 bytes in 121 disjoint spans). Changing one pixel of an input changes
  the stream. On the real payloads no row is accepted at another geometry
  (0 of 807 alternatives; the previous module accepted 16), with a changed
  unused TLUT word or truncated, and none of the 20 review rows is accepted
  without its entry. The ten gzip rows equal the ROM only under the flat
  survey's host emulation of gzip -9, which is a diagnostic and not the pinned
  encoder.
- The review's independent rebuild (`review/independent.py`: own PNG parser,
  flip, odd-row swap, RGBA5551 packing, plain zlib) still matches the same 261
  entries from the regenerated inputs.
- `dryrun.py`: in a throwaway copy of `scripts/`, `config/` and `tests/` with
  the proposed wiring, the unmodified `texture_build.reviewed_textures` returns
  7,137 textures and `initialize_inputs` / `packed_texture` reproduce all 261
  streams; `tests.test_texture_ci8_sources` and the patched
  `tests.test_texture_catalog` pass (23 tests).
- `run_tests.py`: 20 unit tests pass, including a constant-tail RGBA16 payload
  that passes the filler rule and fails the contract, the geometry binding, the
  full-palette and palette-order review rules and the enumeration check of the
  moments.
- `calibrate.py`: zero violations.

## Validation (integration, round 43)

Integrated on top of `fb2c18b1` with the module and its tests unchanged, the
module appended last to the `load_extended` loop and the 261 profile and
encoder rows regenerated against the tree (identical to the lane's proposal).

- `dryrun.py` on the integration base: 7,137 reviewed textures, 261 of 261 new
  streams equal the ROM (439,218 bytes), 23 unit tests.
- `./conker test -p 'test_texture*'`: 196 tests OK;
  `./conker test -p 'test_objdiff*'`: 228 tests OK (1 skipped).
- `./conker build --assets`: `build/us/conker.us.z64: OK` (byte-identical US
  ROM); 261 new `flat/textures/<ordinal>` linker inputs.
- `./conker objdiff report`: 7,137 texture units, 0 compile errors; each of
  the 261 new units fully matched (439,218 bytes);
  `assets/storage/flat/unreconstructed` fell from 1,205,059 to 765,841 bytes;
  Data matched 63,331,357 -> 63,770,575 of an unchanged 65,120,512.
- `./conker progress check` valid; whitespace check clean.

## Round 44 batch 6 (flat-rest)

Lane `flat-rest` (round-44 scratch evidence, not committed), adversarial
review, credited under the maintainer ruling of 2026-12-20. No rule, guard or
margin of the module changed.

**The ten GNU gzip rows (20,417 bytes).** They have been table rows since
round 43 and the tracked catalog already returned their contracts; only the
`flat.yaml` texture rows and `gzip` encoder keys were missing. In the toolchain
container (GNU gzip 1.12), `rzip_gzip.encode_payload(payload, 9)` equals the
stored stream for each, from the ROM payload and from the payload rebuilt from
the PNG input:

| ID | Physical | Geometry | Stored bytes | Picture (round-44 re-inspection) |
| ---: | ---: | --- | ---: | --- |
| 415 | 0415 | 64x32 | 1,940 | lower part of a framed painting: white flower and purple shape |
| 418 | 0418 | 64x32 | 1,827 | framed still life: grey plate and a small bottle |
| 2229 | 2227 | 64x32 | 2,046 | grey capital lettering "FEDE" on a dark band |
| 2973 | 2971 | 32x64 | 2,183 | half of a round lamp: red studs around a glowing red centre |
| 3448 | 3446 | 32x64 | 2,188 | oval engraved silver plate |
| 3919 | 3917 | 64x32 | 2,383 | green marble panels with a wooden edge bar |
| 3945 | 3943 | 64x32 | 2,354 | blue carved stone blocks |
| 7695 | 7693 | 64x32 | 1,844 | bowl of a wooden smoking pipe on black |
| 7696 | 7694 | 128x16 | 1,876 | long red-brown pipe stem with silver ferrules |
| 7698 | 7696 | 64x32 | 1,776 | polished red wooden grip with a dark end cap |

Other geometries (7696 at 64x32 and 16x128, 2973 at 64x32, 415 at 32x64, 3448
at 64x32) are refused by `storage_contract`.

**1880 and 1881 (32x64, 3,414 bytes, zlib).** Both pass the guards without a
review entry: filler coupling 131 / 125 and 136 / 120 (used colours / unused
slots, every unused slot one word), row ratio against each other geometry
0.340, 0.329, 0.196 and 0.340, 0.325, 0.204 (margin 2/3), palette order
6.2 SD, and the strict palette-prefix property. Exactly one geometry is
admitted. Property plus guard is not a classifier (round-44 `flat-native2`
review), so per-row image review is the gate:

| ID | Lane observation | Reviewer observation | Alternatives (both) |
| ---: | --- | --- | --- |
| 1880 | round dark porthole with eight rivet plates on blue-grey | dark porthole ringed by riveted plates | 64x32 two squashed combed copies; 128x16 and 16x128 torn |
| 1881 | the same porthole, second variant | the same porthole, second variant | as 1880 |

No palette-less reading of either is coherent.

Integration (round-44 batch 6): `IMAGES` (32, 64) gains 1880 and 1881; twelve
`flat.yaml` texture rows; ten `gzip` and two `zlib` encoder keys.
`tests/test_texture_ci8_sources.py`: table count 271 -> 273 (both
assertions). `tests/test_texture_flat_rest_additions.py` checks that 1880 and
1881 meet the contract and every other 2,560-byte geometry is refused.
Gates, run once on the batch-6 tree with the three round-44 batch-6
families (27 rows): `./conker test -p 'test_texture*'` 328 OK,
`-p 'test_objdiff*'` 228 OK (1 skipped), `-p 'test_asset_build*'` 55 OK;
`./conker build --assets` byte-identical US ROM (291 s), the 27 built bundles
equal the lane's reviewed bundles; `./conker objdiff report` 0 compile errors,
Data matched 64,796,972 -> 64,836,795 / 65,120,512 (+39,823), total Data
unchanged, all 27 new `flat/textures` units fully matched,
`assets/storage/flat/unreconstructed` 185,273 -> 145,450 bytes;
`./conker progress check` valid; `git diff --check` clean.
