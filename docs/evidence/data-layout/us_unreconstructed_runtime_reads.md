# US unreconstructed storage: run-time read watch

The [storage map](us_unreconstructed_storage.md) labels 18,332 bytes "read by no code we
can find" from reading code alone. This record adds what the game does at run time. It
is a **documented negative**: the controls work, the ranges were loaded, and nothing read
them. It credits nothing. Counts and reader lists are in
[us_unreconstructed_runtime_reads.json](us_unreconstructed_runtime_reads.json), which is
the tool's own summary of the traces; it stores no ROM content.

Tool: `./conker asset-read-watch` ([runtime tracing](../../runtime-tracing.md)), US ROM
SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, software renderer, no savestate. Traces
stay under ignored `build/asset-read-watch/`.

## Runs

| Run | How the game was driven | Frames (VI) | Scenes loaded |
| --- | --- | ---: | --- |
| `tour-01`..`tour-06` | power-on, then every scene 0-68 except 17 and 62 forced in turn (`--force-scenes`, 600 frames each) | 48,324 | all 67 that have a header |
| `play-01` | power-on, A pressed for 6 frames every 450 from frame 6000, stick pushed forward and right in bursts from frame 20000; no cutscene skipped | 86,794 | 37, 33, 29, 24, 29, 6, 24, 41 |

```sh
./conker asset-read-watch --output build/asset-read-watch/tour-01.jsonl --seconds 3000 \
  --force-scenes 0,1,2,...,68 --scene-ticks 600 \
  --watch-ram descriptor-32:0x80090CE0:12 --watch-ram descriptor-32-frames:0x80090840:4
```

A forced load stores what `func_1501C730(6, scene, 0, 0, 1)` stores. Five scenes stop the
game when entered this way (3, 13, 21 and 22 stop reading the controller; 42 stops
producing frames). Each was loaded and watched until it stopped, and the tour was
restarted with the scenes that were left. `play-01` is the opening as the game plays it:
warning screen, logo, the bar, the throne room, the bar again, then scenes 6, 24 and 41.

A run proves only what it exercised. Not exercised: play beyond the opening, multiplayer,
and any scene state that needs progress in a save.

## Result

| Group | Bytes | Ranges | Loaded into RAM | Scenes watched | Frames watched | Reads of other bytes of the same table | Reads of the uncredited bytes |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| bank15 scene headers, bytes `04`, `15`, `20`, `22..28`, `47`, `48` | 804 | 335 | 335 | 67 | 134,905 | 1,213,882 | **0** |
| bank0C child 8, bytes `06..0B` | 2,022 | 337 | 337 | 37 | 79,521 | 3,495 | **0** |
| bank0C child 4, halfword `0` | 1,022 | 511 | 481 | 47 | 112,468 | 854,832 | **0** |
| bank0C child 4, bytes `0C..17` | 6,132 | 511 | 481 | 47 | 112,468 | (same table) | **0** |
| bank0C child 2, bytes `1C..1F` | 2,044 | 511 | 481 | 47 | 117,643 | 20,312 | **0** |
| bank0C child 7 | 240 | 10 | **0** | - | - | - | - |
| bank16 title residue | 3,297 | 157 | 7 | 3 | (stream buffers) | 3,617 | **0** |
| bank17 marker lists | 656 | 25 | **0** | - | - | - | - |
| bank02 clips 82/0 and 83/18 | 2,080 | 2 | **0** | - | - | - | - |

"Loaded" means a cartridge transfer held the whole range. "Frames watched" sums, over the
watches, the frames between the load and the next scene load. No load instruction could
not be decoded.

### What the controls show

Every table that was loaded was also read, by the instructions the static record names
and by no others:

- **bank15 header.** 97 instructions read header bytes `00, 02, 05..14, 18, 1A, 1C, 1E,
  21, 29..39, 3A..46, 49, 4A, 4B`, the container directory and the ID list. That is the
  set of credited fields; none of `04`, `15`, `20`, `22..28`, `47`, `48` appears. Byte
  `16`, which `15178E50` reads on one path, was not read in these runs. Example control:
  `150030A0 lbu v1,18(v0)`, once per scene load.
- **child 4.** Seven instructions, all on halfwords `2`, `8` and `A`: the loader
  `150174F4`, `1501751C`, `15017540`, and `15113F24`, `15113F34`, `15113F58`, `15113FD8`
  during play (854,832 reads). Halfword `0` is never loaded, although 66 different values
  are stored in it; `1508EE00` only clears it.
- **child 2.** 24 instructions in `func_150039E0` (`15003BA8..15003F40`) read offsets
  `00..1B`, `20..2B`, `33`, `34`, `38..3B` and `3C`, once per record at load. Word `1C`
  is skipped. The table is not read again afterwards.
- **child 8.** `1512F1BC`, `1512F1D4` and `1512F1EC` read halfwords `0`, `2` and `4`,
  1,165 times each, in the forced tour. `func_15096A68`, the reader of the three floats at
  `0C`, `10` and `14`, never ran, so for this table the control is the position reader
  only. Statically, nine instructions refer to the table pointer `D_800DC020` or its
  alias `D_800DC024`, and all are in `func_15005290`, `game_C3E20.c` and `game_15BD90.c`.
- **bank16.** Seven title residues arrived in 2,048-byte stream buffers when a track
  reached its tag. `bcopy` (`10023A10`; its loads at `10023A68..10023B8C`) copied parts
  of those buffers in 3,617 loads; no copy covers a residue byte.

### Ranges that were never loaded

- **child 7** (ten scenes): no transfer in any run covers a child 7 record. The loaders
  ask for children 2-6 and 8-10 by number.
- **bank17 marker lists** and **bank02 clips 82/0 and 83/18**: never transferred, from
  power-on through both kinds of run.
- **Flat resources.** 3,240 distinct flats were inflated (`1510D1D8`). Of the 29 the map
  lists, only 2873 was: scene 51, called from `func_150950D4` (return address
  `15095194`); see [the follow-up findings](us_unreconstructed_followup.md).
- **bank 0F.** Entry 21 and one of entries 40/119 were loaded. They are compressed, so
  the watch does not say which decoded bytes were used.

## Bank 0C entry 62 belongs to a scene without a header

The 30 child 2 and 30 child 4 records that no run loaded are exactly bank 0C entry 62
(child 2: 2,040 bytes, child 4: 720, child 5: 416, child 6: 288, child 10: 60). They
hold 540 of the uncredited bytes: 120 of child 2 `1C..1F`, 60 of child 4 halfword `0`
and 360 of child 4 `0C..17`.

- Bank 15 slots 17 and 62 have stored size 0; every other slot holds a header.
- `func_15002FB4` asks for bank 15 entry `scene` first. For a zero-size slot
  `func_1502B6BC` returns no container and does not set the count that the caller tests.
- Forced at run time (`--force-scenes 62`, and 17), the game enters `func_15007B3C` and
  stops: no cartridge transfer follows, and the controller is not read again.
- Eight call sites pass bank `0C` to the archive loaders, with literal children 2, 3, 4,
  5, 6, 8, 9 and 10 (`15003AA8`, `15005004`, `150052D8`, `1500ABDC`, `150163F8`,
  `150166CC`, `15017598`, `15017958`), each with the current scene as the entry.

So these records sit in an entry that the scene loader cannot reach. That is stronger
than "not read", but it is still a negative: it does not say what the bytes are.

Observation, not a finding: the five scenes that stop when force-loaded (3, 13, 21, 22,
42) are all among the ten whose bank 0C entry has a child 7 record (3, 8, 13, 21, 22, 24,
33, 34, 37, 42). The other five of the ten (8, 24, 33, 34, 37) ran normally and still
never loaded child 7.

## Limits

- Coverage is the opening and the idle frames of each force-loaded scene. A reader that
  needs a later game state would not have run.
- A CPU breakpoint does not see DMA. The only bulk CPU copy that touched a watched
  buffer was the bank16 one above.
- The emulator reports reads by aligned word; the exact bytes come from decoding the
  load instruction, which succeeded for every read.
- The child 8 float reader was not exercised (above).
