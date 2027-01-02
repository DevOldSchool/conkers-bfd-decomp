# Player lift motion and offsets

[Names and their evidence](README.md)

These US names await review.

Compare the [player update](../../../src/game/players/player_movement_and_slopes.c),
[lift motion](../../../src/game/players/player_lift_and_actor_motion.c) and
[actor definitions](../../../include/types.h). Movement to a
target, a ground-relative offset and rotation all affect the
pose but use different state.

## Lift

Both the [boiler lift](../../../src/game/placed_objects/placed_object_mesh_and_sway.c) and the
[proximity hinge](../../../src/game/placed_objects/placed_object_doors_and_vertices.c) set the mode
at extension offset 0x6B (`liftMode`) and write the link point
to signed halfwords 0x6C, 0x6E and 0x70 (`liftTargetX`,
`liftTargetY`, `liftTargetZ`). The player calls the motion
helper with a nonzero mode.

Modes 1 and 3 close 40 percent of the gap and mode 2 takes the
target directly. The player saves Y at 0x1CC before moving.
In mode 4 the integer part of height above ground decides
whether to clear the mode or play animation 0x38. Both
paths then apply gravity. All modes compare Y to water height. The call
sets the water state when the actor passes below the surface.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15052260` | `player_update_lift_motion` | Moves toward the target with an 80-unit drop in modes below four, then applies gravity and tests water height on release. |

## Root offset

See the [selector](../../../src/game/actors/actor_and_player_updates.c) and
[table extents](../data-layout/game_rodata_tables.md). Index
by the low five material bits. There are 20 triples, even
though the mask admits more indices. A zero multiplier uses
the base alone. Otherwise the base minus horizontal velocity
is scaled by one tenth of the signed multiplier.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1504BA38` | `player_set_ground_root_offset` | Uses a material triple when the player is at most ten units above ground. Resets the target to zero higher up. |
| `D_80099140` | `gGroundRootOffsets` | Twenty signed triples. A base and a multiplier give the root offset. The third value can supply a missing speed percentage. |
| `func_1505250C` | `actor_approach_root_offset` | Advances the current Y offset toward the target by a twelfth of the difference and one extra unit toward the target. |

## Pitch

The aim helper receives the player's current action in
one call and zero in [actor aiming](../../../src/game/actors/actor_movement_combat_and_animation.c).
The pitch routine receives an angle, speed and rate from
[cutscene_sprays_and_projectile_effects.c](../../../src/game/effects/cutscene_sprays_and_projectile_effects.c) and
[multiplayer_volcano_race.c](../../../src/game/levels/multiplayer_volcano_race.c). Its sign test
adds a quarter turn to the angle difference and tests bit 15.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1504C9E4` | `actor_approach_aim_pitch` | Uses the high bit of an eight-bit difference to choose direction. A sign crossing snaps to the target. Action 0x10 doubles the step. |
| `func_15052490` | `actor_pitch_by_travel_direction` | Sets yaw from facing and adds or subtracts speed times rate and time step from pitch according to travel direction. |
