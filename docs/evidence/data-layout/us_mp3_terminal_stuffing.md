# US MP3 terminal zero stuffing and fill window

Status: zero stuffing accepted in round 43 as a child of the MP3 spectral
stream build (`scripts/mp3_stuffing_build.py`, `scripts/mp3_stuffing_codec.py`);
the fill window added in round 44 under maintainer **RULING 4 (2026-12-20)**
(see "Fill window"). "Acceptance" lists the gates and report numbers.

After the last granule of a bank-16 stream, two kinds of main data can belong
to no granule, whatever frame might follow. They are zero stuffing, and they
are regenerated from the stream's existing typed frames: **19,722 bytes** in
716 per-frame ranges across 388 of the 453 streams.

| Kind | Bytes | Streams |
| --- | ---: | ---: |
| Final byte shared by coefficient bits and zero alignment bits | 54 | 54 |
| Bytes no frame can address | 19,668 | 334 |

No stream in the ROM has both kinds. The zero stuffing has no source file of
its own and no fill value. The coefficient, metadata and cue sources are
unchanged.

The remaining 110,463 main-data bytes after the last granule lie within reach
of a further frame: the **fill window**. Since round 44 they are generated from
one typed bank-wide rule, `fill_word`, and credited under RULING 4 only. The
fill is nonzero, its extent is proven by the 8-bit `main_data_begin` field
width, no code consumes it, no specification defines it, and its pattern is
observed, not derived (see "Fill window").

## Native evidence

Layer III main data is one byte sequence shared by all frames. The native
decoder (`lib/libultrare/src/libultrare/mp3/`, linked in the game overlay)
handles it as follows.

| Function | Address | Role |
| --- | --- | --- |
| `mp3dec_set_side_info` | `0x151F6FD0` | Reads `main_data_begin` as **8 bits** for MPEG-2 (`decoder.c:2758`) and `part2_3_length` as 12 bits (`:2781`); sets the frame's main-data size to frame size minus header and side information (`:2830`). |
| `mp3main00043dd0` | `0x151F7F60` | Appends that many bytes of the frame to the main-data buffer and returns the position before the append (`main.c:19-39`). Positions only grow. |
| `mp3dec_decode_frame` | `0x151F78B4` | Sets the bit cursor to `(position - main_data_begin) * 8` (`decoder.c:2860`): a granule starts on a byte boundary, at most 255 bytes before its frame's own main data. |
| `mp3dec00042238` | `0x151F63C4` | Reads scalefactors and Huffman data from the cursor and leaves it at `start + part2_3_length` (`decoder.c:2545`, `:2620-2622`). Nothing after that bit is read for the granule. |
| `mp3main_read_frame` | `0x151F8088` | After the last frame its sync loop accepts no further header in any of the 453 streams (simulated on the stored bytes; in 26 streams the next byte is `0xFF` or `0xF3`, but no valid header follows), so it returns 0 and playback stops (`main.c:67`). The extent argument does not depend on this: a further frame would start at or after `L`. |

The five complete functions are SHA-1 pinned in `scripts/mp3_stuffing_build.py`
and checked against the US ROM by the stream builder before any stream is
interpreted:

| Function | Size | SHA-1 |
| --- | ---: | --- |
| `0x151F63C4` | 1,452 | `bee3ab8e1948cb8fe0affce0ecf796d48da11511` |
| `0x151F6FD0` | 2,276 | `d4a87e1503b9aa3df58b23844aa5d77df4586473` |
| `0x151F78B4` | 1,708 | `39cedd0737490a6773bd582c2f3b340cc14c4867` |
| `0x151F7F60` | 296 | `9777c5e04172afffce6922c7c6fd058b553ed636` |
| `0x151F8088` | 1,340 | `521427169b03cfa6030a524615602579979aff31` |

## Extent

Let `L` be the stream's main-data byte count (the sum of typed frame sizes
minus 13 prefix bytes per frame) and `end_bit` the end of the last frame's
granule (from its typed `main_data_begin` and `part2_3_length`). `end_bit` is
that granule's end even when the granule is empty (392 streams end in an
empty-granule frame; `end_bit` is then its nominal position). Granule
extents are ordered, so no granule of the stream covers a bit at or after
`end_bit`.

- **Alignment bits.** A granule starts on a byte boundary (`decoder.c:2860`),
  and granules do not overlap: the spectral codec and this codec refuse a
  stream in which one starts before the previous one ends, and none of the
  282,715 does. When `end_bit` is not a multiple of eight, the bits from
  `end_bit` to the next byte boundary can therefore belong to no granule of
  this or any further frame.
  The high bits of that byte are coefficient bits of the last granule and are
  encoded from its typed coefficients.
- **Unreachable bytes.** `main_data_begin` has eight bits (`decoder.c:2758`),
  so a frame whose main data starts at position `P` reaches back to `P - 255`
  at most. A further frame would have `P >= L`. Main-data bytes from
  `ceil(end_bit / 8)` up to `L - 255` therefore belong to no granule and can
  never be addressed.

The generated range is `[floor(end_bit / 8), max(ceil(end_bit / 8), L - 255))`
of main data. Both bounds come from typed header and side-information fields
and one constant, the reach of the 8-bit field. Nothing is fitted to the
bytes.

## Precedent in the same streams

The accepted spectral family already regenerates the same stuffing wherever a
later granule follows ("Earlier unused reservoir bits are generated as zero",
[spectral reconstruction](us_mp3_spectral_reconstruction.md)). An independent
bit-field reader counted, over all 282,715 frames:

- 241,028 granule ends off a byte boundary before a later coded granule,
  963,215 alignment bits, all zero;
- 14,178 whole-byte gaps between granules, 426,434 bytes, all zero. Every one
  sits before a frame whose `main_data_begin` is saturated at 255, so every
  one is a run of bytes no frame can address.

Every frame obeys `main_data_begin == min(255, position - ceil(previous_end / 8))`
with no exception: the original encoder starts each granule at the earliest
byte its frame can address, and whole stuffing bytes exist only where the
field saturates. The terminal stuffing is the same two cases with no later
granule to bound them. The codec checks this placement for every frame and
refuses a stream that breaks it; the extents above do not depend on it.

## Representation

The zero stuffing has no source of its own (the fill window's one rule file
is described under "Fill window"). `scripts/mp3_stuffing_codec.py` reads the
stream's existing `build/assets/mp3-spectral/us/NNNN/stream.json`:

- header fields of every frame give frame sizes and cue gaps, hence `L` and
  each frame's physical offset;
- `main_data_begin` and `part2_3_length` of every frame give `end_bit`;
- scalefactors and coefficients of the last frame give the granule bits of a
  shared byte.

`encode(records)` returns one span per physical frame. A frame with a missing
or an unknown field is refused (exact field sets for the frame, its header and
its side information), as are field-width violations and overlapping granules.

`review(original)` reads original framing only and refuses a stream when a
granule is not placed by the rule above, when an alignment bit after the last
granule is nonzero, or when any byte from `ceil(end_bit / 8)` to `L - 255` is
nonzero. It never refuses a stream for the bytes from
`max(ceil(end_bit / 8), L - 255)` on; `review_window` reads them only to
decide whether the fill window is credited.
`scripts/mp3_stuffing_build.py` keeps the per-stream contract (ranges and a
digest of their original bytes) and compares every fresh encode with it.
The stuffing codec encodes only the final granule; coefficient and
granule-length checks for earlier frames come from the spectral encoder,
which runs first on the same records in the same `packed_stream` call.

The spectral builder composes these spans with its own, the metadata and the
cue spans; overlap is rejected. A failure of the zero stuffing reports the
spectral recovery command. A missing, malformed or planted rule file, and a
`fill_word` that differs from the reviewed word while the typed frames still
reproduce the contract, report `./conker mp3-assets recover-stuffing`; when
the frames and the word both differ, the spectral error names both commands.

## Fill window (RULING 4)

The last `min(255, L - ceil(end_bit / 8))` main-data bytes of every stream,
main data `[max(ceil(end_bit / 8), L - 255), L)`, are the fill window:
**110,463 bytes** in 453 streams (338 full 255-byte windows, 115 shorter ones
of 121 to 254 bytes, 68 even and 47 odd).

What is and is not known:

- **Extent: proven by the format.** The window starts where the zero stuffing
  ends, so its start comes from typed fields and the width of the 8-bit
  `main_data_begin` field (`decoder.c:2758`), the same bound as above. It ends
  at `L`, the sum of typed frame sizes. Nothing about the extent is fitted.
- **Content: observed, not derived.** In all 453 streams the window is the
  16-bit word `0x0020`, stored low byte first (`20 00`), repeated from the
  window's first byte, with a single `00` when the window has an odd length:
  55,039 bytes `0x20` and 55,424 bytes `0x00`. The bytes are nonzero fill from
  the authoring encoder; they are not zero padding.
- **No consumer.** The native decoder appends the bytes to its main-data
  buffer and no granule ever reads them: the last granule ends before the
  window and no further frame exists (`mp3main_read_frame` stops).
- **No specification.** No format document gives the content of these bytes,
  and the authoring encoder is not identified. Other descriptions fit the same
  bytes (for example the big-endian word `0x2000`, or alternating `20 00`
  bytes from the window start); this record chooses one and claims no more.
- **Credit rests on RULING 4 (2026-12-20, maintainer)**, which admits exactly
  this class: main-data bytes after the last granule within reach of a further
  frame, holding a nonzero authoring-encoder fill pattern with a
  format-proven extent, no consumer and no specification. Its window clause
  covers only this window. The ID3v1 artist fill is a separate RULING 4 item,
  credited in [MP3 metadata fill](us_mp3_metadata_fill.md); the ID3v1 title
  residue stayed excluded until the maintainer's ruling of 2026-12-24 and is
  now credited in the same record.

### Typed description

`build/assets/mp3-stuffing/us/reservoir.json` holds the whole description:

```json
{"format": "conker-mp3-terminal-fill-v1", "fill_word": 32}
```

`fill_word` is an integer in 0..65535 (a `bool`, a float or any other type is
refused); it is written low byte first. The phase rule is fixed in the codec:
whole words from the window's first byte, an unpaired last byte zero. The
window length is the format bound above, not a field. Any other key in the
file is refused. One value occurs: 32 (`0x0020`), the same for all 453
streams; there are no per-stream parameters. `manifest.json` beside it pins
the format, the ROM, the field width and the five consumer spans.
`./conker mp3-assets recover-stuffing` backs up and restores both files; the
spectral build publishes them once, before its workers start, when they are
missing.

### What the codec does with a window

- `review_window(original)` first applies every zero-stuffing check above
  (placement, alignment bits, unreachable bytes), failing closed. It then
  reads the window: if the window is exactly the fill of its first word under
  the phase rule, the window joins the credited ranges and the contract
  records that word; otherwise the window is **left uncredited** (it stays raw
  backing) and the stream still builds. A planted byte anywhere in the window
  therefore removes the window from credit; it never enters it.
- The per-stream contract (`reviewed_stream`) records the credited ranges,
  a digest of their original bytes, whether the window is credited and the
  observed word. `reviewed_rule` requires every credited window of the bank
  to show one word, otherwise recovery is refused.
- `encode(records, rule)` appends the window from the rule after the zero
  stuffing; `encode(records)` still produces the zero stuffing only. The
  builder passes the rule only for streams whose window is credited, and the
  rule files are then part of that stream's source hashes, so an edit
  reschedules and re-verifies the build.
- A `fill_word` edit changes exactly the bytes the word owns: an edit of its
  low byte changes every even window byte, an edit of both bytes every byte of
  every whole word, and never the unpaired byte, the zero stuffing or anything
  outside the window. The build accepts only the reviewed value (32): any
  other word fails the original-stream contract with the fill-rule recovery
  hint (`recover-stuffing`), as every other typed edit of this family fails
  closed.
- `review_window` credits a window that follows one uniform word, not
  necessarily the rule's (an all-zero window counts as word 0). Such a window
  enters the contract and then fails the build against the bank rule, and
  `reviewed_rule` refuses recovery when credited windows disagree; this fails
  closed and does not occur on the US ROM (453/453 windows are `0x0020`).

This child leaves cue byte 2 to the cue family, where it is the typed field
`unconsumed_subtype` under RULING 4 ([cue fields](us_mp3_cue_fields.md)).
Storage after the last frame is unchanged by this child; its block residue is
credited by [block residue](us_mp3_block_residue.md).

## Change to an earlier record

[US MPEG final-frame fields](us_mp3_partial_frames.md) says "A byte with even
one unknown bit is wholly excluded." That remains the rule of the bounded
spectral encoder. The terminal alignment bits are no longer unknown: this
record proves them unownable and regenerates them as zero, so the final shared
byte of 54 streams is now credited through this child. The "unresolved
reservoir suffix" named there shrank to the bytes within reach of a further
frame, and since round 44 (RULING 4) those are generated as the fill window,
so no reservoir byte of any stream is left unresolved.

## Verification

`verify.py` (host) recovers every stream's typed frames from the ROM, writes
them to disk in the spectral family's format, re-reads only those files and
encodes. The same run from the pre-existing `build/assets/mp3-spectral/us`
inputs gives identical results (`verify_existing_inputs.log`).

- All 716 generated ranges equal the ROM (19,722 bytes).
- The ranges equal those of an independent bit-field reader that shares no
  code with the codecs, and equal the reviewer's independent derivation.
- Each range lies inside the bank-16 unreconstructed snapshot and inside this
  lane's spans; none overlaps the cue, mirror or miscellaneous bank-16 lanes.
- Composed with the bounded spectral output there is no overlap, every byte
  equals the stream, and the frame bytes left uncovered are exactly the bytes
  within reach.
- Typed edits reach output: a coefficient sign flip changes the shared byte in
  54 of 54 streams; lowering the last frame's `main_data_begin` shortens the
  zero run in 334 of 334 streams; a planted frame field is refused in 453 of
  453 streams.
- Original-byte edits: each of the 157,550 stuffing bits, set to one, is
  refused; 1,056 such edits were also run through the full review path.
  Inverting every byte within reach changes no review result.

`sandbox_check.py` runs the patched `mp3_spectral_build.packed_stream` and
`report_ranges` (see `integration.patch`) over the existing typed inputs of
all 453 streams: every composed stream equals the ROM stream, reported ranges
grow from 23,285,339 to 23,305,061 bytes, the added ranges are exactly the
716 verified ones, the per-stream source-hash set is unchanged, and output
without the new flag is unchanged. Stream bytes outside reported ranges fall
from 295,670 to 275,948 (historical lane sandbox figure, before the block
residue was integrated; the integrated build moved bank16 unreconstructed
from 170,017 to 146,018, residue copies included).

Fifteen focused tests (`test_mp3_stuffing.py`) use a synthetic stream built
without the codec whose bytes within reach are deliberately rule-free: a
shared byte, unreachable bytes, both together (which the ROM does not
contain), tails that cross frame boundaries and a cue, composition with the
spectral output, five different fills of the reach, typed edits, planted
fields, every nonzero stuffing bit, foreign placement and the build contract.

### Fill window (round 44)

Host Python over the 453 ROM streams, through the integrated codec:

- `review_window` credits the window of 453 of 453 streams, every one with
  the observed word `0x0020`: 110,463 window bytes, 2,078 per-frame ranges
  with the zero stuffing (130,185 bytes). The figures equal the first lane
  revision's independent derivation (`round-43/bank16-stuffing/superseded`).
- Of the 110,463 window bytes, 90,879 lie in the stuffing lane's own spans
  and 19,584 in the 296 span prefixes the survey had accounted to the block
  residue lane (`mirror_prefix_spans.json`); none lies elsewhere.
- `report_ranges` over all streams grows from 23,444,847 to 23,565,501 bytes
  (+120,654): the 110,463 window bytes plus 10,191
  [block residue](us_mp3_block_residue.md) copies of window bytes, which the
  residue child now credits through its existing derivation from sibling
  coverage (140,121 bytes in 465 ranges, was 129,930 in 599; 140,211 in 459
  since the ID3v1 artist fill). The residue code was not changed.

Nine further focused tests in `test_mp3_stuffing.py` (window fixtures built
without the codec): round trip for full, even, odd and cue-crossing windows
with every main-data byte covered; phase and unpaired byte; `fill_word` edits
change exactly the bytes the word owns (low-byte, both-byte and all-ones
edits) and round-trip through review; an exact rule schema (planted keys,
`bool`, float, string, out-of-range values refused); noise, a planted byte,
`0xFF` fill and a nonzero unpaired byte each leave the window uncredited
without failing the stream; every zero-stuffing bit still refused with a fill
window present; the build contract needs and follows the rule; one rule for
the bank; rule files publish, load, keep user edits and refuse planted
fields with the recovery hint. `test_mp3_spectral_build.py` drives a fill
window through `packed_stream`, `report_ranges` and the source hashes, and
`test_asset_build.py` checks that a rule edit reschedules the spectral build
and a deleted rule fails it.

## Acceptance

Integrated on round-43 (base `765c6350`): the child runs in
`mp3_spectral_build.packed_stream(..., include_stuffing=True)` before the block
residue child and adds its ranges in `report_ranges`; no input tree, receipt
family or report unit was added.

- Focused tests: `test_mp3*` 96 OK, `test_asset_build*` 53 OK,
  `test_objdiff*` 228 OK (1 skipped).
- `./conker build --assets`: `build/us/conker.us.z64: OK` (byte-identical US
  ROM); the 453 spectral parts re-encoded.
- Native objdiff report: data matched 64,341,944 -> 64,365,943 of 65,120,512
  (+23,999); `assets/storage/bank16/unreconstructed` 170,017 -> 146,018; all
  453 `audio/mp3/spectral/NNNN` units fully matched; 0 compile errors; total
  data unchanged.
- Of the +23,999 bytes, 19,722 are the stuffing ranges above. The other 4,277
  are [block residue](us_mp3_block_residue.md) copies whose source bytes this
  child now regenerates: the residue child is derived from whatever its
  sibling children cover (2026-12-20 ruling) and needed no change.

### Round 44: fill window (RULING 4)

Integrated on `claude/matching-round-44` (heavy gates on the batch tree; the
objdiff report on `9dd7392e` plus this change): the child generates the fill
window from `build/assets/mp3-stuffing/us/reservoir.json`, which the spectral
build publishes once and every stream with a credited window lists in its
source hashes; Make treats both rule files as required MP3 spectral inputs.

- Focused tests: `test_mp3*` 106 OK, `test_asset_build*` 54 OK,
  `test_objdiff*` 228 OK (1 skipped).
- `./conker build --assets`: `build/us/conker.us.z64: OK` (byte-identical US
  ROM); 453 streams, 23,565,501 reconstructed bytes; the rule file was
  published with `fill_word` 32. `./conker mp3-assets recover-stuffing`
  restores byte-identical rule files.
- Native objdiff report: data matched 64,419,716 -> 64,540,370 of 65,120,512
  (+120,654); `assets/storage/bank16/unreconstructed` 136,162 -> 15,508; all
  453 `audio/mp3/spectral/NNNN` units fully matched at 23,565,501 bytes;
  0 compile errors; total data unchanged.
- Of the +120,654 bytes, 110,463 are window bytes generated by this child
  (90,879 in the stuffing lane's spans, 19,584 in the residue lane's span
  prefixes) and 10,191 are block residue copies of window bytes, credited by
  the residue child's existing derivation (RULING 2), unchanged.
