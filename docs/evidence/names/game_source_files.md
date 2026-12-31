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
- [Placed object behavior](#placed-object-behavior)
- [Camera motion and controls](#camera-motion-and-controls)
- [Effect dispatch and animation](#effect-dispatch-and-animation)
- [Scenery, weather and drawing](#scenery-weather-and-drawing)
- [Character effects and trails](#character-effects-and-trails)
- [Projectiles, pickups and particles](#projectiles-pickups-and-particles)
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
| `game_129EB0` | `0x0FCA00` | [camera_update_arena.c](../../../src/game/camera_update_arena.c) | 1 | `gLevelCameraUpdateCallbacks[19]` at `0x800896BC` selects `level_wmp_arena_camera_update`. |
| `game_129EE0` | `0x0FCA30` | [event_27_zone_burst.c](../../../src/game/event_27_zone_burst.c) | 3 | Event 27 creates effects and emits a zone burst. The camera shake scale comes from a zone. |
| `game_12A460` | `0x0FCFB0` | [sound_cooldowns_and_strike_beam.c](../../../src/game/sound_cooldowns_and_strike_beam.c) | 4 | The level callback advances actor sound cooldowns. Creation, update and owner events drive the strike beam. |
| `game_12B050` | `0x0FDBA0` | [strike_beam_vertices_and_release.c](../../../src/game/strike_beam_vertices_and_release.c) | 4 | The word at `0x80089EAC` points to `actor_strike_beam_build_vertices`. |
| `game_12B1C0` | `0x0FDD10` | [level_update_beach.c](../../../src/game/level_update_beach.c) | 1 | `gLevelUpdateCallbacks[17]` at `0x8008CD48` selects `level_wmp_beach_update`. |
| `game_12B250` | `0x0FDDA0` | [gun_slot_3.c](../../../src/game/gun_slot_3.c) | 5 | `actor_callback_fire_gun_slot_3` calls `gun_slot_3_fire` at `0x150707E0`. |
| `game_12B7D0` | `0x0FE320` | [gun_slot_2.c](../../../src/game/gun_slot_2.c) | 5 | `actor_callback_fire_gun_slot_2` calls `gun_slot_2_fire` at `0x15070848`. |
| `game_12BD10` | `0x0FE860` | [gun_slot_5.c](../../../src/game/gun_slot_5.c) | 3 | `actor_callback_fire_gun_slot_5` calls `gun_slot_5_fire` at `0x150712C4`. |
| `game_12C1E0` | `0x0FED30` | [carried_gun.c](../../../src/game/carried_gun.c) | 9 | `actor_callback_fire_carried_gun` calls `actor_gun_fire_bullet` at `0x150713A0`. |
| `game_12CCF0` | `0x0FF840` | [shotgun.c](../../../src/game/shotgun.c) | 7 | `actor_callback_shotgun_far` calls `shotgun_fire` at `0x15071458`. |
| `game_12D630` | `0x100180` | [actor_view_timer.c](../../../src/game/actor_view_timer.c) | 4 | `attachment_clear_actor_effects` calls `actor_view_timer_send_cancel` at `0x15031D40`. |
| `game_12D7E0` | `0x100330` | [camera_update_heist.c](../../../src/game/camera_update_heist.c) | 1 | `gLevelCameraUpdateCallbacks[8]` at `0x80089690` selects `level_wmp_heist_camera_update`. |
| `game_12D7F0` | `0x100340` | [multiplayer_heist.c](../../../src/game/multiplayer_heist.c) | 2 | `level_draw` calls `level_wmp_heist_draw` at `0x1510BB5C`. |
| `game_12DAB0` | `0x100600` | [actor_beam_create.c](../../../src/game/actor_beam_create.c) | 1 | `beam_effect_create_preset` calls `beam_effect_create_for_actor` at `0x151027D0`. |
| `game_12E540` | `0x101090` | [actor_beam_vertices_and_release.c](../../../src/game/actor_beam_vertices_and_release.c) | 14 | The callback at `0x80089E64` builds beam vertices. Other entries update endpoints and free the surface, light, sprites and flare. |
| `game_12F400` | `0x101F50` | [actor_beam_presets.c](../../../src/game/actor_beam_presets.c) | 8 | `attachment_update_beam` uses a preset. The remaining helpers animate the beam, build its surface and control the visibility of its sprites and flare. |
| `game_12FDD0` | `0x102920` | [bullet_hole_and_muzzle_flash.c](../../../src/game/bullet_hole_and_muzzle_flash.c) | 2 | `bullet_end_hole_and_fragments` calls `bullet_hole_create` at `0x1510563C`. |
| `game_130200` | `0x102D50` | [muzzle_flash_event.c](../../../src/game/muzzle_flash_event.c) | 1 | The word at `0x80089F6C` points to `muzzle_flash_owner_event`. |
| `game_130240` | `0x102D90` | [muzzle_flash_geometry.c](../../../src/game/muzzle_flash_geometry.c) | 3 | `rocket_create` calls `muzzle_flash_sprite_create` at `0x151C10E0`. |
| `game_1308E0` | `0x103430` | [camera_update_war.c](../../../src/game/camera_update_war.c) | 1 | `gLevelCameraUpdateCallbacks[15]` at `0x800896AC` selects `level_wmp_war_camera_update`. |
| `game_130B40` | `0x103690` | [war_update_and_hit_fragments.c](../../../src/game/war_update_and_hit_fragments.c) | 3 | The War level update shares the unit with a model 226 fragment burst and the action 57 voice callback. |
| `game_130CB0` | `0x103800` | [actor_event_sounds.c](../../../src/game/actor_event_sounds.c) | 5 | `event_play_sound` starts the actor variant. The camera selects one of two update callbacks. The other entries reset and advance cooldowns. |
| `game_1312F0` | `0x103E40` | [missile_explosion.c](../../../src/game/missile_explosion.c) | 1 | `actor_explode_as_missile` calls `missile_explode` at `0x15070CC4`. |
| `game_131620` | `0x104170` | [impact_camera_effect.c](../../../src/game/impact_camera_effect.c) | 4 | The impact effect has create, update and draw entries. The unit ends with a player matrix physics query. |
| `game_1319D0` | `0x104520` | [camera_update_tank.c](../../../src/game/camera_update_tank.c) | 1 | `gLevelCameraUpdateCallbacks[11]` at `0x8008969C` selects `level_wmp_tank_camera_update`. |
| `game_131A90` | `0x1045E0` | [sprite_hooks_and_surface_height.c](../../../src/game/sprite_hooks_and_surface_height.c) | 5 | Two empty actor hooks and two sprite callbacks precede the search for the nearest upward surface height. |
| `game_131F30` | `0x104A80` | [electric_danger_zones.c](../../../src/game/electric_danger_zones.c) | 11 | Tunnels switch events, arc emission, rectangular danger zones and the resulting bursts share this file with a bullet impact handler. |
| `game_133190` | `0x105CE0` | [electric_arcs.c](../../../src/game/electric_arcs.c) | 37 | The emitter starts an arc. Bézier weights and derivatives shape its points, and chain, surface and joint helpers place the arcs. |
| `game_135490` | `0x107FE0` | [camera_update_raptor.c](../../../src/game/camera_update_raptor.c) | 1 | `gLevelCameraUpdateCallbacks[25]` at `0x800896D4` selects `level_wmp_raptor_camera_update`. |
| `game_1355D0` | `0x108120` | [actor_smoke_column_burst.c](../../../src/game/actor_smoke_column_burst.c) | 1 | `event_create_effect` calls `actor_burst_with_smoke_column` at `0x1509D208`. |
| `game_135780` | `0x1082D0` | [red_arc_emitter.c](../../../src/game/red_arc_emitter.c) | 3 | The word at `0x8008A580` points to `red_arc_emitter_tick`. |
| `game_135D00` | `0x108850` | [swinging_lamp.c](../../../src/game/swinging_lamp.c) | 11 | `zone_light_start_swinging_lamp` calls `swinging_lamp_create` at `0x1500987C`. |
| `game_1368C0` | `0x109410` | [line_emitters_and_twin_smoke.c](../../../src/game/line_emitters_and_twin_smoke.c) | 8 | Actors and placed objects create line emitters for sprites and models. Twin smoke has separate create and update entries. |
| `game_137D20` | `0x10A870` | [line_and_smoke_events.c](../../../src/game/line_and_smoke_events.c) | 2 | The word at `0x8008A940` points to `actor_joint_9_line_emitter_event`. |
| `game_137DE0` | `0x10A930` | [cutscene_frontend_image.c](../../../src/game/cutscene_frontend_image.c) | 1 | `cutscene_handle_control_event` calls `cutscene_create_frontend_image` at `0x15026044`. |
| `game_137ED0` | `0x10AA20` | [frontend_clock.c](../../../src/game/frontend_clock.c) | 3 | The frontend update and the placed clock and pendulum callbacks make up this unit. |
| `game_138390` | `0x10AEE0` | [view_frustum_test.c](../../../src/game/view_frustum_test.c) | 1 | `tumbling_strip_draw` calls `view_point_outside_frustum` at `0x1517A448`. |
| `game_138520` | `0x10B070` | [view_projection.c](../../../src/game/view_projection.c) | 7 | `level_load` calls `views_set_clip_planes` at `0x15007EFC`. |
| `game_138B40` | `0x10B690` | [level_draw.c](../../../src/game/level_draw.c) | 4 | `level_update` calls `level_draw`. View projection, matrix loading and scaling share the same file. |
| `game_139410` | `0x10BF60` | [level_texture_orbit.c](../../../src/game/level_texture_orbit.c) | 3 | `level_dino_arena_init_texture_orbit` calls `level_texture_orbit_create` at `0x1500FFB4`. |
| `game_13AE20` | `0x10D970` | [ground_shadows.c](../../../src/game/ground_shadows.c) | 5 | `actor_update_ground_shadows` calls `ground_shadow_create` at `0x1502C310`. |
| `game_13D350` | `0x10FEA0` | [sky_render.c](../../../src/game/sky_render.c) | 12 | `view_draw_level` calls the sky dispatcher. The five draw callbacks start at `0x800891D8`. The tiled draw uses the face table at `0x800A2DA0`. |

## Placed object behavior

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_142560` | `0x1150B0` | [placed_object_spin_and_drop.c](../../../src/game/placed_object_spin_and_drop.c) | 7 | `placed_object_counterrotate_cog` calls `placed_object_spin_z` at `0x150C7918`. |
| `game_142A70` | `0x1155C0` | [placed_object_platform_tilt.c](../../../src/game/placed_object_platform_tilt.c) | 6 | Platform motion, contact offsets and tilt callbacks share the unit with texture scroll vertex updates. |
| `game_1435C0` | `0x116110` | [placed_object_scroll_and_bob.c](../../../src/game/placed_object_scroll_and_bob.c) | 3 | `placed_object_scroll_with_cog_speed` calls `placed_object_start_texture_scroll` at `0x150C7970`. |
| `game_143870` | `0x1163C0` | [placed_object_spinner.c](../../../src/game/placed_object_spinner.c) | 4 | `placed_object_update_paddock_spinner` calls `placed_object_update_spinner` at `0x150BE23C`. |
| `game_143DE0` | `0x116930` | [placed_object_target_motion.c](../../../src/game/placed_object_target_motion.c) | 7 | Contact activation and target approach sit alongside spin rates, morph interpolation and the spring angle step. |
| `game_144950` | `0x1174A0` | [placed_object_spring_yz.c](../../../src/game/placed_object_spring_yz.c) | 2 | The word at `0x8008902C` points to `placed_object_spring_z`. |
| `game_1449A0` | `0x1174F0` | [placed_object_spring_x_and_rebound.c](../../../src/game/placed_object_spring_x_and_rebound.c) | 4 | `placed_object_update_proximity_tilt` calls `placed_object_rebound_x` at `0x150EB874`. |
| `game_144C70` | `0x1177C0` | [placed_object_doors_and_vertices.c](../../../src/game/placed_object_doors_and_vertices.c) | 14 | Moving lifts, contact and hinge tests lead into door updates. Three more routines animate vertex groups. |
| `game_147470` | `0x119FC0` | [placed_object_health_pickup.c](../../../src/game/placed_object_health_pickup.c) | 1 | The word at `0x80088D50` points to `placed_object_update_health_pickup`. |
| `game_1478C0` | `0x11A410` | [placed_object_texture_animation.c](../../../src/game/placed_object_texture_animation.c) | 4 | `placed_object_scroll_bound_texture` calls `placed_object_find_texture_commands` at `0x150C4EE4`. |
| `game_147C70` | `0x11A7C0` | [placed_object_texture_deformation.c](../../../src/game/placed_object_texture_deformation.c) | 2 | The word at `0x80088E28` points to `placed_object_animate_deformed_texture`. |
| `game_1483E0` | `0x11AF30` | [placed_object_mesh_and_sway.c](../../../src/game/placed_object_mesh_and_sway.c) | 20 | Placed object callbacks rotate or scroll textures, move meshes, update visibility and play contact sounds during sway. |
| `game_14BC30` | `0x11E780` | [placed_object_sound_and_slide.c](../../../src/game/placed_object_sound_and_slide.c) | 3 | The word at `0x80088FCC` points to `placed_object_update_motion_with_sound`. |
| `game_14C3F0` | `0x11EF40` | [placed_object_follow_and_sink.c](../../../src/game/placed_object_follow_and_sink.c) | 7 | Follow, position copy, fade and sink callbacks share the unit with a four-panel door update. |
| `game_14CE30` | `0x11F980` | [placed_object_door_groups.c](../../../src/game/placed_object_door_groups.c) | 2 | `level_load` calls `placed_object_reset_door_groups` at `0x15007E34`. |
| `game_14D0D0` | `0x11FC20` | [framebuffer_and_draw_hooks.c](../../../src/game/framebuffer_and_draw_hooks.c) | 3 | `level_update` calls the frame index hook. Two adjacent placed object draw effect hooks also return immediately. |

## Camera motion and controls

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_14D110` | `0x11FC60` | [camera_aim.c](../../../src/game/camera_aim.c) | 5 | `camera_update_aim_mode` calls `camera_start_aim` at `0x151233B8`. |
| `game_14EE80` | `0x1219D0` | [camera_overview.c](../../../src/game/camera_overview.c) | 3 | `camera_run_exclusive_mode` calls `camera_update_overview` at `0x15128600`. |
| `game_14F130` | `0x121C80` | [camera_behind_actor.c](../../../src/game/camera_behind_actor.c) | 1 | `camera_run_movement_mode` calls `camera_move_behind_actor` at `0x1512845C`. |
| `game_14F580` | `0x1220D0` | [camera_follow_and_face.c](../../../src/game/camera_follow_and_face.c) | 2 | `camera_follow_actor` calls `camera_move_follow_current_yaw` at `0x15126218`. |
| `game_155C90` | `0x1287E0` | [camera_angle_offsets.c](../../../src/game/camera_angle_offsets.c) | 1 | `camera_update` calls `camera_update_angle_offsets` at `0x15123044`. |
| `game_156160` | `0x128CB0` | [camera_commands.c](../../../src/game/camera_commands.c) | 1 | `camera_update` calls `camera_process_commands` at `0x15122E84`. |
| `game_156D70` | `0x1298C0` | [camera_fixed_point.c](../../../src/game/camera_fixed_point.c) | 2 | `camera_init` calls `camera_init_point_state` at `0x150056D4`. |
| `game_1570E0` | `0x129C30` | [camera_free_and_menu.c](../../../src/game/camera_free_and_menu.c) | 2 | `camera_run_exclusive_mode` calls `camera_update_menu_view` at `0x15128590`. |
| `game_157840` | `0x12A390` | [camera_obstacle_scan.c](../../../src/game/camera_obstacle_scan.c) | 15 | The camera samples depth, stores hits, swings past obstacles and resolves collisions. Control yaw and keep-out handling share this file. |
| `game_159940` | `0x12C490` | [camera_view_animation.c](../../../src/game/camera_view_animation.c) | 6 | `camera_update_all` builds the view matrix. The same unit stretches the view and loads, starts and updates view animations. |
| `game_15A830` | `0x12D380` | [camera_mode_400000_hook.c](../../../src/game/camera_mode_400000_hook.c) | 1 | `camera_run_exclusive_mode` calls this empty entry for the `0x400000` mode. |
| `game_15A840` | `0x12D390` | [camera_button_orbit.c](../../../src/game/camera_button_orbit.c) | 1 | `camera_update` calls `camera_orbit_from_buttons` at `0x15122FB4`. |
| `game_15AA10` | `0x12D560` | [camera_command_queue.c](../../../src/game/camera_command_queue.c) | 4 | `camera_update_front_view` calls `camera_push_command` at `0x15125AB4`. |
| `game_15ABA0` | `0x12D6F0` | [camera_shake.c](../../../src/game/camera_shake.c) | 3 | `camera_init` calls `camera_shake_stop` at `0x15005710`. |
| `game_15B200` | `0x12DD50` | [camera_line_motion.c](../../../src/game/camera_line_motion.c) | 2 | `camera_apply_zone` calls `camera_init_line` at `0x1512F5A4`. |
| `game_15B5F0` | `0x12E140` | [camera_height.c](../../../src/game/camera_height.c) | 1 | `camera_apply_zone` calls `camera_update_height` at `0x1512F748`. |
| `game_15B960` | `0x12E4B0` | [camera_close_view.c](../../../src/game/camera_close_view.c) | 1 | `camera_run_exclusive_mode` calls `camera_update_close_view` at `0x151285D8`. |
| `game_15BAA0` | `0x12E5F0` | [camera_depth_row.c](../../../src/game/camera_depth_row.c) | 1 | `level_draw` calls `camera_copy_depth_row` at `0x1510BE20`. |
| `game_15BD90` | `0x12E8E0` | [camera_zones.c](../../../src/game/camera_zones.c) | 2 | `camera_update` calls `camera_apply_zone` at `0x15122EE0`. |
| `game_15D6E0` | `0x130230` | [level_camera_updates.c](../../../src/game/level_camera_updates.c) | 1 | `camera_run_level_update` dispatches through `gLevelCameraUpdateCallbacks` at `0x80089670` using the scene header. |

## Effect dispatch and animation

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_15D730` | `0x130280` | [sprite_effects.c](../../../src/game/sprite_effects.c) | 31 | Sprite creation, draw, lighting colors and lifetime management share this file with vector damping, landing tests and cutscene flashes. |
| `game_15F680` | `0x1321D0` | [model_effects.c](../../../src/game/model_effects.c) | 31 | Model effects track resources, matrices, ground hits and bounce sounds. The file also binds textures and dispatches events. |
| `game_168A90` | `0x13B5E0` | [mesh_effects.c](../../../src/game/mesh_effects.c) | 13 | The mesh effect implements draw, event and release callbacks. Patch meshes project textures here. |
| `game_169510` | `0x13C060` | [quad_and_beam_effects.c](../../../src/game/quad_and_beam_effects.c) | 59 | The unit draws, animates and frees both quads and beams. Helpers build ribbons and billboards, assign vertex data and sort effects by texture. |
| `game_16DC80` | `0x1407D0` | [flare_beams.c](../../../src/game/flare_beams.c) | 16 | The Throne Room initializer creates flare beams. Position, depth, view visibility, size cycling and event dispatch share the file. |
| `game_173D40` | `0x146890` | [conker_ground_effects.c](../../../src/game/conker_ground_effects.c) | 13 | The selector at `0x8008A084` chooses ground effects. The callbacks create decals, particle bursts, liquid splashes and dust rings. |
| `game_174BF0` | `0x147740` | [trail_effects.c](../../../src/game/trail_effects.c) | 11 | `flame_jet_free_later` calls `trail_effect_free_later` at `0x1519639C`. |
| `game_175250` | `0x147DA0` | [trail_motion.c](../../../src/game/trail_motion.c) | 11 | `pipe_trail_hit_ground` calls `trail_effect_create_with_motion` at `0x150B3A88`. |
| `game_1765E0` | `0x149130` | [timed_effects.c](../../../src/game/timed_effects.c) | 12 | The timer callback object has creation and update entries. Timed effects manage slots, draw, event and release callbacks. |
| `game_176A00` | `0x149550` | [flame_effects.c](../../../src/game/flame_effects.c) | 7 | `zone_create_flame` calls `flame_create` at `0x15013F80`. |
| `game_177480` | `0x149FD0` | [upright_beam_motion.c](../../../src/game/upright_beam_motion.c) | 6 | The word at `0x80089E24` points to `beam_build_upright_quad`. |
| `game_177B50` | `0x14A6A0` | [flame_lava_and_rising_beams.c](../../../src/game/flame_lava_and_rising_beams.c) | 11 | Flames form circles and shrink. The lava impact creates trails and ground beams, and rising beams vary in size and speed. |
| `game_1792B0` | `0x14BE00` | [rising_beam_initial_size.c](../../../src/game/rising_beam_initial_size.c) | 1 | The word at `0x80089DEC` points to `rising_beam_update_initial_size`. |
| `game_1792D0` | `0x14BE20` | [rising_beam_tip.c](../../../src/game/rising_beam_tip.c) | 1 | `rising_beam_update_motion` calls `rising_beam_blend_tip` at `0x1514C26C`. |
| `game_179400` | `0x14BF50` | [rising_beam_motion.c](../../../src/game/rising_beam_motion.c) | 6 | `character_fire_follow_joint_upright` calls `rising_beam_set_upright_tip` at `0x1518FC68`. |
| `game_1797A0` | `0x14C2F0` | [arc_point_callbacks.c](../../../src/game/arc_point_callbacks.c) | 4 | `rock_ground_effect` calls `arc_run_stepped_callback` at `0x150C1B30`. |
| `game_179F30` | `0x14CA80` | [actor_start_effects.c](../../../src/game/actor_start_effects.c) | 78 | `actor_spawn` starts effects. The file selects creation callbacks by kind and tracks, controls and removes attached effects. |
| `game_17CAF0` | `0x14F640` | [particle_spread_and_emission.c](../../../src/game/particle_spread_and_emission.c) | 35 | Cone and triangle sampling feed particle streams. Other emitters place drops, beams, trails, models, sprites and debris. |
| `game_182C30` | `0x155780` | [action_markers.c](../../../src/game/action_markers.c) | 9 | `actor_create_start_effects` calls `action_marker_create` at `0x1514D1F0`. |
| `game_183640` | `0x156190` | [line_effects_and_sparking_walls.c](../../../src/game/line_effects_and_sparking_walls.c) | 10 | `line_effect_emit` calls `line_effect_create` at `0x15153C38`. |
| `game_1844C0` | `0x157010` | [model_animation_effects.c](../../../src/game/model_animation_effects.c) | 16 | `cutscene_create_million_display` creates an animated model effect. Matrix building, motion, orthographic loading and view restoration support its draw. |
| `game_185560` | `0x1580B0` | [display_list_effects.c](../../../src/game/display_list_effects.c) | 12 | `display_list_debris_create` uses the lit constructor. Display list effects move, draw, fade and release their lights here. |
| `game_186080` | `0x158BD0` | [actor_state_effect_create.c](../../../src/game/actor_state_effect_create.c) | 2 | `thrown_object_create` calls `actor_state_effect_create` at `0x1506CDB8`. |
| `game_1861B0` | `0x158D00` | [actor_state_effect_update.c](../../../src/game/actor_state_effect_update.c) | 4 | The word at `0x8008BE2C` points to `actor_state_effect_free`. |
| `game_1865D0` | `0x159120` | [actor_water_state_and_bubbles.c](../../../src/game/actor_water_state_and_bubbles.c) | 19 | `actor_state_effect_update` uses water, motion and contact tests. Bubble, column and zone emitters follow. |
| `game_188440` | `0x15AF90` | [camera_water_effects.c](../../../src/game/camera_water_effects.c) | 12 | Camera water transitions accompany an underwater bubble emitter and screen splat callbacks. |
| `game_188F90` | `0x15BAE0` | [flat_quad_update.c](../../../src/game/flat_quad_update.c) | 1 | The word at `0x8008C85C` points to `flat_quad_effect_update`. |
| `game_1890A0` | `0x15BBF0` | [flat_quad_and_actor_velocity.c](../../../src/game/flat_quad_and_actor_velocity.c) | 11 | The flat quad draw entries precede the actor velocity effect, reverse velocity query and hit and collision cylinder helpers. |
| `game_1897A0` | `0x15C2F0` | [colored_trails.c](../../../src/game/colored_trails.c) | 8 | `electric_danger_emit_burst` calls `colored_trail_create` at `0x15105B64`. |
| `game_191C30` | `0x164780` | [camera_shake_effect.c](../../../src/game/camera_shake_effect.c) | 9 | `actor_gunfire_create` calls `camera_shake_effect_allocate` at `0x150FC5F0`. |

## Scenery, weather and drawing

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_193130` | `0x165C80` | [creature_flock_vertex_flap.c](../../../src/game/creature_flock_vertex_flap.c) | 1 | `creature_flock_update_models` calls `creature_flock_flap_vertices` at `0x15183E80`. |
| `game_193420` | `0x165F70` | [scenery_texture_scroll_hook.c](../../../src/game/scenery_texture_scroll_hook.c) | 1 | `level_update_scenery` calls `scenery_before_texture_scroll_noop` at `0x15174A08`. |
| `game_193430` | `0x165F80` | [expanding_quads.c](../../../src/game/expanding_quads.c) | 5 | `cutscene_handle_playback_event` calls `expanding_quad_create` at `0x15027340`. |
| `game_193E50` | `0x1669A0` | [triple_strips.c](../../../src/game/triple_strips.c) | 5 | `actor_script_create_triple_strip` calls `triple_strip_create` at `0x15076328`. |
| `game_196DB0` | `0x169900` | [tiled_image_effect.c](../../../src/game/tiled_image_effect.c) | 4 | `cutscene_create_sliding_markers` calls `tiled_image_effect_create` at `0x150B7324`. |
| `game_197120` | `0x169C70` | [fragment_splash_and_bounce.c](../../../src/game/fragment_splash_and_bounce.c) | 4 | The fragment update, ground splash test and decal emission share the unit with a sprite bounce callback. |
| `game_197C20` | `0x16A770` | [text_box_creation.c](../../../src/game/text_box_creation.c) | 2 | `cutscene_handle_control_event` calls `text_box_create` at `0x150248D4`. |
| `game_19E040` | `0x170B90` | [placed_object_breakup.c](../../../src/game/placed_object_breakup.c) | 5 | The cutscene playback handler breaks placed objects and children into fragments. The same file removes a track actor. |
| `game_19EAB0` | `0x171600` | [placed_object_edge_particles.c](../../../src/game/placed_object_edge_particles.c) | 2 | `cutscene_handle_playback_event` calls `placed_object_emit_edge_particles` at `0x1502992C`. |
| `game_19EDA0` | `0x1718F0` | [particle_rings_and_actor_bursts.c](../../../src/game/particle_rings_and_actor_bursts.c) | 2 | `model_fragment_update` calls `particle_sprite_emit_horizontal_ring` at `0x15169F40`. |
| `game_19F150` | `0x171CA0` | [ground_decals.c](../../../src/game/ground_decals.c) | 7 | `shot_impact_create` calls `decal_create` at `0x150E4690`. |
| `game_1A0100` | `0x172C50` | [player_warps.c](../../../src/game/player_warps.c) | 5 | `game_start_at_level` calls `level_reset_entrances` at `0x15007AB0`. |
| `game_1A0420` | `0x172F70` | [white_overlay.c](../../../src/game/white_overlay.c) | 1 | `screen_draw_overlays` calls `white_overlay_draw` at `0x15019B28`. |
| `game_1A0E60` | `0x1739B0` | [level_vertex_color_blend.c](../../../src/game/level_vertex_color_blend.c) | 3 | `placed_object_update_y_door` calls `level_colors_blend` at `0x15118EDC`. |
| `game_1A11B0` | `0x173D00` | [depth_samples.c](../../../src/game/depth_samples.c) | 3 | `level_draw` calls `depth_samples_process` at `0x1510BF34`. |
| `game_1A1B40` | `0x174690` | [actor_ground_puff.c](../../../src/game/actor_ground_puff.c) | 2 | `player_update_landing` calls `actor_create_ground_puff` at `0x1505AFAC`. |
| `game_1A1E50` | `0x1749A0` | [level_scenery_callbacks.c](../../../src/game/level_scenery_callbacks.c) | 4 | The scenery update and draw callbacks share the file with texture frame advance and the `gLevelUpdateCallbacks` table at `0x8008CD04`. |
| `game_1A20A0` | `0x174BF0` | [creature_flock_members.c](../../../src/game/creature_flock_members.c) | 9 | Surface and slam spawns lead to member and takeoff updates and draws. Vertex flapping and fade also live here. |
| `game_1A48C0` | `0x177410` | [vertex_effects.c](../../../src/game/vertex_effects.c) | 2 | `level_w1_barn_arena_init` calls `vertex_effect_create` at `0x1500EDF8`. |
| `game_1A5440` | `0x177F90` | [swarm_members.c](../../../src/game/swarm_members.c) | 2 | `event_create_swarm` calls `swarm_create` at `0x1509DDA4`. |
| `game_1A5C00` | `0x178750` | [swarm_control.c](../../../src/game/swarm_control.c) | 9 | `event_command_swarm` calls `swarm_follow_target` at `0x1509DE78`. |
| `game_1A6300` | `0x178E50` | [scene_camera_threshold.c](../../../src/game/scene_camera_threshold.c) | 1 | `actor_event_emit_above_threshold` calls `scene_camera_above_threshold` at `0x1506DDCC`. |
| `game_1A6360` | `0x178EB0` | [rain.c](../../../src/game/rain.c) | 9 | `effects_init_level` calls `rain_reset` at `0x1500E584`. |
| `game_1A7260` | `0x179DB0` | [creature_flock_sway.c](../../../src/game/creature_flock_sway.c) | 1 | `creature_flock_update_models` calls `creature_flock_sway_vertices` at `0x15183F60`. |
| `game_1A7490` | `0x179FE0` | [tumbling_strips.c](../../../src/game/tumbling_strips.c) | 10 | `level_w1_cog_land_update` calls `tumbling_strip_create` at `0x150C7C74`. |
| `game_1A8060` | `0x17ABB0` | [model_morph_vertices.c](../../../src/game/model_morph_vertices.c) | 2 | `game_update_overlays` calls `model_tick_morph_cache` at `0x15019434`. |
| `game_1AB530` | `0x17E080` | [flare_sprites.c](../../../src/game/flare_sprites.c) | 8 | `flares_init` calls `flare_create` at `0x150091A8`. |
| `game_1AC2F0` | `0x17EE40` | [fades_flashes_and_wipes.c](../../../src/game/fades_flashes_and_wipes.c) | 28 | The death sequence uses the fade. Other routines control view and screen flashes, wipe geometry, reticles and cutscene bands. |
| `game_1AFC80` | `0x1827D0` | [wave_surface_motion.c](../../../src/game/wave_surface_motion.c) | 4 | `level_w5_bank_entrance_update` calls `wave_surface_update` at `0x150F531C`. |
| `game_1B0740` | `0x183290` | [creature_flock_models.c](../../../src/game/creature_flock_models.c) | 9 | `zone_spawn_creatures` spawns the flock. Its shared, paired and resting model loaders sit with the draw setup, release and slam landing logic. |
| `game_1B1600` | `0x184150` | [projected_shadows.c](../../../src/game/projected_shadows.c) | 28 | The scene draw measures shadow casters and projects them to textures. This file clips polygons and collects receivers before drawing. |
| `game_1B4A90` | `0x1875E0` | [radial_spikes.c](../../../src/game/radial_spikes.c) | 4 | `actor_event_ground_effect` calls `radial_spikes_create` at `0x1506DEFC`. |
| `game_1B5370` | `0x187EC0` | [light_pulse_tracks.c](../../../src/game/light_pulse_tracks.c) | 6 | `zone_light_start_pulse_track_90` calls `pulse_track_add` at `0x15009C1C`. |
| `game_1B5CC0` | `0x188810` | [motion_trails.c](../../../src/game/motion_trails.c) | 15 | The actor event starts a trail. The update and draw routines handle actor and placed object samples in separate buffers. |
| `game_1B6DB0` | `0x189900` | [spray_emitter.c](../../../src/game/spray_emitter.c) | 3 | `spray_emitter_create_across_diameter` calls `spray_emitter_create` at `0x15008DA4`. |
| `game_1B7480` | `0x189FD0` | [trail_water_hit_hook.c](../../../src/game/trail_water_hit_hook.c) | 1 | The word at `0x8008A45C` points to `trail_motion_water_hit_noop`. |
| `game_1B74A0` | `0x189FF0` | [flare_beam_joint_attachment.c](../../../src/game/flare_beam_joint_attachment.c) | 6 | `actor_start_effect_red_flare_beams` calls `flare_beam_create_on_joint` at `0x1514D794`. |
| `game_1B7870` | `0x18A3C0` | [display_list_debris.c](../../../src/game/display_list_debris.c) | 3 | `display_list_debris_emit` calls `display_list_debris_create` at `0x151511A8`. |
| `game_1B7EC0` | `0x18AA10` | [effect_queue.c](../../../src/game/effect_queue.c) | 4 | `buga_ground_mark_queue_init` calls `effect_queue_create` at `0x15008BC0`. |
| `game_1B81D0` | `0x18AD20` | [falling_fragments.c](../../../src/game/falling_fragments.c) | 5 | `cutscene_handle_playback_event` calls `falling_fragments_create_model_4` at `0x15029870`. |
| `game_1B8B60` | `0x18B6B0` | [fragment_burst.c](../../../src/game/fragment_burst.c) | 1 | `cutscene_handle_playback_event` calls `fragment_burst_create` at `0x150299B8`. |
| `game_1B8F40` | `0x18BA90` | [actor_trail_emitters.c](../../../src/game/actor_trail_emitters.c) | 3 | `event_command_actor` calls `actor_trail_find_or_create` at `0x1509855C`. |
| `game_1B9DB0` | `0x18C900` | [shared_models.c](../../../src/game/shared_models.c) | 2 | `hud_draw_health` calls `shared_model_load` at `0x1509013C`. |
| `game_1B9F30` | `0x18CA80` | [moving_puff.c](../../../src/game/moving_puff.c) | 2 | `arc_point_rock_dust` calls `moving_effect_create_puff` at `0x150C1F38`. |
| `game_1BA1D0` | `0x18CD20` | [lift_sprite_semicircle.c](../../../src/game/lift_sprite_semicircle.c) | 1 | `placed_object_update_lift` calls `lift_emit_semicircle_sprites` at `0x150BFE34`. |

## Character effects and trails

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_1BA670` | `0x18D1C0` | [joint_emitter_presets.c](../../../src/game/joint_emitter_presets.c) | 6 | Emitters use presets and table settings. The fire sound update sits with creation, clear and update functions. |
| `game_1BB950` | `0x18E4A0` | [joint_emitter_release_and_smoke.c](../../../src/game/joint_emitter_release_and_smoke.c) | 8 | Release callbacks, flame and smoke particle setup, body and tail transitions and swinging vertex construction share the file. |
| `game_1BBFC0` | `0x18EB10` | [joint_particle_segments.c](../../../src/game/joint_particle_segments.c) | 5 | The word at `0x80089E34` points to `joint_particle_build_segment_vertices`. |
| `game_1BC650` | `0x18F1A0` | [character_fire.c](../../../src/game/character_fire.c) | 16 | The cutscene handler starts character fire. Joint emitter events, fire bursts, attachment, beam release, variants and lighting share this unit. |
| `game_1BD880` | `0x1903D0` | [actor_light_flicker.c](../../../src/game/actor_light_flicker.c) | 1 | The word at `0x8008B138` points to `light_effect_flicker_on_actor`. |
| `game_1BD8B0` | `0x190400` | [character_fire_light_unlink.c](../../../src/game/character_fire_light_unlink.c) | 3 | `character_fire_light_free` calls `character_fire_unlink_light` at `0x1519049C`. |
| `game_1BD940` | `0x190490` | [character_fire_release.c](../../../src/game/character_fire_release.c) | 3 | `cutscene_handle_control_event` calls `actor_stop_particle_lists` at `0x15025468`. |
| `game_1BDA00` | `0x190550` | [character_fire_damage.c](../../../src/game/character_fire_damage.c) | 3 | The word at `0x8008FC68` points to `character_fire_event`. |
| `game_1BDB90` | `0x1906E0` | [fire_source_and_emitter_stop.c](../../../src/game/fire_source_and_emitter_stop.c) | 2 | Changing the fire damage source and stopping the actor emitters are the two entries here. |
| `game_1BDC20` | `0x190770` | [body_drips.c](../../../src/game/body_drips.c) | 13 | `actor_start_effect_body_drip` creates the effect. It switches between attached and falling updates and handles restart, fade and release. |
| `game_1BF090` | `0x191BE0` | [actor_liquid_stream.c](../../../src/game/actor_liquid_stream.c) | 8 | `actor_callback_liquid_stream_50` calls `actor_start_liquid_stream` at `0x1506F078`. |
| `game_1BFC70` | `0x1927C0` | [puff_restart.c](../../../src/game/puff_restart.c) | 1 | The word at `0x8008D5D4` points to `puff_restart_half_step`. |
| `game_1BFCB0` | `0x192800` | [actor_surface_effect.c](../../../src/game/actor_surface_effect.c) | 2 | `actor_event_start_surface_effect` calls `actor_start_surface_effect` at `0x15071E08`. |
| `game_1BFDD0` | `0x192920` | [actor_feet_and_side_dust.c](../../../src/game/actor_feet_and_side_dust.c) | 3 | `cutscene_handle_playback_event` calls `actor_side_dust_create` at `0x15027E60`. |
| `game_1C02A0` | `0x192DF0` | [actor_dust_events.c](../../../src/game/actor_dust_events.c) | 3 | The word at `0x8008A548` points to `actor_side_dust_update`. |
| `game_1C0840` | `0x193390` | [drip_sprites.c](../../../src/game/drip_sprites.c) | 2 | The word at `0x8008A4C4` points to `drip_emitter_expire`. |
| `game_1C0B10` | `0x193660` | [joint_pieces_and_blood_spray.c](../../../src/game/joint_pieces_and_blood_spray.c) | 4 | `actor_callback_joint_10_pieces` calls `actor_create_joint_10_pieces` at `0x150700FC`. |
| `game_1C1150` | `0x193CA0` | [actor_impact_effects.c](../../../src/game/actor_impact_effects.c) | 29 | Actor impact handlers implement wound sprays, fire, fragment bursts, splitting, explosions and rumble. |
| `game_1CA420` | `0x19CF70` | [joint_trails.c](../../../src/game/joint_trails.c) | 23 | Cutscene control creates a joint trail. Paired trails watch animation, update particles, draw, restart and stop. |
| `game_1CBE20` | `0x19E970` | [cutscene_track_effects.c](../../../src/game/cutscene_track_effects.c) | 7 | Cutscene playback sets attachment timers and creates bursts, track models and beams. |
| `game_1CC420` | `0x19EF70` | [actor_callback_11_hook.c](../../../src/game/actor_callback_11_hook.c) | 1 | `actor_callback_11_pass_zeros` calls `actor_callback_11_noop` at `0x1506F8D8`. |
| `game_1CDEC0` | `0x1A0A10` | [ground_bits_ring.c](../../../src/game/ground_bits_ring.c) | 3 | `actor_callback_ground_bits_ring_70` calls `ground_bits_ring_create` at `0x1506FC04`. |
| `game_1D0600` | `0x1A3150` | [particle_stream_burst.c](../../../src/game/particle_stream_burst.c) | 1 | The word at `0x8008F8E4` points to `particle_stream_burst_10_to_25`. |
| `game_1D0840` | `0x1A3390` | [missile_smoke_and_exhaust.c](../../../src/game/missile_smoke_and_exhaust.c) | 17 | The launch event creates smoke trails and exhaust. Drop, spark fade, detach and restart helpers share the file. |
| `game_1D2480` | `0x1A4FD0` | [framebuffer_pulse.c](../../../src/game/framebuffer_pulse.c) | 6 | `sight_create_framebuffer_effect` calls `framebuffer_pulse_create` at `0x151CCEDC`. |
| `game_1D2B10` | `0x1A5660` | [flame_emitter_and_column.c](../../../src/game/flame_emitter_and_column.c) | 8 | The emitter update, sound stop and release are followed by a ground glow and column creation and vertex setup. |
| `game_1D3AB0` | `0x1A6600` | [flame_column_update.c](../../../src/game/flame_column_update.c) | 2 | `flame_column_free_later` calls `flame_column_cleanup` at `0x151A6B1C`. |
| `game_1D3FC0` | `0x1A6B10` | [flame_column_release_and_trigger.c](../../../src/game/flame_column_release_and_trigger.c) | 4 | The word at `0x80089F20` points to `flame_column_free_later`. |
| `game_1D4140` | `0x1A6C90` | [actor_debris_explosion.c](../../../src/game/actor_debris_explosion.c) | 1 | `actor_create_death_effect` calls `actor_create_debris_explosion` at `0x1507DAE4`. |
| `game_1D43B0` | `0x1A6F00` | [explosion_debris.c](../../../src/game/explosion_debris.c) | 3 | `pipe_explosion_create` calls `explosion_emit_debris` at `0x150B28DC`. |
| `game_1D4AC0` | `0x1A7610` | [trail_sparks_and_debris_expiry.c](../../../src/game/trail_sparks_and_debris_expiry.c) | 4 | The callbacks emit a blood trail sprite, fade a moving spark and expire explosion debris. |
| `game_1D4E00` | `0x1A7950` | [lightning_bolts.c](../../../src/game/lightning_bolts.c) | 11 | `lightning_beam_create` calls `lightning_bolt_create` at `0x150EF26C`. |
| `game_1D5FD0` | `0x1A8B20` | [scatter_effect.c](../../../src/game/scatter_effect.c) | 5 | `zone_create_smoke_vent_scatter` calls `scatter_effect_create` at `0x15012094`. |
| `game_1D6510` | `0x1A9060` | [zone_scatter_dispatch.c](../../../src/game/zone_scatter_dispatch.c) | 1 | The word at `0x80082EDC` points to `zone_dispatch_scatter`. |
| `game_1D6570` | `0x1A90C0` | [scatter_quads_and_beams.c](../../../src/game/scatter_quads_and_beams.c) | 6 | `scatter_effect_event` calls `scatter_set_enabled_by_key` at `0x151A9048`. |
| `game_1D6E80` | `0x1A99D0` | [actor_splashes_and_wakes.c](../../../src/game/actor_splashes_and_wakes.c) | 37 | State transitions dispatch water entry, exit, wake and ripple effects. Submerged bubbles, drips, blood spray and marks use the same file. |
| `game_1D8DE0` | `0x1AB930` | [actor_liquid_spray.c](../../../src/game/actor_liquid_spray.c) | 3 | `actor_callback_liquid_spray` calls `actor_liquid_spray_create` at `0x1506FF60`. |
| `game_1D92B0` | `0x1ABE00` | [body_drip_stop.c](../../../src/game/body_drip_stop.c) | 1 | `actor_state_splash_ground_to_deep` calls `body_drip_stop_for_actor` at `0x151A9B84`. |
| `game_1D92F0` | `0x1ABE40` | [surface_splash_trails.c](../../../src/game/surface_splash_trails.c) | 4 | `actor_create_water_splash` calls `surface_splash_create` at `0x151C9B18`. |
| `game_1D9A00` | `0x1AC550` | [splash_drops_and_beam_scale.c](../../../src/game/splash_drops_and_beam_scale.c) | 5 | The splash trail hits water and emits a drop. Other callbacks build a scaled billboard, expand it and limit alpha. |
| `game_1D9F10` | `0x1ACA60` | [climb_rope_and_rider.c](../../../src/game/climb_rope_and_rider.c) | 14 | The rope rider tests eligibility, grabs, releases and positions the rider. The companion climb rope routines create, draw and find the rope. |
| `game_1DBB60` | `0x1AE6B0` | [actor_splash_profile_1.c](../../../src/game/actor_splash_profile_1.c) | 1 | The word at `0x8008B028` points to `actor_state_splash_profile_1`. |
| `game_1DBC60` | `0x1AE7B0` | [actor_impact_drip.c](../../../src/game/actor_impact_drip.c) | 1 | `actor_impact_create_drip_and_trails` calls `actor_create_impact_drip` at `0x15194458`. |
| `game_1DBD40` | `0x1AE890` | [impact_drip_trail.c](../../../src/game/impact_drip_trail.c) | 3 | The word at `0x80089A88` points to `blood_drip_emit_impact_liquid`. |
| `game_1DC720` | `0x1AF270` | [bite_drips.c](../../../src/game/bite_drips.c) | 3 | `actor_impact_start_bite_blood` calls `actor_create_bite_drip` at `0x151947F8`. |
| `game_1DC980` | `0x1AF4D0` | [actor_blood_row.c](../../../src/game/actor_blood_row.c) | 1 | `cutscene_handle_playback_event` calls `actor_create_blood_from_row` at `0x15029598`. |
| `game_1DCA70` | `0x1AF5C0` | [dinosaur_ground_effects.c](../../../src/game/dinosaur_ground_effects.c) | 7 | The word at `0x8008A09C` points to `dinosaur_select_ground_effect`. |
| `game_1DD500` | `0x1B0050` | [bite_blood_and_splatter.c](../../../src/game/bite_blood_and_splatter.c) | 13 | The bite callback creates and updates blood geometry, with separate attached and falling states. Wide splatter and a liquid trail point share this file. |
| `game_1DEF60` | `0x1B1AB0` | [joint_dust_pair.c](../../../src/game/joint_dust_pair.c) | 3 | The word at `0x8008F858` points to `actor_joint_dust_pair_create`. |
| `game_1DF510` | `0x1B2060` | [reins.c](../../../src/game/reins.c) | 9 | `actor_start_effect_reins` calls `reins_create`. The controller switches between the held and loose rope sets using the offsets at `0x800AA320`. |
| `game_1DFE00` | `0x1B2950` | [rein_line_draw_and_events.c](../../../src/game/rein_line_draw_and_events.c) | 5 | The rein line draws and handles events. The reins controller resolves the rope end and clears a slot here. |
| `game_1E0480` | `0x1B2FD0` | [rein_line_release.c](../../../src/game/rein_line_release.c) | 3 | The word at `0x8008A6D4` points to `rein_line_free_later`. |
| `game_1E04F0` | `0x1B3040` | [effect_follow_two_owners.c](../../../src/game/effect_follow_two_owners.c) | 1 | `effect_follow_two_owners` calls `effect_follow_owner_event` twice with separate owner fields. |
| `game_1E2180` | `0x1B4CD0` | [profile_drips.c](../../../src/game/profile_drips.c) | 3 | `actor_impact_blood_ahead` calls `actor_create_profile_drip` at `0x15194778`. |
| `game_1E2490` | `0x1B4FE0` | [grab_drips.c](../../../src/game/grab_drips.c) | 3 | `actor_maybe_create_grab_drip` calls `actor_create_grab_drip` at `0x151B5BD0`. |
| `game_1E26F0` | `0x1B5240` | [actor_pair_strand.c](../../../src/game/actor_pair_strand.c) | 3 | `cutscene_handle_playback_event` calls `actor_pair_strand_create` at `0x15027DEC`. |

## Projectiles, pickups and particles

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_1E3050` | `0x1B5BA0` | [grab_drip_request.c](../../../src/game/grab_drip_request.c) | 1 | `actor_event_grab_target` calls `actor_maybe_create_grab_drip` at `0x15072728`. |
| `game_1E30A0` | `0x1B5BF0` | [pulsing_model_2.c](../../../src/game/pulsing_model_2.c) | 4 | The word at `0x800898C4` points to `pulsing_model_2_update`. |
| `game_1E34C0` | `0x1B6010` | [pulsing_model_3.c](../../../src/game/pulsing_model_3.c) | 2 | The word at `0x800898C8` points to `pulsing_model_3_update`. |
| `game_1E5820` | `0x1B8370` | [linked_trail_release.c](../../../src/game/linked_trail_release.c) | 3 | The word at `0x8008A330` points to `linked_trail_free_later`. |
| `game_1E58B0` | `0x1B8400` | [rocket_ribbon_and_smoke.c](../../../src/game/rocket_ribbon_and_smoke.c) | 6 | `rocket_create` calls `rocket_create_ribbon` at `0x151C0E10`. |
| `game_1E5FF0` | `0x1B8B40` | [effect_bob_and_spin.c](../../../src/game/effect_bob_and_spin.c) | 4 | Model, sprite, animated model and beam callbacks bob their objects and add spin or wobble. |
| `game_1E6260` | `0x1B8DB0` | [swinging_beam_lamp.c](../../../src/game/swinging_beam_lamp.c) | 2 | `zone_light_start_swinging_beam_lamp_0` calls `swinging_beam_lamp_create` at `0x1500982C`. |
| `game_1E67C0` | `0x1B9310` | [swinging_beam_lamp_matrix.c](../../../src/game/swinging_beam_lamp_matrix.c) | 2 | The word at `0x8008999C` points to `swinging_beam_lamp_build_matrix`. |
| `game_1E6B10` | `0x1B9660` | [swinging_beam_lamp_ramp.c](../../../src/game/swinging_beam_lamp_ramp.c) | 1 | `model_effect_call_event` calls `swinging_beam_lamp_start_ramp` at `0x151335C4`. |
| `game_1E6B40` | `0x1B9690` | [radial_sprites.c](../../../src/game/radial_sprites.c) | 4 | `actor_update_spinning_projectile` calls `radial_sprite_emitter_create` at `0x150C3A5C`. |
| `game_1E73B0` | `0x1B9F00` | [vehicle_and_projectile_effects.c](../../../src/game/vehicle_and_projectile_effects.c) | 12 | Vehicle effects create a mesh, engine sound and light ray. The file also handles model fragments, segment explosions and lit projectiles. |
| `game_1E9820` | `0x1BC370` | [blood_trail_red_sprite.c](../../../src/game/blood_trail_red_sprite.c) | 1 | The word at `0x80089B0C` points to `blood_trail_emit_red_sprite`. |
| `game_1E9A30` | `0x1BC580` | [projectile_trails_and_twin_jets.c](../../../src/game/projectile_trails_and_twin_jets.c) | 19 | Blood and lit projectile trails check their owner. Smoke spray and the twin jet lifecycle follow in the same unit. |
| `game_1EB6C0` | `0x1BE210` | [twin_jet_sparks_and_glow.c](../../../src/game/twin_jet_sparks_and_glow.c) | 12 | The twin jet child callbacks update and free sparks and glows. The smoke spray event is also here. |
| `game_1EBD00` | `0x1BE850` | [life_pickup_create.c](../../../src/game/life_pickup_create.c) | 1 | `zone_create_life_pickup` calls `life_pickup_create` at `0x15013DC8`. |
| `game_1EBFD0` | `0x1BEB20` | [life_pickup_update.c](../../../src/game/life_pickup_update.c) | 4 | The word at `0x8008ADA8` points to `life_pickup_build_matrix`. |
| `game_1EC390` | `0x1BEEE0` | [life_pickup_and_lives_display.c](../../../src/game/life_pickup_and_lives_display.c) | 6 | The pickup model and burst share this file with lives display creation, update and part release. |
| `game_1ED080` | `0x1BFBD0` | [lives_display_events.c](../../../src/game/lives_display_events.c) | 2 | The word at `0x8008A8D4` points to `lives_display_free`. |
| `game_1ED0F0` | `0x1BFC40` | [rockets_and_explosions.c](../../../src/game/rockets_and_explosions.c) | 25 | Explosion creation on the ground, in the air or on an actor leads into scorch, light and feedback effects. Rocket creation, path tests and release follow. |
| `game_1EF500` | `0x1C2050` | [bullet_motion_and_hits.c](../../../src/game/bullet_motion_and_hits.c) | 16 | Bullets test actors and world impacts while advancing their range and drift. Surface effects, sparks and a sweep emitter share the unit. |
| `game_1F1CD0` | `0x1C4820` | [bullet_sweep.c](../../../src/game/bullet_sweep.c) | 1 | The word at `0x8008A594` points to `bullet_sweep_update`. |
| `game_1F1F60` | `0x1C4AB0` | [bullet_trace.c](../../../src/game/bullet_trace.c) | 2 | `bullet_create` calls `bullet_trace_path` at `0x151C24FC`. |
| `game_1F2730` | `0x1C5280` | [attached_gun_and_stuffing.c](../../../src/game/attached_gun_and_stuffing.c) | 7 | The attached gun creates a muzzle flash and light. Further entries emit drops, stuffing sprites and a burst. |
| `game_1F3740` | `0x1C6290` | [tediz_shot_filter.c](../../../src/game/tediz_shot_filter.c) | 1 | The word at `0x80086C98` points to `shot_filter_exclude_tediz_set`. |
| `game_1F3780` | `0x1C62D0` | [twin_gun.c](../../../src/game/twin_gun.c) | 6 | `actor_callback_fire_twin_gun` calls `twin_gun_fire` at `0x1506FBD0`. |
| `game_1F4350` | `0x1C6EA0` | [player_animation_e9_model.c](../../../src/game/player_animation_e9_model.c) | 2 | `player_choose_animation` calls `player_create_animation_e9_model` at `0x1506028C`. |
| `game_1FA770` | `0x1CD2C0` | [liquid_column.c](../../../src/game/liquid_column.c) | 14 | Zone initialization creates the column. Its routines update points, draw and fade, test actors and process start or stop events. |
| `game_1FBB80` | `0x1CE6D0` | [ground_beam_emitter.c](../../../src/game/ground_beam_emitter.c) | 1 | The word at `0x8008A56C` points to `ground_beam_emitter_update`. |
| `game_1FBED0` | `0x1CEA20` | [beam_height_and_trail_creation.c](../../../src/game/beam_height_and_trail_creation.c) | 2 | The beam callback integrates height and fades. The other entry starts a trail on an actor or sprite. |
| `game_1FC0C0` | `0x1CEC10` | [ribbon_trail_sample.c](../../../src/game/ribbon_trail_sample.c) | 2 | `trail_create_from_actor_or_sprite` calls `trail_get_actor_or_sprite_position` at `0x151CEB80`. |
| `game_1FC5D0` | `0x1CF120` | [ribbon_trail_wave.c](../../../src/game/ribbon_trail_wave.c) | 1 | The word at `0x8008A290` points to `ribbon_trail_trim_and_wave`. |
| `game_1FC830` | `0x1CF380` | [joint_strands_and_ground_tracks.c](../../../src/game/joint_strands_and_ground_tracks.c) | 25 | Ribbon drawing, ground vapor and a model `0x25` burst precede joint strands, joint spray and ground track strips. |
| `game_1FEA80` | `0x1D15D0` | [ground_track_strips.c](../../../src/game/ground_track_strips.c) | 6 | The word at `0x8008A280` points to `ground_track_sample`. |
| `game_1FF760` | `0x1D22B0` | [model_44_death_burst.c](../../../src/game/model_44_death_burst.c) | 1 | `actor_create_death_effect` calls `actor_death_model_44_burst` at `0x1507DB14`. |
| `game_1FFB70` | `0x1D26C0` | [scrolling_overlay.c](../../../src/game/scrolling_overlay.c) | 4 | `event_create_effect` calls `scrolling_overlay_create` at `0x1509D6F8`. |
| `game_1FFF60` | `0x1D2AB0` | [particle_lists.c](../../../src/game/particle_lists.c) | 19 | Point allocation and particle creation support list add, remove, update, event dispatch and destruction by owner. |
| `game_200930` | `0x1D3480` | [gunfire_and_explosion_effects.c](../../../src/game/gunfire_and_explosion_effects.c) | 28 | Gun helpers aim and apply hits, create smoke and casings and spend a round. Explosions add lights, shake and sparks. The last entries select a buffer and release slots. |

## Overlays, saves and menus

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_203340` | `0x1D5E90` | [framebuffer_motion_blur.c](../../../src/game/framebuffer_motion_blur.c) | 5 | The overlay draw uses the framebuffer copy and blur. Motion trail routines blend and draw the buffer. |
| `game_203E20` | `0x1D6970` | [sway_pickup_and_money_effects.c](../../../src/game/sway_pickup_and_money_effects.c) | 3 | Sway contact effects for Volcano Race, health pickup emission and the money display creator are the three entries. |
| `game_204310` | `0x1D6E60` | [money_display.c](../../../src/game/money_display.c) | 4 | The money transform and caption draw share the unit with a caption owner event and texture pair binding. |
| `game_204660` | `0x1D71B0` | [follow_trails.c](../../../src/game/follow_trails.c) | 23 | Attachment effects start and stop point trails. The file checks actor state, then samples, trims, draws and releases strips. |
| `game_205C90` | `0x1D87E0` | [rumble_effects.c](../../../src/game/rumble_effects.c) | 11 | `level_load` destroys active rumble effects. The callback at `0x8008FCC0` updates the effect from its position. |
| `game_2062D0` | `0x1D8E20` | [liquid_effects.c](../../../src/game/liquid_effects.c) | 62 | The liquid kind selects drop and splat textures and mist color. The file also creates splashes, trails, ripples, hit sprites and wound sprays. |
| `game_209B50` | `0x1DC6A0` | [smoke_vent_emitter.c](../../../src/game/smoke_vent_emitter.c) | 3 | `cutscene_handle_playback_event` calls `smoke_vent_create` at `0x15027254`. |
| `game_20A290` | `0x1DCDE0` | [actor_kind_35_burst.c](../../../src/game/actor_kind_35_burst.c) | 1 | `projectile_update_motion_and_hits` calls `actor_kind_35_model_burst` at `0x1505587C`. |
| `game_20A3A0` | `0x1DCEF0` | [eeprom_write_request.c](../../../src/game/eeprom_write_request.c) | 2 | `save_write_slot` calls `eeprom_write_start` at `0x15007040`. |
| `game_20A990` | `0x1DD4E0` | [eeprom_write_and_demo_input.c](../../../src/game/eeprom_write_and_demo_input.c) | 4 | `save_write_slot` reaches osEepromWrite. The pack and status entries keep their SDK names. `demo_read_input` shares this reviewed unit. |
| `game_20AE20` | `0x1DD970` | [options_and_menu_dma.c](../../../src/game/options_and_menu_dma.c) | 3 | The main loop reaches the option reset helpers. The menu DMA offset inversion follows them. |
| `game_20B050` | `0x1DDBA0` | [quit_to_title.c](../../../src/game/quit_to_title.c) | 1 | The quit routine requests a level change and resets player pads. |
| `game_215960` | `0x1E84B0` | [menu_and_hud_draw.c](../../../src/game/menu_and_hud_draw.c) | 27 | `game_update_message` calls `menu_draw`. Menu and HUD passes share the unit with tiled images, UI models, text entry, save slot drawing and cheat flag reset. |
