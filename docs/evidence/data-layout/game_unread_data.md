# US GAME data that no code reads

[Data layout index](README.md)

A maintainer ruling of 2026-12-24 allows definitions for GAME data that no known
code reads, in one of two ways:

- Where the bytes support an owner, the owner defines them and the comment says
  "not read". Where that support is strong but not proof, the comment says so.
- Everything else goes in a data-only file ([GAME data files](game_data_files.md))
  marked "Original file unknown. Not read." Its header lists the candidates.

Four 16-byte blocks of zeros were left open, because giving them to a unit would
have been a guess: `0x800848C0`, `0x800888F0`, `0x80088B70` and `0x80091A20`. The
last one has an owner since 2026-12-25; [the other three](#three-zero-blocks-in-data-only-files)
are defined in data-only files by a ruling of the same day.

## How a reader was looked for

The search covered `lui` pairs and pointer words in the code and data of the US
main program, overlay and debugger, and then the same blocks in the EU, debug and
ECTS builds. It finds direct addresses and pointers. It would miss an address
that is computed from another object. "Not read" means no more than that.

## Data with a supported owner

| Range | Bytes | Owner | Evidence | How sure |
| --- | ---: | --- | --- | --- |
| `0x8009A324`-`0x8009A42C` | 264 | `game_data_8009A220.c` | neither end is a 16-byte address and there is no padding, so no object starts or ends there | the object: proven. Its source file is unknown |
| `0x800A51D0`-`0x800A51F8` | 40 | `flare_beams` | runs into the unit's literal at `0x800A51F8`, not a 16-byte address. A copy of `gBeamDefaultColors` | proven |
| `0x800A6C80`-`0x800A6C94` | 20 | `expanding_quads` | runs into the unit's literal at `0x800A6C94`, not a 16-byte address | proven for the last 4 bytes, strong for the first 16 |
| `0x80089200`-`0x80089230` | 48 | `placed_object_update_and_draw` | together with the two following halfwords, one [aim tracking record](#aim-tracking-and-the-draw-list-references) | strong, though `sky_render` also links there |
| `0x80091960`, `0x80091980`, `0x800ABB10` | 48 | `controller.o`, `siacs.o`, `libm_vals.o` | see below | proven |
| `0x80091A20`-`0x80091A30` | 16 | `main.o` of the MP3 decoder | the ECTS copy is the call count of a function inside that object ([record](../libraries/libultrare_us_mp3_stream_reconstruction.md#data-section-the-call-count-2026-12-25)) | very strong: from ECTS and by elimination, no US instruction shows it |

The 264 bytes are the arctangent of `i / 32` in degrees and 45 times the tangent
of `i * 45 / 32` degrees, 33 entries each. All follow the formula except entry 2
of the second table, 2.1071 where the formula gives 2.2107.

The last byte of `expanding_quads`'s 17 is no variable of its own: IDO puts a scalar
`const u8` in `.data`, not in `.rodata`. The unit defines one array of 17.

### Aim tracking and the draw list references

The 52 bytes at US `0x80089200` occur once in each GAME data image checked,
at EU `0x800895A0`, debug `0x80062400` and ECTS `0x8006FDA0`. In all four
builds the same twelve floats and two halfwords precede the sound timer,
zeros and six references to consecutive pointer slots. The two speeds,
turn limit, paired yaw and pitch limits and margins, rest angles, range,
sound and delay fit the loads in [`aim_track_first_actor`](../../../src/game/placed_objects/placed_object_update_and_draw.c)
in order. A search for direct address pairs and pointer words found
the timer and reference arrays in use, but no reader of the record or
the intervening zeros. `gAimTrackingParams` describes the record. The
routine reads a parameter pointer from its argument, so neither its
caller nor its choice of this record follows from that layout.

The two zero words at `0x80089238` have a specific role in the current
combined source. Omit their definition on a scratch copy and compile
with the US flags. The first draw list reference moves from offset
`0x40` to `0x38`. Compile the aiming routine with its record and local
timer alone, and the remaining code with the pointer tables alone.
Without either zero word in the source, the first object's `.data`
ends with zeros up to `0x80089240` and the second starts there.

The independent whole-object check in `scripts/source_unit_split_check.py`
matches both pieces against the US image, including alignment.

| Section | First start | First size | Second start | Second size |
| --- | --- | --- | --- | --- |
| `.text` | `0x15112520` | `0x560` | `0x15112A80` | `0x2630` |
| `.data` | `0x80089200` | `0x40` | `0x80089240` | `0x20` |
| `.rodata` | `0x800A2F50` | `0x10` | `0x800A2F60` | `0x10` |

This explains `gPlacedObjectDrawListRefAlignment` in the reconstruction.
It does not establish an original two-element variable or select a unique
[object boundary](../boundaries/game/game_object_seams.md#seams-not-registered).

### Library copies

The overlay holds its own copies of three library data sections, 16 bytes each.
The US overlay uses the main program's copies instead (`0x8002BE10`,
`0x8002BE20`, `0x8002C920`). The debug build shows what the blocks are: there
`osContInit` reads and writes its overlay copy of `__osContinitialized`, the SI
access functions theirs of `__osSiAccessQueueEnabled`, and `sinf` and `cosf` load
`__libm_qnan_f` from theirs.

The `Makefile` takes that one section of each library object into the GAME
archive as `controller_data.o`, `siacs_data.o` and `libm_vals_rodata.o`, with its
symbol made local and named `__conker_game_…`, and `config/game/us-sdk.ld` places it. The functions stay
bound to main's copies, as in the ROM.

## Data-only files

| File | Range | Bytes | Contents | Candidates |
| --- | --- | ---: | --- | --- |
| `game_data_80098C70.c` | `.data 0x80085CE0`-`0x80085E80`, `.rodata 0x80098C70`-`0x80098D40` | 416 + 208 | 52 accented letters with the number of an accent glyph, and their strings | `matrix_transforms`, `matrix_local_translation`, `collision_queries_and_triggers` |
| `game_data_80099100.c` | `0x80099100`-`0x80099140` | 64 | sixteen `f32`, like the push speeds before them | the file of `game_data_800990C0.c`, `actor_and_player_updates`, an object of its own |
| `game_data_800A6470.c` | `0x800A6470`-`0x800A6498` | 40 | another copy of `gBeamDefaultColors` | `flat_quad_update`, `flat_quad_and_actor_velocity` |
| `game_data_80088C70.c` | `.data 0x80088C70`-`0x80088C90` | 32 | [two copies of a directional light preset](../names/unused_table_values_names.md#directional-lighting) | twelve units, `line_emitters_and_twin_smoke` to `ground_shadows` |
| `game_data_800A00E0.c` | `0x800A00E0`-`0x800A0100` | 32 | four positions with a radius (a reading) | `camera_update_bronto_cavern`, `bronto_cavern_and_impact_debris` |
| `game_data_8009A210.c` | `0x8009A210`-`0x8009A220` | 16 | four `s16` pairs (a reading) | the file of `game_data_8009A220.c`, an object of its own |
| `game_data_800A6DF0.c` | `0x800A6DF0`-`0x800A6DFF` (placed to `0x800A6E00`) | 15 | five RGB colours | `particle_emitters_and_sprites`, `text_boxes` |
| `game_data_800895C0.c` | `.data 0x800895C0`-`0x800895D0` | 16 | the words 0, 1, 0, 0 | `camera_view_animation` to `camera_shake` |
| `game_data_80088530.c` | `.data 0x80088530`-`0x80088534` (placed to `0x80088540`) | 4 | the string `"%d\n"` | `event_counters` to `animation_joint_matrices` |
| `game_data_800848C0.c`, `game_data_800888F0.c`, `game_data_80088B70.c` | `.data`, 16 bytes at the address in the name | 48 | zeros | [below](#three-zero-blocks-in-data-only-files) |

## Two ranges that are read after all

Both were listed as unread before this review.

- `0x80098B90`: two empty strings. `func_15042ECC` of `hud_layouts_and_ring_buffer` passes them to
  the `"%s%s"` prefix. The unit writes `""` twice and its `.rodata` starts there.
- `0x80084100`: a pointer to `func_15023870`. `func_1501D348` of `cutscene_tracks`
  calls it as `D_80084100[arg3 - 1]`. `cutscene_spawn_binding` defines it, which is strong,
  not proven: the word fills a 16-byte block of its own, and the unit links
  between the neighbours and defines the function.

## Three zero blocks in data-only files

A maintainer ruling of 2026-12-25 defines these blocks like the other unread data:
"Original file unknown. Not read." It replaces the part of the ruling of 2026-12-24 that
left them open. No owner is claimed.

The order of `.data` follows the order of `.text` in all 202 placements, without an
exception. That limits each block to the units between its neighbours, and the
EU, debug and ECTS builds, which keep the blocks, narrow it further. No build
reads any of them.

| Block | Candidates left | Excluded |
| --- | --- | --- |
| `0x800848C0` | `framebuffer_squares` is the likely one, the only unit between the neighbours in every build; the end of `display_list_checker` or the start of `font8x12` | |
| `0x800888F0` | fourteen units, `u_bend_and_split_spray` to `flare_beam_stages`, or the start of `multiplayer_volcano_race` | `camera_update_u_bend`, `captions` |
| `0x80088B70` | eleven units, `animated_model_fade` to `level_update_beach`, the end of `twin_jets_zone_lights_and_million_display`, or the start of `gun_slot_3` | |

In front of each block stand 12 more zeros that fill the unit before it up to a 16-byte
address (`0x800848B4`, `0x800888E4`, `0x80088B64`). That unit's own object ends with
exactly those 12, so with the block placed the [padding check](../../objdiff.md#object-padding)
counts them as that unit's end padding. What this does not settle: where the unit before
is itself a candidate for the block, all 28 zeros could be one run of its data. For
`0x800888E4` the debug build speaks against that: it has the 16-byte block without
`camera_update_u_bend`'s floats before it.

## Zeros the unit's own object does not end with

504 bytes are padding that the check proves in two other ways at every report run. The
ruling of 2026-12-24 covers only zeros that "our own compiled object produces"; the ruling
of 2026-12-25 counts these too, each group under its own label:

| Group | Ranges | Bytes | Why the unit's object does not show them |
| --- | ---: | ---: | --- |
| behind a literal or switch table | 50 | 380 | the original files divide differently from ours |
| maintained assembly | 12 | 124 | a `.balign 16` in our file writes them, not a compiler |

Six of the twelve assembly sections were assembled with IDO's own assembler and no
alignment directive; it wrote the same zeros.

The four zeros at `0x8009D95C`, behind the `u8` tables of `func_15084D00`, belong to neither
group. This page said that nothing could prove them, because it took `actor_animation_model` for one
object. The unit's literals follow on the next 16-byte address, where one object would have
put them directly behind the tables. `func_15084D00` compiled alone gives these
tables and these four zeros, and since the
[split of 2026-12-25](../boundaries/game/game_object_seams.md) they are matched as the end of
that object. The ECTS and debug builds fit: they have one more small table (`54 68`) and its
count at that place and no zeros. As with all padding, the bytes alone cannot exclude a
zero in the source that nothing reads.

## Two addresses that are no data

`0x8008422C` and `0x800A080F` look like references into zeros. They come from
`D_80084230[jointTable - 1]` in `func_1502DB84` and `D_800A0810[var_a1 - 1]` in
`func_150CE740`: the compiler puts the `-1` into the address, and both functions
skip index 0. The zeros there are the end padding of `actor_attachments` and
`actor_mosaic`. `config/relocs/game-us.txt` names the tables and their bias, so the
[padding check](../../objdiff.md#object-padding) reads them as table references.

## State with the other changes of 2026-12-25

Measured at `e7f2fe05`, where this change stands together with the last three float
literals, the typed members of five functions, the proven assembly markers,
[flat 1692](us_texture_row_pitch.md#flat-1692-ruling-of-2026-12-25), the review fixes and
`struct127.jointMatrices` typed as 4x4 matrices.
The commit after it changes only this section.

| Check | Result |
| --- | --- |
| US ROM build and `./conker build --all --assets` | both images equal the ROM (SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`) |
| GAME build | equal to the ROM |
| `verify-batch --full-tests`, 1,757 functions of 103 changed sources | `BATCH_COMPLETE`; 4,338 tests run, 44 skipped, none failed |
| `./conker rules` | 5,337 of 5,415 matched functions pass, 78 are `MATCH-PENDING` |
| `./conker objdiff report` | no compile error; code 100%; Data matched 65,118,306 of 65,120,512, up 2,106 from main `f57c1de1` |

2,206 bytes were open at that point: 612 of GAME data and 1,594 of
[stored assets](us_unreconstructed_storage.md#ruling-of-2026-12-25-maintainer-flat-1692).

## State after the open bytes were searched again, 2026-12-25

Measured at `7dbaf9ec`. The commit after it changes only this section.

| Check | Result |
| --- | --- |
| `./conker build`, `./conker build --assets` | both images equal the ROM (SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`) |
| `./conker game-build --refresh` | equal to the ROM |
| `verify-batch --full-tests func_151C577C` | `BATCH_COMPLETE`; 4,353 tests run, 44 skipped, none failed |
| `./conker rules` | 5,337 of 5,415 matched functions pass, 78 are `MATCH-PENDING`, as before |
| `./conker objdiff report` | no compile error; code 100%; Data matched 65,118,326 of 65,120,512, up 20 |

The 20 bytes are the literal at `0x800AAAD8` ([record](game_rodata_literal_sub_pools.md)) and
the MP3 block at `0x80091A20`. 2,186 bytes were open then and were put to the maintainer:

| Bytes | What |
| ---: | --- |
| 1,594 | [stored assets](us_unreconstructed_followup.md#follow-up-of-2026-12-25) |
| 504 | [zeros proven to be padding](#zeros-the-units-own-object-does-not-end-with), not counted then |
| 84 | [three zero blocks](#three-zero-blocks-in-data-only-files), 48, and the 36 zeros in front of them |
| 4 | `0x8009D95C`, zeros behind a table, not proven |

## State after the second ruling of 2026-12-25

The maintainer read a table of twelve items and answered "Count 1 to 8". Of the 2,186 open
bytes, 2,077 are counted since:

| Bytes | What | How |
| ---: | --- | --- |
| 504 | [zeros proven to be padding](#zeros-the-units-own-object-does-not-end-with) | under two labels of their own, 380 and 124 |
| 48 | [three zero blocks](#three-zero-blocks-in-data-only-files) | data-only files, original file unknown |
| 36 | the zeros in front of these blocks | object padding by the rule that existed before, now that a placement follows |
| 1,489 | [stored assets](us_unreconstructed_storage.md#second-ruling-of-2026-12-25-maintainer) | bank 0C child 7, flats 2687, 1759, 1586 and five empty texture slots |

**109 bytes stayed open** until the [third ruling](#state-after-the-third-ruling-of-2026-12-25), as
recommended: flats 3811 (53), 3312 (28) and 2647 (24), and the four zeros at `0x8009D95C`, which
failed the padding proof while `actor_animation_model` was one unit.

Measured at `dd58b35f`. The commit after it changes only this section.

| Check | Result |
| --- | --- |
| `./conker build`, `./conker build --assets` | both images equal the ROM (SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`) |
| `./conker game-build --refresh` | equal to the ROM |
| `verify-batch --full-tests func_151C577C` | `BATCH_COMPLETE`; 4,372 tests run, 44 skipped, none failed |
| `./conker rules` | 5,337 of 5,415 matched functions pass, 78 are `MATCH-PENDING`, as before |
| `./conker objdiff report` | no compile error; code 100%; Data matched 65,120,403 of 65,120,512, up 2,077 |

Of the matched data 3,632 bytes are padding: object padding 2,944, after data-only files 184,
behind literals 380, in maintained assembly 124. Without them 65,116,771 bytes are matched.

The asset build and the report first failed in the checkout this was made in: its unpacked folder
for flat 2687 had been written by an earlier state of the change. They passed once the folder was
written again. No checkout without that state is affected.

## State after the third ruling of 2026-12-25

Asked about the last 109 bytes, the maintainer answered "All but 2647". 85 of them are counted since:

| Bytes | What | How |
| ---: | --- | --- |
| 4 | the zeros at `0x8009D95C` | `actor_animation_model` is split at `0x15084D70`; the unit's own object now ends with them, and its whole `.rodata` section is placed and compared, as in `camera_shot_impacts` and `camera_commands` |
| 81 | [flats 3811 and 3312](us_unreconstructed_storage.md#third-ruling-of-2026-12-25-maintainer) | rebuilt from PNGs in a form marked as inferred |

The last 24 bytes, flat 2647, count since the
[fourth ruling](us_unreconstructed_storage.md#fourth-ruling-of-2026-12-25-maintainer) as an unidentified resource.

Measured at `f4e5d298`, with `main` at `1154266b` merged in. The commit after it changes only this
section.

| Check | Result |
| --- | --- |
| `./conker build`, `./conker build --assets` | both images equal the ROM (SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`) |
| `./conker game-build --refresh` | equal to the ROM |
| `verify-batch --full-tests`, the eight functions of `actor_animation_model` and `respawn_points_and_stats` | `BATCH_COMPLETE`; 4,380 tests run, 44 skipped, none failed |
| `./conker rules` | 5,337 of 5,415 matched functions pass, 78 are `MATCH-PENDING`, as before |
| `./conker objdiff report` | no compile error; code 100%; Data matched 65,120,512 of 65,120,512, up 109 |

Every data byte is matched. That does not say that every byte is understood:

| Bytes | What |
| ---: | --- |
| 380 | inferred, not proven: flats 1586 (59), 1759 (240), 3312 (28) and 3811 (53) |
| 24 | unidentified: flat 2647, format and purpose unknown |
| 35 | five empty texture slots; that they are slots is a reading |
| 240 | bank 0C child 7: read by no code, the meaning of its members is unknown |
| 915 | flat 2687: its layout is known from the ECTS build only |
| 3,628 | zero padding under a label: object padding 2,940, behind literals 380, after data-only files 184, in maintained assembly 124 |

Units whose whole section is placed hold their end padding without a label, such as the four zeros at
`0x8009D95C` and the four at `0x8008725C`, which were object padding before the split. Without the
labelled padding 65,116,884 bytes are matched. 65,116,368 bytes are in units that count as complete.

The first run, at `ecb2f451`, reported 64 bytes less: the reference ended `D_8009D954` at its declared
7 bytes and the comparison copy at the end of the section. The declared size was removed; the bytes
were equal in both runs.
