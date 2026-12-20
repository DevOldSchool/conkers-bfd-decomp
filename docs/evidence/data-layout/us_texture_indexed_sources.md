# US small indexed source images without a recovered consumer

Evidence record for `scripts/texture_indexed_sources.py` (round 43, lane
`flat-ci-small`, revised after two adversarial reviews). US ROM SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`. Tests:
`tests/test_texture_indexed_sources.py`. Script and file names given in
parentheses without a repository path (`calibrate.py`, `research/`,
`review/`, `verify.py`) are round-43 scratch evidence and are not committed.

89 flat RZIP entries are complete indexed images of three storage kinds:

| Kind | Entries | Stored bytes | Decoded bytes | Layout |
| --- | ---: | ---: | --- | --- |
| Single-level CI8 | 77 | 43,332 | 4,608 / 2,560 / 1,536 / 768 | index bytes, then a 256-entry RGBA5551 TLUT in the last `0x200` bytes |
| CI4 mip chain | 9 | 11,597 | 1,536 | 32x64 base and four reduced levels in whole eight-byte rows, then a 16-entry TLUT in the last `0x20` bytes |
| Single-level CI4 | 3 | 2,957 | 1,056 | index nibbles, then a 16-entry TLUT in the last `0x20` bytes |

All 89 (57,886 stored bytes) are compressed with zlib level 9 and were rebuilt
from their inputs and compared with the ROM on the host.

**No game code or asset data that the reviewed catalogs read names these
resources.** The contract is a **storage contract**: it states the format and
source geometry of the complete payload and claims no consumer, runtime
placement or rendered appearance. This is the scope of
`hud_additional_artwork.ARTWORK` (74 credited resources admitted by a size
check and image review, no selector) and of the round's `texture_ci8_sources`
module ([CI8 source image record](us_texture_ci8_sources.md)), whose CI8 rules
this module shares. The contract scope string is
`complete-stored-source-image-only; no-recovered-consumer; no-runtime-placement-or-appearance-claim`;
these entries are not proven model, character or HUD textures.

All 89 are integrated as ordinary `flat/textures/NNNN` units of the texture
family (family `indexed-source-image`, report family `textures`; 57,886 stored
and 111,456 decoded bytes, 125 PNGs, 45 merged ROM spans).
`texture_indexed_sources` runs last in `texture_catalog.load_extended`, so any
consumer-derived contract for the same resource takes precedence.

## Credit ruling (maintainer, 2026-12-20)

A flat texture that rebuilds byte-exact from a PNG plus manifest under a
reviewed format contract earns credit even when no game consumer is located
(precedent: `hud_additional_artwork`). All round-43 flat lanes are treated
alike. Under this ruling all 89 rows are credited. Without the ruling the
review's fallback would have been the nine exactly regenerating chains and the
two byte duplicates (11 entries, 13,230 bytes).

## Native evidence

`func_1510CE60` (`asm/nonmatchings/game_139FC0/func_1510CE60.s`, 652 bytes,
SHA-1 `9a12376e197e0ae05d6d351d5d538865aa7dcc68`) resolves resource words in
display lists. For a flat resource it calls the loader `func_1510D0EC`, which
returns the decoded size at `0x424($sp)`. Its two palette rules are the only
ones the resolver has:

| Address | Instruction | Meaning |
| --- | --- | --- |
| `0x1510CFBC` | `andi t9, t1, 1` | mode bit 0 |
| `0x1510CFCC` | `beqz t9, 0x1510CFE8` | |
| `0x1510CFD4..0x1510CFE4` | `lw t7, 0x424(sp)`; `addu t6, v0, t7`; `addiu v0, t6, -0x200`; `sw v0, 4(t0)` | 256-entry TLUT at payload end - `0x200` |
| `0x1510CFE8` | `andi t9, t1, 2` | mode bit 1 |
| `0x1510CFEC` | `beqz t9, 0x1510D000` | |
| `0x1510CFF0..0x1510CFFC` | `lw t7, 0x424(sp)`; `addu t6, v0, t7`; `addiu v0, t6, -0x20`; `sw v0, 4(t0)` | 16-entry TLUT at payload end - `0x20` |

The module authenticates the function hash and these twelve words before it
admits anything. This proves where a palette of either size sits in a flat
payload that has one. It does not prove that these 89 payloads are read that
way; that is what the storage evidence below is for. Every reviewed
single-level CI8 texture of the four sizes (2,628) and every reviewed CI4
texture of 1,056 and 1,536 bytes (1,837 and 83) keeps its TLUT at the offset
these rules give. Texel formats are the N64 RDP `G_IM_FMT_CI` 8-bit and 4-bit
formats with an RGBA5551 TLUT, in the TMEM layout the texture family already
uses (odd rows stored with their 32-bit words swapped;
`texture_assets.convert_ci8_row_layout`, `convert_row_layout`).

### Consumer search (negative)

The round-43 flat survey found no
SetTextureImage or TLUT command in model banks 01/03/04/09, no character
descriptor, CPU descriptor, HUD selector, tiled-view base, preload range or
code immediate for these IDs. This lane added (`research/`):

- `refscan.py`: every decoded entry of every non-audio bank, GAME code and data
  and the main segment, at every byte alignment, for image words
  `FD?????? 00{00,40,80,C0}<id>` and palette words `00{40,80}<id>`. Three
  image-word candidates (IDs 379, 3734, 4317), none eight-byte aligned; three
  word-aligned palette-word candidates, all for ID 515 in bank `0E` and none
  after an `FD` word.
- `refscan2.py`: every four-byte-aligned word equal to a lane ID. The hits are
  offset tables (bank 02), vertex records (banks 01/04) and the (code, length)
  pairs of the bank-05 visibility codebooks.
- `refscan3.py`: three or more distinct IDs of one run as halfwords within 64
  bytes (keyboard glyphs 2876-2906, 3730-3735, 1737-1742, 4681-4687,
  3412-3414). Hits are bank-02 offset tables at odd alignment and bank-04
  vertex coordinates.
- GAME code immediates (`addiu`/`ori`/`slti` with an ID or ID +/- 1): none for
  any run base; isolated hits are stack offsets and coordinates
  (`func_1500EBC4`, `src/done/game/game_3BFE0.c`).
- The timer renderer `func_150938BC` forms `4525 + remainder`; 4522 and 4524
  are inside its conservative range but are not 16x32 IA4 images
  (`us_texture_remaining_consumers.md`).

IDs computed at run time from a base that is not an immediate, and lists built
on the stack, remain unexamined.

## Storage evidence

Because no consumer declares the format, each payload must prove it. Every
rule was measured against all already reviewed textures of the decoded sizes
it accepts, treated as if they had no consumer (`calibrate.py`,
`calibration.json`; zero violations; rerun against the catalog with the round's
glyph-selector module present).

### TLUT coupling (single-level images)

Authored palettes fill every slot that no pixel uses with one word (`0x0000`,
`0x8421`, `0x7BDE`, ...). `tlut_coupling` requires two used indices that name
different colours and either two or more unused slots that all hold one word
(`unused-slots-share-one-filler`), or at most one unused slot with every used
colour distinct and opaque (`full-opaque-palette`).

| Reviewed siblings | Count | Pass |
| --- | ---: | ---: |
| Single-level CI8 of 4,608 / 2,560 / 1,536 / 768 bytes (2 / 2,103 / 438 / 85) | 2,628 | 2,624 (2,606 by filler, 18 by full opaque palette) |
| Other formats at those sizes (CI4 mip chains, IA8, two-plane RGBA16) | 119 | 0 |
| Single-level CI4 of 1,056 bytes | 1,837 | 1,831 (883 by filler, 948 by full opaque palette) |

The failing siblings are conservative rejects (one-colour images 1525, 2784,
4747; resource 4725 with a transparent colour in a full palette; six tiled-view
tiles). No sibling of another format passes the CI8 rule. 1,024-byte payloads
are excluded from the module: there the CI8 rule accepts one RGBA16 sibling
(834) and the row measure disagrees with three reviewed geometries inside the
margin.

All 77 claimed CI8 entries pass by the filler rule, the strong branch: each has
at least 8 unused slots that share one word (8, 13, 42, then 88 or more).

The three claimed CI4 entries pass only by the weak branch: 515 and 517 use all
16 slots, 1655 uses 15. `full-opaque-palette` asks for no more than 15 or 16
different words with the low bit set, and no reviewed format other than CI4 has
1,056 decoded bytes, so this rule has no negative sample of its own size. **It
is a consistency condition, not evidence that the trailing `0x20` bytes are the
palette of these nibbles.** The module therefore also requires the TLUT order
test below for every CI4 contract.

### TLUT order (every CI4 contract)

`tlut_order` is a permutation test. An image statistic that is small when the
indices are read through the right colours is evaluated for the stored order of
the sixteen TLUT words and for 999 pseudo-random orders of the same words drawn
from a fixed generator (`permutations`, seed `0x43495F34`). At most 9 of the 999
may give a value at or below the stored order's (level 1/100). If the trailing
words were not ordered by the indices, the stored order would be one arbitrary
order among 16!.

Single-level images use the summed RGBA5551 difference between horizontally and
vertically adjacent texels in the committed geometry:

| Resource | Stored order | Smallest of 999 permuted | Orders at or below stored |
| --- | ---: | ---: | ---: |
| 515 | 21,410 | 30,796 | 0 |
| 517 | 20,982 | 31,037 | 0 |
| 1655 | 28,739 | 48,668 | 0 |

Mip chains use the summed difference between every reduced-level texel and the
2x2 average of its four parents:

| Resource | Stored order | Smallest of 999 permuted | Orders at or below stored |
| --- | ---: | ---: | ---: |
| 379 | 5,934 | 9,715 | 0 |
| 2392 | 8,642 | 7,687 | 4 |
| 3360 | 11,693 | 27,802 | 0 |
| 3937 | 14,892 | 34,884 | 0 |
| 4131 | 8,312 | 16,431 | 0 |
| 4524 | 7,061 | 11,206 | 0 |
| 4691 | 5,422 | 10,423 | 0 |
| 4806 | 10,396 | 11,720 | 0 |
| 7205 | 13,827 | 25,466 | 0 |

The result does not depend on the generator: with five other seeds and with
20,000 `random.shuffle` orders (`research/perm_seeds.py`), eleven of the twelve
entries stay at 0; 2392 gives 1, 1, 5, 2 and 3 of 999, and 38 of 20,000 (0.19%).
2392 is the weakest entry: some permuted orders do beat its stored palette. It
is inside the 1/100 level at every seed tried, and no proven sibling is that
close (below).

Calibration of the test:

| Sample | Tested | Pass the order test |
| --- | ---: | ---: |
| Proven 1,536-byte CI4 chains, own TLUT | 83 | 83 (all at 0 of 999) |
| Proven single-level CI4 of 1,056 bytes, own TLUT | 1,837 | 1,412 |
| Control: other 1,536-byte contracts (CI8, IA8) read as chains, padding ignored | 469 | 8 |
| Control: of those, the 105 CI8 images whose padding positions are all zero | 105 | 0 |
| Control: reviewed textures that are not CI4, cut to 1,024 leading and 32 trailing bytes, read as single-level CI4 at 64x32 and 32x64 | 7,578 | 98 (1.3%) |
| Control: proven chain read through the next / a distant proven chain's TLUT | 83 / 83 | 11 / 7 |
| Control: proven single-level CI4 read through the next / a distant sibling's TLUT | 1,833 / 1,837 | 610 / 529 |

What this shows and what it does not:

- On data that is not CI4 the test passes at about its nominal level (1.3%).
  Of the 7,578 non-CI4 controls, 1,078 pass the coupling rule, 98 the order
  test, 7 both, 191 the geometry rule, and **none** the complete single-level
  CI4 contract (coupling, order, geometry and PNG reversibility together).
- The test is conservative for real CI4 images: 425 proven single-level
  siblings fail it (423 dithered tiled-view tiles, two others).
- The test does **not** tell an image's own palette from another authored CI4
  palette: a third of the proven single-level siblings and about a tenth of
  the proven chains still pass with a sibling's TLUT. Authored palettes are not
  random orders of one another. The test supports "the trailing `0x20` bytes
  are a palette whose order follows these indices"; it cannot show that no
  other palette was meant. A flat payload holds only one trailing palette, so
  no stored alternative exists.

### Geometry (single-level images)

`row_difference` is the mean RGBA5551 difference between vertically adjacent
pixels after the TMEM odd-row swap. It is evaluated for every geometry listed
in `GEOMETRIES` for the format and size. The committed geometry is
`calibrated-row-coherence` when its value is at most the calibrated fraction of
every other candidate's: 2/3 for CI8 and 1/2 for CI4.

| Reviewed single-level siblings | CI8 | CI4 (1,056 bytes) |
| --- | ---: | ---: |
| Margin reached, geometry equals the reviewed contract | 2,391 | 534 |
| Margin reached, geometry differs | 0 | 0 |
| Margin not reached, same geometry | 219 | 631 |
| Margin not reached, different geometry | 18 | 672 |
| Smallest margin of a differing sibling | 0.708 (resource 813) | 0.611 (resources 5932, 5944) |

Limits of this rule, stated plainly:

- The margins were chosen after the measurement. CI8 2/3 sits 0.04 below the
  first disagreeing sibling.
- The measure is much weaker for CI4: 672 of 1,837 proven CI4 siblings score
  better at another geometry (dithered tiled-view tiles), which is why the CI4
  margin is 1/2.
- Width and height do not change any stored byte: the same payload is produced
  from a 32x32 or a 16x64 PNG of the same pixels. They are part of the editable
  source description, not of the byte proof. A wrong geometry would still
  rebuild exactly.

75 claimed CI8 entries reach the 2/3 margin (largest: 1828 at 0.615, 1571 at
0.606). Two keyboard glyphs do not (2880 "Del" 0.708, 2898 return arrow 0.673)
and are listed in `REVIEWED_GEOMETRY`; for those the committed geometry must
still be the smoothest of all candidates. They belong to a run of 29 glyphs
whose other 27 members reach the margin at 16x16. The three claimed CI4 images
reach 0.417 (515), 0.406 (517) and 0.240 (1655, stored 32x64).

### CI4 mip chains

The 83 reviewed `model-storage` CI4 textures of 1,536 bytes all use one level
table, declared by their consumers' tile chains: 32x64, 16x32, 8x16, 4x8 and
2x4, each level stored in whole eight-byte rows (offsets 0, 1,024, 1,280,
1,408, 1,472; `MIP_LEVELS`). `mip_chain_evidence` requires:

1. every stored texel outside the visible width of the three smallest levels
   (280 nibbles at fixed positions, after the odd-row swap) to be zero;
2. no reduced level to be farther, in TLUT colour space, from the 2x2 box
   average of the level above it at its own position than at the
   point-mirrored position;
3. the same comparison summed over the four levels to reach the margin 2/3;
4. TLUT coupling over the visible texels (`full-palette`: no opacity
   requirement, since chains with cut-out colours use all 16 slots);
5. the TLUT order test above, on the reduced-level box difference;
6. exact regeneration (`mip_chain_contract`): levels 1-4, their row padding and
   the TLUT binding must equal, byte for byte, the output of the
   `guLoadTextureBlockMipMap` generator of `scripts/texture_mip_chain.py`
   (1-2-1 kernel over TLUT colours, nearest TLUT entry, zero line padding)
   applied to level 0 and the trailing `0x20` bytes, with a `ci4` 32x64
   five-level layout without alignment (`SDK_CHAIN_LAYOUT`).

Requirement 6 was added after the second review. It reproduces all nine
claimed chains and 79 of the 83 consumer-proven 1,536-byte siblings (the
misses are 1468-1471, also disclosed in the
[mip chain record](us_texture_mip_chains.md)). The fits are not degenerate:
the nine chains have 16 distinct TLUT words and 274 to 340 non-zero derived
bytes each. This proves the level table, the row padding and the TLUT binding
by prediction, including for 2392, whose permutation statistic is the weakest.

How much each requirement carries:

- **Requirement 1 alone does not exclude CI8.** 105 of the 438 reviewed CI8
  32x32 siblings are zero at all 280 positions, because in a CI8 payload
  those positions lie in the TLUT (offsets 1,280 and up) and fall in
  zero-filled slots. (All 31 IA8 siblings have non-zero bytes there.)
- **Requirement 4 is vacuous for all nine claimed chains.** Eight use all 16
  slots and 3937 uses 15, so each takes the `full-palette` branch, which only
  asks for 15 or 16 different words. It is kept as a consistency condition and
  is not counted as evidence.
- **Requirements 2 and 3 separate chains from other formats**, and
  **requirement 5 ties the trailing `0x20` bytes to the indices.**
- **Requirement 6 is the strongest**: every derived byte is predicted.

The lane `flat-mip` noted that the 768-byte rows 2876-2906 (without 2883 and
2887), 2325 and 4043 "regenerate" as CI4 32x32 four-level chains. That reading
is degenerate: in all 31 payloads the last `0x20` bytes are sixteen identical
words and bytes 512..735 are all zero (zero filler slots of the CI8 TLUT), so a
one-colour palette generates them trivially. The CI8 16x16 reading gives
legible letters; these rows stay single-level CI8 here.

| Reviewed 1,536-byte siblings | Count | Pass the complete rule | Pass the order test |
| --- | ---: | ---: | ---: |
| CI4 32x64 five-level chains | 83 | 78 | 83 |
| Other contracts (CI8 32x32 / 64x16 / 16x64, IA8) | 469 | 0 | 8 |

The five rejected chains (280, 1469, 1471, 2704, 2825) fail requirement 2 only
at the eight-texel level and are conservative. The largest summed ratio of an
accepted sibling is 0.553. With their padding texels forced to zero, 410 of the
469 other siblings still fail requirements 2 or 4 and the smallest summed ratio
of the remaining 59 is 0.718 (`research/mip_explore.py`). The nine claimed
chains have ratios 0.201 to 0.493. The chain layout fixes the geometry; no row
measure is involved.

The 280 padding texels are stored as ordinary index-0 pixels in the 16-wide
level PNGs, as in the in-tree `model-storage` schema 2. No padding is
regenerated and no padding or alignment credit is claimed separately.

### Byte-identical siblings

Two admitted payloads equal a resource whose consumer contract is already
reviewed: 1043 = 3963 (`model-script-selector`, CI8 32x32) and 1635 = 1636
(`model-material`, CI8 32x32); 1,633 claimed bytes. `load` fails if a pair ever
differs.

### What the images are

Reviewed on contact sheets (`research/sheet_*.png`; the reviewer's independent
decode is in `review/r_*.png`); descriptions are not part of the contract.
2876-2906 without 2883 and 2887 are 29 black-on-white 16x16 key legends in
file-name order: A, B, C, D, Del, E, F, full stop, G..R, return arrow, S..Z
(2883 and 2887 sort between them and are other textures; 2887 is a keyhole mask
in this module). 3730-3735 are parts of one blue character (drop, mouth, eyes,
hand); 1737-1742 a blue claw, white fluff and two 16x16 spheres;
4681/4683/4685/4687 green panels that alternate with consumer-proven neighbours
4680/4682/4684/4686 of the same sizes; 4389 a 64x64 roundel; 4317 a 16x64
chain; 4316 a 16x128 pillar. The mip chains are tiling surface textures (rock,
bark, scales, wood, leaves, water); five of the nine (379, 3360, 4131, 4691,
7205) sit next to a consumer-proven chain of the same layout (378, 3359 and
3362, 4132, 4690, 7204).
515 and 517 sit on either side of the consumer-proven CI4 64x32 texture 516
and are two more variants of the same rock strip (coherent at 64x32, noise at
32x64).

## Representation and compression

Inputs are those of the texture family:
`build/assets/texture-build/us/runtime/<ordinal>/manifest.json` and one indexed
PNG per stored plane: `<ordinal>.ci8.png` (eight-bit, 256-colour `PLTE`/`tRNS`),
`<ordinal>.ci4.png` (four-bit, 16 colours) or `<ordinal>.level-N.ci4.png` for
the five levels of a chain (manifest schema 2, the `model-storage` layout; all
levels must carry the same palette). 125 PNGs in all. PNGs use bottom-left
source origin and the TMEM odd-row layout. `texture_assets.decode_ci8_png` /
`decode_indexed_png` reject any other size, depth, palette length,
non-representable colour or trailing data. The source contract in the manifest
carries `storage_evidence`: pixel and TLUT offsets, the palette rule, the
coupling rule with its filler word, the TLUT order counts for CI4, and either
the row measure of every candidate geometry with the geometry rule or the
per-level box differences of a chain, plus `byte_identical_resource` where
applicable.

`texture_build.packed_texture` decodes the PNGs, checks the payload and
compresses it with the encoder named in `config/texture_encoders.us.json`:
`zlib` (level 9, raw, window 15, memLevel 8) for all 89. No original compressed
byte is read. One compression contract covers every entry; there is no
per-asset parameter.

`load` raises when a listed row is missing or fails its storage contract; a
row is skipped only when a consumer-derived catalog already owns the resource.

## Not in this module

Three further entries of the lane have the same layouts (380 and 1265, CI4
chains; 3352, CI4 16x16) but are stored as GNU gzip streams. They matched only
a host emulation of gzip -9, not the pinned GNU gzip 1.12 encoder, and their
table rows were removed. They stay unreconstructed until the pinned GNU gzip
1.12 encoder reproduces each stream (3352 would also need its 160-byte CI4
size restored in `GEOMETRIES` with its own calibration).

## Verification

Lane and review (host):

- `verify.py`: writes the inputs for all 89 entries, reads only those files
  back, re-encodes and compares with the ROM. All 89 equal the ROM (57,886
  bytes in 45 disjoint spans). A changed pixel index and a changed TLUT colour
  each change exactly one payload byte and the stream (checked for a CI8, a
  CI4 and a chain input).
- `calibrate.py`: zero violations.
- Independent review: own PNG reader and plain zlib reproduce the 89 streams;
  mutations of pixels, TLUT, manifests and table rows fail closed.

Integration (round-43 batch `flat-ci-small+mip`):

- `tests/test_texture_indexed_sources.py` (30 tests, including the ROM test
  that every row meets its contract and reproduces its zlib stream, 89 rows /
  57,886 bytes, and a test that a chain meeting only the box statistic is not
  admitted) and the texture and objdiff suites pass. The synthetic chain
  fixture is built by the SDK generator.
- `./conker build --assets`: byte-identical US ROM with the 89 units rebuilt
  from inputs.
- `./conker objdiff report`: the 89 units are fully matched `textures` units
  (57,886 bytes); `assets/storage/flat/unreconstructed` dropped by the same
  amount; total Data unchanged.
