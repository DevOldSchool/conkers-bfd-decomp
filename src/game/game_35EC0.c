#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_35EC0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_compact_multi_function_units.md
 */

void *actor_find_by_id(u8);

void func_15008A10(void) {
    gConkerActor = actor_find_by_id(1);
    gDebrisLookTarget.x = 0.0f;
    gDebrisLookTarget.y = 0.0f;
    gDebrisLookTarget.z = 0.0f;
    gDebrisContactActor = actor_find_by_id(1);
}

void fades_reset(void) {
    s32 i;

    gScreenFlashTimer = 0;
    D_800DDE40 = 0;
    for (i = 0; i < 4; i++) {
        gFadeToOpaque[i] = 0;
        gFadeDurations[i] = 0;
        gFadeTicks[i] = 0;
        D_800DDE1C[i] = 0;
        gWipesActive[i] = 0;
        gWipeLevels[i] = 0.0f;
        gWipeSpeeds[i] = 0.0f;
        D_800DDE3C[i] = 0;
    }
    gCutsceneBandPercent = 0;
    gWipeOpenControl = 0;
}
