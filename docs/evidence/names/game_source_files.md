# GAME source file names

[Names and their evidence](README.md) · [Source-unit workflow](../../decompilation-workflow.md#rename-reviewed-game-files)

- [Level setup and frame loop](#level-setup-and-frame-loop)
- [Cutscenes, drawing, collision and math](#cutscenes-drawing-collision-and-math)
- [Effects, overlays and level callbacks](#effects-overlays-and-level-callbacks)
- [Multiplayer, rendering and level callbacks](#multiplayer-rendering-and-level-callbacks)
- [Effect dispatch and animation](#effect-dispatch-and-animation)
- [Effects, menus and match setup](#effects-menus-and-match-setup)

These names describe the reconstructed US files. An old stem identifies the
unit in earlier boundary studies. The US start is the offset in decompressed
GAME code. The unit keeps its original range, ordered work IDs, boundary
evidence and integration state. A second link marks the maintained assembly
that implements a C inventory file.

Use the source link to check the full member list against
`progress/source_units.json`. The last column records calls, data words or
operations in the implementation. Addresses there are US runtime
addresses. For a level callback, check the selecting row against the
[scene header evidence](level_functions.md). An empty callback can be named
by its known slot without inferring behavior from the return instruction.

The [data owner list](../data-layout/game_unit_data.md) and
`config/game/us-rodata.ld` use the new object paths. Existing section labels
and base symbols still identify the same ROM placements.

## Level setup and frame loop

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_2D4B0` | `0x000000` | [music_init.c](../../../src/game/music_init.c) | 1 | `game_main` calls `music_init` at `0x150078BC`. |
| `game_2D540` | `0x000090` | [level_music_and_views.c](../../../src/game/level_music_and_views.c) | 3 | `game_start_at_level` releases stopped music. `level_load` starts level music and initializes view lights and planes. |
| `game_2DDF0` | `0x000940` | [view_tint_reset.c](../../../src/game/view_tint_reset.c) | 1 | `views_init_level_lights_and_planes` calls `views_reset_tint` at `0x1500076C`. |
| `game_2DF70` | `0x000AC0` | [level_geometry.c](../../../src/game/level_geometry.c) | 27 | `level_load` initializes the sky. `collision_build_trees` uses the tree builder and visibility loader in this file. |
| `game_30E90` | `0x0039E0` | [placed_object_loading.c](../../../src/game/placed_object_loading.c) | 9 | `level_load` loads placed objects and caches mesh pointers. `level_load_model` also uses the display-list relocation code here. |
| `game_32200` | `0x004D50` | [slingshot_band_init.c](../../../src/game/slingshot_band_init.c) | 1 | `level_load` calls `slingshot_init_band_vertices` at `0x15008010`. |
| `game_322B0` | `0x004E00` | [detached_parts_and_actor_matrices.c](../../../src/game/detached_parts_and_actor_matrices.c) | 2 | `level_load` resets detached parts and allocates the two matrix buffers sized by the scene header. |
| `game_323B0` | `0x004F00` | [actor_attachment_reset.c](../../../src/game/actor_attachment_reset.c) | 2 | `level_load` calls `actor_attachments_reset` at `0x15007DD8`. |
| `game_323E0` | `0x004F30` | [model_resource_tables.c](../../../src/game/model_resource_tables.c) | 1 | `spawns_load_level` calls `model_reset_resource_tables` at `0x150169B0`. |
| `game_32490` | `0x004FE0` | [target_points.c](../../../src/game/target_points.c) | 1 | `effects_init_level` calls `target_points_load` at `0x1500E50C`. |
| `game_32720` | `0x005270` | [actor_cull_reset.c](../../../src/game/actor_cull_reset.c) | 1 | `game_start_at_level` calls `actor_reset_cull_candidates` at `0x15007AC0`. |
| `game_32740` | `0x005290` | [camera_setup.c](../../../src/game/camera_setup.c) | 3 | `level_load` calls `cameras_init_level` at `0x15007EE0`. |
| `game_32F10` | `0x005A60` | [level_camera_callbacks.c](../../../src/game/level_camera_callbacks.c) | 1 | `camera_init` calls `camera_run_level_init`, which dispatches through `gLevelCameraInitCallbacks` at `0x80082B40`. |
| `game_32F60` | `0x005AB0` | [camera_init_cog_land_and_windmill.c](../../../src/game/camera_init_cog_land_and_windmill.c) | 2 | Camera initializer rows 1, 2 (`0x80082B44`, `0x80082B48`). |
| `game_32FB0` | `0x005B00` | [camera_init_dog_fish.c](../../../src/game/camera_init_dog_fish.c) | 1 | Camera initializer row 3 (`0x80082B4C`). |
| `game_32FC0` | `0x005B10` | [camera_init_tank_factory.c](../../../src/game/camera_init_tank_factory.c) | 1 | Camera initializer row 4 (`0x80082B50`). |
| `game_33000` | `0x005B50` | [camera_init_barn_outside.c](../../../src/game/camera_init_barn_outside.c) | 1 | Camera initializer row 5 (`0x80082B54`). |
| `game_33010` | `0x005B60` | [camera_init_dino_arena.c](../../../src/game/camera_init_dino_arena.c) | 1 | Camera initializer row 6 (`0x80082B58`). |
| `game_33020` | `0x005B70` | [camera_init_barn_inside.c](../../../src/game/camera_init_barn_inside.c) | 1 | Camera initializer row 7 (`0x80082B5C`). |
| `game_33080` | `0x005BD0` | [camera_init_heist.c](../../../src/game/camera_init_heist.c) | 1 | Camera initializer row 8 (`0x80082B60`). |
| `game_330E0` | `0x005C30` | [camera_init_tunnels.c](../../../src/game/camera_init_tunnels.c) | 1 | Camera initializer row 9 (`0x80082B64`). |
| `game_33130` | `0x005C80` | [camera_init_tank_and_canyon.c](../../../src/game/camera_init_tank_and_canyon.c) | 2 | Camera initializer rows 10, 11 (`0x80082B68`, `0x80082B6C`). |
| `game_331B0` | `0x005D00` | [camera_init_war.c](../../../src/game/camera_init_war.c) | 1 | Camera initializer row 12 (`0x80082B70`). |
| `game_33210` | `0x005D60` | [camera_init_poo_cabin_and_warboss.c](../../../src/game/camera_init_poo_cabin_and_warboss.c) | 2 | Camera initializer rows 13, 14 (`0x80082B74`, `0x80082B78`). |
| `game_33260` | `0x005DB0` | [camera_init_arena.c](../../../src/game/camera_init_arena.c) | 1 | Camera initializer row 15 (`0x80082B7C`). |
| `game_332E0` | `0x005E30` | [camera_init_volcano_race.c](../../../src/game/camera_init_volcano_race.c) | 1 | Camera initializer row 16 (`0x80082B80`). |
| `game_33320` | `0x005E70` | [camera_init_training_and_distance_reset.c](../../../src/game/camera_init_training_and_distance_reset.c) | 2 | Camera initializer rows 17, 18 (`0x80082B84`, `0x80082B88`). |
| `game_33390` | `0x005EE0` | [camera_init_distance_2_angle_1.c](../../../src/game/camera_init_distance_2_angle_1.c) | 1 | Camera initializer row 19 (`0x80082B8C`). |
| `game_333D0` | `0x005F20` | [camera_init_distance_3_angle_1.c](../../../src/game/camera_init_distance_3_angle_1.c) | 1 | Camera initializer row 20 (`0x80082B90`). |
| `game_33410` | `0x005F60` | [camera_init_u_bend.c](../../../src/game/camera_init_u_bend.c) | 1 | Camera initializer row 21 (`0x80082B94`). |
| `game_33450` | `0x005FA0` | [camera_init_horror_intro.c](../../../src/game/camera_init_horror_intro.c) | 1 | Camera initializer row 22 (`0x80082B98`). |
| `game_33460` | `0x005FB0` | [camera_init_raptor.c](../../../src/game/camera_init_raptor.c) | 1 | Camera initializer row 23 (`0x80082B9C`). |
| `game_334C0` | `0x006010` | [camera_init_safe_and_nursery.c](../../../src/game/camera_init_safe_and_nursery.c) | 2 | Camera initializer rows 24, 25 (`0x80082BA0`, `0x80082BA4`). |
| `game_33620` | `0x006170` | [camera_init_presets_0_and_2.c](../../../src/game/camera_init_presets_0_and_2.c) | 1 | Camera initializer row 26 (`0x80082BA8`). |
| `game_33660` | `0x0061B0` | [controller_init.c](../../../src/game/controller_init.c) | 2 | `game_main` calls `serial_init` at `0x150078D8`. |
| `game_34ED0` | `0x007A20` | [game_bss_clear.c](../../../src/game/game_bss_clear.c) | 1 | `game_main` calls `game_clear_bss` at `0x15007858`. |
| `game_34F20` | `0x007A70` | [level_start.c](../../../src/game/level_start.c) | 6 | `game_main` enters `game_start_at_level`. This unit loads the level, clears transient pointers and starts pending cutscenes. |
| `game_357F0` | `0x008340` | [zone_sampling.c](../../../src/game/zone_sampling.c) | 1 | `zone_spawn_from_nine_models` calls `zone_sample_xz_and_heights` at `0x1500C428`. |
| `game_35CF0` | `0x008840` | [ground_fire_reset.c](../../../src/game/ground_fire_reset.c) | 1 | `level_load` calls `ground_fire_sweeps_reset` at `0x15007C48`. |
| `game_35D20` | `0x008870` | [effect_reset_callbacks.c](../../../src/game/effect_reset_callbacks.c) | 2 | `level_load` calls `effect_lists_reset` at `0x15007EB0`. |
| `game_35E80` | `0x0089D0` | [particle_emitter_reset.c](../../../src/game/particle_emitter_reset.c) | 1 | The word at `0x80082BD0` points to `particle_emitter_reset_elapsed_steps`. |
| `game_35EC0` | `0x008A10` | [debris_and_fade_reset.c](../../../src/game/debris_and_fade_reset.c) | 2 | `level_reset_effect_state` calls `debris_reset_targets` at `0x1500E5D0`. |
| `game_36040` | `0x008B90` | [buga_ground_init.c](../../../src/game/buga_ground_init.c) | 2 | `effects_init_level` calls `buga_ground_effects_init` at `0x1500E52C`. |
| `game_360A0` | `0x008BF0` | [spray_emitter_diameter.c](../../../src/game/spray_emitter_diameter.c) | 1 | The word at `0x80082F24` points to `spray_emitter_create_across_diameter`. |
| `game_36280` | `0x008DD0` | [model_morph_reset.c](../../../src/game/model_morph_reset.c) | 1 | `level_load` calls `model_morph_cache_reset` at `0x15007FC4`. |
| `game_362B0` | `0x008E00` | [wave_surface_banks.c](../../../src/game/wave_surface_banks.c) | 2 | `level_w5_bank_entrance_init` calls `wave_surface_reset` at `0x15011368`. |
| `game_36600` | `0x009150` | [flare_init.c](../../../src/game/flare_init.c) | 1 | `level_load` calls `flares_init` at `0x15007FB0`. |
| `game_36680` | `0x0091D0` | [zone_lights_and_ground_sprites.c](../../../src/game/zone_lights_and_ground_sprites.c) | 82 | `zones_setup_lights` selects the light and ambient effects. The remaining routines scatter, place and reset ground sprites. |
| `game_39690` | `0x00C1E0` | [flock_reset.c](../../../src/game/flock_reset.c) | 1 | `level_load` calls `creature_flock_reset` at `0x15008000`. |
| `game_39750` | `0x00C2A0` | [zone_model_and_sprite_spawns.c](../../../src/game/zone_model_and_sprite_spawns.c) | 7 | Zone callbacks choose models, beams and bobbing sprites. `level_load` resets the resource list. |
| `game_3B920` | `0x00E470` | [level_effect_setup.c](../../../src/game/level_effect_setup.c) | 1 | `level_load` calls `effects_init_level`, which uses the scene initializer table at `0x80082D90`. |
| `game_3BA70` | `0x00E5C0` | [level_effect_defaults.c](../../../src/game/level_effect_defaults.c) | 6 | `effects_init_level` resets effect state here. The same unit sets detail and initializes Training, the Windmill and Bee Cavern. |
| `game_3BFD0` | `0x00EB20` | [level_init_barn_inside.c](../../../src/game/level_init_barn_inside.c) | 1 | Row 3 of `gLevelInitCallbacks` points at this empty entry. The Barn Inside scene header selects that row. |
| `game_3BFE0` | `0x00EB30` | [level_init_barn_outside.c](../../../src/game/level_init_barn_outside.c) | 2 | Level initializer row 4 (`0x80082DA0`). |
| `game_3C230` | `0x00ED80` | [level_init_barn_arena.c](../../../src/game/level_init_barn_arena.c) | 3 | `actor_start_effect_random_sparks` calls `actor_spark_bursts_create` at `0x1514DC44`. |
| `game_3C3D0` | `0x00EF20` | [level_init_bronto_cavern.c](../../../src/game/level_init_bronto_cavern.c) | 1 | Level initializer row 5 (`0x80082DA4`). |
| `game_3C6C0` | `0x00F210` | [level_init_bronto_throat.c](../../../src/game/level_init_bronto_throat.c) | 1 | Level initializer row 34 (`0x80082E18`). |
| `game_3C740` | `0x00F290` | [level_init_dog_fish.c](../../../src/game/level_init_dog_fish.c) | 3 | Level initializer row 8 (`0x80082DB0`). |
| `game_3CE80` | `0x00F9D0` | [level_init_cog_land.c](../../../src/game/level_init_cog_land.c) | 2 | Level initializer row 11 (`0x80082DBC`). |
| `game_3D2E0` | `0x00FE30` | [level_init_dino_arena.c](../../../src/game/level_init_dino_arena.c) | 3 | Level initializer row 12 (`0x80082DC0`). |
| `game_3D5C0` | `0x010110` | [level_init_poo_cabin.c](../../../src/game/level_init_poo_cabin.c) | 1 | Level initializer row 19 (`0x80082DDC`). |
| `game_3D6F0` | `0x010240` | [level_init_volcano_race.c](../../../src/game/level_init_volcano_race.c) | 1 | Level initializer row 24 (`0x80082DF0`). |
| `game_3D770` | `0x0102C0` | [level_init_rock_solid.c](../../../src/game/level_init_rock_solid.c) | 1 | Level initializer row 27 (`0x80082DFC`). |
| `game_3D780` | `0x0102D0` | [level_init_poo_boss_and_u_bend.c](../../../src/game/level_init_poo_boss_and_u_bend.c) | 2 | Level initializer rows 30, 32 (`0x80082E08`, `0x80082E10`). |
| `game_3D9A0` | `0x0104F0` | [level_init_harbour_and_boiler_room.c](../../../src/game/level_init_harbour_and_boiler_room.c) | 3 | The word at `0x80082DCC` points to `level_w2_harbour_init`. |
| `game_3DB30` | `0x010680` | [level_init_outside_molehole.c](../../../src/game/level_init_outside_molehole.c) | 1 | Level initializer row 6 (`0x80082DA8`). |
| `game_3DB50` | `0x0106A0` | [level_init_slot_7.c](../../../src/game/level_init_slot_7.c) | 1 | Row 7 of `gLevelInitCallbacks` at `0x80082DAC` selects this empty entry. The name records only the row. |
| `game_3DB60` | `0x0106B0` | [level_init_tank_factory.c](../../../src/game/level_init_tank_factory.c) | 1 | Level initializer row 10 (`0x80082DB8`). |
| `game_3DB80` | `0x0106D0` | [zone_green_vapor.c](../../../src/game/zone_green_vapor.c) | 1 | The word at `0x80082EF4` points to `zone_create_green_vapor_emitter`. |
| `game_3DC30` | `0x010780` | [level_init_warboss_canyon_and_machine_gun_nest.c](../../../src/game/level_init_warboss_canyon_and_machine_gun_nest.c) | 3 | Level initializer rows 18, 20, 22 (`0x80082DD8`, `0x80082DE0`, `0x80082DE8`). |
| `game_3DF10` | `0x010A60` | [level_init_lab.c](../../../src/game/level_init_lab.c) | 1 | Level initializer row 23 (`0x80082DEC`). |
| `game_3E460` | `0x010FB0` | [level_init_haunted_house.c](../../../src/game/level_init_haunted_house.c) | 1 | Level initializer row 33 (`0x80082E14`). |
| `game_3E5A0` | `0x0110F0` | [level_init_haunted_outhouse.c](../../../src/game/level_init_haunted_outhouse.c) | 1 | Level initializer row 35 (`0x80082E1C`). |
| `game_3E620` | `0x011170` | [level_init_horror_intro.c](../../../src/game/level_init_horror_intro.c) | 1 | Level initializer row 37 (`0x80082E24`). |
| `game_3E7E0` | `0x011330` | [level_init_lift_tunnel.c](../../../src/game/level_init_lift_tunnel.c) | 1 | Level initializer row 16 (`0x80082DD0`). |
| `game_3E810` | `0x011360` | [level_init_bank_entrance.c](../../../src/game/level_init_bank_entrance.c) | 1 | Level initializer row 31 (`0x80082E0C`). |
| `game_3E890` | `0x0113E0` | [level_init_throne_room.c](../../../src/game/level_init_throne_room.c) | 3 | Level initializer row 13 (`0x80082DC4`). |
| `game_3EFB0` | `0x011B00` | [level_init_frontend.c](../../../src/game/level_init_frontend.c) | 2 | Level initializer row 17 (`0x80082DD4`). |
| `game_3F0F0` | `0x011C40` | [level_init_heist.c](../../../src/game/level_init_heist.c) | 1 | Level initializer row 14 (`0x80082DC8`). |
| `game_3F120` | `0x011C70` | [level_init_beach_and_volcano_race.c](../../../src/game/level_init_beach_and_volcano_race.c) | 3 | The Beach and Volcano Race callbacks share this unit with the event-zone and actor sound reset. |
| `game_3F1F0` | `0x011D40` | [level_init_war.c](../../../src/game/level_init_war.c) | 2 | The word at `0x80082DF8` points to `level_wmp_main_war_init`. |
| `game_3F3D0` | `0x011F20` | [ambient_bright_red_flicker.c](../../../src/game/ambient_bright_red_flicker.c) | 1 | The word at `0x80082D6C` points to `zone_ambient_start_bright_red_flicker`. |
| `game_3F450` | `0x011FA0` | [ambient_dim_red_flicker.c](../../../src/game/ambient_dim_red_flicker.c) | 1 | The word at `0x80082D74` points to `zone_ambient_start_dim_red_flicker`. |
| `game_3F4D0` | `0x012020` | [zone_smoke_vent.c](../../../src/game/zone_smoke_vent.c) | 1 | The word at `0x8008F9A0` points to `zone_create_smoke_vent_scatter`. |
| `game_3F560` | `0x0120B0` | [switched_light_and_body_drip.c](../../../src/game/switched_light_and_body_drip.c) | 2 | The ambient light and body drip starters are separate callbacks. They share one reviewed file. |
| `game_3F670` | `0x0121C0` | [spark_light_model.c](../../../src/game/spark_light_model.c) | 1 | `zone_light_start_sparks_with_model` calls `spark_light_create_model` at `0x15009800`. |
| `game_3F820` | `0x012370` | [projection_footsteps_and_sparks.c](../../../src/game/projection_footsteps_and_sparks.c) | 3 | `effects_init_level`, `level_reset_effect_state` and the Barn Arena initializer call the projection, footstep and wall-spark routines respectively. |
| `game_3FBD0` | `0x012720` | [level_default_liquid.c](../../../src/game/level_default_liquid.c) | 1 | `effects_init_level` calls `level_default_liquid_kind` at `0x1500E4E4`. |
| `game_3FC20` | `0x012770` | [level_effect_reset_hook.c](../../../src/game/level_effect_reset_hook.c) | 1 | `level_reset_effect_state` calls this empty hook. Its caller establishes the phase. |
| `game_3FC30` | `0x012780` | [vertex_effect_reset.c](../../../src/game/vertex_effect_reset.c) | 1 | `level_load` calls `vertex_effects_reset` at `0x15007DB8`. |
| `game_3FC60` | `0x0127B0` | [level_vertex_colors.c](../../../src/game/level_vertex_colors.c) | 3 | `effects_init_level` calls `level_colors_init` at `0x1500E514`. |
| `game_40440` | `0x012F90` | [shared_model_reset.c](../../../src/game/shared_model_reset.c) | 1 | `level_load` calls `shared_model_reset` at `0x15007DA0`. |
| `game_40490` | `0x012FE0` | [zone_effect_setup.c](../../../src/game/zone_effect_setup.c) | 32 | `zones_run_init` dispatches by object type through the table at `0x80082E30`. The callbacks set up emitters, beams, ropes and zone state. |
| `game_42DC0` | `0x015910` | [text_level_reset.c](../../../src/game/text_level_reset.c) | 1 | `level_load` calls `text_reset_level_state` at `0x15007FE4`. |
| `game_42DD0` | `0x015920` | [font_loading.c](../../../src/game/font_loading.c) | 2 | `game_main` calls `font_load` at `0x150078F0`. |
| `game_43330` | `0x015E80` | [display_list_allocation.c](../../../src/game/display_list_allocation.c) | 1 | `level_load` calls `display_list_alloc` at `0x15007D6C`. |
| `game_433F0` | `0x015F40` | [multiplayer_view_layouts.c](../../../src/game/multiplayer_view_layouts.c) | 2 | `game_start_at_level` calls `multiplayer_update_flag` at `0x15007AE8`. |
| `game_43620` | `0x016170` | [mp3_playback_init.c](../../../src/game/mp3_playback_init.c) | 1 | `mp3_init_playback` clears `g_Mp3Vars`, allocates the stream state on the audio heap and sets the initial volume and pan. |
| `game_43760` | `0x0162B0` | [actor_reset.c](../../../src/game/actor_reset.c) | 1 | `level_load` calls `actors_reset` at `0x15007D74`. |
| `game_43820` | `0x016370` | [player_size_reset.c](../../../src/game/player_size_reset.c) | 1 | `level_load` calls `players_reset_size` at `0x15007EE8`. |
| `game_43880` | `0x0163D0` | [zone_pillars.c](../../../src/game/zone_pillars.c) | 1 | `level_load` calls `zones_load_pillars` at `0x15007F64`. |
| `game_439B0` | `0x016500` | [action_dialogue_setup.c](../../../src/game/action_dialogue_setup.c) | 2 | `level_load` calls `action_dialogue_reset` at `0x15007D88`. |
| `game_43B20` | `0x016670` | [respawn_points_and_idle_reset.c](../../../src/game/respawn_points_and_idle_reset.c) | 3 | `level_load` resets idle requests and loads respawn points. Level changes clear those points. |
| `game_43D00` | `0x016850` | [spawn_data.c](../../../src/game/spawn_data.c) | 3 | `level_load` calls `spawns_load_level` at `0x15007ED0`. |
| `game_447B0` | `0x017300` | [player_and_scene_setup.c](../../../src/game/player_and_scene_setup.c) | 5 | `game_start_at_level` initializes player state. `level_load` also loads and rebases the scene groups here. |
| `game_44A90` | `0x0175E0` | [hud_reset.c](../../../src/game/hud_reset.c) | 2 | `game_start_at_level` calls `player_reset_health_display` at `0x15007AF0`. |
| `game_44C40` | `0x017790` | [task_and_zone_setup.c](../../../src/game/task_and_zone_setup.c) | 6 | `game_start_at_level` calls `tasks_init`. The level loader calls `task_start_level_scripts` and `zones_load`. |
| `game_45880` | `0x0183D0` | [visibility_row_index.c](../../../src/game/visibility_row_index.c) · [assembly](../../../src/game/visibility_row_index.s) | 2 | `visibility_load_level` calls `visibility_index_rows`. It builds the decode tree and records the start of each compressed row. |
| `game_45B80` | `0x0186D0` | [game_main_loop.c](../../../src/game/game_main_loop.c) | 16 | `game_main` calls `game_run_level`, which coordinates updates, view passes, HUD drawing and frame timing. |
| `game_476D0` | `0x01A220` | [view_render_setup.c](../../../src/game/view_render_setup.c) | 11 | `level_load` calls `views_init` at `0x15007D98`. |
| `game_487D0` | `0x01B320` | [view_light_direction.c](../../../src/game/view_light_direction.c) | 2 | `camera_process_commands` calls `view_update_light_direction` at `0x15129750`. |
| `game_48B10` | `0x01B660` | [actor_vertex_colors.c](../../../src/game/actor_vertex_colors.c) | 1 | `actors_scroll_textures` calls `actor_apply_vertex_color_ramps` at `0x15061F58`. |
| `game_48FD0` | `0x01BB20` | [controller_rumble_and_saves.c](../../../src/game/controller_rumble_and_saves.c) | 8 | The controller read loop shares the serial interface with rumble commands and `save_process_request`. |
| `game_49BE0` | `0x01C730` | [level_change_request.c](../../../src/game/level_change_request.c) | 1 | `player_lose_life` calls `level_request_change` at `0x1507D610`. |

## Cutscenes, drawing, collision and math

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_71240` | `0x043D90` | [matrix_transforms.c](../../../src/game/matrix_transforms.c) | 6 | `air_gauge_draw` uses the fixed transform. `actor_apply_joint_chain` scales and translates, and `actor_face_joint_to_camera` uses the look-at transform. |

## Effects, overlays and level callbacks

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_FD1D0` | `0x0CFD20` | [captions.c](../../../src/game/captions.c) | 15 | `cutscene_handle_playback_event` selects subtitle, typed and white captions. The draw table starts at `0x800888A0`. |

## Multiplayer, rendering and level callbacks

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_130CB0` | `0x103800` | [actor_event_sounds.c](../../../src/game/actor_event_sounds.c) | 5 | `event_play_sound` starts the actor variant. The camera selects one of two update callbacks. The other entries reset and advance cooldowns. |

## Effect dispatch and animation

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_13D350` | `0x10FEA0` | [sky_render.c](../../../src/game/sky_render.c) | 12 | `view_draw_level` calls the sky dispatcher. The five draw callbacks start at `0x800891D8`. The tiled draw uses the face table at `0x800A2DA0`. |

## Effects, menus and match setup

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_1DF510` | `0x1B2060` | [reins.c](../../../src/game/reins.c) | 9 | `actor_start_effect_reins` calls `reins_create`. The controller switches between the held and loose rope sets using the offsets at `0x800AA320`. |
| `game_205C90` | `0x1D87E0` | [rumble_effects.c](../../../src/game/rumble_effects.c) | 11 | `level_load` destroys active rumble effects. The callback at `0x8008FCC0` updates the effect from its position. |
