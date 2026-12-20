# US bank-04 models 5, 8, 32 and 37: declared, unselected zero normal table

Round 43, bank04 lane (revised after review), integrated in batch small-lanes.
ROM: US, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Lane verification
was run on host Python at commit `8e541b4ed25929cb70d6b5ab0023b893d69998c3`;
acceptance is at the end.

Four unmatched bank-04 objects each hold one compressed model bundle and its
index-derived alignment. Together they are **1,520 bytes**: 1,496 stored RZIP
bytes and 24 alignment bytes.

| Raw object (`models04.yaml`) | ROM range | Entry | Stored | Decoded | Alignment |
| --- | --- | ---: | ---: | ---: | ---: |
| `models/raw/00FC1BF3` | `0xFC1BF3..0xFC1D70` | 5 | 374 | 872 | 5 + 2 |
| `models/raw/00FDD7DC` | `0xFDD7DC..0xFDD958` | 8 | 374 | 872 | 4 + 2 |
| `models/raw/01072C32` | `0x1072C32..0x1072DB0` | 32 | 374 | 872 | 6 + 2 |
| `models/raw/010845BF` | `0x10845BF..0x1084738` | 37 | 374 | 872 | 1 + 2 |

The four entries are byte-identical, decoded and stored: one 872-byte bundle
with a single 840-byte primary model (a 25-vertex flat grid, 36 faces). The
earlier duplicate-normal record
(`docs/evidence/data-layout/us_duplicate_model_normals.md`) left models 5, 8,
32, 34 and 37 excluded because their secondary regions have no `DC38000E`
reference. This record covers the four whose region is entirely zero.
**Entry 34 is not covered** (see "Entry 34 stays excluded").

## What blocked the existing codecs

Every part of the model except one 64-byte region already decodes with the
accepted bank-04 codecs.

| Model offset | Size | Content | Accepted type |
| ---: | ---: | --- | --- |
| `0x000` | 40 | ten header words | `header_words` |
| `0x028` | 400 | 25 vertices | `vertices` |
| `0x1B8` | 176 | 22 display-list commands, ending `DF000000 00000000` | `display_commands` |
| `0x268` | 64 | **zero** | (this record) |
| `0x2A8` | 152 | surface header and 36 face words | `surface_header`, `face_words` |
| `0x340` | 8 | zero suffix | `zero_suffix_bytes` |

Header pair 2 (words 2 and 3) is `(0x268, 0x40)`: the model declares the
64-byte region. No command in the display list selects it, so
`model_extended_build` correctly rejected the model
(`extended secondary region lacks normal references`).

## What the claim rests on

The claim rests on **zero content plus an extent the surrounding format
proves**. It does not rest on any meaning of the region's values, because
there are none: all 64 bytes are zero, and the codec rejects any other value.

The extent is fixed twice.

1. **By header pair 2.** `func_150031EC` (bundle loader,
   `src/game/game_305D0.c`, `reference/game/us/asm/3120.s`) relocates header
   `+0x00`, `+0x08` and `+0x10` by the model base for every descriptor. The
   `+0x08` relocation is `0x15003334..0x15003340` (`lw v0,8(s0)`;
   `addu t1,v0,s0`; `sw t1,8(s0)`). For slots 0..3 it stores the relocated
   pointer in `D_800B0E20[slot]` at `0x150033A8..0x150033B8`.
   `func_150039E0` (placed-object setup, `reference/game/us/asm/39E0.s`) copies
   header `+0x08` to runtime object `+0x9C` at `0x150040B4..0x150040BC`, beside
   header `+0x10` to object `+0x44`. So word `+0x08` is a loader-owned pointer
   into the model, and it points at `0x268`.
2. **By the consumed neighbours on both sides.** The region starts where the
   display list ends: `func_150049A4` (`src/game/game_30E90.c`) walks the list
   command by command until the `DF` terminator, which is the eight bytes
   before `0x268`. The region ends where the face table starts: header `+0x10`
   is `0x2A8`, the loader relocates it and, for slot 0 (this model),
   passes it to `func_150039BC`; `0x150450CC` consumes the surface words.
   Nothing else lies between the two.

The size word at header `+0x0C` (`0x40`) has **no located consumer** in the
bank-04 path. The 64-byte extent is therefore taken from the neighbours and
only cross-checked against the size word; the decoder requires both to agree.

The complete original spans are authenticated before any input is accepted:

| Function | Size | SHA-1 |
| --- | ---: | --- |
| `0x150031EC` | 712 | `ed48d58ffb38dab90c140a0d547dbdae13f3225a` |
| `0x150039BC` | 36 | `3158e418c38cbfc95446c9535ecc73bed4bc28ea` |
| `0x150450CC` | 576 | `e6792bb72b55c4d4ff70be77513bc6dd9fc789be` |
| `0x150039E0` | 2,964 | `b7b5ae00e5b5a3c5a0d28ad82582a25479a3bc66` |
| `0x150049A4` | 168 | `3553c164572e61f2f010f2732de33026a22dc4f6` |

The first three are the spans the existing bundle family already pins (loader,
surface-pointer setup, surface-word consumer).

## Why the region is called a normal table

The name is a label taken from the accepted codecs, not a content claim.

- The accepted `extended-model` codec already treats `header[2:4]` as the
  normal-table region. Of the 842 bank-03 models and bank-04 segments, 38 set
  header pair 2. One is the reviewed short table (bank-03 model 66). In the
  other 37 the pair equals `[display list end, 64 x number of vertex loads]`.
  Thirty-one of those select every table with `DC38000E` and are already
  reconstructed as `normal_xy_s8`. The remaining six segments are bank-04
  entries 5, 8, 32, 37 (segment 0, this record) and entry 34 segments 4 and 5.
- **The header law is one-directional.** 135 models select normal tables;
  **103 of them leave header pair 2 zero** (in 102 of those the selected tables
  are still the adjacent 64-byte blocks at the display-list end). So a set
  pair 2 always spans exactly the tables, but most models with tables do not
  set it. Why the exporter set it for 37 models only is unknown.
- A 64-byte table is the 32-slot vertex cache times one signed XY pair, the
  layout the pinned GLideN64 implementation reads at `base + 2 * cache_slot`
  ([F3DEX2CBFD_MoveMem](https://github.com/gonetz/GLideN64/blob/41c7ba273a6c9afb43c0574cf3cf5d139182d070/src/uCodes/F3DEX2CBFD.cpp#L69),
  [gSPLoadCBFDVertexData](https://github.com/gonetz/GLideN64/blob/41c7ba273a6c9afb43c0574cf3cf5d139182d070/src/gSP.cpp#L1344)).
  The model here has one vertex load (`01019032 01000000`, cache slots 0..24),
  so the size law predicts 64 and is only trivially tested by it.
- A zero table is ordinary exporter output: 91 of the 415 selected full tables
  counted by `verify.py` are entirely zero. This model's display list clears
  `G_LIGHTING` (`D9F8FDFF 00000000`).

## Representation

`model_unreferenced_normals.py` adds one segment format,
`unreferenced-normal-model`, inside a bundle format
`model-bundle-unreferenced-normals`. Any other segment of such a bundle would
use the accepted codecs unchanged (these four bundles have none).

Fields of the segment: `primary`, ten `header_words`, `vertices`
(`x, y, z, flag, s, t, r, g, b, a`), `display_commands` (word pairs),
`normal_xy_s8`, `surface_header`, `face_words`, `zero_suffix_bytes`.
`normal_xy_s8` holds one list per vertex load with one `[0, 0]` pair per
loaded cache slot. **Only zero is accepted**: the decoder rejects any nonzero
byte anywhere in a declared table and the encoder rejects any pair that is not
exactly two integer zeros. The table bytes are regenerated as zero.

The decoder also rejects: any `DC38000E` command (such a model belongs to the
accepted codecs), a region that is not directly after the display list or not
exactly one 64-byte table per vertex load, a vertex load outside the 32-slot
cache, nonzero header words 6..8 or a wrong marker, a face table that does not
follow the region or does not cover every face, an unknown surface header, a
nonzero or oversized suffix, and a bundle that contains no such segment.
Encoding re-decodes and requires equality with the source.

Compression is the repository's bounded DEFLATE encoder
(`rzip_bounded.encode_payload`, the one fixed `ENCODER` contract), which
reproduces the stored 374-byte stream exactly from the re-encoded payload. The
24 alignment bytes are the minimal eight-byte gaps derived by
`bank_index_inputs.alignment_spans` from the existing typed bank-04 directory.
No compressed bytes, token sequences, opaque tails or patch tables are inputs.

## Entry 34 stays excluded

`models/raw/0107437E` (`0x107437E..0x1076A50`, 9,938 bytes) also declares
unselected tables, in segments 4 and 5, but they hold 8 and 30 authored
nonzero pairs. No instruction, no selecting command and no public
specification consumes those 76 bytes, so they do not meet the credit standard
and the earlier record's exclusion stands. The codec rejects the bundle
(`unselected normal table is not zero`); `verify.py` checks that it does. The
object stays in `assets/storage/bank04/unreconstructed`.

Two things could change that; neither is claimed here:

- a maintainer ruling that header pair 2 plus the cache-slot law identifies
  normal storage without a selecting command; or
- a located consumer: a reader of placed-object `+0x9C`, or a runtime read
  breakpoint on the two table addresses in scene 34
  (`docs/runtime-tracing.md`).

## Pre-integration verification (lane, host Python)

`build/host-python/bin/python build/us/manual-attempts/round-43/bank04/verify.py`:

- recovers `model.json` for the four entries and the typed bank-04
  `directory.json`, then rebuilds with file opens instrumented: the rebuild
  opens exactly six files, all JSON inputs (four `model.json`,
  `directory.json`, `layout.json`), re-encodes, freshly compresses, regenerates
  alignment and compares the four objects with the ROM:
  **1,520 bytes, 4 spans**;
- checks that the four claimed spans plus the held entry-34 span are exactly
  the lane's unreconstructed ranges in `regions.json`;
- reads the bundle from the ROM without the new codec and checks the layout
  table above: one model, one 25-vertex load, region at the display-list end,
  face table at the region end, 64 zero bytes;
- authenticates the five consumer spans (all ten endpoint mutations fail) and
  the cited instruction words;
- recomputes the population counts above (842, 135, 103, 38, 37, 31, 6);
- checks that 100 nonzero edits of the 50 authored components are all
  rejected, and that 36 face words and 25 vertex X fields each move exactly
  their own decoded bytes;
- checks 18 fail-closed cases, including a nonzero byte at each of the 64
  region offsets and six truncations;
- checks that the codec rejects entry 34;
- runs the draft build module's `reviewed()` on the real checkout and
  `packed_part()` on a scratch input tree for the four parts, and checks that
  an edited model is refused.

`run_tests.py` runs eight draft unit tests (codec and build, including the
report function against synthetic linked objects).

## Limits

- **No consumer.** No located instruction or RSP command reads the region.
  The game never builds a `DC38000E` command: `verify.py` scans the decoded
  GAME code and the main code for any `lui` of `0xDC38` and code and GAME data
  for the literal, and finds none; stored display lists are the only source,
  and this one holds none. The region is reconstructed as format-bounded zero
  storage, not as data with a proven use.
- `D_800B0E20` has exactly one symbolic reference, the store at `0x150033B8`.
- Readers of runtime object `+0x9C` were searched, not exhausted.
  `research/pool_9c_readers.py` lists all 44 non-stack `lw rt, 0x9C(base)`
  sites in `reference/game/us/asm`: 28 use a base the same function also
  accesses at `0xA0` or beyond (the pool object is `0xA0` bytes), 7 load the
  base from a field at `0x31C` or `0x3D4` of another object, 4 write the word back
  (flag words), 2 are word-copy loops, and 3 were read by hand (a freed heap
  pointer, a `0x32C`-stride actor walk, a global). None was identified as a
  placed-object read. This is a register-name heuristic over disassembly text,
  not a data-flow proof; byte or halfword reads, copies and computed offsets
  are not covered. Absence is not proven.
- The size word at header `+0x0C` has no located consumer.
- The size law (`64 x vertex loads`) is tested here only for one load.
- No runtime trace was taken. No claim is made about how or whether this model
  is lit when drawn.
- Not run here (the lane may not build): `./conker build --assets`, the Docker
  test suite, the native objdiff report, progress and whitespace checks. They
  are integration conditions; record the tested commit and results here when
  they are run.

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

`assets/models/raw/00FC1BF3` (381), `00FDD7DC` (380), `01072C32` (382) and `010845BF` (377) fully matched, 1,520 bytes; `assets/storage/bank04/unreconstructed` 11,458 -> 9,938 bytes (entry 34 only).
