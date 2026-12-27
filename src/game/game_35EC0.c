#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_35EC0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_compact_multi_function_units.md
 */

void *actor_find_by_id(u8);

void func_15008A10(void) {
    gConkerActor = actor_find_by_id(1);
    D_80088724.x = 0.0f;
    D_80088724.y = 0.0f;
    D_80088724.z = 0.0f;
    D_80088730 = actor_find_by_id(1);
}

void fades_reset(void) {
    s32 i;

    gScreenFlashTimer = 0;
    D_800DDE40 = 0;
    for (i = 0; i < 4; i++) {
        D_800DDDAC[i] = 0;
        gFadeDurations[i] = 0;
        gFadeTicks[i] = 0;
        D_800DDE1C[i] = 0;
        gWipesActive[i] = 0;
        gWipeLevels[i] = 0.0f;
        gWipeSpeeds[i] = 0.0f;
        D_800DDE3C[i] = 0;
    }
    D_800DDE18 = 0;
    gWipeOpenControl = 0;
}
