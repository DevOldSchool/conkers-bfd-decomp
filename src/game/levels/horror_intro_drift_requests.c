#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/horror_intro_drift_requests.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_multi_function_units.md
 */

/* This unit's complete .data section, 0x80088B40-0x80088B45 plus end-of-object
 * padding to 0x80088B50. level_effect_defaults and level_init_horror_intro also write gDriftingModelsRequested.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 gDriftingModelsRequested = 0;
u8 gHorrorIntroSoundTicks = 0;

void zone_request_drifting_models(s32 actorAddress, s32 zoneAddress) {
    gDriftingModelsRequested = 1;
}
s32 drifting_models_take_request(void) {
    if (gDriftingModelsRequested != 0) {
        gDriftingModelsRequested = 0;
        return 1;
    }
    return 0;
}
void sound_play_with_pan(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void level_w3_horror_intro_update(s32 arg0) {
    s32 state = gFirstActorGroundMaterial & 0x1F;

    if ((state == 3) || (state == 4)) {
        if (gFrameTicks < gHorrorIntroSoundTicks) {
            if (gCutsceneState[0] == 1) {
                return;
            }
            gHorrorIntroSoundTicks -= gFrameTicks;
        } else {
            gHorrorIntroSoundTicks = (random_u32() & 0x3F) + 0xC0;
            sound_play_with_pan(
                0xF,
                0x4650,
                ((random_u32() & 0x3F) + 0x20) & 0xFF,
                0,
                0
            );
        }
    }
}
