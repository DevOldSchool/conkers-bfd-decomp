# Functions of one level

[Names and their evidence](README.md) · [Waiting names](waiting_names.md)

118 of the 121 names are applied; the three marked "waits" stand in a file with
a pending function. The level names come from `include/level_ids.h` (see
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
| 1 | `func_1500E8C0` | `THE_WINDMILL`, `W1_WINDMILL_EXPLODED` | `level_the_windmill_init` | game_3BA70.c |
| 2 | `func_15010600` | `W2_BOILERROOM` | `level_w2_boilerroom_init` | game_3D9A0.c |
| 3 | `func_1500EB20` | `W1_BARN_INSIDE` | `level_w1_barn_inside_init` | game_3BFD0.c |
| 4 | `func_1500EBC4` | `W1_BARN_OUTSIDE` | `level_w1_barn_outside_init` | game_3BFE0.c |
| 5 | `func_1500EF20` | `W1_BRONTO_CAVERN` | `level_w1_bronto_cavern_init` | game_3C3D0.c |
| 6 | `func_15010680` | `W2_OUTSIDE_MOLEHOLE` | `level_w2_outside_molehole_init` | game_3DB30.c |
| 7 | `func_150106A0` | none | keep the placeholder | game_3DB50.c |
| 8 | `func_1500F40C` | `W1_DOG_FISH` | `level_w1_dog_fish_init` | game_3C740.c |
| 9 | `func_1500ED80` | `W1_BARN_ARENA` | `level_w1_barn_arena_init` | game_3C230.c |
| 10 | `func_150106B0` | `W2_TANK_FACTORY` | `level_w2_tank_factory_init` | game_3DB60.c |
| 11 | `func_1500FA64` | `W1_COG_LAND` | `level_w1_cog_land_init` | game_3CE80.c |
| 12 | `func_1500FFCC` | `W1_DINO_ARENA` | `level_w1_dino_arena_init` | game_3D2E0.c |
| 13 | `func_150113E0` | `W5_THRONE_ROOM` | `level_w5_throne_room_init` | game_3E890.c |
| 14 | `func_15011C40` | `WMP_HEIST` | `level_wmp_heist_init` | game_3F0F0.c |
| 15 | `func_150104F0` | `W2_HARBOUR` | `level_w2_harbour_init` | game_3D9A0.c |
| 16 | `func_15011330` | `W2_LIFTTUNNEL` | `level_w2_lifttunnel_init` | game_3E7E0.c |
| 17 | `func_15011B94` | `FRONTEND` | `level_frontend_init` | game_3EFB0.c |
| 18 | `func_15010780` | `W2_WARBOSS` | `level_w2_warboss_init` | game_3DC30.c |
| 19 | `func_15010110` | `W1_POO_CABIN` | `level_w1_poo_cabin_init` | game_3D5C0.c |
| 20 | `func_15010880` | `W2_CANYON` | `level_w2_canyon_init` | game_3DC30.c |
| 21 | `func_1500E890` | `W1_TRAINING` | `level_w1_training_init` | game_3BA70.c |
| 22 | `func_150109D0` | `W2_MACHINEGUNNEST` | `level_w2_machinegunnest_init` | game_3DC30.c |
| 23 | `func_15010A60` | `W2_LAB` | `level_w2_lab_init` | game_3DF10.c |
| 24 | `func_15010240` | `W1_VOLCANO_RACE` | `level_w1_volcano_race_init` | game_3D6F0.c |
| 25 | `func_15011CC0` | `WMP_VOLCANO_RACE` | `level_wmp_volcano_race_init` | game_3F120.c |
| 26 | `func_15011D40` | `WMP_MAIN_WAR` | `level_wmp_main_war_init` | game_3F1F0.c |
| 27 | `func_150102C0` | `W1_ROCK_SOLID` | `level_w1_rock_solid_init` | game_3D770.c |
| 28 | `func_15011C70` | none | keep the placeholder | game_3F120.c |
| 29 | `func_15011CA0` | `WMP_BEACH`, `WMP_BEACH_WAR` | `level_wmp_beach_init` | game_3F120.c |
| 30 | `func_150102D0` | `W1_POO_BOSS` | `level_w1_poo_boss_init` | game_3D780.c |
| 31 | `func_15011360` | `W5_BANK_ENTRANCE` | `level_w5_bank_entrance_init` | game_3E810.c |
| 32 | `func_150103E0` | `W1_U_BEND` | `level_w1_u_bend_init` | game_3D780.c |
| 33 | `func_15010FB0` | `W3_HAUNTED_HOUSE` | `level_w3_haunted_house_init` | game_3E460.c |
| 34 | `func_1500F210` | `W1_BRONTO_THROAT` | `level_w1_bronto_throat_init` | game_3C6C0.c |
| 35 | `func_150110F0` | `W3_HAUNTED_OUTHOUSE` | `level_w3_haunted_outhouse_init` | game_3E5A0.c |
| 36 | `func_1500EAA0` | `W1_BEE_CAVERN` | `level_w1_bee_cavern_init` | game_3BA70.c |
| 37 | `func_15011170` | `W3_HORROR_INTRO` | `level_w3_horror_intro_init` | game_3E620.c |

### `updateCallback`: `D_8008CD04`

| Row | Function | Levels | Name | Source |
| ---: | --- | --- | --- | --- |
| 1 | `func_150D82B0` | `W2_BOILERROOM` | `level_w2_boilerroom_update` | game_105760.c |
| 2 | `func_150BEF70` | `W1_BRONTO_CAVERN` | `level_w1_bronto_cavern_update` | game_EC420.c |
| 3 | `func_150EA8E0` | `W2_OUTSIDE_MOLEHOLE` | `level_w2_outside_molehole_update` | game_117D90.c |
| 4 | `func_150DEC90` | none | keep the placeholder | game_10C140.c |
| 5 | `func_150B6BC0` | `W1_BARN_INSIDE`, `W1_BARN_ARENA` | `level_w1_barn_update` | game_E4070.c |
| 6 | `func_150CEF60` | `W1_INSIDE_SAFE` | `level_w1_inside_safe_update` | game_FC410.c |
| 7 | `func_150DF920` | `W2_HARBOUR` | `level_w2_harbour_update` | game_10CD70.c |
| 8 | `func_150C79BC` | `W1_COG_LAND` | `level_w1_cog_land_update` | game_F4D20.c |
| 9 | `func_150C84F4` | `W1_DINO_ARENA` | `level_w1_dino_arena_update` | game_F5800.c |
| 10 | `func_15100340` | `WMP_HEIST` | `level_wmp_heist_update` | game_12D7F0.c |
| 11 | `func_150DE320` | none | keep the placeholder | game_10B7D0.c |
| 13 | `func_1510AA20` | `FRONTEND` | `level_frontend_update` | game_137ED0.c |
| 14 | `func_150D0730` | `W1_TRAINING` | `level_w1_training_update` | game_FDBE0.c |
| 15 | `func_15103690` | `WMP_MAIN_WAR` | `level_wmp_main_war_update` | game_130B40.c |
| 16 | `func_150FCFB0` | none | keep the placeholder | game_12A460.c |
| 17 | `func_150FDD10` | `WMP_BEACH`, `WMP_BEACH_WAR` | `level_wmp_beach_update` | game_12B1C0.c |
| 18 | `func_150F568C` | `W5_THRONE_ROOM` | `level_w5_throne_room_update` | game_122A40.c |
| 19 | `func_150D0E90` | `W1_U_BEND` | `level_w1_u_bend_update` | game_FE340.c |
| 20 | `func_150CF578` | `W1_POO_BOSS` | `level_w1_poo_boss_update` | game_FC9E0.c |
| 21 | `func_150F5310` | `W5_BANK_ENTRANCE` | `level_w5_bank_entrance_update` | game_122760.c |
| 22 | `func_150F2A60` | `W3_HAUNTED_HOUSE` | `level_w3_haunted_house_update` | game_11FF10.c |
| 23 | `func_150B003C` | `THE_WINDMILL`, `W1_WINDMILL_EXPLODED` | `level_the_windmill_update` | game_DC6B0.c |
| 24 | `func_150D7630` | `WMP_VOLCANO_RACE` | `level_wmp_volcano_race_update` | game_104AE0.c |
| 25 | `func_150F20F0` | `W2_WARBOSS` | `level_w2_warboss_update` | game_11F5A0.c |
| 26 | `func_150F51E8` | `W3_HORROR_INTRO` | `level_w3_horror_intro_update` | game_122650.c |

### `cameraInitCallback`: `D_80082B40`

| Row | Function | Levels | Name | Source |
| ---: | --- | --- | --- | --- |
| 1 | `func_15005AB0` | `W1_COG_LAND` | `level_w1_cog_land_camera_init` | game_32F60.c |
| 2 | `func_15005AF0` | `THE_WINDMILL` | `level_the_windmill_camera_init` | game_32F60.c |
| 3 | `func_15005B00` | `W1_DOG_FISH` | `level_w1_dog_fish_camera_init` | game_32FB0.c |
| 4 | `func_15005B10` | `W2_TANK_FACTORY` | `level_w2_tank_factory_camera_init` | game_32FC0.c |
| 5 | `func_15005B50` | `W1_BARN_OUTSIDE` | `level_w1_barn_outside_camera_init` | game_33000.c |
| 6 | `func_15005B60` | `W1_DINO_ARENA` | `level_w1_dino_arena_camera_init` | game_33010.c |
| 7 | `func_15005B70` | `W1_BARN_INSIDE` | `level_w1_barn_inside_camera_init` | game_33020.c |
| 8 | `func_15005BD0` | `WMP_HEIST` | `level_wmp_heist_camera_init` | game_33080.c |
| 9 | `func_15005C30` | `W2_LIFTTUNNEL`, `W2_FLAMETUNNEL`, `W2_LAB` | `level_w2_tunnels_camera_init` | game_330E0.c |
| 10 | `func_15005C80` | `WMP_TANK` | `level_wmp_tank_camera_init` | game_33130.c |
| 11 | `func_15005CF0` | `W2_CANYON` | `level_w2_canyon_camera_init` | game_33130.c |
| 12 | `func_15005D00` | `WMP_BEACH`, `WMP_MAIN_WAR`, `WMP_BEACH_WAR`, `WMP_TUNNELS` | `level_wmp_war_camera_init` | game_331B0.c |
| 13 | `func_15005D60` | `W1_POO_CABIN` | `level_w1_poo_cabin_camera_init` | game_33210.c |
| 14 | `func_15005DA0` | `W2_WARBOSS` | `level_w2_warboss_camera_init` | game_33210.c |
| 15 | `func_15005DB0` | `WMP_ARENA` | `level_wmp_arena_camera_init` | game_33260.c |
| 16 | `func_15005E30` | `W1_VOLCANO_RACE`, `WMP_VOLCANO_RACE` | `level_volcano_race_camera_init` | game_332E0.c |
| 17 | `func_15005E70` | `W1_TRAINING` | `level_w1_training_camera_init` | game_33320.c |
| 18 | `func_15005EA0` | none | keep the placeholder | game_33320.c |
| 19 | `func_15005EE0` | none | keep the placeholder | game_33390.c |
| 20 | `func_15005F20` | none | keep the placeholder | game_333D0.c |
| 21 | `func_15005F60` | `W1_U_BEND` | `level_w1_u_bend_camera_init` | game_33410.c |
| 22 | `func_15005FA0` | `W3_HORROR_INTRO` | `level_w3_horror_intro_camera_init` | game_33450.c |
| 23 | `func_15005FB0` | `WMP_RAPTOR` | `level_wmp_raptor_camera_init` | game_33460.c |
| 24 | `func_15006010` | `W1_INSIDE_SAFE`, `W3_HAUNTED_HOUSE` | `level_w1_inside_safe_camera_init` | game_334C0.c |
| 25 | `func_15006140` | `W1_DOG_FISH_NURSERY_PART1` | `level_w1_dog_fish_nursery_part1_camera_init` | game_334C0.c |
| 26 | `func_15006170` | none | keep the placeholder | game_33620.c |

### `cameraUpdateCallback`: `D_80089670`

| Row | Function | Levels | Name | Source |
| ---: | --- | --- | --- | --- |
| 1 | `func_150C7770` | `W1_COG_LAND` | `level_w1_cog_land_camera_update` | game_F4C20.c |
| 2 | `func_150AE5B0` | `THE_WINDMILL` | `level_the_windmill_camera_update` | game_DBA60.c |
| 3 | `func_150C4BF0` | `W1_DOG_FISH` | `level_w1_dog_fish_camera_update` | game_F20A0.c |
| 4 | `func_150EB1C0` | `W2_TANK_FACTORY` | `level_w2_tank_factory_camera_update` | game_118670.c |
| 5 | `func_150BB700` | `W1_BARN_OUTSIDE` | `level_w1_barn_outside_camera_update` | game_E8BB0.c |
| 6 | `func_150C7E00` | `W1_DINO_ARENA` | `level_w1_dino_arena_camera_update` | game_F52B0.c |
| 7 | `func_150B67E0` | `W1_BARN_INSIDE` | `level_w1_barn_inside_camera_update` | game_E3C90.c |
| 8 | `func_15100330` | `WMP_HEIST` | `level_wmp_heist_camera_update` | game_12D7E0.c |
| 9 | `func_150DF820` | `W2_HARBOUR` | `level_w2_harbour_camera_update` | game_10CCD0.c |
| 10 | `func_150C7350` | `W1_DOG_FISH_NURSERY_PART1` | `level_w1_dog_fish_nursery_part1_camera_update` | game_F4800.c |
| 11 | `func_15104520` | `WMP_TANK` | `level_wmp_tank_camera_update` | game_1319D0.c |
| 12 | `func_150E0D90` | `W2_LIFTTUNNEL`, `W2_FLAMETUNNEL`, `W2_LAB` | `level_w2_tunnels_camera_update` | game_10E240.c |
| 13 | `func_150CEF10` | `W1_INSIDE_SAFE` | `level_w1_inside_safe_camera_update` | game_FC3C0.c |
| 14 | `func_150DE310` | `W2_CANYON` | `level_w2_canyon_camera_update` | game_10B7C0.c |
| 15 | `func_15103430` | `WMP_BEACH`, `WMP_MAIN_WAR`, `WMP_BEACH_WAR`, `WMP_TUNNELS` | `level_wmp_war_camera_update` | game_1308E0.c |
| 16 | `func_150CF080` | `W1_POO_CABIN` | `level_w1_poo_cabin_camera_update` | game_FC530.c |
| 17 | `func_150ECC70` | `W2_WARBOSS` | `level_w2_warboss_camera_update` | game_1199D0.c |
| 18 | `func_150BE850` | `W1_BULL_PADDOCK` | `level_w1_bull_paddock_camera_update` | game_EBD00.c |
| 19 | `func_150FCA00` | `WMP_ARENA` | `level_wmp_arena_camera_update` | game_129EB0.c |
| 20 | `func_150D1530` | `W1_VOLCANO_RACE`, `WMP_VOLCANO_RACE` | `level_volcano_race_camera_update` | game_FE9E0.c |
| 21 | `func_150B2340` | `W1_BARN_ARENA` | `level_w1_barn_arena_camera_update` | game_DF2D0.c |
| 22 | `func_150D0650` | `W1_TRAINING` | `level_w1_training_camera_update` | game_FDB00.c |
| 23 | `func_150F6B00` | `W5_BANK` | `level_w5_bank_camera_update` | game_123FB0.c |
| 24 | `func_150F43F0` | `W3_HORROR_INTRO` | `level_w3_horror_intro_camera_update` | game_1218A0.c |
| 25 | `func_15107FE0` | `WMP_RAPTOR` | `level_wmp_raptor_camera_update` | game_135490.c |
| 26 | `func_150F26A0` | `W3_HAUNTED_HOUSE` | `level_w3_haunted_house_camera_update` | game_11FB50.c |
| 27 | `func_150BEEB0` | `W1_BRONTO_CAVERN` | `level_w1_bronto_cavern_camera_update` | game_EC360.c |
| 28 | `func_150F9A20` | `W5_END_ARENA` | `level_w5_end_arena_camera_update` | game_126ED0.c |
| 29 | `func_150B1E20` | `W1_WINDMILL_EXPLODED` | `level_w1_windmill_exploded_camera_update` | game_DF2D0.c |
| 30 | `func_150D08C0` | `W1_U_BEND` | `level_w1_u_bend_camera_update` | game_FDD70.c |
| 31 | `func_150D1BD0` | `W1_ROCK_SOLID` | `level_w1_rock_solid_camera_update` | game_FEFF0.c |
| 32 | `func_150EC4B0` | `W2_TANKTUNNEL` | `level_w2_tanktunnel_camera_update` | game_119960.c |
| 33 | `func_150E1800` | `W2_MACHINEGUNNEST` | `level_w2_machinegunnest_camera_update` | game_10ECB0.c |
| 34 | `func_150F52B0` | `W5_BANK_ENTRANCE` | `level_w5_bank_entrance_camera_update` | game_122760.c |
| 35 | `func_150E1860` | `W2_OUTSIDE_MOLEHOLE` | `level_w2_outside_molehole_camera_update` | game_10ED10.c |

### `actorPreUpdateCallback`: `D_80086004`

| Row | Function | Levels | Name | Source |
| ---: | --- | --- | --- | --- |
| 1 | `func_150D1410` | `W1_RAPTOR_NEST` | `level_w1_raptor_nest_actor_pre_update` (waits) | game_FE850.c |

### `actorPostUpdateCallback`: `D_8008600C`

| Row | Function | Levels | Name | Source |
| ---: | --- | --- | --- | --- |
| 1 | `func_150D146C` | `W1_RAPTOR_NEST` | `level_w1_raptor_nest_actor_post_update` (waits) | game_FE850.c |

### Drawing

`func_1510B9D0` calls these from a `switch` on `D_800BE9F0`, one level each, before it draws the level.

| Function | Name | Source |
| --- | --- | --- |
| `func_150C8600` | `level_w1_dino_arena_draw` | game_F5800.c |
| `func_15100464` | `level_wmp_heist_draw` | game_12D7F0.c |
| `func_150DFBD0` | `level_w2_harbour_draw` | game_10D080.c |
| `func_150CF5E8` | `level_w1_poo_boss_draw` (waits) | game_FC9E0.c |
| `func_150D765C` | `level_wmp_volcano_race_draw` | game_104AE0.c |

## Lead: names of the source units

`effects_sfx_w1_bee_cavern.c` is a recorded file name (ECTS and retail), and it
is the level constant in lower case. The per-level update and drawing functions
stand in address order from `game_DBA60.c` to `game_137ED0.c`, all of the `W1`
levels before `W2`, `W3`, `W5` and `WMP`, and the recorded file stands among the
`W1` ones. The other units of that range probably had names of the same form,
`effects_sfx_<level>.c`. This is a pattern, not a record: the files would need
approval, and several current units may belong to one original file. The two
other ranges are the level initializers (`game_3BA70.c` to `game_3F1F0.c`) and
the camera initializers (`game_32F60.c` to `game_33460.c`).

| Current unit | Level | Level callbacks in it |
| --- | --- | --- |
| game_32FB0.c | `w1_dog_fish` | camera_init |
| game_32FC0.c | `w2_tank_factory` | camera_init |
| game_33000.c | `w1_barn_outside` | camera_init |
| game_33010.c | `w1_dino_arena` | camera_init |
| game_33020.c | `w1_barn_inside` | camera_init |
| game_33080.c | `wmp_heist` | camera_init |
| game_330E0.c | `w2_tunnels` | camera_init |
| game_331B0.c | `wmp_war` | camera_init |
| game_33260.c | `wmp_arena` | camera_init |
| game_332E0.c | `volcano_race` | camera_init |
| game_33320.c | `w1_training` | camera_init |
| game_33410.c | `w1_u_bend` | camera_init |
| game_33450.c | `w3_horror_intro` | camera_init |
| game_33460.c | `wmp_raptor` | camera_init |
| game_3BFD0.c | `w1_barn_inside` | init |
| game_3BFE0.c | `w1_barn_outside` | init |
| game_3C230.c | `w1_barn_arena` | init |
| game_3C3D0.c | `w1_bronto_cavern` | init |
| game_3C6C0.c | `w1_bronto_throat` | init |
| game_3C740.c | `w1_dog_fish` | init |
| game_3CE80.c | `w1_cog_land` | init |
| game_3D2E0.c | `w1_dino_arena` | init |
| game_3D5C0.c | `w1_poo_cabin` | init |
| game_3D6F0.c | `w1_volcano_race` | init |
| game_3D770.c | `w1_rock_solid` | init |
| game_3DB30.c | `w2_outside_molehole` | init |
| game_3DB60.c | `w2_tank_factory` | init |
| game_3DF10.c | `w2_lab` | init |
| game_3E460.c | `w3_haunted_house` | init |
| game_3E5A0.c | `w3_haunted_outhouse` | init |
| game_3E620.c | `w3_horror_intro` | init |
| game_3E7E0.c | `w2_lifttunnel` | init |
| game_3E810.c | `w5_bank_entrance` | init |
| game_3E890.c | `w5_throne_room` | init |
| game_3EFB0.c | `frontend` | init |
| game_3F0F0.c | `wmp_heist` | init |
| game_3F1F0.c | `wmp_main_war` | init |
| game_DBA60.c | `the_windmill` | camera_update |
| game_DC6B0.c | `the_windmill` | update |
| game_E3C90.c | `w1_barn_inside` | camera_update |
| game_E4070.c | `w1_barn` | update |
| game_E8BB0.c | `w1_barn_outside` | camera_update |
| game_EBD00.c | `w1_bull_paddock` | camera_update |
| game_EC360.c | `w1_bronto_cavern` | camera_update |
| game_EC420.c | `w1_bronto_cavern` | update |
| game_F20A0.c | `w1_dog_fish` | camera_update |
| game_F4800.c | `w1_dog_fish_nursery_part1` | camera_update |
| game_F4C20.c | `w1_cog_land` | camera_update |
| game_F4D20.c | `w1_cog_land` | update |
| game_F52B0.c | `w1_dino_arena` | camera_update |
| game_F5800.c | `w1_dino_arena` | draw, update |
| game_FC3C0.c | `w1_inside_safe` | camera_update |
| game_FC410.c | `w1_inside_safe` | update |
| game_FC530.c | `w1_poo_cabin` | camera_update |
| game_FC9E0.c | `w1_poo_boss` | draw, update |
| game_FDB00.c | `w1_training` | camera_update |
| game_FDBE0.c | `w1_training` | update |
| game_FDD70.c | `w1_u_bend` | camera_update |
| game_FE340.c | `w1_u_bend` | update |
| game_FE850.c | `w1_raptor_nest` | actor_post_update, actor_pre_update |
| game_FE9E0.c | `volcano_race` | camera_update |
| game_FEFF0.c | `w1_rock_solid` | camera_update |
| game_104AE0.c | `wmp_volcano_race` | draw, update |
| game_105760.c | `w2_boilerroom` | update |
| game_10B7C0.c | `w2_canyon` | camera_update |
| game_10CCD0.c | `w2_harbour` | camera_update |
| game_10CD70.c | `w2_harbour` | update |
| game_10D080.c | `w2_harbour` | draw |
| game_10E240.c | `w2_tunnels` | camera_update |
| game_10ECB0.c | `w2_machinegunnest` | camera_update |
| game_10ED10.c | `w2_outside_molehole` | camera_update |
| game_117D90.c | `w2_outside_molehole` | update |
| game_118670.c | `w2_tank_factory` | camera_update |
| game_119960.c | `w2_tanktunnel` | camera_update |
| game_1199D0.c | `w2_warboss` | camera_update |
| game_11F5A0.c | `w2_warboss` | update |
| game_11FB50.c | `w3_haunted_house` | camera_update |
| game_11FF10.c | `w3_haunted_house` | update |
| game_1218A0.c | `w3_horror_intro` | camera_update |
| game_122650.c | `w3_horror_intro` | update |
| game_122760.c | `w5_bank_entrance` | camera_update, update |
| game_122A40.c | `w5_throne_room` | update |
| game_123FB0.c | `w5_bank` | camera_update |
| game_126ED0.c | `w5_end_arena` | camera_update |
| game_129EB0.c | `wmp_arena` | camera_update |
| game_12B1C0.c | `wmp_beach` | update |
| game_12D7E0.c | `wmp_heist` | camera_update |
| game_12D7F0.c | `wmp_heist` | draw, update |
| game_1308E0.c | `wmp_war` | camera_update |
| game_130B40.c | `wmp_main_war` | update |
| game_1319D0.c | `wmp_tank` | camera_update |
| game_135490.c | `wmp_raptor` | camera_update |
| game_137ED0.c | `frontend` | update |
