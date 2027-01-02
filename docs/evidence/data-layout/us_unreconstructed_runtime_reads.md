# US unreconstructed storage: run-time read watch

The [storage map](us_unreconstructed_storage.md) labels 18,332 bytes "read by no code we
can find" from reading code alone. This record adds what the game does at run time. For
the nine groups in the table below (18,297 bytes) it is a **documented negative** in two
parts:

- **11,631 bytes were loaded into RAM and watched, and no CPU load touched them**, while
  the other bytes of the same tables were read over two million times.
- **6,666 bytes were not loaded in these runs** at all.

It credits nothing by itself. On 2026-12-24 the maintainer credited most of the watched
bytes in the knowledge that nothing reads them
([ruling](us_unreconstructed_storage.md#ruling-of-2026-12-24-maintainer)); this record
stays as the evidence it was. The storage map has regrouped its ranges since, so the
group names here are those of 2026-12-23, and repeating a run on the credited groups
needs `--include-credited` and their names in `--watch-groups`. Counts and reader lists are in
[us_unreconstructed_runtime_reads.json](us_unreconstructed_runtime_reads.json), which is
the tool's own summary of the traces; it stores no ROM content. A second agent recomputed
every number of an earlier pass from the raw traces and tried to refute the wording; its
corrections are applied here and in the tool, and the traces were then taken again.

Corrected 2026-12-24 after an independent check of this record against its JSON: the
bank15 counts below are now the JSON's, which sums all ten runs (the first text gave the
tour and play runs only: 1,229,644 + 1,550 loads and 134,705 frames), and the meaning of
the JSON's `scenes_loaded` is stated. The conclusion, no load of an uncredited byte, is
unchanged.

Tool: `./conker asset-read-watch` ([runtime tracing](../../runtime-tracing.md)), US ROM
SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, software renderer, no savestate. Traces
stay under ignored `build/asset-read-watch/`.

## Runs

| Run | How the game was driven | Frames (VI) | Scenes loaded |
| --- | --- | ---: | --- |
| `tour-01`..`tour-06` | power-on, then every scene 0-68 except 17 and 62 forced in turn (`--force-scenes`, 600 frames each) | 48,121 | all 67 that have a header |
| `play-01` | power-on, A pressed for 6 frames every 450 from frame 6000, stick pushed forward and right in bursts from frame 20000; no cutscene skipped | 86,794 | 37, 33, 29, 24, 29, 6, 24, 41 |
| `forced-62`, `forced-17` | power-on, then the one scene forced | 1,030 each | see [entry 62](#bank-0c-entry-62-belongs-to-a-scene-without-a-header) |
| `flat-headers` | power-on, 900 frames, `--watch-groups flat-placeholder` | 900 | 37 |

The JSON's `scenes_loaded` lists all 69 scene numbers, 17 and 62 included, because the
tool counts every entry into `func_15007B3C`. Scenes 17 and 62 were entered and then
stopped before any table request, so 67 scenes were loaded.

```sh
./conker asset-read-watch --output build/asset-read-watch/tour-01.jsonl --seconds 3000 \
  --force-scenes 0,1,2,...,68 --scene-ticks 600 \
  --watch-ram descriptor-32:0x80090CE0:12 --watch-ram descriptor-32-frames:0x80090840:4
```

A forced load stores what `func_1501C730(6, scene, 0, 0, 1)` stores, without its call of
`func_1501C53C`. In five scenes the controller hook then stopped executing (13, 21, 22
and 31) or the emulator stopped producing frames (42). Each was loaded and watched until
that point, and the tour was restarted with the scenes that were left. Which scenes stop
is not stable: an earlier pass stopped in 3 instead of 31. `play-01` is the opening as
the game plays it: warning screen, logo, the bar, the throne room, the bar again, then
scenes 6, 24 and 41.

A run proves only what it exercised. Not exercised: play beyond the opening, multiplayer,
and any scene state that needs progress in a save.

## Result

| Group | Bytes | Ranges | Loaded whole | Bytes loaded | Frames watched | Loads of other bytes of the same buffers | Loads of the uncredited bytes |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| bank15 scene headers, bytes `04`, `15`, `20`, `22..28`, `47`, `48` | 804 | 335 | 335 | 804 | 135,913 | 1,238,128 | **0** |
| bank0C child 8, bytes `06..0B` | 2,022 | 337 | 337 | 2,022 | 80,006 | 3,498 | **0** |
| bank0C child 4, halfword `0` | 1,022 | 511 | 481 | 962 | 112,433 | 862,235 | **0** |
| bank0C child 4, bytes `0C..17` | 6,132 | 511 | 481 | 5,772 | 112,433 | (same table) | **0** |
| bank0C child 2, bytes `1C..1F` | 2,044 | 511 | 481 | 1,924 | 117,664 | 20,457 | **0** |
| bank16 title residue | 3,297 | 157 | 7 | 147 | (stream buffers) | 3,572 | **0** |
| bank0C child 7 | 240 | 10 | 0 | 0 | - | - | - |
| bank17 marker lists | 656 | 25 | 0 | 0 | - | - | - |
| bank02 clips 82/0 and 83/18 | 2,080 | 2 | 0 | 0 | - | - | - |

"Loaded whole" means one cartridge transfer held the whole range. For these nine groups
no transfer of any size held part of a range: a range was either loaded whole or not
touched. "Frames watched" sums, over the watches, the frames from the load to the close
of the watch. Every load from a watched buffer was decoded to its instruction.

### What the controls show

Every table that was loaded was also read. How much each control covers differs:

- **bank15 header.** 97 instructions; 1,236,562 loads of header bytes and 1,566 of the
  container directory and ID list, over all ten runs (every run loads the header of
  scene 37 at power-on). The header bytes read are `00..03, 05..14, 18..1F,
  21, 29..46, 49..4B`: none of `04`, `15`, `20`, `22..28`, `47`, `48`. Bytes `16..17`,
  which `15178E74` reads only when byte `14` is 1, were not read in these runs either;
  they are credited from the static record. Example control: `150030A0 lbu v1,18(v0)`,
  once per scene load.
- **child 4.** Seven instructions, all on halfwords `2`, `8` and `A`: the loader's
  `150174F4`, `1501751C`, `15017540`, and `15113F24`, `15113F34`, `15113F58`, `15113FD8`
  during play. Halfword `0` is never loaded, although 66 different values are stored in
  it; `1508EE00` only clears it.
- **child 2.** 24 instructions in `func_150039E0` (`15003BA8..15003F40`) read offsets
  `00..1B`, `20..2B`, `33`, `34`, `38..3B` and `3C` while the scene loads; nothing reads
  the table afterwards. The negative does not single out word `1C`: bytes `2C..32`,
  `35..37` and `3D..43` were not read in any run either, because for these records the
  loader takes its type-table branch (`15003EE4..15003F40`) and never reaches
  `15003F4C..15003F7C`. Those bytes are credited from the static record.
- **child 8.** A weak control. `1512F1BC`, `1512F1D4` and `1512F1EC` (in
  `func_1512E8E0`) read halfwords `0`, `2` and `4` of nine records in nine scenes, 1,166
  times each. `func_15096A68`, the reader the static record names for the floats at
  `0C`, `10` and `14`, never ran. Statically, nine instructions refer to the table
  pointer `D_800DC020` or its alias `D_800DC024`, all in `func_15005290`,
  `camera_point_views.c` and `camera_zones.c`.
- **bank16.** Seven title residues arrived in 2,048-byte stream buffers when a track
  reached its tag. `bcopy` (`10023A10`; loads at `10023A68..10023B8C`) copied parts of
  those buffers in 3,572 loads. In the pass that was reviewed, each copy ended at the `T`
  of `TAG`, 12 bytes before the residue; in this pass, too, no copy covers a residue
  byte.

### Ranges that were not loaded

- **child 7** (ten scenes: 3, 8, 13, 21, 22, 24, 33, 34, 37, 42). No transfer touched a
  child 7 record. Scenes 3, 8, 24, 33, 34 and 37 ran their full time. Scenes 13, 21, 22
  and 42 are among those that stop when forced, so their coverage is the load and at most
  a few hundred frames. The bank 0C call sites pass literal children 2-6 and 8-10; two
  loader sites take their bank from data (`1513B63C` in `func_1513B5E0`, and the
  `func_1502B110` call in `actor_movement_combat_and_animation.c`) and were not ruled out statically.
- **bank17 marker lists** and **bank02 clips 82/0 and 83/18**: not touched by any
  transfer, from power-on through both kinds of run.
- **bank16**: 150 of the 157 residues, because their tracks did not play to the tag.

### Other groups

- **Flat resources.** 3,302 distinct flats were inflated (`1510D1D8`). Of the 29 the map
  lists, only 2873 was: scene 51, called from `func_150950D4` (return address
  `15095194`).
- **Flat size prefixes.** The boot scan `func_15003570` reads 16 bytes at the start of
  every flat entry and keeps the 4-byte decoded size. So the first stored bytes of every
  listed flat are loaded and their prefix is read at every boot. `flat-headers` watched
  the five one-byte flats and recorded exactly those reads: `150035F8`, `15003600`,
  `15003604`, `150035FC`, bytes 0-3 of each, 20 loads. They are the only loads of
  uncredited bytes that any run reported. See
  [the follow-up findings](us_unreconstructed_followup.md).
- **Descriptor 32** (`80090CE0`) and its frame list (`80090840`), watched in the tour and
  the play run: read only by the boot copy at `80000114` and the inflater at `1000706C`,
  never by game code.
- **bank 0F.** Entry 21 and one of entries 40/119 were loaded. They are compressed, so
  the watch does not say which decoded bytes were used.

## Bank 0C entry 62 belongs to a scene without a header

The 30 child 2 and 30 child 4 records that no run loaded are exactly bank 0C entry 62
(child 2: 2,040 bytes, child 4: 720, child 5: 416, child 6: 288, child 10: 60). They
hold 540 of the uncredited bytes: 120 of child 2 `1C..1F`, 60 of child 4 halfword `0`
and 360 of child 4 `0C..17`.

- Bank 15 slots 17 and 62 have stored size 0; the other 67 slots hold a header.
- `func_15002FB4` asks for bank 15 entry `scene` first. For a zero-size slot
  `func_1502B6BC` returns no container and does not write the count that the caller then
  tests at `15002FE4`, so the caller tests an unset stack word.
- Forced at run time (`forced-62`, `forced-17`), the game enters `func_15007B3C`, makes
  two more transfers (the directory lookups) and stops: no bank 0C request follows and
  the controller hook does not execute again.
- Eight call sites pass bank `0C` to the archive loaders, with literal children 2, 3, 4,
  5, 6, 8, 9 and 10 (`15003AA8`, `15005004`, `150052D8`, `1500ABDC`, `150163F8`,
  `150166CC`, `15017598`, `15017958`), each with the current scene as the entry.

This is what one forced load did, not proof that the entry is unreachable. If the unset
word were zero, `func_15002FB4` would skip its block, keep the previous scene's header
and, when that header's lookup count is zero, return; the loader would then go on to the
bank 0C requests for entry 62. Whether the game can ever ask for scene 62 was not
examined: 11 of the 18 call sites of `func_1501C730` take the scene from data.

## Limits

- The summary counts a range as loaded from the transfer alone. A copy whose read
  breakpoint the emulator refused would not have been observed. The tool logged such a
  refusal as `breakpoint-refused`, and the summary of 2026-12-23 did not report those
  records. The watched-scene counts of the JSON (67, 47, 47 and 37) equal the scenes
  that hold each table without entry 62, so no whole scene was lost that way; the raw
  traces are not kept, so single refused copies cannot be excluded after the fact. Since
  2026-12-24 the summary lists refused breakpoints, refused watches and errors, and
  marks itself incomplete when there are any.

- Coverage is the opening and the idle frames of each force-loaded scene. A reader that
  needs a later game state would not have run.
- The watch sees CPU loads. It does not see DMA, or reads by the RSP and RDP. The only
  bulk CPU copy that touched a watched buffer was the bank16 one above.
- The emulator reports reads by aligned word; the exact bytes come from decoding the
  load instruction, which succeeded for every read.
- The watch on a scene's tables closes when the next scene load begins, so a read of the
  old header inside the next `func_15002FB4` would be missed. That path exists only for
  the empty slots above.
- The child 8 float reader was not exercised, and the control touched 9 of 337 records.
