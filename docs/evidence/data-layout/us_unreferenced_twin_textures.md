# US unreferenced flat textures with a consumer-proven twin

Ten flat RZIP resources that no recovered consumer names are rebuilt from PNG
sources: **24,347 stored bytes** in 6 ROM spans (40,960 decoded bytes). Each
one decodes to exactly the bytes of another flat resource, its *twin*, that a
consumer-backed texture catalog already classifies. The record repeats the
twin's contract and claims nothing else: no consumer, runtime placement or
rendered appearance for the ten IDs themselves.

## Credit ruling

Maintainer RULING 1 (2026-12-20): a flat texture that rebuilds byte-exact from
a PNG plus manifest under a reviewed format contract earns credit even when no
game consumer is located (precedent: `hud_additional_artwork`). All round-43
flat lanes are treated alike. The ten records are credited under this ruling;
their format contracts are additionally fixed by the twins' consumers below.

All addresses refer to the US ROM, SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`. Resource IDs are runtime
size-table IDs (`0x80091D20`); the physical stream ordinal is the ID below
1767 and ID − 2 above 1768 (slots 1767 and 1768 are empty).

## Storage

Each resource is one whole entry of the flat RZIP stream: a big-endian decoded
length followed by a raw DEFLATE stream. The flat loader `func_1510D0EC`
(`asm/nonmatchings/game_139FC0/func_1510D0EC.s`) bounds the ID with
`slti 0x1E52`, indexes the halfword size table `D_80091D20` by `id << 1` and
returns the decompressed entry. The loader takes only the ID: what a payload
means is decided by the consumer that asked for it.

## The twins and their consumers

| Resources | ROM span | Stored | Twin | Twin family and consumer (tracked catalog) | Contract |
| --- | --- | ---: | ---: | --- | --- |
| 706, 707, 708, 709 | `0x2CC0A7..0x2CF2FB` | 4 × 3,221 | 364 | `model-sequence`: model [4, 26, 0], material runs 46, 47, 122, 124, 127, 128, 129 (primary scene texture state) | RGBA16 32×64 |
| 1026 | `0x337632..0x337BEE` | 1,468 | 1027 | `cpu-texture-descriptor` index 63 at `0x80090E54` (index 176 at `0x800913A0` names 1027 too) | RGBA32 16×64 |
| 3203 | `0x634A35..0x635766` | 3,377 | 3202 | `cpu-texture-descriptor` index 133 at `0x8009119C` | RGBA32 32×32 |
| 4019 | `0x74532A..0x7455D2` | 680 | 1209 | `cpu-texture-descriptor` index 33 at `0x80090CEC` | IA8 64×64 |
| 4020 | `0x7455D2..0x7457C4` | 498 | 1210 | `cpu-texture-descriptor` index 34 at `0x80090CF8` | IA8 64×64 |
| 4034 | `0x74A29E..0x74AED8` | 3,130 | 4032 | `model-material`: model [9, 68, 0], material run 0 | RGBA32 32×32 |
| 4372 | `0x7B30B1..0x7B39B7` | 2,310 | 4373 | `model-selector`: model [1, 119, 0], material run 14 | RGBA32 32×32 |

All seven twin contracts use the TMEM odd-row word swap and the bottom-left
source origin; the ten records repeat both.

How the consumers fix format and dimensions:

- **CPU descriptors** (1027, 3202, 1209, 1210). The table at `0x80090B60`
  holds 207 twelve-byte records `{pointer, count, flags, width, height, format,
  size}` (`TextureSource` in `include/types.h`). The four records read
  `{→1027, 1, 0, 16, 64, 0, 3}`, `{→3202, 1, 0, 32, 32, 0, 3}`,
  `{→1209, 1, 0, 64, 64, 3, 1}` and `{→1210, 1, 0, 64, 64, 3, 1}`
  (`G_IM_FMT_RGBA`/`G_IM_SIZ_32b` and `G_IM_FMT_IA`/`G_IM_SIZ_8b`,
  `lib/libultrare/include/PR/gbi.h`). `func_15095060` (`0x15095060`, matched in
  `src/game/rendering/sprite_drawing.c`) copies the record and reads `frame_array[frame]`;
  `func_150950D4` (`0x150950D4`, same file) calls
  `func_1510D0EC(resource, NULL, arg9, 0)`, emits `gDPSetTextureImage` with the
  record's format and size and `gDPLoadBlock(..., size - 1, 0)`, where `size`
  is `width * height` scaled by the size tables at `0x8009DEB0`. The existing
  record is
  [CPU renderer descriptor storage](us_texture_reconstruction.md#cpu-renderer-descriptor-storage).
- **Model display lists** (364, 4032, 4373). `scripts/texture_model_catalog.py`
  resolves the SetTextureImage / LoadBlock / SetTile commands of the named
  model material runs and admits a resource only when the zero-DXT load covers
  the whole payload; see
  [Model consumer evidence](us_texture_reconstruction.md#model-consumer-evidence).

With a zero DXT the RDP copies the stream into TMEM unchanged, so the stored
bytes already carry TMEM's odd-row order (odd rows exchange the two 32-bit
halves of every 64-bit word; for 32-bit texels the two 64-bit halves of every
128 bits). `scripts/texture_native.convert_row_layout` and
`scripts/texture_rgba16.py` implement that order for the twins and for the ten
records alike.

## Why a twin's contract applies

The decoded payloads are equal byte for byte (4,096 bytes each; `verify.py`
compares them directly and through the pinned SHA-1). A contract in the texture
family is a statement about a payload: this many bytes, this texel format, this
row length, this row order. The game code above makes that statement for the
twin's bytes; the same bytes have the same reading. What the twin does not
supply is a consumer for the other ID, and the record says so
(`consumer: null`, scope
`payload-identical-to-consumer-proven-twin-no-consumer-no-runtime-placement-claim`).

`scripts/texture_unreferenced.load` enforces this in the build path. It
receives the contracts the catalog has classified so far and raises unless,
for every record:

1. the payload has the pinned SHA-1 and the size of the record's contract;
2. the record's own ID has no contract (a record that gains a consumer must be
   removed, not kept as a second opinion);
3. the twin has a consumer-backed, single-image contract whose `format`,
   `width`, `height`, `row_layout` and `source_origin` all equal the record's;
4. the twin's payload equals the record's payload;
5. the PNG codec inverts the payload exactly.

A record cannot choose another reading of the bytes: 4019 as I4 128×64 or
I8 64×64, 1026 as RGBA32 32×32, 706 or 3203 as RGBA16 64×32 all raise
"contract differs from twin" (unit test and ROM-backed test).

## Consumer search for the ten IDs (negative)

`consumer_search.py` reproduces these checks; results are in
`consumer_search.json`.

| Source | Result |
| --- | --- |
| GAME code resource immediates (`lui rX,0` + `addiu/ori`, 64-instruction window; 45 distinct IDs) | none of the ten |
| CPU descriptor table `0x80090B60` (207 records) and its frame arrays | none |
| HUD selector table `0x800859E0` | none |
| `D_80090060`, `D_80090074`, `D_800900BC`, `D_800900D8`, `D_800900FC` (base ID + 0..2) | none |
| Bank-1D thumbnail list (72 halfwords) | none |
| Existing texture catalogs (`texture_catalog.load_extended` plus the square CI4 family classified outside it) | none of the ten is classified |
| Plain code immediates equal to a claimed ID | 706 and 707 at `0x15067C90` / `0x15067C94` (`func_15065A5C`) are the `u16` animation-index argument of `func_15063E84` (`src/game/players/player_aim_and_actions.c`); 709 at `0x1507F8B8` (`func_1507F640`) is passed to `func_1505E650` (`src/game/actors/actor_movement_combat_and_animation.c`), which indexes an animation entry table. None reaches the flat loader |
| SetTextureImage scans of model banks 01, 03, 04, 09 and nested segments (round-43 flat survey, `../flat/census_models.py`, `census_runs.py`) | none |
| All 4-byte GAME data words | two incidental values, below |

All 64 call sites of `func_1510D0EC` were checked: the 22 that pass a
constant ID all build it in the `lui` + `%lo` form searched above, and none
equals a claimed ID.

The two data words equal to a claimed ID are `0x000002C2` at `0x800AE4E4`
(706) and `0x00000402` at `0x800AE47C` (1026). Both lie inside one table of
256 eight-byte records at `0x800ADE9C..0x800AE69C`. The second word of record
*n* is `(n >> 4) << 24 | (n & 15) << 16 | length << 8` with lengths 4 to 12
for all 256 records, so the table is indexed by a pair of 4-bit values and
stores a code word and its bit length: a 16 × 16 code table, not resource
words. Neither word lies in the resource-word area `0x80090000..0x80091D20`.

Not searched: halfword or byte-packed ID lists inside non-model banks, and IDs
computed from run-time state. A consumer found later replaces the record; the
catalog then refuses to load until the record is deleted.

## Representation and compression

One PNG per resource in the texture family's own bundle (`manifest.json` +
`NNNN.<format>.png`, written by `texture_build.initialize_inputs`). RGBA16 and
RGBA32 PNGs are RGBA images; IA8 PNGs carry 4-bit intensity and 4-bit alpha.
The PNG is decoded, put back into TMEM row order and compressed afresh with the
family's `zlib` contract (level 9, raw DEFLATE, window 15, memLevel 8). All ten
streams use it; none needs the GNU gzip contract. No compressed byte, token
sequence or patch table enters the encoder. The manifest holds the same SHA-256
pins every texture manifest holds and the evidence block
`{kind, twin_resource, twin_family, payload_sha1, scope}`.

## Verification

The lane's `verify.py` (host Python, no container, round-43 lane notes):

```
proven-twin: 24347 bytes
claimed spans: 6 (from 10 resources)
claimed bytes: 24347
OK: every claimed span is rebuilt byte-identically from the PNG inputs
```

It classifies the ROM with the tracked catalogs, runs the build-path `load`,
writes the ten bundles, re-reads only the bundles, rebuilds each stream through
`texture_build.packed_texture` and compares it with the ROM. Independently of
the lane modules it checks for every record: twin payload equality, a twin
contract with a consumer and equal contract fields, stock `zlib` level 9
equal to the ROM bytes, the stored length word, and that the DEFLATE stream
ends exactly at the span end. An edited pixel changes the payload and the
stream for all ten bundles.

At integration `tests/test_texture_unreferenced.py` (8 tests, one ROM-backed)
runs the same checks against the tracked catalogs, and the build selects the
ten rows through `texture_catalog.load_extended`, where
`texture_unreferenced` runs last, after every other catalog.

## Not claimed

The other 155 entries of the round-43 `flat-native` lane (253,089 bytes) stay
unreconstructed. No consumer or twin was found for them. 95 of them
(200,226 bytes) rebuild from PNGs under a reading chosen by a structure
statistic; that is not consumer evidence and they are parked pending a
separate maintainer ruling (round-43 lane notes, `tmem-structure`).
