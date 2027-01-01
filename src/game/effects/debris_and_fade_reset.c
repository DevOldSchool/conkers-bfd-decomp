#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/debris_and_fade_reset.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_compact_multi_function_units.md
 */

void *actor_find_by_id(u8);

void debris_reset_targets(void) {
    gConkerActor = actor_find_by_id(1);
    gDebrisLookTarget.x = 0.0f;
    gDebrisLookTarget.y = 0.0f;
    gDebrisLookTarget.z = 0.0f;
    gDebrisContactActor = actor_find_by_id(1);
}

void fades_reset(void) {
    s32 i;

    gScreenFlashTimer = 0;
    gCutsceneWipeActive = 0;
    for (i = 0; i < 4; i++) {
        gFadeToOpaque[i] = 0;
        gFadeDurations[i] = 0;
        gFadeTicks[i] = 0;
        gWipeReticleModes[i] = 0;
        gWipesActive[i] = 0;
        gWipeLevels[i] = 0.0f;
        gWipeSpeeds[i] = 0.0f;
        gWipeOpenStages[i] = 0;
    }
    gCutsceneBandPercent = 0;
    gWipeOpenControl = 0;
}
