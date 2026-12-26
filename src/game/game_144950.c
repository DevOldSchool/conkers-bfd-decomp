#include "types.h"

/*
 * Reviewed source unit: src/game/game_144950.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

f32 func_151172D8(void *arg0, f32 arg1);            /* extern */

void func_151174A0(PlacedObject *arg0) {
    arg0->angleZ = func_151172D8(arg0, arg0->angleZ);
}
void func_151174C8(PlacedObject *arg0) {
    arg0->angleY = func_151172D8(arg0, arg0->angleY);
}
