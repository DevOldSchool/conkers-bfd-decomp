# US audio bank index, entry alignment and S1 sequence table (bank 17)

This record covers three bank-17 linker inputs that carry layout only: the
seven-record index (56 bytes), the entry alignment after the compressed
control (3 bytes) and the S1 sequence descriptor table (1,196 bytes):
**1,255 bytes** in three parts. Sound-bank records, samples, sequence
payloads and MP3 tables keep their existing records.

## Native evidence

**Index.** The [native directory contract](us_asset_directory_reconstruction.md)
applies: `func_1502AC88` reads eight-byte records of a relative offset, a
28-bit stored size and four flags. Bank `0x17` is reached through the GAME
loaders by the main audio initialisation `func_80008180`
(`src/done/main/init_8180.c`, matched, lines 116–125):
`func_8502B020(0, 2, 0x17, n)` for entries 1, 2 and 3,
`func_8502B9B4(2, 0x17, 0)` and `func_8502B8E0(bank, size, 2, 0x17, 0)` for
the compressed control (the `0x8502xxxx` names are the main-side aliases of
GAME `0x1502B020`, `0x1502B9B4` and `0x1502B8E0`). The MP3 decoder loads
entries 4, 5 and 6 with `func_1502B5C8(…, 2, 0x17, n)` at `0x151F29F8`,
`0x151F2A34` and `0x151F2A70`.

**Entry alignment.** The same rule as the accepted
[bank indexes and alignment](us_bank_indexes.md):
from the end of the previous stored entry advance by
`(-absolute_cursor) % 8`, and require the next entry to begin exactly there
and the last entry to end at the bank end. Only one gap exists: three zero
bytes at `0x29AFD35` after the 4,885-byte control. The bytes are verified
zero and their extent follows from the two index records on either side.

**S1 table.** The table is libultra's `ALSeqFile` header (`libaudio.h`: `s16
revision`, `s16 seqCount`, then `ALSeqData {u8 *offset; s32 len;}` per
sequence; `AL_SEQBANK_VERSION` is `'S1'`). `func_80008180` reads the first 16
bytes, sizes its copy as `count * 8 + 4`, and calls `func_800128D0`
(`alSeqFileNew`, matched in `lib/libultrare/src/libultrare/audio/bnkf.c`,
lines 14–25), which adds the entry address to every offset. `func_80008180`
copies each length into the 16-bit array `D_8003C910`, and `func_80008CE8`
reads the sequence from the relocated address using that length before
handing it to the matched compact-sequence decoder. The table holds 149
descriptors; the codec bounds a length at 65,535 because of the 16-bit copy.

Pinned spans: GAME `0x1502AC88` (636), `0x1502B020` (240,
`cf808816ca9e3df778eb77490c317e7eb4b57c02`), `0x1502B5C8` (244), `0x1502B8E0`
(212), `0x1502B9B4` (284); ROM `0x8180` (856), `0x8CE8` (504), `0x128D0`
(1,200, the whole matched `bnkf.o`) and `0x17F80` (3,296), the last four
shared with `scripts/audio_consumers.py`.

## Representation

| Part | ROM range | Bytes | Source |
| --- | --- | ---: | --- |
| `audio/bank17/index` | `0x29AE9E8..0x29AEA20` | 56 | `index.json`, seven typed records |
| `audio/bank17/padding/0000134D` | `0x29AFD35..0x29AFD38` | 3 | derived from `index.json` |
| `audio/bank17/sequences/index` | `0x3ECC278..0x3ECC724` | 1,196 | `sequence-table.json`, revision and 149 `{offset, length}` |

`index.json` uses the existing strict directory codec; flags other than the
reviewed `1, 0, 0, 0, 0, 0, 8` are rejected. `sequence-table.json` accepts
only the `S1` revision and descriptors that follow each other with minimum
four-byte alignment, starting directly after the table; its total must equal
the stored size of bank entry 3. The builder also checks every descriptor
against the reviewed extents and hashes of the accepted
[compact-sequence family](us_sequence_reconstruction.md).

## Not part of this record

**Bytes between sequences (114 spans, 232 bytes).** Every sequence starts on
a four-byte boundary, so the one to three bytes after a sequence whose length
is not a multiple of four have a format-proven extent. Their content is not
zero (88 spans, 179 bytes are nonzero), no game code interprets them, and
they stay in the raw `audio/bank17/sequences/padding/<offset>` objects with
no credit. Nothing in this record's code stores, derives or tests them as
reconstructed.

For whoever looks at them next, one observation and its status. In all 114
spans the bytes equal the first bytes of the sequence's own last 1024-byte
block (`payload[1024 * floor(L / 1024):][:-L mod 4]`); the reviewer confirmed
this independently and found no other block size fitting more than 67 spans.
That is what a writer leaves when it flushes a 1024-byte buffer and then
rounds the file size up to four. It is an observation about one file only:
there is no game code, tool source or format specification behind it, the
only ROM available here is the US one, and the nearest prior ruling
(`us_mp3_metadata_fields.md`) supports no inferred trailing fill. Crediting
these bytes needs either a maintainer ruling that exhaustively verified
authoring residue derived from typed payload is acceptable, or the same
relation shown in a second build of the game or another file from the same
tool.

**External sound-bank marker lists (25 spans, 656 bytes).** Credited since the
maintainer's ruling of 2026-12-24, which reverses the exclusion recorded here;
they belong to the [sound-bank family](us_sound_bank_reconstruction.md#marker-lists-ruling-of-2026-12-24).
This entry used to say only that no native reader was found. That is still true
of their contents, but it missed that credited data locates them: the word 112 at
`+0x14` of the wave record points at the list, and the size byte of the sound's
pointer ends where the list ends, in 25 of 25 cases.

## Pre-integration checks

`verify.py` rebuilds the three parts from the two tables alone. `audit.py`
changed each of the 319 table scalars: 124 changed the encoding and 195 were
rejected by the extent rules. Seven focused tests cover the table format,
alignment rules, split names, edited tables, unreviewed flags and table
disagreement, recovery and the ROM (three parts, 1,255 bytes, and no part
reaching past the descriptor table). `integration_check.py` ran the lane
builder in a private root: three parts, identical on a second run.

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

`assets/audio/bank17/index` (56), `assets/audio/bank17/padding/0000134D` (3) and `assets/audio/bank17/sequences/index` (1,196) fully matched; `assets/storage/bank17/unreconstructed` 2,143 -> 888 bytes (the 114 inter-sequence spans and 25 sound-bank marker spans stay raw).
