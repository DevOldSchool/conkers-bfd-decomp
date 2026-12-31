#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/math/vector_math.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

/* Numerator and denominator coefficients of the two rational approximations.
 * The last word of gMathAsinEndDenominator is zero and no code reads it; the unit's literals
 * follow it directly.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const f32 gMathAsinNumerator[6] = { 0.0f, 3.619551f, -6.46686f, 3.510708f, -0.564392f, 0.005872f };
const f32 gMathAsinDenominator[5] = { 21.717304f, -48.572906f, 37.104923f, -11.031849f, 1.0f };
const f32 gMathAsinEndNumerator[4] = { 0.0f, -3.184574f, 3.210297f, -0.607724f };
const f32 gMathAsinEndDenominator[5] = { -19.107447f, 27.86013f, -11.065337f, 1.0f, 0.0f };

void matrix_decompose(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void matrix_multiply(void *, void *, void *);
void matrix_identity(void *);
void matrix_rotate(void *, f32, f32, f32);

void matrix_invert_rigid(u8 *matrix, void *inverse) {
    struct {
        u8 inverseZY[0x40];
        u8 inverseZ[0x40];
        u8 identity[0x40];
        u8 rotationZ[0x40];
        u8 rotationY[0x40];
        u8 rotationX[0x40];
        f32 angleZ;
        f32 angleY;
        f32 angleX;
        f32 scaleZ;
        f32 scaleY;
        f32 scaleX;
        f32 translationZ;
        f32 translationY;
        f32 translationX;
    } locals;

    matrix_decompose(matrix, (s32)&locals.translationX, (s32)&locals.translationY,
                  (s32)&locals.translationZ, (s32)&locals.angleX,
                  (s32)&locals.angleY, (s32)&locals.angleZ,
                  (s32)&locals.scaleX, (s32)&locals.scaleY,
                  (s32)&locals.scaleZ);
    matrix_identity(locals.identity);
    *(f32 *)(locals.identity + 0x30) = -locals.translationX;
    *(f32 *)(locals.identity + 0x34) = -locals.translationY;
    *(f32 *)(locals.identity + 0x38) = -locals.translationZ;
    matrix_rotate(locals.rotationX, -locals.angleX, 0.0f, 0.0f);
    matrix_rotate(locals.rotationY, 0.0f, -locals.angleY, 0.0f);
    matrix_rotate(locals.rotationZ, 0.0f, 0.0f, -locals.angleZ);
    matrix_multiply(locals.identity, locals.rotationZ, locals.inverseZ);
    matrix_multiply(locals.inverseZ, locals.rotationY, locals.inverseZY);
    matrix_multiply(locals.inverseZY, locals.rotationX, inverse);
}
/*
 * This unit's .data from 0x80085FD0 to 0x80085FF0: the constants of math_asin's
 * arcsine: +-1, +-pi/4, +-pi/2 and the sqrt(3)/2 range split.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
f32 gMathAsinMaxInput = 1.0f;
f32 gMathAsinMinInput = -1.0f;
f32 gMathAsinQuarterPi = 0.785398f;
f32 gMathAsinHalfPi = 1.570796f;
f32 gMathAsinNegQuarterPi = -0.785398f;
f32 gMathAsinNegHalfPi = -1.570796f;
f32 gMathAsinRootThreshold = 0.866025f;
f32 fabsf(f32);
f32 sqrtf(f32);
#pragma intrinsic(fabsf)
#pragma intrinsic(sqrtf)

f32 math_asin(f32 sine) {
    s32 word;
    s32 exponent;
    f32 square;
    f32 reduced;
    f32 numerator;
    f32 denominator;
    f32 root;
    f32 correction;

    word = *(s32 *)&sine;
    exponent = (word >> 23) & 0xFF;
    if (exponent < 126) {
        if (exponent >= 99) {
            square = sine * sine;
            numerator = ((((gMathAsinNumerator[5] * square + gMathAsinNumerator[4]) * square
                         + gMathAsinNumerator[3]) * square + gMathAsinNumerator[2]) * square
                         + gMathAsinNumerator[1]);
            denominator = ((((square + gMathAsinDenominator[3]) * square
                           + gMathAsinDenominator[2]) * square + gMathAsinDenominator[1]) * square
                           + gMathAsinDenominator[0]);
            return ((square * numerator) * sine) / denominator + sine;
        }
        return sine;
    }
    if (exponent < 127) {
        square = fabsf(sine);
        if (square < gMathAsinRootThreshold) {
            square = sine * sine;
            reduced = (square + square) - gMathAsinMaxInput;
            square = reduced * reduced;
            numerator = ((((gMathAsinNumerator[5] * square + gMathAsinNumerator[4]) * square
                         + gMathAsinNumerator[3]) * square + gMathAsinNumerator[2]) * square
                         + gMathAsinNumerator[1]);
            denominator = ((((square + gMathAsinDenominator[3]) * square
                           + gMathAsinDenominator[2]) * square + gMathAsinDenominator[1]) * square
                           + gMathAsinDenominator[0]);
            correction = ((square * numerator) * reduced) / denominator + reduced;
            if (word > 0) {
                return 0.5f * correction + gMathAsinQuarterPi;
            }
            return gMathAsinNegQuarterPi - 0.5f * correction;
        }
        reduced = (gMathAsinMaxInput - square) * 0.5f;
        root = sqrtf(reduced);
        numerator = ((gMathAsinEndNumerator[3] * reduced + gMathAsinEndNumerator[2]) * reduced
                     + gMathAsinEndNumerator[1]);
        denominator = ((reduced + gMathAsinEndDenominator[2]) * reduced
                       + gMathAsinEndDenominator[1]) * reduced + gMathAsinEndDenominator[0];
        correction = ((reduced * numerator) * root) / denominator + root;
        if (word > 0) {
            return gMathAsinHalfPi - (correction + correction);
        }
        return (correction + correction) + gMathAsinNegHalfPi;
    }
    if (sine != sine) {
        return 0.0f;
    }
    if (sine == gMathAsinMaxInput) {
        return gMathAsinHalfPi;
    }
    if (sine == gMathAsinMinInput) {
        return gMathAsinNegHalfPi;
    }
    return 0.0f;
}
void vector_add(Vec3f *left, Vec3f *right, Vec3f *sum) {
    sum->x = left->x + right->x;
    sum->y = left->y + right->y;
    sum->z = left->z + right->z;
}
void vector_subtract_second(Vec3f *left, Vec3f *right, Vec3f *difference) {
    difference->x = (left->x - right->x);
    difference->y = (left->y - right->y);
    difference->z = (left->z - right->z);
}
void vector_subtract(void *start, void *end, void *difference) {
    ((Vec3f *)difference)->x = ((Vec3f *)end)->x - ((Vec3f *)start)->x;
    ((Vec3f *)difference)->y = ((Vec3f *)end)->y - ((Vec3f *)start)->y;
    ((Vec3f *)difference)->z = ((Vec3f *)end)->z - ((Vec3f *)start)->z;
}


f32 vector_get_yaw_degrees(f32 *vector) {
    f32 z;
    f32 length;
    f32 angle;
    z = vector[2];
    length = sqrtf((vector[0] * vector[0]) + (z * z));
    if (length == 0.0f) {
        return 0.0f;
    }
    angle = (-vector[0]) / length;
    angle = math_asin(angle);
    if (vector[2] > 0.0f) {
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

f32 math_asin_byte(f32, f32);                        /* extern */

s32 vector_get_yaw_byte(void *vector) {
    f32 lengthOrSine;
    f32 x;
    f32 z;
    s32 baseAngle;
    s32 yaw;

    x = ((Vec3f *)vector)->x;
    z = ((Vec3f *)vector)->z;
    lengthOrSine = sqrtf((x * x) + (z * z));
    if (lengthOrSine == 0.0f) {
        return 0;
    }
    lengthOrSine = x / lengthOrSine;
    baseAngle = (s32) math_asin_byte(lengthOrSine, x);
    yaw = baseAngle;
    if (((Vec3f *)vector)->z > 0.0f) {
        if (baseAngle < 0x40) {
            yaw = 0x80 - baseAngle;
        } else {
            yaw = 0x180 - baseAngle;
        }
    }
    return yaw;
}
void vector_scale(void *vector, f32 scale, void *result) {
    ((Vec3f *)result)->x = (f32) (((Vec3f *)vector)->x * scale);
    ((Vec3f *)result)->y = (f32) (((Vec3f *)vector)->y * scale);
    ((Vec3f *)result)->z = (f32) (((Vec3f *)vector)->z * scale);
}
f32 vector_magnitude(void *);

void vector_normalize_or_zero(void *vector, void *result) {
    f32 length;
    f32 inverseLength;

    length = vector_magnitude(vector);
    inverseLength = length;
    if (length != 0.0f) {
        inverseLength = 1.0f / length;
    }
    ((Vec3f *)result)->x = (f32) (((Vec3f *)vector)->x * inverseLength);
    ((Vec3f *)result)->y = (f32) (((Vec3f *)vector)->y * inverseLength);
    ((Vec3f *)result)->z = (f32) (((Vec3f *)vector)->z * inverseLength);
}
void vector_get_direction(Vec3f *start, Vec3f *end, Vec3f *direction) {
    direction->x = end->x - start->x;
    direction->y = end->y - start->y;
    direction->z = end->z - start->z;
    vector_normalize_or_zero(direction, direction);
}
