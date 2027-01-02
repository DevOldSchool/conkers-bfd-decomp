# Wake trail points and attachment slots

[Names and their evidence](README.md)

These US names await review.

[Wake creation](../../../src/game/effects/trails/wake_trails.c) uses opposite signs for
the two offsets from the owner. Mode 6 and mode 7 each have a trail slot
and an adjacent restart slot. The [dispatch arrays](../../../src/game/effects/trails/trail_effects.c)
use index 5 for point updates and drawing, and indices 6 and 7 for events
and release.

The stored width is used across the strip. A separate fading value is
multiplied by the edge alpha for rendering. S advances at each new point.
The T origin advances each tick, with the other edge one span away.

The draw names identify the path. The [twin comparison](../matching/pending_functions_20270101.md#texture-wrap-in-func_1519fe6c)
separately supports the inferred wrap test and S copy accepted on
2027-01-01.

The node is the actor state effect prefix. Its actor and ID are at
0x18 and 0x1C. The 0x24 bytes at 0x34 supply the ground packet copied
by trail_effect_create. The trail slots start immediately after it.

## Point ring and geometry

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1519F4F0` | `wake_trail_update_points` | Advances X and Z by velocity, probes ground near the old Y, and retires points on lifetime, fade or position limits. Scrolls the texture origin with frame ticks. |
| `func_1519FE6C` | `wake_trail_draw` | Draw slot 5. Builds the strip from point widths, faded alpha and texture coordinates. The call site supplies the view index and display list. |

## Attachment lifetime

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1519F108` | `wake_trail_free_later` | Clears the matching mode 6 or mode 7 trail slot when linked, then calls trail_effect_free_later. |
| `func_1519F168` | `wake_trail_free` | Clears the corresponding slot before immediate release. |
| `func_151A0950` | `wake_trail_event` | Handles event 10. Detaches if the subject pointer or unique ID matches the actor stored on the owner node. |
