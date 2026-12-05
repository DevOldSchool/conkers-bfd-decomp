#include "types.h"

/*
 * Reviewed source unit: src/game/game_D0960.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parser_actor_state_groups.md
 */

typedef struct Game0D0960Cylinder {
    s16 position[3];
    s16 radius;
    s16 height;
    u8 unk_A[2];
    f32 rotationX;
    f32 rotationY;
    u8 unk_14[0x10];
    f32 sinY, cosY;
    f32 sinX, cosX;
} Game0D0960Cylinder;

s32 func_150A3504(Game0D0960Cylinder *arg0, f32 *arg1, f32 *arg2, f32 *arg3);

s32 func_150A34B0(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    s32 var_v0;

    if (*(u8 *)((u8 *)arg0 + 0x14) == 1) {
        return 0;
    }
    var_v0 = 0;
    if (!(*(u8 *)((u8 *)arg0 + 0x15) & 3)) {
        return func_150A3504(arg0, arg1, arg2, arg3);
    }
    return var_v0;
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
/* Call context: func_150AD780: unique active project prototype */
/* Call context: func_150AD78C: unique active project prototype */
f32 func_150AD780(f32);
f32 func_150AD78C(f32);

extern f32 D_8009F674;
extern f32 D_8009F678;

s32 func_150A3504(Game0D0960Cylinder *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    s32 i;
    f32 t;
    f32 tmin;
    f32 tmax;
    f32 points[2][3];
    f32 s;
    f32 c;
    f32 angle;
    f32 dx, dy, dz;
    f32 dir[3];
    f32 start[3];
    f32 discriminant;
    f32 b;
    f32 a;
    f32 sq;
    f32 near;
    f32 far;
    f32 scale;

    dx = arg1[0] - arg0->position[0];
    dy = arg1[1] - arg0->position[1];
    dz = arg1[2] - arg0->position[2];
    for (i = 0; i < 2; i++) {
        c = arg0->cosX;
        s = arg0->sinX;
        points[i][0] = dx * c - dz * s;
        dz = dz * c + dx * s;
        c = arg0->cosY;
        s = arg0->sinY;
        points[i][2] = dz * c - dy * s;
        points[i][1] = dy * c + dz * s;
        if (i == 0) {
            dx = arg2[0] - arg0->position[0];
            dy = arg2[1] - arg0->position[1];
            dz = arg2[2] - arg0->position[2];
        }
    }
    start[0] = points[0][0];
    start[1] = points[0][1];
    start[2] = points[0][2];
    dir[0] = points[1][0] - points[0][0];
    dir[1] = points[1][1] - points[0][1];
    dir[2] = points[1][2] - points[0][2];
    if (dir[1] != 0.0f) {
        f32 inverse = 1.0f / dir[1];

        tmin = -start[1] * inverse;
        tmax = (arg0->height - start[1]) * inverse;
        if (tmax < tmin) {
            t = tmin;
            tmin = tmax;
            tmax = t;
        }
        if (tmax < 0.0f || tmin > 1.0f) {
            return 0;
        }
        if (tmin < 0.0f) {
            tmin = 0.0f;
        }
        if (tmax > 1.0f) {
            tmax = 1.0f;
        }
    } else {
        if (start[1] < 0.0f || arg0->height < start[1]) {
            return 0;
        }
        tmax = 1.0f;
        tmin = 0.0f;
    }
    a = dir[0] * dir[0] + dir[2] * dir[2];
    if (a == 0.0f) {
        return 0;
    }
    b = 2.0f * (dir[0] * start[0] + dir[2] * start[2]);
    discriminant = b * b - ((start[0] * start[0] + start[2] * start[2]) - arg0->radius * arg0->radius) * (4.0f * a);
    if (discriminant < 0.0f) {
        return 0;
    }
    sq = sqrtf(discriminant);
    scale = 0.5f / a;
    near = (-b + sq) * scale;
    far = (-b - sq) * scale;
    if (far < near) {
        t = near;
        near = far;
        far = t;
    }
    if (far < 0.0f || near > 1.0f) {
        return 0;
    }
    if (near < 0.0f) {
        near = 0.0f;
    }
    if (far > 1.0f) {
        far = 1.0f;
    }
    if (far < tmin || tmax < near) {
        return 0;
    }
    {
        f32 param;
        f32 hz, hy, hx;

        if (near < tmin) {
            param = tmin;
        } else {
            param = near;
        }
        hx = start[0] + dir[0] * param;
        hy = start[1] + dir[1] * param;
        hz = start[2] + dir[2] * param;
        angle = -(arg0->rotationX * D_8009F674);
        s = func_150AD78C(angle);
        c = func_150AD780(angle);
        arg3[2] = hz * c - hy * s;
        arg3[1] = hy * c + hz * s;
        angle = -(arg0->rotationY * D_8009F678);
        s = func_150AD78C(angle);
        c = func_150AD780(angle);
        arg3[0] = hx * c - arg3[2] * s;
        arg3[2] = arg3[2] * c + hx * s;
        arg3[0] += arg0->position[0];
        arg3[1] += arg0->position[1];
        arg3[2] += arg0->position[2];
    }
    return 1;
}
