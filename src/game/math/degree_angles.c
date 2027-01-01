#include "types.h"

/*
 * Reviewed source unit: src/game/math/degree_angles.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_multi_function_units.md
 */

f32 math_angle_difference(f32 arg0, f32 arg1);

f32 math_lerp_degrees(f32 fraction, f32 start, f32 end) {
    f32 difference = math_angle_difference(start, end);
    f32 step = difference * fraction;

    return start + step;
}
void math_wrap_degrees_in_place(f32 *degrees) {
    while (*degrees < 0.0f) {
        *degrees += 360.0f;
    }
    while (*degrees >= 360.0f) {
        *degrees -= 360.0f;
    }
}
