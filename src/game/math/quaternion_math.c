#include "types.h"

/*
 * Reviewed source unit: src/game/math/quaternion_math.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_preserved_helper_groups.md
 */

void quaternion_align_sign(f32 *reference, f32 *quaternion) {
    f32 dot;

    dot = (reference[0] * quaternion[0]) + (reference[1] * quaternion[1]) +
          (reference[2] * quaternion[2]) + (reference[3] * quaternion[3]);
    if (dot < 0.0f) {
        quaternion[0] = -quaternion[0];
        quaternion[1] = -quaternion[1];
        quaternion[2] = -quaternion[2];
        quaternion[3] = -quaternion[3];
    }
}
typedef struct {
    s32 indices[3];
} QuaternionAxisCycle;

f32 sqrtf_runtime(f32);
/*
 * This unit's .data from 0x80085FF0 to 0x80086000: the next-axis cycle {1, 2, 0} that
 * quaternion_from_matrix copies when it picks the largest diagonal element.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
QuaternionAxisCycle gQuaternionNextAxis = { { 1, 2, 0 } };

void quaternion_from_matrix(f32 matrix[4][4], f32 *result) {
    f32 root;
    s32 i;
    s32 j;
    s32 k;

    root = matrix[0][0] + matrix[1][1] + matrix[2][2] + 1.0f;
    if (0.01f < root) {
        f32 scale;

        root = sqrtf_runtime(root);
        scale = 0.5f / root;
        result[0] = root * 0.5f;
        result[1] = (matrix[1][2] - matrix[2][1]) * scale;
        result[2] = (matrix[2][0] - matrix[0][2]) * scale;
        result[3] = (matrix[0][1] - matrix[1][0]) * scale;
    } else {
        QuaternionAxisCycle cycle;
        f32 scale;

        cycle = gQuaternionNextAxis;
        i = 0;
        if (matrix[0][0] < matrix[1][1]) {
            i = 1;
        }
        if (matrix[i][i] < matrix[2][2]) {
            i = 2;
        }
        j = cycle.indices[i];
        k = cycle.indices[j];
        root = sqrtf_runtime((matrix[i][i] - matrix[j][j] - matrix[k][k]) + 1.0f);
        scale = 0.5f / root;
        result[i + 1] = root * 0.5f;
        result[0] = (matrix[j][k] - matrix[k][j]) * scale;
        result[j + 1] = (matrix[i][j] + matrix[j][i]) * scale;
        result[k + 1] = (matrix[i][k] + matrix[k][i]) * scale;
    }
}
/* Call context: sinf: unique active project prototype */
/* Call context: math_acos_clamped: unique active project prototype */
f32 sinf(f32);
f32 math_acos_clamped(f32);

void quaternion_slerp(f32 *q0, f32 *q1, f32 t, f32 *out) {
    f32 dot;
    f32 inv;

    dot = q0[0] * q1[0] + q0[1] * q1[1] + q0[2] * q1[2] + q0[3] * q1[3];
    if (dot < -0.99999f) {
        inv = 1.0f - t;
        out[0] = inv * q0[0] - q1[0] * t;
        out[1] = inv * q0[1] - q1[1] * t;
        out[2] = inv * q0[2] - q1[2] * t;
        out[3] = inv * q0[3] - q1[3] * t;
    } else if (dot <= 0.99999f) {
        f32 angleA;
        f32 angleB;
        f32 sinTheta;
        f32 scale0;
        f32 theta;
        f32 scale1;

        theta = math_acos_clamped(dot);
        angleA = (1.0f - t) * theta;
        angleB = t * theta;
        sinTheta = sinf(theta);
        scale0 = sinf(angleA) / sinTheta;
        scale1 = sinf(angleB) / sinTheta;
        out[0] = scale0 * q0[0] + q1[0] * scale1;
        out[1] = scale0 * q0[1] + q1[1] * scale1;
        out[2] = scale0 * q0[2] + q1[2] * scale1;
        out[3] = scale0 * q0[3] + q1[3] * scale1;
    } else {
        inv = 1.0f - t;
        out[0] = inv * q0[0] + q1[0] * t;
        out[1] = inv * q0[1] + q1[1] * t;
        out[2] = inv * q0[2] + q1[2] * t;
        out[3] = inv * q0[3] + q1[3] * t;
    }
}
void quaternion_to_matrix(f32 *q, f32 m[4][4]) {
    f32 scale;
    f32 scaledX;
    f32 scaledY;
    f32 scaledZ;
    f32 wx;
    f32 wy;
    f32 wz;
    f32 xx;
    f32 xy;
    f32 xz;
    f32 yy;
    f32 yz;
    f32 zz;

    scale = 2.0f / (q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);
    scaledX = q[1] * scale;
    scaledY = q[2] * scale;
    scaledZ = q[3] * scale;
    wx = q[0] * scaledX;
    wy = q[0] * scaledY;
    wz = q[0] * scaledZ;
    xx = q[1] * scaledX;
    xy = q[1] * scaledY;
    xz = q[1] * scaledZ;
    yy = q[2] * scaledY;
    yz = q[2] * scaledZ;
    zz = q[3] * scaledZ;
    m[0][0] = 1.0f - (yy + zz);
    m[0][1] = xy + wz;
    m[0][2] = xz - wy;
    m[1][0] = xy - wz;
    m[1][1] = 1.0f - (xx + zz);
    m[1][2] = yz + wx;
    m[2][0] = xz + wy;
    m[2][1] = yz - wx;
    m[2][2] = 1.0f - (xx + yy);
    m[0][3] = 0.0f;
    m[1][3] = 0.0f;
    m[2][3] = 0.0f;
    m[3][3] = 1.0f;
}
