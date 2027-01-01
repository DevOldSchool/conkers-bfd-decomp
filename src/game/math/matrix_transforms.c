#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/math/matrix_transforms.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

/* Call context: matrix_to_fixed: unique active declaration in the allowed source */
/* Call context: matrix_rotate: unique active declaration in the allowed source */
void matrix_to_fixed(void *, s32);
void matrix_rotate(void *, f32, f32, f32);

typedef struct {
    f32 m[4][4];
} TransformMatrix;

void matrix_scale_rotate_translate_fixed(s32 fixedMatrix, f32 angleX, f32 angleY, f32 angleZ, f32 scaleX,
                                         f32 scaleY, f32 scaleZ, f32 x, f32 y, f32 z) {
    TransformMatrix matrix;

    matrix_rotate(&matrix, angleX, angleY, angleZ);
    matrix.m[3][0] = x;
    matrix.m[3][1] = y;
    matrix.m[3][2] = z;
    matrix.m[0][0] *= scaleX;
    matrix.m[0][1] *= scaleX;
    matrix.m[0][2] *= scaleX;
    matrix.m[1][0] *= scaleY;
    matrix.m[1][1] *= scaleY;
    matrix.m[1][2] *= scaleY;
    matrix.m[2][0] *= scaleZ;
    matrix.m[2][1] *= scaleZ;
    matrix.m[2][2] *= scaleZ;
    matrix_to_fixed(&matrix, fixedMatrix);
}
void matrix_rotate(void *, f32, f32, f32);
void matrix_to_fixed(void *, s32);

void matrix_rotate_translate_fixed(s32 fixedMatrix, f32 angleX, f32 angleY, f32 angleZ, f32 x, f32 y, f32 z) {
    TransformMatrix matrix;

    matrix_rotate(&matrix, angleX, angleY, angleZ);
    matrix.m[3][0] = x;
    matrix.m[3][1] = y;
    matrix.m[3][2] = z;
    matrix_to_fixed(&matrix, fixedMatrix);
}
void matrix_scale_translate(TransformMatrix *matrix, f32 scaleX, f32 scaleY, f32 scaleZ, f32 x, f32 y, f32 z) {
    matrix->m[3][0] = x;
    matrix->m[3][1] = y;
    matrix->m[3][2] = z;
    matrix->m[0][0] = matrix->m[0][0] * scaleX;
    matrix->m[0][1] = matrix->m[0][1] * scaleX;
    matrix->m[0][2] = matrix->m[0][2] * scaleX;
    matrix->m[1][0] = matrix->m[1][0] * scaleY;
    matrix->m[1][1] = matrix->m[1][1] * scaleY;
    matrix->m[1][2] = matrix->m[1][2] * scaleY;
    matrix->m[2][0] = matrix->m[2][0] * scaleZ;
    matrix->m[2][1] = matrix->m[2][1] * scaleZ;
    matrix->m[2][2] = matrix->m[2][2] * scaleZ;
}
void matrix_set_scaled_rotation(void *, f32, f32, f32, f32, f32, f32);

void matrix_scale_rotate_translate(TransformMatrix *matrix, f32 angleX, f32 angleY, f32 angleZ,
                   f32 scaleX, f32 scaleY, f32 scaleZ, f32 x, f32 y, f32 z) {
    matrix_set_scaled_rotation(matrix, angleX, angleY, angleZ, scaleX, scaleY, scaleZ);
    matrix->m[3][0] = x;
    matrix->m[3][1] = y;
    matrix->m[3][2] = z;
    matrix->m[0][3] = 0.0f;
    matrix->m[1][3] = 0.0f;
    matrix->m[2][3] = 0.0f;
    matrix->m[3][3] = 1.0f;
}

typedef struct Game71240TransformSource {
    u8 pad0[0x18];
    s16 x;
    s16 y;
    s16 z;
    u8 pad1[0x1A];
    s16 dx;
    s16 dy;
    s16 dz;
} Game71240TransformSource;

void matrix_fixed_get_translation(Vec3f *translation, Game71240TransformSource *source) {
    translation->x = (f32)source->x;
    translation->y = (f32)source->y;
    translation->z = (f32)source->z;
    translation->x = translation->x + ((f32)source->dx * 0.000015258789f);
    translation->y = translation->y + ((f32)source->dy * 0.000015258789f);
    translation->z = translation->z + ((f32)source->dz * 0.000015258789f);
}
f32 sqrtf_runtime(f32);

void matrix_look_at_transform(TransformMatrix *matrix, f32 eyeX, f32 eyeY, f32 eyeZ,
                   f32 targetX, f32 targetY, f32 targetZ, f32 upX, f32 upY, f32 upZ) {
    f32 x;
    f32 y;
    f32 z;
    f32 sideX;
    f32 sideY;
    f32 sideZ;
    f32 invLength;

    x = targetX - eyeX;
    y = targetY - eyeY;
    z = targetZ - eyeZ;
    invLength = -1.0f / sqrtf_runtime((x * x) + (y * y) + (z * z));
    x *= invLength;
    y *= invLength;
    z *= invLength;
    sideX = (upY * z) - (upZ * y);
    sideY = (upZ * x) - (upX * z);
    sideZ = (upX * y) - (upY * x);
    invLength = 1.0f / sqrtf_runtime((sideX * sideX) +
                                   (sideY * sideY) +
                                   (sideZ * sideZ));
    sideX *= invLength;
    sideY *= invLength;
    sideZ *= invLength;
    upX = (y * sideZ) - (z * sideY);
    upY = (z * sideX) - (x * sideZ);
    upZ = (x * sideY) - (y * sideX);
    invLength = 1.0f / sqrtf_runtime((upX * upX) + (upY * upY) + (upZ * upZ));
    upX *= invLength;
    upY *= invLength;
    upZ *= invLength;
    matrix->m[0][0] = sideX;
    matrix->m[1][0] = upX;
    matrix->m[2][0] = x;
    matrix->m[3][0] = eyeX;
    matrix->m[0][1] = sideY;
    matrix->m[1][1] = upY;
    matrix->m[2][1] = y;
    matrix->m[3][1] = eyeY;
    matrix->m[0][2] = sideZ;
    matrix->m[1][2] = upZ;
    matrix->m[2][2] = z;
    matrix->m[3][2] = eyeZ;
    matrix->m[0][3] = 0.0f;
    matrix->m[1][3] = 0.0f;
    matrix->m[2][3] = 0.0f;
    matrix->m[3][3] = 1.0f;
}
