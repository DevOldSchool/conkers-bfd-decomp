# GAME source file names

[Folder guide](../../../src/game/README.md) · [Names and their evidence](README.md) · [Source-unit workflow](../../decompilation-workflow.md#rename-reviewed-game-files)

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
- [Shared systems and gameplay](#shared-systems-and-gameplay)
- [Previously named files](#previously-named-files)

These names describe the reconstructed US files. An old stem identifies the
unit in earlier boundary studies and comments in maintained assembly. The US
start is the offset in decompressed GAME code. The unit keeps its original
range, ordered work IDs, boundary evidence and integration state. A second
link marks the maintained assembly that implements a C inventory file.

Paths start at [src/game/](../../../src/game/). Check each file against
its [ordered members](../../../progress/source_units.json). The evidence
column records calls, data words or operations in the implementation.
Addresses there are US runtime addresses. For a level callback, check the
selecting row against the [scene header evidence](level_functions.md).
An empty callback can be named
by its known slot without inferring behavior from the return instruction.

The [data owner list](../data-layout/game_unit_data.md) and
[linker script](../../../config/game/us-rodata.ld) identify objects by basename.
Moving a file into a folder leaves its section labels and base symbols intact.

## Level setup and frame loop

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_2D4B0` | `0x000000` | [audio/music_init.c](../../../src/game/audio/music_init.c) | 1 | `game_main` calls `music_init` at `0x150078BC`. |
| `game_2D540` | `0x000090` | [levels/level_music_and_views.c](../../../src/game/levels/level_music_and_views.c) | 3 | `game_start_at_level` releases stopped music. `level_load` starts level music and initializes view lights and planes. |
| `game_2DDF0` | `0x000940` | [rendering/view_tint_reset.c](../../../src/game/rendering/view_tint_reset.c) | 1 | `views_init_level_lights_and_planes` calls `views_reset_tint` at `0x1500076C`. |
| `game_2DF70` | `0x000AC0` | [levels/level_geometry.c](../../../src/game/levels/level_geometry.c) | 27 | `level_load` initializes the sky. `collision_build_trees` uses the tree builder and visibility loader in this file. |
| `game_30E90` | `0x0039E0` | [placed_objects/placed_object_loading.c](../../../src/game/placed_objects/placed_object_loading.c) | 9 | `level_load` loads placed objects and caches mesh pointers. `level_load_model` also uses the display-list relocation code here. |
| `game_32200` | `0x004D50` | [weapons/slingshot_band_init.c](../../../src/game/weapons/slingshot_band_init.c) | 1 | `level_load` calls `slingshot_init_band_vertices` at `0x15008010`. |
| `game_322B0` | `0x004E00` | [actors/detached_parts_and_actor_matrices.c](../../../src/game/actors/detached_parts_and_actor_matrices.c) | 2 | `level_load` resets detached parts and allocates the two matrix buffers sized by the scene header. |
| `game_323B0` | `0x004F00` | [actors/actor_attachment_reset.c](../../../src/game/actors/actor_attachment_reset.c) | 2 | `level_load` calls `actor_attachments_reset` at `0x15007DD8`. |
| `game_323E0` | `0x004F30` | [models/model_resource_tables.c](../../../src/game/models/model_resource_tables.c) | 1 | `spawns_load_level` calls `model_reset_resource_tables` at `0x150169B0`. |
| `game_32490` | `0x004FE0` | [levels/target_points.c](../../../src/game/levels/target_points.c) | 1 | `effects_init_level` calls `target_points_load` at `0x1500E50C`. |
| `game_32720` | `0x005270` | [actors/actor_cull_reset.c](../../../src/game/actors/actor_cull_reset.c) | 1 | `game_start_at_level` calls `actor_reset_cull_candidates` at `0x15007AC0`. |
| `game_32740` | `0x005290` | [camera/camera_setup.c](../../../src/game/camera/camera_setup.c) | 3 | `level_load` calls `cameras_init_level` at `0x15007EE0`. |
| `game_32F10` | `0x005A60` | [camera/level_camera_callbacks.c](../../../src/game/camera/level_camera_callbacks.c) | 1 | `camera_init` calls `camera_run_level_init`, which dispatches through `gLevelCameraInitCallbacks` at `0x80082B40`. |
| `game_32F60` | `0x005AB0` | [camera/camera_init_cog_land_and_windmill.c](../../../src/game/camera/camera_init_cog_land_and_windmill.c) | 2 | Camera initializer rows 1, 2 (`0x80082B44`, `0x80082B48`). |
| `game_32FB0` | `0x005B00` | [camera/camera_init_dog_fish.c](../../../src/game/camera/camera_init_dog_fish.c) | 1 | Camera initializer row 3 (`0x80082B4C`). |
| `game_32FC0` | `0x005B10` | [camera/camera_init_tank_factory.c](../../../src/game/camera/camera_init_tank_factory.c) | 1 | Camera initializer row 4 (`0x80082B50`). |
| `game_33000` | `0x005B50` | [camera/camera_init_barn_outside.c](../../../src/game/camera/camera_init_barn_outside.c) | 1 | Camera initializer row 5 (`0x80082B54`). |
| `game_33010` | `0x005B60` | [camera/camera_init_dino_arena.c](../../../src/game/camera/camera_init_dino_arena.c) | 1 | Camera initializer row 6 (`0x80082B58`). |
| `game_33020` | `0x005B70` | [camera/camera_init_barn_inside.c](../../../src/game/camera/camera_init_barn_inside.c) | 1 | Camera initializer row 7 (`0x80082B5C`). |
| `game_33080` | `0x005BD0` | [camera/camera_init_heist.c](../../../src/game/camera/camera_init_heist.c) | 1 | Camera initializer row 8 (`0x80082B60`). |
| `game_330E0` | `0x005C30` | [camera/camera_init_tunnels.c](../../../src/game/camera/camera_init_tunnels.c) | 1 | Camera initializer row 9 (`0x80082B64`). |
| `game_33130` | `0x005C80` | [camera/camera_init_tank_and_canyon.c](../../../src/game/camera/camera_init_tank_and_canyon.c) | 2 | Camera initializer rows 10, 11 (`0x80082B68`, `0x80082B6C`). |
| `game_331B0` | `0x005D00` | [camera/camera_init_war.c](../../../src/game/camera/camera_init_war.c) | 1 | Camera initializer row 12 (`0x80082B70`). |
| `game_33210` | `0x005D60` | [camera/camera_init_poo_cabin_and_warboss.c](../../../src/game/camera/camera_init_poo_cabin_and_warboss.c) | 2 | Camera initializer rows 13, 14 (`0x80082B74`, `0x80082B78`). |
| `game_33260` | `0x005DB0` | [camera/camera_init_arena.c](../../../src/game/camera/camera_init_arena.c) | 1 | Camera initializer row 15 (`0x80082B7C`). |
| `game_332E0` | `0x005E30` | [camera/camera_init_volcano_race.c](../../../src/game/camera/camera_init_volcano_race.c) | 1 | Camera initializer row 16 (`0x80082B80`). |
| `game_33320` | `0x005E70` | [camera/camera_init_training_and_distance_reset.c](../../../src/game/camera/camera_init_training_and_distance_reset.c) | 2 | Camera initializer rows 17, 18 (`0x80082B84`, `0x80082B88`). |
| `game_33390` | `0x005EE0` | [camera/camera_init_distance_2_angle_1.c](../../../src/game/camera/camera_init_distance_2_angle_1.c) | 1 | Camera initializer row 19 (`0x80082B8C`). |
| `game_333D0` | `0x005F20` | [camera/camera_init_distance_3_angle_1.c](../../../src/game/camera/camera_init_distance_3_angle_1.c) | 1 | Camera initializer row 20 (`0x80082B90`). |
| `game_33410` | `0x005F60` | [camera/camera_init_u_bend.c](../../../src/game/camera/camera_init_u_bend.c) | 1 | Camera initializer row 21 (`0x80082B94`). |
| `game_33450` | `0x005FA0` | [camera/camera_init_horror_intro.c](../../../src/game/camera/camera_init_horror_intro.c) | 1 | Camera initializer row 22 (`0x80082B98`). |
| `game_33460` | `0x005FB0` | [camera/camera_init_raptor.c](../../../src/game/camera/camera_init_raptor.c) | 1 | Camera initializer row 23 (`0x80082B9C`). |
| `game_334C0` | `0x006010` | [camera/camera_init_safe_and_nursery.c](../../../src/game/camera/camera_init_safe_and_nursery.c) | 2 | Camera initializer rows 24, 25 (`0x80082BA0`, `0x80082BA4`). |
| `game_33620` | `0x006170` | [camera/camera_init_presets_0_and_2.c](../../../src/game/camera/camera_init_presets_0_and_2.c) | 1 | Camera initializer row 26 (`0x80082BA8`). |
| `game_33660` | `0x0061B0` | [system/controller_init.c](../../../src/game/system/controller_init.c) | 2 | `game_main` calls `serial_init` at `0x150078D8`. |
| `game_34ED0` | `0x007A20` | [system/game_bss_clear.c](../../../src/game/system/game_bss_clear.c) | 1 | `game_main` calls `game_clear_bss` at `0x15007858`. |
| `game_34F20` | `0x007A70` | [levels/level_start.c](../../../src/game/levels/level_start.c) | 6 | `game_main` enters `game_start_at_level`. This unit loads the level, clears transient pointers and starts pending cutscenes. |
| `game_357F0` | `0x008340` | [zones/zone_sampling.c](../../../src/game/zones/zone_sampling.c) | 1 | `zone_spawn_from_nine_models` calls `zone_sample_xz_and_heights` at `0x1500C428`. |
| `game_35CF0` | `0x008840` | [effects/fire/ground_fire_reset.c](../../../src/game/effects/fire/ground_fire_reset.c) | 1 | `level_load` calls `ground_fire_sweeps_reset` at `0x15007C48`. |
| `game_35D20` | `0x008870` | [effects/effect_reset_callbacks.c](../../../src/game/effects/effect_reset_callbacks.c) | 2 | `level_load` calls `effect_lists_reset` at `0x15007EB0`. |
| `game_35E80` | `0x0089D0` | [effects/particles/particle_emitter_reset.c](../../../src/game/effects/particles/particle_emitter_reset.c) | 1 | The word at `0x80082BD0` points to `particle_emitter_reset_elapsed_steps`. |
| `game_35EC0` | `0x008A10` | [effects/debris_and_fade_reset.c](../../../src/game/effects/debris_and_fade_reset.c) | 2 | `level_reset_effect_state` calls `debris_reset_targets` at `0x1500E5D0`. |
| `game_36040` | `0x008B90` | [effects/ground/buga_ground_init.c](../../../src/game/effects/ground/buga_ground_init.c) | 2 | `effects_init_level` calls `buga_ground_effects_init` at `0x1500E52C`. |
| `game_360A0` | `0x008BF0` | [effects/liquids/spray_emitter_diameter.c](../../../src/game/effects/liquids/spray_emitter_diameter.c) | 1 | The word at `0x80082F24` points to `spray_emitter_create_across_diameter`. |
| `game_36280` | `0x008DD0` | [models/model_morph_reset.c](../../../src/game/models/model_morph_reset.c) | 1 | `level_load` calls `model_morph_cache_reset` at `0x15007FC4`. |
| `game_362B0` | `0x008E00` | [effects/scenery/wave_surface_banks.c](../../../src/game/effects/scenery/wave_surface_banks.c) | 2 | `level_w5_bank_entrance_init` calls `wave_surface_reset` at `0x15011368`. |
| `game_36600` | `0x009150` | [effects/lighting/flare_init.c](../../../src/game/effects/lighting/flare_init.c) | 1 | `level_load` calls `flares_init` at `0x15007FB0`. |
| `game_36680` | `0x0091D0` | [zones/zone_lights_and_ground_sprites.c](../../../src/game/zones/zone_lights_and_ground_sprites.c) | 82 | `zones_setup_lights` selects the light and ambient effects. The remaining routines scatter, place and reset ground sprites. |
| `game_39690` | `0x00C1E0` | [effects/scenery/flock_reset.c](../../../src/game/effects/scenery/flock_reset.c) | 1 | `level_load` calls `creature_flock_reset` at `0x15008000`. |
| `game_39750` | `0x00C2A0` | [zones/zone_model_and_sprite_spawns.c](../../../src/game/zones/zone_model_and_sprite_spawns.c) | 7 | Zone callbacks choose models, beams and bobbing sprites. `level_load` resets the resource list. |
| `game_3B920` | `0x00E470` | [effects/level_effect_setup.c](../../../src/game/effects/level_effect_setup.c) | 1 | `level_load` calls `effects_init_level`, which uses the scene initializer table at `0x80082D90`. |
| `game_3BA70` | `0x00E5C0` | [levels/level_effect_defaults.c](../../../src/game/levels/level_effect_defaults.c) | 6 | `effects_init_level` resets effect state here. The same unit sets detail and initializes Training, the Windmill and Bee Cavern. |
| `game_3BFD0` | `0x00EB20` | [levels/level_init_barn_inside.c](../../../src/game/levels/level_init_barn_inside.c) | 1 | Row 3 of `gLevelInitCallbacks` points at this empty entry. The Barn Inside scene header selects that row. |
| `game_3BFE0` | `0x00EB30` | [levels/level_init_barn_outside.c](../../../src/game/levels/level_init_barn_outside.c) | 2 | Level initializer row 4 (`0x80082DA0`). |
| `game_3C230` | `0x00ED80` | [levels/level_init_barn_arena.c](../../../src/game/levels/level_init_barn_arena.c) | 3 | `actor_start_effect_random_sparks` calls `actor_spark_bursts_create` at `0x1514DC44`. |
| `game_3C3D0` | `0x00EF20` | [levels/level_init_bronto_cavern.c](../../../src/game/levels/level_init_bronto_cavern.c) | 1 | Level initializer row 5 (`0x80082DA4`). |
| `game_3C6C0` | `0x00F210` | [levels/level_init_bronto_throat.c](../../../src/game/levels/level_init_bronto_throat.c) | 1 | Level initializer row 34 (`0x80082E18`). |
| `game_3C740` | `0x00F290` | [levels/level_init_dog_fish.c](../../../src/game/levels/level_init_dog_fish.c) | 3 | Level initializer row 8 (`0x80082DB0`). |
| `game_3CE80` | `0x00F9D0` | [levels/level_init_cog_land.c](../../../src/game/levels/level_init_cog_land.c) | 2 | Level initializer row 11 (`0x80082DBC`). |
| `game_3D2E0` | `0x00FE30` | [levels/level_init_dino_arena.c](../../../src/game/levels/level_init_dino_arena.c) | 3 | Level initializer row 12 (`0x80082DC0`). |
| `game_3D5C0` | `0x010110` | [levels/level_init_poo_cabin.c](../../../src/game/levels/level_init_poo_cabin.c) | 1 | Level initializer row 19 (`0x80082DDC`). |
| `game_3D6F0` | `0x010240` | [levels/level_init_volcano_race.c](../../../src/game/levels/level_init_volcano_race.c) | 1 | Level initializer row 24 (`0x80082DF0`). |
| `game_3D770` | `0x0102C0` | [levels/level_init_rock_solid.c](../../../src/game/levels/level_init_rock_solid.c) | 1 | Level initializer row 27 (`0x80082DFC`). |
| `game_3D780` | `0x0102D0` | [levels/level_init_poo_boss_and_u_bend.c](../../../src/game/levels/level_init_poo_boss_and_u_bend.c) | 2 | Level initializer rows 30, 32 (`0x80082E08`, `0x80082E10`). |
| `game_3D9A0` | `0x0104F0` | [levels/level_init_harbour_and_boiler_room.c](../../../src/game/levels/level_init_harbour_and_boiler_room.c) | 3 | The word at `0x80082DCC` points to `level_w2_harbour_init`. |
| `game_3DB30` | `0x010680` | [levels/level_init_outside_molehole.c](../../../src/game/levels/level_init_outside_molehole.c) | 1 | Level initializer row 6 (`0x80082DA8`). |
| `game_3DB50` | `0x0106A0` | [levels/level_init_slot_7.c](../../../src/game/levels/level_init_slot_7.c) | 1 | Row 7 of `gLevelInitCallbacks` at `0x80082DAC` selects this empty entry. The name records only the row. |
| `game_3DB60` | `0x0106B0` | [levels/level_init_tank_factory.c](../../../src/game/levels/level_init_tank_factory.c) | 1 | Level initializer row 10 (`0x80082DB8`). |
| `game_3DB80` | `0x0106D0` | [effects/particles/zone_green_vapor.c](../../../src/game/effects/particles/zone_green_vapor.c) | 1 | The word at `0x80082EF4` points to `zone_create_green_vapor_emitter`. |
| `game_3DC30` | `0x010780` | [levels/level_init_warboss_canyon_and_machine_gun_nest.c](../../../src/game/levels/level_init_warboss_canyon_and_machine_gun_nest.c) | 3 | Level initializer rows 18, 20, 22 (`0x80082DD8`, `0x80082DE0`, `0x80082DE8`). |
| `game_3DF10` | `0x010A60` | [levels/level_init_lab.c](../../../src/game/levels/level_init_lab.c) | 1 | Level initializer row 23 (`0x80082DEC`). |
| `game_3E460` | `0x010FB0` | [levels/level_init_haunted_house.c](../../../src/game/levels/level_init_haunted_house.c) | 1 | Level initializer row 33 (`0x80082E14`). |
| `game_3E5A0` | `0x0110F0` | [levels/level_init_haunted_outhouse.c](../../../src/game/levels/level_init_haunted_outhouse.c) | 1 | Level initializer row 35 (`0x80082E1C`). |
| `game_3E620` | `0x011170` | [levels/level_init_horror_intro.c](../../../src/game/levels/level_init_horror_intro.c) | 1 | Level initializer row 37 (`0x80082E24`). |
| `game_3E7E0` | `0x011330` | [levels/level_init_lift_tunnel.c](../../../src/game/levels/level_init_lift_tunnel.c) | 1 | Level initializer row 16 (`0x80082DD0`). |
| `game_3E810` | `0x011360` | [levels/level_init_bank_entrance.c](../../../src/game/levels/level_init_bank_entrance.c) | 1 | Level initializer row 31 (`0x80082E0C`). |
| `game_3E890` | `0x0113E0` | [levels/level_init_throne_room.c](../../../src/game/levels/level_init_throne_room.c) | 3 | Level initializer row 13 (`0x80082DC4`). |
| `game_3EFB0` | `0x011B00` | [levels/level_init_frontend.c](../../../src/game/levels/level_init_frontend.c) | 2 | Level initializer row 17 (`0x80082DD4`). |
| `game_3F0F0` | `0x011C40` | [levels/level_init_heist.c](../../../src/game/levels/level_init_heist.c) | 1 | Level initializer row 14 (`0x80082DC8`). |
| `game_3F120` | `0x011C70` | [levels/level_init_beach_and_volcano_race.c](../../../src/game/levels/level_init_beach_and_volcano_race.c) | 3 | The Beach and Volcano Race callbacks share this unit with the event-zone and actor sound reset. |
| `game_3F1F0` | `0x011D40` | [levels/level_init_war.c](../../../src/game/levels/level_init_war.c) | 2 | The word at `0x80082DF8` points to `level_wmp_main_war_init`. |
| `game_3F3D0` | `0x011F20` | [effects/lighting/ambient_bright_red_flicker.c](../../../src/game/effects/lighting/ambient_bright_red_flicker.c) | 1 | The word at `0x80082D6C` points to `zone_ambient_start_bright_red_flicker`. |
| `game_3F450` | `0x011FA0` | [effects/lighting/ambient_dim_red_flicker.c](../../../src/game/effects/lighting/ambient_dim_red_flicker.c) | 1 | The word at `0x80082D74` points to `zone_ambient_start_dim_red_flicker`. |
| `game_3F4D0` | `0x012020` | [effects/particles/zone_smoke_vent.c](../../../src/game/effects/particles/zone_smoke_vent.c) | 1 | The word at `0x8008F9A0` points to `zone_create_smoke_vent_scatter`. |
| `game_3F560` | `0x0120B0` | [effects/lighting/switched_light_and_body_drip.c](../../../src/game/effects/lighting/switched_light_and_body_drip.c) | 2 | The ambient light and body drip starters are separate callbacks. They share one reviewed file. |
| `game_3F670` | `0x0121C0` | [effects/lighting/spark_light_model.c](../../../src/game/effects/lighting/spark_light_model.c) | 1 | `zone_light_start_sparks_with_model` calls `spark_light_create_model` at `0x15009800`. |
| `game_3F820` | `0x012370` | [effects/projection_footsteps_and_sparks.c](../../../src/game/effects/projection_footsteps_and_sparks.c) | 3 | `effects_init_level`, `level_reset_effect_state` and the Barn Arena initializer call the projection, footstep and wall-spark routines respectively. |
| `game_3FBD0` | `0x012720` | [levels/level_default_liquid.c](../../../src/game/levels/level_default_liquid.c) | 1 | `effects_init_level` calls `level_default_liquid_kind` at `0x1500E4E4`. |
| `game_3FC20` | `0x012770` | [effects/level_effect_reset_hook.c](../../../src/game/effects/level_effect_reset_hook.c) | 1 | `level_reset_effect_state` calls this empty hook. Its caller establishes the phase. |
| `game_3FC30` | `0x012780` | [rendering/vertex_effect_reset.c](../../../src/game/rendering/vertex_effect_reset.c) | 1 | `level_load` calls `vertex_effects_reset` at `0x15007DB8`. |
| `game_3FC60` | `0x0127B0` | [rendering/level_vertex_colors.c](../../../src/game/rendering/level_vertex_colors.c) | 3 | `effects_init_level` calls `level_colors_init` at `0x1500E514`. |
| `game_40440` | `0x012F90` | [models/shared_model_reset.c](../../../src/game/models/shared_model_reset.c) | 1 | `level_load` calls `shared_model_reset` at `0x15007DA0`. |
| `game_40490` | `0x012FE0` | [zones/zone_effect_setup.c](../../../src/game/zones/zone_effect_setup.c) | 32 | `zones_run_init` dispatches by object type through the table at `0x80082E30`. The callbacks set up emitters, beams, ropes and zone state. |
| `game_42DC0` | `0x015910` | [ui/text_level_reset.c](../../../src/game/ui/text_level_reset.c) | 1 | `level_load` calls `text_reset_level_state` at `0x15007FE4`. |
| `game_42DD0` | `0x015920` | [ui/font_loading.c](../../../src/game/ui/font_loading.c) | 2 | `game_main` calls `font_load` at `0x150078F0`. |
| `game_43330` | `0x015E80` | [rendering/display_list_allocation.c](../../../src/game/rendering/display_list_allocation.c) | 1 | `level_load` calls `display_list_alloc` at `0x15007D6C`. |
| `game_433F0` | `0x015F40` | [rendering/multiplayer_view_layouts.c](../../../src/game/rendering/multiplayer_view_layouts.c) | 2 | `game_start_at_level` calls `multiplayer_update_flag` at `0x15007AE8`. |
| `game_43620` | `0x016170` | [audio/mp3_playback_init.c](../../../src/game/audio/mp3_playback_init.c) | 1 | `mp3_init_playback` clears `g_Mp3Vars`, allocates the stream state on the audio heap and sets the initial volume and pan. |
| `game_43760` | `0x0162B0` | [actors/actor_reset.c](../../../src/game/actors/actor_reset.c) | 1 | `level_load` calls `actors_reset` at `0x15007D74`. |
| `game_43820` | `0x016370` | [players/player_size_reset.c](../../../src/game/players/player_size_reset.c) | 1 | `level_load` calls `players_reset_size` at `0x15007EE8`. |
| `game_43880` | `0x0163D0` | [zones/zone_pillars.c](../../../src/game/zones/zone_pillars.c) | 1 | `level_load` calls `zones_load_pillars` at `0x15007F64`. |
| `game_439B0` | `0x016500` | [players/action_dialogue_setup.c](../../../src/game/players/action_dialogue_setup.c) | 2 | `level_load` calls `action_dialogue_reset` at `0x15007D88`. |
| `game_43B20` | `0x016670` | [players/respawn_points_and_idle_reset.c](../../../src/game/players/respawn_points_and_idle_reset.c) | 3 | `level_load` resets idle requests and loads respawn points. Level changes clear those points. |
| `game_43D00` | `0x016850` | [levels/spawn_data.c](../../../src/game/levels/spawn_data.c) | 3 | `level_load` calls `spawns_load_level` at `0x15007ED0`. |
| `game_447B0` | `0x017300` | [players/player_and_scene_setup.c](../../../src/game/players/player_and_scene_setup.c) | 5 | `game_start_at_level` initializes player state. `level_load` also loads and rebases the scene groups here. |
| `game_44A90` | `0x0175E0` | [ui/hud_reset.c](../../../src/game/ui/hud_reset.c) | 2 | `game_start_at_level` calls `player_reset_health_display` at `0x15007AF0`. |
| `game_44C40` | `0x017790` | [events/task_and_zone_setup.c](../../../src/game/events/task_and_zone_setup.c) | 6 | `game_start_at_level` calls `tasks_init`. The level loader calls `task_start_level_scripts` and `zones_load`. |
| `game_45880` | `0x0183D0` | [rendering/visibility_row_index.c](../../../src/game/rendering/visibility_row_index.c) · [assembly](../../../src/game/rendering/visibility_row_index.s) | 2 | `visibility_load_level` calls `visibility_index_rows`. It builds the decode tree and records the start of each compressed row. |
| `game_45B80` | `0x0186D0` | [system/game_main_loop.c](../../../src/game/system/game_main_loop.c) | 16 | `game_main` calls `game_run_level`, which coordinates updates, view passes, HUD drawing and frame timing. |
| `game_476D0` | `0x01A220` | [rendering/view_render_setup.c](../../../src/game/rendering/view_render_setup.c) | 11 | `level_load` calls `views_init` at `0x15007D98`. |
| `game_487D0` | `0x01B320` | [rendering/view_light_direction.c](../../../src/game/rendering/view_light_direction.c) | 2 | `camera_process_commands` calls `view_update_light_direction` at `0x15129750`. |
| `game_48B10` | `0x01B660` | [rendering/actor_vertex_colors.c](../../../src/game/rendering/actor_vertex_colors.c) | 1 | `actors_scroll_textures` calls `actor_apply_vertex_color_ramps` at `0x15061F58`. |
| `game_48FD0` | `0x01BB20` | [system/controller_rumble_and_saves.c](../../../src/game/system/controller_rumble_and_saves.c) | 8 | The controller read loop shares the serial interface with rumble commands and `save_process_request`. |
| `game_49BE0` | `0x01C730` | [levels/level_change_request.c](../../../src/game/levels/level_change_request.c) | 1 | `player_lose_life` calls `level_request_change` at `0x1507D610`. |

## Cutscenes, drawing, collision and math

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_49D10` | `0x01C860` | [levels/level_after_scenery_hook.c](../../../src/game/levels/level_after_scenery_hook.c) | 1 | `level_update` calls `level_after_scenery_noop` at `0x150192B8`. |
| `game_49D20` | `0x01C870` | [actors/actor_after_visibility_hook.c](../../../src/game/actors/actor_after_visibility_hook.c) | 1 | `level_update_actors` calls `actor_after_visibility_noop` at `0x15018E18`. |
| `game_49D30` | `0x01C880` | [cutscenes/cutscene_tracks.c](../../../src/game/cutscenes/cutscene_tracks.c) | 57 | Cutscene start, skip and end manage the path cache, track actors and enabled objects. This unit also begins with display list submission and microcode loading. |
| `game_50D20` | `0x023870` | [cutscenes/cutscene_spawn_binding.c](../../../src/game/cutscenes/cutscene_spawn_binding.c) | 1 | The callback at `0x80084100` finds the spawn index and binds its actor to track 5 for level 11, scene 2. |
| `game_50D80` | `0x0238D0` | [cutscenes/cutscene_events.c](../../../src/game/cutscenes/cutscene_events.c) | 11 | `cutscene_start` calls `cutscene_after_path_measure_noop` at `0x1501D9FC`. |
| `game_58F80` | `0x02BAD0` | [actors/actor_draw_and_pose.c](../../../src/game/actors/actor_draw_and_pose.c) | 38 | The scene pass calls `actor_draw_all`. The same unit builds poses, converts matrices, tracks tint and visibility, and applies platform motion. |
| `game_5D2C0` | `0x02FE10` | [actors/actor_attachments.c](../../../src/game/actors/actor_attachments.c) | 40 | `attachment_create` and `attachment_destroy` bracket placement, matrix resolution and draw. The update table begins at `0x800841C0` with an unused slot. |
| `game_61490` | `0x033FE0` | [animation/actor_joint_commands.c](../../../src/game/animation/actor_joint_commands.c) | 5 | `actor_build_joint_matrices` calls `actor_build_joint_commands` at `0x1502DD84`. |
| `game_61950` | `0x0344A0` | [animation/actor_joint_adjustments.c](../../../src/game/animation/actor_joint_adjustments.c) | 5 | `actor_build_joint_commands` calls `model_append_paired_angles` at `0x150340EC`. |
| `game_61D10` | `0x034860` | [animation/model_joint_offsets.c](../../../src/game/animation/model_joint_offsets.c) | 2 | `actor_build_joint_commands` calls `actor_append_model_joint_angles` at `0x15034198`. |
| `game_623D0` | `0x034F20` | [rendering/actor_reflections.c](../../../src/game/rendering/actor_reflections.c) | 8 | `level_update` calls `actor_reflections_reset` at `0x15019168`. |
| `game_637C0` | `0x036310` | [animation/camera_facing_joint.c](../../../src/game/animation/camera_facing_joint.c) | 1 | `actor_adjust_joint_matrices` calls `actor_face_joint_to_camera` at `0x150346C8`. |
| `game_63A20` | `0x036570` | [weapons/slingshot_bands.c](../../../src/game/weapons/slingshot_bands.c) | 2 | `actor_draw_all` calls `slingshot_draw_bands` at `0x1502BCAC`. |
| `game_68C70` | `0x03B7C0` | [animation/actor_joint_chains.c](../../../src/game/animation/actor_joint_chains.c) | 5 | `actor_update_pose_flags` calls `actor_check_chain_suppression` at `0x150627E0`. |
| `game_6A3D0` | `0x03CF20` | [models/model_resources.c](../../../src/game/models/model_resources.c) | 15 | `actor_build_joint_matrices` loads bank 01 resources. The unit also relocates display lists, shares animation routes and manages flat textures. |
| `game_6B280` | `0x03DDD0` | [levels/target_point_removal.c](../../../src/game/levels/target_point_removal.c) | 1 | `scene_group_remove_by_member` calls `target_point_remove` at `0x1508EF00`. |
| `game_6B320` | `0x03DE70` | [actors/detached_parts.c](../../../src/game/actors/detached_parts.c) | 23 | `actor_script_detach_parts` invokes the part system. It captures transforms and integrates and bounces detached parts. Two empty entries retain their address names. |
| `game_6C960` | `0x03F4B0` | [models/attached_models.c](../../../src/game/models/attached_models.c) | 4 | `attachment_update_all` calls `attached_model_build_matrices` at `0x150309EC`. |
| `game_6CCB0` | `0x03F800` | [rendering/visibility_culling.c](../../../src/game/rendering/visibility_culling.c) | 3 | `placed_object_update_visibility` calls `visibility_cull_point_xz` at `0x15112C38`. |
| `game_6CEA0` | `0x03F9F0` | [ui/task_list.c](../../../src/game/ui/task_list.c) | 3 | `game_start_at_level` calls `task_list_reset_motion` at `0x15007A8C`. |
| `game_6E240` | `0x040D90` | [rendering/framebuffer_squares.c](../../../src/game/rendering/framebuffer_squares.c) | 4 | The solid and outline routines write both color buffers and clear depth for the square. The same file ends with a fixed spin delay. |
| `game_6E770` | `0x0412C0` | [ui/font8x12.c](../../../src/game/ui/font8x12.c) | 4 | `font8x12_draw_text` advances by 8 per character. The 80-character index and glyph texture share the data range starting at `0x800848D0`. |
| `game_6EA90` | `0x0415E0` | [ui/text_layout_and_draw.c](../../../src/game/ui/text_layout_and_draw.c) | 4 | `hud_draw_queued_layouts` calls `text_draw` at `0x15043644`. |
| `game_70200` | `0x042D50` | [ui/hud_layouts_and_ring_buffer.c](../../../src/game/ui/hud_layouts_and_ring_buffer.c) | 16 | The main loop initializes HUD layouts. Queued draws share the file with the ring buffer read, skip and write operations. |
| `game_71240` | `0x043D90` | [math/matrix_transforms.c](../../../src/game/math/matrix_transforms.c) | 6 | `air_gauge_draw` uses the fixed transform. `actor_apply_joint_chain` scales and translates, and `actor_face_joint_to_camera` uses the look-at transform. |
| `game_71770` | `0x0442C0` | [math/matrix_local_translation.c](../../../src/game/math/matrix_local_translation.c) | 1 | `placed_objects_build_draw_matrices` calls `matrix_translate_local` at `0x151134A8`. |
| `game_71820` | `0x044370` | [collision/collision_queries_and_triggers.c](../../../src/game/collision/collision_queries_and_triggers.c) | 43 | Actor and level triangle tests, ground and ceiling searches and trigger callbacks share this unit with four look-at view matrix builders. |
| `game_75810` | `0x048360` | [math/clamped_inverse_trig.c](../../../src/game/math/clamped_inverse_trig.c) | 2 | `math_atan2` calls `math_acos_clamped` at `0x15048544`. |
| `game_75950` | `0x0484A0` | [math/math_atan2.c](../../../src/game/math/math_atan2.c) | 1 | `camera_update_pitch` calls `math_atan2` at `0x1512529C`. |
| `game_75A90` | `0x0485E0` | [math/fixed_inverse_trig.c](../../../src/game/math/fixed_inverse_trig.c) | 3 | `math_acos_clamped` calls `math_acos_fixed` at `0x150483C8`. |
| `game_75BD0` | `0x048720` | [math/degree_angles.c](../../../src/game/math/degree_angles.c) | 2 | `camera_update_blend` calls `math_lerp_degrees` at `0x151282C4`. |
| `game_75C90` | `0x0487E0` | [math/asin_lookup.c](../../../src/game/math/asin_lookup.c) | 3 | `matrix_decompose` calls `math_asin_lookup` at `0x1503E774`. |
| `game_75E60` | `0x0489B0` | [math/byte_angles.c](../../../src/game/math/byte_angles.c) | 4 | `actors_scroll_textures` calls `math_cos_byte` at `0x15061F1C`. |
| `game_75FC0` | `0x048B10` | [math/vector_math.c](../../../src/game/math/vector_math.c) | 10 | Vector arithmetic, normalization and direction queries accompany rigid matrix inversion and inverse sine. |
| `game_76710` | `0x049260` | [collision/collision_triangle_bounds.c](../../../src/game/collision/collision_triangle_bounds.c) | 3 | `collision_tree_write_triangles` calls `collision_box_rejects_triangle` at `0x150021A0`. |
| `game_768F0` | `0x049440` | [math/matrix_depth_test.c](../../../src/game/math/matrix_depth_test.c) | 1 | `actor_run_script_movement` calls `matrix_depth_in_bounds` at `0x150577FC`. |
| `game_76A60` | `0x0495B0` | [math/math_springs.c](../../../src/game/math/math_springs.c) | 2 | `camera_update_aim_mode` calls `math_spring_to_target` at `0x151234A4`. |
| `game_76C90` | `0x0497E0` | [math/catmull_rom.c](../../../src/game/math/catmull_rom.c) | 2 | `cutscene_update_paths` calls `math_catmull_rom` at `0x1501F358`. |
| `game_76E50` | `0x0499A0` | [math/affine_inverse.c](../../../src/game/math/affine_inverse.c) | 1 | `detached_part_capture_transform` calls `matrix_invert_affine` at `0x1503E490`. |
| `game_770F0` | `0x049C40` | [math/quaternion_math.c](../../../src/game/math/quaternion_math.c) | 4 | `actor_look_update_joint` calls `quaternion_align_sign` at `0x150397C8`. |
| `game_778B0` | `0x04A400` | [math/math_pow.c](../../../src/game/math/math_pow.c) | 1 | `math_pow` handles integer powers by multiplication or division and fractional powers through `math_natural_log` and `math_exp`. |
| `game_77A90` | `0x04A5E0` | [math/math_tan.c](../../../src/game/math/math_tan.c) | 1 | `math_tan` divides `sinf` by `cosf` of the same angle. |

## Actors, players and paths

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_7F710` | `0x052260` | [players/player_lift_and_actor_motion.c](../../../src/game/players/player_lift_and_actor_motion.c) | 6 | `player_update` reaches the lift and water helpers. Adjacent state callbacks handle actor removal, travel pitch and root offset. |
| `game_7FA40` | `0x052590` | [actors/actor_scripted_movement.c](../../../src/game/actors/actor_scripted_movement.c) | 1 | `tank_update` calls `actor_update_scripted_movement` at `0x150EDD84`. |
| `game_7FC10` | `0x052760` | [actors/actor_flight_motion.c](../../../src/game/actors/actor_flight_motion.c) | 2 | `actor_update_scripted_flight` calls `actor_update_turn_roll` at `0x150B17A4`. |
| `game_803A0` | `0x052EF0` | [actors/actor_catch_and_launch.c](../../../src/game/actors/actor_catch_and_launch.c) | 4 | The carrier catches and launches its owner, sets the passenger script and refreshes pose and immunity. |
| `game_808E0` | `0x053430` | [actors/actor_death.c](../../../src/game/actors/actor_death.c) | 3 | `cutscene_handle_control_event` calls `actor_die` at `0x15024E2C`. |
| `game_80B80` | `0x0536D0` | [actors/actor_death_and_projectiles.c](../../../src/game/actors/actor_death_and_projectiles.c) | 20 | `actor_die` enters the death effect state. The file also updates thrown objects, projectile hits, scripted models and sinking or shrinking deaths. |
| `game_90840` | `0x063390` | [players/player_aim_and_actions.c](../../../src/game/players/player_aim_and_actions.c) | 19 | `event_command_actor` equips action 9. This file traces the view aim, processes shots and dispatches context actions. |
| `game_97AA0` | `0x06A5F0` | [weapons/projectile_effect_callbacks.c](../../../src/game/weapons/projectile_effect_callbacks.c) | 10 | `gProjectileEffectCallbacks` at `0x80086110` selects debris, impact, light and trail routines using the projectile segment. |
| `game_97F90` | `0x06AAE0` | [weapons/projectile_effect_dispatch.c](../../../src/game/weapons/projectile_effect_dispatch.c) | 6 | `thrown_object_create` uses `actor_dispatch_projectile_effect`. This unit owns the callback array and the actor hit, missile and trail entries. |
| `game_981E0` | `0x06AD30` | [animation/actor_animation_events.c](../../../src/game/animation/actor_animation_events.c) | 330 | `actor_run_animation_events` dispatches actor events. Animation ends, effect callbacks and impact handlers including those used by `actor_apply_hit` are grouped here. |
| `game_A9260` | `0x07BDB0` | [animation/animation_step.c](../../../src/game/animation/animation_step.c) | 3 | `attached_model_build_matrices` calls `animation_advance` at `0x1503F588`. |
| `game_A9D90` | `0x07C8E0` | [players/player_death_and_respawn.c](../../../src/game/players/player_death_and_respawn.c) | 18 | `actor_event_finish_death` reaches the death sequence. Respawn uses a checkpoint and cutscene. Part visibility and the camera look point also live here. |
| `game_AC030` | `0x07EB80` | [players/player_idle.c](../../../src/game/players/player_idle.c) | 16 | `player_update` calls `player_update_idle_state`. A sequence history and candidate filter control which idle animation plays. |
| `game_AD6B0` | `0x080200` | [animation/lip_sync.c](../../../src/game/animation/lip_sync.c) | 4 | `level_load` calls `lip_sync_reset` at `0x15007FD4`. |
| `game_AD9B0` | `0x080500` | [players/context_action_dialogue.c](../../../src/game/players/context_action_dialogue.c) | 11 | `zone_check_actor` calls `player_set_context_action` at `0x150A1C10`. |
| `game_AE1D0` | `0x080D20` | [actors/actor_hit_spheres.c](../../../src/game/actors/actor_hit_spheres.c) | 4 | `shot_cast_ray` calls `shot_intersect_joint_spheres` at `0x15081A38`. |
| `game_AEB40` | `0x081690` | [actors/actor_spawning_and_shots.c](../../../src/game/actors/actor_spawning_and_shots.c) | 31 | `shot_cast_ray` tests actor ellipsoids and applies part damage. Spawn records lead to actor allocation, model assignment and representation resources. |
| `game_B21B0` | `0x084D00` | [animation/actor_animation_model.c](../../../src/game/animation/actor_animation_model.c) | 1 | `actor_assign_model` calls `actor_get_animation_model_representative` at `0x1508389C`. |
| `game_B2220` | `0x084D70` | [players/respawn_points_and_stats.c](../../../src/game/players/respawn_points_and_stats.c) | 7 | `respawn_play_cutscene` selects a point. This unit places the player there and reads or writes player stats. |
| `game_B4080` | `0x086BD0` | [levels/path_racing_and_bots.c](../../../src/game/levels/path_racing_and_bots.c) | 68 | Path nodes and links feed race progress and camera tracking. Bot ranking, sight, targeting and match items share the unit with script commands and scene groups. |
| `game_BC430` | `0x08EF80` | [math/vector_rotate_about_point.c](../../../src/game/math/vector_rotate_about_point.c) | 1 | `camera_update_sway` calls `vector_rotate_about_point` at `0x15125824`. |

## Rendering, tasks and events

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_C1D70` | `0x0948C0` | [rendering/vertex_slots_and_texture_rotation.c](../../../src/game/rendering/vertex_slots_and_texture_rotation.c) | 4 | `actors_scroll_model_texture` uses the vertex slot helpers. `texture_rotate_coordinates` rotates the texture coordinates. |
| `game_C2350` | `0x094EA0` | [rendering/sprite_drawing.c](../../../src/game/rendering/sprite_drawing.c) | 16 | `sprite_draw_begin` and `sprite_draw_end` bracket texture lookup, projection, screen rectangles and tiled image drawing. |
| `game_C3E20` | `0x096970` | [camera/camera_point_views.c](../../../src/game/camera/camera_point_views.c) | 7 | `task_start_level_list` calls `camera_point_views_clear` at `0x1509B4D4`. |
| `game_C8950` | `0x09B4A0` | [events/task_scripts.c](../../../src/game/events/task_scripts.c) | 17 | `task_start_level_scripts` enters the task list. The unit manages script storage and execution, done bits and checkpoint saves. |
| `game_C98F0` | `0x09C440` | [events/event_cutscene.c](../../../src/game/events/event_cutscene.c) | 3 | The word at `0x800884D4` points to `event_command_cutscene`. |
| `game_C9EC0` | `0x09CA10` | [events/chapter_tasks.c](../../../src/game/events/chapter_tasks.c) | 15 | The task list reads names and checks dependencies. The chapter routines load, find and free tasks and propagate completion. |
| `game_CB1C0` | `0x09DD10` | [events/event_swarm.c](../../../src/game/events/event_swarm.c) | 8 | The swarm create, destroy, command and query callbacks share the unit with four short native entries. |
| `game_CB3D0` | `0x09DF20` | [events/event_match_and_spring.c](../../../src/game/events/event_match_and_spring.c) | 4 | The word at `0x80088458` points to `event_init_spring`. |
| `game_CBAF0` | `0x09E640` | [events/event_voice.c](../../../src/game/events/event_voice.c) | 2 | The word at `0x800884E8` points to `event_command_voice`. |
| `game_CBBE0` | `0x09E730` | [events/event_music.c](../../../src/game/events/event_music.c) | 2 | The word at `0x800884F8` points to `event_command_music`. |
| `game_CBDB0` | `0x09E900` | [events/event_placed_object.c](../../../src/game/events/event_placed_object.c) | 2 | The word at `0x800884DC` points to `event_command_placed_object`. |
| `game_CC4A0` | `0x09EFF0` | [events/event_sound.c](../../../src/game/events/event_sound.c) | 13 | The entry at `0x80088438` points to `event_play_sound`. The command, query and stop handlers share actor, zone, object and panning variants. |
| `game_CCCB0` | `0x09F800` | [events/event_class_12.c](../../../src/game/events/event_class_12.c) | 2 | The class 12 query returns zero. The command calls `game_raise_syscall` and returns zero. |
| `game_CCD00` | `0x09F850` | [events/event_task.c](../../../src/game/events/event_task.c) | 2 | The word at `0x800884E4` points to `task_command`. |
| `game_CD5A0` | `0x0A00F0` | [events/event_counters.c](../../../src/game/events/event_counters.c) | 5 | `tasks_init` calls `event_counters_reset` at `0x15017818`. |
| `game_CD860` | `0x0A03B0` | [events/event_zone.c](../../../src/game/events/event_zone.c) | 2 | The word at `0x800884E0` points to `event_command_zone`. |
| `game_CDE80` | `0x0A09D0` | [zones/zone_triggers.c](../../../src/game/zones/zone_triggers.c) | 26 | `level_update_actors` calls `zone_update_all`. Actor, camera, plane and point tests select warps, sound and effects. |
| `game_D0960` | `0x0A34B0` | [zones/zone_cylinder_intersection.c](../../../src/game/zones/zone_cylinder_intersection.c) | 2 | `tank_factory_test_shot_segment` calls `zone_test_cylinder_segment` at `0x150EB504`. |

## Maintained assembly

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_D0F20` | `0x0A3A70` | [collision/collision_surfaces.c](../../../src/game/collision/collision_surfaces.c) · [assembly](../../../src/game/collision/collision_surfaces.s) | 6 | The ceiling and ground queries call surface searches for level geometry, placed objects and actors. They share vertex construction and triangle height. |
| `game_D2570` | `0x0A50C0` | [rendering/visibility_triangle_filter.c](../../../src/game/rendering/visibility_triangle_filter.c) · [assembly](../../../src/game/rendering/visibility_triangle_filter.s) | 5 | `placed_object_draw` calls `visibility_filter_tri1_commands` at `0x15113BD4`. |
| `game_D3040` | `0x0A5B90` | [rendering/shadow_receivers.c](../../../src/game/rendering/shadow_receivers.c) · [assembly](../../../src/game/rendering/shadow_receivers.s) | 3 | `shadow_collect_level_receivers` calls `shadow_emit_level_receivers` at `0x15186758`. |
| `game_D36C0` | `0x0A6210` | [rendering/view_box_and_visibility.c](../../../src/game/rendering/view_box_and_visibility.c) · [assembly](../../../src/game/rendering/view_box_and_visibility.s) | 5 | `sky_draw_face_tiles` calls the box test. This assembly also lists objects at XZ and decodes a visibility row. |
| `game_D3D10` | `0x0A6860` | [rendering/upright_sprite_draw.c](../../../src/game/rendering/upright_sprite_draw.c) · [assembly](../../../src/game/rendering/upright_sprite_draw.s) | 1 | The word at `0x8008B788` points to `upright_sprite_draw`. |
| `game_D4450` | `0x0A6FA0` | [rendering/vertex_waves.c](../../../src/game/rendering/vertex_waves.c) · [assembly](../../../src/game/rendering/vertex_waves.s) | 6 | `vertex_effects_update` calls `vertex_wave_heights_per_vertex` at `0x15177C00`. |
| `game_D4C20` | `0x0A7770` | [system/memory_fill_bytes.c](../../../src/game/system/memory_fill_bytes.c) · [assembly](../../../src/game/system/memory_fill_bytes.s) | 1 | The maintained routine stores the low byte of the value, increments the destination and repeats while the decremented count is nonzero. |
| `game_D4C40` | `0x0A7790` | [math/matrix_to_fixed.c](../../../src/game/math/matrix_to_fixed.c) · [assembly](../../../src/game/math/matrix_to_fixed.s) | 1 | `matrix_build_fixed_scaled` calls `matrix_to_fixed` at `0x151425E8`. |
| `game_D4E10` | `0x0A7960` | [math/matrix_points_and_multiply.c](../../../src/game/math/matrix_points_and_multiply.c) · [assembly](../../../src/game/math/matrix_points_and_multiply.s) | 4 | `light_effect_follow_placed_object` calls `matrix_transform_point` at `0x15160740`. |
| `game_D5030` | `0x0A7B80` | [math/matrix_identity_fixed.c](../../../src/game/math/matrix_identity_fixed.c) · [assembly](../../../src/game/math/matrix_identity_fixed.s) | 1 | `mesh_effect_set_identity` calls `matrix_identity_fixed` at `0x1513B98C`. |
| `game_D5070` | `0x0A7BC0` | [math/matrix_identity.c](../../../src/game/math/matrix_identity.c) · [assembly](../../../src/game/math/matrix_identity.s) | 1 | `placed_objects_init` calls `matrix_identity` at `0x15004600`. |
| `game_D50C0` | `0x0A7C10` | [math/matrix_scale_fixed.c](../../../src/game/math/matrix_scale_fixed.c) · [assembly](../../../src/game/math/matrix_scale_fixed.s) | 1 | The maintained routine writes the three scale factors on the diagonal of a 64-byte matrix with separate integer and fraction halves. |
| `game_D51B0` | `0x0A7D00` | [math/matrix_translate_fixed.c](../../../src/game/math/matrix_translate_fixed.c) · [assembly](../../../src/game/math/matrix_translate_fixed.s) | 1 | `timer_draw` calls `matrix_translate_fixed` at `0x15093AD8`. |
| `game_D5250` | `0x0A7DA0` | [math/matrix_translate.c](../../../src/game/math/matrix_translate.c) · [assembly](../../../src/game/math/matrix_translate.s) | 1 | `zone_compute_bounds` calls `matrix_translate` at `0x15018018`. |
| `game_D52A0` | `0x0A7DF0` | [math/matrix_rotate_fixed.c](../../../src/game/math/matrix_rotate_fixed.c) · [assembly](../../../src/game/math/matrix_rotate_fixed.s) | 1 | `camera_build_view_matrix` calls `matrix_rotate_fixed` at `0x1512C970`. |
| `game_D5500` | `0x0A8050` | [math/matrix_rotate.c](../../../src/game/math/matrix_rotate.c) · [assembly](../../../src/game/math/matrix_rotate.s) | 1 | `light_effect_follow_placed_object` calls `matrix_rotate` at `0x151606C8`. |
| `game_D5650` | `0x0A81A0` | [animation/animation_joint_matrices.c](../../../src/game/animation/animation_joint_matrices.c) · [assembly](../../../src/game/animation/animation_joint_matrices.s) | 5 | `actor_build_joint_matrices` calls this assembly. It copies parent transforms, finishes joints and converts the matrix array. The trailing sine table and format strings stay in the same text section. |
| `game_D7920` | `0x0AA470` | [collision/collision_box_face_outcode.c](../../../src/game/collision/collision_box_face_outcode.c) · [assembly](../../../src/game/collision/collision_box_face_outcode.s) | 1 | `collision_box_segment_outcode` calls `collision_box_face_outcode` at `0x150AA668`. |
| `game_D7980` | `0x0AA4D0` | [collision/collision_box_and_triangle_tests.c](../../../src/game/collision/collision_box_and_triangle_tests.c) · [assembly](../../../src/game/collision/collision_box_and_triangle_tests.s) | 7 | `actor_push_out_of_triangles` calls `collision_box_rejects_loaded_triangle` at `0x150ABA00`. |
| `game_D86A0` | `0x0AB1F0` | [collision/actor_triangle_push_and_ledge.c](../../../src/game/collision/actor_triangle_push_and_ledge.c) · [assembly](../../../src/game/collision/actor_triangle_push_and_ledge.s) | 3 | `actor_collide_with_triangles` calls `actor_push_out_of_triangles` at `0x1504446C`. |
| `game_D9E70` | `0x0AC9C0` | [collision/collision_raycast.c](../../../src/game/collision/collision_raycast.c) · [assembly](../../../src/game/collision/collision_raycast.s) | 2 | `blood_create_hit` calls `collision_cast_ray` at `0x151374F8`. |
| `game_DAC20` | `0x0AD770` | [system/game_raise_syscall.c](../../../src/game/system/game_raise_syscall.c) · [assembly](../../../src/game/system/game_raise_syscall.s) | 1 | `level_load_header` calls `game_raise_syscall` at `0x15003024`. |
| `game_DAC30` | `0x0AD780` | [math/math_sin_cos.c](../../../src/game/math/math_sin_cos.c) · [assembly](../../../src/game/math/math_sin_cos.s) | 2 | `matrix_rotate` calls `math_cos` at `0x150A808C`. |
| `game_DAD60` | `0x0AD8B0` | [math/vector_cross.c](../../../src/game/math/vector_cross.c) · [assembly](../../../src/game/math/vector_cross.s) | 1 | `camera_update_distance` calls `vector_cross` at `0x151240B8`. |
| `game_DADB0` | `0x0AD900` | [math/vector_dot_and_magnitude.c](../../../src/game/math/vector_dot_and_magnitude.c) · [assembly](../../../src/game/math/vector_dot_and_magnitude.s) | 2 | `level_w5_bank_camera_update` calls `vector_dot` at `0x150F6BA4`. |
| `game_DAE10` | `0x0AD960` | [math/approximate_distance.c](../../../src/game/math/approximate_distance.c) · [assembly](../../../src/game/math/approximate_distance.s) | 1 | `zone_burst_player` calls `math_approximate_distance` at `0x1515FCE8`. |
| `game_DAE50` | `0x0AD9A0` | [math/random_and_approximate_length.c](../../../src/game/math/random_and_approximate_length.c) · [assembly](../../../src/game/math/random_and_approximate_length.s) | 4 | The assembly estimates length and provides random integer, fraction and seed routines. `zones_queue_reflections` uses the length helper. |
| `game_DAFA0` | `0x0ADAF0` | [events/event_script_interpreter.c](../../../src/game/events/event_script_interpreter.c) · [assembly](../../../src/game/events/event_script_interpreter.s) | 2 | `task_start` runs the script interpreter. Its six dispatch tables of internal assembly labels start at `0x800885C0` and total 284 bytes before padding. |

## Effects, overlays and level callbacks

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_DB750` | `0x0AE2A0` | [effects/model_sway_and_beam_billboard.c](../../../src/game/effects/model_sway_and_beam_billboard.c) | 3 | The word at `0x800898DC` points to `model_effect_sway_rotation_xz`. |
| `game_DBA60` | `0x0AE5B0` | [camera/windmill_camera_and_death_drips.c](../../../src/game/camera/windmill_camera_and_death_drips.c) | 8 | `actor_create_death_effect` calls `actor_create_death_drips` at `0x1507D8C4`. |
| `game_DC360` | `0x0AEEB0` | [effects/trails/trail_ring_burst.c](../../../src/game/effects/trails/trail_ring_burst.c) | 2 | `actor_callback_trail_ring_burst` calls `actor_create_trail_ring_burst` at `0x1506F190`. |
| `game_DC6B0` | `0x0AF200` | [effects/windmill_and_cutscene_effects.c](../../../src/game/effects/windmill_and_cutscene_effects.c) | 18 | The windmill update and contact test share the unit with ground vapor, grayscale, joint emitters, model trails and cutscene sparks. |
| `game_DDB60` | `0x0B06B0` | [effects/actors/actor_thrown_pieces.c](../../../src/game/effects/actors/actor_thrown_pieces.c) | 1 | `actor_impact_throw_pieces` calls `actor_emit_thrown_pieces` at `0x15194E90`. |
| `game_DDF10` | `0x0B0A60` | [effects/liquids/transport_spray.c](../../../src/game/effects/liquids/transport_spray.c) | 5 | The word at `0x8008AB3C` points to `actor_start_effect_transport_spray`. |
| `game_DE5A0` | `0x0B10F0` | [actors/actor_special_movement.c](../../../src/game/actors/actor_special_movement.c) | 5 | The state table selects water pull, banked path, scripted flight, swinging carrier and dripping pickup updates. |
| `game_DF260` | `0x0B1DB0` | [effects/screen/grayscale_from_green.c](../../../src/game/effects/screen/grayscale_from_green.c) · [assembly](../../../src/game/effects/screen/grayscale_from_green.s) | 1 | `colour_framebuffer_grayscale_from_green` calls `colour_copy_green_to_rgb` at `0x150AF7AC`. |
| `game_DF2D0` | `0x0B1E20` | [camera/windmill_smoke_and_barn_camera.c](../../../src/game/camera/windmill_smoke_and_barn_camera.c) | 4 | The exploded windmill and barn arena camera callbacks flank the smoke vent emitter and update. |
| `game_DF930` | `0x0B2480` | [effects/ground/haybot_ground_effects.c](../../../src/game/effects/ground/haybot_ground_effects.c) | 3 | `cutscene_handle_playback_event` calls `haybot_ground_effect` at `0x15027368`. |
| `game_E0F60` | `0x0B3AB0` | [effects/actors/joint_25_impact.c](../../../src/game/effects/actors/joint_25_impact.c) | 2 | `actor_callback_joint_25_impact` calls `actor_create_joint_25_impact` at `0x1506FCB0`. |
| `game_E1280` | `0x0B3DD0` | [effects/liquids/pipe_stream.c](../../../src/game/effects/liquids/pipe_stream.c) | 10 | `event_dispatch_effect_native_4` calls `pipe_stream_stop_all` at `0x1509D854`. |
| `game_E2880` | `0x0B53D0` | [effects/actors/actor_electric_shock.c](../../../src/game/effects/actors/actor_electric_shock.c) | 6 | `event_create_effect` calls `actor_electric_shock_create` at `0x1509D524`. |
| `game_E2DA0` | `0x0B58F0` | [animation/model_4b_facing.c](../../../src/game/animation/model_4b_facing.c) | 1 | `actor_build_joint_commands` calls `model_4b_append_facing_angle` at `0x15034100`. |
| `game_E2E00` | `0x0B5950` | [effects/particles/spark_trail_bursts.c](../../../src/game/effects/particles/spark_trail_bursts.c) | 6 | `actor_callback_large_spark_trail_burst` calls `spark_trail_burst_create_large` at `0x150716D4`. |
| `game_E35C0` | `0x0B6110` | [effects/beams/electric_ring.c](../../../src/game/effects/beams/electric_ring.c) | 1 | The word at `0x8008A600` points to `electric_ring_update`. |
| `game_E3900` | `0x0B6450` | [effects/arc_stream_light_and_shot_effects.c](../../../src/game/effects/arc_stream_light_and_shot_effects.c) | 4 | The arc teardown, cutscene pipe stream, texture-based light range and shot spark flash are distinct callbacks in this unit. |
| `game_E3C90` | `0x0B67E0` | [camera/camera_update_barn_inside.c](../../../src/game/camera/camera_update_barn_inside.c) | 1 | `gLevelCameraUpdateCallbacks[7]` at `0x8008968C` selects `level_w1_barn_inside_camera_update`. |
| `game_E4070` | `0x0B6BC0` | [effects/screen/barn_overlay.c](../../../src/game/effects/screen/barn_overlay.c) | 17 | The barn level update shares overlay row, banner and panel movement with the sliding marker effect created by `cutscene_handle_control_event`. |
| `game_E4FF0` | `0x0B7B40` | [effects/actors/model_0d_death_burst.c](../../../src/game/effects/actors/model_0d_death_burst.c) | 4 | `actor_create_death_effect` calls `actor_death_model_0d_burst` at `0x1507DA90`. |
| `game_E5E90` | `0x0B89E0` | [effects/actors/model_0d_debris_hits.c](../../../src/game/effects/actors/model_0d_debris_hits.c) | 2 | The word at `0x80089938` points to `model_0d_debris_hit_ground`. |
| `game_E6A10` | `0x0B9560` | [effects/beam_quad_and_debris_callbacks.c](../../../src/game/effects/beam_quad_and_debris_callbacks.c) | 6 | Beam motion and fade, quad fade, debris tracking, model orientation and drip placement share this callback file. |
| `game_E7380` | `0x0B9ED0` | [effects/ground/wall_mark_and_spray.c](../../../src/game/effects/ground/wall_mark_and_spray.c) | 4 | `actor_update_ground` reaches the wall mark and spray. Quad and beam fade callbacks share the unit. |
| `game_E7970` | `0x0BA4C0` | [effects/actors/actor_debris_burst.c](../../../src/game/effects/actors/actor_debris_burst.c) | 3 | `actor_callback_debris_burst` calls `actor_debris_burst_create` at `0x1506F044`. |
| `game_E7DE0` | `0x0BA930` | [effects/ground/hay_covered_haybot_ground.c](../../../src/game/effects/ground/hay_covered_haybot_ground.c) | 3 | `cutscene_handle_playback_event` calls `hay_covered_haybot_ground_effect` at `0x15028A54`. |
| `game_E8090` | `0x0BABE0` | [effects/ground/heavy_footstep.c](../../../src/game/effects/ground/heavy_footstep.c) | 2 | `actor_callback_heavy_footstep_0` calls `actor_create_heavy_footstep` at `0x1506F134`. |
| `game_E8710` | `0x0BB260` | [effects/ground/heavy_footstep_dust.c](../../../src/game/effects/ground/heavy_footstep_dust.c) | 4 | The word at `0x80089768` points to `heavy_footstep_dust_update`. |
| `game_E8BB0` | `0x0BB700` | [camera/camera_update_barn_outside.c](../../../src/game/camera/camera_update_barn_outside.c) | 1 | `gLevelCameraUpdateCallbacks[5]` at `0x80089684` selects `level_w1_barn_outside_camera_update`. |
| `game_E8C10` | `0x0BB760` | [effects/actors/shed_pieces_and_edge_trails.c](../../../src/game/effects/actors/shed_pieces_and_edge_trails.c) | 9 | Actor callbacks shed parts ahead and aside. The model `0x20` burst, zone explosions and edge trails share their file. |
| `game_EB020` | `0x0BDB70` | [actors/actor_aim_mount.c](../../../src/game/actors/actor_aim_mount.c) | 1 | The word at `0x800860A4` points to `actor_update_aim_mount`. |
| `game_EBD00` | `0x0BE850` | [camera/camera_update_bull_paddock.c](../../../src/game/camera/camera_update_bull_paddock.c) | 1 | `gLevelCameraUpdateCallbacks[18]` at `0x800896B8` selects `level_w1_bull_paddock_camera_update`. |
| `game_EBE60` | `0x0BE9B0` | [effects/ground/bugger_lugs_ground_decal.c](../../../src/game/effects/ground/bugger_lugs_ground_decal.c) | 3 | The word at `0x8008A0A8` points to `bugger_lugs_select_ground_effect`. |
| `game_EC0E0` | `0x0BEC30` | [effects/ground/cow_ground_decal.c](../../../src/game/effects/ground/cow_ground_decal.c) | 3 | The word at `0x8008A0AC` points to `cow_select_ground_effect`. |
| `game_EC360` | `0x0BEEB0` | [camera/camera_update_bronto_cavern.c](../../../src/game/camera/camera_update_bronto_cavern.c) | 1 | `gLevelCameraUpdateCallbacks[27]` at `0x800896DC` selects `level_w1_bronto_cavern_camera_update`. |
| `game_EC420` | `0x0BEF70` | [levels/bronto_cavern_and_impact_debris.c](../../../src/game/levels/bronto_cavern_and_impact_debris.c) | 10 | The Bronto Cavern update accompanies mesh motion, lift and scroll callbacks, mirrored emitters and splitting impact debris. |
| `game_EDE60` | `0x0C09B0` | [effects/ground/ground_sprite_emitter.c](../../../src/game/effects/ground/ground_sprite_emitter.c) | 7 | `actor_start_effect_type_25` calls `ground_sprite_emitter_create` at `0x1514F61C`. |
| `game_EE710` | `0x0C1260` | [effects/ground/heavy_step_effect.c](../../../src/game/effects/ground/heavy_step_effect.c) | 1 | `actor_callback_heavy_step_left` calls `heavy_step_effect_create` at `0x1506F0D8`. |
| `game_EEB10` | `0x0C1660` | [effects/trails/projectile_trail_arc.c](../../../src/game/effects/trails/projectile_trail_arc.c) | 1 | `actor_update_spinning_projectile` calls `projectile_emit_trail_arc` at `0x150C3BD4`. |
| `game_EEB70` | `0x0C16C0` | [effects/trails/texture_10_arc_trail.c](../../../src/game/effects/trails/texture_10_arc_trail.c) | 2 | The word at `0x8008AA08` points to `arc_point_texture_10_trail`. |
| `game_EEE70` | `0x0C19C0` | [effects/ground/rock_ground_effects.c](../../../src/game/effects/ground/rock_ground_effects.c) | 4 | The word at `0x8008A088` points to `rock_select_ground_effect`. |
| `game_EF410` | `0x0C1F60` | [effects/cutscene_sprays_and_projectile_effects.c](../../../src/game/effects/cutscene_sprays_and_projectile_effects.c) | 18 | The cutscene playback handler reaches spray and blood trail effects. Flame emitters, timed attachments, rolling and spinning projectile updates follow. |
| `game_F15D0` | `0x0C4120` | [effects/actors/actor_fuse_effect.c](../../../src/game/effects/actors/actor_fuse_effect.c) | 6 | `actor_start_effect_fuse` calls `actor_fuse_effect_create` at `0x1514F578`. |
| `game_F20A0` | `0x0C4BF0` | [camera/camera_update_dog_fish.c](../../../src/game/camera/camera_update_dog_fish.c) | 1 | `gLevelCameraUpdateCallbacks[3]` at `0x8008967C` selects `level_w1_dog_fish_camera_update`. |
| `game_F21D0` | `0x0C4D20` | [placed_objects/spin_wave_and_dog_fish_quads.c](../../../src/game/placed_objects/spin_wave_and_dog_fish_quads.c) | 3 | Placed object callbacks spin and scroll the bound texture. The Dog Fish callback destroys animated quads. |
| `game_F2730` | `0x0C5280` | [players/dog_fish_life_pickup.c](../../../src/game/players/dog_fish_life_pickup.c) | 3 | The word at `0x8008ADB8` points to `dog_fish_life_pickup_update`. |
| `game_F2820` | `0x0C5370` | [effects/trails/tether_lines.c](../../../src/game/effects/trails/tether_lines.c) | 15 | `actor_start_effect_tether_line` calls `tether_line_create`. Lines follow actors or joints and support draw, disable, detachment and release. |
| `game_F3270` | `0x0C5DC0` | [effects/liquids/actor_mark_8_and_drips_4.c](../../../src/game/effects/liquids/actor_mark_8_and_drips_4.c) | 10 | The mark 8 callbacks request, update and detach the mark. The drips 4 group creates, updates and frees the bubble emitter. |
| `game_F3BA0` | `0x0C66F0` | [effects/liquids/actor_mark_9_and_drips_5.c](../../../src/game/effects/liquids/actor_mark_9_and_drips_5.c) | 10 | The mark 9 callbacks request, update and detach the mark. The separate drips 5 group handles the associated emitter lifecycle. |
| `game_F44D0` | `0x0C7020` | [effects/liquids/mist_sprays.c](../../../src/game/effects/liquids/mist_sprays.c) | 2 | `cutscene_handle_playback_event` calls `actor_create_paired_mist_sprays` at `0x150283CC`. |
| `game_F4800` | `0x0C7350` | [camera/camera_update_dog_fish_nursery.c](../../../src/game/camera/camera_update_dog_fish_nursery.c) | 1 | `gLevelCameraUpdateCallbacks[10]` at `0x80089698` selects `level_w1_dog_fish_nursery_part1_camera_update`. |
| `game_F4890` | `0x0C73E0` | [effects/lighting/attachment_light_brightness.c](../../../src/game/effects/lighting/attachment_light_brightness.c) | 1 | `gAttachmentCallbacks[8]` at `0x800841E0` selects `attachment_update_light_brightness`. |
| `game_F4B20` | `0x0C7670` | [effects/lighting/spark_alpha_and_model_identity.c](../../../src/game/effects/lighting/spark_alpha_and_model_identity.c) | 2 | One callback derives spark model alpha from the light. The other initializes a model effect matrix to identity. |
| `game_F4C20` | `0x0C7770` | [camera/camera_update_cog_land.c](../../../src/game/camera/camera_update_cog_land.c) | 1 | `gLevelCameraUpdateCallbacks[1]` at `0x80089674` selects `level_w1_cog_land_camera_update`. |
| `game_F4D20` | `0x0C7870` | [placed_objects/cog_land_gears.c](../../../src/game/placed_objects/cog_land_gears.c) | 7 | The word at `0x80088DD4` points to `placed_object_update_cog_drive`. |
| `game_F52B0` | `0x0C7E00` | [camera/camera_update_dino_arena.c](../../../src/game/camera/camera_update_dino_arena.c) | 1 | `gLevelCameraUpdateCallbacks[6]` at `0x80089688` selects `level_w1_dino_arena_camera_update`. |
| `game_F5800` | `0x0C8350` | [levels/dino_arena_texture_swings.c](../../../src/game/levels/dino_arena_texture_swings.c) | 4 | `cutscene_handle_control_event` calls `texture_swings_set_target` at `0x15025BE4`. |
| `game_F5BE0` | `0x0C8730` | [effects/actors/attachment_throw_sprite.c](../../../src/game/effects/actors/attachment_throw_sprite.c) | 1 | `gAttachmentCallbacks[10]` at `0x800841E8` selects `attachment_throw_sprite`. |
| `game_F5D80` | `0x0C88D0` | [effects/ground/impact_ring_and_stomp.c](../../../src/game/effects/ground/impact_ring_and_stomp.c) | 14 | `actor_create_ground_impact` uses the ring. The same unit handles actor hits, fragments, stomp dust and fading quads. |
| `game_F8590` | `0x0CB0E0` | [effects/ground/buga_ground_effects.c](../../../src/game/effects/ground/buga_ground_effects.c) | 10 | The word at `0x8008A098` points to `buga_select_ground_effect`. |
| `game_F9430` | `0x0CBF80` | [effects/ground/actor_ground_impact.c](../../../src/game/effects/ground/actor_ground_impact.c) | 6 | `actor_callback_ground_impact_0` calls `actor_create_ground_impact` at `0x1506FF94`. |
| `game_FA240` | `0x0CCD90` | [effects/ground/dust_color_by_z.c](../../../src/game/effects/ground/dust_color_by_z.c) | 1 | `impact_ring_draw` calls `dust_get_color_at_z` at `0x150C92E8`. |
| `game_FA360` | `0x0CCEB0` | [effects/beams/fading_beam_and_arena_particles.c](../../../src/game/effects/beams/fading_beam_and_arena_particles.c) | 5 | `fading_beam_emit` creates the beam. The adjacent Dino Arena helpers emit particles and set the rate. |
| `game_FB060` | `0x0CDBB0` | [effects/ground/buga_ground_burst.c](../../../src/game/effects/ground/buga_ground_burst.c) | 3 | `cutscene_emit_actor_burst` calls `buga_emit_ground_burst` at `0x15171C80`. |
| `game_FB600` | `0x0CE150` | [effects/screen/actor_mosaic.c](../../../src/game/effects/screen/actor_mosaic.c) | 4 | `cutscene_handle_playback_event` calls `actor_create_mosaic_filter` at `0x1502745C`. |
| `game_FBBF0` | `0x0CE740` | [actors/rideable_actor.c](../../../src/game/actors/rideable_actor.c) | 1 | The word at `0x80086090` points to `actor_update_rideable`. |
| `game_FC3C0` | `0x0CEF10` | [camera/camera_update_inside_safe.c](../../../src/game/camera/camera_update_inside_safe.c) | 1 | `gLevelCameraUpdateCallbacks[13]` at `0x800896A4` selects `level_w1_inside_safe_camera_update`. |
| `game_FC410` | `0x0CEF60` | [levels/level_update_inside_safe.c](../../../src/game/levels/level_update_inside_safe.c) | 1 | `gLevelUpdateCallbacks[6]` at `0x8008CD1C` selects `level_w1_inside_safe_update`. |
| `game_FC4F0` | `0x0CF040` | [events/event_angle_offset.c](../../../src/game/events/event_angle_offset.c) | 1 | `event_query_match_and_spring` calls `event_offset_angle_degrees` at `0x1509E40C`. |
| `game_FC530` | `0x0CF080` | [camera/camera_update_poo_cabin.c](../../../src/game/camera/camera_update_poo_cabin.c) | 1 | `gLevelCameraUpdateCallbacks[16]` at `0x800896B0` selects `level_w1_poo_cabin_camera_update`. |
| `game_FC550` | `0x0CF0A0` | [placed_objects/placed_object_pair_fd_fe.c](../../../src/game/placed_objects/placed_object_pair_fd_fe.c) | 1 | The word at `0x80088EDC` points to `placed_object_activate_pair_fd_fe`. |
| `game_FC5F0` | `0x0CF140` | [effects/liquids/actor_body_drops.c](../../../src/game/effects/liquids/actor_body_drops.c) | 2 | The word at `0x8008A5D0` points to `actor_body_drops_update`. |
| `game_FC9E0` | `0x0CF530` | [levels/poo_boss_and_cutscene_markers.c](../../../src/game/levels/poo_boss_and_cutscene_markers.c) | 7 | The boss update scrolls two tiles for the draw. Adjacent routines update ground vapor and move hopping cutscene markers. |
| `game_FD110` | `0x0CFC60` | [cutscenes/cutscene_marker_particle.c](../../../src/game/cutscenes/cutscene_marker_particle.c) | 1 | The word at `0x8008ACFC` points to `cutscene_marker_particle_update`. |
| `game_FD1D0` | `0x0CFD20` | [ui/captions.c](../../../src/game/ui/captions.c) | 15 | `cutscene_handle_playback_event` selects subtitle, typed and white captions. The draw table starts at `0x800888A0`. |
| `game_FDB00` | `0x0D0650` | [camera/camera_update_training.c](../../../src/game/camera/camera_update_training.c) | 1 | `gLevelCameraUpdateCallbacks[22]` at `0x800896C8` selects `level_w1_training_camera_update`. |
| `game_FDBE0` | `0x0D0730` | [levels/level_update_training.c](../../../src/game/levels/level_update_training.c) | 1 | `gLevelUpdateCallbacks[14]` at `0x8008CD3C` selects `level_w1_training_update`. |
| `game_FDD70` | `0x0D08C0` | [camera/camera_update_u_bend.c](../../../src/game/camera/camera_update_u_bend.c) | 1 | `gLevelCameraUpdateCallbacks[30]` at `0x800896E8` selects `level_w1_u_bend_camera_update`. |
| `game_FE340` | `0x0D0E90` | [levels/u_bend_and_split_spray.c](../../../src/game/levels/u_bend_and_split_spray.c) | 4 | The U-Bend update shares its file with the split-half spray that `player_split_in_two` starts. |
| `game_FE850` | `0x0D13A0` | [levels/split_half_and_raptor_nest.c](../../../src/game/levels/split_half_and_raptor_nest.c) | 4 | The split-half actor state shares the unit with Raptor Nest pre- and post-update hooks and a dim red ambient flicker. |
| `game_FE9E0` | `0x0D1530` | [camera/camera_update_volcano_race.c](../../../src/game/camera/camera_update_volcano_race.c) | 1 | `gLevelCameraUpdateCallbacks[20]` at `0x800896C0` selects `level_volcano_race_camera_update`. |
| `game_FECC0` | `0x0D1810` | [rendering/sky_gradient.c](../../../src/game/rendering/sky_gradient.c) | 1 | The word at `0x800891E0` points to `sky_draw_gradient`. |
| `game_FEFF0` | `0x0D1B40` | [camera/red_flicker_and_rock_solid_camera.c](../../../src/game/camera/red_flicker_and_rock_solid_camera.c) | 2 | The bright red ambient flicker and the Rock Solid camera update occupy adjacent entries in this unit. |
| `game_FF0E0` | `0x0D1C30` | [effects/lighting/rotating_lights.c](../../../src/game/effects/lighting/rotating_lights.c) | 5 | The word at `0x8008A5A0` points to `rotating_lights_update`. |
| `game_FF5C0` | `0x0D2110` | [effects/lighting/strobe_light_effect.c](../../../src/game/effects/lighting/strobe_light_effect.c) | 7 | The word at `0x8008A5A4` points to `strobe_light_update`. |
| `game_FF900` | `0x0D2450` | [effects/lighting/ambient_color_cycle.c](../../../src/game/effects/lighting/ambient_color_cycle.c) | 1 | The word at `0x8008A59C` points to `ambient_color_cycle_update`. |
| `game_FFBA0` | `0x0D26F0` | [effects/beams/beam_fan.c](../../../src/game/effects/beams/beam_fan.c) | 6 | The word at `0x8008A5AC` points to `beam_fan_emitter_update`. |
| `game_100810` | `0x0D3360` | [effects/trails/attachment_trail.c](../../../src/game/effects/trails/attachment_trail.c) | 12 | `attachment_apply_actor_effects` creates the trail. This unit samples and trims endpoints, draws, emits sparks and updates sound. |
| `game_1028F0` | `0x0D5440` | [effects/ground/ground_spray_and_fragments.c](../../../src/game/effects/ground/ground_spray_and_fragments.c) | 11 | The attachment effect creates a ground spray. The remainder handles fragmentation, expansion, particle spread, glow and a view flash. |
| `game_103BE0` | `0x0D6730` | [effects/particles/volcano_race_burst.c](../../../src/game/effects/particles/volcano_race_burst.c) | 6 | `volcano_race_create_sway_contact_effects` calls `actor_create_volcano_race_burst` at `0x151D699C`. |
| `game_1045D0` | `0x0D7120` | [effects/particles/particle_explosions.c](../../../src/game/effects/particles/particle_explosions.c) | 2 | `shot_apply_hit` calls `explosion_create_with_particle_spread` at `0x150824BC`. |
| `game_1048D0` | `0x0D7420` | [effects/beams/flare_beam_stages.c](../../../src/game/effects/beams/flare_beam_stages.c) | 3 | The word at `0x8008A05C` points to `flare_beam_first_stage_event`. |

## Race, combat and cutscene callbacks

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_104AE0` | `0x0D7630` | [levels/multiplayer_volcano_race.c](../../../src/game/levels/multiplayer_volcano_race.c) | 4 | `level_draw` invokes the multiplayer race draw. The race update, item use and transport actor update share the file. |
| `game_105760` | `0x0D82B0` | [levels/boiler_room_and_attachment_tiles.c](../../../src/game/levels/boiler_room_and_attachment_tiles.c) | 3 | The boiler room update is in the level callback table. Attachment callbacks update the texture and ramp the tile offset. |
| `game_105A40` | `0x0D8590` | [effects/joint_angle_scorch_and_lighting.c](../../../src/game/effects/joint_angle_scorch_and_lighting.c) | 3 | The model `0x2B` joint helper, death scorch and smoke effect and joint light expression test occupy this unit. |
| `game_105D90` | `0x0D88E0` | [effects/ground/big_big_guy_ground_effects.c](../../../src/game/effects/ground/big_big_guy_ground_effects.c) | 3 | The word at `0x8008A08C` points to `big_big_guy_select_ground_effect`. |
| `game_105FC0` | `0x0D8B10` | [effects/liquids/aimed_stream.c](../../../src/game/effects/liquids/aimed_stream.c) | 16 | `player_dispatch_context_action` creates the aimed stream. The file traces, emits and draws points, handles impact and stops sound. |
| `game_108320` | `0x0DAE70` | [cutscenes/cutscene_rings.c](../../../src/game/cutscenes/cutscene_rings.c) | 4 | `cutscene_handle_playback_event` calls `cutscene_create_joint_ring` at `0x15029610`. |
| `game_108AE0` | `0x0DB630` | [cutscenes/cutscene_track_ring.c](../../../src/game/cutscenes/cutscene_track_ring.c) | 2 | The word at `0x80089D88` points to `cutscene_track_ring_update_alpha`. |
| `game_108E90` | `0x0DB9E0` | [cutscenes/cutscene_flame_jet.c](../../../src/game/cutscenes/cutscene_flame_jet.c) | 2 | `cutscene_handle_playback_event` calls `cutscene_create_flame_jet` at `0x15029774`. |
| `game_109220` | `0x0DBD70` | [effects/liquids/liquid_stream_update.c](../../../src/game/effects/liquids/liquid_stream_update.c) | 2 | `player_dispatch_context_action` calls `liquid_stream_create` at `0x150666F4`. |
| `game_10A350` | `0x0DCEA0` | [effects/liquids/liquid_stream_draw.c](../../../src/game/effects/liquids/liquid_stream_draw.c) | 2 | The word at `0x8008A24C` points to `liquid_stream_emit`. |
| `game_10B380` | `0x0DDED0` | [effects/liquids/boiler_lift_stream.c](../../../src/game/effects/liquids/boiler_lift_stream.c) | 6 | The boiler lift schedules the stream. Its start, trail splats, quad fade and drop shrink share the file. |
| `game_10B7C0` | `0x0DE310` | [camera/camera_update_canyon.c](../../../src/game/camera/camera_update_canyon.c) | 1 | `gLevelCameraUpdateCallbacks[14]` at `0x800896A8` selects `level_w2_canyon_camera_update`. |
| `game_10B7D0` | `0x0DE320` | [levels/canyon_rocket_and_objects.c](../../../src/game/levels/canyon_rocket_and_objects.c) | 4 | Level update slot 11 is empty. The other entries handle a canyon rocket hit, pair rotating textures and bob placed objects. |
| `game_10BC70` | `0x0DE7C0` | [effects/beams/canyon_zone_beam.c](../../../src/game/effects/beams/canyon_zone_beam.c) | 3 | The word at `0x8008A660` points to `canyon_emit_zone_beam`. |
| `game_10C090` | `0x0DEBE0` | [effects/lighting/canyon_lights.c](../../../src/game/effects/lighting/canyon_lights.c) | 2 | `event_command_effect` calls `canyon_clear_light_pair` at `0x1509DBA4`. |
| `game_10C140` | `0x0DEC90` | [levels/level_rain_and_timer.c](../../../src/game/levels/level_rain_and_timer.c) | 1 | `gLevelUpdateCallbacks[4]` at `0x8008CD14` selects `level_update_rain_and_reset_timer`. |
| `game_10C170` | `0x0DECC0` | [effects/particles/explosion_aftermath.c](../../../src/game/effects/particles/explosion_aftermath.c) | 3 | `event_create_effect` calls `explosion_with_aftermath_create` at `0x1509D6C8`. |
| `game_10CCD0` | `0x0DF820` | [camera/camera_update_harbour.c](../../../src/game/camera/camera_update_harbour.c) | 1 | `gLevelCameraUpdateCallbacks[9]` at `0x80089694` selects `level_w2_harbour_camera_update`. |
| `game_10CD70` | `0x0DF8C0` | [levels/level_update_harbour.c](../../../src/game/levels/level_update_harbour.c) | 2 | `level_w2_harbour_draw` calls `harbour_texture_zone_disabled` at `0x150DFC20`. |
| `game_10D080` | `0x0DFBD0` | [levels/harbour_draw_and_yaw.c](../../../src/game/levels/harbour_draw_and_yaw.c) | 3 | `level_draw` calls the harbour draw. Adjacent entries update placed object yaw and set joint 1. |
| `game_10D280` | `0x0DFDD0` | [effects/actors/timed_tile_and_electrified_actor.c](../../../src/game/effects/actors/timed_tile_and_electrified_actor.c) | 3 | The timed attachment tile and the electrified actor update and event handlers are callback entries. |
| `game_10D7B0` | `0x0E0300` | [effects/patch_drips_fade_and_flash.c](../../../src/game/effects/patch_drips_fade_and_flash.c) | 5 | The cutscene command flashes joint 2. Other entries enable a patch mesh, create projectile drips, emit sparks and fade an object with distance. |
| `game_10DD20` | `0x0E0870` | [effects/actors/model_34_death_explosion.c](../../../src/game/effects/actors/model_34_death_explosion.c) | 1 | `actor_create_death_effect` calls `actor_death_model_34_explosion` at `0x1507DAFC`. |
| `game_10E090` | `0x0E0BE0` | [actors/actor_pushed_movement.c](../../../src/game/actors/actor_pushed_movement.c) | 1 | The word at `0x8008607C` points to `actor_update_pushed_movement`. |
| `game_10E240` | `0x0E0D90` | [camera/camera_update_tunnels.c](../../../src/game/camera/camera_update_tunnels.c) | 1 | `gLevelCameraUpdateCallbacks[12]` at `0x800896A0` selects `level_w2_tunnels_camera_update`. |
| `game_10E510` | `0x0E1060` | [placed_objects/placed_object_smoke.c](../../../src/game/placed_objects/placed_object_smoke.c) | 2 | `event_create_effect` calls `placed_object_smoke_emitter_create` at `0x1509D4C4`. |
| `game_10EA20` | `0x0E1570` | [weapons/shot_first_hit.c](../../../src/game/weapons/shot_first_hit.c) | 1 | `actor_event_fire_shot` calls `shot_hit_first_actor` at `0x15073030`. |
| `game_10ECB0` | `0x0E1800` | [camera/camera_update_machine_gun_nest.c](../../../src/game/camera/camera_update_machine_gun_nest.c) | 1 | `gLevelCameraUpdateCallbacks[33]` at `0x800896F4` selects `level_w2_machinegunnest_camera_update`. |
| `game_10ED10` | `0x0E1860` | [camera/camera_update_outside_molehole.c](../../../src/game/camera/camera_update_outside_molehole.c) | 1 | `gLevelCameraUpdateCallbacks[35]` at `0x800896FC` selects `level_w2_outside_molehole_camera_update`. |
| `game_10EF60` | `0x0E1AB0` | [weapons/shot_tracer.c](../../../src/game/weapons/shot_tracer.c) | 8 | `cutscene_handle_playback_event` calls `shot_tracer_create` at `0x15026EF8`. |
| `game_1104D0` | `0x0E3020` | [effects/fire/ground_fire_sweep.c](../../../src/game/effects/fire/ground_fire_sweep.c) | 10 | `event_create_effect` calls `ground_fire_sweep_between_points` at `0x1509D590`. |
| `game_1114C0` | `0x0E4010` | [weapons/bullet_end_and_beam_growth.c](../../../src/game/weapons/bullet_end_and_beam_growth.c) | 3 | Bullet end handlers apply an area attack or sweep impact. The final entry grows a beam at its X and Z rates. |
| `game_111670` | `0x0E41C0` | [weapons/camera_shot_impacts.c](../../../src/game/weapons/camera_shot_impacts.c) | 3 | `molehole_update_tracers` calls `shot_impacts_scatter_near_camera` at `0x150E5C04`. |
| `game_111A00` | `0x0E4550` | [weapons/shot_impact_particles.c](../../../src/game/weapons/shot_impact_particles.c) | 6 | `shot_impacts_sample_ground` calls `shot_impact_create` at `0x150E44C8`. |
| `game_112F90` | `0x0E5AE0` | [weapons/molehole_tracers.c](../../../src/game/weapons/molehole_tracers.c) | 1 | `level_w2_outside_molehole_update` calls `molehole_update_tracers` at `0x150EA8EC`. |
| `game_113480` | `0x0E5FD0` | [weapons/tracer_beam_create.c](../../../src/game/weapons/tracer_beam_create.c) | 1 | `tracer_stream_update` calls `tracer_beam_create` at `0x150E6D6C`. |
| `game_1136E0` | `0x0E6230` | [weapons/tracer_beam_vertices_and_impact.c](../../../src/game/weapons/tracer_beam_vertices_and_impact.c) | 4 | The word at `0x80089CF4` points to `tracer_beam_update`. |
| `game_113D60` | `0x0E68B0` | [weapons/tracer_streams_and_blasts.c](../../../src/game/weapons/tracer_streams_and_blasts.c) | 29 | Zone effects aim and update tracer streams. The file also creates screen impacts, scorch marks, smoke and distant blast dust and debris. |
| `game_116D40` | `0x0E9890` | [effects/particles/explosion_burst.c](../../../src/game/effects/particles/explosion_burst.c) | 2 | The word at `0x8008A58C` points to `explosion_emitter_update`. |
| `game_117490` | `0x0E9FE0` | [cutscenes/cutscene_bubble_spray.c](../../../src/game/cutscenes/cutscene_bubble_spray.c) | 3 | `cutscene_handle_playback_event` calls `cutscene_create_bubble_spray` at `0x15028148`. |
| `game_117940` | `0x0EA490` | [effects/liquids/blood_spray_power.c](../../../src/game/effects/liquids/blood_spray_power.c) | 1 | The word at `0x80089B64` points to `blood_spray_power_sine`. |
| `game_1179B0` | `0x0EA500` | [cutscenes/cutscene_bubble_drip.c](../../../src/game/cutscenes/cutscene_bubble_drip.c) | 2 | `cutscene_handle_playback_event` calls `cutscene_create_bubble_drip` at `0x150281BC`. |
| `game_117D90` | `0x0EA8E0` | [levels/level_update_outside_molehole.c](../../../src/game/levels/level_update_outside_molehole.c) | 3 | The level update slot selects Outside the Molehole. Object bullet hits and a state 3 spin callback are in the same unit. |
| `game_117FC0` | `0x0EAB10` | [effects/lighting/moving_ground_light_emitter.c](../../../src/game/effects/lighting/moving_ground_light_emitter.c) | 2 | The word at `0x8008A598` points to `moving_light_emitter_update`. |
| `game_118400` | `0x0EAF50` | [effects/ground/shc_soldier_ground_decal.c](../../../src/game/effects/ground/shc_soldier_ground_decal.c) | 3 | The word at `0x8008A0A0` points to `shc_soldier_select_ground_effect`. |
| `game_118670` | `0x0EB1C0` | [camera/camera_update_tank_factory.c](../../../src/game/camera/camera_update_tank_factory.c) | 1 | `gLevelCameraUpdateCallbacks[4]` at `0x80089680` selects `level_w2_tank_factory_camera_update`. |
| `game_1188E0` | `0x0EB430` | [weapons/tank_factory_shot_tests.c](../../../src/game/weapons/tank_factory_shot_tests.c) | 5 | `shot_apply_hit` tests a shot segment. The companion routines handle rocket steps, proximity tilt and target explosions. |
| `game_119370` | `0x0EBEC0` | [weapons/scattered_bullet.c](../../../src/game/weapons/scattered_bullet.c) | 3 | `actor_callback_fire_scattered_bullet_0` calls `actor_fire_scattered_bullet` at `0x1507077C`. |
| `game_119960` | `0x0EC4B0` | [camera/camera_update_tank_tunnel.c](../../../src/game/camera/camera_update_tank_tunnel.c) | 1 | `gLevelCameraUpdateCallbacks[32]` at `0x800896F0` selects `level_w2_tanktunnel_camera_update`. |
| `game_1199D0` | `0x0EC520` | [effects/particles/green_vapor_and_actor_tint.c](../../../src/game/effects/particles/green_vapor_and_actor_tint.c) | 7 | The vapor vent and emitter lead into tint creation, splash and update. The last function is the Warboss camera update. |
| `game_11C2B0` | `0x0EEE00` | [effects/beams/lightning_beam.c](../../../src/game/effects/beams/lightning_beam.c) | 5 | `actor_callback_fire_lightning_beam` calls `actor_fire_lightning_beam` at `0x150706AC`. |
| `game_11CC60` | `0x0EF7B0` | [effects/beams/lightning_beam_events.c](../../../src/game/effects/beams/lightning_beam_events.c) | 4 | The word at `0x80089F14` points to `lightning_beam_free_later`. |
| `game_11D030` | `0x0EFB80` | [effects/beams/lightning_beam_sparks_and_flare.c](../../../src/game/effects/beams/lightning_beam_sparks_and_flare.c) | 4 | `lightning_beam_create` calls `lightning_beam_flare_create` at `0x150EF330`. |
| `game_11D710` | `0x0F0260` | [effects/beams/lightning_bolt_release.c](../../../src/game/effects/beams/lightning_bolt_release.c) | 3 | The word at `0x8008F950` points to `lightning_beam_bolt_free_later_hook`. |
| `game_11D770` | `0x0F02C0` | [effects/beams/lightning_sparks_and_flare_release.c](../../../src/game/effects/beams/lightning_sparks_and_flare_release.c) | 5 | The word at `0x8008A708` points to `lightning_beam_sparks_free_later`. |
| `game_11D830` | `0x0F0380` | [effects/beams/lightning_beam_and_actor_glow.c](../../../src/game/effects/beams/lightning_beam_and_actor_glow.c) | 21 | Lightning cleanup, trails and events share the unit with side bullets, actor glow and mist, model `0x7B` updates and a model `0x4A` explosion. |
| `game_11F5A0` | `0x0F20F0` | [levels/level_update_warboss.c](../../../src/game/levels/level_update_warboss.c) | 1 | `gLevelUpdateCallbacks[25]` at `0x8008CD68` selects `level_w2_warboss_update`. |
| `game_11F6E0` | `0x0F2230` | [effects/actors/joint_19_spark_burst.c](../../../src/game/effects/actors/joint_19_spark_burst.c) | 1 | `actor_callback_joint_19_spark_burst` calls `actor_create_joint_19_spark_burst` at `0x15071D20`. |
| `game_11F780` | `0x0F22D0` | [effects/ground/experiment_ground_sparks.c](../../../src/game/effects/ground/experiment_ground_sparks.c) | 3 | The word at `0x8008A0A4` points to `experiment_select_ground_effect`. |
| `game_11F890` | `0x0F23E0` | [effects/scenery/lab_swing.c](../../../src/game/effects/scenery/lab_swing.c) | 4 | The word at `0x800898F0` points to `lab_model_update_swing`. |
| `game_11FB50` | `0x0F26A0` | [camera/camera_update_haunted_house.c](../../../src/game/camera/camera_update_haunted_house.c) | 2 | The Haunted House camera callback is paired with the zone disable helper. |
| `game_11FF10` | `0x0F2A60` | [levels/haunted_house_and_target_rings.c](../../../src/game/levels/haunted_house_and_target_rings.c) | 7 | The Haunted House update is followed by target ring creation, beam events, updates and vertex building. |
| `game_120860` | `0x0F33B0` | [levels/haunted_house_visibility.c](../../../src/game/levels/haunted_house_visibility.c) | 2 | `view_update_leaf` calls `haunted_house_update_leaf_visibility` at `0x1510FD04`. |
| `game_120950` | `0x0F34A0` | [actors/flying_carrier.c](../../../src/game/actors/flying_carrier.c) | 2 | The word at `0x80086068` points to `actor_update_flying_carrier`. |
| `game_1218A0` | `0x0F43F0` | [camera/camera_update_horror_intro.c](../../../src/game/camera/camera_update_horror_intro.c) | 1 | `gLevelCameraUpdateCallbacks[24]` at `0x800896D0` selects `level_w3_horror_intro_camera_update`. |
| `game_121A20` | `0x0F4570` | [effects/scenery/drifting_models.c](../../../src/game/effects/scenery/drifting_models.c) | 6 | `zone_drifting_model_emitter_update` calls `drifting_model_create` at `0x150FAC80`. |
| `game_122650` | `0x0F51A0` | [levels/horror_intro_drift_requests.c](../../../src/game/levels/horror_intro_drift_requests.c) | 3 | Zone requests for drifting models, their consumption and the Horror Intro level update share the file. |
| `game_122760` | `0x0F52B0` | [levels/bank_entrance.c](../../../src/game/levels/bank_entrance.c) | 2 | The word at `0x800896F8` points to `level_w5_bank_entrance_camera_update`. |
| `game_1227F0` | `0x0F5340` | [cutscenes/cutscene_tripwire_flags.c](../../../src/game/cutscenes/cutscene_tripwire_flags.c) | 1 | `cutscene_handle_control_event` calls the helper that clears tripwire zone flags. |
| `game_1228D0` | `0x0F5420` | [cutscenes/cutscene_throne_image.c](../../../src/game/cutscenes/cutscene_throne_image.c) | 1 | `cutscene_handle_control_event` calls `cutscene_create_throne_image` at `0x1502601C`. |
| `game_122A40` | `0x0F5590` | [levels/throne_room_image_fade.c](../../../src/game/levels/throne_room_image_fade.c) | 3 | The scale and fade callbacks for tiled images precede the Throne Room update. |
| `game_122B60` | `0x0F56B0` | [effects/actors/attachment_tiles_smoke_and_beam.c](../../../src/game/effects/actors/attachment_tiles_smoke_and_beam.c) | 9 | Attachment frame and tile callbacks precede joint 5 smoke creation and underside beam lifetime management. |
| `game_123870` | `0x0F63C0` | [effects/beams/underside_beam_event.c](../../../src/game/effects/beams/underside_beam_event.c) | 1 | The word at `0x8008A9A8` points to `underside_beam_event`. |
| `game_1238B0` | `0x0F6400` | [effects/beams/underside_beam_unlink.c](../../../src/game/effects/beams/underside_beam_unlink.c) | 1 | `underside_beam_child_free_later` calls `underside_beam_unlink` at `0x150F642C`. |
| `game_1238D0` | `0x0F6420` | [effects/beams/underside_and_flare_beam_release.c](../../../src/game/effects/beams/underside_and_flare_beam_release.c) | 4 | Two entries release an underside beam child. The other entries cover the flare release hook and deferred release of set 16. |
| `game_123960` | `0x0F64B0` | [effects/beams/flare_release_and_joint_arcs.c](../../../src/game/effects/beams/flare_release_and_joint_arcs.c) | 3 | The flare beam set 16 release shares its unit with the joint arc update and event handler. |
| `game_123D40` | `0x0F6890` | [cutscenes/cutscene_actor_blood_spray.c](../../../src/game/cutscenes/cutscene_actor_blood_spray.c) | 2 | `cutscene_handle_playback_event` calls `cutscene_create_actor_blood_spray` at `0x1502796C`. |
| `game_123FB0` | `0x0F6B00` | [camera/camera_update_bank.c](../../../src/game/camera/camera_update_bank.c) | 1 | `gLevelCameraUpdateCallbacks[23]` at `0x800896CC` selects `level_w5_bank_camera_update`. |
| `game_124260` | `0x0F6DB0` | [ui/aim_marker.c](../../../src/game/ui/aim_marker.c) | 7 | `event_dispatch_effect_native_4` calls `aim_marker_request_removal` at `0x1509D800`. |
| `game_124920` | `0x0F7470` | [weapons/slow_bullet.c](../../../src/game/weapons/slow_bullet.c) | 7 | `actor_gun_fire_slow_bullet` calls `slow_bullet_create` at `0x150FF1FC`. |
| `game_125A50` | `0x0F85A0` | [zones/impact_sparks_and_damage_stages.c](../../../src/game/zones/impact_sparks_and_damage_stages.c) | 4 | Impact sparks and timed zone events share the unit with the damage stage event and advance routines. |
| `game_126BD0` | `0x0F9720` | [zones/damage_release_and_cutscene_gun.c](../../../src/game/zones/damage_release_and_cutscene_gun.c) | 6 | The damage stage pair and release operations precede a joint 23 flash and a carried gun fired by a cutscene. |
| `game_126ED0` | `0x0F9A20` | [camera/camera_update_end_arena.c](../../../src/game/camera/camera_update_end_arena.c) | 1 | `gLevelCameraUpdateCallbacks[28]` at `0x800896E0` selects `level_w5_end_arena_camera_update`. |
| `game_126F60` | `0x0F9AB0` | [rendering/sky_points.c](../../../src/game/rendering/sky_points.c) | 1 | The word at `0x800891DC` points to `sky_draw_points`. |
| `game_127060` | `0x0F9BB0` | [effects/twin_jets_zone_lights_and_million_display.c](../../../src/game/effects/twin_jets_zone_lights_and_million_display.c) | 13 | Timed jets, the joint 5 splash, drifting models and switched lights share this unit with the cutscene million display and its transforms. |
| `game_1286F0` | `0x0FB240` | [effects/animated_model_fade.c](../../../src/game/effects/animated_model_fade.c) | 2 | `screen_effect_fade_in` calls `effect_fade_in_alpha` at `0x150FB304`. |
| `game_128790` | `0x0FB2E0` | [effects/screen/screen_fade_and_joint_fire.c](../../../src/game/effects/screen/screen_fade_and_joint_fire.c) | 2 | The screen fade and a cutscene shot from joint 14 share this unit. |
| `game_128970` | `0x0FB4C0` | [rendering/sky_visible_points.c](../../../src/game/rendering/sky_visible_points.c) · [assembly](../../../src/game/rendering/sky_visible_points.s) | 1 | `sky_draw_points` calls `sky_emit_visible_points` at `0x150F9B98`. |
| `game_128D70` | `0x0FB8C0` | [weapons/actor_gunfire.c](../../../src/game/weapons/actor_gunfire.c) | 5 | `actor_callback_start_gunfire` calls `actor_gunfire_create` at `0x15071294`. |
| `game_129DE0` | `0x0FC930` | [weapons/gunfire_filter_and_cleanup.c](../../../src/game/weapons/gunfire_filter_and_cleanup.c) | 3 | The shot filter excludes four models. The other entries destroy the gunfire child and defer release. |
| `game_129E80` | `0x0FC9D0` | [weapons/actor_gunfire_free.c](../../../src/game/weapons/actor_gunfire_free.c) | 1 | The word at `0x8008A844` points to `actor_gunfire_free`. |

## Multiplayer, rendering and level callbacks

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_129EB0` | `0x0FCA00` | [camera/camera_update_arena.c](../../../src/game/camera/camera_update_arena.c) | 1 | `gLevelCameraUpdateCallbacks[19]` at `0x800896BC` selects `level_wmp_arena_camera_update`. |
| `game_129EE0` | `0x0FCA30` | [events/event_27_zone_burst.c](../../../src/game/events/event_27_zone_burst.c) | 3 | Event 27 creates effects and emits a zone burst. The camera shake scale comes from a zone. |
| `game_12A460` | `0x0FCFB0` | [effects/beams/sound_cooldowns_and_strike_beam.c](../../../src/game/effects/beams/sound_cooldowns_and_strike_beam.c) | 4 | The level callback advances actor sound cooldowns. Creation, update and owner events drive the strike beam. |
| `game_12B050` | `0x0FDBA0` | [effects/beams/strike_beam_vertices_and_release.c](../../../src/game/effects/beams/strike_beam_vertices_and_release.c) | 4 | The word at `0x80089EAC` points to `actor_strike_beam_build_vertices`. |
| `game_12B1C0` | `0x0FDD10` | [levels/level_update_beach.c](../../../src/game/levels/level_update_beach.c) | 1 | `gLevelUpdateCallbacks[17]` at `0x8008CD48` selects `level_wmp_beach_update`. |
| `game_12B250` | `0x0FDDA0` | [weapons/gun_slot_3.c](../../../src/game/weapons/gun_slot_3.c) | 5 | `actor_callback_fire_gun_slot_3` calls `gun_slot_3_fire` at `0x150707E0`. |
| `game_12B7D0` | `0x0FE320` | [weapons/gun_slot_2.c](../../../src/game/weapons/gun_slot_2.c) | 5 | `actor_callback_fire_gun_slot_2` calls `gun_slot_2_fire` at `0x15070848`. |
| `game_12BD10` | `0x0FE860` | [weapons/gun_slot_5.c](../../../src/game/weapons/gun_slot_5.c) | 3 | `actor_callback_fire_gun_slot_5` calls `gun_slot_5_fire` at `0x150712C4`. |
| `game_12C1E0` | `0x0FED30` | [weapons/carried_gun.c](../../../src/game/weapons/carried_gun.c) | 9 | `actor_callback_fire_carried_gun` calls `actor_gun_fire_bullet` at `0x150713A0`. |
| `game_12CCF0` | `0x0FF840` | [weapons/shotgun.c](../../../src/game/weapons/shotgun.c) | 7 | `actor_callback_shotgun_far` calls `shotgun_fire` at `0x15071458`. |
| `game_12D630` | `0x100180` | [effects/actors/actor_view_timer.c](../../../src/game/effects/actors/actor_view_timer.c) | 4 | `attachment_clear_actor_effects` calls `actor_view_timer_send_cancel` at `0x15031D40`. |
| `game_12D7E0` | `0x100330` | [camera/camera_update_heist.c](../../../src/game/camera/camera_update_heist.c) | 1 | `gLevelCameraUpdateCallbacks[8]` at `0x80089690` selects `level_wmp_heist_camera_update`. |
| `game_12D7F0` | `0x100340` | [levels/multiplayer_heist.c](../../../src/game/levels/multiplayer_heist.c) | 2 | `level_draw` calls `level_wmp_heist_draw` at `0x1510BB5C`. |
| `game_12DAB0` | `0x100600` | [effects/beams/actor_beam_create.c](../../../src/game/effects/beams/actor_beam_create.c) | 1 | `beam_effect_create_preset` calls `beam_effect_create_for_actor` at `0x151027D0`. |
| `game_12E540` | `0x101090` | [effects/beams/actor_beam_vertices_and_release.c](../../../src/game/effects/beams/actor_beam_vertices_and_release.c) | 14 | The callback at `0x80089E64` builds beam vertices. Other entries update endpoints and free the surface, light, sprites and flare. |
| `game_12F400` | `0x101F50` | [effects/beams/actor_beam_presets.c](../../../src/game/effects/beams/actor_beam_presets.c) | 8 | `attachment_update_beam` uses a preset. The remaining helpers animate the beam, build its surface and control the visibility of its sprites and flare. |
| `game_12FDD0` | `0x102920` | [weapons/bullet_hole_and_muzzle_flash.c](../../../src/game/weapons/bullet_hole_and_muzzle_flash.c) | 2 | `bullet_end_hole_and_fragments` calls `bullet_hole_create` at `0x1510563C`. |
| `game_130200` | `0x102D50` | [weapons/muzzle_flash_event.c](../../../src/game/weapons/muzzle_flash_event.c) | 1 | The word at `0x80089F6C` points to `muzzle_flash_owner_event`. |
| `game_130240` | `0x102D90` | [weapons/muzzle_flash_geometry.c](../../../src/game/weapons/muzzle_flash_geometry.c) | 3 | `rocket_create` calls `muzzle_flash_sprite_create` at `0x151C10E0`. |
| `game_1308E0` | `0x103430` | [camera/camera_update_war.c](../../../src/game/camera/camera_update_war.c) | 1 | `gLevelCameraUpdateCallbacks[15]` at `0x800896AC` selects `level_wmp_war_camera_update`. |
| `game_130B40` | `0x103690` | [levels/war_update_and_hit_fragments.c](../../../src/game/levels/war_update_and_hit_fragments.c) | 3 | The War level update shares the unit with a model 226 fragment burst and the action 57 voice callback. |
| `game_130CB0` | `0x103800` | [audio/actor_event_sounds.c](../../../src/game/audio/actor_event_sounds.c) | 5 | `event_play_sound` starts the actor variant. The camera selects one of two update callbacks. The other entries reset and advance cooldowns. |
| `game_1312F0` | `0x103E40` | [weapons/missile_explosion.c](../../../src/game/weapons/missile_explosion.c) | 1 | `actor_explode_as_missile` calls `missile_explode` at `0x15070CC4`. |
| `game_131620` | `0x104170` | [camera/impact_camera_effect.c](../../../src/game/camera/impact_camera_effect.c) | 4 | The impact effect has create, update and draw entries. The unit ends with a player matrix physics query. |
| `game_1319D0` | `0x104520` | [camera/camera_update_tank.c](../../../src/game/camera/camera_update_tank.c) | 1 | `gLevelCameraUpdateCallbacks[11]` at `0x8008969C` selects `level_wmp_tank_camera_update`. |
| `game_131A90` | `0x1045E0` | [effects/sprite_hooks_and_surface_height.c](../../../src/game/effects/sprite_hooks_and_surface_height.c) | 5 | Two empty actor hooks and two sprite callbacks precede the search for the nearest upward surface height. |
| `game_131F30` | `0x104A80` | [zones/electric_danger_zones.c](../../../src/game/zones/electric_danger_zones.c) | 11 | Tunnels switch events, arc emission, rectangular danger zones and the resulting bursts share this file with a bullet impact handler. |
| `game_133190` | `0x105CE0` | [effects/beams/electric_arcs.c](../../../src/game/effects/beams/electric_arcs.c) | 37 | The emitter starts an arc. Bézier weights and derivatives shape its points, and chain, surface and joint helpers place the arcs. |
| `game_135490` | `0x107FE0` | [camera/camera_update_raptor.c](../../../src/game/camera/camera_update_raptor.c) | 1 | `gLevelCameraUpdateCallbacks[25]` at `0x800896D4` selects `level_wmp_raptor_camera_update`. |
| `game_1355D0` | `0x108120` | [effects/actors/actor_smoke_column_burst.c](../../../src/game/effects/actors/actor_smoke_column_burst.c) | 1 | `event_create_effect` calls `actor_burst_with_smoke_column` at `0x1509D208`. |
| `game_135780` | `0x1082D0` | [effects/beams/red_arc_emitter.c](../../../src/game/effects/beams/red_arc_emitter.c) | 3 | The word at `0x8008A580` points to `red_arc_emitter_tick`. |
| `game_135D00` | `0x108850` | [effects/scenery/swinging_lamp.c](../../../src/game/effects/scenery/swinging_lamp.c) | 11 | `zone_light_start_swinging_lamp` calls `swinging_lamp_create` at `0x1500987C`. |
| `game_1368C0` | `0x109410` | [effects/actors/line_emitters_and_twin_smoke.c](../../../src/game/effects/actors/line_emitters_and_twin_smoke.c) | 8 | Actors and placed objects create line emitters for sprites and models. Twin smoke has separate create and update entries. |
| `game_137D20` | `0x10A870` | [effects/actors/line_and_smoke_events.c](../../../src/game/effects/actors/line_and_smoke_events.c) | 2 | The word at `0x8008A940` points to `actor_joint_9_line_emitter_event`. |
| `game_137DE0` | `0x10A930` | [cutscenes/cutscene_frontend_image.c](../../../src/game/cutscenes/cutscene_frontend_image.c) | 1 | `cutscene_handle_control_event` calls `cutscene_create_frontend_image` at `0x15026044`. |
| `game_137ED0` | `0x10AA20` | [levels/frontend_clock.c](../../../src/game/levels/frontend_clock.c) | 3 | The frontend update and the placed clock and pendulum callbacks make up this unit. |
| `game_138390` | `0x10AEE0` | [rendering/view_frustum_test.c](../../../src/game/rendering/view_frustum_test.c) | 1 | `tumbling_strip_draw` calls `view_point_outside_frustum` at `0x1517A448`. |
| `game_138520` | `0x10B070` | [rendering/view_projection.c](../../../src/game/rendering/view_projection.c) | 7 | `level_load` calls `views_set_clip_planes` at `0x15007EFC`. |
| `game_138B40` | `0x10B690` | [rendering/level_draw.c](../../../src/game/rendering/level_draw.c) | 4 | `level_update` calls `level_draw`. View projection, matrix loading and scaling share the same file. |
| `game_139410` | `0x10BF60` | [rendering/level_texture_orbit.c](../../../src/game/rendering/level_texture_orbit.c) | 3 | `level_dino_arena_init_texture_orbit` calls `level_texture_orbit_create` at `0x1500FFB4`. |
| `game_13AE20` | `0x10D970` | [rendering/ground_shadows.c](../../../src/game/rendering/ground_shadows.c) | 5 | `actor_update_ground_shadows` calls `ground_shadow_create` at `0x1502C310`. |
| `game_13D350` | `0x10FEA0` | [rendering/sky_render.c](../../../src/game/rendering/sky_render.c) | 12 | `view_draw_level` calls the sky dispatcher. The five draw callbacks start at `0x800891D8`. The tiled draw uses the face table at `0x800A2DA0`. |

## Placed object behavior

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_142560` | `0x1150B0` | [placed_objects/placed_object_spin_and_drop.c](../../../src/game/placed_objects/placed_object_spin_and_drop.c) | 7 | `placed_object_counterrotate_cog` calls `placed_object_spin_z` at `0x150C7918`. |
| `game_142A70` | `0x1155C0` | [placed_objects/placed_object_platform_tilt.c](../../../src/game/placed_objects/placed_object_platform_tilt.c) | 6 | Platform motion, contact offsets and tilt callbacks share the unit with texture scroll vertex updates. |
| `game_1435C0` | `0x116110` | [placed_objects/placed_object_scroll_and_bob.c](../../../src/game/placed_objects/placed_object_scroll_and_bob.c) | 3 | `placed_object_scroll_with_cog_speed` calls `placed_object_start_texture_scroll` at `0x150C7970`. |
| `game_143870` | `0x1163C0` | [placed_objects/placed_object_spinner.c](../../../src/game/placed_objects/placed_object_spinner.c) | 4 | `placed_object_update_paddock_spinner` calls `placed_object_update_spinner` at `0x150BE23C`. |
| `game_143DE0` | `0x116930` | [placed_objects/placed_object_target_motion.c](../../../src/game/placed_objects/placed_object_target_motion.c) | 7 | Contact activation and target approach sit alongside spin rates, morph interpolation and the spring angle step. |
| `game_144950` | `0x1174A0` | [placed_objects/placed_object_spring_yz.c](../../../src/game/placed_objects/placed_object_spring_yz.c) | 2 | The word at `0x8008902C` points to `placed_object_spring_z`. |
| `game_1449A0` | `0x1174F0` | [placed_objects/placed_object_spring_x_and_rebound.c](../../../src/game/placed_objects/placed_object_spring_x_and_rebound.c) | 4 | `placed_object_update_proximity_tilt` calls `placed_object_rebound_x` at `0x150EB874`. |
| `game_144C70` | `0x1177C0` | [placed_objects/placed_object_doors_and_vertices.c](../../../src/game/placed_objects/placed_object_doors_and_vertices.c) | 14 | Moving lifts, contact and hinge tests lead into door updates. Three more routines animate vertex groups. |
| `game_147470` | `0x119FC0` | [placed_objects/placed_object_health_pickup.c](../../../src/game/placed_objects/placed_object_health_pickup.c) | 1 | The word at `0x80088D50` points to `placed_object_update_health_pickup`. |
| `game_1478C0` | `0x11A410` | [placed_objects/placed_object_texture_animation.c](../../../src/game/placed_objects/placed_object_texture_animation.c) | 4 | `placed_object_scroll_bound_texture` calls `placed_object_find_texture_commands` at `0x150C4EE4`. |
| `game_147C70` | `0x11A7C0` | [placed_objects/placed_object_texture_deformation.c](../../../src/game/placed_objects/placed_object_texture_deformation.c) | 2 | The word at `0x80088E28` points to `placed_object_animate_deformed_texture`. |
| `game_1483E0` | `0x11AF30` | [placed_objects/placed_object_mesh_and_sway.c](../../../src/game/placed_objects/placed_object_mesh_and_sway.c) | 20 | Placed object callbacks rotate or scroll textures, move meshes, update visibility and play contact sounds during sway. |
| `game_14BC30` | `0x11E780` | [placed_objects/placed_object_sound_and_slide.c](../../../src/game/placed_objects/placed_object_sound_and_slide.c) | 3 | The word at `0x80088FCC` points to `placed_object_update_motion_with_sound`. |
| `game_14C3F0` | `0x11EF40` | [placed_objects/placed_object_follow_and_sink.c](../../../src/game/placed_objects/placed_object_follow_and_sink.c) | 7 | Follow, position copy, fade and sink callbacks share the unit with a four-panel door update. |
| `game_14CE30` | `0x11F980` | [placed_objects/placed_object_door_groups.c](../../../src/game/placed_objects/placed_object_door_groups.c) | 2 | `level_load` calls `placed_object_reset_door_groups` at `0x15007E34`. |
| `game_14D0D0` | `0x11FC20` | [placed_objects/framebuffer_and_draw_hooks.c](../../../src/game/placed_objects/framebuffer_and_draw_hooks.c) | 3 | `level_update` calls the frame index hook. Two adjacent placed object draw effect hooks also return immediately. |

## Camera motion and controls

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_14D110` | `0x11FC60` | [camera/camera_aim.c](../../../src/game/camera/camera_aim.c) | 5 | `camera_update_aim_mode` calls `camera_start_aim` at `0x151233B8`. |
| `game_14EE80` | `0x1219D0` | [camera/camera_overview.c](../../../src/game/camera/camera_overview.c) | 3 | `camera_run_exclusive_mode` calls `camera_update_overview` at `0x15128600`. |
| `game_14F130` | `0x121C80` | [camera/camera_behind_actor.c](../../../src/game/camera/camera_behind_actor.c) | 1 | `camera_run_movement_mode` calls `camera_move_behind_actor` at `0x1512845C`. |
| `game_14F580` | `0x1220D0` | [camera/camera_follow_and_face.c](../../../src/game/camera/camera_follow_and_face.c) | 2 | `camera_follow_actor` calls `camera_move_follow_current_yaw` at `0x15126218`. |
| `game_155C90` | `0x1287E0` | [camera/camera_angle_offsets.c](../../../src/game/camera/camera_angle_offsets.c) | 1 | `camera_update` calls `camera_update_angle_offsets` at `0x15123044`. |
| `game_156160` | `0x128CB0` | [camera/camera_commands.c](../../../src/game/camera/camera_commands.c) | 1 | `camera_update` calls `camera_process_commands` at `0x15122E84`. |
| `game_156D70` | `0x1298C0` | [camera/camera_fixed_point.c](../../../src/game/camera/camera_fixed_point.c) | 2 | `camera_init` calls `camera_init_point_state` at `0x150056D4`. |
| `game_1570E0` | `0x129C30` | [camera/camera_free_and_menu.c](../../../src/game/camera/camera_free_and_menu.c) | 2 | `camera_run_exclusive_mode` calls `camera_update_menu_view` at `0x15128590`. |
| `game_157840` | `0x12A390` | [camera/camera_obstacle_scan.c](../../../src/game/camera/camera_obstacle_scan.c) | 15 | The camera samples depth, stores hits, swings past obstacles and resolves collisions. Control yaw and keep-out handling share this file. |
| `game_159940` | `0x12C490` | [camera/camera_view_animation.c](../../../src/game/camera/camera_view_animation.c) | 6 | `camera_update_all` builds the view matrix. The same unit stretches the view and loads, starts and updates view animations. |
| `game_15A830` | `0x12D380` | [camera/camera_mode_400000_hook.c](../../../src/game/camera/camera_mode_400000_hook.c) | 1 | `camera_run_exclusive_mode` calls this empty entry for the `0x400000` mode. |
| `game_15A840` | `0x12D390` | [camera/camera_button_orbit.c](../../../src/game/camera/camera_button_orbit.c) | 1 | `camera_update` calls `camera_orbit_from_buttons` at `0x15122FB4`. |
| `game_15AA10` | `0x12D560` | [camera/camera_command_queue.c](../../../src/game/camera/camera_command_queue.c) | 4 | `camera_update_front_view` calls `camera_push_command` at `0x15125AB4`. |
| `game_15ABA0` | `0x12D6F0` | [camera/camera_shake.c](../../../src/game/camera/camera_shake.c) | 3 | `camera_init` calls `camera_shake_stop` at `0x15005710`. |
| `game_15B200` | `0x12DD50` | [camera/camera_line_motion.c](../../../src/game/camera/camera_line_motion.c) | 2 | `camera_apply_zone` calls `camera_init_line` at `0x1512F5A4`. |
| `game_15B5F0` | `0x12E140` | [camera/camera_height.c](../../../src/game/camera/camera_height.c) | 1 | `camera_apply_zone` calls `camera_update_height` at `0x1512F748`. |
| `game_15B960` | `0x12E4B0` | [camera/camera_close_view.c](../../../src/game/camera/camera_close_view.c) | 1 | `camera_run_exclusive_mode` calls `camera_update_close_view` at `0x151285D8`. |
| `game_15BAA0` | `0x12E5F0` | [camera/camera_depth_row.c](../../../src/game/camera/camera_depth_row.c) | 1 | `level_draw` calls `camera_copy_depth_row` at `0x1510BE20`. |
| `game_15BD90` | `0x12E8E0` | [camera/camera_zones.c](../../../src/game/camera/camera_zones.c) | 2 | `camera_update` calls `camera_apply_zone` at `0x15122EE0`. |
| `game_15D6E0` | `0x130230` | [camera/level_camera_updates.c](../../../src/game/camera/level_camera_updates.c) | 1 | `camera_run_level_update` dispatches through `gLevelCameraUpdateCallbacks` at `0x80089670` using the scene header. |

## Effect dispatch and animation

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_15D730` | `0x130280` | [effects/sprite_effects.c](../../../src/game/effects/sprite_effects.c) | 31 | Sprite creation, draw, lighting colors and lifetime management share this file with vector damping, landing tests and cutscene flashes. |
| `game_15F680` | `0x1321D0` | [effects/model_effects.c](../../../src/game/effects/model_effects.c) | 31 | Model effects track resources, matrices, ground hits and bounce sounds. The file also binds textures and dispatches events. |
| `game_168A90` | `0x13B5E0` | [effects/mesh_effects.c](../../../src/game/effects/mesh_effects.c) | 13 | The mesh effect implements draw, event and release callbacks. Patch meshes project textures here. |
| `game_169510` | `0x13C060` | [effects/quad_and_beam_effects.c](../../../src/game/effects/quad_and_beam_effects.c) | 59 | The unit draws, animates and frees both quads and beams. Helpers build ribbons and billboards, assign vertex data and sort effects by texture. |
| `game_16DC80` | `0x1407D0` | [effects/beams/flare_beams.c](../../../src/game/effects/beams/flare_beams.c) | 16 | The Throne Room initializer creates flare beams. Position, depth, view visibility, size cycling and event dispatch share the file. |
| `game_173D40` | `0x146890` | [effects/ground/conker_ground_effects.c](../../../src/game/effects/ground/conker_ground_effects.c) | 13 | The selector at `0x8008A084` chooses ground effects. The callbacks create decals, particle bursts, liquid splashes and dust rings. |
| `game_174BF0` | `0x147740` | [effects/trails/trail_effects.c](../../../src/game/effects/trails/trail_effects.c) | 11 | `flame_jet_free_later` calls `trail_effect_free_later` at `0x1519639C`. |
| `game_175250` | `0x147DA0` | [effects/trails/trail_motion.c](../../../src/game/effects/trails/trail_motion.c) | 11 | `pipe_trail_hit_ground` calls `trail_effect_create_with_motion` at `0x150B3A88`. |
| `game_1765E0` | `0x149130` | [effects/timed_effects.c](../../../src/game/effects/timed_effects.c) | 12 | The timer callback object has creation and update entries. Timed effects manage slots, draw, event and release callbacks. |
| `game_176A00` | `0x149550` | [effects/fire/flame_effects.c](../../../src/game/effects/fire/flame_effects.c) | 7 | `zone_create_flame` calls `flame_create` at `0x15013F80`. |
| `game_177480` | `0x149FD0` | [effects/beams/upright_beam_motion.c](../../../src/game/effects/beams/upright_beam_motion.c) | 6 | The word at `0x80089E24` points to `beam_build_upright_quad`. |
| `game_177B50` | `0x14A6A0` | [effects/fire/flame_lava_and_rising_beams.c](../../../src/game/effects/fire/flame_lava_and_rising_beams.c) | 11 | Flames form circles and shrink. The lava impact creates trails and ground beams, and rising beams vary in size and speed. |
| `game_1792B0` | `0x14BE00` | [effects/beams/rising_beam_initial_size.c](../../../src/game/effects/beams/rising_beam_initial_size.c) | 1 | The word at `0x80089DEC` points to `rising_beam_update_initial_size`. |
| `game_1792D0` | `0x14BE20` | [effects/beams/rising_beam_tip.c](../../../src/game/effects/beams/rising_beam_tip.c) | 1 | `rising_beam_update_motion` calls `rising_beam_blend_tip` at `0x1514C26C`. |
| `game_179400` | `0x14BF50` | [effects/beams/rising_beam_motion.c](../../../src/game/effects/beams/rising_beam_motion.c) | 6 | `character_fire_follow_joint_upright` calls `rising_beam_set_upright_tip` at `0x1518FC68`. |
| `game_1797A0` | `0x14C2F0` | [effects/beams/arc_point_callbacks.c](../../../src/game/effects/beams/arc_point_callbacks.c) | 4 | `rock_ground_effect` calls `arc_run_stepped_callback` at `0x150C1B30`. |
| `game_179F30` | `0x14CA80` | [effects/actor_start_effects.c](../../../src/game/effects/actor_start_effects.c) | 78 | `actor_spawn` starts effects. The file selects creation callbacks by kind and tracks, controls and removes attached effects. |
| `game_17CAF0` | `0x14F640` | [effects/particle_spread_and_emission.c](../../../src/game/effects/particle_spread_and_emission.c) | 35 | Cone and triangle sampling feed particle streams. Other emitters place drops, beams, trails, models, sprites and debris. |
| `game_182C30` | `0x155780` | [ui/action_markers.c](../../../src/game/ui/action_markers.c) | 9 | `actor_create_start_effects` calls `action_marker_create` at `0x1514D1F0`. |
| `game_183640` | `0x156190` | [effects/beams/line_effects_and_sparking_walls.c](../../../src/game/effects/beams/line_effects_and_sparking_walls.c) | 10 | `line_effect_emit` calls `line_effect_create` at `0x15153C38`. |
| `game_1844C0` | `0x157010` | [effects/model_animation_effects.c](../../../src/game/effects/model_animation_effects.c) | 16 | `cutscene_create_million_display` creates an animated model effect. Matrix building, motion, orthographic loading and view restoration support its draw. |
| `game_185560` | `0x1580B0` | [effects/display_list_effects.c](../../../src/game/effects/display_list_effects.c) | 12 | `display_list_debris_create` uses the lit constructor. Display list effects move, draw, fade and release their lights here. |
| `game_186080` | `0x158BD0` | [effects/actor_state_effect_create.c](../../../src/game/effects/actor_state_effect_create.c) | 2 | `thrown_object_create` calls `actor_state_effect_create` at `0x1506CDB8`. |
| `game_1861B0` | `0x158D00` | [effects/actor_state_effect_update.c](../../../src/game/effects/actor_state_effect_update.c) | 4 | The word at `0x8008BE2C` points to `actor_state_effect_free`. |
| `game_1865D0` | `0x159120` | [effects/liquids/actor_water_state_and_bubbles.c](../../../src/game/effects/liquids/actor_water_state_and_bubbles.c) | 19 | `actor_state_effect_update` uses water, motion and contact tests. Bubble, column and zone emitters follow. |
| `game_188440` | `0x15AF90` | [camera/camera_water_effects.c](../../../src/game/camera/camera_water_effects.c) | 12 | Camera water transitions accompany an underwater bubble emitter and screen splat callbacks. |
| `game_188F90` | `0x15BAE0` | [effects/flat_quad_update.c](../../../src/game/effects/flat_quad_update.c) | 1 | The word at `0x8008C85C` points to `flat_quad_effect_update`. |
| `game_1890A0` | `0x15BBF0` | [effects/flat_quad_and_actor_velocity.c](../../../src/game/effects/flat_quad_and_actor_velocity.c) | 11 | The flat quad draw entries precede the actor velocity effect, reverse velocity query and hit and collision cylinder helpers. |
| `game_1897A0` | `0x15C2F0` | [effects/trails/colored_trails.c](../../../src/game/effects/trails/colored_trails.c) | 8 | `electric_danger_emit_burst` calls `colored_trail_create` at `0x15105B64`. |
| `game_191C30` | `0x164780` | [camera/camera_shake_effect.c](../../../src/game/camera/camera_shake_effect.c) | 9 | `actor_gunfire_create` calls `camera_shake_effect_allocate` at `0x150FC5F0`. |

## Scenery, weather and drawing

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_193130` | `0x165C80` | [effects/scenery/creature_flock_vertex_flap.c](../../../src/game/effects/scenery/creature_flock_vertex_flap.c) | 1 | `creature_flock_update_models` calls `creature_flock_flap_vertices` at `0x15183E80`. |
| `game_193420` | `0x165F70` | [effects/scenery/scenery_texture_scroll_hook.c](../../../src/game/effects/scenery/scenery_texture_scroll_hook.c) | 1 | `level_update_scenery` calls `scenery_before_texture_scroll_noop` at `0x15174A08`. |
| `game_193430` | `0x165F80` | [effects/expanding_quads.c](../../../src/game/effects/expanding_quads.c) | 5 | `cutscene_handle_playback_event` calls `expanding_quad_create` at `0x15027340`. |
| `game_193E50` | `0x1669A0` | [effects/triple_strips.c](../../../src/game/effects/triple_strips.c) | 5 | `actor_script_create_triple_strip` calls `triple_strip_create` at `0x15076328`. |
| `game_196DB0` | `0x169900` | [effects/screen/tiled_image_effect.c](../../../src/game/effects/screen/tiled_image_effect.c) | 4 | `cutscene_create_sliding_markers` calls `tiled_image_effect_create` at `0x150B7324`. |
| `game_197120` | `0x169C70` | [effects/particles/fragment_splash_and_bounce.c](../../../src/game/effects/particles/fragment_splash_and_bounce.c) | 4 | The fragment update, ground splash test and decal emission share the unit with a sprite bounce callback. |
| `game_197C20` | `0x16A770` | [ui/text_box_creation.c](../../../src/game/ui/text_box_creation.c) | 2 | `cutscene_handle_control_event` calls `text_box_create` at `0x150248D4`. |
| `game_19E040` | `0x170B90` | [placed_objects/placed_object_breakup.c](../../../src/game/placed_objects/placed_object_breakup.c) | 5 | The cutscene playback handler breaks placed objects and children into fragments. The same file removes a track actor. |
| `game_19EAB0` | `0x171600` | [placed_objects/placed_object_edge_particles.c](../../../src/game/placed_objects/placed_object_edge_particles.c) | 2 | `cutscene_handle_playback_event` calls `placed_object_emit_edge_particles` at `0x1502992C`. |
| `game_19EDA0` | `0x1718F0` | [effects/particles/particle_rings_and_actor_bursts.c](../../../src/game/effects/particles/particle_rings_and_actor_bursts.c) | 2 | `model_fragment_update` calls `particle_sprite_emit_horizontal_ring` at `0x15169F40`. |
| `game_19F150` | `0x171CA0` | [effects/ground/ground_decals.c](../../../src/game/effects/ground/ground_decals.c) | 7 | `shot_impact_create` calls `decal_create` at `0x150E4690`. |
| `game_1A0100` | `0x172C50` | [players/player_warps.c](../../../src/game/players/player_warps.c) | 5 | `game_start_at_level` calls `level_reset_entrances` at `0x15007AB0`. |
| `game_1A0420` | `0x172F70` | [effects/screen/white_overlay.c](../../../src/game/effects/screen/white_overlay.c) | 1 | `screen_draw_overlays` calls `white_overlay_draw` at `0x15019B28`. |
| `game_1A0E60` | `0x1739B0` | [rendering/level_vertex_color_blend.c](../../../src/game/rendering/level_vertex_color_blend.c) | 3 | `placed_object_update_y_door` calls `level_colors_blend` at `0x15118EDC`. |
| `game_1A11B0` | `0x173D00` | [rendering/depth_samples.c](../../../src/game/rendering/depth_samples.c) | 3 | `level_draw` calls `depth_samples_process` at `0x1510BF34`. |
| `game_1A1B40` | `0x174690` | [effects/ground/actor_ground_puff.c](../../../src/game/effects/ground/actor_ground_puff.c) | 2 | `player_update_landing` calls `actor_create_ground_puff` at `0x1505AFAC`. |
| `game_1A1E50` | `0x1749A0` | [levels/level_scenery_callbacks.c](../../../src/game/levels/level_scenery_callbacks.c) | 4 | The scenery update and draw callbacks share the file with texture frame advance and the `gLevelUpdateCallbacks` table at `0x8008CD04`. |
| `game_1A20A0` | `0x174BF0` | [effects/scenery/creature_flock_members.c](../../../src/game/effects/scenery/creature_flock_members.c) | 9 | Surface and slam spawns lead to member and takeoff updates and draws. Vertex flapping and fade also live here. |
| `game_1A48C0` | `0x177410` | [effects/scenery/vertex_effects.c](../../../src/game/effects/scenery/vertex_effects.c) | 2 | `level_w1_barn_arena_init` calls `vertex_effect_create` at `0x1500EDF8`. |
| `game_1A5440` | `0x177F90` | [effects/scenery/swarm_members.c](../../../src/game/effects/scenery/swarm_members.c) | 2 | `event_create_swarm` calls `swarm_create` at `0x1509DDA4`. |
| `game_1A5C00` | `0x178750` | [effects/scenery/swarm_control.c](../../../src/game/effects/scenery/swarm_control.c) | 9 | `event_command_swarm` calls `swarm_follow_target` at `0x1509DE78`. |
| `game_1A6300` | `0x178E50` | [camera/scene_camera_threshold.c](../../../src/game/camera/scene_camera_threshold.c) | 1 | `actor_event_emit_above_threshold` calls `scene_camera_above_threshold` at `0x1506DDCC`. |
| `game_1A6360` | `0x178EB0` | [effects/scenery/rain.c](../../../src/game/effects/scenery/rain.c) | 9 | `effects_init_level` calls `rain_reset` at `0x1500E584`. |
| `game_1A7260` | `0x179DB0` | [effects/scenery/creature_flock_sway.c](../../../src/game/effects/scenery/creature_flock_sway.c) | 1 | `creature_flock_update_models` calls `creature_flock_sway_vertices` at `0x15183F60`. |
| `game_1A7490` | `0x179FE0` | [effects/scenery/tumbling_strips.c](../../../src/game/effects/scenery/tumbling_strips.c) | 10 | `level_w1_cog_land_update` calls `tumbling_strip_create` at `0x150C7C74`. |
| `game_1A8060` | `0x17ABB0` | [models/model_morph_vertices.c](../../../src/game/models/model_morph_vertices.c) | 2 | `game_update_overlays` calls `model_tick_morph_cache` at `0x15019434`. |
| `game_1AB530` | `0x17E080` | [effects/lighting/flare_sprites.c](../../../src/game/effects/lighting/flare_sprites.c) | 8 | `flares_init` calls `flare_create` at `0x150091A8`. |
| `game_1AC2F0` | `0x17EE40` | [effects/screen/fades_flashes_and_wipes.c](../../../src/game/effects/screen/fades_flashes_and_wipes.c) | 28 | The death sequence uses the fade. Other routines control view and screen flashes, wipe geometry, reticles and cutscene bands. |
| `game_1AFC80` | `0x1827D0` | [effects/scenery/wave_surface_motion.c](../../../src/game/effects/scenery/wave_surface_motion.c) | 4 | `level_w5_bank_entrance_update` calls `wave_surface_update` at `0x150F531C`. |
| `game_1B0740` | `0x183290` | [effects/scenery/creature_flock_models.c](../../../src/game/effects/scenery/creature_flock_models.c) | 9 | `zone_spawn_creatures` spawns the flock. Its shared, paired and resting model loaders sit with the draw setup, release and slam landing logic. |
| `game_1B1600` | `0x184150` | [rendering/projected_shadows.c](../../../src/game/rendering/projected_shadows.c) | 28 | The scene draw measures shadow casters and projects them to textures. This file clips polygons and collects receivers before drawing. |
| `game_1B4A90` | `0x1875E0` | [effects/particles/radial_spikes.c](../../../src/game/effects/particles/radial_spikes.c) | 4 | `actor_event_ground_effect` calls `radial_spikes_create` at `0x1506DEFC`. |
| `game_1B5370` | `0x187EC0` | [effects/lighting/light_pulse_tracks.c](../../../src/game/effects/lighting/light_pulse_tracks.c) | 6 | `zone_light_start_pulse_track_90` calls `pulse_track_add` at `0x15009C1C`. |
| `game_1B5CC0` | `0x188810` | [effects/trails/motion_trails.c](../../../src/game/effects/trails/motion_trails.c) | 15 | The actor event starts a trail. The update and draw routines handle actor and placed object samples in separate buffers. |
| `game_1B6DB0` | `0x189900` | [effects/liquids/spray_emitter.c](../../../src/game/effects/liquids/spray_emitter.c) | 3 | `spray_emitter_create_across_diameter` calls `spray_emitter_create` at `0x15008DA4`. |
| `game_1B7480` | `0x189FD0` | [effects/trails/trail_water_hit_hook.c](../../../src/game/effects/trails/trail_water_hit_hook.c) | 1 | The word at `0x8008A45C` points to `trail_motion_water_hit_noop`. |
| `game_1B74A0` | `0x189FF0` | [effects/beams/flare_beam_joint_attachment.c](../../../src/game/effects/beams/flare_beam_joint_attachment.c) | 6 | `actor_start_effect_red_flare_beams` calls `flare_beam_create_on_joint` at `0x1514D794`. |
| `game_1B7870` | `0x18A3C0` | [effects/particles/display_list_debris.c](../../../src/game/effects/particles/display_list_debris.c) | 3 | `display_list_debris_emit` calls `display_list_debris_create` at `0x151511A8`. |
| `game_1B7EC0` | `0x18AA10` | [effects/effect_queue.c](../../../src/game/effects/effect_queue.c) | 4 | `buga_ground_mark_queue_init` calls `effect_queue_create` at `0x15008BC0`. |
| `game_1B81D0` | `0x18AD20` | [effects/particles/falling_fragments.c](../../../src/game/effects/particles/falling_fragments.c) | 5 | `cutscene_handle_playback_event` calls `falling_fragments_create_model_4` at `0x15029870`. |
| `game_1B8B60` | `0x18B6B0` | [effects/particles/fragment_burst.c](../../../src/game/effects/particles/fragment_burst.c) | 1 | `cutscene_handle_playback_event` calls `fragment_burst_create` at `0x150299B8`. |
| `game_1B8F40` | `0x18BA90` | [effects/trails/actor_trail_emitters.c](../../../src/game/effects/trails/actor_trail_emitters.c) | 3 | `event_command_actor` calls `actor_trail_find_or_create` at `0x1509855C`. |
| `game_1B9DB0` | `0x18C900` | [models/shared_models.c](../../../src/game/models/shared_models.c) | 2 | `hud_draw_health` calls `shared_model_load` at `0x1509013C`. |
| `game_1B9F30` | `0x18CA80` | [effects/particles/moving_puff.c](../../../src/game/effects/particles/moving_puff.c) | 2 | `arc_point_rock_dust` calls `moving_effect_create_puff` at `0x150C1F38`. |
| `game_1BA1D0` | `0x18CD20` | [effects/particles/lift_sprite_semicircle.c](../../../src/game/effects/particles/lift_sprite_semicircle.c) | 1 | `placed_object_update_lift` calls `lift_emit_semicircle_sprites` at `0x150BFE34`. |

## Character effects and trails

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_1BA670` | `0x18D1C0` | [effects/actors/joint_emitter_presets.c](../../../src/game/effects/actors/joint_emitter_presets.c) | 6 | Emitters use presets and table settings. The fire sound update sits with creation, clear and update functions. |
| `game_1BB950` | `0x18E4A0` | [effects/actors/joint_emitter_release_and_smoke.c](../../../src/game/effects/actors/joint_emitter_release_and_smoke.c) | 8 | Release callbacks, flame and smoke particle setup, body and tail transitions and swinging vertex construction share the file. |
| `game_1BBFC0` | `0x18EB10` | [effects/actors/joint_particle_segments.c](../../../src/game/effects/actors/joint_particle_segments.c) | 5 | The word at `0x80089E34` points to `joint_particle_build_segment_vertices`. |
| `game_1BC650` | `0x18F1A0` | [effects/fire/character_fire.c](../../../src/game/effects/fire/character_fire.c) | 16 | The cutscene handler starts character fire. Joint emitter events, fire bursts, attachment, beam release, variants and lighting share this unit. |
| `game_1BD880` | `0x1903D0` | [effects/lighting/actor_light_flicker.c](../../../src/game/effects/lighting/actor_light_flicker.c) | 1 | The word at `0x8008B138` points to `light_effect_flicker_on_actor`. |
| `game_1BD8B0` | `0x190400` | [effects/fire/character_fire_light_unlink.c](../../../src/game/effects/fire/character_fire_light_unlink.c) | 3 | `character_fire_light_free` calls `character_fire_unlink_light` at `0x1519049C`. |
| `game_1BD940` | `0x190490` | [effects/fire/character_fire_release.c](../../../src/game/effects/fire/character_fire_release.c) | 3 | `cutscene_handle_control_event` calls `actor_stop_particle_lists` at `0x15025468`. |
| `game_1BDA00` | `0x190550` | [effects/fire/character_fire_damage.c](../../../src/game/effects/fire/character_fire_damage.c) | 3 | The word at `0x8008FC68` points to `character_fire_event`. |
| `game_1BDB90` | `0x1906E0` | [effects/fire/fire_source_and_emitter_stop.c](../../../src/game/effects/fire/fire_source_and_emitter_stop.c) | 2 | Changing the fire damage source and stopping the actor emitters are the two entries here. |
| `game_1BDC20` | `0x190770` | [effects/liquids/body_drips.c](../../../src/game/effects/liquids/body_drips.c) | 13 | `actor_start_effect_body_drip` creates the effect. It switches between attached and falling updates and handles restart, fade and release. |
| `game_1BF090` | `0x191BE0` | [effects/liquids/actor_liquid_stream.c](../../../src/game/effects/liquids/actor_liquid_stream.c) | 8 | `actor_callback_liquid_stream_50` calls `actor_start_liquid_stream` at `0x1506F078`. |
| `game_1BFC70` | `0x1927C0` | [effects/particles/puff_restart.c](../../../src/game/effects/particles/puff_restart.c) | 1 | The word at `0x8008D5D4` points to `puff_restart_half_step`. |
| `game_1BFCB0` | `0x192800` | [effects/ground/actor_surface_effect.c](../../../src/game/effects/ground/actor_surface_effect.c) | 2 | `actor_event_start_surface_effect` calls `actor_start_surface_effect` at `0x15071E08`. |
| `game_1BFDD0` | `0x192920` | [effects/ground/actor_feet_and_side_dust.c](../../../src/game/effects/ground/actor_feet_and_side_dust.c) | 3 | `cutscene_handle_playback_event` calls `actor_side_dust_create` at `0x15027E60`. |
| `game_1C02A0` | `0x192DF0` | [effects/ground/actor_dust_events.c](../../../src/game/effects/ground/actor_dust_events.c) | 3 | The word at `0x8008A548` points to `actor_side_dust_update`. |
| `game_1C0840` | `0x193390` | [effects/liquids/drip_sprites.c](../../../src/game/effects/liquids/drip_sprites.c) | 2 | The word at `0x8008A4C4` points to `drip_emitter_expire`. |
| `game_1C0B10` | `0x193660` | [effects/actors/joint_pieces_and_blood_spray.c](../../../src/game/effects/actors/joint_pieces_and_blood_spray.c) | 4 | `actor_callback_joint_10_pieces` calls `actor_create_joint_10_pieces` at `0x150700FC`. |
| `game_1C1150` | `0x193CA0` | [effects/actors/actor_impact_effects.c](../../../src/game/effects/actors/actor_impact_effects.c) | 29 | Actor impact handlers implement wound sprays, fire, fragment bursts, splitting, explosions and rumble. |
| `game_1CA420` | `0x19CF70` | [effects/trails/joint_trails.c](../../../src/game/effects/trails/joint_trails.c) | 23 | Cutscene control creates a joint trail. Paired trails watch animation, update particles, draw, restart and stop. |
| `game_1CBE20` | `0x19E970` | [cutscenes/cutscene_track_effects.c](../../../src/game/cutscenes/cutscene_track_effects.c) | 7 | Cutscene playback sets attachment timers and creates bursts, track models and beams. |
| `game_1CC420` | `0x19EF70` | [actors/actor_callback_11_hook.c](../../../src/game/actors/actor_callback_11_hook.c) | 1 | `actor_callback_11_pass_zeros` calls `actor_callback_11_noop` at `0x1506F8D8`. |
| `game_1CDEC0` | `0x1A0A10` | [effects/ground/ground_bits_ring.c](../../../src/game/effects/ground/ground_bits_ring.c) | 3 | `actor_callback_ground_bits_ring_70` calls `ground_bits_ring_create` at `0x1506FC04`. |
| `game_1D0600` | `0x1A3150` | [effects/particles/particle_stream_burst.c](../../../src/game/effects/particles/particle_stream_burst.c) | 1 | The word at `0x8008F8E4` points to `particle_stream_burst_10_to_25`. |
| `game_1D0840` | `0x1A3390` | [weapons/missile_smoke_and_exhaust.c](../../../src/game/weapons/missile_smoke_and_exhaust.c) | 17 | The launch event creates smoke trails and exhaust. Drop, spark fade, detach and restart helpers share the file. |
| `game_1D2480` | `0x1A4FD0` | [effects/screen/framebuffer_pulse.c](../../../src/game/effects/screen/framebuffer_pulse.c) | 6 | `sight_create_framebuffer_effect` calls `framebuffer_pulse_create` at `0x151CCEDC`. |
| `game_1D2B10` | `0x1A5660` | [effects/fire/flame_emitter_and_column.c](../../../src/game/effects/fire/flame_emitter_and_column.c) | 8 | The emitter update, sound stop and release are followed by a ground glow and column creation and vertex setup. |
| `game_1D3AB0` | `0x1A6600` | [effects/fire/flame_column_update.c](../../../src/game/effects/fire/flame_column_update.c) | 2 | `flame_column_free_later` calls `flame_column_cleanup` at `0x151A6B1C`. |
| `game_1D3FC0` | `0x1A6B10` | [effects/fire/flame_column_release_and_trigger.c](../../../src/game/effects/fire/flame_column_release_and_trigger.c) | 4 | The word at `0x80089F20` points to `flame_column_free_later`. |
| `game_1D4140` | `0x1A6C90` | [effects/actors/actor_debris_explosion.c](../../../src/game/effects/actors/actor_debris_explosion.c) | 1 | `actor_create_death_effect` calls `actor_create_debris_explosion` at `0x1507DAE4`. |
| `game_1D43B0` | `0x1A6F00` | [effects/particles/explosion_debris.c](../../../src/game/effects/particles/explosion_debris.c) | 3 | `pipe_explosion_create` calls `explosion_emit_debris` at `0x150B28DC`. |
| `game_1D4AC0` | `0x1A7610` | [effects/trails/trail_sparks_and_debris_expiry.c](../../../src/game/effects/trails/trail_sparks_and_debris_expiry.c) | 4 | The callbacks emit a blood trail sprite, fade a moving spark and expire explosion debris. |
| `game_1D4E00` | `0x1A7950` | [effects/beams/lightning_bolts.c](../../../src/game/effects/beams/lightning_bolts.c) | 11 | `lightning_beam_create` calls `lightning_bolt_create` at `0x150EF26C`. |
| `game_1D5FD0` | `0x1A8B20` | [effects/particles/scatter_effect.c](../../../src/game/effects/particles/scatter_effect.c) | 5 | `zone_create_smoke_vent_scatter` calls `scatter_effect_create` at `0x15012094`. |
| `game_1D6510` | `0x1A9060` | [effects/particles/zone_scatter_dispatch.c](../../../src/game/effects/particles/zone_scatter_dispatch.c) | 1 | The word at `0x80082EDC` points to `zone_dispatch_scatter`. |
| `game_1D6570` | `0x1A90C0` | [effects/particles/scatter_quads_and_beams.c](../../../src/game/effects/particles/scatter_quads_and_beams.c) | 6 | `scatter_effect_event` calls `scatter_set_enabled_by_key` at `0x151A9048`. |
| `game_1D6E80` | `0x1A99D0` | [effects/liquids/actor_splashes_and_wakes.c](../../../src/game/effects/liquids/actor_splashes_and_wakes.c) | 37 | State transitions dispatch water entry, exit, wake and ripple effects. Submerged bubbles, drips, blood spray and marks use the same file. |
| `game_1D8DE0` | `0x1AB930` | [effects/liquids/actor_liquid_spray.c](../../../src/game/effects/liquids/actor_liquid_spray.c) | 3 | `actor_callback_liquid_spray` calls `actor_liquid_spray_create` at `0x1506FF60`. |
| `game_1D92B0` | `0x1ABE00` | [effects/liquids/body_drip_stop.c](../../../src/game/effects/liquids/body_drip_stop.c) | 1 | `actor_state_splash_ground_to_deep` calls `body_drip_stop_for_actor` at `0x151A9B84`. |
| `game_1D92F0` | `0x1ABE40` | [effects/liquids/surface_splash_trails.c](../../../src/game/effects/liquids/surface_splash_trails.c) | 4 | `actor_create_water_splash` calls `surface_splash_create` at `0x151C9B18`. |
| `game_1D9A00` | `0x1AC550` | [effects/liquids/splash_drops_and_beam_scale.c](../../../src/game/effects/liquids/splash_drops_and_beam_scale.c) | 5 | The splash trail hits water and emits a drop. Other callbacks build a scaled billboard, expand it and limit alpha. |
| `game_1D9F10` | `0x1ACA60` | [effects/actors/climb_rope_and_rider.c](../../../src/game/effects/actors/climb_rope_and_rider.c) | 14 | The rope rider tests eligibility, grabs, releases and positions the rider. The companion climb rope routines create, draw and find the rope. |
| `game_1DBB60` | `0x1AE6B0` | [effects/liquids/actor_splash_profile_1.c](../../../src/game/effects/liquids/actor_splash_profile_1.c) | 1 | The word at `0x8008B028` points to `actor_state_splash_profile_1`. |
| `game_1DBC60` | `0x1AE7B0` | [effects/liquids/actor_impact_drip.c](../../../src/game/effects/liquids/actor_impact_drip.c) | 1 | `actor_impact_create_drip_and_trails` calls `actor_create_impact_drip` at `0x15194458`. |
| `game_1DBD40` | `0x1AE890` | [effects/liquids/impact_drip_trail.c](../../../src/game/effects/liquids/impact_drip_trail.c) | 3 | The word at `0x80089A88` points to `blood_drip_emit_impact_liquid`. |
| `game_1DC720` | `0x1AF270` | [effects/liquids/bite_drips.c](../../../src/game/effects/liquids/bite_drips.c) | 3 | `actor_impact_start_bite_blood` calls `actor_create_bite_drip` at `0x151947F8`. |
| `game_1DC980` | `0x1AF4D0` | [effects/actors/actor_blood_row.c](../../../src/game/effects/actors/actor_blood_row.c) | 1 | `cutscene_handle_playback_event` calls `actor_create_blood_from_row` at `0x15029598`. |
| `game_1DCA70` | `0x1AF5C0` | [effects/ground/dinosaur_ground_effects.c](../../../src/game/effects/ground/dinosaur_ground_effects.c) | 7 | The word at `0x8008A09C` points to `dinosaur_select_ground_effect`. |
| `game_1DD500` | `0x1B0050` | [effects/actors/bite_blood_and_splatter.c](../../../src/game/effects/actors/bite_blood_and_splatter.c) | 13 | The bite callback creates and updates blood geometry, with separate attached and falling states. Wide splatter and a liquid trail point share this file. |
| `game_1DEF60` | `0x1B1AB0` | [effects/ground/joint_dust_pair.c](../../../src/game/effects/ground/joint_dust_pair.c) | 3 | The word at `0x8008F858` points to `actor_joint_dust_pair_create`. |
| `game_1DF510` | `0x1B2060` | [effects/actors/reins.c](../../../src/game/effects/actors/reins.c) | 9 | `actor_start_effect_reins` calls `reins_create`. The controller switches between the held and loose rope sets using the offsets at `0x800AA320`. |
| `game_1DFE00` | `0x1B2950` | [effects/actors/rein_line_draw_and_events.c](../../../src/game/effects/actors/rein_line_draw_and_events.c) | 5 | The rein line draws and handles events. The reins controller resolves the rope end and clears a slot here. |
| `game_1E0480` | `0x1B2FD0` | [effects/actors/rein_line_release.c](../../../src/game/effects/actors/rein_line_release.c) | 3 | The word at `0x8008A6D4` points to `rein_line_free_later`. |
| `game_1E04F0` | `0x1B3040` | [effects/effect_follow_two_owners.c](../../../src/game/effects/effect_follow_two_owners.c) | 1 | `effect_follow_two_owners` calls `effect_follow_owner_event` twice with separate owner fields. |
| `game_1E2180` | `0x1B4CD0` | [effects/liquids/profile_drips.c](../../../src/game/effects/liquids/profile_drips.c) | 3 | `actor_impact_blood_ahead` calls `actor_create_profile_drip` at `0x15194778`. |
| `game_1E2490` | `0x1B4FE0` | [effects/liquids/grab_drips.c](../../../src/game/effects/liquids/grab_drips.c) | 3 | `actor_maybe_create_grab_drip` calls `actor_create_grab_drip` at `0x151B5BD0`. |
| `game_1E26F0` | `0x1B5240` | [effects/actors/actor_pair_strand.c](../../../src/game/effects/actors/actor_pair_strand.c) | 3 | `cutscene_handle_playback_event` calls `actor_pair_strand_create` at `0x15027DEC`. |

## Projectiles, pickups and particles

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_1E3050` | `0x1B5BA0` | [effects/liquids/grab_drip_request.c](../../../src/game/effects/liquids/grab_drip_request.c) | 1 | `actor_event_grab_target` calls `actor_maybe_create_grab_drip` at `0x15072728`. |
| `game_1E30A0` | `0x1B5BF0` | [effects/pulsing_model_2.c](../../../src/game/effects/pulsing_model_2.c) | 4 | The word at `0x800898C4` points to `pulsing_model_2_update`. |
| `game_1E34C0` | `0x1B6010` | [effects/pulsing_model_3.c](../../../src/game/effects/pulsing_model_3.c) | 2 | The word at `0x800898C8` points to `pulsing_model_3_update`. |
| `game_1E5820` | `0x1B8370` | [effects/trails/linked_trail_release.c](../../../src/game/effects/trails/linked_trail_release.c) | 3 | The word at `0x8008A330` points to `linked_trail_free_later`. |
| `game_1E58B0` | `0x1B8400` | [weapons/rocket_ribbon_and_smoke.c](../../../src/game/weapons/rocket_ribbon_and_smoke.c) | 6 | `rocket_create` calls `rocket_create_ribbon` at `0x151C0E10`. |
| `game_1E5FF0` | `0x1B8B40` | [effects/effect_bob_and_spin.c](../../../src/game/effects/effect_bob_and_spin.c) | 4 | Model, sprite, animated model and beam callbacks bob their objects and add spin or wobble. |
| `game_1E6260` | `0x1B8DB0` | [effects/scenery/swinging_beam_lamp.c](../../../src/game/effects/scenery/swinging_beam_lamp.c) | 2 | `zone_light_start_swinging_beam_lamp_0` calls `swinging_beam_lamp_create` at `0x1500982C`. |
| `game_1E67C0` | `0x1B9310` | [effects/scenery/swinging_beam_lamp_matrix.c](../../../src/game/effects/scenery/swinging_beam_lamp_matrix.c) | 2 | The word at `0x8008999C` points to `swinging_beam_lamp_build_matrix`. |
| `game_1E6B10` | `0x1B9660` | [effects/scenery/swinging_beam_lamp_ramp.c](../../../src/game/effects/scenery/swinging_beam_lamp_ramp.c) | 1 | `model_effect_call_event` calls `swinging_beam_lamp_start_ramp` at `0x151335C4`. |
| `game_1E6B40` | `0x1B9690` | [effects/radial_sprites.c](../../../src/game/effects/radial_sprites.c) | 4 | `actor_update_spinning_projectile` calls `radial_sprite_emitter_create` at `0x150C3A5C`. |
| `game_1E73B0` | `0x1B9F00` | [weapons/vehicle_and_projectile_effects.c](../../../src/game/weapons/vehicle_and_projectile_effects.c) | 12 | Vehicle effects create a mesh, engine sound and light ray. The file also handles model fragments, segment explosions and lit projectiles. |
| `game_1E9820` | `0x1BC370` | [effects/trails/blood_trail_red_sprite.c](../../../src/game/effects/trails/blood_trail_red_sprite.c) | 1 | The word at `0x80089B0C` points to `blood_trail_emit_red_sprite`. |
| `game_1E9A30` | `0x1BC580` | [weapons/projectile_trails_and_twin_jets.c](../../../src/game/weapons/projectile_trails_and_twin_jets.c) | 19 | Blood and lit projectile trails check their owner. Smoke spray and the twin jet lifecycle follow in the same unit. |
| `game_1EB6C0` | `0x1BE210` | [weapons/twin_jet_sparks_and_glow.c](../../../src/game/weapons/twin_jet_sparks_and_glow.c) | 12 | The twin jet child callbacks update and free sparks and glows. The smoke spray event is also here. |
| `game_1EBD00` | `0x1BE850` | [players/life_pickup_create.c](../../../src/game/players/life_pickup_create.c) | 1 | `zone_create_life_pickup` calls `life_pickup_create` at `0x15013DC8`. |
| `game_1EBFD0` | `0x1BEB20` | [players/life_pickup_update.c](../../../src/game/players/life_pickup_update.c) | 4 | The word at `0x8008ADA8` points to `life_pickup_build_matrix`. |
| `game_1EC390` | `0x1BEEE0` | [players/life_pickup_and_lives_display.c](../../../src/game/players/life_pickup_and_lives_display.c) | 6 | The pickup model and burst share this file with lives display creation, update and part release. |
| `game_1ED080` | `0x1BFBD0` | [ui/lives_display_events.c](../../../src/game/ui/lives_display_events.c) | 2 | The word at `0x8008A8D4` points to `lives_display_free`. |
| `game_1ED0F0` | `0x1BFC40` | [weapons/rockets_and_explosions.c](../../../src/game/weapons/rockets_and_explosions.c) | 25 | Explosion creation on the ground, in the air or on an actor leads into scorch, light and feedback effects. Rocket creation, path tests and release follow. |
| `game_1EF500` | `0x1C2050` | [weapons/bullet_motion_and_hits.c](../../../src/game/weapons/bullet_motion_and_hits.c) | 16 | Bullets test actors and world impacts while advancing their range and drift. Surface effects, sparks and a sweep emitter share the unit. |
| `game_1F1CD0` | `0x1C4820` | [weapons/bullet_sweep.c](../../../src/game/weapons/bullet_sweep.c) | 1 | The word at `0x8008A594` points to `bullet_sweep_update`. |
| `game_1F1F60` | `0x1C4AB0` | [weapons/bullet_trace.c](../../../src/game/weapons/bullet_trace.c) | 2 | `bullet_create` calls `bullet_trace_path` at `0x151C24FC`. |
| `game_1F2730` | `0x1C5280` | [weapons/attached_gun_and_stuffing.c](../../../src/game/weapons/attached_gun_and_stuffing.c) | 7 | The attached gun creates a muzzle flash and light. Further entries emit drops, stuffing sprites and a burst. |
| `game_1F3740` | `0x1C6290` | [weapons/tediz_shot_filter.c](../../../src/game/weapons/tediz_shot_filter.c) | 1 | The word at `0x80086C98` points to `shot_filter_exclude_tediz_set`. |
| `game_1F3780` | `0x1C62D0` | [weapons/twin_gun.c](../../../src/game/weapons/twin_gun.c) | 6 | `actor_callback_fire_twin_gun` calls `twin_gun_fire` at `0x1506FBD0`. |
| `game_1F4350` | `0x1C6EA0` | [effects/actors/player_animation_e9_model.c](../../../src/game/effects/actors/player_animation_e9_model.c) | 2 | `player_choose_animation` calls `player_create_animation_e9_model` at `0x1506028C`. |
| `game_1FA770` | `0x1CD2C0` | [effects/liquids/liquid_column.c](../../../src/game/effects/liquids/liquid_column.c) | 14 | Zone initialization creates the column. Its routines update points, draw and fade, test actors and process start or stop events. |
| `game_1FBB80` | `0x1CE6D0` | [effects/beams/ground_beam_emitter.c](../../../src/game/effects/beams/ground_beam_emitter.c) | 1 | The word at `0x8008A56C` points to `ground_beam_emitter_update`. |
| `game_1FBED0` | `0x1CEA20` | [effects/beams/beam_height_and_trail_creation.c](../../../src/game/effects/beams/beam_height_and_trail_creation.c) | 2 | The beam callback integrates height and fades. The other entry starts a trail on an actor or sprite. |
| `game_1FC0C0` | `0x1CEC10` | [effects/trails/ribbon_trail_sample.c](../../../src/game/effects/trails/ribbon_trail_sample.c) | 2 | `trail_create_from_actor_or_sprite` calls `trail_get_actor_or_sprite_position` at `0x151CEB80`. |
| `game_1FC5D0` | `0x1CF120` | [effects/trails/ribbon_trail_wave.c](../../../src/game/effects/trails/ribbon_trail_wave.c) | 1 | The word at `0x8008A290` points to `ribbon_trail_trim_and_wave`. |
| `game_1FC830` | `0x1CF380` | [effects/ground/joint_strands_and_ground_tracks.c](../../../src/game/effects/ground/joint_strands_and_ground_tracks.c) | 25 | Ribbon drawing, ground vapor and a model `0x25` burst precede joint strands, joint spray and ground track strips. |
| `game_1FEA80` | `0x1D15D0` | [effects/ground/ground_track_strips.c](../../../src/game/effects/ground/ground_track_strips.c) | 6 | The word at `0x8008A280` points to `ground_track_sample`. |
| `game_1FF760` | `0x1D22B0` | [effects/actors/model_44_death_burst.c](../../../src/game/effects/actors/model_44_death_burst.c) | 1 | `actor_create_death_effect` calls `actor_death_model_44_burst` at `0x1507DB14`. |
| `game_1FFB70` | `0x1D26C0` | [effects/screen/scrolling_overlay.c](../../../src/game/effects/screen/scrolling_overlay.c) | 4 | `event_create_effect` calls `scrolling_overlay_create` at `0x1509D6F8`. |
| `game_1FFF60` | `0x1D2AB0` | [effects/particle_lists.c](../../../src/game/effects/particle_lists.c) | 19 | Point allocation and particle creation support list add, remove, update, event dispatch and destruction by owner. |
| `game_200930` | `0x1D3480` | [weapons/gunfire_and_explosion_effects.c](../../../src/game/weapons/gunfire_and_explosion_effects.c) | 28 | Gun helpers aim and apply hits, create smoke and casings and spend a round. Explosions add lights, shake and sparks. The last entries select a buffer and release slots. |

## Overlays, saves and menus

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_203340` | `0x1D5E90` | [effects/screen/framebuffer_motion_blur.c](../../../src/game/effects/screen/framebuffer_motion_blur.c) | 5 | The overlay draw uses the framebuffer copy and blur. Motion trail routines blend and draw the buffer. |
| `game_203E20` | `0x1D6970` | [players/sway_pickup_and_money_effects.c](../../../src/game/players/sway_pickup_and_money_effects.c) | 3 | Sway contact effects for Volcano Race, health pickup emission and the money display creator are the three entries. |
| `game_204310` | `0x1D6E60` | [ui/money_display.c](../../../src/game/ui/money_display.c) | 4 | The money transform and caption draw share the unit with a caption owner event and texture pair binding. |
| `game_204660` | `0x1D71B0` | [effects/trails/follow_trails.c](../../../src/game/effects/trails/follow_trails.c) | 23 | Attachment effects start and stop point trails. The file checks actor state, then samples, trims, draws and releases strips. |
| `game_205C90` | `0x1D87E0` | [system/rumble_effects.c](../../../src/game/system/rumble_effects.c) | 11 | `level_load` destroys active rumble effects. The callback at `0x8008FCC0` updates the effect from its position. |
| `game_2062D0` | `0x1D8E20` | [effects/liquids/liquid_effects.c](../../../src/game/effects/liquids/liquid_effects.c) | 62 | The liquid kind selects drop and splat textures and mist color. The file also creates splashes, trails, ripples, hit sprites and wound sprays. |
| `game_209B50` | `0x1DC6A0` | [effects/particles/smoke_vent_emitter.c](../../../src/game/effects/particles/smoke_vent_emitter.c) | 3 | `cutscene_handle_playback_event` calls `smoke_vent_create` at `0x15027254`. |
| `game_20A290` | `0x1DCDE0` | [effects/actors/actor_kind_35_burst.c](../../../src/game/effects/actors/actor_kind_35_burst.c) | 1 | `projectile_update_motion_and_hits` calls `actor_kind_35_model_burst` at `0x1505587C`. |
| `game_20A3A0` | `0x1DCEF0` | [system/eeprom_write_request.c](../../../src/game/system/eeprom_write_request.c) | 2 | `save_write_slot` calls `eeprom_write_start` at `0x15007040`. |
| `game_20A990` | `0x1DD4E0` | [system/eeprom_write_and_demo_input.c](../../../src/game/system/eeprom_write_and_demo_input.c) | 4 | `save_write_slot` reaches osEepromWrite. The pack and status entries keep their SDK names. `demo_read_input` shares this reviewed unit. |
| `game_20AE20` | `0x1DD970` | [ui/options_and_menu_dma.c](../../../src/game/ui/options_and_menu_dma.c) | 3 | The main loop reaches the option reset helpers. The menu DMA offset inversion follows them. |
| `game_20B050` | `0x1DDBA0` | [ui/quit_to_title.c](../../../src/game/ui/quit_to_title.c) | 1 | The quit routine requests a level change and resets player pads. |
| `game_215960` | `0x1E84B0` | [ui/menu_and_hud_draw.c](../../../src/game/ui/menu_and_hud_draw.c) | 27 | `game_update_message` calls `menu_draw`. Menu and HUD passes share the unit with tiled images, UI models, text entry, save slot drawing and cheat flag reset. |

## Shared systems and gameplay

| Former stem | US start | Current file | Members | Evidence |
| --- | --- | --- | ---: | --- |
| `game_305D0` | `0x003120` | [levels/level_model_and_collision.c](../../../src/game/levels/level_model_and_collision.c) | 9 | `level_load_model` relocates geometry and color groups. `collision_load_level` allocates the triangles and `collision_build_trees` organizes the collision data. |
| `game_33990` | `0x0064E0` | [system/save_slots_and_settings.c](../../../src/game/system/save_slots_and_settings.c) | 18 | `save_write_slot` and `save_erase_slot` handle save records. The request functions queue EEPROM operations for the slots, match settings and options. |
| `game_57FA0` | `0x02AAF0` | [system/asset_directory.c](../../../src/game/system/asset_directory.c) | 15 | `asset_read_directory_slice` reads entries relative to `gAssetDirectoryRomStart`. The path loaders follow those entries and unpack compressed data. |
| `game_64120` | `0x036C70` | [actors/actor_look_targets.c](../../../src/game/actors/actor_look_targets.c) | 19 | `actor_look_select_actor_target` picks a target. `actor_joint_look_at_target` turns a joint toward it, and the override path uses `gActorLookTarget`. |
| `game_6D800` | `0x040350` | [rendering/display_list_checker.c](../../../src/game/rendering/display_list_checker.c) | 65 | `display_list_check_commands` dispatches by command byte. Its handlers check addresses, track segment bases and record pending pipe synchronization. |
| `game_77BE0` | `0x04A730` | [actors/actor_and_player_updates.c](../../../src/game/actors/actor_and_player_updates.c) | 16 | `actors_update` and `actors_update_late` run the actor passes. The player routines handle swimming, timers, movement animation and saved button state. |
| `game_79F10` | `0x04CA60` | [players/player_movement_and_slopes.c](../../../src/game/players/player_movement_and_slopes.c) | 5 | `player_update` uses the controller and camera yaw. The slope routines compute tilt, choose a slide speed and apply the ground slope. |
| `game_83300` | `0x055E50` | [actors/actor_movement_combat_and_animation.c](../../../src/game/actors/actor_movement_combat_and_animation.c) | 89 | `actor_update_physics` and `actor_collide_with_actors` handle movement and contact. `actor_take_hit` resolves attacks. `actor_play_animation` selects the animation. |
| `game_A28B0` | `0x075400` | [actors/actor_script_commands.c](../../../src/game/actors/actor_script_commands.c) | 211 | `actor_script_run` and `actor_find_script_command` share the unit with the command handlers for movement, animation, branching and other actor actions. |
| `game_A9820` | `0x07C370` | [actors/actor_size.c](../../../src/game/actors/actor_size.c) | 2 | `players_update_size` and `actor_get_size` select body dimensions and apply them with `collision_set_box_size`. |
| `game_AB760` | `0x07E2B0` | [actors/actor_expressions.c](../../../src/game/actors/actor_expressions.c) | 15 | `actor_update_blink_timer` handles blinks. `actor_apply_current_expression` and the default expression routines select model parts and attachments. |
| `game_B3020` | `0x085B70` | [levels/path_node_search.c](../../../src/game/levels/path_node_search.c) | 6 | `path_nodes_load` reads the graph and `path_nodes_build_height_groups` builds height limits. The searches select a nearby node or follow links toward a target. |
| `game_BC510` | `0x08F060` | [ui/hud_gauges_timer_and_radar.c](../../../src/game/ui/hud_gauges_timer_and_radar.c) | 18 | `hud_draw_in_play` shares the unit with health pieces, air bubbles, the air gauge, the timer and `radar_draw`. |
| `game_C4DC0` | `0x097910` | [events/event_actor.c](../../../src/game/events/event_actor.c) | 4 | `event_spawn_actor` and `event_remove_actor` change the actor set. `event_command_actor` and `event_query_actor` handle script operations on those actors. |
| `game_CA630` | `0x09D180` | [events/event_effect.c](../../../src/game/events/event_effect.c) | 4 | `event_create_effect`, `event_command_effect` and `event_query_effect` operate on effects. `event_dispatch_effect_native_4` handles native operation 4. |
| `game_D5160` | `0x0A7CB0` | [math/matrix_scale.c](../../../src/game/math/matrix_scale.c) | 1 | `matrix_scale` writes a 4×4 diagonal matrix with the X, Y and Z scales and a final 1. |
| `game_11A680` | `0x0ED1D0` | [actors/tank_controls_and_immune_states.c](../../../src/game/actors/tank_controls_and_immune_states.c) | 8 | `tank_update` uses controller input, pitch correction and track scrolling. Two other updates grant immunity during aiming and scripted movement. |
| `game_139FC0` | `0x10CB10` | [system/flat_asset_cache_and_tint.c](../../../src/game/system/flat_asset_cache_and_tint.c) | 7 | `display_list_load_textures` looks up texture images. `flat_asset_load` fills the cache and `flat_asset_release_unused` scans it. The first two routines set view tint colors. |
| `game_13AAE0` | `0x10D630` | [system/texture_list_release.c](../../../src/game/system/texture_list_release.c) | 2 | `display_list_release_textures` walks a counted list of texture indices, calls `flat_asset_release` for each and frees the list. |
| `game_13ABD0` | `0x10D720` | [placed_objects/texture_bindings_and_release.c](../../../src/game/placed_objects/texture_bindings_and_release.c) | 5 | `placed_object_emit_texture_segments` binds the pixel and palette segments for one object. The first two functions release flat assets immediately or after a delay. |
| `game_13BB20` | `0x10E670` | [collision/ground_queries_and_spatial_tree.c](../../../src/game/collision/ground_queries_and_spatial_tree.c) | 14 | `collision_query_surfaces` examines ground candidates and placed objects. `spatial_tree_find_leaf` locates a point in the tree for the view and collision code. |
| `game_13F9D0` | `0x112520` | [placed_objects/placed_object_update_and_draw.c](../../../src/game/placed_objects/placed_object_update_and_draw.c) | 22 | `placed_objects_build_draw_matrices` prepares transforms. `placed_object_draw_all` draws the visible objects. The update pass handles contacts, movement and sounds. |
| `game_14F8F0` | `0x122440` | [camera/camera_swim_and_follow.c](../../../src/game/camera/camera_swim_and_follow.c) | 2 | `camera_move_swim` uses `gSwimCameraPitch` and `gSwimCameraInitialOffset`. The only other member is `camera_move_follow`. |
| `game_16EE20` | `0x141970` | [effects/ground_effects_and_render_helpers.c](../../../src/game/effects/ground_effects_and_render_helpers.c) | 89 | `actor_start_ground_effect` uses selector and handler tables. The same unit builds matrices, loads textures, sets render modes and transforms attachment points. |
| `game_182140` | `0x154C90` | [effects/screen/screen_effects.c](../../../src/game/effects/screen/screen_effects.c) | 6 | `screen_effect_create` sets up an effect. The other five members update, draw, test overlap and deliver events. |
| `game_18A8F0` | `0x15D440` | [rendering/lights_and_zone_actions.c](../../../src/game/rendering/lights_and_zone_actions.c) | 35 | `lights_draw_nearest` selects point lights for a view. The remaining zone code sets ambient lighting and dispatches actions including hits on actors. |
| `game_1944C0` | `0x167010` | [effects/effect_dispatch_and_lifetime.c](../../../src/game/effects/effect_dispatch_and_lifetime.c) | 42 | `effect_create` allocates an entry. The list walkers dispatch updates, draws and events by type. The free routines account for walks still in progress. |
| `game_197F20` | `0x16AA70` | [ui/text_boxes.c](../../../src/game/ui/text_boxes.c) | 11 | `text_box_get_message` supplies the text. The update and draw routines position the box, clamp it to the view and draw speech bubble textures. |
| `game_19A8B0` | `0x16D400` | [effects/particles/particle_emitters_and_sprites.c](../../../src/game/effects/particles/particle_emitters_and_sprites.c) | 31 | `particle_emitter_create` starts an emitter. Its cooldowns and joint offsets control emission. Sprite routines create, move and draw the particles. |
| `game_1A0790` | `0x1732E0` | [rendering/level_fog.c](../../../src/game/rendering/level_fog.c) | 5 | `fog_init_level` reads the scene preset. `fog_blend_presets` blends the settings and `fog_update_sky_color` updates the sky fill. |
| `game_1A89B0` | `0x17B500` | [effects/ground/ground_sprite_rendering.c](../../../src/game/effects/ground/ground_sprite_rendering.c) | 14 | `ground_sprites_build_visible` and `ground_sprites_draw` use the billboard and vertex buffers. Update routines control height and frame selection. |
| `game_1B9210` | `0x18BD60` | [effects/trails/actor_trail_emitter.c](../../../src/game/effects/trails/actor_trail_emitter.c) | 6 | `actor_trail_emitter_update` starts trails at the two box points. Other callbacks grow and fade them and handle ground and water contact. |
| `game_1CC440` | `0x19EF90` | [effects/trails/wake_trails.c](../../../src/game/effects/trails/wake_trails.c) | 14 | `wake_trails_start` and `wake_trails_stop` control wake tracks. Other callbacks sample points, draw the wake and restart or release a trail. |
| `game_1CE2F0` | `0x1A0E40` | [effects/particles/sparks_and_particle_streams.c](../../../src/game/effects/particles/sparks_and_particle_streams.c) | 21 | `spark_emit_scattered` and `spark_emit_falling` create sparks. The stream routines derive velocity from angles or a vector and emit bursts. |
| `game_1DC150` | `0x1AECA0` | [effects/ground/actor_ground_splatter.c](../../../src/game/effects/ground/actor_ground_splatter.c) | 1 | `actor_create_ground_splatter` passes the ground hit to `liquid_trail_emit`, then checks nearby points for splatter. |
| `game_1E37D0` | `0x1B6320` | [effects/trails/projectile_and_linked_trails.c](../../../src/game/effects/trails/projectile_and_linked_trails.c) | 14 | `projectile_trail_sample` stores projectile positions. The linked variant follows an actor or model, moves its sprite to the sampled position and draws the trail. |
| `game_20B0D0` | `0x1DDC20` | [ui/menu_and_match_flow.c](../../../src/game/ui/menu_and_match_flow.c) | 57 | `menu_update` dispatches screen updates. These cover title, options, chapters, save slots, match setup and results, game over and credits. |

## Previously named files

These units already had descriptive names. The first member links to the
review that established the unit boundary.

| US start | Current file | Members | First member |
| --- | --- | ---: | --- |
| `0x007830` | [entrypoint.c](../../../src/game/entrypoint.c) | 1 | [`game_main`](../boundaries/game/mapping/game_medium_single_function_units.md) |
| `0x0B2740` | [effects/pipeexplode.c](../../../src/game/effects/pipeexplode.c) | 6 | [`pipe_explosion_create`](../boundaries/effects/effects_pipeexplode.md) |
| `0x0BDE90` | [effects/effects_sfx_w1_bee_cavern.c](../../../src/game/effects/effects_sfx_w1_bee_cavern.c) | 8 | [`view_drops_create`](../boundaries/game/mapping/game_beta_camera_rope_bee.md) |
| `0x122AE0` | [camera/camera_camera.c](../../../src/game/camera/camera_camera.c) | 45 | [`camera_update_all`](../boundaries/game/mapping/game_beta_camera_rope_bee.md) |
| `0x134070` | [effects/blood.c](../../../src/game/effects/blood.c) | 65 | [`actor_get_fragment_effect_profile_index`](../boundaries/effects/effects_blood.md) |
| `0x15FDA0` | [effects/colourframebuffer.c](../../../src/game/effects/colourframebuffer.c) | 6 | [`colour_framebuffer_run_effects`](../boundaries/effects/effects_colourframebuffer.md) |
| `0x1602C0` | [effects/light.c](../../../src/game/effects/light.c) | 78 | [`light_effect_create`](../boundaries/effects/effects_light.md) |
| `0x1957B0` | [effects/characterflamethrower.c](../../../src/game/effects/characterflamethrower.c) | 69 | [`texture_scroll_alloc_node`](../boundaries/effects/effects_characterflamethrower.md) |
| `0x1B30B0` | [effects/holtenrope.c](../../../src/game/effects/holtenrope.c) | 17 | [`holten_rope_create`](../boundaries/game/mapping/game_beta_camera_rope_bee.md) |
| `0x1C71A0` | [effects/effects_sight.c](../../../src/game/effects/effects_sight.c) | 46 | [`zone_create_tripwire_beam`](../boundaries/game/mapping/game_beta_sight.md) |
