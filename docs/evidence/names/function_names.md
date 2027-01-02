# Functions and globals named from what the code does

[Names and their evidence](README.md) · [Level functions](level_functions.md)

The maintainer approved these names on 2026-12-26. They follow our conventions.
"Role comment" means that the source had a reviewed comment at the function that
says what it does; the name shortens that comment.

| Was | Name | Why |
| --- | --- | --- |
| `func_10003C40` | `memory_alloc` | Allocates a tagged heap block. [Main and GAME](README.md#main-and-game-allocator-addresses) share the name at their respective addresses. |
| `func_10004074` | `memory_free` | the same function by the address GAME calls it by; main's name |
| `func_100043B4` | `memory_set_tag` | the same function by the address GAME calls it by; main's name |
| `func_10004514` | `rom_read` | the same function by the address GAME calls it by; main's name |
| `func_1502B5C8` | `asset_load` | follows a list of indices through the asset tables and loads the entry |
| `func_151423D8` | `effect_cos_byte` | cosine from a quarter table, 256 steps in a turn; the effects use this copy |
| `func_150489B0` | `math_cos_byte` | the same result from the same table |
| `func_15048A40` | `math_sin_byte` | the cosine of the angle minus a quarter turn |
| `func_150484A0` | `math_atan2` | angle of (x, y), 0 to 2 pi |
| `func_15144B68` | `math_wrap_two_pi` | adds or subtracts 2 pi until the angle is in range |
| `func_15048A70` | `math_angle_difference` | shortest difference of two angles in degrees |
| `func_150495B0` | `math_spring_to_target` | moves a value to a target with a velocity and stops at the target |
| `func_15143874` | `math_polar_to_xy` | radius and byte angle to two coordinates |
| `func_15143794` | `math_spherical_to_vector` | radius and two byte angles to a vector |
| `func_15143E64` | `vector_length` | square root of x*x + y*y + z*z |
| `func_15145128` | `vector_normalize` | scales to length 1; returns 0 for a zero vector |
| `func_15048F90` | `vector_subtract` | third argument = second minus first |
| `D_8009A220` | `gMathCosTable` | 65 values of cos(n * 2 pi / 256) |
| `D_800A5480` | `gVectorZero` | constant { 0, 0, 0 } |
| `D_80089470` | `gMatrixIdentity` | fixed-point identity matrix |
| `func_15142FBC` | `render_set_other_mode` | emits gDPSetOtherMode when the mode differs from the last |
| `func_15142B7C` | `render_set_geometry_mode` | emits the geometry-mode bits that are not yet set or cleared |
| `func_15142C10` | `render_set_env_color` | emits gDPSetEnvColor when the colour differs |
| `func_15142CF0` | `render_set_prim_color` | emits gDPSetPrimColor when the colour differs |
| `func_1513F4E4` | `render_set_combine_mode` | emits gDPSetCombine for a row of a mode table |
| `D_800DD218` | `gRenderOtherModeHigh` | last value render_set_other_mode emitted |
| `D_800DD21C` | `gRenderOtherModeLow` | the same, low word |
| `D_800DD1FC` | `gRenderGeometryModeSet` | bits already set |
| `D_800DD200` | `gRenderGeometryModeCleared` | bits already cleared |
| `func_15167A68` | `effect_create` | allocates an effect with extra bytes and links it into a list |
| `func_1516972C` | `effect_destroy` | calls the destroy callback of the effect's type |
| `func_15169824` | `effect_free` | unlinks the effect and frees its memory |
| `func_15168A9C` | `effect_unlink` | takes the effect out of its list |
| `func_15168A4C` | `effect_link` | puts the effect at the head of a list |
| `func_15169260` | `effect_send_event` | calls the event callback of every effect of the given types |
| `func_151602C0` | `light_effect_create` | makes a point light and the effect that owns it |
| `D_800DCE50` | `gEffectLists` | list heads by group and type |
| `func_15149130` | `timer_callback_object_create` | role comment |
| `func_151491F4` | `timer_callback_object_create_without_draw_callback` | role comment |
| `func_15149264` | `timer_callback_object_update` | role comment |
| `func_15083E90` | `actor_find_by_id` | returns the actor whose identifier at 0x3B equals the argument |
| `func_1505EEF4` | `actor_find_by_spawn_index` | returns the active actor with that spawnIndex |
| `func_1503195C` | `actor_find_attachment` | returns the nth attachment of an actor with that id |
| `func_15083E0C` | `spawn_find_index_by_id` | index of the spawn record with that id, or -1 |
| `func_150859AC` | `player_get_stat` | returns lives, health, score and others by number |
| `D_800D2340` | `gPlayerMask` | one bit for each player |
| `func_1502C6E8` | `actor_update_distance_representation` | role comment |
| `func_1502FBE8` | `actor_apply_representation_override` | role comment |
| `func_150791F0` | `actor_script_set_representation_override` | role comment |
| `func_1507E3C0` | `actor_update_lady_cog_eye_parts` | role comment |
| `func_1507E500` | `actor_set_expression` | role comment |
| `func_1507E5C8` | `actor_apply_current_expression` | role comment |
| `func_1507E6B8` | `actor_can_update_blink` | role comment |
| `func_1507E908` | `actor_get_expression_record` | role comment |
| `func_1507E968` | `actor_get_expression_count` | role comment |
| `func_1507E9F8` | `actor_get_expression_action_table` | role comment |
| `func_1507EA44` | `actor_dispatch_expression_action` | role comment |
| `func_1507EABC` | `actor_restore_default_expression` | role comment |
| `func_1507EB2C` | `actor_set_default_expression_zero` | role comment |
| `func_150837D4` | `actor_assign_model` | role comment |
| `func_150849A0` | `actor_get_override_or_base_representation_model` | role comment |
| `func_150849CC` | `actor_get_override_or_last_automatic_model` | role comment |
| `func_15134070` | `actor_get_fragment_effect_profile_index` | role comment |
| `func_151380B4` | `actor_transform_effect_profile_offset` | role comment |
| `func_15141C0C` | `actor_get_effect_selector_callback_index` | role comment |
| `func_15141DA4` | `actor_request_timed_effect_handler` | role comment |
| `D_800DBEF0` | `gPlacedObjectCount` | number of records in the placed-object array |
| `func_15114050` | `placed_object_test_actor_mask` | role comment |
| `func_151140C4` | `placed_object_first_actor_mask_index` | role comment |
| `func_151148A8` | `placed_object_build_orientation` | role comment |
| `func_1511490C` | `placed_object_build_transform` | role comment |
| `func_151149AC` | `placed_object_find_by_id` | role comment |
| `func_15144B34` | `camera_get_position` | address of the position in the camera of a view |
| `D_80082FA0` | `gViewLastIndex` | number of views minus 1; loops run to and including it |
| `D_80082FA4` | `gViewCurrent` | view being drawn |
| `D_800BE9C0` | `gFrameBufferIndex` | flips between 0 and 1 for the double-buffered data |
| `D_800BE9E4` | `gFrameTicks` | ticks of 1/60 s in this frame |
| `D_800BE9A4` | `gFrameTimeStep` | the same time in units of 1/30 s, as a float |
| `D_800BE9A8` | `gFrameTimeStepInverse` | 1 / gFrameTimeStep, or 0 |
| `D_800BEA0C` | `gFrameTimeDivisor` | slows time by this number; 1 stops it |
| `func_10010F88` | `sound_play` | the same function by the address GAME calls it by; main's name |
| `func_10010BE8` | `sound_start` | the same function by the address GAME calls it by; main's name |
| `func_100111C8` | `sound_stop` | the same function by the address GAME calls it by; main's name |
| `func_10010344` | `sound_play_at_actor` | the same function by the address GAME calls it by; main's name |
| `D_800BE748` | `gControllerPads` | the four controller states after remapping |
| `D_800BE710` | `gControllerPressed` | buttons down now and up in the last frame |
| `D_800D1C90` | `gModelDescriptors` | 187 descriptor pointers by model index |
| `D_800D19A0` | `gModelVertices` | 187 vertex pointers by model index |
| `func_1500390C` | `flat_asset_find_cached_index` | role comment |
| `func_1503CF20` | `model_load_bank01_resources` | role comment |
| `func_1503D774` | `model_load_bank11_defaults` | role comment |
| `func_15093818` | `timer_display_set_enabled` | role comment |
| `func_15093878` | `timer_display_init` | role comment |
| `func_1510D374` | `flat_asset_rom_address` | role comment |
| `func_1510D608` | `flat_asset_update_nonzero_state` | role comment |
| `func_151EDF4C` | `ui_text_entry_key_models_load` | role comment |
| `func_151422DC` | `tuning_value_get` | takes a label, a range and a default with file and line; retail returns the default |
| `D_800D2E4C` | `gTaskDoneBits` | one bit per task; task command 1 sets the bit of a task and command 2 clears bits |
| `func_15074E04` | `actor_impact_smoke_create` | makes smoke at the actor and passes `mvmt_imp_set_up_smoke` to `func_1518D1C0` |
| `func_15194320` | `effect_impact_lava_boulder` | passes `effects_impact_lavaboulder` to `func_1518D1C0` |
| `func_15194394` | `effect_impact_fire_imp` | passes `effects_impact_fireimp` to `func_1518D1C0` |
| `func_15194DC8` | `effect_impact_lava` | passes `effects_impact_lava` to `func_1518D1C0` |
| `D_8003C8E0` | `gLastActivity` | last activity, which the crash screen prints |
| `D_800BE9F0` | `gLevel` | number of the current level; the debug ROM labels it `level` |
| `D_800BE9F4` | `gNextLevel` | number of the next level |
