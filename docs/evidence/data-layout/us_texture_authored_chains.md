# US mip chains with authored reduced levels (indexed, and one RGBA16 chain)

Evidence record for `scripts/texture_authored_chains.py` (round 44, lane
`flat-ref2`, follow-up to maintainer RULING 6 of 2026-12-21). US ROM SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`. Runtime resource IDs include the
empty slots 1767 and 1768; physical stream ordinals do not. Scratch scripts
named without a repository path live in
`build/us/manual-attempts/round-44/flat-ref2/ruled/` and are not committed.

Seven flat RZIP entries, **6,325 stored bytes** (9,696 decoded), are rebuilt
from 25 PNGs, one indexed PNG per mip level. All seven are zlib level-9
streams; none is a GNU gzip stream, so no pinned-container confirmation is
needed beyond the normal build.

**Extended 2026-12-23:** ten more chains (10,189 stored bytes), 1971 among
them, qualify because the stored rows of level 0 measure its width; see the
[row pitch record](us_texture_row_pitch.md). The text below describes the first
seven.

## Rows of the ruling of 2026-12-24

The maintainer approved two more chains, 1,064 stored bytes. Each basis is new
and covers the named resource only.

**1706** (638 bytes, zlib): CI8 32x16, 16x8 and 8x4 with one shared palette.
Its size admits three level tables (32x16, 64x8, 128x4) and `row_pitch` refuses
level 0 (12 of 16 rows, 0.599). The geometry basis is *near-twin of credited
1707*: 1707 is consumer-proven (`model-storage`) with this level table, and the
two pictures, a row of teeth with one yellow tooth, have the same colour in place at 430
of 512, 106 of 128 and 26 of 32 texels. Moving the twin by one texel gives fewer at
every level. `TWIN_FORCED` holds the counts; `load` needs the contract of 1707 and
compares its level table. This reverses the "1706 stays raw" of the row pitch record.

**890** (426 bytes, GNU gzip level 9): RGBA16, one PNG per level, 32, 16, 8, 4 and
2 texels wide, then 16 zero alignment bytes. All levels show the same blue-grey
corner frame. RULING 6 covered CI4 and CI8; the ruling extends it to this resource
(`RGBA16_CHAINS`), and `FORMATS` is unchanged. Level 0 passes `row_pitch` unchanged
(30 of 32 rows, 0.982). At levels 1-3 the declared width also measures best: 16 of
16, 8 of 8 and 4 of 4 rows. The SDK filter does not reproduce the reduced
levels. A sixth 1x1 level would be all zero and cannot be told from the alignment;
no byte depends on it. No consumer is known.

## Credit ruling (maintainer, RULING 6, 2026-12-21)

The eight chains of the flat-ref2 ruling request Q1 may be credited as
authored levels, each level its own authored PNG, provided the level table is
forced by the payload size and level 0 is coherent; the CI4 chains must still
pass the landed CI4 TLUT-order test. Seven qualify. **1971 (1,134 bytes) is
left out**: its size admits four CI8 chains (32x32, 64x16, 128x8 and 256x4,
three levels each) and no descriptor names it, so its level table is fixed only
by a box-coherence measurement, not by its size.

## The reduced levels are authored data

No level below level 0 regenerates. The landed SDK generator
(`texture_mip_chain.generate`, the `guLoadTextureBlockMipMap` model that
reproduces the `mip-chain-storage` family) differs from the stored reduced
levels in 27-79% of their bytes (3101 lowest, 4361 highest), and none of 36
simple alternatives tried in round 44 on 1691, 3101, 4599 and 7735 (and 1971)
(2x2 box or corner pick, floor or round, squared or absolute palette distance,
three alpha weights) reproduces them; the best reached 74-93% of texels. The lower levels
are therefore authored data that no filter tried reproduces. The module never
derives one level from another: `load` raises if a listed chain does regenerate
under its layout (it would belong to `mip-chain-storage`), and the build reads
every level from its own PNG.

## Admission

Admission is by the table `CHAINS`; `load` raises when a listed row fails.

| Resource | Stored bytes | Format | Level 0 | Levels | Format fixed by | Level table fixed by |
| ---: | ---: | --- | --- | ---: | --- | --- |
| 1691 | 659 | CI8 | 32x32 | 4 | 256-word TLUT whose 227 unused slots hold one filler | size plus zero padding: within 0- or 64-byte alignment the only indexed chain of 1,888 bytes |
| 4361 | 1,421 | CI8 | 32x32 | 4 | TLUT filler (131 unused slots) | size plus zero padding (as 1691); descriptor 40/18 declares 32x32 |
| 4599 | 881 | CI8 | 16x32 | 3 | TLUT filler (81 unused slots) | size + descriptor 62/4 (16x32): seven CI8 chains have 1,216 bytes, one has level 0 16x32 |
| 7717 | 937 | CI8 | 16x32 | 3 | TLUT filler (65 unused slots) | size + descriptor 62/3 (16x32), as 4599 |
| 7732 | 1,063 | CI4 | 32x64 | 4 | landed CI4 TLUT-order test: 0 of 999 permuted orders at or below the stored order (stored 7,050, smallest permuted 19,477) | size: the only indexed chain of 1,504 bytes at every alignment tried; descriptors 1-4/6 declare 32x64 |
| 7735 | 1,032 | CI4 | 32x64 | 4 | TLUT-order test 0 of 999 (6,424 vs 19,476) | size, as 7732; descriptors 1-4/5 declare 32x64 |
| 3101 | 332 | CI4 | 16x32 | 3 | TLUT-order test 0 of 999 (1,880 vs 5,226) | size + descriptors 0-4/22 (16x32): three CI4 chains have 480 bytes, one has level 0 16x32 |

How the rules work:

- **Format.** CI8 versus CI4 is the trailing palette: a CI8 row needs the
  landed coupling rule `unused-slots-share-one-filler` over the indices of all
  levels (256-word TLUT, func_1510CE60 mode bit 0); a CI4 row needs the landed
  `texture_indexed_sources.tlut_order` permutation test, unchanged, with the
  landed box statistic (`box_terms`, `box_difference`) over all levels
  (16-word TLUT, mode bit 1). No CI8 chain has a CI4 row's size and no CI4
  chain has a CI8 row's size. Non-indexed layouts do fit the CI4 sizes (I4/IA4
  32x64 five levels, I8/IA8 16x64 five levels for 1,504 bytes); the TLUT-order
  test is what excludes them: the last 32 bytes are a palette ordered by these
  indices, which no texel format has.
- **Level table.** `size_forced` enumerates every layout of the row's format:
  level-0 sides 4-256 (powers of two), one to six levels, every level stored
  on whole 8-byte TMEM lines, with and without 64-byte zero alignment. Exactly
  one must have the payload size, restricted to the declared level-0 size where
  a bank-01 descriptor names the resource. The descriptors are re-checked at
  load time through `texture_referenced_sources.declared`.
- **Forced by size plus zero padding content.** "Size alone" holds only within
  the module's alignment set (none or 64 bytes). The independent reviewer
  enumerated CI4 and CI8 layouts with sides 1-512, one to nine levels, padded
  and unpadded rows and 0-, 8-, 16-, 32- and 64-byte alignment: only 7732 and
  7735 have one table at every alignment (CI4 32x64, four levels). Under 16- or
  32-byte alignment 1691 and 4361 also fit CI8 64x16 and 128x8 tables, and 4599
  and 7717 fit alternatives to 16x32 with three levels, but each of those needs
  zero alignment bytes that are nonzero in the payload; 3101 also fits CI4 4x32
  and 8x32 by size, which would leave 494 and 331 nonzero texels in row padding
  (zero at 16x32). So every committed level table is forced by the payload size
  plus zero padding/alignment content, independent of the descriptors; the
  descriptors corroborate the dimensions, and no consumer is known to use them
  as such.
- **Row padding.** Texels in the TMEM line padding of the small levels are
  index 0 in every row (checked; stored as ordinary index-0 texels in the
  16-texel-wide level PNGs, as in `model-storage` and the landed CI4 chains).
- **Scope.** Only the seven table rows are considered. Forged rows raise:
  1971 (size admits four chains), 1692, 2987, 7733 and 4213 (no forced level
  table), a forged level count, a forged level-0 size and a forged format
  (level table not forced), and a descriptor of another resource (descriptor
  check).

## Image review

Every level of every chain was rendered at level-0 size
(`review/levels.png`, scratch). Level 0 is coherent in all seven, and each
lower level is a plausible reduction of the level above:

| Resource | Level 0 | Lower levels |
| ---: | --- | --- |
| 1691 | white bone-shaped bar, the artwork of CI8 1690 | smaller, softer copies |
| 4361 | yellow ring around a star emblem on green | the emblem blurs to olive by level 3 |
| 4599 | flame or fang tip, light core, transparent ground | narrower copies |
| 7717 | curved flame with a red root | coarser copies |
| 7732 | blue padded jacket with an orange hem (as CI8 7733/7736) | coarser copies |
| 7735 | the mirror-side jacket | coarser copies |
| 3101 | dark blue shape with pale stripes over a yellow base | coarser copies |

## Representation and compression

The existing layered bundle of the texture family (manifest schema 2): one
indexed PNG per level (`<ordinal>.level-N.ci8.png` or `.ci4.png`), all
carrying the same palette, as for `model-storage` and the landed CI4 chains.
No new schema. `texture_build.packed_texture` decodes the level PNGs,
concatenates them with the shared palette and compresses with `zlib`
(level 9, raw, window 15, memLevel 8). No original compressed byte is read
and no generator is called.

## Limits

- No consumer is claimed. For 7732, 7735 and 3101 the descriptor-selected
  material of models 0-4 reads a 2,560-byte CI8 image, so that consumer does
  not describe these payloads; their credit rests on RULING 6 and the storage
  evidence alone.
- The authored levels cannot be checked against level 0 beyond the image
  review; any change to them rebuilds as long as the PNGs stay valid.
- 1692 (RULING_REQUEST Q2) stayed unreconstructed here; it is credited as a single IA4
  image since 2026-12-25 ([record](us_texture_row_pitch.md#flat-1692-ruling-of-2026-12-25)).

## Validation (research step, host)

- `verify.py --production`: the current catalog (7,519 extended contracts at
  `d1f2e562`) classifies none of the seven; the module returns all seven; inputs
  written by `texture_build.initialize_inputs`, re-read, recompressed and
  compared: 7 spans, 6,325 bytes equal the ROM; the production packer agrees.
- Patched dry tree (`git archive HEAD` + the three patches): `texture_build.reviewed_textures`
  selects 7,654 textures, among them the seven as schema-2 bundles;
  `tests.test_texture_catalog` and `tests.test_texture_authored_chains` pass
  (10 tests).
- `run_tests.py`: 7 tests pass, including forged rows and a scrambled CI4
  palette that fails the order test.
