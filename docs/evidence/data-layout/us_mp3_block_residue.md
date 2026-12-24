# US MP3 block residue after the runtime stream end

Status: **credited as a derived-fill family under the maintainer ruling of
2026-12-20** (see "Credit ruling"). At HEAD 140,211 bytes in 459 ranges are
regenerated in the 453 existing MP3 spectral stream units and leave
`assets/storage/bank16/unreconstructed`: the 125,653 bytes in 663 ranges
credited when the family was integrated (`179b1dbe`), plus 4,277 copies of
terminal reservoir zero stuffing that the stuffing child regenerates since
`fe2b1c21`, plus 10,191 copies of the terminal fill window that the same child
generates since round 44 (RULING 4), plus 90 copies of the ID3v1 artist fill
that the metadata padding child generates since round 44 (RULING 4,
`us_mp3_metadata_fill.md`); this family did not change for any of them. The game does not interpret these
bytes and no public format describes them; the credit rests on the ruling,
not on a consumer.

Every one of the 453 bank-16 streams is stored longer than its MPEG frames
(plus the 128-byte ID3v1 record where one is present). The surplus is 140,337
bytes. It is not audio, text or padding: it is what a fixed-size block buffer
still held when an authoring tool wrote its last blocks. One rule with two
constants reproduces all 140,337 bytes from the real stream. Until the ruling
of 2026-12-24 the credited part was the 140,211 bytes in 459 ranges whose source bytes were already
rebuilt from typed inputs by accepted families (125,653 bytes in 663 ranges
before the terminal-stuffing child, 129,930 in 599 before the fill window,
140,121 in 465 before the artist fill).
The other 126 repeat ID3v1 title residue that no accepted family regenerated
then. Since the ruling of 2026-12-24 the metadata fill child derives that residue
([record](us_mp3_metadata_fill.md#the-title-residue-ruling-of-2026-12-24)), so
this rule, unchanged, now credits all 140,337 bytes in 453 ranges.

## What the bytes are

Work in the pre-command stream: all frames in order, without the nine-byte `L`
records, with the copyright flag of the frames that carry a record cleared
(`0x08` of the fourth header byte), followed by the ID3v1 record if the stream
has one. Call its length `E` and the stored length in the same coordinates `N`
(stored size minus nine bytes per `L` record).

| Part | Rule | Streams | Bytes |
| --- | --- | ---: | ---: |
| Block grid | block `k` starts at `G(k) = 4 + 1020 k` | 453 | |
| Reflected | `k = (E - 4) div 1020`; for `E <= p < min(N, G(k+1))`: byte `p` equals byte `2 G(k) - 1 - p` (the previous block, reversed) | 453 | 139,897 |
| Repeated | for `G(k+1) <= p < N`: byte `p` equals byte `p - 1020` | 22 | 440 |

An independent model reproduces the same bytes: a 1,020-byte buffer filled
from the stream after a four-byte lead, written out per block, and reversed in
place after each complete block. The final short read overwrites only the
start of the reversed buffer (reflected part); a further write with nothing
read repeats the buffer (repeated part). `tests/test_mp3_residue.py` compares the codec
with this model. Which tool did this is unknown. The model is this record's
own; nothing in the game or in a published format confirms it.
1,020 is 255 four-byte words; no meaning is claimed for that.

Where the stored end falls: 177 streams end exactly on a block end, 254 inside
the completed block, 22 inside the following block (1 to 160 bytes). The tail
is 1 to 1,019 bytes long. What chose the stored length of the 276 streams that
do not end on a block is not known; the length is the `stored_size` of the
bank index and is not inferred here.

### The block constants are implied by the data

The lane's verification script (`verify.py`, a round-43 working file, not
committed) locates each reflection boundary without the constants, by
searching the real stream for the reversed tail. For the 383 streams with at
least 48 reflected bytes the boundary is unique. The greatest common divisor
of all boundary differences is 1,020 and every boundary is 4 modulo 1,020. The
real stream extends up to 964 bytes past a boundary, so no proper divisor of
1,020 can be the block size. Alternative grids `4+1019k`, `4+1021k` and
`5+1020k` change the output of every stream.

The constants are therefore not inputs. They are properties of the stored
population, fixed in the codec (`LEAD_BYTES`, `BLOCK_BYTES`), and nothing a
user could edit.

### The residue predates the L-command pass

220 streams carry `L` records. Applying the rule to the stored bytes with the
records in place reproduces none of them. Dropping the records but keeping the
copyright flag fails for 44 streams: 54 mirrored header bytes have the flag
clear where the live header has it set. In 49 streams a record's position
lies inside the mirrored window and the copy runs straight across it. The
block tool therefore ran first; the command pass later inserted records and
set flags in the real part only.

## Native evidence

The game treats the stored length as the file size and stops decoding at the
start of this storage. This proves the **extent** of the storage and that the
game gives its content no meaning. It does not and cannot prove the content
rule; that rests on the data alone.

| Function | Size | SHA-1 | Role |
| --- | ---: | --- | --- |
| `0x8001263C` (`func_8001263C`, `src/done/main/init_12560.c:55`) | 172 | `f6ad9d222cfa0f41da6e1e301eb988304e7e0a9a` | loads bank `0x16` entry through `func_8502B020`, passes ROM address and stored size to `mp3_play_file` |
| `0x151F2960` `mp3_play_file` (`lib/libultrare/src/libultrare/mp3/playback.c:92`) | 584 | `74aadcf8d5ba2966d309942aa17a294dd25a04e6` | stores `romaddr` and `filesize` |
| `0x151F3C4C` `mp3_handle_dma` (`playback.c:424`) | 300 | `9750a8e24b982adb20a6e2409ea664bce4186f13` | clamps every read to `filesize` (`playback.c:429`) |
| `0x151F85C4` `mp3main_start_file` (`mp3/main.c:160`) | 236 | `d9968272ac6ed79d6535b85a6530530db9fc86d2` | records the size, reads the first frame |
| `0x151F8088` `mp3main_read_frame` (`mp3/main.c:42`) | 1,340 | `521427169b03cfa6030a524615602579979aff31` | sync loop: returns 0 on a byte that is neither `0xff` nor `0xf3`; accepts a header only after `0xff` followed by one of the two |
| `0x151F86B0` `mp3main_continue_file` (`mp3/main.c:189`) | 436 | `07873affa142228a4e117b1993e2b16bee24b7e3` | sets state 3 when `mp3main_read_frame` returns 0; reads an `L` record only after a copyright frame |

All six spans are hashed against the US ROM (`mp3_residue_build.verify_consumers`).
`mp3_residue_build.runtime_stop` replays the sync loop on each stream's storage
after the last frame and rejects a stream whose storage would be accepted as
another frame:

- 156 tagged streams stop at the `T` of `TAG`; the reader never reaches the
  residue behind the record.
- 272 untagged streams stop at the first residue byte.
- 25 untagged streams stop at the second (9) or third (16) byte, for example
  `f3 ff 00`.

So the reader fetches 338 residue bytes across the 297 untagged streams as
failed sync probes and no other residue byte. Even for those 338 the game only
requires "not a frame sync"; it does not fix their value.

## Representation

**The family has no input of its own**, per stream or per family. There is no
`build/assets/mp3-residue` tree, no source file, no manifest on disk and no
recovery command. (The first draft wrote 453 identical `blocks.json` files;
that suggested a per-stream input which does not exist and was removed.)

The residue is a child of the spectral stream build, composed last.
`mp3_residue_codec.encode` takes the pre-command image of the *freshly
encoded* stream and a per-byte flag saying which image bytes were regenerated
in the same call. A residue byte is emitted only if its source byte was
regenerated. It never reads the original stream to produce residue.

Where the extent comes from, stated exactly:

- History of the first design (withdrawn; not the integrated path): in the
  lane's `verify.py` the stored length is the typed `stored_size` of the bank
  index (`index.json`), the tag offset is the typed audio end when a `tag.json`
  exists, and frames come from typed headers. No ROM-derived contract is read
  during the encode (the lane's isolated-encode audit logged every file
  opened: typed sibling inputs and the spectral codec's declared `decoder.c`
  table source only).
- In the integrated builder path (`packed_residue`) the stored length and the
  tag offset come from the **ROM-derived reviewed contract**:
  `reviewed_stream` takes `len(original)` of the checked backing stream and
  the tag offset of `metadata.reviewed_tag`, as the sibling children take
  their extents. It is the same number the typed index holds, but the
  integrated path does not read it from the index.

`reviewed_stream` (the decode side) fails closed: any tail byte that differs
from the rule, a real end exactly on a block start, a stream shorter than the
first block, a tail longer than one repeated block, or storage the native
reader would accept as a frame is rejected. An ID3v1 marker at the audio end
of a stream outside the reviewed metadata inventory is rejected as well.

The set of sibling children is defined in one place, the stream builder. It
passes the ranges it has just encoded; the residue contract is derived from
exactly those. A child added before the residue step (for example accepted
reservoir zero stuffing or tag fill) extends the residue with no change in
this family and no stored file to regenerate.

## Credited and uncredited bytes

| Bytes | Source of the repeated byte | State |
| ---: | --- | --- |
Figures at HEAD, recomputed from the build path (`report_ranges` children,
then `mp3_residue_build.reviewed_stream`) with host Python:

| Bytes | Source of the repeated byte | State |
| ---: | --- | --- |
| 125,653 | frame headers, side information, complete coefficient bytes, tag text | credited (2026-12-20 ruling); the pre-stuffing figure at integration (`179b1dbe`) |
| 4,277 | terminal reservoir zero stuffing regenerated by the stuffing child | credited since `fe2b1c21` (same ruling, no change in this family) |
| 10,191 | terminal reservoir fill window, within reach of a further frame | credited since round 44: the stuffing child generates the window under RULING 4 (same ruling here, no change in this family) |
| 90 | ID3v1 artist fill after the field terminator | credited since round 44 (`56c71c44`): the metadata padding child generates the artist fill under RULING 4 (`us_mp3_metadata_fill.md`); no change in this family |
| 126 | ID3v1 title residue after the field terminator | credited since the ruling of 2026-12-24: the metadata padding child derives the title residue (`us_mp3_metadata_fill.md`); no change in this family |

Credited 140,337 bytes in 453 ranges, uncredited 0. Before the title residue:
140,211 bytes in 459 ranges, uncredited 126 (before the artist fill
140,121 in 465, uncredited 216; round 43: 129,930 in
599, uncredited 10,407; 375 streams covered completely and 78 partly, 369 and
84 before the stuffing child). The
ranges lie inside the 453 unreconstructed spans that follow each stream's last
frame or tag. Before `fe2b1c21` the first 19,584 bytes of 296 of those spans
were final-frame stuffing outside every accepted family; the terminal-stuffing
child (`us_mp3_terminal_stuffing.md`) regenerates its zero part, and since
round 44 its fill window as well, so all 19,584 bytes are now credited by that
child.

The earlier projection of 130,020 bytes (written before the stuffing child,
assuming both the reservoir zero stuffing and the ID3v1 artist fill lane were
integrated) is superseded: only the stuffing child was integrated, and the
same generator yields 129,930 bytes with no change in this family. The
residue step stays last in both `packed_stream` and `report_ranges`; a child
added later is inserted before it.

## Checks

The checks below were run at integration (`179b1dbe`, before the stuffing
child) and describe that 663-range, 125,653-byte map.

The lane's `verify.py` (host Python, about 2.5 minutes with four workers), exit 0:

1. recovers the typed inputs of the accepted sibling families from the ROM
   for all 453 streams: coefficients, tag text, command fields, bank index;
2. re-reads only those files, encodes the real stream afresh (23,285,339
   bytes, all equal to the ROM and equal in extent to the bytes the report
   already credits) and derives the residue from the fresh bytes;
3. compares each of the 663 ranges with the ROM, with the contract the
   integrated builder would derive, and with the snapshot of unreconstructed
   ranges; ranges are sorted and disjoint;
4. confirms the complete 140,337-byte tail against the rule, replays the
   native sync loop, locates boundaries without the constants, and flips 3,564
   regenerated source bytes: each changes exactly its residue copies;
5. writes the 663 credited ranges (SHA-256 below).

The lane's integration check loaded `scripts/mp3_spectral_build.py` with the
residue step and packs all 453
streams from the accepted inputs under `build/assets` with a fresh encode.
Every stream reproduces its original; fresh ranges grow from 23,285,339 to
23,410,992 bytes (+125,653), the added ranges equal the 663 credited ranges,
no source hash key is added or changed, and no `mp3-residue` tree exists.

`tests/test_mp3_residue.py` covers the independent buffer model, the reflected and
repeated layouts, explicit holes for unregenerated sources, every single-byte
tail mutation, undefined layouts, other block geometries as negative controls,
command and flag handling in the image, the sync-loop replay, the absence of
any input, the contract following the children it is given, coefficient and
stored-length edits reaching the residue, and (against the patched builder
and report module) credit through the real linked-object comparison. The shared legacy
`fixture()` stream of the spectral and metadata tests has a 16-byte tail no
rule explains; those tests empty `residue.ENTRIES` to keep it outside the
inventory, and the one `build_parts` test uses a thread pool so workers see
that patch on spawn-based hosts (it no longer covers spawn workers).
`tests/test_asset_build.py` checks that editing either residue module
invalidates spectral packing although the family has no input tree.

History of the first design: independent confirmation by the round-43
reviewer of the lane (the span list is byte-identical to the 663-range hash
below): own index reader, own frame walker, own statement of the rule, ROM and
`regions.json` only; 140,337 tail bytes, 0 mismatches; the same 125,653-byte
map.

The integrated second design (the builder child above) was independently
reviewed on 2026-12-20: ROM-only re-derivation, 453 streams, 140,337 tail
bytes, 0 mismatches; credited 129,930 bytes at HEAD.

## Credit ruling

**Maintainer ruling, 2026-12-20:** the bank-16 MP3 "mirror" tail bytes earn
credit as a derived-fill family. Each byte is a parameter-free reflection of
bytes that are already credited, although no code or specification explains
the two geometry parameters (`LEAD_BYTES = 4`, `BLOCK_BYTES = 1020`).

Limits of the ruling, stated plainly:

- **ROM-fitted rule.** The block geometry and the reflect/repeat rule were
  recovered from the stored population, not from a tool, a format or game
  code. The model of a block buffer is this record's own.
- **No consumer.** The game reads at most 338 of these bytes, as failed sync
  probes, and gives none of them a value. The native evidence proves the
  extent only.
- **Credit follows credit.** A residue byte is credited only when its source
  byte is regenerated in the same build call; until the ruling of
  2026-12-24 the 126 title-residue bytes, whose source was not regenerated, stayed in `assets/storage/bank16/unreconstructed`
  (14,684 before the terminal-stuffing child credited 4,277 of their sources,
  10,407 before its fill window, credited under RULING 4, sourced 10,191 more,
  216 before the ID3v1 artist fill, credited under RULING 4, sourced 90 more).
- **This class only.** The ruling does not open other unread storage, nonzero
  fill or per-record constants (such as the two unconsumed `L` record bytes in
  `us_mp3_cue_fields.md`) to credit. The first of those bytes, the delimiter,
  was later exposed as the named field `unconsumed_delimiter` under the
  separate maintainer RULING 3 (2026-12-20); the subtype byte followed as
  `unconsumed_subtype` under the separate RULING 4 (2026-12-20).
  The MP3 terminal fill window is nonzero fill credited under the separate
  RULING 4 (2026-12-20) in `us_mp3_terminal_stuffing.md`, not under this one.

The conditions the family met when it was ruled in: (a) its extent is fixed by
a typed field the game consumes (index `stored_size`, passed to
`mp3_play_file`); (b) every byte is a parameter-free function of bytes
regenerated in the same build, with no stored value of any kind; (c) the rule
holds for 453 of 453 streams and 140,337 bytes with no mismatch, and the
negative controls above fail; (d) the per-byte regenerated flag gates credit.

Written rules that said otherwise now cite this ruling:
`us_mp3_metadata_fields.md` (storage after the tag records),
`us_mp3_layout.md` (unknown audio tails), `us_mp3_spectral_reconstruction.md`
and `us_mp3_partial_frames.md` (trailing storage) and `docs/objdiff.md`.

## Integration and validation

The residue is a child of `scripts/mp3_spectral_build.py`:
`scripts/mp3_residue_codec.py` holds the rule and `scripts/mp3_residue_build.py`
the contract, consumer hashes and `packed_residue`. `packed_stream` takes
`include_residue=True` (only with `include_partial`) from
`prepare_mp3_spectral_stream` in `scripts/objdiff_data_targets.py`;
`report_ranges` adds the residue ranges last. No new report unit, input tree,
source hash or CLI command; the Makefile adds both modules to
`MP3_SPECTRAL_CODEC_DEPS`.

Validation on the round-43 branch (base `5a13cb76`):

- `./conker test -p 'test_mp3*'`: 80 OK; `test_asset_build*`: 53 OK;
  `test_objdiff*`: 228 OK (1 skipped).
- `./conker build --assets`: `build/us/conker.us.z64` byte-identical to the US ROM.
- `./conker objdiff report`: data matched 63,898,486 -> 64,024,139 / 65,120,512
  (+125,653); the 453 spectral units are fully matched at 23,410,992 bytes;
  `assets/storage/bank16/unreconstructed` 295,670 -> 170,017 bytes; 0 compile
  errors.
- After the terminal-stuffing child (`fe2b1c21`) the residue credits 129,930
  bytes (+4,277) and bank16 unreconstructed fell 170,017 -> 146,018 (both
  children together).
- After the fill window (round 44, RULING 4) the residue credits 140,121
  bytes in 465 ranges (+10,191, ranges merge across the newly generated
  sources), with no change to this family.
- After the ID3v1 artist fill (round 44, `56c71c44`, RULING 4) the residue
  credits 140,211 bytes in 459 ranges (+90, ranges merge across the newly
  generated fill), with no change to this family; 126 title-residue copies
  stayed uncredited.
- After the ID3v1 title residue (ruling of 2026-12-24) the residue credits all
  140,337 bytes in 453 ranges (+126), with no change to this family.

ROM SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Researched on `8e541b4e`; integrated on `5a13cb76`.
Credited span list SHA-256 (sorted ROM `[start, end]` pairs, `json.dumps` plus
newline): with the title residue (453 ranges, 140,337 bytes)
`cf87dd3ac58d495e4f9a0acc58792f6a899c8c7a156b17fb9637a1456b53c815`; before
it (459 ranges, 140,211 bytes)
`7968a16aa70d7fffb791dceb1137819ecb653ff411457501dd7230eda0087faa`; before
the artist fill (465 ranges, 140,121 bytes)
`af5aadd1fb9adccfa0e8a7dd1871cea2c94408ae25376455fb61e2ffa818ba0c`; before
the fill window (599 ranges, 129,930 bytes)
`0d973055fd7b5479a49e1c7269803590e82831dbe15a47711a36296a4de65148`; at
integration, before the stuffing child (663 ranges, 125,653 bytes)
`16f0bf39dcbe3378b0bf768fb659f44e9fb306cd59bc22b524267c6d51ff8f56`.
