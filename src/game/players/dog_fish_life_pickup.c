#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/players/dog_fish_life_pickup.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_helper_pairs.md
 */

s32 dog_fish_pickup_cutscene_active(void) {
    if ((gCutsceneState[0] == 1) && ((gCutsceneIndex[0] == 0xB) || (gCutsceneIndex[0] == 0xC) || (gCutsceneIndex[0] == 0xD))) {
        return 1;
    }
    return 0;
}
s32 dog_fish_pickup_cutscene_active();                                /* extern */

s32 dog_fish_life_pickup_update(s32 effect) {
    if (dog_fish_pickup_cutscene_active() != 0) {
        return 0;
    }
    return gLifePickupMatrixCallback(effect);
}
s32 dog_fish_life_model_update(ModelEffect *effect) {
    if (dog_fish_pickup_cutscene_active() != 0) {
        effect->flags = (effect->flags | 0x20000);
    } else {
        effect->flags = (s32)(effect->flags & 0xFFFDFFFF);
    }
    return 1;
}
