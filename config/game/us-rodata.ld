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
    .game_rodata_18a8f0_0 0x800A6520 (INFO) : SUBALIGN(4) { *lights_and_zone_actions.o(.rodata.18a8f0_0) }
    .game_rodata_18a8f0_8 0x800A6530 (INFO) : SUBALIGN(4) { *lights_and_zone_actions.o(.rodata.18a8f0_8) }
    /* Five switch targets: docs/evidence/data-layout/game_2d540_jump_table.md. */
    .game_rodata_2d540 0x80091A30 (INFO) : SUBALIGN(4) { *level_music_and_views.o(.rodata) }
    /* Three 13-entry switch tables: docs/evidence/data-layout/game_2df70_jump_tables.md. */
    .game_rodata_2df70 0x80091A50 (INFO) : SUBALIGN(4) { *level_geometry.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_30e90_float_constants.md. */
    .game_rodata_30e90 0x800959D0 (INFO) : SUBALIGN(4) { *placed_object_loading.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_32740_float_constants.md. */
    .game_rodata_32740 0x800959E0 (INFO) : SUBALIGN(4) { *camera_setup.o(.rodata) }
    /* Ten-entry slot switch table: docs/evidence/data-layout/game_33990_jump_table.md. */
    .game_rodata_33990 0x80095A00 (INFO) : SUBALIGN(4) { *save_slots_and_settings.o(.rodata) }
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
    .game_rodata_981e0_0 0x80099A30 (INFO) : SUBALIGN(4) { *actor_animation_events.o(.rodata.981e0_0) }
    .game_rodata_981e0_204 0x80099C34 (INFO) : SUBALIGN(4) { *actor_animation_events.o(.rodata.981e0_204) }
    .game_rodata_981e0_21c 0x80099C4C (INFO) : SUBALIGN(4) { *actor_animation_events.o(.rodata.981e0_21c) }
    .game_rodata_981e0_260 0x80099C90 (INFO) : SUBALIGN(4) { *actor_animation_events.o(.rodata.981e0_260) }
    .game_rodata_981e0_268 0x80099C98 (INFO) : SUBALIGN(4) { *actor_animation_events.o(.rodata.981e0_268) }
    .game_rodata_981e0_2a8 0x80099CD8 (INFO) : SUBALIGN(4) { *actor_animation_events.o(.rodata.981e0_2a8) }
    .game_rodata_981e0_2b8 0x80099CE8 (INFO) : SUBALIGN(4) { *actor_animation_events.o(.rodata.981e0_2b8) }
    .game_rodata_981e0_300 0x80099D30 (INFO) : SUBALIGN(4) { *actor_animation_events.o(.rodata.981e0_300) }
    .game_rodata_981e0_324 0x80099D54 (INFO) : SUBALIGN(4) { *actor_animation_events.o(.rodata.981e0_324) }
    .game_rodata_981e0_35c 0x80099D8C (INFO) : SUBALIGN(4) { *actor_animation_events.o(.rodata.981e0_35c) }
    .game_rodata_981e0_520 0x80099F50 (INFO) : SUBALIGN(4) { *actor_animation_events.o(.rodata.981e0_520) }
    .game_rodata_981e0_538 0x80099F68 (INFO) : SUBALIGN(4) { *actor_animation_events.o(.rodata.981e0_538) }
    .game_rodata_981e0_664 0x8009A094 (INFO) : SUBALIGN(4) { *actor_animation_events.o(.rodata.981e0_664) }
    /* ROM-verified constant: docs/evidence/data-layout/game_10bc70_float_constant.md. */
    .game_rodata_10bc70 0x800A0D58 (INFO) : SUBALIGN(4) { *canyon_zone_beam.o(.rodata) }
    /* Burst and emitter constants: docs/evidence/data-layout/game_116d40_float_constant.md. */
    .game_rodata_116d40 0x800A13F0 (INFO) : SUBALIGN(4)
    {
        *explosion_burst.o(.rodata)
    }
    /* Burst spread scale: docs/evidence/data-layout/game_1188e0_float_constant.md. */
    /* ROM-verified constants: docs/evidence/data-layout/game_10d7b0_float_constants.md. */
    .game_rodata_10d7b0_0 0x800A0F70 (INFO) : SUBALIGN(4) { *patch_drips_fade_and_flash.o(.rodata.10d7b0_0) }
    .game_rodata_10d7b0_30 0x800A0FB4 (INFO) : SUBALIGN(4) { *patch_drips_fade_and_flash.o(.rodata.10d7b0_30) }
    .game_rodata_1188e0 0x800A1490 (INFO) : SUBALIGN(4) { *tank_factory_shot_tests.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_133190_float_constants.md. */
    .game_rodata_133190 0x800A2410 (INFO) : SUBALIGN(4) { *electric_arcs.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1355d0_float_constants.md. */
    .game_rodata_1355d0 0x800A2430 (INFO) : SUBALIGN(4) { *actor_smoke_column_burst.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_135780_float_constants.md. */
    .game_rodata_135780 0x800A2450 (INFO) : SUBALIGN(4) { *red_arc_emitter.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_191c30_float_constants.md. */
    .game_rodata_191c30 0x800A6B20 (INFO) : SUBALIGN(4)
    {
        *camera_shake_effect.o(.rodata)
    }
    /* ROM-verified constant: docs/evidence/data-layout/game_193130_float_constant.md. */
    .game_rodata_193130 0x800A6C70 (INFO) : SUBALIGN(4) { *creature_flock_vertex_flap.o(.rodata) }
    /* Sprite scale literals: docs/evidence/data-layout/game_1944c0_float_constants.md. */
    .game_rodata_1944c0 0x800A6CA0 (INFO) : SUBALIGN(4) { *effect_dispatch_and_lifetime.o(.rodata) }
    /* ROM-verified constant: docs/evidence/data-layout/game_197120_float_constant.md. */
    .game_rodata_197120 0x800A6CB0 (INFO) : SUBALIGN(4)
    {
        *fragment_splash_and_bounce.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_1d4ac0_float_constants.md. */
    .game_rodata_1d4ac0 0x800A8DC8 (INFO) : SUBALIGN(4)
    {
        *trail_sparks_and_debris_expiry.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_1e58b0_float_constants.md. */
    .game_rodata_1e58b0 0x800AA490 (INFO) : SUBALIGN(4) { *rocket_ribbon_and_smoke.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1e37d0_float_constant.md. */
    .game_rodata_1e37d0 0x800AA460 (INFO) : SUBALIGN(4) { *projectile_and_linked_trails.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1e6260_float_constant.md. */
    .game_rodata_1e6260 0x800AA4E0 (INFO) : SUBALIGN(4)
    {
        *swinging_beam_lamp.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_1e6b40_float_constant.md. */
    .game_rodata_1e6b40 0x800AA580 (INFO) : SUBALIGN(4)
    {
        *radial_sprites.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_1e9820_float_constants.md. */
    .game_rodata_1e9820 0x800AA834 (INFO) : SUBALIGN(4)
    {
        *blood_trail_red_sprite.o(.rodata)
    }
    /* Beam literals: docs/evidence/data-layout/game_11c2b0_float_constants.md. */
    .game_rodata_11c2b0 0x800A15F0 (INFO) : SUBALIGN(4) { *lightning_beam.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_11d830_float_constant.md
       and docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_11d830_28 0x800A1838 (INFO) : SUBALIGN(4) { *lightning_beam_and_actor_glow.o(.rodata.11d830_28) }
    .game_rodata_11d830_0 0x800A18C0 (INFO) : SUBALIGN(4) { *lightning_beam_and_actor_glow.o(.rodata.11d830_0) }
    .game_rodata_11d830_a8 0x800A18E8 (INFO) : SUBALIGN(4) { *lightning_beam_and_actor_glow.o(.rodata.11d830_a8) }
    /* ROM-verified constants: docs/evidence/data-layout/game_122b60_float_constants.md. */
    .game_rodata_122b60 0x800A1B00 (INFO) : SUBALIGN(4) { *attachment_tiles_smoke_and_beam.o(.rodata) }
    /* func_151BB61C templates and literal, func_151BA518 literals:
       docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_1e73b0 0x800AA590 (INFO) : SUBALIGN(4) { *vehicle_and_projectile_effects.o(.rodata) }
    /* smoke_vent_update colour tables and literals: docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_209b50 0x800AB500 (INFO) : SUBALIGN(4) { *smoke_vent_emitter.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_eee70_float_constants.md. */
    .game_rodata_eee70 0x800A0210 (INFO) : SUBALIGN(4)
    {
        *rock_ground_effects.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_ef410_float_constants.md. */
    .game_rodata_ef410_0 0x800A0230 (INFO) : SUBALIGN(4) { *cutscene_sprays_and_projectile_effects.o(.rodata.ef410_0) }
    .game_rodata_ef410_64 0x800A02A0 (INFO) : SUBALIGN(4) { *cutscene_sprays_and_projectile_effects.o(.rodata.ef410_64) }
    .game_rodata_ef410_dc 0x800A0320 (INFO) : SUBALIGN(4) { *cutscene_sprays_and_projectile_effects.o(.rodata.ef410_dc) }
    /* Burst velocity literals: docs/evidence/data-layout/game_burst_velocity_literals.md. */
    /* Split pools: docs/evidence/data-layout/game_burst_velocity_literals.md. */
    .game_rodata_f3270 0x800A0410 (INFO) : SUBALIGN(4) { *actor_mark_8_and_drips_4.o(.rodata) }
    /* Split pools: docs/evidence/data-layout/game_burst_velocity_literals.md. */
    .game_rodata_f3ba0 0x800A0450 (INFO) : SUBALIGN(4) { *actor_mark_9_and_drips_5.o(.rodata) }
    .game_rodata_1179b0 0x800A1438 (INFO) : SUBALIGN(4)
    {
        *cutscene_bubble_drip.o(.rodata)
    }
    /* Split pools: docs/evidence/data-layout/game_burst_velocity_literals.md. */
    .game_rodata_1d6e80 0x800A8F70 (INFO) : SUBALIGN(4) { *actor_splashes_and_wakes.o(.rodata) }
    /* Particle speed literals: docs/evidence/data-layout/game_1d8de0_float_constants.md. */
    .game_rodata_1d8de0 0x800A9014 (INFO) : SUBALIGN(4) { *actor_liquid_spray.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_111670_float_constants.md. */
    .game_rodata_111670 0x800A1060 (INFO) : SUBALIGN(4) { *camera_shot_impacts.o(.rodata) }
    .game_rodata_111a00 0x800A1070 (INFO) : SUBALIGN(4) { *shot_impact_particles.o(.rodata) }
    /* Spawn ring literals: docs/evidence/data-layout/game_112f90_float_constants.md. */
    .game_rodata_112f90 0x800A1170 (INFO) : SUBALIGN(4) { *molehole_tracers.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1fa770_float_constants.md. */
    .game_rodata_1fa770 0x800AAEE0 (INFO) : SUBALIGN(4) { *liquid_column.o(.rodata) }
    /* Rain emitter literals: docs/evidence/data-layout/game_1fbb80_float_constants.md. */
    .game_rodata_1fbb80 0x800AAFF0 (INFO) : SUBALIGN(4) { *ground_beam_emitter.o(.rodata) }
    /* Gust literals: docs/evidence/data-layout/game_1fc5d0_float_constants.md. */
    .game_rodata_1fc5d0 0x800AB014 (INFO) : SUBALIGN(4) { *ribbon_trail_wave.o(.rodata) }
    /* Impact burst literals: docs/evidence/data-layout/game_1fc830_float_constants.md. */
    .game_rodata_1fc830 0x800AB020 (INFO) : SUBALIGN(4) { *joint_strands_and_ground_tracks.o(.rodata) }
    /* Trail literals: docs/evidence/data-layout/game_1fea80_float_constants.md. */
    .game_rodata_1fea80 0x800AB0A8 (INFO) : SUBALIGN(4) { *ground_track_strips.o(.rodata) }
    /* Emitter literals: docs/evidence/data-layout/game_1ff760_float_constants.md. */
    .game_rodata_1ff760 0x800AB0B0 (INFO) : SUBALIGN(4) { *model_44_death_burst.o(.rodata) }
    /* Smoke emitter literals: docs/evidence/data-layout/game_188440_float_constants.md. */
    .game_rodata_188440 0x800A6420 (INFO) : SUBALIGN(4) { *camera_water_effects.o(.rodata) }
    /* Particle literals: docs/evidence/data-layout/game_1b8b60_float_constants.md. */
    .game_rodata_1b8b60 0x800A7400 (INFO) : SUBALIGN(4) { *fragment_burst.o(.rodata) }
    /* Debris burst literals: docs/evidence/data-layout/game_e4ff0_float_constants.md. */
    .game_rodata_e4ff0 0x8009FD30 (INFO) : SUBALIGN(4) { *model_0d_death_burst.o(.rodata) }
    /* Twelve literals of two functions: docs/evidence/data-layout/game_e6a10_float_constant.md. */
    .game_rodata_e6a10 0x8009FDD4 (INFO) : SUBALIGN(4) { *beam_quad_and_debris_callbacks.o(.rodata) }
    /* ROM-verified constant: docs/evidence/data-layout/game_20a290_float_constant.md. */
    .game_rodata_20a290 0x800AB550 (INFO) : SUBALIGN(4)
    {
        *actor_kind_35_burst.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    /* func_15146970 ids and switch table: docs/evidence/data-layout/game_173d40_switch_table.md. */
    .game_rodata_173d40 0x800A56D0 (INFO) : SUBALIGN(4) { *conker_ground_effects.o(.rodata) }
    /* ROM-verified tables and constants: docs/evidence/data-layout/game_64120_float_constant.md. */
    .game_rodata_64120 0x80097D90 (INFO) : SUBALIGN(4) { *actor_look_targets.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_f9430_float_constants.md. */
    .game_rodata_f9430 0x800A0640 (INFO) : SUBALIGN(4) { *actor_ground_impact.o(.rodata) }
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
        *actor_debris_burst.o(.rodata)
    }
    /* ROM-verified constant: docs/evidence/data-layout/game_1cbe20_float_constant.md. */
    .game_rodata_1cbe20 0x800A8CC0 (INFO) : SUBALIGN(4) { *cutscene_track_effects.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_f15d0_float_constants.md. */
    .game_rodata_f15d0 0x800A0340 (INFO) : SUBALIGN(4) { *actor_fuse_effect.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_f21d0_float_constants.md. */
    .game_rodata_f21d0 0x800A03F0 (INFO) : SUBALIGN(4)
    {
        *spin_wave_and_dog_fish_quads.o(.rodata)
    }
    /* ROM-verified constant: docs/evidence/data-layout/game_f2820_float_constant.md. */
    .game_rodata_f2820 0x800A0400 (INFO) : SUBALIGN(4) { *tether_lines.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_12c1e0_float_constant.md. */
    .game_rodata_12c1e0 0x800A2050 (INFO) : SUBALIGN(4) { *carried_gun.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1dd500_float_constant.md. */
    .game_rodata_1dd500 0x800AA120 (INFO) : SUBALIGN(4)
    {
        *bite_blood_and_splatter.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_1def60_float_constants.md. */
    .game_rodata_1def60 0x800AA300 (INFO) : SUBALIGN(4) { *joint_dust_pair.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_71820_float_constants.md. */
    .game_rodata_71820 0x80098D40 (INFO) : SUBALIGN(4)
    {
        *collision_queries_and_triggers.o(.rodata)
    }
    /* ROM-verified constant: docs/evidence/data-layout/game_2062d0_float_constant.md. */
    .game_rodata_2062d0 0x800AB320 (INFO) : SUBALIGN(4) { *liquid_effects.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_360a0_float_constants.md. */
    .game_rodata_360a0 0x80095B40 (INFO) : SUBALIGN(4)
    {
        *spray_emitter_diameter.o(.rodata)
    }
    /* Sixteen switch targets: docs/evidence/data-layout/game_36680_jump_table.md. */
    .game_rodata_36680 0x80095B60 (INFO) : SUBALIGN(4) { *zone_lights_and_ground_sprites.o(.rodata) }
    /* Tables and literals of the merged object: docs/evidence/data-layout/game_113d60_float_constants.md. */
    .game_rodata_113d60 0x800A1190 (INFO) : SUBALIGN(4) { *tracer_streams_and_blasts.o(.rodata) }
    /* ROM-verified prompt string and constant: docs/evidence/data-layout/game_fd1d0_prompt_constants.md. */
    .game_rodata_fd1d0 0x800A0880 (INFO) : SUBALIGN(4)
    {
        *captions.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_1a20a0_float_constants.md. */
    .game_rodata_1a20a0 0x800A7170 (INFO) : SUBALIGN(4) { *creature_flock_members.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1a48c0_float_constants.md. */
    .game_rodata_1a48c0 0x800A71C0 (INFO) : SUBALIGN(4) { *vertex_effects.o(.rodata) }
    /* Heading scale literal: docs/evidence/data-layout/game_1a5440_float_constant.md. */
    .game_rodata_1a5440 0x800A71E0 (INFO) : SUBALIGN(4) { *swarm_members.o(.rodata) }
    /* Emitter culling distance literal: docs/evidence/data-layout/game_1a5c00_float_constant.md. */
    .game_rodata_1a5c00 0x800A71E4 (INFO) : SUBALIGN(4) { *swarm_control.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1199d0_float_constants.md. */
    .game_rodata_1199d0 0x800A1570 (INFO) : SUBALIGN(4)
    {
        *green_vapor_and_actor_tint.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_11a680_float_constants.md. */
    .game_rodata_11a680 0x800A1590 (INFO) : SUBALIGN(4) { *tank_controls_and_immune_states.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_155c90_float_constants.md. */
    .game_rodata_155c90 0x800A35B0 (INFO) : SUBALIGN(4) { *camera_angle_offsets.o(.rodata) }
    /* Two switch tables and ten constants: docs/evidence/data-layout/game_13d350_float_constants.md. */
    .game_rodata_13d350 0x800A2DA0 (INFO) : SUBALIGN(4) { *sky_render.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_139410_float_constants.md. */
    .game_rodata_139410 0x800A2CC0 (INFO) : SUBALIGN(4) { *level_texture_orbit.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_13ae20_float_constants.md. */
    .game_rodata_13ae20 0x800A2D20 (INFO) : SUBALIGN(4) { *ground_shadows.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_13bb20_float_constants.md. */
    .game_rodata_13bb20 0x800A2D50 (INFO) : SUBALIGN(4) { *ground_queries_and_spatial_tree.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_13f9d0_float_constants.md. */
    .game_rodata_13f9d0_0 0x800A2F50 (INFO) : SUBALIGN(4) { *placed_object_update_and_draw.o(.rodata.13f9d0_0) }
    .game_rodata_13f9d0_8 0x800A2F60 (INFO) : SUBALIGN(4) { *placed_object_update_and_draw.o(.rodata.13f9d0_8) }
    /* Tables read by game_1483E0, then constants: docs/evidence/data-layout/game_142560_float_constants.md. */
    .game_rodata_142560 0x800A2F70 (INFO) : SUBALIGN(4) { *placed_object_spin_and_drop.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_142a70_float_constants.md. */
    .game_rodata_142a70 0x800A2F98 (INFO) : SUBALIGN(4) { *placed_object_platform_tilt.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_143870_float_constants.md. */
    .game_rodata_143870 0x800A2FB0 (INFO) : SUBALIGN(4) { *placed_object_spinner.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_156160_float_constants.md. */
    .game_rodata_156160 0x800A35D0 (INFO) : SUBALIGN(4) { *camera_commands.o(.rodata) }
    .game_rodata_156d70 0x800A3610 (INFO) : SUBALIGN(4) { *camera_fixed_point.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1570e0_float_constants.md. */
    .game_rodata_1570e0 0x800A3620 (INFO) : SUBALIGN(4) { *camera_free_and_menu.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_157840_float_constant.md. */
    .game_rodata_157840 0x800A3650 (INFO) : SUBALIGN(4) { *camera_obstacle_scan.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_159940_float_constants.md. */
    .game_rodata_159940 0x800A36A0 (INFO) : SUBALIGN(4) { *camera_view_animation.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_15aba0_float_constants.md. */
    .game_rodata_15aba0 0x800A36F0 (INFO) : SUBALIGN(4) { *camera_shake.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1f3780_float_constants.md. */
    .game_rodata_1f3780 0x800AAB00 (INFO) : SUBALIGN(4) { *twin_gun.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1eb6c0_float_constants.md. */
    .game_rodata_1eb6c0 0x800AA89C (INFO) : SUBALIGN(4) { *twin_jet_sparks_and_glow.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1ed0f0_float_constant.md. */
    .game_rodata_1ed0f0 0x800AA930 (INFO) : SUBALIGN(4) { *rockets_and_explosions.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_135d00_float_constants.md. */
    .game_rodata_135d00 0x800A2470 (INFO) : SUBALIGN(4)
    {
        *swinging_lamp.o(.rodata)
    }
    /* ROM-verified tables and constants: docs/evidence/data-layout/game_1368c0_float_constants.md. */
    .game_rodata_1368c0 0x800A24B0 (INFO) : SUBALIGN(4)
    {
        *line_emitters_and_twin_smoke.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_ee710_float_constants.md. */
    .game_rodata_ee710 0x800A01D0 (INFO) : SUBALIGN(4)
    {
        *heavy_step_effect.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_eeb70_float_constants.md. */
    .game_rodata_eeb70 0x800A01F0 (INFO) : SUBALIGN(4)
    {
        *texture_10_arc_trail.o(.rodata)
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
    .game_rodata_ddf10 0x8009F860 (INFO) : SUBALIGN(4) { *transport_spray.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_e35c0_float_constants.md. */
    .game_rodata_e35c0 0x8009FCBC (INFO) : SUBALIGN(4)
    {
        *electric_ring.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_fc5f0_float_constants.md. */
    .game_rodata_fc5f0 0x800A0840 (INFO) : SUBALIGN(4)
    {
        *actor_body_drops.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_fc9e0_float_constants.md. */
    .game_rodata_fc9e0 0x800A0860 (INFO) : SUBALIGN(4)
    {
        *poo_boss_and_cutscene_markers.o(.rodata)
    }
    /* Five switch targets: docs/evidence/data-layout/game_1a6360_jump_table.md. */
    .game_rodata_1a6360 0x800A71F0 (INFO) : SUBALIGN(4) { *rain.o(.rodata) }
    /* ROM-verified table and constant: docs/evidence/data-layout/game_1a7260_literal_pool.md. */
    .game_rodata_1a7260 0x800A7210 (INFO) : SUBALIGN(4)
    {
        *creature_flock_sway.o(.rodata)
    }
    /* ROM-verified table and constants: docs/evidence/data-layout/game_ffba0_literal_pool.md. */
    .game_rodata_ffba0 0x800A0990 (INFO) : SUBALIGN(4)
    {
        *beam_fan.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_100810_float_constants.md. */
    .game_rodata_100810 0x800A09C0 (INFO) : SUBALIGN(4) { *attachment_trail.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1028f0_float_constants.md. */
    .game_rodata_1028f0 0x800A0A30 (INFO) : SUBALIGN(4) { *ground_spray_and_fragments.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1cc440_float_constant.md. */
    .game_rodata_1cc440 0x800A8CE0 (INFO) : SUBALIGN(4) { *wake_trails.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_177b50_float_constants.md
       and docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_177b50 0x800A57B0 (INFO) : SUBALIGN(4) { *flame_lava_and_rising_beams.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_12b7d0_float_constants.md. */
    .game_rodata_12b7d0 0x800A1FB0 (INFO) : SUBALIGN(4) { *gun_slot_2.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_12bd10_float_constants.md. */
    .game_rodata_12bd10 0x800A2000 (INFO) : SUBALIGN(4) { *gun_slot_5.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_c2350_float_constants.md. */
    .game_rodata_c2350 0x8009DEB0 (INFO) : SUBALIGN(4)
    {
        *sprite_drawing.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_dc6b0_float_constants.md. */
    .game_rodata_dc6b0 0x8009F790 (INFO) : SUBALIGN(4) { *windmill_and_cutscene_effects.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_97aa0_float_constants.md. */
    .game_rodata_97aa0 0x80099A10 (INFO) : SUBALIGN(4)
    {
        *projectile_effect_callbacks.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_de5a0_float_constants.md. */
    .game_rodata_de5a0 0x8009F8A0 (INFO) : SUBALIGN(4)
    {
        *actor_special_movement.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_df2d0_float_constants.md. */
    .game_rodata_df2d0 0x8009F8E0 (INFO) : SUBALIGN(4) { *windmill_smoke_and_barn_camera.o(.rodata) }
    /* ROM-verified id tables and constants: docs/evidence/data-layout/effects_pipeexplode_rodata.md. */
    .game_rodata_pipeexplode 0x8009F920 (INFO) : SUBALIGN(4) { *pipeexplode.o(.rodata) }
    /* Table and literals: docs/evidence/data-layout/game_rodata_tables.md. */
    .game_rodata_e0f60 0x8009FBC0 (INFO) : SUBALIGN(4) { *joint_25_impact.o(.rodata) }
    /* ROM-verified constants and condition switch: docs/evidence/data-layout/game_a28b0_float_constants.md. */
    .game_rodata_a28b0 0x8009A120 (INFO) : SUBALIGN(4) { *actor_script_commands.o(.rodata) }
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
    .game_rodata_1f2730 0x800AAA90 (INFO) : SUBALIGN(4) { *attached_gun_and_stuffing.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1e9a30_float_constants.md. */
    .game_rodata_1e9a30 0x800AA848 (INFO) : SUBALIGN(4) { *projectile_trails_and_twin_jets.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_49d30_float_constants.md
       and docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_49d30 0x800969C0 (INFO) : SUBALIGN(4) { *cutscene_tracks.o(.rodata) }
    /* Camera switch table and constants: docs/evidence/data-layout/game_197f20_float_constants.md. */
    .game_rodata_197f20 0x800A6CD8 (INFO) : SUBALIGN(4) { *text_boxes.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_f44d0_float_constants.md. */
    .game_rodata_f44d0 0x800A0490 (INFO) : SUBALIGN(4)
    {
        *mist_sprays.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_f52b0_float_constants.md. */
    .game_rodata_f52b0 0x800A04E0 (INFO) : SUBALIGN(4) { *camera_update_dino_arena.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_f5d80_float_constants.md. */
    .game_rodata_f5d80 0x800A0500 (INFO) : SUBALIGN(4) { *impact_ring_and_stomp.o(.rodata) }
    /* ROM-verified tables and constants: docs/evidence/data-layout/game_127060_float_constants.md. The 0x30 bytes
       between the two pieces are game_data_800A1D30.o's. */
    .game_rodata_127060_0 0x800A1CC0 (INFO) : SUBALIGN(4) { *twin_jets_zone_lights_and_million_display.o(.rodata.127060_0) }
    .game_rodata_127060_70 0x800A1D60 (INFO) : SUBALIGN(4) { *twin_jets_zone_lights_and_million_display.o(.rodata.127060_70) }
    /* ROM-verified tables and constants: docs/evidence/data-layout/game_128d70_rodata.md. */
    .game_rodata_128d70 0x800A1DD0 (INFO) : SUBALIGN(4) { *actor_gunfire.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_68c70_float_constants.md. */
    .game_rodata_68c70 0x800986F0 (INFO) : SUBALIGN(4) { *actor_joint_chains.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_6b320_float_constants.md. */
    .game_rodata_6b320 0x80098890 (INFO) : SUBALIGN(4) { *detached_parts.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_124920_float_constants.md. */
    .game_rodata_124920 0x800A1BC0 (INFO) : SUBALIGN(4) { *slow_bullet.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_125a50_float_constants.md. */
    .game_rodata_125a50 0x800A1C60 (INFO) : SUBALIGN(4) { *impact_sparks_and_damage_stages.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1ef500_float_constants.md. */
    .game_rodata_1ef500 0x800AA9D0 (INFO) : SUBALIGN(4) { *bullet_motion_and_hits.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_e8c10_float_constants.md. */
    /* ROM-verified constant: docs/evidence/data-layout/game_19a8b0_float_constant.md. */
    .game_rodata_19a8b0 0x800A6E00 (INFO) : SUBALIGN(4) { *particle_emitters_and_sprites.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_19e040_float_constants.md. */
    .game_rodata_19e040 0x800A6E90 (INFO) : SUBALIGN(4)
    {
        *placed_object_breakup.o(.rodata)
    }
    /* 81-entry combine switch table: docs/evidence/data-layout/game_19f150_jump_table.md. */
    .game_rodata_19f150 0x800A6FD0 (INFO) : SUBALIGN(4) { *ground_decals.o(.rodata) }
    /* Camera clamp, letterbox and fade literals: docs/evidence/data-layout/game_1ac2f0_float_constants.md. */
    .game_rodata_1ac2f0 0x800A7260 (INFO) : SUBALIGN(4) { *fades_flashes_and_wipes.o(.rodata) }
    /* Camera turn literals: docs/evidence/data-layout/game_14d110_float_constants.md. */
    .game_rodata_14d110 0x800A3380 (INFO) : SUBALIGN(4) { *camera_aim.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_14ee80_float_constants.md. */
    .game_rodata_14ee80_0 0x800A3420 (INFO) : SUBALIGN(4) { *camera_overview.o(.rodata.14ee80_0) }
    .game_rodata_14ee80_8 0x800A3430 (INFO) : SUBALIGN(4) { *camera_overview.o(.rodata.14ee80_8) }
    /* Animation switch and three float literals. See docs/evidence/data-layout/game_ac030_float_constant.md. */
    .game_rodata_ac030 0x8009B8B0 (INFO) : SUBALIGN(4) { *player_idle.o(.rodata) }
    /* Actor update loop and fall-state literals: docs/evidence/data-layout/game_77be0_float_constants.md. */
    .game_rodata_77be0 0x80099140 (INFO) : SUBALIGN(4) { *actor_and_player_updates.o(.rodata) }
    /* Player actor update, tilt and drift literals: docs/evidence/data-layout/game_79f10_float_constants.md. */
    .game_rodata_79f10 0x80099204 (INFO) : SUBALIGN(4) { *player_movement_and_slopes.o(.rodata) }
    /* ROM-verified constant: docs/evidence/data-layout/game_1b5370_float_constant.md. */
    .game_rodata_1b5370 0x800A7390 (INFO) : SUBALIGN(4)
    {
        *light_pulse_tracks.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_1b81d0_float_constants.md. */
    .game_rodata_1b81d0 0x800A73D0 (INFO) : SUBALIGN(4)
    {
        *falling_fragments.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_fa360_float_constants.md. */
    .game_rodata_fa360 0x800A0710 (INFO) : SUBALIGN(4)
    {
        *fading_beam_and_arena_particles.o(.rodata)
    }
    /* Literals: docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_fb060 0x800A07B0 (INFO) : SUBALIGN(4) { *buga_ground_burst.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_fb600_float_constant.md. */
    .game_rodata_fb600 0x800A07F0 (INFO) : SUBALIGN(4) { *actor_mosaic.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_123d40_float_constants.md. */
    .game_rodata_123d40 0x800A1B70 (INFO) : SUBALIGN(4)
    {
        *cutscene_actor_blood_spray.o(.rodata)
    }
    /* Spawn scale literal: docs/evidence/data-layout/game_124260_float_constant.md. */
    .game_rodata_124260 0x800A1BB0 (INFO) : SUBALIGN(4) { *aim_marker.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1dbd40_float_constants.md. */
    .game_rodata_1dbd40 0x800A9D84 (INFO) : SUBALIGN(4)
    {
        *impact_drip_trail.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_1dc150_float_constants.md. */
    .game_rodata_1dc150 0x800A9DA8 (INFO) : SUBALIGN(4) { *actor_ground_splatter.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_200930_float_constants.md. */
    .game_rodata_200930 0x800AB170 (INFO) : SUBALIGN(4) { *gunfire_and_explosion_effects.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_12ccf0_float_constants.md. */
    .game_rodata_12ccf0 0x800A2130 (INFO) : SUBALIGN(4)
    {
        *shotgun.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_11d030_float_constants.md. */
    .game_rodata_11d030 0x800A1824 (INFO) : SUBALIGN(4)
    {
        *lightning_beam_sparks_and_flare.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_131f30_float_constants.md. */
    .game_rodata_131f30 0x800A2380 (INFO) : SUBALIGN(4) { *electric_danger_zones.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1865d0_float_constants.md. */
    .game_rodata_1865d0 0x800A63A4 (INFO) : SUBALIGN(4) { *actor_water_state_and_bubbles.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_17caf0_float_constants.md. */
    .game_rodata_17caf0 0x800A5FE0 (INFO) : SUBALIGN(4) { *particle_spread_and_emission.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_183640_float_constants.md. */
    .game_rodata_183640 0x800A6040 (INFO) : SUBALIGN(4) { *line_effects_and_sparking_walls.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_83300_float_constants.md;
     * actor_start_action_phase kind switch: docs/evidence/data-layout/game_83300_jump_table.md. */
    .game_rodata_83300 0x80099420 (INFO) : SUBALIGN(4) { *actor_movement_combat_and_animation.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1ce2f0_float_constants.md. */
    .game_rodata_1ce2f0 0x800A8D20 (INFO) : SUBALIGN(4) { *sparks_and_particle_streams.o(.rodata) }
    /* ROM-verified constant: docs/evidence/data-layout/game_1d0840_float_constant.md. */
    .game_rodata_1d0840 0x800A8D50 (INFO) : SUBALIGN(4) { *missile_smoke_and_exhaust.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1d2b10_float_constants.md. */
    .game_rodata_1d2b10 0x800A8D80 (INFO) : SUBALIGN(4) { *flame_emitter_and_column.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1d3ab0_float_constants.md. */
    .game_rodata_1d3ab0 0x800A8DA0 (INFO) : SUBALIGN(4)
    {
        *flame_column_update.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_1bb950_float_constants.md. */
    .game_rodata_1bb950 0x800A7B60 (INFO) : SUBALIGN(4) { *joint_emitter_release_and_smoke.o(.rodata) }
    /* Reviewed tables: docs/evidence/data-layout/game_1bc650_jump_tables.md. */
    .game_rodata_1bc650 0x800A7B68 (INFO) : SUBALIGN(4) { *character_fire.o(.rodata) }
    .game_rodata_61950 0x80097D1C (INFO) : SUBALIGN(4)
    {
        *actor_joint_adjustments.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_61d10_float_constants.md. */
    .game_rodata_61d10 0x80097D40 (INFO) : SUBALIGN(4) { *model_joint_offsets.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_623d0_float_constants.md. */
    .game_rodata_623d0 0x80097D70 (INFO) : SUBALIGN(4) { *actor_reflections.o(.rodata) }
    /* display_list_check_commands and func_15040A78 switch tables: docs/evidence/data-layout/game_6d800_jump_table.md. */
    .game_rodata_6d800 0x80098960 (INFO) : SUBALIGN(4) { *display_list_checker.o(.rodata) }
    /* Two glyph switches and constants: docs/evidence/data-layout/game_6ea90_glyph_rodata.md. */
    .game_rodata_6ea90 0x80098AB0 (INFO) : SUBALIGN(4)
    {
        *text_layout_and_draw.o(.rodata)
    }
    /* ROM-verified floating constants used by the recovered effect helpers. */
    .game_rodata_1dc720 0x800A9DCC (INFO) : SUBALIGN(4)
    {
        *bite_drips.o(.rodata)
    }
    .game_rodata_1e2490 0x800AA3E0 (INFO) : SUBALIGN(4)
    {
        *grab_drips.o(.rodata)
    }
    .game_rodata_1e2180 0x800AA3D0 (INFO) : SUBALIGN(4)
    {
        *profile_drips.o(.rodata)
    }
    /* ROM-verified constants: docs/evidence/data-layout/game_1e26f0_float_constants.md. */
    .game_rodata_1e26f0 0x800AA400 (INFO) : SUBALIGN(4) { *actor_pair_strand.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1e34c0_float_constants.md. */
    .game_rodata_1e34c0 0x800AA450 (INFO) : SUBALIGN(4) { *pulsing_model_3.o(.rodata) }
    .game_rodata_75c90 0x80098E00 (INFO) : SUBALIGN(4)
    {
        *asin_lookup.o(.rodata)
    }

    /* Two empty strings, 51-entry format switch table, then hud_draw_queued_layouts's 30000.0f literal. */
    .game_rodata_70200 0x80098B90 (INFO) : SUBALIGN(4)
    {
        *hud_layouts_and_ring_buffer.o(.rodata)
    }
    /* Reviewed automation tables: docs/evidence/data-layout/automation_jump_tables.md. */
    .game_rodata_433f0 0x800966C0 (INFO) : SUBALIGN(4) { *multiplayer_view_layouts.o(.rodata) }
    /* func_150169A0 stage and player-kind switch tables and scales: docs/evidence/data-layout/game_43d00_jump_tables.md. */
    .game_rodata_43d00 0x80096760 (INFO) : SUBALIGN(4) { *spawn_data.o(.rodata) }
    /* func_1502460C and func_150265CC constants and switch tables: docs/evidence/data-layout/game_50d80_command_tables.md. */
    .game_rodata_50d80 0x80096A20 (INFO) : SUBALIGN(4) { *cutscene_events.o(.rodata) }
    .game_rodata_58f80 0x80096DE0 (INFO) : SUBALIGN(4) { *actor_draw_and_pose.o(.rodata) }
    /* shot_cast_ray literal, then func_15081E78 table and literal: docs/evidence/data-layout/automation_jump_tables.md. */
    .game_rodata_aeb40_0 0x8009CBE0 (INFO) : SUBALIGN(4) { *actor_spawning_and_shots.o(.rodata.aeb40_0) }
    .game_rodata_aeb40_4 0x8009CBE4 (INFO) : SUBALIGN(4) { *actor_spawning_and_shots.o(.rodata.aeb40_4) }
    .game_rodata_aeb40_48 0x8009CC28 (INFO) : SUBALIGN(4) { *actor_spawning_and_shots.o(.rodata.aeb40_48) }
    .game_rodata_aeb40_4c 0x8009CC30 (INFO) : SUBALIGN(4) { *actor_spawning_and_shots.o(.rodata.aeb40_4c) }
    .game_rodata_aeb40_5c 0x8009CC40 (INFO) : SUBALIGN(4) { *actor_spawning_and_shots.o(.rodata.aeb40_5c) }
    .game_rodata_aeb40_170 0x8009CD54 (INFO) : SUBALIGN(4) { *actor_spawning_and_shots.o(.rodata.aeb40_170) }
    .game_rodata_b4080_4 0x8009D9E0 (INFO) : SUBALIGN(4) { *path_racing_and_bots.o(.rodata.b4080_4) }
    .game_rodata_b4080_10 0x8009D9F0 (INFO) : SUBALIGN(4) { *path_racing_and_bots.o(.rodata.b4080_10) }
    .game_rodata_b4080_20 0x8009DA00 (INFO) : SUBALIGN(4) { *path_racing_and_bots.o(.rodata.b4080_20) }
    .game_rodata_b4080_0 0x8009DA20 (INFO) : SUBALIGN(4) { *path_racing_and_bots.o(.rodata.b4080_0) }
    .game_rodata_b4080_40 0x8009DA24 (INFO) : SUBALIGN(4) { *path_racing_and_bots.o(.rodata.b4080_40) }
    .game_rodata_b4080_60 0x8009DA44 (INFO) : SUBALIGN(4) { *path_racing_and_bots.o(.rodata.b4080_60) }
    .game_rodata_b4080_78 0x8009DA5C (INFO) : SUBALIGN(4) { *path_racing_and_bots.o(.rodata.b4080_78) }
    .game_rodata_b4080_7c 0x8009DA60 (INFO) : SUBALIGN(4) { *path_racing_and_bots.o(.rodata.b4080_7c) }
    .game_rodata_b4080_84 0x8009DA68 (INFO) : SUBALIGN(4) { *path_racing_and_bots.o(.rodata.b4080_84) }
    .game_rodata_b4080_88 0x8009DA6C (INFO) : SUBALIGN(4) { *path_racing_and_bots.o(.rodata.b4080_88) }
    .game_rodata_b4080_ac 0x8009DA90 (INFO) : SUBALIGN(4) { *path_racing_and_bots.o(.rodata.b4080_ac) }
    .game_rodata_b4080_b0 0x8009DA94 (INFO) : SUBALIGN(4) { *path_racing_and_bots.o(.rodata.b4080_b0) }
    .game_rodata_b4080_1ac 0x8009DB90 (INFO) : SUBALIGN(4) { *path_racing_and_bots.o(.rodata.b4080_1ac) }
    .game_rodata_16ee20_0 0x800A5200 (INFO) : SUBALIGN(4) { *ground_effects_and_render_helpers.o(.rodata.16ee20_0) }
    .game_rodata_16ee20_18 0x800A5480 (INFO) : SUBALIGN(4) { *ground_effects_and_render_helpers.o(.rodata.16ee20_18) }
    .game_rodata_16ee20_1bc 0x800A5218 (INFO) : SUBALIGN(4) { *ground_effects_and_render_helpers.o(.rodata.16ee20_1bc) }
    .game_rodata_16ee20_270 0x800A52CC (INFO) : SUBALIGN(4) { *ground_effects_and_render_helpers.o(.rodata.16ee20_270) }
    .game_rodata_16ee20_3d4 0x800A5430 (INFO) : SUBALIGN(4) { *ground_effects_and_render_helpers.o(.rodata.16ee20_3d4) }
    .game_rodata_16ee20_414 0x800A5470 (INFO) : SUBALIGN(4) { *ground_effects_and_render_helpers.o(.rodata.16ee20_414) }
    .game_rodata_16ee20_41c 0x800A5624 (INFO) : SUBALIGN(4) { *ground_effects_and_render_helpers.o(.rodata.16ee20_41c) }
    /* texture_get_image table: docs/evidence/data-layout/automation_jump_tables.md. */
    .game_rodata_16ee20_424 0x800A562C (INFO) : SUBALIGN(4) { *ground_effects_and_render_helpers.o(.rodata.16ee20_424) }
    .game_rodata_16ee20_43c 0x800A5644 (INFO) : SUBALIGN(4) { *ground_effects_and_render_helpers.o(.rodata.16ee20_43c) }
    .game_rodata_16ee20_440 0x800A5648 (INFO) : SUBALIGN(4) { *ground_effects_and_render_helpers.o(.rodata.16ee20_440) }
    .game_rodata_16ee20_454 0x800A565C (INFO) : SUBALIGN(4) { *ground_effects_and_render_helpers.o(.rodata.16ee20_454) }
    /* Literals of zone_get_area to vector_is_in_world: docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_16ee20_48c 0x800A5694 (INFO) : SUBALIGN(4) { *ground_effects_and_render_helpers.o(.rodata.16ee20_48c) }
    .game_rodata_1c1150 0x800A8210 (INFO) : SUBALIGN(4) { *actor_impact_effects.o(.rodata) }
    /* func_15194408 table and literals: docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    /* func_15194FF4 switch tables: docs/evidence/data-layout/game_1c1150_jump_tables.md. */
    /* func_151951E0 literal: docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    /* Reviewed manual switch tables: docs/evidence/data-layout/manual_batch_jump_tables.md. */
    /* save_process_request switch tables: docs/evidence/data-layout/game_48fd0_jump_tables.md. */
    .game_rodata_48fd0 0x80096960 (INFO) : SUBALIGN(4) { *controller_rumble_and_saves.o(.rodata) }
    .game_rodata_49be0 0x800969A0 (INFO) : SUBALIGN(4) { *level_change_request.o(.rodata) }
    .game_rodata_cd860 0x8009F550 (INFO) : SUBALIGN(4) { *event_zone.o(.rodata) }
    /* Four constants and three switch tables: docs/evidence/data-layout/game_cde80_float_constant.md. */
    .game_rodata_cde80 0x8009F5A0 (INFO) : SUBALIGN(4) { *zone_triggers.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_bc510_float_constants.md. */
    .game_rodata_bc510 0x8009DC90 (INFO) : SUBALIGN(4) { *hud_gauges_timer_and_radar.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_c1d70 0x8009DEA0 (INFO) : SUBALIGN(4) { *vertex_slots_and_texture_rotation.o(.rodata) }
    /* ROM-verified constant: docs/evidence/data-layout/game_1ec390_float_constant.md. */
    .game_rodata_1ec390 0x800AA8E4 (INFO) : SUBALIGN(4) { *life_pickup_and_lives_display.o(.rodata) }
    /* game_179F30 switch tables, setup literals and switch table:
     * docs/evidence/data-layout/game_179f30_jump_tables.md and
     * docs/evidence/data-layout/game_179f30_float_constants.md. */
    .game_rodata_179f30 0x800A58A0 (INFO) : SUBALIGN(4) { *actor_start_effects.o(.rodata) }
    /* Recovered blocked switches: docs/evidence/data-layout/blocked_switch_jump_tables.md. */
    .game_rodata_5d2c0 0x80096F40 (INFO) : SUBALIGN(4) { *actor_attachments.o(.rodata) }
    /* Literal pool before the table: docs/evidence/data-layout/game_1bf090_literal_pool.md. */
    .game_rodata_1bf090 0x800A8030 (INFO) : SUBALIGN(4) { *actor_liquid_stream.o(.rodata) }
    /* Five switch targets after the 1BF090 table: docs/evidence/data-layout/game_1bfcb0_jump_table.md. */
    .game_rodata_1bfcb0 0x800A8160 (INFO) : SUBALIGN(4) { *actor_surface_effect.o(.rodata) }
    /* Emitter literals: docs/evidence/data-layout/game_1bfdd0_float_constants.md. */
    .game_rodata_1bfdd0 0x800A8180 (INFO) : SUBALIGN(4) { *actor_feet_and_side_dust.o(.rodata) }
    /* Smoke packet literals: docs/evidence/data-layout/game_1c0b10_float_constants.md. */
    .game_rodata_1c0b10 0x800A81C0 (INFO) : SUBALIGN(4) { *joint_pieces_and_blood_spray.o(.rodata) }
    /* Three switch tables and one literal: docs/evidence/data-layout/game_a9820_jump_tables.md. */
    .game_rodata_a9820 0x8009B4A0 (INFO) : SUBALIGN(4) { *actor_size.o(.rodata) }
    /* Four switches and two literals: docs/evidence/data-layout/game_a9d90_jump_table.md. */
    .game_rodata_a9d90 0x8009B690 (INFO) : SUBALIGN(4) { *player_death_and_respawn.o(.rodata) }
    /* Eighteen switch targets: docs/evidence/data-layout/game_1ba670_jump_table.md. */
    .game_rodata_1ba670 0x800A7B14 (INFO) : SUBALIGN(4) { *joint_emitter_presets.o(.rodata) }
    /* One vector and six switch targets: docs/evidence/data-layout/game_11f780_jump_table.md. */
    .game_rodata_11f780 0x800A1920 (INFO) : SUBALIGN(4) { *experiment_ground_sparks.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_11ff10_float_constants.md. */
    .game_rodata_11ff10 0x800A1950 (INFO) : SUBALIGN(4) { *haunted_house_and_target_rings.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_121a20_float_constants.md. */
    .game_rodata_121a20 0x800A19F0 (INFO) : SUBALIGN(4) { *drifting_models.o(.rodata) }
    /* Nested light switches: docs/evidence/data-layout/effects_light_jump_tables.md. */
    .game_rodata_light 0x800A6690 (INFO) : SUBALIGN(4) { *light.o(.rodata) }
    /* Nine switch targets: docs/evidence/data-layout/game_1b8f40_jump_table.md. */
    .game_rodata_1b8f40 0x800A7410 (INFO) : SUBALIGN(4) { *actor_trail_emitters.o(.rodata) }
    /* Trail emitter scale literal: docs/evidence/data-layout/game_1b9210_float_constant.md. */
    .game_rodata_1b9210 0x800A7440 (INFO) : SUBALIGN(4) { *actor_trail_emitter.o(.rodata) }
    /* Ring burst literals: docs/evidence/data-layout/game_1ba1d0_float_constants.md. */
    .game_rodata_1ba1d0 0x800A7450 (INFO) : SUBALIGN(4) { *lift_sprite_semicircle.o(.rodata) }
    /* Fifty-two, forty and forty-two switch targets: docs/evidence/data-layout/game_ca630_jump_table.md. */
    .game_rodata_ca630 0x8009F0D0 (INFO) : SUBALIGN(4) { *event_effect.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_e3c90_float_constants.md. */
    .game_rodata_e3c90 0x8009FCF0 (INFO) : SUBALIGN(4) { *camera_update_barn_inside.o(.rodata) }
    /* Ten switch targets: docs/evidence/data-layout/game_e4070_jump_table.md. */
    .game_rodata_e4070 0x8009FD00 (INFO) : SUBALIGN(4) { *barn_overlay.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_12dab0_float_constants.md. */
    .game_rodata_12dab0 0x800A2250 (INFO) : SUBALIGN(4) { *actor_beam_create.o(.rodata) }
    /* ROM-verified constant: docs/evidence/data-layout/game_12e540_float_constant.md. */
    .game_rodata_12e540 0x800A2288 (INFO) : SUBALIGN(4) { *actor_beam_vertices_and_release.o(.rodata) }
    /* Literals and forty-one switch targets: docs/evidence/data-layout/game_12f400_jump_table.md. */
    .game_rodata_12f400 0x800A228C (INFO) : SUBALIGN(4) { *actor_beam_presets.o(.rodata) }
    /* Eleven literals and thirty switch targets: docs/evidence/data-layout/game_15bd90_jump_table.md. */
    .game_rodata_15bd90 0x800A3740 (INFO) : SUBALIGN(4) { *camera_zones.o(.rodata) }
    /* One literal and two adjacent switches: docs/evidence/data-layout/game_15d730_jump_tables.md. */
    .game_rodata_15d730 0x800A37F0 (INFO) : SUBALIGN(4) { *sprite_effects.o(.rodata) }
    /* Actor command dispatcher: docs/evidence/data-layout/game_61490_jump_table.md. */
    .game_rodata_61490 0x80097C80 (INFO) : SUBALIGN(4) { *actor_joint_commands.o(.rodata) }
    /* Explosion and particle scale literals: docs/evidence/data-layout/game_10c170_float_constants.md. */
    .game_rodata_10c170 0x800A0D60 (INFO) : SUBALIGN(4) { *explosion_aftermath.o(.rodata) }
    /* Range limits: docs/evidence/data-layout/game_b3020_float_constants.md. */
    .game_rodata_b3020 0x8009D9C0 (INFO) : SUBALIGN(4) { *path_node_search.o(.rodata) }
    /* Format string and two query switches: docs/evidence/data-layout/game_cb3d0_jump_tables.md. */
    .game_rodata_cb3d0 0x8009F300 (INFO) : SUBALIGN(4) { *event_match_and_spring.o(.rodata) }
    /* Seven mode targets: docs/evidence/data-layout/game_cbbe0_jump_table.md. */
    .game_rodata_cbbe0 0x8009F3D0 (INFO) : SUBALIGN(4) { *event_music.o(.rodata) }
    /* Nineteen command and seventeen query targets: docs/evidence/data-layout/game_cbdb0_jump_table.md. */
    .game_rodata_cbdb0 0x8009F3F0 (INFO) : SUBALIGN(4) { *event_placed_object.o(.rodata) }
    /* Five sound-command targets: docs/evidence/data-layout/game_cc4a0_jump_table.md. */
    .game_rodata_cc4a0 0x8009F480 (INFO) : SUBALIGN(4) { *event_sound.o(.rodata) }
    /* Format string and 23 + 20 switch targets: docs/evidence/data-layout/game_ccd00_jump_table.md. */
    .game_rodata_ccd00 0x8009F4A0 (INFO) : SUBALIGN(4) { *event_task.o(.rodata) }
    /* Two switch tables and one constant: docs/evidence/data-layout/game_c3e20_jump_table.md. */
    .game_rodata_c3e20 0x8009DED0 (INFO) : SUBALIGN(4) { *camera_point_views.o(.rodata) }
    /* Command switch tables and constants: docs/evidence/data-layout/game_c4dc0_jump_tables.md. */
    .game_rodata_c4dc0 0x8009DF50 (INFO) : SUBALIGN(4) { *event_actor.o(.rodata) }
    /* Pending actor actions: docs/evidence/data-layout/game_90840_jump_table.md; the func_150642AC and
     * func_15065A5C switch tables and the constants: docs/evidence/data-layout/game_rodata_literal_sub_pools.md. */
    .game_rodata_90840 0x800996A0 (INFO) : SUBALIGN(4) { *player_aim_and_actions.o(.rodata) }
    /* Hatch switch and its literal, flame literals: docs/evidence/data-layout/game_rodata_literal_sub_pools.md;
     * sound-event switch: docs/evidence/data-layout/game_1483e0_jump_table.md. */
    .game_rodata_1483e0 0x800A3188 (INFO) : SUBALIGN(4) { *placed_object_mesh_and_sway.o(.rodata) }
    /* Door-trigger level switch: docs/evidence/data-layout/game_144c70_jump_table.md. */
    .game_rodata_144c70 0x800A2FDC (INFO) : SUBALIGN(4) { *placed_object_doors_and_vertices.o(.rodata) }
    /* Mover switch, its literals and 180.0: docs/evidence/data-layout/game_14bc30_jump_table.md. */
    .game_rodata_14bc30_0 0x800A331C (INFO) : SUBALIGN(4) { *placed_object_sound_and_slide.o(.rodata.14bc30_0) }
    .game_rodata_14bc30_38 0x800A3354 (INFO) : SUBALIGN(4) { *placed_object_sound_and_slide.o(.rodata.14bc30_38) }
    .game_rodata_14bc30_50 0x800A3370 (INFO) : SUBALIGN(4) { *placed_object_sound_and_slide.o(.rodata.14bc30_50) }
    /* ROM-verified constants: docs/evidence/data-layout/game_147470_float_constants.md. */
    .game_rodata_147470 0x800A3170 (INFO) : SUBALIGN(4) { *placed_object_health_pickup.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_147c70_float_constants.md. */
    .game_rodata_147c70 0x800A3180 (INFO) : SUBALIGN(4) { *placed_object_texture_deformation.o(.rodata) }
    /* Actor callback dispatcher: docs/evidence/data-layout/game_169510_jump_table.md. */
    .game_rodata_169510 0x800A4AA0 (INFO) : SUBALIGN(4) { *quad_and_beam_effects.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_16dc80_float_constants.md. */
    .game_rodata_16dc80 0x800A51D0 (INFO) : SUBALIGN(4) { *flare_beams.o(.rodata) }
    /* Slot-type switch and scale constants: docs/evidence/data-layout/game_1b0740_jump_table_constants.md. */
    .game_rodata_1b0740 0x800A72D0 (INFO) : SUBALIGN(4) { *creature_flock_models.o(.rodata) }
    /* Shadow projection literals: docs/evidence/data-layout/game_1b1600_float_constants.md. */
    .game_rodata_1b1600 0x800A7350 (INFO) : SUBALIGN(4) { *projected_shadows.o(.rodata) }
    /* Tables, fragment profiles (docs/evidence/data-layout/game_blood_fragment_profiles.md), switch tables
     * (docs/evidence/data-layout/game_blood_jump_tables.md) and literals: one whole section. */
    .game_rodata_blood 0x800A3C30 (INFO) : SUBALIGN(4) { *blood.o(.rodata) }
    /* Two six-entry switch tables: docs/evidence/data-layout/game_c98f0_jump_table.md. */
    .game_rodata_c98f0 0x8009E440 (INFO) : SUBALIGN(4) { *event_cutscene.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_39750_float_constants.md. */
    .game_rodata_39750 0x800960F0 (INFO) : SUBALIGN(4) { *zone_model_and_sprite_spawns.o(.rodata) }
    /* Sixteen ROM-proven entries: docs/evidence/data-layout/game_3ba70_jump_table.md. */
    .game_rodata_3ba70 0x800961D0 (INFO) : SUBALIGN(4) { *level_effect_defaults.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_3c740_float_constants.md. */
    .game_rodata_3c740 0x80096250 (INFO) : SUBALIGN(4) { *level_init_dog_fish.o(.rodata) }
    /* The unit's tables and sixty-six strings (one block), twenty-one constants and fifty-five ROM-proven entries (seven tables): docs/evidence/data-layout/game_20b0d0_jump_table.md. */
    .game_rodata_20b0d0 0x800AB570 (INFO) : SUBALIGN(4) { *menu_and_match_flow.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_215960_float_constants.md. */
    .game_rodata_215960 0x800ABA90 (INFO) : SUBALIGN(4) { *menu_and_hud_draw.o(.rodata) }
    /* Thirty-five ROM-proven entries: docs/evidence/data-layout/game_138b40_jump_table.md. */
    .game_rodata_138b40 0x800A2C2C (INFO) : SUBALIGN(4) { *level_draw.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_10e510_float_constants.md. */
    .game_rodata_10e510 0x800A0FE0 (INFO) : SUBALIGN(4) { *placed_object_smoke.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_105fc0_float_constants.md. */
    .game_rodata_105fc0 0x800A0B40 (INFO) : SUBALIGN(4) { *aimed_stream.o(.rodata) }
    /* Beam constants: docs/evidence/data-layout/game_108320_float_constants.md. */
    .game_rodata_108320 0x800A0BE0 (INFO) : SUBALIGN(4) { *cutscene_rings.o(.rodata) }
    /* Switch table and constants: docs/evidence/data-layout/game_109220_rodata.md. */
    .game_rodata_109220 0x800A0C40 (INFO) : SUBALIGN(4) { *liquid_stream_update.o(.rodata) }
    /* ROM-verified constant: docs/evidence/data-layout/game_10a350_float_constant.md. */
    .game_rodata_10a350 0x800A0CF4 (INFO) : SUBALIGN(4) { *liquid_stream_draw.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_db750_float_constants.md. */
    .game_rodata_db750 0x8009F750 (INFO) : SUBALIGN(4) { *model_sway_and_beam_billboard.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_dba60_float_constants.md. */
    .game_rodata_dba60 0x8009F760 (INFO) : SUBALIGN(4) { *windmill_camera_and_death_drips.o(.rodata) }
    /* ROM-verified constant: docs/evidence/data-layout/game_eb020_float_constant.md. */
    .game_rodata_eb020 0x8009FFF0 (INFO) : SUBALIGN(4) { *actor_aim_mount.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_ec420_float_constants.md. */
    .game_rodata_ec420 0x800A0100 (INFO) : SUBALIGN(4) { *bronto_cavern_and_impact_debris.o(.rodata) }
    /* Unit-owned initialized data: docs/evidence/data-layout/game_unit_data.md. */
    .game_rodata_305D0_data 0x80082B20 (INFO) : SUBALIGN(4) { *level_model_and_collision.o(.data) }
    .game_rodata_32F10_data 0x80082B40 (INFO) : SUBALIGN(4) { *level_camera_callbacks.o(.data) }
    .game_rodata_33990_data 0x80082BB0 (INFO) : SUBALIGN(4) { *save_slots_and_settings.o(.data) }
    .game_rodata_35D20_data 0x80082BD0 (INFO) : SUBALIGN(4) { *effect_reset_callbacks.o(.data) }
    .game_rodata_36680_data 0x80082BE0 (INFO) : SUBALIGN(4) { *zone_lights_and_ground_sprites.o(.data) }
    .game_rodata_3B920_data 0x80082D90 (INFO) : SUBALIGN(4) { *level_effect_setup.o(.data) }
    .game_rodata_40490_data 0x80082E30 (INFO) : SUBALIGN(4) { *zone_effect_setup.o(.data) }
    .game_rodata_42DD0_data 0x80082F80 (INFO) : SUBALIGN(4) { *font_loading.o(.data) }
    .game_rodata_45B80_data 0x80082F90 (INFO) : SUBALIGN(4) { *game_main_loop.o(.data) }
    .game_rodata_48B10_data 0x80084040 (INFO) : SUBALIGN(4) { *actor_vertex_colors.o(.data) }
    .game_rodata_48FD0_data 0x80084060 (INFO) : SUBALIGN(4) { *controller_rumble_and_saves.o(.data) }
    .game_rodata_49D30_data 0x80084070 (INFO) : SUBALIGN(4) { *cutscene_tracks.o(.data) }
    .game_rodata_50D20_data 0x80084100 (INFO) : SUBALIGN(4) { *cutscene_spawn_binding.o(.data) }
    .game_rodata_50D80_data 0x80084110 (INFO) : SUBALIGN(4) { *cutscene_events.o(.data) }
    .game_rodata_58F80_data 0x80084160 (INFO) : SUBALIGN(4) { *actor_draw_and_pose.o(.data) }
    .game_rodata_5D2C0_data 0x800841C0 (INFO) : SUBALIGN(4) { *actor_attachments.o(.data) }
    .game_rodata_63A20_data 0x80084350 (INFO) : SUBALIGN(4) { *slingshot_bands.o(.data) }
    .game_rodata_64120_data 0x80084380 (INFO) : SUBALIGN(4) { *actor_look_targets.o(.data) }
    .game_rodata_6A3D0_data 0x80084410 (INFO) : SUBALIGN(4) { *model_resources.o(.data) }
    .game_rodata_6B320_data 0x80084430 (INFO) : SUBALIGN(4) { *detached_parts.o(.data) }
    .game_rodata_6CEA0_data 0x80084480 (INFO) : SUBALIGN(4) { *task_list.o(.data) }
    .game_rodata_6D800_data 0x800844B0 (INFO) : SUBALIGN(4) { *display_list_checker.o(.data) }
    .game_rodata_6E770_data 0x800848D0 (INFO) : SUBALIGN(4) { *font8x12.o(.data) }
    .game_rodata_6EA90_data 0x80085930 (INFO) : SUBALIGN(4) { *text_layout_and_draw.o(.data) }
    .game_rodata_70200_data 0x800859E0 (INFO) : SUBALIGN(4) { *hud_layouts_and_ring_buffer.o(.data) }
    .game_rodata_71820_data 0x80085E80 (INFO) : SUBALIGN(4) { *collision_queries_and_triggers.o(.data) }
    .game_rodata_75A90_data 0x80085EC0 (INFO) : SUBALIGN(4) { *fixed_inverse_trig.o(.data) }
    .game_rodata_75FC0_data 0x80085FD0 (INFO) : SUBALIGN(4) { *vector_math.o(.data) }
    .game_rodata_770F0_data 0x80085FF0 (INFO) : SUBALIGN(4) { *quaternion_math.o(.data) }
    .game_rodata_83300_data 0x800860C0 (INFO) : SUBALIGN(4) { *actor_movement_combat_and_animation.o(.data) }
    .game_rodata_90840_data 0x80086100 (INFO) : SUBALIGN(4) { *player_aim_and_actions.o(.data) }
    .game_rodata_97F90_data 0x80086110 (INFO) : SUBALIGN(4) { *projectile_effect_dispatch.o(.data) }
    .game_rodata_981E0_data 0x80086150 (INFO) : SUBALIGN(4) { *actor_animation_events.o(.data) }
    .game_rodata_A28B0_data 0x80086730 (INFO) : SUBALIGN(4) { *actor_script_commands.o(.data) }
    .game_rodata_A9D90_data 0x80086B80 (INFO) : SUBALIGN(4) { *player_death_and_respawn.o(.data) }
    .game_rodata_AC030_data 0x80086BA0 (INFO) : SUBALIGN(4) { *player_idle.o(.data) }
    .game_rodata_AE1D0_data 0x80086C60 (INFO) : SUBALIGN(4) { *actor_hit_spheres.o(.data) }
    .game_rodata_AEB40_data 0x80086C90 (INFO) : SUBALIGN(4) { *actor_spawning_and_shots.o(.data) }
    .game_rodata_B21B0_data 0x80087240 (INFO) : SUBALIGN(4) { *actor_animation_model.o(.data) }
    .game_rodata_B3020_data 0x80087290 (INFO) : SUBALIGN(4) { *path_node_search.o(.data) }
    .game_rodata_B4080_data 0x800872A0 (INFO) : SUBALIGN(4) { *path_racing_and_bots.o(.data) }
    .game_rodata_BC510_data 0x80087390 (INFO) : SUBALIGN(4) { *hud_gauges_timer_and_radar.o(.data) }
    .game_rodata_C2350_data 0x800873D0 (INFO) : SUBALIGN(4) { *sprite_drawing.o(.data) }
    .game_rodata_D5650_data 0x80088540 (INFO) : SUBALIGN(4) { *animation_joint_matrices.o(.data) }
    .game_rodata_DAE50_data 0x800885B0 (INFO) : SUBALIGN(4) { *random_and_approximate_length.o(.data) }
    .game_rodata_DAFA0_data 0x800885C0 (INFO) : SUBALIGN(4) { *event_script_interpreter.o(.data) }
    .game_rodata_DBA60_data 0x800886E0 (INFO) : SUBALIGN(4) { *windmill_camera_and_death_drips.o(.data) }
    .game_rodata_pipeexplode_data 0x80088700 (INFO) : SUBALIGN(4) { *pipeexplode.o(.data) }
    .game_rodata_E3C90_data 0x80088710 (INFO) : SUBALIGN(4) { *camera_update_barn_inside.o(.data) }
    .game_rodata_E8090_data 0x80088750 (INFO) : SUBALIGN(4) { *heavy_footstep.o(.data) }
    .game_rodata_F2820_data 0x80088760 (INFO) : SUBALIGN(4) { *tether_lines.o(.data) }
    .game_rodata_F3270_data 0x800887D0 (INFO) : SUBALIGN(4) { *actor_mark_8_and_drips_4.o(.data) }
    .game_rodata_F3BA0_data 0x800887E0 (INFO) : SUBALIGN(4) { *actor_mark_9_and_drips_5.o(.data) }
    .game_rodata_F4D20_data 0x800887F0 (INFO) : SUBALIGN(4) { *cog_land_gears.o(.data) }
    .game_rodata_F52B0_data 0x80088800 (INFO) : SUBALIGN(4) { *camera_update_dino_arena.o(.data) }
    .game_rodata_F5800_data 0x80088810 (INFO) : SUBALIGN(4) { *dino_arena_texture_swings.o(.data) }
    .game_rodata_F5D80_data 0x80088820 (INFO) : SUBALIGN(4) { *impact_ring_and_stomp.o(.data) }
    .game_rodata_FA360_data 0x80088870 (INFO) : SUBALIGN(4) { *fading_beam_and_arena_particles.o(.data) }
    .game_rodata_FC9E0_data 0x80088890 (INFO) : SUBALIGN(4) { *poo_boss_and_cutscene_markers.o(.data) }
    .game_rodata_FD1D0_data 0x800888A0 (INFO) : SUBALIGN(4) { *captions.o(.data) }
    .game_rodata_FDD70_data 0x800888C0 (INFO) : SUBALIGN(4) { *camera_update_u_bend.o(.data) }
    .game_rodata_104AE0_data 0x80088900 (INFO) : SUBALIGN(4) { *multiplayer_volcano_race.o(.data) }
    .game_rodata_108320_data 0x80088910 (INFO) : SUBALIGN(4) { *cutscene_rings.o(.data) }
    .game_rodata_10B7D0_data 0x80088950 (INFO) : SUBALIGN(4) { *canyon_rocket_and_objects.o(.data) }
    .game_rodata_10C170_data 0x80088960 (INFO) : SUBALIGN(4) { *explosion_aftermath.o(.data) }
    .game_rodata_10ED10_data 0x80088990 (INFO) : SUBALIGN(4) { *camera_update_outside_molehole.o(.data) }
    .game_rodata_10EF60_data 0x800889E0 (INFO) : SUBALIGN(4) { *shot_tracer.o(.data) }
    .game_rodata_112F90_data 0x80088A00 (INFO) : SUBALIGN(4) { *molehole_tracers.o(.data) }
    .game_rodata_1136E0_data 0x80088A10 (INFO) : SUBALIGN(4) { *tracer_beam_vertices_and_impact.o(.data) }
    .game_rodata_113D60_data 0x80088A20 (INFO) : SUBALIGN(4) { *tracer_streams_and_blasts.o(.data) }
    .game_rodata_118670_data 0x80088A90 (INFO) : SUBALIGN(4) { *camera_update_tank_factory.o(.data) }
    .game_rodata_1188E0_data 0x80088AA0 (INFO) : SUBALIGN(4) { *tank_factory_shot_tests.o(.data) }
    .game_rodata_1199D0_data 0x80088AD0 (INFO) : SUBALIGN(4) { *green_vapor_and_actor_tint.o(.data) }
    .game_rodata_11D830_data 0x80088B00 (INFO) : SUBALIGN(4) { *lightning_beam_and_actor_glow.o(.data) }
    .game_rodata_121A20_data 0x80088B20 (INFO) : SUBALIGN(4) { *drifting_models.o(.data) }
    .game_rodata_122650_data 0x80088B40 (INFO) : SUBALIGN(4) { *horror_intro_drift_requests.o(.data) }
    .game_rodata_126BD0_data 0x80088B50 (INFO) : SUBALIGN(4) { *damage_release_and_cutscene_gun.o(.data) }
    .game_rodata_127060_data 0x80088B60 (INFO) : SUBALIGN(4) { *twin_jets_zone_lights_and_million_display.o(.data) }
    .game_rodata_12B250_data 0x80088B80 (INFO) : SUBALIGN(4) { *gun_slot_3.o(.data) }
    .game_rodata_12B7D0_data 0x80088B90 (INFO) : SUBALIGN(4) { *gun_slot_2.o(.data) }
    .game_rodata_12BD10_data 0x80088BA0 (INFO) : SUBALIGN(4) { *gun_slot_5.o(.data) }
    .game_rodata_12CCF0_data 0x80088BB0 (INFO) : SUBALIGN(4) { *shotgun.o(.data) }
    .game_rodata_12D7F0_data 0x80088BC0 (INFO) : SUBALIGN(4) { *multiplayer_heist.o(.data) }
    .game_rodata_130240_data 0x80088BD0 (INFO) : SUBALIGN(4) { *muzzle_flash_geometry.o(.data) }
    .game_rodata_133190_data 0x80088BE0 (INFO) : SUBALIGN(4) { *electric_arcs.o(.data) }
    .game_rodata_135D00_data 0x80088C50 (INFO) : SUBALIGN(4) { *swinging_lamp.o(.data) }
    .game_rodata_1368C0_data 0x80088C60 (INFO) : SUBALIGN(4) { *line_emitters_and_twin_smoke.o(.data) }
    .game_rodata_13AE20_data 0x800890C0 (INFO) : SUBALIGN(4) { *ground_shadows.o(.data) }
    .game_rodata_13BB20_data 0x80089120 (INFO) : SUBALIGN(4) { *ground_queries_and_spatial_tree.o(.data) }
    .game_rodata_13D350_data 0x80089130 (INFO) : SUBALIGN(4) { *sky_render.o(.data) }
    .game_rodata_13F9D0_data 0x80089200 (INFO) : SUBALIGN(4) { *placed_object_update_and_draw.o(.data) }
    .game_rodata_14F8F0_data 0x800894C0 (INFO) : SUBALIGN(4) { *camera_swim_and_follow.o(.data) }
    .game_rodata_camera_camera_data 0x800894E0 (INFO) : SUBALIGN(4) { *camera_camera.o(.data) }
    .game_rodata_155C90_data 0x800894F0 (INFO) : SUBALIGN(4) { *camera_angle_offsets.o(.data) }
    .game_rodata_156160_data 0x80089520 (INFO) : SUBALIGN(4) { *camera_commands.o(.data) }
    .game_rodata_156D70_data 0x80089550 (INFO) : SUBALIGN(4) { *camera_fixed_point.o(.data) }
    .game_rodata_1570E0_data 0x80089560 (INFO) : SUBALIGN(4) { *camera_free_and_menu.o(.data) }
    .game_rodata_157840_data 0x80089590 (INFO) : SUBALIGN(4) { *camera_obstacle_scan.o(.data) }
    .game_rodata_15D6E0_data 0x80089670 (INFO) : SUBALIGN(4) { *level_camera_updates.o(.data) }
    .game_rodata_15D730_data 0x80089700 (INFO) : SUBALIGN(4) { *sprite_effects.o(.data) }
    .game_rodata_15F680_data 0x800898B0 (INFO) : SUBALIGN(4) { *model_effects.o(.data) }
    .game_rodata_blood_data 0x80089A20 (INFO) : SUBALIGN(4) { *blood.o(.data) }
    .game_rodata_168A90_data 0x80089BC0 (INFO) : SUBALIGN(4) { *mesh_effects.o(.data) }
    .game_rodata_169510_data 0x80089C70 (INFO) : SUBALIGN(4) { *quad_and_beam_effects.o(.data) }
    .game_rodata_16DC80_data 0x80089F90 (INFO) : SUBALIGN(4) { *flare_beams.o(.data) }
    .game_rodata_16EE20_data 0x8008A080 (INFO) : SUBALIGN(4) { *ground_effects_and_render_helpers.o(.data) }
    .game_rodata_174BF0_data 0x8008A1D0 (INFO) : SUBALIGN(4) { *trail_effects.o(.data) }
    .game_rodata_175250_data 0x8008A3E0 (INFO) : SUBALIGN(4) { *trail_motion.o(.data) }
    .game_rodata_1765E0_data 0x8008A470 (INFO) : SUBALIGN(4) { *timed_effects.o(.data) }
    .game_rodata_1797A0_data 0x8008AA00 (INFO) : SUBALIGN(4) { *arc_point_callbacks.o(.data) }
    .game_rodata_179F30_data 0x8008AA70 (INFO) : SUBALIGN(4) { *actor_start_effects.o(.data) }
    .game_rodata_17CAF0_data 0x8008AC60 (INFO) : SUBALIGN(4) { *particle_spread_and_emission.o(.data) }
    .game_rodata_182140_data 0x8008AC70 (INFO) : SUBALIGN(4) { *screen_effects.o(.data) }
    .game_rodata_182C30_data 0x8008AD30 (INFO) : SUBALIGN(4) { *action_markers.o(.data) }
    .game_rodata_183640_data 0x8008AD40 (INFO) : SUBALIGN(4) { *line_effects_and_sparking_walls.o(.data) }
    .game_rodata_1844C0_data 0x8008AD60 (INFO) : SUBALIGN(4) { *model_animation_effects.o(.data) }
    .game_rodata_1861B0_data 0x8008AFD0 (INFO) : SUBALIGN(4) { *actor_state_effect_update.o(.data) }
    .game_rodata_1865D0_data 0x8008B040 (INFO) : SUBALIGN(4) { *actor_water_state_and_bubbles.o(.data) }
    .game_rodata_188F90_data 0x8008B050 (INFO) : SUBALIGN(4) { *flat_quad_update.o(.data) }
    .game_rodata_1897A0_data 0x8008B080 (INFO) : SUBALIGN(4) { *colored_trails.o(.data) }
    .game_rodata_18A8F0_data 0x8008B090 (INFO) : SUBALIGN(4) { *lights_and_zone_actions.o(.data) }
    .game_rodata_colourframebuffer_data 0x8008B0D0 (INFO) : SUBALIGN(4) { *colourframebuffer.o(.data) }
    .game_rodata_light_data 0x8008B0F0 (INFO) : SUBALIGN(4) { *light.o(.data) }
    .game_rodata_191C30_data 0x8008B390 (INFO) : SUBALIGN(4) { *camera_shake_effect.o(.data) }
    .game_rodata_193430_data 0x8008B3A0 (INFO) : SUBALIGN(4) { *expanding_quads.o(.data) }
    .game_rodata_193E50_data 0x8008B3E0 (INFO) : SUBALIGN(4) { *triple_strips.o(.data) }
    .game_rodata_1944C0_data 0x8008B480 (INFO) : SUBALIGN(4) { *effect_dispatch_and_lifetime.o(.data) }
    .game_rodata_19A8B0_data 0x8008CB70 (INFO) : SUBALIGN(4) { *particle_emitters_and_sprites.o(.data) }
    .game_rodata_19EDA0_data 0x8008CC20 (INFO) : SUBALIGN(4) { *particle_rings_and_actor_bursts.o(.data) }
    .game_rodata_19F150_data 0x8008CC30 (INFO) : SUBALIGN(4) { *ground_decals.o(.data) }
    .game_rodata_1A0790_data 0x8008CC70 (INFO) : SUBALIGN(4) { *level_fog.o(.data) }
    .game_rodata_1A1E50_data 0x8008CD00 (INFO) : SUBALIGN(4) { *level_scenery_callbacks.o(.data) }
    .game_rodata_1A7490_data 0x8008CD90 (INFO) : SUBALIGN(4) { *tumbling_strips.o(.data) }
    .game_rodata_1A89B0_data 0x8008CEB0 (INFO) : SUBALIGN(4) { *ground_sprite_rendering.o(.data) }
    .game_rodata_1AB530_data 0x8008CFF0 (INFO) : SUBALIGN(4) { *flare_sprites.o(.data) }
    .game_rodata_1AC2F0_data 0x8008D010 (INFO) : SUBALIGN(4) { *fades_flashes_and_wipes.o(.data) }
    .game_rodata_1AFC80_data 0x8008D050 (INFO) : SUBALIGN(4) { *wave_surface_motion.o(.data) }
    .game_rodata_1B0740_data 0x8008D0B0 (INFO) : SUBALIGN(4) { *creature_flock_models.o(.data) }
    .game_rodata_1B1600_data 0x8008D3E0 (INFO) : SUBALIGN(4) { *projected_shadows.o(.data) }
    .game_rodata_1B4A90_data 0x8008D4F0 (INFO) : SUBALIGN(4) { *radial_spikes.o(.data) }
    .game_rodata_1B5CC0_data 0x8008D580 (INFO) : SUBALIGN(4) { *motion_trails.o(.data) }
    .game_rodata_1B74A0_data 0x8008D5A0 (INFO) : SUBALIGN(4) { *flare_beam_joint_attachment.o(.data) }
    .game_rodata_1B7870_data 0x8008D5B0 (INFO) : SUBALIGN(4) { *display_list_debris.o(.data) }
    .game_rodata_1B7EC0_data 0x8008D5C0 (INFO) : SUBALIGN(4) { *effect_queue.o(.data) }
    .game_rodata_1B9F30_data 0x8008D5D0 (INFO) : SUBALIGN(4) { *moving_puff.o(.data) }
    .game_rodata_1BA670_data 0x8008D5E0 (INFO) : SUBALIGN(4) { *joint_emitter_presets.o(.data) }
    .game_rodata_1BC650_data 0x8008D630 (INFO) : SUBALIGN(4) { *character_fire.o(.data) }
    .game_rodata_1BFCB0_data 0x8008F840 (INFO) : SUBALIGN(4) { *actor_surface_effect.o(.data) }
    .game_rodata_characterflamethrower_data 0x8008F870 (INFO) : SUBALIGN(4) { *characterflamethrower.o(.data) }
    .game_rodata_1CDEC0_data 0x8008F8D0 (INFO) : SUBALIGN(4) { *ground_bits_ring.o(.data) }
    .game_rodata_1CE2F0_data 0x8008F8E0 (INFO) : SUBALIGN(4) { *sparks_and_particle_streams.o(.data) }
    .game_rodata_1D2480_data 0x8008F900 (INFO) : SUBALIGN(4) { *framebuffer_pulse.o(.data) }
    .game_rodata_1D4E00_data 0x8008F910 (INFO) : SUBALIGN(4) { *lightning_bolts.o(.data) }
    .game_rodata_1D5FD0_data 0x8008F970 (INFO) : SUBALIGN(4) { *scatter_effect.o(.data) }
    .game_rodata_1DEF60_data 0x8008FAD0 (INFO) : SUBALIGN(4) { *joint_dust_pair.o(.data) }
    .game_rodata_holtenrope_data 0x8008FAF0 (INFO) : SUBALIGN(4) { *holtenrope.o(.data) }
    .game_rodata_1E26F0_data 0x8008FB80 (INFO) : SUBALIGN(4) { *actor_pair_strand.o(.data) }
    .game_rodata_1E37D0_data 0x8008FB90 (INFO) : SUBALIGN(4) { *projectile_and_linked_trails.o(.data) }
    .game_rodata_1E73B0_data 0x8008FBA0 (INFO) : SUBALIGN(4) { *vehicle_and_projectile_effects.o(.data) }
    .game_rodata_1EC390_data 0x8008FBC0 (INFO) : SUBALIGN(4) { *life_pickup_and_lives_display.o(.data) }
    .game_rodata_1EF500_data 0x8008FBD0 (INFO) : SUBALIGN(4) { *bullet_motion_and_hits.o(.data) }
    .game_rodata_effects_sight_data 0x8008FC10 (INFO) : SUBALIGN(4) { *effects_sight.o(.data) }
    .game_rodata_1FC830_data 0x8008FC30 (INFO) : SUBALIGN(4) { *joint_strands_and_ground_tracks.o(.data) }
    .game_rodata_1FFF60_data 0x8008FC40 (INFO) : SUBALIGN(4) { *particle_lists.o(.data) }
    .game_rodata_200930_data 0x8008FC70 (INFO) : SUBALIGN(4) { *gunfire_and_explosion_effects.o(.data) }
    .game_rodata_204660_data 0x8008FCA0 (INFO) : SUBALIGN(4) { *follow_trails.o(.data) }
    .game_rodata_205C90_data 0x8008FCC0 (INFO) : SUBALIGN(4) { *rumble_effects.o(.data) }
    .game_rodata_2062D0_data 0x8008FCD0 (INFO) : SUBALIGN(4) { *liquid_effects.o(.data) }
    .game_rodata_20B0D0_data 0x8008FEF0 (INFO) : SUBALIGN(4) { *menu_and_match_flow.o(.data) }
    .game_rodata_215960_data 0x8008FFC0 (INFO) : SUBALIGN(4) { *menu_and_hud_draw.o(.data) }
    /* Unit-owned initialized data: docs/evidence/data-layout/game_185560_data.md. */
    .game_rodata_185560_data 0x8008ADD0 (INFO) : SUBALIGN(4) { *display_list_effects.o(.data) }
    /* Float literals of completed units, formerly read through extern symbols:
       docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_3c3d0 0x80096220 (INFO) : SUBALIGN(4) { *level_init_bronto_cavern.o(.rodata) }
    .game_rodata_3f4d0 0x80096530 (INFO) : SUBALIGN(4) { *zone_smoke_vent.o(.rodata) }
    .game_rodata_3f560 0x80096540 (INFO) : SUBALIGN(4) { *switched_light_and_body_drip.o(.rodata) }
    .game_rodata_44c40 0x800968C0 (INFO) : SUBALIGN(4) { *task_and_zone_setup.o(.rodata) }
    /* ROM-verified constant: docs/evidence/data-layout/game_45b80_float_constant.md. */
    .game_rodata_45b80 0x800968D0 (INFO) : SUBALIGN(4) { *game_main_loop.o(.rodata) }
    .game_rodata_63a20 0x80097D80 (INFO) : SUBALIGN(4) { *slingshot_bands.o(.rodata) }
    .game_rodata_75810 0x80098DD0 (INFO) : SUBALIGN(4) { *clamped_inverse_trig.o(.rodata) }
    .game_rodata_75950 0x80098DE0 (INFO) : SUBALIGN(4) { *math_atan2.o(.rodata) }
    .game_rodata_76710 0x80099080 (INFO) : SUBALIGN(4) { *collision_triangle_bounds.o(.rodata) }
    .game_rodata_770f0 0x80099090 (INFO) : SUBALIGN(4) { *quaternion_math.o(.rodata) }
    .game_rodata_7f710 0x8009933C (INFO) : SUBALIGN(4) { *player_lift_and_actor_motion.o(.rodata) }
    .game_rodata_7fa40 0x80099344 (INFO) : SUBALIGN(4) { *actor_scripted_movement.o(.rodata) }
    /* Switch tables and constants: docs/evidence/data-layout/game_80b80_rodata.md. */
    .game_rodata_80b80 0x80099368 (INFO) : SUBALIGN(4) { *actor_death_and_projectiles.o(.rodata) }
    .game_rodata_bc430 0x8009DC80 (INFO) : SUBALIGN(4) { *vector_rotate_about_point.o(.rodata) }
    .game_rodata_d0960 0x8009F674 (INFO) : SUBALIGN(4) { *zone_cylinder_intersection.o(.rodata) }
    /* Constants of the maintained assembly files, each in its file's own .rodata:
       docs/evidence/boundaries/game/game_maintained_assembly.md. */
    .game_rodata_d0f20 0x8009F680 (INFO) : SUBALIGN(4) { *collision_surfaces.o(.rodata) }
    .game_rodata_d2570 0x8009F690 (INFO) : SUBALIGN(4) { *visibility_triangle_filter.o(.rodata) }
    .game_rodata_d36c0 0x8009F6A0 (INFO) : SUBALIGN(4) { *view_box_and_visibility.o(.rodata) }
    .game_rodata_d52a0 0x8009F6B0 (INFO) : SUBALIGN(4) { *matrix_rotate_fixed.o(.rodata) }
    .game_rodata_d5500 0x8009F6C0 (INFO) : SUBALIGN(4) { *matrix_rotate.o(.rodata) }
    .game_rodata_d5650 0x8009F6D0 (INFO) : SUBALIGN(4) { *animation_joint_matrices.o(.rodata) }
    .game_rodata_d7980 0x8009F6E0 (INFO) : SUBALIGN(4) { *collision_box_and_triangle_tests.o(.rodata) }
    .game_rodata_d86a0 0x8009F6F0 (INFO) : SUBALIGN(4) { *actor_triangle_push_and_ledge.o(.rodata) }
    .game_rodata_dac30 0x8009F710 (INFO) : SUBALIGN(4) { *math_sin_cos.o(.rodata) }
    .game_rodata_dae50 0x8009F740 (INFO) : SUBALIGN(4) { *random_and_approximate_length.o(.rodata) }
    .game_rodata_df260 0x8009F8D0 (INFO) : SUBALIGN(4) { *grayscale_from_green.o(.rodata) }
    .game_rodata_df930 0x8009F900 (INFO) : SUBALIGN(4) { *haybot_ground_effects.o(.rodata) }
    .game_rodata_e2880 0x8009FC20 (INFO) : SUBALIGN(4) { *actor_electric_shock.o(.rodata) }
    /* Tables and literals: docs/evidence/data-layout/game_rodata_tables.md. */
    .game_rodata_e2e00 0x8009FC60 (INFO) : SUBALIGN(4) { *spark_trail_bursts.o(.rodata) }
    .game_rodata_e7380 0x8009FE10 (INFO) : SUBALIGN(4) { *wall_mark_and_spray.o(.rodata) }
    .game_rodata_e7de0 0x8009FE60 (INFO) : SUBALIGN(4) { *hay_covered_haybot_ground.o(.rodata) }
    .game_rodata_e8090 0x8009FE70 (INFO) : SUBALIGN(4) { *heavy_footstep.o(.rodata) }
    .game_rodata_e8710 0x8009FE7C (INFO) : SUBALIGN(4) { *heavy_footstep_dust.o(.rodata) }
    .game_rodata_ebd00 0x800A00B0 (INFO) : SUBALIGN(4) { *camera_update_bull_paddock.o(.rodata) }
    .game_rodata_ebe60 0x800A00C0 (INFO) : SUBALIGN(4) { *bugger_lugs_ground_decal.o(.rodata) }
    .game_rodata_ec0e0 0x800A00D0 (INFO) : SUBALIGN(4) { *cow_ground_decal.o(.rodata) }
    .game_rodata_ede60 0x800A01C0 (INFO) : SUBALIGN(4) { *ground_sprite_emitter.o(.rodata) }
    .game_rodata_f4890 0x800A04B0 (INFO) : SUBALIGN(4) { *attachment_light_brightness.o(.rodata) }
    .game_rodata_f4b20 0x800A04C0 (INFO) : SUBALIGN(4) { *spark_alpha_and_model_identity.o(.rodata) }
    .game_rodata_f4d20 0x800A04D0 (INFO) : SUBALIGN(4) { *cog_land_gears.o(.rodata) }
    .game_rodata_f5be0 0x800A04F0 (INFO) : SUBALIGN(4) { *attachment_throw_sprite.o(.rodata) }
    .game_rodata_fa240 0x800A0700 (INFO) : SUBALIGN(4) { *dust_color_by_z.o(.rodata) }
    .game_rodata_fc4f0 0x800A0838 (INFO) : SUBALIGN(4) { *event_angle_offset.o(.rodata) }
    .game_rodata_fd110 0x800A0878 (INFO) : SUBALIGN(4) { *cutscene_marker_particle.o(.rodata) }
    .game_rodata_fe340 0x800A0890 (INFO) : SUBALIGN(4) { *u_bend_and_split_spray.o(.rodata) }
    .game_rodata_fe850_0 0x800A08B0 (INFO) : SUBALIGN(4) { *split_half_and_raptor_nest.o(.rodata.fe850_0) }
    .game_rodata_fe850_c 0x800A08C0 (INFO) : SUBALIGN(4) { *split_half_and_raptor_nest.o(.rodata.fe850_c) }
    .game_rodata_fe9e0 0x800A08D0 (INFO) : SUBALIGN(4) { *camera_update_volcano_race.o(.rodata) }
    .game_rodata_feff0 0x800A08E0 (INFO) : SUBALIGN(4) { *red_flicker_and_rock_solid_camera.o(.rodata) }
    .game_rodata_1045d0 0x800A0AE0 (INFO) : SUBALIGN(4) { *particle_explosions.o(.rodata) }
    /* Actor follow literals: docs/evidence/data-layout/game_104ae0_float_constants.md. */
    .game_rodata_104ae0 0x800A0AF0 (INFO) : SUBALIGN(4) { *multiplayer_volcano_race.o(.rodata) }
    .game_rodata_105760 0x800A0B10 (INFO) : SUBALIGN(4) { *boiler_room_and_attachment_tiles.o(.rodata) }
    .game_rodata_105a40 0x800A0B18 (INFO) : SUBALIGN(4) { *joint_angle_scorch_and_lighting.o(.rodata) }
    .game_rodata_105d90 0x800A0B30 (INFO) : SUBALIGN(4) { *big_big_guy_ground_effects.o(.rodata) }
    .game_rodata_108ae0 0x800A0BF0 (INFO) : SUBALIGN(4) { *cutscene_track_ring.o(.rodata) }
    .game_rodata_108e90 0x800A0C00 (INFO) : SUBALIGN(4) { *cutscene_flame_jet.o(.rodata) }
    .game_rodata_10b7d0 0x800A0D00 (INFO) : SUBALIGN(4) { *canyon_rocket_and_objects.o(.rodata) }
    .game_rodata_10ccd0 0x800A0F60 (INFO) : SUBALIGN(4) { *camera_update_harbour.o(.rodata) }
    /* One pair of constants and three literals: docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_10d080 0x800A0FA0 (INFO) : SUBALIGN(4) { *harbour_draw_and_yaw.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1104d0_float_constants.md. */
    .game_rodata_1104d0 0x800A1030 (INFO) : SUBALIGN(4) { *ground_fire_sweep.o(.rodata) }
    .game_rodata_1114c0 0x800A1050 (INFO) : SUBALIGN(4) { *bullet_end_and_beam_growth.o(.rodata) }
    .game_rodata_117490 0x800A1410 (INFO) : SUBALIGN(4) { *cutscene_bubble_spray.o(.rodata) }
    .game_rodata_117fc0 0x800A1460 (INFO) : SUBALIGN(4) { *moving_ground_light_emitter.o(.rodata) }
    .game_rodata_118400 0x800A1470 (INFO) : SUBALIGN(4) { *shc_soldier_ground_decal.o(.rodata) }
    .game_rodata_118670 0x800A1480 (INFO) : SUBALIGN(4) { *camera_update_tank_factory.o(.rodata) }
    .game_rodata_11f5a0 0x800A191C (INFO) : SUBALIGN(4) { *level_update_warboss.o(.rodata) }
    .game_rodata_120860 0x800A1970 (INFO) : SUBALIGN(4) { *haunted_house_visibility.o(.rodata) }
    .game_rodata_120950 0x800A1980 (INFO) : SUBALIGN(4) { *flying_carrier.o(.rodata) }
    .game_rodata_131a90 0x800A2370 (INFO) : SUBALIGN(4) { *sprite_hooks_and_surface_height.o(.rodata) }
    .game_rodata_137de0 0x800A26A0 (INFO) : SUBALIGN(4) { *cutscene_frontend_image.o(.rodata) }
    .game_rodata_137ed0 0x800A26B0 (INFO) : SUBALIGN(4) { *frontend_clock.o(.rodata) }
    .game_rodata_138520 0x800A2C20 (INFO) : SUBALIGN(4) { *view_projection.o(.rodata) }
    .game_rodata_1435c0 0x800A2FA8 (INFO) : SUBALIGN(4) { *placed_object_scroll_and_bob.o(.rodata) }
    .game_rodata_143de0 0x800A2FD4 (INFO) : SUBALIGN(4) { *placed_object_target_motion.o(.rodata) }
    .game_rodata_14c3f0 0x800A3378 (INFO) : SUBALIGN(4) { *placed_object_follow_and_sink.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_14f130 0x800A3440 (INFO) : SUBALIGN(4) { *camera_behind_actor.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_193430 0x800A6C80 (INFO) : SUBALIGN(4) { *expanding_quads.o(.rodata) }
    /* Model groups, literals, and twelve setter and seven selector targets:
     * docs/evidence/data-layout/game_b21b0_jump_table.md. */
    .game_rodata_b21b0 0x8009D920 (INFO) : SUBALIGN(4) { *actor_animation_model.o(.rodata) }
    .game_rodata_b2220_0 0x8009D960 (INFO) : SUBALIGN(4) { *respawn_points_and_stats.o(.rodata.b2220_0) }
    .game_rodata_b2220_8 0x8009D970 (INFO) : SUBALIGN(4) { *respawn_points_and_stats.o(.rodata.b2220_8) }
    .game_rodata_b2220_38 0x8009D9A0 (INFO) : SUBALIGN(4) { *respawn_points_and_stats.o(.rodata.b2220_38) }
    /* Data-only files: docs/evidence/data-layout/game_data_files.md. */
    .game_rodata_data_800A19E0 0x800A19E0 (INFO) : SUBALIGN(4) { *game_data_800A19E0.o(.rodata) }
    .game_rodata_data_80084300_data 0x80084300 (INFO) : SUBALIGN(4) { *game_data_80084300.o(.data) }
    /* Literals: docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_7fc10 0x80099348 (INFO) : SUBALIGN(4) { *actor_flight_motion.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_14f580_0 0x800A3460 (INFO) : SUBALIGN(4) { *camera_follow_and_face.o(.rodata.14f580_0) }
    .game_rodata_14f580_4 0x800A3470 (INFO) : SUBALIGN(4) { *camera_follow_and_face.o(.rodata.14f580_4) }
    /* Literals: docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_e8c10_0 0x8009FE90 (INFO) : SUBALIGN(4) { *shed_pieces_and_edge_trails.o(.rodata.e8c10_0) }
    .game_rodata_e8c10_ac 0x8009FFD0 (INFO) : SUBALIGN(4) { *shed_pieces_and_edge_trails.o(.rodata.e8c10_ac) }
    /* Literals: docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_f8590 0x800A05E0 (INFO) : SUBALIGN(4) { *buga_ground_effects.o(.rodata) }
    .game_rodata_effects_sfx_w1_bee_cavern_0 0x800A0000 (INFO) : SUBALIGN(4) { *effects_sfx_w1_bee_cavern.o(.rodata.effects_sfx_w1_bee_cavern_0) }
    .game_rodata_effects_sfx_w1_bee_cavern_8 0x800A0068 (INFO) : SUBALIGN(4) { *effects_sfx_w1_bee_cavern.o(.rodata.effects_sfx_w1_bee_cavern_8) }
    .game_rodata_14f8f0_0 0x800A3480 (INFO) : SUBALIGN(4) { *camera_swim_and_follow.o(.rodata.14f8f0_0) }
    .game_rodata_14f8f0_1c 0x800A34A0 (INFO) : SUBALIGN(4) { *camera_swim_and_follow.o(.rodata.14f8f0_1c) }
    .game_rodata_15a840 0x800A36E0 (INFO) : SUBALIGN(4) { *camera_button_orbit.o(.rodata) }
    .game_rodata_15b200 0x800A3710 (INFO) : SUBALIGN(4) { *camera_line_motion.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_15b5f0 0x800A3720 (INFO) : SUBALIGN(4) { *camera_height.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_15b960 0x800A3730 (INFO) : SUBALIGN(4) { *camera_close_view.o(.rodata) }
    .game_rodata_176a00 0x800A5780 (INFO) : SUBALIGN(4) { *flame_effects.o(.rodata) }
    .game_rodata_177480 0x800A5794 (INFO) : SUBALIGN(4) { *upright_beam_motion.o(.rodata) }
    .game_rodata_197c20 0x800A6CD0 (INFO) : SUBALIGN(4) { *text_box_creation.o(.rodata) }
    .game_rodata_19eab0 0x800A6FC0 (INFO) : SUBALIGN(4) { *placed_object_edge_particles.o(.rodata) }
    .game_rodata_1a1b40 0x800A7160 (INFO) : SUBALIGN(4) { *actor_ground_puff.o(.rodata) }
    .game_rodata_1a7490 0x800A7220 (INFO) : SUBALIGN(4) { *tumbling_strips.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1a89b0_float_constants.md. */
    .game_rodata_1a89b0 0x800A7240 (INFO) : SUBALIGN(4) { *ground_sprite_rendering.o(.rodata) }
    .game_rodata_1b6db0 0x800A73A0 (INFO) : SUBALIGN(4) { *spray_emitter.o(.rodata) }
    .game_rodata_1b74a0 0x800A73C0 (INFO) : SUBALIGN(4) { *flare_beam_joint_attachment.o(.rodata) }
    .game_rodata_1c02a0 0x800A8194 (INFO) : SUBALIGN(4) { *actor_dust_events.o(.rodata) }
    .game_rodata_1c0840 0x800A81B0 (INFO) : SUBALIGN(4) { *drip_sprites.o(.rodata) }
    .game_rodata_1d0600 0x800A8D3C (INFO) : SUBALIGN(4) { *particle_stream_burst.o(.rodata) }
    .game_rodata_1d4140 0x800A8DB0 (INFO) : SUBALIGN(4) { *actor_debris_explosion.o(.rodata) }
    .game_rodata_1d43b0 0x800A8DC0 (INFO) : SUBALIGN(4) { *explosion_debris.o(.rodata) }
    .game_rodata_1d5fd0 0x800A8F50 (INFO) : SUBALIGN(4) { *scatter_effect.o(.rodata) }
    .game_rodata_1d6570 0x800A8F58 (INFO) : SUBALIGN(4) { *scatter_quads_and_beams.o(.rodata) }
    /* ROM-verified constants: docs/evidence/data-layout/game_1d9f10_line_constants.md. */
    .game_rodata_1d9f10 0x800A9270 (INFO) : SUBALIGN(4) { *climb_rope_and_rider.o(.rodata) }
    .game_rodata_1dbb60 0x800A9D70 (INFO) : SUBALIGN(4) { *actor_splash_profile_1.o(.rodata) }
    .game_rodata_1dbc60 0x800A9D80 (INFO) : SUBALIGN(4) { *actor_impact_drip.o(.rodata) }
    .game_rodata_1e30a0 0x800AA430 (INFO) : SUBALIGN(4) { *pulsing_model_2.o(.rodata) }
    .game_rodata_1e67c0 0x800AA568 (INFO) : SUBALIGN(4) { *swinging_beam_lamp_matrix.o(.rodata) }
    .game_rodata_1e6b10 0x800AA56C (INFO) : SUBALIGN(4) { *swinging_beam_lamp_ramp.o(.rodata) }
    .game_rodata_1ebfd0 0x800AA8E0 (INFO) : SUBALIGN(4) { *life_pickup_update.o(.rodata) }
    .game_rodata_1fbed0 0x800AB008 (INFO) : SUBALIGN(4) { *beam_height_and_trail_creation.o(.rodata) }
    .game_rodata_1fc0c0 0x800AB00C (INFO) : SUBALIGN(4) { *ribbon_trail_sample.o(.rodata) }
    /* Asset size table: docs/evidence/data-layout/game_rodata_tables.md. */
    .game_rodata_305D0 0x80091D20 (INFO) : SUBALIGN(4) { *level_model_and_collision.o(.rodata) }
    /* Model and collision-sphere tables, literals: docs/evidence/data-layout/game_rodata_tables.md. */
    .game_rodata_AE1D0 0x8009BD30 (INFO) : SUBALIGN(4) { *actor_hit_spheres.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_44a90 0x800968B0 (INFO) : SUBALIGN(4) { *hud_reset.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_75fc0 0x80099020 (INFO) : SUBALIGN(4) { *vector_math.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_ab760 0x8009B8A0 (INFO) : SUBALIGN(4) { *actor_expressions.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_ddb60 0x8009F810 (INFO) : SUBALIGN(4) { *actor_thrown_pieces.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_e3900 0x8009FCCC (INFO) : SUBALIGN(4) { *arc_stream_light_and_shot_effects.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_e5e90 0x8009FDB0 (INFO) : SUBALIGN(4) { *model_0d_debris_hits.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_fbbf0 0x800A0810 (INFO) : SUBALIGN(4) { *rideable_actor.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_extern_float_literals.md. */
    .game_rodata_fc410 0x800A0830 (INFO) : SUBALIGN(4) { *level_update_inside_safe.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_103be0 0x800A0ACC (INFO) : SUBALIGN(4) { *volcano_race_burst.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_119370 0x800A1500 (INFO) : SUBALIGN(4) { *scattered_bullet.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_123fb0 0x800A1B80 (INFO) : SUBALIGN(4) { *camera_update_bank.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_129ee0 0x800A1EE0 (INFO) : SUBALIGN(4) { *event_27_zone_burst.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_12a460 0x800A1F30 (INFO) : SUBALIGN(4) { *sound_cooldowns_and_strike_beam.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_12b250 0x800A1F70 (INFO) : SUBALIGN(4) { *gun_slot_3.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_12fdd0 0x800A2340 (INFO) : SUBALIGN(4) { *bullet_hole_and_muzzle_flash.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_130b40 0x800A2350 (INFO) : SUBALIGN(4) { *war_update_and_hit_fragments.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_15f680 0x800A3860 (INFO) : SUBALIGN(4) { *model_effects.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_168a90 0x800A49C0 (INFO) : SUBALIGN(4) { *mesh_effects.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_185560 0x800A6070 (INFO) : SUBALIGN(4) { *display_list_effects.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_1861b0 0x800A6200 (INFO) : SUBALIGN(4) { *actor_state_effect_update.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_colourframebuffer 0x800A6540 (INFO) : SUBALIGN(4) { *colourframebuffer.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_1bdc20 0x800A8010 (INFO) : SUBALIGN(4) { *body_drips.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_1cdec0 0x800A8D10 (INFO) : SUBALIGN(4) { *ground_bits_ring.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_1d4e00 0x800A8DE0 (INFO) : SUBALIGN(4) { *lightning_bolts.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_1dc980 0x800A9DF0 (INFO) : SUBALIGN(4) { *actor_blood_row.o(.rodata) }
    /* Tables and literals: docs/evidence/data-layout/game_rodata_tables.md. */
    .game_rodata_1dca70 0x800AA0F0 (INFO) : SUBALIGN(4) { *dinosaur_ground_effects.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_1df510 0x800AA320 (INFO) : SUBALIGN(4) { *reins.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_1ebd00 0x800AA8B0 (INFO) : SUBALIGN(4) { *life_pickup_create.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_203e20 0x800AB250 (INFO) : SUBALIGN(4) { *sway_pickup_and_money_effects.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_204310 0x800AB278 (INFO) : SUBALIGN(4) { *money_display.o(.rodata) }
    /* Literals: docs/evidence/data-layout/game_rodata_complete_pools.md. */
    .game_rodata_204660 0x800AB280 (INFO) : SUBALIGN(4) { *follow_trails.o(.rodata) }
    /* Dependency lists and names: docs/evidence/data-layout/game_rodata_tables.md. */
    .game_rodata_C9EC0 0x8009E470 (INFO) : SUBALIGN(4) { *chapter_tasks.o(.rodata) }
    /* Resource descriptors (ruling of 2026-12-23): docs/evidence/data-layout/game_unit_data.md. */
    .game_rodata_C9EC0_data 0x80087430 (INFO) : SUBALIGN(4) { *chapter_tasks.o(.data) }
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
    .game_rodata_6A3D0 0x80098860 (INFO) : SUBALIGN(4) { *model_resources.o(.rodata) }
    /* The unit's whole .rodata: 17 object indices. */
    .game_rodata_1227F0 0x800A1AB0 (INFO) : SUBALIGN(4) { *cutscene_tripwire_flags.o(.rodata) }
    /* The unit's whole .rodata: sprite sizes of two lens flare kinds. */
    .game_rodata_1AB530 0x800A7250 (INFO) : SUBALIGN(4) { *flare_sprites.o(.rodata) }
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
    .game_rodata_1CA420 0x800A8B80 (INFO) : SUBALIGN(4) { *joint_trails.o(.rodata) }
    /* The unit's whole .rodata: the settings of two emitter kinds. */
    .game_rodata_1897A0 0x800A64A0 (INFO) : SUBALIGN(4) { *colored_trails.o(.rodata) }
    /* The unit's whole .rodata: 20 point set resource ids and one effect kind. */
    .game_rodata_1FFF60 0x800AB140 (INFO) : SUBALIGN(4) { *particle_lists.o(.rodata) }
    /* The unit's whole .rodata: two copies of a pair of effect kinds. */
    .game_rodata_182140 0x800A6030 (INFO) : SUBALIGN(4) { *screen_effects.o(.rodata) }
    /* The unit's whole .rodata: one effect kind. */
    .game_rodata_1D2480 0x800A8D70 (INFO) : SUBALIGN(4) { *framebuffer_pulse.o(.rodata) }
    /* The unit's whole .rodata: the ends of five hanging lines. */
    .game_rodata_3CE80 0x80096320 (INFO) : SUBALIGN(4) { *level_init_cog_land.o(.rodata) }
    /* The unit's whole .rodata: the ends of six hanging lines. */
    .game_rodata_3D5C0 0x800963A0 (INFO) : SUBALIGN(4) { *level_init_poo_cabin.o(.rodata) }
    /* The unit's whole .rodata: the ends of one hanging line. */
    .game_rodata_3DC30 0x80096430 (INFO) : SUBALIGN(4) { *level_init_warboss_canyon_and_machine_gun_nest.o(.rodata) }
    /* The unit's whole .rodata: five colour ramp lengths and four ramps. */
    .game_rodata_48B10 0x80096920 (INFO) : SUBALIGN(4) { *actor_vertex_colors.o(.rodata) }
    /* The unit's whole .rodata: three strings of the task list. */
    .game_rodata_6CEA0 0x80098930 (INFO) : SUBALIGN(4) { *task_list.o(.rodata) }
    /* The unit's whole .rodata: a cycle of five values. */
    .game_rodata_AD6B0 0x8009BD10 (INFO) : SUBALIGN(4) { *lip_sync.o(.rodata) }
    /* The unit's whole .rodata: one trail preset. */
    .game_rodata_E1280 0x8009FBF0 (INFO) : SUBALIGN(4) { *pipe_stream.o(.rodata) }
    /* One end fixed (ruling 2026-12-12): the actor update callback tables. docs/evidence/data-layout/game_unit_data.md. */
    .game_rodata_77BE0_data 0x80086000 (INFO) : SUBALIGN(4) { *actor_and_player_updates.o(.data) }
    /* One end fixed (ruling 2026-12-12): sixteen rows of sounds. docs/evidence/data-layout/game_unit_data.md. */
    .game_rodata_143DE0_data 0x80089260 (INFO) : SUBALIGN(4) { *placed_object_target_motion.o(.data) }
    /* One end fixed (ruling 2026-12-12): one sound id. docs/evidence/data-layout/game_unit_data.md. */
    .game_rodata_E6A10_data 0x80088740 (INFO) : SUBALIGN(4) { *beam_quad_and_debris_callbacks.o(.data) }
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
    /* Data-only file, original file unknown: the menu variables and tables before menu_and_match_flow's .data. docs/evidence/data-layout/game_data_files.md. */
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
ASSERT(SIZEOF(.game_rodata_50d80) == 0x3B4, "cutscene_events constant and switch table extent changed")
ASSERT(SIZEOF(.game_rodata_58f80) == 0x160, "actor_draw_and_pose .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_aeb40_0) == 0x4,
       "actor_spawning_and_shots literals at 8009CBE0 extent changed")
ASSERT(SIZEOF(.game_rodata_aeb40_4) == 0x44, "actor_spawning_and_shots func_15081E78 table at 8009CBE4 extent changed")
ASSERT(SIZEOF(.game_rodata_aeb40_48) == 0x4, "actor_spawning_and_shots func_15081E78 literal at 8009CC28 extent changed")
ASSERT(SIZEOF(.game_rodata_aeb40_4c) == 0x10,
       "actor_spawning_and_shots literals at 8009CC30 extent changed")
ASSERT(SIZEOF(.game_rodata_aeb40_5c) == 0x114, "actor_spawning_and_shots table at 8009CC40 extent changed")
ASSERT(SIZEOF(.game_rodata_aeb40_170) == 0x78, "actor_spawning_and_shots table at 8009CD54 extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_4) == 0xC, "path_racing_and_bots race_entry_update float literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_10) == 0x10, "path_racing_and_bots race_entry_update double and float literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_20) == 0x20, "path_racing_and_bots race_entry_find_nearest_in_direction to race_camera_update_path literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_0) == 0x4, "path_racing_and_bots bot_table_update format string extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_40) == 0x20, "path_racing_and_bots table at 8009DA24 extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_60) == 0x18, "path_racing_and_bots func_15089F9C literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_78) == 0x4, "path_racing_and_bots bots_find_danger_exits literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_7c) == 0x8, "path_racing_and_bots bot_choose_target literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_84) == 0x4, "path_racing_and_bots bot_update_sight literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_88) == 0x24, "path_racing_and_bots bot_aim_at_target and bot_update_fire literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_ac) == 0x4, "path_racing_and_bots match_items_update literal extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_b0) == 0xFC, "path_racing_and_bots table at 8009DA94 extent changed")
ASSERT(SIZEOF(.game_rodata_b4080_1ac) == 0xE4, "path_racing_and_bots table at 8009DB90 extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_0) == 0x18,
       "ground_effects_and_render_helpers tables at 800A5200 extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_18) == 0x1A4,
       "ground_effects_and_render_helpers tables at 800A5480 extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_41c) == 0x8,
       "ground_effects_and_render_helpers literals at 800A5624 extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_1bc) == 0xB4, "ground_effects_and_render_helpers table at 800A5218 extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_270) == 0x164, "ground_effects_and_render_helpers table at 800A52CC extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_3d4) == 0x40, "ground_effects_and_render_helpers table at 800A5430 extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_414) == 0x8,
       "ground_effects_and_render_helpers literals at 800A5470 extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_424) == 0x18, "ground_effects_and_render_helpers table at 800A562C extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_43c) == 0x4,
       "ground_effects_and_render_helpers literals at 800A5644 extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_440) == 0x14, "ground_effects_and_render_helpers table at 800A5648 extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_454) == 0x38, "ground_effects_and_render_helpers table at 800A565C extent changed")
ASSERT(SIZEOF(.game_rodata_16ee20_48c) == 0x38,
       "ground_effects_and_render_helpers literals at 800A5694 extent changed")
ASSERT(SIZEOF(.game_rodata_1c1150) == 0x4FC, "actor_impact_effects table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_49be0) == 0x1C, "level_change_request table extent changed")
ASSERT(SIZEOF(.game_rodata_cd860) == 0x4C, "event_zone table extent changed")
ASSERT(SIZEOF(.game_rodata_cde80) == 0xD4, "zone_triggers .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_bc510) == 0x204, "hud_gauges_timer_and_radar table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_c1d70) == 0x4, "vertex_slots_and_texture_rotation literal extent changed")
ASSERT(SIZEOF(.game_rodata_1ec390) == 0x4C, "life_pickup_and_lives_display .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_179f30) == 0x5C0, "actor_start_effects table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_5d2c0) == 0xC2C, "actor_attachments table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1bf090) == 0x130, "actor_liquid_stream table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_61950) == 0x20,
       "actor_joint_adjustments external rodata extent changed")
ASSERT(SIZEOF(.game_rodata_61d10) == 0x24, "model_joint_offsets display literal extent changed")
ASSERT(SIZEOF(.game_rodata_623d0) == 0x8, "actor_reflections surface literal extent changed")
ASSERT(SIZEOF(.game_rodata_6d800) == 0x14C, "display_list_checker switch table extent changed")
ASSERT(SIZEOF(.game_rodata_6ea90) == 0xD4,
       "text_layout_and_draw glyph rodata extent changed")
ASSERT(SIZEOF(.game_rodata_1dc720) == 0x18,
       "bite_drips external rodata extent changed")
ASSERT(SIZEOF(.game_rodata_1e34c0) == 0x10, "pulsing_model_3 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1e2490) == 0x18,
       "grab_drips external rodata extent changed")
ASSERT(SIZEOF(.game_rodata_1e2180) == 0x10,
       "profile_drips external rodata extent changed")
ASSERT(SIZEOF(.game_rodata_1e26f0) == 0x2C, "actor_pair_strand table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_75c90) == 0x220,
       "asin_lookup table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_70200) == 0xD8,
       "hud_layouts_and_ring_buffer external rodata extent changed")
ASSERT(SIZEOF(.game_rodata_1ba670) == 0x4C, "joint_emitter_presets table extent changed")
ASSERT(SIZEOF(.game_rodata_11f780) == 0x24, "experiment_ground_sparks vector and table extent changed")
ASSERT(SIZEOF(.game_rodata_2d540) == 0x14, "level_music_and_views table extent changed")
ASSERT(SIZEOF(.game_rodata_11ff10) == 0x20, "haunted_house_and_target_rings table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_121a20) == 0xBC, "drifting_models table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_15d730) == 0x64, "sprite_effects table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_15bd90) == 0xA4, "camera_zones literal and table extent changed")
ASSERT(SIZEOF(.game_rodata_e4070) == 0x28, "barn_overlay table extent changed")
ASSERT(SIZEOF(.game_rodata_e3c90) == 0x8, "camera_update_barn_inside camera literal extent changed")
ASSERT(SIZEOF(.game_rodata_1bfcb0) == 0x14, "actor_surface_effect table extent changed")
ASSERT(SIZEOF(.game_rodata_1bfdd0) == 0x14, "actor_feet_and_side_dust emitter literal extent changed")
ASSERT(SIZEOF(.game_rodata_1c0b10) == 0x4C, "joint_pieces_and_blood_spray smoke packet literal extent changed")
ASSERT(SIZEOF(.game_rodata_12dab0) == 0x38, "actor_beam_create func_15100600 literal extent changed")
ASSERT(SIZEOF(.game_rodata_12e540) == 0x4, "actor_beam_vertices_and_release func_151019C4 literal extent changed")
ASSERT(SIZEOF(.game_rodata_12f400) == 0xB4, "actor_beam_presets .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_ca630) == 0x224, "event_effect table extent changed")

ASSERT(SIZEOF(.game_rodata_a9820) == 0x1EC, "actor_size actor_get_size table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_a9d90) == 0x20C, "player_death_and_respawn table extent changed")

ASSERT(SIZEOF(.game_rodata_10bc70) == 0x8, "canyon_zone_beam .rodata extent changed")

ASSERT(SIZEOF(.game_rodata_122b60) == 0x70, "attachment_tiles_smoke_and_beam table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_209b50) == 0x44, "smoke_vent_emitter .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_1e73b0) == 0x2A4, "vehicle_and_projectile_effects .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_11c2b0) == 0x234, "lightning_beam table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_11d830_0) == 0x28, "lightning_beam_and_actor_glow tables at 800A18C0 extent changed")
ASSERT(SIZEOF(.game_rodata_11d830_28) == 0x80, "lightning_beam_and_actor_glow actor_fire_side_bullet to func_150F16DC literal extent changed")
ASSERT(SIZEOF(.game_rodata_11d830_a8) == 0x34, "lightning_beam_and_actor_glow func_150F1A00 to func_150F1D10 literal extent changed")

ASSERT(SIZEOF(.game_rodata_1bc650) == 0x4A0, "character_fire .rodata extent changed")

ASSERT(SIZEOF(.game_rodata_1483e0) == 0x194, "placed_object_mesh_and_sway table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_144c70) == 0x194, "placed_object_doors_and_vertices func_15117F3C jump table extent changed")
ASSERT(SIZEOF(.game_rodata_147470) == 0x10, "placed_object_health_pickup constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_147c70) == 0x8, "placed_object_texture_deformation literal extent changed")

ASSERT(SIZEOF(.game_rodata_61490) == 0x9C, "actor_joint_commands table extent changed")
ASSERT(SIZEOF(.game_rodata_b3020) == 0x14, "path_node_search range literal extent changed")
ASSERT(SIZEOF(.game_rodata_10c170) == 0x1F4, "explosion_aftermath table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_cb3d0) == 0xC8, "event_match_and_spring table extent changed")
ASSERT(SIZEOF(.game_rodata_cbbe0) == 0x1C, "event_music table extent changed")
ASSERT(SIZEOF(.game_rodata_cbdb0) == 0x90, "event_placed_object table extent changed")
ASSERT(SIZEOF(.game_rodata_cc4a0) == 0x14, "event_sound switch table extent changed")
ASSERT(SIZEOF(.game_rodata_ccd00) == 0xB0, "event_task string and switch table extent changed")
ASSERT(SIZEOF(.game_rodata_c3e20) == 0x80, "camera_point_views table extent changed")
ASSERT(SIZEOF(.game_rodata_c4dc0) == 0x4F0, "event_actor command switch table and constant extent changed")

ASSERT(SIZEOF(.game_rodata_981e0_0) == 0x204,
       "actor_animation_events tables at 80099A30 extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_204) == 0x18,
       "actor_animation_events literals at 80099C34 extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_21c) == 0x44, "actor_animation_events thrown_object_create first table extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_260) == 0x8, "actor_animation_events thrown_object_create literal extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_268) == 0x40, "actor_animation_events thrown_object_create second table extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_2a8) == 0x10, "actor_animation_events actor_event_throw_object leading literal extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_2b8) == 0x48, "actor_animation_events actor_event_throw_object table extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_300) == 0x24,
       "actor_animation_events literals at 80099D30 extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_324) == 0x38, "actor_animation_events actor_event_ground_effect table extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_35c) == 0x1C4,
       "actor_animation_events literals at 80099D8C extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_520) == 0x18, "actor_animation_events animation_end_play_follow_up first table extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_538) == 0x12C, "actor_animation_events animation_end_play_follow_up second table extent changed")
ASSERT(SIZEOF(.game_rodata_981e0_664) == 0x80,
       "actor_animation_events literals at 8009A094 extent changed")

ASSERT(SIZEOF(.game_rodata_entrypoint) == 0x14, "entrypoint table extent changed")
ASSERT(SIZEOF(.game_rodata_2df70) == 0xA0, "level_geometry sky_init_level table extent changed")
__game_rodata_2df70_payload_size = 0x9C;
ASSERT(SIZEOF(.game_rodata_30e90) == 0x8, "placed_object_loading literal extent changed")
ASSERT(SIZEOF(.game_rodata_32740) == 0x14, "camera_setup constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_33990) == 0x28, "save_slots_and_settings table extent changed")
ASSERT(SIZEOF(.game_rodata_34f20) == 0xB4, "level_start table extent changed")
ASSERT(SIZEOF(.game_rodata_357f0) == 0x30, "zone_sampling func_15008340 literal extent changed")
__game_rodata_357f0_payload_size = 0x24;

ASSERT(SIZEOF(.game_rodata_c98f0) == 0x30, "event_cutscene table extent changed")

ASSERT(SIZEOF(.game_rodata_3ba70) == 0x50, "level_effect_defaults table extent changed")
ASSERT(SIZEOF(.game_rodata_3c740) == 0xCC, "level_init_dog_fish descriptor literal extent changed")
ASSERT(SIZEOF(.game_rodata_39750) == 0xD4, "zone_model_and_sprite_spawns table and literal pool extent changed")

ASSERT(SIZEOF(.game_rodata_20b0d0) == 0x520, "menu_and_match_flow table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_215960) == 0x7C, "menu_and_hud_draw table and literal extent changed")

ASSERT(SIZEOF(.game_rodata_138b40) == 0x8C, "level_draw table extent changed")

ASSERT(SIZEOF(.game_rodata_10e510) == 0x48, "placed_object_smoke table and literal extent changed")

ASSERT(SIZEOF(.game_rodata_109220) == 0xB4, "liquid_stream_update table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_10a350) == 0x4, "liquid_stream_draw literal extent changed")
ASSERT(SIZEOF(.game_rodata_db750) == 0x10, "model_sway_and_beam_billboard literal extent changed")
ASSERT(SIZEOF(.game_rodata_dba60) == 0x28, "windmill_camera_and_death_drips table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_eb020) == 0x4, "actor_aim_mount literal extent changed")
ASSERT(SIZEOF(.game_rodata_108320) == 0x10, "cutscene_rings constant pool extent changed")

ASSERT(SIZEOF(.game_rodata_ec420) == 0xB4, "bronto_cavern_and_impact_debris table and literal extent changed")

ASSERT(SIZEOF(.game_rodata_90840) == 0x364, "player_aim_and_actions table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_173d40) == 0x84, "conker_ground_effects .rodata extent changed")

/* Burst velocity literals own one word; remaining input bytes are zero alignment. */
ASSERT(SIZEOF(.game_rodata_f3270) == 0x34, "actor_mark_8_and_drips_4 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_f3ba0) == 0x34, "actor_mark_9_and_drips_5 .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_1d6e80) == 0xA4, "actor_splashes_and_wakes table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d8de0) == 0xC, "actor_liquid_spray particle speed literal extent changed")
ASSERT(SIZEOF(.game_rodata_1fbb80) == 0x18, "ground_beam_emitter rain emitter literal extent changed")
ASSERT(SIZEOF(.game_rodata_1fc5d0) == 0xC, "ribbon_trail_wave func_151CF120 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1fc830) == 0x88, "joint_strands_and_ground_tracks .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_1fea80) == 0x8, "ground_track_strips func_151D15D0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1ff760) == 0x90, "model_44_death_burst table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_188440) == 0x4C, "camera_water_effects literal extent changed")
ASSERT(SIZEOF(.game_rodata_1b8b60) == 0x10, "fragment_burst literal extent changed")
ASSERT(SIZEOF(.game_rodata_e4ff0) == 0x74, "model_0d_death_burst table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_e6a10) == 0x30, "beam_quad_and_debris_callbacks literal extent changed")
__game_rodata_e6a10_payload_size = 0x30;
ASSERT(SIZEOF(.game_rodata_1cbe20) == 0x1C, "cutscene_track_effects .rodata extent changed")

ASSERT(SIZEOF(.game_rodata_f15d0) == 0xA4, "actor_fuse_effect table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_f21d0) == 0xC, "spin_wave_and_dog_fish_quads wave literal extent changed")
ASSERT(SIZEOF(.game_rodata_f2820) == 0x4, "tether_lines trail width literal extent changed")
ASSERT(SIZEOF(.game_rodata_12c1e0) == 0xE0, "carried_gun table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1dd500) == 0x1E0, "bite_blood_and_splatter table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1def60) == 0x1C, "joint_dust_pair literal extent changed")
ASSERT(SIZEOF(.game_rodata_71820) == 0x2C, "collision_queries_and_triggers look-at literal extent changed")
ASSERT(SIZEOF(.game_rodata_2062d0) == 0x1D8, "liquid_effects table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_360a0) == 0x18, "spray_emitter_diameter descriptor literal extent changed")
ASSERT(SIZEOF(.game_rodata_36680) == 0x7C, "zone_lights_and_ground_sprites table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_113d60) == 0x258, "tracer_streams_and_blasts table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_fd1d0) == 0xC, "captions prompt literal extent changed")
ASSERT(SIZEOF(.game_rodata_1a20a0) == 0x4C, "creature_flock_members table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1a48c0) == 0x14, "vertex_effects vertex effect literal extent changed")
ASSERT(SIZEOF(.game_rodata_1a5440) == 0x4, "swarm_members func_15178268 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1a5c00) == 0x4, "swarm_control swarm_update literal extent changed")
ASSERT(SIZEOF(.game_rodata_1199d0) == 0x20, "green_vapor_and_actor_tint smoke literal extent changed")
ASSERT(SIZEOF(.game_rodata_11a680) == 0x60, "tank_controls_and_immune_states trajectory and camera-aim literal extent changed")
ASSERT(SIZEOF(.game_rodata_1570e0) == 0x30, "camera_free_and_menu func_15129C30 literal extent changed")
ASSERT(SIZEOF(.game_rodata_157840) == 0x4C, "camera_obstacle_scan .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_159940) == 0x3C, "camera_view_animation camera orbit literal extent changed")
ASSERT(SIZEOF(.game_rodata_15aba0) == 0x20, "camera_shake envelope wave literal extent changed")
ASSERT(SIZEOF(.game_rodata_1f3780) == 0x124, "twin_gun table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_155c90) == 0x20, "camera_angle_offsets camera blend literal extent changed")
ASSERT(SIZEOF(.game_rodata_13d350) == 0x1A8, "sky_render table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_139410) == 0x4, "level_texture_orbit func_1510C8A8 literal extent changed")
ASSERT(SIZEOF(.game_rodata_13ae20) == 0x28, "ground_shadows func_1510DA84 literal extent changed")
ASSERT(SIZEOF(.game_rodata_13bb20) == 0x50, "ground_queries_and_spatial_tree surface height literal extent changed")
ASSERT(SIZEOF(.game_rodata_13f9d0_0) == 0x8,
       "placed_object_update_and_draw func_15112520 literal extent changed")
ASSERT(SIZEOF(.game_rodata_13f9d0_8) == 0x4,
       "placed_object_update_and_draw func_1511473C literal extent changed")
ASSERT(SIZEOF(.game_rodata_142560) == 0x28, "placed_object_spin_and_drop table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_142a70) == 0x10, "placed_object_platform_tilt mover and heading literal extent changed")
ASSERT(SIZEOF(.game_rodata_143870) == 0x24, "placed_object_spinner func_1511650C literal extent changed")
ASSERT(SIZEOF(.game_rodata_1ed0f0) == 0x98, "rockets_and_explosions table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1eb6c0) == 0x14, "twin_jet_sparks_and_glow .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_135d00) == 0x38, "swinging_lamp billboard literal extent changed")
ASSERT(SIZEOF(.game_rodata_1368c0) == 0x1E8, "line_emitters_and_twin_smoke table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_eeb70) == 0x14, "texture_10_arc_trail motion literal extent changed")
ASSERT(SIZEOF(.game_rodata_476d0) == 0x28, "view_render_setup view literal extent changed")
ASSERT(SIZEOF(.game_rodata_487d0) == 0x10, "view_light_direction camera literal extent changed")
ASSERT(SIZEOF(.game_rodata_ddf10) == 0x38, "transport_spray table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_e35c0) == 0x10, "electric_ring effect literal extent changed")
ASSERT(SIZEOF(.game_rodata_fc5f0) == 0x18, "actor_body_drops particle literal extent changed")
ASSERT(SIZEOF(.game_rodata_ee710) == 0x14, "heavy_step_effect footstep dust literal extent changed")
ASSERT(SIZEOF(.game_rodata_fc9e0) == 0x18, "poo_boss_and_cutscene_markers burst spawn literal extent changed")
ASSERT(SIZEOF(.game_rodata_1a6360) == 0x1C, "rain table extent changed")
ASSERT(SIZEOF(.game_rodata_1a7260) == 0xC, "creature_flock_sway index table extent changed")
ASSERT(SIZEOF(.game_rodata_ffba0) == 0x28, "beam_fan colour table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_100810) == 0x6C, "attachment_trail table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1028f0) == 0x9C, "ground_spray_and_fragments table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_105fc0) == 0xA0, "aimed_stream .rodata extent changed")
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
ASSERT(SIZEOF(.game_rodata_e7970) == 0x2C, "actor_debris_burst particle literal extent changed")
ASSERT(SIZEOF(.game_rodata_1cc440) == 0x24, "wake_trails .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_177b50) == 0xE4, "flame_lava_and_rising_beams .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_17caf0) == 0x50, "particle_spread_and_emission table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_183640) == 0x14, "line_effects_and_sparking_walls constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_1865d0) == 0x7C, "actor_water_state_and_bubbles .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_1ef500) == 0xB8, "bullet_motion_and_hits table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_19f150) == 0x18C, "ground_decals table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_19a8b0) == 0x88, "particle_emitters_and_sprites table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_19e040) == 0x130,
       "placed_object_breakup table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_eee70) == 0x20, "rock_ground_effects constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_ef410_0) == 0x64, "cutscene_sprays_and_projectile_effects literals at 800A0230 extent changed")
ASSERT(SIZEOF(.game_rodata_ef410_64) == 0x78, "cutscene_sprays_and_projectile_effects literals at 800A02A0 extent changed")
ASSERT(SIZEOF(.game_rodata_ef410_dc) == 0x1C, "cutscene_sprays_and_projectile_effects literals at 800A0320 extent changed")
ASSERT(SIZEOF(.game_rodata_1ac2f0) == 0x64, "fades_flashes_and_wipes table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_14bc30_0) == 0x38, "placed_object_sound_and_slide func_1511E780 table extent changed")
ASSERT(SIZEOF(.game_rodata_14bc30_38) == 0x18, "placed_object_sound_and_slide func_1511E780 literal extent changed")
ASSERT(SIZEOF(.game_rodata_14bc30_50) == 0x8, "placed_object_sound_and_slide func_1511E780 double extent changed")
ASSERT(SIZEOF(.game_rodata_ac030) == 0x458, "player_idle table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_77be0) == 0xC4, "actor_and_player_updates table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_79f10) == 0x138,
       "player_movement_and_slopes player_update/func_150511E8/func_15051558/func_1505210C literal extent changed")
ASSERT(SIZEOF(.game_rodata_14d110) == 0x9C, "camera_aim camera turn literal extent changed")
ASSERT(SIZEOF(.game_rodata_14ee80_0) == 0x8,
       "camera_overview constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_14ee80_8) == 0x4,
       "camera_overview camera_turn_to_yaw literal extent changed")
ASSERT(SIZEOF(.game_rodata_1b5370) == 0xC, "light_pulse_tracks table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1b81d0) == 0x24,
       "falling_fragments particle literal extent changed")
ASSERT(SIZEOF(.game_rodata_fa360) == 0x98,
       "fading_beam_and_arena_particles drift literal extent changed")
ASSERT(SIZEOF(.game_rodata_fb060) == 0x34, "buga_ground_burst literal extent changed")
ASSERT(SIZEOF(.game_rodata_fb600) == 0x14, "actor_mosaic table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_123d40) == 0x10,
       "cutscene_actor_blood_spray spawn literal extent changed")
ASSERT(SIZEOF(.game_rodata_124260) == 0xC, "aim_marker .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_1dbd40) == 0x24,
       "impact_drip_trail emission literal extent changed")
ASSERT(SIZEOF(.game_rodata_1dc150) == 0x24, "actor_ground_splatter literal extent changed")
ASSERT(SIZEOF(.game_rodata_200930) == 0xD8, "gunfire_and_explosion_effects .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_12ccf0) == 0x6C, "shotgun table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_11d030) == 0x14,
       "lightning_beam_sparks_and_flare motion literal extent changed")
ASSERT(SIZEOF(.game_rodata_131f30) == 0x84, "electric_danger_zones table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_68c70) == 0x170, "actor_joint_chains table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_6b320) == 0xA0, "detached_parts table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_124920) == 0x38, "slow_bullet .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_125a50) == 0x5C, "impact_sparks_and_damage_stages actor_impact_white_sparks/damage_stages_advance literal extent changed")
ASSERT(SIZEOF(.game_rodata_127060_0) == 0x70,
       "twin_jets_zone_lights_and_million_display tables at 800A1CC0 extent changed")
ASSERT(SIZEOF(.game_rodata_127060_70) == 0x64,
       "twin_jets_zone_lights_and_million_display burst and transform literal extent changed")
ASSERT(SIZEOF(.game_rodata_128d70) == 0x110, "actor_gunfire table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_f44d0) == 0x18,
       "mist_sprays literal extent changed")
ASSERT(SIZEOF(.game_rodata_f52b0) == 0x8,
       "camera_update_dino_arena literal extent changed")
ASSERT(SIZEOF(.game_rodata_f5d80) == 0xDC, "impact_ring_and_stomp table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1f2730) == 0x70, "attached_gun_and_stuffing table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1e9a30) == 0x54, "projectile_trails_and_twin_jets literal extent changed")
ASSERT(SIZEOF(.game_rodata_49d30) == 0x60, "cutscene_tracks .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_197f20) == 0x114, "text_boxes table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_40490) == 0x138, "zone_effect_setup table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_3df10) == 0x64, "level_init_lab spawn table and constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_3e890) == 0x68, "level_init_throne_room constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_3f820_0) == 0x4,
       "projection_footsteps_and_sparks effects_init_projection literal extent changed")
ASSERT(SIZEOF(.game_rodata_3f820_4) == 0x4,
       "projection_footsteps_and_sparks barn_arena_create_sparking_walls literal extent changed")
ASSERT(SIZEOF(.game_rodata_a28b0) == 0xF0, "actor_script_commands table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_dc6b0) == 0x74, "windmill_and_cutscene_effects table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_c2350) == 0x14, "sprite_drawing table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_12b7d0) == 0x48, "gun_slot_2 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_12bd10) == 0x50, "gun_slot_5 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_83300) == 0x278, "actor_movement_combat_and_animation table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d0840) == 0x18, "missile_smoke_and_exhaust missile_smoke_trail_update literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d2b10) == 0x20, "flame_emitter_and_column flame_emitter_update and flame_column_create literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d3ab0) == 0x10,
       "flame_column_update constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_1ce2f0) == 0x1C, "sparks_and_particle_streams .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_f9430) == 0xBC, "actor_ground_impact table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_64120) == 0x960, "actor_look_targets table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_20a290) == 0x18, "actor_kind_35_burst table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1fa770) == 0x110, "liquid_column table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_112f90) == 0x18,
       "molehole_tracers func_150E5AE0 literal extent changed")

ASSERT(SIZEOF(.game_rodata_1179b0) == 0x24,
       "cutscene_bubble_drip velocity literal extent changed")

ASSERT(SIZEOF(.game_rodata_169510) == 0x724, "quad_and_beam_effects table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_16dc80) == 0x30, "flare_beams corner colour table and flare_beam_build_vertices literal extent changed")
ASSERT(SIZEOF(.game_rodata_1b0740) == 0x74, "creature_flock_models table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1b1600) == 0x34, "projected_shadows shadow literal extent changed")

ASSERT(SIZEOF(.game_rodata_blood) == 0xD88, "effects/blood table and literal extent changed")

ASSERT(SIZEOF(.game_rodata_camera_camera) == 0x100, "camera_camera table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_18a8f0_0) == 0x8,
       "lights_and_zone_actions clamp literal extent changed")
ASSERT(SIZEOF(.game_rodata_18a8f0_8) == 0x8,
       "lights_and_zone_actions func_1515F850 and func_1515FC60 literal extent changed")

ASSERT(SIZEOF(.game_rodata_1b8f40) == 0x30, "actor_trail_emitters table extent changed")
ASSERT(SIZEOF(.game_rodata_1b9210) == 0x4, "actor_trail_emitter func_1518BD60 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1ba1d0) == 0x10, "lift_sprite_semicircle ring burst literal extent changed")


ASSERT(SIZEOF(.game_rodata_116d40) == 0x20, "explosion_burst constant pool extent changed")

ASSERT(SIZEOF(.game_rodata_10d7b0_0) == 0x30,
       "patch_drips_fade_and_flash tables at 800A0F70 extent changed")
ASSERT(SIZEOF(.game_rodata_10d7b0_30) == 0x24,
       "patch_drips_fade_and_flash literal extent changed")

ASSERT(SIZEOF(.game_rodata_1188e0) == 0x70, "tank_factory_shot_tests table and literal extent changed")

ASSERT(SIZEOF(.game_rodata_97aa0) == 0x1C, "projectile_effect_callbacks constant pool extent changed")

ASSERT(SIZEOF(.game_rodata_de5a0) == 0x30, "actor_special_movement constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_df2d0) == 0x20, "windmill_smoke_and_barn_camera scatter_smoke_vent_update literal extent changed")
ASSERT(SIZEOF(.game_rodata_pipeexplode) == 0x294, "pipeexplode table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_e0f60) == 0x24, "joint_25_impact table and literal extent changed")

ASSERT(SIZEOF(.game_rodata_133190) == 0x18, "electric_arcs .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_1355d0) == 0x18, "actor_smoke_column_burst table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_135780) == 0x18, "red_arc_emitter constant pool extent changed")

ASSERT(SIZEOF(.game_rodata_191c30) == 0x144, "camera_shake_effect constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_193130) == 0x4, "creature_flock_vertex_flap constant pool extent changed")
ASSERT(SIZEOF(.game_rodata_1944c0) == 0x8, "effect_dispatch_and_lifetime moving_effect_draw literal extent changed")
ASSERT(SIZEOF(.game_rodata_197120) == 0x1C, "fragment_splash_and_bounce constant pool extent changed")

ASSERT(SIZEOF(.game_rodata_1bb950) == 0x8, "joint_emitter_release_and_smoke func_1518E73C literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d4ac0) == 0xC, "trail_sparks_and_debris_expiry constant pool extent changed")

ASSERT(SIZEOF(.game_rodata_1e58b0) == 0x4C, "rocket_ribbon_and_smoke table and literal extent changed")

ASSERT(SIZEOF(.game_rodata_1e37d0) == 0x28, "projectile_and_linked_trails table and literal extent changed")

ASSERT(SIZEOF(.game_rodata_1e6260) == 0x88, "swinging_beam_lamp table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1e6b40) == 0x10, "radial_sprites literal extent changed")

ASSERT(SIZEOF(.game_rodata_1e9820) == 0x14, "blood_trail_red_sprite constant pool extent changed")

ASSERT(SIZEOF(.game_rodata_48fd0) == 0x3C, "controller_rumble_and_saves .rodata extent changed")

ASSERT(SIZEOF(.game_rodata_light) == 0x484, "light table and literal extent changed")

ASSERT(SIZEOF(.game_rodata_185560_data) == 0x200, "display_list_effects .data extent changed")
__game_rodata_185560_data_payload_size = 0x1FC;
ASSERT(SIZEOF(.game_rodata_305D0_data) == 0x20, "level_model_and_collision .data extent changed")
__game_rodata_305D0_data_payload_size = 0x14;
ASSERT(SIZEOF(.game_rodata_32F10_data) == 0x70, "level_camera_callbacks .data extent changed")
__game_rodata_32F10_data_payload_size = 0x6C;
ASSERT(SIZEOF(.game_rodata_33990_data) == 0x20, "save_slots_and_settings .data extent changed")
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
ASSERT(SIZEOF(.game_rodata_49D30_data) == 0x90, "cutscene_tracks .data extent changed")
__game_rodata_49D30_data_payload_size = 0x88;
ASSERT(SIZEOF(.game_rodata_50D20_data) == 0x10, "cutscene_spawn_binding .data extent changed")
__game_rodata_50D20_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_50D80_data) == 0x50, "cutscene_events .data extent changed")
__game_rodata_50D80_data_payload_size = 0x4C;
ASSERT(SIZEOF(.game_rodata_58F80_data) == 0x60, "actor_draw_and_pose .data extent changed")
__game_rodata_58F80_data_payload_size = 0x58;
ASSERT(SIZEOF(.game_rodata_5D2C0_data) == 0x70, "actor_attachments .data extent changed")
__game_rodata_5D2C0_data_payload_size = 0x64;
ASSERT(SIZEOF(.game_rodata_63A20_data) == 0x30, "slingshot_bands .data extent changed")
__game_rodata_63A20_data_payload_size = 0x30;
ASSERT(SIZEOF(.game_rodata_64120_data) == 0x90, "actor_look_targets .data extent changed")
__game_rodata_64120_data_payload_size = 0x8C;
ASSERT(SIZEOF(.game_rodata_6A3D0_data) == 0x20, "model_resources .data extent changed")
__game_rodata_6A3D0_data_payload_size = 0x14;
ASSERT(SIZEOF(.game_rodata_6B320_data) == 0x50, "detached_parts .data extent changed")
__game_rodata_6B320_data_payload_size = 0x48;
ASSERT(SIZEOF(.game_rodata_6CEA0_data) == 0x30, "task_list .data extent changed")
__game_rodata_6CEA0_data_payload_size = 0x24;
ASSERT(SIZEOF(.game_rodata_6D800_data) == 0x410, "display_list_checker .data extent changed")
__game_rodata_6D800_data_payload_size = 0x404;
ASSERT(SIZEOF(.game_rodata_6E770_data) == 0x1060, "font8x12 .data extent changed")
__game_rodata_6E770_data_payload_size = 0x1060;
ASSERT(SIZEOF(.game_rodata_6EA90_data) == 0x70, "text_layout_and_draw .data extent changed")
__game_rodata_6EA90_data_payload_size = 0x68;
ASSERT(SIZEOF(.game_rodata_70200_data) == 0x300, "hud_layouts_and_ring_buffer .data extent changed")
__game_rodata_70200_data_payload_size = 0x2F4;
ASSERT(SIZEOF(.game_rodata_71820_data) == 0x20, "collision_queries_and_triggers .data extent changed")
__game_rodata_71820_data_payload_size = 0x20;
ASSERT(SIZEOF(.game_rodata_75A90_data) == 0x110, "fixed_inverse_trig .data extent changed")
__game_rodata_75A90_data_payload_size = 0x108;
ASSERT(SIZEOF(.game_rodata_75FC0_data) == 0x20, "vector_math .data extent changed")
__game_rodata_75FC0_data_payload_size = 0x1C;
ASSERT(SIZEOF(.game_rodata_770F0_data) == 0x10, "quaternion_math .data extent changed")
__game_rodata_770F0_data_payload_size = 0xC;
ASSERT(SIZEOF(.game_rodata_83300_data) == 0x40, "actor_movement_combat_and_animation .data extent changed")
__game_rodata_83300_data_payload_size = 0x34;
ASSERT(SIZEOF(.game_rodata_90840_data) == 0x10, "player_aim_and_actions .data extent changed")
__game_rodata_90840_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_97F90_data) == 0x40, "projectile_effect_dispatch .data extent changed")
__game_rodata_97F90_data_payload_size = 0x3C;
ASSERT(SIZEOF(.game_rodata_981E0_data) == 0x5E0, "actor_animation_events .data extent changed")
__game_rodata_981E0_data_payload_size = 0x5D8;
ASSERT(SIZEOF(.game_rodata_A28B0_data) == 0x370, "actor_script_commands .data extent changed")
__game_rodata_A28B0_data_payload_size = 0x370;
ASSERT(SIZEOF(.game_rodata_A9D90_data) == 0x20, "player_death_and_respawn .data extent changed")
__game_rodata_A9D90_data_payload_size = 0x20;
ASSERT(SIZEOF(.game_rodata_AC030_data) == 0xC0, "player_idle .data extent changed")
__game_rodata_AC030_data_payload_size = 0xBC;
ASSERT(SIZEOF(.game_rodata_AE1D0_data) == 0x30, "actor_hit_spheres .data extent changed")
__game_rodata_AE1D0_data_payload_size = 0x30;
ASSERT(SIZEOF(.game_rodata_AEB40_data) == 0x5B0, "actor_spawning_and_shots .data extent changed")
__game_rodata_AEB40_data_payload_size = 0x5AC;
ASSERT(SIZEOF(.game_rodata_B21B0_data) == 0x20, "actor_animation_model whole .data section changed")
ASSERT(SIZEOF(.game_rodata_B3020_data) == 0x10, "path_node_search .data extent changed")
__game_rodata_B3020_data_payload_size = 0x10;
ASSERT(SIZEOF(.game_rodata_B4080_data) == 0xF0, "path_racing_and_bots .data extent changed")
__game_rodata_B4080_data_payload_size = 0xE4;
ASSERT(SIZEOF(.game_rodata_BC510_data) == 0x40, "hud_gauges_timer_and_radar .data extent changed")
__game_rodata_BC510_data_payload_size = 0x3C;
ASSERT(SIZEOF(.game_rodata_C2350_data) == 0x40, "sprite_drawing .data extent changed")
__game_rodata_C2350_data_payload_size = 0x40;
ASSERT(SIZEOF(.game_rodata_D5650_data) == 0x70, "animation_joint_matrices .data extent changed")
__game_rodata_D5650_data_payload_size = 0x6C;
ASSERT(SIZEOF(.game_rodata_DAE50_data) == 0x10, "random_and_approximate_length .data extent changed")
__game_rodata_DAE50_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_DAFA0_data) == 0x120, "event_script_interpreter .data extent changed")
__game_rodata_DAFA0_data_payload_size = 0x11C;
ASSERT(SIZEOF(.game_rodata_DBA60_data) == 0x10, "windmill_camera_and_death_drips .data extent changed")
__game_rodata_DBA60_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_pipeexplode_data) == 0x10, "pipeexplode .data extent changed")
__game_rodata_pipeexplode_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_E3C90_data) == 0x10, "camera_update_barn_inside .data extent changed")
__game_rodata_E3C90_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_E8090_data) == 0x10, "heavy_footstep .data extent changed")
__game_rodata_E8090_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_F2820_data) == 0x70, "tether_lines .data extent changed")
ASSERT(SIZEOF(.game_rodata_F3270_data) == 0x10, "actor_mark_8_and_drips_4 .data extent changed")
__game_rodata_F3270_data_payload_size = 0xC;
ASSERT(SIZEOF(.game_rodata_F3BA0_data) == 0x10, "actor_mark_9_and_drips_5 .data extent changed")
__game_rodata_F3BA0_data_payload_size = 0xC;
ASSERT(SIZEOF(.game_rodata_F4D20_data) == 0x10, "cog_land_gears .data extent changed")
__game_rodata_F4D20_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_F52B0_data) == 0x10, "camera_update_dino_arena .data extent changed")
__game_rodata_F52B0_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_F5800_data) == 0x10, "dino_arena_texture_swings .data extent changed")
__game_rodata_F5800_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_F5D80_data) == 0x50, "impact_ring_and_stomp .data extent changed")
__game_rodata_F5D80_data_payload_size = 0x48;
ASSERT(SIZEOF(.game_rodata_FA360_data) == 0x20, "fading_beam_and_arena_particles .data extent changed")
__game_rodata_FA360_data_payload_size = 0x18;
ASSERT(SIZEOF(.game_rodata_FC9E0_data) == 0x10, "poo_boss_and_cutscene_markers .data extent changed")
__game_rodata_FC9E0_data_payload_size = 0x10;
ASSERT(SIZEOF(.game_rodata_FD1D0_data) == 0x20, "captions .data extent changed")
__game_rodata_FD1D0_data_payload_size = 0x18;
ASSERT(SIZEOF(.game_rodata_FDD70_data) == 0x30, "camera_update_u_bend .data extent changed")
__game_rodata_FDD70_data_payload_size = 0x24;
ASSERT(SIZEOF(.game_rodata_104AE0_data) == 0x10, "multiplayer_volcano_race .data extent changed")
__game_rodata_104AE0_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_108320_data) == 0x40, "cutscene_rings .data extent changed")
__game_rodata_108320_data_payload_size = 0x3C;
ASSERT(SIZEOF(.game_rodata_10B7D0_data) == 0x10, "canyon_rocket_and_objects .data extent changed")
__game_rodata_10B7D0_data_payload_size = 0x10;
ASSERT(SIZEOF(.game_rodata_10C170_data) == 0x20, "explosion_aftermath .data extent changed")
__game_rodata_10C170_data_payload_size = 0x18;
ASSERT(SIZEOF(.game_rodata_10ED10_data) == 0x50, "camera_update_outside_molehole .data extent changed")
__game_rodata_10ED10_data_payload_size = 0x50;
ASSERT(SIZEOF(.game_rodata_10EF60_data) == 0x20, "shot_tracer .data extent changed")
__game_rodata_10EF60_data_payload_size = 0x20;
ASSERT(SIZEOF(.game_rodata_112F90_data) == 0x10, "molehole_tracers .data extent changed")
__game_rodata_112F90_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_1136E0_data) == 0x10, "tracer_beam_vertices_and_impact .data extent changed")
__game_rodata_1136E0_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_113D60_data) == 0x70, "tracer_streams_and_blasts .data extent changed")
__game_rodata_113D60_data_payload_size = 0x68;
ASSERT(SIZEOF(.game_rodata_118670_data) == 0x10, "camera_update_tank_factory .data extent changed")
__game_rodata_118670_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_1188E0_data) == 0x30, "tank_factory_shot_tests .data extent changed")
__game_rodata_1188E0_data_payload_size = 0x30;
ASSERT(SIZEOF(.game_rodata_1199D0_data) == 0x30, "green_vapor_and_actor_tint .data extent changed")
__game_rodata_1199D0_data_payload_size = 0x24;
ASSERT(SIZEOF(.game_rodata_11D830_data) == 0x10, "lightning_beam_and_actor_glow .data extent changed")
__game_rodata_11D830_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_121A20_data) == 0x20, "drifting_models .data extent changed")
__game_rodata_121A20_data_payload_size = 0x1C;
ASSERT(SIZEOF(.game_rodata_122650_data) == 0x10, "horror_intro_drift_requests .data extent changed")
__game_rodata_122650_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_126BD0_data) == 0x10, "damage_release_and_cutscene_gun .data extent changed")
__game_rodata_126BD0_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_127060_data) == 0x10, "twin_jets_zone_lights_and_million_display .data extent changed")
__game_rodata_127060_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_12B250_data) == 0x10, "gun_slot_3 .data extent changed")
__game_rodata_12B250_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_12B7D0_data) == 0x10, "gun_slot_2 .data extent changed")
__game_rodata_12B7D0_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_12BD10_data) == 0x10, "gun_slot_5 .data extent changed")
__game_rodata_12BD10_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_12CCF0_data) == 0x10, "shotgun .data extent changed")
__game_rodata_12CCF0_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_12D7F0_data) == 0x10, "multiplayer_heist .data extent changed")
__game_rodata_12D7F0_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_130240_data) == 0x10, "muzzle_flash_geometry .data extent changed")
__game_rodata_130240_data_payload_size = 0x10;
ASSERT(SIZEOF(.game_rodata_133190_data) == 0x70, "electric_arcs .data extent changed")
__game_rodata_133190_data_payload_size = 0x64;
ASSERT(SIZEOF(.game_rodata_135D00_data) == 0x10, "swinging_lamp .data extent changed")
__game_rodata_135D00_data_payload_size = 0x10;
ASSERT(SIZEOF(.game_rodata_1368C0_data) == 0x10, "line_emitters_and_twin_smoke .data extent changed")
__game_rodata_1368C0_data_payload_size = 0xC;
ASSERT(SIZEOF(.game_rodata_13AE20_data) == 0x60, "ground_shadows .data extent changed")
__game_rodata_13AE20_data_payload_size = 0x60;
ASSERT(SIZEOF(.game_rodata_13BB20_data) == 0x10, "ground_queries_and_spatial_tree .data extent changed")
__game_rodata_13BB20_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_13D350_data) == 0xD0, "sky_render .data extent changed")
__game_rodata_13D350_data_payload_size = 0xD0;
ASSERT(SIZEOF(.game_rodata_1570E0_data) == 0x30, "camera_free_and_menu .data extent changed")
ASSERT(SIZEOF(.game_rodata_157840_data) == 0x30, "camera_obstacle_scan .data extent changed")
__game_rodata_157840_data_payload_size = 0x24;
ASSERT(SIZEOF(.game_rodata_15D6E0_data) == 0x90, "level_camera_updates .data extent changed")
__game_rodata_15D6E0_data_payload_size = 0x90;
ASSERT(SIZEOF(.game_rodata_15D730_data) == 0x1B0, "sprite_effects .data extent changed")
__game_rodata_15D730_data_payload_size = 0x1A4;
ASSERT(SIZEOF(.game_rodata_15F680_data) == 0x170, "model_effects .data extent changed")
__game_rodata_15F680_data_payload_size = 0x16C;
ASSERT(SIZEOF(.game_rodata_blood_data) == 0x1A0, "blood .data extent changed")
__game_rodata_blood_data_payload_size = 0x19C;
ASSERT(SIZEOF(.game_rodata_168A90_data) == 0xB0, "mesh_effects .data extent changed")
__game_rodata_168A90_data_payload_size = 0xA4;
ASSERT(SIZEOF(.game_rodata_169510_data) == 0x320, "quad_and_beam_effects .data extent changed")
__game_rodata_169510_data_payload_size = 0x320;
ASSERT(SIZEOF(.game_rodata_16DC80_data) == 0xF0, "flare_beams .data extent changed")
__game_rodata_16DC80_data_payload_size = 0xEC;
ASSERT(SIZEOF(.game_rodata_16EE20_data) == 0x150, "ground_effects_and_render_helpers .data extent changed")
__game_rodata_16EE20_data_payload_size = 0x14C;
ASSERT(SIZEOF(.game_rodata_174BF0_data) == 0x210, "trail_effects .data extent changed")
__game_rodata_174BF0_data_payload_size = 0x208;
ASSERT(SIZEOF(.game_rodata_175250_data) == 0x90, "trail_motion .data extent changed")
__game_rodata_175250_data_payload_size = 0x84;
ASSERT(SIZEOF(.game_rodata_1765E0_data) == 0x590, "timed_effects .data extent changed")
__game_rodata_1765E0_data_payload_size = 0x590;
ASSERT(SIZEOF(.game_rodata_1797A0_data) == 0x70, "arc_point_callbacks .data extent changed")
__game_rodata_1797A0_data_payload_size = 0x68;
ASSERT(SIZEOF(.game_rodata_179F30_data) == 0x1F0, "actor_start_effects .data extent changed")
__game_rodata_179F30_data_payload_size = 0x1E8;
ASSERT(SIZEOF(.game_rodata_17CAF0_data) == 0x10, "particle_spread_and_emission .data extent changed")
__game_rodata_17CAF0_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_182140_data) == 0xC0, "screen_effects .data extent changed")
__game_rodata_182140_data_payload_size = 0xB8;
ASSERT(SIZEOF(.game_rodata_182C30_data) == 0x10, "action_markers .data extent changed")
__game_rodata_182C30_data_payload_size = 0x10;
ASSERT(SIZEOF(.game_rodata_183640_data) == 0x20, "line_effects_and_sparking_walls .data extent changed")
__game_rodata_183640_data_payload_size = 0x18;
ASSERT(SIZEOF(.game_rodata_1844C0_data) == 0x70, "model_animation_effects .data extent changed")
__game_rodata_1844C0_data_payload_size = 0x70;
ASSERT(SIZEOF(.game_rodata_1861B0_data) == 0x70, "actor_state_effect_update .data extent changed")
__game_rodata_1861B0_data_payload_size = 0x70;
ASSERT(SIZEOF(.game_rodata_1865D0_data) == 0x10, "actor_water_state_and_bubbles .data extent changed")
__game_rodata_1865D0_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_188F90_data) == 0x30, "flat_quad_update .data extent changed")
__game_rodata_188F90_data_payload_size = 0x30;
ASSERT(SIZEOF(.game_rodata_1897A0_data) == 0x10, "colored_trails .data extent changed")
__game_rodata_1897A0_data_payload_size = 0xC;
ASSERT(SIZEOF(.game_rodata_18A8F0_data) == 0x40, "lights_and_zone_actions .data extent changed")
__game_rodata_18A8F0_data_payload_size = 0x3C;
ASSERT(SIZEOF(.game_rodata_colourframebuffer_data) == 0x20, "colourframebuffer .data extent changed")
__game_rodata_colourframebuffer_data_payload_size = 0x20;
ASSERT(SIZEOF(.game_rodata_light_data) == 0x2A0, "light .data extent changed")
__game_rodata_light_data_payload_size = 0x294;
ASSERT(SIZEOF(.game_rodata_191C30_data) == 0x10, "camera_shake_effect .data extent changed")
__game_rodata_191C30_data_payload_size = 0xC;
ASSERT(SIZEOF(.game_rodata_193430_data) == 0x40, "expanding_quads .data extent changed")
__game_rodata_193430_data_payload_size = 0x38;
ASSERT(SIZEOF(.game_rodata_193E50_data) == 0xA0, "triple_strips .data extent changed")
__game_rodata_193E50_data_payload_size = 0x98;
ASSERT(SIZEOF(.game_rodata_1944C0_data) == 0x16F0, "effect_dispatch_and_lifetime .data extent changed")
__game_rodata_1944C0_data_payload_size = 0x16F0;
ASSERT(SIZEOF(.game_rodata_19A8B0_data) == 0xB0, "particle_emitters_and_sprites .data extent changed")
__game_rodata_19A8B0_data_payload_size = 0xA8;
ASSERT(SIZEOF(.game_rodata_19EDA0_data) == 0x10, "particle_rings_and_actor_bursts .data extent changed")
__game_rodata_19EDA0_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_19F150_data) == 0x40, "ground_decals .data extent changed")
__game_rodata_19F150_data_payload_size = 0x40;
ASSERT(SIZEOF(.game_rodata_1A0790_data) == 0x90, "level_fog .data extent changed")
__game_rodata_1A0790_data_payload_size = 0x90;
ASSERT(SIZEOF(.game_rodata_1A1E50_data) == 0x90, "level_scenery_callbacks .data extent changed")
__game_rodata_1A1E50_data_payload_size = 0x84;
ASSERT(SIZEOF(.game_rodata_1A7490_data) == 0x120, "tumbling_strips .data extent changed")
__game_rodata_1A7490_data_payload_size = 0x118;
ASSERT(SIZEOF(.game_rodata_1A89B0_data) == 0x140, "ground_sprite_rendering .data extent changed")
__game_rodata_1A89B0_data_payload_size = 0x138;
ASSERT(SIZEOF(.game_rodata_1AB530_data) == 0x20, "flare_sprites .data extent changed")
__game_rodata_1AB530_data_payload_size = 0x20;
ASSERT(SIZEOF(.game_rodata_1AC2F0_data) == 0x40, "fades_flashes_and_wipes .data extent changed")
__game_rodata_1AC2F0_data_payload_size = 0x40;
ASSERT(SIZEOF(.game_rodata_1AFC80_data) == 0x60, "wave_surface_motion .data extent changed")
__game_rodata_1AFC80_data_payload_size = 0x60;
ASSERT(SIZEOF(.game_rodata_1B0740_data) == 0x330, "creature_flock_models .data extent changed")
__game_rodata_1B0740_data_payload_size = 0x32C;
ASSERT(SIZEOF(.game_rodata_1B1600_data) == 0x110, "projected_shadows .data extent changed")
__game_rodata_1B1600_data_payload_size = 0x108;
ASSERT(SIZEOF(.game_rodata_1B4A90_data) == 0x90, "radial_spikes .data extent changed")
__game_rodata_1B4A90_data_payload_size = 0x8C;
ASSERT(SIZEOF(.game_rodata_1B5CC0_data) == 0x20, "motion_trails .data extent changed")
__game_rodata_1B5CC0_data_payload_size = 0x18;
ASSERT(SIZEOF(.game_rodata_1B74A0_data) == 0x10, "flare_beam_joint_attachment .data extent changed")
ASSERT(SIZEOF(.game_rodata_1B7870_data) == 0x10, "display_list_debris .data extent changed")
__game_rodata_1B7870_data_payload_size = 0x10;
ASSERT(SIZEOF(.game_rodata_1B7EC0_data) == 0x10, "effect_queue .data extent changed")
__game_rodata_1B7EC0_data_payload_size = 0xC;
ASSERT(SIZEOF(.game_rodata_1B9F30_data) == 0x10, "moving_puff .data extent changed")
__game_rodata_1B9F30_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_1BA670_data) == 0x50, "joint_emitter_presets .data extent changed")
ASSERT(SIZEOF(.game_rodata_1BC650_data) == 0x50, "character_fire .data extent changed")
ASSERT(SIZEOF(.game_rodata_1BFCB0_data) == 0x30, "actor_surface_effect .data extent changed")
__game_rodata_1BFCB0_data_payload_size = 0x28;
ASSERT(SIZEOF(.game_rodata_characterflamethrower_data) == 0x60, "characterflamethrower .data extent changed")
__game_rodata_characterflamethrower_data_payload_size = 0x58;
ASSERT(SIZEOF(.game_rodata_1CDEC0_data) == 0x10, "ground_bits_ring .data extent changed")
__game_rodata_1CDEC0_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_1CE2F0_data) == 0x20, "sparks_and_particle_streams .data extent changed")
__game_rodata_1CE2F0_data_payload_size = 0x14;
ASSERT(SIZEOF(.game_rodata_1D2480_data) == 0x10, "framebuffer_pulse .data extent changed")
__game_rodata_1D2480_data_payload_size = 0xC;
ASSERT(SIZEOF(.game_rodata_1D4E00_data) == 0x60, "lightning_bolts .data extent changed")
ASSERT(SIZEOF(.game_rodata_1D5FD0_data) == 0x10, "scatter_effect .data extent changed")
ASSERT(SIZEOF(.game_rodata_1DEF60_data) == 0x20, "joint_dust_pair .data extent changed")
__game_rodata_1DEF60_data_payload_size = 0x18;
ASSERT(SIZEOF(.game_rodata_holtenrope_data) == 0x90, "holtenrope .data extent changed")
__game_rodata_holtenrope_data_payload_size = 0x84;
ASSERT(SIZEOF(.game_rodata_1E26F0_data) == 0x10, "actor_pair_strand .data extent changed")
__game_rodata_1E26F0_data_payload_size = 0x8;
ASSERT(SIZEOF(.game_rodata_1E37D0_data) == 0x10, "projectile_and_linked_trails .data extent changed")
__game_rodata_1E37D0_data_payload_size = 0x10;
ASSERT(SIZEOF(.game_rodata_1E73B0_data) == 0x20, "vehicle_and_projectile_effects .data extent changed")
__game_rodata_1E73B0_data_payload_size = 0x18;
ASSERT(SIZEOF(.game_rodata_1EC390_data) == 0x10, "life_pickup_and_lives_display .data extent changed")
__game_rodata_1EC390_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_1EF500_data) == 0x40, "bullet_motion_and_hits .data extent changed")
__game_rodata_1EF500_data_payload_size = 0x38;
ASSERT(SIZEOF(.game_rodata_effects_sight_data) == 0x20, "effects_sight .data extent changed")
__game_rodata_effects_sight_data_payload_size = 0x1C;
ASSERT(SIZEOF(.game_rodata_1FC830_data) == 0x10, "joint_strands_and_ground_tracks .data extent changed")
__game_rodata_1FC830_data_payload_size = 0xC;
ASSERT(SIZEOF(.game_rodata_1FFF60_data) == 0x30, "particle_lists .data extent changed")
__game_rodata_1FFF60_data_payload_size = 0x2C;
ASSERT(SIZEOF(.game_rodata_200930_data) == 0x30, "gunfire_and_explosion_effects .data extent changed")
__game_rodata_200930_data_payload_size = 0x2C;
ASSERT(SIZEOF(.game_rodata_204660_data) == 0x20, "follow_trails .data extent changed")
__game_rodata_204660_data_payload_size = 0x14;
ASSERT(SIZEOF(.game_rodata_205C90_data) == 0x10, "rumble_effects .data extent changed")
__game_rodata_205C90_data_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_2062D0_data) == 0xA0, "liquid_effects .data extent changed")
__game_rodata_2062D0_data_payload_size = 0x9C;
ASSERT(SIZEOF(.game_rodata_13F9D0_data) == 0x60, "placed_object_update_and_draw .data extent changed")
__game_rodata_13F9D0_data_payload_size = 0x58;
ASSERT(SIZEOF(.game_rodata_14F8F0_data) == 0x20, "camera_swim_and_follow .data extent changed")
__game_rodata_14F8F0_data_payload_size = 0x14;
ASSERT(SIZEOF(.game_rodata_camera_camera_data) == 0x10, "camera_camera .data extent changed")
__game_rodata_camera_camera_data_payload_size = 0xC;
ASSERT(SIZEOF(.game_rodata_155C90_data) == 0x30, "camera_angle_offsets .data extent changed")
__game_rodata_155C90_data_payload_size = 0x28;
ASSERT(SIZEOF(.game_rodata_156160_data) == 0x30, "camera_commands whole .data section changed")
ASSERT(SIZEOF(.game_rodata_156D70_data) == 0x10, "camera_fixed_point whole .data section changed")
ASSERT(SIZEOF(.game_rodata_20B0D0_data) == 0xD0, "menu_and_match_flow .data extent changed")
__game_rodata_20B0D0_data_payload_size = 0xD0;
ASSERT(SIZEOF(.game_rodata_215960_data) == 0x190, "menu_and_hud_draw .data extent changed")
__game_rodata_215960_data_payload_size = 0x188;
ASSERT(SIZEOF(.game_rodata_3c3d0) == 0x28, "level_init_bronto_cavern literal extent changed")
ASSERT(SIZEOF(.game_rodata_3f4d0) == 0x8, "zone_smoke_vent literal extent changed")
ASSERT(SIZEOF(.game_rodata_3f560) == 0x4, "switched_light_and_body_drip literal extent changed")
ASSERT(SIZEOF(.game_rodata_44c40) == 0x4, "task_and_zone_setup literal extent changed")
ASSERT(SIZEOF(.game_rodata_45b80) == 0x10, "game_main_loop literal extent changed")
ASSERT(SIZEOF(.game_rodata_63a20) == 0x4, "slingshot_bands literal extent changed")
ASSERT(SIZEOF(.game_rodata_75810) == 0x10, "clamped_inverse_trig literal extent changed")
ASSERT(SIZEOF(.game_rodata_75950) == 0x1C, "math_atan2 literal extent changed")
ASSERT(SIZEOF(.game_rodata_76710) == 0x4, "collision_triangle_bounds literal extent changed")
ASSERT(SIZEOF(.game_rodata_770f0) == 0xC, "quaternion_math literal extent changed")
ASSERT(SIZEOF(.game_rodata_7f710) == 0x8, "player_lift_and_actor_motion literal extent changed")
ASSERT(SIZEOF(.game_rodata_7fa40) == 0x4, "actor_scripted_movement literal extent changed")
ASSERT(SIZEOF(.game_rodata_80b80) == 0xB8, "actor_death_and_projectiles table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_bc430) == 0x4, "vector_rotate_about_point literal extent changed")
ASSERT(SIZEOF(.game_rodata_d0960) == 0x8, "zone_cylinder_intersection literal extent changed")
ASSERT(SIZEOF(.game_rodata_d0f20) == 0x10, "collision_surfaces .rodata extent changed")
__game_rodata_d0f20_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_d2570) == 0x10, "visibility_triangle_filter .rodata extent changed")
__game_rodata_d2570_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_d36c0) == 0x10, "view_box_and_visibility .rodata extent changed")
__game_rodata_d36c0_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_d52a0) == 0x10, "matrix_rotate_fixed .rodata extent changed")
__game_rodata_d52a0_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_d5500) == 0x10, "matrix_rotate .rodata extent changed")
__game_rodata_d5500_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_d5650) == 0x10, "animation_joint_matrices .rodata extent changed")
__game_rodata_d5650_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_d7980) == 0x10, "collision_box_and_triangle_tests .rodata extent changed")
__game_rodata_d7980_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_d86a0) == 0x20, "actor_triangle_push_and_ledge .rodata extent changed")
__game_rodata_d86a0_payload_size = 0x14;
ASSERT(SIZEOF(.game_rodata_dac30) == 0x30, "math_sin_cos .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_dae50) == 0x10, "random_and_approximate_length .rodata extent changed")
__game_rodata_dae50_payload_size = 0x4;
ASSERT(SIZEOF(.game_rodata_df260) == 0x10, "grayscale_from_green .rodata extent changed")
ASSERT(SIZEOF(.game_rodata_df930) == 0x18, "haybot_ground_effects literal extent changed")
ASSERT(SIZEOF(.game_rodata_e2880) == 0x10, "actor_electric_shock literal extent changed")
ASSERT(SIZEOF(.game_rodata_e2e00) == 0x5C, "spark_trail_bursts table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_data_8009FC30) == 0x30, "game_data_8009FC30 table extent changed")
ASSERT(SIZEOF(.game_rodata_e7380) == 0x20, "wall_mark_and_spray literal extent changed")
ASSERT(SIZEOF(.game_rodata_e7de0) == 0x8, "hay_covered_haybot_ground literal extent changed")
ASSERT(SIZEOF(.game_rodata_e8090) == 0xC, "heavy_footstep literal extent changed")
ASSERT(SIZEOF(.game_rodata_e8710) == 0x14, "heavy_footstep_dust literal extent changed")
ASSERT(SIZEOF(.game_rodata_ebd00) == 0x8, "camera_update_bull_paddock literal extent changed")
ASSERT(SIZEOF(.game_rodata_ebe60) == 0x10, "bugger_lugs_ground_decal literal extent changed")
ASSERT(SIZEOF(.game_rodata_ec0e0) == 0xC, "cow_ground_decal literal extent changed")
ASSERT(SIZEOF(.game_rodata_ede60) == 0x4, "ground_sprite_emitter literal extent changed")
ASSERT(SIZEOF(.game_rodata_f4890) == 0x4, "attachment_light_brightness literal extent changed")
ASSERT(SIZEOF(.game_rodata_f4b20) == 0x4, "spark_alpha_and_model_identity literal extent changed")
ASSERT(SIZEOF(.game_rodata_f4d20) == 0x8, "cog_land_gears literal extent changed")
ASSERT(SIZEOF(.game_rodata_f5be0) == 0x10, "attachment_throw_sprite literal extent changed")
ASSERT(SIZEOF(.game_rodata_fa240) == 0x10, "dust_color_by_z literal extent changed")
ASSERT(SIZEOF(.game_rodata_fc4f0) == 0x4, "event_angle_offset literal extent changed")
ASSERT(SIZEOF(.game_rodata_fd110) == 0x8, "cutscene_marker_particle literal extent changed")
ASSERT(SIZEOF(.game_rodata_fe340) == 0x18, "u_bend_and_split_spray literal extent changed")
ASSERT(SIZEOF(.game_rodata_fe850_0) == 0xC,
       "split_half_and_raptor_nest func_150D13A0 literal extent changed")
ASSERT(SIZEOF(.game_rodata_fe850_c) == 0x4,
       "split_half_and_raptor_nest ambient_dim_red_flicker_update literal extent changed")
ASSERT(SIZEOF(.game_rodata_fe9e0) == 0x8, "camera_update_volcano_race literal extent changed")
ASSERT(SIZEOF(.game_rodata_feff0) == 0x4, "red_flicker_and_rock_solid_camera literal extent changed")
ASSERT(SIZEOF(.game_rodata_1045d0) == 0xC, "particle_explosions literal extent changed")
ASSERT(SIZEOF(.game_rodata_104ae0) == 0x1C, "multiplayer_volcano_race func_150D7928 literal extent changed")
ASSERT(SIZEOF(.game_rodata_105760) == 0x8, "boiler_room_and_attachment_tiles literal extent changed")
ASSERT(SIZEOF(.game_rodata_105a40) == 0x10, "joint_angle_scorch_and_lighting literal extent changed")
ASSERT(SIZEOF(.game_rodata_105d90) == 0x8, "big_big_guy_ground_effects literal extent changed")
ASSERT(SIZEOF(.game_rodata_108ae0) == 0x4, "cutscene_track_ring literal extent changed")
ASSERT(SIZEOF(.game_rodata_108e90) == 0x34, "cutscene_flame_jet literal extent changed")
ASSERT(SIZEOF(.game_rodata_10b7d0) == 0x58, "canyon_rocket_and_objects table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_10ccd0) == 0x8, "camera_update_harbour literal extent changed")
ASSERT(SIZEOF(.game_rodata_10d080) == 0x14, "harbour_draw_and_yaw table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1104d0) == 0x20, "ground_fire_sweep literal extent changed")
ASSERT(SIZEOF(.game_rodata_1114c0) == 0x8, "bullet_end_and_beam_growth literal extent changed")
ASSERT(SIZEOF(.game_rodata_117490) == 0x28, "cutscene_bubble_spray literal extent changed")
ASSERT(SIZEOF(.game_rodata_117fc0) == 0x4, "moving_ground_light_emitter literal extent changed")
ASSERT(SIZEOF(.game_rodata_118400) == 0x8, "shc_soldier_ground_decal literal extent changed")
ASSERT(SIZEOF(.game_rodata_118670) == 0x4, "camera_update_tank_factory literal extent changed")
ASSERT(SIZEOF(.game_rodata_11f5a0) == 0x4, "level_update_warboss literal extent changed")
ASSERT(SIZEOF(.game_rodata_120860) == 0x4, "haunted_house_visibility literal extent changed")
ASSERT(SIZEOF(.game_rodata_120950) == 0x58, "flying_carrier literal extent changed")
ASSERT(SIZEOF(.game_rodata_131a90) == 0x4, "sprite_hooks_and_surface_height literal extent changed")
ASSERT(SIZEOF(.game_rodata_137de0) == 0x4, "cutscene_frontend_image literal extent changed")
ASSERT(SIZEOF(.game_rodata_137ed0) == 0xC, "frontend_clock literal extent changed")
ASSERT(SIZEOF(.game_rodata_138520) == 0xC, "view_projection literal extent changed")
ASSERT(SIZEOF(.game_rodata_1435c0) == 0x8, "placed_object_scroll_and_bob literal extent changed")
ASSERT(SIZEOF(.game_rodata_143de0) == 0x8, "placed_object_target_motion literal extent changed")
ASSERT(SIZEOF(.game_rodata_14c3f0) == 0x4, "placed_object_follow_and_sink literal extent changed")
ASSERT(SIZEOF(.game_rodata_14f130) == 0x18, "camera_behind_actor literal extent changed")
ASSERT(SIZEOF(.game_rodata_193430) == 0x18, "expanding_quads colour and literal extent changed")
ASSERT(SIZEOF(.game_rodata_b21b0) == 0x40, "actor_animation_model whole .rodata section changed")
ASSERT(SIZEOF(.game_rodata_b2220_0) == 0x8, "respawn_points_and_stats literals at 8009D960 extent changed")
ASSERT(SIZEOF(.game_rodata_b2220_8) == 0x30, "respawn_points_and_stats literals at 8009D970 extent changed")
ASSERT(SIZEOF(.game_rodata_b2220_38) == 0x1C, "respawn_points_and_stats literals at 8009D9A0 extent changed")
ASSERT(SIZEOF(.game_rodata_data_800A19E0) == 0xC, "game_data_800A19E0 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_80084300_data) == 0x50, "game_data_80084300 .data extent changed")
ASSERT(SIZEOF(.game_rodata_7fc10) == 0x20, "actor_flight_motion literal extent changed")
ASSERT(SIZEOF(.game_rodata_14f580_0) == 0x4, "camera_follow_and_face literals at 800A3460 extent changed")
ASSERT(SIZEOF(.game_rodata_14f580_4) == 0x10, "camera_follow_and_face literals at 800A3470 extent changed")
ASSERT(SIZEOF(.game_rodata_e8c10_0) == 0xAC, "shed_pieces_and_edge_trails literals at 8009FE90 extent changed")
ASSERT(SIZEOF(.game_rodata_e8c10_ac) == 0x18, "shed_pieces_and_edge_trails literals at 8009FFD0 extent changed")
ASSERT(SIZEOF(.game_rodata_f8590) == 0x54, "buga_ground_effects table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_effects_sfx_w1_bee_cavern_0) == 0x8,
       "effects_sfx_w1_bee_cavern view_drops_update literal extent changed")
ASSERT(SIZEOF(.game_rodata_effects_sfx_w1_bee_cavern_8) == 0x3C,
       "effects_sfx_w1_bee_cavern func_150BE2E8 and func_150BE494 literal extent changed")
ASSERT(SIZEOF(.game_rodata_14f8f0_0) == 0x1C,
       "camera_swim_and_follow camera_move_swim literal extent changed")
ASSERT(SIZEOF(.game_rodata_14f8f0_1c) == 0x4,
       "camera_swim_and_follow camera_move_follow literal extent changed")
ASSERT(SIZEOF(.game_rodata_15a840) == 0x4, "camera_button_orbit literal extent changed")
ASSERT(SIZEOF(.game_rodata_15b200) == 0x8, "camera_line_motion literal extent changed")
ASSERT(SIZEOF(.game_rodata_15b5f0) == 0x4, "camera_height literal extent changed")
ASSERT(SIZEOF(.game_rodata_15b960) == 0x4, "camera_close_view literal extent changed")
ASSERT(SIZEOF(.game_rodata_176a00) == 0x14, "flame_effects literal extent changed")
ASSERT(SIZEOF(.game_rodata_177480) == 0x1C, "upright_beam_motion literal extent changed")
ASSERT(SIZEOF(.game_rodata_197c20) == 0x8, "text_box_creation literal extent changed")
ASSERT(SIZEOF(.game_rodata_19eab0) == 0x8, "placed_object_edge_particles literal extent changed")
ASSERT(SIZEOF(.game_rodata_1a1b40) == 0x8, "actor_ground_puff literal extent changed")
ASSERT(SIZEOF(.game_rodata_1a7490) == 0xC, "tumbling_strips literal extent changed")
ASSERT(SIZEOF(.game_rodata_1a89b0) == 0xC, "ground_sprite_rendering literal extent changed")
ASSERT(SIZEOF(.game_rodata_1b6db0) == 0x14, "spray_emitter literal extent changed")
ASSERT(SIZEOF(.game_rodata_1b74a0) == 0xC, "flare_beam_joint_attachment literal extent changed")
ASSERT(SIZEOF(.game_rodata_1c02a0) == 0x18, "actor_dust_events literal extent changed")
ASSERT(SIZEOF(.game_rodata_1c0840) == 0x4, "drip_sprites literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d0600) == 0xC, "particle_stream_burst literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d4140) == 0x4, "actor_debris_explosion literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d43b0) == 0x8, "explosion_debris literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d5fd0) == 0x8, "scatter_effect literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d6570) == 0x18, "scatter_quads_and_beams literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d9f10) == 0x28, "climb_rope_and_rider line table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1dbb60) == 0x4, "actor_splash_profile_1 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1dbc60) == 0x4, "actor_impact_drip literal extent changed")
ASSERT(SIZEOF(.game_rodata_1e30a0) == 0x14, "pulsing_model_2 literal extent changed")
ASSERT(SIZEOF(.game_rodata_1e67c0) == 0x4, "swinging_beam_lamp_matrix literal extent changed")
ASSERT(SIZEOF(.game_rodata_1e6b10) == 0x8, "swinging_beam_lamp_ramp literal extent changed")
ASSERT(SIZEOF(.game_rodata_1ebfd0) == 0x4, "life_pickup_update literal extent changed")
ASSERT(SIZEOF(.game_rodata_1fbed0) == 0x4, "beam_height_and_trail_creation literal extent changed")
ASSERT(SIZEOF(.game_rodata_1fc0c0) == 0x8, "ribbon_trail_sample literal extent changed")
ASSERT(SIZEOF(.game_rodata_305D0) == 0x3CA4, "level_model_and_collision table extent changed")
ASSERT(SIZEOF(.game_rodata_AE1D0) == 0xEB0, "actor_hit_spheres table extent changed")
ASSERT(SIZEOF(.game_rodata_44a90) == 0x4, "hud_reset literal extent changed")
ASSERT(SIZEOF(.game_rodata_75fc0) == 0x58, "vector_math table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_ab760) == 0x4, "actor_expressions literal extent changed")
ASSERT(SIZEOF(.game_rodata_ddb60) == 0x50, "actor_thrown_pieces table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_e3900) == 0x1C, "arc_stream_light_and_shot_effects literal extent changed")
ASSERT(SIZEOF(.game_rodata_e5e90) == 0x24, "model_0d_debris_hits literal extent changed")
ASSERT(SIZEOF(.game_rodata_fbbf0) == 0x1C, "rideable_actor table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_fc410) == 0x8, "level_update_inside_safe literal extent changed")
ASSERT(SIZEOF(.game_rodata_103be0) == 0xC, "volcano_race_burst literal extent changed")
ASSERT(SIZEOF(.game_rodata_119370) == 0x68, "scattered_bullet table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_123fb0) == 0x24, "camera_update_bank table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_129ee0) == 0x50, "event_27_zone_burst table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_12a460) == 0x3C, "sound_cooldowns_and_strike_beam literal extent changed")
ASSERT(SIZEOF(.game_rodata_12b250) == 0x38, "gun_slot_3 table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_12fdd0) == 0x4, "bullet_hole_and_muzzle_flash literal extent changed")
ASSERT(SIZEOF(.game_rodata_130b40) == 0x1C, "war_update_and_hit_fragments table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_15f680) == 0x14, "model_effects table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_168a90) == 0xD8, "mesh_effects table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_185560) == 0x4, "display_list_effects literal extent changed")
ASSERT(SIZEOF(.game_rodata_1861b0) == 0x1A4, "actor_state_effect_update table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_colourframebuffer) == 0x144, "colourframebuffer table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1bdc20) == 0x14, "body_drips table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1cdec0) == 0xC, "ground_bits_ring literal extent changed")
ASSERT(SIZEOF(.game_rodata_1d4e00) == 0x4, "lightning_bolts literal extent changed")
ASSERT(SIZEOF(.game_rodata_1dc980) == 0x2F8, "actor_blood_row table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1dca70) == 0x30, "dinosaur_ground_effects table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1df510) == 0x70, "reins table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_1ebd00) == 0x30, "life_pickup_create table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_203e20) == 0x28, "sway_pickup_and_money_effects table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_204310) == 0x4, "money_display literal extent changed")
ASSERT(SIZEOF(.game_rodata_204660) == 0x74, "follow_trails table and literal extent changed")
ASSERT(SIZEOF(.game_rodata_C9EC0) == 0xC54, "chapter_tasks table extent changed")
ASSERT(SIZEOF(.game_rodata_C9EC0_data) == 0xFF0, "chapter_tasks .data extent changed")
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
ASSERT(SIZEOF(.game_rodata_6A3D0) == 0x30, "model_resources table extent changed")
ASSERT(SIZEOF(.game_rodata_1227F0) == 0x50, "cutscene_tripwire_flags table extent changed")
ASSERT(SIZEOF(.game_rodata_1AB530) == 0x10, "flare_sprites table extent changed")
ASSERT(SIZEOF(.game_rodata_3F670) == 0x10, "spark_light_model table extent changed")
ASSERT(SIZEOF(.game_rodata_205C90) == 0x10, "rumble_effects table extent changed")
ASSERT(SIZEOF(.game_rodata_data_800990C0) == 0x40, "game_data_800990C0 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_800A1D30) == 0x30, "game_data_800A1D30 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_800A5E60) == 0x180, "game_data_800A5E60 table extent changed")
ASSERT(SIZEOF(.game_rodata_data_800AB310) == 0x10, "game_data_800AB310 table extent changed")
ASSERT(SIZEOF(.game_rodata_111670) == 0x10, "camera_shot_impacts whole .rodata section changed")
ASSERT(SIZEOF(.game_rodata_111a00) == 0x100, "shot_impact_particles whole .rodata section changed")
ASSERT(SIZEOF(.game_rodata_156160) == 0x40, "camera_commands whole .rodata section changed")
ASSERT(SIZEOF(.game_rodata_156d70) == 0x10, "camera_fixed_point whole .rodata section changed")
ASSERT(SIZEOF(.game_rodata_data_80090150_data) == 0x1810, "game_data_80090150 .data extent changed")
__game_rodata_data_80090150_data_payload_size = 0x1804;
ASSERT(SIZEOF(.game_rodata_1CA420) == 0x140, "joint_trails table extent changed")
ASSERT(SIZEOF(.game_rodata_1897A0) == 0x80, "colored_trails table extent changed")
ASSERT(SIZEOF(.game_rodata_1FFF60) == 0x30, "particle_lists table extent changed")
ASSERT(SIZEOF(.game_rodata_182140) == 0x10, "screen_effects table extent changed")
ASSERT(SIZEOF(.game_rodata_1D2480) == 0x10, "framebuffer_pulse table extent changed")
ASSERT(SIZEOF(.game_rodata_3CE80) == 0x80, "level_init_cog_land table extent changed")
ASSERT(SIZEOF(.game_rodata_3D5C0) == 0x90, "level_init_poo_cabin table extent changed")
ASSERT(SIZEOF(.game_rodata_3DC30) == 0x20, "level_init_warboss_canyon_and_machine_gun_nest table extent changed")
ASSERT(SIZEOF(.game_rodata_48B10) == 0x40, "actor_vertex_colors table extent changed")
ASSERT(SIZEOF(.game_rodata_6CEA0) == 0x30, "task_list table extent changed")
ASSERT(SIZEOF(.game_rodata_AD6B0) == 0x20, "lip_sync table extent changed")
ASSERT(SIZEOF(.game_rodata_E1280) == 0x30, "pipe_stream table extent changed")
ASSERT(SIZEOF(.game_rodata_77BE0_data) == 0xC0, "actor_and_player_updates .data extent changed")
__game_rodata_77BE0_data_payload_size = 0xC0;
ASSERT(SIZEOF(.game_rodata_143DE0_data) == 0xC0, "placed_object_target_motion .data extent changed")
__game_rodata_143DE0_data_payload_size = 0xC0;
ASSERT(SIZEOF(.game_rodata_E6A10_data) == 0x10, "beam_quad_and_debris_callbacks .data extent changed")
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
