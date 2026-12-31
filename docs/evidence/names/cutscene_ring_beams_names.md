# Cutscene ring beams

[Names and their evidence](README.md)

These US names await review.

[Cutscene playback](../../../src/game/cutscenes/cutscene_events.c) calls the first
creator for event 0x31 with preset zero. For event 0x32 it takes
the interval to the next matching event, then passes pointers into
the track state when the mode is zero. Both
[creators](../../../src/game/cutscenes/cutscene_rings.c) select texture 0x17,
frame speed 0x243A and a beam with no expiry callback. The
[beam tables](../../../src/game/effects/quad_and_beam_effects.c) select the update
and vertex routines independently.

The [texture frame array](../../../src/game/data/game_data_80090150.c)
is reached through inline source 23. Runtime resources 0x101E through
0x1022 decode as five 64 by 64 intensity images of a ring. The name
describes the image. The geometry is a quad.

## Moving ring

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150DAE70` | `cutscene_create_joint_ring` | Transforms two points by the same joint matrix. Uses their scaled separation for motion and the X and Z components for orientation. |
| `func_150DB114` | `cutscene_joint_ring_update` | First update table, slot 9. Damps movement, changes the two scale factors, adds to the base size and reduces alpha. |
| `func_150DB2D8` | `cutscene_joint_ring_vertices` | Vertex slot 7. The horizontal offset is the width times direction X and negative direction Z. The vertical offset is the height. |
| `D_80088910` | `gJointRingOrigins` | The first transformed point becomes the initial position. |
| `D_8008891C` | `gJointRingTargets` | Subtracting the origin from this transformed point gives the axis before scaling. |
| `D_80088928` | `gJointRingJoints` | The two transforms use joint matrix 15 for preset zero. |
| `D_8008892C` | `gJointRingDeltaScales` | Each component of the difference is multiplied by 0.108. |
| `D_80088930` | `gJointRingLifetimes` | Timer 100 in the beam parameters. |
| `D_80088934` | `gJointRingInitialSizes` | Base for both dimensions, initially 8.11. |
| `D_80088938` | `gJointRingGrowthRates` | Added to the base size at 0.7 times the frame step. |
| `D_8008893C` | `gJointRingVelocityFactors` | Applied to all three delta components before integration. The factor is 0.948. |
| `D_80088940` | `gJointRingAlphaSteps` | Subtracts four per callback. Zero still returns one. A negative remainder ends the effect. |
| `D_80088944` | `gJointRingWidthRates` | Starts at 0.007. The sign flips beyond the scale limits of 0.8 and 1.2. |
| `D_80088948` | `gJointRingHeightRates` | Starts at 0.012. The second scale oscillates independently. |

## Track ring

The [track callbacks](../../../src/game/cutscenes/cutscene_track_ring.c) identify
the pointed-to fields for this event. The three track floats
starting at 0x18 give half width, alpha and half height in that
order. Other events can use those slots differently.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150DB518` | `cutscene_create_track_ring` | Passes the time interval to beam_effect_create. Its 20-byte payload holds five live pointers. |
| `func_150DB630` | `cutscene_track_ring_update_alpha` | Second update table, slot 10. Clamps the referenced float to the byte range before setting beam alpha. |
| `func_150DB714` | `cutscene_track_ring_vertices` | Vertex slot 8. Reads the current yaw, half width, half height and position from the track. |

## Shared image

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800915BC` | `gCutsceneRingTextureIds` | Frame IDs of the texture selected by both event handlers. |
