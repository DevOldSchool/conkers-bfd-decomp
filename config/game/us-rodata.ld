/* Reviewed external game data; see docs/evidence/data-layout/game_61950_jump_table.md.
 * INFO retains linked bytes for verification without appending them to the
 * code-only payload. The original game-data archive supplies these bytes.
 * Read before the generated code linker script so this input is consumed here.
 */
SECTIONS
{
    /* ROM-backed scalar literals: docs/evidence/data-layout/game_second_batch_literals.md;
       camera_update_first_person and player_update_first_person pools: docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_camera_camera 0x800A34B0 (INFO) : SUBALIGN(4) { *camera_camera.o(.rodata) }
    .game_rodata_18a8f0_0 0x800A6520 (INFO) : SUBALIGN(4) { *game_18A8F0.o(.rodata.18a8f0_0) }
    .game_rodata_18a8f0_8 0x800A6530 (INFO) : SUBALIGN(4) { *game_18A8F0.o(.rodata.18a8f0_8) }
    /* Five switch targets: docs/evidence/data-layout/game_2d540_jump_table.md. */
    .game_rodata_2d540 0x80091A30 (INFO) : SUBALIGN(4) { *level_music_and_views.o(.rodata) }
    /* Three 13-entry switch tables: docs/evidence/data-layout/game_2df70_jump_tables.md. */
    .game_rodata_2df70 0x80091A50 (INFO) : SUBALIGN(4) { *level_geometry.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_30e90_float_constants.md. */
    .game_rodata_30e90 0x800959D0 (INFO) : SUBALIGN(4) { *placed_object_loading.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_32740_float_constants.md. */
    .game_rodata_32740 0x800959E0 (INFO) : SUBALIGN(4) { *camera_setup.o(.rodata) }
    /* Ten-entry slot switch table: docs/evidence/data-layout/game_33990_jump_table.md. */
    .game_rodata_33990 0x80095A00 (INFO) : SUBALIGN(4) { *game_33990.o(.rodata) }
    /* Entrypoint dispatch: docs/evidence/data-layout/entrypoint_jump_table.md. */
    .game_rodata_entrypoint 0x80095A30 (INFO) : SUBALIGN(4)
    {
        *entrypoint.o(.rodata)
    }
    /* Forty-five switch targets: docs/evidence/data-layout/game_34f20_jump_table.md. */
    .game_rodata_34f20 0x80095A50 (INFO) : SUBALIGN(4) { *level_start.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_357f0_float_constants.md. */
    .game_rodata_357f0 0x80095B10 (INFO) : SUBALIGN(4) { *zone_sampling.o(.rodata) }
    /* thrown_object_create tables and literals, dispatch table, leading and constructor literals, animation_end_play_follow_up tables:
       docs/evidence/data-layout/game_981e0_constructor_literal_pool.md. */
    .game_rodata_981e0_0 0x80099A30 (INFO) : SUBALIGN(4) { *game_981E0.o(.rodata.981e0_0) }
    .game_rodata_981e0_204 0x80099C34 (INFO) : SUBALIGN(4) { *game_981E0.o(.rodata.981e0_204) }
    .game_rodata_981e0_21c 0x80099C4C (INFO) : SUBALIGN(4) { *game_981E0.o(.rodata.981e0_21c) }
    .game_rodata_981e0_260 0x80099C90 (INFO) : SUBALIGN(4) { *game_981E0.o(.rodata.981e0_260) }
    .game_rodata_981e0_268 0x80099C98 (INFO) : SUBALIGN(4) { *game_981E0.o(.rodata.981e0_268) }
    .game_rodata_981e0_2a8 0x80099CD8 (INFO) : SUBALIGN(4) { *game_981E0.o(.rodata.981e0_2a8) }
    .game_rodata_981e0_2b8 0x80099CE8 (INFO) : SUBALIGN(4) { *game_981E0.o(.rodata.981e0_2b8) }
    .game_rodata_981e0_300 0x80099D30 (INFO) : SUBALIGN(4) { *game_981E0.o(.rodata.981e0_300) }
    .game_rodata_981e0_324 0x80099D54 (INFO) : SUBALIGN(4) { *game_981E0.o(.rodata.981e0_324) }
    .game_rodata_981e0_35c 0x80099D8C (INFO) : SUBALIGN(4) { *game_981E0.o(.rodata.981e0_35c) }
    .game_rodata_981e0_520 0x80099F50 (INFO) : SUBALIGN(4) { *game_981E0.o(.rodata.981e0_520) }
    .game_rodata_981e0_538 0x80099F68 (INFO) : SUBALIGN(4) { *game_981E0.o(.rodata.981e0_538) }
    .game_rodata_981e0_664 0x8009A094 (INFO) : SUBALIGN(4) { *game_981E0.o(.rodata.981e0_664) }
    /* ROM-verified constant: docs/evidence/data-layout/game_10bc70_float_constant.md. */
    .game_rodata_10bc70 0x800A0D58 (INFO) : SUBALIGN(4) { *game_10BC70.o(.rodata) }
    /* Burst and emitter constants: docs/evidence/data-layout/game_116d40_float_constant.md. */
    .game_rodata_116d40 0x800A13F0 (INFO) : SUBALIGN(4)
    {
        *game_116D40.o(.rodata)
    }
    /* Burst spread scale: docs/evidence/data-layout/game_1188e0_float_constant.md. */
    /* ROM-verified constants: docs/evidence/data-layout/game_10d7b0_float_constants.md. */
    .game_rodata_10d7b0_0 0x800A0F70 (INFO) : SUBALIGN(4) { *game_10D7B0.o(.rodata.10d7b0_0) }
    .game_rodata_10d7b0_30 0x800A0FB4 (INFO) : SUBALIGN(4) { *game_10D7B0.o(.rodata.10d7b0_30) }
    .game_rodata_1188e0 0x800A1490 (INFO) : SUBALIGN(4) { *game_1188E0.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_133190_float_constants.md. */
    .game_rodata_133190 0x800A2410 (INFO) : SUBALIGN(4) { *game_133190.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1355d0_float_constants.md. */
    .game_rodata_1355d0 0x800A2430 (INFO) : SUBALIGN(4) { *game_1355D0.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_135780_float_constants.md. */
    .game_rodata_135780 0x800A2450 (INFO) : SUBALIGN(4) { *game_135780.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_191c30_float_constants.md. */
    .game_rodata_191c30 0x800A6B20 (INFO) : SUBALIGN(4)
    {
        *game_191C30.o(.rodata)
    }
    /* ROM-verified constant: docs/evidence/data-layout/game_193130_float_constant.md. */
    .game_rodata_193130 0x800A6C70 (INFO) : SUBALIGN(4) { *game_193130.o(.rodata) }
    /* Sprite scale literals: docs/evidence/data-layout/game_1944c0_float_constants.md. */
    .game_rodata_1944c0 0x800A6CA0 (INFO) : SUBALIGN(4) { *game_1944C0.o(.rodata) }
    /* ROM-verified constant: docs/evidence/data-layout/game_197120_float_constant.md. */
    .game_rodata_197120 0x800A6CB0 (INFO) : SUBALIGN(4)
    {
        *game_197120.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_1d4ac0_float_constants.md. */
    .game_rodata_1d4ac0 0x800A8DC8 (INFO) : SUBALIGN(4)
    {
        *game_1D4AC0.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_1e58b0_float_constants.md. */
    .game_rodata_1e58b0 0x800AA490 (INFO) : SUBALIGN(4) { *game_1E58B0.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1e37d0_float_constant.md. */
    .game_rodata_1e37d0 0x800AA460 (INFO) : SUBALIGN(4) { *game_1E37D0.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1e6260_float_constant.md. */
    .game_rodata_1e6260 0x800AA4E0 (INFO) : SUBALIGN(4)
    {
        *game_1E6260.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_1e6b40_float_constant.md. */
    .game_rodata_1e6b40 0x800AA580 (INFO) : SUBALIGN(4)
    {
        *game_1E6B40.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_1e9820_float_constants.md. */
    .game_rodata_1e9820 0x800AA834 (INFO) : SUBALIGN(4)
    {
        *game_1E9820.o(.rodata)
    }
    /* Beam literals: docs/evidence/data-layout/game_11c2b0_float_constants.md. */
    .game_rodata_11c2b0 0x800A15F0 (INFO) : SUBALIGN(4) { *game_11C2B0.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_11d830_float_constant.md
       and docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_11d830_28 0x800A1838 (INFO) : SUBALIGN(4) { *game_11D830.o(.rodata.11d830_28) }
    .game_rodata_11d830_0 0x800A18C0 (INFO) : SUBALIGN(4) { *game_11D830.o(.rodata.11d830_0) }
    .game_rodata_11d830_a8 0x800A18E8 (INFO) : SUBALIGN(4) { *game_11D830.o(.rodata.11d830_a8) }
    /* ROM-verified constants: docs/evidence/data-layout/game_122b60_float_constants.md. */
    .game_rodata_122b60 0x800A1B00 (INFO) : SUBALIGN(4) { *game_122B60.o(.rodata) }
    /* func_151BB61C templates and literal, func_151BA518 literals:
       docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_1e73b0 0x800AA590 (INFO) : SUBALIGN(4) { *game_1E73B0.o(.rodata) }
    /* smoke_vent_update colour tables and literals: docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_209b50 0x800AB500 (INFO) : SUBALIGN(4) { *game_209B50.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_eee70_float_constants.md. */
    .game_rodata_eee70 0x800A0210 (INFO) : SUBALIGN(4)
    {
        *game_EEE70.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_ef410_float_constants.md. */
    .game_rodata_ef410_0 0x800A0230 (INFO) : SUBALIGN(4) { *game_EF410.o(.rodata.ef410_0) }
    .game_rodata_ef410_64 0x800A02A0 (INFO) : SUBALIGN(4) { *game_EF410.o(.rodata.ef410_64) }
    .game_rodata_ef410_dc 0x800A0320 (INFO) : SUBALIGN(4) { *game_EF410.o(.rodata.ef410_dc) }
    /* Burst velocity literals: docs/evidence/data-layout/game_burst_velocity_literals.md. */
    /* Split pools: docs/evidence/data-layout/game_burst_velocity_literals.md. */
    .game_rodata_f3270 0x800A0410 (INFO) : SUBALIGN(4) { *game_F3270.o(.rodata) }
    /* Split pools: docs/evidence/data-layout/game_burst_velocity_literals.md. */
    .game_rodata_f3ba0 0x800A0450 (INFO) : SUBALIGN(4) { *game_F3BA0.o(.rodata) }
    .game_rodata_1179b0 0x800A1438 (INFO) : SUBALIGN(4)
    {
        *game_1179B0.o(.rodata)
    }
    /* Split pools: docs/evidence/data-layout/game_burst_velocity_literals.md. */
    .game_rodata_1d6e80 0x800A8F70 (INFO) : SUBALIGN(4) { *game_1D6E80.o(.rodata) }
    /* Particle speed literals: docs/evidence/data-layout/game_1d8de0_float_constants.md. */
    .game_rodata_1d8de0 0x800A9014 (INFO) : SUBALIGN(4) { *game_1D8DE0.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_111670_float_constants.md. */
    .game_rodata_111670 0x800A1060 (INFO) : SUBALIGN(4) { *game_111670.o(.rodata) }
    .game_rodata_111a00 0x800A1070 (INFO) : SUBALIGN(4) { *game_111A00.o(.rodata) }
    /* Spawn ring literals: docs/evidence/data-layout/game_112f90_float_constants.md. */
    .game_rodata_112f90 0x800A1170 (INFO) : SUBALIGN(4) { *game_112F90.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1fa770_float_constants.md. */
    .game_rodata_1fa770 0x800AAEE0 (INFO) : SUBALIGN(4) { *game_1FA770.o(.rodata) }
    /* Rain emitter literals: docs/evidence/data-layout/game_1fbb80_float_constants.md. */
    .game_rodata_1fbb80 0x800AAFF0 (INFO) : SUBALIGN(4) { *game_1FBB80.o(.rodata) }
    /* Gust literals: docs/evidence/data-layout/game_1fc5d0_float_constants.md. */
    .game_rodata_1fc5d0 0x800AB014 (INFO) : SUBALIGN(4) { *game_1FC5D0.o(.rodata) }
    /* Impact burst literals: docs/evidence/data-layout/game_1fc830_float_constants.md. */
    .game_rodata_1fc830 0x800AB020 (INFO) : SUBALIGN(4) { *game_1FC830.o(.rodata) }
    /* Trail literals: docs/evidence/data-layout/game_1fea80_float_constants.md. */
    .game_rodata_1fea80 0x800AB0A8 (INFO) : SUBALIGN(4) { *game_1FEA80.o(.rodata) }
    /* Emitter literals: docs/evidence/data-layout/game_1ff760_float_constants.md. */
    .game_rodata_1ff760 0x800AB0B0 (INFO) : SUBALIGN(4) { *game_1FF760.o(.rodata) }
    /* Smoke emitter literals: docs/evidence/data-layout/game_188440_float_constants.md. */
    .game_rodata_188440 0x800A6420 (INFO) : SUBALIGN(4) { *game_188440.o(.rodata) }
    /* Particle literals: docs/evidence/data-layout/game_1b8b60_float_constants.md. */
    .game_rodata_1b8b60 0x800A7400 (INFO) : SUBALIGN(4) { *game_1B8B60.o(.rodata) }
    /* Debris burst literals: docs/evidence/data-layout/game_e4ff0_float_constants.md. */
    .game_rodata_e4ff0 0x8009FD30 (INFO) : SUBALIGN(4) { *game_E4FF0.o(.rodata) }
    /* Twelve literals of two functions: docs/evidence/data-layout/game_e6a10_float_constant.md. */
    .game_rodata_e6a10 0x8009FDD4 (INFO) : SUBALIGN(4) { *game_E6A10.o(.rodata) }
    /* ROM-verified constant: docs/evidence/data-layout/game_20a290_float_constant.md. */
    .game_rodata_20a290 0x800AB550 (INFO) : SUBALIGN(4)
    {
        *game_20A290.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    /* func_15146970 ids and switch table: docs/evidence/data-layout/game_173d40_switch_table.md. */
    .game_rodata_173d40 0x800A56D0 (INFO) : SUBALIGN(4) { *game_173D40.o(.rodata) }
    /* ROM-verified tables and constants: docs/evidence/data-layout/game_64120_float_constant.md. */
    .game_rodata_64120 0x80097D90 (INFO) : SUBALIGN(4) { *game_64120.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_f9430_float_constants.md. */
    .game_rodata_f9430 0x800A0640 (INFO) : SUBALIGN(4) { *game_F9430.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/holtenrope_float_constants.md. */
    .game_rodata_holtenrope 0x800AA390 (INFO) : SUBALIGN(4) { *holtenrope.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/characterflamethrower_float_constants.md
       and docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_characterflamethrower 0x800A8710 (INFO) : SUBALIGN(4) { *characterflamethrower.o(.rodata) }
    /* tripwire_beam_create pool, sight_create_for_action switch and interpolation constant:
     * docs/evidence/data-layout/effects_sight_float_constant.md. */
    .game_rodata_effects_sight_0 0x800AAC30 (INFO) : SUBALIGN(4) { *effects_sight.o(.rodata.effects_sight_0) }
    .game_rodata_effects_sight_144 0x800AAC38 (INFO) : SUBALIGN(4) { *effects_sight.o(.rodata.effects_sight_144) }
    .game_rodata_effects_sight_8 0x800AAC80 (INFO) : SUBALIGN(4) { *effects_sight.o(.rodata.effects_sight_8) }
    .game_rodata_effects_sight_18c 0x800AADBC (INFO) : SUBALIGN(4) { *effects_sight.o(.rodata.effects_sight_18c) }
    .game_rodata_effects_sight_258 0x800AAE88 (INFO) : SUBALIGN(4) { *effects_sight.o(.rodata.effects_sight_258) }
    /* ROM-verified constants: docs/evidence/data-layout/game_e7970_float_constants.md. */
    .game_rodata_e7970 0x8009FE30 (INFO) : SUBALIGN(4)
    {
        *game_E7970.o(.rodata)
    }
    /* ROM-verified constant: docs/evidence/data-layout/game_1cbe20_float_constant.md. */
    .game_rodata_1cbe20 0x800A8CC0 (INFO) : SUBALIGN(4) { *game_1CBE20.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_f15d0_float_constants.md. */
    .game_rodata_f15d0 0x800A0340 (INFO) : SUBALIGN(4) { *game_F15D0.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_f21d0_float_constants.md. */
    .game_rodata_f21d0 0x800A03F0 (INFO) : SUBALIGN(4)
    {
        *game_F21D0.o(.rodata)
    }
    /* ROM-verified constant: docs/evidence/data-layout/game_f2820_float_constant.md. */
    .game_rodata_f2820 0x800A0400 (INFO) : SUBALIGN(4) { *game_F2820.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_12c1e0_float_constant.md. */
    .game_rodata_12c1e0 0x800A2050 (INFO) : SUBALIGN(4) { *game_12C1E0.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1dd500_float_constant.md. */
    .game_rodata_1dd500 0x800AA120 (INFO) : SUBALIGN(4)
    {
        *game_1DD500.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_1def60_float_constants.md. */
    .game_rodata_1def60 0x800AA300 (INFO) : SUBALIGN(4) { *game_1DEF60.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_71820_float_constants.md. */
    .game_rodata_71820 0x80098D40 (INFO) : SUBALIGN(4)
    {
        *game_71820.o(.rodata)
    }
    /* ROM-verified constant: docs/evidence/data-layout/game_2062d0_float_constant.md. */
    .game_rodata_2062d0 0x800AB320 (INFO) : SUBALIGN(4) { *game_2062D0.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_360a0_float_constants.md. */
    .game_rodata_360a0 0x80095B40 (INFO) : SUBALIGN(4)
    {
        *spray_emitter_diameter.o(.rodata)
    }
    /* Sixteen switch targets: docs/evidence/data-layout/game_36680_jump_table.md. */
    .game_rodata_36680 0x80095B60 (INFO) : SUBALIGN(4) { *zone_lights_and_ground_sprites.o(.rodata) }
    /* Tables and literals of the merged object: docs/evidence/data-layout/game_113d60_float_constants.md. */
    .game_rodata_113d60 0x800A1190 (INFO) : SUBALIGN(4) { *game_113D60.o(.rodata) }
    /* ROM-verified prompt string and constant: docs/evidence/data-layout/game_fd1d0_prompt_constants.md. */
    .game_rodata_fd1d0 0x800A0880 (INFO) : SUBALIGN(4)
    {
        *captions.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_1a20a0_float_constants.md. */
    .game_rodata_1a20a0 0x800A7170 (INFO) : SUBALIGN(4) { *game_1A20A0.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1a48c0_float_constants.md. */
    .game_rodata_1a48c0 0x800A71C0 (INFO) : SUBALIGN(4) { *game_1A48C0.o(.rodata) }
    /* Heading scale literal: docs/evidence/data-layout/game_1a5440_float_constant.md. */
    .game_rodata_1a5440 0x800A71E0 (INFO) : SUBALIGN(4) { *game_1A5440.o(.rodata) }
    /* Emitter culling distance literal: docs/evidence/data-layout/game_1a5c00_float_constant.md. */
    .game_rodata_1a5c00 0x800A71E4 (INFO) : SUBALIGN(4) { *game_1A5C00.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1199d0_float_constants.md. */
    .game_rodata_1199d0 0x800A1570 (INFO) : SUBALIGN(4)
    {
        *game_1199D0.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_11a680_float_constants.md. */
    .game_rodata_11a680 0x800A1590 (INFO) : SUBALIGN(4) { *game_11A680.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_155c90_float_constants.md. */
    .game_rodata_155c90 0x800A35B0 (INFO) : SUBALIGN(4) { *game_155C90.o(.rodata) }
    /* Two switch tables and ten constants: docs/evidence/data-layout/game_13d350_float_constants.md. */
    .game_rodata_13d350 0x800A2DA0 (INFO) : SUBALIGN(4) { *sky_render.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_139410_float_constants.md. */
    .game_rodata_139410 0x800A2CC0 (INFO) : SUBALIGN(4) { *game_139410.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_13ae20_float_constants.md. */
    .game_rodata_13ae20 0x800A2D20 (INFO) : SUBALIGN(4) { *game_13AE20.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_13bb20_float_constants.md. */
    .game_rodata_13bb20 0x800A2D50 (INFO) : SUBALIGN(4) { *game_13BB20.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_13f9d0_float_constants.md. */
    .game_rodata_13f9d0_0 0x800A2F50 (INFO) : SUBALIGN(4) { *game_13F9D0.o(.rodata.13f9d0_0) }
    .game_rodata_13f9d0_8 0x800A2F60 (INFO) : SUBALIGN(4) { *game_13F9D0.o(.rodata.13f9d0_8) }
    /* Tables read by game_1483E0, then constants: docs/evidence/data-layout/game_142560_float_constants.md. */
    .game_rodata_142560 0x800A2F70 (INFO) : SUBALIGN(4) { *game_142560.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_142a70_float_constants.md. */
    .game_rodata_142a70 0x800A2F98 (INFO) : SUBALIGN(4) { *game_142A70.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_143870_float_constants.md. */
    .game_rodata_143870 0x800A2FB0 (INFO) : SUBALIGN(4) { *game_143870.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_156160_float_constants.md. */
    .game_rodata_156160 0x800A35D0 (INFO) : SUBALIGN(4) { *game_156160.o(.rodata) }
    .game_rodata_156d70 0x800A3610 (INFO) : SUBALIGN(4) { *game_156D70.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1570e0_float_constants.md. */
    .game_rodata_1570e0 0x800A3620 (INFO) : SUBALIGN(4) { *game_1570E0.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_157840_float_constant.md. */
    .game_rodata_157840 0x800A3650 (INFO) : SUBALIGN(4) { *game_157840.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_159940_float_constants.md. */
    .game_rodata_159940 0x800A36A0 (INFO) : SUBALIGN(4) { *game_159940.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_15aba0_float_constants.md. */
    .game_rodata_15aba0 0x800A36F0 (INFO) : SUBALIGN(4) { *game_15ABA0.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1f3780_float_constants.md. */
    .game_rodata_1f3780 0x800AAB00 (INFO) : SUBALIGN(4) { *game_1F3780.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1eb6c0_float_constants.md. */
    .game_rodata_1eb6c0 0x800AA89C (INFO) : SUBALIGN(4) { *game_1EB6C0.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1ed0f0_float_constant.md. */
    .game_rodata_1ed0f0 0x800AA930 (INFO) : SUBALIGN(4) { *game_1ED0F0.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_135d00_float_constants.md. */
    .game_rodata_135d00 0x800A2470 (INFO) : SUBALIGN(4)
    {
        *game_135D00.o(.rodata)
    }
    /* ROM-verified tables and constants: docs/evidence/data-layout/game_1368c0_float_constants.md. */
    .game_rodata_1368c0 0x800A24B0 (INFO) : SUBALIGN(4)
    {
        *game_1368C0.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_ee710_float_constants.md. */
    .game_rodata_ee710 0x800A01D0 (INFO) : SUBALIGN(4)
    {
        *game_EE710.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_eeb70_float_constants.md. */
    .game_rodata_eeb70 0x800A01F0 (INFO) : SUBALIGN(4)
    {
        *game_EEB70.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_476d0_float_constants.md. */
    .game_rodata_476d0 0x800968E0 (INFO) : SUBALIGN(4)
    {
        *view_render_setup.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_487d0_float_constants.md. */
    .game_rodata_487d0 0x80096910 (INFO) : SUBALIGN(4)
    {
        *view_light_direction.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_ddf10_float_constants.md. */
    .game_rodata_ddf10 0x8009F860 (INFO) : SUBALIGN(4) { *game_DDF10.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_e35c0_float_constants.md. */
    .game_rodata_e35c0 0x8009FCBC (INFO) : SUBALIGN(4)
    {
        *game_E35C0.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_fc5f0_float_constants.md. */
    .game_rodata_fc5f0 0x800A0840 (INFO) : SUBALIGN(4)
    {
        *game_FC5F0.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_fc9e0_float_constants.md. */
    .game_rodata_fc9e0 0x800A0860 (INFO) : SUBALIGN(4)
    {
        *game_FC9E0.o(.rodata)
    }
    /* Five switch targets: docs/evidence/data-layout/game_1a6360_jump_table.md. */
    .game_rodata_1a6360 0x800A71F0 (INFO) : SUBALIGN(4) { *game_1A6360.o(.rodata) }
    /* ROM-verified table and constant: docs/evidence/data-layout/game_1a7260_literal_pool.md. */
    .game_rodata_1a7260 0x800A7210 (INFO) : SUBALIGN(4)
    {
        *game_1A7260.o(.rodata)
    }
    /* ROM-verified table and constants: docs/evidence/data-layout/game_ffba0_literal_pool.md. */
    .game_rodata_ffba0 0x800A0990 (INFO) : SUBALIGN(4)
    {
        *game_FFBA0.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_100810_float_constants.md. */
    .game_rodata_100810 0x800A09C0 (INFO) : SUBALIGN(4) { *game_100810.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1028f0_float_constants.md. */
    .game_rodata_1028f0 0x800A0A30 (INFO) : SUBALIGN(4) { *game_1028F0.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1cc440_float_constant.md. */
    .game_rodata_1cc440 0x800A8CE0 (INFO) : SUBALIGN(4) { *game_1CC440.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_177b50_float_constants.md
       and docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_177b50 0x800A57B0 (INFO) : SUBALIGN(4) { *game_177B50.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_12b7d0_float_constants.md. */
    .game_rodata_12b7d0 0x800A1FB0 (INFO) : SUBALIGN(4) { *game_12B7D0.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_12bd10_float_constants.md. */
    .game_rodata_12bd10 0x800A2000 (INFO) : SUBALIGN(4) { *game_12BD10.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_c2350_float_constants.md. */
    .game_rodata_c2350 0x8009DEB0 (INFO) : SUBALIGN(4)
    {
        *game_C2350.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_dc6b0_float_constants.md. */
    .game_rodata_dc6b0 0x8009F790 (INFO) : SUBALIGN(4) { *game_DC6B0.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_97aa0_float_constants.md. */
    .game_rodata_97aa0 0x80099A10 (INFO) : SUBALIGN(4)
    {
        *game_97AA0.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_de5a0_float_constants.md. */
    .game_rodata_de5a0 0x8009F8A0 (INFO) : SUBALIGN(4)
    {
        *game_DE5A0.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_df2d0_float_constants.md. */
    .game_rodata_df2d0 0x8009F8E0 (INFO) : SUBALIGN(4) { *game_DF2D0.o(.rodata) }
    /* ROM-verified id tables and constants: docs/evidence/data-layout/effects_pipeexplode_rodata.md. */
    .game_rodata_pipeexplode 0x8009F920 (INFO) : SUBALIGN(4) { *pipeexplode.o(.rodata) }
    /* Table and literals: docs/evidence/data-layout/game_rodata_tables.md. */
    .game_rodata_e0f60 0x8009FBC0 (INFO) : SUBALIGN(4) { *game_E0F60.o(.rodata) }
    /* ROM-verified constants and condition switch: docs/evidence/data-layout/game_a28b0_float_constants.md. */
    .game_rodata_a28b0 0x8009A120 (INFO) : SUBALIGN(4) { *game_A28B0.o(.rodata) }
    /* ROM-verified tables and constants: docs/evidence/data-layout/game_3df10_spawn_constants.md. */
    .game_rodata_3df10 0x80096450 (INFO) : SUBALIGN(4) { *level_init_lab.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_3e890_float_constants.md. */
    .game_rodata_3e890 0x800964C0 (INFO) : SUBALIGN(4) { *level_init_throne_room.o(.rodata) }
    /* ROM-verified constant: docs/evidence/data-layout/game_3f820_float_constant.md. */
    .game_rodata_3f820_0 0x80096560 (INFO) : SUBALIGN(4) { *projection_footsteps_and_sparks.o(.rodata.3f820_0) }
    .game_rodata_3f820_4 0x80096570 (INFO) : SUBALIGN(4) { *projection_footsteps_and_sparks.o(.rodata.3f820_4) }
    /* ROM-verified constants and func_150130B4 tables/switch table: docs/evidence/data-layout/game_40490_float_constants.md. */
    .game_rodata_40490 0x80096580 (INFO) : SUBALIGN(4) { *zone_effect_setup.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_1f2730 0x800AAA90 (INFO) : SUBALIGN(4) { *game_1F2730.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1e9a30_float_constants.md. */
    .game_rodata_1e9a30 0x800AA848 (INFO) : SUBALIGN(4) { *game_1E9A30.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_49d30_float_constants.md
       and docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_49d30 0x800969C0 (INFO) : SUBALIGN(4) { *game_49D30.o(.rodata) }
    /* Camera switch table and constants: docs/evidence/data-layout/game_197f20_float_constants.md. */
    .game_rodata_197f20 0x800A6CD8 (INFO) : SUBALIGN(4) { *game_197F20.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_f44d0_float_constants.md. */
    .game_rodata_f44d0 0x800A0490 (INFO) : SUBALIGN(4)
    {
        *game_F44D0.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_f52b0_float_constants.md. */
    .game_rodata_f52b0 0x800A04E0 (INFO) : SUBALIGN(4) { *game_F52B0.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_f5d80_float_constants.md. */
    .game_rodata_f5d80 0x800A0500 (INFO) : SUBALIGN(4) { *game_F5D80.o(.rodata) }
    /* ROM-verified tables and constants: docs/evidence/data-layout/game_127060_float_constants.md. The 0x30 bytes
       between the two pieces are game_data_800A1D30.o's. */
    .game_rodata_127060_0 0x800A1CC0 (INFO) : SUBALIGN(4) { *game_127060.o(.rodata.127060_0) }
    .game_rodata_127060_70 0x800A1D60 (INFO) : SUBALIGN(4) { *game_127060.o(.rodata.127060_70) }
    /* ROM-verified tables and constants: docs/evidence/data-layout/game_128d70_rodata.md. */
    .game_rodata_128d70 0x800A1DD0 (INFO) : SUBALIGN(4) { *game_128D70.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_68c70_float_constants.md. */
    .game_rodata_68c70 0x800986F0 (INFO) : SUBALIGN(4) { *game_68C70.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_6b320_float_constants.md. */
    .game_rodata_6b320 0x80098890 (INFO) : SUBALIGN(4) { *game_6B320.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_124920_float_constants.md. */
    .game_rodata_124920 0x800A1BC0 (INFO) : SUBALIGN(4) { *game_124920.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_125a50_float_constants.md. */
    .game_rodata_125a50 0x800A1C60 (INFO) : SUBALIGN(4) { *game_125A50.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1ef500_float_constants.md. */
    .game_rodata_1ef500 0x800AA9D0 (INFO) : SUBALIGN(4) { *game_1EF500.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_e8c10_float_constants.md. */
    /* ROM-verified constant: docs/evidence/data-layout/game_19a8b0_float_constant.md. */
    .game_rodata_19a8b0 0x800A6E00 (INFO) : SUBALIGN(4) { *game_19A8B0.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_19e040_float_constants.md. */
    .game_rodata_19e040 0x800A6E90 (INFO) : SUBALIGN(4)
    {
        *game_19E040.o(.rodata)
    }
    /* 81-entry combine switch table: docs/evidence/data-layout/game_19f150_jump_table.md. */
    .game_rodata_19f150 0x800A6FD0 (INFO) : SUBALIGN(4) { *game_19F150.o(.rodata) }
    /* Camera clamp, letterbox and fade literals: docs/evidence/data-layout/game_1ac2f0_float_constants.md. */
    .game_rodata_1ac2f0 0x800A7260 (INFO) : SUBALIGN(4) { *game_1AC2F0.o(.rodata) }
    /* Camera turn literals: docs/evidence/data-layout/game_14d110_float_constants.md. */
    .game_rodata_14d110 0x800A3380 (INFO) : SUBALIGN(4) { *game_14D110.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_14ee80_float_constants.md. */
    .game_rodata_14ee80_0 0x800A3420 (INFO) : SUBALIGN(4) { *game_14EE80.o(.rodata.14ee80_0) }
    .game_rodata_14ee80_8 0x800A3430 (INFO) : SUBALIGN(4) { *game_14EE80.o(.rodata.14ee80_8) }
    /* Animation switch and three float literals. See docs/evidence/data-layout/game_ac030_float_constant.md. */
    .game_rodata_ac030 0x8009B8B0 (INFO) : SUBALIGN(4) { *game_AC030.o(.rodata) }
    /* Actor update loop and fall-state literals: docs/evidence/data-layout/game_77be0_float_constants.md. */
    .game_rodata_77be0 0x80099140 (INFO) : SUBALIGN(4) { *game_77BE0.o(.rodata) }
    /* Player actor update, tilt and drift literals: docs/evidence/data-layout/game_79f10_float_constants.md. */
    .game_rodata_79f10 0x80099204 (INFO) : SUBALIGN(4) { *game_79F10.o(.rodata) }
    /* ROM-verified constant: docs/evidence/data-layout/game_1b5370_float_constant.md. */
    .game_rodata_1b5370 0x800A7390 (INFO) : SUBALIGN(4)
    {
        *game_1B5370.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_1b81d0_float_constants.md. */
    .game_rodata_1b81d0 0x800A73D0 (INFO) : SUBALIGN(4)
    {
        *game_1B81D0.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_fa360_float_constants.md. */
    .game_rodata_fa360 0x800A0710 (INFO) : SUBALIGN(4)
    {
        *game_FA360.o(.rodata)
    }
    /* Literals: docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_fb060 0x800A07B0 (INFO) : SUBALIGN(4) { *game_FB060.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_fb600_float_constant.md. */
    .game_rodata_fb600 0x800A07F0 (INFO) : SUBALIGN(4) { *game_FB600.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_123d40_float_constants.md. */
    .game_rodata_123d40 0x800A1B70 (INFO) : SUBALIGN(4)
    {
        *game_123D40.o(.rodata)
    }
    /* Spawn scale literal: docs/evidence/data-layout/game_124260_float_constant.md. */
    .game_rodata_124260 0x800A1BB0 (INFO) : SUBALIGN(4) { *game_124260.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1dbd40_float_constants.md. */
    .game_rodata_1dbd40 0x800A9D84 (INFO) : SUBALIGN(4)
    {
        *game_1DBD40.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_1dc150_float_constants.md. */
    .game_rodata_1dc150 0x800A9DA8 (INFO) : SUBALIGN(4) { *game_1DC150.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_200930_float_constants.md. */
    .game_rodata_200930 0x800AB170 (INFO) : SUBALIGN(4) { *game_200930.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_12ccf0_float_constants.md. */
    .game_rodata_12ccf0 0x800A2130 (INFO) : SUBALIGN(4)
    {
        *game_12CCF0.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_11d030_float_constants.md. */
    .game_rodata_11d030 0x800A1824 (INFO) : SUBALIGN(4)
    {
        *game_11D030.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_131f30_float_constants.md. */
    .game_rodata_131f30 0x800A2380 (INFO) : SUBALIGN(4) { *game_131F30.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1865d0_float_constants.md. */
    .game_rodata_1865d0 0x800A63A4 (INFO) : SUBALIGN(4) { *game_1865D0.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_17caf0_float_constants.md. */
    .game_rodata_17caf0 0x800A5FE0 (INFO) : SUBALIGN(4) { *game_17CAF0.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_183640_float_constants.md. */
    .game_rodata_183640 0x800A6040 (INFO) : SUBALIGN(4) { *game_183640.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_83300_float_constants.md;
     * actor_start_action_phase kind switch: docs/evidence/data-layout/game_83300_jump_table.md. */
    .game_rodata_83300 0x80099420 (INFO) : SUBALIGN(4) { *game_83300.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1ce2f0_float_constants.md. */
    .game_rodata_1ce2f0 0x800A8D20 (INFO) : SUBALIGN(4) { *game_1CE2F0.o(.rodata) }
    /* ROM-verified constant: docs/evidence/data-layout/game_1d0840_float_constant.md. */
    .game_rodata_1d0840 0x800A8D50 (INFO) : SUBALIGN(4) { *game_1D0840.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1d2b10_float_constants.md. */
    .game_rodata_1d2b10 0x800A8D80 (INFO) : SUBALIGN(4) { *game_1D2B10.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1d3ab0_float_constants.md. */
    .game_rodata_1d3ab0 0x800A8DA0 (INFO) : SUBALIGN(4)
    {
        *game_1D3AB0.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_1bb950_float_constants.md. */
    .game_rodata_1bb950 0x800A7B60 (INFO) : SUBALIGN(4) { *game_1BB950.o(.rodata) }
    /* Reviewed tables: docs/evidence/data-layout/game_1bc650_jump_tables.md. */
    .game_rodata_1bc650 0x800A7B68 (INFO) : SUBALIGN(4) { *game_1BC650.o(.rodata) }
    .game_rodata_61950 0x80097D1C (INFO) : SUBALIGN(4)
    {
        *game_61950.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_61d10_float_constants.md. */
    .game_rodata_61d10 0x80097D40 (INFO) : SUBALIGN(4) { *game_61D10.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_623d0_float_constants.md. */
    .game_rodata_623d0 0x80097D70 (INFO) : SUBALIGN(4) { *game_623D0.o(.rodata) }
    /* display_list_check_commands and func_15040A78 switch tables: docs/evidence/data-layout/game_6d800_jump_table.md. */
    .game_rodata_6d800 0x80098960 (INFO) : SUBALIGN(4) { *game_6D800.o(.rodata) }
    /* Two glyph switches and constants: docs/evidence/data-layout/game_6ea90_glyph_rodata.md. */
    .game_rodata_6ea90 0x80098AB0 (INFO) : SUBALIGN(4)
    {
        *game_6EA90.o(.rodata)
    }
    /* ROM-verified floating constants used by the recovered effect helpers. */
    .game_rodata_1dc720 0x800A9DCC (INFO) : SUBALIGN(4)
    {
        *game_1DC720.o(.rodata)
    }
    .game_rodata_1e2490 0x800AA3E0 (INFO) : SUBALIGN(4)
    {
        *game_1E2490.o(.rodata)
    }
    .game_rodata_1e2180 0x800AA3D0 (INFO) : SUBALIGN(4)
    {
        *game_1E2180.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_1e26f0_float_constants.md. */
    .game_rodata_1e26f0 0x800AA400 (INFO) : SUBALIGN(4) { *game_1E26F0.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1e34c0_float_constants.md. */
    .game_rodata_1e34c0 0x800AA450 (INFO) : SUBALIGN(4) { *game_1E34C0.o(.rodata) }
    .game_rodata_75c90 0x80098E00 (INFO) : SUBALIGN(4)
    {
        *game_75C90.o(.rodata)
    }

    /* Two empty strings, 51-entry format switch table, then hud_draw_queued_layouts's 30000.0f literal. */
    .game_rodata_70200 0x80098B90 (INFO) : SUBALIGN(4)
    {
        *game_70200.o(.rodata)
    }
    /* Reviewed automation tables: docs/evidence/data-layout/automation_jump_tables.md. */
    .game_rodata_433f0 0x800966C0 (INFO) : SUBALIGN(4) { *multiplayer_view_layouts.o(.rodata) }
    /* func_150169A0 stage and player-kind switch tables and scales: docs/evidence/data-layout/game_43d00_jump_tables.md. */
    .game_rodata_43d00 0x80096760 (INFO) : SUBALIGN(4) { *spawn_data.o(.rodata) }
    /* func_1502460C and func_150265CC constants and switch tables: docs/evidence/data-layout/game_50d80_command_tables.md. */
    .game_rodata_50d80 0x80096A20 (INFO) : SUBALIGN(4) { *game_50D80.o(.rodata) }
    .game_rodata_58f80 0x80096DE0 (INFO) : SUBALIGN(4) { *game_58F80.o(.rodata) }
    /* shot_cast_ray literal, then func_15081E78 table and literal: docs/evidence/data-layout/automation_jump_tables.md. */
    .game_rodata_aeb40_0 0x8009CBE0 (INFO) : SUBALIGN(4) { *game_AEB40.o(.rodata.aeb40_0) }
    .game_rodata_aeb40_4 0x8009CBE4 (INFO) : SUBALIGN(4) { *game_AEB40.o(.rodata.aeb40_4) }
    .game_rodata_aeb40_48 0x8009CC28 (INFO) : SUBALIGN(4) { *game_AEB40.o(.rodata.aeb40_48) }
    .game_rodata_aeb40_4c 0x8009CC30 (INFO) : SUBALIGN(4) { *game_AEB40.o(.rodata.aeb40_4c) }
    .game_rodata_aeb40_5c 0x8009CC40 (INFO) : SUBALIGN(4) { *game_AEB40.o(.rodata.aeb40_5c) }
    .game_rodata_aeb40_170 0x8009CD54 (INFO) : SUBALIGN(4) { *game_AEB40.o(.rodata.aeb40_170) }
    .game_rodata_b4080_4 0x8009D9E0 (INFO) : SUBALIGN(4) { *game_B4080.o(.rodata.b4080_4) }
    .game_rodata_b4080_10 0x8009D9F0 (INFO) : SUBALIGN(4) { *game_B4080.o(.rodata.b4080_10) }
    .game_rodata_b4080_20 0x8009DA00 (INFO) : SUBALIGN(4) { *game_B4080.o(.rodata.b4080_20) }
    .game_rodata_b4080_0 0x8009DA20 (INFO) : SUBALIGN(4) { *game_B4080.o(.rodata.b4080_0) }
    .game_rodata_b4080_40 0x8009DA24 (INFO) : SUBALIGN(4) { *game_B4080.o(.rodata.b4080_40) }
    .game_rodata_b4080_60 0x8009DA44 (INFO) : SUBALIGN(4) { *game_B4080.o(.rodata.b4080_60) }
    .game_rodata_b4080_78 0x8009DA5C (INFO) : SUBALIGN(4) { *game_B4080.o(.rodata.b4080_78) }
    .game_rodata_b4080_7c 0x8009DA60 (INFO) : SUBALIGN(4) { *game_B4080.o(.rodata.b4080_7c) }
    .game_rodata_b4080_84 0x8009DA68 (INFO) : SUBALIGN(4) { *game_B4080.o(.rodata.b4080_84) }
    .game_rodata_b4080_88 0x8009DA6C (INFO) : SUBALIGN(4) { *game_B4080.o(.rodata.b4080_88) }
    .game_rodata_b4080_ac 0x8009DA90 (INFO) : SUBALIGN(4) { *game_B4080.o(.rodata.b4080_ac) }
    .game_rodata_b4080_b0 0x8009DA94 (INFO) : SUBALIGN(4) { *game_B4080.o(.rodata.b4080_b0) }
    .game_rodata_b4080_1ac 0x8009DB90 (INFO) : SUBALIGN(4) { *game_B4080.o(.rodata.b4080_1ac) }
    .game_rodata_16ee20_0 0x800A5200 (INFO) : SUBALIGN(4) { *game_16EE20.o(.rodata.16ee20_0) }
    .game_rodata_16ee20_18 0x800A5480 (INFO) : SUBALIGN(4) { *game_16EE20.o(.rodata.16ee20_18) }
    .game_rodata_16ee20_1bc 0x800A5218 (INFO) : SUBALIGN(4) { *game_16EE20.o(.rodata.16ee20_1bc) }
    .game_rodata_16ee20_270 0x800A52CC (INFO) : SUBALIGN(4) { *game_16EE20.o(.rodata.16ee20_270) }
    .game_rodata_16ee20_3d4 0x800A5430 (INFO) : SUBALIGN(4) { *game_16EE20.o(.rodata.16ee20_3d4) }
    .game_rodata_16ee20_414 0x800A5470 (INFO) : SUBALIGN(4) { *game_16EE20.o(.rodata.16ee20_414) }
    .game_rodata_16ee20_41c 0x800A5624 (INFO) : SUBALIGN(4) { *game_16EE20.o(.rodata.16ee20_41c) }
    /* texture_get_image table: docs/evidence/data-layout/automation_jump_tables.md. */
    .game_rodata_16ee20_424 0x800A562C (INFO) : SUBALIGN(4) { *game_16EE20.o(.rodata.16ee20_424) }
    .game_rodata_16ee20_43c 0x800A5644 (INFO) : SUBALIGN(4) { *game_16EE20.o(.rodata.16ee20_43c) }
    .game_rodata_16ee20_440 0x800A5648 (INFO) : SUBALIGN(4) { *game_16EE20.o(.rodata.16ee20_440) }
    .game_rodata_16ee20_454 0x800A565C (INFO) : SUBALIGN(4) { *game_16EE20.o(.rodata.16ee20_454) }
    /* Literals of zone_get_area to vector_is_in_world: docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_16ee20_48c 0x800A5694 (INFO) : SUBALIGN(4) { *game_16EE20.o(.rodata.16ee20_48c) }
    .game_rodata_1c1150 0x800A8210 (INFO) : SUBALIGN(4) { *game_1C1150.o(.rodata) }
    /* func_15194408 table and literals: docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    /* func_15194FF4 switch tables: docs/evidence/data-layout/game_1c1150_jump_tables.md. */
    /* func_151951E0 literal: docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    /* Reviewed manual switch tables: docs/evidence/data-layout/manual_batch_jump_tables.md. */
    /* save_process_request switch tables: docs/evidence/data-layout/game_48fd0_jump_tables.md. */
    .game_rodata_48fd0 0x80096960 (INFO) : SUBALIGN(4) { *controller_rumble_and_saves.o(.rodata) }
    .game_rodata_49be0 0x800969A0 (INFO) : SUBALIGN(4) { *level_change_request.o(.rodata) }
    .game_rodata_cd860 0x8009F550 (INFO) : SUBALIGN(4) { *game_CD860.o(.rodata) }
    /* Four constants and three switch tables: docs/evidence/data-layout/game_cde80_float_constant.md. */
    .game_rodata_cde80 0x8009F5A0 (INFO) : SUBALIGN(4) { *game_CDE80.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_bc510_float_constants.md. */
    .game_rodata_bc510 0x8009DC90 (INFO) : SUBALIGN(4) { *game_BC510.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_c1d70 0x8009DEA0 (INFO) : SUBALIGN(4) { *game_C1D70.o(.rodata) }
    /* ROM-verified constant: docs/evidence/data-layout/game_1ec390_float_constant.md. */
    .game_rodata_1ec390 0x800AA8E4 (INFO) : SUBALIGN(4) { *game_1EC390.o(.rodata) }
    /* game_179F30 switch tables, setup literals and switch table:
     * docs/evidence/data-layout/game_179f30_jump_tables.md and
     * docs/evidence/data-layout/game_179f30_float_constants.md. */
    .game_rodata_179f30 0x800A58A0 (INFO) : SUBALIGN(4) { *game_179F30.o(.rodata) }
    /* Recovered blocked switches: docs/evidence/data-layout/blocked_switch_jump_tables.md. */
    .game_rodata_5d2c0 0x80096F40 (INFO) : SUBALIGN(4) { *game_5D2C0.o(.rodata) }
    /* Literal pool before the table: docs/evidence/data-layout/game_1bf090_literal_pool.md. */
    .game_rodata_1bf090 0x800A8030 (INFO) : SUBALIGN(4) { *game_1BF090.o(.rodata) }
    /* Five switch targets after the 1BF090 table: docs/evidence/data-layout/game_1bfcb0_jump_table.md. */
    .game_rodata_1bfcb0 0x800A8160 (INFO) : SUBALIGN(4) { *game_1BFCB0.o(.rodata) }
    /* Emitter literals: docs/evidence/data-layout/game_1bfdd0_float_constants.md. */
    .game_rodata_1bfdd0 0x800A8180 (INFO) : SUBALIGN(4) { *game_1BFDD0.o(.rodata) }
    /* Smoke packet literals: docs/evidence/data-layout/game_1c0b10_float_constants.md. */
    .game_rodata_1c0b10 0x800A81C0 (INFO) : SUBALIGN(4) { *game_1C0B10.o(.rodata) }
    /* Three switch tables and one literal: docs/evidence/data-layout/game_a9820_jump_tables.md. */
    .game_rodata_a9820 0x8009B4A0 (INFO) : SUBALIGN(4) { *game_A9820.o(.rodata) }
    /* Four switches and two literals: docs/evidence/data-layout/game_a9d90_jump_table.md. */
    .game_rodata_a9d90 0x8009B690 (INFO) : SUBALIGN(4) { *game_A9D90.o(.rodata) }
    /* Eighteen switch targets: docs/evidence/data-layout/game_1ba670_jump_table.md. */
    .game_rodata_1ba670 0x800A7B14 (INFO) : SUBALIGN(4) { *game_1BA670.o(.rodata) }
    /* One vector and six switch targets: docs/evidence/data-layout/game_11f780_jump_table.md. */
    .game_rodata_11f780 0x800A1920 (INFO) : SUBALIGN(4) { *game_11F780.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_11ff10_float_constants.md. */
    .game_rodata_11ff10 0x800A1950 (INFO) : SUBALIGN(4) { *game_11FF10.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_121a20_float_constants.md. */
    .game_rodata_121a20 0x800A19F0 (INFO) : SUBALIGN(4) { *game_121A20.o(.rodata) }
    /* Nested light switches: docs/evidence/data-layout/effects_light_jump_tables.md. */
    .game_rodata_light 0x800A6690 (INFO) : SUBALIGN(4) { *light.o(.rodata) }
    /* Nine switch targets: docs/evidence/data-layout/game_1b8f40_jump_table.md. */
    .game_rodata_1b8f40 0x800A7410 (INFO) : SUBALIGN(4) { *game_1B8F40.o(.rodata) }
    /* Trail emitter scale literal: docs/evidence/data-layout/game_1b9210_float_constant.md. */
    .game_rodata_1b9210 0x800A7440 (INFO) : SUBALIGN(4) { *game_1B9210.o(.rodata) }
    /* Ring burst literals: docs/evidence/data-layout/game_1ba1d0_float_constants.md. */
    .game_rodata_1ba1d0 0x800A7450 (INFO) : SUBALIGN(4) { *game_1BA1D0.o(.rodata) }
    /* Fifty-two, forty and forty-two switch targets: docs/evidence/data-layout/game_ca630_jump_table.md. */
    .game_rodata_ca630 0x8009F0D0 (INFO) : SUBALIGN(4) { *game_CA630.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_e3c90_float_constants.md. */
    .game_rodata_e3c90 0x8009FCF0 (INFO) : SUBALIGN(4) { *game_E3C90.o(.rodata) }
    /* Ten switch targets: docs/evidence/data-layout/game_e4070_jump_table.md. */
    .game_rodata_e4070 0x8009FD00 (INFO) : SUBALIGN(4) { *game_E4070.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_12dab0_float_constants.md. */
    .game_rodata_12dab0 0x800A2250 (INFO) : SUBALIGN(4) { *game_12DAB0.o(.rodata) }
    /* ROM-verified constant: docs/evidence/data-layout/game_12e540_float_constant.md. */
    .game_rodata_12e540 0x800A2288 (INFO) : SUBALIGN(4) { *game_12E540.o(.rodata) }
    /* Literals and forty-one switch targets: docs/evidence/data-layout/game_12f400_jump_table.md. */
    .game_rodata_12f400 0x800A228C (INFO) : SUBALIGN(4) { *game_12F400.o(.rodata) }
    /* Eleven literals and thirty switch targets: docs/evidence/data-layout/game_15bd90_jump_table.md. */
    .game_rodata_15bd90 0x800A3740 (INFO) : SUBALIGN(4) { *game_15BD90.o(.rodata) }
    /* One literal and two adjacent switches: docs/evidence/data-layout/game_15d730_jump_tables.md. */
    .game_rodata_15d730 0x800A37F0 (INFO) : SUBALIGN(4) { *game_15D730.o(.rodata) }
    /* Actor command dispatcher: docs/evidence/data-layout/game_61490_jump_table.md. */
    .game_rodata_61490 0x80097C80 (INFO) : SUBALIGN(4) { *game_61490.o(.rodata) }
    /* Explosion and particle scale literals: docs/evidence/data-layout/game_10c170_float_constants.md. */
    .game_rodata_10c170 0x800A0D60 (INFO) : SUBALIGN(4) { *game_10C170.o(.rodata) }
    /* Range limits: docs/evidence/data-layout/game_b3020_float_constants.md. */
    .game_rodata_b3020 0x8009D9C0 (INFO) : SUBALIGN(4) { *game_B3020.o(.rodata) }
    /* Format string and two query switches: docs/evidence/data-layout/game_cb3d0_jump_tables.md. */
    .game_rodata_cb3d0 0x8009F300 (INFO) : SUBALIGN(4) { *game_CB3D0.o(.rodata) }
    /* Seven mode targets: docs/evidence/data-layout/game_cbbe0_jump_table.md. */
    .game_rodata_cbbe0 0x8009F3D0 (INFO) : SUBALIGN(4) { *game_CBBE0.o(.rodata) }
    /* Nineteen command and seventeen query targets: docs/evidence/data-layout/game_cbdb0_jump_table.md. */
    .game_rodata_cbdb0 0x8009F3F0 (INFO) : SUBALIGN(4) { *game_CBDB0.o(.rodata) }
    /* Five sound-command targets: docs/evidence/data-layout/game_cc4a0_jump_table.md. */
    .game_rodata_cc4a0 0x8009F480 (INFO) : SUBALIGN(4) { *game_CC4A0.o(.rodata) }
    /* Format string and 23 + 20 switch targets: docs/evidence/data-layout/game_ccd00_jump_table.md. */
    .game_rodata_ccd00 0x8009F4A0 (INFO) : SUBALIGN(4) { *game_CCD00.o(.rodata) }
    /* Two switch tables and one constant: docs/evidence/data-layout/game_c3e20_jump_table.md. */
    .game_rodata_c3e20 0x8009DED0 (INFO) : SUBALIGN(4) { *game_C3E20.o(.rodata) }
    /* Command switch tables and constants: docs/evidence/data-layout/game_c4dc0_jump_tables.md. */
    .game_rodata_c4dc0 0x8009DF50 (INFO) : SUBALIGN(4) { *game_C4DC0.o(.rodata) }
    /* Pending actor actions: docs/evidence/data-layout/game_90840_jump_table.md; the func_150642AC and
     * func_15065A5C switch tables and the constants: docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_90840 0x800996A0 (INFO) : SUBALIGN(4) { *game_90840.o(.rodata) }
    /* Hatch switch and its literal, flame literals: docs/evidence/data-layout/game_rodata_literal_sub_pools.md;
     * sound-event switch: docs/evidence/data-layout/game_1483e0_jump_table.md. */
    .game_rodata_1483e0 0x800A3188 (INFO) : SUBALIGN(4) { *game_1483E0.o(.rodata) }
    /* Door-trigger level switch: docs/evidence/data-layout/game_144c70_jump_table.md. */
    .game_rodata_144c70 0x800A2FDC (INFO) : SUBALIGN(4) { *game_144C70.o(.rodata) }
    /* Mover switch, its literals and 180.0: docs/evidence/data-layout/game_14bc30_jump_table.md. */
    .game_rodata_14bc30_0 0x800A331C (INFO) : SUBALIGN(4) { *game_14BC30.o(.rodata.14bc30_0) }
    .game_rodata_14bc30_38 0x800A3354 (INFO) : SUBALIGN(4) { *game_14BC30.o(.rodata.14bc30_38) }
    .game_rodata_14bc30_50 0x800A3370 (INFO) : SUBALIGN(4) { *game_14BC30.o(.rodata.14bc30_50) }
    /* ROM-verified constants: docs/evidence/data-layout/game_147470_float_constants.md. */
    .game_rodata_147470 0x800A3170 (INFO) : SUBALIGN(4) { *game_147470.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_147c70_float_constants.md. */
    .game_rodata_147c70 0x800A3180 (INFO) : SUBALIGN(4) { *game_147C70.o(.rodata) }
    /* Actor callback dispatcher: docs/evidence/data-layout/game_169510_jump_table.md. */
    .game_rodata_169510 0x800A4AA0 (INFO) : SUBALIGN(4) { *game_169510.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_16dc80_float_constants.md. */
    .game_rodata_16dc80 0x800A51D0 (INFO) : SUBALIGN(4) { *game_16DC80.o(.rodata) }
    /* Slot-type switch and scale constants: docs/evidence/data-layout/game_1b0740_jump_table_constants.md. */
    .game_rodata_1b0740 0x800A72D0 (INFO) : SUBALIGN(4) { *game_1B0740.o(.rodata) }
    /* Shadow projection literals: docs/evidence/data-layout/game_1b1600_float_constants.md. */
    .game_rodata_1b1600 0x800A7350 (INFO) : SUBALIGN(4) { *game_1B1600.o(.rodata) }
    /* Tables, fragment profiles (docs/evidence/data-layout/game_blood_fragment_profiles.md), switch tables
     * (docs/evidence/data-layout/game_blood_jump_tables.md) and literals: one whole section. */
    .game_rodata_blood 0x800A3C30 (INFO) : SUBALIGN(4) { *blood.o(.rodata) }
    /* Two six-entry switch tables: docs/evidence/data-layout/game_c98f0_jump_table.md. */
    .game_rodata_c98f0 0x8009E440 (INFO) : SUBALIGN(4) { *game_C98F0.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_39750_float_constants.md. */
    .game_rodata_39750 0x800960F0 (INFO) : SUBALIGN(4) { *zone_model_and_sprite_spawns.o(.rodata) }
    /* Sixteen ROM-proven entries: docs/evidence/data-layout/game_3ba70_jump_table.md. */
    .game_rodata_3ba70 0x800961D0 (INFO) : SUBALIGN(4) { *level_effect_defaults.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_3c740_float_constants.md. */
    .game_rodata_3c740 0x80096250 (INFO) : SUBALIGN(4) { *level_init_dog_fish.o(.rodata) }
    /* The unit's tables and sixty-six strings (one block), twenty-one constants and fifty-five ROM-proven entries (seven tables): docs/evidence/data-layout/game_20b0d0_jump_table.md. */
    .game_rodata_20b0d0 0x800AB570 (INFO) : SUBALIGN(4) { *game_20B0D0.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_215960_float_constants.md. */
    .game_rodata_215960 0x800ABA90 (INFO) : SUBALIGN(4) { *game_215960.o(.rodata) }
    /* Thirty-five ROM-proven entries: docs/evidence/data-layout/game_138b40_jump_table.md. */
    .game_rodata_138b40 0x800A2C2C (INFO) : SUBALIGN(4) { *game_138B40.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_10e510_float_constants.md. */
    .game_rodata_10e510 0x800A0FE0 (INFO) : SUBALIGN(4) { *game_10E510.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_105fc0_float_constants.md. */
    .game_rodata_105fc0 0x800A0B40 (INFO) : SUBALIGN(4) { *game_105FC0.o(.rodata) }
    /* Beam constants: docs/evidence/data-layout/game_108320_float_constants.md. */
    .game_rodata_108320 0x800A0BE0 (INFO) : SUBALIGN(4) { *game_108320.o(.rodata) }
    /* Switch table and constants: docs/evidence/data-layout/game_109220_rodata.md. */
    .game_rodata_109220 0x800A0C40 (INFO) : SUBALIGN(4) { *game_109220.o(.rodata) }
    /* ROM-verified constant: docs/evidence/data-layout/game_10a350_float_constant.md. */
    .game_rodata_10a350 0x800A0CF4 (INFO) : SUBALIGN(4) { *game_10A350.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_db750_float_constants.md. */
    .game_rodata_db750 0x8009F750 (INFO) : SUBALIGN(4) { *game_DB750.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_dba60_float_constants.md. */
    .game_rodata_dba60 0x8009F760 (INFO) : SUBALIGN(4) { *game_DBA60.o(.rodata) }
    /* ROM-verified constant: docs/evidence/data-layout/game_eb020_float_constant.md. */
    .game_rodata_eb020 0x8009FFF0 (INFO) : SUBALIGN(4) { *game_EB020.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_ec420_float_constants.md. */
    .game_rodata_ec420 0x800A0100 (INFO) : SUBALIGN(4) { *game_EC420.o(.rodata) }
    /* Unit-owned initialized data: docs/evidence/data-layout/game_unit_data.md. */
    .game_rodata_305D0_data 0x80082B20 (INFO) : SUBALIGN(4) { *game_305D0.o(.data) }
    .game_rodata_32F10_data 0x80082B40 (INFO) : SUBALIGN(4) { *level_camera_callbacks.o(.data) }
    .game_rodata_33990_data 0x80082BB0 (INFO) : SUBALIGN(4) { *game_33990.o(.data) }
    .game_rodata_35D20_data 0x80082BD0 (INFO) : SUBALIGN(4) { *effect_reset_callbacks.o(.data) }
    .game_rodata_36680_data 0x80082BE0 (INFO) : SUBALIGN(4) { *zone_lights_and_ground_sprites.o(.data) }
    .game_rodata_3B920_data 0x80082D90 (INFO) : SUBALIGN(4) { *level_effect_setup.o(.data) }
    .game_rodata_40490_data 0x80082E30 (INFO) : SUBALIGN(4) { *zone_effect_setup.o(.data) }
    .game_rodata_42DD0_data 0x80082F80 (INFO) : SUBALIGN(4) { *font_loading.o(.data) }
    .game_rodata_45B80_data 0x80082F90 (INFO) : SUBALIGN(4) { *game_main_loop.o(.data) }
    .game_rodata_48B10_data 0x80084040 (INFO) : SUBALIGN(4) { *actor_vertex_colors.o(.data) }
    .game_rodata_48FD0_data 0x80084060 (INFO) : SUBALIGN(4) { *controller_rumble_and_saves.o(.data) }
    .game_rodata_49D30_data 0x80084070 (INFO) : SUBALIGN(4) { *game_49D30.o(.data) }
    .game_rodata_50D20_data 0x80084100 (INFO) : SUBALIGN(4) { *game_50D20.o(.data) }
    .game_rodata_50D80_data 0x80084110 (INFO) : SUBALIGN(4) { *game_50D80.o(.data) }
    .game_rodata_58F80_data 0x80084160 (INFO) : SUBALIGN(4) { *game_58F80.o(.data) }
    .game_rodata_5D2C0_data 0x800841C0 (INFO) : SUBALIGN(4) { *game_5D2C0.o(.data) }
    .game_rodata_63A20_data 0x80084350 (INFO) : SUBALIGN(4) { *game_63A20.o(.data) }
    .game_rodata_64120_data 0x80084380 (INFO) : SUBALIGN(4) { *game_64120.o(.data) }
    .game_rodata_6A3D0_data 0x80084410 (INFO) : SUBALIGN(4) { *game_6A3D0.o(.data) }
    .game_rodata_6B320_data 0x80084430 (INFO) : SUBALIGN(4) { *game_6B320.o(.data) }
    .game_rodata_6CEA0_data 0x80084480 (INFO) : SUBALIGN(4) { *game_6CEA0.o(.data) }
    .game_rodata_6D800_data 0x800844B0 (INFO) : SUBALIGN(4) { *game_6D800.o(.data) }
    .game_rodata_6E770_data 0x800848D0 (INFO) : SUBALIGN(4) { *game_6E770.o(.data) }
    .game_rodata_6EA90_data 0x80085930 (INFO) : SUBALIGN(4) { *game_6EA90.o(.data) }
    .game_rodata_70200_data 0x800859E0 (INFO) : SUBALIGN(4) { *game_70200.o(.data) }
    .game_rodata_71820_data 0x80085E80 (INFO) : SUBALIGN(4) { *game_71820.o(.data) }
    .game_rodata_75A90_data 0x80085EC0 (INFO) : SUBALIGN(4) { *game_75A90.o(.data) }
    .game_rodata_75FC0_data 0x80085FD0 (INFO) : SUBALIGN(4) { *game_75FC0.o(.data) }
    .game_rodata_770F0_data 0x80085FF0 (INFO) : SUBALIGN(4) { *game_770F0.o(.data) }
    .game_rodata_83300_data 0x800860C0 (INFO) : SUBALIGN(4) { *game_83300.o(.data) }
    .game_rodata_90840_data 0x80086100 (INFO) : SUBALIGN(4) { *game_90840.o(.data) }
    .game_rodata_97F90_data 0x80086110 (INFO) : SUBALIGN(4) { *game_97F90.o(.data) }
    .game_rodata_981E0_data 0x80086150 (INFO) : SUBALIGN(4) { *game_981E0.o(.data) }
    .game_rodata_A28B0_data 0x80086730 (INFO) : SUBALIGN(4) { *game_A28B0.o(.data) }
    .game_rodata_A9D90_data 0x80086B80 (INFO) : SUBALIGN(4) { *game_A9D90.o(.data) }
    .game_rodata_AC030_data 0x80086BA0 (INFO) : SUBALIGN(4) { *game_AC030.o(.data) }
    .game_rodata_AE1D0_data 0x80086C60 (INFO) : SUBALIGN(4) { *game_AE1D0.o(.data) }
    .game_rodata_AEB40_data 0x80086C90 (INFO) : SUBALIGN(4) { *game_AEB40.o(.data) }
    .game_rodata_B21B0_data 0x80087240 (INFO) : SUBALIGN(4) { *game_B21B0.o(.data) }
    .game_rodata_B3020_data 0x80087290 (INFO) : SUBALIGN(4) { *game_B3020.o(.data) }
    .game_rodata_B4080_data 0x800872A0 (INFO) : SUBALIGN(4) { *game_B4080.o(.data) }
    .game_rodata_BC510_data 0x80087390 (INFO) : SUBALIGN(4) { *game_BC510.o(.data) }
    .game_rodata_C2350_data 0x800873D0 (INFO) : SUBALIGN(4) { *game_C2350.o(.data) }
    .game_rodata_D5650_data 0x80088540 (INFO) : SUBALIGN(4) { *game_D5650.o(.data) }
    .game_rodata_DAE50_data 0x800885B0 (INFO) : SUBALIGN(4) { *game_DAE50.o(.data) }
    .game_rodata_DAFA0_data 0x800885C0 (INFO) : SUBALIGN(4) { *game_DAFA0.o(.data) }
    .game_rodata_DBA60_data 0x800886E0 (INFO) : SUBALIGN(4) { *game_DBA60.o(.data) }
    .game_rodata_pipeexplode_data 0x80088700 (INFO) : SUBALIGN(4) { *pipeexplode.o(.data) }
    .game_rodata_E3C90_data 0x80088710 (INFO) : SUBALIGN(4) { *game_E3C90.o(.data) }
    .game_rodata_E8090_data 0x80088750 (INFO) : SUBALIGN(4) { *game_E8090.o(.data) }
    .game_rodata_F2820_data 0x80088760 (INFO) : SUBALIGN(4) { *game_F2820.o(.data) }
    .game_rodata_F3270_data 0x800887D0 (INFO) : SUBALIGN(4) { *game_F3270.o(.data) }
    .game_rodata_F3BA0_data 0x800887E0 (INFO) : SUBALIGN(4) { *game_F3BA0.o(.data) }
    .game_rodata_F4D20_data 0x800887F0 (INFO) : SUBALIGN(4) { *game_F4D20.o(.data) }
    .game_rodata_F52B0_data 0x80088800 (INFO) : SUBALIGN(4) { *game_F52B0.o(.data) }
    .game_rodata_F5800_data 0x80088810 (INFO) : SUBALIGN(4) { *game_F5800.o(.data) }
    .game_rodata_F5D80_data 0x80088820 (INFO) : SUBALIGN(4) { *game_F5D80.o(.data) }
    .game_rodata_FA360_data 0x80088870 (INFO) : SUBALIGN(4) { *game_FA360.o(.data) }
    .game_rodata_FC9E0_data 0x80088890 (INFO) : SUBALIGN(4) { *game_FC9E0.o(.data) }
    .game_rodata_FD1D0_data 0x800888A0 (INFO) : SUBALIGN(4) { *captions.o(.data) }
    .game_rodata_FDD70_data 0x800888C0 (INFO) : SUBALIGN(4) { *game_FDD70.o(.data) }
    .game_rodata_104AE0_data 0x80088900 (INFO) : SUBALIGN(4) { *game_104AE0.o(.data) }
    .game_rodata_108320_data 0x80088910 (INFO) : SUBALIGN(4) { *game_108320.o(.data) }
    .game_rodata_10B7D0_data 0x80088950 (INFO) : SUBALIGN(4) { *game_10B7D0.o(.data) }
    .game_rodata_10C170_data 0x80088960 (INFO) : SUBALIGN(4) { *game_10C170.o(.data) }
    .game_rodata_10ED10_data 0x80088990 (INFO) : SUBALIGN(4) { *game_10ED10.o(.data) }
    .game_rodata_10EF60_data 0x800889E0 (INFO) : SUBALIGN(4) { *game_10EF60.o(.data) }
    .game_rodata_112F90_data 0x80088A00 (INFO) : SUBALIGN(4) { *game_112F90.o(.data) }
    .game_rodata_1136E0_data 0x80088A10 (INFO) : SUBALIGN(4) { *game_1136E0.o(.data) }
    .game_rodata_113D60_data 0x80088A20 (INFO) : SUBALIGN(4) { *game_113D60.o(.data) }
    .game_rodata_118670_data 0x80088A90 (INFO) : SUBALIGN(4) { *game_118670.o(.data) }
    .game_rodata_1188E0_data 0x80088AA0 (INFO) : SUBALIGN(4) { *game_1188E0.o(.data) }
    .game_rodata_1199D0_data 0x80088AD0 (INFO) : SUBALIGN(4) { *game_1199D0.o(.data) }
    .game_rodata_11D830_data 0x80088B00 (INFO) : SUBALIGN(4) { *game_11D830.o(.data) }
    .game_rodata_121A20_data 0x80088B20 (INFO) : SUBALIGN(4) { *game_121A20.o(.data) }
    .game_rodata_122650_data 0x80088B40 (INFO) : SUBALIGN(4) { *game_122650.o(.data) }
    .game_rodata_126BD0_data 0x80088B50 (INFO) : SUBALIGN(4) { *game_126BD0.o(.data) }
    .game_rodata_127060_data 0x80088B60 (INFO) : SUBALIGN(4) { *game_127060.o(.data) }
    .game_rodata_12B250_data 0x80088B80 (INFO) : SUBALIGN(4) { *game_12B250.o(.data) }
    .game_rodata_12B7D0_data 0x80088B90 (INFO) : SUBALIGN(4) { *game_12B7D0.o(.data) }
    .game_rodata_12BD10_data 0x80088BA0 (INFO) : SUBALIGN(4) { *game_12BD10.o(.data) }
    .game_rodata_12CCF0_data 0x80088BB0 (INFO) : SUBALIGN(4) { *game_12CCF0.o(.data) }
    .game_rodata_12D7F0_data 0x80088BC0 (INFO) : SUBALIGN(4) { *game_12D7F0.o(.data) }
    .game_rodata_130240_data 0x80088BD0 (INFO) : SUBALIGN(4) { *game_130240.o(.data) }
    .game_rodata_133190_data 0x80088BE0 (INFO) : SUBALIGN(4) { *game_133190.o(.data) }
    .game_rodata_135D00_data 0x80088C50 (INFO) : SUBALIGN(4) { *game_135D00.o(.data) }
    .game_rodata_1368C0_data 0x80088C60 (INFO) : SUBALIGN(4) { *game_1368C0.o(.data) }
    .game_rodata_13AE20_data 0x800890C0 (INFO) : SUBALIGN(4) { *game_13AE20.o(.data) }
    .game_rodata_13BB20_data 0x80089120 (INFO) : SUBALIGN(4) { *game_13BB20.o(.data) }
    .game_rodata_13D350_data 0x80089130 (INFO) : SUBALIGN(4) { *sky_render.o(.data) }
    .game_rodata_13F9D0_data 0x80089200 (INFO) : SUBALIGN(4) { *game_13F9D0.o(.data) }
    .game_rodata_14F8F0_data 0x800894C0 (INFO) : SUBALIGN(4) { *game_14F8F0.o(.data) }
    .game_rodata_camera_camera_data 0x800894E0 (INFO) : SUBALIGN(4) { *camera_camera.o(.data) }
    .game_rodata_155C90_data 0x800894F0 (INFO) : SUBALIGN(4) { *game_155C90.o(.data) }
    .game_rodata_156160_data 0x80089520 (INFO) : SUBALIGN(4) { *game_156160.o(.data) }
    .game_rodata_156D70_data 0x80089550 (INFO) : SUBALIGN(4) { *game_156D70.o(.data) }
    .game_rodata_1570E0_data 0x80089560 (INFO) : SUBALIGN(4) { *game_1570E0.o(.data) }
    .game_rodata_157840_data 0x80089590 (INFO) : SUBALIGN(4) { *game_157840.o(.data) }
    .game_rodata_15D6E0_data 0x80089670 (INFO) : SUBALIGN(4) { *game_15D6E0.o(.data) }
    .game_rodata_15D730_data 0x80089700 (INFO) : SUBALIGN(4) { *game_15D730.o(.data) }
    .game_rodata_15F680_data 0x800898B0 (INFO) : SUBALIGN(4) { *game_15F680.o(.data) }
    .game_rodata_blood_data 0x80089A20 (INFO) : SUBALIGN(4) { *blood.o(.data) }
    .game_rodata_168A90_data 0x80089BC0 (INFO) : SUBALIGN(4) { *game_168A90.o(.data) }
    .game_rodata_169510_data 0x80089C70 (INFO) : SUBALIGN(4) { *game_169510.o(.data) }
    .game_rodata_16DC80_data 0x80089F90 (INFO) : SUBALIGN(4) { *game_16DC80.o(.data) }
    .game_rodata_16EE20_data 0x8008A080 (INFO) : SUBALIGN(4) { *game_16EE20.o(.data) }
    .game_rodata_174BF0_data 0x8008A1D0 (INFO) : SUBALIGN(4) { *game_174BF0.o(.data) }
    .game_rodata_175250_data 0x8008A3E0 (INFO) : SUBALIGN(4) { *game_175250.o(.data) }
    .game_rodata_1765E0_data 0x8008A470 (INFO) : SUBALIGN(4) { *game_1765E0.o(.data) }
    .game_rodata_1797A0_data 0x8008AA00 (INFO) : SUBALIGN(4) { *game_1797A0.o(.data) }
    .game_rodata_179F30_data 0x8008AA70 (INFO) : SUBALIGN(4) { *game_179F30.o(.data) }
    .game_rodata_17CAF0_data 0x8008AC60 (INFO) : SUBALIGN(4) { *game_17CAF0.o(.data) }
    .game_rodata_182140_data 0x8008AC70 (INFO) : SUBALIGN(4) { *game_182140.o(.data) }
    .game_rodata_182C30_data 0x8008AD30 (INFO) : SUBALIGN(4) { *game_182C30.o(.data) }
    .game_rodata_183640_data 0x8008AD40 (INFO) : SUBALIGN(4) { *game_183640.o(.data) }
    .game_rodata_1844C0_data 0x8008AD60 (INFO) : SUBALIGN(4) { *game_1844C0.o(.data) }
    .game_rodata_1861B0_data 0x8008AFD0 (INFO) : SUBALIGN(4) { *game_1861B0.o(.data) }
    .game_rodata_1865D0_data 0x8008B040 (INFO) : SUBALIGN(4) { *game_1865D0.o(.data) }
    .game_rodata_188F90_data 0x8008B050 (INFO) : SUBALIGN(4) { *game_188F90.o(.data) }
    .game_rodata_1897A0_data 0x8008B080 (INFO) : SUBALIGN(4) { *game_1897A0.o(.data) }
    .game_rodata_18A8F0_data 0x8008B090 (INFO) : SUBALIGN(4) { *game_18A8F0.o(.data) }
    .game_rodata_colourframebuffer_data 0x8008B0D0 (INFO) : SUBALIGN(4) { *colourframebuffer.o(.data) }
    .game_rodata_light_data 0x8008B0F0 (INFO) : SUBALIGN(4) { *light.o(.data) }
    .game_rodata_191C30_data 0x8008B390 (INFO) : SUBALIGN(4) { *game_191C30.o(.data) }
    .game_rodata_193430_data 0x8008B3A0 (INFO) : SUBALIGN(4) { *game_193430.o(.data) }
    .game_rodata_193E50_data 0x8008B3E0 (INFO) : SUBALIGN(4) { *game_193E50.o(.data) }
    .game_rodata_1944C0_data 0x8008B480 (INFO) : SUBALIGN(4) { *game_1944C0.o(.data) }
    .game_rodata_19A8B0_data 0x8008CB70 (INFO) : SUBALIGN(4) { *game_19A8B0.o(.data) }
    .game_rodata_19EDA0_data 0x8008CC20 (INFO) : SUBALIGN(4) { *game_19EDA0.o(.data) }
    .game_rodata_19F150_data 0x8008CC30 (INFO) : SUBALIGN(4) { *game_19F150.o(.data) }
    .game_rodata_1A0790_data 0x8008CC70 (INFO) : SUBALIGN(4) { *game_1A0790.o(.data) }
    .game_rodata_1A1E50_data 0x8008CD00 (INFO) : SUBALIGN(4) { *game_1A1E50.o(.data) }
    .game_rodata_1A7490_data 0x8008CD90 (INFO) : SUBALIGN(4) { *game_1A7490.o(.data) }
    .game_rodata_1A89B0_data 0x8008CEB0 (INFO) : SUBALIGN(4) { *game_1A89B0.o(.data) }
    .game_rodata_1AB530_data 0x8008CFF0 (INFO) : SUBALIGN(4) { *game_1AB530.o(.data) }
    .game_rodata_1AC2F0_data 0x8008D010 (INFO) : SUBALIGN(4) { *game_1AC2F0.o(.data) }
    .game_rodata_1AFC80_data 0x8008D050 (INFO) : SUBALIGN(4) { *game_1AFC80.o(.data) }
    .game_rodata_1B0740_data 0x8008D0B0 (INFO) : SUBALIGN(4) { *game_1B0740.o(.data) }
    .game_rodata_1B1600_data 0x8008D3E0 (INFO) : SUBALIGN(4) { *game_1B1600.o(.data) }
    .game_rodata_1B4A90_data 0x8008D4F0 (INFO) : SUBALIGN(4) { *game_1B4A90.o(.data) }
    .game_rodata_1B5CC0_data 0x8008D580 (INFO) : SUBALIGN(4) { *game_1B5CC0.o(.data) }
    .game_rodata_1B74A0_data 0x8008D5A0 (INFO) : SUBALIGN(4) { *game_1B74A0.o(.data) }
    .game_rodata_1B7870_data 0x8008D5B0 (INFO) : SUBALIGN(4) { *game_1B7870.o(.data) }
    .game_rodata_1B7EC0_data 0x8008D5C0 (INFO) : SUBALIGN(4) { *game_1B7EC0.o(.data) }
    .game_rodata_1B9F30_data 0x8008D5D0 (INFO) : SUBALIGN(4) { *game_1B9F30.o(.data) }
    .game_rodata_1BA670_data 0x8008D5E0 (INFO) : SUBALIGN(4) { *game_1BA670.o(.data) }
    .game_rodata_1BC650_data 0x8008D630 (INFO) : SUBALIGN(4) { *game_1BC650.o(.data) }
    .game_rodata_1BFCB0_data 0x8008F840 (INFO) : SUBALIGN(4) { *game_1BFCB0.o(.data) }
    .game_rodata_characterflamethrower_data 0x8008F870 (INFO) : SUBALIGN(4) { *characterflamethrower.o(.data) }
    .game_rodata_1CDEC0_data 0x8008F8D0 (INFO) : SUBALIGN(4) { *game_1CDEC0.o(.data) }
    .game_rodata_1CE2F0_data 0x8008F8E0 (INFO) : SUBALIGN(4) { *game_1CE2F0.o(.data) }
    .game_rodata_1D2480_data 0x8008F900 (INFO) : SUBALIGN(4) { *game_1D2480.o(.data) }
    .game_rodata_1D4E00_data 0x8008F910 (INFO) : SUBALIGN(4) { *game_1D4E00.o(.data) }
    .game_rodata_1D5FD0_data 0x8008F970 (INFO) : SUBALIGN(4) { *game_1D5FD0.o(.data) }
    .game_rodata_1DEF60_data 0x8008FAD0 (INFO) : SUBALIGN(4) { *game_1DEF60.o(.data) }
    .game_rodata_holtenrope_data 0x8008FAF0 (INFO) : SUBALIGN(4) { *holtenrope.o(.data) }
    .game_rodata_1E26F0_data 0x8008FB80 (INFO) : SUBALIGN(4) { *game_1E26F0.o(.data) }
    .game_rodata_1E37D0_data 0x8008FB90 (INFO) : SUBALIGN(4) { *game_1E37D0.o(.data) }
    .game_rodata_1E73B0_data 0x8008FBA0 (INFO) : SUBALIGN(4) { *game_1E73B0.o(.data) }
    .game_rodata_1EC390_data 0x8008FBC0 (INFO) : SUBALIGN(4) { *game_1EC390.o(.data) }
    .game_rodata_1EF500_data 0x8008FBD0 (INFO) : SUBALIGN(4) { *game_1EF500.o(.data) }
    .game_rodata_effects_sight_data 0x8008FC10 (INFO) : SUBALIGN(4) { *effects_sight.o(.data) }
    .game_rodata_1FC830_data 0x8008FC30 (INFO) : SUBALIGN(4) { *game_1FC830.o(.data) }
    .game_rodata_1FFF60_data 0x8008FC40 (INFO) : SUBALIGN(4) { *game_1FFF60.o(.data) }
    .game_rodata_200930_data 0x8008FC70 (INFO) : SUBALIGN(4) { *game_200930.o(.data) }
    .game_rodata_204660_data 0x8008FCA0 (INFO) : SUBALIGN(4) { *game_204660.o(.data) }
    .game_rodata_205C90_data 0x8008FCC0 (INFO) : SUBALIGN(4) { *rumble_effects.o(.data) }
    .game_rodata_2062D0_data 0x8008FCD0 (INFO) : SUBALIGN(4) { *game_2062D0.o(.data) }
    .game_rodata_20B0D0_data 0x8008FEF0 (INFO) : SUBALIGN(4) { *game_20B0D0.o(.data) }
    .game_rodata_215960_data 0x8008FFC0 (INFO) : SUBALIGN(4) { *game_215960.o(.data) }
    /* Unit-owned initialized data: docs/evidence/data-layout/game_185560_data.md. */
    .game_rodata_185560_data 0x8008ADD0 (INFO) : SUBALIGN(4) { *game_185560.o(.data) }
    /* Float literals of completed units, formerly read through extern symbols:
       docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_3c3d0 0x80096220 (INFO) : SUBALIGN(4) { *level_init_bronto_cavern.o(.rodata) }
    .game_rodata_3f4d0 0x80096530 (INFO) : SUBALIGN(4) { *zone_smoke_vent.o(.rodata) }
    .game_rodata_3f560 0x80096540 (INFO) : SUBALIGN(4) { *switched_light_and_body_drip.o(.rodata) }
    .game_rodata_44c40 0x800968C0 (INFO) : SUBALIGN(4) { *task_and_zone_setup.o(.rodata) }
    /* ROM-verified constant: docs/evidence/data-layout/game_45b80_float_constant.md. */
    .game_rodata_45b80 0x800968D0 (INFO) : SUBALIGN(4) { *game_main_loop.o(.rodata) }
    .game_rodata_63a20 0x80097D80 (INFO) : SUBALIGN(4) { *game_63A20.o(.rodata) }
    .game_rodata_75810 0x80098DD0 (INFO) : SUBALIGN(4) { *game_75810.o(.rodata) }
    .game_rodata_75950 0x80098DE0 (INFO) : SUBALIGN(4) { *game_75950.o(.rodata) }
    .game_rodata_76710 0x80099080 (INFO) : SUBALIGN(4) { *game_76710.o(.rodata) }
    .game_rodata_770f0 0x80099090 (INFO) : SUBALIGN(4) { *game_770F0.o(.rodata) }
    .game_rodata_7f710 0x8009933C (INFO) : SUBALIGN(4) { *game_7F710.o(.rodata) }
    .game_rodata_7fa40 0x80099344 (INFO) : SUBALIGN(4) { *game_7FA40.o(.rodata) }
    /* Switch tables and constants: docs/evidence/data-layout/game_80b80_rodata.md. */
    .game_rodata_80b80 0x80099368 (INFO) : SUBALIGN(4) { *game_80B80.o(.rodata) }
    .game_rodata_bc430 0x8009DC80 (INFO) : SUBALIGN(4) { *game_BC430.o(.rodata) }
    .game_rodata_d0960 0x8009F674 (INFO) : SUBALIGN(4) { *game_D0960.o(.rodata) }
    /* Constants of the maintained assembly files, each in its file's own .rodata:
       docs/evidence/boundaries/game/game_maintained_assembly.md. */
    .game_rodata_d0f20 0x8009F680 (INFO) : SUBALIGN(4) { *game_D0F20.o(.rodata) }
    .game_rodata_d2570 0x8009F690 (INFO) : SUBALIGN(4) { *game_D2570.o(.rodata) }
    .game_rodata_d36c0 0x8009F6A0 (INFO) : SUBALIGN(4) { *game_D36C0.o(.rodata) }
    .game_rodata_d52a0 0x8009F6B0 (INFO) : SUBALIGN(4) { *game_D52A0.o(.rodata) }
    .game_rodata_d5500 0x8009F6C0 (INFO) : SUBALIGN(4) { *game_D5500.o(.rodata) }
    .game_rodata_d5650 0x8009F6D0 (INFO) : SUBALIGN(4) { *game_D5650.o(.rodata) }
    .game_rodata_d7980 0x8009F6E0 (INFO) : SUBALIGN(4) { *game_D7980.o(.rodata) }
    .game_rodata_d86a0 0x8009F6F0 (INFO) : SUBALIGN(4) { *game_D86A0.o(.rodata) }
    .game_rodata_dac30 0x8009F710 (INFO) : SUBALIGN(4) { *game_DAC30.o(.rodata) }
    .game_rodata_dae50 0x8009F740 (INFO) : SUBALIGN(4) { *game_DAE50.o(.rodata) }
    .game_rodata_df260 0x8009F8D0 (INFO) : SUBALIGN(4) { *game_DF260.o(.rodata) }
    .game_rodata_df930 0x8009F900 (INFO) : SUBALIGN(4) { *game_DF930.o(.rodata) }
    .game_rodata_e2880 0x8009FC20 (INFO) : SUBALIGN(4) { *game_E2880.o(.rodata) }
    /* Tables and literals: docs/evidence/data-layout/game_rodata_tables.md. */
    .game_rodata_e2e00 0x8009FC60 (INFO) : SUBALIGN(4) { *game_E2E00.o(.rodata) }
    .game_rodata_e7380 0x8009FE10 (INFO) : SUBALIGN(4) { *game_E7380.o(.rodata) }
    .game_rodata_e7de0 0x8009FE60 (INFO) : SUBALIGN(4) { *game_E7DE0.o(.rodata) }
    .game_rodata_e8090 0x8009FE70 (INFO) : SUBALIGN(4) { *game_E8090.o(.rodata) }
    .game_rodata_e8710 0x8009FE7C (INFO) : SUBALIGN(4) { *game_E8710.o(.rodata) }
    .game_rodata_ebd00 0x800A00B0 (INFO) : SUBALIGN(4) { *game_EBD00.o(.rodata) }
    .game_rodata_ebe60 0x800A00C0 (INFO) : SUBALIGN(4) { *game_EBE60.o(.rodata) }
    .game_rodata_ec0e0 0x800A00D0 (INFO) : SUBALIGN(4) { *game_EC0E0.o(.rodata) }
    .game_rodata_ede60 0x800A01C0 (INFO) : SUBALIGN(4) { *game_EDE60.o(.rodata) }
    .game_rodata_f4890 0x800A04B0 (INFO) : SUBALIGN(4) { *game_F4890.o(.rodata) }
    .game_rodata_f4b20 0x800A04C0 (INFO) : SUBALIGN(4) { *game_F4B20.o(.rodata) }
    .game_rodata_f4d20 0x800A04D0 (INFO) : SUBALIGN(4) { *game_F4D20.o(.rodata) }
    .game_rodata_f5be0 0x800A04F0 (INFO) : SUBALIGN(4) { *game_F5BE0.o(.rodata) }
    .game_rodata_fa240 0x800A0700 (INFO) : SUBALIGN(4) { *game_FA240.o(.rodata) }
    .game_rodata_fc4f0 0x800A0838 (INFO) : SUBALIGN(4) { *game_FC4F0.o(.rodata) }
    .game_rodata_fd110 0x800A0878 (INFO) : SUBALIGN(4) { *game_FD110.o(.rodata) }
    .game_rodata_fe340 0x800A0890 (INFO) : SUBALIGN(4) { *game_FE340.o(.rodata) }
    .game_rodata_fe850_0 0x800A08B0 (INFO) : SUBALIGN(4) { *game_FE850.o(.rodata.fe850_0) }
    .game_rodata_fe850_c 0x800A08C0 (INFO) : SUBALIGN(4) { *game_FE850.o(.rodata.fe850_c) }
    .game_rodata_fe9e0 0x800A08D0 (INFO) : SUBALIGN(4) { *game_FE9E0.o(.rodata) }
    .game_rodata_feff0 0x800A08E0 (INFO) : SUBALIGN(4) { *game_FEFF0.o(.rodata) }
    .game_rodata_1045d0 0x800A0AE0 (INFO) : SUBALIGN(4) { *game_1045D0.o(.rodata) }
    /* Actor follow literals: docs/evidence/data-layout/game_104ae0_float_constants.md. */
    .game_rodata_104ae0 0x800A0AF0 (INFO) : SUBALIGN(4) { *game_104AE0.o(.rodata) }
    .game_rodata_105760 0x800A0B10 (INFO) : SUBALIGN(4) { *game_105760.o(.rodata) }
    .game_rodata_105a40 0x800A0B18 (INFO) : SUBALIGN(4) { *game_105A40.o(.rodata) }
    .game_rodata_105d90 0x800A0B30 (INFO) : SUBALIGN(4) { *game_105D90.o(.rodata) }
    .game_rodata_108ae0 0x800A0BF0 (INFO) : SUBALIGN(4) { *game_108AE0.o(.rodata) }
    .game_rodata_108e90 0x800A0C00 (INFO) : SUBALIGN(4) { *game_108E90.o(.rodata) }
    .game_rodata_10b7d0 0x800A0D00 (INFO) : SUBALIGN(4) { *game_10B7D0.o(.rodata) }
    .game_rodata_10ccd0 0x800A0F60 (INFO) : SUBALIGN(4) { *game_10CCD0.o(.rodata) }
    /* One pair of constants and three literals: docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_10d080 0x800A0FA0 (INFO) : SUBALIGN(4) { *game_10D080.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1104d0_float_constants.md. */
    .game_rodata_1104d0 0x800A1030 (INFO) : SUBALIGN(4) { *game_1104D0.o(.rodata) }
    .game_rodata_1114c0 0x800A1050 (INFO) : SUBALIGN(4) { *game_1114C0.o(.rodata) }
    .game_rodata_117490 0x800A1410 (INFO) : SUBALIGN(4) { *game_117490.o(.rodata) }
    .game_rodata_117fc0 0x800A1460 (INFO) : SUBALIGN(4) { *game_117FC0.o(.rodata) }
    .game_rodata_118400 0x800A1470 (INFO) : SUBALIGN(4) { *game_118400.o(.rodata) }
    .game_rodata_118670 0x800A1480 (INFO) : SUBALIGN(4) { *game_118670.o(.rodata) }
    .game_rodata_11f5a0 0x800A191C (INFO) : SUBALIGN(4) { *game_11F5A0.o(.rodata) }
    .game_rodata_120860 0x800A1970 (INFO) : SUBALIGN(4) { *game_120860.o(.rodata) }
    .game_rodata_120950 0x800A1980 (INFO) : SUBALIGN(4) { *game_120950.o(.rodata) }
    .game_rodata_131a90 0x800A2370 (INFO) : SUBALIGN(4) { *game_131A90.o(.rodata) }
    .game_rodata_137de0 0x800A26A0 (INFO) : SUBALIGN(4) { *game_137DE0.o(.rodata) }
    .game_rodata_137ed0 0x800A26B0 (INFO) : SUBALIGN(4) { *game_137ED0.o(.rodata) }
    .game_rodata_138520 0x800A2C20 (INFO) : SUBALIGN(4) { *game_138520.o(.rodata) }
    .game_rodata_1435c0 0x800A2FA8 (INFO) : SUBALIGN(4) { *game_1435C0.o(.rodata) }
    .game_rodata_143de0 0x800A2FD4 (INFO) : SUBALIGN(4) { *game_143DE0.o(.rodata) }
    .game_rodata_14c3f0 0x800A3378 (INFO) : SUBALIGN(4) { *game_14C3F0.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_14f130 0x800A3440 (INFO) : SUBALIGN(4) { *game_14F130.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_193430 0x800A6C80 (INFO) : SUBALIGN(4) { *game_193430.o(.rodata) }
    /* Model groups, literals, and twelve setter and seven selector targets:
     * docs/evidence/data-layout/game_b21b0_jump_table.md. */
    .game_rodata_b21b0 0x8009D920 (INFO) : SUBALIGN(4) { *game_B21B0.o(.rodata) }
    .game_rodata_b2220_0 0x8009D960 (INFO) : SUBALIGN(4) { *game_B2220.o(.rodata.b2220_0) }
    .game_rodata_b2220_8 0x8009D970 (INFO) : SUBALIGN(4) { *game_B2220.o(.rodata.b2220_8) }
    .game_rodata_b2220_38 0x8009D9A0 (INFO) : SUBALIGN(4) { *game_B2220.o(.rodata.b2220_38) }
    /* Data-only files: docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_800A19E0 0x800A19E0 (INFO) : SUBALIGN(4) { *game_data_800A19E0.o(.rodata) }
    .game_rodata_data_80084300_data 0x80084300 (INFO) : SUBALIGN(4) { *game_data_80084300.o(.data) }
    /* Literals: docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_7fc10 0x80099348 (INFO) : SUBALIGN(4) { *game_7FC10.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_14f580_0 0x800A3460 (INFO) : SUBALIGN(4) { *game_14F580.o(.rodata.14f580_0) }
    .game_rodata_14f580_4 0x800A3470 (INFO) : SUBALIGN(4) { *game_14F580.o(.rodata.14f580_4) }
    /* Literals: docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_e8c10_0 0x8009FE90 (INFO) : SUBALIGN(4) { *game_E8C10.o(.rodata.e8c10_0) }
    .game_rodata_e8c10_ac 0x8009FFD0 (INFO) : SUBALIGN(4) { *game_E8C10.o(.rodata.e8c10_ac) }
    /* Literals: docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_f8590 0x800A05E0 (INFO) : SUBALIGN(4) { *game_F8590.o(.rodata) }
    .game_rodata_effects_sfx_w1_bee_cavern_0 0x800A0000 (INFO) : SUBALIGN(4) { *effects_sfx_w1_bee_cavern.o(.rodata.effects_sfx_w1_bee_cavern_0) }
    .game_rodata_effects_sfx_w1_bee_cavern_8 0x800A0068 (INFO) : SUBALIGN(4) { *effects_sfx_w1_bee_cavern.o(.rodata.effects_sfx_w1_bee_cavern_8) }
    .game_rodata_14f8f0_0 0x800A3480 (INFO) : SUBALIGN(4) { *game_14F8F0.o(.rodata.14f8f0_0) }
    .game_rodata_14f8f0_1c 0x800A34A0 (INFO) : SUBALIGN(4) { *game_14F8F0.o(.rodata.14f8f0_1c) }
    .game_rodata_15a840 0x800A36E0 (INFO) : SUBALIGN(4) { *game_15A840.o(.rodata) }
    .game_rodata_15b200 0x800A3710 (INFO) : SUBALIGN(4) { *game_15B200.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_15b5f0 0x800A3720 (INFO) : SUBALIGN(4) { *game_15B5F0.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_15b960 0x800A3730 (INFO) : SUBALIGN(4) { *game_15B960.o(.rodata) }
    .game_rodata_176a00 0x800A5780 (INFO) : SUBALIGN(4) { *game_176A00.o(.rodata) }
    .game_rodata_177480 0x800A5794 (INFO) : SUBALIGN(4) { *game_177480.o(.rodata) }
    .game_rodata_197c20 0x800A6CD0 (INFO) : SUBALIGN(4) { *game_197C20.o(.rodata) }
    .game_rodata_19eab0 0x800A6FC0 (INFO) : SUBALIGN(4) { *game_19EAB0.o(.rodata) }
    .game_rodata_1a1b40 0x800A7160 (INFO) : SUBALIGN(4) { *game_1A1B40.o(.rodata) }
    .game_rodata_1a7490 0x800A7220 (INFO) : SUBALIGN(4) { *game_1A7490.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1a89b0_float_constants.md. */
    .game_rodata_1a89b0 0x800A7240 (INFO) : SUBALIGN(4) { *game_1A89B0.o(.rodata) }
    .game_rodata_1b6db0 0x800A73A0 (INFO) : SUBALIGN(4) { *game_1B6DB0.o(.rodata) }
    .game_rodata_1b74a0 0x800A73C0 (INFO) : SUBALIGN(4) { *game_1B74A0.o(.rodata) }
    .game_rodata_1c02a0 0x800A8194 (INFO) : SUBALIGN(4) { *game_1C02A0.o(.rodata) }
    .game_rodata_1c0840 0x800A81B0 (INFO) : SUBALIGN(4) { *game_1C0840.o(.rodata) }
    .game_rodata_1d0600 0x800A8D3C (INFO) : SUBALIGN(4) { *game_1D0600.o(.rodata) }
    .game_rodata_1d4140 0x800A8DB0 (INFO) : SUBALIGN(4) { *game_1D4140.o(.rodata) }
    .game_rodata_1d43b0 0x800A8DC0 (INFO) : SUBALIGN(4) { *game_1D43B0.o(.rodata) }
    .game_rodata_1d5fd0 0x800A8F50 (INFO) : SUBALIGN(4) { *game_1D5FD0.o(.rodata) }
    .game_rodata_1d6570 0x800A8F58 (INFO) : SUBALIGN(4) { *game_1D6570.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1d9f10_line_constants.md. */
    .game_rodata_1d9f10 0x800A9270 (INFO) : SUBALIGN(4) { *game_1D9F10.o(.rodata) }
    .game_rodata_1dbb60 0x800A9D70 (INFO) : SUBALIGN(4) { *game_1DBB60.o(.rodata) }
    .game_rodata_1dbc60 0x800A9D80 (INFO) : SUBALIGN(4) { *game_1DBC60.o(.rodata) }
    .game_rodata_1e30a0 0x800AA430 (INFO) : SUBALIGN(4) { *game_1E30A0.o(.rodata) }
    .game_rodata_1e67c0 0x800AA568 (INFO) : SUBALIGN(4) { *game_1E67C0.o(.rodata) }
    .game_rodata_1e6b10 0x800AA56C (INFO) : SUBALIGN(4) { *game_1E6B10.o(.rodata) }
    .game_rodata_1ebfd0 0x800AA8E0 (INFO) : SUBALIGN(4) { *game_1EBFD0.o(.rodata) }
    .game_rodata_1fbed0 0x800AB008 (INFO) : SUBALIGN(4) { *game_1FBED0.o(.rodata) }
    .game_rodata_1fc0c0 0x800AB00C (INFO) : SUBALIGN(4) { *game_1FC0C0.o(.rodata) }
    /* Asset size table: docs/evidence/data-layout/game_rodata_tables.md. */
    .game_rodata_305D0 0x80091D20 (INFO) : SUBALIGN(4) { *game_305D0.o(.rodata) }
    /* Model and collision-sphere tables, literals: docs/evidence/data-layout/game_rodata_tables.md. */
    .game_rodata_AE1D0 0x8009BD30 (INFO) : SUBALIGN(4) { *game_AE1D0.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_44a90 0x800968B0 (INFO) : SUBALIGN(4) { *hud_reset.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_75fc0 0x80099020 (INFO) : SUBALIGN(4) { *game_75FC0.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_ab760 0x8009B8A0 (INFO) : SUBALIGN(4) { *game_AB760.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_ddb60 0x8009F810 (INFO) : SUBALIGN(4) { *game_DDB60.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_e3900 0x8009FCCC (INFO) : SUBALIGN(4) { *game_E3900.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_e5e90 0x8009FDB0 (INFO) : SUBALIGN(4) { *game_E5E90.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_fbbf0 0x800A0810 (INFO) : SUBALIGN(4) { *game_FBBF0.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_fc410 0x800A0830 (INFO) : SUBALIGN(4) { *game_FC410.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_103be0 0x800A0ACC (INFO) : SUBALIGN(4) { *game_103BE0.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_119370 0x800A1500 (INFO) : SUBALIGN(4) { *game_119370.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_123fb0 0x800A1B80 (INFO) : SUBALIGN(4) { *game_123FB0.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_129ee0 0x800A1EE0 (INFO) : SUBALIGN(4) { *game_129EE0.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_12a460 0x800A1F30 (INFO) : SUBALIGN(4) { *game_12A460.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_12b250 0x800A1F70 (INFO) : SUBALIGN(4) { *game_12B250.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_12fdd0 0x800A2340 (INFO) : SUBALIGN(4) { *game_12FDD0.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_130b40 0x800A2350 (INFO) : SUBALIGN(4) { *game_130B40.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_15f680 0x800A3860 (INFO) : SUBALIGN(4) { *game_15F680.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_168a90 0x800A49C0 (INFO) : SUBALIGN(4) { *game_168A90.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_185560 0x800A6070 (INFO) : SUBALIGN(4) { *game_185560.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_1861b0 0x800A6200 (INFO) : SUBALIGN(4) { *game_1861B0.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_colourframebuffer 0x800A6540 (INFO) : SUBALIGN(4) { *colourframebuffer.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_1bdc20 0x800A8010 (INFO) : SUBALIGN(4) { *game_1BDC20.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_1cdec0 0x800A8D10 (INFO) : SUBALIGN(4) { *game_1CDEC0.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_1d4e00 0x800A8DE0 (INFO) : SUBALIGN(4) { *game_1D4E00.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_1dc980 0x800A9DF0 (INFO) : SUBALIGN(4) { *game_1DC980.o(.rodata) }
    /* Tables and literals: docs/evidence/data-layout/game_rodata_tables.md. */
    .game_rodata_1dca70 0x800AA0F0 (INFO) : SUBALIGN(4) { *game_1DCA70.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_1df510 0x800AA320 (INFO) : SUBALIGN(4) { *reins.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_1ebd00 0x800AA8B0 (INFO) : SUBALIGN(4) { *game_1EBD00.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_203e20 0x800AB250 (INFO) : SUBALIGN(4) { *game_203E20.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_204310 0x800AB278 (INFO) : SUBALIGN(4) { *game_204310.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_204660 0x800AB280 (INFO) : SUBALIGN(4) { *game_204660.o(.rodata) }
    /* Dependency lists and names: docs/evidence/data-layout/game_rodata_tables.md. */
    .game_rodata_C9EC0 0x8009E470 (INFO) : SUBALIGN(4) { *game_C9EC0.o(.rodata) }
    /* Resource descriptors (ruling of 2026-12-23): docs/evidence/data-layout/game_unit_data.md. */
    .game_rodata_C9EC0_data 0x80087430 (INFO) : SUBALIGN(4) { *game_C9EC0.o(.data) }
    /* Data-only file, original file unknown: docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_800A3880 0x800A3880 (INFO) : SUBALIGN(4) { *game_data_800A3880.o(.rodata) }
    /* Data-only file, original file unknown: docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_800A26C0 0x800A26C0 (INFO) : SUBALIGN(4) { *game_data_800A26C0.o(.rodata) }
    /* Data-only file, original file unknown: docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_8008FA70 0x800A92A0 (INFO) : SUBALIGN(4) { *game_data_8008FA70.o(.rodata) }
    /* Data-only file, original file unknown: docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_8008FA70_data 0x8008FA70 (INFO) : SUBALIGN(4) { *game_data_8008FA70.o(.data) }
    /* Data-only file, original file unknown: docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_8009CDD0 0x8009CDD0 (INFO) : SUBALIGN(4) { *game_data_8009CDD0.o(.rodata) }
    /* Data-only file, original file unknown: docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_80091AF0 0x80091AF0 (INFO) : SUBALIGN(4) { *game_data_80091AF0.o(.rodata) }
    /* Data-only file, original file unknown: docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_800A6080 0x800A6080 (INFO) : SUBALIGN(4) { *game_data_800A6080.o(.rodata) }
    /* Data-only file, original file unknown: docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_8009FF40 0x8009FF40 (INFO) : SUBALIGN(4) { *game_data_8009FF40.o(.rodata) }
    /* Data-only file, original file unknown: docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_800A21A0 0x800A21A0 (INFO) : SUBALIGN(4) { *game_data_800A21A0.o(.rodata) }
    /* Data-only file, original file unknown: docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_8009A220 0x8009A220 (INFO) : SUBALIGN(4) { *game_data_8009A220.o(.rodata) }
    /* Data-only file, original file unknown: docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_80097B70 0x80097B70 (INFO) : SUBALIGN(4) { *game_data_80097B70.o(.rodata) }
    /* Data-only file, original file unknown: docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_80097B70_data 0x80084230 (INFO) : SUBALIGN(4) { *game_data_80097B70.o(.data) }
    /* Data-only file, original file unknown: docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_8009A220_data 0x80086AA0 (INFO) : SUBALIGN(4) { *game_data_8009A220.o(.data) }
    /* Data-only file, original file unknown: docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_80082FA0_data 0x80082FA0 (INFO) : SUBALIGN(4) { *game_data_80082FA0.o(.data) }
    /* Data-only file, original file unknown: docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_800895D0_data 0x800895D0 (INFO) : SUBALIGN(4) { *game_data_800895D0.o(.data) }
    /* Data-only file, original file unknown: docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_80089630_data 0x80089630 (INFO) : SUBALIGN(4) { *game_data_80089630.o(.data) }
    /* Data-only file, original file unknown (ruling of 2026-12-24): docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_8008D690_data 0x8008D690 (INFO) : SUBALIGN(4) { *game_data_8008D690.o(.data) }
    /* The unit's whole .rodata: five model lists and their lengths. */
    .game_rodata_6A3D0 0x80098860 (INFO) : SUBALIGN(4) { *game_6A3D0.o(.rodata) }
    /* The unit's whole .rodata: 17 object indices. */
    .game_rodata_1227F0 0x800A1AB0 (INFO) : SUBALIGN(4) { *game_1227F0.o(.rodata) }
    /* The unit's whole .rodata: sprite sizes of two lens flare kinds. */
    .game_rodata_1AB530 0x800A7250 (INFO) : SUBALIGN(4) { *game_1AB530.o(.rodata) }
    /* The unit's whole .rodata: one point. */
    .game_rodata_3F670 0x80096550 (INFO) : SUBALIGN(4) { *spark_light_model.o(.rodata) }
    /* The unit's whole .rodata: one effect kind. */
    .game_rodata_205C90 0x800AB300 (INFO) : SUBALIGN(4) { *rumble_effects.o(.rodata) }
    /* Data-only file, original file unknown: docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_800990C0 0x800990C0 (INFO) : SUBALIGN(4) { *game_data_800990C0.o(.rodata) }
    /* Data-only file, original file unknown: docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_800A1D30 0x800A1D30 (INFO) : SUBALIGN(4) { *game_data_800A1D30.o(.rodata) }
    /* Data-only file, original file unknown: docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_800A5E60 0x800A5E60 (INFO) : SUBALIGN(4) { *game_data_800A5E60.o(.rodata) }
    /* Data-only file, original file unknown: docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_800AB310 0x800AB310 (INFO) : SUBALIGN(4) { *game_data_800AB310.o(.rodata) }
    /* Data-only file, original file unknown: texture ids and texture records. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_80090150_data 0x80090150 (INFO) : SUBALIGN(4) { *game_data_80090150.o(.data) }
    /* The unit's whole .rodata: five particle trail settings. */
    .game_rodata_1CA420 0x800A8B80 (INFO) : SUBALIGN(4) { *game_1CA420.o(.rodata) }
    /* The unit's whole .rodata: the settings of two emitter kinds. */
    .game_rodata_1897A0 0x800A64A0 (INFO) : SUBALIGN(4) { *game_1897A0.o(.rodata) }
    /* The unit's whole .rodata: 20 point set resource ids and one effect kind. */
    .game_rodata_1FFF60 0x800AB140 (INFO) : SUBALIGN(4) { *game_1FFF60.o(.rodata) }
    /* The unit's whole .rodata: two copies of a pair of effect kinds. */
    .game_rodata_182140 0x800A6030 (INFO) : SUBALIGN(4) { *game_182140.o(.rodata) }
    /* The unit's whole .rodata: one effect kind. */
    .game_rodata_1D2480 0x800A8D70 (INFO) : SUBALIGN(4) { *game_1D2480.o(.rodata) }
    /* The unit's whole .rodata: the ends of five hanging lines. */
    .game_rodata_3CE80 0x80096320 (INFO) : SUBALIGN(4) { *level_init_cog_land.o(.rodata) }
    /* The unit's whole .rodata: the ends of six hanging lines. */
    .game_rodata_3D5C0 0x800963A0 (INFO) : SUBALIGN(4) { *level_init_poo_cabin.o(.rodata) }
    /* The unit's whole .rodata: the ends of one hanging line. */
    .game_rodata_3DC30 0x80096430 (INFO) : SUBALIGN(4) { *level_init_warboss_canyon_and_machine_gun_nest.o(.rodata) }
    /* The unit's whole .rodata: five colour ramp lengths and four ramps. */
    .game_rodata_48B10 0x80096920 (INFO) : SUBALIGN(4) { *actor_vertex_colors.o(.rodata) }
    /* The unit's whole .rodata: three strings of the task list. */
    .game_rodata_6CEA0 0x80098930 (INFO) : SUBALIGN(4) { *game_6CEA0.o(.rodata) }
    /* The unit's whole .rodata: a cycle of five values. */
    .game_rodata_AD6B0 0x8009BD10 (INFO) : SUBALIGN(4) { *game_AD6B0.o(.rodata) }
    /* The unit's whole .rodata: one trail preset. */
    .game_rodata_E1280 0x8009FBF0 (INFO) : SUBALIGN(4) { *game_E1280.o(.rodata) }
    /* One end fixed (ruling 2026-12-12): the actor update callback tables. docs/evidence/data-layout/game_unit_data.md. */
    .game_rodata_77BE0_data 0x80086000 (INFO) : SUBALIGN(4) { *game_77BE0.o(.data) }
    /* One end fixed (ruling 2026-12-12): sixteen rows of sounds. docs/evidence/data-layout/game_unit_data.md. */
    .game_rodata_143DE0_data 0x80089260 (INFO) : SUBALIGN(4) { *game_143DE0.o(.data) }
    /* One end fixed (ruling 2026-12-12): one sound id. docs/evidence/data-layout/game_unit_data.md. */
    .game_rodata_E6A10_data 0x80088740 (INFO) : SUBALIGN(4) { *game_E6A10.o(.data) }
    /* Data-only file, original file unknown: the constants of the fire on a character effect. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_800A7460 0x800A7460 (INFO) : SUBALIGN(4) { *game_data_800A7460.o(.rodata) }
    /* Data-only file, original file unknown: ground sprite position lists, weights and slot bytes. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_80095BE0 0x80095BE0 (INFO) : SUBALIGN(4) { *game_data_80095BE0.o(.rodata) }
    /* Data-only file, original file unknown: 69 ground sprite textures. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_80095CE0 0x80095CE0 (INFO) : SUBALIGN(4) { *game_data_80095CE0.o(.rodata) }
    /* Data-only file, original file unknown: six emitter templates. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_80095FA0 0x80095FA0 (INFO) : SUBALIGN(4) { *game_data_80095FA0.o(.rodata) }
    /* Data-only file, original file unknown: six surface impact tables. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_800A9020 0x800A9020 (INFO) : SUBALIGN(4) { *game_data_800A9020.o(.rodata) }
    /* Data-only file, original file unknown: the particle emitter callbacks, kinds and presets. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_8008F980_data 0x8008F980 (INFO) : SUBALIGN(4) { *game_data_8008F980.o(.data) }
    /* Data-only file, original file unknown: the emitter records of the presets. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_8008F980 0x800A8DF0 (INFO) : SUBALIGN(4) { *game_data_8008F980.o(.rodata) }
    /* Data-only file, original file unknown: the view tint presets. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_800A2CD0 0x800A2CD0 (INFO) : SUBALIGN(4) { *game_data_800A2CD0.o(.rodata) }
    /* Data-only file, original file unknown: two effect kinds. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_800A5760 0x800A5760 (INFO) : SUBALIGN(4) { *game_data_800A5760.o(.rodata) }
    /* Data-only file, original file unknown: two effect kinds. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_800A5770 0x800A5770 (INFO) : SUBALIGN(4) { *game_data_800A5770.o(.rodata) }
    /* Data-only file, original file unknown: three effect kinds. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_800A6060 0x800A6060 (INFO) : SUBALIGN(4) { *game_data_800A6060.o(.rodata) }
    /* Data-only file, original file unknown: two morph vertex sets. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_800A7230 0x800A7230 (INFO) : SUBALIGN(4) { *game_data_800A7230.o(.rodata) }
    /* Data-only file, original file unknown: two callback tables of the fire on a character effect. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_8008D680_data 0x8008D680 (INFO) : SUBALIGN(4) { *game_data_8008D680.o(.data) }
    /* Data-only file, original file unknown: a joint point and the positions by spawn kind. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_8009FC30 0x8009FC30 (INFO) : SUBALIGN(4) { *game_data_8009FC30.o(.rodata) }
    /* Data-only file, original file unknown: model ids and scales of the bee cavern bursts. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_800A0010 0x800A0010 (INFO) : SUBALIGN(4) { *game_data_800A0010.o(.rodata) }
    /* Data-only file, original file unknown: the tables of the six-beam light effect. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_800A08F0 0x800A08F0 (INFO) : SUBALIGN(4) { *game_data_800A08F0.o(.rodata) }
    /* Data-only file, original file unknown: object ids, selector pairs and two beam ends. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_800A1C00 0x800A1C00 (INFO) : SUBALIGN(4) { *game_data_800A1C00.o(.rodata) }
    /* Data-only file, original file unknown: the menu variables and tables before game_20B0D0's .data. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_8008FD70_data 0x8008FD70 (INFO) : SUBALIGN(4) { *game_data_8008FD70.o(.data) }
    /* Data-only file, original file unknown: two actor pointers, a position and three sound ids. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_80088720_data 0x80088720 (INFO) : SUBALIGN(4) { *game_data_80088720.o(.data) }
    /* Data-only file, original file unknown: three colours. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_800886F0_data 0x800886F0 (INFO) : SUBALIGN(4) { *game_data_800886F0.o(.data) }
    /* Data-only file, original file unknown: four bytes and a string. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_80087410_data 0x80087410 (INFO) : SUBALIGN(4) { *game_data_80087410.o(.data) }
    /* Data-only file, original file unknown: one byte. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_80088B10_data 0x80088B10 (INFO) : SUBALIGN(4) { *game_data_80088B10.o(.data) }
    /* Data-only file, original file unknown: the match settings. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_80087260_data 0x80087260 (INFO) : SUBALIGN(4) { *game_data_80087260.o(.data) }
    /* Data-only file, original file unknown: a flag, three indices and an index. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_80088980_data 0x80088980 (INFO) : SUBALIGN(4) { *game_data_80088980.o(.data) }
    /* Data-only file, original file unknown: the identity matrix and a frame counter. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_80089470_data 0x80089470 (INFO) : SUBALIGN(4) { *game_data_80089470.o(.data) }
    /* Data-only file, original file unknown: a morph animation table, 24 texture sequences and two scroll records. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_80089320_data 0x80089320 (INFO) : SUBALIGN(4) { *game_data_80089320.o(.data) }
    /* Data-only file, original file unknown: the text display list and 24 bytes without a reader. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_800859A0_data 0x800859A0 (INFO) : SUBALIGN(4) { *game_data_800859A0.o(.data) }
    /* Data-only file, original file unknown: 89 placed-object behaviours (87 proven, two by fit). docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_80088C90_data 0x80088C90 (INFO) : SUBALIGN(4) { *game_data_80088C90.o(.data) }
    /* Data-only file, original file unknown: the four script handler tables and two counter tables. docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_80088420_data 0x80088420 (INFO) : SUBALIGN(4) { *game_data_80088420.o(.data) }
    /* Data-only file, original file unknown, not read: docs/evidence/data-layout/game_unread_data.md. */
    .game_rodata_data_80098C70 0x80098C70 (INFO) : SUBALIGN(4) { *game_data_80098C70.o(.rodata) }
    /* Data-only file, original file unknown, not read: docs/evidence/data-layout/game_unread_data.md. */
    .game_rodata_data_80099100 0x80099100 (INFO) : SUBALIGN(4) { *game_data_80099100.o(.rodata) }
    /* Data-only file, original file unknown, not read: docs/evidence/data-layout/game_unread_data.md. */
    .game_rodata_data_8009A210 0x8009A210 (INFO) : SUBALIGN(4) { *game_data_8009A210.o(.rodata) }
    /* Data-only file, original file unknown, not read: docs/evidence/data-layout/game_unread_data.md. */
    .game_rodata_data_800A00E0 0x800A00E0 (INFO) : SUBALIGN(4) { *game_data_800A00E0.o(.rodata) }
    /* Data-only file, original file unknown, not read: docs/evidence/data-layout/game_unread_data.md. */
    .game_rodata_data_800A6470 0x800A6470 (INFO) : SUBALIGN(4) { *game_data_800A6470.o(.rodata) }
    /* Data-only file, original file unknown, not read: docs/evidence/data-layout/game_unread_data.md. */
    .game_rodata_data_800A6DF0 0x800A6DF0 (INFO) : SUBALIGN(4) { *game_data_800A6DF0.o(.rodata) }
    /* Data-only file, original file unknown, not read: docs/evidence/data-layout/game_unread_data.md. */
    .game_rodata_data_80098C70_data 0x80085CE0 (INFO) : SUBALIGN(4) { *game_data_80098C70.o(.data) }
    /* Data-only file, original file unknown, not read: docs/evidence/data-layout/game_unread_data.md. */
    .game_rodata_data_80088530_data 0x80088530 (INFO) : SUBALIGN(4) { *game_data_80088530.o(.data) }
    /* Data-only file, original file unknown, not read: docs/evidence/data-layout/game_unread_data.md. */
    .game_rodata_data_80088C70_data 0x80088C70 (INFO) : SUBALIGN(4) { *game_data_80088C70.o(.data) }
    /* Data-only file, original file unknown, not read: docs/evidence/data-layout/game_unread_data.md. */
    .game_rodata_data_800895C0_data 0x800895C0 (INFO) : SUBALIGN(4) { *game_data_800895C0.o(.data) }
    /* Data-only file, original file unknown, not read: docs/evidence/data-layout/game_unread_data.md. */
    .game_rodata_data_80088B70_data 0x80088B70 (INFO) : SUBALIGN(4) { *game_data_80088B70.o(.data) }
    /* Data-only file, original file unknown, not read: docs/evidence/data-layout/game_unread_data.md. */
    .game_rodata_data_800888F0_data 0x800888F0 (INFO) : SUBALIGN(4) { *game_data_800888F0.o(.data) }
    /* Data-only file, original file unknown, not read: docs/evidence/data-layout/game_unread_data.md. */
    .game_rodata_data_800848C0_data 0x800848C0 (INFO) : SUBALIGN(4) { *game_data_800848C0.o(.data) }
}
__game_rodata_b4080_0_base = ADDR(.game_rodata_b4080_0);
__game_rodata_b4080_4_base = ADDR(.game_rodata_b4080_4) - 0x4;
__game_rodata_b4080_10_base = ADDR(.game_rodata_b4080_10) - 0x10;
__game_rodata_b4080_20_base = ADDR(.game_rodata_b4080_20) - 0x20;
__game_rodata_b4080_40_base = ADDR(.game_rodata_b4080_40) - 0x40;
__game_rodata_b4080_60_base = ADDR(.game_rodata_b4080_60) - 0x60;
__game_rodata_b4080_78_base = ADDR(.game_rodata_b4080_78) - 0x78;
__game_rodata_b4080_7c_base = ADDR(.game_rodata_b4080_7c) - 0x7C;
__game_rodata_b4080_84_base = ADDR(.game_rodata_b4080_84) - 0x84;
__game_rodata_b4080_88_base = ADDR(.game_rodata_b4080_88) - 0x88;
__game_rodata_b4080_ac_base = ADDR(.game_rodata_b4080_ac) - 0xAC;
__game_rodata_b4080_b0_base = ADDR(.game_rodata_b4080_b0) - 0xB0;
__game_rodata_b4080_1ac_base = ADDR(.game_rodata_b4080_1ac) - 0x1AC;
__game_rodata_16ee20_0_base = ADDR(.game_rodata_16ee20_0);
__game_rodata_16ee20_18_base = ADDR(.game_rodata_16ee20_18) - 0x18;
__game_rodata_16ee20_41c_base = ADDR(.game_rodata_16ee20_41c) - 0x41C;
__game_rodata_16ee20_1bc_base = ADDR(.game_rodata_16ee20_1bc) - 0x1BC;
__game_rodata_16ee20_270_base = ADDR(.game_rodata_16ee20_270) - 0x270;
__game_rodata_16ee20_3d4_base = ADDR(.game_rodata_16ee20_3d4) - 0x3D4;
__game_rodata_16ee20_414_base = ADDR(.game_rodata_16ee20_414) - 0x414;
__game_rodata_16ee20_424_base = ADDR(.game_rodata_16ee20_424) - 0x424;
__game_rodata_16ee20_43c_base = ADDR(.game_rodata_16ee20_43c) - 0x43C;
__game_rodata_16ee20_440_base = ADDR(.game_rodata_16ee20_440) - 0x440;
__game_rodata_16ee20_454_base = ADDR(.game_rodata_16ee20_454) - 0x454;
__game_rodata_16ee20_48c_base = ADDR(.game_rodata_16ee20_48c) - 0x48C;
__game_rodata_11d830_0_base = ADDR(.game_rodata_11d830_0);
__game_rodata_11d830_28_base = ADDR(.game_rodata_11d830_28) - 0x28;
__game_rodata_11d830_a8_base = ADDR(.game_rodata_11d830_a8) - 0xA8;
__game_rodata_10d7b0_0_base = ADDR(.game_rodata_10d7b0_0);
__game_rodata_10d7b0_30_base = ADDR(.game_rodata_10d7b0_30) - 0x30;
__game_rodata_127060_0_base = ADDR(.game_rodata_127060_0);
__game_rodata_127060_70_base = ADDR(.game_rodata_127060_70) - 0x70;
__game_rodata_981e0_0_base = ADDR(.game_rodata_981e0_0);
__game_rodata_981e0_204_base = ADDR(.game_rodata_981e0_204) - 0x204;
__game_rodata_981e0_21c_base = ADDR(.game_rodata_981e0_21c) - 0x21C;
__game_rodata_981e0_260_base = ADDR(.game_rodata_981e0_260) - 0x260;
__game_rodata_981e0_268_base = ADDR(.game_rodata_981e0_268) - 0x268;
__game_rodata_981e0_2a8_base = ADDR(.game_rodata_981e0_2a8) - 0x2A8;
__game_rodata_981e0_2b8_base = ADDR(.game_rodata_981e0_2b8) - 0x2B8;
__game_rodata_981e0_300_base = ADDR(.game_rodata_981e0_300) - 0x300;
__game_rodata_981e0_324_base = ADDR(.game_rodata_981e0_324) - 0x324;
__game_rodata_981e0_35c_base = ADDR(.game_rodata_981e0_35c) - 0x35C;
__game_rodata_981e0_520_base = ADDR(.game_rodata_981e0_520) - 0x520;
__game_rodata_981e0_538_base = ADDR(.game_rodata_981e0_538) - 0x538;
__game_rodata_981e0_664_base = ADDR(.game_rodata_981e0_664) - 0x664;
__game_rodata_effects_sight_0_base = ADDR(.game_rodata_effects_sight_0);
__game_rodata_effects_sight_144_base = ADDR(.game_rodata_effects_sight_144) - 0x144;
__game_rodata_effects_sight_8_base = ADDR(.game_rodata_effects_sight_8) - 0x8;
__game_rodata_effects_sight_18c_base = ADDR(.game_rodata_effects_sight_18c) - 0x18C;
__game_rodata_effects_sight_258_base = ADDR(.game_rodata_effects_sight_258) - 0x258;
__game_rodata_aeb40_0_base = ADDR(.game_rodata_aeb40_0);
__game_rodata_aeb40_4_base = ADDR(.game_rodata_aeb40_4) - 0x4;
__game_rodata_aeb40_48_base = ADDR(.game_rodata_aeb40_48) - 0x48;
__game_rodata_aeb40_4c_base = ADDR(.game_rodata_aeb40_4c) - 0x4C;
__game_rodata_aeb40_5c_base = ADDR(.game_rodata_aeb40_5c) - 0x5C;
__game_rodata_aeb40_170_base = ADDR(.game_rodata_aeb40_170) - 0x170;
__game_rodata_14bc30_0_base = ADDR(.game_rodata_14bc30_0);
__game_rodata_14bc30_38_base = ADDR(.game_rodata_14bc30_38) - 0x38;
__game_rodata_14bc30_50_base = ADDR(.game_rodata_14bc30_50) - 0x50;
__game_rodata_ef410_0_base = ADDR(.game_rodata_ef410_0);
__game_rodata_ef410_64_base = ADDR(.game_rodata_ef410_64) - 0x64;
__game_rodata_ef410_dc_base = ADDR(.game_rodata_ef410_dc) - 0xDC;
__game_rodata_effects_sfx_w1_bee_cavern_0_base = ADDR(.game_rodata_effects_sfx_w1_bee_cavern_0);
__game_rodata_effects_sfx_w1_bee_cavern_8_base = ADDR(.game_rodata_effects_sfx_w1_bee_cavern_8) - 0x8;
__game_rodata_14f8f0_0_base = ADDR(.game_rodata_14f8f0_0);
__game_rodata_14f8f0_1c_base = ADDR(.game_rodata_14f8f0_1c) - 0x1C;
__game_rodata_b2220_0_base = ADDR(.game_rodata_b2220_0);
__game_rodata_b2220_8_base = ADDR(.game_rodata_b2220_8) - 0x8;
__game_rodata_b2220_38_base = ADDR(.game_rodata_b2220_38) - 0x38;
__game_rodata_14f580_0_base = ADDR(.game_rodata_14f580_0);
__game_rodata_14f580_4_base = ADDR(.game_rodata_14f580_4) - 0x4;
__game_rodata_e8c10_0_base = ADDR(.game_rodata_e8c10_0);
__game_rodata_e8c10_ac_base = ADDR(.game_rodata_e8c10_ac) - 0xAC;
__game_rodata_fe850_0_base = ADDR(.game_rodata_fe850_0);
__game_rodata_fe850_c_base = ADDR(.game_rodata_fe850_c) - 0xC;
__game_rodata_18a8f0_0_base = ADDR(.game_rodata_18a8f0_0);
__game_rodata_18a8f0_8_base = ADDR(.game_rodata_18a8f0_8) - 0x8;
__game_rodata_14ee80_0_base = ADDR(.game_rodata_14ee80_0);
__game_rodata_14ee80_8_base = ADDR(.game_rodata_14ee80_8) - 0x8;
__game_rodata_13f9d0_0_base = ADDR(.game_rodata_13f9d0_0);
__game_rodata_13f9d0_8_base = ADDR(.game_rodata_13f9d0_8) - 0x8;
__game_rodata_3f820_0_base = ADDR(.game_rodata_3f820_0);
__game_rodata_3f820_4_base = ADDR(.game_rodata_3f820_4) - 0x4;
ASSERT(SIZEOF(.game_rodata_433f0) == 0xA0, "multiplayer_view_layouts rodata extent changed")
ASSERT(SIZEOF(.game_rodata_43d00) == 0x14C, "spawn_data switch table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_50d80) == 0x3B4, "game_50D80 constant and switch table extent changed")
ASSERT(SIZEOF(.game_rodata_58f80) == 0x160, "game_58F80 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_aeb40_0) == 0x4,
       "game_AEB40 literals at 8009CBE0 extent changed")
ASSERT(SIZEOF(.game_rodata_aeb40_4) == 0x44, "game_AEB40 func_15081E78 table at 8009CBE4 extent changed")
ASSERT(SIZEOF(.game_rodata_aeb40_48) == 0x4, "game_AEB40 func_15081E78 literal at 8009CC28 extent changed")
ASSERT(SIZEOF(.game_rodata_aeb40_4c) == 0x10,
       "game_AEB40 literals at 8009CC30 extent changed")
ASSERT(SIZEOF(.game_rodata_aeb40_5c) == 0x114, "game_AEB40 table at 8009CC40 extent changed")
ASSERT(SIZEOF(.game_rodata_aeb40_170) == 0x78, "game_AEB40 table at 8009CD54 extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_4) == 0xC, "game_B4080 race_entry_update float literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_10) == 0x10, "game_B4080 race_entry_update double and float literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_20) == 0x20, "game_B4080 race_entry_find_nearest_in_direction to race_camera_update_path literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_0) == 0x4, "game_B4080 bot_table_update format string extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_40) == 0x20, "game_B4080 table at 8009DA24 extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_60) == 0x18, "game_B4080 func_15089F9C literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_78) == 0x4, "game_B4080 bots_find_danger_exits literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_7c) == 0x8, "game_B4080 bot_choose_target literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_84) == 0x4, "game_B4080 bot_update_sight literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_88) == 0x24, "game_B4080 bot_aim_at_target and bot_update_fire literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_ac) == 0x4, "game_B4080 match_items_update literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_b0) == 0xFC, "game_B4080 table at 8009DA94 extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_1ac) == 0xE4, "game_B4080 table at 8009DB90 extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_0) == 0x18,
       "game_16EE20 tables at 800A5200 extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_18) == 0x1A4,
       "game_16EE20 tables at 800A5480 extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_41c) == 0x8,
       "game_16EE20 literals at 800A5624 extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_1bc) == 0xB4, "game_16EE20 table at 800A5218 extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_270) == 0x164, "game_16EE20 table at 800A52CC extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_3d4) == 0x40, "game_16EE20 table at 800A5430 extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_414) == 0x8,
       "game_16EE20 literals at 800A5470 extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_424) == 0x18, "game_16EE20 table at 800A562C extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_43c) == 0x4,
       "game_16EE20 literals at 800A5644 extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_440) == 0x14, "game_16EE20 table at 800A5648 extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_454) == 0x38, "game_16EE20 table at 800A565C extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_48c) == 0x38,
       "game_16EE20 literals at 800A5694 extent changed")
ASSERT(SIZEOF(.game_rodata_1c1150) == 0x4FC, "game_1C1150 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_49be0) == 0x1C, "level_change_request table extent changed")
ASSERT(SIZEOF(.game_rodata_cd860) == 0x4C, "game_CD860 table extent changed")
ASSERT(SIZEOF(.game_rodata_cde80) == 0xD4, "game_CDE80 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_bc510) == 0x204, "game_BC510 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_c1d70) == 0x4, "game_C1D70 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1ec390) == 0x4C, "game_1EC390 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_179f30) == 0x5C0, "game_179F30 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_5d2c0) == 0xC2C, "game_5D2C0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1bf090) == 0x130, "game_1BF090 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_61950) == 0x20,
       "game_61950 external rodata extent changed")
ASSERT(SIZEOF(.game_rodata_61d10) == 0x24, "game_61D10 display literal extent changed")
ASSERT(SIZEOF(.game_rodata_623d0) == 0x8, "game_623D0 surface literal extent changed")
ASSERT(SIZEOF(.game_rodata_6d800) == 0x14C, "game_6D800 switch table extent changed")
ASSERT(SIZEOF(.game_rodata_6ea90) == 0xD4,
       "game_6EA90 glyph rodata extent changed")
ASSERT(SIZEOF(.game_rodata_1dc720) == 0x18,
       "game_1DC720 external rodata extent changed")
ASSERT(SIZEOF(.game_rodata_1e34c0) == 0x10, "game_1E34C0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1e2490) == 0x18,
       "game_1E2490 external rodata extent changed")
ASSERT(SIZEOF(.game_rodata_1e2180) == 0x10,
       "game_1E2180 external rodata extent changed")
ASSERT(SIZEOF(.game_rodata_1e26f0) == 0x2C, "game_1E26F0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_75c90) == 0x220,
       "game_75C90 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_70200) == 0xD8,
       "game_70200 external rodata extent changed")
ASSERT(SIZEOF(.game_rodata_1ba670) == 0x4C, "game_1BA670 table extent changed")
ASSERT(SIZEOF(.game_rodata_11f780) == 0x24, "game_11F780 vector and table extent changed")
ASSERT(SIZEOF(.game_rodata_2d540) == 0x14, "level_music_and_views table extent changed")
ASSERT(SIZEOF(.game_rodata_11ff10) == 0x20, "game_11FF10 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_121a20) == 0xBC, "game_121A20 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_15d730) == 0x64, "game_15D730 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_15bd90) == 0xA4, "game_15BD90 literal and table extent changed")
ASSERT(SIZEOF(.game_rodata_e4070) == 0x28, "game_E4070 table extent changed")
ASSERT(SIZEOF(.game_rodata_e3c90) == 0x8, "game_E3C90 camera literal extent changed")
ASSERT(SIZEOF(.game_rodata_1bfcb0) == 0x14, "game_1BFCB0 table extent changed")
ASSERT(SIZEOF(.game_rodata_1bfdd0) == 0x14, "game_1BFDD0 emitter literal extent changed")
ASSERT(SIZEOF(.game_rodata_1c0b10) == 0x4C, "game_1C0B10 smoke packet literal extent changed")
ASSERT(SIZEOF(.game_rodata_12dab0) == 0x38, "game_12DAB0 func_15100600 literal extent changed")
ASSERT(SIZEOF(.game_rodata_12e540) == 0x4, "game_12E540 func_151019C4 literal extent changed")
ASSERT(SIZEOF(.game_rodata_12f400) == 0xB4, "game_12F400 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_ca630) == 0x224, "game_CA630 table extent changed")

ASSERT(SIZEOF(.game_rodata_a9820) == 0x1EC, "game_A9820 actor_get_size table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_a9d90) == 0x20C, "game_A9D90 table extent changed")

ASSERT(SIZEOF(.game_rodata_10bc70) == 0x8, "game_10BC70 .rodata extent changed")

ASSERT(SIZEOF(.game_rodata_122b60) == 0x70, "game_122B60 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_209b50) == 0x44, "game_209B50 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_1e73b0) == 0x2A4, "game_1E73B0 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_11c2b0) == 0x234, "game_11C2B0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_11d830_0) == 0x28, "game_11D830 tables at 800A18C0 extent changed")
ASSERT(SIZEOF(.game_rodata_11d830_28) == 0x80, "game_11D830 actor_fire_side_bullet to func_150F16DC literal extent changed")
ASSERT(SIZEOF(.game_rodata_11d830_a8) == 0x34, "game_11D830 func_150F1A00 to func_150F1D10 literal extent changed")

ASSERT(SIZEOF(.game_rodata_1bc650) == 0x4A0, "game_1BC650 .rodata extent changed")

ASSERT(SIZEOF(.game_rodata_1483e0) == 0x194, "game_1483E0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_144c70) == 0x194, "game_144C70 func_15117F3C jump table extent changed")
ASSERT(SIZEOF(.game_rodata_147470) == 0x10, "game_147470 constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_147c70) == 0x8, "game_147C70 literal extent changed")

ASSERT(SIZEOF(.game_rodata_61490) == 0x9C, "game_61490 table extent changed")
ASSERT(SIZEOF(.game_rodata_b3020) == 0x14, "game_B3020 range literal extent changed")
ASSERT(SIZEOF(.game_rodata_10c170) == 0x1F4, "game_10C170 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_cb3d0) == 0xC8, "game_CB3D0 table extent changed")
ASSERT(SIZEOF(.game_rodata_cbbe0) == 0x1C, "game_CBBE0 table extent changed")
ASSERT(SIZEOF(.game_rodata_cbdb0) == 0x90, "game_CBDB0 table extent changed")
ASSERT(SIZEOF(.game_rodata_cc4a0) == 0x14, "game_CC4A0 switch table extent changed")
ASSERT(SIZEOF(.game_rodata_ccd00) == 0xB0, "game_CCD00 string and switch table extent changed")
ASSERT(SIZEOF(.game_rodata_c3e20) == 0x80, "game_C3E20 table extent changed")
ASSERT(SIZEOF(.game_rodata_c4dc0) == 0x4F0, "game_C4DC0 command switch table and constant extent changed")

ASSERT(SIZEOF(.game_rodata_981e0_0) == 0x204,
       "game_981E0 tables at 80099A30 extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_204) == 0x18,
       "game_981E0 literals at 80099C34 extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_21c) == 0x44, "game_981E0 thrown_object_create first table extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_260) == 0x8, "game_981E0 thrown_object_create literal extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_268) == 0x40, "game_981E0 thrown_object_create second table extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_2a8) == 0x10, "game_981E0 actor_event_throw_object leading literal extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_2b8) == 0x48, "game_981E0 actor_event_throw_object table extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_300) == 0x24,
       "game_981E0 literals at 80099D30 extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_324) == 0x38, "game_981E0 actor_event_ground_effect table extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_35c) == 0x1C4,
       "game_981E0 literals at 80099D8C extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_520) == 0x18, "game_981E0 animation_end_play_follow_up first table extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_538) == 0x12C, "game_981E0 animation_end_play_follow_up second table extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_664) == 0x80,
       "game_981E0 literals at 8009A094 extent changed")

ASSERT(SIZEOF(.game_rodata_entrypoint) == 0x14, "entrypoint table extent changed")
ASSERT(SIZEOF(.game_rodata_2df70) == 0xA0, "level_geometry sky_init_level table extent changed")
__game_rodata_2df70_payload_size = 0x9C;
ASSERT(SIZEOF(.game_rodata_30e90) == 0x8, "placed_object_loading literal extent changed")
ASSERT(SIZEOF(.game_rodata_32740) == 0x14, "camera_setup constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_33990) == 0x28, "game_33990 table extent changed")
ASSERT(SIZEOF(.game_rodata_34f20) == 0xB4, "level_start table extent changed")
ASSERT(SIZEOF(.game_rodata_357f0) == 0x30, "zone_sampling func_15008340 literal extent changed")
__game_rodata_357f0_payload_size = 0x24;

ASSERT(SIZEOF(.game_rodata_c98f0) == 0x30, "game_C98F0 table extent changed")

ASSERT(SIZEOF(.game_rodata_3ba70) == 0x50, "level_effect_defaults table extent changed")
ASSERT(SIZEOF(.game_rodata_3c740) == 0xCC, "level_init_dog_fish descriptor literal extent changed")
ASSERT(SIZEOF(.game_rodata_39750) == 0xD4, "zone_model_and_sprite_spawns table and literal pool extent changed")

ASSERT(SIZEOF(.game_rodata_20b0d0) == 0x520, "game_20B0D0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_215960) == 0x7C, "game_215960 table and literal extent changed")

ASSERT(SIZEOF(.game_rodata_138b40) == 0x8C, "game_138B40 table extent changed")

ASSERT(SIZEOF(.game_rodata_10e510) == 0x48, "game_10E510 table and literal extent changed")

ASSERT(SIZEOF(.game_rodata_109220) == 0xB4, "game_109220 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_10a350) == 0x4, "game_10A350 literal extent changed")
ASSERT(SIZEOF(.game_rodata_db750) == 0x10, "game_DB750 literal extent changed")
ASSERT(SIZEOF(.game_rodata_dba60) == 0x28, "game_DBA60 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_eb020) == 0x4, "game_EB020 literal extent changed")
ASSERT(SIZEOF(.game_rodata_108320) == 0x10, "game_108320 constant pool extent changed")

ASSERT(SIZEOF(.game_rodata_ec420) == 0xB4, "game_EC420 table and literal extent changed")

ASSERT(SIZEOF(.game_rodata_90840) == 0x364, "game_90840 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_173d40) == 0x84, "game_173D40 .rodata extent changed")

/* Burst velocity literals own one word; remaining input bytes are zero alignment. */
ASSERT(SIZEOF(.game_rodata_f3270) == 0x34, "game_F3270 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_f3ba0) == 0x34, "game_F3BA0 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_1d6e80) == 0xA4, "game_1D6E80 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d8de0) == 0xC, "game_1D8DE0 particle speed literal extent changed")
ASSERT(SIZEOF(.game_rodata_1fbb80) == 0x18, "game_1FBB80 rain emitter literal extent changed")
ASSERT(SIZEOF(.game_rodata_1fc5d0) == 0xC, "game_1FC5D0 func_151CF120 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1fc830) == 0x88, "game_1FC830 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_1fea80) == 0x8, "game_1FEA80 func_151D15D0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1ff760) == 0x90, "game_1FF760 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_188440) == 0x4C, "game_188440 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1b8b60) == 0x10, "game_1B8B60 literal extent changed")
ASSERT(SIZEOF(.game_rodata_e4ff0) == 0x74, "game_E4FF0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_e6a10) == 0x30, "game_E6A10 literal extent changed")
__game_rodata_e6a10_payload_size = 0x30;
ASSERT(SIZEOF(.game_rodata_1cbe20) == 0x1C, "game_1CBE20 .rodata extent changed")

ASSERT(SIZEOF(.game_rodata_f15d0) == 0xA4, "game_F15D0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_f21d0) == 0xC, "game_F21D0 wave literal extent changed")
ASSERT(SIZEOF(.game_rodata_f2820) == 0x4, "game_F2820 trail width literal extent changed")
ASSERT(SIZEOF(.game_rodata_12c1e0) == 0xE0, "game_12C1E0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1dd500) == 0x1E0, "game_1DD500 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1def60) == 0x1C, "game_1DEF60 literal extent changed")
ASSERT(SIZEOF(.game_rodata_71820) == 0x2C, "game_71820 look-at literal extent changed")
ASSERT(SIZEOF(.game_rodata_2062d0) == 0x1D8, "game_2062D0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_360a0) == 0x18, "spray_emitter_diameter descriptor literal extent changed")
ASSERT(SIZEOF(.game_rodata_36680) == 0x7C, "zone_lights_and_ground_sprites table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_113d60) == 0x258, "game_113D60 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_fd1d0) == 0xC, "captions prompt literal extent changed")
ASSERT(SIZEOF(.game_rodata_1a20a0) == 0x4C, "game_1A20A0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1a48c0) == 0x14, "game_1A48C0 vertex effect literal extent changed")
ASSERT(SIZEOF(.game_rodata_1a5440) == 0x4, "game_1A5440 func_15178268 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1a5c00) == 0x4, "game_1A5C00 swarm_update literal extent changed")
ASSERT(SIZEOF(.game_rodata_1199d0) == 0x20, "game_1199D0 smoke literal extent changed")
ASSERT(SIZEOF(.game_rodata_11a680) == 0x60, "game_11A680 trajectory and camera-aim literal extent changed")
ASSERT(SIZEOF(.game_rodata_1570e0) == 0x30, "game_1570E0 func_15129C30 literal extent changed")
ASSERT(SIZEOF(.game_rodata_157840) == 0x4C, "game_157840 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_159940) == 0x3C, "game_159940 camera orbit literal extent changed")
ASSERT(SIZEOF(.game_rodata_15aba0) == 0x20, "game_15ABA0 envelope wave literal extent changed")
ASSERT(SIZEOF(.game_rodata_1f3780) == 0x124, "game_1F3780 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_155c90) == 0x20, "game_155C90 camera blend literal extent changed")
ASSERT(SIZEOF(.game_rodata_13d350) == 0x1A8, "sky_render table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_139410) == 0x4, "game_139410 func_1510C8A8 literal extent changed")
ASSERT(SIZEOF(.game_rodata_13ae20) == 0x28, "game_13AE20 func_1510DA84 literal extent changed")
ASSERT(SIZEOF(.game_rodata_13bb20) == 0x50, "game_13BB20 surface height literal extent changed")
ASSERT(SIZEOF(.game_rodata_13f9d0_0) == 0x8,
       "game_13F9D0 func_15112520 literal extent changed")
ASSERT(SIZEOF(.game_rodata_13f9d0_8) == 0x4,
       "game_13F9D0 func_1511473C literal extent changed")
ASSERT(SIZEOF(.game_rodata_142560) == 0x28, "game_142560 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_142a70) == 0x10, "game_142A70 mover and heading literal extent changed")
ASSERT(SIZEOF(.game_rodata_143870) == 0x24, "game_143870 func_1511650C literal extent changed")
ASSERT(SIZEOF(.game_rodata_1ed0f0) == 0x98, "game_1ED0F0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1eb6c0) == 0x14, "game_1EB6C0 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_135d00) == 0x38, "game_135D00 billboard literal extent changed")
ASSERT(SIZEOF(.game_rodata_1368c0) == 0x1E8, "game_1368C0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_eeb70) == 0x14, "game_EEB70 motion literal extent changed")
ASSERT(SIZEOF(.game_rodata_476d0) == 0x28, "view_render_setup view literal extent changed")
ASSERT(SIZEOF(.game_rodata_487d0) == 0x10, "view_light_direction camera literal extent changed")
ASSERT(SIZEOF(.game_rodata_ddf10) == 0x38, "game_DDF10 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_e35c0) == 0x10, "game_E35C0 effect literal extent changed")
ASSERT(SIZEOF(.game_rodata_fc5f0) == 0x18, "game_FC5F0 particle literal extent changed")
ASSERT(SIZEOF(.game_rodata_ee710) == 0x14, "game_EE710 footstep dust literal extent changed")
ASSERT(SIZEOF(.game_rodata_fc9e0) == 0x18, "game_FC9E0 burst spawn literal extent changed")
ASSERT(SIZEOF(.game_rodata_1a6360) == 0x1C, "game_1A6360 table extent changed")
ASSERT(SIZEOF(.game_rodata_1a7260) == 0xC, "game_1A7260 index table extent changed")
ASSERT(SIZEOF(.game_rodata_ffba0) == 0x28, "game_FFBA0 colour table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_100810) == 0x6C, "game_100810 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1028f0) == 0x9C, "game_1028F0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_105fc0) == 0xA0, "game_105FC0 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_holtenrope) == 0x3C, "holtenrope .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_characterflamethrower) == 0x464, "characterflamethrower table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_effects_sight_0) == 0x8,
       "effects_sight tables at 800AAC30 extent changed")
ASSERT(SIZEOF(.game_rodata_effects_sight_144) == 0x48,
       "effects_sight literals at 800AAC38 extent changed")
ASSERT(SIZEOF(.game_rodata_effects_sight_8) == 0x13C,
       "effects_sight tables at 800AAC80 extent changed")
ASSERT(SIZEOF(.game_rodata_effects_sight_18c) == 0xCC, "effects_sight sight_create_for_action table extent changed")
ASSERT(SIZEOF(.game_rodata_effects_sight_258) == 0x54,
       "effects_sight literals at 800AAE88 extent changed")
ASSERT(SIZEOF(.game_rodata_e7970) == 0x2C, "game_E7970 particle literal extent changed")
ASSERT(SIZEOF(.game_rodata_1cc440) == 0x24, "game_1CC440 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_177b50) == 0xE4, "game_177B50 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_17caf0) == 0x50, "game_17CAF0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_183640) == 0x14, "game_183640 constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_1865d0) == 0x7C, "game_1865D0 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_1ef500) == 0xB8, "game_1EF500 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_19f150) == 0x18C, "game_19F150 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_19a8b0) == 0x88, "game_19A8B0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_19e040) == 0x130,
       "game_19E040 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_eee70) == 0x20, "game_EEE70 constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_ef410_0) == 0x64, "game_EF410 literals at 800A0230 extent changed")
ASSERT(SIZEOF(.game_rodata_ef410_64) == 0x78, "game_EF410 literals at 800A02A0 extent changed")
ASSERT(SIZEOF(.game_rodata_ef410_dc) == 0x1C, "game_EF410 literals at 800A0320 extent changed")
ASSERT(SIZEOF(.game_rodata_1ac2f0) == 0x64, "game_1AC2F0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_14bc30_0) == 0x38, "game_14BC30 func_1511E780 table extent changed")
ASSERT(SIZEOF(.game_rodata_14bc30_38) == 0x18, "game_14BC30 func_1511E780 literal extent changed")
ASSERT(SIZEOF(.game_rodata_14bc30_50) == 0x8, "game_14BC30 func_1511E780 double extent changed")
ASSERT(SIZEOF(.game_rodata_ac030) == 0x458, "game_AC030 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_77be0) == 0xC4, "game_77BE0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_79f10) == 0x138,
       "game_79F10 player_update/func_150511E8/func_15051558/func_1505210C literal extent changed")
ASSERT(SIZEOF(.game_rodata_14d110) == 0x9C, "game_14D110 camera turn literal extent changed")
ASSERT(SIZEOF(.game_rodata_14ee80_0) == 0x8,
       "game_14EE80 constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_14ee80_8) == 0x4,
       "game_14EE80 camera_turn_to_yaw literal extent changed")
ASSERT(SIZEOF(.game_rodata_1b5370) == 0xC, "game_1B5370 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1b81d0) == 0x24,
       "game_1B81D0 particle literal extent changed")
ASSERT(SIZEOF(.game_rodata_fa360) == 0x98,
       "game_FA360 drift literal extent changed")
ASSERT(SIZEOF(.game_rodata_fb060) == 0x34, "game_FB060 literal extent changed")
ASSERT(SIZEOF(.game_rodata_fb600) == 0x14, "game_FB600 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_123d40) == 0x10,
       "game_123D40 spawn literal extent changed")
ASSERT(SIZEOF(.game_rodata_124260) == 0xC, "game_124260 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_1dbd40) == 0x24,
       "game_1DBD40 emission literal extent changed")
ASSERT(SIZEOF(.game_rodata_1dc150) == 0x24, "game_1DC150 literal extent changed")
ASSERT(SIZEOF(.game_rodata_200930) == 0xD8, "game_200930 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_12ccf0) == 0x6C, "game_12CCF0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_11d030) == 0x14,
       "game_11D030 motion literal extent changed")
ASSERT(SIZEOF(.game_rodata_131f30) == 0x84, "game_131F30 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_68c70) == 0x170, "game_68C70 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_6b320) == 0xA0, "game_6B320 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_124920) == 0x38, "game_124920 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_125a50) == 0x5C, "game_125A50 actor_impact_white_sparks/damage_stages_advance literal extent changed")
ASSERT(SIZEOF(.game_rodata_127060_0) == 0x70,
       "game_127060 tables at 800A1CC0 extent changed")
ASSERT(SIZEOF(.game_rodata_127060_70) == 0x64,
       "game_127060 burst and transform literal extent changed")
ASSERT(SIZEOF(.game_rodata_128d70) == 0x110, "game_128D70 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_f44d0) == 0x18,
       "game_F44D0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_f52b0) == 0x8,
       "game_F52B0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_f5d80) == 0xDC, "game_F5D80 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1f2730) == 0x70, "game_1F2730 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1e9a30) == 0x54, "game_1E9A30 literal extent changed")
ASSERT(SIZEOF(.game_rodata_49d30) == 0x60, "game_49D30 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_197f20) == 0x114, "game_197F20 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_40490) == 0x138, "zone_effect_setup table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_3df10) == 0x64, "level_init_lab spawn table and constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_3e890) == 0x68, "level_init_throne_room constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_3f820_0) == 0x4,
       "projection_footsteps_and_sparks effects_init_projection literal extent changed")
ASSERT(SIZEOF(.game_rodata_3f820_4) == 0x4,
       "projection_footsteps_and_sparks barn_arena_create_sparking_walls literal extent changed")
ASSERT(SIZEOF(.game_rodata_a28b0) == 0xF0, "game_A28B0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_dc6b0) == 0x74, "game_DC6B0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_c2350) == 0x14, "game_C2350 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_12b7d0) == 0x48, "game_12B7D0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_12bd10) == 0x50, "game_12BD10 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_83300) == 0x278, "game_83300 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d0840) == 0x18, "game_1D0840 missile_smoke_trail_update literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d2b10) == 0x20, "game_1D2B10 flame_emitter_update and flame_column_create literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d3ab0) == 0x10,
       "game_1D3AB0 constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_1ce2f0) == 0x1C, "game_1CE2F0 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_f9430) == 0xBC, "game_F9430 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_64120) == 0x960, "game_64120 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_20a290) == 0x18, "game_20A290 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1fa770) == 0x110, "game_1FA770 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_112f90) == 0x18,
       "game_112F90 func_150E5AE0 literal extent changed")

ASSERT(SIZEOF(.game_rodata_1179b0) == 0x24,
       "game_1179B0 velocity literal extent changed")

ASSERT(SIZEOF(.game_rodata_169510) == 0x724, "game_169510 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_16dc80) == 0x30, "game_16DC80 corner colour table and flare_beam_build_vertices literal extent changed")
ASSERT(SIZEOF(.game_rodata_1b0740) == 0x74, "game_1B0740 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1b1600) == 0x34, "game_1B1600 shadow literal extent changed")

ASSERT(SIZEOF(.game_rodata_blood) == 0xD88, "effects/blood table and literal extent changed")

ASSERT(SIZEOF(.game_rodata_camera_camera) == 0x100, "camera_camera table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_18a8f0_0) == 0x8,
       "game_18A8F0 clamp literal extent changed")
ASSERT(SIZEOF(.game_rodata_18a8f0_8) == 0x8,
       "game_18A8F0 func_1515F850 and func_1515FC60 literal extent changed")

ASSERT(SIZEOF(.game_rodata_1b8f40) == 0x30, "game_1B8F40 table extent changed")
ASSERT(SIZEOF(.game_rodata_1b9210) == 0x4, "game_1B9210 func_1518BD60 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1ba1d0) == 0x10, "game_1BA1D0 ring burst literal extent changed")


ASSERT(SIZEOF(.game_rodata_116d40) == 0x20, "game_116D40 constant pool extent changed")

ASSERT(SIZEOF(.game_rodata_10d7b0_0) == 0x30,
       "game_10D7B0 tables at 800A0F70 extent changed")
ASSERT(SIZEOF(.game_rodata_10d7b0_30) == 0x24,
       "game_10D7B0 literal extent changed")

ASSERT(SIZEOF(.game_rodata_1188e0) == 0x70, "game_1188E0 table and literal extent changed")

ASSERT(SIZEOF(.game_rodata_97aa0) == 0x1C, "game_97AA0 constant pool extent changed")

ASSERT(SIZEOF(.game_rodata_de5a0) == 0x30, "game_DE5A0 constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_df2d0) == 0x20, "game_DF2D0 scatter_smoke_vent_update literal extent changed")
ASSERT(SIZEOF(.game_rodata_pipeexplode) == 0x294, "pipeexplode table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_e0f60) == 0x24, "game_E0F60 table and literal extent changed")

ASSERT(SIZEOF(.game_rodata_133190) == 0x18, "game_133190 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_1355d0) == 0x18, "game_1355D0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_135780) == 0x18, "game_135780 constant pool extent changed")

ASSERT(SIZEOF(.game_rodata_191c30) == 0x144, "game_191C30 constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_193130) == 0x4, "game_193130 constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_1944c0) == 0x8, "game_1944C0 moving_effect_draw literal extent changed")
ASSERT(SIZEOF(.game_rodata_197120) == 0x1C, "game_197120 constant pool extent changed")

ASSERT(SIZEOF(.game_rodata_1bb950) == 0x8, "game_1BB950 func_1518E73C literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d4ac0) == 0xC, "game_1D4AC0 constant pool extent changed")

ASSERT(SIZEOF(.game_rodata_1e58b0) == 0x4C, "game_1E58B0 table and literal extent changed")

ASSERT(SIZEOF(.game_rodata_1e37d0) == 0x28, "game_1E37D0 table and literal extent changed")

ASSERT(SIZEOF(.game_rodata_1e6260) == 0x88, "game_1E6260 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1e6b40) == 0x10, "game_1E6B40 literal extent changed")

ASSERT(SIZEOF(.game_rodata_1e9820) == 0x14, "game_1E9820 constant pool extent changed")

ASSERT(SIZEOF(.game_rodata_48fd0) == 0x3C, "controller_rumble_and_saves .rodata extent changed")

ASSERT(SIZEOF(.game_rodata_light) == 0x484, "light table and literal extent changed")

ASSERT(SIZEOF(.game_rodata_185560_data) == 0x200, "game_185560 .data extent changed")
__game_rodata_185560_data_payload_size = 0x1FC;
ASSERT(SIZEOF(.game_rodata_305D0_data) == 0x20, "game_305D0 .data extent changed")
__game_rodata_305D0_data_payload_size = 0x14;
ASSERT(SIZEOF(.game_rodata_32F10_data) == 0x70, "level_camera_callbacks .data extent changed")
__game_rodata_32F10_data_payload_size = 0x6C;
ASSERT(SIZEOF(.game_rodata_33990_data) == 0x20, "game_33990 .data extent changed")
__game_rodata_33990_data_payload_size = 0x14;
ASSERT(SIZEOF(.game_rodata_35D20_data) == 0x10, "effect_reset_callbacks .data extent changed")
__game_rodata_35D20_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_36680_data) == 0x1B0, "zone_lights_and_ground_sprites .data extent changed")
__game_rodata_36680_data_payload_size = 0x1AC;
ASSERT(SIZEOF(.game_rodata_3B920_data) == 0xA0, "level_effect_setup .data extent changed")
__game_rodata_3B920_data_payload_size = 0x98;
ASSERT(SIZEOF(.game_rodata_40490_data) == 0x150, "zone_effect_setup .data extent changed")
__game_rodata_40490_data_payload_size = 0x148;
ASSERT(SIZEOF(.game_rodata_42DD0_data) == 0x10, "font_loading .data extent changed")
__game_rodata_42DD0_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_45B80_data) == 0x10, "game_main_loop .data extent changed")
__game_rodata_45B80_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_48B10_data) == 0x20, "actor_vertex_colors .data extent changed")
__game_rodata_48B10_data_payload_size = 0x14;
ASSERT(SIZEOF(.game_rodata_48FD0_data) == 0x10, "controller_rumble_and_saves .data extent changed")
__game_rodata_48FD0_data_payload_size = 0xC;
ASSERT(SIZEOF(.game_rodata_49D30_data) == 0x90, "game_49D30 .data extent changed")
__game_rodata_49D30_data_payload_size = 0x88;
ASSERT(SIZEOF(.game_rodata_50D20_data) == 0x10, "game_50D20 .data extent changed")
__game_rodata_50D20_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_50D80_data) == 0x50, "game_50D80 .data extent changed")
__game_rodata_50D80_data_payload_size = 0x4C;
ASSERT(SIZEOF(.game_rodata_58F80_data) == 0x60, "game_58F80 .data extent changed")
__game_rodata_58F80_data_payload_size = 0x58;
ASSERT(SIZEOF(.game_rodata_5D2C0_data) == 0x70, "game_5D2C0 .data extent changed")
__game_rodata_5D2C0_data_payload_size = 0x64;
ASSERT(SIZEOF(.game_rodata_63A20_data) == 0x30, "game_63A20 .data extent changed")
__game_rodata_63A20_data_payload_size = 0x30;
ASSERT(SIZEOF(.game_rodata_64120_data) == 0x90, "game_64120 .data extent changed")
__game_rodata_64120_data_payload_size = 0x8C;
ASSERT(SIZEOF(.game_rodata_6A3D0_data) == 0x20, "game_6A3D0 .data extent changed")
__game_rodata_6A3D0_data_payload_size = 0x14;
ASSERT(SIZEOF(.game_rodata_6B320_data) == 0x50, "game_6B320 .data extent changed")
__game_rodata_6B320_data_payload_size = 0x48;
ASSERT(SIZEOF(.game_rodata_6CEA0_data) == 0x30, "game_6CEA0 .data extent changed")
__game_rodata_6CEA0_data_payload_size = 0x24;
ASSERT(SIZEOF(.game_rodata_6D800_data) == 0x410, "game_6D800 .data extent changed")
__game_rodata_6D800_data_payload_size = 0x404;
ASSERT(SIZEOF(.game_rodata_6E770_data) == 0x1060, "game_6E770 .data extent changed")
__game_rodata_6E770_data_payload_size = 0x1060;
ASSERT(SIZEOF(.game_rodata_6EA90_data) == 0x70, "game_6EA90 .data extent changed")
__game_rodata_6EA90_data_payload_size = 0x68;
ASSERT(SIZEOF(.game_rodata_70200_data) == 0x300, "game_70200 .data extent changed")
__game_rodata_70200_data_payload_size = 0x2F4;
ASSERT(SIZEOF(.game_rodata_71820_data) == 0x20, "game_71820 .data extent changed")
__game_rodata_71820_data_payload_size = 0x20;
ASSERT(SIZEOF(.game_rodata_75A90_data) == 0x110, "game_75A90 .data extent changed")
__game_rodata_75A90_data_payload_size = 0x108;
ASSERT(SIZEOF(.game_rodata_75FC0_data) == 0x20, "game_75FC0 .data extent changed")
__game_rodata_75FC0_data_payload_size = 0x1C;
ASSERT(SIZEOF(.game_rodata_770F0_data) == 0x10, "game_770F0 .data extent changed")
__game_rodata_770F0_data_payload_size = 0xC;
ASSERT(SIZEOF(.game_rodata_83300_data) == 0x40, "game_83300 .data extent changed")
__game_rodata_83300_data_payload_size = 0x34;
ASSERT(SIZEOF(.game_rodata_90840_data) == 0x10, "game_90840 .data extent changed")
__game_rodata_90840_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_97F90_data) == 0x40, "game_97F90 .data extent changed")
__game_rodata_97F90_data_payload_size = 0x3C;
ASSERT(SIZEOF(.game_rodata_981E0_data) == 0x5E0, "game_981E0 .data extent changed")
__game_rodata_981E0_data_payload_size = 0x5D8;
ASSERT(SIZEOF(.game_rodata_A28B0_data) == 0x370, "game_A28B0 .data extent changed")
__game_rodata_A28B0_data_payload_size = 0x370;
ASSERT(SIZEOF(.game_rodata_A9D90_data) == 0x20, "game_A9D90 .data extent changed")
__game_rodata_A9D90_data_payload_size = 0x20;
ASSERT(SIZEOF(.game_rodata_AC030_data) == 0xC0, "game_AC030 .data extent changed")
__game_rodata_AC030_data_payload_size = 0xBC;
ASSERT(SIZEOF(.game_rodata_AE1D0_data) == 0x30, "game_AE1D0 .data extent changed")
__game_rodata_AE1D0_data_payload_size = 0x30;
ASSERT(SIZEOF(.game_rodata_AEB40_data) == 0x5B0, "game_AEB40 .data extent changed")
__game_rodata_AEB40_data_payload_size = 0x5AC;
ASSERT(SIZEOF(.game_rodata_B21B0_data) == 0x20, "game_B21B0 whole .data section changed")
ASSERT(SIZEOF(.game_rodata_B3020_data) == 0x10, "game_B3020 .data extent changed")
__game_rodata_B3020_data_payload_size = 0x10;
ASSERT(SIZEOF(.game_rodata_B4080_data) == 0xF0, "game_B4080 .data extent changed")
__game_rodata_B4080_data_payload_size = 0xE4;
ASSERT(SIZEOF(.game_rodata_BC510_data) == 0x40, "game_BC510 .data extent changed")
__game_rodata_BC510_data_payload_size = 0x3C;
ASSERT(SIZEOF(.game_rodata_C2350_data) == 0x40, "game_C2350 .data extent changed")
__game_rodata_C2350_data_payload_size = 0x40;
ASSERT(SIZEOF(.game_rodata_D5650_data) == 0x70, "game_D5650 .data extent changed")
__game_rodata_D5650_data_payload_size = 0x6C;
ASSERT(SIZEOF(.game_rodata_DAE50_data) == 0x10, "game_DAE50 .data extent changed")
__game_rodata_DAE50_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_DAFA0_data) == 0x120, "game_DAFA0 .data extent changed")
__game_rodata_DAFA0_data_payload_size = 0x11C;
ASSERT(SIZEOF(.game_rodata_DBA60_data) == 0x10, "game_DBA60 .data extent changed")
__game_rodata_DBA60_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_pipeexplode_data) == 0x10, "pipeexplode .data extent changed")
__game_rodata_pipeexplode_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_E3C90_data) == 0x10, "game_E3C90 .data extent changed")
__game_rodata_E3C90_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_E8090_data) == 0x10, "game_E8090 .data extent changed")
__game_rodata_E8090_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_F2820_data) == 0x70, "game_F2820 .data extent changed")
ASSERT(SIZEOF(.game_rodata_F3270_data) == 0x10, "game_F3270 .data extent changed")
__game_rodata_F3270_data_payload_size = 0xC;
ASSERT(SIZEOF(.game_rodata_F3BA0_data) == 0x10, "game_F3BA0 .data extent changed")
__game_rodata_F3BA0_data_payload_size = 0xC;
ASSERT(SIZEOF(.game_rodata_F4D20_data) == 0x10, "game_F4D20 .data extent changed")
__game_rodata_F4D20_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_F52B0_data) == 0x10, "game_F52B0 .data extent changed")
__game_rodata_F52B0_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_F5800_data) == 0x10, "game_F5800 .data extent changed")
__game_rodata_F5800_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_F5D80_data) == 0x50, "game_F5D80 .data extent changed")
__game_rodata_F5D80_data_payload_size = 0x48;
ASSERT(SIZEOF(.game_rodata_FA360_data) == 0x20, "game_FA360 .data extent changed")
__game_rodata_FA360_data_payload_size = 0x18;
ASSERT(SIZEOF(.game_rodata_FC9E0_data) == 0x10, "game_FC9E0 .data extent changed")
__game_rodata_FC9E0_data_payload_size = 0x10;
ASSERT(SIZEOF(.game_rodata_FD1D0_data) == 0x20, "captions .data extent changed")
__game_rodata_FD1D0_data_payload_size = 0x18;
ASSERT(SIZEOF(.game_rodata_FDD70_data) == 0x30, "game_FDD70 .data extent changed")
__game_rodata_FDD70_data_payload_size = 0x24;
ASSERT(SIZEOF(.game_rodata_104AE0_data) == 0x10, "game_104AE0 .data extent changed")
__game_rodata_104AE0_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_108320_data) == 0x40, "game_108320 .data extent changed")
__game_rodata_108320_data_payload_size = 0x3C;
ASSERT(SIZEOF(.game_rodata_10B7D0_data) == 0x10, "game_10B7D0 .data extent changed")
__game_rodata_10B7D0_data_payload_size = 0x10;
ASSERT(SIZEOF(.game_rodata_10C170_data) == 0x20, "game_10C170 .data extent changed")
__game_rodata_10C170_data_payload_size = 0x18;
ASSERT(SIZEOF(.game_rodata_10ED10_data) == 0x50, "game_10ED10 .data extent changed")
__game_rodata_10ED10_data_payload_size = 0x50;
ASSERT(SIZEOF(.game_rodata_10EF60_data) == 0x20, "game_10EF60 .data extent changed")
__game_rodata_10EF60_data_payload_size = 0x20;
ASSERT(SIZEOF(.game_rodata_112F90_data) == 0x10, "game_112F90 .data extent changed")
__game_rodata_112F90_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_1136E0_data) == 0x10, "game_1136E0 .data extent changed")
__game_rodata_1136E0_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_113D60_data) == 0x70, "game_113D60 .data extent changed")
__game_rodata_113D60_data_payload_size = 0x68;
ASSERT(SIZEOF(.game_rodata_118670_data) == 0x10, "game_118670 .data extent changed")
__game_rodata_118670_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_1188E0_data) == 0x30, "game_1188E0 .data extent changed")
__game_rodata_1188E0_data_payload_size = 0x30;
ASSERT(SIZEOF(.game_rodata_1199D0_data) == 0x30, "game_1199D0 .data extent changed")
__game_rodata_1199D0_data_payload_size = 0x24;
ASSERT(SIZEOF(.game_rodata_11D830_data) == 0x10, "game_11D830 .data extent changed")
__game_rodata_11D830_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_121A20_data) == 0x20, "game_121A20 .data extent changed")
__game_rodata_121A20_data_payload_size = 0x1C;
ASSERT(SIZEOF(.game_rodata_122650_data) == 0x10, "game_122650 .data extent changed")
__game_rodata_122650_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_126BD0_data) == 0x10, "game_126BD0 .data extent changed")
__game_rodata_126BD0_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_127060_data) == 0x10, "game_127060 .data extent changed")
__game_rodata_127060_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_12B250_data) == 0x10, "game_12B250 .data extent changed")
__game_rodata_12B250_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_12B7D0_data) == 0x10, "game_12B7D0 .data extent changed")
__game_rodata_12B7D0_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_12BD10_data) == 0x10, "game_12BD10 .data extent changed")
__game_rodata_12BD10_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_12CCF0_data) == 0x10, "game_12CCF0 .data extent changed")
__game_rodata_12CCF0_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_12D7F0_data) == 0x10, "game_12D7F0 .data extent changed")
__game_rodata_12D7F0_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_130240_data) == 0x10, "game_130240 .data extent changed")
__game_rodata_130240_data_payload_size = 0x10;
ASSERT(SIZEOF(.game_rodata_133190_data) == 0x70, "game_133190 .data extent changed")
__game_rodata_133190_data_payload_size = 0x64;
ASSERT(SIZEOF(.game_rodata_135D00_data) == 0x10, "game_135D00 .data extent changed")
__game_rodata_135D00_data_payload_size = 0x10;
ASSERT(SIZEOF(.game_rodata_1368C0_data) == 0x10, "game_1368C0 .data extent changed")
__game_rodata_1368C0_data_payload_size = 0xC;
ASSERT(SIZEOF(.game_rodata_13AE20_data) == 0x60, "game_13AE20 .data extent changed")
__game_rodata_13AE20_data_payload_size = 0x60;
ASSERT(SIZEOF(.game_rodata_13BB20_data) == 0x10, "game_13BB20 .data extent changed")
__game_rodata_13BB20_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_13D350_data) == 0xD0, "sky_render .data extent changed")
__game_rodata_13D350_data_payload_size = 0xD0;
ASSERT(SIZEOF(.game_rodata_1570E0_data) == 0x30, "game_1570E0 .data extent changed")
ASSERT(SIZEOF(.game_rodata_157840_data) == 0x30, "game_157840 .data extent changed")
__game_rodata_157840_data_payload_size = 0x24;
ASSERT(SIZEOF(.game_rodata_15D6E0_data) == 0x90, "game_15D6E0 .data extent changed")
__game_rodata_15D6E0_data_payload_size = 0x90;
ASSERT(SIZEOF(.game_rodata_15D730_data) == 0x1B0, "game_15D730 .data extent changed")
__game_rodata_15D730_data_payload_size = 0x1A4;
ASSERT(SIZEOF(.game_rodata_15F680_data) == 0x170, "game_15F680 .data extent changed")
__game_rodata_15F680_data_payload_size = 0x16C;
ASSERT(SIZEOF(.game_rodata_blood_data) == 0x1A0, "blood .data extent changed")
__game_rodata_blood_data_payload_size = 0x19C;
ASSERT(SIZEOF(.game_rodata_168A90_data) == 0xB0, "game_168A90 .data extent changed")
__game_rodata_168A90_data_payload_size = 0xA4;
ASSERT(SIZEOF(.game_rodata_169510_data) == 0x320, "game_169510 .data extent changed")
__game_rodata_169510_data_payload_size = 0x320;
ASSERT(SIZEOF(.game_rodata_16DC80_data) == 0xF0, "game_16DC80 .data extent changed")
__game_rodata_16DC80_data_payload_size = 0xEC;
ASSERT(SIZEOF(.game_rodata_16EE20_data) == 0x150, "game_16EE20 .data extent changed")
__game_rodata_16EE20_data_payload_size = 0x14C;
ASSERT(SIZEOF(.game_rodata_174BF0_data) == 0x210, "game_174BF0 .data extent changed")
__game_rodata_174BF0_data_payload_size = 0x208;
ASSERT(SIZEOF(.game_rodata_175250_data) == 0x90, "game_175250 .data extent changed")
__game_rodata_175250_data_payload_size = 0x84;
ASSERT(SIZEOF(.game_rodata_1765E0_data) == 0x590, "game_1765E0 .data extent changed")
__game_rodata_1765E0_data_payload_size = 0x590;
ASSERT(SIZEOF(.game_rodata_1797A0_data) == 0x70, "game_1797A0 .data extent changed")
__game_rodata_1797A0_data_payload_size = 0x68;
ASSERT(SIZEOF(.game_rodata_179F30_data) == 0x1F0, "game_179F30 .data extent changed")
__game_rodata_179F30_data_payload_size = 0x1E8;
ASSERT(SIZEOF(.game_rodata_17CAF0_data) == 0x10, "game_17CAF0 .data extent changed")
__game_rodata_17CAF0_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_182140_data) == 0xC0, "game_182140 .data extent changed")
__game_rodata_182140_data_payload_size = 0xB8;
ASSERT(SIZEOF(.game_rodata_182C30_data) == 0x10, "game_182C30 .data extent changed")
__game_rodata_182C30_data_payload_size = 0x10;
ASSERT(SIZEOF(.game_rodata_183640_data) == 0x20, "game_183640 .data extent changed")
__game_rodata_183640_data_payload_size = 0x18;
ASSERT(SIZEOF(.game_rodata_1844C0_data) == 0x70, "game_1844C0 .data extent changed")
__game_rodata_1844C0_data_payload_size = 0x70;
ASSERT(SIZEOF(.game_rodata_1861B0_data) == 0x70, "game_1861B0 .data extent changed")
__game_rodata_1861B0_data_payload_size = 0x70;
ASSERT(SIZEOF(.game_rodata_1865D0_data) == 0x10, "game_1865D0 .data extent changed")
__game_rodata_1865D0_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_188F90_data) == 0x30, "game_188F90 .data extent changed")
__game_rodata_188F90_data_payload_size = 0x30;
ASSERT(SIZEOF(.game_rodata_1897A0_data) == 0x10, "game_1897A0 .data extent changed")
__game_rodata_1897A0_data_payload_size = 0xC;
ASSERT(SIZEOF(.game_rodata_18A8F0_data) == 0x40, "game_18A8F0 .data extent changed")
__game_rodata_18A8F0_data_payload_size = 0x3C;
ASSERT(SIZEOF(.game_rodata_colourframebuffer_data) == 0x20, "colourframebuffer .data extent changed")
__game_rodata_colourframebuffer_data_payload_size = 0x20;
ASSERT(SIZEOF(.game_rodata_light_data) == 0x2A0, "light .data extent changed")
__game_rodata_light_data_payload_size = 0x294;
ASSERT(SIZEOF(.game_rodata_191C30_data) == 0x10, "game_191C30 .data extent changed")
__game_rodata_191C30_data_payload_size = 0xC;
ASSERT(SIZEOF(.game_rodata_193430_data) == 0x40, "game_193430 .data extent changed")
__game_rodata_193430_data_payload_size = 0x38;
ASSERT(SIZEOF(.game_rodata_193E50_data) == 0xA0, "game_193E50 .data extent changed")
__game_rodata_193E50_data_payload_size = 0x98;
ASSERT(SIZEOF(.game_rodata_1944C0_data) == 0x16F0, "game_1944C0 .data extent changed")
__game_rodata_1944C0_data_payload_size = 0x16F0;
ASSERT(SIZEOF(.game_rodata_19A8B0_data) == 0xB0, "game_19A8B0 .data extent changed")
__game_rodata_19A8B0_data_payload_size = 0xA8;
ASSERT(SIZEOF(.game_rodata_19EDA0_data) == 0x10, "game_19EDA0 .data extent changed")
__game_rodata_19EDA0_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_19F150_data) == 0x40, "game_19F150 .data extent changed")
__game_rodata_19F150_data_payload_size = 0x40;
ASSERT(SIZEOF(.game_rodata_1A0790_data) == 0x90, "game_1A0790 .data extent changed")
__game_rodata_1A0790_data_payload_size = 0x90;
ASSERT(SIZEOF(.game_rodata_1A1E50_data) == 0x90, "game_1A1E50 .data extent changed")
__game_rodata_1A1E50_data_payload_size = 0x84;
ASSERT(SIZEOF(.game_rodata_1A7490_data) == 0x120, "game_1A7490 .data extent changed")
__game_rodata_1A7490_data_payload_size = 0x118;
ASSERT(SIZEOF(.game_rodata_1A89B0_data) == 0x140, "game_1A89B0 .data extent changed")
__game_rodata_1A89B0_data_payload_size = 0x138;
ASSERT(SIZEOF(.game_rodata_1AB530_data) == 0x20, "game_1AB530 .data extent changed")
__game_rodata_1AB530_data_payload_size = 0x20;
ASSERT(SIZEOF(.game_rodata_1AC2F0_data) == 0x40, "game_1AC2F0 .data extent changed")
__game_rodata_1AC2F0_data_payload_size = 0x40;
ASSERT(SIZEOF(.game_rodata_1AFC80_data) == 0x60, "game_1AFC80 .data extent changed")
__game_rodata_1AFC80_data_payload_size = 0x60;
ASSERT(SIZEOF(.game_rodata_1B0740_data) == 0x330, "game_1B0740 .data extent changed")
__game_rodata_1B0740_data_payload_size = 0x32C;
ASSERT(SIZEOF(.game_rodata_1B1600_data) == 0x110, "game_1B1600 .data extent changed")
__game_rodata_1B1600_data_payload_size = 0x108;
ASSERT(SIZEOF(.game_rodata_1B4A90_data) == 0x90, "game_1B4A90 .data extent changed")
__game_rodata_1B4A90_data_payload_size = 0x8C;
ASSERT(SIZEOF(.game_rodata_1B5CC0_data) == 0x20, "game_1B5CC0 .data extent changed")
__game_rodata_1B5CC0_data_payload_size = 0x18;
ASSERT(SIZEOF(.game_rodata_1B74A0_data) == 0x10, "game_1B74A0 .data extent changed")
ASSERT(SIZEOF(.game_rodata_1B7870_data) == 0x10, "game_1B7870 .data extent changed")
__game_rodata_1B7870_data_payload_size = 0x10;
ASSERT(SIZEOF(.game_rodata_1B7EC0_data) == 0x10, "game_1B7EC0 .data extent changed")
__game_rodata_1B7EC0_data_payload_size = 0xC;
ASSERT(SIZEOF(.game_rodata_1B9F30_data) == 0x10, "game_1B9F30 .data extent changed")
__game_rodata_1B9F30_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_1BA670_data) == 0x50, "game_1BA670 .data extent changed")
ASSERT(SIZEOF(.game_rodata_1BC650_data) == 0x50, "game_1BC650 .data extent changed")
ASSERT(SIZEOF(.game_rodata_1BFCB0_data) == 0x30, "game_1BFCB0 .data extent changed")
__game_rodata_1BFCB0_data_payload_size = 0x28;
ASSERT(SIZEOF(.game_rodata_characterflamethrower_data) == 0x60, "characterflamethrower .data extent changed")
__game_rodata_characterflamethrower_data_payload_size = 0x58;
ASSERT(SIZEOF(.game_rodata_1CDEC0_data) == 0x10, "game_1CDEC0 .data extent changed")
__game_rodata_1CDEC0_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_1CE2F0_data) == 0x20, "game_1CE2F0 .data extent changed")
__game_rodata_1CE2F0_data_payload_size = 0x14;
ASSERT(SIZEOF(.game_rodata_1D2480_data) == 0x10, "game_1D2480 .data extent changed")
__game_rodata_1D2480_data_payload_size = 0xC;
ASSERT(SIZEOF(.game_rodata_1D4E00_data) == 0x60, "game_1D4E00 .data extent changed")
ASSERT(SIZEOF(.game_rodata_1D5FD0_data) == 0x10, "game_1D5FD0 .data extent changed")
ASSERT(SIZEOF(.game_rodata_1DEF60_data) == 0x20, "game_1DEF60 .data extent changed")
__game_rodata_1DEF60_data_payload_size = 0x18;
ASSERT(SIZEOF(.game_rodata_holtenrope_data) == 0x90, "holtenrope .data extent changed")
__game_rodata_holtenrope_data_payload_size = 0x84;
ASSERT(SIZEOF(.game_rodata_1E26F0_data) == 0x10, "game_1E26F0 .data extent changed")
__game_rodata_1E26F0_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_1E37D0_data) == 0x10, "game_1E37D0 .data extent changed")
__game_rodata_1E37D0_data_payload_size = 0x10;
ASSERT(SIZEOF(.game_rodata_1E73B0_data) == 0x20, "game_1E73B0 .data extent changed")
__game_rodata_1E73B0_data_payload_size = 0x18;
ASSERT(SIZEOF(.game_rodata_1EC390_data) == 0x10, "game_1EC390 .data extent changed")
__game_rodata_1EC390_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_1EF500_data) == 0x40, "game_1EF500 .data extent changed")
__game_rodata_1EF500_data_payload_size = 0x38;
ASSERT(SIZEOF(.game_rodata_effects_sight_data) == 0x20, "effects_sight .data extent changed")
__game_rodata_effects_sight_data_payload_size = 0x1C;
ASSERT(SIZEOF(.game_rodata_1FC830_data) == 0x10, "game_1FC830 .data extent changed")
__game_rodata_1FC830_data_payload_size = 0xC;
ASSERT(SIZEOF(.game_rodata_1FFF60_data) == 0x30, "game_1FFF60 .data extent changed")
__game_rodata_1FFF60_data_payload_size = 0x2C;
ASSERT(SIZEOF(.game_rodata_200930_data) == 0x30, "game_200930 .data extent changed")
__game_rodata_200930_data_payload_size = 0x2C;
ASSERT(SIZEOF(.game_rodata_204660_data) == 0x20, "game_204660 .data extent changed")
__game_rodata_204660_data_payload_size = 0x14;
ASSERT(SIZEOF(.game_rodata_205C90_data) == 0x10, "rumble_effects .data extent changed")
__game_rodata_205C90_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_2062D0_data) == 0xA0, "game_2062D0 .data extent changed")
__game_rodata_2062D0_data_payload_size = 0x9C;
ASSERT(SIZEOF(.game_rodata_13F9D0_data) == 0x60, "game_13F9D0 .data extent changed")
__game_rodata_13F9D0_data_payload_size = 0x58;
ASSERT(SIZEOF(.game_rodata_14F8F0_data) == 0x20, "game_14F8F0 .data extent changed")
__game_rodata_14F8F0_data_payload_size = 0x14;
ASSERT(SIZEOF(.game_rodata_camera_camera_data) == 0x10, "camera_camera .data extent changed")
__game_rodata_camera_camera_data_payload_size = 0xC;
ASSERT(SIZEOF(.game_rodata_155C90_data) == 0x30, "game_155C90 .data extent changed")
__game_rodata_155C90_data_payload_size = 0x28;
ASSERT(SIZEOF(.game_rodata_156160_data) == 0x30, "game_156160 whole .data section changed")
ASSERT(SIZEOF(.game_rodata_156D70_data) == 0x10, "game_156D70 whole .data section changed")
ASSERT(SIZEOF(.game_rodata_20B0D0_data) == 0xD0, "game_20B0D0 .data extent changed")
__game_rodata_20B0D0_data_payload_size = 0xD0;
ASSERT(SIZEOF(.game_rodata_215960_data) == 0x190, "game_215960 .data extent changed")
__game_rodata_215960_data_payload_size = 0x188;
ASSERT(SIZEOF(.game_rodata_3c3d0) == 0x28, "level_init_bronto_cavern literal extent changed")
ASSERT(SIZEOF(.game_rodata_3f4d0) == 0x8, "zone_smoke_vent literal extent changed")
ASSERT(SIZEOF(.game_rodata_3f560) == 0x4, "switched_light_and_body_drip literal extent changed")
ASSERT(SIZEOF(.game_rodata_44c40) == 0x4, "task_and_zone_setup literal extent changed")
ASSERT(SIZEOF(.game_rodata_45b80) == 0x10, "game_main_loop literal extent changed")
ASSERT(SIZEOF(.game_rodata_63a20) == 0x4, "game_63A20 literal extent changed")
ASSERT(SIZEOF(.game_rodata_75810) == 0x10, "game_75810 literal extent changed")
ASSERT(SIZEOF(.game_rodata_75950) == 0x1C, "game_75950 literal extent changed")
ASSERT(SIZEOF(.game_rodata_76710) == 0x4, "game_76710 literal extent changed")
ASSERT(SIZEOF(.game_rodata_770f0) == 0xC, "game_770F0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_7f710) == 0x8, "game_7F710 literal extent changed")
ASSERT(SIZEOF(.game_rodata_7fa40) == 0x4, "game_7FA40 literal extent changed")
ASSERT(SIZEOF(.game_rodata_80b80) == 0xB8, "game_80B80 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_bc430) == 0x4, "game_BC430 literal extent changed")
ASSERT(SIZEOF(.game_rodata_d0960) == 0x8, "game_D0960 literal extent changed")
ASSERT(SIZEOF(.game_rodata_d0f20) == 0x10, "game_D0F20 .rodata extent changed")
__game_rodata_d0f20_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_d2570) == 0x10, "game_D2570 .rodata extent changed")
__game_rodata_d2570_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_d36c0) == 0x10, "game_D36C0 .rodata extent changed")
__game_rodata_d36c0_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_d52a0) == 0x10, "game_D52A0 .rodata extent changed")
__game_rodata_d52a0_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_d5500) == 0x10, "game_D5500 .rodata extent changed")
__game_rodata_d5500_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_d5650) == 0x10, "game_D5650 .rodata extent changed")
__game_rodata_d5650_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_d7980) == 0x10, "game_D7980 .rodata extent changed")
__game_rodata_d7980_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_d86a0) == 0x20, "game_D86A0 .rodata extent changed")
__game_rodata_d86a0_payload_size = 0x14;
ASSERT(SIZEOF(.game_rodata_dac30) == 0x30, "game_DAC30 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_dae50) == 0x10, "game_DAE50 .rodata extent changed")
__game_rodata_dae50_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_df260) == 0x10, "game_DF260 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_df930) == 0x18, "game_DF930 literal extent changed")
ASSERT(SIZEOF(.game_rodata_e2880) == 0x10, "game_E2880 literal extent changed")
ASSERT(SIZEOF(.game_rodata_e2e00) == 0x5C, "game_E2E00 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_data_8009FC30) == 0x30, "game_data_8009FC30 table extent changed")
ASSERT(SIZEOF(.game_rodata_e7380) == 0x20, "game_E7380 literal extent changed")
ASSERT(SIZEOF(.game_rodata_e7de0) == 0x8, "game_E7DE0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_e8090) == 0xC, "game_E8090 literal extent changed")
ASSERT(SIZEOF(.game_rodata_e8710) == 0x14, "game_E8710 literal extent changed")
ASSERT(SIZEOF(.game_rodata_ebd00) == 0x8, "game_EBD00 literal extent changed")
ASSERT(SIZEOF(.game_rodata_ebe60) == 0x10, "game_EBE60 literal extent changed")
ASSERT(SIZEOF(.game_rodata_ec0e0) == 0xC, "game_EC0E0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_ede60) == 0x4, "game_EDE60 literal extent changed")
ASSERT(SIZEOF(.game_rodata_f4890) == 0x4, "game_F4890 literal extent changed")
ASSERT(SIZEOF(.game_rodata_f4b20) == 0x4, "game_F4B20 literal extent changed")
ASSERT(SIZEOF(.game_rodata_f4d20) == 0x8, "game_F4D20 literal extent changed")
ASSERT(SIZEOF(.game_rodata_f5be0) == 0x10, "game_F5BE0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_fa240) == 0x10, "game_FA240 literal extent changed")
ASSERT(SIZEOF(.game_rodata_fc4f0) == 0x4, "game_FC4F0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_fd110) == 0x8, "game_FD110 literal extent changed")
ASSERT(SIZEOF(.game_rodata_fe340) == 0x18, "game_FE340 literal extent changed")
ASSERT(SIZEOF(.game_rodata_fe850_0) == 0xC,
       "game_FE850 func_150D13A0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_fe850_c) == 0x4,
       "game_FE850 ambient_dim_red_flicker_update literal extent changed")
ASSERT(SIZEOF(.game_rodata_fe9e0) == 0x8, "game_FE9E0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_feff0) == 0x4, "game_FEFF0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1045d0) == 0xC, "game_1045D0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_104ae0) == 0x1C, "game_104AE0 func_150D7928 literal extent changed")
ASSERT(SIZEOF(.game_rodata_105760) == 0x8, "game_105760 literal extent changed")
ASSERT(SIZEOF(.game_rodata_105a40) == 0x10, "game_105A40 literal extent changed")
ASSERT(SIZEOF(.game_rodata_105d90) == 0x8, "game_105D90 literal extent changed")
ASSERT(SIZEOF(.game_rodata_108ae0) == 0x4, "game_108AE0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_108e90) == 0x34, "game_108E90 literal extent changed")
ASSERT(SIZEOF(.game_rodata_10b7d0) == 0x58, "game_10B7D0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_10ccd0) == 0x8, "game_10CCD0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_10d080) == 0x14, "game_10D080 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1104d0) == 0x20, "game_1104D0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1114c0) == 0x8, "game_1114C0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_117490) == 0x28, "game_117490 literal extent changed")
ASSERT(SIZEOF(.game_rodata_117fc0) == 0x4, "game_117FC0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_118400) == 0x8, "game_118400 literal extent changed")
ASSERT(SIZEOF(.game_rodata_118670) == 0x4, "game_118670 literal extent changed")
ASSERT(SIZEOF(.game_rodata_11f5a0) == 0x4, "game_11F5A0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_120860) == 0x4, "game_120860 literal extent changed")
ASSERT(SIZEOF(.game_rodata_120950) == 0x58, "game_120950 literal extent changed")
ASSERT(SIZEOF(.game_rodata_131a90) == 0x4, "game_131A90 literal extent changed")
ASSERT(SIZEOF(.game_rodata_137de0) == 0x4, "game_137DE0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_137ed0) == 0xC, "game_137ED0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_138520) == 0xC, "game_138520 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1435c0) == 0x8, "game_1435C0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_143de0) == 0x8, "game_143DE0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_14c3f0) == 0x4, "game_14C3F0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_14f130) == 0x18, "game_14F130 literal extent changed")
ASSERT(SIZEOF(.game_rodata_193430) == 0x18, "game_193430 colour and literal extent changed")
ASSERT(SIZEOF(.game_rodata_b21b0) == 0x40, "game_B21B0 whole .rodata section changed")
ASSERT(SIZEOF(.game_rodata_b2220_0) == 0x8, "game_B2220 literals at 8009D960 extent changed")
ASSERT(SIZEOF(.game_rodata_b2220_8) == 0x30, "game_B2220 literals at 8009D970 extent changed")
ASSERT(SIZEOF(.game_rodata_b2220_38) == 0x1C, "game_B2220 literals at 8009D9A0 extent changed")
ASSERT(SIZEOF(.game_rodata_data_800A19E0) == 0xC, "game_data_800A19E0 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_80084300_data) == 0x50, "game_data_80084300 .data extent changed")
ASSERT(SIZEOF(.game_rodata_7fc10) == 0x20, "game_7FC10 literal extent changed")
ASSERT(SIZEOF(.game_rodata_14f580_0) == 0x4, "game_14F580 literals at 800A3460 extent changed")
ASSERT(SIZEOF(.game_rodata_14f580_4) == 0x10, "game_14F580 literals at 800A3470 extent changed")
ASSERT(SIZEOF(.game_rodata_e8c10_0) == 0xAC, "game_E8C10 literals at 8009FE90 extent changed")
ASSERT(SIZEOF(.game_rodata_e8c10_ac) == 0x18, "game_E8C10 literals at 8009FFD0 extent changed")
ASSERT(SIZEOF(.game_rodata_f8590) == 0x54, "game_F8590 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_effects_sfx_w1_bee_cavern_0) == 0x8,
       "effects_sfx_w1_bee_cavern view_drops_update literal extent changed")
ASSERT(SIZEOF(.game_rodata_effects_sfx_w1_bee_cavern_8) == 0x3C,
       "effects_sfx_w1_bee_cavern func_150BE2E8 and func_150BE494 literal extent changed")
ASSERT(SIZEOF(.game_rodata_14f8f0_0) == 0x1C,
       "game_14F8F0 camera_move_swim literal extent changed")
ASSERT(SIZEOF(.game_rodata_14f8f0_1c) == 0x4,
       "game_14F8F0 camera_move_follow literal extent changed")
ASSERT(SIZEOF(.game_rodata_15a840) == 0x4, "game_15A840 literal extent changed")
ASSERT(SIZEOF(.game_rodata_15b200) == 0x8, "game_15B200 literal extent changed")
ASSERT(SIZEOF(.game_rodata_15b5f0) == 0x4, "game_15B5F0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_15b960) == 0x4, "game_15B960 literal extent changed")
ASSERT(SIZEOF(.game_rodata_176a00) == 0x14, "game_176A00 literal extent changed")
ASSERT(SIZEOF(.game_rodata_177480) == 0x1C, "game_177480 literal extent changed")
ASSERT(SIZEOF(.game_rodata_197c20) == 0x8, "game_197C20 literal extent changed")
ASSERT(SIZEOF(.game_rodata_19eab0) == 0x8, "game_19EAB0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1a1b40) == 0x8, "game_1A1B40 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1a7490) == 0xC, "game_1A7490 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1a89b0) == 0xC, "game_1A89B0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1b6db0) == 0x14, "game_1B6DB0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1b74a0) == 0xC, "game_1B74A0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1c02a0) == 0x18, "game_1C02A0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1c0840) == 0x4, "game_1C0840 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d0600) == 0xC, "game_1D0600 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d4140) == 0x4, "game_1D4140 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d43b0) == 0x8, "game_1D43B0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d5fd0) == 0x8, "game_1D5FD0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d6570) == 0x18, "game_1D6570 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d9f10) == 0x28, "game_1D9F10 line table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1dbb60) == 0x4, "game_1DBB60 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1dbc60) == 0x4, "game_1DBC60 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1e30a0) == 0x14, "game_1E30A0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1e67c0) == 0x4, "game_1E67C0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1e6b10) == 0x8, "game_1E6B10 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1ebfd0) == 0x4, "game_1EBFD0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1fbed0) == 0x4, "game_1FBED0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1fc0c0) == 0x8, "game_1FC0C0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_305D0) == 0x3CA4, "game_305D0 table extent changed")
ASSERT(SIZEOF(.game_rodata_AE1D0) == 0xEB0, "game_AE1D0 table extent changed")
ASSERT(SIZEOF(.game_rodata_44a90) == 0x4, "hud_reset literal extent changed")
ASSERT(SIZEOF(.game_rodata_75fc0) == 0x58, "game_75FC0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_ab760) == 0x4, "game_AB760 literal extent changed")
ASSERT(SIZEOF(.game_rodata_ddb60) == 0x50, "game_DDB60 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_e3900) == 0x1C, "game_E3900 literal extent changed")
ASSERT(SIZEOF(.game_rodata_e5e90) == 0x24, "game_E5E90 literal extent changed")
ASSERT(SIZEOF(.game_rodata_fbbf0) == 0x1C, "game_FBBF0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_fc410) == 0x8, "game_FC410 literal extent changed")
ASSERT(SIZEOF(.game_rodata_103be0) == 0xC, "game_103BE0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_119370) == 0x68, "game_119370 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_123fb0) == 0x24, "game_123FB0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_129ee0) == 0x50, "game_129EE0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_12a460) == 0x3C, "game_12A460 literal extent changed")
ASSERT(SIZEOF(.game_rodata_12b250) == 0x38, "game_12B250 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_12fdd0) == 0x4, "game_12FDD0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_130b40) == 0x1C, "game_130B40 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_15f680) == 0x14, "game_15F680 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_168a90) == 0xD8, "game_168A90 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_185560) == 0x4, "game_185560 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1861b0) == 0x1A4, "game_1861B0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_colourframebuffer) == 0x144, "colourframebuffer table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1bdc20) == 0x14, "game_1BDC20 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1cdec0) == 0xC, "game_1CDEC0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d4e00) == 0x4, "game_1D4E00 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1dc980) == 0x2F8, "game_1DC980 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1dca70) == 0x30, "game_1DCA70 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1df510) == 0x70, "reins table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1ebd00) == 0x30, "game_1EBD00 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_203e20) == 0x28, "game_203E20 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_204310) == 0x4, "game_204310 literal extent changed")
ASSERT(SIZEOF(.game_rodata_204660) == 0x74, "game_204660 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_C9EC0) == 0xC54, "game_C9EC0 table extent changed")
ASSERT(SIZEOF(.game_rodata_C9EC0_data) == 0xFF0, "game_C9EC0 .data extent changed")
__game_rodata_C9EC0_data_payload_size = 0xFF0;
ASSERT(SIZEOF(.game_rodata_data_800A3880) == 0x3A4, "game_data_800A3880 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_800A26C0) == 0x558, "game_data_800A26C0 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_8008FA70) == 0xAC8, "game_data_8008FA70 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_8008FA70_data) == 0x60, "game_data_8008FA70 .data extent changed")
__game_rodata_data_8008FA70_data_payload_size = 0x60;
ASSERT(SIZEOF(.game_rodata_data_8009CDD0) == 0xB48, "game_data_8009CDD0 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_80091AF0) == 0x228, "game_data_80091AF0 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_800A6080) == 0x180, "game_data_800A6080 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_8009FF40) == 0x90, "game_data_8009FF40 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_800A21A0) == 0xB0, "game_data_800A21A0 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_8009A220) == 0x1278, "game_data_8009A220 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_80097B70) == 0x104, "game_data_80097B70 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_80097B70_data) == 0xD0, "game_data_80097B70 .data extent changed")
__game_rodata_data_80097B70_data_payload_size = 0xCC;
ASSERT(SIZEOF(.game_rodata_data_8009A220_data) == 0xE0, "game_data_8009A220 .data extent changed")
__game_rodata_data_8009A220_data_payload_size = 0xE0;
ASSERT(SIZEOF(.game_rodata_data_80082FA0_data) == 0x10A0, "game_data_80082FA0 .data extent changed")
__game_rodata_data_80082FA0_data_payload_size = 0x10A0;
ASSERT(SIZEOF(.game_rodata_data_800895D0_data) == 0x60, "game_data_800895D0 .data extent changed")
__game_rodata_data_800895D0_data_payload_size = 0x5C;
ASSERT(SIZEOF(.game_rodata_data_80089630_data) == 0x40, "game_data_80089630 .data extent changed")
__game_rodata_data_80089630_data_payload_size = 0x40;
ASSERT(SIZEOF(.game_rodata_data_8008D690_data) == 0x21B0, "game_data_8008D690 .data extent changed")
__game_rodata_data_8008D690_data_payload_size = 0x21B0;
ASSERT(SIZEOF(.game_rodata_6A3D0) == 0x30, "game_6A3D0 table extent changed")
ASSERT(SIZEOF(.game_rodata_1227F0) == 0x50, "game_1227F0 table extent changed")
ASSERT(SIZEOF(.game_rodata_1AB530) == 0x10, "game_1AB530 table extent changed")
ASSERT(SIZEOF(.game_rodata_3F670) == 0x10, "spark_light_model table extent changed")
ASSERT(SIZEOF(.game_rodata_205C90) == 0x10, "rumble_effects table extent changed")
ASSERT(SIZEOF(.game_rodata_data_800990C0) == 0x40, "game_data_800990C0 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_800A1D30) == 0x30, "game_data_800A1D30 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_800A5E60) == 0x180, "game_data_800A5E60 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_800AB310) == 0x10, "game_data_800AB310 table extent changed")
ASSERT(SIZEOF(.game_rodata_111670) == 0x10, "game_111670 whole .rodata section changed")
ASSERT(SIZEOF(.game_rodata_111a00) == 0x100, "game_111A00 whole .rodata section changed")
ASSERT(SIZEOF(.game_rodata_156160) == 0x40, "game_156160 whole .rodata section changed")
ASSERT(SIZEOF(.game_rodata_156d70) == 0x10, "game_156D70 whole .rodata section changed")
ASSERT(SIZEOF(.game_rodata_data_80090150_data) == 0x1810, "game_data_80090150 .data extent changed")
__game_rodata_data_80090150_data_payload_size = 0x1804;
ASSERT(SIZEOF(.game_rodata_1CA420) == 0x140, "game_1CA420 table extent changed")
ASSERT(SIZEOF(.game_rodata_1897A0) == 0x80, "game_1897A0 table extent changed")
ASSERT(SIZEOF(.game_rodata_1FFF60) == 0x30, "game_1FFF60 table extent changed")
ASSERT(SIZEOF(.game_rodata_182140) == 0x10, "game_182140 table extent changed")
ASSERT(SIZEOF(.game_rodata_1D2480) == 0x10, "game_1D2480 table extent changed")
ASSERT(SIZEOF(.game_rodata_3CE80) == 0x80, "level_init_cog_land table extent changed")
ASSERT(SIZEOF(.game_rodata_3D5C0) == 0x90, "level_init_poo_cabin table extent changed")
ASSERT(SIZEOF(.game_rodata_3DC30) == 0x20, "level_init_warboss_canyon_and_machine_gun_nest table extent changed")
ASSERT(SIZEOF(.game_rodata_48B10) == 0x40, "actor_vertex_colors table extent changed")
ASSERT(SIZEOF(.game_rodata_6CEA0) == 0x30, "game_6CEA0 table extent changed")
ASSERT(SIZEOF(.game_rodata_AD6B0) == 0x20, "game_AD6B0 table extent changed")
ASSERT(SIZEOF(.game_rodata_E1280) == 0x30, "game_E1280 table extent changed")
ASSERT(SIZEOF(.game_rodata_77BE0_data) == 0xC0, "game_77BE0 .data extent changed")
__game_rodata_77BE0_data_payload_size = 0xC0;
ASSERT(SIZEOF(.game_rodata_143DE0_data) == 0xC0, "game_143DE0 .data extent changed")
__game_rodata_143DE0_data_payload_size = 0xC0;
ASSERT(SIZEOF(.game_rodata_E6A10_data) == 0x10, "game_E6A10 .data extent changed")
__game_rodata_E6A10_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_data_800A7460) == 0x6B4, "game_data_800A7460 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_80095BE0) == 0x100, "game_data_80095BE0 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_80095CE0) == 0x2C0, "game_data_80095CE0 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_80095FA0) == 0x150, "game_data_80095FA0 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_800A9020) == 0x250, "game_data_800A9020 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_8008F980_data) == 0xF0, "game_data_8008F980 .data extent changed")
__game_rodata_data_8008F980_data_payload_size = 0xE8;
ASSERT(SIZEOF(.game_rodata_data_8008F980) == 0x160, "game_data_8008F980 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_800A2CD0) == 0x50, "game_data_800A2CD0 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_800A5760) == 0x10, "game_data_800A5760 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_800A5770) == 0x10, "game_data_800A5770 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_800A6060) == 0x10, "game_data_800A6060 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_800A7230) == 0x10, "game_data_800A7230 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_8008D680_data) == 0x10, "game_data_8008D680 .data extent changed")
__game_rodata_data_8008D680_data_payload_size = 0xC;
ASSERT(SIZEOF(.game_rodata_data_800A0010) == 0x58, "game_data_800A0010 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_800A08F0) == 0xA0, "game_data_800A08F0 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_800A1C00) == 0x60, "game_data_800A1C00 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_8008FD70_data) == 0x180, "game_data_8008FD70 .data extent changed")
__game_rodata_data_8008FD70_data_payload_size = 0x180;
ASSERT(SIZEOF(.game_rodata_data_80088720_data) == 0x20, "game_data_80088720 .data extent changed")
__game_rodata_data_80088720_data_payload_size = 0x20;
ASSERT(SIZEOF(.game_rodata_data_800886F0_data) == 0x10, "game_data_800886F0 .data extent changed")
__game_rodata_data_800886F0_data_payload_size = 0xC;
ASSERT(SIZEOF(.game_rodata_data_80087410_data) == 0x20, "game_data_80087410 .data extent changed")
__game_rodata_data_80087410_data_payload_size = 0x18;
ASSERT(SIZEOF(.game_rodata_data_80088B10_data) == 0x10, "game_data_80088B10 .data extent changed")
__game_rodata_data_80088B10_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_data_80087260_data) == 0x30, "game_data_80087260 .data extent changed")
__game_rodata_data_80087260_data_payload_size = 0x28;
ASSERT(SIZEOF(.game_rodata_data_80088980_data) == 0x10, "game_data_80088980 .data extent changed")
__game_rodata_data_80088980_data_payload_size = 0xC;
ASSERT(SIZEOF(.game_rodata_data_80089470_data) == 0x50, "game_data_80089470 .data extent changed")
__game_rodata_data_80089470_data_payload_size = 0x44;
ASSERT(SIZEOF(.game_rodata_data_80089320_data) == 0x150, "game_data_80089320 .data extent changed")
__game_rodata_data_80089320_data_payload_size = 0x14C;
ASSERT(SIZEOF(.game_rodata_data_800859A0_data) == 0x40, "game_data_800859A0 .data extent changed")
__game_rodata_data_800859A0_data_payload_size = 0x40;
ASSERT(SIZEOF(.game_rodata_data_80088C90_data) == 0x430, "game_data_80088C90 .data extent changed")
__game_rodata_data_80088C90_data_payload_size = 0x42C;
ASSERT(SIZEOF(.game_rodata_data_80088420_data) == 0x110, "game_data_80088420 .data extent changed")
__game_rodata_data_80088420_data_payload_size = 0x108;
ASSERT(SIZEOF(.game_rodata_data_80098C70) == 0xD0, "game_data_80098C70 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_80099100) == 0x40, "game_data_80099100 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_8009A210) == 0x10, "game_data_8009A210 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_800A00E0) == 0x20, "game_data_800A00E0 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_800A6470) == 0x28, "game_data_800A6470 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_800A6DF0) == 0x10, "game_data_800A6DF0 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_80098C70_data) == 0x1A0, "game_data_80098C70 .data extent changed")
__game_rodata_data_80098C70_data_payload_size = 0x1A0;
ASSERT(SIZEOF(.game_rodata_data_80088530_data) == 0x10, "game_data_80088530 .data extent changed")
__game_rodata_data_80088530_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_data_80088C70_data) == 0x20, "game_data_80088C70 .data extent changed")
__game_rodata_data_80088C70_data_payload_size = 0x20;
ASSERT(SIZEOF(.game_rodata_data_800895C0_data) == 0x10, "game_data_800895C0 .data extent changed")
__game_rodata_data_800895C0_data_payload_size = 0x10;
ASSERT(SIZEOF(.game_rodata_data_80088B70_data) == 0x10, "game_data_80088B70 .data extent changed")
__game_rodata_data_80088B70_data_payload_size = 0x10;
ASSERT(SIZEOF(.game_rodata_data_800888F0_data) == 0x10, "game_data_800888F0 .data extent changed")
__game_rodata_data_800888F0_data_payload_size = 0x10;
ASSERT(SIZEOF(.game_rodata_data_800848C0_data) == 0x10, "game_data_800848C0 .data extent changed")
__game_rodata_data_800848C0_data_payload_size = 0x10;
