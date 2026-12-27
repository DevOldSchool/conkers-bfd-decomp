#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_3F3D0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_units_3D6F0_3FC30.md
 */

void *memcpy(void *, const void *, u32);

void zone_ambient_start_bright_red_flicker(s32 arg0) {
    f32 sp34[3];
    TimedEffect *temp_v0;

    sp34[0] = 50.0f;
    sp34[1] = 50.0f;
    sp34[2] = 0.0f;
    temp_v0 = timer_callback_object_create(0x12C, -1, 0x47, -1, 0, 0, 0xC, 0xFF, 1);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 1, sp34, 0xC);
    }
}
