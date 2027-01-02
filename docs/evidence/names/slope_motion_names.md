# Slopes and player contact

[Names and their evidence](README.md)

These US names await review.

Compare [player movement](../../../src/game/players/player_movement_and_slopes.c)
with [actor physics and contact](../../../src/game/actors/actor_movement_combat_and_animation.c).
The [floating constants](../data-layout/game_79f10_float_constants.md)
give the bounds on the angle and velocity calculations.

## Slope response

The local horizontal components use the actor's yaw. The
helper converts each arctangent to degrees and subtracts 360 for
angles at or above 180 before limiting the signed result.
The usual limit is 50. The [other caller](../../../src/game/actors/actor_and_player_updates.c)
allows 180. Pitch and roll use different output paths.

Offset 0x110 of [Actor](../../../include/types.h) is `unk_110`.
The player sets it to 1, 2 or 3 and checks it while changing
animation or ending the slide. It is distinct from the current
ground class. See the [two tables](../../../src/game/data/game_data_800990C0.c)
for the limits of the size evidence. Only entry one of each is
selected here.

In the hover routine, 18 or 80 supplies the magnitude of the
downward speed limit. The upward limit is 80. Compare the
[transport code](../../../src/game/actors/actor_flight_motion.c) with the
height and gravity tests in `actor_keep_height_between`.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1505210C` | `actor_slope_angles` | Rotates a slope into the actor frame, converts both angles to degrees and limits each. Returns roll and writes pitch through the pointer. |
| `func_150511E8` | `actor_apply_ground_slope` | Updates tilt for flag 0x100000 and approaches downhill velocity for 0x80000. The physics caller tests the combined mask. |
| `func_15051558` | `player_update_slide_and_tilt` | Selects the slide heading, state, animation and speed. Also eases pitch and roll, with separate water and transport paths. |
| `func_1504CA60` | `actor_hover_above_ground` | Uses ground height plus 20 as both height targets, adjusts that for counter 3 and bounds the fall velocity. Called for transport 2. |
| `D_800CC27C` | `gSlideClass` | Comes from ground material bits 28 to 30 or a slope test. The player forces it to one before the two speed lookups. |
| `D_800990C0` | `gSlideStartSpeed` | Table used when the slide state is zero. Entry one gives a step of 0.6. |
| `D_800990E0` | `gSlideContinueSpeed` | Table used with a nonzero slide state. Entry one gives a step of 1. |

## Directions and contacts

The same physics pass clears both contact results and
`gActorTouchMask`. The bit mask records touches before the rank
comparison. A push index may therefore be available when a
carry candidate is rejected. The
[attachment code](../../../src/game/actors/flying_carrier.c) stores the
biased value in `carriedActor`.

For the three pull coordinates, follow the 0x40 bit of actor byte
0x10B from `actor_apply_hit` to the player update. The three
adjacent floats are ordered X, Z, Y.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8009917C` | `gStrafeAngles` | Sixteen direction codes index angles in eighths of a turn, using buttons and stick Y. The player rejects 0xFFFF. |
| `D_800CC27E` | `gPlayerMoveHeading` | Camera yaw added to heading. The player checks it against the direction of a potential push. |
| `D_800CC26C` | `gPushActorIndex` | Actor index recorded for contact flag 0x10. The player reads and accelerates that slot, treating zero as no push target. |
| `D_800CC26D` | `gCarryCandidateCode` | A grounded contact with flag 0x400 supplies index plus 100. The carry code subtracts 100 before attaching the actor. |
| `D_800CC270` | `gHitPullOriginX` | Actor X saved on a hit with move trait 8. Added to the pull offset in the player update. |
| `D_800CC274` | `gHitPullOriginZ` | Same attack and offset calculation for Z. |
| `D_800CC278` | `gHitPullOriginY` | Source Y subtracted from player Y to calculate the bounce and pull. |
