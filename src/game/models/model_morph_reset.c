#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/models/model_morph_reset.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_units_up_to_64_bytes.md
 */

void model_morph_cache_reset(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        gModelMorphCache[i] = NULL;
    }
}
