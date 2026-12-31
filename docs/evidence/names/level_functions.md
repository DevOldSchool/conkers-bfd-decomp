# Functions of one level

[Names and their evidence](README.md) · [Function names](function_names.md)

All 121 names are applied. The level names come from `include/level_ids.h` (see
[constants](README.md#constants)).

The scene header of each level (asset bank `15`, one record per level number)
holds rows of callback tables, and the code calls the row of the current level. A row that
one level uses therefore belongs to that level. The names of the header members
(`initializer`, `cameraInitCallback` and so on) are the ones in
`include/types.h`.

Source of the rows: `scenes.json` of the [scene header reconstruction](../data-layout/us_scene_headers.md),
67 headers. 121 functions get a name; rows that no header uses keep their
placeholder. A callback that several levels share takes the name of what they
have in common; the levels are listed.

## Callback tables

### `initializer`: `D_80082D90`

| Row | Function | Levels | Name | Source |
| ---: | --- | --- | --- | --- |
| 1 | `func_1500E8C0` | `THE_WINDMILL`, `W1_WINDMILL_EXPLODED` | `level_the_windmill_init` | level_effect_defaults.c |
| 2 | `func_15010600` | `W2_BOILERROOM` | `level_w2_boilerroom_init` | level_init_harbour_and_boiler_room.c |
| 3 | `func_1500EB20` | `W1_BARN_INSIDE` | `level_w1_barn_inside_init` | level_init_barn_inside.c |
| 4 | `func_1500EBC4` | `W1_BARN_OUTSIDE` | `level_w1_barn_outside_init` | level_init_barn_outside.c |
| 5 | `func_1500EF20` | `W1_BRONTO_CAVERN` | `level_w1_bronto_cavern_init` | level_init_bronto_cavern.c |
| 6 | `func_15010680` | `W2_OUTSIDE_MOLEHOLE` | `level_w2_outside_molehole_init` | level_init_outside_molehole.c |
| 7 | `func_150106A0` | none | keep the placeholder | level_init_slot_7.c |
| 8 | `func_1500F40C` | `W1_DOG_FISH` | `level_w1_dog_fish_init` | level_init_dog_fish.c |
| 9 | `func_1500ED80` | `W1_BARN_ARENA` | `level_w1_barn_arena_init` | level_init_barn_arena.c |
| 10 | `func_150106B0` | `W2_TANK_FACTORY` | `level_w2_tank_factory_init` | level_init_tank_factory.c |
| 11 | `func_1500FA64` | `W1_COG_LAND` | `level_w1_cog_land_init` | level_init_cog_land.c |
| 12 | `func_1500FFCC` | `W1_DINO_ARENA` | `level_w1_dino_arena_init` | level_init_dino_arena.c |
| 13 | `func_150113E0` | `W5_THRONE_ROOM` | `level_w5_throne_room_init` | level_init_throne_room.c |
| 14 | `func_15011C40` | `WMP_HEIST` | `level_wmp_heist_init` | level_init_heist.c |
| 15 | `func_150104F0` | `W2_HARBOUR` | `level_w2_harbour_init` | level_init_harbour_and_boiler_room.c |
| 16 | `func_15011330` | `W2_LIFTTUNNEL` | `level_w2_lifttunnel_init` | level_init_lift_tunnel.c |
| 17 | `func_15011B94` | `FRONTEND` | `level_frontend_init` | level_init_frontend.c |
| 18 | `func_15010780` | `W2_WARBOSS` | `level_w2_warboss_init` | level_init_warboss_canyon_and_machine_gun_nest.c |
| 19 | `func_15010110` | `W1_POO_CABIN` | `level_w1_poo_cabin_init` | level_init_poo_cabin.c |
| 20 | `func_15010880` | `W2_CANYON` | `level_w2_canyon_init` | level_init_warboss_canyon_and_machine_gun_nest.c |
| 21 | `func_1500E890` | `W1_TRAINING` | `level_w1_training_init` | level_effect_defaults.c |
| 22 | `func_150109D0` | `W2_MACHINEGUNNEST` | `level_w2_machinegunnest_init` | level_init_warboss_canyon_and_machine_gun_nest.c |
| 23 | `func_15010A60` | `W2_LAB` | `level_w2_lab_init` | level_init_lab.c |
| 24 | `func_15010240` | `W1_VOLCANO_RACE` | `level_w1_volcano_race_init` | level_init_volcano_race.c |
| 25 | `func_15011CC0` | `WMP_VOLCANO_RACE` | `level_wmp_volcano_race_init` | level_init_beach_and_volcano_race.c |
| 26 | `func_15011D40` | `WMP_MAIN_WAR` | `level_wmp_main_war_init` | level_init_war.c |
| 27 | `func_150102C0` | `W1_ROCK_SOLID` | `level_w1_rock_solid_init` | level_init_rock_solid.c |
| 28 | `func_15011C70` | none | keep the placeholder | level_init_beach_and_volcano_race.c |
| 29 | `func_15011CA0` | `WMP_BEACH`, `WMP_BEACH_WAR` | `level_wmp_beach_init` | level_init_beach_and_volcano_race.c |
| 30 | `func_150102D0` | `W1_POO_BOSS` | `level_w1_poo_boss_init` | level_init_poo_boss_and_u_bend.c |
| 31 | `func_15011360` | `W5_BANK_ENTRANCE` | `level_w5_bank_entrance_init` | level_init_bank_entrance.c |
| 32 | `func_150103E0` | `W1_U_BEND` | `level_w1_u_bend_init` | level_init_poo_boss_and_u_bend.c |
| 33 | `func_15010FB0` | `W3_HAUNTED_HOUSE` | `level_w3_haunted_house_init` | level_init_haunted_house.c |
| 34 | `func_1500F210` | `W1_BRONTO_THROAT` | `level_w1_bronto_throat_init` | level_init_bronto_throat.c |
| 35 | `func_150110F0` | `W3_HAUNTED_OUTHOUSE` | `level_w3_haunted_outhouse_init` | level_init_haunted_outhouse.c |
| 36 | `func_1500EAA0` | `W1_BEE_CAVERN` | `level_w1_bee_cavern_init` | level_effect_defaults.c |
| 37 | `func_15011170` | `W3_HORROR_INTRO` | `level_w3_horror_intro_init` | level_init_horror_intro.c |

### `updateCallback`: `D_8008CD04`

| Row | Function | Levels | Name | Source |
| ---: | --- | --- | --- | --- |
| 1 | `func_150D82B0` | `W2_BOILERROOM` | `level_w2_boilerroom_update` | boiler_room_and_attachment_tiles.c |
| 2 | `func_150BEF70` | `W1_BRONTO_CAVERN` | `level_w1_bronto_cavern_update` | bronto_cavern_and_impact_debris.c |
| 3 | `func_150EA8E0` | `W2_OUTSIDE_MOLEHOLE` | `level_w2_outside_molehole_update` | level_update_outside_molehole.c |
| 4 | `func_150DEC90` | none | keep the placeholder | level_rain_and_timer.c |
| 5 | `func_150B6BC0` | `W1_BARN_INSIDE`, `W1_BARN_ARENA` | `level_w1_barn_update` | barn_overlay.c |
| 6 | `func_150CEF60` | `W1_INSIDE_SAFE` | `level_w1_inside_safe_update` | level_update_inside_safe.c |
| 7 | `func_150DF920` | `W2_HARBOUR` | `level_w2_harbour_update` | level_update_harbour.c |
| 8 | `func_150C79BC` | `W1_COG_LAND` | `level_w1_cog_land_update` | cog_land_gears.c |
| 9 | `func_150C84F4` | `W1_DINO_ARENA` | `level_w1_dino_arena_update` | dino_arena_texture_swings.c |
| 10 | `func_15100340` | `WMP_HEIST` | `level_wmp_heist_update` | multiplayer_heist.c |
| 11 | `func_150DE320` | none | keep the placeholder | canyon_rocket_and_objects.c |
| 13 | `func_1510AA20` | `FRONTEND` | `level_frontend_update` | frontend_clock.c |
| 14 | `func_150D0730` | `W1_TRAINING` | `level_w1_training_update` | level_update_training.c |
| 15 | `func_15103690` | `WMP_MAIN_WAR` | `level_wmp_main_war_update` | war_update_and_hit_fragments.c |
| 16 | `func_150FCFB0` | none | keep the placeholder | sound_cooldowns_and_strike_beam.c |
| 17 | `func_150FDD10` | `WMP_BEACH`, `WMP_BEACH_WAR` | `level_wmp_beach_update` | level_update_beach.c |
| 18 | `func_150F568C` | `W5_THRONE_ROOM` | `level_w5_throne_room_update` | throne_room_image_fade.c |
| 19 | `func_150D0E90` | `W1_U_BEND` | `level_w1_u_bend_update` | u_bend_and_split_spray.c |
| 20 | `func_150CF578` | `W1_POO_BOSS` | `level_w1_poo_boss_update` | poo_boss_and_cutscene_markers.c |
| 21 | `func_150F5310` | `W5_BANK_ENTRANCE` | `level_w5_bank_entrance_update` | bank_entrance.c |
| 22 | `func_150F2A60` | `W3_HAUNTED_HOUSE` | `level_w3_haunted_house_update` | haunted_house_and_target_rings.c |
| 23 | `func_150B003C` | `THE_WINDMILL`, `W1_WINDMILL_EXPLODED` | `level_the_windmill_update` | windmill_and_cutscene_effects.c |
| 24 | `func_150D7630` | `WMP_VOLCANO_RACE` | `level_wmp_volcano_race_update` | multiplayer_volcano_race.c |
| 25 | `func_150F20F0` | `W2_WARBOSS` | `level_w2_warboss_update` | level_update_warboss.c |
| 26 | `func_150F51E8` | `W3_HORROR_INTRO` | `level_w3_horror_intro_update` | horror_intro_drift_requests.c |

### `cameraInitCallback`: `D_80082B40`

| Row | Function | Levels | Name | Source |
| ---: | --- | --- | --- | --- |
| 1 | `func_15005AB0` | `W1_COG_LAND` | `level_w1_cog_land_camera_init` | camera_init_cog_land_and_windmill.c |
| 2 | `func_15005AF0` | `THE_WINDMILL` | `level_the_windmill_camera_init` | camera_init_cog_land_and_windmill.c |
| 3 | `func_15005B00` | `W1_DOG_FISH` | `level_w1_dog_fish_camera_init` | camera_init_dog_fish.c |
| 4 | `func_15005B10` | `W2_TANK_FACTORY` | `level_w2_tank_factory_camera_init` | camera_init_tank_factory.c |
| 5 | `func_15005B50` | `W1_BARN_OUTSIDE` | `level_w1_barn_outside_camera_init` | camera_init_barn_outside.c |
| 6 | `func_15005B60` | `W1_DINO_ARENA` | `level_w1_dino_arena_camera_init` | camera_init_dino_arena.c |
| 7 | `func_15005B70` | `W1_BARN_INSIDE` | `level_w1_barn_inside_camera_init` | camera_init_barn_inside.c |
| 8 | `func_15005BD0` | `WMP_HEIST` | `level_wmp_heist_camera_init` | camera_init_heist.c |
| 9 | `func_15005C30` | `W2_LIFTTUNNEL`, `W2_FLAMETUNNEL`, `W2_LAB` | `level_w2_tunnels_camera_init` | camera_init_tunnels.c |
| 10 | `func_15005C80` | `WMP_TANK` | `level_wmp_tank_camera_init` | camera_init_tank_and_canyon.c |
| 11 | `func_15005CF0` | `W2_CANYON` | `level_w2_canyon_camera_init` | camera_init_tank_and_canyon.c |
| 12 | `func_15005D00` | `WMP_BEACH`, `WMP_MAIN_WAR`, `WMP_BEACH_WAR`, `WMP_TUNNELS` | `level_wmp_war_camera_init` | camera_init_war.c |
| 13 | `func_15005D60` | `W1_POO_CABIN` | `level_w1_poo_cabin_camera_init` | camera_init_poo_cabin_and_warboss.c |
| 14 | `func_15005DA0` | `W2_WARBOSS` | `level_w2_warboss_camera_init` | camera_init_poo_cabin_and_warboss.c |
| 15 | `func_15005DB0` | `WMP_ARENA` | `level_wmp_arena_camera_init` | camera_init_arena.c |
| 16 | `func_15005E30` | `W1_VOLCANO_RACE`, `WMP_VOLCANO_RACE` | `level_volcano_race_camera_init` | camera_init_volcano_race.c |
| 17 | `func_15005E70` | `W1_TRAINING` | `level_w1_training_camera_init` | camera_init_training_and_distance_reset.c |
| 18 | `func_15005EA0` | none | keep the placeholder | camera_init_training_and_distance_reset.c |
| 19 | `func_15005EE0` | none | keep the placeholder | camera_init_distance_2_angle_1.c |
| 20 | `func_15005F20` | none | keep the placeholder | camera_init_distance_3_angle_1.c |
| 21 | `func_15005F60` | `W1_U_BEND` | `level_w1_u_bend_camera_init` | camera_init_u_bend.c |
| 22 | `func_15005FA0` | `W3_HORROR_INTRO` | `level_w3_horror_intro_camera_init` | camera_init_horror_intro.c |
| 23 | `func_15005FB0` | `WMP_RAPTOR` | `level_wmp_raptor_camera_init` | camera_init_raptor.c |
| 24 | `func_15006010` | `W1_INSIDE_SAFE`, `W3_HAUNTED_HOUSE` | `level_w1_inside_safe_camera_init` | camera_init_safe_and_nursery.c |
| 25 | `func_15006140` | `W1_DOG_FISH_NURSERY_PART1` | `level_w1_dog_fish_nursery_part1_camera_init` | camera_init_safe_and_nursery.c |
| 26 | `func_15006170` | none | keep the placeholder | camera_init_presets_0_and_2.c |

### `cameraUpdateCallback`: `D_80089670`

| Row | Function | Levels | Name | Source |
| ---: | --- | --- | --- | --- |
| 1 | `func_150C7770` | `W1_COG_LAND` | `level_w1_cog_land_camera_update` | camera_update_cog_land.c |
| 2 | `func_150AE5B0` | `THE_WINDMILL` | `level_the_windmill_camera_update` | windmill_camera_and_death_drips.c |
| 3 | `func_150C4BF0` | `W1_DOG_FISH` | `level_w1_dog_fish_camera_update` | camera_update_dog_fish.c |
| 4 | `func_150EB1C0` | `W2_TANK_FACTORY` | `level_w2_tank_factory_camera_update` | camera_update_tank_factory.c |
| 5 | `func_150BB700` | `W1_BARN_OUTSIDE` | `level_w1_barn_outside_camera_update` | camera_update_barn_outside.c |
| 6 | `func_150C7E00` | `W1_DINO_ARENA` | `level_w1_dino_arena_camera_update` | camera_update_dino_arena.c |
| 7 | `func_150B67E0` | `W1_BARN_INSIDE` | `level_w1_barn_inside_camera_update` | camera_update_barn_inside.c |
| 8 | `func_15100330` | `WMP_HEIST` | `level_wmp_heist_camera_update` | camera_update_heist.c |
| 9 | `func_150DF820` | `W2_HARBOUR` | `level_w2_harbour_camera_update` | camera_update_harbour.c |
| 10 | `func_150C7350` | `W1_DOG_FISH_NURSERY_PART1` | `level_w1_dog_fish_nursery_part1_camera_update` | camera_update_dog_fish_nursery.c |
| 11 | `func_15104520` | `WMP_TANK` | `level_wmp_tank_camera_update` | camera_update_tank.c |
| 12 | `func_150E0D90` | `W2_LIFTTUNNEL`, `W2_FLAMETUNNEL`, `W2_LAB` | `level_w2_tunnels_camera_update` | camera_update_tunnels.c |
| 13 | `func_150CEF10` | `W1_INSIDE_SAFE` | `level_w1_inside_safe_camera_update` | camera_update_inside_safe.c |
| 14 | `func_150DE310` | `W2_CANYON` | `level_w2_canyon_camera_update` | camera_update_canyon.c |
| 15 | `func_15103430` | `WMP_BEACH`, `WMP_MAIN_WAR`, `WMP_BEACH_WAR`, `WMP_TUNNELS` | `level_wmp_war_camera_update` | camera_update_war.c |
| 16 | `func_150CF080` | `W1_POO_CABIN` | `level_w1_poo_cabin_camera_update` | camera_update_poo_cabin.c |
| 17 | `func_150ECC70` | `W2_WARBOSS` | `level_w2_warboss_camera_update` | green_vapor_and_actor_tint.c |
| 18 | `func_150BE850` | `W1_BULL_PADDOCK` | `level_w1_bull_paddock_camera_update` | camera_update_bull_paddock.c |
| 19 | `func_150FCA00` | `WMP_ARENA` | `level_wmp_arena_camera_update` | camera_update_arena.c |
| 20 | `func_150D1530` | `W1_VOLCANO_RACE`, `WMP_VOLCANO_RACE` | `level_volcano_race_camera_update` | camera_update_volcano_race.c |
| 21 | `func_150B2340` | `W1_BARN_ARENA` | `level_w1_barn_arena_camera_update` | windmill_smoke_and_barn_camera.c |
| 22 | `func_150D0650` | `W1_TRAINING` | `level_w1_training_camera_update` | camera_update_training.c |
| 23 | `func_150F6B00` | `W5_BANK` | `level_w5_bank_camera_update` | camera_update_bank.c |
| 24 | `func_150F43F0` | `W3_HORROR_INTRO` | `level_w3_horror_intro_camera_update` | camera_update_horror_intro.c |
| 25 | `func_15107FE0` | `WMP_RAPTOR` | `level_wmp_raptor_camera_update` | camera_update_raptor.c |
| 26 | `func_150F26A0` | `W3_HAUNTED_HOUSE` | `level_w3_haunted_house_camera_update` | camera_update_haunted_house.c |
| 27 | `func_150BEEB0` | `W1_BRONTO_CAVERN` | `level_w1_bronto_cavern_camera_update` | camera_update_bronto_cavern.c |
| 28 | `func_150F9A20` | `W5_END_ARENA` | `level_w5_end_arena_camera_update` | camera_update_end_arena.c |
| 29 | `func_150B1E20` | `W1_WINDMILL_EXPLODED` | `level_w1_windmill_exploded_camera_update` | windmill_smoke_and_barn_camera.c |
| 30 | `func_150D08C0` | `W1_U_BEND` | `level_w1_u_bend_camera_update` | camera_update_u_bend.c |
| 31 | `func_150D1BD0` | `W1_ROCK_SOLID` | `level_w1_rock_solid_camera_update` | red_flicker_and_rock_solid_camera.c |
| 32 | `func_150EC4B0` | `W2_TANKTUNNEL` | `level_w2_tanktunnel_camera_update` | camera_update_tank_tunnel.c |
| 33 | `func_150E1800` | `W2_MACHINEGUNNEST` | `level_w2_machinegunnest_camera_update` | camera_update_machine_gun_nest.c |
| 34 | `func_150F52B0` | `W5_BANK_ENTRANCE` | `level_w5_bank_entrance_camera_update` | bank_entrance.c |
| 35 | `func_150E1860` | `W2_OUTSIDE_MOLEHOLE` | `level_w2_outside_molehole_camera_update` | camera_update_outside_molehole.c |

### `actorPreUpdateCallback`: `D_80086004`

| Row | Function | Levels | Name | Source |
| ---: | --- | --- | --- | --- |
| 1 | `func_150D1410` | `W1_RAPTOR_NEST` | `level_w1_raptor_nest_actor_pre_update` | split_half_and_raptor_nest.c |

### `actorPostUpdateCallback`: `D_8008600C`

| Row | Function | Levels | Name | Source |
| ---: | --- | --- | --- | --- |
| 1 | `func_150D146C` | `W1_RAPTOR_NEST` | `level_w1_raptor_nest_actor_post_update` | split_half_and_raptor_nest.c |

### Drawing

`level_draw` calls these from a `switch` on `D_800BE9F0`, one level each, before it draws the level.

| Function | Name | Source |
| --- | --- | --- |
| `func_150C8600` | `level_w1_dino_arena_draw` | dino_arena_texture_swings.c |
| `func_15100464` | `level_wmp_heist_draw` | multiplayer_heist.c |
| `func_150DFBD0` | `level_w2_harbour_draw` | harbour_draw_and_yaw.c |
| `func_150CF5E8` | `level_w1_poo_boss_draw` | poo_boss_and_cutscene_markers.c |
| `func_150D765C` | `level_wmp_volcano_race_draw` | multiplayer_volcano_race.c |
