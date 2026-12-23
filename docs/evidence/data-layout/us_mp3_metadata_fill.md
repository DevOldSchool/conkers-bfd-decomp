# US MP3 source metadata field fill

Accepted under **RULING 4 (2026-12-20, maintainer)**. The second adversarial
review found every mechanical claim correct but rejected the family on the
credit standard: no game code reads the bytes, the primary ID3v1 text names
zero as the fill value and gives bytes after a field's first zero no meaning,
the written padding exception covers zero bytes only, and an accepted record
([us_mp3_metadata_fields.md](us_mp3_metadata_fields.md)) excluded these exact
bytes. After being shown the ruling-gated round-43 items and told that
accepting them loosens the credit standard, the maintainer directed that they
be integrated. Credit for these bytes rests on that ruling, not on a consumer
or on the format.

This batch reconstructs **2,265 bytes**: the fifteen spaces that follow the
artist terminator in 151 ID3v1 records of MP3 bank 16 (one span per record).
Text, terminators, marker and genre stay with the existing
[metadata field family](us_mp3_metadata_fields.md). The block residue child
([us_mp3_block_residue.md](us_mp3_block_residue.md)) repeats 90 of these bytes
(15 in each of entries 21, 212, 219, 221, 302 and 313); it credits them
through its existing sibling-coverage derivation, with no residue code change.

RULING 4 credits uniform fill only. The 21 bytes after the title terminator of
the same records (3,171 bytes), and the 126 residue bytes that repeat them, are
not uniform and were excluded here on 2026-12-20. The maintainer's ruling of
2026-12-24 reverses that exclusion: see
[the title residue](#the-title-residue-ruling-of-2026-12-24). The sections below
describe the artist fill as accepted on 2026-12-20, except where they say otherwise.

## Scope change to an accepted record

`us_mp3_metadata_fields.md` excluded all 5,436 bytes after field terminators
and stated "No arbitrary byte override or inferred trailing fill is
supported". This family narrows that exclusion for one case: a remainder that
is a single repeated printable character, with the character as a typed input
and the extent fixed by the field width. It adds no byte override. The
exclusion held for every other remainder until the ruling of 2026-12-24, which
reverses it for the title residue of the same 151 records and for nothing else.
The narrowing here is covered by RULING 4 for the 151 artist fills only
(`verify_entries` pins both scopes).

## Format and boundary

An ID3v1 record is 128 bytes: a three-byte marker, four 30-byte text fields
(title, artist, album, comment), a four-byte year and a one-byte genre code.
Sources, both fetched on 2026-12-19:

- Library of Congress format description
  [fdd000107](https://www.loc.gov/preservation/digital/formats/fdd/fdd000107.shtml):
  125 bytes of data, four fields limited to 30 bytes, one to 4 bytes and a
  one-byte genre code.
- [Wikipedia, ID3, section ID3v1](https://en.wikipedia.org/wiki/ID3#ID3v1): a
  128-byte segment with 30 bytes each for title, artist, album and comment.

These are the offsets and widths the existing codec already carries
(`scripts/mp3_metadata_codec.py`, `FIELDS`), and this codec takes them from
there. Those two pages give widths only. The primary ID3v1 text (id3.org,
mirrored at `https://id3lib.sourceforge.net/id3/id3v1.html`, fetched by the
reviewer on 2026-12-19) does say how a short field is completed, and it is
adverse: unused bytes of a field are filled with binary zero, and readers are
expected to stop at a field's first zero byte (ID3v1.1 relies on this to hide
a track number behind a zero). So the format gives these spaces no meaning:
they sit after the point where the format's readers stop, and space is not
the format's fill value. Nothing here relies on a fill rule: the fill
character is an input, not an inference.

Every text field has a fixed width, so a field whose text ends early still
occupies its full width. The extent of a fill is therefore not stored. It is
`width - len(text) - 1` bytes starting one byte after the terminator, where
`text` and `terminated` are the typed values in the existing `tag.json`. For
the artist it ends at tag offset 63, where the already credited album field
begins.

All 151 records are identical:

| Tag offset | Bytes | Content | Source |
| ---: | ---: | --- | --- |
| 0 | 3 | `TAG` | existing family |
| 3 | 9 | `untitled` and NUL | existing family |
| 12 | 21 | ` /c:"" /a:"Robin Bean` | **derived; ruling of 2026-12-24** |
| 33 | 15 | `Robin Beanland` and NUL | existing family |
| 48 | 15 | fifteen spaces | **this family** |
| 63 | 30 | thirty spaces (album, no NUL) | existing family |
| 93 | 4 | `2000` | existing family |
| 97 | 30 | 28 spaces and `00` (comment, no NUL) | existing family |
| 127 | 1 | genre `0` | existing family |

The other five tagged streams (entries 118, 119, 141, 142 and 175) store the
same title and artist with no terminator, padded to 30 bytes with spaces. They
have nothing for this family.

## Native evidence

No game code reads these bytes. No native code interprets a tag at all, and
none reads the record as audio. Two routines bound what the game can read from
a stream; both are pinned by SHA-1 in `READER_SPANS` and checked before any
input is created:

| Function | Size | SHA-1 | Source |
| --- | ---: | --- | --- |
| `mp3_handle_dma` `0x151F3C4C` | 300 | `9750a8e24b982adb20a6e2409ea664bce4186f13` | `lib/libultrare/src/libultrare/mp3/playback.c` (line 424) |
| `mp3main_read_frame` `0x151F8088` | 1,340 | `521427169b03cfa6030a524615602579979aff31` | `lib/libultrare/src/libultrare/mp3/main.c` (line 42) |

`mp3main_read_frame` reads one byte and returns 0 unless it is `0xFF` or
`0xF3` (`main.c` line 67). A tag begins with `T`, so decoding ends at tag
offset 0 in all 151 streams. `mp3_handle_dma` clamps each read to the indexed
stream size. `mp3main_continue_file` (`main.c` line 189) reads a nine-byte
record after a copyright-flagged frame, which is the rule used to place the
tag from typed frame headers. The
[stream reconstruction record](../libraries/libultrare_us_mp3_stream_reconstruction.md)
gives the function bounds.

The meaning of the fill is "remainder of a fixed-width field of a public
format", nothing more. That is the same footing as the 14,532 text bytes of
the existing family, which has no game consumer either and already credits the
30 album spaces of these records as text.

## Representation

`build/assets/mp3-metadata-padding/us/<entry>/padding.json`:

```json
{
  "format": "id3v1-field-fill-v1",
  "fields": {
    "artist": {"kind": "fill", "character": " "}
  }
}
```

- `fill` is the only form: one printable character repeated to the field
  width. One typed character regenerates 15 bytes per record.
- There is no text, byte, hex or override form. A source entry with any other
  `kind`, any extra key, a character that is not exactly one printable ASCII
  character, or a field that has no bytes after a terminator is rejected.
- `decode` emits a field only when every byte after its terminator is the same
  printable character. Any other remainder (two distinct values, a NUL, any
  non-printable byte) leaves the field absent. An absent field cannot be
  described by any source.
- `encode` accepts a subset of the terminated short fields and produces only
  the fields it is given. Which fields a reviewed source must name is pinned by
  `manifest.json`: its `ranges` and `padding_sha256` must be reproduced
  exactly, so a source that drops the artist or adds the title is refused.
- The source holds no offsets, lengths or byte values. Editing the tag text
  moves the fill and changes its length.

The builder pins the reviewed scope in `verify_entries`, which the spectral
builder runs over the whole checked stream set: each of the 151 entries must
own exactly one range, `[tag + 48, tag + 63)`. A stream that owns nothing,
another field or a different extent stops the build. The artist-only scope
rests on this check: `packed_stream` and `report_ranges` alone would credit
any uniform printable remainder, and both the build and the report path call
`reviewed_streams`, which runs it. The build accepts only the reviewed
character (the original-stream contract refuses any other).
`reviewed_padding` returns `None` for a record with no uniform remainder, so
no source directory is created for it and no credit is added.

### Why space

The character is a typed input, but its value is corroborated inside the ROM:
the album field of the same records is 30 spaces, the comment is space-filled
up to its last two characters, and the five sibling records pad the same title
and artist with spaces to the full width.

## The title residue (ruling of 2026-12-24)

This section was called "The title residue stays excluded". The maintainer's
ruling of 2026-12-24 reverses that exclusion for 3,297 bytes: the 21 bytes in each
of the 151 records (3,171), and the 126 bytes of block residue that mirror them in
entries 21, 212, 219, 221, 302 and 313. Nothing in this record allowed them before,
and no new evidence about their meaning was found; credit rests on the ruling.

**Rule.** The bytes after the title's terminator are
`(K + artist)[:30 - len(title) - 1]`. `artist` and `title` are the typed texts in
the existing `tag.json`. `K` is the 11 characters ` /c:"" /a:"`, one constant for
all records (`INFERRED_TAGGER_SWITCHES` in `scripts/mp3_metadata_padding_codec.py`).
`codec.title_remainder` applies it. Nothing is stored per stream: `padding.json`
still has no form for these bytes, and the manifests are unchanged.

**What is transcribed.** `K` is copied from the ROM, not derived. The nearest
precedent is the artist fill character of RULING 4, but that is one repeated
character and this is an 11-character text. The other ten characters are taken from
the typed artist.

**The mirrors.** The accepted [block residue](us_mp3_block_residue.md) rule
produces the 126 copies once their source bytes are generated. It needed no change
and no data for those entries.

**Refusal.** `verify_entries` runs in every build and report. It stops them if one
of the 151 entries has any other byte in tag offsets 12 to 32.

What follows is the reading of these bytes recorded on 2026-12-20. It is still
only a reading.

The 21 bytes after the title terminator read like part of a command line
(` /c:"" /a:"Robin Bean`; the last ten characters equal the start of the
artist text). That is an observation from one distinct sample. The tool that
wrote the tags is not identified: two web searches on 2026-12-19 for an ID3
tagger with `/t:`, `/a:` and `/c:` switches found only tools with dash
switches (id3, id3tool, id3tag, tagmp3). The format gives bytes after a
terminator no meaning and no game code reads them.

An alternative reading, untested and left open by the review: one mechanism
reproduces both the title and the artist field of the stored record, namely
copying 30 bytes from the tool's argument buffer after the opening quote and
replacing the closing quote with NUL, assuming the buffer is space-padded past
the end of the line (`review/r2/residue_model.py` in the round-43 lane). Under
that reading the artist spaces are argument-buffer padding, not field fill;
the bytes are the same, the meaning is not proved either way.

An earlier draft of this lane stored those bytes as a printable `text` entry.
Review rejected that as the arbitrary byte override the metadata record
declined, and it was removed. This record then said that the bytes can only be
credited if the tool is identified from public documentation and the 21 bytes are
derived from a typed argument list and the artist text. The ruling of 2026-12-24
drops the first condition: the tool is still not identified, and the constant is
named as an inference. No stored text entry was added.

The tracked guard `tests/test_mp3_metadata_build.py` is unchanged by this
family. Its fixture has `UNEXPLAINED` residue after a title terminator, which
has no uniform remainder, so no fill source is created and the residue stays
uncredited.

## Independent checks

`verify.py` (host, read-only on tracked files) recovers `index.json`,
`stream.json`, `tag.json` and `padding.json` from the ROM, then re-reads only
those files:

- the stream start comes from the typed bank index, the tag offset from the
  typed frame headers (frame sizes plus nine bytes per copyright-flagged
  frame), the extent from the typed tag text and the bytes from `padding.json`;
- all 151 fresh spans equal the ROM, and each is exactly one unreconstructed
  range of the round-43 snapshot;
- the claim equals the list the reviewer accepted
  (`claimed_spans_fill_only.json`), and the claim plus the 151 title-residue
  spans is exactly the 302-span lane list;
- a raw read without the codec finds the artist NUL at field offset 14 and
  fifteen spaces up to the album field in all 151 records;
- text plus fill produce bytes 0-11 and 33-127 of every record and nothing in
  bytes 12-32;
- placement agrees with the independent walker
  `mp3_assets.parse_mp3_cue_stream`;
- `verify_entries` over all streams returns 151 entries and 2,265 bytes;
- the build module's manifest path returns the same spans for all 151 entries,
  and **755 on-disk edits** (changed character, dropped artist, title as fill,
  title as text, title as a bare string) are all refused;
- **5,889 mutations**: a changed character changes exactly its 15 bytes, a
  longer tag text moves the fill by one byte, a fill for an unterminated field
  is refused, one changed byte in the remainder removes the field from the
  decode, every non-fill form for the title is refused, and no fill character
  reproduces the title residue;
- the five space-filled records decode to no fill and no other stream holds a
  tag at its audio boundary.

`preview_check.py` runs the patched spectral builder on the real streams,
including `verify_entries`. For all 151 entries the composed stream equals the
original and the report ranges grow by exactly one 15-byte range: 2,265 bytes,
equal to `claimed_spans.json`.

Eleven focused tests cover the single form, derived extents, exact edits,
unowned non-uniform remainders, 34 rejected source shapes, the entry pin,
records with no source, source preservation, explicit recovery, source races
in both `padding.json` and `tag.json`, and credit through the linked stream
object. The existing metadata, cue and spectral suites pass unmodified with
the patched builder (41 tests on the host).

## Limits

- **Policy.** Credit rests on RULING 4. Without it this family is worth 0
  bytes; dropping the two modules and their wiring reverses it, nothing else
  depends on it.
- **No consumer.** No game code reads the bytes. **Adverse format text.** The
  primary ID3v1 text specifies zero fill and stops readers at the first zero;
  the meaning of the spaces is not proved (fill, or argument-buffer padding).
- **One sample.** All 151 sources are identical: one character, one field.
- **Title residue.** 3,171 bytes and the 126 residue copies are credited only by
  the ruling of 2026-12-24. All 151 cases are one distinct observation, and 11 of
  the 21 characters are transcribed.
- **Out of scope.** Storage after the 128-byte record, terminal reservoir
  stuffing and the cue record bytes are separate families.

## Integration (round 44, batch 5)

Wired per the lane's `INTEGRATION.md`, by hand on the current tree (the
preview patches predate the stuffing and residue children):
`scripts/mp3_metadata_padding_codec.py` / `mp3_metadata_padding_build.py`
moved unchanged; `mp3_spectral_build` verifies the readers and the entry pin
in `reviewed_streams`, adds `include_padding` to `input_hashes` and
`packed_stream` (after the cue child, before stuffing and the residue, which
stays last), adds the fill ranges to `report_ranges`, initializes the child in
`prepare_candidate` and checks it in the batch source check;
`objdiff_data_targets.prepare_mp3_spectral_stream` passes `include_padding`
at its three call sites; Makefile `MP3_METADATA_PADDING_*` block; `./conker
mp3-assets recover-metadata-padding --entry <id>`.

Tests: `tests/test_mp3_metadata_padding.py` (eleven tests) now uses the
terminal-stuffing stream fixture with the residue inventory patched out, as
`test_mp3_metadata_build` does, because `report_ranges` reviews the stuffing
child (spectral byte count 233 -> 414; the tracked-ranges helper adds the
stuffing ranges). `tests/test_mp3_residue.py`: the report fixture's tag title
remainder is now the real non-uniform residue, the composed options include
the fill child, the added residue count was then `1020 - (65 + 21 + 29 + 29)` (as
of 2026-12-20: the 15 artist-fill copies credited, the 21 title-residue copies
not; since the ruling of 2026-12-24 it is `1020 - (65 + 29 + 29)`) and
the unit has 9 source inputs. `tests/test_asset_build.py`: stubs plus a Make
test that fill edits and deletions reach the spectral builder.
Acceptance: +2,265 fill bytes in 151 spectral units plus 90 residue copies credited by sibling coverage (bank-16 unreconstructed 15,508 -> 3,297 for the batch, = 9,856 cue + 2,265 + 90); the 126 title-residue copies stay out. Gates on the batch-5 tree (the three batch-5 commits): test_scene* 44 OK, test_mp3* 117 OK, test_asset_build* 55 OK, test_objdiff* 228 OK (1 skipped); `./conker build --assets` byte-identical US ROM (`build/us/conker.us.z64: OK`, 305 s); native objdiff report 0 compile errors, data matched 64,778,545 -> 64,796,972 / 65,120,512 (+18,427 for the batch), report sha256 `4141a1eae955530b2162ae1ab526356fb78e0905f8f5d08bdc0a57570632c96a`; progress check valid; diff --check clean.

## Title residue checks (2026-12-24)

`scripts/mp3_spectral_build.py build-parts` rebuilt all 453 streams from the
existing typed inputs and compared them with the ROM. The generated ranges now cover
every stored byte of every stream (23,581,009 bytes), including all 157 ranges (3,297
bytes) that the storage map listed for this residue. `verify_entries` returns 151
entries, 2,265 fill bytes and 3,171 title bytes. Tests: `tests/test_mp3_metadata_padding.py`
(the rule, its refusals, and all 151 remainders and six mirrors against the ROM) and
`tests/test_mp3_residue.py` (the 21 mirrored copies are now credited).
