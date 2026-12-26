# US B1 sound-bank reconstruction

The B1 control and 26 bounded external regions are rebuilt from typed native
records. They total 434,837 stored bytes: 4,885 bytes of freshly compressed
control and 429,952 external bytes. This record first kept twenty-five
external spans, 656 bytes in total, as raw inputs without credit. The
maintainer's ruling of 2026-12-24 reverses that exclusion: they are now rebuilt
as [marker lists](#marker-lists-ruling-of-2026-12-24).
ADPCM sample payloads remain outside this change.

## Consumer and format evidence

The [audio runtime evidence](../assets/audio/us_non_mp3_audio_assets.md) identifies
bank `0x17` entries 0, 1 and 2 as compressed control, external sound-bank data
and sample storage. The full loader function at ROM `0x8180` (856 bytes) is
pinned before reconstruction. The complete matched `audio/bnkf.o` object at
`0x128D0:0x12D80` proves the B1 revision, bank/instrument counts, encoded external
addresses, relocation bases, native sound/wave pointers and unpatched flags.
Its [reconstruction evidence](../libraries/libultrare_us_sequence_helper_reconstruction.md)
includes all seven functions and final object padding.

The complete matched `audio/n_load.o` object at `0x214F0:0x22040` is also pinned.
The native loader derives predictor-book size from order and predictor count,
copies the sixteen loop-history samples, and consumes sample offset, length,
loop start/end/count and signed book coefficients. See the
[audio engine evidence](../libraries/libultrare_us_audio_engine_reconstruction.md).
The source layouts in those matched objects agree with the typed graph parser.

Control contains a B1 header, one bank, 170 instrument addresses, the embedded
first instrument and its 1,762 encoded sound addresses. All 7,768 decoded bytes
are rebuilt, including four explicit zero suffix bytes. Fresh zlib level-nine
RZIP compression reproduces all 4,885 stored bytes; there is no stored-byte
fallback.

External records contain 169 instruments, 2,786 sounds, 2,786 envelopes, 2,786
key maps, 2,786 ADPCM wavetables, 2,786 predictor books and 491 loops. Native
record fields cover 399,840 bytes. Another 30,112 bytes are explicit zero gaps
of two, four or eight bytes between the referenced records. Nonzero gaps are
never emitted by the typed encoder and split the external candidates into
26 contiguous regions. All known reserved bytes and initial patch flags must
be zero. Counted arrays and signed native field widths are checked.

The wave-table word at `+0x14` remains neutrally named `conker_field_0x14`.
The native patcher explicitly clears it; 2,761 stored values are zero and 25
are 112. Reconstruction preserves this native field without assigning it an
unproven meaning.

Correction of 2026-12-24: this section used to say that the 25 excluded spans
were "separate exclusions, not an extension of that field". That was wrong. The
word locates them: see the next section.

## Marker lists (ruling of 2026-12-24)

The 25 spans (656 bytes) are credited by the maintainer's ruling of 2026-12-24.
This reverses the exclusion recorded here before.

**Where they are.** Credited data gives both ends of every list, in 25 of 25
cases:

- Exactly 25 of the 2,786 wave records hold 112 at `+0x14`; the others hold
  zero. Taken from the offset of the wave's own sound, like the sound's other
  pointers, 112 is the first byte of the list. Eight zero bytes separate it from
  the end of the predictor book.
- All 25 sounds belong to instrument 0, so the control addresses them with
  encoded external pointers. The low byte of such a pointer is the fetch size
  minus one (`(value & 0xFF) + 1`, `src/main/init_8F90.c`). The sound's
  offset plus that size is the end of the span.

**What they hold.** Every list is a run of six-byte records, then `FFFF 0000`,
then zeros up to an eight-byte boundary. A record is a halfword that rises within
its list, a byte `0x42`, a zero byte, a byte that is 1 and 0 in turn, and a zero
byte. There are 22 lists of two records, two of four and one of six: 448 list
bytes and 208 bytes of zero gap and alignment.

**What is not known.** No reader of the contents is known, and the native patcher
clears the word that points at them. The field names `position`, `unknown_42` and
`flag` claim no meaning. A plain sample position is doubtful: in the span at
external offset `0x29B38` (its list starts at `0x29B40`) the second value is 11,488, but its wave has only
11,168 samples.

**Source form.** Each list is a part `marker-<offset>` with a `records.json` that
stores only the markers. `sound_bank_codec.encode_marker_list` derives the gap,
the terminator, the zero members and the alignment. It takes the start from the
`+0x14` word and the end from the size byte, both read from the typed control and
region records of the same build, and refuses a list that they do not locate. A
nonzero byte in a zero member, a value other than `0x42` or a position that does
not rise is refused too. The profile splits are named
`audio/bank17/sound-bank/marker-lists/<offset>`.

## Source, linker and report path

`./conker audio-assets build-sound-bank` reviews the checksum, complete consumer
spans, typed graph, exact profile partition and independently encoded bytes.
Editable `manifest.json` and `records.json` files live under
`build/assets/sound-bank-build/us/control/` and one directory per external
region's eight-digit hexadecimal offset; marker lists use `marker-<offset>`. Generated records remain ignored.
Missing complete folders initialize from the reviewed ROM. Malformed or partial
folders fail without replacement. Explicit recovery,
`./conker audio-assets recover-sound-bank --part <control|offset|marker-offset>`, retains
the entire previous directory under the ignored recovery path.

This paragraph and the next describe the state before the marker lists were
credited. The US profile now has 322 bank-17 splits. The external entry occupies 26 typed
regions and 25 raw exclusions in its original position. The boundary verifier
rechecks the entire bank against native descriptors and graph extents. Make
links typed control/region objects from freshly generated parts and keeps the
unknown spans on their ordinary raw extraction path. Missing inputs and parts
invalidate the packer; unchanged output preserves timestamps.

Native objdiff compares each actual ROM linker object with a separately built
original-ROM target. It rechecks editable inputs and linked-object hashes.
The 27 reconstructed extents are subtracted exactly once from bank-17 raw
storage. The 656 excluded external bytes, sample payloads, sequence metadata
and padding stay in the denominator with their existing reconstruction status.

## Validation

The production builder reconstructs all 27 parts exactly. A repeated private
candidate build preserved all source and output modification times. All 136
native field mutations changed rebuilt bytes; all six consumer endpoint
mutations were rejected. Tests cover array counts, reserved fields, typed
values, gaps and overlaps, unknown-byte exclusions, fresh compression, source
preservation, recovery, actual objdiff candidates and Make invalidation.

The part inventory (`us_sound_bank_reconstruction.json`, in Git history) records exact bounds
and hashes of the 27 parts accepted first. The 25 marker-list parts of the ruling
of 2026-12-24 are not in that list; their bounds are the `bank17-marker` ranges
of [the storage map](us_unreconstructed_storage.json), and the tests pin their
count, size and one hash over all 25. The full Docker suite passed 2,409 tests with eight skips. All 27
actual linker objects reproduce their original bytes, and the full 67,108,864-byte
US ROM is identical (SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`).
All 1,412 existing model and sequence source files retained their hashes.

The fresh native report contains 8,610 units with no compile errors. All 27
sound-bank units match completely, adding exactly 434,837 matched and complete
Data bytes. Only the unreconstructed bank-17 unit shrinks; every other prior
unit, Code measure and the 65,120,512-byte Data denominator remains unchanged.
Matched Data is 10,350,633 bytes (15.894582%); complete Data is 10,349,865 bytes
(15.893403%). The source snapshot is current.

- Source fingerprint: `7090d3ebfdb3a8572329b2d6867b05c870f4b56d818283ca66c89a82d6b36187`.
- Report SHA-256: `a7598fd920493a2fef7ebaf2c6656b2bb52c0375cdd661e3040b92cab72f278e`.

Private logs and audits are under `build/sound-bank-*`.

The numbers above are those of the original 27-part change. With the marker
lists the builder reconstructs 52 parts, 435,493 stored bytes, and no byte of
bank-17 entry 1 stays raw. `scripts/sound_bank_build.py build-parts` compared all
52 with the ROM; the 25 list parts equal the 656 stored bytes (SHA-256 of the
lists in ROM order
`4436141dfdd8c3a0f0dfabbcc911e209b77a582d99cb30fc74957956c7e0c0fd`).
