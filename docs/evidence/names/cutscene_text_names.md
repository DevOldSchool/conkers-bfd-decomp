# Cutscene playback and text boxes

[Names and their evidence](README.md) · [Event scripts](event_zone_task_names.md) · [Existing system names](system_names.md)

These US names await review. The references below are to the current C
sources. Track indices, actor IDs, actor array indices and placed object
IDs have distinct uses.

## Reading the playback loop

1. [cutscene_start](../../../src/game/cutscenes/cutscene_tracks.c) reads the path points,
   keys, event records and strings. It builds per-track distance tables
   and prepares the actors and placed objects.
2. [cutscene_run_events](../../../src/game/cutscenes/cutscene_events.c) queues records in
   the interval after the previous time through the current time. Its
   first pass selects kind `0x11`. The path update uses those selections.
   The second pass handles the other kinds.
3. Each [queue entry](../../../src/game/cutscenes/cutscene_events.c) holds the address of
   a record, its time, the track and the record index. Insertion puts a
   new record before an existing record at the same time. A full queue is
   dispatched and cleared, and that call returns without adding the new
   record.
4. [cutscene_end](../../../src/game/cutscenes/cutscene_tracks.c) restores expressions and
   closes text boxes. It can continue into another scene, including one
   in a different level. State 2 keeps the original scene identity.

| Event handler order | Normal playback | Skip state 2 |
| --- | --- | --- |
| Control | First | First |
| Playback | Second | Omitted |
| Skip-aware | Last, skip argument 0 | Last, skip argument 1 |

Dispatch stops at the first handler that accepts a record. The names
reflect this ordering. The control and playback handlers each cover
several event kinds.

## Cutscene setup and playback

The [script interface](../../../src/game/events/event_cutscene.c) queues the next
scene and reads the initial index and skip result. A separate
[setup table](../../../src/game/cutscenes/cutscene_spawn_binding.c) has one entry. The existing
[placement evidence](../data-layout/game_unread_data.md) describes the
limits of its source-unit attribution.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1501CDC0` | `cutscene_clear_event_selections` | Fills sixteen indices per track with 0xFF. The event handler stores a record offset or restores that sentinel. |
| `func_1501CE54` | `cutscene_compute_length` | Uses an explicit length on the first track if present, then the largest event time or the last key time of each populated track. |
| `func_1501CFF8` | `cutscene_count_event_records` | Sums event counts across the slot. The caller allocates twelve bytes per result. |
| `func_1501DAAC` | `cutscene_read_start_events` | Scans tracks for initial flags, sets the starting time from event 0x77 and starts the earliest matching fade. |
| `func_1501DE18` | `cutscene_skip_to_end` | Advances past the length, runs both event passes and track updates, moves controlled actors and ends the slot. |
| `func_1501E73C` | `cutscene_restore_actor_expressions` | For kind 2 tracks, clears special blink codes and restores the actor’s default expression. |
| `func_1501EA18` | `cutscene_restore_camera_and_objects` | Pushes camera commands, removes temporary actors when allowed, disables reactivated objects and restores the saved origin when the chain ends. |
| `func_150235DC` | `cutscene_restore_player` | Called on ending a scene. Restores movement, water or ground state and idle animation unless the opening event suppressed this step. |
| `func_15023870` | `cutscene_bind_spawn_to_track_five` | For level 0xB scene 2 the setup hook resolves its spawn index to a unique actor ID and assigns track 5. |
| `D_80084100` | `gCutsceneSetupHandlers` | The fourth argument to cutscene_start indexes the one-entry table from one. Its only function binds a spawn to a track. |
| `D_80084110` | `gCutsceneFadeColors` | Two RGB triples, black and white. Both start-event scanning and ordinary fade events index the table by color times three. |
| `D_800C35A8` | `gCutsceneInitialLevel` | Saved with the index on a fresh start. Chained starts with state 2 leave it alone. |
| `D_800C3C98` | `gCutsceneInitialIndex` | Scene index saved alongside the initial level and read by the script query while the chain is running. |
| `D_800C35C2` | `gCutsceneNextIndexPlusOne` | Nonzero requests another scene on completion. The start call subtracts one. |
| `D_800C35C3` | `gCutsceneNextLevel` | Level passed to that chained start, including the generic cutscene case. |
| `D_800C35C5` | `gCutscenePendingFreshStart` | Set when the level change starts from an idle slot. If clear, cutscene_start_pending first sets state 2. |
| `D_800C3C90` | `gCutsceneSetupIndex` | Fourth start argument saved for pending and chained starts. Zero bypasses the hook. |
| `D_800C3C94` | `gCutsceneSetupArgument` | Fifth argument passed through to the selected setup hook. |
| `D_800C3C8E` | `gCutsceneStartTime` | Initialized to zero. Start event 0x77 overrides it before the first update, and ending the scene restores that time. |
| `D_800C35A9` | `gCutsceneSuppressSkipFadeAtStart` | Event 0x44 sets this flag, which gates the black fade in cutscene_skip. |
| `D_800C35AA` | `gCutsceneKeepPlayerState` | Event 0x68 bypasses the movement and idle reset on exit. |
| `D_800C3C99` | `gCutsceneSkipChain` | Event 0x1E permits a late skip and makes cutscene_skip continue through subsequent scenes until a level change or the flag clears. |
| `D_800C3670` | `gCutsceneAssumeWatched` | Forces a positive watched query and suppresses the write to the persistent bits. |
| `D_800C3672` | `gCutsceneWasSkipped` | Reset on slot initialization, set at the end of cutscene_skip and returned by the script query. |
| `D_800C3683` | `gCutsceneBlockPause` | In menu_and_match_flow.c the pause request path sets blocked when this flag is active during a scene. |
| `D_800C3C8C` | `gCutsceneEndHoldState` | Event 0x70 sets state 1. At the end of playback this becomes 2, holding the scene open and stopping event dispatch. |
| `D_800C3C8A` | `gCutsceneLastFadeMode` | Reset to −1, then assigned the mode passed to fade_start. Mode 1 suppresses the black fade when skipping. |
| `D_800C3C8D` | `gCutsceneSkipFadeDisabled` | Event 0x78 disables the black skip fade during playback. This flag is separate from the initial 0x44 scan. |

## Paths and track angles

The [reviewed global](../data-layout/game_unit_defined_globals.md) at
`0x800C3600` is the 56-byte camera packet defined in `cutscene_tracks`. Its
name also appears in the [link manifest](../../../config/game/us-defined-globals.json).
The address, size and defining unit are unchanged.

The [curve routine](../../../src/game/cutscenes/cutscene_tracks.c) measures geometric
distance. The track keys are timed separately. Four coefficient vectors,
a table of cumulative point distances and a 101-float sample table serve
different roles. The first byte at offset 0x3C caches a segment index.
Linear segments write the same position to both outputs, while cubic
segments provide two samples for the caller to interpolate.

The paired yaw and pitch outputs in [actor_look_targets.c](../../../src/game/actors/actor_look_targets.c)
feed four texture tile offsets. Other tracks can use the same state fields
for different quantities, so the shared track fields keep their offset names.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1501F72C` | `cutscene_sample_path_segment` | Searches key distances, refreshes a changed segment and returns adjacent spline samples or the linear position twice. |
| `func_1501FC8C` | `cutscene_get_path_position` | Clamps progress to 0–100 percent, then interpolates points bracketing the requested distance. |
| `func_1501FE68` | `cutscene_get_path_yaw` | Computes atan2 of the X and Z differences and converts the result to degrees. The caller stores it as track yaw. |
| `func_1501FFE8` | `cutscene_get_control_points` | Copies the four points around a segment, duplicating either missing neighbour at the ends. |
| `func_15020388` | `cutscene_measure_path` | Writes cumulative distances for each point and the total length, using sampled cubic segments or straight-line distances. |
| `func_15020878` | `cutscene_cache_path_segment` | Stores cubic coefficients and sample distances, or fills the linear segment table. Records the segment index in the curve. |
| `func_15021DB8` | `cutscene_get_actor_look` | Returns explicit yaw, pitch and roll or writes a target position from a track or camera. The caller in actor_look_targets.c distinguishes the two by the return value. |
| `func_15022024` | `cutscene_get_actor_tile_angles` | Fills both yaw and pitch pairs from the actor track, replacing missing angles with zero. The texture tile update in actor_look_targets.c consumes the two pairs. |
| `func_150221E8` | `cutscene_save_origin` | Stores three signed coordinates and a yaw for the later restoration in the scene cleanup. |
| `func_15022BA4` | `cutscene_transform_paths` | Track kind 6 translates the whole set to an actor or prop. Kind 7 rotates and translates it to the configured origin. |
| `func_15023264` | `cutscene_find_camera_track` | Takes the earliest matching kind 3 event or the first kind 1 track when no such event is present. |
| `D_800C35D0` | `gCutsceneKeyCounts` | Populated with packed lengths shifted right by three. KEY_COUNT bounds the walk over eight-byte keys. |
| `D_800C3778` | `gCutsceneKeys` | Per-slot, per-track key lists. The path updater reads each channel, value, interpolation mode and time. |
| `D_800C3960` | `gCutsceneEventSelections` | Sixteen one-byte offsets per track. Record type 0x11 sets or clears entries used for path yaw and look targets. |
| `D_800C358C` | `gCutsceneOrigin` | Coordinates written by cutscene_set_origin and used as the target origin of the path transform. |
| `D_800C3594` | `gCutsceneOriginYaw` | Fourth argument to cutscene_set_origin. The transform subtracts the original yaw from it. |
| `D_800C3598` | `gCutsceneSavedOrigin` | Three saved coordinates copied back on cleanup. |
| `D_800C35A0` | `gCutsceneSavedOriginYaw` | Yaw copied back with those coordinates. |
| `D_800C35A4` | `gCutsceneYawOffset` | Difference in degrees used to rotate path points and initialize track yaw. |
| `D_800C3663` | `gCutsceneOriginSet` | Set by cutscene_set_origin. Without it, the transform initializes the origin from the path. |
| `D_800C35F8` | `gCutsceneCameraTrack` | Initialized to 0xFF. Only the selected camera track drives the view. |
| `D_800C3600` | `gCutsceneCameraPacket` | Camera command payload filled with position, angles and return settings. |
| `D_800C3648` | `gCutsceneFovOffset` | Added to both view scale axes in view_projection.c and reset when the scene ends. |
| `D_800C364C` | `gCutsceneNearPlane` | Passed as the first distance to view_set_clip_planes, falling back to gNearPlane. |
| `D_800C3650` | `gCutsceneFarPlane` | Second distance to the same call, falling back to gFarPlane. |
| `D_800C3674` | `gCutsceneReturnYaw` | Command 8 takes this return yaw unless its value is 999. |
| `D_800C3678` | `gCutsceneBlendYaw` | Passed with the duration to camera_start_blend and used by camera command 10. |
| `D_800C367C` | `gCutsceneBlendDuration` | Set in ticks by the event and copied into the camera packet. |

## Actors and placed objects

The [actor state table](../../../src/game/actors/actor_and_player_updates.c) supplies callbacks
both to the ordinary actor update and to two states in the cutscene loop.
The temporary actor list stores indices into `gActors`. The object list
stores IDs looked up again on exit. Only actors spawned for the scene and
objects found disabled are added by the respective setup helpers.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15022234` | `cutscene_clear_spawned_actors` | Resets the count for one slot without removing actors. |
| `func_15022248` | `cutscene_clear_enabled_objects` | Resets the count of temporarily enabled placed objects for one slot. |
| `func_1502225C` | `cutscene_record_spawned_actor` | Appends the actor array index only if the slot does not already contain it. |
| `func_150222E0` | `cutscene_init_actor_expression` | Resets blink and tile state on a populated actor track, then sets its timed expression. |
| `func_15022398` | `cutscene_prepare_actor_track` | Resolves a kind 2 track to its spawn. Adjusts an existing actor or spawns and records the missing actor. |
| `func_15022528` | `cutscene_move_track_actors` | Moves actors with both keys and path points by the corresponding track index. |
| `func_15022640` | `cutscene_record_enabled_object` | Appends a unique object ID to the current slot’s list. |
| `func_150226BC` | `cutscene_enable_track_object` | Finds the placed object for a kind 3 track. Records the ID and clears disabled only for previously disabled objects. |
| `func_15022754` | `cutscene_enable_track_objects` | Visits each track to enable its object where applicable. |
| `func_150227BC` | `cutscene_restore_disabled_objects` | Sets disabled again on the objects recorded for this slot. |
| `func_15022848` | `cutscene_prepare_track_actors` | Runs actor setup and expression initialization for every track of a playing scene. |
| `func_150228E4` | `cutscene_remove_spawned_actors` | Walks the saved array indices and removes the actors still active. |
| `func_15022998` | `cutscene_run_actor_state_callback` | Runs the interaction-state callback only for states 4 and 0x1B. The caller supplies the current actor. |
| `func_15022B08` | `cutscene_has_object_track` | Checks for a populated track whose index matches the placed object’s ID. The body does not require kind 3. |
| `D_800C3510` | `gCutsceneSpawnedActorCounts` | Counts the actors recorded per slot for removal. |
| `D_800C3518` | `gCutsceneSpawnedActorIndices` | Each slot has room for 25 actor array indices. The removal pass indexes gActors with them. |
| `D_800C354A` | `gCutsceneEnabledObjectCounts` | Counts the object IDs recorded per slot for later restoration. |
| `D_800C3550` | `gCutsceneEnabledObjectIds` | Stores object IDs consumed by placed_object_find_by_id on cleanup. |
| `D_800C3654` | `gCutsceneUpdateAllActors` | Enables the ordinary actors_update path in place of the track-only loop. |
| `D_800C3656` | `gCutsceneDrawAllActors` | Permits actors outside the tracked set through the rendering filters in actor_draw_and_pose.c. |
| `D_800C3658` | `gCutsceneDrawAllObjects` | When clear, placed_object_update_and_draw.c restricts placed objects to those with a matching track. |
| `D_800C365A` | `gCutsceneKeepSpawnedActors` | When clear, cleanup removes temporary actors. |
| `D_80086014` | `gActorStateCallbacks` | The ordinary update in actor_and_player_updates.c indexes this 43-entry table by interaction_state. The cutscene loop uses the same table for two states. |
| `D_800C365E` | `gCutsceneAllowAnimationEvents` | Permits the actor’s own animation events while the scene is playing, checked in animation_step.c and actor_animation_events.c. |
| `D_800C3660` | `gCutsceneUseActorDrawDistance` | The actor renderer uses the normal draw distance unless the scene is playing and this value is zero. |

## Event queue and dispatch

[Event records](../../../src/game/cutscenes/cutscene_events.c) are eight bytes each and
the queue entries are twelve. The selection table stores record indices,
with 0xFF for no selection. The empty callback after path measurement
retains its address name.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150238D8` | `cutscene_update_sound_fade` | Dynamic sound callback. Follows a track and updates the level during fade-in, fade-out and skipping. |
| `func_15023DE0` | `cutscene_find_surrounding_events` | Tracks the latest matching record through a requested time and returns when it finds a later match. Same-time records also consult the playing time. |
| `func_15024130` | `cutscene_dispatch_queued_events` | Walks queued records in order and passes the track, offset and time to the dispatcher. |
| `func_150241B4` | `cutscene_queue_event` | Inserts before the first record at or after its time. A full queue is dispatched and its count reset. |
| `func_1502460C` | `cutscene_handle_control_event` | First handler, also called on a skip. Handles controls including camera selection, actor and object visibility, text and chained playback. |
| `func_150265CC` | `cutscene_handle_playback_event` | Called only on the normal playback path. Handles selections, voice, captions and other live events. |
| `func_15029BB8` | `cutscene_handle_skip_aware_event` | Final handler receives an explicit skip flag. Includes timed sound and fade commands. |
| `func_1502A8A0` | `cutscene_dispatch_event` | Resolves the track actor, placed object and position for one record and calls the handlers until one accepts it. |
| `D_800C3C9A` | `gCutsceneEventQueueCapacity` | Sum of all track event counts. Limits insertions and determines the allocation size. |
| `D_800C3D50` | `gCutsceneEventQueue` | Address used by insertion and dispatch. Allocated at twelve bytes per record and freed on exit. |
| `D_800C35C0` | `gCutsceneEventsProcessed` | Reset for the slot and set after running the ordinary event pass. |

## Text boxes

The [constructor](../../../src/game/ui/text_box_creation.c) selects a text bank or
a direct descriptor. [The type 0x51 update](../../../src/game/ui/text_boxes.c)
advances `messageIndex` and compares it with the descriptor count.
`textSource` selects the message source. The scale changes by
`scaleRate` times the frame step. Measurements supply `textHalfWidth`
and `textHalfHeight`, and countdowns determine `fadeTicks` and `alpha`.

The three [text slots](../../../include/game_objects.h) store track index
plus one as owner. A replacement can select slot zero even when another
slot matched the track. The names preserve that behaviour. The empty
function at `0x1516D2D8` remains unidentified.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150233BC` | `cutscene_clear_text_slots` | Zeros the entire three-slot array during slot reset. |
| `func_150233E4` | `cutscene_destroy_text_boxes` | Destroys every owned box and clears the owner and box pointer on exit. |
| `func_15023440` | `cutscene_release_text_slot` | Releases one owner. Can destroy the box at once or request closure of an active message. |
| `func_150234A4` | `cutscene_acquire_text_slot` | Looks up a track by its one-based owner value, tries a free slot and falls back to slot zero. |
| `D_800C3CA0` | `gCutsceneTextSlots` | Three TextSlot records holding owner, descriptor and box. |
| `D_800C35E0` | `gCutsceneStrings` | Resource section 3 supplies the text pointers used by caption and text box events. |
| `func_1516A770` | `text_box_split_messages` | Replaces each 0xBD delimiter in the writable string with a terminator and counts the messages. |
| `func_1516A7B0` | `text_box_create` | Creates effect 0x51, attaches a supplied descriptor or selects one from the two banks and measures all messages. |
| `func_1516AA70` | `text_box_update` | Update callback of effect 0x51. Drives the display states and handles advance requests, callbacks and destruction. |
| `func_1516C878` | `text_box_get_message` | Selects a bank or direct string and skips the requested number of terminated messages. |
| `func_1516C934` | `text_box_draw_lines` | Splits the displayed message at line feeds, measures each line and calls text_draw. |
| `func_1516CC58` | `text_box_update_position` | Computes the screen position and angle from the view, a world position or a descriptor override. |
| `func_1516D0CC` | `text_box_clamp_to_view` | Adjusts the box coordinates against all four view edges. |
| `func_1516D2E0` | `text_box_destroy` | Checks the effect type, zeroes the descriptor count and calls effect_destroy. |
| `func_1516D328` | `text_box_request_close` | Requests an advance with the current index already at the message count, making the update close the box. |
| `func_1516D378` | `text_box_request_advance` | Sets the advance bit and clears the instant bit. |
| `func_1516D3C4` | `text_box_request_instant_advance` | Sets the advance and instant bits together. |
| `D_800DD254` | `gTextBoxPrimaryBank` | Descriptor indices below 0x100 use this bank. Message source 0 reads its strings. |
| `D_800DD258` | `gTextBoxSecondaryBank` | Higher descriptor indices use this bank after subtracting 0x100. Message source 1 reads its strings. |
