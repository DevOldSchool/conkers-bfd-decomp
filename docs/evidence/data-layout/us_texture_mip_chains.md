# US flat textures stored as regenerable SDK mip chains

ROM SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Round-43 lane `flat-mip`,
reviewed twice (adversarial review, round-43 scratch evidence, not committed).
Implementation: `scripts/texture_mip_chain.py`, appended to the final module
loop of `texture_catalog.load_extended` after every consumer-derived module;
tests: `tests/test_texture_mip_chain.py`.

**Forty-nine flat RZIP entries (56,395 stored bytes, 92,384 decoded bytes, 21
ROM spans) are integrated** as ordinary `flat/textures/NNNN` units of the
texture family (family `mip-chain-storage`, report family `textures`). Each is
rebuilt from its level PNGs (one per stored level, 244 PNGs), its TLUT where
the format has one, and fresh zlib level-9 compression
(`rzip_pack.encode_rzip_chunk`).

Seven further entries of the reviewed family (IDs 273, 375, 395, 400, 507, 630,
661; layout `i8-32x32-5`; 3,815 bytes) were **not integrated in round 43**:
their streams need the GNU gzip -9 encoder and had been reproduced only by a
host emulation during the review. Round 44 batch 4 integrates them (below).

Round 44 (lane `flat-native2`) admits one I8 chain of the same layout:
runtime 305 (physical 0305, ROM `0x21C52E..0x21C74E`, 544 stored bytes, a
white serif "H"; levels 1-4 regenerate exactly from level 0, the
`ia8-32x32-5` reading does not). Its stream is GNU gzip class; in the pinned
toolchain container `rzip_gzip.encode_payload(payload, 9)` (GNU gzip 1.12)
returned the 544 stored bytes exactly, so it is listed in `RESOURCES` with
encoder `gzip` and credited under the same ruling.

Round 44 batch 4 ran the same two checks on the seven held entries: the
landed generator regenerates every level of each from level 0 with
`i8-32x32-5` as the only regenerating layout, and in the pinned toolchain
container `rzip_gzip.encode_payload(payload, 9)` (GNU gzip 1.12) returns each
stored stream exactly (273: 548 bytes, 375: 577, 395: 600, 400: 517, 507: 588,
630: 449, 661: 536). All seven are listed in `RESOURCES` with encoder `gzip`
and credited under the same ruling (3,815 stored, 9,856 decoded bytes, 35
level PNGs).

Round 44 batch 6 (lane `flat-rest`) adds seven entries, 8,855 stored bytes,
under the unchanged admission rule (exact regeneration from level 0 and the
TLUT, `regenerating_layouts == [layout]`, non-constant level 0):

- five entries on landed layouts: 7689, 7690, 7691 and 7693 (`ci8-32x32-5`)
  and 4523 (`ci4-64x32-5`), 7,392 bytes. Round-43 `flat-mip` had listed all
  five as exact-kernel candidates outside its lane. 7690 and 4523 are GNU gzip
  streams, the other three zlib.
- two entries on two new level tables, 1,463 bytes: 615 (`ci8-32x16-4`,
  64-byte alignment) and 7699 (`ci8-16x16-4`, no alignment). Each table has
  three consumer-proven model-storage siblings that the generator regenerates
  exactly and uniquely (see the calibration table and Admitted resources).
  Both streams are zlib.

## Credit ruling (maintainer, 2026-12-20)

A flat texture that rebuilds byte-exact from a PNG plus manifest under a
reviewed format contract earns credit even when no game consumer is located
(precedent: `hud_additional_artwork`). All round-43 flat lanes are treated
alike. Under this ruling the 49 entries, the eight later `i8-32x32-5`
chains and the seven round-44 batch-6 chains are credited; the contract scope stays
`complete-regenerable-mip-storage; no-display-list-consumer-or-runtime-activation-claim`.

None of the entries is named by a display list, descriptor or table that
this lane or the region survey could find. The contract therefore rests on a
public format specification and on bit-exact regeneration, not on a consumer,
and it claims stored texture data only.

Two further families of the first submission (CI8 44x44 on 48-byte lines, 4
entries; statistically box-reduced CI8 chains, 6 entries) were rejected by the
review and are **not admitted**. They are not part of this record.

## Storage unit and native loader

Every span is a run of whole entries of the flat RZIP stream
(`0x1A37E0..0xAB1941`). `func_1510D0EC`
(`asm/nonmatchings/game_139FC0/func_1510D0EC.s`) resolves a runtime resource ID
through the halfword size table `D_80091D20` (load at
`0x1510D15C..0x1510D164`) and decompresses the entry. The display-list
relocator `func_1510CE60` (`asm/nonmatchings/game_139FC0/func_1510CE60.s`)
calls it at `0x1510CF4C` for the low 22 bits of an `FD` image word and applies
the mode bits: mode bit 0 selects `payload_end - 0x200` (`0x1510CFBC`,
`0x1510CFDC`), mode bit 1 selects `payload_end - 0x20` (`0x1510CFE8`,
`0x1510CFF8`). That is the game's rule for where a CI8 or CI4 TLUT lives in a
flat payload, and it is the TLUT position this family uses.

Two of the admitted entries are provably decompressed at run time: IDs 7185 and 7671
lie inside the 360-entry preload ranges of groups 5 and 2 that `func_15000AD0`
(`src/game/levels/level_geometry.c`) walks through `func_1510D0EC`. A preload names
no format, so this adds no layout evidence.

## Consumer search (negative)

No consumer was found for any lane entry. Besides the region survey's census
(image commands in banks 01/03/04/09, character
descriptors, CPU descriptors and frame arrays, code immediates, tiled-view
bases, HUD tables), this lane scanned GAME code and data and every entry of
every non-audio bank for `FD` image words carrying a lane ID (any byte
alignment) and for big-endian `u16`/`u32` runs of adjacent lane IDs. The only
hits were ascending halfword runs in bank-04 entries 4 and 28 (for example
1093..1125 at segment-0 offset `0x7E98`). They are the vertex-index lists of
the vertex-colour animation table that `parse_vertex_color_animation` decodes
for `func_151739B0`, not texture IDs.

Many entries continue ID runs of display-list-proven textures of the same
layout and artwork set (1112-1115 precede 1116-1119 of model `[4,35,0]`;
1484-1495 precede 1496-1499 of `[4,38,0]`; 1882-1885 precede 1886-1889 of
`[4,64,0]`). ID 861 has the same 1,408 payload bytes as rebuilt ID 862
(`[4,4,27]`, material run 0). These are context, not proof.

## Format specification

The vendored SDK source `lib/ultralib/src/gu/loadtextureblockmipmap.c` (SHA-1
`f522c4eaec3727c014ce5387b31113da499de681`) defines the TMEM image that
`guLoadTextureBlockMipMap` builds and loads with one LoadBlock and one SetTile
per level:

| Property | SDK source | Codec (`texture_mip_chain.py`) |
| --- | --- | --- |
| Level 0 copied on 8-byte TMEM lines, byte index `b ^ ((h & 1) << 2)` on odd rows, trailing line bytes zero | lines 162-165, 191-198 | `swap_odd_rows`, `levels` |
| Level `n` starts where level `n-1` ends; its line is the visible width rounded up to 8 bytes | lines 247, 268 | `levels` |
| Each texel filters the 3x3 neighbourhood of previous-level texel `(2s, 2t)` with weights 1-2-1 / 2-4-2 / 1-2-1 | lines 331-340, 589-607 | `KERNEL`, `reduce_colours` |
| Result `(int)(x / 16.0 + 0.5)` per channel | lines 367-370 | `(value + 8) >> 4` |
| Filter edges clamp or wrap per axis (`cfs`, `cft`) | lines 298-321 | `cfs = 1`, `cft = 0` |
| Odd output rows use the same word swap (`trip`) | line 291 | `pack_texels` |
| Per-format channels: RGBA 5/5/5/1, IA8 4/4, I8 8 | lines 82-117 | `CHANNELS` |

`tests/test_texture_mip_chain.py::test_direct_colour_chains_equal_the_sdk_routine`
ports that routine's addressing (`get3x3` bank/row arithmetic, `trip`, the nine
sample order and weights) independently and checks byte equality with the codec
for RGBA16, IA8 and I8. The reviewer wrote a second literal port from the C
; it regenerates all 12 direct-colour entries byte for
byte with `cfs=1`, `cft=0`, five levels and zero fill to 64 bytes, and the
other three clamp/wrap combinations miss by 2-69 bytes.

Three properties are fitted to the ROM rather than specified by the SDK. They
are recorded as such:

- **Indexed formats: filter through the TLUT.** The SDK filters colour indices
  as plain numbers (lines 387-409). The ROM payloads instead filter the
  RGBA5551 colours of the TLUT entries and store the first TLUT index with the
  least squared distance. Under the SDK's numeric rule 0 of the 242 proven CI
  siblings that regenerate (see calibration) and 0 of the 44 lane CI entries
  regenerate.
- **Alpha weight of the nearest-colour rule.** The distance is
  `dR^2 + dG^2 + dB^2 + w * dA^2` on 5/5/5/1 channels and the codec uses
  `w = 961` (alpha on the 0..31 scale). This constant is **sibling-fitted and is
  not constrained by the lane entries**: none of the 44 lane CI chains uses TLUT
  entries of both alpha values in level 0, so every weight, including 0,
  regenerates all 44. On the 242 proven CI siblings the tested weights 199, 200,
  400, 961 and 10^6 regenerate all of them; weight 150 leaves one failing
  (ID 3298, which needs at least 165), weight 100 three, weight 0 eleven
  Any weight in the passing range
  yields the same bytes for every admitted resource.
- **Level count and alignment.** Stored chains stop at the level whose smaller
  side is two texels (the SDK loop continues to 1x1), and five of the six
  layouts pad the pixel area with zeros to a 64-byte boundary. Both are layout
  fields, not inferred per payload. For the direct-colour entries the SDK's
  sixth 1x1 level would be nonzero and the stored bytes there are zero, so the
  five-level stop is observable.

## Calibration on display-list-proven siblings

`texture_model_storage.layered_contract` already derives the level tables of
the rebuilt CI8, CI4, RGBA16, IA8 and I8 mip textures from their
bank-01/03/04/09 LoadBlock and SetTile chains (418 multi-level contracts in the
review's count over the 6,748-contract catalog; the lane's draft figure of 403
did not reproduce). 251 of those proven tables have
the SDK shape (8-byte lines, levels down to a two-texel side). `recover`
regenerates the complete payload of **247 of the 251** from level 0 and the
TLUT:

| Proven sibling table | Siblings | Bit-exact |
| --- | ---: | ---: |
| CI8 32x32, 5 levels, 64-byte alignment (1,920 bytes) | 92 | 92 |
| CI4 64x32, 5 levels, alignment (1,440) | 51 | 51 |
| RGBA16 32x32, 5 levels, alignment (2,752) | 4 | 4 |
| IA8 32x32, 5 levels, alignment (1,408) | 1 | 1 |
| CI8 16x32, 4 levels, no alignment (1,248) | 1 | 1 |
| CI4 32x64, 5 levels, no alignment (1,536) | 83 | 79 |
| CI4 32x32, 5 levels (784) | 12 | 12 |
| CI8 32x16, 4 levels, alignment (1,216) | 3 | 3 |
| CI8 16x16, 4 levels (880) | 3 | 3 |
| CI4 128x16, 4 levels, alignment (1,440) | 1 | 1 |

**The rule is not universal.** Four SDK-shaped proven siblings do not
regenerate: IDs 1468-1471 (`model-storage`, CI4 32x64, five levels). They were
not investigated further; no layout admitted by this module is CI4 32x64. (The
same generator with a CI4 32x64 five-level layout reproduces levels 1-4 of the
nine CI4 chains of the [indexed source image record](us_texture_indexed_sources.md),
which uses it as an admission guard.) For the five proven
tables that equal an admitted layout the result is 149 of 149 (155 of 155
with the two CI8 tables admitted in round-44 batch 6). The other 152
proven multi-level tables are not SDK-shaped (most stop one level earlier, for
example CI8 32x32 with four levels at 1,888 bytes) and none of them
regenerates; their levels are not a function of level 0 under this filter.

The test is specific per layout. Among all rebuilt flat textures whose payload
size equals one of the six reviewed layouts, it accepts exactly the 149 whose
proven contract is that layout and rejects all 16 layout/payload pairings with
a different proven contract (reproduced by the reviewer from
`texture_catalog.load_extended`).

## Admitted resources

| Layout | Payload | IDs | Entries | Stored bytes | Proven siblings of the same layout |
| --- | ---: | --- | ---: | ---: | ---: |
| `ci8-32x32-5` | 1,920 | 1108-1110, 1120-1123, 1484-1495, 1500, 1782-1785, 1882-1885, 1890, 1891, 2943, 2947, 3305, 3439, 7185 | 35 | 38,692 | 92 |
| `ci4-64x32-5` | 1,440 | 373, 611, 1259, 1453, 1454, 2871, 3395, 7671 | 8 | 10,351 | 51 |
| `rgba16-32x32-5` | 2,752 | 1112-1115 | 4 | 6,002 | 4 |
| `i8-32x32-5` (round 44, GNU gzip, container-confirmed) | 1,408 | 273, 305, 375, 395, 400, 507, 630, 661 | 8 | 4,359 | 0 |
| `ia8-32x32-5` | 1,408 | 861 | 1 | 439 | 1 |
| `ci8-16x32-4` | 1,248 | 3304 | 1 | 911 | 1 |
| `ci8-32x32-5` (round 44 batch 6) | 1,920 | 7689, 7690, 7691, 7693 | 4 | 6,238 | 92 |
| `ci4-64x32-5` (round 44 batch 6) | 1,440 | 4523 | 1 | 1,154 | 51 |
| `ci8-32x16-4` (round 44 batch 6, 64-byte alignment) | 1,216 | 615 | 1 | 1,206 | 3 |
| `ci8-16x16-4` (round 44 batch 6) | 880 | 7699 | 1 | 257 | 3 |

For each entry every derived texel, every line-padding byte and every alignment
byte equals the regenerated byte: 384 generated bytes per payload for the
1,920-, 1,440- and 1,408-byte layouts, 704 for RGBA16 and 224 for
`ci8-16x32-4`, none stored as input. A wrong layout fails by a wide margin:
read as the 1,920-byte alternative CI8 16x64 with three levels the 35 entries
mismatch in 175-305 of 320 derived texels; the I8 entries read as IA8 mismatch
in 114-166 of 340 derived texels and the IA8 entry read as I8 in 135 (the
reviewer's port counts 121-167 and 142 bytes). Exact regeneration
therefore fixes the texel size, the channel split, the level offsets and line
widths, the odd-row swap, the filter edge modes, the stored row order and, for
CI, the TLUT position and its RGBA5551 colour reading.

The reviewer searched a 970-layout space (five formats, sides 8-128, 2-6
levels, aligned or not): 53 of the 56 reviewed entries regenerate under exactly one
layout. The other three (1109, 1785, 1885) also fit a sixth 1x1 level whose
nearest TLUT entry happens to be index 0; that reading yields identical bytes
and is not used, because all 92 proven siblings load five tiles.

Batch 6 (round-44 adversarial review, its own exhaustive search over ci4,
ci8, i8, ia8 and rgba16, sides 4-256, 2-6 levels, aligned or not): each of the
seven new entries is unique among the reviewed `LAYOUTS`. In the exhaustive
search **7691 also regenerates as `ci8-32x32-6` with alignment**, exactly like
the landed 1109, 1785 and 1885: the sixth (1x1) level falls in the eight bytes
that the five-level reading calls zero alignment, and its nearest TLUT index
happens to be 0. The stored bytes, level 0 and the TLUT are identical either
way, so this is not a format alternative; a six-level entry in `LAYOUTS` would
make `storage_contract` refuse all four (the reviewer's forgery confirms it).
No other format or geometry regenerates any of the seven. Derived texels whose
2x2 parent block is not uniform (the texels a regeneration actually tests):
268-322 for 7689-7693, 652 for 4523, all 168 of 615, and 39 of the 84 visible
derived texels of 7699 (the rest are transparent).

The two new level tables:

- `ci8-32x16-4`, aligned: levels 32x16 at 0, 16x8 at 512, 8x4 at 640, stored
  8 (visible 4) x 2 at 672; 16 zero alignment bytes at 688; TLUT at 704
  (1,216 bytes). Siblings 1614 (model 9/262/0), 2336 (model 3/59/0) and 2727
  (model 4/16/12), `model-storage-extended` contracts. 615 is the only one of
  the eight layouts of that payload size that regenerates it; level 0 is a
  grey-blue stone with a green moss edge along the top and right.
- `ci8-16x16-4`: levels 16x16 / 8x8 / 8 (visible 4) x 4 / 8 (visible 2) x 2
  at 0 / 256 / 320 / 352, no alignment; TLUT at 368 (880 bytes). Siblings 1070
  (model 9/369/0), 1651 (model 4/55/0) and 3929 (model 4/2/25), `model-storage`
  complete-declared-TMEM-storage contracts. 7699 is the only layout of that
  size and regenerates exactly. Its **derived bytes are 112** (64 + 32 + 16,
  levels 1-3), covering 84 visible texels, of which **39** have a non-uniform
  parent block. Level 0 has 40 distinct indices and shows a thin white
  diagonal line with a grey parallel line on transparent ground. It is the
  weakest picture of the batch; admission rests on the exact regeneration of
  those 39 non-trivial texels across three levels, not on the picture.

No landed entry has payload size 1,216 or 880, so the two tables cannot change
an earlier admission; the batch-6 verify run confirmed that no tracked
contract is lost or changed. The footing is stronger than the landed
`ci8-16x32-4` (3304), whose stated sibling is a single contract.

`storage_contract` refuses a payload that regenerates under two reviewed
layouts or whose level 0 is constant (a blank image fits any layout).

## Limits

- **No consumer.** The contract types stored data. It claims no runtime
  placement, selector, render mode or appearance.
- **`i8-32x32-5` has no display-list-proven sibling of the same layout**, and
  the bytes alone do not single out intensity. The SDK filters CI8 indices with
  the same arithmetic it uses for I8 (lines 387-409), so a CI8 chain filtered
  by the SDK's numeric rule gives identical bytes (7 of 7). The CI8 reading is excluded only by the absence of a TLUT: the payload
  is exactly 1,392 pixel bytes plus 16 zero alignment bytes with no room for
  one, every one of the 5,563 proven indexed flat contracts carries its TLUT in
  its own payload (0 without), and no proven CI chain
  follows the numeric rule (0 of 242). The catalog holds 132 proven I8
  contracts, four of them multi-level (non-SDK tables). I8 is the reasonable
  reading, not a proven one. The level table equals the proven CI8/IA8 32x32
  tables; IA8 is excluded by exact filtering. The seven batch-4 images are
  capital letters (E, N, O, P, S, T, U); 305 is a serif H.
- **Alpha weight** as stated above: fitted on siblings, unconstrained here.
- **`rgba16-32x32-5`, `ia8-32x32-5` and `ci8-16x32-4`** rest on 4, 1 and 1
  proven siblings of the same layout; their exactness does not depend on the
  sibling count (the direct-colour formats follow the SDK text literally).
- `source_origin: bottom-left` (PNG rows are written bottom-up) is the
  presentation convention of the sibling family, not a proven screen
  orientation.

## Representation and compression

- Integrated path: `texture_mip_chain.load(root, rom, entries, excluded_ids)`
  has the hook signature of the `texture_cpu_*` modules and returns ordinary
  level contracts, so unchanged `texture_build` writes schema-2/3 level bundles
  (`manifest.json` plus one PNG per level; indexed PNGs carry the full TLUT in
  `PLTE`/`tRNS`). The level 1..n PNGs are inputs although the admission proof
  shows they are derived; that is the existing precedent for the 247
  regenerable siblings. A base-image-only representation (level 0 plus a
  manifest, the encoder generating the rest) was verified in the lane but needs
  a new manifest schema and is not integrated.
- The 49 integrated streams are reproduced by `rzip_pack.encode_rzip_chunk`
  (zlib level 9, raw, memLevel 8), the pinned encoder for `zlib` textures.
- The eight `i8-32x32-5` streams need the GNU gzip -9 encoder; no zlib
  level/memLevel/strategy combination reproduces them. The round-43 lane
  reproduced the seven held ones only with a host emulation of GNU gzip; in
  round 44 the pinned GNU gzip 1.12 of the container reproduced each of the
  eight, and `./conker build --assets` re-verifies them.

No decoded payload, compressed stream, token list or patch table is an input.

## Validation

Lane and review (host): all 56 reviewed entries were rebuilt from inputs only
(level bundles and base-image bundles, 60,210 bytes); the review rebuilt them
under a file-open audit hook (no ROM opened), regenerated all 56 with an
independent generator written from the SDK C source, and rejected every
single-byte change in derived, padding and alignment bytes, size changes, a
truncated PNG and manifest edits. A TLUT colour edit changes 27-141 derived
bytes.

Integration (round-43 batch `flat-ci-small+mip`, 49 zlib entries):

- `tests/test_texture_mip_chain.py` (9 tests: independent SDK port, every
  generated byte checked, other layouts, blank images, I8 not admitted,
  `texture_build` level bundles) and the texture and objdiff suites pass.
- `./conker build --assets`: byte-identical US ROM with the 49 units rebuilt
  from inputs.
- `./conker objdiff report`: the 49 units are fully matched `textures` units
  (56,395 bytes); `assets/storage/flat/unreconstructed` dropped by the same
  amount; total Data unchanged.

Integration (round-44 batch 4, the seven held `i8-32x32-5` gzip entries):

- Pinned-container check per ID before wiring (level regeneration from level 0
  with `i8-32x32-5` the only regenerating layout, and GNU gzip 1.12
  `rzip_gzip.encode_payload(payload, 9)` equal to the stored stream): all seven
  pass. `RESOURCES` lists `('i8-32x32-5', (273, 305, 375, 395, 400, 507, 630,
  661))`; seven `flat.yaml` raw rows become texture rows, seven `gzip` encoder
  keys.
- `tests/test_texture_mip_chain.py`: count 50 -> 57, the I8 row is the eight
  IDs, the blank image is refused by each of them, and the I8 fixture is
  admitted by exactly those eight.
- Gates, run once on the batch-4 tree together with the TMEM-structure family:
  `./conker test -p 'test_texture*'` 319 OK, `-p 'test_objdiff*'` 228 OK
  (1 skipped), `-p 'test_asset_build*'` 54 OK; `./conker build --assets`
  byte-identical US ROM (395 s); `./conker objdiff report` 0 compile errors,
  Data matched 64,625,456 -> 64,778,545 / 65,120,512 (+153,089 = 149,274 +
  3,815), total Data unchanged, all 81 new `flat/textures` units fully matched,
  `assets/storage/flat/unreconstructed` 338,362 -> 185,273 bytes;
  `./conker progress check` valid; `git diff --check` clean.
  The seven rebuilt bundles hold five level PNGs each.

Integration (round-44 batch 6, lane `flat-rest`, seven entries):

- `RESOURCES`: `ci8-32x32-5` += 7689, 7690, 7691, 7693; `ci4-64x32-5` += 4523;
  new rows `('ci8-32x16-4', (615,))` and `('ci8-16x16-4', (7699,))`; `LAYOUTS`
  gains the two level tables. No function, guard or check changed.
- Pinned-container check (GNU gzip 1.12, `rzip_gzip.encode_payload(payload,
  9)`) for the two gzip streams, from the ROM payload and from the payload
  rebuilt from the level PNGs: 7690 (1,741 bytes) and 4523 (1,154) equal.
- `tests/test_texture_mip_chain.py`: count 57 -> 64, plus the two new rows and
  their payload sizes (1,216 and 880). `tests/test_texture_flat_rest_additions.py`
  checks that each new entry regenerates under exactly its layout, that the two
  new tables regenerate their six model-storage siblings under exactly that
  table, and that a changed reduced level of 615 is refused.
- Gates, run once on the batch-6 tree with the three round-44 batch-6
  families (27 rows): `./conker test -p 'test_texture*'` 328 OK,
  `-p 'test_objdiff*'` 228 OK (1 skipped), `-p 'test_asset_build*'` 55 OK;
  `./conker build --assets` byte-identical US ROM (291 s), the 27 built bundles
  equal the lane's reviewed bundles; `./conker objdiff report` 0 compile errors,
  Data matched 64,796,972 -> 64,836,795 / 65,120,512 (+39,823), total Data
  unchanged, all 27 new `flat/textures` units fully matched,
  `assets/storage/flat/unreconstructed` 185,273 -> 145,450 bytes;
  `./conker progress check` valid; `git diff --check` clean.
