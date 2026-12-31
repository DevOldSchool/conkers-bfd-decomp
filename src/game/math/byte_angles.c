#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/math/byte_angles.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_final_compact_units.md
 */

f32 math_cos_byte(u8 angle) {
    f32 value;
    s32 index;

    index = angle;
    if (angle >= 0x41) {
        if (index >= 0x81) {
            if (index >= 0xC1) {
                value = gMathCosTable[0x100 - index];
            } else {
                value = -gMathCosTable[index - 0x80];
            }
        } else {
            value = -gMathCosTable[0x80 - index];
        }
    } else {
        value = gMathCosTable[angle];
    }
    return value;
}
f32 math_sin_byte(u8 angle) {
    return math_cos_byte(angle - 0x40);
}
f32 math_angle_difference(f32 fromDegrees, f32 toDegrees) {
    f32 difference = fromDegrees - toDegrees;
    if (difference > 180.0f) {
        fromDegrees -= 360.0f;
    } else if (difference <= -180.0f) {
        toDegrees -= 360.0f;
    }
    return toDegrees - fromDegrees;
}

s32 math_angle_difference_int(s32 fromDegrees, s32 toDegrees) {
    s32 difference;

    difference = fromDegrees - toDegrees;
    if (difference >= 0xB5) {
        fromDegrees -= 0x168;
    } else if (difference < -0xB3) {
        toDegrees -= 0x168;
    }
    return toDegrees - fromDegrees;
}
