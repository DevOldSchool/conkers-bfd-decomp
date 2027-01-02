# Mesh animation, cutscene lamp tracks and vehicle attachments

[Names and their evidence](README.md)

These US names await review.

The [mesh allocator and dispatch tables](../../../src/game/effects/mesh_effects.c)
connect the request to a model, two vertex buffers for each view,
and a payload after the buffers. The display list follows the
draw callback only if that callback returns nonzero. The render
index can change after allocation. The event handler dispatches
on a separate kind byte.

The update table has four slots. Its existing erased callback
declaration and the argument lists of individual routines differ.
These names follow the slot assignments, payloads and routine
bodies. They leave the calling conventions intact.

## Mesh draw dispatch

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1513B968` | `mesh_effect_set_identity` | Draw 0 writes the identity matrix for the current buffer and returns true. The nine patch mesh also calls it. |
| `func_1513BAD4` | `mesh_effect_skip_draw` | Draw 2 always returns false, suppressing the commands that would draw the mesh. |

## The swinging lamp

[Lamp creation](../../../src/game/effects/scenery/swinging_lamp.c) pairs model 427
with update 0 and draw 1. Model 428 has update 1 and draw 4.
Both carry a 0x24 byte state. The [cutscene calls](../../../src/game/cutscenes/cutscene_events.c)
supply the event payload and distinguish the two operations.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15108AB4` | `swinging_lamp_update_mesh` | Update 0 advances two phases and computes tilt around X and Z. Then it ticks the track and updates the height. |
| `func_15108B80` | `swinging_lamp_tick_track` | Decrements the timer in ticks while the track differs from 999 and detaches it once negative. |
| `func_15108BC0` | `swinging_lamp_update_height` | Takes Y from an active track in scene zero, falling back to 226 when detached or the scene is inactive. |
| `func_15108C38` | `swinging_lamp_update_lit_mesh` | Update 1 applies the same swing and track logic, then chooses draw 4 if lit or draw 2 otherwise. |
| `func_15108D24` | `swinging_lamp_build_matrix` | Draw 1 uses the two angles and the height to build the current fixed matrix. |
| `func_15109120` | `swinging_lamp_project_texture` | Draw 4 projects all 16 transformed points onto a horizontal camera basis and world Y to obtain texture coordinates. |
| `D_80088C50` | `gSwingingLampTrackEventTypes` | Effect types 0x38 and 0x54 receive the track message. |
| `D_80088C58` | `gSwingingLampToggleEventTypes` | A second copy of the same two mesh types receives event 30. |
| `func_15108FFC` | `swinging_lamp_send_track` | Sends event 29 with the track index, tick duration and scene index from cutscene playback. |
| `func_15109064` | `swinging_lamp_mesh_event` | Kind 1 stores the track fields on event 29 or toggles the lit byte on event 30. |
| `func_151090DC` | `swinging_lamp_send_toggle` | The cutscene branch that sends event 30 to both types with no payload. |

## Nine animated patches

[Case 12](../../../src/game/cutscenes/cutscene_events.c) and
[native effect 43](../../../src/game/events/event_effect.c) both reach the
[guarded call](../../../src/game/effects/patch_drips_fade_and_flash.c). The [flag](../../../src/game/data/game_data_80088980.c)
records the attempt even if the allocation or size check fails.
The names describe the geometry without assigning a material.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150E0300` | `patch_mesh_enable_once` | Enables point light group 6 and calls the constructor unless the flag is already set. |
| `D_80088980` | `gPatchMeshStarted` | Set after the creation attempt, cleared by scene setup and the W2 Harbour initializer. |
| `func_1513BAE8` | `patch_mesh_create` | Requests model 0x1AE with update 2 and draw 5. Requires 0x1180 bytes for vertices and starts five animation values at zero. |
| `D_800A49C0` | `gPatchMeshCenters` | Nine centers. Each one supplies the camera basis and the reference point subtracted from its vertices. |
| `D_800A4A2C` | `sPatchMeshRanges` | Nine contiguous ranges of 12 then eight times 16 vertices cover 140 vertices of 16 bytes apiece in each buffer. |
| `func_1513BBFC` | `patch_mesh_project_texture` | Draw 5 computes the horizontal direction for each patch and uses height above its center for V. Subtracts the respective scrolling offsets. |
| `func_1513BEB0` | `patch_mesh_update` | Update 2 scrolls U, oscillates V and separately advances the phases controlling texture width and height. |

## W2 Lab

[The level initializer](../../../src/game/levels/level_init_lab.c) creates six
models. For entries 0, 2 and 5 it also requests a mesh and a light.
The [two swing paths](../../../src/game/effects/scenery/lab_swing.c) start with the
same values. Light update 22 follows the model tilt.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150F23E0` | `lab_model_update_swing` | Model update 16 computes X and Z angles from the six floats appended by level_w2_lab_init. |
| `func_150F2480` | `lab_mesh_update_swing` | Mesh update 3 uses the corresponding phases, amplitudes and speeds stored in MeshSwing. |
| `func_150F2518` | `lab_mesh_build_matrix` | Mesh draw 6 applies both angles and the saved translation to the matrix for the current buffer. |

## Vehicle attachments

[Vehicle setup](../../../src/game/effects/actor_start_effects.c) groups the mesh
with the engine, tracks, smoke and joint lights. The
[mesh and sound callbacks](../../../src/game/weapons/vehicle_and_projectile_effects.c)
read the same actor. The sound key packs motion in the low
seven bits, a rising flag in bit 7, volume in the next byte and
a twelve bit countdown starting at bit 16.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151B9F00` | `vehicle_create_mesh` | Requests model 0x1AD, draw 3 and kind 2. Excludes the partner view where appropriate and copies the owner after the vertices. |
| `func_151BA084` | `vehicle_mesh_project_texture` | Draw 3 uses joint 1, skips first person and projects 20 vertices relative to a texture origin aligned in steps of 1024. |
| `func_151BA468` | `vehicle_mesh_event` | Kind 2 handles owner removal and exchanges the actor and key in both directions on event 0x2D. |
| `func_151BB044` | `vehicle_start_engine_sound` | Starts dynamic sound 0x4A7 at the actor and supplies the update function below. |
| `func_151BB0E0` | `vehicle_update_engine_sound` | Follows the living actor and checks its speed and stick direction. Switches between 0x4A7, 0x4A8 and 0x4A9, adjusting volume and pitch. |
| `func_151BC074` | `vehicle_create_light_ray` | The single player branch of actor_create_vehicle_effects starts a ray light on joint 1. |
| `D_800AA760` | `gVehicleLightRayStart` | Local start supplied to light_effect_create_ray. |
| `D_800AA76C` | `gVehicleLightRayEnd` | The corresponding local endpoint. |
| `D_800A5958` | `gVehicleWhiteLightOffset` | Passed to light_effect_create_at_joint with three 255 channels at joint 1. |
| `D_800A5964` | `gVehicleRedLightOffset` | The red light at the same joint uses attachment kind 0x19. |
| `D_800A5970` | `gJoint5LightRayStart` | Local start used by the separate actor_start_effect_ray_light at joint 5. |
| `D_800A597C` | `gJoint5LightRayEnd` | Corresponding endpoint passed with range scale 0.023502. |

## Death fragments

[The death switch](../../../src/game/players/player_death_and_respawn.c) selects by actor
ID. The [fragment code](../../../src/game/weapons/vehicle_and_projectile_effects.c) passes its
first packet to [the angle spread](../../../src/game/effects/particle_spread_and_emission.c).
The following packets use model update 13 and ground callback 12
from the [model tables](../../../src/game/effects/model_effects.c).
In the data names the two digits after Fragment denote a
hexadecimal model index. The targets are points in joint space.
The code subtracts the transformed origin to obtain a velocity.
The matrix selector is 2. The model matrix helper passes the
parameters at 8 and 12 to [matrix_build_fixed](../../../src/game/effects/ground_effects_and_render_helpers.c)
as the factors for the X and Z rows and the Y row respectively.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151BA518` | `actor_emit_death_model_fragments` | Death cases 0x28 and 0x77 emit a particle spread. With a visible joint matrix they also launch model fragments. |
| `D_800AA590` | `gDeathFragment27Origin` | Local position of the first model, index 0x27. |
| `D_800AA59C` | `gDeathFragment27Target` | Transformed and reduced by the starting position before multiplying by speed. |
| `D_800AA5A8` | `gDeathFragment28Origin` | Model 0x28 starts here. |
| `D_800AA5B4` | `gDeathFragment28Targets` | Two possible target positions selected by one random bit. |
| `D_800AA5CC` | `gDeathFragment29Origins` | Starting points for up to four fragments with model index 0x29. |
| `D_800AA5FC` | `gDeathFragment29Targets` | Corresponding velocity targets for those four points. |
| `D_800AA62C` | `gDeathFragment29Sizes` | Values assigned to both size fields at 8 and 12 for model 0x29. |
| `D_800AA63C` | `gDeathFragment2BOrigin` | Shared initial position for the next two candidates with model 0x2B. |
| `D_800AA648` | `gDeathFragment2BTargets` | One target per candidate. |
| `D_800AA660` | `gDeathFragment2BAngles` | Added component by component to the rotation of joint 1. |
| `D_800AA678` | `gDeathFragment2COrigins` | Starting positions for four possible model 0x2C fragments. |
| `D_800AA6A8` | `gDeathFragment2CTargets` | Their velocity targets in local space. |
| `D_800AA6D8` | `gDeathFragment2CAngles` | One rotation offset per candidate. |
| `D_800AA708` | `gDeathFragment2CSizes` | Values used at 8 and 12 in the last group. |
