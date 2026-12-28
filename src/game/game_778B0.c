#include "types.h"

/*
 * Reviewed source unit: src/game/game_778B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

f32 func_1504A2B0(f32, f32);
f32 func_1504A620(f32);

f32 math_pow(f32 value, f32 exponent) {
    f32 base;
    f32 result;

    if ((value != 0.0f) && (exponent == 0.0f)) {
        return 1.0f;
    }
    if (value == 0.0f) {
        return 0.0f;
    }
    if (((value == 0.0f) && (exponent == 0.0f)) ||
        ((value < 0.0f) && (exponent != (f32) (s32) exponent))) {
        return 0.0f;
    }
    if (exponent != (f32) (s32) exponent) {
        value = func_1504A2B0(func_1504A620(value) * exponent, exponent);
    } else if (exponent > 0.0f) {
        base = value;
        exponent--;
        while (exponent--) {
            value *= base;
        }
    } else {
        result = 1.0f;
        while (exponent++) {
            result /= value;
        }
        value = result;
    }
    return value;
}
