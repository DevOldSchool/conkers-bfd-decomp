# US visibility node sets with skipped row padding

Accepted under **RULING 4 (2026-12-20, maintainer)**. The adversarial review
found the facts below correct and no code defect, but held that the
`row_padding` source field does not meet the ordinary credit standard, because
its values are neither derived nor consumed. After being shown the ruling-gated
round-43 items and told that accepting them loosens the credit standard, the
maintainer directed that they be integrated. Credit for these three entries
rests on that ruling, not on the standard that verified zero padding may be
regenerated. Machine-readable facts: `us_visibility_padding.json` (in Git history).

Bank-05 entries 24, 46 and 58 are the visibility bitstreams of scenes 12, 23 and
29. They occupy **13,372 stored bytes** (11,417 + 1,780 + 175) and were excluded
from the [node-set reconstruction](us_visibility_bitmaps.md) because they hold
34, 245 and 90 set bits "beyond their derived node counts". This record shows
where those bits are, proves that the game never applies them, and shows that
the three entries rebuild from node sets plus an explicit, typed list of those
bits. It does not explain the values of those bits, and without them the stored
bytes do not match (see "Cost of the padding field").

With these entries and the existing bank-index family, every byte of bank 05
(179,112) is regenerated from inputs.

## What the bits are

A row of a visibility bitstream is `stride` Huffman-coded flag bytes, with
`stride = align16(ceil(node_count / 8))` (`func_150025FC`,
[`visibility_load_level`](../../../src/game/levels/level_geometry.c#L751)). Decoding all 19 populated streams with the
geometry-derived dimensions gives:

| | Rows | Applied bytes/row `ceil(n/8)` | Skipped bytes/row | Non-zero skipped bytes |
| --- | ---: | ---: | ---: | ---: |
| 16 accepted entries | 5,683 | 20–116 | 0–13 | 0 of 49,880 |
| Entry 24 (scene 12, 469 nodes) | 352 | 59 | 5 | 14 of 1,760, rows 349–351 |
| Entry 46 (scene 23, 345 nodes) | 259 | 44 | 4 | 33 of 1,036, rows 250–258 |
| Entry 58 (scene 29, 109 nodes) | 82 | 14 | 2 | 24 of 164, 16 even rows 26–80 |

Every one of the 369 set bits lies in a whole byte at or after `ceil(n/8)`: the
lowest set flag index is 472, 352 and 112, exactly `8 * ceil(n/8)` for 469, 345
and 109 nodes. The bits of the last applied byte above the node count are zero in
all 19 streams. The bits are therefore row padding, not node flags.

The paired codebook 47, already accepted as an editable source, assigns a code to
byte value `0xAB`, which occurs in entry 46 only inside this padding. The
padding was thus part of the rows when the original tool built its Huffman
statistics; it is content of the format, not damage to the stream.

The probable origin (rows of `ceil(n/8)` bytes written out at `stride` bytes, so
that stale tool memory follows some rows) is an inference and nothing here
depends on it. No derivation of the values was found (see "Derivation
searches").

## Native evidence

**Stride and loads.** `func_150038A0` (`src/game/levels/level_model_and_collision.c:215`) builds the
mode-zero quadtree with `func_15001BC8(0, &D_800DBE2A, &D_800DBE2C)`, selects it
with `func_1510F800(0)` and calls `func_150025FC`, which loads bank-05 entries
`scene * 2` and `scene * 2 + 1`, computes the stride from the node count
`D_800DBE2A` and passes stride, leaf count `D_800DBE2C`, stream and codebook to
`func_150183D0` (jal at `0x150026A4`, its only call site).

**Row locator: walks padding, discards values.** `func_150183D0`
(`asm/nonmatchings/game_45880/func_150183D0.s`) stores the stream pointer in
`D_800BE5D0` (`0x15018424`), allocates four bytes per row (`D_800BE5D4`) and, for
each of `a1` rows, stores the current byte index and bit index
(`sh` at `0x15018460`, `0x15018464`) and then walks the Huffman tree for `a0`
(stride) symbols (`0x1501846C:0x150184C8`). The only use of a decoded tree node
is the sign test `bltz` at `0x15018474`; the symbol value is never read. The
padding bytes therefore contribute their code lengths to later row starts and
nothing else.

**Flag applicator: stops at the last node.** `func_150A6760`
(`asm/nonmatchings/game_D36C0/func_150A6760.s`) reads the row start from
`D_800BE5D4` (`0x150A67A8`, `0x150A67AC`) and walks the node list from
`D_800DBE48`. It decodes a new symbol only when its flag counter `$t3` is zero
(`bnez $t3` at `0x150A67C8`), stores bit `$t3` of the symbol into the node's
flag word (`0x150A680C:0x150A6824`), steps the counter modulo eight
(`0x150A6828:0x150A6834`) and advances to the node's child (`+0xC`) or else its
next link (`+4`); when both are zero it returns (`0x150A6838:0x150A6850`).
It decodes exactly `ceil(N / 8)` symbols per row, `N` being the number of nodes
on that list.

**The list has `node_count` nodes.** `func_15001B10`
([`collision_tree_add_node`](../../../src/game/levels/level_geometry.c#L445)) allocates every node, counts it in
`D_800B0DCC` and clears both links. `func_15001DE0` ([`collision_tree_split`](../../../src/game/levels/level_geometry.c#L544)) sets the child link
of an interior node and the sibling links of its first three children.
`func_15002560` ([`collision_tree_link`](../../../src/game/levels/level_geometry.c#L721)) threads each last child to its parent's successor and
leaves the final node's link zero. The list is thus one preorder pass over all
nodes. `func_15001BC8` ([`collision_tree_build`](../../../src/game/levels/level_geometry.c#L475)) stores that same counter into `D_800DBE2A`, the
value the stride is computed from, and stores the root in `D_800DBE08[0]`, which
[`func_150A49F4`](../../../src/game/collision/collision_surfaces.s#L1474) (`asm/nonmatchings/game_D0F20/func_150A44F0.s`, `0x150A4A4C`)
copies to `D_800DBE48`.

**No other reader.** The GAME code contains one `jal func_150A6760`
(`0x1510FCE8`, in `func_1510FC34`, `src/game/collision/ground_queries_and_spatial_tree.c:539`) and one
`jal func_1510FC34` (`0x15019240`, in `func_15019130`,
[`view_update_leaf`](../../../src/game/system/game_main_loop.c#L403), directly after `func_1510F800(0)`). A scan of
the GAME code and of the uncompressed main segment for `lui 0x800C` followed by
a load, store or address with low half `0xE5D0` finds only the store in
`func_150183D0`, the clearing store in `func_150025FC` (`0x1500269C`) and the
load in `func_150A6760` (`0x150A6764`). This is a bounded static negative: the
compressed debugger overlay was not scanned.

Conclusion: bytes `ceil(n/8) .. stride - 1` of each row are Huffman-walked for
their length by `func_150183D0` and never decoded for their value. Their flags
reach no quadtree node.

The pinned consumer spans (SHA-1 of the original US GAME code):

| Function / unit | Size | SHA-1 |
| --- | ---: | --- |
| `0x150A6760` flag applicator | 256 | `8962df8ba492ec8ddb19a9460ec1e8961284374e` |
| `0x150183D0` row locator | 304 | `d81697ea28726ad4979ab992e6a85ff54e4a98b0` |
| `0x15018500` Huffman tree | 464 | `b21668751b16dee2de164e058895ce0935b01d3a` |
| `0x150025FC` stride and loads | 200 | `f0c6709831a249d31ec728521c808de4320272a5` |
| `0x1510FC34` only caller of the applicator | 236 | `4aa1f980bc8195fe2d4ba7bd74e12325e0931370` |
| `0x1510FD20` leaf lookup and row index | 272 | `6c7f9bd1c9d3e211765e6e8df3f2baa884251288` |
| `0x15000AC0` node allocation, quadtree, threading | 9,824 | `3dbe9e48ed8af17da2d8a93df12637424371907f` |

### Observation: row zero

`func_150183D0` stores the first row's byte index as `-1` (`addiu $t3, $zero, -1`
at `0x15018448`, `sh` at `0x15018460`), and `func_150A6760` reloads it with `lhu`
(`0x150A67A8`). Read literally, leaf row 0 is addressed `0x10000` bytes past the
stream. This concerns the already accepted node sets equally and is recorded
only so that the audit's treatment of row 0 is clear: rows 1 and above are
replayed exactly as the game addresses them; row 0 is replayed from the signed
start.

## Representation and compression

`scripts/visibility_padding_codec.py` defines
`conker-visibility-padded-node-sets-v1`:

| Field | Meaning | Evidence |
| --- | --- | --- |
| `node_count` | Mode-zero quadtree nodes; fixes rows `(3n + 1) / 4` and the stride | geometry replay, `func_150025FC` |
| `visible_nodes` | Per leaf row, sorted node indices whose flag is set (LSB first within a byte) | `func_150A6760` |
| `row_padding[].row` | Leaf row index | `func_150183D0` |
| `row_padding[].set_flags` | Sorted flag indices in `[8 * ceil(n / 8), 8 * stride)` that are set in the row's skipped bytes | this record |

The encoder derives the row count, stride, flag bytes, Huffman codes from the
paired editable codebook and zero alignment to eight bytes, exactly as the
existing node-set encoder does. The decoder rejects set bits in
`[node_count, 8 * ceil(n / 8))`, absent Huffman branches, truncation, trailing
or non-zero alignment bytes, and any stream without padding flags (such a
stream belongs to the existing format, so the two formats cannot both accept
one stream). Sources reject unknown fields, empty or unordered records, rows or
flags out of range and byte values without a Huffman code.

Fresh compression with the repository's bounded level-six DEFLATE encoder
(`scripts/rzip_bounded.py`) and the native decoded-length prefix reproduces all
three stored entries; zlib level 6 gives the same bytes. No compressed byte,
Huffman-coded byte, token sequence or patch offset is a source input.

| Entry | ROM range | Stored | Decoded | Symbols | Visible-node references | Padding flags (rows) |
| ---: | --- | ---: | ---: | ---: | ---: | ---: |
| 24 | 18213872–18225289 | 11,417 | 13,704 | 22,528 | 56,477 | 34 (3) |
| 46 | 18233536–18235316 | 1,780 | 4,000 | 12,432 | 38,775 | 245 (9) |
| 58 | 18248288–18248463 | 175 | 376 | 1,312 | 1,717 | 90 (16) |

### Cost of the padding field

Each entry is one compressed stream, so an entry either matches whole or not at
all. Re-encoding the same node sets with the padding cleared (the existing
strict node-set encoder) and compressing with the same contract gives:

| Entry | Stored in ROM | Stored with padding cleared | Difference | Share of entry |
| ---: | ---: | ---: | ---: | ---: |
| 24 | 11,417 | 11,402 | 15 | 0.1% |
| 46 | 1,780 | 1,755 | 25 | 1.4% |
| 58 | 175 | 109 | 66 | 38% |

None of the cleared streams equals the ROM (`verify.py` checks this and
records the sizes in `audit.json`). The padding values per padded row:

| Entry | Padded rows | Skipped bytes per padded row (hex) |
| ---: | --- | --- |
| 24 | 349, 350, 351 | `8181848181`, `8100dc8181`, `81818181dc` |
| 46 | 250–258 | `09ffabff`, `000000ff`, `ffffffff`, `ffffffff`, `ff04ffff`, `ffffffff`, `ffffe6ff`, `ffffffff`, `ffffffff` |
| 58 | 26, 28, 30, 32, 36, 40, 42, 44, 46, 48, 70, 72, 74, 76, 78, 80 | `0fc0`, `0fc0`, `0fc0`, `0f00`, `ffff`, `0fc0`, `0f00`, `0fc0`, `0f00`, `0f00`, `0fc0`, `0f00`, `0f00`, `0f00`, `0f00`, `0f14` |

In entries 24 and 46 the padded rows are the last rows of the matrix and their
applied bytes are all zero; in entry 58 they are even rows only, some with
visible nodes and some without.

### Derivation searches (negative)

`derivation_search.py` tests the stale-buffer idea in two forms. Both are
bounded negatives.

A. Another visibility row matrix (all 19 populated bitmaps, padding included).
   For every padded row: the same row columns in any row of another bitmap of
   at least that stride, and any contiguous position in another bitmap. All
   three values of entry 24 and `09ffabff`, `ffffe6ff` of entry 46 occur
   nowhere. Only the all-ones values (`ffffffff`, `ffff`) occur at the same
   columns of another bitmap, where they are node flags of a larger tree. The
   rest (`0f00`, `0fc0`, `0f14`, `000000ff`, `ff04ffff`) occur only at other
   columns (1,150, 18, 6, 6 and 1 positions), which says nothing for values of
   two to four bytes.
B. Anything else in the ROM: the raw ROM, the GAME code and data and the
   decoded payload of all 1,670 compressed entries of the indexed asset banks
   (1,673 sources, 78,246,960 bytes), each also with 16-bit and 32-bit byte
   order swapped. Required: the distinctive rows of an entry at one constant
   spacing of any size (entry 24: three rows; entry 46: rows 250, 251, 254,
   256; entry 58: the whole 16-row column at a spacing of 2 to 64 bytes).
   Result: zero for all three entries. The five-byte values of entry 24 have
   no single occurrence in any source or byte order.

Not searched: data that is not in the ROM (the tool's own heap), transformed
sources other than the two byte swaps, and non-constant spacings.

### What is and is not derived

The 96,969 visible-node references carry everything the game uses. The 369
padding flags (71 non-zero bytes in 28 rows) are not derived from anything: they
are named in the source because the stored rows contain them. They are editable
like any other flag; an edit changes the stored bytes and does not change what
the game applies. Measured against the credit standard this is a per-asset list
of unexplained bits, and only verified zero padding may be regenerated; whether
provably skipped, non-zero padding may nevertheless be carried as a typed source
field was put to the maintainer, who admitted all three entries under RULING 4
(2026-12-20). The field is credited only for entries 24, 46 and 58; admitting
another entry needs its own review.

## Validation (research lane, host Python)

`build/host-python/bin/python3 build/us/manual-attempts/round-43/bank05/verify.py`:

- Writes `manifest.json`, `padded_bitmaps.json` and the three paired
  `codebooks.json` records, then encodes from those files alone. All three
  candidate ranges equal the ROM (13,372 bytes). Before the ruling the script
  claimed nothing and listed the ranges as pending.
- An independent model of `func_15018500`, `func_150183D0` and `func_150A6760`
  (`native_model.py`, no codec imports) replays every row of the three entries.
  The applied flags equal `visible_nodes` and each row decodes exactly
  `ceil(n / 8)` symbols.
- Re-encoding with all padding cleared changes the stream, gives the smaller
  stored sizes tabled above, and leaves every applied flag unchanged. Six
  padding-flag mutations (first and last padded row
  of each entry) change the stream, decode to exactly the changed record and
  leave the applied flags unchanged. Six node mutations change exactly the
  mutated node. Fourteen consumer endpoint mutations are rejected.
- The patched `visibility_build` packs the whole bank from a fresh input
  directory: 39 ranges, 177,866 bytes, equal to the ROM. Together with the
  bank-index family's 1,246 bytes the regenerated spans tile all 179,112 bank
  bytes. `codebooks.json`, `bitmaps.json` and `backing.bin` are byte-identical
  to the installed inputs.

`python3 .../survey.py` reprints the 19-stream skipped-byte table, the call
sites and the global references cited above.
`build/host-python/bin/python3 .../derivation_search.py` reprints the negative
derivation searches.

`build/host-python/bin/python3 .../run_tests.py test_bank_indexes`: 28 tests
pass (9 new, 15 existing visibility tests and 4 bank-index tests against the
patched build).

ROM SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Research base commit
`8e541b4e`.

## Integration (round 44)

`scripts/visibility_padding_codec.py` and `scripts/visibility_padding_inputs.py`
own the padded format; `scripts/visibility_build.py` adds
`PADDED_BITMAP_ENTRIES = (24, 46, 58)` with the `bounded6` encoder, the input
file `padded_bitmaps.json` and a `padding` consumer check (manifest schema 3).
The strict node-set codec (`scripts/visibility_codec.py`) is unchanged and still
rejects any bit at or above `node_count`; the padded codec rejects a stream
without padding bits, so no stream has two sources. Installed inputs migrate
with `./conker visibility-assets recover` (the first build after the change
stops with "manifest differs from reviewed ROM contract" and preserves the old
directory); `codebooks.json`, `bitmaps.json` and `backing.bin` come out
byte-identical and `padded_bitmaps.json` (1,250,234 bytes) is added.

## Acceptance

Tested on branch `claude/matching-round-44` (base `7d5503e1`) on the batch-1
tree (bank-05 visibility row padding and bank-04 entry 34 integrated
together), US ROM SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`:

- `./conker build --assets`: `build/us/conker.us.z64: OK`, byte-identical US
  ROM (258 s), with the visibility and unreferenced-normal-model builders run
  by Make;
- `./conker objdiff report`: 0 compile errors; Data matched 64,396,142 (round-43
  final) -> 64,419,716 of 65,120,512, total unchanged. The two families account
  for +23,310 (13,372 + 9,938); the other 264 bytes are not from this batch
  (source-unit data from PR #316, merged into main after the round-43
  measurement). Report SHA-256
  `3c87638170d00c83b42214061b984827cf564fb6ef7d9a34603f924aea9f0645`;
- `./conker progress check` valid; `git diff --check` clean;
- focused Docker tests: `test_[abuv]*.py` 371 OK, `test_m*.py` 1,322 OK
  (3 skipped), `test_objdiff*.py` 228 OK (1 skipped). The full Docker suite was
  not run.

`assets/visibility/bank05` 164,494 -> 177,866 bytes (complete);
`assets/storage/bank05/unreconstructed` 13,372 -> 0 (unit removed). The
bank-index family's 1,246 bytes are unchanged.
