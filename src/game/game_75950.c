#include "types.h"

/*
 * Reviewed source unit: src/game/game_75950.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_medium_single_function_units.md
 */

f32 func_10026530(f32);
f32 math_acos_clamped(f32);

f32 math_atan2(f32 arg0, f32 arg1) {
    f32 temp_fa0;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 var_fv1;

    if (arg0 == 0.0f) {
        if (arg1 >= 0.0f) {
            var_fv1 = 0.0f;
        } else {
            var_fv1 = 3.1415927f;
        }
    } else if (arg1 == 0.0f) {
        if (arg0 > 0.0f) {
            var_fv1 = 1.5707964f;
        } else {
            var_fv1 = 4.712389f;
        }
    } else {
        temp_fv0 = func_10026530((arg0 * arg0) + (arg1 * arg1));
        if (arg1 < arg0) {
            temp_fv0_2 = math_acos_clamped(arg1 / temp_fv0);
            var_fv1 = temp_fv0_2;
            if (arg0 < 0.0f) {
                var_fv1 = 6.2831855f - temp_fv0_2;
            }
        } else {
            temp_fa0 = 1.5707964f - math_acos_clamped(arg0 / temp_fv0);
            var_fv1 = temp_fa0;
            if (arg1 < 0.0f) {
                var_fv1 = 3.1415927f - temp_fa0;
            }
            if (var_fv1 < 0.0f) {
                var_fv1 += 6.2831855f;
            }
        }
    }
    return var_fv1;
}
