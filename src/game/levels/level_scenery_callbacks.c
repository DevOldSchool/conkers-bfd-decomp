#include "types.h"
#define F3DEX_GBI_2
#include "PR/gbi.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/level_scenery_callbacks.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

void level_texture_advance_frame(s32 tickLimit, s32 frameCount) {
    gLevelTextureFrameTicks += gFrameTicks;
    if (gLevelTextureFrameTicks > tickLimit) {
        gLevelTextureFrame++;
        if (gLevelTextureFrame >= frameCount) {
            gLevelTextureFrame = 0;
        }
        gLevelTextureFrameTicks = 0;
    }
}
void scenery_before_texture_scroll_noop(void);
void texture_scroll_update(s32, s32);
void level_texture_orbit_update(void);
void ground_sprites_update_visible(void);
void pulse_tracks_update(void);

void level_update_scenery(s32 level, s32 callbackArg) {
    u8 callback;

    scenery_before_texture_scroll_noop();
    texture_scroll_update((s32)gLevelDisplayLists[0], (s32)gLevelDisplayLists[1]);
    level_texture_orbit_update();
    callback = gSceneHeader->updateCallback;
    if (callback != 0) {
        gLevelUpdateCallbacks[callback](callbackArg);
    }
    if (gMultiplayer == 0) {
        ground_sprites_update_visible();
        pulse_tracks_update();
    }
    gTextIconPhase += gFrameTicks << 6;
}
typedef union LevelDisplayCommand {
    struct {
        u32 word0;
        u32 word1;
    } words;
    u64 alignment;
} LevelDisplayCommand;

typedef LevelDisplayCommand *(*LevelDrawCallback)(LevelDisplayCommand *, s32);


/* Packet macros preserve the IDO instruction ordering of the display-list writes. */
#define GAME1A1E50_PIPE_SYNC(pkt)                               \
{                                                              \
    LevelDisplayCommand *command = (pkt);                   \
    command->words.word0 = 0xE7000000;                          \
    command->words.word1 = 0;                                   \
}
#define GAME1A1E50_MATRIX(pkt)                                  \
{                                                              \
    LevelDisplayCommand *command = (pkt);                   \
    command->words.word0 = 0xDA380003;                          \
    command->words.word1 = (u32)&gMatrixIdentity;                     \
}

LevelDisplayCommand *level_draw_first_callback(LevelDisplayCommand *gdl, s32 level, s32 view) {
    GAME1A1E50_PIPE_SYNC(gdl++);
    GAME1A1E50_MATRIX(gdl++);
    if (gSceneHeader->firstDrawCallback != 0) {
        gdl = gLevelFirstDrawCallbacks[gSceneHeader->firstDrawCallback](gdl, view);
    }
    GAME1A1E50_MATRIX(gdl++);
    return gdl;
}

LevelDisplayCommand *level_draw_second_callback(LevelDisplayCommand *gdl, s32 level, s32 view) {
    GAME1A1E50_PIPE_SYNC(gdl++);
    GAME1A1E50_MATRIX(gdl++);
    if (gSceneHeader->secondDrawCallback != 0) {
        gdl = gLevelSecondDrawCallbacks[gSceneHeader->secondDrawCallback](gdl, view);
    }
    GAME1A1E50_MATRIX(gdl++);
    return gdl;
}

/*
 * This unit's complete .data section, 0x8008CD00-0x8008CD84 plus end-of-object padding to 0x8008CD90.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 * level_effect_setup, hud_gauges_timer_and_radar and effects/sight read gStoryRadarEnabled and keep their extern.
 */
u8 gStoryRadarEnabled = 0;
void (*gLevelUpdateCallbacks[])(s32) = {
    NULL,
    level_w2_boilerroom_update,
    level_w1_bronto_cavern_update,
    level_w2_outside_molehole_update,
    level_update_rain_and_reset_timer,
    level_w1_barn_update,
    level_w1_inside_safe_update,
    level_w2_harbour_update,
    level_w1_cog_land_update,
    level_w1_dino_arena_update,
    level_wmp_heist_update,
    level_update_11_noop,
    NULL,
    level_frontend_update,
    level_w1_training_update,
    level_wmp_main_war_update,
    level_update_actor_sound_cooldowns,
    level_wmp_beach_update,
    level_w5_throne_room_update,
    level_w1_u_bend_update,
    level_w1_poo_boss_update,
    level_w5_bank_entrance_update,
    level_w3_haunted_house_update,
    level_the_windmill_update,
    level_wmp_volcano_race_update,
    level_w2_warboss_update,
    level_w3_horror_intro_update,
};
/* Unreferenced by native code: one zero word. */
s32 D_8008CD70[] = { 0 };
/* Index 0 means no callback, so each table has at least two entries. */
LevelDrawCallback gLevelFirstDrawCallbacks[] = { NULL, NULL };
LevelDrawCallback gLevelSecondDrawCallbacks[] = { NULL, NULL };
