# Range checks, zone searches and effect curves

[Names and their evidence](README.md)

These US names await review.

[The utility functions](../../../src/game/effects/ground_effects_and_render_helpers.c)
include both an interval clamp and a single-value clamp.
Their callers distinguish the endpoint and field conventions.

## Bounds and matching

The [flame jet](../../../src/game/effects/characterflamethrower.c)
passes the string power with a source file and line. The
shift gives 250 before the caller multiplies by 0.01.

The search orders the endpoints, raises the start to at least
zero and lowers the exclusive end to at most gZoneCount.
Bits 0 through 10 select position, dimensions, pitch, yaw,
disabled, kind, flags, subtype and the three words at 0x18,
0x1C and 0x20. The pattern supplies a plain kind and the
[zone](../../../include/types.h) supplies kindAndShape shifted
right by two. With bit 0x1000 set, all selected fields must
match. Without it, any selected field suffices. With none
selected those modes give the last entry and no entry respectively.

[Damage stage creation](../../../src/game/levels/level_init_war.c)
passes 0x11A0 with kind 3, subtype 0x15 and the stage index
at 0x18. A hit supplies X, Z and the half width. A miss leaves
the zeroed centre and sets the radius to 10.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151422C0` | `tuning_value_midpoint` | The flame jet power setting passes 1 and 500. Returns their sum shifted right by one. |
| `func_15143DA8` | `math_clamp_s32_in_place` | Orders the supplied bounds and stores the nearer bound if the value lies outside. Returns 1 for a low clamp, 2 for high and 0 inside. |
| `func_151438D8` | `zone_find_last_matching` | Searches the clamped half-open range. Every qualifying entry overwrites the result. The last one wins. |

## Angles and vectors

In the [actor layout](../../../include/types.h), halfword
0x3D is facingAngle at 0x7A. A stationary
[wake trail](../../../src/game/effects/trails/wake_trails.c) uses the
returned byte and the byte minus 0x40 for the two cosines.
The separate wrap helper maps 256 to 1 and -1 to 254.
There is no evidence it is used for this facing calculation.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15143834` | `math_spherical_to_vector_wrapper` | Forwards the two angles, distance and destination unchanged to math_spherical_to_vector. |
| `func_15143E08` | `actor_facing_byte_plus_quarter_turn` | Extracts the high byte of facingAngle, adds a quarter turn and keeps the low byte of the sum. |
| `func_15144C2C` | `math_wrap_by_255` | Adds or subtracts 255 until the signed input is in 0 through 255 inclusive. Both endpoints remain valid. |

## Effect curves

The first 101 stored floats can be reproduced by starting X
at zero, advancing by 0.01f in single precision and rounding
the single-precision square root of one minus X squared to six
decimal places. At index 100 the accumulated X is about
0.99999934. The small positive height matters because the
caller tests it before computing the reciprocal. This check
describes the table values. The original generator is unknown.

[Sight warp](../../../src/game/effects/effects_sight.c)
first looks up the absolute Y coordinate at unit radius.
It then passes absolute X with that height as radius and
its reciprocal as the index scale. The helper assumes the
caller supplies a coordinate in range.

The [dim](../../../src/game/levels/split_half_and_raptor_nest.c) and
[bright](../../../src/game/camera/red_flicker_and_rock_solid_camera.c) red updates
use a timer, target and current component. When the timer
goes below zero, three low-bit combinations choose the
low interval and one chooses the high interval. The frame
step changes the timer. The interpolation factor is applied
once per call.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A548C` | `gQuarterCircleHeights` | 101 heights for horizontal coordinates stepped by 0.01f. Entry 100 is 0.001145f and entry 101 is zero. |
| `func_15145A0C` | `math_quarter_circle_height` | Scales the coordinate before truncating the index and multiplies the selected height by the radius. |
| `func_151467A4` | `effect_update_flicker_value` | Counts down to a new random target, then moves the value a fixed fraction of the remaining distance each call. |
