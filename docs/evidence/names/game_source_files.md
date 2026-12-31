# GAME source file names

[Names and their evidence](README.md) · [Source-unit workflow](../../decompilation-workflow.md#rename-reviewed-game-files)

- [Level setup and frame loop](#level-setup-and-frame-loop)
- [Cutscenes, drawing, collision and math](#cutscenes-drawing-collision-and-math)
- [Actors, players and paths](#actors-players-and-paths)
- [Rendering, tasks and events](#rendering-tasks-and-events)
- [Maintained assembly](#maintained-assembly)
- [Effects, overlays and level callbacks](#effects-overlays-and-level-callbacks)
- [Race, combat and cutscene callbacks](#race-combat-and-cutscene-callbacks)
- [Multiplayer, rendering and level callbacks](#multiplayer-rendering-and-level-callbacks)
- [Character effects and trails](#character-effects-and-trails)
- [Overlays, saves and menus](#overlays-saves-and-menus)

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
| `game_49D10` | `0x01C860` | [level_after_scenery_hook.c](../../../src/game/level_after_scenery_hook.c) | 1 | `level_update` calls `level_after_scenery_noop` at `0x150192B8`. |
| `game_49D20` | `0x01C870` | [actor_after_visibility_hook.c](../../../src/game/actor_after_visibility_hook.c) | 1 | `level_update_actors` calls `actor_after_visibility_noop` at `0x15018E18`. |
| `game_49D30` | `0x01C880` | [cutscene_tracks.c](../../../src/game/cutscene_tracks.c) | 57 | Cutscene start, skip and end manage the path cache, track actors and enabled objects. This unit also begins with display list submission and microcode loading. |
| `game_50D20` | `0x023870` | [cutscene_spawn_binding.c](../../../src/game/cutscene_spawn_binding.c) | 1 | The callback at `0x80084100` finds the spawn index and binds its actor to track 5 for level 11, scene 2. |
| `game_50D80` | `0x0238D0` | [cutscene_events.c](../../../src/game/cutscene_events.c) | 11 | `cutscene_start` calls `cutscene_after_path_measure_noop` at `0x1501D9FC`. |
| `game_58F80` | `0x02BAD0` | [actor_draw_and_pose.c](../../../src/game/actor_draw_and_pose.c) | 38 | The scene pass calls `actor_draw_all`. The same unit builds poses, converts matrices, tracks tint and visibility, and applies platform motion. |
| `game_5D2C0` | `0x02FE10` | [actor_attachments.c](../../../src/game/actor_attachments.c) | 40 | `attachment_create` and `attachment_destroy` bracket placement, matrix resolution and draw. The update table begins at `0x800841C0` with an unused slot. |
| `game_61490` | `0x033FE0` | [actor_joint_commands.c](../../../src/game/actor_joint_commands.c) | 5 | `actor_build_joint_matrices` calls `actor_build_joint_commands` at `0x1502DD84`. |
| `game_61950` | `0x0344A0` | [actor_joint_adjustments.c](../../../src/game/actor_joint_adjustments.c) | 5 | `actor_build_joint_commands` calls `model_append_paired_angles` at `0x150340EC`. |
| `game_61D10` | `0x034860` | [model_joint_offsets.c](../../../src/game/model_joint_offsets.c) | 2 | `actor_build_joint_commands` calls `actor_append_model_joint_angles` at `0x15034198`. |
| `game_623D0` | `0x034F20` | [actor_reflections.c](../../../src/game/actor_reflections.c) | 8 | `level_update` calls `actor_reflections_reset` at `0x15019168`. |
| `game_637C0` | `0x036310` | [camera_facing_joint.c](../../../src/game/camera_facing_joint.c) | 1 | `actor_adjust_joint_matrices` calls `actor_face_joint_to_camera` at `0x150346C8`. |
| `game_63A20` | `0x036570` | [slingshot_bands.c](../../../src/game/slingshot_bands.c) | 2 | `actor_draw_all` calls `slingshot_draw_bands` at `0x1502BCAC`. |
| `game_68C70` | `0x03B7C0` | [actor_joint_chains.c](../../../src/game/actor_joint_chains.c) | 5 | `actor_update_pose_flags` calls `actor_check_chain_suppression` at `0x150627E0`. |
| `game_6A3D0` | `0x03CF20` | [model_resources.c](../../../src/game/model_resources.c) | 15 | `actor_build_joint_matrices` loads bank 01 resources. The unit also relocates display lists, shares animation routes and manages flat textures. |
| `game_6B280` | `0x03DDD0` | [target_point_removal.c](../../../src/game/target_point_removal.c) | 1 | `scene_group_remove_by_member` calls `target_point_remove` at `0x1508EF00`. |
| `game_6B320` | `0x03DE70` | [detached_parts.c](../../../src/game/detached_parts.c) | 23 | `actor_script_detach_parts` invokes the part system. It captures transforms and integrates and bounces detached parts. Two empty entries retain their address names. |
| `game_6C960` | `0x03F4B0` | [attached_models.c](../../../src/game/attached_models.c) | 4 | `attachment_update_all` calls `attached_model_build_matrices` at `0x150309EC`. |
| `game_6CCB0` | `0x03F800` | [visibility_culling.c](../../../src/game/visibility_culling.c) | 3 | `placed_object_update_visibility` calls `visibility_cull_point_xz` at `0x15112C38`. |
| `game_6CEA0` | `0x03F9F0` | [task_list.c](../../../src/game/task_list.c) | 3 | `game_start_at_level` calls `task_list_reset_motion` at `0x15007A8C`. |
| `game_6E240` | `0x040D90` | [framebuffer_squares.c](../../../src/game/framebuffer_squares.c) | 4 | The solid and outline routines write both color buffers and clear depth for the square. The same file ends with a fixed spin delay. |
| `game_6E770` | `0x0412C0` | [font8x12.c](../../../src/game/font8x12.c) | 4 | `font8x12_draw_text` advances by 8 per character. The 80-character index and glyph texture share the data range starting at `0x800848D0`. |
| `game_6EA90` | `0x0415E0` | [text_layout_and_draw.c](../../../src/game/text_layout_and_draw.c) | 4 | `hud_draw_queued_layouts` calls `text_draw` at `0x15043644`. |
| `game_70200` | `0x042D50` | [hud_layouts_and_ring_buffer.c](../../../src/game/hud_layouts_and_ring_buffer.c) | 16 | The main loop initializes HUD layouts. Queued draws share the file with the ring buffer read, skip and write operations. |
| `game_71240` | `0x043D90` | [matrix_transforms.c](../../../src/game/matrix_transforms.c) | 6 | `air_gauge_draw` uses the fixed transform. `actor_apply_joint_chain` scales and translates, and `actor_face_joint_to_camera` uses the look-at transform. |
| `game_71770` | `0x0442C0` | [matrix_local_translation.c](../../../src/game/matrix_local_translation.c) | 1 | `placed_objects_build_draw_matrices` calls `matrix_translate_local` at `0x151134A8`. |
| `game_71820` | `0x044370` | [collision_queries_and_triggers.c](../../../src/game/collision_queries_and_triggers.c) | 43 | Actor and level triangle tests, ground and ceiling searches and trigger callbacks share this unit with four look-at view matrix builders. |
| `game_75810` | `0x048360` | [clamped_inverse_trig.c](../../../src/game/clamped_inverse_trig.c) | 2 | `math_atan2` calls `math_acos_clamped` at `0x15048544`. |
| `game_75950` | `0x0484A0` | [math_atan2.c](../../../src/game/math_atan2.c) | 1 | `camera_update_pitch` calls `math_atan2` at `0x1512529C`. |
| `game_75A90` | `0x0485E0` | [fixed_inverse_trig.c](../../../src/game/fixed_inverse_trig.c) | 3 | `math_acos_clamped` calls `math_acos_fixed` at `0x150483C8`. |
| `game_75BD0` | `0x048720` | [degree_angles.c](../../../src/game/degree_angles.c) | 2 | `camera_update_blend` calls `math_lerp_degrees` at `0x151282C4`. |
| `game_75C90` | `0x0487E0` | [asin_lookup.c](../../../src/game/asin_lookup.c) | 3 | `matrix_decompose` calls `math_asin_lookup` at `0x1503E774`. |
| `game_75E60` | `0x0489B0` | [byte_angles.c](../../../src/game/byte_angles.c) | 4 | `actors_scroll_textures` calls `math_cos_byte` at `0x15061F1C`. |
| `game_75FC0` | `0x048B10` | [vector_math.c](../../../src/game/vector_math.c) | 10 | Vector arithmetic, normalization and direction queries accompany rigid matrix inversion and inverse sine. |
| `game_76710` | `0x049260` | [collision_triangle_bounds.c](../../../src/game/collision_triangle_bounds.c) | 3 | `collision_tree_write_triangles` calls `collision_box_rejects_triangle` at `0x150021A0`. |
| `game_768F0` | `0x049440` | [matrix_depth_test.c](../../../src/game/matrix_depth_test.c) | 1 | `actor_run_script_movement` calls `matrix_depth_in_bounds` at `0x150577FC`. |
| `game_76A60` | `0x0495B0` | [math_springs.c](../../../src/game/math_springs.c) | 2 | `camera_update_aim_mode` calls `math_spring_to_target` at `0x151234A4`. |
| `game_76C90` | `0x0497E0` | [catmull_rom.c](../../../src/game/catmull_rom.c) | 2 | `cutscene_update_paths` calls `math_catmull_rom` at `0x1501F358`. |
| `game_76E50` | `0x0499A0` | [affine_inverse.c](../../../src/game/affine_inverse.c) | 1 | `detached_part_capture_transform` calls `matrix_invert_affine` at `0x1503E490`. |
| `game_770F0` | `0x049C40` | [quaternion_math.c](../../../src/game/quaternion_math.c) | 4 | `actor_look_update_joint` calls `quaternion_align_sign` at `0x150397C8`. |
| `game_778B0` | `0x04A400` | [math_pow.c](../../../src/game/math_pow.c) | 1 | `math_pow` handles integer powers by multiplication or division and fractional powers through `math_natural_log` and `math_exp`. |
| `game_77A90` | `0x04A5E0` | [math_tan.c](../../../src/game/math_tan.c) | 1 | `math_tan` divides `sinf` by `cosf` of the same angle. |

## Actors, players and paths

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_7F710` | `0x052260` | [player_lift_and_actor_motion.c](../../../src/game/player_lift_and_actor_motion.c) | 6 | `player_update` reaches the lift and water helpers. Adjacent state callbacks handle actor removal, travel pitch and root offset. |
| `game_7FA40` | `0x052590` | [actor_scripted_movement.c](../../../src/game/actor_scripted_movement.c) | 1 | `tank_update` calls `actor_update_scripted_movement` at `0x150EDD84`. |
| `game_7FC10` | `0x052760` | [actor_flight_motion.c](../../../src/game/actor_flight_motion.c) | 2 | `actor_update_scripted_flight` calls `actor_update_turn_roll` at `0x150B17A4`. |
| `game_803A0` | `0x052EF0` | [actor_catch_and_launch.c](../../../src/game/actor_catch_and_launch.c) | 4 | The carrier catches and launches its owner, sets the passenger script and refreshes pose and immunity. |
| `game_808E0` | `0x053430` | [actor_death.c](../../../src/game/actor_death.c) | 3 | `cutscene_handle_control_event` calls `actor_die` at `0x15024E2C`. |
| `game_80B80` | `0x0536D0` | [actor_death_and_projectiles.c](../../../src/game/actor_death_and_projectiles.c) | 20 | `actor_die` enters the death effect state. The file also updates thrown objects, projectile hits, scripted models and sinking or shrinking deaths. |
| `game_90840` | `0x063390` | [player_aim_and_actions.c](../../../src/game/player_aim_and_actions.c) | 19 | `event_command_actor` equips action 9. This file traces the view aim, processes shots and dispatches context actions. |
| `game_97AA0` | `0x06A5F0` | [projectile_effect_callbacks.c](../../../src/game/projectile_effect_callbacks.c) | 10 | `gProjectileEffectCallbacks` at `0x80086110` selects debris, impact, light and trail routines using the projectile segment. |
| `game_97F90` | `0x06AAE0` | [projectile_effect_dispatch.c](../../../src/game/projectile_effect_dispatch.c) | 6 | `thrown_object_create` uses `actor_dispatch_projectile_effect`. This unit owns the callback array and the actor hit, missile and trail entries. |
| `game_981E0` | `0x06AD30` | [actor_animation_events.c](../../../src/game/actor_animation_events.c) | 330 | `actor_run_animation_events` dispatches actor events. Animation ends, effect callbacks and impact handlers including those used by `actor_apply_hit` are grouped here. |
| `game_A9260` | `0x07BDB0` | [animation_step.c](../../../src/game/animation_step.c) | 3 | `attached_model_build_matrices` calls `animation_advance` at `0x1503F588`. |
| `game_A9D90` | `0x07C8E0` | [player_death_and_respawn.c](../../../src/game/player_death_and_respawn.c) | 18 | `actor_event_finish_death` reaches the death sequence. Respawn uses a checkpoint and cutscene. Part visibility and the camera look point also live here. |
| `game_AC030` | `0x07EB80` | [player_idle.c](../../../src/game/player_idle.c) | 16 | `player_update` calls `player_update_idle_state`. A sequence history and candidate filter control which idle animation plays. |
| `game_AD6B0` | `0x080200` | [lip_sync.c](../../../src/game/lip_sync.c) | 4 | `level_load` calls `lip_sync_reset` at `0x15007FD4`. |
| `game_AD9B0` | `0x080500` | [context_action_dialogue.c](../../../src/game/context_action_dialogue.c) | 11 | `zone_check_actor` calls `player_set_context_action` at `0x150A1C10`. |
| `game_AE1D0` | `0x080D20` | [actor_hit_spheres.c](../../../src/game/actor_hit_spheres.c) | 4 | `shot_cast_ray` calls `shot_intersect_joint_spheres` at `0x15081A38`. |
| `game_AEB40` | `0x081690` | [actor_spawning_and_shots.c](../../../src/game/actor_spawning_and_shots.c) | 31 | `shot_cast_ray` tests actor ellipsoids and applies part damage. Spawn records lead to actor allocation, model assignment and representation resources. |
| `game_B21B0` | `0x084D00` | [actor_animation_model.c](../../../src/game/actor_animation_model.c) | 1 | `actor_assign_model` calls `actor_get_animation_model_representative` at `0x1508389C`. |
| `game_B2220` | `0x084D70` | [respawn_points_and_stats.c](../../../src/game/respawn_points_and_stats.c) | 7 | `respawn_play_cutscene` selects a point. This unit places the player there and reads or writes player stats. |
| `game_B4080` | `0x086BD0` | [path_racing_and_bots.c](../../../src/game/path_racing_and_bots.c) | 68 | Path nodes and links feed race progress and camera tracking. Bot ranking, sight, targeting and match items share the unit with script commands and scene groups. |
| `game_BC430` | `0x08EF80` | [vector_rotate_about_point.c](../../../src/game/vector_rotate_about_point.c) | 1 | `camera_update_sway` calls `vector_rotate_about_point` at `0x15125824`. |

## Rendering, tasks and events

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_C1D70` | `0x0948C0` | [vertex_slots_and_texture_rotation.c](../../../src/game/vertex_slots_and_texture_rotation.c) | 4 | `actors_scroll_model_texture` uses the vertex slot helpers. `texture_rotate_coordinates` rotates the texture coordinates. |
| `game_C2350` | `0x094EA0` | [sprite_drawing.c](../../../src/game/sprite_drawing.c) | 16 | `sprite_draw_begin` and `sprite_draw_end` bracket texture lookup, projection, screen rectangles and tiled image drawing. |
| `game_C3E20` | `0x096970` | [camera_point_views.c](../../../src/game/camera_point_views.c) | 7 | `task_start_level_list` calls `camera_point_views_clear` at `0x1509B4D4`. |
| `game_C8950` | `0x09B4A0` | [task_scripts.c](../../../src/game/task_scripts.c) | 17 | `task_start_level_scripts` enters the task list. The unit manages script storage and execution, done bits and checkpoint saves. |
| `game_C98F0` | `0x09C440` | [event_cutscene.c](../../../src/game/event_cutscene.c) | 3 | The word at `0x800884D4` points to `event_command_cutscene`. |
| `game_C9EC0` | `0x09CA10` | [chapter_tasks.c](../../../src/game/chapter_tasks.c) | 15 | The task list reads names and checks dependencies. The chapter routines load, find and free tasks and propagate completion. |
| `game_CB1C0` | `0x09DD10` | [event_swarm.c](../../../src/game/event_swarm.c) | 8 | The swarm create, destroy, command and query callbacks share the unit with four short native entries. |
| `game_CB3D0` | `0x09DF20` | [event_match_and_spring.c](../../../src/game/event_match_and_spring.c) | 4 | The word at `0x80088458` points to `event_init_spring`. |
| `game_CBAF0` | `0x09E640` | [event_voice.c](../../../src/game/event_voice.c) | 2 | The word at `0x800884E8` points to `event_command_voice`. |
| `game_CBBE0` | `0x09E730` | [event_music.c](../../../src/game/event_music.c) | 2 | The word at `0x800884F8` points to `event_command_music`. |
| `game_CBDB0` | `0x09E900` | [event_placed_object.c](../../../src/game/event_placed_object.c) | 2 | The word at `0x800884DC` points to `event_command_placed_object`. |
| `game_CC4A0` | `0x09EFF0` | [event_sound.c](../../../src/game/event_sound.c) | 13 | The entry at `0x80088438` points to `event_play_sound`. The command, query and stop handlers share actor, zone, object and panning variants. |
| `game_CCCB0` | `0x09F800` | [event_class_12.c](../../../src/game/event_class_12.c) | 2 | The class 12 query returns zero. The command calls `game_raise_syscall` and returns zero. |
| `game_CCD00` | `0x09F850` | [event_task.c](../../../src/game/event_task.c) | 2 | The word at `0x800884E4` points to `task_command`. |
| `game_CD5A0` | `0x0A00F0` | [event_counters.c](../../../src/game/event_counters.c) | 5 | `tasks_init` calls `event_counters_reset` at `0x15017818`. |
| `game_CD860` | `0x0A03B0` | [event_zone.c](../../../src/game/event_zone.c) | 2 | The word at `0x800884E0` points to `event_command_zone`. |
| `game_CDE80` | `0x0A09D0` | [zone_triggers.c](../../../src/game/zone_triggers.c) | 26 | `level_update_actors` calls `zone_update_all`. Actor, camera, plane and point tests select warps, sound and effects. |
| `game_D0960` | `0x0A34B0` | [zone_cylinder_intersection.c](../../../src/game/zone_cylinder_intersection.c) | 2 | `tank_factory_test_shot_segment` calls `zone_test_cylinder_segment` at `0x150EB504`. |

## Maintained assembly

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_D0F20` | `0x0A3A70` | [collision_surfaces.c](../../../src/game/collision_surfaces.c) · [assembly](../../../src/game/collision_surfaces.s) | 6 | The ceiling and ground queries call surface searches for level geometry, placed objects and actors. They share vertex construction and triangle height. |
| `game_D2570` | `0x0A50C0` | [visibility_triangle_filter.c](../../../src/game/visibility_triangle_filter.c) · [assembly](../../../src/game/visibility_triangle_filter.s) | 5 | `placed_object_draw` calls `visibility_filter_tri1_commands` at `0x15113BD4`. |
| `game_D3040` | `0x0A5B90` | [shadow_receivers.c](../../../src/game/shadow_receivers.c) · [assembly](../../../src/game/shadow_receivers.s) | 3 | `shadow_collect_level_receivers` calls `shadow_emit_level_receivers` at `0x15186758`. |
| `game_D36C0` | `0x0A6210` | [view_box_and_visibility.c](../../../src/game/view_box_and_visibility.c) · [assembly](../../../src/game/view_box_and_visibility.s) | 5 | `sky_draw_face_tiles` calls the box test. This assembly also lists objects at XZ and decodes a visibility row. |
| `game_D3D10` | `0x0A6860` | [upright_sprite_draw.c](../../../src/game/upright_sprite_draw.c) · [assembly](../../../src/game/upright_sprite_draw.s) | 1 | The word at `0x8008B788` points to `upright_sprite_draw`. |
| `game_D4450` | `0x0A6FA0` | [vertex_waves.c](../../../src/game/vertex_waves.c) · [assembly](../../../src/game/vertex_waves.s) | 6 | `vertex_effects_update` calls `vertex_wave_heights_per_vertex` at `0x15177C00`. |
| `game_D4C20` | `0x0A7770` | [memory_fill_bytes.c](../../../src/game/memory_fill_bytes.c) · [assembly](../../../src/game/memory_fill_bytes.s) | 1 | The maintained routine stores the low byte of the value, increments the destination and repeats while the decremented count is nonzero. |
| `game_D4C40` | `0x0A7790` | [matrix_to_fixed.c](../../../src/game/matrix_to_fixed.c) · [assembly](../../../src/game/matrix_to_fixed.s) | 1 | `matrix_build_fixed_scaled` calls `matrix_to_fixed` at `0x151425E8`. |
| `game_D4E10` | `0x0A7960` | [matrix_points_and_multiply.c](../../../src/game/matrix_points_and_multiply.c) · [assembly](../../../src/game/matrix_points_and_multiply.s) | 4 | `light_effect_follow_placed_object` calls `matrix_transform_point` at `0x15160740`. |
| `game_D5030` | `0x0A7B80` | [matrix_identity_fixed.c](../../../src/game/matrix_identity_fixed.c) · [assembly](../../../src/game/matrix_identity_fixed.s) | 1 | `mesh_effect_set_identity` calls `matrix_identity_fixed` at `0x1513B98C`. |
| `game_D5070` | `0x0A7BC0` | [matrix_identity.c](../../../src/game/matrix_identity.c) · [assembly](../../../src/game/matrix_identity.s) | 1 | `placed_objects_init` calls `matrix_identity` at `0x15004600`. |
| `game_D50C0` | `0x0A7C10` | [matrix_scale_fixed.c](../../../src/game/matrix_scale_fixed.c) · [assembly](../../../src/game/matrix_scale_fixed.s) | 1 | The maintained routine writes the three scale factors on the diagonal of a 64-byte matrix with separate integer and fraction halves. |
| `game_D51B0` | `0x0A7D00` | [matrix_translate_fixed.c](../../../src/game/matrix_translate_fixed.c) · [assembly](../../../src/game/matrix_translate_fixed.s) | 1 | `timer_draw` calls `matrix_translate_fixed` at `0x15093AD8`. |
| `game_D5250` | `0x0A7DA0` | [matrix_translate.c](../../../src/game/matrix_translate.c) · [assembly](../../../src/game/matrix_translate.s) | 1 | `zone_compute_bounds` calls `matrix_translate` at `0x15018018`. |
| `game_D52A0` | `0x0A7DF0` | [matrix_rotate_fixed.c](../../../src/game/matrix_rotate_fixed.c) · [assembly](../../../src/game/matrix_rotate_fixed.s) | 1 | `camera_build_view_matrix` calls `matrix_rotate_fixed` at `0x1512C970`. |
| `game_D5500` | `0x0A8050` | [matrix_rotate.c](../../../src/game/matrix_rotate.c) · [assembly](../../../src/game/matrix_rotate.s) | 1 | `light_effect_follow_placed_object` calls `matrix_rotate` at `0x151606C8`. |
| `game_D5650` | `0x0A81A0` | [animation_joint_matrices.c](../../../src/game/animation_joint_matrices.c) · [assembly](../../../src/game/animation_joint_matrices.s) | 5 | `actor_build_joint_matrices` calls this assembly. It copies parent transforms, finishes joints and converts the matrix array. The trailing sine table and format strings stay in the same text section. |
| `game_D7920` | `0x0AA470` | [collision_box_face_outcode.c](../../../src/game/collision_box_face_outcode.c) · [assembly](../../../src/game/collision_box_face_outcode.s) | 1 | `collision_box_segment_outcode` calls `collision_box_face_outcode` at `0x150AA668`. |
| `game_D7980` | `0x0AA4D0` | [collision_box_and_triangle_tests.c](../../../src/game/collision_box_and_triangle_tests.c) · [assembly](../../../src/game/collision_box_and_triangle_tests.s) | 7 | `actor_push_out_of_triangles` calls `collision_box_rejects_loaded_triangle` at `0x150ABA00`. |
| `game_D86A0` | `0x0AB1F0` | [actor_triangle_push_and_ledge.c](../../../src/game/actor_triangle_push_and_ledge.c) · [assembly](../../../src/game/actor_triangle_push_and_ledge.s) | 3 | `actor_collide_with_triangles` calls `actor_push_out_of_triangles` at `0x1504446C`. |
| `game_D9E70` | `0x0AC9C0` | [collision_raycast.c](../../../src/game/collision_raycast.c) · [assembly](../../../src/game/collision_raycast.s) | 2 | `blood_create_hit` calls `collision_cast_ray` at `0x151374F8`. |
| `game_DAC20` | `0x0AD770` | [game_raise_syscall.c](../../../src/game/game_raise_syscall.c) · [assembly](../../../src/game/game_raise_syscall.s) | 1 | `level_load_header` calls `game_raise_syscall` at `0x15003024`. |
| `game_DAC30` | `0x0AD780` | [math_sin_cos.c](../../../src/game/math_sin_cos.c) · [assembly](../../../src/game/math_sin_cos.s) | 2 | `matrix_rotate` calls `math_cos` at `0x150A808C`. |
| `game_DAD60` | `0x0AD8B0` | [vector_cross.c](../../../src/game/vector_cross.c) · [assembly](../../../src/game/vector_cross.s) | 1 | `camera_update_distance` calls `vector_cross` at `0x151240B8`. |
| `game_DADB0` | `0x0AD900` | [vector_dot_and_magnitude.c](../../../src/game/vector_dot_and_magnitude.c) · [assembly](../../../src/game/vector_dot_and_magnitude.s) | 2 | `level_w5_bank_camera_update` calls `vector_dot` at `0x150F6BA4`. |
| `game_DAE10` | `0x0AD960` | [approximate_distance.c](../../../src/game/approximate_distance.c) · [assembly](../../../src/game/approximate_distance.s) | 1 | `zone_burst_player` calls `math_approximate_distance` at `0x1515FCE8`. |
| `game_DAE50` | `0x0AD9A0` | [random_and_approximate_length.c](../../../src/game/random_and_approximate_length.c) · [assembly](../../../src/game/random_and_approximate_length.s) | 4 | The assembly estimates length and provides random integer, fraction and seed routines. `zones_queue_reflections` uses the length helper. |
| `game_DAFA0` | `0x0ADAF0` | [event_script_interpreter.c](../../../src/game/event_script_interpreter.c) · [assembly](../../../src/game/event_script_interpreter.s) | 2 | `task_start` runs the script interpreter. Its six dispatch tables of internal assembly labels start at `0x800885C0` and total 284 bytes before padding. |

## Effects, overlays and level callbacks

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_DB750` | `0x0AE2A0` | [model_sway_and_beam_billboard.c](../../../src/game/model_sway_and_beam_billboard.c) | 3 | The word at `0x800898DC` points to `model_effect_sway_rotation_xz`. |
| `game_DBA60` | `0x0AE5B0` | [windmill_camera_and_death_drips.c](../../../src/game/windmill_camera_and_death_drips.c) | 8 | `actor_create_death_effect` calls `actor_create_death_drips` at `0x1507D8C4`. |
| `game_DC360` | `0x0AEEB0` | [trail_ring_burst.c](../../../src/game/trail_ring_burst.c) | 2 | `actor_callback_trail_ring_burst` calls `actor_create_trail_ring_burst` at `0x1506F190`. |
| `game_DC6B0` | `0x0AF200` | [windmill_and_cutscene_effects.c](../../../src/game/windmill_and_cutscene_effects.c) | 18 | The windmill update and contact test share the unit with ground vapor, grayscale, joint emitters, model trails and cutscene sparks. |
| `game_DDB60` | `0x0B06B0` | [actor_thrown_pieces.c](../../../src/game/actor_thrown_pieces.c) | 1 | `actor_impact_throw_pieces` calls `actor_emit_thrown_pieces` at `0x15194E90`. |
| `game_DDF10` | `0x0B0A60` | [transport_spray.c](../../../src/game/transport_spray.c) | 5 | The word at `0x8008AB3C` points to `actor_start_effect_transport_spray`. |
| `game_DE5A0` | `0x0B10F0` | [actor_special_movement.c](../../../src/game/actor_special_movement.c) | 5 | The state table selects water pull, banked path, scripted flight, swinging carrier and dripping pickup updates. |
| `game_DF260` | `0x0B1DB0` | [grayscale_from_green.c](../../../src/game/grayscale_from_green.c) · [assembly](../../../src/game/grayscale_from_green.s) | 1 | `colour_framebuffer_grayscale_from_green` calls `colour_copy_green_to_rgb` at `0x150AF7AC`. |
| `game_DF2D0` | `0x0B1E20` | [windmill_smoke_and_barn_camera.c](../../../src/game/windmill_smoke_and_barn_camera.c) | 4 | The exploded windmill and barn arena camera callbacks flank the smoke vent emitter and update. |
| `game_DF930` | `0x0B2480` | [haybot_ground_effects.c](../../../src/game/haybot_ground_effects.c) | 3 | `cutscene_handle_playback_event` calls `haybot_ground_effect` at `0x15027368`. |
| `game_E0F60` | `0x0B3AB0` | [joint_25_impact.c](../../../src/game/joint_25_impact.c) | 2 | `actor_callback_joint_25_impact` calls `actor_create_joint_25_impact` at `0x1506FCB0`. |
| `game_E1280` | `0x0B3DD0` | [pipe_stream.c](../../../src/game/pipe_stream.c) | 10 | `event_dispatch_effect_native_4` calls `pipe_stream_stop_all` at `0x1509D854`. |
| `game_E2880` | `0x0B53D0` | [actor_electric_shock.c](../../../src/game/actor_electric_shock.c) | 6 | `event_create_effect` calls `actor_electric_shock_create` at `0x1509D524`. |
| `game_E2DA0` | `0x0B58F0` | [model_4b_facing.c](../../../src/game/model_4b_facing.c) | 1 | `actor_build_joint_commands` calls `model_4b_append_facing_angle` at `0x15034100`. |
| `game_E2E00` | `0x0B5950` | [spark_trail_bursts.c](../../../src/game/spark_trail_bursts.c) | 6 | `actor_callback_large_spark_trail_burst` calls `spark_trail_burst_create_large` at `0x150716D4`. |
| `game_E35C0` | `0x0B6110` | [electric_ring.c](../../../src/game/electric_ring.c) | 1 | The word at `0x8008A600` points to `electric_ring_update`. |
| `game_E3900` | `0x0B6450` | [arc_stream_light_and_shot_effects.c](../../../src/game/arc_stream_light_and_shot_effects.c) | 4 | The arc teardown, cutscene pipe stream, texture-based light range and shot spark flash are distinct callbacks in this unit. |
| `game_E3C90` | `0x0B67E0` | [camera_update_barn_inside.c](../../../src/game/camera_update_barn_inside.c) | 1 | `gLevelCameraUpdateCallbacks[7]` at `0x8008968C` selects `level_w1_barn_inside_camera_update`. |
| `game_E4070` | `0x0B6BC0` | [barn_overlay.c](../../../src/game/barn_overlay.c) | 17 | The barn level update shares overlay row, banner and panel movement with the sliding marker effect created by `cutscene_handle_control_event`. |
| `game_E4FF0` | `0x0B7B40` | [model_0d_death_burst.c](../../../src/game/model_0d_death_burst.c) | 4 | `actor_create_death_effect` calls `actor_death_model_0d_burst` at `0x1507DA90`. |
| `game_E5E90` | `0x0B89E0` | [model_0d_debris_hits.c](../../../src/game/model_0d_debris_hits.c) | 2 | The word at `0x80089938` points to `model_0d_debris_hit_ground`. |
| `game_E6A10` | `0x0B9560` | [beam_quad_and_debris_callbacks.c](../../../src/game/beam_quad_and_debris_callbacks.c) | 6 | Beam motion and fade, quad fade, debris tracking, model orientation and drip placement share this callback file. |
| `game_E7380` | `0x0B9ED0` | [wall_mark_and_spray.c](../../../src/game/wall_mark_and_spray.c) | 4 | `actor_update_ground` reaches the wall mark and spray. Quad and beam fade callbacks share the unit. |
| `game_E7970` | `0x0BA4C0` | [actor_debris_burst.c](../../../src/game/actor_debris_burst.c) | 3 | `actor_callback_debris_burst` calls `actor_debris_burst_create` at `0x1506F044`. |
| `game_E7DE0` | `0x0BA930` | [hay_covered_haybot_ground.c](../../../src/game/hay_covered_haybot_ground.c) | 3 | `cutscene_handle_playback_event` calls `hay_covered_haybot_ground_effect` at `0x15028A54`. |
| `game_E8090` | `0x0BABE0` | [heavy_footstep.c](../../../src/game/heavy_footstep.c) | 2 | `actor_callback_heavy_footstep_0` calls `actor_create_heavy_footstep` at `0x1506F134`. |
| `game_E8710` | `0x0BB260` | [heavy_footstep_dust.c](../../../src/game/heavy_footstep_dust.c) | 4 | The word at `0x80089768` points to `heavy_footstep_dust_update`. |
| `game_E8BB0` | `0x0BB700` | [camera_update_barn_outside.c](../../../src/game/camera_update_barn_outside.c) | 1 | `gLevelCameraUpdateCallbacks[5]` at `0x80089684` selects `level_w1_barn_outside_camera_update`. |
| `game_E8C10` | `0x0BB760` | [shed_pieces_and_edge_trails.c](../../../src/game/shed_pieces_and_edge_trails.c) | 9 | Actor callbacks shed parts ahead and aside. The model `0x20` burst, zone explosions and edge trails share their file. |
| `game_EB020` | `0x0BDB70` | [actor_aim_mount.c](../../../src/game/actor_aim_mount.c) | 1 | The word at `0x800860A4` points to `actor_update_aim_mount`. |
| `game_EBD00` | `0x0BE850` | [camera_update_bull_paddock.c](../../../src/game/camera_update_bull_paddock.c) | 1 | `gLevelCameraUpdateCallbacks[18]` at `0x800896B8` selects `level_w1_bull_paddock_camera_update`. |
| `game_EBE60` | `0x0BE9B0` | [bugger_lugs_ground_decal.c](../../../src/game/bugger_lugs_ground_decal.c) | 3 | The word at `0x8008A0A8` points to `bugger_lugs_select_ground_effect`. |
| `game_EC0E0` | `0x0BEC30` | [cow_ground_decal.c](../../../src/game/cow_ground_decal.c) | 3 | The word at `0x8008A0AC` points to `cow_select_ground_effect`. |
| `game_EC360` | `0x0BEEB0` | [camera_update_bronto_cavern.c](../../../src/game/camera_update_bronto_cavern.c) | 1 | `gLevelCameraUpdateCallbacks[27]` at `0x800896DC` selects `level_w1_bronto_cavern_camera_update`. |
| `game_EC420` | `0x0BEF70` | [bronto_cavern_and_impact_debris.c](../../../src/game/bronto_cavern_and_impact_debris.c) | 10 | The Bronto Cavern update accompanies mesh motion, lift and scroll callbacks, mirrored emitters and splitting impact debris. |
| `game_EDE60` | `0x0C09B0` | [ground_sprite_emitter.c](../../../src/game/ground_sprite_emitter.c) | 7 | `actor_start_effect_type_25` calls `ground_sprite_emitter_create` at `0x1514F61C`. |
| `game_EE710` | `0x0C1260` | [heavy_step_effect.c](../../../src/game/heavy_step_effect.c) | 1 | `actor_callback_heavy_step_left` calls `heavy_step_effect_create` at `0x1506F0D8`. |
| `game_EEB10` | `0x0C1660` | [projectile_trail_arc.c](../../../src/game/projectile_trail_arc.c) | 1 | `actor_update_spinning_projectile` calls `projectile_emit_trail_arc` at `0x150C3BD4`. |
| `game_EEB70` | `0x0C16C0` | [texture_10_arc_trail.c](../../../src/game/texture_10_arc_trail.c) | 2 | The word at `0x8008AA08` points to `arc_point_texture_10_trail`. |
| `game_EEE70` | `0x0C19C0` | [rock_ground_effects.c](../../../src/game/rock_ground_effects.c) | 4 | The word at `0x8008A088` points to `rock_select_ground_effect`. |
| `game_EF410` | `0x0C1F60` | [cutscene_sprays_and_projectile_effects.c](../../../src/game/cutscene_sprays_and_projectile_effects.c) | 18 | The cutscene playback handler reaches spray and blood trail effects. Flame emitters, timed attachments, rolling and spinning projectile updates follow. |
| `game_F15D0` | `0x0C4120` | [actor_fuse_effect.c](../../../src/game/actor_fuse_effect.c) | 6 | `actor_start_effect_fuse` calls `actor_fuse_effect_create` at `0x1514F578`. |
| `game_F20A0` | `0x0C4BF0` | [camera_update_dog_fish.c](../../../src/game/camera_update_dog_fish.c) | 1 | `gLevelCameraUpdateCallbacks[3]` at `0x8008967C` selects `level_w1_dog_fish_camera_update`. |
| `game_F21D0` | `0x0C4D20` | [spin_wave_and_dog_fish_quads.c](../../../src/game/spin_wave_and_dog_fish_quads.c) | 3 | Placed object callbacks spin and scroll the bound texture. The Dog Fish callback destroys animated quads. |
| `game_F2730` | `0x0C5280` | [dog_fish_life_pickup.c](../../../src/game/dog_fish_life_pickup.c) | 3 | The word at `0x8008ADB8` points to `dog_fish_life_pickup_update`. |
| `game_F2820` | `0x0C5370` | [tether_lines.c](../../../src/game/tether_lines.c) | 15 | `actor_start_effect_tether_line` calls `tether_line_create`. Lines follow actors or joints and support draw, disable, detachment and release. |
| `game_F3270` | `0x0C5DC0` | [actor_mark_8_and_drips_4.c](../../../src/game/actor_mark_8_and_drips_4.c) | 10 | The mark 8 callbacks request, update and detach the mark. The drips 4 group creates, updates and frees the bubble emitter. |
| `game_F3BA0` | `0x0C66F0` | [actor_mark_9_and_drips_5.c](../../../src/game/actor_mark_9_and_drips_5.c) | 10 | The mark 9 callbacks request, update and detach the mark. The separate drips 5 group handles the associated emitter lifecycle. |
| `game_F44D0` | `0x0C7020` | [mist_sprays.c](../../../src/game/mist_sprays.c) | 2 | `cutscene_handle_playback_event` calls `actor_create_paired_mist_sprays` at `0x150283CC`. |
| `game_F4800` | `0x0C7350` | [camera_update_dog_fish_nursery.c](../../../src/game/camera_update_dog_fish_nursery.c) | 1 | `gLevelCameraUpdateCallbacks[10]` at `0x80089698` selects `level_w1_dog_fish_nursery_part1_camera_update`. |
| `game_F4890` | `0x0C73E0` | [attachment_light_brightness.c](../../../src/game/attachment_light_brightness.c) | 1 | `gAttachmentCallbacks[8]` at `0x800841E0` selects `attachment_update_light_brightness`. |
| `game_F4B20` | `0x0C7670` | [spark_alpha_and_model_identity.c](../../../src/game/spark_alpha_and_model_identity.c) | 2 | One callback derives spark model alpha from the light. The other initializes a model effect matrix to identity. |
| `game_F4C20` | `0x0C7770` | [camera_update_cog_land.c](../../../src/game/camera_update_cog_land.c) | 1 | `gLevelCameraUpdateCallbacks[1]` at `0x80089674` selects `level_w1_cog_land_camera_update`. |
| `game_F4D20` | `0x0C7870` | [cog_land_gears.c](../../../src/game/cog_land_gears.c) | 7 | The word at `0x80088DD4` points to `placed_object_update_cog_drive`. |
| `game_F52B0` | `0x0C7E00` | [camera_update_dino_arena.c](../../../src/game/camera_update_dino_arena.c) | 1 | `gLevelCameraUpdateCallbacks[6]` at `0x80089688` selects `level_w1_dino_arena_camera_update`. |
| `game_F5800` | `0x0C8350` | [dino_arena_texture_swings.c](../../../src/game/dino_arena_texture_swings.c) | 4 | `cutscene_handle_control_event` calls `texture_swings_set_target` at `0x15025BE4`. |
| `game_F5BE0` | `0x0C8730` | [attachment_throw_sprite.c](../../../src/game/attachment_throw_sprite.c) | 1 | `gAttachmentCallbacks[10]` at `0x800841E8` selects `attachment_throw_sprite`. |
| `game_F5D80` | `0x0C88D0` | [impact_ring_and_stomp.c](../../../src/game/impact_ring_and_stomp.c) | 14 | `actor_create_ground_impact` uses the ring. The same unit handles actor hits, fragments, stomp dust and fading quads. |
| `game_F8590` | `0x0CB0E0` | [buga_ground_effects.c](../../../src/game/buga_ground_effects.c) | 10 | The word at `0x8008A098` points to `buga_select_ground_effect`. |
| `game_F9430` | `0x0CBF80` | [actor_ground_impact.c](../../../src/game/actor_ground_impact.c) | 6 | `actor_callback_ground_impact_0` calls `actor_create_ground_impact` at `0x1506FF94`. |
| `game_FA240` | `0x0CCD90` | [dust_color_by_z.c](../../../src/game/dust_color_by_z.c) | 1 | `impact_ring_draw` calls `dust_get_color_at_z` at `0x150C92E8`. |
| `game_FA360` | `0x0CCEB0` | [fading_beam_and_arena_particles.c](../../../src/game/fading_beam_and_arena_particles.c) | 5 | `fading_beam_emit` creates the beam. The adjacent Dino Arena helpers emit particles and set the rate. |
| `game_FB060` | `0x0CDBB0` | [buga_ground_burst.c](../../../src/game/buga_ground_burst.c) | 3 | `cutscene_emit_actor_burst` calls `buga_emit_ground_burst` at `0x15171C80`. |
| `game_FB600` | `0x0CE150` | [actor_mosaic.c](../../../src/game/actor_mosaic.c) | 4 | `cutscene_handle_playback_event` calls `actor_create_mosaic_filter` at `0x1502745C`. |
| `game_FBBF0` | `0x0CE740` | [rideable_actor.c](../../../src/game/rideable_actor.c) | 1 | The word at `0x80086090` points to `actor_update_rideable`. |
| `game_FC3C0` | `0x0CEF10` | [camera_update_inside_safe.c](../../../src/game/camera_update_inside_safe.c) | 1 | `gLevelCameraUpdateCallbacks[13]` at `0x800896A4` selects `level_w1_inside_safe_camera_update`. |
| `game_FC410` | `0x0CEF60` | [level_update_inside_safe.c](../../../src/game/level_update_inside_safe.c) | 1 | `gLevelUpdateCallbacks[6]` at `0x8008CD1C` selects `level_w1_inside_safe_update`. |
| `game_FC4F0` | `0x0CF040` | [event_angle_offset.c](../../../src/game/event_angle_offset.c) | 1 | `event_query_match_and_spring` calls `event_offset_angle_degrees` at `0x1509E40C`. |
| `game_FC530` | `0x0CF080` | [camera_update_poo_cabin.c](../../../src/game/camera_update_poo_cabin.c) | 1 | `gLevelCameraUpdateCallbacks[16]` at `0x800896B0` selects `level_w1_poo_cabin_camera_update`. |
| `game_FC550` | `0x0CF0A0` | [placed_object_pair_fd_fe.c](../../../src/game/placed_object_pair_fd_fe.c) | 1 | The word at `0x80088EDC` points to `placed_object_activate_pair_fd_fe`. |
| `game_FC5F0` | `0x0CF140` | [actor_body_drops.c](../../../src/game/actor_body_drops.c) | 2 | The word at `0x8008A5D0` points to `actor_body_drops_update`. |
| `game_FC9E0` | `0x0CF530` | [poo_boss_and_cutscene_markers.c](../../../src/game/poo_boss_and_cutscene_markers.c) | 7 | The boss update scrolls two tiles for the draw. Adjacent routines update ground vapor and move hopping cutscene markers. |
| `game_FD110` | `0x0CFC60` | [cutscene_marker_particle.c](../../../src/game/cutscene_marker_particle.c) | 1 | The word at `0x8008ACFC` points to `cutscene_marker_particle_update`. |
| `game_FD1D0` | `0x0CFD20` | [captions.c](../../../src/game/captions.c) | 15 | `cutscene_handle_playback_event` selects subtitle, typed and white captions. The draw table starts at `0x800888A0`. |
| `game_FDB00` | `0x0D0650` | [camera_update_training.c](../../../src/game/camera_update_training.c) | 1 | `gLevelCameraUpdateCallbacks[22]` at `0x800896C8` selects `level_w1_training_camera_update`. |
| `game_FDBE0` | `0x0D0730` | [level_update_training.c](../../../src/game/level_update_training.c) | 1 | `gLevelUpdateCallbacks[14]` at `0x8008CD3C` selects `level_w1_training_update`. |
| `game_FDD70` | `0x0D08C0` | [camera_update_u_bend.c](../../../src/game/camera_update_u_bend.c) | 1 | `gLevelCameraUpdateCallbacks[30]` at `0x800896E8` selects `level_w1_u_bend_camera_update`. |
| `game_FE340` | `0x0D0E90` | [u_bend_and_split_spray.c](../../../src/game/u_bend_and_split_spray.c) | 4 | The U-Bend update shares its file with the split-half spray that `player_split_in_two` starts. |
| `game_FE850` | `0x0D13A0` | [split_half_and_raptor_nest.c](../../../src/game/split_half_and_raptor_nest.c) | 4 | The split-half actor state shares the unit with Raptor Nest pre- and post-update hooks and a dim red ambient flicker. |
| `game_FE9E0` | `0x0D1530` | [camera_update_volcano_race.c](../../../src/game/camera_update_volcano_race.c) | 1 | `gLevelCameraUpdateCallbacks[20]` at `0x800896C0` selects `level_volcano_race_camera_update`. |
| `game_FECC0` | `0x0D1810` | [sky_gradient.c](../../../src/game/sky_gradient.c) | 1 | The word at `0x800891E0` points to `sky_draw_gradient`. |
| `game_FEFF0` | `0x0D1B40` | [red_flicker_and_rock_solid_camera.c](../../../src/game/red_flicker_and_rock_solid_camera.c) | 2 | The bright red ambient flicker and the Rock Solid camera update occupy adjacent entries in this unit. |
| `game_FF0E0` | `0x0D1C30` | [rotating_lights.c](../../../src/game/rotating_lights.c) | 5 | The word at `0x8008A5A0` points to `rotating_lights_update`. |
| `game_FF5C0` | `0x0D2110` | [strobe_light_effect.c](../../../src/game/strobe_light_effect.c) | 7 | The word at `0x8008A5A4` points to `strobe_light_update`. |
| `game_FF900` | `0x0D2450` | [ambient_color_cycle.c](../../../src/game/ambient_color_cycle.c) | 1 | The word at `0x8008A59C` points to `ambient_color_cycle_update`. |
| `game_FFBA0` | `0x0D26F0` | [beam_fan.c](../../../src/game/beam_fan.c) | 6 | The word at `0x8008A5AC` points to `beam_fan_emitter_update`. |
| `game_100810` | `0x0D3360` | [attachment_trail.c](../../../src/game/attachment_trail.c) | 12 | `attachment_apply_actor_effects` creates the trail. This unit samples and trims endpoints, draws, emits sparks and updates sound. |
| `game_1028F0` | `0x0D5440` | [ground_spray_and_fragments.c](../../../src/game/ground_spray_and_fragments.c) | 11 | The attachment effect creates a ground spray. The remainder handles fragmentation, expansion, particle spread, glow and a view flash. |
| `game_103BE0` | `0x0D6730` | [volcano_race_burst.c](../../../src/game/volcano_race_burst.c) | 6 | `volcano_race_create_sway_contact_effects` calls `actor_create_volcano_race_burst` at `0x151D699C`. |
| `game_1045D0` | `0x0D7120` | [particle_explosions.c](../../../src/game/particle_explosions.c) | 2 | `shot_apply_hit` calls `explosion_create_with_particle_spread` at `0x150824BC`. |
| `game_1048D0` | `0x0D7420` | [flare_beam_stages.c](../../../src/game/flare_beam_stages.c) | 3 | The word at `0x8008A05C` points to `flare_beam_first_stage_event`. |

## Race, combat and cutscene callbacks

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_104AE0` | `0x0D7630` | [multiplayer_volcano_race.c](../../../src/game/multiplayer_volcano_race.c) | 4 | `level_draw` invokes the multiplayer race draw. The race update, item use and transport actor update share the file. |
| `game_105760` | `0x0D82B0` | [boiler_room_and_attachment_tiles.c](../../../src/game/boiler_room_and_attachment_tiles.c) | 3 | The boiler room update is in the level callback table. Attachment callbacks update the texture and ramp the tile offset. |
| `game_105A40` | `0x0D8590` | [joint_angle_scorch_and_lighting.c](../../../src/game/joint_angle_scorch_and_lighting.c) | 3 | The model `0x2B` joint helper, death scorch and smoke effect and joint light expression test occupy this unit. |
| `game_105D90` | `0x0D88E0` | [big_big_guy_ground_effects.c](../../../src/game/big_big_guy_ground_effects.c) | 3 | The word at `0x8008A08C` points to `big_big_guy_select_ground_effect`. |
| `game_105FC0` | `0x0D8B10` | [aimed_stream.c](../../../src/game/aimed_stream.c) | 16 | `player_dispatch_context_action` creates the aimed stream. The file traces, emits and draws points, handles impact and stops sound. |
| `game_108320` | `0x0DAE70` | [cutscene_rings.c](../../../src/game/cutscene_rings.c) | 4 | `cutscene_handle_playback_event` calls `cutscene_create_joint_ring` at `0x15029610`. |
| `game_108AE0` | `0x0DB630` | [cutscene_track_ring.c](../../../src/game/cutscene_track_ring.c) | 2 | The word at `0x80089D88` points to `cutscene_track_ring_update_alpha`. |
| `game_108E90` | `0x0DB9E0` | [cutscene_flame_jet.c](../../../src/game/cutscene_flame_jet.c) | 2 | `cutscene_handle_playback_event` calls `cutscene_create_flame_jet` at `0x15029774`. |
| `game_109220` | `0x0DBD70` | [liquid_stream_update.c](../../../src/game/liquid_stream_update.c) | 2 | `player_dispatch_context_action` calls `liquid_stream_create` at `0x150666F4`. |
| `game_10A350` | `0x0DCEA0` | [liquid_stream_draw.c](../../../src/game/liquid_stream_draw.c) | 2 | The word at `0x8008A24C` points to `liquid_stream_emit`. |
| `game_10B380` | `0x0DDED0` | [boiler_lift_stream.c](../../../src/game/boiler_lift_stream.c) | 6 | The boiler lift schedules the stream. Its start, trail splats, quad fade and drop shrink share the file. |
| `game_10B7C0` | `0x0DE310` | [camera_update_canyon.c](../../../src/game/camera_update_canyon.c) | 1 | `gLevelCameraUpdateCallbacks[14]` at `0x800896A8` selects `level_w2_canyon_camera_update`. |
| `game_10B7D0` | `0x0DE320` | [canyon_rocket_and_objects.c](../../../src/game/canyon_rocket_and_objects.c) | 4 | Level update slot 11 is empty. The other entries handle a canyon rocket hit, pair rotating textures and bob placed objects. |
| `game_10BC70` | `0x0DE7C0` | [canyon_zone_beam.c](../../../src/game/canyon_zone_beam.c) | 3 | The word at `0x8008A660` points to `canyon_emit_zone_beam`. |
| `game_10C090` | `0x0DEBE0` | [canyon_lights.c](../../../src/game/canyon_lights.c) | 2 | `event_command_effect` calls `canyon_clear_light_pair` at `0x1509DBA4`. |
| `game_10C140` | `0x0DEC90` | [level_rain_and_timer.c](../../../src/game/level_rain_and_timer.c) | 1 | `gLevelUpdateCallbacks[4]` at `0x8008CD14` selects `level_update_rain_and_reset_timer`. |
| `game_10C170` | `0x0DECC0` | [explosion_aftermath.c](../../../src/game/explosion_aftermath.c) | 3 | `event_create_effect` calls `explosion_with_aftermath_create` at `0x1509D6C8`. |
| `game_10CCD0` | `0x0DF820` | [camera_update_harbour.c](../../../src/game/camera_update_harbour.c) | 1 | `gLevelCameraUpdateCallbacks[9]` at `0x80089694` selects `level_w2_harbour_camera_update`. |
| `game_10CD70` | `0x0DF8C0` | [level_update_harbour.c](../../../src/game/level_update_harbour.c) | 2 | `level_w2_harbour_draw` calls `harbour_texture_zone_disabled` at `0x150DFC20`. |
| `game_10D080` | `0x0DFBD0` | [harbour_draw_and_yaw.c](../../../src/game/harbour_draw_and_yaw.c) | 3 | `level_draw` calls the harbour draw. Adjacent entries update placed object yaw and set joint 1. |
| `game_10D280` | `0x0DFDD0` | [timed_tile_and_electrified_actor.c](../../../src/game/timed_tile_and_electrified_actor.c) | 3 | The timed attachment tile and the electrified actor update and event handlers are callback entries. |
| `game_10D7B0` | `0x0E0300` | [patch_drips_fade_and_flash.c](../../../src/game/patch_drips_fade_and_flash.c) | 5 | The cutscene command flashes joint 2. Other entries enable a patch mesh, create projectile drips, emit sparks and fade an object with distance. |
| `game_10DD20` | `0x0E0870` | [model_34_death_explosion.c](../../../src/game/model_34_death_explosion.c) | 1 | `actor_create_death_effect` calls `actor_death_model_34_explosion` at `0x1507DAFC`. |
| `game_10E090` | `0x0E0BE0` | [actor_pushed_movement.c](../../../src/game/actor_pushed_movement.c) | 1 | The word at `0x8008607C` points to `actor_update_pushed_movement`. |
| `game_10E240` | `0x0E0D90` | [camera_update_tunnels.c](../../../src/game/camera_update_tunnels.c) | 1 | `gLevelCameraUpdateCallbacks[12]` at `0x800896A0` selects `level_w2_tunnels_camera_update`. |
| `game_10E510` | `0x0E1060` | [placed_object_smoke.c](../../../src/game/placed_object_smoke.c) | 2 | `event_create_effect` calls `placed_object_smoke_emitter_create` at `0x1509D4C4`. |
| `game_10EA20` | `0x0E1570` | [shot_first_hit.c](../../../src/game/shot_first_hit.c) | 1 | `actor_event_fire_shot` calls `shot_hit_first_actor` at `0x15073030`. |
| `game_10ECB0` | `0x0E1800` | [camera_update_machine_gun_nest.c](../../../src/game/camera_update_machine_gun_nest.c) | 1 | `gLevelCameraUpdateCallbacks[33]` at `0x800896F4` selects `level_w2_machinegunnest_camera_update`. |
| `game_10ED10` | `0x0E1860` | [camera_update_outside_molehole.c](../../../src/game/camera_update_outside_molehole.c) | 1 | `gLevelCameraUpdateCallbacks[35]` at `0x800896FC` selects `level_w2_outside_molehole_camera_update`. |
| `game_10EF60` | `0x0E1AB0` | [shot_tracer.c](../../../src/game/shot_tracer.c) | 8 | `cutscene_handle_playback_event` calls `shot_tracer_create` at `0x15026EF8`. |
| `game_1104D0` | `0x0E3020` | [ground_fire_sweep.c](../../../src/game/ground_fire_sweep.c) | 10 | `event_create_effect` calls `ground_fire_sweep_between_points` at `0x1509D590`. |
| `game_1114C0` | `0x0E4010` | [bullet_end_and_beam_growth.c](../../../src/game/bullet_end_and_beam_growth.c) | 3 | Bullet end handlers apply an area attack or sweep impact. The final entry grows a beam at its X and Z rates. |
| `game_111670` | `0x0E41C0` | [camera_shot_impacts.c](../../../src/game/camera_shot_impacts.c) | 3 | `molehole_update_tracers` calls `shot_impacts_scatter_near_camera` at `0x150E5C04`. |
| `game_111A00` | `0x0E4550` | [shot_impact_particles.c](../../../src/game/shot_impact_particles.c) | 6 | `shot_impacts_sample_ground` calls `shot_impact_create` at `0x150E44C8`. |
| `game_112F90` | `0x0E5AE0` | [molehole_tracers.c](../../../src/game/molehole_tracers.c) | 1 | `level_w2_outside_molehole_update` calls `molehole_update_tracers` at `0x150EA8EC`. |
| `game_113480` | `0x0E5FD0` | [tracer_beam_create.c](../../../src/game/tracer_beam_create.c) | 1 | `tracer_stream_update` calls `tracer_beam_create` at `0x150E6D6C`. |
| `game_1136E0` | `0x0E6230` | [tracer_beam_vertices_and_impact.c](../../../src/game/tracer_beam_vertices_and_impact.c) | 4 | The word at `0x80089CF4` points to `tracer_beam_update`. |
| `game_113D60` | `0x0E68B0` | [tracer_streams_and_blasts.c](../../../src/game/tracer_streams_and_blasts.c) | 29 | Zone effects aim and update tracer streams. The file also creates screen impacts, scorch marks, smoke and distant blast dust and debris. |
| `game_116D40` | `0x0E9890` | [explosion_burst.c](../../../src/game/explosion_burst.c) | 2 | The word at `0x8008A58C` points to `explosion_emitter_update`. |
| `game_117490` | `0x0E9FE0` | [cutscene_bubble_spray.c](../../../src/game/cutscene_bubble_spray.c) | 3 | `cutscene_handle_playback_event` calls `cutscene_create_bubble_spray` at `0x15028148`. |
| `game_117940` | `0x0EA490` | [blood_spray_power.c](../../../src/game/blood_spray_power.c) | 1 | The word at `0x80089B64` points to `blood_spray_power_sine`. |
| `game_1179B0` | `0x0EA500` | [cutscene_bubble_drip.c](../../../src/game/cutscene_bubble_drip.c) | 2 | `cutscene_handle_playback_event` calls `cutscene_create_bubble_drip` at `0x150281BC`. |
| `game_117D90` | `0x0EA8E0` | [level_update_outside_molehole.c](../../../src/game/level_update_outside_molehole.c) | 3 | The level update slot selects Outside the Molehole. Object bullet hits and a state 3 spin callback are in the same unit. |
| `game_117FC0` | `0x0EAB10` | [moving_ground_light_emitter.c](../../../src/game/moving_ground_light_emitter.c) | 2 | The word at `0x8008A598` points to `moving_light_emitter_update`. |
| `game_118400` | `0x0EAF50` | [shc_soldier_ground_decal.c](../../../src/game/shc_soldier_ground_decal.c) | 3 | The word at `0x8008A0A0` points to `shc_soldier_select_ground_effect`. |
| `game_118670` | `0x0EB1C0` | [camera_update_tank_factory.c](../../../src/game/camera_update_tank_factory.c) | 1 | `gLevelCameraUpdateCallbacks[4]` at `0x80089680` selects `level_w2_tank_factory_camera_update`. |
| `game_1188E0` | `0x0EB430` | [tank_factory_shot_tests.c](../../../src/game/tank_factory_shot_tests.c) | 5 | `shot_apply_hit` tests a shot segment. The companion routines handle rocket steps, proximity tilt and target explosions. |
| `game_119370` | `0x0EBEC0` | [scattered_bullet.c](../../../src/game/scattered_bullet.c) | 3 | `actor_callback_fire_scattered_bullet_0` calls `actor_fire_scattered_bullet` at `0x1507077C`. |
| `game_119960` | `0x0EC4B0` | [camera_update_tank_tunnel.c](../../../src/game/camera_update_tank_tunnel.c) | 1 | `gLevelCameraUpdateCallbacks[32]` at `0x800896F0` selects `level_w2_tanktunnel_camera_update`. |
| `game_1199D0` | `0x0EC520` | [green_vapor_and_actor_tint.c](../../../src/game/green_vapor_and_actor_tint.c) | 7 | The vapor vent and emitter lead into tint creation, splash and update. The last function is the Warboss camera update. |
| `game_11C2B0` | `0x0EEE00` | [lightning_beam.c](../../../src/game/lightning_beam.c) | 5 | `actor_callback_fire_lightning_beam` calls `actor_fire_lightning_beam` at `0x150706AC`. |
| `game_11CC60` | `0x0EF7B0` | [lightning_beam_events.c](../../../src/game/lightning_beam_events.c) | 4 | The word at `0x80089F14` points to `lightning_beam_free_later`. |
| `game_11D030` | `0x0EFB80` | [lightning_beam_sparks_and_flare.c](../../../src/game/lightning_beam_sparks_and_flare.c) | 4 | `lightning_beam_create` calls `lightning_beam_flare_create` at `0x150EF330`. |
| `game_11D710` | `0x0F0260` | [lightning_bolt_release.c](../../../src/game/lightning_bolt_release.c) | 3 | The word at `0x8008F950` points to `lightning_beam_bolt_free_later_hook`. |
| `game_11D770` | `0x0F02C0` | [lightning_sparks_and_flare_release.c](../../../src/game/lightning_sparks_and_flare_release.c) | 5 | The word at `0x8008A708` points to `lightning_beam_sparks_free_later`. |
| `game_11D830` | `0x0F0380` | [lightning_beam_and_actor_glow.c](../../../src/game/lightning_beam_and_actor_glow.c) | 21 | Lightning cleanup, trails and events share the unit with side bullets, actor glow and mist, model `0x7B` updates and a model `0x4A` explosion. |
| `game_11F5A0` | `0x0F20F0` | [level_update_warboss.c](../../../src/game/level_update_warboss.c) | 1 | `gLevelUpdateCallbacks[25]` at `0x8008CD68` selects `level_w2_warboss_update`. |
| `game_11F6E0` | `0x0F2230` | [joint_19_spark_burst.c](../../../src/game/joint_19_spark_burst.c) | 1 | `actor_callback_joint_19_spark_burst` calls `actor_create_joint_19_spark_burst` at `0x15071D20`. |
| `game_11F780` | `0x0F22D0` | [experiment_ground_sparks.c](../../../src/game/experiment_ground_sparks.c) | 3 | The word at `0x8008A0A4` points to `experiment_select_ground_effect`. |
| `game_11F890` | `0x0F23E0` | [lab_swing.c](../../../src/game/lab_swing.c) | 4 | The word at `0x800898F0` points to `lab_model_update_swing`. |
| `game_11FB50` | `0x0F26A0` | [camera_update_haunted_house.c](../../../src/game/camera_update_haunted_house.c) | 2 | The Haunted House camera callback is paired with the zone disable helper. |
| `game_11FF10` | `0x0F2A60` | [haunted_house_and_target_rings.c](../../../src/game/haunted_house_and_target_rings.c) | 7 | The Haunted House update is followed by target ring creation, beam events, updates and vertex building. |
| `game_120860` | `0x0F33B0` | [haunted_house_visibility.c](../../../src/game/haunted_house_visibility.c) | 2 | `view_update_leaf` calls `haunted_house_update_leaf_visibility` at `0x1510FD04`. |
| `game_120950` | `0x0F34A0` | [flying_carrier.c](../../../src/game/flying_carrier.c) | 2 | The word at `0x80086068` points to `actor_update_flying_carrier`. |
| `game_1218A0` | `0x0F43F0` | [camera_update_horror_intro.c](../../../src/game/camera_update_horror_intro.c) | 1 | `gLevelCameraUpdateCallbacks[24]` at `0x800896D0` selects `level_w3_horror_intro_camera_update`. |
| `game_121A20` | `0x0F4570` | [drifting_models.c](../../../src/game/drifting_models.c) | 6 | `zone_drifting_model_emitter_update` calls `drifting_model_create` at `0x150FAC80`. |
| `game_122650` | `0x0F51A0` | [horror_intro_drift_requests.c](../../../src/game/horror_intro_drift_requests.c) | 3 | Zone requests for drifting models, their consumption and the Horror Intro level update share the file. |
| `game_122760` | `0x0F52B0` | [bank_entrance.c](../../../src/game/bank_entrance.c) | 2 | The word at `0x800896F8` points to `level_w5_bank_entrance_camera_update`. |
| `game_1227F0` | `0x0F5340` | [cutscene_tripwire_flags.c](../../../src/game/cutscene_tripwire_flags.c) | 1 | `cutscene_handle_control_event` calls the helper that clears tripwire zone flags. |
| `game_1228D0` | `0x0F5420` | [cutscene_throne_image.c](../../../src/game/cutscene_throne_image.c) | 1 | `cutscene_handle_control_event` calls `cutscene_create_throne_image` at `0x1502601C`. |
| `game_122A40` | `0x0F5590` | [throne_room_image_fade.c](../../../src/game/throne_room_image_fade.c) | 3 | The scale and fade callbacks for tiled images precede the Throne Room update. |
| `game_122B60` | `0x0F56B0` | [attachment_tiles_smoke_and_beam.c](../../../src/game/attachment_tiles_smoke_and_beam.c) | 9 | Attachment frame and tile callbacks precede joint 5 smoke creation and underside beam lifetime management. |
| `game_123870` | `0x0F63C0` | [underside_beam_event.c](../../../src/game/underside_beam_event.c) | 1 | The word at `0x8008A9A8` points to `underside_beam_event`. |
| `game_1238B0` | `0x0F6400` | [underside_beam_unlink.c](../../../src/game/underside_beam_unlink.c) | 1 | `underside_beam_child_free_later` calls `underside_beam_unlink` at `0x150F642C`. |
| `game_1238D0` | `0x0F6420` | [underside_and_flare_beam_release.c](../../../src/game/underside_and_flare_beam_release.c) | 4 | Two entries release an underside beam child. The other entries cover the flare release hook and deferred release of set 16. |
| `game_123960` | `0x0F64B0` | [flare_release_and_joint_arcs.c](../../../src/game/flare_release_and_joint_arcs.c) | 3 | The flare beam set 16 release shares its unit with the joint arc update and event handler. |
| `game_123D40` | `0x0F6890` | [cutscene_actor_blood_spray.c](../../../src/game/cutscene_actor_blood_spray.c) | 2 | `cutscene_handle_playback_event` calls `cutscene_create_actor_blood_spray` at `0x1502796C`. |
| `game_123FB0` | `0x0F6B00` | [camera_update_bank.c](../../../src/game/camera_update_bank.c) | 1 | `gLevelCameraUpdateCallbacks[23]` at `0x800896CC` selects `level_w5_bank_camera_update`. |
| `game_124260` | `0x0F6DB0` | [aim_marker.c](../../../src/game/aim_marker.c) | 7 | `event_dispatch_effect_native_4` calls `aim_marker_request_removal` at `0x1509D800`. |
| `game_124920` | `0x0F7470` | [slow_bullet.c](../../../src/game/slow_bullet.c) | 7 | `actor_gun_fire_slow_bullet` calls `slow_bullet_create` at `0x150FF1FC`. |
| `game_125A50` | `0x0F85A0` | [impact_sparks_and_damage_stages.c](../../../src/game/impact_sparks_and_damage_stages.c) | 4 | Impact sparks and timed zone events share the unit with the damage stage event and advance routines. |
| `game_126BD0` | `0x0F9720` | [damage_release_and_cutscene_gun.c](../../../src/game/damage_release_and_cutscene_gun.c) | 6 | The damage stage pair and release operations precede a joint 23 flash and a carried gun fired by a cutscene. |
| `game_126ED0` | `0x0F9A20` | [camera_update_end_arena.c](../../../src/game/camera_update_end_arena.c) | 1 | `gLevelCameraUpdateCallbacks[28]` at `0x800896E0` selects `level_w5_end_arena_camera_update`. |
| `game_126F60` | `0x0F9AB0` | [sky_points.c](../../../src/game/sky_points.c) | 1 | The word at `0x800891DC` points to `sky_draw_points`. |
| `game_127060` | `0x0F9BB0` | [twin_jets_zone_lights_and_million_display.c](../../../src/game/twin_jets_zone_lights_and_million_display.c) | 13 | Timed jets, the joint 5 splash, drifting models and switched lights share this unit with the cutscene million display and its transforms. |
| `game_1286F0` | `0x0FB240` | [animated_model_fade.c](../../../src/game/animated_model_fade.c) | 2 | `screen_effect_fade_in` calls `effect_fade_in_alpha` at `0x150FB304`. |
| `game_128790` | `0x0FB2E0` | [screen_fade_and_joint_fire.c](../../../src/game/screen_fade_and_joint_fire.c) | 2 | The screen fade and a cutscene shot from joint 14 share this unit. |
| `game_128970` | `0x0FB4C0` | [sky_visible_points.c](../../../src/game/sky_visible_points.c) · [assembly](../../../src/game/sky_visible_points.s) | 1 | `sky_draw_points` calls `sky_emit_visible_points` at `0x150F9B98`. |
| `game_128D70` | `0x0FB8C0` | [actor_gunfire.c](../../../src/game/actor_gunfire.c) | 5 | `actor_callback_start_gunfire` calls `actor_gunfire_create` at `0x15071294`. |
| `game_129DE0` | `0x0FC930` | [gunfire_filter_and_cleanup.c](../../../src/game/gunfire_filter_and_cleanup.c) | 3 | The shot filter excludes four models. The other entries destroy the gunfire child and defer release. |
| `game_129E80` | `0x0FC9D0` | [actor_gunfire_free.c](../../../src/game/actor_gunfire_free.c) | 1 | The word at `0x8008A844` points to `actor_gunfire_free`. |

## Multiplayer, rendering and level callbacks

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_130CB0` | `0x103800` | [actor_event_sounds.c](../../../src/game/actor_event_sounds.c) | 5 | `event_play_sound` starts the actor variant. The camera selects one of two update callbacks. The other entries reset and advance cooldowns. |
| `game_13D350` | `0x10FEA0` | [sky_render.c](../../../src/game/sky_render.c) | 12 | `view_draw_level` calls the sky dispatcher. The five draw callbacks start at `0x800891D8`. The tiled draw uses the face table at `0x800A2DA0`. |

## Character effects and trails

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_1DF510` | `0x1B2060` | [reins.c](../../../src/game/reins.c) | 9 | `actor_start_effect_reins` calls `reins_create`. The controller switches between the held and loose rope sets using the offsets at `0x800AA320`. |

## Overlays, saves and menus

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_205C90` | `0x1D87E0` | [rumble_effects.c](../../../src/game/rumble_effects.c) | 11 | `level_load` destroys active rumble effects. The callback at `0x8008FCC0` updates the effect from its position. |
