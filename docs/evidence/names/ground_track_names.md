# Ground track samples, taper and release

[Names and their evidence](README.md)

These US names await review.

The [owner](../../../src/game/effects/ground/joint_strands_and_ground_tracks.c) uses timed tick 95 and release set 72. The position callback table selects the ground at the actor or one of two offsets from the root matrix. The two wrappers are declared void. In the US code they leave the transform result in v0 and the indirect caller tests it. The old parameter and return types stay in place.

The owner measures displacement between samples. It detaches the trail on a failed lookup, a distance of zero or above 300, a nonzero height above ground, water or material kinds 5, 6, 9, 13 and 14. A detached strip stops sampling and gets 40 ticks to fade. The owner copies 0x38 bytes of initial state. Its view has another four bytes at 0x38 for which no read is established.

In [the strip](../../../src/game/effects/ground/ground_track_strips.c), offsets 0x2D and 0x2E match TrailEffect.tail and TrailEffect.head. The former is the oldest live slot and the latter the next free one. Point length uses full XYZ distance. The direction across the strip uses the XZ components. The float at 0x18 of each point feeds texture T. Global alpha comes from the first byte at 0x08 of the trail payload.

## Tracking the actor

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151D1074` | `ground_track_get_actor_point` | Point slot 0 returns actor X and Z with Y eight units above groundY. |
| `func_151D10A4` | `ground_track_get_positive_x_point` | Point slot 1 passes index 0, whose local X is 100. |
| `func_151D10C4` | `ground_track_get_negative_x_point` | Point slot 2 passes index 1, whose local X is minus 100. |
| `func_151D10E4` | `ground_track_transform_point` | Returns zero without joint matrices. Otherwise transforms the indexed offset with the first matrix. |
| `D_800AAF9C` | `gGroundTrackRootOffsets` | Both XYZ offsets have Y 8 and Z minus 20. Their X components have opposite signs. |
| `func_151D1448` | `ground_track_start_strip` | Creates a 25-slot ring with 0x28 bytes per point. The length limit is 800 for actor 0x25 and 260 or 500 otherwise. |
| `func_151D13E0` | `ground_track_end_strip` | Clears the second update, sets the timer to 40, enables fading and breaks both links. |
| `func_151D1368` | `ground_track_release_strip` | Called by both owner release functions. Forwards to ground_track_end_strip in the US code. |

## Keeping and drawing the strip

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151D15D0` | `ground_track_sample` | Trail second update 17 records the current position, computes a perpendicular in XZ and smooths the preceding direction when three points are available. |
| `func_151D197C` | `ground_track_trim_and_fade` | Third update 6 clips the last segment to the length limit. Assigns point widths and alpha by distance and scales the strip alpha by the timer during release. |
| `func_151D1C98` | `ground_track_draw` | Trail draw 18 uses source 188. Each pair of vertices lies on opposite sides of the stored position along the point's perpendicular. |
| `D_80090B14` | `gGroundTrackTextureIds` | Source 188 uses this one frame, 0x6C5, at 32 by 32. |
| `func_151D223C` | `ground_track_unlink` | Clears the owner timer's trail pointer at offset 0x30 if the strip still has an owner. |
| `func_151D2258` | `ground_track_strip_free_later` | Trail release set 19 unlinks the strip before trail_effect_free_later. |
| `func_151D2284` | `ground_track_strip_free` | The immediate entry in set 19 unlinks before trail_effect_free. |
