# Cutscene spray, trail and tripwire commands

[Names and their evidence](README.md)

These US names await review.

[The cutscene command interpreter](../../../src/game/cutscenes/cutscene_events.c) supplies the tracked actor and position. The parameters unused by the spray do not control its allocation group or event key.

## Actor spray and trail

[The spray packet](../../../src/game/cutscenes/cutscene_actor_blood_spray.c) is copied by [blood_spray_create](../../../src/game/effects/blood.c) to offset 0x18. The field at 0x2A lands at 0x42, the timer in [BloodSprayEffect](../../../include/game_effects.h). [The trail helper](../../../src/game/effects/trails/trail_motion.c) adds three slots to the supplied capacity and uses the same angle convention for both axes, with a quarter-turn offset for sine.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150F6890` | `cutscene_create_actor_blood_spray` | Case 16 requires an actor and positive delta. It places the actor and unique ID, joint 3 and the delta as the spray timer into the packet passed to blood_spray_create. |
| `func_15148F1C` | `cutscene_create_angled_trail` | Command 0x33 sends the track position, yaw and pitch. The horizontal speed is scaled by the pitch cosine and resolved along X and Z by yaw. The motion settings include the texture, gravity and width. The scene index becomes the trail event key. |

## Tripwire zones

[The zone command loop](../../../src/game/cutscenes/cutscene_tripwire_flags.c) uses the command and event formats in [effects_sight.c](../../../src/game/effects/effects_sight.c).

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150F5340` | `cutscene_clear_tripwire_zone_flags` | Case 14 sends command 1 to each listed zone and then calls point_light_set_group_disabled for group 9. Tripwire event 0x3A matches the zone and clears flag 2 on command 1. |
| `D_800A1AB0` | `gCutsceneTripwireZoneIndices` | The loop copies this sequence of 17 words of zone indices 6 through 22. It passes the address of each selected zone, with no sentinel. |
