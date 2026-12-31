# Gunfire joints and aim planes

[Names and their evidence](README.md)

These US names await review.

[actor_gunfire_shoot](../../../src/game/weapons/actor_gunfire.c) uses two side-indexed arrangements. The names refer to the local X coordinates of the muzzles. Both branches transform two points for ordinary shots and three for a rider in first person.

The first-person path forms two displacements relative to the muzzle, crosses them and intersects the rider's view ray with the resulting plane. It passes the intersection and view direction to [bullet_create](../../../src/game/weapons/bullet_motion_and_hits.c). The flash still takes the unmodified muzzle and target offsets.

The timer update subtracts the frame step from the shot countdown, passes its negation as the bullet's initial ticks and toggles the side after each shot. A separate countdown controls rumble for the saved view. The event callback updates both actor pointers and their unique IDs when actors swap. The [cleanup callback](../../../src/game/weapons/gunfire_filter_and_cleanup.c) follows the child pointer at payload offset 0x10 where the constructor stored the camera shake.

[The timer tables](../../../src/game/effects/timed_effects.c) tie tick slot 0x27 to the update, and slot 0x25 to the event and both cleanup paths.

## Offset muzzles

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A1DD0` | `sOffsetGunJoints` | The side selects joint matrix 5 or 7 for both the shot and its flash. |
| `D_800A1DD4` | `sOffsetGunMuzzles` | The first transformed point supplies bullet position and the first flash offset. X is plus or minus 13. |
| `D_800A1DEC` | `sOffsetGunTargets` | Supplies the flash target and the Y and Z coordinates for the shot target with randomized X. |
| `D_800A1E04` | `sOffsetGunPlaneSides` | In first person this second point supplies a sideways vector after subtracting the muzzle position. |
| `D_800A1E1C` | `sOffsetGunPlaneTops` | Third input, 50 units above the muzzle and 20 farther forward. Its displacement supplies the other vector of the cross product. |

## Centered muzzles

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A1E34` | `sCenteredGunJoints` | The actor ID 0x23 branch selects joints 3 and 2 by side. |
| `D_800A1E38` | `sCenteredGunMuzzles` | First transform input and flash origin on both sides, with zero local X and Y. |
| `D_800A1E50` | `sCenteredGunTargets` | Normal shot and flash target 100 units beyond the muzzle. |
| `D_800A1E68` | `sCenteredGunPlaneSides` | In first person this point replaces the normal shot target and supplies the side vector of the plane. |
| `D_800A1E80` | `sCenteredGunPlaneTops` | The second plane vector comes from this third point after subtracting the transformed muzzle. |
