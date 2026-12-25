# Names for approval

[Recorded names](README.md) · [Evidence index](../README.md)

No ROM string or SDK file records these names. They describe what the code
does, in the form the [naming ruling](../../code-rules.md#naming) sets, and
**none is applied**. "Role comment" means a reviewed comment at the function
already gives the name. "Files" counts the sources that use the symbol, and
"waits" those of them that hold a pending function.

`0x1000xxxx` names of the same main functions would follow in GAME.

## B1. Memory and ROM reads

| Symbol | Proposed | Why | Files | Waits |
| --- | --- | --- | ---: | ---: |
| `func_80003C40` | `memory_alloc` | returns a block of the size in the first argument | 68 | 9 |
| `func_80004074` | `memory_free` | clears the block's tag and merges it with free neighbours | 43 | 7 |
| `func_800043B4` | `memory_set_tag` | writes the tag byte of the block header | 21 | 2 |
| `func_80004514` | `rom_read` | starts a cartridge DMA and waits for it when the last argument is set | 13 | 3 |
| `func_1502B5C8` | `asset_load` | follows a list of indices through the asset tables and loads the entry | 12 | 2 |
| `func_1502AC88` | `asset_read_table_entry` | returns one table entry from a 16-entry cache or the ROM | 1 | 0 |

## B2. Math

| Symbol | Proposed | Why | Files | Waits |
| --- | --- | --- | ---: | ---: |
| `func_151423D8` | `effect_cos_byte` | cosine from a quarter table, 256 steps in a turn; the effects use this copy | 55 | 5 |
| `func_150489B0` | `math_cos_byte` | the same result from the same table | 22 | 6 |
| `func_15048A40` | `math_sin_byte` | the cosine of the angle minus a quarter turn | 27 | 5 |
| `func_150484A0` | `math_atan2` | angle of (x, y), 0 to 2 pi | 35 | 9 |
| `func_15144B68` | `math_wrap_two_pi` | adds or subtracts 2 pi until the angle is in range | 25 | 3 |
| `func_15048A70` | `math_angle_difference` | shortest difference of two angles in degrees | 16 | 4 |
| `func_150495B0` | `math_spring_to_target` | moves a value to a target with a velocity and stops at the target | 16 | 2 |
| `func_15143874` | `math_polar_to_xy` | radius and byte angle to two coordinates | 25 | 3 |
| `func_15143794` | `math_spherical_to_vector` | radius and two byte angles to a vector | 37 | 3 |
| `func_15143E64` | `vector_length` | square root of x*x + y*y + z*z | 20 | 3 |
| `func_15145128` | `vector_normalize` | scales to length 1; returns 0 for a zero vector | 23 | 2 |
| `func_15048F90` | `vector_subtract` | third argument = second minus first | 10 | 1 |
| `D_8009A220` | `gMathCosTable` | 65 values of cos(n * 2 pi / 256) | 3 | 1 |
| `D_800A5480` | `gVectorZero` | constant { 0, 0, 0 } | 40 | 3 |
| `D_80089470` | `gMatrixIdentity` | fixed-point identity matrix | 32 | 4 |

## B3. Render state

| Symbol | Proposed | Why | Files | Waits |
| --- | --- | --- | ---: | ---: |
| `func_15142FBC` | `render_set_other_mode` | emits gDPSetOtherMode when the mode differs from the last | 40 | 6 |
| `func_15142B7C` | `render_set_geometry_mode` | emits the geometry-mode bits that are not yet set or cleared | 33 | 5 |
| `func_15142C10` | `render_set_env_color` | emits gDPSetEnvColor when the colour differs | 29 | 5 |
| `func_15142CF0` | `render_set_prim_color` | emits gDPSetPrimColor when the colour differs | 18 | 4 |
| `func_1513F4E4` | `render_set_combine_mode` | emits gDPSetCombine for a row of a mode table | 32 | 4 |
| `D_800DD218` | `gRenderOtherModeHigh` | last value render_set_other_mode emitted | 2 | 2 |
| `D_800DD21C` | `gRenderOtherModeLow` | the same, low word | 2 | 2 |
| `D_800DD1FC` | `gRenderGeometryModeSet` | bits already set | 2 | 2 |
| `D_800DD200` | `gRenderGeometryModeCleared` | bits already cleared | 2 | 2 |

## B4. Effects

| Symbol | Proposed | Why | Files | Waits |
| --- | --- | --- | ---: | ---: |
| `func_15167A68` | `effect_create` | allocates an effect with extra bytes and links it into a list | 51 | 4 |
| `func_1516972C` | `effect_destroy` | calls the destroy callback of the effect's type | 118 | 13 |
| `func_15169824` | `effect_free` | unlinks the effect and frees its memory | 24 | 2 |
| `func_15168A9C` | `effect_unlink` | takes the effect out of its list | 2 | 1 |
| `func_15168A4C` | `effect_link` | puts the effect at the head of a list | 1 | 1 |
| `func_15169260` | `effect_send_event` | calls the event callback of every effect of the given types | 17 | 2 |
| `func_151602C0` | `light_effect_create` | makes a point light and the effect that owns it | 28 | 2 |
| `D_800DCE50` | `gEffectLists` | list heads by group and type | 21 | 4 |
| `func_15149130` | `timer_callback_object_create` | role comment in the source | 59 | 1 |
| `func_151491F4` | `timer_callback_object_create_without_draw_callback` | role comment in the source | 26 | 2 |
| `func_15149264` | `timer_callback_object_update` | role comment in the source | 2 | 1 |

## B5. Actors and players

| Symbol | Proposed | Why | Files | Waits |
| --- | --- | --- | ---: | ---: |
| `func_15083E90` | `actor_find_by_id` | returns the actor whose identifier at 0x3B equals the argument | 31 | 10 |
| `func_1505EEF4` | `actor_find_by_spawn_index` | returns the active actor with that spawnIndex | 14 | 4 |
| `func_1503195C` | `actor_find_attachment` | returns the nth attachment of an actor with that id | 16 | 6 |
| `func_15083E0C` | `spawn_find_index_by_id` | index of the spawn record with that id, or -1 | 9 | 4 |
| `func_150859AC` | `player_get_stat` | returns lives, health, score and others by number | 16 | 5 |
| `D_800D2340` | `gPlayerMask` | one bit for each player | 7 | 1 |
| `func_1502C6E8` | `actor_update_distance_representation` | role comment in the source | 1 | 1 |
| `func_1502FBE8` | `actor_apply_representation_override` | role comment in the source | 1 | 1 |
| `func_1503D484` | `animation_routes_relocate_event_offsets` | role comment in the source | 1 | 0 |
| `func_150791F0` | `actor_script_set_representation_override` | role comment in the source | 1 | 1 |
| `func_1507E3C0` | `actor_update_lady_cog_eye_parts` | role comment in the source | 2 | 2 |
| `func_1507E500` | `actor_set_expression` | role comment in the source | 2 | 1 |
| `func_1507E5C8` | `actor_apply_current_expression` | role comment in the source | 1 | 1 |
| `func_1507E6B8` | `actor_can_update_blink` | role comment in the source | 1 | 1 |
| `func_1507E908` | `actor_get_expression_record` | role comment in the source | 2 | 2 |
| `func_1507E968` | `actor_get_expression_count` | role comment in the source | 2 | 1 |
| `func_1507E9F8` | `actor_get_expression_action_table` | role comment in the source | 1 | 1 |
| `func_1507EA44` | `actor_dispatch_expression_action` | role comment in the source | 1 | 1 |
| `func_1507EABC` | `actor_restore_default_expression` | role comment in the source | 4 | 2 |
| `func_1507EB2C` | `actor_set_default_expression_zero` | role comment in the source | 3 | 3 |
| `func_150837D4` | `actor_assign_model` | role comment in the source | 2 | 1 |
| `func_150839B8` | `actor_apply_character_defaults` | role comment in the source | 1 | 0 |
| `func_15084488` | `actor_load_representation_resources` | role comment in the source | 1 | 0 |
| `func_150849A0` | `actor_get_override_or_base_representation_model` | role comment in the source | 4 | 2 |
| `func_150849CC` | `actor_get_override_or_last_automatic_model` | role comment in the source | 4 | 1 |
| `func_15084D00` | `actor_get_animation_model_representative` | role comment in the source | 2 | 0 |
| `func_15134070` | `actor_get_fragment_effect_profile_index` | role comment in the source | 5 | 1 |
| `func_151380B4` | `actor_transform_effect_profile_offset` | role comment in the source | 1 | 1 |
| `func_15141C0C` | `actor_get_effect_selector_callback_index` | role comment in the source | 1 | 1 |
| `func_15141DA4` | `actor_request_timed_effect_handler` | role comment in the source | 2 | 1 |
| `func_1514DCAC` | `actor_request_attachment_actions_35_and_68` | role comment in the source | 1 | 0 |

## B6. Placed objects

| Symbol | Proposed | Why | Files | Waits |
| --- | --- | --- | ---: | ---: |
| `D_800DBEF0` | `gPlacedObjectCount` | number of records in the placed-object array | 6 | 1 |
| `func_15004A4C` | `placed_object_reset_vertex_cache_slots` | role comment in the source | 1 | 0 |
| `func_15004BF0` | `placed_object_choose_id` | role comment in the source | 1 | 0 |
| `func_1510D864` | `placed_object_reset_texture_binding_count` | role comment in the source | 2 | 0 |
| `func_15114050` | `placed_object_test_actor_mask` | role comment in the source | 2 | 1 |
| `func_151140C4` | `placed_object_first_actor_mask_index` | role comment in the source | 2 | 1 |
| `func_151148A8` | `placed_object_build_orientation` | role comment in the source | 1 | 1 |
| `func_1511490C` | `placed_object_build_transform` | role comment in the source | 7 | 1 |
| `func_151149AC` | `placed_object_find_by_id` | role comment in the source | 28 | 3 |

## B7. Camera, views and frame time

| Symbol | Proposed | Why | Files | Waits |
| --- | --- | --- | ---: | ---: |
| `func_15144B34` | `camera_get_position` | address of the position in the camera of a view | 24 | 2 |
| `func_1512D560` | `camera_push_command` | appends to a ring of 20 commands per view | 8 | 0 |
| `D_80082FA0` | `gViewLastIndex` | number of views minus 1; loops run to and including it | 61 | 12 |
| `D_80082FA4` | `gViewCurrent` | view being drawn | 22 | 3 |
| `D_800BE9C0` | `gFrameBufferIndex` | flips between 0 and 1 for the double-buffered data | 74 | 14 |
| `D_800BE9E4` | `gFrameTicks` | ticks of 1/60 s in this frame | 194 | 25 |
| `D_800BE9A4` | `gFrameTimeStep` | the same time in units of 1/30 s, as a float | 145 | 12 |
| `D_800BE9A8` | `gFrameTimeStepInverse` | 1 / gFrameTimeStep, or 0 | 25 | 3 |
| `D_800BEA0C` | `gFrameTimeDivisor` | slows time by this number; 1 stops it | 11 | 2 |

## B8. Sound and input

| Symbol | Proposed | Why | Files | Waits |
| --- | --- | --- | ---: | ---: |
| `func_80010F88` | `sound_play` | starts a sound at a volume worked out from its position | 31 | 1 |
| `func_80010BE8` | `sound_start` | takes one of 16 handles and starts the sound | 2 | 1 |
| `func_800111C8` | `sound_stop` | stops the sound of a handle | 23 | 4 |
| `func_80010344` | `sound_play_at_actor` | plays a sound for an actor, centred for a player | 9 | 2 |
| `func_8000FD38` | `sound_stop_dynamic` | stops the entries with that callback, owner and key | 9 | 0 |
| `func_80008988` | `sequence_set_channel_mask` | turns channels of a sequence player on or off | 2 | 0 |
| `D_800425E0` | `gSoundHandles` | the 16 handle records | 1 | 0 |
| `D_800BE748` | `gControllerPads` | the four controller states after remapping | 6 | 2 |
| `D_800BE710` | `gControllerPressed` | buttons down now and up in the last frame | 13 | 4 |

## B9. Models, flat assets and interface

| Symbol | Proposed | Why | Files | Waits |
| --- | --- | --- | ---: | ---: |
| `D_800D1C90` | `gModelDescriptors` | 187 descriptor pointers by model index | 16 | 6 |
| `D_800D19A0` | `gModelVertices` | 187 vertex pointers by model index | 7 | 2 |
| `func_1500390C` | `flat_asset_find_cached_index` | role comment in the source | 2 | 1 |
| `func_1503CF20` | `model_load_bank01_resources` | role comment in the source | 2 | 1 |
| `func_1503D438` | `asset_relocate_untagged_offset` | role comment in the source | 1 | 0 |
| `func_1503D774` | `model_load_bank11_defaults` | role comment in the source | 3 | 1 |
| `func_1503DC3C` | `model_load_descriptor_flat_textures` | role comment in the source | 1 | 0 |
| `func_15093818` | `timer_display_set_enabled` | role comment in the source | 3 | 1 |
| `func_15093878` | `timer_display_init` | role comment in the source | 1 | 1 |
| `func_1510D374` | `flat_asset_rom_address` | role comment in the source | 1 | 1 |
| `func_1510D608` | `flat_asset_update_nonzero_state` | role comment in the source | 3 | 1 |
| `func_151336A8` | `model_resource_load_by_lookup_selector` | role comment in the source | 1 | 0 |
| `func_151EDB58` | `ui_release_model_resources` | role comment in the source | 1 | 0 |
| `func_151EDF4C` | `ui_text_entry_key_models_load` | role comment in the source | 2 | 1 |

## B10. Longer lists

Each has its own page, with evidence per name. The counts include names in
files that hold a pending function.

| Page | Names | Rule |
| --- | ---: | --- |
| [Level functions](level_functions.md) | 121 | the scene header of a recorded level selects the function |
| [Effect packets](effect_packet_members.md) | 2,093 | the constructor copies the packet into a named effect at a fixed offset |
| [Shared members](shared_view_members.md) | 506 | same offset as a named member, or copied from or to one |
| [Parameters](parameter_names.md) | 1,420 | passed on or stored under one name only |
| [Locals](parameter_names.md#locals) | 221 | hold one named member only |

The effect packets are the strongest list and the parameters the one to sample
first: they were found by a script that follows values, and only samples were
read by eye.

## B11. Callback rows

Effects hold small row numbers of callback tables. `BeamEffect` already has
`updateCallback`, `updateCallback2`, `expiredCallback` and `vertexCallback`;
these follow it.

| Struct | Member | Proposed | When it is called |
| --- | --- | --- | --- |
| `ModelEffect` | `unk_71` | `updateCallback` | each frame, table `D_800898B0` |
| `ModelEffect` | `unk_72` | `updateCallback2` | each frame, after the first, `D_80089914` |
| `ModelEffect` | `unk_73` | `groundCallback` | ground hit of kind 1 or 2, `D_80089934` |
| `ModelEffect` | `unk_75` | `wallCallback` | swept collision, `D_80089974` |
| `ModelEffect` | `unk_76` | `endCallback` | when the effect ends, `D_8008997C` |
| `ModelEffect` | `unk_78` | `matrixCallback` | when its matrix is built, `D_8008998C` |
| `ModelEffect` | `unk_79` | `drawCallback` | drawing, `D_800899A4` |
| `SpriteEffect` | `unk_72` | `updateCallback` | each frame |
| `SpriteEffect` | `unk_73` | `expiredCallback` | when the timer ends |
| `SpriteEffect` | `unk_74` | `drawCallback` | drawing; 0 means not drawn |
| `TrailEffect` | `unk_2F`, `unk_30` | `updateCallback`, `updateCallback2` | each frame |
| `TrailEffect` | `unk_31` | `drawCallback` | drawing |
| `ScreenEffect` | `unk_2A` | `eventCallback` | effect events |
| `BloodSprayEffect` | `unk_46`, `unk_47`, `unk_48` | `updateCallback`, `shapeCallback`, `scaleCallback` | update, shape and size of the spray |
| `LightOwner` | `unk_05` | `eventCallback` | effect events |

`ModelEffect.unk_74` (a table of empty functions, `D_80089970`) and `unk_77`
(replaces the update after a hit, `D_80089988`) stay as they are until their
use is clearer.

## B12. Constants with recorded labels

The debug ROM prints a label for each value. The labels have spaces or are
plain words, so the spelling of the constants would be ours.

| Value | Proposed | Labels, in order of the number |
| --- | --- | --- |
| zone kind, `struct178.kindAndShape >> 2` | `ZONE_KIND_*` | Camera, Char Flags, Sound, Neutral, Mini Shape, Baddy Group, Reflection, Tune Channel, Warp, Light Setup, Light Control, Context, Effect, Cutscene, Tune, Light Ambient Local, Light Directional, PointGlow, Fire, Flack, Bullet, Missile, Disco Ball, Laser Tube, Light Directional Local, Audio Control |
| camera mode | `CAMERA_MODE_*` | NORMAL, AIM, ZONES, TRANSPORT, ANIM, PAUSE, RAIL, ZONE_FLAGS, PICKED_UP, DOOR, CUTSCENE, DEBUG, FIXED, SFLY, GUIDE_RAIL, BEHIND_BACK, BOMB, TASK, ROB_MODES, ON_LADDER |
| last activity, top byte of `D_8003C8E0` | `ACTIVITY_*` | from 1: UPDATE_CHARS, DRAW_CHARS, UPDATE_DBOBJ, DRAW_DBOBJ, TASK, Task Exec, Effects, Update_frontend, Draw_frontend, Main-UpdateOncePerView, Gfx-lockup, Maincode-lockup, Deliberate Lockup, Scheduler, Audio timer, SCHEDULER_CPU_LOCKUP |

`D_8003C8E0` itself would be `gLastActivity`: the fault display shows it to say
what the game was doing. 6 of its 14 files wait.

## B13. Tasks and tuning values

| Symbol | Proposed | Why |
| --- | --- | --- |
| `D_80087430` | `gTaskTable` | one row per `D_TASKS_*` number: level, flags, dependencies |
| `D_800D2E4C` | `gTaskDoneBits` | one bit per task; task command 1 sets the bit of a task and command 2 clears bits |
| `D_800D2E70` | `gTaskStates` | a state per task |
| `func_1509F850` | `task_command` | runs a numbered command on the task in its first argument |
| `func_151422DC` | `tuning_value_get` | takes a label, a range and a default with file and line; retail returns the default |

Names from the labels that `func_151422DC` gets (the labels have spaces):

| Function | Local | Proposed | Label |
| --- | --- | --- | --- |
| `func_150B3188` | `rateBase`, `rateRange` | `gravityBase`, `gravityRange` | `min grav`, `grav range` |
| `func_150B3188` | `sizeBase`, `sizeRange` | `scaleBase`, `scaleRange` | `min scale`, `scale  range` |
| `func_150B3188` | `spread`, `tilt` | `angleXZ`, `angleYZ` | `xz angle`, `yz angle` |

## B14. Identifiers in strings

`func_1518D1C0` gets a string that looks like an identifier as its last
argument and ignores it in retail. It is probably the name of the calling
function, but nothing shows that directly.

| Function | String | Note |
| --- | --- | --- |
| `func_15074E04` | `mvmt_imp_set_up_smoke` | file waits |
| `func_15194320` | `effects_impact_lavaboulder` | |
| `func_15194394` | `effects_impact_fireimp` | |
| `func_15194DC8` | `effects_impact_lava` | |
| `func_1518E66C` | `effects_characterfire_conker_all_over_fire_to_smoke_death` | ECTS `0x1517C928` has the same body |
| `func_1518E6D4` | `effects_characterfire_conker_tail_fire_to_smoke_death` | ECTS `0x1517C990` has the same body |

## Open questions

1. **Effect packets: one shared type per constructor?** 188 structs describe
   the packets of a handful of constructors. *Recommendation:* name the members
   first, then replace the structs by one type per constructor in a separate
   change. That also settles the 26 clashes marked `(!)`.
2. **Existing names that the evidence contradicts.** `durationBase` and
   `durationRange` in `Game152190Config` and `Game151D6CConfig` go to
   `ModelEffect.gravity`, and `jitter` goes to `rotationSpeed`.
   *Recommendation:* rename them to `gravityBase`, `gravityRange` and
   `spinRange`. The [effect packet page](effect_packet_members.md) lists the
   others.
3. **Recorded labels against descriptive names.** Some members have a
   descriptive name that differs from the debug ROM's label: `health`
   (`energy`), `owner` (`syncTune`), `ownerSync` (`syncTogether`), `pauseMode`
   (`internallyPaused`), `volumeOverride` (`jumpVolume`), `target`
   (`fullVolume`), `current` (`currentVolume`), `callbackState`
   (`tuneStatus`), `state` (`waitingTune`), the camera's `distance`
   (`TripodMagnitude`), and in `EventScript` `scene` (`LoadSection`), `size`
   (`TaskSize`), `next` (`NextTaskPtr`) and `prev` (`PrevTaskPtr`).
   *Recommendation:* use the label, since the naming ruling puts recorded names
   first, except `next` and `prev`, which say the same.
4. **Labels that are not C identifiers**: the constants of B12, the locals of
   B13, and the sound listing's `distance max`, `loudest`, `current volume`,
   `current`, `max volume`, `sound id`, `callback param1` and `callback
   param2`. *Recommendation:* use the words in the spelling of the conventions
   table and cite the label.
5. **`level`.** The debug ROM labels a value `level` that matches `D_800BE9F0`.
   *Recommendation:* `gLevel`, with `gNextLevel` for `D_800BE9F4`, and `level`
   for the parameters listed on the parameter page.
6. **Strings as function names (B14).** *Recommendation:* accept them; the two
   ECTS pairs and the matching file prefix make it likely. Cite the string in
   the comment.
7. **Level functions.** *Recommendation:* accept `level_<level>_<callback>`.
   Decide on `effects_sfx_<level>.c` as unit names separately, since
   that is a pattern from a single recorded file name.
8. **Library names.** `lib/libultrare` calls the audio functions `sndp_*`,
   `mp3_*`, `osc_*`, `alSurround_*`, `n_al*` and `n_eqpower`. These came from
   other reconstructions, not from the ROM or the SDK. *Recommendation:* leave
   them out of the game code.
9. **Original assembly.** `__osExceptionPreamble`, `__osEnqueueThread`,
   `__osPopThread`, `__osDispatchThread` and `osMapTLBRdb` need their digests
   checked again after a rename. *Recommendation:* rename them in one small
   change of their own.
10. **Declarations that differ from the SDK header.** 13 SDK names need the
    local declaration corrected first, which can change code.
    *Recommendation:* try them one at a time after the pending functions land.
11. **Tasks 72 to 74.** The debug names and titles disagree. *Recommendation:*
    leave the numbers.

## Unclear, placeholder kept

- `func_80003C6C`: the allocator behind `memory_alloc`; its fourth argument
  selects one of two free lists, with no clue to what the lists are for.
- `func_15169804`: moves an effect to type 1; what type 1 means is not known.
- `D_800BE616`: set for eight level numbers. It behaves like a multiplayer flag.
- `func_1513264C`, `func_15132A4C`, `func_1513C350`, `func_15130280`: effect
  constructors whose arguments are not identified.
- `func_151DCEF0`, `func_151DCFD8`: Rare's own EEPROM writer and its wait; the
  SDK's `osEepromLongWrite` is another function.
