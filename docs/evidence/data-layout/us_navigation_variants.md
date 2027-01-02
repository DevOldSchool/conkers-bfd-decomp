# US navigation graph variants (bank 19, entries 26 and 38)

The [route record](us_route_reconstruction.md)
left two bank-19 graphs raw because `route_codec.decode_graph` requires a zero
second header halfword and neighbour bytes that name existing nodes. Both
entries use the reviewed 16-byte node record otherwise. This record adds
**1,940 bytes**: entry 26 (1,757 stored bytes, 141 nodes) and entry 38 (183
stored bytes, 19 nodes).

## Native evidence

All node fields are those of the route record and are consumed by the same
functions (`func_15085BE8`, `func_15085DF8`, `func_15086098`, `func_15086364`,
`func_15086D48`, `func_15088A08`, `func_1508B2A8`). Two facts are added.

**Header halfword 2 (entry 26 stores 61).** `func_15085B70`
(`src/game/levels/path_node_search.c`, matched) reads both header halfwords with `lh` and
stores the first in `D_80087290` and the second in `D_80087294`
(`0x15085BAC..0x15085BC4`). `D_80087290` is the node count every consumer
loops to. `D_80087294` has no reader. Two routes to it were checked over the
whole US GAME code, and `navigation_variant_inputs.verify_header_global`
repeats both on every build:

| Route | Result |
| --- | --- |
| Direct access: `lui r, 0x8008` followed by a load, store or address formation with a low half of `0x7291..0x7297` | only the two `sh` stores of `func_15085B70` at `0x15085B9C` (clears it when the bank has no graph) and `0x15085BC4` |
| Pointer to the preceding halfword used with an offset: `addiu r, r, %lo(D_80087290)` | three formations: `0x15085F34` (`$s6`, `func_15085DF8`), `0x15089234` (`$t3`, `func_150891E8`) and `0x15089790` (`$t0`, `func_150896EC`). From each formation to the end of its function the register is used only as `lh x, 0(reg)` (7, 5 and 2 loads). It is never the base of another access, an operand of an arithmetic, logical, shift or branch instruction, or stored, and no branch returns to code before the formation |

The reviewer additionally found no word in GAME code or data and no access
in the uncompressed code at ROM `0x1000..0x42450` that reaches `0x80087294`
(`review/scan_global2.py`). The neighbouring symbols are separate objects in
the matched source (`s8 D_80087270[]`, `u8 D_80087280[]`).

The source field is therefore named `global_80087294`: a signed halfword the
loader copies to that global. No meaning beyond the copy is claimed; what 61
meant to the authoring tool is unknown. Its value in the other 32 graphs is
0. The neutral name follows the accepted `conker_field_0x14` precedent in
`scripts/sound_bank_codec.py`.

**Out-of-range neighbour bytes (entry 38, node 0).** All five neighbour bytes
of node 0 are 253 in a 19-node graph; the other 18 nodes have no neighbour at
all. Nothing in the game treats 253 specially. Whole-program result
(`scan_node_readers.py`, reproducing the reviewer's `review/scan_nodes.py` and
`review/scan_links.py`):

- 24 functions address the node array pointer `D_800D2350` (36 sites).
- Thirteen of them load a byte at node offset +9..+13, the five neighbour
  bytes.
- None of the 24 contains a comparison or load-immediate of 252, 253 or 254.
  The only immediates in that range are three stack addresses
  (`addiu reg, $sp, 0xFC` at `0x150864F0`, `0x151E73E8` and `0x151E75B0`).
- The whole GAME code has 55 instructions that compare with or load 252..254;
  none is in one of the 24 functions.
- Every matched reader compares a neighbour byte with `0xFF` only
  (`src/game/levels/path_racing_and_bots.c` lines 966, 1188, 1218, 1329 and 2138;
  `src/game/camera/camera_zones.c` lines 245–247). `func_15086098` reads each
  byte at `0x150861F4`, branches on 255 at `0x150861FC` and otherwise adds
  `byte * 16` to `D_800D2350` (`0x15086200..0x15086204`) without comparing it
  with the node count.

So 253 is a plain node index that is out of range for this graph: **a
consumer that follows it indexes node 253 of a 19-node array**, 234 records
past the end of the decoded graph. Whether any code path reaches node 0 of
this graph at run time was not traced, and why the authoring tool wrote 253
is unknown. The source writes the byte as `{"out_of_range": 253}` so it
cannot be mistaken for a link to an existing node; in that form values below
the node count or equal to 255 are rejected.

Entry 26 has no out-of-range neighbours; entry 38's header halfword is 0.

Pinned consumer spans (game code): `0x1502AC88` (636), `0x1502B5C8` (244),
`0x15085B70` (120), `0x15085BE8` (448), `0x15085DF8` (672), `0x15086098`
(716), `0x15086364` (2,156), `0x15086D48` (76), `0x15088A08` (848),
`0x1508B2A8` (336), with the SHA-1 values already recorded for the route
family, and the two functions that take the address of `D_80087290`:

| Function | Size | SHA-1 |
| --- | ---: | --- |
| `0x150891E8` | 1,284 | `fbd4286b5706485d2379793b97d41fa4441cf19b` |
| `0x150896EC` | 1,220 | `668937bb99df4b5056747ac533e8f6ee8010712c` |

## Representation and compression

| Entry | ROM range | Stored bytes | Decoded bytes | Nodes |
| ---: | --- | ---: | ---: | ---: |
| 26 | `0x3F82AA8..0x3F83185` | 1,757 | 2,264 | 141 |
| 38 | `0x3F83AF0..0x3F83BA7` | 183 | 312 | 19 |

`graphs.json` holds, per entry, `global_80087294` and the node list with the
route record's field names. For a graph with a zero header and no out-of-range
neighbour the encoding equals `route_codec.encode_graph` byte for byte (tested),
so the format is a strict superset; the existing 31 graph sources and their
codec are not touched. The four final alignment bytes are derived as before.
Fresh level-six raw DEFLATE with the native length prefix reproduces both
stored streams.

## Pre-integration checks

`verify.py` rebuilds both streams from the JSON inputs alone. `audit.py`
changed all 2,082 fields of the 160 nodes and two headers; every change altered
exactly the expected decoded byte. Ten focused tests cover equality with the
route codec, both variants, field isolation, invalid neighbours and headers,
source edits, wrong banks, raw entries, the ROM, and detection of planted
readers of `D_80087294`: direct loads, new address formations of either
halfword, and eight pointer-route edits (offset 4 from each of the three reviewed pointers, a
word load, a derived or copied pointer, a spilled pointer).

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

`assets/routes/graph-variants/bank19`: 1,940 of 1,940 bytes matched; `assets/storage/bank19/unreconstructed` is gone; the route and `bank-index/bank19` units are unchanged.
