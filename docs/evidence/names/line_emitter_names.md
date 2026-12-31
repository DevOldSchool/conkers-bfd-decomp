# Line emitter paths and twin smoke

[Names and their evidence](README.md)

These US names await review.

The [table layout](../data-layout/game_1368c0_float_constants.md) gives the extents. The joint emitter uses joint 9. The placed object emitter transforms through placed_object_build_transform. Each takes one random fraction for the segment, another for a point on it and a third for a direction from its first end towards the opposite edge of the triangle. Both accumulate rate times the total weight times the frame step. The segment weights match the joint path lengths to within three units in the last place. The placed object path has different lengths.

The actor and placed object timers store different payloads at 0x28. Their model callback reads the source pointer there and takes a key from byte 0x3B of that source. For actors this is unique_id. For placed objects it is the low byte of settings. The byte at 0x13 of the timer is the callback set. It selects light mode 1 for set 26 and 2 otherwise. The bytes at 0x0C and 1 go to the event key and group parameters of model_effect_create.

The smoke timer copies 0x14 bytes. Its last two floats set the base and random range for the emission rate. No access to the extra word at 0x14 in the update view is established.
Both actor payloads begin with an EffectOwner. Event 0x2D in [the handlers](../../../src/game/effects/actors/line_and_smoke_events.c) exchanges either actor for the other one and takes the corresponding key. The smoke sprite receives one extra float, 0.910801. Sprite update 16 reads it as the damping factor for the velocity vector.

## Line geometry

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A24B0` | `gLineEmitterJointPoints` | Each row with its successor gives a segment in joint space. actor_joint_9_line_emitter_update interpolates on it and transforms both ends. |
| `D_800A2504` | `gLineEmitterWeights` | The first six floats weight the segment draws for both paths. Element 6 scales each draw and both emission rates. |
| `D_800A2520` | `gLineEmitterJointCorners` | For each joint segment, the third vertex sent to the emission callback and used to calculate the direction. |
| `D_800A2568` | `gLineEmitterObjectPoints` | The seven local points read by placed_object_line_emitter_update. |
| `D_800A25BC` | `gLineEmitterObjectCorners` | The six corresponding third vertices, transformed by the same placed object matrix. |
| `D_80088C60` | `gLineEmitterPostCallbacks` | Both updates check a second index after emission. The four creator calls in cutscene_events.c pass minus one to skip this null slot. |

## Joint 9 smoke

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A2604` | `gTwinSmokeOrigin0` | Transformed into origins[0] for the sprite position. |
| `D_800A2610` | `gTwinSmokeOrigin1` | Transformed into origins[1]. A random bit chooses between the two. |
| `D_800A261C` | `gTwinSmokeTarget0` | The first transformed direction point, 40 units along negative local X from origin 0. The update subtracts origin 0 before scaling. |
| `D_800A2628` | `gTwinSmokeTarget1` | The second direction point is 50 units along positive local X from origin 1. |
