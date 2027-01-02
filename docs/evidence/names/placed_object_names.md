# Placed objects and wave surfaces

[Names and their evidence](README.md) · [Level events](event_zone_task_names.md) · [Cutscene tracks](cutscene_text_names.md)

These US names await review. The placement handler selects what a
level object does each tick and how it responds to contact. A handler
can serve several models. The names describe the operations shared by
those uses.

## Reading the handler table

The [loader](../../../src/game/placed_objects/placed_object_loading.c) reads the callback word
at offset 0x14 of the placement record. Values below 0xFFFF index the
[table at 0x80088C90](../../../src/game/data/game_data_80088C90.c).
The loader copies the update pointer, contact pointer and
`contactForAllActors` flag. Larger values and 0xFFFF take the direct
update pointer path and clear the contact pointer. The two columns
have different signatures.

- 83 slots use 82 distinct update functions. Slots 1 and 2 share the
  lift update. Slot 1 shares a contact function with 72.
- Nine slots use five contact functions. The sliding door in slot 3
  shares its contact function with 54, 80 and 81. Slots 18, 58 and
  82 have the flag set and a null contact pointer.
- The empty updates in slots 22, 55 and 71 retain their address names.
  The loader treats 22 specially even though its update does nothing.

To verify the slot numbers, compare the three words of each row in
the linked US GAME data with the US function addresses in the inventory.
Then group the `word_14` values from
[the object placement manifest](../../../scripts/model_assets.py).
The 727 records from 54 bank 0B lists and 511 records from bank 0C
child 2 use 69 distinct IDs, up to 86. The final two zero rows are
inferred [by fit](../data-layout/game_data_files.md). Neither reader
bounds the index to 89. Case 10 of the [object event
command](../../../src/game/events/event_placed_object.c) can replace the handler
during play. A placement count only describes the initial records.

Slot numbers below are decimal. Level-specific names also use the
level passed to the [placement loader](../../../src/game/levels/level_start.c).
For example, slots 46 and 47 occur in the front end, and the clock
and pendulum updates read story time and drive the swinging angle,
respectively.

## State changes, lifts and doors

The [group helper](../../../src/game/placed_objects/placed_object_door_groups.c) reads state at
0x73, settings at 0x3C and the Y angle at 0x04. Its four entries
remember each door's group at registration. The helper reads the
current group as a signed byte. A negative value skips synchronization.
A peer in state 3 rejects state 2 and one in state 0 rejects state 1.
Bit 2 of the state byte can also exclude a peer. The sound table has
16 rows of six halfwords. Its second label is an interior address.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150BFA7C` | `placed_object_update_lift` | Update slots 1, 2. Saves the starting Y, steps between heights and can trigger camera shake and rumble. |
| `func_15117D3C` | `placed_object_contact_lift` | Contact slots 1, 72. Requires interaction state 1 and object flag 4. The idle object enters state 2 when the additional settings check succeeds. |
| `func_1511B07C` | `placed_object_update_sliding_door` | Update slot 3. Stores the closed X and Z, approaches the selected targets and checks for a cutscene track first. |
| `func_151193AC` | `placed_object_contact_door` | Contact slots 3, 54, 80, 81. Requires interaction state 1 with no parent. Sets state 2 when the low three object state bits are clear. |
| `func_151152A8` | `placed_object_lower_on_contact` | Update slot 6. Saves Y and descends at the packed rate while flag 4 is set. Eases back to the saved height otherwise. |
| `func_15115368` | `placed_object_shake_and_drop` | Update slot 7. Counts ticks of contact, shakes the object with a sine, lowers it and resets its height and flags. |
| `func_1511BEBC` | `placed_object_update_boiler_lift` | Update slot 12. Faces the camera, checks nearby players and updates vertical speed, a packed timer and the lift state. |
| `func_151155C0` | `placed_object_step_vertical_platform` | Update slot 28. Computes the step from a stored height, a signed target height and a divisor. Records the resulting Y movement as velocity. |
| `func_1511575C` | `placed_object_move_with_progress_byte` | Update slot 29. Uses three packed offsets and a 0 to 255 progress value to move along the path. Stores the sound handle and XYZ velocity. |
| `func_151193F4` | `placed_object_update_vertical_door` | Update slot 38. Stores the original Y and advances toward the height selected by state and the packed scale. |
| `func_1511DBC4` | `placed_object_swing_to_right_angle` | Update slot 39. Starts at zero or 90 degrees and advances the Z angle toward 90 with a stored speed. |
| `func_15116984` | `placed_object_move_on_activation` | Update slot 43. Runs the target movement only while state bit 2 is set. |
| `func_15116930` | `placed_object_contact_activate_motion` | Contact slot 43. Requires flag 4 and an eligible actor extension before setting bit 2 on an idle object. |
| `func_150CF0A0` | `placed_object_activate_pair_fd_fe` | Update slot 49. The contact branch finds IDs `0xFE` and `0xFD` and sets both to state 2. The other branch updates the Z rotation. |
| `func_1511898C` | `placed_object_update_y_door_mode_3` | Update slot 54. Calls the Y door helper with initial group mode 3. |
| `func_1511F4D0` | `placed_object_update_four_panel_door` | Update slot 64. Separates the first two records along Y and the next two along X, using two packed progress counters. |
| `func_1511EC50` | `placed_object_raise_and_hide` | Update slot 67. Steps up to 500 above the initial Y and sets disabled at the upper limit. The reverse branch returns to the starting height. |
| `func_1511ED84` | `placed_object_slide_paired_z` | Update slot 68. Moves along Z. The low bit of the object ID selects the direction of the 350-unit displacement. |
| `func_1511E780` | `placed_object_update_motion_with_sound` | Update slot 69. Uses the high half of settings to select motion and the low half to select a row of opening and closing sounds. |
| `func_151179BC` | `placed_object_move_between_points` | Update slot 70. Saves XYZ and uses an approximate three-dimensional distance to advance toward the selected endpoint. |
| `func_151177C0` | `placed_object_update_drop_and_return` | Update slot 72. Saves the initial height, lowers the object to a target, can call a Tunnels-specific callback and raises it back to the saved height. |
| `func_151169B4` | `placed_object_move_to_target` | Update slot 74. Advances XYZ toward the three saved targets. Sound column 4 selects the alternate half-step helper. |
| `func_15117F3C` | `placed_object_update_proximity_hinge` | Update slot 78. Computes a rotated test point, checks squared distance to actors and integrates the opening angle, acceleration and speed. |
| `func_1511896C` | `placed_object_update_y_door_mode_0` | Update slot 80. Calls the Y door helper with initial group mode 0. |
| `func_15118F24` | `placed_object_update_z_door` | Update slot 81. Synchronizes the group with mode 1, then uses the low settings halfword as the open angle about Z. |
| `func_151189AC` | `placed_object_update_y_door` | Initializes group state, takes the signed ten-bit opening angle and selects a sound row from bits 10 to 15. |
| `func_1511F980` | `placed_object_reset_door_groups` | Clears the count immediately after level placement loading. |
| `func_1511F990` | `placed_object_sync_door_group` | Registers up to four objects, initializes the first state and propagates motion states 1 and 2 to eligible peers of the same group. |
| `func_15116BAC` | `placed_object_move_to_target_half_step` | Uses the packed rate times the tick count shifted right by one, clamps each axis and tracks the largest distance left. |
| `func_15117DA4` | `placed_object_transform_hinge_point` | Rotates the test offset by the object angles for the proximity check, with an override in the boss level. |
| `D_800DBFC0` | `gPlacedObjectDoorCount` | Number of entries registered for door synchronization, capped at four. |
| `D_800DBFC8` | `gPlacedObjectDoorGroups` | Four pairs of object pointer and initial group used to propagate the moving states. |
| `D_80089260` | `gPlacedObjectMotionSounds` | Six halfwords per row. Doors use the first four for opening, closing, opened and closed. |
| `D_80089262` | `gPlacedObjectMotionSoundsFromClosing` | Alias two bytes into the sound table. Column zero here addresses the closing cue. |

## Rotation, contact and following

The [three single-axis steps](../../../src/game/placed_objects/placed_object_spin_and_drop.c)
use the same signed rate. Slots 30 and 31 reuse the Z step with
opposite rates. The contact helper for slot 5 projects displacement
using the object's yaw. Its first accumulator feeds the X angle.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1511515C` | `placed_object_spin_y` | Update slot 4. Multiplies the signed high half of settings by ticks and divides by 256 to obtain the Y spin. Corrects the angle by one turn when it crosses 0 or 360 degrees. |
| `func_151151FC` | `placed_object_spin_x` | Update slot 57. The same packed increment applied to X. |
| `func_151150BC` | `placed_object_spin_z` | Update slot 73. The same packed increment applied to Z. |
| `func_15115F68` | `placed_object_tilt_x_from_contact` | Update slot 5. Applies the accumulated contact term and an increment to the X angle, clamps it to the configured limits and clears the term. |
| `func_15115EDC` | `placed_object_contact_tilt` | Contact slot 5. Adds the local contact offset and adjusts the contribution for animation `0x4B`. |
| `func_1511C548` | `placed_object_rock_xz` | Update slot 14. Drives X and Z angles from independent sine phases, with a scale of 16 degrees. |
| `func_15117770` | `placed_object_rebound_x` | Update slot 23. Passes angle X through the target crossing and rebound helper. |
| `func_150C7870` | `placed_object_update_cog_drive` | Update slot 27. Tests the turn-the-cogs task bit and the first object's state before driving the spinner. |
| `func_150C78E0` | `placed_object_counterrotate_cog` | Update slot 30. Negates the packed rate of placed object 3 and applies it to the Z rotation when unlocked. |
| `func_150C7930` | `placed_object_rotate_cog` | Update slot 31. Copies the packed rate of placed object 3 directly and applies it to the Z rotation. |
| `func_150C4D20` | `placed_object_update_x_spin_wave` | Update slot 36. Uses a byte sine and a timer to update X spin and then wraps the angle. |
| `func_1511DF6C` | `placed_object_update_sway` | Update slot 40. Keeps phases and a saved scale in allocated state. A level-specific branch also changes yaw. |
| `func_151174F0` | `placed_object_spring_x` | Update slot 42. Replaces the X angle with the result of the damped angular step. |
| `func_150EB614` | `placed_object_update_proximity_tilt` | Update slot 44. Uses the distance to actor 0 to control an angular target and integrates an X tilt. |
| `func_150DFCA8` | `placed_object_update_harbour_yaw` | Update slot 45. Changes Y by the current tick-scaled spin and adjusts that spin toward the selected rate. |
| `func_1510AA44` | `placed_object_update_frontend_clock` | Update slot 46. Seeds time from the story score, advances it in ticks and updates the clock angles and sound. |
| `func_1510ADD8` | `placed_object_update_frontend_pendulum` | Update slot 47. Uses cosine to set the X angle, records spin and plays the alternating sounds `0x4CA` and `0x4CB`. |
| `func_150DE6D8` | `placed_object_update_canyon_bob` | Update slot 48. Uses three sine phases for Y around 1130 and for rotations about X and Z. |
| `func_150BE210` | `placed_object_update_paddock_spinner` | Update slot 50. Drives a Y spinner and accumulates rotation while flag 4 is set before testing for a full turn. |
| `func_1511AF30` | `placed_object_update_jitter_tilt` | Update slot 52. Approaches a scaled target and adds a random component to the X angle. |
| `func_150BE2E8` | `placed_object_interpolate_packed_path` | Update slot 56. Reads two XYZ endpoints from six halfwords, interpolates with a damped parameter and stores the new fixed-point values. |
| `func_151163C0` | `placed_object_bob_and_sway` | Update slot 59. Unpacks two rates and two scales. Calculates height offset and X rotation from separate phases. |
| `func_150EA944` | `placed_object_spin_in_state_3` | Update slot 60. Applies angular rates and wraps angles when the low state bits select 3. |
| `func_1511F31C` | `placed_object_follow_transformed_point` | Update slot 61. Looks up an object by ID and transforms (−3, 223, 549) through its matrix to obtain the follower's position. |
| `func_1511EF40` | `placed_object_follow_camera_arc` | Update slot 66. Takes an initial position from a player, moves on a semicircle and directs the selected camera at the moving object. |
| `func_15116D7C` | `placed_object_approach_spin_rates` | Update slot 75. Moves the three angular rates toward targets with a step of settings divided by 256. Applies them in degrees per tick. |
| `func_151174A0` | `placed_object_spring_z` | Update slot 77. Replaces the Z angle with the result of the damped angular step. |
| `func_151174C8` | `placed_object_spring_y` | Update slot 79. Replaces the Y angle with the result of the damped angular step. |
| `func_1511F92C` | `placed_object_copy_position_by_id` | Update slot 83. Finds the object selected by the last settings byte and copies its X, Y and Z. |
| `func_150C7D7C` | `placed_object_follow_actor_12` | Update slot 86. Looks up actor ID 12 and updates the object's position relative to the actor. |
| `func_15115E0C` | `placed_object_add_contact_offset` | Projects an actor's displacement in the horizontal plane using the object's Y rotation. Accumulates the result when flag 4 is set. |
| `func_1511650C` | `placed_object_update_spinner` | Uses the first actor's movement to update the packed Y spin, with optional control of sound pitch and volume. |
| `func_15116888` | `placed_object_actor_spin_push` | Projects the actor's horizontal velocity using the relative bearing and movement angle. |
| `func_151172D8` | `placed_object_step_spring_angle` | Applies angular acceleration proportional to the remaining angle and damps the velocity. |
| `func_15117518` | `placed_object_step_rebound_angle` | When the signed angular difference changes sign, snaps to target and reverses velocity scaled by rebound. |
| `func_15117798` | `placed_object_rebound_z` | Passes the Z angle through the target crossing and rebound helper. |
| `func_1511BE5C` | `placed_object_face_camera_y` | Computes yaw in degrees from the X and Z differences between the camera and the object. |

## Visibility and vertical offsets

Slot 16 [grants health](../../../src/game/placed_objects/placed_object_health_pickup.c) only
when a live player passes the horizontal distance and vertical overlap
checks. The spin and the fade are visible parts of that interaction.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1511BA24` | `placed_object_alpha_from_pulse` | Update slot 10. Reads the pulse track selected by settings, scales to 255 and replaces a zero result with one. |
| `func_15119FC0` | `placed_object_update_health_pickup` | Update slot 16. Checks range and height, then calls `player_add_health` with 1. On success it starts a respawn timer or disables the object. |
| `func_1511C638` | `placed_object_update_group_visibility` | Update slot 17. The state transitions set the object's alpha and enable or disable linked objects. |
| `func_151162D4` | `placed_object_bob_y` | Update slot 33. Computes Y offset from the packed rate, signed amplitude and cosine. Records the change from the previous offset. |
| `func_1511617C` | `placed_object_follow_surface_height` | Update slot 51. Samples a collision height and smooths a vertical offset before writing Y and its velocity. |
| `func_1511F3E8` | `placed_object_delayed_fade_out` | Update slot 63. Converts both settings halfwords to ticks, counts through the delay and scales alpha by the remaining fade time before disabling. |
| `func_1511F788` | `placed_object_bob_and_sink` | Update slot 65. Applies a cosine offset of amplitude 25. A triggered timer leads to descent and eventual disabling. |
| `func_1511F768` | `placed_object_contact_start_sink` | Contact slot 65. Changes the idle sink state from zero to one. Repeated contacts preserve an active timer. |
| `func_150F33B0` | `placed_object_set_flag_by_camera_z` | Update slot 84. Writes zero below camera Z −2000 and one otherwise. |
| `func_150E05F8` | `placed_object_fade_by_camera_distance` | Update slot 85. Uses the three-dimensional distance to the camera and the thresholds 2570 and 3850 to select alpha. |

## Texture bindings and vertex motion

The [sequence selector](../../../src/game/placed_objects/placed_object_texture_animation.c)
chooses the first matching [descriptor](../../../src/game/data/game_data_80089320.c).
A level-specific model takes bit 15 unless its kind is 255, which
matches any model. The last descriptor for the first Dog Fish nursery
is such a wildcard. The model 9 descriptor for that level precedes it.
Two packed words hold command indices and animation state separately.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150BF760` | `placed_object_update_cavern_rotation_and_scroll` | Update slot 8. Checks the cutscene, calls the rotation helper and installs a texture scroll record for the placed object. |
| `func_150BF21C` | `placed_object_update_cavern_mesh_motion` | Update slot 9. Uses cutscene state and an oscillating XYZ displacement to rewrite vertex coordinates. |
| `func_1511BDF4` | `placed_object_scroll_relative_to_actor` | Update slot 11. Resolves an actor pointer or ID and passes its X and Z to the texture offset helper. |
| `func_1511B7D4` | `placed_object_rotate_mesh_from_neighbors` | Update slot 13. Tracks the angles of adjacent records and rotates selected vertices in the active frame buffer. |
| `func_1511CB44` | `placed_object_update_flame_mesh` | Update slot 19. Stores per-vertex weights and texture coordinates, sets vertex color and rotates the coordinates with a changing angle. |
| `func_1511D394` | `placed_object_update_linked_scroll` | Update slot 20. Uses a linked object ID and a scroll preset to adjust the texture coordinates and alpha. |
| `func_1511D7BC` | `placed_object_animate_wavy_texture` | Update slot 21. Applies two wave offsets to saved texture coordinates and advances the texture sequence. |
| `func_150DE458` | `placed_object_bind_rotating_texture_pairs` | Update slot 24. Applies three rotations, loads two flat assets and binds them to segment pairs 4/5 and 6/7. |
| `func_1511A6FC` | `placed_object_animate_scrolling_texture` | Update slot 25. Installs scrolling when settings are nonzero, then advances the texture sequence. |
| `func_150C7C90` | `placed_object_update_linked_angle_bits` | Update slot 26. Looks up an object by the low byte of the flags and writes a derived angle to the low twelve bits of the entry marked `0xF2`. |
| `func_150C7968` | `placed_object_scroll_with_cog_speed` | Update slot 32. Installs the scroll record and sets its control byte from placed object 3's rate shifted by four when unlocked. |
| `func_1511A838` | `placed_object_animate_deformed_texture` | Update slot 34. Allocates per-vertex values and rates, deforms the vertex coordinates and advances the texture sequence. |
| `func_150C4E9C` | `placed_object_scroll_bound_texture` | Update slot 37. Uses the first vertex's texture phase, adjusts T in the active buffer and registers segments 4 and 5 for a loaded asset. |
| `func_1511A738` | `placed_object_animate_bobbing_texture` | Update slot 41. Clears the bob phase and offset when a cutscene track is active, then runs the bob and texture sequence helpers. |
| `func_15116110` | `placed_object_start_texture_scroll` | Update slot 53. Unpacks the settings into scroll parameters and registers them once, saving the returned record. |
| `func_1511D9E4` | `placed_object_rotate_texture` | Update slot 62. Saves each source coordinate minus `0x2000` and rotates the coordinates for the active buffer. |
| `func_15116EA4` | `placed_object_interpolate_morph_frames` | Update slot 76. Reads a selected ROM bank, derives the per-frame stride and interpolates triples of signed vertex coordinates. |
| `func_15119938` | `placed_object_animate_vertex_transform` | Update slot 82. Advances a random phase and writes scaled and translated XYZ values to the output vertices. |
| `func_1511A410` | `placed_object_find_texture_commands` | Scans eight-byte commands for the first two opcodes `0xFD` before `0xDF`. Returns the first index and writes the second via a pointer. |
| `func_1511A494` | `placed_object_animate_texture` | Looks up a sequence by level and model, advances or reverses the frame, loads the texture and registers segments 4 and 5. |
| `func_1511BB04` | `placed_object_offset_texture_coords` | Caches source S and T and writes scaled coordinates with offsets based on two supplied positions. |
| `func_15116058` | `texture_scroll_update_vertices` | Applies the two signed increments in the packed word to the texture coordinates in alternating buffers. |
| `func_15094AB8` | `texture_rotate_coordinates` | Rotates texture coordinates by an angle in degrees around the supplied half-width and half-height in five-bit fractional units. |
| `D_80089320` | `gPlacedObjectMorphAnimations` | Two records supply a bank and frame count to the vertex morph updater. |
| `D_80089324` | `gPlacedObjectTextureSequences` | Twenty-four descriptors select a list, model, level, frame period and direction mode. |
| `D_80089444` | `gPlacedObjectScrollPresets` | Two scroll records selected by a byte in the linked mesh's flags. The code does not bound the index. |
| `D_8009177C` | `gPlacedObjectBounceTextures` | A 15-frame texture list used by the reversing sequences. |
| `D_800917D8` | `gPlacedObjectLoopTextures` | Three texture IDs selected at six updates per frame for two level-specific model 9 rows. |
| `D_80090204` | `gPlacedObjectTexturePairs` | Two pairs of flat assets read by the Canyon binding updater. |
| `D_800A2F70` | `gPlacedObjectRotationPairs` | The mesh rotation callback uses these bytes in pairs to select the vertex and its neighboring pivot. |

## Wave surfaces

The [bank initializer](../../../src/game/effects/scenery/wave_surface_banks.c) maps a
bank to a preset. The [simulation and mesh updater](../../../src/game/effects/scenery/wave_surface_motion.c)
both use the bank to find the samples. The preset selects a placement,
which can differ from the bank number. The mesh clamps the second
sample index at 39 so interpolation at the far end stays inside the bank.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15182C5C` | `wave_surface_update_vertices` | Update slot 58. Interpolates the two adjacent samples, converts height by shifting four bits, rotates and offsets the current vertex buffer. |
| `func_15008E00` | `wave_surface_reset` | Clears the active bank count. |
| `func_15008E10` | `wave_surface_add_bank` | Records the preset, allocates and initializes 40 samples, sets the last height and clears the preset timer. |
| `func_151827D0` | `wave_surface_update` | Collects contributions from four actor slots. Advances samples 1 through 38 in three passes with force and damping. |
| `func_15182F58` | `wave_surface_sample_position` | Multiplies the local Z coordinate by 40 and the preset scale, then clamps the result to the interval 0 through 39. |
| `func_15182FDC` | `wave_surface_actor_push` | Tests height and local bounds. Returns the preset push at the selected sample and four sevenths at adjacent samples. |
| `D_800DDE50` | `gWaveSurfaceBankCount` | Counts the initialized wave banks. The simulation iterates up to this byte. |
| `D_800DDE54` | `gWaveSurfacePresetIndices` | Maps each bank to the preset index supplied during initialization. |
| `D_800DDE60` | `gWaveSurfaceSamples` | One pointer per bank to the 40 records shared by the simulation and vertex updater. |
| `D_8008D050` | `gWaveSurfacePresets` | Four records specify placement, limits, orientation, force, damping, sampling scale and edge conditions. |

## Scene groups and pickup effects

The [group loader](../../../src/game/players/player_and_scene_setup.c) reads child 4
after the placements. It adds the number of bank 0B placements to the
child 2 references. This lets the [group operations](../../../src/game/levels/path_racing_and_bots.c)
and [update loop](../../../src/game/placed_objects/placed_object_update_and_draw.c) use the combined
object array. Only the high four bits identify the member kind. The
[scene layout](../../../scripts/scene_layout_codec.py) gives the
limits of the eight-slot interpretation. The two other header fields
at offsets 0 and 4 keep their existing names. Clearing them gives no
evidence of their meaning.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15017578` | `scene_groups_load` | Loads bank 0C child 4 for the level, divides its byte count by 24 and adjusts placed object indices. |
| `func_150174C0` | `scene_groups_rebase_objects` | Adds the base placement count to members whose high four bits equal 2. |
| `func_1508ECC0` | `scene_group_find_other_member` | Looks up the first group containing the supplied kind and index. Returns a different member's low twelve bits for the requested kind or −1. |
| `func_1508EDBC` | `scene_group_clear_header` | For an in-range group clears the two halfwords and the word preceding the member array. Leaves the entries intact. |
| `func_1508EE0C` | `scene_group_remove_by_member` | Finds the first group containing the packed key. Removes placed objects for kind 2 and target points for kind 3, then clears the group header. |
| `func_15114B94` | `placed_object_remove` | Destroys a live shadow, sets the removed and disabled flags and trims removed objects from the end of the list. |
| `func_151D69B4` | `placed_object_emit_health_pickup_effects` | Called after a successful health grant. Emits a trail and drops at the pickup position using the player's ground hit. |
| `D_80087380` | `gSceneGroupCount` | The number of 24-byte records. Both the member search and the placed object update loop test this count. |
| `D_800D23C0` | `gSceneGroups` | The pointer returned by the child 4 load. All three readers agree on the count at offset 2 and the member array at offset 8. |
