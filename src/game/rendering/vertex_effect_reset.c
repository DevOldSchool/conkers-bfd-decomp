#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/rendering/vertex_effect_reset.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_units_3D6F0_3FC30.md
 */

void vertex_effects_reset(void) {
    s32 i;

    gVertexEffectCount = 0;
    for (i = 0; i < 2; i++) {
        gVertexEffects[i] = 0;
    }
}
