# US flat textures of the flat-referenced remainder

Evidence record for `scripts/texture_referenced_sources.py` (round 44,
lane `flat-ref2`; test `tests/test_texture_referenced_sources.py`). US ROM
SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Runtime resource IDs
include the empty slots 1767 and 1768; physical stream ordinals do not.
Research scripts and renders named without a repository path (`verify.py`,
`probe*.py`, `render.py`, `chainbox.py`, `event_census.py`, `review/`,
`review_table.md`) were working files of the lane and are not committed.

47 flat RZIP entries, **66,080 stored bytes** and 110,720 decoded bytes, are
rebuilt from 58 PNGs. All 47 are zlib level-9 streams and were rebuilt and
compared with the ROM. None is a GNU gzip stream. They are the part of the 80,158 bytes that
the round-43 flat-referenced lane left unclaimed (its `RESULT.md`, sections
2.1-2.5) for which one reading could be shown.

## Credit ruling (maintainer, 2026-12-20)

Maintainer RULING 1 (2026-12-20): a flat texture that rebuilds byte-exact
from a PNG plus manifest under a reviewed format contract earns credit even
when no game consumer is located (precedent `hud_additional_artwork`). Every
row here rebuilds byte-exact and every row has a reviewed format contract. The
classes differ in how much of the reading a game consumer establishes:

| Family | Rows | Bytes | Format established by | Ruling needed |
| --- | ---: | ---: | --- | --- |
| `character-descriptor-image`, with material | 12 | 10,580 | the model's own descriptor (dimensions) and material (CI8, complete payload, when the index is selected) | RULING 1 only for the missing stored selector |
| `character-descriptor-image`, descriptor only | 3 | 3,270 | descriptor (dimensions) + storage guards | RULING 1 |
| `indexed-source-image` | 20 | 30,025 | the unchanged `texture_indexed_sources` contract + image review | RULING 1 (same class as its 89 credited rows) |
| `padded-row-source-image` | 1 | 1,741 | TLUT coupling, zero row padding, row geometry + image review | RULING 1 |
| `mip-chain-storage` | 3 | 4,239 | display lists (format, level-0 size, loaded levels) + exact SDK regeneration of every level | none beyond the landed mip-chain family: the unloaded level is generated, not unconsumed authored data |
| `cpu-glyph-twin` | 4 | 3,327 | texel agreement with a consumer-proven RGBA16 glyph + image review | RULING 1 |
| `menu-heading-artwork` | 3 | 6,091 | the `MENU_ARTWORK` heading class + image review | RULING 1 (same class as the 74 HUD artwork resources) |
| `bank-split-full-image` | 1 | 6,807 | the bank-1D split consumer (RGBA16, width 64, odd-row phase, top-left) | RULING 1 for the 19 rows past the consumed 44 |

The scope string of every row says that no runtime selection, placement or
rendered appearance is claimed.

## Admission

Admission is by the reviewed tables of the module; the rules are guards that a
listed row must keep passing. `load` raises when a listed row fails, so a
changed ROM, a changed table row or a forged reading stops the build instead
of silently dropping a row. A row is skipped only when an earlier catalog
module already owns the resource (`excluded_ids`).

### character-descriptor-image (2.1, 2.2)

Twelve rows (`DESCRIPTOR_IMAGES`: 817, 1935, 1961, 1967, 2242, 2917, 3840,
4362, 4363, 4365, 4562, 4736). For each listed (model, descriptor, segment,
material run) of bank 01, `load` checks that descriptor `index` names the
resource with the listed dimensions, substitutes the index into the model's
ROM initializer for that segment, decodes the run with
`models.rom_default_preview_texture` and requires
`texture_model_catalog.full_payload_contract` to recover **every payload byte**
as CI8 at the descriptor's dimensions (39 runs over 17 models). The payload must
also pass the `texture_indexed_sources` CI8 guards (filler-coupled TLUT,
calibrated row geometry, PNG inverse); all twelve pass at the descriptor's
geometry.

What is missing is only the stored selector value. Checked and negative
(round 43): bank-06 script selectors, bank-0x11 expression presets and header
blink states, the native updater `func_15061B4C`. Round 44 lead 2: a census of
the 164 bank-0x14 event programs that the research decoder accepts (39 do not
decode) for native slot-6 calls with literal operation 110/111
(`func_15097A8C` cases 0x6E/0x6F; 0x6F stores `actor->textureIndex[slot] = level`,
`0x150994A8..0x150994B4`) found five: event 164 (the landed
`texture_event_selectors` rows) and event 79 (operation 111, slot 0 level 9
and slot 1 level 10). None selects slot 2 with level 17-19, so no witness for
model 119 descriptors 17-19 was found. Event 79's target actor was not
resolved; if it is model 22 or 100, slot 1 level 10 would be a selector witness
for 4736 (follow-up lead, not used here).

Three descriptor-only rows (`DECLARED_ONLY`): 944 (models 7/35, descriptors
2/13, 32x32), 1938 (7/35, 3/14, 32x32) and 1973 (30/7, 44x44). The
maintainers' record `us_texture_remaining_consumers.md` shows these models have
no segment-6/7/10/11 material and states that "sizes and descriptor dimensions
alone do not establish an image format". Here the format is established by the
storage guards, as for any RULING 1 row; the descriptor only corroborates the
geometry and is checked at load time. 944 and 1938 pass the
`texture_indexed_sources` CI8 contract at 32x32. 1973 uses the padded-row
contract below (44 visible columns on 48-texel rows).

### indexed-source-image (2.4, 2.5)

Twenty single-level CI8 images (`SOURCE_IMAGES`) are admitted by calling
`texture_indexed_sources.storage_contract` unchanged: fifteen of 2,560 bytes
(1690, 1972, 2874, 4597, 4598, 7718-7725, 7733, 7736) and five of 1,536 bytes
(1962, 1963, 1964, 4196, 4197). All twenty use the strong filler branch and
reach the calibrated 2/3 row-geometry margin; none needs a review entry. Each
was inspected: signs, panels, a jacket, eyes and spheres; mirrored left/right
pairs 4597/4598, 7718/7719 and 7733/7736 support the committed geometry
independently (`review_table.md`).

4196 and 4197 are words 2 and 1 of the boat appearance table at `0x80090214`
(`us_texture_remaining_consumers.md`); no stored opcode-13 command selects
those indices. Their credit rests on the storage contract alone under RULING 1;
the table supplies no format.

### padded-row-source-image (1973, 4193)

2,624 bytes: a 2,112-byte index plane and a 256-entry TLUT. Read as 48-texel
TMEM rows (8-byte lines), texels 44-47 of every one of the 44 rows are index 0;
the module requires this, that column 43 (visible width - 1) is non-zero in
at least one row (44/44 rows for 1973, 4/44 for 4193), so the visible width
is the unique one with data in its last column and zeros beyond (review fix
F3: a forged visible width 46 was admitted before), a filler-coupled TLUT (1973: 145 unused slots of
`0xF77D`; 4193: 130 of `0x20CA`), and that width 48 is the smoothest of all 11
TMEM widths of the plane by the landed CI8 margin 2/3 (2.99 against at least
16.15 for 1973; 6.16 against at least 16.45 for 4193). The margin was not
recalibrated for this size; the observed gap is more than five-fold. The PNG
stores the padding as ordinary index-0 texels, as the CI4 chain padding of
`texture_indexed_sources` does; no padding is regenerated or claimed
separately. 1973's descriptor declares 44x44; 4193 has no consumer. Images: a
riveted plate (1973) and a riveted round shield (4193).

### mip-chain-storage (2.3: 3829, 4213, 4221)

Bank-01 display lists load these resources directly as CI8 (render tile and
same-index TLUT load; the block itself is loaded through a 16-bit image):

| Resource | Layout | Display lists | Loaded | Stored levels | Unloaded |
| ---: | --- | --- | ---: | --- | --- |
| 3829 | CI8 64x16, 4 levels, 64-byte zero alignment | model 75 run 15 | 1,344 bytes = 3 levels | 64x16, 32x8, 16x4, 8x2 | level 3 (16 bytes) |
| 4213 | CI8 32x32, 5 levels (`ci8-32x32-5`) | model 128 run 14 | 1,376 bytes = 4 levels | 32, 16, 8, 4, 2 | level 4 (16 bytes) |
| 4221 | CI8 32x32, 5 levels | models 88, 91, 128, 135, 176, 181 (9 runs) | 1,376 bytes = 4 levels | 32, 16, 8, 4, 2 | level 4 (16 bytes) |

The round-43 lane excluded them because the unloaded level holds non-zero
texels. Every derived level, including the unloaded one, and the zero
alignment equal byte for byte the output of `texture_mip_chain.generate`
(the landed `guLoadTextureBlockMipMap` model) applied to level 0 and the TLUT.
The unloaded level is therefore generated data, not unconsumed authored data,
and the entries join the `mip-chain-storage` family on its own terms. The
module also requires that exactly one layout of the same size
(`texture_mip_chain.LAYOUTS` plus `ci8-64x16-4`) regenerates the payload, that
level 0 is not constant, and that every display list naming the resource
loads a strict prefix of the layout's levels at the layout's level-0 size.
`ci8-64x16-4` is not added to `texture_mip_chain.LAYOUTS` (adding a layout
there would change the uniqueness test of the 49 landed rows); it lives in
`EXTRA_LAYOUTS` of this module.

Images: a green ECG trace (3829), green cloth with a yellow-black stripe
(4213), a grey-blue swirl (4221).

### cpu-glyph-twin (1688, 2984, 3743, 4694)

1,920 bytes each, stored directly before the C-button glyphs 1689, 2985,
3744 and 4695 whose RGBA16 32x32 contracts `texture_cpu_glyphs` proves.
Read as RGBA16 32x30 they show the same four yellow C buttons. In TMEM-corrected
row order, 73.7%, 71.5%, 73.2% and 75.4% of the 960 texels are equal, as
16-bit words, to the listed glyph's texel one row down and one column right;
at the 14 other offsets of the window (dx -2..2, dy 0..2) at most 39.9% are.
At (+1, +1) the other three C glyphs reach 46-51% (they share the button
outline), so no fixed fraction separates the right glyph; the review showed a
`> 1/2` threshold admitting the forged pairings 2984->4695 and 4694->3744.
The guard (review fix F1, second pass) has three parts: a fixed majority
bound, more than half of the texels equal at (+1, +1) (true rows 0.715-0.754,
cross-glyph pairings at most 0.513); (+1, +1) the unique maximum over the
offset window; and at (+1, +1) the listed glyph the unique maximum over the
four C glyphs `C_GLYPHS`. The majority bound alone does not identify the
glyph and the argmax tests alone do not fail closed on noise (the second
review admitted resource 7234 as a twin of 3744 at 0.4% agreement without the
bound); together they do. `texture_cpu_glyphs.load` must still return the neighbour as
`cpu-glyph-selector` RGBA16 32x32. Word equality fixes the 16-bit texel size, width 32 and row
phase; RGBA16 rather than IA16 rests on the neighbour's proven format and on
the image (IA16 gives a faint outline). Source origin follows the glyph
family (bottom-left).

### menu-heading-artwork (1974, 1975, 1976)

4,096 bytes each. Read as RGBA32 32x32 with top-left origin, the three tiles
spell BATS in dark letters with orange rims, letters crossing the tile edges
(`review/sheet_heading_1974.png`). This is the class of the
`hud_additional_artwork.MENU_ARTWORK` headings (BEACH = 1977-1979 directly
after, CHAPTERS, RACE, ...: three RGBA32 32x32 tiles, admitted by size check and
image review). No other format gives an image (`review/sheet_4096.png`).
RGBA32 is lossless for any 4,096 bytes, so size and the PNG inverse alone admit
anything (the review admitted 1692, 4194 and 3775 as forged headings). The
data supplies a parameter-free format guard (review fix F2): read as RGBA32
32x32 in TMEM order, the last column of tile k equals the first column of
tile k+1 in all 32 rows, and that shared column holds opaque texels (27 on
1974|1975, 13 on 1975|1976). This fixes the 4-byte texel, width 32, row layout
and tile order; a heading needs at least two tiles, and a seam of two fully
transparent edges (which would match trivially, e.g. 1976|1977) is rejected.

### bank-split-full-image (3018)

`texture_cpu_grids` proves the bank-1D image consumer: `0x151EEBE8` selects
resource IDs from the 144-byte raw bank 0x1D (3018 is slot 6) and
`0x151ED430` loads two consecutive 22-row RGBA16 64-wide tiles. 3018 holds
8,064 bytes = exactly 63 rows of the consumer's width, so the round-43 module
excluded it ("would leave an unconsumed tail"). Read at the consumer's format,
width, row layout and origin, all 63 rows are one picture (a tower with trees
and a stream); the consumer shows rows 0-43. The difference between rows 43
and 44 (7.94) ranks 17th of 62 adjacent-row pairs (mean 6.71): no seam where
the consumer stops. The module re-verifies the consumer hashes, the descriptor
and the bank list through `texture_cpu_grids.verified_descriptors` and
requires whole rows beyond the consumed 44. The 19 extra rows are called image
rows because they are visibly part of the image, not padding.

## Representation and compression

Inputs are those of the texture family
(`build/assets/texture-build/us/runtime/<ordinal>/manifest.json` plus PNGs):
44 single-plane bundles (schema 1) and three chains (schema 3, one PNG per
level, shared palette, `zero_alignment`). `texture_build.packed_texture`
decodes the PNGs and compresses with `zlib` (level 9, raw, window 15,
memLevel 8) for all 47; no original compressed byte is read and no per-asset
parameter exists.

## Honest limits

- No row claims a runtime selection or activation. For the twelve material
  rows the selector value that would pick the descriptor is still unknown;
  the claim is that the model's own material consumes the complete payload
  if it is picked.
- The `indexed-source-image` guards are not classifiers; admission is by the
  reviewed table (`texture_indexed_sources.md` measures what each guard alone
  accepts).
- The padded-row margin (2/3) is the landed CI8 margin, not recalibrated for
  2,624-byte payloads; the observed gap is more than five-fold. The heading
  guard is parameter-free (exact column equality); the glyph-twin guard uses
  the fixed majority bound 1/2 plus two argmax tests.
- 3018's rows 44-62 have no consumer: their credit rests on RULING 1.
- The lane's ruling request on eight mip chains whose reduced levels do not
  regenerate (Q1) was answered by maintainer RULING 6 (2026-12-21): seven of
  them (1691, 4361, 4599, 7717, 7732, 7735, 3101; 6,325 bytes) are credited as
  authored per-level PNGs by a separate module
  ([authored mip chain record](us_texture_authored_chains.md)); 1971, whose
  size admits four CI8 chains, and the single-level 1692 (Q2) stayed raw then
  (1692 is credited since 2026-12-25, [record](us_texture_row_pitch.md#flat-1692-ruling-of-2026-12-25)).
- Event-program census: 39 of 203 bank-0x14 programs did not decode under the
  research decoder; actor resolution was not attempted.

## Validation

Research step (host): the catalog as it stood (7,352 extended contracts)
classified none of the 47 rows; the module, given that catalog's IDs as
`excluded_ids`, returned all 47; inputs written by
`texture_build.initialize_inputs`, re-read from disk only and recompressed
equalled the ROM for all 47 spans (66,080 bytes). An adversarial review
replayed forged readings against `load`; its required fixes F1-F3 (glyph-twin
argmax plus majority bound, heading seam guard, padded-row last-column guard)
are in the module, and `tests/test_texture_referenced_sources.py` (15 tests)
replays each admitted forgery and asserts that `load` raises.

Integration (round 44, batch 3): the module runs last in the late-module
loop of `texture_catalog.load_extended` (after `texture_ci8_factored`, before
the proven-twin pass); `flat.yaml` rows and encoder keys were regenerated
against the tracked tree (30 raw rows replaced by 56 rows: 47 textures and 9
raw remainders; 47 zlib keys). The heavy gates ran once on the combined
batch-3 tree:

Gates, run once on the combined batch-3 tree (flat-ref2 + flat-native2 +
runtime 305): `./conker test -p 'test_texture*'` 309 OK, `-p 'test_objdiff*'`
228 OK (1 skipped), `-p 'test_asset_build*'` 54 OK; `./conker build --assets`
byte-identical US ROM, and every built bundle under
`build/assets/texture-build/us/runtime/` equals the lane's reviewed bundle
(47 + 21); `./conker objdiff report` 0 compile errors, Data matched
64,540,370 -> 64,625,456 / 65,120,512 (+85,086 = 66,080 + 18,462 + 544),
total Data unchanged, every new unit fully matched; `./conker progress check`
valid; `git diff --check` clean.
