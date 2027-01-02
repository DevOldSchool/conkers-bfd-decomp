# Flock spawning, flight and wing animation

[Names and their evidence](README.md)

These US names await review.

In [creature_flock_spawn](../../../src/game/effects/scenery/creature_flock_models.c) three
different numbers select the behaviour. The spawn request selects
a constructor. The effect type selects a callback in
[gEffectTypes](../../../src/game/effects/effect_dispatch_and_lifetime.c). The model slot
selects the animation data. For example, request 4 uses effect
type 0x13. That effect draws slot 10 before takeoff and uses slot 7
in flight. A request can also use several slots with one draw list.

The [flight code](../../../src/game/effects/scenery/creature_flock_members.c) stores a group
at offset 0x90. This selects one of four active flags. It is
independent of the group in the effect list header. The code can
stop the whole flock when the corresponding zone expires.

## Spawning and flight

The player extension flag at 0x57 is named slamLanded.
[Player input](../../../src/game/players/player_aim_and_actions.c) sets action byte 0xA9
to 2 and requests animation 0x4A. Only that case in
[player_update_landing](../../../src/game/actors/actor_movement_combat_and_animation.c) starts
animation 0x4B and sets the flag for player slots. The
[actor pass](../../../src/game/actors/actor_and_player_updates.c) clears it before a
new update. [Moving objects](../../../src/game/placed_objects/placed_object_target_motion.c)
also test this flag. The flock path reads the target of the
requested camera, which may have no extension.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1500C1E0` | `creature_flock_reset` | Clears four group flags and sound timers. Marks all eleven model states as unused and clears the slots and setup lists. |
| `func_15184118` | `player_slam_landed` | Checks for an extension and the flag set by a slam landing. Spawn request 3 requires this test. |
| `func_15174BF0` | `creature_flock_spawn_from_slam` | Only called by the slam path. Spreads type 0xA members around the source with a heading based on the camera to source vector. |
| `func_15174FA4` | `creature_flock_spawn_at_surface` | Spawns type 0x13. Finds the lowest surface candidate and chooses the resting or flying phase. |
| `func_15175390` | `creature_flock_spawn_in_range` | Uses inner and outer distances around home, a height range and a choice of effect types and model slots. |
| `func_15175958` | `creature_flock_update_member` | Steers a single flyer. Handles home range, model selection, sound, fading and view rejection according to the flags. |
| `func_1517685C` | `creature_flock_update_takeoff` | Type 0x13. Inside 400 units of the first actor the resting phase gives way to takeoff. At 300 above the base height it switches to flight. |
| `func_15176DF0` | `creature_flock_draw_member` | Builds the member transform, moves brightness towards the level selected by the surface and draws the selected model. |
| `func_151770C8` | `creature_flock_draw_takeoff` | Type 0x13. Tests a 4000-unit far plane. Draws slot 10 in phase zero and calls the shared member draw in the other phases. |
| `D_800DDF5C` | `gCreatureFlockActive` | Four slots. A spawn looks for zero, reserves a slot for a persistent group and returns the index. Zone expiry clears it. |
| `D_800DDF60` | `gCreatureFlockSoundTimers` | Type 0x13 starts sound 0x10 when its group's timer is zero. The model update subtracts frame ticks and clamps at zero. |
| `D_800A7170` | `gCreatureFlockSurfaceBrightness` | Four brightness targets indexed by bits 5 and 6 of the surface flags. |
| `D_800D9C50` | `gSecondViewMatrixFloat` | One 0x40-byte matrix past gViewMatricesFloat. The member update tests the second view here after the first rejects the position. |

## Model pairs and setup

The [slot layout](../../../include/types.h) is five pointers wide.
From 0x800DDE80 the slot 7 down vertices are at 7 × 0x14 + 8.
Slot 8 starts at 8 × 0x14. The signed model states at 0x800DDF68
are a byte apart and the list addresses at 0x800DDF78 are four
bytes apart. The names below preserve the separate declarations
for these interior addresses.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151838B0` | `creature_flock_load_shared_variant` | Loads the base slot and obtains the next resource with separate vertices. The second slot takes the first display list and no texture list. |
| `func_15183974` | `creature_flock_load_pair` | Loads the slots in order with creature_flock_load_model. Gives the second slot the first one's display list. |
| `func_151839F0` | `creature_flock_load_rest_model` | Called with flight slot 7 and rest slot 10. Loads the second resource only when the flight model is present. Retains its own display list. |
| `D_800A72D0` | `gCreatureFlockEffectTypes` | The setup callback searches these eleven type numbers and issues the corresponding setup list. |
| `D_800DDF14` | `gCreatureFlockModel7DownVertices` | Read when initializing a type 0x13 flyer with model index 7. This is the downVertices pointer in slot 7. |
| `D_800DDF20` | `gCreatureFlockModel8Resource` | The release path for the 8 and 9 pair frees and clears this resource when slot 8 is unused. |
| `D_800DDF69` | `gCreatureFlockNextModelState` | Address of element 1 of gCreatureFlockModelStates. Indexing by the base slot marks its neighbour active. |
| `D_800DDF70` | `gCreatureFlockModel8State` | The slot 9 release path checks this for the unused value -2 before releasing the slot 8 resource. |
| `D_800DDF71` | `gCreatureFlockModel9State` | The slot 8 release path defers freeing the resource while this state is not -2. |
| `D_800DDF98` | `gCreatureFlockModel8SetupList` | Element 8 of gCreatureFlockSetupLists. Cleared when the paired release frees slot 8. |

## Wing animation

Compare the [bounded angular motion](../../../src/game/effects/scenery/creature_flock_vertex_flap.c)
with [the two vertex buffers](../../../src/game/effects/scenery/creature_flock_sway.c).
The same offsets in [FlyerPreset](../../../include/game_objects.h)
are used for different quantities by the three animation paths.
In particular, offset 0x24 holds a velocity in one path and a
phase angle in another.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15165C80` | `creature_flock_flap_vertices` | Divides the index list into two halves. Writes opposite X and equal Y and reverses angular velocity at the two limits. |
| `func_1517725C` | `creature_flock_flap_two_pairs` | Slot 7 uses two radii. The second vertex pair follows the first at a phase offset of 30 degrees. |
| `func_15179DB0` | `creature_flock_sway_vertices` | For slots 8 and 9 two independent phases shift selected X coordinates in the up and down vertex buffers. |
| `D_8008D0B0` | `gCreatureFlockPresets` | Eleven FlyerPreset records indexed by model slot for steering and vertex motion. |
| `D_8008D318` | `gCreatureFlockUpPresets` | Three more presets indexed by slot minus two for the up vertices of slots 2, 3 and 4. |
| `D_8008D3C0` | `gCreatureFlockWingIndices` | The model update passes one vertex index list for each of slots 0 through 6. |
| `D_800A72DC` | `gCreatureFlockWingIndices0To1` | Slots 0 and 1 use vertices 13 and 16. |
| `D_800A72E0` | `gCreatureFlockWingIndices2To5` | Slots 2 through 5 use vertices 1 and 3. |
| `D_800A72E4` | `gCreatureFlockWingIndices6` | Slot 6 uses vertices 9 and 10 on one side, 13 and 16 on the other. |
| `D_800A72E8` | `gCreatureFlockWingCounts` | The first six lists have two indices. Slot 6 has four. |

## Swarm targets

The [swarm creator](../../../src/game/effects/scenery/swarm_members.c) allocates a
type 0x3A emitter and type 0x3B children. It uses the tag -0x8000
in place of the third coordinate to select a pointer to three
floats. [swarm_update](../../../src/game/effects/scenery/swarm_control.c) follows it
and clamps the member speed at +0x32 toward 800 or 1600 with a
100-unit distance test. In swarm_update_member, sine and cosine
times that speed produce the horizontal velocities. The earlier
name volume was misleading. The sound calls use a separate constant.

The child receives 0x38 bytes at +0x10. Its callback byte selects
entry 6 in gMovingEffectUpdateCallbacks. Compare the [moving effect
fields](../../../include/game_effects.h) and the integration after
the callback in moving_effect_update. The vertical term at +0x32
of the child is added to the velocity at +0x30. Its turn counter
and target heading share a word that the constructor copies without
initializing. The names preserve that behaviour.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800CC2E4` | `gFirstActorX` | Request 1 passes the address of this float to swarm_create. swarm_update reads three successive floats for a moving target. This is gActors plus 0x14. |
| `D_800CC2E8` | `gFirstActorY` | The next float. Actor scripts add the 0x32C actor stride and compare the result to y_position. |
| `D_800CC2EC` | `gFirstActorZ` | The third float. The actor path code copies it and gFirstActorX into the X and Z components of a waypoint. |

## Swarm texture selection

For the [four textures](../../../src/game/data/game_data_80090150.c)
the frame field alternates by XOR with 0x100. The texture itself
depends on movement relative to the first camera. The first
projection is vx cos(yaw) − vz sin(yaw). Its sign selects a flag.
Its magnitude selects the first two textures or a further test on
vx sin(yaw) + vz cos(yaw). These names describe the selection
tests and leave the depicted species open.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8009066C` | `gSwarmLargeProjectionTexture` | Entry 6 of gEffectTextureSources. Used at creation and for an absolute camera projection over 0x200. |
| `D_80090660` | `gSwarmMediumProjectionTexture` | Entry 7. Selected for a projection above 0x100 and no larger than 0x200. |
| `D_80090678` | `gSwarmNonnegativeSideTexture` | Entry 8. At the lower magnitudes the second projection selects this texture when nonnegative. |
| `D_80090684` | `gSwarmNegativeSideTexture` | Entry 9 for a negative second projection at the same magnitudes. |
| `D_80090640` | `gSwarmLargeProjectionIds` | Two frame IDs for the texture at index 6. |
| `D_80090648` | `gSwarmMediumProjectionIds` | Two frame IDs for the texture at index 7. |
| `D_80090650` | `gSwarmNonnegativeSideIds` | Two frame IDs for the texture at index 8. |
| `D_80090658` | `gSwarmNegativeSideIds` | Two frame IDs for the texture at index 9. |
