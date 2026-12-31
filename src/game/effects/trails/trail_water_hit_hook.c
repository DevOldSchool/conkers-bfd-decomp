#include "types.h"

/*
 * Reviewed source unit: src/game/effects/trails/trail_water_hit_hook.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

s32 trail_motion_water_hit_noop(s32 trail, s32 oldX, s32 oldY, s32 oldZ) {
    return 1;
}
