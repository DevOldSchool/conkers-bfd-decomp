#include "types.h"

/*
 * Reviewed source unit: src/game/effects/ground/dust_color_by_z.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */


void dust_get_color_at_z(f32 arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    f32 temp_fv0;
    f32 temp_fv0_2;

    if (arg0 > 0.0f) {
        *arg1 = 255.0f;
        *arg2 = 255.0f;
        *arg3 = 255.0f;
        return;
    }
    if (-1463.2023f < arg0) {
        temp_fv0 = -arg0 * 0.0006834325f;
        *arg1 = 255.0f - (temp_fv0 * 83.0f);
        *arg2 = 255.0f - (temp_fv0 * 113.0f);
        *arg3 = 255.0f - (temp_fv0 * 173.0f);
        return;
    }
    temp_fv0_2 = -(arg0 + 1463.2023f) * 0.00050753274f;
    *arg1 = 172.0f - (temp_fv0_2 * 50.0f);
    *arg2 = 142.0f - (temp_fv0_2 * 42.0f);
    *arg3 = 82.0f - (temp_fv0_2 * -1.0f);
}
