#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/rendering/view_tint_reset.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_medium_single_function_units.md
 */

void views_reset_tint(s32 arg0) {
    s32 i;
    s32 j;
    s32 idx;

    idx = gSceneHeader->viewTint;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            gViewTintPhases[i][j] = 0;
            gViewTintRates[i][j] = gViewTintRatePresets[gViewTintPresets[idx][0]][j];
            gViewTintAmplitudes[i][j] = gViewTintAmplitudePresets[gViewTintPresets[idx][1]][j];
            gViewTintBase[j] = gViewTintBasePresets[gViewTintPresets[idx][2]][j];
            gViewTintCurrent[i][j] = gViewTintBase[j];
            gViewTintOverrides[i][j] = 0;
        }
    }
}
