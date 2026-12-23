/* Reviewed external game data; see docs/evidence/data-layout/game_61950_jump_table.md.
 * INFO retains linked bytes for verification without appending them to the
 * code-only payload. The original game-data archive supplies these bytes.
 * Read before the generated code linker script so this input is consumed here.
 */
SECTIONS
{
    /* ROM-backed scalar literals: docs/evidence/data-layout/game_second_batch_literals.md;
       func_15126378 and func_151279A0 pools: docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_camera_camera_0 0x800A34B0 (INFO) : SUBALIGN(4) { *camera_camera.o(.rodata.camera_camera_0) }
    .game_rodata_camera_camera_20 0x800A352C (INFO) : SUBALIGN(4) { *camera_camera.o(.rodata.camera_camera_20) }
    .game_rodata_camera_camera_24 0x800A3558 (INFO) : SUBALIGN(4) { *camera_camera.o(.rodata.camera_camera_24) }
    .game_rodata_camera_camera_4c 0x800A3584 (INFO) : SUBALIGN(4) { *camera_camera.o(.rodata.camera_camera_4c) }
    .game_rodata_18a8f0 0x800A6520 (INFO) : SUBALIGN(4)
    {
        *game_18A8F0.o(.rodata)
    }
    /* Five switch targets: docs/evidence/data-layout/game_2d540_jump_table.md. */
    .game_rodata_2d540 0x80091A30 (INFO) : SUBALIGN(4) { *game_2D540.o(.rodata) }
    /* Three 13-entry switch tables: docs/evidence/data-layout/game_2df70_jump_tables.md. */
    .game_rodata_2df70 0x80091A50 (INFO) : SUBALIGN(4) { *game_2DF70.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_30e90_float_constants.md. */
    .game_rodata_30e90 0x800959D0 (INFO) : SUBALIGN(4) { *game_30E90.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_32740_float_constants.md. */
    .game_rodata_32740 0x800959E0 (INFO) : SUBALIGN(4) { *game_32740.o(.rodata) }
    /* Ten-entry slot switch table: docs/evidence/data-layout/game_33990_jump_table.md. */
    .game_rodata_33990 0x80095A00 (INFO) : SUBALIGN(4) { *game_33990.o(.rodata) }
    /* Entrypoint dispatch: docs/evidence/data-layout/entrypoint_jump_table.md. */
    .game_rodata_entrypoint 0x80095A30 (INFO) : SUBALIGN(4)
    {
        *entrypoint.o(.rodata)
    }
    /* Forty-five switch targets: docs/evidence/data-layout/game_34f20_jump_table.md. */
    .game_rodata_34f20 0x80095A50 (INFO) : SUBALIGN(4) { *game_34F20.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_357f0_float_constants.md. */
    .game_rodata_357f0 0x80095B10 (INFO) : SUBALIGN(4) { *game_357F0.o(.rodata) }
    /* func_1506C460 tables and literals, dispatch table, leading and constructor literals, func_15072B44 tables:
       docs/evidence/data-layout/game_981e0_constructor_literal_pool.md. */
    .game_rodata_981e0_0 0x80099AD8 (INFO) : SUBALIGN(4) { *game_981E0.o(.rodata.981e0_0) }
    .game_rodata_981e0_15c 0x80099C4C (INFO) : SUBALIGN(4) { *game_981E0.o(.rodata.981e0_15c) }
    .game_rodata_981e0_1a0 0x80099C90 (INFO) : SUBALIGN(4) { *game_981E0.o(.rodata.981e0_1a0) }
    .game_rodata_981e0_1a8 0x80099C98 (INFO) : SUBALIGN(4) { *game_981E0.o(.rodata.981e0_1a8) }
    .game_rodata_981e0_1e8 0x80099CD8 (INFO) : SUBALIGN(4) { *game_981E0.o(.rodata.981e0_1e8) }
    .game_rodata_981e0_1f8 0x80099CE8 (INFO) : SUBALIGN(4) { *game_981E0.o(.rodata.981e0_1f8) }
    .game_rodata_981e0_240 0x80099D30 (INFO) : SUBALIGN(4) { *game_981E0.o(.rodata.981e0_240) }
    .game_rodata_981e0_254 0x80099D54 (INFO) : SUBALIGN(4) { *game_981E0.o(.rodata.981e0_254) }
    .game_rodata_981e0_28c 0x80099D8C (INFO) : SUBALIGN(4) { *game_981E0.o(.rodata.981e0_28c) }
    .game_rodata_981e0_398 0x80099EAC (INFO) : SUBALIGN(4) { *game_981E0.o(.rodata.981e0_398) }
    .game_rodata_981e0_418 0x80099F50 (INFO) : SUBALIGN(4) { *game_981E0.o(.rodata.981e0_418) }
    .game_rodata_981e0_430 0x80099F68 (INFO) : SUBALIGN(4) { *game_981E0.o(.rodata.981e0_430) }
    /* ROM-verified constant: docs/evidence/data-layout/game_10bc70_float_constant.md. */
    .game_rodata_10bc70 0x800A0D58 (INFO) : SUBALIGN(4) { *game_10BC70.o(.rodata) }
    /* Point pan and particle speed scales: docs/evidence/data-layout/game_114b80_float_constant.md. */
    .game_rodata_114b80 0x800A1350 (INFO) : SUBALIGN(4) { *game_114B80.o(.rodata) }
    /* Effect spin literals: docs/evidence/data-layout/game_115f30_float_constants.md. */
    .game_rodata_115f30 0x800A137C (INFO) : SUBALIGN(4) { *game_115F30.o(.rodata) }
    /* Burst and emitter constants: docs/evidence/data-layout/game_116d40_float_constant.md. */
    .game_rodata_116d40 0x800A13F0 (INFO) : SUBALIGN(4)
    {
        *game_116D40.o(.rodata)
    }
    /* Burst spread scale: docs/evidence/data-layout/game_1188e0_float_constant.md. */
    /* ROM-verified constants: docs/evidence/data-layout/game_10d7b0_float_constants.md. */
    .game_rodata_10d7b0 0x800A0FBC (INFO) : SUBALIGN(4)
    {
        *game_10D7B0.o(.rodata)
    }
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
    .game_rodata_11d830_0 0x800A1854 (INFO) : SUBALIGN(4) { *game_11D830.o(.rodata.11d830_0) }
    .game_rodata_11d830_4 0x800A1878 (INFO) : SUBALIGN(4) { *game_11D830.o(.rodata.11d830_4) }
    /* ROM-verified constants: docs/evidence/data-layout/game_122b60_float_constants.md. */
    .game_rodata_122b60 0x800A1B00 (INFO) : SUBALIGN(4) { *game_122B60.o(.rodata) }
    /* func_151BB61C templates and literal, func_151BA518 literals:
       docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_1e73b0 0x800AA590 (INFO) : SUBALIGN(4) { *game_1E73B0.o(.rodata) }
    /* func_151DC97C colour tables and literals: docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_209b50 0x800AB500 (INFO) : SUBALIGN(4) { *game_209B50.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_eee70_float_constants.md. */
    .game_rodata_eee70 0x800A0210 (INFO) : SUBALIGN(4)
    {
        *game_EEE70.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_ef410_float_constants.md. */
    .game_rodata_ef410 0x800A02C0 (INFO) : SUBALIGN(4) { *game_EF410.o(.rodata) }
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
    .game_rodata_188440 0x800A6438 (INFO) : SUBALIGN(4) { *game_188440.o(.rodata) }
    /* Particle literals: docs/evidence/data-layout/game_1b8b60_float_constants.md. */
    .game_rodata_1b8b60 0x800A7400 (INFO) : SUBALIGN(4) { *game_1B8B60.o(.rodata) }
    /* Debris burst literals: docs/evidence/data-layout/game_e4ff0_float_constants.md. */
    .game_rodata_e4ff0 0x8009FD30 (INFO) : SUBALIGN(4) { *game_E4FF0.o(.rodata) }
    /* Splash follow literal: docs/evidence/data-layout/game_e6a10_float_constant.md. */
    .game_rodata_e6a10 0x8009FE00 (INFO) : SUBALIGN(4) { *game_E6A10.o(.rodata) }
    /* ROM-verified constant: docs/evidence/data-layout/game_20a290_float_constant.md. */
    .game_rodata_20a290 0x800AB550 (INFO) : SUBALIGN(4)
    {
        *game_20A290.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    /* func_15146970 ids and switch table: docs/evidence/data-layout/game_173d40_switch_table.md. */
    .game_rodata_173d40 0x800A56D0 (INFO) : SUBALIGN(4) { *game_173D40.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_64120_float_constant.md
     * and docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_64120_0 0x80097D90 (INFO) : SUBALIGN(4) { *game_64120.o(.rodata.64120_0) }
    .game_rodata_64120_4c0 0x80098254 (INFO) : SUBALIGN(4) { *game_64120.o(.rodata.64120_4c0) }
    .game_rodata_64120_5c0 0x80098354 (INFO) : SUBALIGN(4) { *game_64120.o(.rodata.64120_5c0) }
    .game_rodata_64120_5cc 0x80098360 (INFO) : SUBALIGN(4) { *game_64120.o(.rodata.64120_5cc) }
    .game_rodata_64120_5d0 0x80098364 (INFO) : SUBALIGN(4) { *game_64120.o(.rodata.64120_5d0) }
    .game_rodata_64120_894 0x80098628 (INFO) : SUBALIGN(4) { *game_64120.o(.rodata.64120_894) }
    .game_rodata_64120_898 0x8009862C (INFO) : SUBALIGN(4) { *game_64120.o(.rodata.64120_898) }
    .game_rodata_64120_89c 0x80098630 (INFO) : SUBALIGN(4) { *game_64120.o(.rodata.64120_89c) }
    .game_rodata_64120_8a8 0x8009863C (INFO) : SUBALIGN(4) { *game_64120.o(.rodata.64120_8a8) }
    .game_rodata_64120_8b4 0x80098648 (INFO) : SUBALIGN(4) { *game_64120.o(.rodata.64120_8b4) }
    .game_rodata_64120_8b8 0x8009864C (INFO) : SUBALIGN(4) { *game_64120.o(.rodata.64120_8b8) }
    .game_rodata_64120_8cc 0x80098660 (INFO) : SUBALIGN(4) { *game_64120.o(.rodata.64120_8cc) }
    .game_rodata_64120_948 0x800986DC (INFO) : SUBALIGN(4) { *game_64120.o(.rodata.64120_948) }
    .game_rodata_64120_958 0x800986EC (INFO) : SUBALIGN(4) { *game_64120.o(.rodata.64120_958) }
    /* ROM-verified constants: docs/evidence/data-layout/game_f9430_float_constants.md. */
    .game_rodata_f9430_0 0x800A0640 (INFO) : SUBALIGN(4) { *game_F9430.o(.rodata.f9430_0) }
    .game_rodata_f9430_84 0x800A06C4 (INFO) : SUBALIGN(4) { *game_F9430.o(.rodata.f9430_84) }
    .game_rodata_f9430_8c 0x800A06D0 (INFO) : SUBALIGN(4) { *game_F9430.o(.rodata.f9430_8c) }
    /* ROM-verified constants: docs/evidence/data-layout/holtenrope_float_constants.md. */
    .game_rodata_holtenrope 0x800AA390 (INFO) : SUBALIGN(4) { *holtenrope.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/characterflamethrower_float_constants.md
       and docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_characterflamethrower 0x800A8710 (INFO) : SUBALIGN(4) { *characterflamethrower.o(.rodata) }
    /* func_151C756C pool, func_151C9BA0 switch and interpolation constant:
     * docs/evidence/data-layout/effects_sight_float_constant.md. */
    .game_rodata_effects_sight_0 0x800AAC30 (INFO) : SUBALIGN(4) { *effects_sight.o(.rodata.effects_sight_0) }
    .game_rodata_effects_sight_8 0x800AAC80 (INFO) : SUBALIGN(4) { *effects_sight.o(.rodata.effects_sight_8) }
    .game_rodata_effects_sight_144 0x800AAC40 (INFO) : SUBALIGN(4) { *effects_sight.o(.rodata.effects_sight_144) }
    .game_rodata_effects_sight_154 0x800AAC58 (INFO) : SUBALIGN(4) { *effects_sight.o(.rodata.effects_sight_154) }
    .game_rodata_effects_sight_178 0x800AADBC (INFO) : SUBALIGN(4) { *effects_sight.o(.rodata.effects_sight_178) }
    .game_rodata_effects_sight_244 0x800AAE8C (INFO) : SUBALIGN(4) { *effects_sight.o(.rodata.effects_sight_244) }
    .game_rodata_effects_sight_260 0x800AAEBC (INFO) : SUBALIGN(4) { *effects_sight.o(.rodata.effects_sight_260) }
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
    .game_rodata_1dd500 0x800AA2F0 (INFO) : SUBALIGN(4)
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
        *game_360A0.o(.rodata)
    }
    /* Sixteen switch targets: docs/evidence/data-layout/game_36680_jump_table.md. */
    .game_rodata_36680 0x80095B60 (INFO) : SUBALIGN(4) { *game_36680.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_113d60_float_constants.md. */
    .game_rodata_113d60 0x800A12F0 (INFO) : SUBALIGN(4) { *game_113D60.o(.rodata) }
    /* ROM-verified prompt string and constant: docs/evidence/data-layout/game_fd1d0_prompt_constants.md. */
    .game_rodata_fd1d0 0x800A0880 (INFO) : SUBALIGN(4)
    {
        *game_FD1D0.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_1a20a0_float_constants.md. */
    .game_rodata_1a20a0_0 0x800A7170 (INFO) : SUBALIGN(4) { *game_1A20A0.o(.rodata.1a20a0_0) }
    .game_rodata_1a20a0_4 0x800A7174 (INFO) : SUBALIGN(4) { *game_1A20A0.o(.rodata.1a20a0_4) }
    .game_rodata_1a20a0_8 0x800A717C (INFO) : SUBALIGN(4) { *game_1A20A0.o(.rodata.1a20a0_8) }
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
    .game_rodata_13d350 0x800A2DA0 (INFO) : SUBALIGN(4) { *game_13D350.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_139410_float_constants.md. */
    .game_rodata_139410 0x800A2CC0 (INFO) : SUBALIGN(4) { *game_139410.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_13ae20_float_constants.md. */
    .game_rodata_13ae20 0x800A2D20 (INFO) : SUBALIGN(4) { *game_13AE20.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_13bb20_float_constants.md. */
    .game_rodata_13bb20 0x800A2D50 (INFO) : SUBALIGN(4) { *game_13BB20.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_13f9d0_float_constants.md. */
    .game_rodata_13f9d0 0x800A2F50 (INFO) : SUBALIGN(4) { *game_13F9D0.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_142560_float_constants.md. */
    .game_rodata_142560 0x800A2F8C (INFO) : SUBALIGN(4) { *game_142560.o(.rodata) }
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
    /* ROM-verified constants: docs/evidence/data-layout/game_1368c0_float_constants.md. */
    .game_rodata_1368c0 0x800A268C (INFO) : SUBALIGN(4)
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
    .game_rodata_476d0 0x800968F4 (INFO) : SUBALIGN(4)
    {
        *game_476D0.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_487d0_float_constants.md. */
    .game_rodata_487d0 0x80096910 (INFO) : SUBALIGN(4)
    {
        *game_487D0.o(.rodata)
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
    /* ROM-verified constants and condition switch: docs/evidence/data-layout/game_a28b0_float_constants.md. */
    .game_rodata_a28b0 0x8009A120 (INFO) : SUBALIGN(4) { *game_A28B0.o(.rodata) }
    /* ROM-verified tables and constants: docs/evidence/data-layout/game_3df10_spawn_constants.md. */
    .game_rodata_3df10 0x80096450 (INFO) : SUBALIGN(4) { *game_3DF10.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_3e890_float_constants.md. */
    .game_rodata_3e890 0x800964C0 (INFO) : SUBALIGN(4) { *game_3E890.o(.rodata) }
    /* ROM-verified constant: docs/evidence/data-layout/game_3f820_float_constant.md. */
    .game_rodata_3f820 0x80096570 (INFO) : SUBALIGN(4) { *game_3F820.o(.rodata) }
    /* ROM-verified constants and func_150130B4 tables/switch table: docs/evidence/data-layout/game_40490_float_constants.md. */
    .game_rodata_40490_0 0x80096580 (INFO) : SUBALIGN(4) { *game_40490.o(.rodata.40490_0) }
    .game_rodata_40490_64 0x800965E4 (INFO) : SUBALIGN(4) { *game_40490.o(.rodata.40490_64) }
    .game_rodata_40490_b0 0x80096630 (INFO) : SUBALIGN(4) { *game_40490.o(.rodata.40490_b0) }
    .game_rodata_40490_c0 0x80096688 (INFO) : SUBALIGN(4) { *game_40490.o(.rodata.40490_c0) }
    /* ROM-verified constants: docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_1f2730_0 0x800AAA90 (INFO) : SUBALIGN(4) { *game_1F2730.o(.rodata.1f2730_0) }
    .game_rodata_1f2730_24 0x800AAAB4 (INFO) : SUBALIGN(4) { *game_1F2730.o(.rodata.1f2730_24) }
    .game_rodata_1f2730_2c 0x800AAACC (INFO) : SUBALIGN(4) { *game_1F2730.o(.rodata.1f2730_2c) }
    .game_rodata_1f2730_38 0x800AAADC (INFO) : SUBALIGN(4) { *game_1F2730.o(.rodata.1f2730_38) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1e9a30_float_constants.md. */
    .game_rodata_1e9a30 0x800AA868 (INFO) : SUBALIGN(4) { *game_1E9A30.o(.rodata) }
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
    .game_rodata_f5d80_0 0x800A0500 (INFO) : SUBALIGN(4) { *game_F5D80.o(.rodata.f5d80_0) }
    .game_rodata_f5d80_28 0x800A052C (INFO) : SUBALIGN(4) { *game_F5D80.o(.rodata.f5d80_28) }
    /* func_150CA150 literals: docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_f5d80_6c 0x800A05A0 (INFO) : SUBALIGN(4) { *game_F5D80.o(.rodata.f5d80_6c) }
    /* ROM-verified constants: docs/evidence/data-layout/game_127060_float_constants.md. */
    .game_rodata_127060 0x800A1D60 (INFO) : SUBALIGN(4) { *game_127060.o(.rodata) }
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
    .game_rodata_1ef500_0 0x800AA9D0 (INFO) : SUBALIGN(4) { *game_1EF500.o(.rodata.1ef500_0) }
    .game_rodata_1ef500_60 0x800AAA38 (INFO) : SUBALIGN(4) { *game_1EF500.o(.rodata.1ef500_60) }
    .game_rodata_1ef500_64 0x800AAA64 (INFO) : SUBALIGN(4) { *game_1EF500.o(.rodata.1ef500_64) }
    .game_rodata_1ef500_7c 0x800AAA7C (INFO) : SUBALIGN(4) { *game_1EF500.o(.rodata.1ef500_7c) }
    /* ROM-verified constants: docs/evidence/data-layout/game_e8c10_float_constants.md. */
    .game_rodata_e8c10 0x8009FE90 (INFO) : SUBALIGN(4)
    {
        *game_E8C10.o(.rodata)
    }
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
    .game_rodata_14ee80 0x800A3420 (INFO) : SUBALIGN(4) { *game_14EE80.o(.rodata) }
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
    /* ROM-verified constants: docs/evidence/data-layout/game_83300_float_constants.md
     * and docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_83300_0 0x80099420 (INFO) : SUBALIGN(4) { *game_83300.o(.rodata.83300_0) }
    .game_rodata_83300_18 0x80099438 (INFO) : SUBALIGN(4) { *game_83300.o(.rodata.83300_18) }
    .game_rodata_83300_20 0x80099488 (INFO) : SUBALIGN(4) { *game_83300.o(.rodata.83300_20) }
    .game_rodata_83300_40 0x800994DC (INFO) : SUBALIGN(4) { *game_83300.o(.rodata.83300_40) }
    /* func_1505E874 kind switch: docs/evidence/data-layout/game_83300_jump_table.md. */
    .game_rodata_83300_70 0x80099540 (INFO) : SUBALIGN(4) { *game_83300.o(.rodata.83300_70) }
    .game_rodata_83300_15c 0x8009962C (INFO) : SUBALIGN(4) { *game_83300.o(.rodata.83300_15c) }
    .game_rodata_83300_164 0x80099634 (INFO) : SUBALIGN(4) { *game_83300.o(.rodata.83300_164) }
    .game_rodata_83300_1bc 0x8009968C (INFO) : SUBALIGN(4) { *game_83300.o(.rodata.83300_1bc) }
    .game_rodata_83300_1c0 0x80099694 (INFO) : SUBALIGN(4) { *game_83300.o(.rodata.83300_1c0) }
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
    /* func_150403C8 and func_15040A78 switch tables: docs/evidence/data-layout/game_6d800_jump_table.md. */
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

    /* 51-entry format switch table, then func_15043384's 30000.0f literal. */
    .game_rodata_70200 0x80098B98 (INFO) : SUBALIGN(4)
    {
        *game_70200.o(.rodata)
    }
    /* Reviewed automation tables: docs/evidence/data-layout/automation_jump_tables.md. */
    .game_rodata_433f0 0x800966C0 (INFO) : SUBALIGN(4) { *game_433F0.o(.rodata) }
    /* func_150169A0 stage and player-kind switch tables and scales: docs/evidence/data-layout/game_43d00_jump_tables.md. */
    .game_rodata_43d00 0x80096760 (INFO) : SUBALIGN(4) { *game_43D00.o(.rodata) }
    /* func_1502460C and func_150265CC constants and switch tables: docs/evidence/data-layout/game_50d80_command_tables.md. */
    .game_rodata_50d80 0x80096A20 (INFO) : SUBALIGN(4) { *game_50D80.o(.rodata) }
    .game_rodata_58f80 0x80096DE0 (INFO) : SUBALIGN(4) { *game_58F80.o(.rodata) }
    /* func_15081E78 table and literal: docs/evidence/data-layout/automation_jump_tables.md. */
    .game_rodata_aeb40_0 0x8009CBE4 (INFO) : SUBALIGN(4) { *game_AEB40.o(.rodata.aeb40_0) }
    .game_rodata_aeb40_44 0x8009CC28 (INFO) : SUBALIGN(4) { *game_AEB40.o(.rodata.aeb40_44) }
    .game_rodata_aeb40_48 0x8009CC40 (INFO) : SUBALIGN(4) { *game_AEB40.o(.rodata.aeb40_48) }
    .game_rodata_aeb40_15c 0x8009CD54 (INFO) : SUBALIGN(4) { *game_AEB40.o(.rodata.aeb40_15c) }
    .game_rodata_b4080_4 0x8009D9E0 (INFO) : SUBALIGN(4) { *game_B4080.o(.rodata.b4080_4) }
    .game_rodata_b4080_10 0x8009D9F0 (INFO) : SUBALIGN(4) { *game_B4080.o(.rodata.b4080_10) }
    .game_rodata_b4080_20 0x8009DA18 (INFO) : SUBALIGN(4) { *game_B4080.o(.rodata.b4080_20) }
    .game_rodata_b4080_0 0x8009DA20 (INFO) : SUBALIGN(4) { *game_B4080.o(.rodata.b4080_0) }
    .game_rodata_b4080_28 0x8009DA24 (INFO) : SUBALIGN(4) { *game_B4080.o(.rodata.b4080_28) }
    .game_rodata_b4080_48 0x8009DA44 (INFO) : SUBALIGN(4) { *game_B4080.o(.rodata.b4080_48) }
    .game_rodata_b4080_60 0x8009DA5C (INFO) : SUBALIGN(4) { *game_B4080.o(.rodata.b4080_60) }
    .game_rodata_b4080_64 0x8009DA60 (INFO) : SUBALIGN(4) { *game_B4080.o(.rodata.b4080_64) }
    .game_rodata_b4080_6c 0x8009DA68 (INFO) : SUBALIGN(4) { *game_B4080.o(.rodata.b4080_6c) }
    .game_rodata_b4080_70 0x8009DA6C (INFO) : SUBALIGN(4) { *game_B4080.o(.rodata.b4080_70) }
    .game_rodata_b4080_90 0x8009DA90 (INFO) : SUBALIGN(4) { *game_B4080.o(.rodata.b4080_90) }
    .game_rodata_b4080_94 0x8009DA94 (INFO) : SUBALIGN(4) { *game_B4080.o(.rodata.b4080_94) }
    .game_rodata_b4080_190 0x8009DB90 (INFO) : SUBALIGN(4) { *game_B4080.o(.rodata.b4080_190) }
    .game_rodata_16ee20_0 0x800A5200 (INFO) : SUBALIGN(4) { *game_16EE20.o(.rodata.16ee20_0) }
    .game_rodata_16ee20_18 0x800A5480 (INFO) : SUBALIGN(4) { *game_16EE20.o(.rodata.16ee20_18) }
    .game_rodata_16ee20_1bc 0x800A5218 (INFO) : SUBALIGN(4) { *game_16EE20.o(.rodata.16ee20_1bc) }
    .game_rodata_16ee20_270 0x800A52CC (INFO) : SUBALIGN(4) { *game_16EE20.o(.rodata.16ee20_270) }
    .game_rodata_16ee20_3d4 0x800A5430 (INFO) : SUBALIGN(4) { *game_16EE20.o(.rodata.16ee20_3d4) }
    /* func_1514306C table: docs/evidence/data-layout/automation_jump_tables.md. */
    .game_rodata_16ee20_414 0x800A562C (INFO) : SUBALIGN(4) { *game_16EE20.o(.rodata.16ee20_414) }
    .game_rodata_16ee20_42c 0x800A5648 (INFO) : SUBALIGN(4) { *game_16EE20.o(.rodata.16ee20_42c) }
    .game_rodata_16ee20_440 0x800A565C (INFO) : SUBALIGN(4) { *game_16EE20.o(.rodata.16ee20_440) }
    /* func_1514470C literal: docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_16ee20_478 0x800A56A0 (INFO) : SUBALIGN(4) { *game_16EE20.o(.rodata.16ee20_478) }
    /* func_15145740 literals: docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_16ee20_47c 0x800A56B4 (INFO) : SUBALIGN(4) { *game_16EE20.o(.rodata.16ee20_47c) }
    .game_rodata_1c1150 0x800A8210 (INFO) : SUBALIGN(4) { *game_1C1150.o(.rodata) }
    /* func_15194408 table and literals: docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    /* func_15194FF4 switch tables: docs/evidence/data-layout/game_1c1150_jump_tables.md. */
    /* func_151951E0 literal: docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    /* Reviewed manual switch tables: docs/evidence/data-layout/manual_batch_jump_tables.md. */
    /* func_1501C57C switch tables: docs/evidence/data-layout/game_48fd0_jump_tables.md. */
    .game_rodata_48fd0 0x80096960 (INFO) : SUBALIGN(4) { *game_48FD0.o(.rodata) }
    .game_rodata_49be0 0x800969A0 (INFO) : SUBALIGN(4) { *game_49BE0.o(.rodata) }
    .game_rodata_cd860 0x8009F550 (INFO) : SUBALIGN(4) { *game_CD860.o(.rodata) }
    /* Four constants and three switch tables: docs/evidence/data-layout/game_cde80_float_constant.md. */
    .game_rodata_cde80 0x8009F5A0 (INFO) : SUBALIGN(4) { *game_CDE80.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_bc510_float_constants.md. */
    .game_rodata_bc510 0x8009DC90 (INFO) : SUBALIGN(4) { *game_BC510.o(.rodata) }
    /* ROM-verified constant: docs/evidence/data-layout/game_1ec390_float_constant.md. */
    .game_rodata_1ec390 0x800AA8E4 (INFO) : SUBALIGN(4) { *game_1EC390.o(.rodata) }
    /* game_179F30 switch tables, setup literals and switch table:
     * docs/evidence/data-layout/game_179f30_jump_tables.md and
     * docs/evidence/data-layout/game_179f30_float_constants.md. */
    .game_rodata_179f30 0x800A58A0 (INFO) : SUBALIGN(4) { *game_179F30.o(.rodata) }
    /* Recovered blocked switches: docs/evidence/data-layout/blocked_switch_jump_tables.md. */
    .game_rodata_5d2c0_0 0x80096F40 (INFO) : SUBALIGN(4) { *game_5D2C0.o(.rodata.5d2c0_0) }
    .game_rodata_5d2c0_3c 0x80096F7C (INFO) : SUBALIGN(4) { *game_5D2C0.o(.rodata.5d2c0_3c) }
    .game_rodata_5d2c0_dc 0x8009701C (INFO) : SUBALIGN(4) { *game_5D2C0.o(.rodata.5d2c0_dc) }
    .game_rodata_5d2c0_19c 0x800970E0 (INFO) : SUBALIGN(4) { *game_5D2C0.o(.rodata.5d2c0_19c) }
    .game_rodata_5d2c0_228 0x8009716C (INFO) : SUBALIGN(4) { *game_5D2C0.o(.rodata.5d2c0_228) }
    .game_rodata_5d2c0_2d4 0x80097218 (INFO) : SUBALIGN(4) { *game_5D2C0.o(.rodata.5d2c0_2d4) }
    .game_rodata_5d2c0_348 0x8009728C (INFO) : SUBALIGN(4) { *game_5D2C0.o(.rodata.5d2c0_348) }
    .game_rodata_5d2c0_388 0x800972CC (INFO) : SUBALIGN(4) { *game_5D2C0.o(.rodata.5d2c0_388) }
    .game_rodata_5d2c0_ac4 0x80097A08 (INFO) : SUBALIGN(4) { *game_5D2C0.o(.rodata.5d2c0_ac4) }
    .game_rodata_5d2c0_bfc 0x80097B40 (INFO) : SUBALIGN(4) { *game_5D2C0.o(.rodata.5d2c0_bfc) }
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
    /* Six switch targets: docs/evidence/data-layout/game_11f780_jump_table.md. */
    .game_rodata_11f780 0x800A192C (INFO) : SUBALIGN(4) { *game_11F780.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_11ff10_float_constants.md. */
    .game_rodata_11ff10 0x800A1950 (INFO) : SUBALIGN(4) { *game_11FF10.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_121a20_float_constants.md. */
    .game_rodata_121a20_0 0x800A19F0 (INFO) : SUBALIGN(4) { *game_121A20.o(.rodata.121a20_0) }
    .game_rodata_121a20_74 0x800A1A64 (INFO) : SUBALIGN(4) { *game_121A20.o(.rodata.121a20_74) }
    .game_rodata_121a20_94 0x800A1A98 (INFO) : SUBALIGN(4) { *game_121A20.o(.rodata.121a20_94) }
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
    /* Twelve setter and seven selector targets: docs/evidence/data-layout/game_b21b0_jump_table.md. */
    .game_rodata_b21b0 0x8009D970 (INFO) : SUBALIGN(4) { *game_B21B0.o(.rodata) }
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
    /* Pending actor actions: docs/evidence/data-layout/game_90840_jump_table.md. */
    .game_rodata_90840_0 0x800996A0 (INFO) : SUBALIGN(4) { *game_90840.o(.rodata.90840_0) }
    .game_rodata_90840_38 0x800996D8 (INFO) : SUBALIGN(4) { *game_90840.o(.rodata.90840_38) }
    /* func_150642AC switch table and constants, then func_15064B94 constants:
     * docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_90840_f0 0x800997A0 (INFO) : SUBALIGN(4) { *game_90840.o(.rodata.90840_f0) }
    .game_rodata_90840_120 0x800997D0 (INFO) : SUBALIGN(4) { *game_90840.o(.rodata.90840_120) }
    .game_rodata_90840_138 0x800997E8 (INFO) : SUBALIGN(4) { *game_90840.o(.rodata.90840_138) }
    /* func_15065A5C action switch table and constants: same record. */
    .game_rodata_90840_1d0 0x80099880 (INFO) : SUBALIGN(4) { *game_90840.o(.rodata.90840_1d0) }
    .game_rodata_90840_2d8 0x80099988 (INFO) : SUBALIGN(4) { *game_90840.o(.rodata.90840_2d8) }
    /* Hatch switch and its literal, flame literals: docs/evidence/data-layout/game_rodata_literal_sub_pools.md;
     * sound-event switch: docs/evidence/data-layout/game_1483e0_jump_table.md. */
    .game_rodata_1483e0_0 0x800A3198 (INFO) : SUBALIGN(4) { *game_1483E0.o(.rodata.1483e0_0) }
    .game_rodata_1483e0_20 0x800A31B8 (INFO) : SUBALIGN(4) { *game_1483E0.o(.rodata.1483e0_20) }
    .game_rodata_1483e0_24 0x800A31CC (INFO) : SUBALIGN(4) { *game_1483E0.o(.rodata.1483e0_24) }
    .game_rodata_1483e0_28 0x800A31F8 (INFO) : SUBALIGN(4) { *game_1483E0.o(.rodata.1483e0_28) }
    .game_rodata_1483e0_38 0x800A3218 (INFO) : SUBALIGN(4) { *game_1483E0.o(.rodata.1483e0_38) }
    .game_rodata_1483e0_110 0x800A32F0 (INFO) : SUBALIGN(4) { *game_1483E0.o(.rodata.1483e0_110) }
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
    .game_rodata_16dc80 0x800A51F8 (INFO) : SUBALIGN(4) { *game_16DC80.o(.rodata) }
    /* Slot-type switch and scale constants: docs/evidence/data-layout/game_1b0740_jump_table_constants.md. */
    .game_rodata_1b0740 0x800A72D0 (INFO) : SUBALIGN(4) { *game_1B0740.o(.rodata) }
    /* Shadow projection literals: docs/evidence/data-layout/game_1b1600_float_constants.md. */
    .game_rodata_1b1600 0x800A7350 (INFO) : SUBALIGN(4) { *game_1B1600.o(.rodata) }
    /* Character blood-profile switch: docs/evidence/data-layout/game_blood_jump_tables.md;
     * spray literals: docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_blood_0 0x800A3C30 (INFO) : SUBALIGN(4) { *blood.o(.rodata.blood_0) }
    .game_rodata_blood_5bc 0x800A3FB4 (INFO) : SUBALIGN(4) { *blood.o(.rodata.blood_5bc) }
    .game_rodata_blood_384 0x800A4118 (INFO) : SUBALIGN(4) { *blood.o(.rodata.blood_384) }
    .game_rodata_blood_5e0 0x800A4350 (INFO) : SUBALIGN(4) { *blood.o(.rodata.blood_5e0) }
    .game_rodata_blood_7e4 0x800A4554 (INFO) : SUBALIGN(4) { *blood.o(.rodata.blood_7e4) }
    .game_rodata_blood_840 0x800A45B8 (INFO) : SUBALIGN(4) { *blood.o(.rodata.blood_840) }
    .game_rodata_blood_8a4 0x800A4634 (INFO) : SUBALIGN(4) { *blood.o(.rodata.blood_8a4) }
    .game_rodata_blood_8c0 0x800A4650 (INFO) : SUBALIGN(4) { *blood.o(.rodata.blood_8c0) }
    .game_rodata_blood_a8c 0x800A4874 (INFO) : SUBALIGN(4) { *blood.o(.rodata.blood_a8c) }
    .game_rodata_blood_adc 0x800A48C4 (INFO) : SUBALIGN(4) { *blood.o(.rodata.blood_adc) }
    .game_rodata_blood_b10 0x800A4900 (INFO) : SUBALIGN(4) { *blood.o(.rodata.blood_b10) }
    .game_rodata_blood_b48 0x800A4950 (INFO) : SUBALIGN(4) { *blood.o(.rodata.blood_b48) }
    /* Two six-entry switch tables: docs/evidence/data-layout/game_c98f0_jump_table.md. */
    .game_rodata_c98f0 0x8009E440 (INFO) : SUBALIGN(4) { *game_C98F0.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_39750_float_constants.md. */
    .game_rodata_39750 0x800960F0 (INFO) : SUBALIGN(4) { *game_39750.o(.rodata) }
    /* Sixteen ROM-proven entries: docs/evidence/data-layout/game_3ba70_jump_table.md. */
    .game_rodata_3ba70 0x800961D0 (INFO) : SUBALIGN(4) { *game_3BA70.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_3c740_float_constants.md. */
    .game_rodata_3c740 0x80096250 (INFO) : SUBALIGN(4) { *game_3C740.o(.rodata) }
    /* Eleven strings, eighteen constants and fifty-five ROM-proven entries (seven tables): docs/evidence/data-layout/game_20b0d0_jump_table.md. */
    .game_rodata_20b0d0_0 0x800AB570 (INFO) : SUBALIGN(4) { *game_20B0D0.o(.rodata.20b0d0_0) }
    .game_rodata_20b0d0_2c8 0x800AB7D4 (INFO) : SUBALIGN(4) { *game_20B0D0.o(.rodata.20b0d0_2c8) }
    .game_rodata_20b0d0_264 0x800AB804 (INFO) : SUBALIGN(4) { *game_20B0D0.o(.rodata.20b0d0_264) }
    .game_rodata_20b0d0_2f8 0x800AB810 (INFO) : SUBALIGN(4) { *game_20B0D0.o(.rodata.20b0d0_2f8) }
    .game_rodata_20b0d0_384 0x800AB89C (INFO) : SUBALIGN(4) { *game_20B0D0.o(.rodata.20b0d0_384) }
    .game_rodata_20b0d0_3b4 0x800AB8CC (INFO) : SUBALIGN(4) { *game_20B0D0.o(.rodata.20b0d0_3b4) }
    .game_rodata_20b0d0_270 0x800AB908 (INFO) : SUBALIGN(4) { *game_20B0D0.o(.rodata.20b0d0_270) }
    .game_rodata_20b0d0_3f0 0x800AB960 (INFO) : SUBALIGN(4) { *game_20B0D0.o(.rodata.20b0d0_3f0) }
    .game_rodata_20b0d0_408 0x800AB978 (INFO) : SUBALIGN(4) { *game_20B0D0.o(.rodata.20b0d0_408) }
    .game_rodata_20b0d0_420 0x800AB990 (INFO) : SUBALIGN(4) { *game_20B0D0.o(.rodata.20b0d0_420) }
    .game_rodata_20b0d0_424 0x800AB994 (INFO) : SUBALIGN(4) { *game_20B0D0.o(.rodata.20b0d0_424) }
    .game_rodata_20b0d0_44c 0x800AB9BC (INFO) : SUBALIGN(4) { *game_20B0D0.o(.rodata.20b0d0_44c) }
    .game_rodata_20b0d0_474 0x800AB9E4 (INFO) : SUBALIGN(4) { *game_20B0D0.o(.rodata.20b0d0_474) }
    .game_rodata_20b0d0_47c 0x800AB9EC (INFO) : SUBALIGN(4) { *game_20B0D0.o(.rodata.20b0d0_47c) }
    .game_rodata_20b0d0_494 0x800ABA04 (INFO) : SUBALIGN(4) { *game_20B0D0.o(.rodata.20b0d0_494) }
    .game_rodata_20b0d0_4ac 0x800ABA1C (INFO) : SUBALIGN(4) { *game_20B0D0.o(.rodata.20b0d0_4ac) }
    .game_rodata_20b0d0_4bc 0x800ABA38 (INFO) : SUBALIGN(4) { *game_20B0D0.o(.rodata.20b0d0_4bc) }
    .game_rodata_20b0d0_4e8 0x800ABA64 (INFO) : SUBALIGN(4) { *game_20B0D0.o(.rodata.20b0d0_4e8) }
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
    .game_rodata_32F10_data 0x80082B40 (INFO) : SUBALIGN(4) { *game_32F10.o(.data) }
    .game_rodata_33990_data 0x80082BB0 (INFO) : SUBALIGN(4) { *game_33990.o(.data) }
    .game_rodata_35D20_data 0x80082BD0 (INFO) : SUBALIGN(4) { *game_35D20.o(.data) }
    .game_rodata_36680_data 0x80082BE0 (INFO) : SUBALIGN(4) { *game_36680.o(.data) }
    .game_rodata_3B920_data 0x80082D90 (INFO) : SUBALIGN(4) { *game_3B920.o(.data) }
    .game_rodata_40490_data 0x80082E30 (INFO) : SUBALIGN(4) { *game_40490.o(.data) }
    .game_rodata_42DD0_data 0x80082F80 (INFO) : SUBALIGN(4) { *game_42DD0.o(.data) }
    .game_rodata_45B80_data 0x80082F90 (INFO) : SUBALIGN(4) { *game_45B80.o(.data) }
    .game_rodata_48B10_data 0x80084040 (INFO) : SUBALIGN(4) { *game_48B10.o(.data) }
    .game_rodata_48FD0_data 0x80084060 (INFO) : SUBALIGN(4) { *game_48FD0.o(.data) }
    .game_rodata_49D30_data 0x80084070 (INFO) : SUBALIGN(4) { *game_49D30.o(.data) }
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
    .game_rodata_FD1D0_data 0x800888A0 (INFO) : SUBALIGN(4) { *game_FD1D0.o(.data) }
    .game_rodata_FDD70_data 0x800888C0 (INFO) : SUBALIGN(4) { *game_FDD70.o(.data) }
    .game_rodata_104AE0_data 0x80088900 (INFO) : SUBALIGN(4) { *game_104AE0.o(.data) }
    .game_rodata_108320_data 0x80088910 (INFO) : SUBALIGN(4) { *game_108320.o(.data) }
    .game_rodata_10B7D0_data 0x80088950 (INFO) : SUBALIGN(4) { *game_10B7D0.o(.data) }
    .game_rodata_10C170_data 0x80088960 (INFO) : SUBALIGN(4) { *game_10C170.o(.data) }
    .game_rodata_10ED10_data 0x80088990 (INFO) : SUBALIGN(4) { *game_10ED10.o(.data) }
    .game_rodata_10EF60_data 0x800889E0 (INFO) : SUBALIGN(4) { *game_10EF60.o(.data) }
    .game_rodata_112F90_data 0x80088A00 (INFO) : SUBALIGN(4) { *game_112F90.o(.data) }
    .game_rodata_1136E0_data 0x80088A10 (INFO) : SUBALIGN(4) { *game_1136E0.o(.data) }
    .game_rodata_115D70_data 0x80088A80 (INFO) : SUBALIGN(4) { *game_115D70.o(.data) }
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
    .game_rodata_13D350_data 0x80089130 (INFO) : SUBALIGN(4) { *game_13D350.o(.data) }
    .game_rodata_13F9D0_data 0x80089230 (INFO) : SUBALIGN(4) { *game_13F9D0.o(.data) }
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
    .game_rodata_205C90_data 0x8008FCC0 (INFO) : SUBALIGN(4) { *game_205C90.o(.data) }
    .game_rodata_2062D0_data 0x8008FCD0 (INFO) : SUBALIGN(4) { *game_2062D0.o(.data) }
    .game_rodata_20B0D0_data 0x8008FEF0 (INFO) : SUBALIGN(4) { *game_20B0D0.o(.data) }
    .game_rodata_215960_data 0x8008FFC0 (INFO) : SUBALIGN(4) { *game_215960.o(.data) }
    /* Unit-owned initialized data: docs/evidence/data-layout/game_185560_data.md. */
    .game_rodata_185560_data 0x8008ADD0 (INFO) : SUBALIGN(4) { *game_185560.o(.data) }
    /* Float literals of completed units, formerly read through extern symbols:
       docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_3c3d0 0x80096220 (INFO) : SUBALIGN(4) { *game_3C3D0.o(.rodata) }
    .game_rodata_3f4d0 0x80096530 (INFO) : SUBALIGN(4) { *game_3F4D0.o(.rodata) }
    .game_rodata_3f560 0x80096540 (INFO) : SUBALIGN(4) { *game_3F560.o(.rodata) }
    .game_rodata_44c40 0x800968C0 (INFO) : SUBALIGN(4) { *game_44C40.o(.rodata) }
    /* ROM-verified constant: docs/evidence/data-layout/game_45b80_float_constant.md. */
    .game_rodata_45b80 0x800968D0 (INFO) : SUBALIGN(4) { *game_45B80.o(.rodata) }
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
    .game_rodata_df930 0x8009F900 (INFO) : SUBALIGN(4) { *game_DF930.o(.rodata) }
    .game_rodata_e2880 0x8009FC20 (INFO) : SUBALIGN(4) { *game_E2880.o(.rodata) }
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
    /* ROM-verified constants: docs/evidence/data-layout/game_1104d0_float_constants.md. */
    .game_rodata_1104d0 0x800A1030 (INFO) : SUBALIGN(4) { *game_1104D0.o(.rodata) }
    .game_rodata_1114c0 0x800A1050 (INFO) : SUBALIGN(4) { *game_1114C0.o(.rodata) }
    .game_rodata_114740 0x800A1340 (INFO) : SUBALIGN(4) { *game_114740.o(.rodata) }
    .game_rodata_115d70 0x800A1378 (INFO) : SUBALIGN(4) { *game_115D70.o(.rodata) }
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
    .game_rodata_15a840 0x800A36E0 (INFO) : SUBALIGN(4) { *game_15A840.o(.rodata) }
    .game_rodata_15b200 0x800A3710 (INFO) : SUBALIGN(4) { *game_15B200.o(.rodata) }
    .game_rodata_176a00 0x800A5780 (INFO) : SUBALIGN(4) { *game_176A00.o(.rodata) }
    .game_rodata_177480 0x800A5794 (INFO) : SUBALIGN(4) { *game_177480.o(.rodata) }
    .game_rodata_197c20 0x800A6CD0 (INFO) : SUBALIGN(4) { *game_197C20.o(.rodata) }
    .game_rodata_19eab0 0x800A6FC0 (INFO) : SUBALIGN(4) { *game_19EAB0.o(.rodata) }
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
    .game_rodata_44a90 0x800968B0 (INFO) : SUBALIGN(4) { *game_44A90.o(.rodata) }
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
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_1df510 0x800AA320 (INFO) : SUBALIGN(4) { *game_1DF510.o(.rodata) }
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
    .game_rodata_data_8009A42C 0x8009A42C (INFO) : SUBALIGN(4) { *game_data_8009A42C.o(.rodata) }
    /* Data-only file, original file unknown: docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_8009A42C_data 0x80086AA0 (INFO) : SUBALIGN(4) { *game_data_8009A42C.o(.data) }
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
    /* The unit's whole .rodata: one effect kind. */
    .game_rodata_205C90 0x800AB300 (INFO) : SUBALIGN(4) { *game_205C90.o(.rodata) }
    /* Data-only file, original file unknown: docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_800990C0 0x800990C0 (INFO) : SUBALIGN(4) { *game_data_800990C0.o(.rodata) }
    /* Data-only file, original file unknown: docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_800A1290 0x800A1290 (INFO) : SUBALIGN(4) { *game_data_800A1290.o(.rodata) }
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
    .game_rodata_3CE80 0x80096320 (INFO) : SUBALIGN(4) { *game_3CE80.o(.rodata) }
    /* The unit's whole .rodata: the ends of six hanging lines. */
    .game_rodata_3D5C0 0x800963A0 (INFO) : SUBALIGN(4) { *game_3D5C0.o(.rodata) }
    /* The unit's whole .rodata: the ends of one hanging line. */
    .game_rodata_3DC30 0x80096430 (INFO) : SUBALIGN(4) { *game_3DC30.o(.rodata) }
    /* The unit's whole .rodata: five colour ramp lengths and four ramps. */
    .game_rodata_48B10 0x80096920 (INFO) : SUBALIGN(4) { *game_48B10.o(.rodata) }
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
    /* Data-only file, original file unknown: a joint point and six tables by spawn kind. docs/evidence/data-layout/game_data_files.md. */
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
}
__game_rodata_b4080_0_base = ADDR(.game_rodata_b4080_0);
__game_rodata_b4080_4_base = ADDR(.game_rodata_b4080_4) - 0x4;
__game_rodata_b4080_10_base = ADDR(.game_rodata_b4080_10) - 0x10;
__game_rodata_b4080_20_base = ADDR(.game_rodata_b4080_20) - 0x20;
__game_rodata_b4080_28_base = ADDR(.game_rodata_b4080_28) - 0x28;
__game_rodata_b4080_48_base = ADDR(.game_rodata_b4080_48) - 0x48;
__game_rodata_b4080_60_base = ADDR(.game_rodata_b4080_60) - 0x60;
__game_rodata_b4080_64_base = ADDR(.game_rodata_b4080_64) - 0x64;
__game_rodata_b4080_6c_base = ADDR(.game_rodata_b4080_6c) - 0x6C;
__game_rodata_b4080_70_base = ADDR(.game_rodata_b4080_70) - 0x70;
__game_rodata_b4080_90_base = ADDR(.game_rodata_b4080_90) - 0x90;
__game_rodata_b4080_94_base = ADDR(.game_rodata_b4080_94) - 0x94;
__game_rodata_b4080_190_base = ADDR(.game_rodata_b4080_190) - 0x190;
__game_rodata_5d2c0_0_base = ADDR(.game_rodata_5d2c0_0);
__game_rodata_5d2c0_3c_base = ADDR(.game_rodata_5d2c0_3c) - 0x3C;
__game_rodata_5d2c0_dc_base = ADDR(.game_rodata_5d2c0_dc) - 0xDC;
__game_rodata_5d2c0_19c_base = ADDR(.game_rodata_5d2c0_19c) - 0x19C;
__game_rodata_5d2c0_228_base = ADDR(.game_rodata_5d2c0_228) - 0x228;
__game_rodata_5d2c0_2d4_base = ADDR(.game_rodata_5d2c0_2d4) - 0x2D4;
__game_rodata_5d2c0_348_base = ADDR(.game_rodata_5d2c0_348) - 0x348;
__game_rodata_5d2c0_388_base = ADDR(.game_rodata_5d2c0_388) - 0x388;
__game_rodata_5d2c0_ac4_base = ADDR(.game_rodata_5d2c0_ac4) - 0xAC4;
__game_rodata_5d2c0_bfc_base = ADDR(.game_rodata_5d2c0_bfc) - 0xBFC;
__game_rodata_16ee20_0_base = ADDR(.game_rodata_16ee20_0);
__game_rodata_16ee20_18_base = ADDR(.game_rodata_16ee20_18) - 0x18;
__game_rodata_16ee20_1bc_base = ADDR(.game_rodata_16ee20_1bc) - 0x1BC;
__game_rodata_16ee20_270_base = ADDR(.game_rodata_16ee20_270) - 0x270;
__game_rodata_16ee20_3d4_base = ADDR(.game_rodata_16ee20_3d4) - 0x3D4;
__game_rodata_16ee20_414_base = ADDR(.game_rodata_16ee20_414) - 0x414;
__game_rodata_16ee20_42c_base = ADDR(.game_rodata_16ee20_42c) - 0x42C;
__game_rodata_16ee20_440_base = ADDR(.game_rodata_16ee20_440) - 0x440;
__game_rodata_16ee20_478_base = ADDR(.game_rodata_16ee20_478) - 0x478;
__game_rodata_16ee20_47c_base = ADDR(.game_rodata_16ee20_47c) - 0x47C;
__game_rodata_11d830_0_base = ADDR(.game_rodata_11d830_0);
__game_rodata_11d830_4_base = ADDR(.game_rodata_11d830_4) - 0x4;
__game_rodata_83300_0_base = ADDR(.game_rodata_83300_0);
__game_rodata_83300_18_base = ADDR(.game_rodata_83300_18) - 0x18;
__game_rodata_83300_20_base = ADDR(.game_rodata_83300_20) - 0x20;
__game_rodata_83300_40_base = ADDR(.game_rodata_83300_40) - 0x40;
__game_rodata_83300_70_base = ADDR(.game_rodata_83300_70) - 0x70;
__game_rodata_83300_15c_base = ADDR(.game_rodata_83300_15c) - 0x15C;
__game_rodata_83300_164_base = ADDR(.game_rodata_83300_164) - 0x164;
__game_rodata_83300_1bc_base = ADDR(.game_rodata_83300_1bc) - 0x1BC;
__game_rodata_83300_1c0_base = ADDR(.game_rodata_83300_1c0) - 0x1C0;
__game_rodata_1f2730_0_base = ADDR(.game_rodata_1f2730_0);
__game_rodata_1f2730_24_base = ADDR(.game_rodata_1f2730_24) - 0x24;
__game_rodata_1f2730_2c_base = ADDR(.game_rodata_1f2730_2c) - 0x2C;
__game_rodata_1f2730_38_base = ADDR(.game_rodata_1f2730_38) - 0x38;
__game_rodata_f5d80_0_base = ADDR(.game_rodata_f5d80_0);
__game_rodata_f5d80_28_base = ADDR(.game_rodata_f5d80_28) - 0x28;
__game_rodata_f5d80_6c_base = ADDR(.game_rodata_f5d80_6c) - 0x6C;
__game_rodata_64120_0_base = ADDR(.game_rodata_64120_0);
__game_rodata_64120_4c0_base = ADDR(.game_rodata_64120_4c0) - 0x4C0;
__game_rodata_64120_5c0_base = ADDR(.game_rodata_64120_5c0) - 0x5C0;
__game_rodata_64120_5cc_base = ADDR(.game_rodata_64120_5cc) - 0x5CC;
__game_rodata_64120_5d0_base = ADDR(.game_rodata_64120_5d0) - 0x5D0;
__game_rodata_64120_894_base = ADDR(.game_rodata_64120_894) - 0x894;
__game_rodata_64120_898_base = ADDR(.game_rodata_64120_898) - 0x898;
__game_rodata_64120_89c_base = ADDR(.game_rodata_64120_89c) - 0x89C;
__game_rodata_64120_8a8_base = ADDR(.game_rodata_64120_8a8) - 0x8A8;
__game_rodata_64120_8b4_base = ADDR(.game_rodata_64120_8b4) - 0x8B4;
__game_rodata_64120_8b8_base = ADDR(.game_rodata_64120_8b8) - 0x8B8;
__game_rodata_64120_8cc_base = ADDR(.game_rodata_64120_8cc) - 0x8CC;
__game_rodata_64120_948_base = ADDR(.game_rodata_64120_948) - 0x948;
__game_rodata_64120_958_base = ADDR(.game_rodata_64120_958) - 0x958;
__game_rodata_90840_0_base = ADDR(.game_rodata_90840_0);
__game_rodata_90840_38_base = ADDR(.game_rodata_90840_38) - 0x38;
__game_rodata_90840_f0_base = ADDR(.game_rodata_90840_f0) - 0xF0;
__game_rodata_90840_120_base = ADDR(.game_rodata_90840_120) - 0x120;
__game_rodata_90840_138_base = ADDR(.game_rodata_90840_138) - 0x138;
__game_rodata_90840_1d0_base = ADDR(.game_rodata_90840_1d0) - 0x1D0;
__game_rodata_90840_2d8_base = ADDR(.game_rodata_90840_2d8) - 0x2D8;
__game_rodata_40490_0_base = ADDR(.game_rodata_40490_0);
__game_rodata_40490_64_base = ADDR(.game_rodata_40490_64) - 0x64;
__game_rodata_40490_b0_base = ADDR(.game_rodata_40490_b0) - 0xB0;
__game_rodata_40490_c0_base = ADDR(.game_rodata_40490_c0) - 0xC0;
__game_rodata_1a20a0_0_base = ADDR(.game_rodata_1a20a0_0);
__game_rodata_1a20a0_4_base = ADDR(.game_rodata_1a20a0_4) - 0x4;
__game_rodata_1a20a0_8_base = ADDR(.game_rodata_1a20a0_8) - 0x8;
__game_rodata_camera_camera_0_base = ADDR(.game_rodata_camera_camera_0);
__game_rodata_camera_camera_20_base = ADDR(.game_rodata_camera_camera_20) - 0x20;
__game_rodata_camera_camera_24_base = ADDR(.game_rodata_camera_camera_24) - 0x24;
__game_rodata_camera_camera_4c_base = ADDR(.game_rodata_camera_camera_4c) - 0x4C;
__game_rodata_20b0d0_0_base = ADDR(.game_rodata_20b0d0_0);
__game_rodata_20b0d0_2c8_base = ADDR(.game_rodata_20b0d0_2c8) - 0x2C8;
__game_rodata_20b0d0_264_base = ADDR(.game_rodata_20b0d0_264) - 0x264;
__game_rodata_20b0d0_2f8_base = ADDR(.game_rodata_20b0d0_2f8) - 0x2F8;
__game_rodata_20b0d0_270_base = ADDR(.game_rodata_20b0d0_270) - 0x270;
__game_rodata_20b0d0_384_base = ADDR(.game_rodata_20b0d0_384) - 0x384;
__game_rodata_20b0d0_3b4_base = ADDR(.game_rodata_20b0d0_3b4) - 0x3B4;
__game_rodata_20b0d0_3f0_base = ADDR(.game_rodata_20b0d0_3f0) - 0x3F0;
__game_rodata_20b0d0_408_base = ADDR(.game_rodata_20b0d0_408) - 0x408;
__game_rodata_20b0d0_420_base = ADDR(.game_rodata_20b0d0_420) - 0x420;
__game_rodata_20b0d0_424_base = ADDR(.game_rodata_20b0d0_424) - 0x424;
__game_rodata_20b0d0_44c_base = ADDR(.game_rodata_20b0d0_44c) - 0x44C;
__game_rodata_20b0d0_474_base = ADDR(.game_rodata_20b0d0_474) - 0x474;
__game_rodata_20b0d0_47c_base = ADDR(.game_rodata_20b0d0_47c) - 0x47C;
__game_rodata_20b0d0_494_base = ADDR(.game_rodata_20b0d0_494) - 0x494;
__game_rodata_20b0d0_4ac_base = ADDR(.game_rodata_20b0d0_4ac) - 0x4AC;
__game_rodata_20b0d0_4bc_base = ADDR(.game_rodata_20b0d0_4bc) - 0x4BC;
__game_rodata_20b0d0_4e8_base = ADDR(.game_rodata_20b0d0_4e8) - 0x4E8;
__game_rodata_f9430_0_base = ADDR(.game_rodata_f9430_0);
__game_rodata_f9430_84_base = ADDR(.game_rodata_f9430_84) - 0x84;
__game_rodata_f9430_8c_base = ADDR(.game_rodata_f9430_8c) - 0x8C;
__game_rodata_121a20_0_base = ADDR(.game_rodata_121a20_0);
__game_rodata_121a20_74_base = ADDR(.game_rodata_121a20_74) - 0x74;
__game_rodata_121a20_94_base = ADDR(.game_rodata_121a20_94) - 0x94;
__game_rodata_1ef500_0_base = ADDR(.game_rodata_1ef500_0);
__game_rodata_1ef500_60_base = ADDR(.game_rodata_1ef500_60) - 0x60;
__game_rodata_1ef500_64_base = ADDR(.game_rodata_1ef500_64) - 0x64;
__game_rodata_1ef500_7c_base = ADDR(.game_rodata_1ef500_7c) - 0x7C;
__game_rodata_981e0_0_base = ADDR(.game_rodata_981e0_0);
__game_rodata_981e0_15c_base = ADDR(.game_rodata_981e0_15c) - 0x15C;
__game_rodata_981e0_1a0_base = ADDR(.game_rodata_981e0_1a0) - 0x1A0;
__game_rodata_981e0_1a8_base = ADDR(.game_rodata_981e0_1a8) - 0x1A8;
__game_rodata_981e0_1e8_base = ADDR(.game_rodata_981e0_1e8) - 0x1E8;
__game_rodata_981e0_1f8_base = ADDR(.game_rodata_981e0_1f8) - 0x1F8;
__game_rodata_981e0_240_base = ADDR(.game_rodata_981e0_240) - 0x240;
__game_rodata_981e0_254_base = ADDR(.game_rodata_981e0_254) - 0x254;
__game_rodata_981e0_28c_base = ADDR(.game_rodata_981e0_28c) - 0x28C;
__game_rodata_981e0_398_base = ADDR(.game_rodata_981e0_398) - 0x398;
__game_rodata_981e0_418_base = ADDR(.game_rodata_981e0_418) - 0x418;
__game_rodata_981e0_430_base = ADDR(.game_rodata_981e0_430) - 0x430;
__game_rodata_blood_0_base = ADDR(.game_rodata_blood_0);
__game_rodata_blood_5bc_base = ADDR(.game_rodata_blood_5bc) - 0x5BC;
__game_rodata_blood_384_base = ADDR(.game_rodata_blood_384) - 0x384;
__game_rodata_blood_5e0_base = ADDR(.game_rodata_blood_5e0) - 0x5E0;
__game_rodata_blood_7e4_base = ADDR(.game_rodata_blood_7e4) - 0x7E4;
__game_rodata_blood_840_base = ADDR(.game_rodata_blood_840) - 0x840;
__game_rodata_blood_8a4_base = ADDR(.game_rodata_blood_8a4) - 0x8A4;
__game_rodata_blood_8c0_base = ADDR(.game_rodata_blood_8c0) - 0x8C0;
__game_rodata_blood_a8c_base = ADDR(.game_rodata_blood_a8c) - 0xA8C;
__game_rodata_blood_adc_base = ADDR(.game_rodata_blood_adc) - 0xADC;
__game_rodata_blood_b10_base = ADDR(.game_rodata_blood_b10) - 0xB10;
__game_rodata_blood_b48_base = ADDR(.game_rodata_blood_b48) - 0xB48;
__game_rodata_effects_sight_0_base = ADDR(.game_rodata_effects_sight_0);
__game_rodata_effects_sight_8_base = ADDR(.game_rodata_effects_sight_8) - 0x8;
__game_rodata_effects_sight_144_base = ADDR(.game_rodata_effects_sight_144) - 0x144;
__game_rodata_effects_sight_154_base = ADDR(.game_rodata_effects_sight_154) - 0x154;
__game_rodata_effects_sight_178_base = ADDR(.game_rodata_effects_sight_178) - 0x178;
__game_rodata_effects_sight_244_base = ADDR(.game_rodata_effects_sight_244) - 0x244;
__game_rodata_effects_sight_260_base = ADDR(.game_rodata_effects_sight_260) - 0x260;
__game_rodata_aeb40_0_base = ADDR(.game_rodata_aeb40_0);
__game_rodata_aeb40_44_base = ADDR(.game_rodata_aeb40_44) - 0x44;
__game_rodata_aeb40_48_base = ADDR(.game_rodata_aeb40_48) - 0x48;
__game_rodata_aeb40_15c_base = ADDR(.game_rodata_aeb40_15c) - 0x15C;
__game_rodata_1483e0_0_base = ADDR(.game_rodata_1483e0_0);
__game_rodata_1483e0_20_base = ADDR(.game_rodata_1483e0_20) - 0x20;
__game_rodata_1483e0_24_base = ADDR(.game_rodata_1483e0_24) - 0x24;
__game_rodata_1483e0_28_base = ADDR(.game_rodata_1483e0_28) - 0x28;
__game_rodata_1483e0_38_base = ADDR(.game_rodata_1483e0_38) - 0x38;
__game_rodata_1483e0_110_base = ADDR(.game_rodata_1483e0_110) - 0x110;
__game_rodata_14bc30_0_base = ADDR(.game_rodata_14bc30_0);
__game_rodata_14bc30_38_base = ADDR(.game_rodata_14bc30_38) - 0x38;
__game_rodata_14bc30_50_base = ADDR(.game_rodata_14bc30_50) - 0x50;
ASSERT(SIZEOF(.game_rodata_433f0) == 0xA0, "game_433F0 rodata extent changed")
ASSERT(SIZEOF(.game_rodata_43d00) == 0x14C, "game_43D00 switch table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_50d80) == 0x3B4, "game_50D80 constant and switch table extent changed")
ASSERT(SIZEOF(.game_rodata_58f80) == 0x160, "game_58F80 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_aeb40_0) == 0x44, "game_AEB40 func_15081E78 table at 8009CBE4 extent changed")
ASSERT(SIZEOF(.game_rodata_aeb40_44) == 0x4, "game_AEB40 func_15081E78 literal at 8009CC28 extent changed")
ASSERT(SIZEOF(.game_rodata_aeb40_48) == 0x114, "game_AEB40 table at 8009CC40 extent changed")
ASSERT(SIZEOF(.game_rodata_aeb40_15c) == 0x78, "game_AEB40 table at 8009CD54 extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_4) == 0xC, "game_B4080 func_15087350 float literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_10) == 0x10, "game_B4080 func_15087350 double and float literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_20) == 0x8, "game_B4080 func_150896EC literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_0) == 0x4, "game_B4080 func_1508A6FC format string extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_28) == 0x20, "game_B4080 table at 8009DA24 extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_48) == 0x18, "game_B4080 func_15089F9C literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_60) == 0x4, "game_B4080 func_1508B3F8 literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_64) == 0x8, "game_B4080 func_1508B9BC literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_6c) == 0x4, "game_B4080 func_1508C5B8 literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_70) == 0x20, "game_B4080 func_1508CAD8 literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_90) == 0x4, "game_B4080 func_1508DC24 literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_94) == 0xFC, "game_B4080 table at 8009DA94 extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_190) == 0xE4, "game_B4080 table at 8009DB90 extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_0) == 0x18,
       "game_16EE20 tables at 800A5200 extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_18) == 0x1A4,
       "game_16EE20 tables at 800A5480 extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_1bc) == 0xB4, "game_16EE20 table at 800A5218 extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_270) == 0x164, "game_16EE20 table at 800A52CC extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_3d4) == 0x40, "game_16EE20 table at 800A5430 extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_414) == 0x18, "game_16EE20 table at 800A562C extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_42c) == 0x14, "game_16EE20 table at 800A5648 extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_440) == 0x38, "game_16EE20 table at 800A565C extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_478) == 0x4, "game_16EE20 func_1514470C literal extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_47c) == 0x8, "game_16EE20 func_15145740 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1c1150) == 0x4FC, "game_1C1150 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_49be0) == 0x1C, "game_49BE0 table extent changed")
ASSERT(SIZEOF(.game_rodata_cd860) == 0x4C, "game_CD860 table extent changed")
ASSERT(SIZEOF(.game_rodata_cde80) == 0xD4, "game_CDE80 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_bc510) == 0x204, "game_BC510 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1ec390) == 0x4C, "game_1EC390 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_179f30) == 0x5C0, "game_179F30 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_5d2c0_0) == 0x3C, "game_5D2C0 func_15031A50 first table at 80096F40 extent changed")
ASSERT(SIZEOF(.game_rodata_5d2c0_3c) == 0xA0, "game_5D2C0 func_15031A50 second table at 80096F7C extent changed")
ASSERT(SIZEOF(.game_rodata_5d2c0_dc) == 0xC0, "game_5D2C0 func_15031C14 table at 8009701C extent changed")
ASSERT(SIZEOF(.game_rodata_5d2c0_19c) == 0x8C, "game_5D2C0 func_15031FC8 table at 800970E0 extent changed")
ASSERT(SIZEOF(.game_rodata_5d2c0_228) == 0xAC, "game_5D2C0 func_15031FC8 table at 8009716C extent changed")
ASSERT(SIZEOF(.game_rodata_5d2c0_2d4) == 0x74, "game_5D2C0 func_15031FC8 table at 80097218 extent changed")
ASSERT(SIZEOF(.game_rodata_5d2c0_348) == 0x40, "game_5D2C0 func_15031FC8 table at 8009728C extent changed")
ASSERT(SIZEOF(.game_rodata_5d2c0_388) == 0x73C, "game_5D2C0 func_15031FC8 table at 800972CC extent changed")
ASSERT(SIZEOF(.game_rodata_5d2c0_ac4) == 0x138, "game_5D2C0 func_15031FC8 table at 80097A08 extent changed")
ASSERT(SIZEOF(.game_rodata_5d2c0_bfc) == 0x28, "game_5D2C0 func_15031FC8 table at 80097B40 extent changed")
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
ASSERT(SIZEOF(.game_rodata_70200) == 0xD0,
       "game_70200 external rodata extent changed")
ASSERT(SIZEOF(.game_rodata_1ba670) == 0x4C, "game_1BA670 table extent changed")
ASSERT(SIZEOF(.game_rodata_11f780) == 0x18, "game_11F780 table extent changed")
ASSERT(SIZEOF(.game_rodata_2d540) == 0x14, "game_2D540 table extent changed")
ASSERT(SIZEOF(.game_rodata_11ff10) == 0x20, "game_11FF10 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_121a20_0) == 0x74,
       "game_121A20 tables at 800A19F0 extent changed")
ASSERT(SIZEOF(.game_rodata_121a20_74) == 0x20, "game_121A20 func_150F4570 literal extent changed")
ASSERT(SIZEOF(.game_rodata_121a20_94) == 0x14, "game_121A20 func_150F4DEC literal extent changed")
ASSERT(SIZEOF(.game_rodata_15d730) == 0x64, "game_15D730 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_15bd90) == 0xA4, "game_15BD90 literal and table extent changed")
ASSERT(SIZEOF(.game_rodata_e4070) == 0x28, "game_E4070 table extent changed")
ASSERT(SIZEOF(.game_rodata_e3c90) == 0x8, "game_E3C90 camera literal extent changed")
ASSERT(SIZEOF(.game_rodata_1bfcb0) == 0x14, "game_1BFCB0 table extent changed")
ASSERT(SIZEOF(.game_rodata_1bfdd0) == 0x14, "game_1BFDD0 emitter literal extent changed")
ASSERT(SIZEOF(.game_rodata_1c0b10) == 0x24, "game_1C0B10 smoke packet literal extent changed")
ASSERT(SIZEOF(.game_rodata_12dab0) == 0x38, "game_12DAB0 func_15100600 literal extent changed")
ASSERT(SIZEOF(.game_rodata_12e540) == 0x4, "game_12E540 func_151019C4 literal extent changed")
ASSERT(SIZEOF(.game_rodata_12f400) == 0xB4, "game_12F400 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_ca630) == 0x224, "game_CA630 table extent changed")

ASSERT(SIZEOF(.game_rodata_a9820) == 0x1EC, "game_A9820 func_1507C3E0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_a9d90) == 0x20C, "game_A9D90 table extent changed")

ASSERT(SIZEOF(.game_rodata_10bc70) == 0x8, "game_10BC70 .rodata extent changed")

ASSERT(SIZEOF(.game_rodata_122b60) == 0x70, "game_122B60 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_209b50) == 0x44, "game_209B50 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_1e73b0) == 0x2A4, "game_1E73B0 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_11c2b0) == 0x234, "game_11C2B0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_11d830_0) == 0x4,
       "game_11D830 func_150F0A24 literal extent changed")
ASSERT(SIZEOF(.game_rodata_11d830_4) == 0x20,
       "game_11D830 func_150F1170 literal extent changed")

ASSERT(SIZEOF(.game_rodata_1bc650) == 0x4A0, "game_1BC650 .rodata extent changed")

ASSERT(SIZEOF(.game_rodata_1483e0_0) == 0x20, "game_1483E0 func_1511B07C table extent changed")
ASSERT(SIZEOF(.game_rodata_1483e0_20) == 0x4, "game_1483E0 func_1511B07C literal extent changed")
ASSERT(SIZEOF(.game_rodata_1483e0_24) == 0x4, "game_1483E0 func_1511B7D4 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1483e0_28) == 0x10, "game_1483E0 func_1511CB44 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1483e0_38) == 0xD8, "game_1483E0 table extent changed")
ASSERT(SIZEOF(.game_rodata_1483e0_110) == 0x2C, "game_1483E0 func_1511DF6C literal extent changed")
ASSERT(SIZEOF(.game_rodata_144c70) == 0x194, "game_144C70 func_15117F3C jump table extent changed")
ASSERT(SIZEOF(.game_rodata_147470) == 0x10, "game_147470 constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_147c70) == 0x8, "game_147C70 literal extent changed")

ASSERT(SIZEOF(.game_rodata_61490) == 0x9C, "game_61490 table extent changed")
ASSERT(SIZEOF(.game_rodata_b21b0) == 0x4C, "game_B21B0 table extent changed")
ASSERT(SIZEOF(.game_rodata_b3020) == 0x14, "game_B3020 range literal extent changed")
ASSERT(SIZEOF(.game_rodata_10c170) == 0x1F4, "game_10C170 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_cb3d0) == 0xC8, "game_CB3D0 table extent changed")
ASSERT(SIZEOF(.game_rodata_cbbe0) == 0x1C, "game_CBBE0 table extent changed")
ASSERT(SIZEOF(.game_rodata_cbdb0) == 0x90, "game_CBDB0 table extent changed")
ASSERT(SIZEOF(.game_rodata_cc4a0) == 0x14, "game_CC4A0 switch table extent changed")
ASSERT(SIZEOF(.game_rodata_ccd00) == 0xB0, "game_CCD00 string and switch table extent changed")
ASSERT(SIZEOF(.game_rodata_c3e20) == 0x80, "game_C3E20 table extent changed")
ASSERT(SIZEOF(.game_rodata_c4dc0) == 0x4F0, "game_C4DC0 command switch table and constant extent changed")

ASSERT(SIZEOF(.game_rodata_981e0_0) == 0x15C,
       "game_981E0 tables at 80099AD8 extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_15c) == 0x44, "game_981E0 func_1506C460 first table extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_1a0) == 0x8, "game_981E0 func_1506C460 literal extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_1a8) == 0x40, "game_981E0 func_1506C460 second table extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_1e8) == 0x10, "game_981E0 func_1506CE6C leading literal extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_1f8) == 0x48, "game_981E0 func_1506CE6C table extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_240) == 0x14, "game_981E0 func_1506CE6C trailing literal extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_254) == 0x38, "game_981E0 func_1506DE84 table extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_28c) == 0x10C, "game_981E0 leading and constructor literal extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_398) == 0x80, "game_981E0 func_15070898 literal extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_418) == 0x18, "game_981E0 func_15072B44 first table extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_430) == 0x12C, "game_981E0 func_15072B44 second table extent changed")

ASSERT(SIZEOF(.game_rodata_entrypoint) == 0x14, "entrypoint table extent changed")
ASSERT(SIZEOF(.game_rodata_2df70) == 0xA0, "game_2DF70 func_15000AD0 table extent changed")
__game_rodata_2df70_payload_size = 0x9C;
ASSERT(SIZEOF(.game_rodata_30e90) == 0x8, "game_30E90 literal extent changed")
ASSERT(SIZEOF(.game_rodata_32740) == 0x14, "game_32740 constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_33990) == 0x28, "game_33990 table extent changed")
ASSERT(SIZEOF(.game_rodata_34f20) == 0xB4, "game_34F20 table extent changed")
ASSERT(SIZEOF(.game_rodata_357f0) == 0x30, "game_357F0 func_15008340 literal extent changed")
__game_rodata_357f0_payload_size = 0x24;

ASSERT(SIZEOF(.game_rodata_c98f0) == 0x30, "game_C98F0 table extent changed")

ASSERT(SIZEOF(.game_rodata_3ba70) == 0x50, "game_3BA70 table extent changed")
ASSERT(SIZEOF(.game_rodata_3c740) == 0xCC, "game_3C740 descriptor literal extent changed")
ASSERT(SIZEOF(.game_rodata_39750) == 0xD4, "game_39750 table and literal pool extent changed")

ASSERT(SIZEOF(.game_rodata_20b0d0_0) == 0x264,
       "game_20B0D0 tables at 800AB570 extent changed")
ASSERT(SIZEOF(.game_rodata_20b0d0_2c8) == 0x30, "game_20B0D0 first format string extent changed")
ASSERT(SIZEOF(.game_rodata_20b0d0_264) == 0xC,
       "game_20B0D0 tables at 800AB804 extent changed")
ASSERT(SIZEOF(.game_rodata_20b0d0_2f8) == 0x8C, "game_20B0D0 second format string extent changed")
ASSERT(SIZEOF(.game_rodata_20b0d0_270) == 0x58,
       "game_20B0D0 tables at 800AB908 extent changed")
ASSERT(SIZEOF(.game_rodata_20b0d0_384) == 0x30, "game_20B0D0 func_151E3344 string extent changed")
ASSERT(SIZEOF(.game_rodata_20b0d0_3b4) == 0x3C, "game_20B0D0 fourth format string extent changed")
ASSERT(SIZEOF(.game_rodata_20b0d0_3f0) == 0x18, "game_20B0D0 func_151DE8F0 first table extent changed")
ASSERT(SIZEOF(.game_rodata_20b0d0_408) == 0x18, "game_20B0D0 func_151DE8F0 second table extent changed")
ASSERT(SIZEOF(.game_rodata_20b0d0_420) == 0x4, "game_20B0D0 func_151E0424 literal extent changed")
ASSERT(SIZEOF(.game_rodata_20b0d0_424) == 0x28, "game_20B0D0 func_151E22BC table extent changed")
ASSERT(SIZEOF(.game_rodata_20b0d0_44c) == 0x28, "game_20B0D0 func_151E2404 table extent changed")
ASSERT(SIZEOF(.game_rodata_20b0d0_474) == 0x8, "game_20B0D0 func_151E3344 first literal extent changed")
ASSERT(SIZEOF(.game_rodata_20b0d0_47c) == 0x18, "game_20B0D0 func_151E3344 first table extent changed")
ASSERT(SIZEOF(.game_rodata_20b0d0_494) == 0x18, "game_20B0D0 func_151E3344 second table extent changed")
ASSERT(SIZEOF(.game_rodata_20b0d0_4ac) == 0x10, "game_20B0D0 func_151E3344 second literal extent changed")
ASSERT(SIZEOF(.game_rodata_20b0d0_4bc) == 0x2C, "game_20B0D0 func_151E565C table extent changed")
ASSERT(SIZEOF(.game_rodata_20b0d0_4e8) == 0x2C, "game_20B0D0 func_151E6C1C and func_151E7DC0 literal extent changed")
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

ASSERT(SIZEOF(.game_rodata_90840_0) == 0x38,
       "game_90840 tables at 800996A0 extent changed")
ASSERT(SIZEOF(.game_rodata_90840_38) == 0xB8, "game_90840 table extent changed")
ASSERT(SIZEOF(.game_rodata_90840_f0) == 0x30,
       "game_90840 func_150642AC table extent changed")
ASSERT(SIZEOF(.game_rodata_90840_120) == 0x18,
       "game_90840 func_150642AC literal extent changed")
ASSERT(SIZEOF(.game_rodata_90840_138) == 0x98,
       "game_90840 func_15064B94 literal extent changed")
ASSERT(SIZEOF(.game_rodata_90840_1d0) == 0x108,
       "game_90840 func_15065A5C table extent changed")
ASSERT(SIZEOF(.game_rodata_90840_2d8) == 0x7C,
       "game_90840 func_15065A5C literal extent changed")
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
ASSERT(SIZEOF(.game_rodata_188440) == 0x34, "game_188440 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1b8b60) == 0x10, "game_1B8B60 literal extent changed")
ASSERT(SIZEOF(.game_rodata_e4ff0) == 0x74, "game_E4FF0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_e6a10) == 0x10, "game_E6A10 func_150B963C literal extent changed")
__game_rodata_e6a10_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_1cbe20) == 0x1C, "game_1CBE20 .rodata extent changed")

ASSERT(SIZEOF(.game_rodata_f15d0) == 0xA4, "game_F15D0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_f21d0) == 0xC, "game_F21D0 wave literal extent changed")
ASSERT(SIZEOF(.game_rodata_f2820) == 0x4, "game_F2820 trail width literal extent changed")
ASSERT(SIZEOF(.game_rodata_12c1e0) == 0xE0, "game_12C1E0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1dd500) == 0x10, "game_1DD500 particle and quad literal extent changed")
ASSERT(SIZEOF(.game_rodata_1def60) == 0x1C, "game_1DEF60 literal extent changed")
ASSERT(SIZEOF(.game_rodata_71820) == 0x2C, "game_71820 look-at literal extent changed")
ASSERT(SIZEOF(.game_rodata_2062d0) == 0x1D8, "game_2062D0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_360a0) == 0x18, "game_360A0 descriptor literal extent changed")
ASSERT(SIZEOF(.game_rodata_36680) == 0x7C, "game_36680 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_113d60) == 0x50, "game_113D60 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_fd1d0) == 0xC, "game_FD1D0 prompt literal extent changed")
ASSERT(SIZEOF(.game_rodata_1a20a0_0) == 0x4,
       "game_1A20A0 tables at 800A7170 extent changed")
ASSERT(SIZEOF(.game_rodata_1a20a0_4) == 0x4, "game_1A20A0 func_15174BF0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1a20a0_8) == 0x40, "game_1A20A0 func_15175958 and radian literal extent changed")
ASSERT(SIZEOF(.game_rodata_1a48c0) == 0x14, "game_1A48C0 vertex effect literal extent changed")
ASSERT(SIZEOF(.game_rodata_1a5440) == 0x4, "game_1A5440 func_15178268 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1a5c00) == 0x4, "game_1A5C00 func_151787AC literal extent changed")
ASSERT(SIZEOF(.game_rodata_1199d0) == 0x20, "game_1199D0 smoke literal extent changed")
ASSERT(SIZEOF(.game_rodata_11a680) == 0x60, "game_11A680 trajectory and camera-aim literal extent changed")
ASSERT(SIZEOF(.game_rodata_1570e0) == 0x30, "game_1570E0 func_15129C30 literal extent changed")
ASSERT(SIZEOF(.game_rodata_157840) == 0x4C, "game_157840 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_159940) == 0x3C, "game_159940 camera orbit literal extent changed")
ASSERT(SIZEOF(.game_rodata_15aba0) == 0x20, "game_15ABA0 envelope wave literal extent changed")
ASSERT(SIZEOF(.game_rodata_1f3780) == 0x124, "game_1F3780 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_155c90) == 0x20, "game_155C90 camera blend literal extent changed")
ASSERT(SIZEOF(.game_rodata_13d350) == 0x1A8, "game_13D350 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_139410) == 0x4, "game_139410 func_1510C8A8 literal extent changed")
ASSERT(SIZEOF(.game_rodata_13ae20) == 0x28, "game_13AE20 func_1510DA84 literal extent changed")
ASSERT(SIZEOF(.game_rodata_13bb20) == 0x50, "game_13BB20 surface height literal extent changed")
ASSERT(SIZEOF(.game_rodata_13f9d0) == 0x8, "game_13F9D0 func_15112520 literal extent changed")
ASSERT(SIZEOF(.game_rodata_142560) == 0xC, "game_142560 func_15115368 literal extent changed")
ASSERT(SIZEOF(.game_rodata_142a70) == 0x10, "game_142A70 mover and heading literal extent changed")
ASSERT(SIZEOF(.game_rodata_143870) == 0x24, "game_143870 func_1511650C literal extent changed")
ASSERT(SIZEOF(.game_rodata_1ed0f0) == 0x98, "game_1ED0F0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1eb6c0) == 0x14, "game_1EB6C0 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_135d00) == 0x38, "game_135D00 billboard literal extent changed")
ASSERT(SIZEOF(.game_rodata_1368c0) == 0xC, "game_1368C0 func_1510A40C literal extent changed")
ASSERT(SIZEOF(.game_rodata_eeb70) == 0x14, "game_EEB70 motion literal extent changed")
ASSERT(SIZEOF(.game_rodata_476d0) == 0x14, "game_476D0 view literal extent changed")
ASSERT(SIZEOF(.game_rodata_487d0) == 0x10, "game_487D0 camera literal extent changed")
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
ASSERT(SIZEOF(.game_rodata_effects_sight_8) == 0x13C,
       "effects_sight tables at 800AAC80 extent changed")
ASSERT(SIZEOF(.game_rodata_effects_sight_144) == 0x10, "effects_sight func_151C756C literal extent changed")
ASSERT(SIZEOF(.game_rodata_effects_sight_154) == 0x24, "effects_sight func_151C899C and func_151C8FCC literal extent changed")
ASSERT(SIZEOF(.game_rodata_effects_sight_178) == 0xCC, "effects_sight func_151C9BA0 table extent changed")
ASSERT(SIZEOF(.game_rodata_effects_sight_244) == 0x1C, "effects_sight func_151CA6A0 and func_151CB110 literal extent changed")
ASSERT(SIZEOF(.game_rodata_effects_sight_260) == 0x18, "effects_sight func_151CBC60/func_151CC1D4/func_151CC524 literal extent changed")
ASSERT(SIZEOF(.game_rodata_e7970) == 0x2C, "game_E7970 particle literal extent changed")
ASSERT(SIZEOF(.game_rodata_1cc440) == 0x24, "game_1CC440 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_177b50) == 0xE4, "game_177B50 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_17caf0) == 0x50, "game_17CAF0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_183640) == 0x14, "game_183640 constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_1865d0) == 0x7C, "game_1865D0 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_1ef500_0) == 0x60, "game_1EF500 func_151C3B0C table extent changed")
ASSERT(SIZEOF(.game_rodata_1ef500_60) == 0x4, "game_1EF500 func_151C2734 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1ef500_64) == 0x18, "game_1EF500 func_151C3B0C literal extent changed")
ASSERT(SIZEOF(.game_rodata_1ef500_7c) == 0x4, "game_1EF500 func_151C436C literal extent changed")
ASSERT(SIZEOF(.game_rodata_e8c10) == 0xB0,
       "game_E8C10 particle literal extent changed")
ASSERT(SIZEOF(.game_rodata_19f150) == 0x174, "game_19F150 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_19a8b0) == 0x88, "game_19A8B0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_19e040) == 0x130,
       "game_19E040 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_eee70) == 0x20, "game_EEE70 constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_ef410) == 0x50, "game_EF410 func_150C2C00 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1ac2f0) == 0x64, "game_1AC2F0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_14bc30_0) == 0x38, "game_14BC30 func_1511E780 table extent changed")
ASSERT(SIZEOF(.game_rodata_14bc30_38) == 0x18, "game_14BC30 func_1511E780 literal extent changed")
ASSERT(SIZEOF(.game_rodata_14bc30_50) == 0x8, "game_14BC30 func_1511E780 double extent changed")
ASSERT(SIZEOF(.game_rodata_ac030) == 0x458, "game_AC030 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_77be0) == 0xC4, "game_77BE0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_79f10) == 0x12C,
       "game_79F10 func_1504CB98/func_150511E8/func_15051558 literal extent changed")
ASSERT(SIZEOF(.game_rodata_14d110) == 0x9C, "game_14D110 camera turn literal extent changed")
ASSERT(SIZEOF(.game_rodata_14ee80) == 0x8, "game_14EE80 constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_1b5370) == 0xC, "game_1B5370 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1b81d0) == 0x24,
       "game_1B81D0 particle literal extent changed")
ASSERT(SIZEOF(.game_rodata_fa360) == 0x98,
       "game_FA360 drift literal extent changed")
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
ASSERT(SIZEOF(.game_rodata_125a50) == 0x5C, "game_125A50 func_150F85A0/func_150F892C literal extent changed")
ASSERT(SIZEOF(.game_rodata_127060) == 0x64, "game_127060 burst and transform literal extent changed")
ASSERT(SIZEOF(.game_rodata_128d70) == 0x110, "game_128D70 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_f44d0) == 0x18,
       "game_F44D0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_f52b0) == 0x8,
       "game_F52B0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_f5d80_0) == 0x28,
       "game_F5D80 tables at 800A0500 extent changed")
ASSERT(SIZEOF(.game_rodata_f5d80_28) == 0x44,
       "game_F5D80 literal extent changed")
ASSERT(SIZEOF(.game_rodata_f5d80_6c) == 0xC,
       "game_F5D80 func_150CA150 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1f2730_0) == 0x24,
       "game_1F2730 tables at 800AAA90 extent changed")
ASSERT(SIZEOF(.game_rodata_1f2730_24) == 0x8,
       "game_1F2730 func_151C5280 literal range changed")
ASSERT(SIZEOF(.game_rodata_1f2730_2c) == 0xC,
       "game_1F2730 func_151C577C first literal range changed")
ASSERT(SIZEOF(.game_rodata_1f2730_38) == 0x14,
       "game_1F2730 func_151C577C second literal range changed")
ASSERT(SIZEOF(.game_rodata_1e9a30) == 0x34, "game_1E9A30 func_151BD828 literal extent changed")
ASSERT(SIZEOF(.game_rodata_49d30) == 0x60, "game_49D30 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_197f20) == 0x114, "game_197F20 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_40490_0) == 0x64, "game_40490 func_150130B4 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_40490_64) == 0x4C, "game_40490 func_150130B4 table extent changed")
ASSERT(SIZEOF(.game_rodata_40490_b0) == 0x10, "game_40490 func_150130B4 literal extent changed")
ASSERT(SIZEOF(.game_rodata_40490_c0) == 0x2C, "game_40490 literal extent changed")
ASSERT(SIZEOF(.game_rodata_3df10) == 0x64, "game_3DF10 spawn table and constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_3e890) == 0x68, "game_3E890 constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_3f820) == 0x4, "game_3F820 literal extent changed")
ASSERT(SIZEOF(.game_rodata_a28b0) == 0xF0, "game_A28B0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_dc6b0) == 0x74, "game_DC6B0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_c2350) == 0x14, "game_C2350 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_12b7d0) == 0x48, "game_12B7D0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_12bd10) == 0x50, "game_12BD10 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_83300_0) == 0x18,
       "game_83300 tables at 80099420 extent changed")
ASSERT(SIZEOF(.game_rodata_83300_18) == 0x8,
       "game_83300 func_15055E50 literal extent changed")
ASSERT(SIZEOF(.game_rodata_83300_20) == 0x20,
       "game_83300 func_15058898/func_15058F24 literal extent changed")
ASSERT(SIZEOF(.game_rodata_83300_40) == 0x30,
       "game_83300 func_1505A770/func_1505A9AC literal extent changed")
ASSERT(SIZEOF(.game_rodata_83300_70) == 0xEC,
       "game_83300 func_1505E874 switch table extent changed")
ASSERT(SIZEOF(.game_rodata_83300_15c) == 0x8,
       "game_83300 func_1505F188 literal extent changed")
ASSERT(SIZEOF(.game_rodata_83300_164) == 0x58,
       "game_83300 func_1505F298 literal extent changed")
ASSERT(SIZEOF(.game_rodata_83300_1bc) == 0x4,
       "game_83300 func_150611E8 literal extent changed")
ASSERT(SIZEOF(.game_rodata_83300_1c0) == 0x4,
       "game_83300 func_150623F4 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d0840) == 0x18, "game_1D0840 func_151A37C0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d2b10) == 0x20, "game_1D2B10 func_151A5660 and func_151A6068 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d3ab0) == 0x10,
       "game_1D3AB0 constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_1ce2f0) == 0x1C, "game_1CE2F0 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_f9430_0) == 0x84,
       "game_F9430 tables at 800A0640 extent changed")
ASSERT(SIZEOF(.game_rodata_f9430_84) == 0x8,
       "game_F9430 ring literal extent changed")
ASSERT(SIZEOF(.game_rodata_f9430_8c) == 0xC,
       "game_F9430 particle literal extent changed")
ASSERT(SIZEOF(.game_rodata_64120_0) == 0x4C0,
       "game_64120 tables at 80097D90 extent changed")
ASSERT(SIZEOF(.game_rodata_64120_4c0) == 0x100,
       "game_64120 func_15036CE8 table at 80098254 extent changed")
ASSERT(SIZEOF(.game_rodata_64120_5c0) == 0xC,
       "game_64120 func_15036CE8 literals at 80098354 extent changed")
ASSERT(SIZEOF(.game_rodata_64120_5cc) == 0x4,
       "game_64120 func_15036F34 literal at 80098360 extent changed")
ASSERT(SIZEOF(.game_rodata_64120_5d0) == 0x2C4,
       "game_64120 func_15036F34 table at 80098364 extent changed")
ASSERT(SIZEOF(.game_rodata_64120_894) == 0x4,
       "game_64120 func_15036F34 literal at 80098628 extent changed")
ASSERT(SIZEOF(.game_rodata_64120_898) == 0x4,
       "game_64120 func_15037880 literal at 8009862C extent changed")
ASSERT(SIZEOF(.game_rodata_64120_89c) == 0xC,
       "game_64120 func_150379DC literals at 80098630 extent changed")
ASSERT(SIZEOF(.game_rodata_64120_8a8) == 0xC,
       "game_64120 func_150380C0 literals at 8009863C extent changed")
ASSERT(SIZEOF(.game_rodata_64120_8b4) == 0x4,
       "game_64120 degree literal extent changed")
ASSERT(SIZEOF(.game_rodata_64120_8b8) == 0x14,
       "game_64120 func_15038620 literals at 8009864C extent changed")
ASSERT(SIZEOF(.game_rodata_64120_8cc) == 0x7C,
       "game_64120 func_1503A830 table at 80098660 extent changed")
ASSERT(SIZEOF(.game_rodata_64120_948) == 0x10,
       "game_64120 func_1503A830 literals at 800986DC extent changed")
ASSERT(SIZEOF(.game_rodata_64120_958) == 0x4,
       "game_64120 func_1503B708 literal extent changed")
ASSERT(SIZEOF(.game_rodata_20a290) == 0x18, "game_20A290 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1fa770) == 0x110, "game_1FA770 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_112f90) == 0x18,
       "game_112F90 func_150E5AE0 literal extent changed")

ASSERT(SIZEOF(.game_rodata_1179b0) == 0x24,
       "game_1179B0 velocity literal extent changed")

ASSERT(SIZEOF(.game_rodata_169510) == 0x724, "game_169510 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_16dc80) == 0x8, "game_16DC80 func_151408A4 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1b0740) == 0x74, "game_1B0740 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1b1600) == 0x34, "game_1B1600 shadow literal extent changed")

ASSERT(SIZEOF(.game_rodata_blood_0) == 0x384,
       "blood tables at 800A3C30 extent changed")
ASSERT(SIZEOF(.game_rodata_blood_5bc) == 0x24, "effects/blood func_15135670 string extent changed")
ASSERT(SIZEOF(.game_rodata_blood_384) == 0x238,
       "blood tables at 800A4118 extent changed")
ASSERT(SIZEOF(.game_rodata_blood_5e0) == 0x204, "effects/blood first table extent changed")
ASSERT(SIZEOF(.game_rodata_blood_7e4) == 0x5C, "effects/blood second table extent changed")
ASSERT(SIZEOF(.game_rodata_blood_840) == 0x64, "effects/blood func_151356D4/func_15135DD0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_blood_8a4) == 0x1C, "effects/blood func_15136F50 literal extent changed")
ASSERT(SIZEOF(.game_rodata_blood_8c0) == 0x1CC, "effects/blood func_15137610 table extent changed")
ASSERT(SIZEOF(.game_rodata_blood_a8c) == 0x50, "effects/blood func_15138C80 table extent changed")
ASSERT(SIZEOF(.game_rodata_blood_adc) == 0x34, "effects/blood func_15138E98 literal extent changed")
ASSERT(SIZEOF(.game_rodata_blood_b10) == 0x38, "effects/blood func_15139768/func_15139D74 literal extent changed")
ASSERT(SIZEOF(.game_rodata_blood_b48) == 0x68, "effects/blood spray and burst literal extent changed")

ASSERT(SIZEOF(.game_rodata_camera_camera_0) == 0x20,
       "camera_camera tables at 800A34B0 extent changed")
ASSERT(SIZEOF(.game_rodata_camera_camera_20) == 0x4,
       "camera_camera angle literal extent changed")
ASSERT(SIZEOF(.game_rodata_camera_camera_24) == 0x28,
       "camera_camera func_15126378 literal extent changed")
ASSERT(SIZEOF(.game_rodata_camera_camera_4c) == 0x1C,
       "camera_camera func_151279A0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_18a8f0) == 0x8,
       "game_18A8F0 clamp literal extent changed")

ASSERT(SIZEOF(.game_rodata_1b8f40) == 0x30, "game_1B8F40 table extent changed")
ASSERT(SIZEOF(.game_rodata_1b9210) == 0x4, "game_1B9210 func_1518BD60 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1ba1d0) == 0x10, "game_1BA1D0 ring burst literal extent changed")

ASSERT(SIZEOF(.game_rodata_114b80) == 0x28, "game_114B80 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_115f30) == 0x6C, "game_115F30 .rodata extent changed")

ASSERT(SIZEOF(.game_rodata_116d40) == 0x20, "game_116D40 constant pool extent changed")

ASSERT(SIZEOF(.game_rodata_10d7b0) == 0x18, "game_10D7B0 constant pool extent changed")

ASSERT(SIZEOF(.game_rodata_1188e0) == 0x70, "game_1188E0 table and literal extent changed")

ASSERT(SIZEOF(.game_rodata_97aa0) == 0x1C, "game_97AA0 constant pool extent changed")

ASSERT(SIZEOF(.game_rodata_de5a0) == 0x30, "game_DE5A0 constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_df2d0) == 0x20, "game_DF2D0 func_150B1F90 literal extent changed")
ASSERT(SIZEOF(.game_rodata_pipeexplode) == 0x294, "pipeexplode table and literal extent changed")

ASSERT(SIZEOF(.game_rodata_133190) == 0x18, "game_133190 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_1355d0) == 0x18, "game_1355D0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_135780) == 0x18, "game_135780 constant pool extent changed")

ASSERT(SIZEOF(.game_rodata_191c30) == 0x144, "game_191C30 constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_193130) == 0x4, "game_193130 constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_1944c0) == 0x8, "game_1944C0 func_15168118 literal extent changed")
ASSERT(SIZEOF(.game_rodata_197120) == 0x1C, "game_197120 constant pool extent changed")

ASSERT(SIZEOF(.game_rodata_1bb950) == 0x8, "game_1BB950 func_1518E73C literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d4ac0) == 0xC, "game_1D4AC0 constant pool extent changed")

ASSERT(SIZEOF(.game_rodata_1e58b0) == 0x4C, "game_1E58B0 table and literal extent changed")

ASSERT(SIZEOF(.game_rodata_1e37d0) == 0x28, "game_1E37D0 table and literal extent changed")

ASSERT(SIZEOF(.game_rodata_1e6260) == 0x88, "game_1E6260 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1e6b40) == 0x10, "game_1E6B40 literal extent changed")

ASSERT(SIZEOF(.game_rodata_1e9820) == 0x14, "game_1E9820 constant pool extent changed")

ASSERT(SIZEOF(.game_rodata_48fd0) == 0x3C, "game_48FD0 .rodata extent changed")

ASSERT(SIZEOF(.game_rodata_light) == 0x444, "light table and literal extent changed")

ASSERT(SIZEOF(.game_rodata_185560_data) == 0x200, "game_185560 .data extent changed")
__game_rodata_185560_data_payload_size = 0x1FC;
ASSERT(SIZEOF(.game_rodata_305D0_data) == 0x20, "game_305D0 .data extent changed")
__game_rodata_305D0_data_payload_size = 0x14;
ASSERT(SIZEOF(.game_rodata_32F10_data) == 0x70, "game_32F10 .data extent changed")
__game_rodata_32F10_data_payload_size = 0x6C;
ASSERT(SIZEOF(.game_rodata_33990_data) == 0x20, "game_33990 .data extent changed")
__game_rodata_33990_data_payload_size = 0x14;
ASSERT(SIZEOF(.game_rodata_35D20_data) == 0x10, "game_35D20 .data extent changed")
__game_rodata_35D20_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_36680_data) == 0x1B0, "game_36680 .data extent changed")
__game_rodata_36680_data_payload_size = 0x1AC;
ASSERT(SIZEOF(.game_rodata_3B920_data) == 0xA0, "game_3B920 .data extent changed")
__game_rodata_3B920_data_payload_size = 0x98;
ASSERT(SIZEOF(.game_rodata_40490_data) == 0x150, "game_40490 .data extent changed")
__game_rodata_40490_data_payload_size = 0x148;
ASSERT(SIZEOF(.game_rodata_42DD0_data) == 0x10, "game_42DD0 .data extent changed")
__game_rodata_42DD0_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_45B80_data) == 0x10, "game_45B80 .data extent changed")
__game_rodata_45B80_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_48B10_data) == 0x20, "game_48B10 .data extent changed")
__game_rodata_48B10_data_payload_size = 0x14;
ASSERT(SIZEOF(.game_rodata_48FD0_data) == 0x10, "game_48FD0 .data extent changed")
__game_rodata_48FD0_data_payload_size = 0xC;
ASSERT(SIZEOF(.game_rodata_49D30_data) == 0x90, "game_49D30 .data extent changed")
__game_rodata_49D30_data_payload_size = 0x90;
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
ASSERT(SIZEOF(.game_rodata_B21B0_data) == 0x20, "game_B21B0 .data extent changed")
__game_rodata_B21B0_data_payload_size = 0x1C;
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
ASSERT(SIZEOF(.game_rodata_FD1D0_data) == 0x20, "game_FD1D0 .data extent changed")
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
ASSERT(SIZEOF(.game_rodata_115D70_data) == 0x10, "game_115D70 .data extent changed")
__game_rodata_115D70_data_payload_size = 0x8;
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
ASSERT(SIZEOF(.game_rodata_13D350_data) == 0xD0, "game_13D350 .data extent changed")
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
__game_rodata_1E37D0_data_payload_size = 0xC;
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
ASSERT(SIZEOF(.game_rodata_205C90_data) == 0x10, "game_205C90 .data extent changed")
__game_rodata_205C90_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_2062D0_data) == 0xA0, "game_2062D0 .data extent changed")
__game_rodata_2062D0_data_payload_size = 0x9C;
ASSERT(SIZEOF(.game_rodata_13F9D0_data) == 0x30, "game_13F9D0 .data extent changed")
__game_rodata_13F9D0_data_payload_size = 0x28;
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
ASSERT(SIZEOF(.game_rodata_3c3d0) == 0x28, "game_3C3D0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_3f4d0) == 0x8, "game_3F4D0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_3f560) == 0x4, "game_3F560 literal extent changed")
ASSERT(SIZEOF(.game_rodata_44c40) == 0x4, "game_44C40 literal extent changed")
ASSERT(SIZEOF(.game_rodata_45b80) == 0x10, "game_45B80 literal extent changed")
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
ASSERT(SIZEOF(.game_rodata_df930) == 0x18, "game_DF930 literal extent changed")
ASSERT(SIZEOF(.game_rodata_e2880) == 0x10, "game_E2880 literal extent changed")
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
ASSERT(SIZEOF(.game_rodata_1104d0) == 0x20, "game_1104D0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1114c0) == 0x8, "game_1114C0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_114740) == 0x10, "game_114740 literal extent changed")
ASSERT(SIZEOF(.game_rodata_115d70) == 0x4, "game_115D70 literal extent changed")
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
ASSERT(SIZEOF(.game_rodata_15a840) == 0x4, "game_15A840 literal extent changed")
ASSERT(SIZEOF(.game_rodata_15b200) == 0x8, "game_15B200 literal extent changed")
ASSERT(SIZEOF(.game_rodata_176a00) == 0x14, "game_176A00 literal extent changed")
ASSERT(SIZEOF(.game_rodata_177480) == 0x1C, "game_177480 literal extent changed")
ASSERT(SIZEOF(.game_rodata_197c20) == 0x8, "game_197C20 literal extent changed")
ASSERT(SIZEOF(.game_rodata_19eab0) == 0x8, "game_19EAB0 literal extent changed")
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
ASSERT(SIZEOF(.game_rodata_44a90) == 0x4, "game_44A90 literal extent changed")
ASSERT(SIZEOF(.game_rodata_75fc0) == 0x58, "game_75FC0 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_ab760) == 0x4, "game_AB760 literal extent changed")
ASSERT(SIZEOF(.game_rodata_ddb60) == 0x50, "game_DDB60 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_e3900) == 0x1C, "game_E3900 literal extent changed")
ASSERT(SIZEOF(.game_rodata_e5e90) == 0x24, "game_E5E90 literal extent changed")
ASSERT(SIZEOF(.game_rodata_fbbf0) == 0x1C, "game_FBBF0 table and literal extent changed")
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
ASSERT(SIZEOF(.game_rodata_1df510) == 0x70, "game_1DF510 table and literal extent changed")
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
ASSERT(SIZEOF(.game_rodata_data_8009A220) == 0x104, "game_data_8009A220 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_8009A42C) == 0x106C, "game_data_8009A42C table extent changed")
ASSERT(SIZEOF(.game_rodata_data_8009A42C_data) == 0xE0, "game_data_8009A42C .data extent changed")
__game_rodata_data_8009A42C_data_payload_size = 0xE0;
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
ASSERT(SIZEOF(.game_rodata_205C90) == 0x10, "game_205C90 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_800990C0) == 0x40, "game_data_800990C0 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_800A1290) == 0x60, "game_data_800A1290 table extent changed")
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
ASSERT(SIZEOF(.game_rodata_3CE80) == 0x80, "game_3CE80 table extent changed")
ASSERT(SIZEOF(.game_rodata_3D5C0) == 0x90, "game_3D5C0 table extent changed")
ASSERT(SIZEOF(.game_rodata_3DC30) == 0x20, "game_3DC30 table extent changed")
ASSERT(SIZEOF(.game_rodata_48B10) == 0x40, "game_48B10 table extent changed")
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
ASSERT(SIZEOF(.game_rodata_data_8009FC30) == 0x68, "game_data_8009FC30 table extent changed")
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
