#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_75E60.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_final_compact_units.md
 */

f32 math_cos_byte(u8 arg0) {
    f32 value;
    s32 index;

    index = arg0;
    if (arg0 >= 0x41) {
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
        value = gMathCosTable[arg0];
    }
    return value;
}
f32 math_sin_byte(u8 arg0) {
    return math_cos_byte(arg0 - 0x40);
}
f32 math_angle_difference(f32 arg0, f32 arg1) {
    f32 temp_fv0 = arg0 - arg1;
    if (temp_fv0 > 180.0f) {
        arg0 -= 360.0f;
    } else if (temp_fv0 <= -180.0f) {
        arg1 -= 360.0f;
    }
    return arg1 - arg0;
}

s32 func_15048AD0(s32 arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = arg0 - arg1;
    if (temp_v0 >= 0xB5) {
        arg0 -= 0x168;
    } else if (temp_v0 < -0xB3) {
        arg1 -= 0x168;
    }
    return arg1 - arg0;
}
