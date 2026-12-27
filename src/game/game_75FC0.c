#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_75FC0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

/* Numerator and denominator coefficients of the two rational approximations.
 * The last word of D_8009905C is zero and no code reads it; the unit's literals
 * follow it directly.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const f32 D_80099020[6] = { 0.0f, 3.619551f, -6.46686f, 3.510708f, -0.564392f, 0.005872f };
const f32 D_80099038[5] = { 21.717304f, -48.572906f, 37.104923f, -11.031849f, 1.0f };
const f32 D_8009904C[4] = { 0.0f, -3.184574f, 3.210297f, -0.607724f };
const f32 D_8009905C[5] = { -19.107447f, 27.86013f, -11.065337f, 1.0f, 0.0f };

void matrix_decompose(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void matrix_multiply(void *, void *, void *);
void matrix_identity(void *);
void matrix_rotate(void *, f32, f32, f32);

void matrix_invert_rigid(u8 *arg0, void *arg1) {
    struct {
        u8 sp34[0x40];
        u8 sp74[0x40];
        u8 spB4[0x40];
        u8 spF4[0x40];
        u8 sp134[0x40];
        u8 sp174[0x40];
        f32 sp1B4;
        f32 sp1B8;
        f32 sp1BC;
        f32 sp1C0;
        f32 sp1C4;
        f32 sp1C8;
        f32 sp1CC;
        f32 sp1D0;
        f32 sp1D4;
    } locals;

    matrix_decompose(arg0, (s32)&locals.sp1D4, (s32)&locals.sp1D0,
                  (s32)&locals.sp1CC, (s32)&locals.sp1BC,
                  (s32)&locals.sp1B8, (s32)&locals.sp1B4,
                  (s32)&locals.sp1C8, (s32)&locals.sp1C4,
                  (s32)&locals.sp1C0);
    matrix_identity(locals.spB4);
    *(f32 *)(locals.spB4 + 0x30) = -locals.sp1D4;
    *(f32 *)(locals.spB4 + 0x34) = -locals.sp1D0;
    *(f32 *)(locals.spB4 + 0x38) = -locals.sp1CC;
    matrix_rotate(locals.sp174, -locals.sp1BC, 0.0f, 0.0f);
    matrix_rotate(locals.sp134, 0.0f, -locals.sp1B8, 0.0f);
    matrix_rotate(locals.spF4, 0.0f, 0.0f, -locals.sp1B4);
    matrix_multiply(locals.spB4, locals.spF4, locals.sp74);
    matrix_multiply(locals.sp74, locals.sp134, locals.sp34);
    matrix_multiply(locals.sp34, locals.sp174, arg1);
}
/*
 * This unit's .data from 0x80085FD0 to 0x80085FF0: the constants of math_asin's
 * arcsine: +-1, +-pi/4, +-pi/2 and the sqrt(3)/2 range split.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
f32 D_80085FD0 = 1.0f;
f32 D_80085FD4 = -1.0f;
f32 D_80085FD8 = 0.785398f;
f32 D_80085FDC = 1.570796f;
f32 D_80085FE0 = -0.785398f;
f32 D_80085FE4 = -1.570796f;
f32 D_80085FE8 = 0.866025f;
f32 fabsf(f32);
f32 sqrtf(f32);
#pragma intrinsic(fabsf)
#pragma intrinsic(sqrtf)

f32 math_asin(f32 arg0) {
    s32 word;
    s32 exponent;
    f32 square;
    f32 reduced;
    f32 numerator;
    f32 denominator;
    f32 root;
    f32 correction;

    word = *(s32 *)&arg0;
    exponent = (word >> 23) & 0xFF;
    if (exponent < 126) {
        if (exponent >= 99) {
            square = arg0 * arg0;
            numerator = ((((D_80099020[5] * square + D_80099020[4]) * square + D_80099020[3]) * square + D_80099020[2]) * square + D_80099020[1]);
            denominator = ((((square + D_80099038[3]) * square + D_80099038[2]) * square + D_80099038[1]) * square + D_80099038[0]);
            return ((square * numerator) * arg0) / denominator + arg0;
        }
        return arg0;
    }
    if (exponent < 127) {
        square = fabsf(arg0);
        if (square < D_80085FE8) {
            square = arg0 * arg0;
            reduced = (square + square) - D_80085FD0;
            square = reduced * reduced;
            numerator = ((((D_80099020[5] * square + D_80099020[4]) * square + D_80099020[3]) * square + D_80099020[2]) * square + D_80099020[1]);
            denominator = ((((square + D_80099038[3]) * square + D_80099038[2]) * square + D_80099038[1]) * square + D_80099038[0]);
            correction = ((square * numerator) * reduced) / denominator + reduced;
            if (word > 0) {
                return 0.5f * correction + D_80085FD8;
            }
            return D_80085FE0 - 0.5f * correction;
        }
        reduced = (D_80085FD0 - square) * 0.5f;
        root = sqrtf(reduced);
        numerator = ((D_8009904C[3] * reduced + D_8009904C[2]) * reduced + D_8009904C[1]);
        denominator = ((reduced + D_8009905C[2]) * reduced + D_8009905C[1]) * reduced + D_8009905C[0];
        correction = ((reduced * numerator) * root) / denominator + root;
        if (word > 0) {
            return D_80085FDC - (correction + correction);
        }
        return (correction + correction) + D_80085FE4;
    }
    if (arg0 != arg0) {
        return 0.0f;
    }
    if (arg0 == D_80085FD0) {
        return D_80085FDC;
    }
    if (arg0 == D_80085FD4) {
        return D_80085FE4;
    }
    return 0.0f;
}
void vector_add(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2) {
    arg2->x = arg0->x + arg1->x;
    arg2->y = arg0->y + arg1->y;
    arg2->z = arg0->z + arg1->z;
}
void vector_subtract_reversed(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2) {
    arg2->x = (arg0->x - arg1->x);
    arg2->y = (arg0->y - arg1->y);
    arg2->z = (arg0->z - arg1->z);
}
void vector_subtract(void *arg0, void *arg1, void *arg2) {
    ((Vec3f *)arg2)->x = ((Vec3f *)arg1)->x - ((Vec3f *)arg0)->x;
    ((Vec3f *)arg2)->y = ((Vec3f *)arg1)->y - ((Vec3f *)arg0)->y;
    ((Vec3f *)arg2)->z = ((Vec3f *)arg1)->z - ((Vec3f *)arg0)->z;
}


f32 vector_get_yaw_degrees(f32 *arg0) {
    f32 z;
    f32 length;
    f32 angle;
    z = arg0[2];
    length = sqrtf((arg0[0] * arg0[0]) + (z * z));
    if (length == 0.0f) {
        return 0.0f;
    }
    angle = (-arg0[0]) / length;
    angle = math_asin(angle);
    if (arg0[2] > 0.0f) {
        angle = 270.0f - (angle * 57.295776f);
    } else {
        angle = (angle * 57.295776f) + 90.0f;
    }
    angle -= 90.0f;
    if (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

f32 func_15048864(f32, f32);                        /* extern */

s32 vector_get_yaw_byte(void *arg0) {
    f32 temp_fa0;
    f32 temp_fa1;
    f32 temp_fv1;
    s32 temp_ft3;
    s32 var_v1;

    temp_fa1 = ((Vec3f *)arg0)->x;
    temp_fv1 = ((Vec3f *)arg0)->z;
    temp_fa0 = sqrtf((temp_fa1 * temp_fa1) + (temp_fv1 * temp_fv1));
    if (temp_fa0 == 0.0f) {
        return 0;
    }
    temp_fa0 = temp_fa1 / temp_fa0;
    temp_ft3 = (s32) func_15048864(temp_fa0, temp_fa1);
    var_v1 = temp_ft3;
    if (((Vec3f *)arg0)->z > 0.0f) {
        if (temp_ft3 < 0x40) {
            var_v1 = 0x80 - temp_ft3;
        } else {
            var_v1 = 0x180 - temp_ft3;
        }
    }
    return var_v1;
}
void vector_scale(void *arg0, f32 arg1, void *arg2) {
    ((Vec3f *)arg2)->x = (f32) (((Vec3f *)arg0)->x * arg1);
    ((Vec3f *)arg2)->y = (f32) (((Vec3f *)arg0)->y * arg1);
    ((Vec3f *)arg2)->z = (f32) (((Vec3f *)arg0)->z * arg1);
}
f32 vector_magnitude();                                /* extern */

void vector_normalize_or_zero(void *arg0, void *arg1) {
    f32 temp_fv0;
    f32 var_fv1;

    temp_fv0 = vector_magnitude();
    var_fv1 = temp_fv0;
    if (temp_fv0 != 0.0f) {
        var_fv1 = 1.0f / temp_fv0;
    }
    ((Vec3f *)arg1)->x = (f32) (((Vec3f *)arg0)->x * var_fv1);
    ((Vec3f *)arg1)->y = (f32) (((Vec3f *)arg0)->y * var_fv1);
    ((Vec3f *)arg1)->z = (f32) (((Vec3f *)arg0)->z * var_fv1);
}
void vector_get_direction(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2) {
    arg2->x = arg1->x - arg0->x;
    arg2->y = arg1->y - arg0->y;
    arg2->z = arg1->z - arg0->z;
    vector_normalize_or_zero(arg2, arg2);
}
