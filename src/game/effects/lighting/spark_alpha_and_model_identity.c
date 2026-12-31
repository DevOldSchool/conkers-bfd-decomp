#include "types.h"
#define F3DEX_GBI_2
#include "PR/gbi.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/lighting/spark_alpha_and_model_identity.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */


s32 spark_model_alpha_from_light(void *model) {
    {
        f32 range = (f32)(*(LightEffect **)((ModelEffect *)model + 1))->light->range;
        ((ModelEffect *)model)->alpha = (u32)(range * 2.2970002f);
    }
    return 1;
}
void *memcpy(void *, const void *, u32);

s32 model_effect_set_identity_matrix(void *matrix, s32 model) {
    memcpy(matrix, &gMatrixIdentity, sizeof(Mtx));
    return 1;
}
