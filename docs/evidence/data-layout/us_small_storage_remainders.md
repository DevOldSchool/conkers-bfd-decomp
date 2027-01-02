# US small storage remainders: texture ID table, backdrop tile formats and derived directory and alignment spans

Evidence record for round 43, lane small-b, after adversarial review;
integrated in batch small-lanes (acceptance at the end).
It covers **773 bytes** in 12 spans; 2,701 lane bytes stay unreconstructed
(see the lane `RESULT.md` under `build/us/manual-attempts/round-43/small-b/`). The bank-18 vertex morph target (785 bytes) was withdrawn
from this record: four bytes of each of its records have no reader, and the
question is written up for a maintainer ruling in
the lane's `pending-ruling/bank18/README.md`.

| Family | Storage | Spans | Bytes |
| --- | --- | ---: | ---: |
| Flat-texture ID table | raw block `1D`, `0x3F8B770..0x3F8B800` | 1 | 144 |
| Backdrop tile formats | bank `0D` entries 0..6 | 7 | 372 |
| Bank `0A` directory | `0x125CED0..0x125CFB8` | 1 | 232 |
| Flat archive gap | `0xAB1941..0xAB1950` | 1 | 15 |
| Bank `09` entry alignment | `0x1259454..0x1259458`, `0x125973A..0x1259740` | 2 | 10 |

The checksum-validated US ROM is SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
Game code addresses are VRAM in the decoded GAME overlay (base `0x15000000`);
`D_800…` addresses are GAME data (base `0x80082B20`). The generic indexed
loaders are in `src/game/system/asset_directory.c`: `func_1502AC88` reads one
eight-byte record (relative offset, size and flag word), `func_1502B350`
allocates and, when `flags & 7 == 1`, inflates a stream, `func_1502B7F0`
walks the requested bank and entry indices from `D_AB1950` and returns the
decoded size.

## Raw block 1D: flat-texture ID table

`func_151EEBE8` (`src/game/ui/menu_and_hud_draw.c`, a matched C function) is the only
loader of bank index `0x1D`. At `0x151EEF1C..0x151EEF20` it calls
`func_1502B7F0(&table, 1, 0x1D)`: one index, so the outer record itself is
the file. That record has flag nibble 8 (final record, not compressed), so
`func_1502B350` returns the 144 stored bytes unchanged.

| Instruction | Meaning |
| --- | --- |
| `0x151EEF2C` `srl t5, v0, 1` | entry count is the byte size divided by two |
| `0x151EEF34` `sltu at, t4, t5` | the requested slot must be below that count |
| `0x151EEF44..50` `sll t8, t7, 1` / `lhu t2, 0(t9)` | unsigned big-endian halfword at `slot * 2` |
| `0x151EEF58` `sw t2, D_8009013C` | the value becomes the sprite descriptor's resource word |
| `0x151EEF8C` `beqz t3` | zero draws nothing |

`D_8009013C` is a `TextureSource` (`image.id` 0, width 64, height 22, RGBA,
16-bit; 12 bytes pinned). It is passed to `func_151ED430`, which hands
`image.id` to the flat texture loader `func_1510D0EC`. The slot is
`D_800BE3F8[selection - 3].status` in `func_151EC3E8`.

Source: `{"format": "texture-id-table-native-v1", "texture_ids": [...]}` with
72 entries, each `null` (stored zero, no picture) or a flat texture ID
`1..65535`. The ROM table holds 48 IDs between 2998 and 3042 and 24 empty
slots. Cross-check (not needed for the byte proof): every ID names an existing
flat stream whose decoded size (5,632 or 8,064 bytes) covers at least one
64x22 RGBA16 tile.

| Consumer | Size | SHA-1 |
| --- | ---: | --- |
| `0x151EEBE8` | 1,032 | `f8676c822d3695673ae88d749ec84129bed293dd` |
| `0x151ED430` | 1,244 | `900522a88e522f04c6834172be22b92ee7cfe7cd` |
| `0x1502B7F0` | 240 | `8f37332e9c2598c7a996b8d1e0c5d9ea82f44cfd` |
| `0x1502B350` | 344 | `d789fbbc29db59a4ea107ebe753587f3774b8d51` |
| `0x1502AC88` | 636 | `24f02469c9605e212ed65a4c75b216d50ef8577e` |
| data `0x8009013C` | 12 | `42b1a0b0b6f53643bbd879483da984853bdba6d4` |

## Bank 0D: backdrop tile formats

`func_15000AD0` (`src/game/levels/level_geometry.c`, matched) handles scene header
backdrop mode 4: it loads `[0x0D, selection]` into `D_800DBE80`
(`0x15000BE4`) and preloads 360 (`0x168`) tile textures
`*D_800891BC[selection] + i`. `func_1511172C` (`src/game/rendering/sky_render.c`,
`0x15111834`) reloads it when the selection changes. Each of the seven entries
decodes to exactly 360 bytes.

`func_15111AF4` draws the faces and calls the tile draw `func_15110CFC`
(same file, matched) at `0x151122E8`:

| Instructions | Meaning |
| --- | --- |
| `0x15111B10..48` | copies five two-row tables from `D_800891EC`, `F0`, `F4`, `F8`, `FC` to the stack and passes their addresses |
| `0x151121B8..C4` | face descriptor `D_800A2DA0 + face * 16`; halfwords 0 and 2 (both 360) are the face extents |
| `0x15112208..24` | texture base `D_800891BC[selection][face]`, with face 5 reusing base 0 |
| `0x15112244`, `0x1511226C` | tile steps 60 and 30: six columns of twelve tiles, 72 per face |
| `0x15111168..98` (callee) | rows `s6 = extent / 30`; texture ID `base + column * s6 + row`, loaded by `func_1510D0EC` at `0x15111204` |
| `0x15111308..38` | `a3 = face * (extent / 60) * s6`, i.e. `face * 72` |
| `0x15111460..80` | `lbu` at `D_800DBE80 + column * s6 + row + a3`; the byte is kept beside the tile's texture address |
| `0x151114F0..1511150C` | load-block texel count `((increment[b] + 0x800) >> shift[b]) - 1` |
| `0x15111540..64` | palette image at `texture + palette_offset[b]` (signed halfword table) |
| `0x15111580..A4` | palette load of `palette_last[b]` + 1 colours |
| `0x151115B4..E4` | texture state for render tile `tile[b] & 7` |

The stored byte `b` therefore indexes two-row tables and has no other use.
The pinned table rows are:

| `b` | increment | shift | palette offset | palette last | render tile | Source name |
| ---: | ---: | ---: | ---: | ---: | ---: | --- |
| 0 | 1 | 1 | `0x800` | `0xFF` | 0 | `ci8` (64x32 at 8 bits, 256 colours) |
| 1 | 4 | 2 | `0x400` | `0x0F` | 1 | `ci4` (64x32 at 4 bits, 16 colours) |

Source: `{"format": "backdrop-tile-formats-native-v1", "sets": [{"format": …,
"faces": [[72 names] x 5]} x 7]}`; a tile's stored index is
`face * 72 + column * 12 + row`. Anything but `"ci8"`/`"ci4"`, five faces and
72 tiles is rejected, as is a decoded byte above 1.

Independent cross-check in `verify.py`: for all 7 x 360 = **2,520 tiles**, the
decoded flat texture `D_800891BC[set][face] + tile` is 2,560 bytes
(`0x800 + 256 * 2`) exactly when the tile is `ci8` and 1,056 bytes
(`0x400 + 16 * 2`) exactly when it is `ci4`. There is no exception.

Each entry is one RZIP stream (flags 1; the seventh 9): a big-endian decoded
size and raw DEFLATE. The codec compresses with the repository's own bounded
encoder (`scripts/rzip_bounded.encode_payload`, level-6 profile, the encoder
of [independent DEFLATE](us_independent_deflate.md)); it reproduces all seven
streams (41, 45, 45, 55, 67, 54 and 65 stored bytes). No host zlib compressor
is involved; `verify.py` additionally confirms that host zlib level 6 gives
the same seven streams. There is no per-stream parameter.

| Consumer | Size | SHA-1 |
| --- | ---: | --- |
| `0x15000AD0` | 2,448 | `db3541668e93174079730bedd448192d4399922e` |
| `0x1511172C` | 300 | `b2e93c0fb4b589feb565a7fdd994dd78dabfe57e` |
| `0x15110CFC` | 2,608 | `f3d22f64b51dfd1af115da76d4eb67b9980952f2` |
| `0x15111AF4` | 2,604 | `cffa240084a658ffeee1215fd6498746e5bd0b22` |
| data `0x80089130` (face bases) | 140 | `c6d5a892863c0ffc4e1ebeaa70b13c573be8438d` |
| data `0x800891BC` (set pointers) | 28 | `96b64589f6f4d3a019e26d1f78e05bdb7c3f3f22` |
| data `0x800891EC` (texel tables) | 20 | `766533740743bab738917ba067427a19a6ebcd4b` |

## Bank 0A outer directory

The 232 bytes at the start of bank `0A` are 29 native directory records. They
use the accepted [directory codec](us_asset_directory_reconstruction.md)
unchanged: relative offset, low 28-bit stored size, four flag bits; first
offset equals the table length; 28 records have flags 0 and the last has 8.
The 29 payloads (already credited, [bank 0A animations](us_animation_bank_0a.md))
tile the bank with no gap, which the generator requires.

Limit, unchanged from the accepted bank-0A record: no call site loads bank
`0x0A` with a literal index, so this is native-format reconstruction through
the generic loader `func_1502AC88`/`func_1502B5C8`, at the same evidence level
as the bank's accepted payload and as the other credited directories. It does
not show that the bank is reached during gameplay.

This supersedes one statement of the accepted record: the 232-byte directory
no longer "stays in raw backing and receives no new credit". The production
route is the accepted `bank-index` family (`scripts/bank_index_inputs.py`,
[bank indexes](us_bank_indexes.md)) with bank `0A` added; the bank has no
alignment span because its 29 payloads tile it.

## Flat archive gap

The extent of the gap is **`bank_table - flat_end`**, and both terms are fixed
by native code:

- **`flat_end = 0xAB1941`.** `func_15003570` (matched C in
  `src/game/levels/level_model_and_collision.c`; its ROM bytes are pinned by SHA-1 below) walks the
  flat archive: it starts at `D_1A37E0` (`lui`/`addiu` at
  `0x150035A4`/`0x150035B8`) and advances by one unsigned halfword of
  `D_80091D20` per ID (`0x15003608`, `0x15003638`) until its output pointer
  reaches `D_800BC444`, 7,762 (`0x1E52`) IDs after `D_800B87A0`. The matched
  `func_1510D374` (`src/game/system/flat_asset_cache_and_tint.c`) computes flat ROM addresses with
  the same sum. The 7,762 sizes sum to 9,494,881, so the last stream ends at
  `0xAB1941`; that stream (ID 7761, 1,529 bytes) decodes with exactly its
  native size consumed (`verify.py` checks this).
- **`bank_table = 0xAB1950`.** Every indexed lookup starts at `D_AB1950`
  (`0x1502B60C`/`0x1502B610` in the matched `func_1502B5C8`,
  `src/game/system/asset_directory.c`).

So the object is 15 bytes long by code on both sides, and no reader addresses
any of them. The generator emits `bank_table - flat_end` zero bytes. **The
sixteen-byte modulus is only a consistency check**: the generator fails unless
that extent equals `(-flat_end) % 16`, which holds here and agrees with the
font, GAME archive, flat archive and bank table all starting on sixteen-byte
boundaries. It is not what proves the extent. No fill value or length is an
input.

Typed input, read from disk by the build and hashed into its receipt:
`build/assets/small-storage/us/flat-gap/layout.json` with `format`,
`flat_start`, `bank_table`, `alignment` (must be 16) and `compressed_sizes`
(7,762 unsigned halfwords, the values `func_15003570` adds), beside a
`manifest.json` that pins the reviewed extent, the output hash and the
consumers. The gap bytes come only from that file: a missing `layout.json`
is an error and is not regenerated, an edited one is hashed as it is on disk,
and it is refused unless the generated gap is the reviewed one
(`run_builder.py` demonstrates this in an isolated root). As in every other
family, the authenticated ROM supplies the reviewed contract the manifest is
compared with (extent, output hash, consumer pins) and the initial content of
a directory that does not exist yet; it does not supply the bytes of a build.
Because the gap depends on the sizes only through their sum, an edit that
keeps the sum is accepted; the size table itself remains GAME data.

| Consumer | Size | SHA-1 |
| --- | ---: | --- |
| `0x15003570` | 248 | `6b1a9bab443e9f59aa6330ae36ea2aca671aaa85` |
| `0x1502B5C8` | 244 | `9c411ce6bf78e69583215fa8484bfd0f137edc72` |
| data `0x80091D20` (sizes) | 15,524 | `0d0516a99d8b0a4e5f55f2206021f168eda42b24` |

## Bank 09 alignment around entry 447

**Bank 18, same ruling:** the morph target (785 bytes) is rebuilt as the unit
`morph-target/bank18` by `scripts/morph_target_codec.py` and
`scripts/morph_target_inputs.py`, a child input layer of `asset_bank_18` like the
camera tracks. `morph-target/target.json` holds 232 vertices: `position`, three
signed halfwords that `func_1509093C` reads at record offsets 0, 2 and 4, and
`unconsumed_color`, record bytes 6-9, which no code reads from this asset. Their
purpose is unknown; they equal the vertex colours of model `[9, 0xB9]` in all 232
records, which `verify_binding` checks against the ROM on every build. The
manifest states both facts. Zlib level 6 reproduces the stream. With the credited
directory (8 bytes) and alignment (7), `asset_bank_18` is rebuilt whole.

**Update, maintainer ruling of 2026-12-23** ([record](us_unreconstructed_storage.md)):
entry 447 itself is now rebuilt and credited. `small_storage_build` reads
`bank09-entry447/points.json` (54 typed emission points in the record format of
entries 432-452), encodes them with `model_aux_build.encode_point_records` and the
repository's level-6 DEFLATE encoder, and generates the alignment around the
stream; the unit, renamed `assets/emission-points/01259454`, covers the whole
748-byte object. No selector names entry 447 (`D_800AB140` lists 432-452 without it) and
no reader was found; the manifest's `status` says so. The text below describes
the earlier alignment-only contract.

The raw object `models/raw/01259454` holds bank-09 entry 447 (738 bytes,
uncredited) with four zero bytes before and six after. Both gaps are exactly
the spans `bank_index_inputs.alignment_spans` derives from the credited
bank-09 directory: advance from the previous payload end by
`(-absolute_cursor) % 8` and require the next nonempty entry to start there.
The entry payload stays preserved, uncredited backing.

This is an explicit change of scope against the accepted
[model alignment](us_model_alignment.md) record, which says "larger or mixed
raw objects remain excluded even when some of their bytes satisfy this rule".
The later [bank index](us_bank_indexes.md) batch already credits minimum
alignment inside objects that keep uncredited backing (banks `0D`, `0E`, `11`,
`18` and others), and the two spans here are two of the 426 spans its
`bank_index_inputs.alignment_spans` derives from the credited bank-09
directory. The exclusion is lifted for these two spans of this one object
only; `rom_ranges` keep `0x1259458..0x125973A` (entry 447) out of the credit.

## Pre-integration validation (lane)

`verify.py` recovers the inputs, rereads only the JSON, re-encodes and
recompresses, and compares all 12 spans with the ROM: 773 of 773 bytes equal.
`audit.py` changed 10,444 typed scalars one at a time (2,520 tile formats, 72
table slots, 87 directory fields, 7,765 flat layout values); every change
altered the fresh output or was rejected, and all 40 mutations at the
endpoints of the pinned code and data spans were rejected. The 21 focused unit
tests passed on host Python. `run_builder.py` runs the draft build module in an
isolated root: three parts, 169 credited bytes, a receipt in which every part
(the flat gap included) lists hashed input files, and refusal of an edited or
missing `layout.json`. An adversarial review rebuilt the accepted spans with
an independent stdlib-only encoder.

## Acceptance

Tested on branch `claude/matching-round-43` on the batch small-lanes tree
(scene cylinder terminators, the bank-08/12/19/17 tables, the bank-04
unreferenced normal models and the small storage remainders, integrated
together) just before this acceptance text was added; the committed code
differs from the tested tree only by a trailing blank line removed from
`scripts/sequence_table_codec.py`. US ROM SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`:

- `./conker build --assets`: `build/us/conker.us.z64: OK`, byte-identical
  US ROM (216 s), with every new or changed builder run by Make;
- `./conker objdiff report`: 0 compile errors; Data matched 64,388,070 ->
  64,396,142 of 65,120,512 (+8,072 for the batch; total unchanged), report
  SHA-256 `b25f694f19f101131943e39e83d54d21f739189421a4fe3d3fa23e6e6a16eaf1`;
- `./conker progress check` valid; `git diff --check` (cr-at-eol) clean;
- focused Docker tests: `test_[ab]*.py` 303, `test_objdiff*.py` 228
  (1 skipped), `test_[rs]*.py` 328 and the new modules' tests pass. The full
  Docker suite was not run.

`assets/asset_raw_1d` (144), `assets/assets_flat_gap` (15), `assets/entry-alignment/01259454` (10; since 2026-12-23 `assets/emission-points/01259454`, 748), `assets/backdrop-tiles/bank0D` (372) and `assets/bank-index/bank0A` (232) fully matched, 773 bytes; the `bank1D`, `bank0D`, `bank0A` and `flat-alignment` remainder units are gone, `bank09` is 738 bytes and `bank18` stays at 785.
