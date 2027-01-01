#include "types.h"

/*
 * Reviewed source unit: src/game/math/math_atan2.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_medium_single_function_units.md
 */

f32 sqrtf_runtime(f32);
f32 math_acos_clamped(f32);

f32 math_atan2(f32 y, f32 x) {
    f32 asinY;
    f32 radius;
    f32 acosX;
    f32 radians;

    if (y == 0.0f) {
        if (x >= 0.0f) {
            radians = 0.0f;
        } else {
            radians = 3.1415927f;
        }
    } else if (x == 0.0f) {
        if (y > 0.0f) {
            radians = 1.5707964f;
        } else {
            radians = 4.712389f;
        }
    } else {
        radius = sqrtf_runtime((y * y) + (x * x));
        if (x < y) {
            acosX = math_acos_clamped(x / radius);
            radians = acosX;
            if (y < 0.0f) {
                radians = 6.2831855f - acosX;
            }
        } else {
            asinY = 1.5707964f - math_acos_clamped(y / radius);
            radians = asinY;
            if (x < 0.0f) {
                radians = 3.1415927f - asinY;
            }
            if (radians < 0.0f) {
                radians += 6.2831855f;
            }
        }
    }
    return radians;
}
