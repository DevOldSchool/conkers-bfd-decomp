#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/level_effect_defaults.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 */

void heavy_footstep_queue_init(void);
void debris_reset_targets(void);
void level_effect_reset_noop(void);
void bzero(void *, s32);

void level_reset_effect_state(void) {
    s32 i;
    s32 j;

    heavy_footstep_queue_init();
    debris_reset_targets();
    level_effect_reset_noop();
    for (i = 0; i < 20; i++) {
        gEmissionPointUsers[i] = 0;
    }
    gBoilerRoomEffectResetByte = 0;
    gEventEffect2Flag = 0;
    for (j = 0; j < 14; j++) {
        gBoilerRoomEffectResetArray0[j] = 0;
        gBoilerRoomEffectResetArray1[j] = 0;
    }
    {
        void **p = gDogFishAnimatedQuads;

        gBarnOverlayCommand = 0;
        gBarnOverlayPulse = 0;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
    }
    gDinoArenaParticleTimer = 0;
    bzero(gHeistLightStates, 5);
    gHarbourScrollTicks[0] = gHarbourScrollTicks[1] = gHarbourScrollTicks[2] = 0;
    gPatchMeshStarted = 0;
    gEvent27Zones[0] = 0;
    gEvent27Zones[1] = 0;
    gEvent27Zones[2] = 0;
    gHauntedHouseScrollHandles = 0;
    gDriftingModelsRequested = 0;
}
void level_reset_beach_event_state(s32 level) {
    if (level == LEVEL_WMP_BEACH) {
        level_reset_event_zones_and_sound_cooldowns();
    }
}

void effects_set_detail(void) {
    switch (gViewLastIndex) {                           /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        *(u8 *)&gEffectViewShift = 0;
        gEffectViewScale = 1.0f;
        break;
    case 1:                                         /* switch 1 */
        *(u8 *)&gEffectViewShift = 1;
        gEffectViewScale = 0.5f;
        break;
    case 2:                                         /* switch 1 */
    case 3:                                         /* switch 1 */
        *(u8 *)&gEffectViewShift = 2;
        gEffectViewScale = 0.25f;
        break;
    }
    switch (gPlayerCountWithBots) {                           /* switch 2 */
    case 2:                                         /* switch 2 */
        *(u8 *)&gEffectPlayerShift = 1;
        gEffectPlayerScale = 0.5f;
        return;
    case 3:                                         /* switch 2 */
    case 4:                                         /* switch 2 */
        *(u8 *)&gEffectPlayerShift = 2;
        gEffectPlayerScale = 0.25f;
        return;
    case 5:                                         /* switch 2 */
    case 6:                                         /* switch 2 */
    case 7:                                         /* switch 2 */
    case 8:                                         /* switch 2 */
        *(u8 *)&gEffectPlayerShift = 3;
        gEffectPlayerScale = 0.125f;
        return;
    case 9:                                         /* switch 2 */
    case 10:                                        /* switch 2 */
    case 11:                                        /* switch 2 */
    case 12:                                        /* switch 2 */
    case 13:                                        /* switch 2 */
    case 14:                                        /* switch 2 */
    case 15:                                        /* switch 2 */
    case 16:                                        /* switch 2 */
        *(u8 *)&gEffectPlayerShift = 4;
        gEffectPlayerScale = 0.0625f;
        return;
    case 1:
    default:                                        /* switch 2 */
        *(u8 *)&gEffectPlayerShift = 0;
        gEffectPlayerScale = 1.0f;
        return;
    }
}
/* Call context: wave_surface_reset: unique active project prototype */
/* Call context: wave_surface_add_bank: unique active project prototype */
void wave_surface_reset(void);
void wave_surface_add_bank(s32);

void level_w1_training_init(void) {
    wave_surface_reset();
    wave_surface_add_bank(0);
    wave_surface_add_bank(1);
}
typedef struct WindmillSprayParams {
    s16 yaw, yawSpread, pitch, pitchRange;
    f32 x, y, z;
    f32 deltaX, deltaY, deltaZ;
    f32 speedBase, speedRange, rateBase, rateRange, widthBase, widthRange;
    s16 alphaBase, alphaRange;
    f32 gravityBase, gravityRange;
    s16 timerBase, timerRange;
    s32 capacityBase, capacityRange;
} WindmillSprayParams;

void spray_emitter_create(void *, u8);
void texture_scroll_add(Gfx *, s32, s32, s32, s32, s32, s32, s32);
s32 sound_callback_stop_when_silent_runtime(void *, s32, s32 *, s32, s32, s32, s16 *);

void level_the_windmill_init(void) {
    texture_scroll_add(gLevelDisplayLists[0], gSharedTextureIds[20], 0, -1, 0, 0, 0, -6);
    texture_scroll_add(gLevelSecondaryDisplayList, gSharedTextureIds[20], 0, -1, 0, 1, 0, -6);
    // RULE-EXCEPTION: block, descriptor is block-scoped after the two texture_scroll_add calls (tier B); at function scope, or with the calls inside the block, mtc1 $zero,$f0 at 0x1500E934 moves below the field stores and scores 885
    {
        WindmillSprayParams descriptor;

        descriptor.rateBase = 0.21428572f;
        descriptor.widthBase = 5.0f;
        descriptor.widthRange = 6.0f;
        descriptor.speedBase = 8.0f;
        descriptor.speedRange = 7.0f;
        descriptor.rateRange = 0.0f;
        descriptor.capacityBase = 3;
        descriptor.capacityRange = 2;
        descriptor.yaw = 0x34;
        descriptor.yawSpread = 0x12;
        descriptor.pitch = -0x28;
        descriptor.pitchRange = 0xF;
        descriptor.alphaBase = 0x9B;
        descriptor.alphaRange = 0x64;
        descriptor.timerBase = 0x29;
        descriptor.timerRange = 0x29;
        descriptor.z = 400.0f;
        descriptor.deltaX = 0.0f;
        descriptor.deltaY = 0.0f;
        descriptor.gravityBase = 0.6f;
        descriptor.gravityRange = 0.39999998f;
        descriptor.x = 800.0f;
        descriptor.y = -3000.0f;
        descriptor.deltaZ = 900.0f - descriptor.z;
        spray_emitter_create(&descriptor, 1);
    }
    sound_start_dynamic(0x61F, (gLevel == LEVEL_THE_WINDMILL) ? 0x34 : 7, 0, 0, 0x2EE0, 0x3E8, 0x190,
                        sound_callback_stop_when_silent_runtime, 0, 0, 0x48, 0);
}
/* Call context: texture_scroll_add: unique active project prototype */
void texture_scroll_add(Gfx *, s32, s32, s32, s32, s32, s32, s32);

void level_w1_bee_cavern_init(void) {
    texture_scroll_add(gLevelDisplayLists[0], gBeeCavernScrollTexture, 0, -1, 0, 0, 0, -8);
    texture_scroll_add(gLevelSecondaryDisplayList, gBeeCavernScrollTexture, 0, -1, 0, 1, 0, -8);
}
