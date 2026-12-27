#include "types.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_1A6300.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_single_function_units_up_to_256_bytes.md
 */


s32 func_15178E50(s32 level) {
    if (gSceneHeader->unk_14 == 1) {
        s32 value = (s32) gCameras->position.y;
        if (gSceneHeader->threshold < value) {
            return 1;
        }
    }
    return 0;
}
