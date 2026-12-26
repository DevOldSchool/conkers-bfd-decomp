# Names that wait for the pending functions

[Names and their evidence](README.md) · [Level functions](level_functions.md)

A function that `./conker rules --pending` lists uses these, so they keep their
old name until its unit is settled. All follow our conventions, SDK names aside.

## SDK names

| Address | Now | Name | Evidence |
| --- | --- | --- | --- |
| `0x80000300` | `D_80000300` | `osTvType` | `include/PR/os_system.h` |
| `0x100226F0` | `func_100226F0` | `bzero` | `src/libc/bzero.s` |
| `0x10022D10` | `func_10022D10` | `osInvalDCache` | `src/os/invaldcache.s` |
| `0x10022EC0` | `func_10022EC0` | `memcpy` | `src/libc/string.c` |
| `0x10023440` | `func_10023440` | `osRecvMesg` | `src/os/recvmesg.c` |
| `0x10023A10` | `func_10023A10` | `bcopy` | `src/libc/bcopy.s` |
| `0x10023D20` | `func_10023D20` | `osWritebackDCache` | `src/os/writebackdcache.s` |
| `0x10024920` | `func_10024920` | `osPiStartDma` | `src/io/pidma.c` |
| `0x10024F10` | `func_10024F10` | `osWritebackDCacheAll` | `src/os/writebackdcacheall.s` |
| `0x15048190` | `func_15048190` | `guRotateF` | `src/gu/rotate.c` |
| `0x151DD3A0` | `func_151DD3A0` | `osEepromLongRead` | `src/io/conteeplongread.c` |
| `0x151EF610` | `func_151EF610` | `guRandom` | `src/gu/random.c` |
| `0x151EFE88` | `func_151EFE88` | `guMtxIdent` | `src/mgu/mtxident.s` |
| `0x151EFEB8` | `func_151EFEB8` | `guMtxL2F` | `src/mgu/mtxl2f.s` |
| `0x151DD4E0` | `func_151DD4E0` | `osEepromWrite` | `src/io/conteepwrite.c` |

## Functions and globals

| Now | Name | Why | Pending files |
| --- | --- | --- | ---: |
| `func_150D1410` | `level_w1_raptor_nest_actor_pre_update` | level callback | 1 |
| `func_150D146C` | `level_w1_raptor_nest_actor_post_update` | level callback | 1 |
| `func_150CF5E8` | `level_w1_poo_boss_draw` | level callback | 1 |
| `func_10003C40` | `memory_alloc` | GAME name of `func_80003C40` | 9 |
| `func_10004074` | `memory_free` | GAME name of `func_80004074` | 7 |
| `func_100043B4` | `memory_set_tag` | GAME name of `func_800043B4` | 2 |
| `func_10004514` | `rom_read` | GAME name of `func_80004514` | 3 |
| `func_1502B5C8` | `asset_load` | follows a list of indices through the asset tables and loads the entry | 2 |
| `func_151423D8` | `effect_cos_byte` | cosine from a quarter table, 256 steps in a turn; the effects use this copy | 5 |
| `func_150489B0` | `math_cos_byte` | the same result from the same table | 6 |
| `func_15048A40` | `math_sin_byte` | the cosine of the angle minus a quarter turn | 5 |
| `func_150484A0` | `math_atan2` | angle of (x, y), 0 to 2 pi | 9 |
| `func_15144B68` | `math_wrap_two_pi` | adds or subtracts 2 pi until the angle is in range | 3 |
| `func_15048A70` | `math_angle_difference` | shortest difference of two angles in degrees | 4 |
| `func_150495B0` | `math_spring_to_target` | moves a value to a target with a velocity and stops at the target | 2 |
| `func_15143874` | `math_polar_to_xy` | radius and byte angle to two coordinates | 3 |
| `func_15143794` | `math_spherical_to_vector` | radius and two byte angles to a vector | 3 |
| `func_15143E64` | `vector_length` | square root of x*x + y*y + z*z | 3 |
| `func_15145128` | `vector_normalize` | scales to length 1; returns 0 for a zero vector | 2 |
| `func_15048F90` | `vector_subtract` | third argument = second minus first | 1 |
| `D_8009A220` | `gMathCosTable` | 65 values of cos(n * 2 pi / 256) | 1 |
| `D_800A5480` | `gVectorZero` | constant { 0, 0, 0 } | 3 |
| `D_80089470` | `gMatrixIdentity` | fixed-point identity matrix | 4 |
| `func_15142FBC` | `render_set_other_mode` | emits gDPSetOtherMode when the mode differs from the last | 6 |
| `func_15142B7C` | `render_set_geometry_mode` | emits the geometry-mode bits that are not yet set or cleared | 5 |
| `func_15142C10` | `render_set_env_color` | emits gDPSetEnvColor when the colour differs | 5 |
| `func_15142CF0` | `render_set_prim_color` | emits gDPSetPrimColor when the colour differs | 4 |
| `func_1513F4E4` | `render_set_combine_mode` | emits gDPSetCombine for a row of a mode table | 4 |
| `D_800DD218` | `gRenderOtherModeHigh` | last value render_set_other_mode emitted | 2 |
| `D_800DD21C` | `gRenderOtherModeLow` | the same, low word | 2 |
| `D_800DD1FC` | `gRenderGeometryModeSet` | bits already set | 2 |
| `D_800DD200` | `gRenderGeometryModeCleared` | bits already cleared | 2 |
| `func_15167A68` | `effect_create` | allocates an effect with extra bytes and links it into a list | 4 |
| `func_1516972C` | `effect_destroy` | calls the destroy callback of the effect's type | 13 |
| `func_15169824` | `effect_free` | unlinks the effect and frees its memory | 2 |
| `func_15168A9C` | `effect_unlink` | takes the effect out of its list | 1 |
| `func_15168A4C` | `effect_link` | puts the effect at the head of a list | 1 |
| `func_15169260` | `effect_send_event` | calls the event callback of every effect of the given types | 2 |
| `func_151602C0` | `light_effect_create` | makes a point light and the effect that owns it | 2 |
| `D_800DCE50` | `gEffectLists` | list heads by group and type | 4 |
| `func_15149130` | `timer_callback_object_create` | role comment in the source | 1 |
| `func_151491F4` | `timer_callback_object_create_without_draw_callback` | role comment in the source | 2 |
| `func_15149264` | `timer_callback_object_update` | role comment in the source | 1 |
| `func_15083E90` | `actor_find_by_id` | returns the actor whose identifier at 0x3B equals the argument | 10 |
| `func_1505EEF4` | `actor_find_by_spawn_index` | returns the active actor with that spawnIndex | 4 |
| `func_1503195C` | `actor_find_attachment` | returns the nth attachment of an actor with that id | 6 |
| `func_15083E0C` | `spawn_find_index_by_id` | index of the spawn record with that id, or -1 | 4 |
| `func_150859AC` | `player_get_stat` | returns lives, health, score and others by number | 5 |
| `D_800D2340` | `gPlayerMask` | one bit for each player | 1 |
| `func_1502C6E8` | `actor_update_distance_representation` | role comment in the source | 1 |
| `func_1502FBE8` | `actor_apply_representation_override` | role comment in the source | 1 |
| `func_150791F0` | `actor_script_set_representation_override` | role comment in the source | 1 |
| `func_1507E3C0` | `actor_update_lady_cog_eye_parts` | role comment in the source | 2 |
| `func_1507E500` | `actor_set_expression` | role comment in the source | 1 |
| `func_1507E5C8` | `actor_apply_current_expression` | role comment in the source | 1 |
| `func_1507E6B8` | `actor_can_update_blink` | role comment in the source | 1 |
| `func_1507E908` | `actor_get_expression_record` | role comment in the source | 2 |
| `func_1507E968` | `actor_get_expression_count` | role comment in the source | 1 |
| `func_1507E9F8` | `actor_get_expression_action_table` | role comment in the source | 1 |
| `func_1507EA44` | `actor_dispatch_expression_action` | role comment in the source | 1 |
| `func_1507EABC` | `actor_restore_default_expression` | role comment in the source | 2 |
| `func_1507EB2C` | `actor_set_default_expression_zero` | role comment in the source | 3 |
| `func_150837D4` | `actor_assign_model` | role comment in the source | 1 |
| `func_150849A0` | `actor_get_override_or_base_representation_model` | role comment in the source | 2 |
| `func_150849CC` | `actor_get_override_or_last_automatic_model` | role comment in the source | 1 |
| `func_15134070` | `actor_get_fragment_effect_profile_index` | role comment in the source | 1 |
| `func_151380B4` | `actor_transform_effect_profile_offset` | role comment in the source | 1 |
| `func_15141C0C` | `actor_get_effect_selector_callback_index` | role comment in the source | 1 |
| `func_15141DA4` | `actor_request_timed_effect_handler` | role comment in the source | 1 |
| `D_800DBEF0` | `gPlacedObjectCount` | number of records in the placed-object array | 1 |
| `func_15114050` | `placed_object_test_actor_mask` | role comment in the source | 1 |
| `func_151140C4` | `placed_object_first_actor_mask_index` | role comment in the source | 1 |
| `func_151148A8` | `placed_object_build_orientation` | role comment in the source | 1 |
| `func_1511490C` | `placed_object_build_transform` | role comment in the source | 1 |
| `func_151149AC` | `placed_object_find_by_id` | role comment in the source | 3 |
| `func_15144B34` | `camera_get_position` | address of the position in the camera of a view | 2 |
| `D_80082FA0` | `gViewLastIndex` | number of views minus 1; loops run to and including it | 12 |
| `D_80082FA4` | `gViewCurrent` | view being drawn | 3 |
| `D_800BE9C0` | `gFrameBufferIndex` | flips between 0 and 1 for the double-buffered data | 14 |
| `D_800BE9E4` | `gFrameTicks` | ticks of 1/60 s in this frame | 25 |
| `D_800BE9A4` | `gFrameTimeStep` | the same time in units of 1/30 s, as a float | 12 |
| `D_800BE9A8` | `gFrameTimeStepInverse` | 1 / gFrameTimeStep, or 0 | 3 |
| `D_800BEA0C` | `gFrameTimeDivisor` | slows time by this number; 1 stops it | 2 |
| `func_10010F88` | `sound_play` | GAME name of `sound_play` | 1 |
| `func_10010BE8` | `sound_start` | GAME name of `sound_start` | 1 |
| `func_100111C8` | `sound_stop` | GAME name of `sound_stop` | 4 |
| `func_10010344` | `sound_play_at_actor` | GAME name of `sound_play_at_actor` | 2 |
| `D_800BE748` | `gControllerPads` | the four controller states after remapping | 2 |
| `D_800BE710` | `gControllerPressed` | buttons down now and up in the last frame | 4 |
| `D_800D1C90` | `gModelDescriptors` | 187 descriptor pointers by model index | 6 |
| `D_800D19A0` | `gModelVertices` | 187 vertex pointers by model index | 2 |
| `func_1500390C` | `flat_asset_find_cached_index` | role comment in the source | 1 |
| `func_1503CF20` | `model_load_bank01_resources` | role comment in the source | 1 |
| `func_1503D774` | `model_load_bank11_defaults` | role comment in the source | 1 |
| `func_15093818` | `timer_display_set_enabled` | role comment in the source | 1 |
| `func_15093878` | `timer_display_init` | role comment in the source | 1 |
| `func_1510D374` | `flat_asset_rom_address` | role comment in the source | 1 |
| `func_1510D608` | `flat_asset_update_nonzero_state` | role comment in the source | 1 |
| `func_151EDF4C` | `ui_text_entry_key_models_load` | role comment in the source | 1 |
| `func_151422DC` | `tuning_value_get` | takes a label, a range and a default with file and line; retail returns the default | 2 |
| `D_800D2E4C` | `gTaskDoneBits` | one bit per task; task command 1 sets the bit of a task and command 2 clears bits | 1 |
| `func_15074E04` | `actor_impact_smoke_create` | file waits | 1 |
| `func_15194320` | `effect_impact_lava_boulder` | passes `effects_impact_lavaboulder` to `func_1518D1C0` | 1 |
| `func_15194394` | `effect_impact_fire_imp` | passes `effects_impact_fireimp` to `func_1518D1C0` | 1 |
| `func_15194DC8` | `effect_impact_lava` | passes `effects_impact_lava` to `func_1518D1C0` | 1 |
| `D_8003C8E0` | `gLastActivity` | last activity, which the crash screen prints | 6 |
| `D_800BE9F0` | `gLevel` | number of the current level; the debug ROM labels it `level` | 15 |
| `D_800BE9F4` | `gNextLevel` | number of the next level | 1 |

## Globals and members with a debug ROM label

The name is ours and the label only shows the meaning.

| Where | Now | Name | Label and its address |
| --- | --- | --- | --- |
| `0x800CC2D0` | `D_800CC2D0` | `gActors` | `movement_obj`, `0x1957FF` |
| `0x800D3098` | `D_800D3098` | `gZones` | `zones`, `0x1958B4` |
| `0x800DBEF4` | `D_800DBEF4` | `gPlacedObjects` | `db_Object_array`, `0x1958E8` |
| `0x800DBFF0` | `D_800DBFF0` | `gCameras` | `camera_global_Cameras`, `0x195928` |
| `0x800C3E78` | `D_800C3E78` | `gDebugActorIndex` | `dc_glbl_CharNum`, `0x195B0C` |
| `struct127` | `unk5` | `drawType` | `drawtype`, `0x195B44` |
| `struct127` | `unk44` | `stickSpeed` | `stickspeed`, `0x195BC0` |
| `struct127` | `unk7C` | `modAngle` | `mod_angle`, `0x195C30` |
| `struct127` | `unk80` | `counter2` | `count2`, `0x195C44` |
| `struct127` | `unk81` | `counter3` | `count3`, `0x195C4C` |
| `struct127` | `unk83` | `counter5` | `count5`, `0x195C5C` |
| `struct127` | `unk107` | `hasHit` | `ivehitit`, `0x195CF8` |
| `struct127` | `unk124` | `owner` | `owner`, `0x195D04` |
| `struct127` | `unk138` | `specialCounter` | `speccnt`, `0x195D2C` |
| `struct127` | `unkF4` | `movementControl` | `mvmt_control`, `0x195CC4` |
| `struct127` | `unkF8` | `noShoveFlags` | `noshove`, `0x195CB8` |
| `struct127` | `unk_160` | `shadowSize` | `shadow_size`, `0x195D8C` |
| `struct127` | `unk25C` | `taskAttributes` | `task_attrib`, `0x195E54` |
| `struct127` | `unk_264` | `hitVertices` | `hit_vtx_array`, `0x195EA0` |
| `struct126` | `unk_4` | `duckTilt` | `duck_tilt`, `0x195F48` |
| `struct126` | `unk8` | `drunkenness` | `pissed_up`, `0x195F54` |
| `struct126` | `unkC` | `drunkStumble` | `pissed_stumble`, `0x195F80` |
| `struct126` | `unkE` | `drunkWalk` | `pissed_walk`, `0x195F90` |
| `struct126` | `unk_10` | `drunkAngle` | `pissed_angle`, `0x195FAC` |
| `struct126` | `unk16` | `hangover` | `pissed_hangover`, `0x195FE0` |
| `struct126` | `unk_17` | `environmentSuit` | `env_suit`, `0x195FF0` |
| `struct126` | `unk_1A` | `injured` | `injured`, `0x195FFC` |
| `struct126` | `unk24` | `gunBeforeReload` | `gun_before_reload`, `0x19603C` |
| `struct126` | `unk26` | `breakStun` | `break_stun`, `0x196050` |
| `struct126` | `unk27` | `jumpOnActor` | `jump_on_char`, `0x19605C` |
| `struct126` | `unk_32` | `walkAttributes` | `walk_attrib`, `0x196094` |
| `struct126` | `unk36` | `overEdge` | `over_edge`, `0x1960A0` |
| `struct126` | `unk_37` | `dwalk` | `dwalk`, `0x1960AC` |
| `struct126` | `unk38` | `previousButtons` | `old_keys`, `0x1960B4` |
| `struct126` | `unk44` | `cameraJolt` | `camjolt`, `0x1960E0` |
| `struct126` | `unk_46` | `bitten` | `bitten`, `0x1960E8` |
| `struct126` | `unk4E` | `transport` | `transport`, `0x196114` |
| `struct126` | `unk_4F` | `transportSurface` | `transport_surface`, `0x196120` |
| `struct126` | `unk_72` | `contextExcludeTime` | `context_exclude_time`, `0x196170` |
| `struct126` | `unk_7B` | `instantContext` | `inst_context`, `0x1961EC` |
| `struct126` | `unk198` | `aimState` | `AimState`, `0x19624C` |
| `struct178` | `unk_17` | `subType` | `subTypeData`, `0x196770` |
| `struct108` | `unk84` | `availableModes` | `AvailableModes`, `0x196BB4` |
| `struct108` | `unk23E` | `actorContext` | `CharContext`, `0x196C7C` |
| `struct108` | `unk3D4` | `actorExtension` | `mv`, `0x195A60` |
| `struct108` | `unk5F0` | `specialFlags` | `SpecialFlags`, `0x19702C` |
| `struct108` | `unk73C` | `aiming` | `DoingAim`, `0x1971FC` |
| `struct108` | `unk_84A` | `aimTimeouts` | `AimTimeOuts`, `0x1973AC` |
| `struct108` | `unk_84C` | `aimOnTarget` | `AimTargetOn`, `0x1973B8` |

The types `struct127`, `struct126` and `struct178` would become `Actor`,
`ActorExtension` and `Zone`, and `struct108` `Camera`.

## Other members

283 members of 44 structs, by the rules for packets and shared members.

| Struct | Members |
| --- | --- |
| `Blood36C3CActor` | `unk4` → `id`, `unk14C` → `xzScale`, `unk150` → `yScale` |
| `BloodA24CDescriptor` | `count` → `countBase`, `angle` → `yawBase`, `angleRange` → `yawRange`, `pitch` → `pitchBase`, `field24` → `gravityBase`, `field28` → `gravityRange`, `size` → `sizeBase`, `spread` → `spinRange` |
| `BloodParticlePacket` | `field40` → `rotationSpeed`, `field4C` → `gravity`, `field50` → `flags`, `field54` → `timer`, `field58` → `callbackSet`, `field5C` → `visibility`, `field60` → `alpha`, `field61` → `updateCallback`, `field62` → `updateCallback2`, `field63` → `groundCallback`, `field65` → `wallCallback`, `field66` → `expiredCallback`, `field68` → `matrixCallback`, `field70` → `actorKey`, `field72` → `fadeTime`, `field74` → `fadeRate`, `field78` → `soundHandle` |
| `Game105FC0Spawn` | `count` → `flags` |
| `Game13D350Panel` | `unk_0` → `width`, `unk_2` → `height` |
| `Game141F78Packet` | `code` → `flags`, `value` → `timer`, `kind` → `texture`, `zero7` → `callbackSet`, `zero8` → `frame`, `zeroC` → `frameSpeed`, `ff` → `viewMask`, `size` → `fadeTime`, `count` → `fadeRate` |
| `Game143E94Packet` | `type` → `flags`, `size` → `strength`, `one` → `viewMask`, `negative` → `updateCallback` |
| `Game145AD8Actor` | `unk_DC` → `hitRadiusOverHeight`, `unk_E0` → `hitHeightOverRadius` |
| `Game14D110Camera` | `unk_134` → `angleOffsetPreset`, `unk_18C` → `verticalOffset`, `unk_190` → `targetVerticalOffset`, `unk_194` → `sideOffset`, `unk_198` → `targetSideOffset`, `unk_23C` → `snapUpdates`, `unk_23D` → `viewIndex`, `unk_2BC` → `lookAt`, `unk_2F8` → `position`, `unk_304` → `previousPosition`, `unk_344` → `height`, `unk_348` → `targetHeight`, `unk_354` → `baseY`, `unk_360` → `waterY`, `unk_370` → `distance`, `unk_374` → `targetDistance`, `unk_37C` → `yaw`, `unk_39C` → `yawRadians`, `unk_3D0` → `actor`, `unk_3E8` → `collisionFree`, `unk_600` → `distanceBlocked`, `unk_604` → `freeDistance`, `unk_7B4` → `timeStep`, `unk_7D0` → `sideOffsetVelocity`, `unk_7D4` → `verticalOffsetVelocity`, `unk_8B4` → `lastGunRecoil`, `unk_92C` → `pathActive` |
| `Game14D110Player` | `unk_16C` → `angle` |
| `Game14D110State` | `field2C` → `angleOffsetPreset` |
| `Game14F8F0Actor` | `field344` → `height`, `field348` → `targetHeight`, `field354` → `baseY`, `field36A` → `pressedButtons`, `field36C` → `controller`, `field374` → `targetDistance`, `field37C` → `yaw`, `field390` → `relativeYaw`, `field39C` → `yawRadians`, `field3E8` → `collisionFree`, `field5E8` → `yawOffset`, `field5EC` → `roll`, `field7B4` → `timeStep`, `field86C` → `pitchOverride`, `field8D4` → `targetYawTurnFraction`, `field8D8` → `yawTurnFractionVelocity`, `field8DC` → `yawTurnFraction` |
| `Game18A8F0LightOutput` | `unk_C` → `range` |
| `Game1A0790Output` | `field4` → `fogStart`, `field8` → `fogEnd` |
| `Game1B9210Emitter` | `unk_29` → `color`, `unk_1` → `group` |
| `Game1CC440Config` | `field2E` → `life`, `field32` → `delay` |
| `Game1CC440Spawn` | `mode` → `callbackSet`, `field15` → `capacity` |
| `Game1CE2F0CopyParams` | `value14` → `rate`, `valueC` → `radius` |
| `Game1CE2F0EmitterOwner` | `field1` → `group` |
| `Game1CE2F0EmitterParticle` | `field0` → `countBase`, `field4` → `countRange`, `field14` → `sizeBase`, `field18` → `sizeRange`, `field1C` → `spreadBase`, `field20` → `spreadRange`, `field24` → `speedBase`, `field28` → `speedRange`, `field2C` → `yawBase`, `field2E` → `yawRange`, `field30` → `pitchBase`, `field32` → `pitchRange`, `field34` → `burstBase`, `field38` → `burstRange`, `field3C` → `lifeBase`, `field3E` → `lifeRange`, `field40` → `kind`, `field5C` → `flags`, `field60` → `mode`, `field64` → `duration`, `field66` → `period`, `field68` → `repeat`, `field6C` → `scale` |
| `Game1CE2F0Particle` | `flags` → `geometrySet`, `field4` → `geometryClear`, `kind` → `modes`, `fieldC` → `frame`, `field10` → `frameSpeed`, `field1C` → `intensity`, `field1D` → `texture`, `size0` → `halfWidth`, `size1` → `halfHeight`, `velocity` → `offset`, `direction` → `velocity`, `field54` → `gravity`, `flags58` → `flags`, `unk_5C` → `visibility`, `field62` → `updateCallback`, `field63` → `expiredCallback`, `field64` → `drawCallback`, `field65` → `callbackSet` |
| `Game1CE2F0SparkEmit` | `fieldC` → `frame`, `delay` → `step`, `field16` → `vx`, `field18` → `vz`, `unk_1F` → `callback`, `field20` → `vy`, `field22` → `gravity`, `field24` → `scaleX`, `field26` → `scaleY`, `scale` → `lifetime`, `field2A` → `fade`, `field2C` → `red`, `field2D` → `green`, `field2E` → `blue`, `field2F` → `alpha`, `field30` → `env0`, `field31` → `env1`, `field32` → `env2`, `flags34` → `flags` |
| `Game1CE2F0SparkFade` | `unk_1A` → `gravity` |
| `Game1CE2F0SparkTrailEmit` | `fieldC` → `frame`, `delay` → `step`, `field16` → `vx`, `field18` → `vz`, `unk_1F` → `callback`, `field20` → `vy`, `field22` → `gravity`, `field24` → `scaleX`, `field26` → `scaleY`, `scale` → `lifetime`, `field2A` → `fade`, `field2C` → `red`, `field2D` → `green`, `field2E` → `blue`, `field2F` → `alpha`, `field30` → `env0`, `field31` → `env1`, `field32` → `env2`, `flags34` → `flags` |
| `Game1DEF60Billboard` | `kind` → `modes` |
| `Game1E37D0ParticleSpawn` | `code` → `geometrySet`, `zero4` → `geometryClear`, `texture` → `modes`, `zeroC` → `frame`, `zero10` → `frameSpeed`, `alpha` → `intensity`, `kind` → `texture`, `width` → `fadeTime`, `height` → `fadeRate`, `sizeX` → `halfWidth`, `sizeY` → `halfHeight`, `velocity` → `offset`, `acceleration` → `velocity`, `zero54` → `gravity`, `field5C` → `visibility`, `negative0` → `updateCallback`, `negative1` → `expiredCallback`, `negative2` → `drawCallback`, `zero65` → `callbackSet`, `unk_66` → `viewMask` |
| `Game1E37D0RingConfig` | `count` → `flags`, `flags` → `callbackSet`, `mode` → `updateCallback3`, `kind` → `capacity` |
| `Game1E73B0Config` | `durationBase` → `gravityBase`, `durationRange` → `gravityRange`, `jitter` → `spinRange` |
| `Game1E73B0Particle` | `field40` → `rotationSpeed`, `field4C` → `gravity`, `field50` → `flags`, `field54` → `timer`, `field58` → `callbackSet`, `field5C` → `visibility`, `field60` → `alpha`, `field61` → `updateCallback`, `field62` → `updateCallback2`, `field63` → `groundCallback`, `field65` → `wallCallback`, `field66` → `expiredCallback`, `field68` → `matrixCallback`, `field70` → `actorKey`, `field72` → `fadeTime`, `field74` → `fadeRate`, `field78` → `soundHandle` |
| `Game1E73B0Spawn` | `mode` → `callbackSet`, `field15` → `capacity` |
| `Game1E73B0Spray` | `field00` → `countBase`, `field04` → `countRange`, `field34` → `spread`, `field38` → `speedBase`, `field3C` → `speedRange`, `field40` → `gravityBase`, `field44` → `gravityRange`, `field48` → `lifeBase`, `field4A` → `lifeRange`, `field4C` → `sizeBase`, `field50` → `sizeRange`, `field54` → `spinRange` |
| `Game1FC830ImpactParticle` | `unk_1C` → `scale` |
| `Game64120ControllerView` | `field3C` → `xzVelocity`, `fieldAD` → `inWater`, `field1CA` → `health` |
| `Game79F10ActorState` | `unk_34` → `wantedHeading` |
| `Game83300Rule` | `param` → `scriptKey` |
| `Game83300State585F0` | `field20` → `yVelocity`, `field24` → `gravity`, `field28` → `heightAboveGround`, `field3C` → `xzVelocity`, `fieldB8` → `pitch`, `field1CA` → `health`, `field1E8` → `faceTurnStepLow`, `field1EA` → `maxTurnStepChange`, `field1EC` → `lastTurnStep` |
| `Game981E0EventObject` | `field125` → `immune` |
| `Game981E0SightActor` | `field_239` → `hitRuleSet` |
| `Game981E0SmokeConfig` | `kind` → `countBase`, `count` → `countRange`, `zero14` → `yawBase`, `alpha` → `yawRange`, `minimum` → `pitchBase`, `maximum` → `pitchRange`, `size0` → `speedBase`, `size1` → `speedRange`, `range0` → `gravityBase`, `range1` → `gravityRange`, `rate` → `lifeRange`, `value0` → `sizeBase`, `value1` → `sizeRange`, `value2` → `spinRange` |
| `ModelExpression` | `unk_04` → `actionSelector`, `unk_06` → `actionParameterRaw` |
| `ScreenEffect` | `unk_2A` → `eventCallback` |
| `TextBoxEffect` | `unk_16` → `countdownStart`, `unk_24` → `text` |
| `TrailEffect` | `unk_30` → `updateCallback2` |
| `struct127` | `unk_160` → `shadowSize`, `unk_1C4` → `events`, `unk_66` → `drawFlags` |

## Parameters and locals

197 parameters and 56 locals in files with a pending function.

### game/effects/blood.c

| Function | Names |
| --- | --- |
| `func_151356D4` | `arg7` → `lifetime`, `arg8` → `duration`, `arg9` → `period`, `arg4` → `alpha`, `arg5` → `endAlpha`, `arg11` → `group` |
| `func_15137C64` | `arg2` → `direction` |
| `func_15138424` | `arg0` → `parent`, `arg5` → `group` |
| `func_15138C80` | `arg0` → `actor`, `arg2` → `group` |
| `func_15138E98` | `arg0` → `owner`, `arg5` → `group` |
| `func_15139768` | `arg0` → `owner`, `arg5` → `group` |
| `func_15139D74` | `arg0` → `owner`, `arg4` → `group` |
| `func_1513A6E0` | `arg0` → `owner`, `arg4` → `group` |
| `func_1513ABB8` | `arg0` → `owner`, `arg5` → `group` |
| `func_1513B0F8` | `arg0` → `owner`, `arg4` → `group` |
| `func_1513418C` | `arg3` → `group`, `temp_v0_2` → `actor`, `temp_v1` → `jointMatrices`, `temp_a0` → `flags` |
| `func_15134908` | `arg3` → `group` |
| `func_15136A50` | `arg5` → `group` |
| `func_15135DD0` | `arg4` → `group` |
| `func_15136698` | `arg10` → `group` |
| `func_15136918` | `arg8` → `group` |
| `func_15136F50` | `arg5` → `group` |
| `func_15137610` | `arg5` → `group` |
| `func_1513783C` | `arg2` → `group` |
| `func_15138BC0` | `arg2` → `group` |
| `func_1513A24C` | `arg10` → `group` |
| `func_1513A48C` | `arg2` → `group` |
| `func_1513A5E0` | `arg2` → `group` |
| `func_15136C3C` | `arg7` → `group` |
| `func_151382E0` | `arg4` → `group` |
| `func_1513A594` | `arg4` → `group` |
| `func_15136A1C` | `temp_v0` → `timer` |
| `func_1513416C` | `temp_v0` → `timer` |

### game/game_139FC0.c

| Function | Names |
| --- | --- |
| `func_1510D0EC` | `arg0` → `resourceIndex` |

### game/game_13D350.c

| Function | Names |
| --- | --- |
| `func_15110544` | `arg1` → `ulx`, `arg2` → `uly`, `arg3` → `lrx`, `arg4` → `lry` |
| `func_1511172C` | `arg0` → `selection` |
| `func_15111AF4` | `arg7` → `limit` |
| `func_1510FEA0` | `arg1` → `level` |

### game/game_14F8F0.c

| Function | Names |
| --- | --- |
| `func_15122980` | `arg0` → `actor` |

### game/game_16EE20.c

| Function | Names |
| --- | --- |
| `func_15141A7C` | `arg0` → `actor` |
| `func_15141E38` | `arg1` → `handlerIndex`, `arg0` → `actor` |
| `func_151462C8` | `arg0` → `gdl`, `arg5` → `viewport` |
| `func_15144598` | `temp_v0` → `halfWidth` |
| `func_15144AA8` | `var_fv1` → `viewYaw` |
| `func_15145A50` | `temp_v0_2` → `extension` |
| `func_15143E24` | `temp_v1` → `extension` |

### game/game_18A8F0.c

| Function | Names |
| --- | --- |
| `func_1515D5F8` | `arg7` → `objectMask`, `arg8` → `disabled`, `arg9` → `group`, `arg3` → `range` |
| `func_1515EB84` | `arg1` → `groundY` |
| `func_1515F170` | `arg1` → `disabled` |
| `func_1515F1B0` | `arg0` → `zone` |
| `func_1515D5AC` | `arg3` → `range`, `arg7` → `objectMask`, `arg8` → `disabled`, `arg9` → `group` |
| `func_1515E278` | `arg1` → `groundY` |
| `func_1515E43C` | `arg1` → `groundY` |
| `func_1515F2B8` | `arg0` → `actor` |
| `func_1515FB94` | `arg0` → `actor` |
| `func_1515FBC4` | `arg0` → `actor` |
| `func_1515FC34` | `arg0` → `actor` |
| `func_1515FC60` | `arg0` → `actor` |

### game/game_1944C0.c

| Function | Names |
| --- | --- |
| `func_15167A68` | `arg1` → `group` |
| `func_15167AD8` | `arg2` → `group` |
| `func_15167D84` | `arg5` → `group`, `arg3` → `endCallback` |
| `func_15168800` | `arg2` → `group` |
| `func_15168BE4` | `arg2` → `group` |
| `func_15168C4C` | `arg0` → `gdl` |
| `func_15168BAC` | `temp_v0` → `callback` |

### game/game_197F20.c

| Function | Names |
| --- | --- |
| `func_1516C934` | `arg0` → `gdl`, `arg5` → `alpha`, `arg2` → `red`, `arg3` → `green`, `arg4` → `blue` |
| `func_1516B6BC` | `arg0` → `gdl` |

### game/game_19A8B0.c

| Function | Names |
| --- | --- |
| `func_1516D4E8` | `arg30` → `group`, `arg8` → `alpha`, `arg23` → `scaleX`, `arg24` → `scaleY`, `arg25` → `active`, `arg26` → `velocityY`, `arg13` → `velocityXHigh`, `arg14` → `velocityXLow`, `arg15` → `velocityZHigh`, `arg16` → `velocityZLow`, `arg17` → `xFraction`, `arg18` → `zFraction`, `arg28` → `action` |
| `func_1516D738` | `arg0` → `gdl` |
| `func_1516D99C` | `arg48` → `group` |
| `func_1516E778` | `arg4` → `group` |
| `func_1516ED68` | `arg3` → `group` |
| `func_1516EED4` | `arg3` → `group` |
| `func_1516F1C0` | `arg3` → `group` |
| `func_1516F2F8` | `arg5` → `group` |
| `func_1516F548` | `arg16` → `group` |
| `func_1516FA88` | `arg5` → `group` |
| `func_1516FE1C` | `arg3` → `group` |
| `func_151700D8` | `arg9` → `group` |
| `func_15170500` | `arg6` → `group` |
| `func_151709B4` | `arg6` → `group` |
| `func_1516F984` | `temp_v0` → `velocityY` |

### game/game_1CC440.c

| Function | Names |
| --- | --- |
| `func_1519F1C8` | `arg0` → `owner` |
| `func_1519F3B8` | `arg0` → `effect` |
| `func_1519FE6C` | `arg1` → `gdl` |
| `func_151A09B4` | `temp_v0` → `actor` |

### game/game_1CE2F0.c

| Function | Names |
| --- | --- |
| `func_151A2A14` | `arg0` → `position`, `arg7` → `speed`, `arg11` → `lifeBase`, `arg12` → `lifeRange`, `arg17` → `eventIndex`, `arg8` → `drag`, `arg15` → `fadeSteps`, `arg16` → `trackSteps` |
| `func_151A2AD4` | `arg0` → `position`, `arg1` → `origin`, `arg5` → `speed`, `arg9` → `lifeBase`, `arg10` → `lifeRange`, `arg15` → `eventIndex`, `arg6` → `drag`, `arg13` → `fadeSteps`, `arg14` → `trackSteps` |
| `func_151A2C24` | `arg9` → `drag`, `arg16` → `fadeSteps`, `arg17` → `trackSteps` |
| `func_151A26EC` | `arg16` → `group` |

### game/game_1E37D0.c

| Function | Names |
| --- | --- |
| `func_151B6928` | `arg1` → `gdl` |
| `func_151B7C38` | `arg1` → `gdl` |
| `func_151B6320` | `arg2` → `group` |
| `func_151B7144` | `arg2` → `group` |
| `func_151B7328` | `arg4` → `group` |
| `func_151B7678` | `temp_a2` → `actor` |

### game/game_1E73B0.c

| Function | Names |
| --- | --- |
| `func_151B9F00` | `arg0` → `actor`, `arg2` → `group` |
| `func_151BA518` | `arg2` → `group` |
| `func_151BC074` | `arg0` → `actor` |
| `func_151BC104` | `arg0` → `owner`, `arg2` → `group` |
| `func_151BB61C` | `arg4` → `group` |
| `func_151BBA9C` | `arg4` → `group` |
| `func_151BBEE4` | `arg2` → `group` |

### game/game_58F80.c

| Function | Names |
| --- | --- |
| `func_1502BD84` | `arg0` → `actor` |
| `func_1502C974` | `arg0` → `gdl`, `arg2` → `viewport` |
| `func_1502CCFC` | `arg2` → `viewport` |
| `func_1502BAD0` | `arg2` → `viewport` |
| `func_1502E4C4` | `value` → `minDrawDistance` |

### game/game_64120.c

| Function | Names |
| --- | --- |
| `func_150379DC` | `arg3` → `ownerIndex`, `arg0` → `output`, `arg5` → `preferredType` |
| `func_1503A08C` | `arg0` → `actor` |
| `func_1503B708` | `arg3` → `ownerIndex`, `arg0` → `output`, `arg5` → `preferredType`, `arg6` → `bestDistance` |

### game/game_77BE0.c

| Function | Names |
| --- | --- |
| `func_1504BE2C` | `arg0` → `actor` |
| `func_1504C9E4` | `arg1` → `aimPitch` |
| `func_1504C8BC` | `temp_v1` → `extension` |
| `func_1504C078` | `temp_v0` → `extension` |

### game/game_83300.c

| Function | Names |
| --- | --- |
| `func_15059B54` | `arg1` → `lastTurnStep` |
| `func_1505B5F8` | `arg1` → `fallStartY` |
| `func_1505D024` | `arg0` → `actor` |
| `func_1505E0C4` | `arg7` → `animationSpeed`, `arg9` → `animationTime`, `sp8C` → `descriptor` |
| `func_1505E650` | `arg2` → `animationSpeed`, `arg4` → `animationTime` |
| `func_1506045C` | `arg0` → `actor`, `arg1` → `held`, `arg2` → `pressed`, `arg3` → `delay` |
| `func_1506160C` | `arg1` → `fadeMode`, `arg3` → `opacityStep` |
| `func_15063254` | `arg2` → `interactionState`, `sp50` → `spawnIndex` |
| `func_1505F298` | `arg0` → `actor` |
| `func_1505E7CC` | `temp_a0` → `records`, `temp_v0_2` → `recordsSize` |
| `func_15062B84` | `temp_v1` → `hitRadius`, `temp_v0` → `hitHalfHeight` |
| `func_15060BE0` | `temp_a2` → `jointMatrices` |
| `func_15062AC4` | `temp_v0` → `collisionHalfHeight`, `temp_v1` → `collisionRadius` |
| `func_15060BA4` | `temp_v0` → `health` |
| `func_1505DFDC` | `sp18` → `animation` |

### game/game_981E0.c

| Function | Names |
| --- | --- |
| `func_1506B100` | `arg1` → `animationSpeed` |
| `func_1506C460` | `arg3` → `gravity` |
| `func_1506F8F0` | `arg0` → `owner` |
| `func_1506F9C0` | `arg0` → `owner` |
| `func_1506FA90` | `arg0` → `owner` |
| `func_15073118` | `arg9` → `gravity` |
| `func_15074E04` | `arg1` → `owner` |
| `func_15072E98` | `temp_v0` → `animation` |
| `func_150706F8` | `var_v0` → `hiddenParts` |
| `func_1506B9C0` | `temp_a0` → `extension` |
| `func_15072E38` | `temp_v0` → `extension` |
| `func_1506B520` | `temp_v0` → `extension` |
| `func_15072DD8` | `temp_v0` → `extension` |
| `func_15072EC0` | `temp_v0` → `animation` |
| `func_1506B740` | `temp_v0` → `extension` |
| `func_15074840` | `temp_v0` → `extension` |
| `func_1506D6B4` | `temp_f0` → `waterY` |
| `func_15074A44` | `temp_v0` → `extension` |
| `func_1506B634` | `temp_a1` → `extension` |
| `func_1506DD6C` | `temp_v0` → `extension` |

### game/game_AB760.c

| Function | Names |
| --- | --- |
| `func_1507E73C` | `arg0` → `actor` |
| `func_1507EB4C` | `arg1` → `defaultExpression`, `arg0` → `actor` |

### game/game_BC510.c

| Function | Names |
| --- | --- |
| `func_1508FD38` | `arg0` → `gdl` |
| `func_150916B4` | `arg3` → `flagsRaw` |

### game/game_14D110.c

| Function | Names |
| --- | --- |
| `func_1511FC60` | `arg0` → `owner` |

### game/game_182140.c

| Function | Names |
| --- | --- |
| `func_1515548C` | `arg6` → `group` |

### game/game_1DC150.c

| Function | Names |
| --- | --- |
| `func_151AECA0` | `arg2` → `group` |

### game/game_11A680.c

| Function | Names |
| --- | --- |
| `func_150ED748` | `arg0` → `owner` |
| `func_150EEDA8` | `arg0` → `owner` |
| `func_150ED578` | `temp_v0_2` → `camera`, `temp_v0` → `extension` |
| `func_150EEC84` | `temp_s0` → `camera` |

### game/game_1A0790.c

| Function | Names |
| --- | --- |
| `func_151732E0` | `arg0` → `level`, `temp_a0` → `fogPreset` |
| `func_151738C4` | `arg0` → `level` |

### game/game_A28B0.c

| Function | Names |
| --- | --- |
| `func_1507B8F4` | `temp_v0` → `extension` |
| `func_150774B4` | `temp_v1` → `goalPathNode` |
| `func_15075A50` | `temp_v0` → `pathPointIndex` |
| `func_1507B974` | `temp_a0` → `parentIndexPlusOne` |
| `func_150766D0` | `temp_fv0` → `heightAboveGround` |
| `func_1507B630` | `temp_v1` → `extension` |
| `func_1507879C` | `value` → `animationTime` |
| `func_15078A08` | `temp_v0` → `animation` |

### game/game_6D800.c

| Function | Names |
| --- | --- |
| `func_15040A78` | `value` → `w1` |
| `func_150403C8` | `value` → `w1` |

### game/game_20B0D0.c

| Function | Names |
| --- | --- |
| `func_151E530C` | `temp_fv0` → `travel` |

### game/game_13F9D0.c

| Function | Names |
| --- | --- |
| `func_15114CC4` | `temp_v1` → `owner` |

The pending files also still use plain level numbers; the table is under
[Constants](README.md#constants).
