#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/level_effect_setup.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_medium_single_function_units.md
 */

void bzero(void *, s32);
s32 target_points_load(s32);
void ground_sprites_find_textures(void);
void ground_sprites_create(void);
void level_reset_effect_state(void);
void effects_init_projection(void);
void level_colors_init(void);
void level_set_flare_lighting(s32);
void fog_init_level(s32);
void shadow_init_level(s32);
void texture_scroll_init(void);
void osViSetSpecialFeatures(s32);
void buga_ground_effects_init(void);
void level_before_ground_effects_noop(void);
void ground_sprites_load_choices(s32);
void motion_trail_reset(void);
void rain_reset(void);

void effects_init_level(s32 level) {
    u8 initializer;

    gEffectWalkDepth = -1;
    bzero(gEffectWalkNext, sizeof(gEffectWalkNext));
    gEffectsLevelResetByte = 0xFF;
    gLevelTextureFrame = 0;
    gLevelTextureFrameTicks = 0;
    gRocketStepCallback = 0;
    gRocketImpactCallback = 0;
    gBulletHitObjectCallback = 0;
    gStoryRadarEnabled = 0;
    gZoneDriftingModelEmitterStarted = 0;
    gTextureSwings = NULL;
    {
        s8 result = level_default_liquid_kind();

        gLevelLiquidKind = result;
    }
    effects_init_projection();
    osViSetSpecialFeatures(0x40);
    fog_init_level(level);
    target_points_load(level);
    level_colors_init();
    texture_scroll_init();
    level_before_ground_effects_noop();
    buga_ground_effects_init();
    level_reset_effect_state();
    initializer = gSceneHeader->initializer;
    if (initializer != 0) {
        gLevelInitCallbacks[initializer]();
    }
    ground_sprites_load_choices(level);
    ground_sprites_create();
    ground_sprites_find_textures();
    shadow_init_level(level);
    rain_reset();
    motion_trail_reset();
    initializer = (gTaskDoneBits[TASK_ROLL_AND_RAT >> 3] & (1 << (TASK_ROLL_AND_RAT & 7))) == 0;
    level_set_flare_lighting(initializer);
}

/*
 * This unit's .data section, 0x80082D90-0x80082E28 plus end-of-object padding to 0x80082E30:
 * the scene initializers effects_init_level calls by gSceneHeader->initializer (index 0 is unused).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void (*gLevelInitCallbacks[])(void) = {
    NULL, level_the_windmill_init, level_w2_boilerroom_init, level_w1_barn_inside_init, level_w1_barn_outside_init, level_w1_bronto_cavern_init, level_w2_outside_molehole_init,
    level_init_7_noop, level_w1_dog_fish_init, level_w1_barn_arena_init, level_w2_tank_factory_init, level_w1_cog_land_init, level_w1_dino_arena_init,
    level_w5_throne_room_init, level_wmp_heist_init, level_w2_harbour_init, level_w2_lifttunnel_init, level_frontend_init, level_w2_warboss_init,
    level_w1_poo_cabin_init, level_w2_canyon_init, level_w1_training_init, level_w2_machinegunnest_init, level_w2_lab_init, level_w1_volcano_race_init,
    level_wmp_volcano_race_init, level_wmp_main_war_init, level_w1_rock_solid_init,
        level_reset_event_zones_and_sound_cooldowns, level_wmp_beach_init, level_w1_poo_boss_init,
    level_w5_bank_entrance_init, level_w1_u_bend_init, level_w3_haunted_house_init, level_w1_bronto_throat_init, level_w3_haunted_outhouse_init, level_w1_bee_cavern_init,
    level_w3_horror_intro_init,
};
