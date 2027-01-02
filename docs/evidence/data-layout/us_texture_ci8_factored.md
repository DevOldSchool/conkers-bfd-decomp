# US 64x127 CI8 source image (runtime flat resource 3512)

Evidence record for `scripts/texture_ci8_factored.py` (round 43, lane
`flat-misc`). US ROM SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

One flat RZIP entry is rebuilt, **1,152 stored bytes**:

| Runtime ID | Stream ordinal | ROM span | Stored | Decoded | Reviewed reading |
| ---: | ---: | --- | ---: | ---: | --- |
| 3512 | 3510 | `0x696560..0x6969E0` | 1,152 | 8,640 | CI8 64x127 image + 256-entry TLUT |

**No consumer was recovered.** This is a storage contract in the scope of
`hud_additional_artwork.ARTWORK`: format and source geometry of the complete
payload, with no consumer, placement or rendered appearance. The contract's
scope string says `no-recovered-consumer` and must keep saying it.

**Credit ruling.** Maintainer RULING 1 (2026-12-20): a flat texture that
rebuilds byte-exact from a PNG plus manifest under a reviewed format contract
earns credit even when no game consumer is located (precedent:
`hud_additional_artwork`); all round-43 flat lanes are treated alike. The
1,152 bytes are credited under this ruling. (The lane's draft held the bytes
back pending this ruling; that condition is now met.)

The lane's other entries 1035 and 1036 stayed unreconstructed here and are
credited since 2026-12-25; see "Not reconstructed". 184 was approved on 2026-12-24 (same section).

## What kind of evidence this is

`texture_ci8_factored.IMAGES` is a reviewed table with one row,
`3512: (64, 127, TMEM odd-row layout)`. The rules in the module do not classify
flat entries and were not used to find this one. They are guards: they fail
the build if the payload stops supporting the reviewed row. None of them would
justify adding a second row without its own review.

| Statement | Status |
| --- | --- |
| The entry decodes to 8,640 bytes and a fresh zlib-9 stream of the re-encoded payload equals the stored bytes | Verified (`verify.py`, reviewer's independent rebuild) |
| The last 512 bytes are a TLUT for the 8,128 bytes before them | Inferred from a game rule plus the payload (below); the rule was not observed acting on 3512 |
| The plane is 64 wide, 127 high, TMEM odd-row layout | Reviewed, confirmed by a measure whose margin is calibrated on seven cases |
| The game loads or draws 3512 | Not shown. No reference found |

## Storage

### TLUT position (inferred)

`func_1510CE60` (`asm/nonmatchings/game_139FC0/func_1510CE60.s`, 652 bytes,
SHA-1 `9a12376e197e0ae05d6d351d5d538865aa7dcc68`) resolves display-list
resource words. With mode bit 0 set (`0x1510CFBC: andi t9, t1, 1`,
`0x1510CFCC: beqz t9`) it replaces the loaded address by
payload + decoded size - `0x200` (`0x1510CFD4..0x1510CFE4`). This is the rule
the tracked direct CI8 contracts rest on (`docs/rzip-assets.md`, "Direct CI8
storage contracts"). The module authenticates the function hash and the six
rule instructions.

No resource word naming 3512 was found, so the rule was **not observed acting
on this resource**. The TLUT position is an inference from two things
together:

- the rule gives the only position at which the game addresses a 256-entry
  palette of a flat resource;
- the payload fits that position exactly: the 8,128 bytes before
  end - `0x200` use the values 0..11 and no others, the twelve words at
  end - `0x200` are twelve distinct opaque RGBA5551 greys (`0x0843, 0x0001,
  0x318D, 0x18C7, 0x2109, 0x294B, 0x1085, 0x39CF, 0x4A53, 0x5AD7, 0x5295,
  0x4211`, grey levels 0..11, each once), and all 244 words after them are
  `0x0000`.

### TLUT coupling guard

The module requires: used indices are exactly 0..n-1, at least two slots are
unused, and every unused slot holds one word that no used slot holds. On the
tracked catalog at the time of this run (`calibrate.py`, `calibration.json`)
the rule passes on 1,975 of 2,692 reviewed single-level CI8 textures and on
none of 3,793 reviewed textures of other formats. (The CI8 set comes from the
`ci8-proven`, `tiled-views`, `model-*` selector/material/binding, CPU
descriptor and object-light families; none is from `hud-additional-artwork`
or a `model-storage*` size-class family.)

The rule is **necessary for this reading, not sufficient for another entry**:
717 genuine CI8 textures fail it, and a payload that passes it is not thereby
a CI8 image. It guards one row.

## Geometry

The table commits 64x127 with the TMEM odd-row layout (the two 32-bit halves
of each 8-byte group exchanged on odd rows, as in the other flat CI
textures). The module admits the row only if the measure confirms it: over
every factorisation of the 8,128-byte plane with a width of at least one TMEM
word (ten width/height pairs, linear and, for widths divisible by eight, TMEM
layout: 17 candidates), the committed one must have at most half the mean
RGBA5551 difference between vertically adjacent pixels of every other.

| Candidate | Row difference |
| --- | ---: |
| 64x127, TMEM odd-row layout | 0.8158 |
| 127x64, linear | 2.4372 |
| 8x1016, TMEM | 3.1319 |
| 64x127, linear | 3.4364 |
| 8x1016, linear | 3.4518 |
| 16x508, linear | 3.6394 |

The other eleven candidates are larger (`research/explore.py` prints all of
them). The ratio to the runner-up is 0.335. 127 is prime, so no 128-wide
reading covers the plane.

**How much the margin is worth.** On the 2,692 reviewed CI8 textures the
smoothest factorisation with a ratio of at most 2/3 exists for 1,806 and
equals the consumer-derived width, height and row layout for 1,805. The one
contradiction has ratio 0.580 (ordinal 3608, runtime 3610: consumer 16x16,
measured 32x8). At a ratio of at most 1/2, which the module requires, there
are only **seven** selections; all seven agree with their consumer. No
reviewed texture reaches 2/5. Seven agreements and a contradiction at 0.580
calibrate a guard for one reviewed row; they do not make the measure a
classifier, and 0.335 lies outside the calibrated range (below every reviewed
texture's ratio).

Independent support from the review (`REVIEW.md`, `review/`): the odd-row
exchange alternates with a period of 128 bytes, which fits a 64-byte row; the
reviewer's own 64x127 render is a coherent image and the linear render is
combed on every other row; the stored palette order gives a smaller neighbour
difference than each of 300 shuffles of the twelve used words.

Width and height do not affect any stored byte. The row layout and the
bottom-left source origin are the texture family's PNG conventions and are
reversed exactly by `texture_assets.encode_ci8_png` / `decode_ci8_png`.

## What is not claimed

- No consumer, runtime placement or appearance.
- An image of 8,128 CI8 bytes does not fit TMEM in one load, so a consumer
  would have to load it in strips; none was found. Nothing is claimed about
  how or whether the game draws it.
- The image shows a grey metal panel with a hexagonal inset; that description
  is review, not evidence.

## Consumer search (negative)

Runtime neighbours 3506..3511, 3514, 3517 and 3518 are loaded by bank-04 and
bank-09 model display lists (`FD100000` / `FD500000` / `FD180000` image
words, `research/scan_neighbours.txt`). For 3512:

- GAME code: no `addiu`/`ori`/`slti`/`sltiu`/`andi`/`xori` immediate equals
  3512. No such immediate in 3501..3512 exists outside stack-pointer
  arithmetic, so no base constant just below the ID was found either. The
  nearest constants are five `li` of 3500 (`0x15018748`, `0x151185BC`,
  `0x15118610`, `0x1511C230`, `0x1511C31C`); in the C sources they read as a
  store to the global `D_8002AC64` ([`gSchedulerLockupCountdown`](../../../src/game/system/game_main_loop.c#L46)) and the
  second half of the sound-range argument pair `0x5DC, 0xDAC`
  ([`placed_object_play_sound`](../../../src/game/placed_objects/placed_object_doors_and_vertices.c#L442-L451), [`sound_play`](../../../src/game/placed_objects/placed_object_mesh_and_sway.c#L596-L609)), not as resource
  bases.
- Boot segment (ROM `0x1000..0x42450`): no immediate equals 3512.
- GAME data: no halfword at an even offset equals 3512 outside the size
  table.
- Every entry of every asset bank, raw and decoded, at every byte alignment:
  no word `00{00,40,80,C0}0DB8` follows an `FD` image word. The 13 plain
  words `0x00000DB8` are RZIP size headers and offset tables
  (`research/scan_refs.txt`).
- The per-level preload lists behind `D_80082B20` (loop at the end of
  `func_150031EC`, `src/game/levels/level_model_and_collision.c:102`, loader call at `0x15003468`)
  do not contain the ID.

IDs computed at run time and lists built on the stack remain unexamined. A
read watch on the flat cache slot `D_800B0E58[3512]`
(`docs/runtime-tracing.md`) would settle whether anything loads it; it was not
run (host Python only in this lane).

## Representation and compression

| Entry | Editable inputs | Encoder |
| --- | --- | --- |
| 3512 | `manifest.json`, `3510.ci8.png` (64x127 indexed PNG, 256-colour RGBA5551 palette, chunks `IHDR`/`PLTE`/`tRNS`/`IDAT`/`IEND`) | texture family `zlib`: level 9 raw DEFLATE, window 15, memory level 8, behind the four-byte decoded size |

`verify.py` writes these inputs from the ROM, reads only them back, re-encodes
and re-compresses, and compares with the ROM span: 1,152 bytes match. One
changed pixel changes the stream and round-trips. The encode path is the
unmodified texture family's (`texture_build.source_png`, `packed_texture`,
`rzip_pack.encode_rzip_chunk`); `texture_ci8_factored.py` supplies only the
contract.

## Not reconstructed

### Runtime IDs 1035 and 1036 (7 stored bytes each, `0x33A57B..0x33A589`)

**Reversed on 2026-12-25.** The maintainer counts 1035, 1036, 1208, 3062 and 4018 as
`empty_texture_slot`, because stubs with the same bytes stand in the ECTS build where
descriptors declare whole pictures
([record](us_texture_row_pitch.md#the-five-one-byte-resources-empty_texture_slot)). The
text below is the earlier decision.

Each is `00 00 00 01 63 00 00`: decoded size 1, one byte `0x00`. An earlier
draft rebuilt them from a `{decoded_size, fill}` record. That claim is
withdrawn after review:

- Nothing was found that consumes 1035 or 1036, so the one payload byte has
  no evidenced meaning; a field holding it is the byte under a name. Only the
  decoded size is backed by game code (`func_15003570` stores the header word
  as the decoded size, `func_1510D0EC` allocates it and inflates).
- "Placeholder" was an analogy to the byte-identical entry 1208, which CPU
  texture descriptor `0x80090CE0` names as an IA8 64x64 frame. 1208 is in
  another lane's span.
- The zero is observed, not implied by the surrounding format, so the
  alignment/padding rule does not cover it.

They remained in `assets/storage/flat/unreconstructed`. The withdrawn code is
kept under `dropped/flat-placeholders/` for reference only. What would change
this: a maintainer ruling that a container-only record earns credit, or a
consumer (read watch on `D_800B0E58[1035]` and `[1036]`).

### Runtime ID 184 (88 stored bytes, `0x1E9D2D..0x1E9D85`)

88 decoded bytes, GNU gzip -9 stream. Neither a texture size class nor a
one-byte entry. Its bytes have a 16-byte period in which bytes 6/7 and bytes
12/13 are equal pairs, five and a half records long. The five 120-byte
entries 2..6 at the head of the archive (another lane's span) have the same
structure and differ from each other only in bytes `0x09..0x1F`, where single
bytes flip between `0x01` and `0xFE`. Nothing in GAME code, GAME data, the
preload lists or any bank's `FD` words names 184 or 2..6. Without a consumer
the record layout would be a guess.

**Approved 2026-12-24; this reverses the exclusion recorded here.** 184 is no
record table: it is an I8 8x11 picture of a capital C with cedilla, and 2-6 are
capital A with five accents. They read when odd rows exchange the 16-bit halves
of each 32-bit word, a layout this lane did not try. The equal byte pairs 6/7
and 12/13 are the repeated last column in an even and an odd row
([row pitch record](us_texture_row_pitch.md#rows-of-the-ruling-of-2026-12-24)).

## Validation

Lane validation (host Python only, round-43 lane notes):

- `verify.py`: 1 claimed entry, 1 span, `claimed_bytes: 1152`; exit 0.
- `dryrun.py`: in a private copy of the working tree's `scripts/`, `config/`
  and `tests/` with the proposed edits, the unmodified
  `texture_build.reviewed_textures` selects the tree's textures plus this one
  (6,877 at the time of the run), and `initialize_inputs` / `packed_texture`
  reproduce the 1,152-byte stream.
- `run_tests.sh`: the 13 draft tests and the 3 tracked
  `tests/test_texture_catalog.py` tests (with the added mock) pass in that
  copy.
- `calibrate.py`: the numbers quoted above.

At integration `tests/test_texture_ci8_factored.py` (13 tests) and the
tracked catalog tests run in the container, `./conker build --assets`
rebuilds the stream into the byte-identical US ROM, and the native objdiff
report counts `assets/flat/textures/3510` as a fully matched unit.
