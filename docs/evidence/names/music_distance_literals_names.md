# Music player state and camera focus

[Names and their evidence](README.md)

These US names await review.

[The game loop](../../../src/game/system/game_main_loop.c) passes the camera focus
in X, Y, Z order to `music_update`. In [the sequence player](../../../src/main/init_B1B0.c),
`music_update_player` passes the saved state and player index, then the
three coordinates. The return value becomes the record's new state.
All 15 callback targets in [the tune table](music_sequence_runtime_callbacks_names.md)
share that call. Some declarations stop before the final coordinate,
and some take unused coordinate bits in integer parameters. Names
ending in `Bits` mark those integer slots.

In `music_change`, the first ID goes to `music_alloc_record` for the
incoming tune. The second looks up the outgoing player. The third
selects the transition between them. The queue links the incoming
record to the current one through `queuedRecord`.

The seven float declarations correspond to loads in the callbacks
for sequences 33 and 62. The C expressions keep their literals.

## Harbour

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8002C220` | `gMusicHarbourCenterZ` | At 0x8000BD30, `music_update_harbour` loads the 3015 subtracted from Z before forming the squared XZ distance from (24, 3015). |
| `D_8002C224` | `gMusicHarbourRadiusSquared` | The comparison at the edge of the fade uses 36,000,000 from 0x8000BD3C. Beyond that radius the first volume stays at 4. |
| `D_8002C228` | `gMusicHarbourRadius` | The load at 0x8000BD74 supplies 6000, the radius from which the callback subtracts the XZ distance. |
| `D_8002C22C` | `gMusicHarbourDistanceScale` | At 0x8000BD7C the factor 0.041833334 converts the distance inside that radius to the amount added to 4. |
| `D_8002C230` | `gMusicHarbourFadeTopY` | The load at 0x8000BE44 supplies 1290. The second fade subtracts Y from that height and leaves the volume at 32 above it. |
| `D_8002C234` | `gMusicHarbourHeightScale` | The factor 0.37166667 at 0x8000BE68 scales the vertical difference before the callback caps the increase at 223. |

## Rock Solid

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8002C238` | `gMusicRockSolidMaxVolume` | At 0x8000C894, `music_update_rock_solid` loads 24000. Outside the level the callback subtracts ten times the XZ distance from that amount and uses the same value as the upper limit on the target volume for 0x3E. |
