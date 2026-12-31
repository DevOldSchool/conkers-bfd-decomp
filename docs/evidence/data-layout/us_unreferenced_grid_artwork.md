# US unreferenced UI grid artwork (runtime resources 2442-2481)

Forty consecutive flat RZIP entries, ROM `0x539850..0x54BC1E` (**74,702 stored
bytes**, 163,840 decoded bytes), hold two tiled RGBA32 images that no code or
data in the US ROM selects. **Acceptance class: reviewed source-image
contract, the same class as `hud-additional-artwork`** (`scripts/hud_additional_artwork.py`,
"reviewed source-pixel contracts; this does not establish its runtime
placement", [texture reconstruction](us_texture_reconstruction.md)). Encoder
choices (`config/texture_encoders.us.json`): GNU gzip 1.12 `-9` for stream
ordinals 2452, 2457, 2462 and 2465 (runtime IDs 2454, 2459, 2464, 2467;
4,301 bytes), zlib level 9 for the other 36 (70,401 bytes). All 40 are
integrated as ordinary `flat/textures/2440` .. `flat/textures/2479` units
(one 32x32 PNG per tile) through `scripts/texture_unreferenced_grids.py`,
family `unreferenced-grid-artwork`, scope
`reviewed-source-image-no-runtime-consumer-claim`. Measured evidence is in
[us_unreferenced_grid_artwork.json](us_unreferenced_grid_artwork.json).

| Grid | Runtime IDs | Stream ordinals | Tiles | Image | ROM span | Stored bytes |
| --- | --- | --- | --- | --- | --- | ---: |
| `conker-64-portrait` | 2442-2457 | 2440-2455 | 4 columns x 4 rows | 128x128 | `0x539850..0x541B7D` | 33,581 |
| `conker-64-logo` | 2458-2481 | 2456-2479 | 8 columns x 3 rows | 256x96 | `0x541B7D..0x54BC1E` | 41,121 |

The first is a squirrel head, the second the lettering "CONKER 64" with a TM
mark. The names describe the pixels; nothing here claims where, or whether, the
game shows them. What is taken from game code is the storage format of the
neighbouring grids; what is reviewed is that these forty entries use it and how
they are arranged. The second part is measured below instead of asserted, so
that it can be checked or refuted. The grid arrangement is review metadata:
byte credit rests on each tile rebuilding from its own PNG, not on the
arrangement.

## Credit ruling (maintainer, 2026-12-20)

A flat texture that rebuilds byte-exact from a PNG plus manifest under a
reviewed format contract earns credit even when no game consumer is located
(precedent: `hud_additional_artwork`). All round-43 flat lanes are treated
alike. Under this ruling the forty rows are credited. No `UI_GRIDS` or
`EFFECT_GRIDS` row, HUD gallery card or retail interface count is added: that
would assert a caller that does not exist, and `docs/asset-roadmap.md` keeps
unused variants apart from retail coverage. `texture_unreferenced_grids` runs
last in `texture_catalog.load_extended`, so a later-proven consumer contract
takes precedence for the same resources.

## What surrounds the block

The flat resources 2412-2609 are a continuous run of UI and effect grid tiles.
Every ID in it except these forty is named by a 12-byte CPU descriptor
(`source:u32, count:u8, flags:u8, width:u16, height:u16, fmt:u8, siz:u8`) that
`scripts/texture_cpu_grids.py` already admits:

| Descriptor | Source | Format | Grid | IDs | Caller |
| --- | ---: | --- | --- | --- | --- |
| `0x800917F8` | 2412 | RGBA32 32x32 | 5x6 | 2412-2441 | `0x151EC1F0`, `0x151EBB50`, effect `0x150F5420` |
| none | | | | **2442-2481** | none |
| `0x80091828` | 2482 | I8 32x32 | 8x3 | 2482-2505 | `0x151ED09C` |
| `0x8009181C` | 2506 | RGBA32 32x32 | 8x3 | 2506-2529 | `0x151ED09C` |
| `0x80091930` | 2530 | RGBA16 32x64 | 9x2 | 2530-2547 | effect `0x150F5420` |
| `0x80091810` | 2548 | I8 32x32 | 5x2 | 2548-2557 | `0x151EC1F0` |
| `0x80091804` | 2558 | RGBA32 32x32 | 5x2 | 2558-2567 | `0x151EC1F0` |
| `0x8009193C`, `0x80091948` | 2568, 2586 | RGBA16 32x64 | 9x2, 8x3 | 2568-2609 | effect `0x150F5420` |

`2412 + 5*6 = 2442` and the next descriptor source is `2482`, so the block is
exactly the ID gap between two proven grids: 40 IDs, each decoding to 4,096
bytes. `texture_unreferenced_grids.verified_context` recomputes this from the
descriptor bytes (through `texture_cpu_grids.verified_descriptors`, which pins
their SHA-1s) and refuses to produce a contract if either neighbour moves,
changes format, or if the declared grids stop filling the gap.

## Native storage format (from the neighbours' loader)

`func_151ED430` ([`image_draw_blocks`](../../../src/game/ui/menu_and_hud_draw.c#L1560)) draws every UI grid:

- `func_151ED29C` ([`image_set_tile`](../../../src/game/ui/menu_and_hud_draw.c#L1525)) declares the load and render tiles from the
  descriptor's `fmt`/`siz` and computes the LoadBlock count from
  `width * height` (`D_8009DEB0`/`D_8009DEB4` size tables).
- The loop at `:1593` is `for column` outside, `for row` inside. Each tile calls
  the flat loader `func_1510D0EC(resource, &remaining, 3, 0)` (`:1597`), emits
  `SetTextureImage(fmt, siz, 1, address)` + `LoadBlock(..., blockSize - 1, 0)`
  (dxt 0), draws one texture rectangle, and, when the source is not larger than
  4,096 bytes, executes `resource++` (`:1614`).

So a grid is stored as consecutive resource IDs in **column-major** order, one
whole 32x32 texture per ID, in the row layout that a dxt-0 LoadBlock expects
(`tmem-odd-row-32bit-swap`, the layout already recorded for the 54 RGBA32
sibling tiles 2412-2441 and 2506-2529). An RGBA32 32x32 tile is
`32 * 32 * 4 = 4,096` bytes, which is the decoded size of all forty entries.

Loader spans pinned by the codec (same hashes as `texture_cpu_grids.CONSUMERS`):

| Function | Size | SHA-1 |
| --- | ---: | --- |
| `0x151ED29C` | 404 | `fd7af04b49a59c9fd024e24de72878095596d257` |
| `0x151ED430` | 1,244 | `900522a88e522f04c6834172be22b92ee7cfe7cd` |
| `0x1510D0EC` | 648 | `47b67aab9ed8a4eb1706ced5424981ff21373aba` |

## No consumer exists in the US ROM

Reproduced during research with the lane's `reference_scan.py`, `callsite_scan.py`
and `bank_scan.py` scans.

1. **Direct callers.** `func_151ED430` has 23 call sites and no function-pointer
   reference in GAME data. Eight pass a literal grid descriptor with literal
   grid sizes (`0x800917EC` 2x1, `0x800917F8` 5x6 twice, `0x80091804` 5x2,
   `0x80091810` 5x2, `0x8009181C` 8x3, `0x80091828` 8x3, `0x8009013C` 1x2);
   none passes `0x800917F8` with more than 5x6 tiles. The other fifteen pass the
   mutable sprite `D_80090060` (literal address at seven sites, `$s7` or the
   C expression `&D_80090060` at eight). The last argument (resource offset,
   `arg7`) is `0` at 20 sites, `-1` at two (`0x151ECB04`, `0x151ECBE0`;
   negative is replaced by 0 at `:1580`) and `1` at one (`0x151ECEE0`, a 1x1
   draw through `D_80090060`). `source + 30` is never reached through a proven
   grid.
2. **The mutable sprite `D_80090060`.** Its resource word is written from
   `lui 0`/`addiu` resource constants (`D_891`, `D_7F6`, `D_89C`, `D_85D` in
   [`gPauseHeadingFirstId`](../../../src/game/ui/menu_and_hud_draw.c#L883-L1158); `D_88C`, `D_89C + 2`, `D_87B` in
   `func_151EC648`, [`menu_draw_join`](../../../src/game/ui/menu_and_hud_draw.c#L1295-L1472)) and from data tables:
   `D_800900BC` ([`gTitlePageImages`](../../../src/game/ui/menu_and_hud_draw.c#L1266)), `D_800900D8`, `D_800900FC` (also as table value `+ 2`
   at `0x151ECBD0`) and the HUD selector table `D_800859E0`, whose
   `flatAssetIndex` is a 32-bit word ([`flatAssetIndex`](../../../src/game/ui/hud_layouts_and_ring_buffer.c#L419-L426),
   also as value `+ pulse`, pulse 0..5). No resource ID in those tables is
   higher than 2225.
3. **GAME data.** One 32-bit word in the whole data segment lies in
   2442..2481: `0x800AD9F4 = 2480`, in a non-texture rodata table of 8-byte
   rows (`06 0b 0c 00 / 000009b0`) between the targets `0x800AD698` and `0x800ADEA0` of the pointer array at
   `0x80091994`. The grid bases 2442 and 2458 occur as halfwords only at
   `0x800921F0`, `0x80092298`, `0x800923E4`, `0x80093604`, all inside the
   compressed-size table `0x80091D20..0x800959C4`, where they are stored sizes
   of other entries.
4. **GAME code.** 23 instruction immediates lie in the range. None is 2442 or
   2458. Six are `li 0x9A0` (the 2,464-byte stride of `D_800DBFF0`, used with
   `mult` at `0x150A68AC` and `0x15122B60`), eight are `addiu r, r, 0x9A0`
   pointer increments, seven are `base + offset` member addresses and two are
   low halves of `0x800A0990`/`0x800E0990`. Zero are `lui 0` resource constants.
5. **Base plus offset.** In the resource/descriptor area
   `0x80090000..0x80091D20` the highest word below the block is 2412
   (`0x800917F8`, the preceding grid); the next is 2355. There is no `lui 0`
   resource constant in 2300..2481. So the only base an offset could start
   from is 2412, through `func_151ED430` (item 1) or through the effect path:
   `func_150F5420` ([`cutscene_create_throne_image`](../../../src/game/cutscenes/cutscene_throne_image.c#L40)) spawns the logo effect on
   descriptor `0x800917F8` with start frame `zero3A = 0` (`:87`), frame rate
   `zero3C = 0` (`:78`) and frame count `byte55 = 1` (`:81`). `func_15169988`
   (`src/game/effects/screen/tiled_image_effect.c`) advances the frame at `+0x26` by
   `rate * dt` modulo `count << 8`; callbacks 9 and 10 (`func_150F5590`,
   `func_150F55C8`, `src/game/levels/throne_room_image_fade.c`) write only the halfwords at
   `+0x38`/`+0x3A` and the alpha byte at `+0x45`. `func_15169A48` therefore
   passes frame 0 to `func_1509629C`, consistent with `frames = 1` in
   `texture_cpu_grids.EFFECT_GRIDS`. A second frame would be 2442..2471 as 5x6;
   measured as that arrangement the block has 16 confirmed and 16 contradicted
   seams, so the data is not a second frame either.
6. **Everything else.** 2,523 blobs (boot/main, debugger overlay, GAME code and
   data, every asset bank entry, decoded where compressed; 63.0 MB) contain no
   descriptor head `source, count=1, flags=0` with source 2442 or 2458 at any
   byte offset, and no ascending halfword ID run starting at either base.
   Aligned words equal to a base occur 7 times and are unrelated: the header
   word of bank-05 visibility codebook 39 (siblings 111 and 121 hold `0x7E6`
   and `0xAB6` in the same field), one position inside bank-16 MP3 stream 405,
   and five wave-table fields of bank-17 entry 1. Halfword counts for the bases
   (382 and 316) are at the chance level of their neighbours (190-1,402).

Not checked, and not checkable statically: other regional or pre-release ROMs.

## Measured format evidence

The lane's `layout_evidence.py` (output [us_unreferenced_grid_artwork.json](us_unreferenced_grid_artwork.json)) measures the 40 decoded
payloads without using the claimed arrangement.

| Measurement | Result | Reading |
| --- | --- | --- |
| Mean absolute byte difference at lag 1 / 2 / 3 / 4 / 8 | 57.5 / 71.4 / 61.7 / **17.0** / 26.2 | 4-byte texels |
| Fourth byte of each texel equal to `0x00` or `0xFF` | 88.4% (other bytes: 51.3%) | byte 3 is an alpha channel |
| Vertical neighbour distance per texel, 32x32 with TMEM odd-row swap | **36.4** | |
| ... 32x32 linear / 64x16 linear / 64x16 swap / 16x64 either | 74.0 / 66.9 / 89.6 / 212.9 | row stride is 128 bytes and odd rows are swapped |
| Tiles where the TMEM reading is smoother than linear | 37 of 40, 3 ties, 0 worse | |

RGBA16 32x64/64x32 and I8/IA8 64x64, the other formats with a 4,096-byte
payload, are excluded by the first two rows.

## Measured arrangement evidence

Seam distance is the L1 distance between facing edge texels (alpha-premultiplied
RGBA). An edge takes part only if it has at least four non-transparent texels.

**Hypothesis-free.** For every such edge, the unique closest continuation among
all 39 other tiles, as an ID offset:

| Tiles | Closest tile below | Closest tile to the right |
| --- | --- | --- |
| 2442-2457 | `+1` for 12 of 12 | `+4` for 11 of 12 (one `+8`) |
| 2458-2481 | `+1` for 13 of 13 | `+3` for 13 of 18 (2 ties, 3 others) |

The offsets are those of a column-major grid with 4 rows, then one with 3 rows:
the loop order of `func_151ED430`. The 12 and 13 edges with a continuation
below are exactly the interior row seams of 4x4 and of the opaque part of 8x3;
image borders are transparent. The change of column height after 16 tiles is
the boundary between the two grids.

**Against alternatives** (same test; `confirmed` = claimed neighbour is the
unique closest, `contradicted` = decided but another tile is closer):

| Block | Arrangement | Seams | Confirmed | Undecided | Contradicted |
| --- | --- | ---: | ---: | ---: | ---: |
| 2442-2457 | **4x4 column-major** | 24 | **23** | 0 | 1 |
| | 1x16 strip | 15 | 12 | 3 | 0 |
| | 2x8 / 8x2 column-major | 22 | 13 / 8 | 2 / 4 | 7 / 10 |
| | 4x4 row-major | 24 | 0 | 12 | 12 |
| 2458-2481 | **8x3 column-major** | 37 | **26** | 8 | 3 |
| | 1x24 strip | 23 | 13 | 10 | 0 |
| | 4x6 / 6x4 / 3x8 / 12x2 column-major | 38 / 38 / 37 / 34 | 13 / 10 / 12 / 7 | | 12 / 10 / 7 / 11 |
| | 8x3 row-major | 37 | 0 | 23 | 14 |
| 2442-2481 as one grid | 10x4 / 5x8 / 8x5 column-major | 66 / 67 / 67 | 33 / 25 / 19 | | 11 / 16 / 20 |
| 2442-2471 as frame 1 of `0x800917F8` | 5x6 column-major | 49 | 16 | 17 | 16 |

A single strip is not contradicted, because consecutive IDs do stack
vertically, but it explains none of the 24 horizontal continuations that the
4x4 and 8x3 readings account for. The four exceptions of the claimed
arrangement are listed in [us_unreferenced_grid_artwork.json](us_unreferenced_grid_artwork.json): one fur-on-fur seam where the
tile two columns over is marginally closer (2443 to 2447, rank 2), and three
lettering seams whose edges are mostly soft shadow (alpha sums 63-5,883 of a
possible 8,160).

The composed images are coherent under this
arrangement and under no other tried; 8x3 is also the shape of the two proven
neighbours `0x80091828` and `0x8009181C`.

## Representation and compression

The integrated representation is option A of the lane: each tile is an
ordinary texture bundle (`build/assets/texture-build/us/runtime/<ordinal>/`,
one 32x32 RGBA PNG plus manifest) built by the unmodified
`scripts/texture_build.py`. The catalog contract per tile is `rgba32`, 32x32,
row layout `tmem-odd-row-32bit-swap`, origin `top-left`. Decoding the PNG gives
RGBA8888; the TMEM odd-row swap is restored and the 4,096-byte payload is
compressed afresh as one RZIP entry (big-endian decoded size, raw DEFLATE).
Pixels with alpha 0 keep their stored RGB (17,030 are `000000`, 293 are not);
the PNG is straight-alpha, so they round-trip. The lane's composed two-image
inputs (option B) were not adopted.

| Encoder | Tiles | Stored bytes | Contract |
| --- | ---: | ---: | --- |
| `zlib` | 36 | 70,401 | level 9, raw, window 15, memLevel 8 (`rzip_pack.encode_rzip_chunk`) |
| `gzip` | 4 (runtime 2454, 2459, 2464, 2467) | 4,301 | GNU gzip 1.12 `-9` (`rzip_gzip.encode_payload`) |

No stored stream, token list or patch enters the encoder.

**Verification of the four `gzip` tiles.** The integration build
(`./conker build --assets`, pinned container with GNU gzip 1.12) reproduced all
four, and the US ROM is byte-identical; `texture_build.packed_texture` fails
closed per tile on any difference. During research the lane used a host
stand-in (`gzip9_host.py`, `deflate_encoder.py` with gzip level-9
parameters). It is not the reviewed encoder and is not part of the build. Its
measured limits: it reproduces 541 of the 542 previously committed `gzip`
textures and emits an undecodable stream for 14 of these 40 tiles.

## Failure behaviour

- Loader bytes, either neighbouring descriptor, or the ID gap changed:
  `verified_context` raises.
- A resource missing or not exactly 4,096 bytes: `contracts` raises.
- A tile whose image does not survive the PNG round trip: `contracts` raises.
- Edited pixels or a different encoder output: the texture build refuses the
  tile by its manifest hashes.

## Reproduce

```
./conker test -p 'test_texture_unreferenced_grids*'
./conker build --assets
```

The lane's research scripts (`verify.py`, `layout_evidence.py`,
`reference_scan.py`, `callsite_scan.py`, `bank_scan.py`) are kept in the
round-43 manual-attempt directory and are not committed.
