#include "types.h"

/*
 * Reviewed source unit: src/game/math/clamped_inverse_trig.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_compact_multi_function_units.md
 */

u32 math_acos_fixed(s16);                             /* extern */

f32 math_acos_clamped(f32 cosine) {
    s16 fixedCosine;

    if (cosine >= 1.0f) {
        fixedCosine = 0x7FFF;
    } else if (cosine <= -1.0f) {
        fixedCosine = -0x7FFF;
    } else {
        fixedCosine = (s16) (s32) (cosine * 32767.0f);
    }
    return (f32) math_acos_fixed(fixedCosine) * 0.000047937632f;
}
s32 math_asin_fixed(s16);                             /* extern */

f32 math_asin_clamped(f32 sine) {
    s16 fixedSine;

    if (sine >= 1.0f) {
        fixedSine = 0x7FFF;
    } else if (sine <= -1.0f) {
        fixedSine = -0x7FFF;
    } else {
        fixedSine = (s16) (s32) (sine * 32767.0f);
    }
    return (f32) math_asin_fixed(fixedSine) * 0.000047937632f;
}
