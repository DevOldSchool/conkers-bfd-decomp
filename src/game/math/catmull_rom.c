#include "types.h"

/*
 * Reviewed source unit: src/game/math/catmull_rom.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

f32 math_catmull_rom(f32 *points, s32 index, f32 t) {
    f32 a;
    f32 c;
    f32 b;
    f32 result;

    a = ((((-0.5f * points[index]) + (1.5f * points[index + 1])) + (-1.5f * points[index + 2])) + (points[index + 3] * 0.5f));
    b = (((points[index] + (-2.5f * points[index + 1])) + (2.0f * points[index + 2])) + (points[index + 3] * -0.5f));
    c = ((-0.5f * points[index]) + (points[index + 2] * 0.5f));
    result = (((((a * t) + b) * t) + c) * t);
    result += points[index + 1];
    return result;
}
f32 math_catmull_rom_with_derivative(f32 *points, s32 index, f32 t, f32 *derivative) {
    f32 result;
    f32 c;
    f32 b;
    f32 a;

    a = ((((-0.5f * points[index]) + (1.5f * points[index + 1])) + (-1.5f * points[index + 2])) + (points[index + 3] * 0.5f));
    b = (((points[index] + (-2.5f * points[index + 1])) + (2.0f * points[index + 2])) + (points[index + 3] * -0.5f));
    c = ((-0.5f * points[index]) + (points[index + 2] * 0.5f));
    result = points[index + 1];
    *derivative = ((((a * 3.0f) * t) + (2.0f * b)) * t) + c;
    result = (((((a * t) + b) * t) + c) * t) + result;
    return result;
}
