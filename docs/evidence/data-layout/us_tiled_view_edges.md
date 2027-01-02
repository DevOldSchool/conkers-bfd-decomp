# US tiled-view edge tiles

Two runs of 72 flat RZIP resources, runtime IDs `5315..5386` and `5459..5530`
(physical stream ordinals `5313..5384` and `5457..5528`), occupy ROM
`0x8AC6C8..0x8BC8DA` and `0x8D5402..0x8E4597`: **127,911 stored bytes**. Each
decodes to 1,536 bytes: 1,024 CI8 indices for a 32x32 tile followed by a
256-entry RGBA5551 TLUT. Each run is a six-column, twelve-row picture, 180x360
visible pixels, that repeats the right half of the tiled view stored just
before it.

**The retail renderer does not draw these tiles, and the one code path that
loads them is disabled in this build.** The contract is a source-storage
contract tied to renderer-proven sibling texels. It makes no activation or
raster claim. Data credit rests on the maintainer ruling below.

## Credit ruling (maintainer, 2026-12-20)

A flat texture that rebuilds byte-exact from a PNG plus manifest under a
reviewed format contract earns credit even when no game consumer is located
(precedent: the additional HUD artwork). All round-43 flat lanes are treated
alike, so these 144 tiles are credited as source-storage contracts. They stay
listed as their own row in the
[texture reconstruction record](us_texture_reconstruction.md), named as
preload-only and not drawn in the retail US game, separate from
renderer-proven coverage. The record's sentence that missing consumer evidence
fails closed cites this ruling.

## Native evidence

### What references the tiles

`func_15000AD0` ([`sky_init_level`](../../../src/game/levels/level_geometry.c#L35), matched) prepares mode 4 of
the view state. At `0x15000BE0:0x15000BE4` it loads the per-selection format map
with `func_1502B7F0(&D_800DBE80, 2, 0xD, selection)`. It then tests
`D_80038080` (`0x15000BEC:0x15000BFC`) and, when nonzero, calls
`func_1510D0EC(*D_800891BC[selection] + i, NULL, 0x3F, 0)` for `i` in `0..359`
(`0x15000C04:0x15000C3C`; the bound `0x168` is at `0x15000C38`, the call at
`0x15000C2C`).

`D_800891BC` holds seven record pointers; each record is five view bases:

| Selection | Record | View bases 0..4 | Preload range |
| ---: | --- | --- | --- |
| 0 | `0x80089130` | 6113, 6185, 6041, 6257, 6329 | 6113..6472 |
| 1 | `0x80089144` | 5753, 5825, 5675, 5897, 5969 | 5753..6112 |
| 2 | `0x80089158` | 7371, 7443, 7299, 7515, 7587 | 7371..7730 |
| 3 | `0x8008916C` | 6473, 6545, 6401, 6617, 6689 | 6473..6832 |
| 4 | `0x80089180` | 5243, 5387, 4811, 5531, 5603 | 5243..5602 |
| 5 | `0x800891A8` | 6833, 6905, 6761, 6977, 7049 | 6833..7192 |
| 6 | `0x80089194` | 4955, 5027, 4883, 5099, 5171 | 4955..5314 |

Only selection 4 leaves gaps between its own views: `5315..5386` between view 0
and view 1, and `5459..5530` between view 1 and view 3. Both lie inside its
preload range. The module derives the two runs from this rule (inside the
preload, drawn by no record, enclosed by two views of the same record) and then
requires them to equal the pinned IDs. Preload overruns past a record's last
view (`7121..7192`, `7659..7730`) are not enclosed and do not qualify.

`func_1510D0EC` (`src/game/system/flat_asset_cache_and_tint.c:187`, matched) is the flat
loader. It reads the stored size from `D_80091D20[id]` and the decoded size
from `D_800B87A0[id]`, copies the stored bytes from ROM and inflates them with `func_10006240`. That fixes the unit: one
resource is one RZIP chunk with a table-defined extent.

`func_1511172C` ([`sky_set_selection`](../../../src/game/rendering/sky_render.c#L533), matched) releases the same 360
IDs through `func_1510D694` (test at `0x151117C4:0x151117D0`, bound `0x168` at
`0x151117CC`, call at `0x151117F4`), under the same `D_80038080` test.

### The gate is off in this build

`D_80038080` selects the memory layout: `func_80003930`
(`src/main/init_3930.c`) places its buffers at `0x807Fxxxx` when the flag
is set and at `0x803Fxxxx` otherwise. `func_80003920`
(`src/main/init_3920.c`) stores zero to it at `0x80003928`. A scan of the
main segment, the debugger overlay and the game code for `sb/sh/sw` instructions
whose `lui`/offset pair addresses `0x80038080` finds that store and no other
(`verify.py`, `evidence_checks`). The scan cannot see a store through a computed
pointer; none is known. So the preload and release loops are present and
reference the tiles, and the retail US game does not execute them.

### The renderer cannot reach them

`func_15111AF4` (`src/game/rendering/sky_render.c`, matched) draws up to six
faces. For each it reads a 16-byte row of `D_800A2DA0`, passes the row's first
two halfwords as width and height (`0x15112228:0x1511225C`), tile size 60x30
(`0x15112244`, `0x1511226C`) and the view base `record[face]`, with face 5
mapped to view 0 (`0x15112208:0x15112224`), to `func_15110CFC`
(`0x151122E8`). All six rows are 360x360.

`func_15110CFC` (`src/game/rendering/sky_render.c`, matched) loads
`base + column * (height / 30) + row` (`0x15111160:0x15111198`, call at
`0x15111204`), so only `base + 0..71`. It selects the tile format from the byte
`D_800DBE80[view * 72 + column * 12 + row]` (`0x15111300:0x15111338`,
`0x1511145C:0x15111480`). That map is bank 13 entry `selection`; for selection 4
it decodes to exactly 360 bytes, and each byte equals 0 for a 2,560-byte view
tile and 1 for a 1,056-byte view tile. The two format rows
(`0x800891EC..0x800891FC`) describe 64x32 CI8 with a TLUT at `+0x800` and 64x32
CI4 with a TLUT at `+0x400`. There is no slot and no format row for a
1,536-byte tile.

No display list in the indexed banks names these IDs in a texture-image
command (round-43 flat survey, `all_fd_ref_rids.json`).

### Authenticated spans

Checked before any contract is issued (`texture_tiled_edges.CONSUMERS`,
`TABLES`):

| Item | Size | SHA-1 |
| --- | ---: | --- |
| `func_15000AD0` `0x15000AD0` | 2,448 | `db3541668e93174079730bedd448192d4399922e` |
| `func_1510D0EC` `0x1510D0EC` | 648 | `47b67aab9ed8a4eb1706ced5424981ff21373aba` |
| `func_1511172C` `0x1511172C` | 300 | `b2e93c0fb4b589feb565a7fdd994dd78dabfe57e` |
| `func_1510D694` `0x1510D694` | 116 | `5adcbee7111cfcb123ba066ef656471a2942227c` |
| `func_15111AF4` `0x15111AF4` | 2,604 | `cffa240084a658ffeee1215fd6498746e5bd0b22` |
| `func_15110CFC` `0x15110CFC` | 2,608 | `f3d22f64b51dfd1af115da76d4eb67b9980952f2` |
| records and pointer table `0x80089130` | 168 | `a3e34aee1cc6871b2d8dde839fb0c3b2df438c2e` |

The module also reuses `texture_assets.scan_indirect_preload_groups` and
`scan_tiled_render_groups`, which check the instruction and data words of the
preload and renderer individually.

## Geometry from texels the renderer does consume

No instruction interprets the pixels of an edge tile, so width, height, row
layout, TLUT position and orientation are proved against data whose meaning the
renderer fixes. The lane's `measure_geometry.py` reproduces the block
fractions below; the weakest pair and tile, the unrelated-pair maxima and the
CI4 medians come from the adversarial review's own seam-control and evidence
scripts.

**Seams.** The view renderer samples texels 0.5 through 60.5 and 0.5 through
30.5 of a 64x32 tile, so neighbouring view tiles repeat each other's boundary
texels. The edge tiles do the same at half width: rows 30 and 31 of a tile equal
rows 0 and 1 of the next tile in the column, and columns 30 and 31 equal columns
0 and 1 of the tile twelve positions later. Fraction of exactly equal RGBA5551
texels on those seams, per interpretation of the 1,024 index bytes:

| Interpretation | Block 5315 rows | columns | Block 5459 rows | columns |
| --- | ---: | ---: | ---: | ---: |
| 32x32, TMEM odd-row swap | 97.6% | 97.8% | 99.9% | 100.0% |
| 32x32, linear rows | 97.6% | 53.4% | 99.9% | 54.8% |
| 64x16, either layout | 13.5% | 12.9% | 12.3% | 12.7% |
| 16x64, either layout | 11.8% | 5.3% | 14.9% | 5.7% |
| 128x8, either layout | 6.6% | 8.4% | 5.8% | 9.1% |
| 8x128, either layout | 5.9% | 3.9% | 8.3% | 5.2% |

The weakest single seam pair under the first row is 32 of 64 texels. Unrelated
(non-neighbour) tile pairs, checked exhaustively, reach 38 of 64 on rows in
block 5315 (24 in block 5459) and 21 and 18 of 64 on columns. The per-pair
minimum (`PAIR_MINIMUM`, 2/5) is therefore a floor, not a discriminator:
discrimination comes from the block aggregate, each tile's best seam (at least
53 of 64 in block 5315 and 64 of 64 in block 5459) and the sibling test below.

**Sibling view tiles.** Edge tile (column `c`, row `r`) of a block equals the
32-column window starting at `x = 30 * (c % 2)` of view tile
(column `3 + c // 2`, row `r`) of the preceding view, with storage rows
reversed (`edge[y][x] == view[31 - y][30 * (c % 2) + x]`, all 32x32 texels).
The view tile is decoded exactly as the renderer loads it: 64x32 CI8, TMEM row
layout, TLUT at `+0x800`. Compared texels come from the sibling's own TLUT, so
agreement also proves that the edge TLUT at `+0x400` is RGBA5551.

| Pairing | Block 5315 (38 CI8 siblings) | Block 5459 (44 CI8 siblings) |
| --- | ---: | ---: |
| columns 3-5, rows reversed (contract) | 35,826 / 38,912 (92.1%) | 42,164 / 45,056 (93.6%) |
| columns 3-5, rows not reversed | 3.8% | 4.1% |
| columns 0-2, rows reversed | 0.8% | 1.1% |
| tiles moved by one position | 1.5% | 1.7% |

The weakest single tile is 604 of 1,024 texels; a wrong pairing reaches at most
143. The remaining difference is independent palette quantisation of a 32x32
and a 64x32 tile. Sixty-two edge tiles have a 16-colour CI4 sibling, which is a
different quantisation and is not compared; those tiles are bound to their
compared neighbours by the seams. Against a CI4 sibling the mean difference is
small (median 1.5 and 0.7 five-bit steps summed over the three channels), but
edge tiles 5347, 5359, 5371 and 5383 differ from siblings 5299 and 5311 by 7 to
10. Whether that is coarse 16-colour quantisation or changed artwork is not
established, so the edge pictures are not assumed to be copies of the views.

**Consequences.** Width 32, height 32, the TMEM odd-row 32-bit swap and the TLUT
offset follow from the seam and sibling tests. The storage rows of an edge tile
run opposite to those of its sibling; the tiled-view family treats the siblings
as bottom-left sources, so the edge tiles are top-left sources and their PNGs
are written top row first. Tiles are column-major, top to bottom, 30x30 visible
with a two-texel overlap, six columns covering view columns 3 through 5.

**TLUT.** In all 144 tiles the TLUT is zero beyond the highest index used, every
lower index is used, and every used colour is opaque.

## Representation and compression

Each tile is one indexed PNG, 32x32, eight-bit, with a 256-colour RGBA palette
whose alpha is 0 or 255, top row first, plus the texture family's
`manifest.json`. `texture_tiled_edges.decode` also yields a typed record with
`width`, `height`, `palette` (five-bit red, green, blue and one-bit alpha per
used colour) and `rows` (32 lists of 32 palette indices); `encode` regenerates
the zero TLUT tail from the format's fixed 256 entries and rejects a palette
with unindexed trailing colours. Decoding rejects any size other than 1,536 and
any nonzero TLUT bytes beyond the highest index.

The stored form is a big-endian decoded size followed by raw DEFLATE. Fresh
zlib level-9 compression of the re-encoded payload
(`rzip_pack.encode_rzip_chunk`, the family's `zlib` encoder contract)
reproduces all 144 stored chunks. No stored stream, token sequence, hex blob or
patch table enters the encoder.

## What is not claimed

- That the game ever loads or draws these tiles. The preload is gated off, and
  the renderer has no path to them.
- Where the pictures would appear. The 180x360 extent and the match to the
  right half of views 0 and 1 are measured facts; their purpose is not known.
- Runtime placement, filtering or raster parity.

## Build and independent reporting

The tiles join the existing texture family: `scripts/texture_tiled_edges.py`
returns their contracts to `texture_catalog.load_extended` (after the CI8
source catalog), 144 `flat/textures/<ordinal>` rows replace the
`flat/raw/008AC6C8` and `flat/raw/008D5402` rows, and 144 `zlib` entries join
`config/texture_encoders.us.json`. `texture_build.source_png` routes CI8
contracts with a top-left origin to `texture_tiled_edges`; no earlier contract
has that combination. `texture_build` creates the bundles, compresses them and
supplies linker parts; `prepare_textures` reports each part against its own
ROM range. `scripts/texture_tiled_edges_inputs.py` is a second, independent
bundle round trip used only by `tests/test_texture_tiled_edges.py`.

## Validation

Integrated on `claude/matching-round-43` after `ecd44d2f`:

- `./conker test -p 'test_texture*'`: 206 tests OK (ten new);
  `./conker test -p 'test_objdiff*'`: 228 OK (1 skipped).
- `./conker build --assets`: `build/us/conker.us.z64: OK` (byte-identical US
  ROM). The 144 bundles the build wrote equal the reviewed lane bundles.
- `./conker objdiff report`: 0 compile errors; the 144 units
  `flat/textures/5313..5384` and `5457..5528` are fully matched, 127,911
  bytes; `assets/storage/flat/unreconstructed` 765,841 -> 637,930 bytes;
  Data matched 63,770,575 -> 63,898,486 of 65,120,512 (total unchanged).
- `./conker progress check` and `git diff --check` clean.
