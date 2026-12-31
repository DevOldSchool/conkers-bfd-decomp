# Event scripts, zones and tasks

[Names and their evidence](README.md) · [Handler table boundaries](../boundaries/game/families/game_raw_descriptor_callback_families.md)

These US names await review. The [interpreter](../../../src/game/events/event_script_interpreter.s)
uses bits 12–15 of the descriptor to select a class. For nonzero classes
the [handler tables](../../../src/game/data/game_data_80088420.c) use the
class minus one as the index. Native functions 3 and 4 receive a descriptor
payload and arguments. Functions 5 and 6 also receive an operation number.
The table below groups corresponding slots across all four arrays.

| Class | Native 3 | Native 4 | Query | Command |
| --- | --- | --- | --- | --- |
| 1 | — | — | `event_query_cutscene` | `event_command_cutscene` |
| 2 | `event_spawn_actor` | `event_remove_actor` | `event_query_actor` | `event_command_actor` |
| 3 | — | — | `event_query_placed_object` | `event_command_placed_object` |
| 4 | — | — | `event_query_zone` | `event_command_zone` |
| 5 | — | — | `event_query_task` | `task_command` |
| 6 | — | — | `event_query_voice` | `event_command_voice` |
| 7 | `event_play_sound` | `event_stop_sound` | `event_query_sound` | `event_command_sound` |
| 8 | `event_create_swarm` | `event_destroy_swarm` | `event_query_swarm` | `event_command_swarm` |
| 9 | — | — | `event_query_camera` | `event_command_camera` |
| 10 | — | — | `event_query_music` | `event_command_music` |
| 11 | `event_create_counter` | — | `event_query_counter` | `event_command_counter` |
| 12 | — | — | `event_query_class_12_stub` | `event_command_class_12_syscall` |
| 13 | — | — | — | — |
| 14 | `event_create_effect` | `event_dispatch_effect_native_4` | `event_query_effect` | `event_command_effect` |
| 15 | `event_init_spring` | `event_native_4_class_15_noop` | `event_query_match_and_spring` | `event_command_match_and_spring` |

A dash means a null slot. Class 12 has no identified subject. The class 15
native 4 stub has no established purpose. The [event interpreter notes](event_vm_dispatch_names.md)
identify them by table, class and observed behavior.
The [C entry points](../../../src/game/events/task_scripts.c) supply the descriptor,
operation and extra arguments in consecutive words.

## Zone tests and warps

The [actor check](../../../src/game/zones/zone_triggers.c) treats zero as a hit,
including a plane crossing. The script query and the stationary point
wrapper convert hits to one. The [bounds builder](../../../src/game/events/task_and_zone_setup.c)
splits the always-tested mask from volumes that can share an overlap mask.
A cached bound narrows the search. The hit mask records its result.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15017FA4` | `zone_compute_bounds` | Writes the volume minima and maxima on all three axes using shape, size and rotation. |
| `func_150A0D14` | `zone_cache_rotation` | Converts pitch and yaw to radians and stores each sine and cosine. |
| `func_150A104C` | `zone_apply_camera_flags` | Tests the camera's current and previous positions against the filtered zone list, setting the water override and mode bit. |
| `func_150A23E4` | `zone_activate_sound` | Starts a dynamic sound if idle and marks it active even when already playing. |
| `func_150A25D4` | `zone_apply_actor_effect` | The effect case in zone_check_actor dispatches here by subtype, including tracers and tripwire beams. |
| `func_150A278C` | `zone_check_actor_warps` | Tests unparented actors against warp zones and passes the subtype and value to the warp request. |
| `func_150A2864` | `zone_set_disabled` | Writes disabled and on 1 clears the indexed bit in each of the 16 tracked masks. |
| `func_150A2940` | `zone_update_value_and_subtype` | Command 2 accepts -1 to leave either field alone and always clears the settings word for a valid index. |
| `func_150A2AEC` | `zone_find_first_actor_hit` | Returns the first matching zone index in the supplied list, or unsigned -1. Players use cached bits. |
| `func_150A2CA4` | `zone_find_first_player` | Returns the first player slot whose cached bit is set for the zone, or -1. |
| `func_150A2D84` | `zone_test_camera_by_index` | Passes camera coordinates and previous coordinates through the actor test with the radius disabled. |
| `func_150A2E4C` | `zone_test_plane_side` | Compares the rotated component to zero. The US calculation overwrites the Z argument using relative Y, so this is not a general signed distance. |
| `func_150A2EE4` | `zone_test_actor_plane_side` | Passes the actor position to the side test only for shape 3. |
| `func_150A2FA4` | `zone_test_camera_plane_side` | Same shape check using the camera position. |
| `func_150A3058` | `zone_point_in_neutral_subtype` | Tests a stationary point against enabled neutral zones of the requested subtype. |
| `func_150A3194` | `zone_find_at_point` | Returns the first enabled zone matching kind, subtype and position, or null. |
| `func_150A32B4` | `zone_contains_point` | Supplies the same position for both samples and converts a successful zero to one. |
| `func_150A3330` | `zone_get_parameters` | Returns the subtype and the three payload words used by event queries. |
| `func_150A3398` | `zone_set_parameters` | Bits 0 through 3 select the same four fields for writing. |
| `func_150A3444` | `zone_set_position` | Writes X, Y and Z without rebuilding the bounds. |
| `D_800D3090` | `gZoneEffectTimer` | Effect subtype 6 primes this byte on entry and adds frame ticks between applications. |
| `D_800D30A0` | `gZoneAlwaysTestMask` | Plane and flag 8 entries without flag 4 are ORed into the candidate set after the bounds search. |
| `D_800D30B8` | `gZoneBoundedMask` | The other eligible entries feed both the pairwise overlap calculation and the fallback search. |
| `D_800D30D0` | `gZoneCachedBoundsPlusOne` | A slot caches the index of an enclosing box plus one. Zero means no cached box. |
| `D_800D30F0` | `gZoneActorHitMasks` | Three 64-bit words per actor slot, rebuilt on each check and consulted by the player queries. |
| `D_800D3270` | `gZoneCameraFlagZones` | Pointers to character flag zones of subtypes 0, 2 and 6 selected by zones_load. |
| `D_800D3274` | `gZoneCameraFlagCount` | Counts those entries before allocation and bounds the camera loop. |
| `func_15172CA8` | `player_clear_pending_warp` | Clears a pending destination to -1 and starts the fade sequence for the slot. |
| `func_15172D80` | `player_update_warp` | Checks death and fade completion, then requests a level change or respawns at the stored entrance. |
| `func_15172E7C` | `player_request_warp` | Records the level and entrance and starts a fade for an eligible actor with a camera. The same-level path without a camera respawns immediately. |
| `D_800DD2B0` | `gPlayerWarpLevels` | One destination level per slot, reset to -1 and paired with gLevelEntrances. |

## Event dispatch

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15097910` | `event_spawn_actor` | Resolves a spawn record by actor ID, spawns if absent and tags a nonzero result with class 2. |
| `func_150979CC` | `event_remove_actor` | Marks a valid spawn inactive and calls actor_remove or actor_die on the resolved actor. |
| `func_15097A8C` | `event_command_actor` | Class 2 commands look up an actor by spawn index and set position, script key, zone set and scale among other properties. |
| `func_15099C14` | `event_query_actor` | Class 2 queries resolve actors and read stats, positions and zone hits. |
| `func_1509E900` | `event_command_placed_object` | Class 3 looks up placed objects by ID and changes properties including position. |
| `func_1509ED74` | `event_query_placed_object` | Class 3 queries include the actor mask and first matching actor. |
| `func_150A03B0` | `event_command_zone` | Class 4 commands enable, disable, move and edit zones or send a tripwire command. |
| `func_150A04D8` | `event_query_zone` | Class 4 queries test actors and cameras, read fields and return packed X and Z. |
| `func_1509FE0C` | `event_query_task` | Class 5 pairs with task_command and tests task completion, running scripts and level state. |
| `func_1509E640` | `event_command_voice` | Class 6 command 0 calls voice_play with the descriptor ID and an optional volume. |
| `func_1509E6F0` | `event_query_voice` | Class 6 query 3 tests the voice status result against one. |
| `func_1509EFF0` | `event_play_sound` | Class 7 selects playback by source and encodes a nonzero sound handle in the upper half of the result. |
| `func_1509F248` | `event_stop_sound` | Passes the upper half of the first argument word to sound_stop for a nonzero descriptor payload. |
| `func_1509F284` | `event_command_sound` | Class 7 commands stop actor sounds or update a sound at an actor position. |
| `func_1509F33C` | `event_query_sound` | Class 7 query slot. The US stub always returns zero. |
| `func_1509DD50` | `event_create_swarm` | Class 8 passes the count and position fields to the emitter constructor. |
| `func_1509DDC4` | `event_destroy_swarm` | Class 8 passes the ID to the lookup and destruction helper. |
| `func_1509DDFC` | `event_command_swarm` | Class 8 switches between following an actor and moving to coordinates. |
| `func_1509DEC4` | `event_query_swarm` | Class 8 query 0 returns the distance from the swarm to the specified actor. |
| `func_1509E730` | `event_command_music` | Class 10 changes tunes, volume and channel volume, jumps to markers and pauses playback. |
| `func_1509E8A0` | `event_query_music` | Class 10 reads the successor and synchronization state of a tune. |
| `func_1509D180` | `event_create_effect` | Class 14 branches to effect constructors, including the drifting model emitter. |
| `func_1509D780` | `event_dispatch_effect_native_4` | Class 14 of native function 4 branches by effect type and sends several distinct light events. Case 41 triggers camera shake, smoke and sparks in tank_factory_shot_tests.c. |
| `func_1509D8FC` | `event_command_effect` | Class 14 commands include stopping a flame jet, sending beam events and disabling point lights. |
| `func_1509DBBC` | `event_query_effect` | Class 14 scans effect lists and tests animated model effect types. |
| `func_1509DFC4` | `event_command_match_and_spring` | Class 15 covers the match timer, bot tables, match items, HUD operations and both linear and angular springs. |
| `func_1509E3DC` | `event_query_match_and_spring` | Class 15 queries bot skill, action range, race data and spring values. |
| `func_15084000` | `actor_slot_from_spawn_index` | Converts the pointer returned by actor_find_by_spawn_index to a slot by subtracting gActors and dividing by the 0x32C stride. Returns -1 on failure. |
| `func_15177F90` | `swarm_create` | Allocates the type 0x3A emitter and up to count type 0x3B members, with the emitter as their target. |
| `func_15178268` | `swarm_update_member` | Uses the target supplied by the emitter to steer one member and selects a sprite by its motion relative to the camera. |
| `func_15178750` | `swarm_draw_member` | Effect 59 draws a member through moving_effect_draw when the emitter mask includes the view. |
| `D_800DCF38` | `gSwarmEmitterHead` | The ID search starts here and follows next links. The address is gEffectLists[0][58], the same effect type that swarm_create allocates for the emitter. |
| `func_15178C9C` | `swarm_distance_to_actor` | Finds the emitter by ID and takes the square root of the sum of squared integer position differences. A missing emitter returns one. |
| `func_15178E14` | `swarm_destroy_by_id` | Calls swarm_destroy on the result of swarm_find_by_id. |

## Script sounds

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1509F354` | `event_sound_play_masked_variant` | Picks an allowed variant for an idle actor and clears its bit after successful playback. An empty mask restarts the set. |
| `func_1509F47C` | `event_sound_play_object_variant` | Resolves a placed object ID and plays a variant from the inclusive range there. |
| `func_1509F4E8` | `event_sound_play_zone_variant` | Uses the zone center as the source and its half width as the outer distance. |
| `func_1509F5A8` | `event_sound_play_centered_variant` | Picks a sound in the given range and passes pan 0x40. |
| `func_1509F5F4` | `event_sound_play_on_actor` | Resolves the actor by spawn index and optionally skips playback while its channel is busy. |
| `func_1509F660` | `event_sound_stop_on_actor` | Chooses between the actor stop and channel 2 stop after looking up the spawn. |
| `func_1509F6B0` | `event_sound_play_panned` | Forwards sound ID, volume, pan and pitch. The optional argument at word 3 reaches the cents input of sound_start in init_EB00.c. |
| `func_1509F6E8` | `event_sound_play_at_actor_position` | Copies integer XYZ from the actor into a positional sound_play call. |
| `func_1509F77C` | `event_sound_update_at_actor` | Copies the actor position and distances to the GAME alias of sound_update_position at 0x1000F91C. |

## Script counters

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150A00F0` | `event_counters_reset` | Clears active, value and tick accumulator for ten records during task initialization. |
| `func_150A019C` | `event_counters_update` | Accumulates frame ticks for active, enabled slots and advances the value at the selected interval. |
| `func_150A0264` | `event_create_counter` | Class 11 takes a free slot, sets the kind and initial value and leaves counting disabled. |
| `func_150A02D0` | `event_command_counter` | Class 11 commands 0, 1 and 2 enable, disable or set the count. |
| `func_150A0374` | `event_query_counter` | Class 11 query 3 returns the count. |
| `D_80088510` | `gEventCounterTickIntervals` | Indexed by kind and subtracted from the tick accumulator when an increment is due. |
| `D_8008851C` | `gEventCounterModuli` | A nonzero entry wraps the value by remainder after an increment. |

## Task scripts and dependencies

The [dependency walker](../../../src/game/events/chapter_tasks.c) handles prerequisites
recursively. Related tasks use a separate repeated sweep. The small
wrapper at `0x1509CC94` retains its address name because the C declaration
does not establish how the caller's task ID reaches the recursive walk.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1509B570` | `task_get_script_bss` | Adds the stored BSS offset to the script found by task ID, or returns null. |
| `func_1509B764` | `event_script_unlink` | Repairs the head, tail and adjacent links and decrements the script count. |
| `func_1509B950` | `event_script_allocate_with_bss` | Allocates an enlarged copy of a loaded script, clears the BSS range and frees the original. |
| `func_1509CA78` | `task_get_packed_id` | Returns packed_id from the selected task table entry. |
| `func_1509CA98` | `task_find_by_list_number` | Matches named entries by the low 29 bits of packed_id plus one. Returns 204 if absent. |
| `func_1509CB68` | `task_count_named` | Counts non-null names among the 204 entries. |
| `func_1509CCB4` | `task_complete_dependencies` | Passes the task dependency list and itself as the recursive callback to the list walker. |
| `func_1509CCF4` | `task_complete_related` | Marks related dependencies done and counts entries newly moved to state 3, recursively completing their prerequisites. |
| `func_1509CDDC` | `task_propagate_related_completion` | Repeats the sweep across completed tasks until no related entry changes state. |
| `func_1509CE64` | `task_complete_list` | Calls the callback for each ID up to 0xFFFF, then sets state 3 and the matching done bit. |
| `D_800D2FB0` | `gChapterTaskResources` | Set by chapter_load_tasks, indexed by chapter_get_task and released by chapter_free_tasks. |

## Task list

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1503F9F0` | `task_list_read_stick` | Samples every fifth call, applies a dead zone of 20 and clamps both outputs to signed unit steps. |
| `func_1503FB08` | `task_list_reset_motion` | Resets scrolling, the task reset delay and the blinking prompt. The selected row is preserved. |
| `func_1503FB40` | `task_list_update_and_draw` | Processes selection and reset input and draws up to 19 task rows. Returns a task index, -1 on cancel or -2 to continue. |
| `D_80084484` | `sTaskListStickCountdown` | Local static set to five and decremented on each call, allowing the stick to be sampled when it reaches zero. |
| `D_80084488` | `gTaskListScrollDirection` | Signed step controlling the scroll offset and selection advance. |
| `D_8008448C` | `gTaskListResetTicks` | Set to 60 on reset, suppresses buttons and replaces row labels while positive. |
| `D_80084490` | `gTaskListBlinkTicks` | Counts down from 30 before toggling the prompt. |
| `D_80084494` | `gTaskListShowResetPrompt` | Selects the prompt in place of the completed task name on the selected row. |
| `D_80084498` | `gTaskListSelectedRow` | Zero-based list position, converted to a task ID by looking up the row plus one. |
| `D_8008449C` | `gTaskListErrorText` | Fallback string when the name is null. |
| `D_80098930` | `gTaskListResettingText` | Reset message drawn while the countdown is active. |
| `D_80098944` | `gTaskListDot` | Dot measured and drawn when bit 31 of the packed ID is set. |
| `D_80098948` | `gTaskListResetPrompt` | Alternates with the selected completed task name. |
| `D_800C6850` | `gTaskListScrollOffsetY` | Added to the text Y coordinate and reset after eleven pixels of travel. |

## Script springs

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1509DF20` | `event_init_spring` | Class 15 native function 3 scales a fixed-point input by 1/65536 and initializes both spring arrays at the requested index. |
| `D_800D2FD8` | `gEventSpringValues` | Passed as the in-out value of both spring functions and converted back to fixed point by the query. |
| `D_800D2FC0` | `gEventSpringVelocities` | Passed as the third parameter of math_spring_to_target, integrated over the time step and zeroed when the target is reached. |
