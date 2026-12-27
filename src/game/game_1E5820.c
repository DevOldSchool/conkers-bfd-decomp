#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1E5820.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md
 */

void func_151B8370(void *arg0) {
    s32 *temp_v0;
    s32 temp_a1;

    temp_v0 = ((TrailEffect *)arg0)->data;
    temp_a1 = *temp_v0;
    if (temp_a1 != 0) {
        effect_destroy((void *)temp_a1);
    }
}
void func_151B83A0(void *arg0) {
    func_151B8370(arg0);
    trail_effect_free_later(arg0);
}
void func_151B83CC(void *arg0) {
    func_151B8370(arg0);
    trail_effect_free(arg0);
}
