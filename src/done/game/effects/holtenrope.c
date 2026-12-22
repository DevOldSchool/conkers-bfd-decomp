#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_view.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/effects/holtenrope.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_beta_camera_rope_bee.md
 */

typedef struct HoltenRopePoint {
    f32 x;
    f32 y;
    f32 z;
    Vec3f velocity;
} HoltenRopePoint;

typedef struct HoltenRopeTarget {
    u8 unk_00[0xA4];
    u8 mode;
} HoltenRopeTarget;

typedef struct HoltenRopeLink {
    HoltenRopeTarget *target;
    u8 id;
} HoltenRopeLink;

typedef struct HoltenRopeEffect {
    u8 pad0[0x10];
    u8 flags;
    u8 pad11;
    s16 timer;
    u8 primaryState[0xC];
    u8 secondaryState[0xC];
    s8 primaryCallback;
    s8 secondaryCallback;
    u8 renderCallback;
    u8 pad2F;
    f32 width;
    s8 updateCallback;
    u8 pad35[3];
    f32 radius;
    f32 gain;
    f32 stiffness;
    u8 pad44[4];
    HoltenRopePoint points[10];
    f32 doubledRadiusSquared;
    s32 scaledRadius;
    u8 resetState[0x10];
    HoltenRopeLink link;
} HoltenRopeEffect;

typedef s32 (*HoltenRopeStateCallback)(HoltenRopeEffect *, void *, s32);
typedef s32 (*HoltenRopeUpdateCallback)(HoltenRopeEffect *);

void func_100226F0(void *, s32);
void *func_10022EC0(void *, const void *, u32);
extern f32 D_800AA390;
extern s32 D_800BE9E4;
extern HoltenRopeStateCallback D_8008FAF0[];
extern HoltenRopeUpdateCallback D_8008FAF8[];

HoltenRopeEffect *func_151B30B0(void *arg0, f32 arg1, s32 arg2, u8 arg3, s32 arg4) {
    HoltenRopeEffect *result;
    f32 radius;

    result = func_15167A68(0x33, arg4, arg2 + 0x150, 1, arg3, 1);
    if (result == 0) {
        return 0;
    }
    func_10022EC0(&result->flags, arg0, 0x38);
    radius = result->radius;
    result->flags |= 0xE;
    result->doubledRadiusSquared = 2.0f * ((radius * radius) / D_800AA390);
    result->scaledRadius = (s32)(radius * arg1 * 4096.0f);
    func_100226F0(result->resetState, 0x10);
    return result;
}

void func_151B3184(HoltenRopeEffect *arg0) {
    s32 callback;
    u8 finished = 0;

    if (arg0->flags & 1) {
        arg0->timer -= D_800BE9E4;
        if (arg0->timer < 0) {
            finished = 1;
        }
    }
    if (finished == 0) {
        callback = arg0->primaryCallback;
        if (callback != -1) {
            if (D_8008FAF0[callback](arg0, arg0->primaryState, 1) == 0) {
                finished = 1;
            }
        }
        callback = arg0->secondaryCallback;
        if (callback != -1) {
            if (D_8008FAF0[callback](arg0, arg0->secondaryState, 0) == 0) {
                finished = 1;
            }
        }
        if ((arg0->flags & 4) || (arg0->flags & 8)) {
            arg0->flags |= 2;
        } else {
            callback = arg0->updateCallback;
            if (callback != -1) {
                if (D_8008FAF8[callback](arg0) == 0) {
                    finished = 1;
                }
            }
        }
    }
    if (finished != 0) {
        func_1516972C(arg0);
    }
}
typedef s32 (*HoltenRopeRenderCallback)(HoltenRopeEffect *, u32 *, u32 *, u32 *, u32 *, u32 *, u32 *, u32 *, u32 *, u32 *,
                                        u32 *, u32 *, u8 *, u8 *);

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void func_151D5D60(void *, s16, s32, void **, u8 *);
s32 func_15142E24(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142CF0(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142B7C(Gfx *, s32, s32);
Gfx *func_15142FBC(Gfx *, s32, s32, u8 *);
extern HoltenRopeRenderCallback D_8008FB10[];
extern u8 D_80090DE8[];
extern s32 D_800A4AC8[28][2];
extern u32 D_800D2C9C;

Gfx *func_151B32C8(Gfx *arg0, HoltenRopeEffect *arg1, s16 arg2) {
    s32 flags;
    Vtx_t *vtx;
    Vec3f cur;
    Vec3f next;
    HoltenRopePoint *point;
    Vec3f *camera;
    Vec3f toCamera;
    Vec3f delta;
    Vec3f normal;
    f32 lengthSquared;
    s32 texture;
    s32 i;
    u8 flag;

    flags = arg1->flags;
    if (flags & 4) {
        return arg0;
    }
    if (flags & 8) {
        return arg0;
    }
    if (flags & 2) {
        return arg0;
    }
    func_151D5D60(arg1->resetState, arg2, 25 * sizeof(Vtx_t), (void **)&vtx, NULL);
    if (vtx != NULL) {
        point = arg1->points;
        camera = (Vec3f *)&D_800DBFF0[arg2].unk2F8;
        flag = 1;
        {
            u32 mode1;
            u32 mode2;
            u32 envR;
            u32 envG;
            u32 envB;
            u32 envA;
            u32 primR;
            u32 primG;
            u32 primB;
            u32 primA;
            u32 renderFlags;
            u8 blend;
            u8 combine;

            if (D_8008FB10[arg1->renderCallback](arg1, &mode1, &mode2, &envR, &envG, &envB, &envA, &primR, &primG, &primB,
                                                 &primA, &renderFlags, &blend, &combine) == 0) {
                return arg0;
            }
            arg0 = func_15142B7C(arg0, mode1, mode2);
            arg0 = func_15142C10(arg0, primR, primG, primB, primA, &flag);
            arg0 = func_15142CF0(arg0, 0, 0, envR, envG, envB, envA, &flag);
            arg0 = func_1513F4E4(arg0, combine, &flag);
            arg0 = (Gfx *)func_15142E24((s32)arg0, (s32)D_80090DE8, 0, 0, 0, 0, 0x36, 0, 0, &flag, 3);
            arg0 = func_15142FBC(arg0, renderFlags | 0x80000 | D_800D2C9C | 0x2000 | 0xC00 | 0x80 | 0x20,
                                 D_800A4AC8[blend][0] | D_800A4AC8[blend][1], &flag);
        }
        cur = *(Vec3f *)&point[0];
        next = *(Vec3f *)&point[1];
        delta.x = next.x - cur.x;
        delta.y = next.y - cur.y;
        delta.z = next.z - cur.z;
        toCamera.x = cur.x - camera->x;
        toCamera.y = cur.y - camera->y;
        toCamera.z = cur.z - camera->z;
        normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
        normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
        normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
        lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
        if (lengthSquared == 0.0f) {
            normal.x = 0.0f;
            normal.y = 0.0f;
            normal.z = 0.0f;
        } else {
            f32 scale = arg1->width / sqrtf(lengthSquared);

            normal.x *= scale;
            normal.y *= scale;
            normal.z *= scale;
        }
        vtx->ob[0] = cur.x + normal.x;
        vtx->ob[1] = cur.y + normal.y;
        vtx->ob[2] = cur.z + normal.z;
        vtx->tc[0] = 0;
        vtx->tc[1] = 0;
        vtx->cn[0] = 0xFF;
        vtx->cn[1] = 0x64;
        vtx->cn[2] = 0x64;
        vtx->cn[3] = 0xFF;
        vtx++;
        vtx->ob[0] = cur.x - normal.x;
        vtx->ob[1] = cur.y - normal.y;
        vtx->ob[2] = cur.z - normal.z;
        vtx->tc[0] = 0x3C0;
        vtx->tc[1] = 0;
        vtx->cn[0] = 0xFF;
        vtx->cn[1] = 0x64;
        vtx->cn[2] = 0x64;
        vtx->cn[3] = 0xFF;
        vtx++;
        texture = arg1->scaledRadius;
        for (i = 1; i < 10; i++) {
            cur = *(Vec3f *)&point[i - 1];
            next = *(Vec3f *)&point[i];
            delta.x = next.x - cur.x;
            delta.y = next.y - cur.y;
            delta.z = next.z - cur.z;
            toCamera.x = next.x - camera->x;
            toCamera.y = next.y - camera->y;
            toCamera.z = next.z - camera->z;
            normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
            normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
            normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
            lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
            if (lengthSquared == 0.0f) {
                normal.x = 0.0f;
                normal.y = 0.0f;
                normal.z = 0.0f;
            } else {
                f32 scale = arg1->width / sqrtf(lengthSquared);

                normal.x *= scale;
                normal.y *= scale;
                normal.z *= scale;
            }
            vtx->ob[0] = next.x + normal.x;
            vtx->ob[1] = next.y + normal.y;
            vtx->ob[2] = next.z + normal.z;
            vtx->tc[0] = 0;
            vtx->tc[1] = texture;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0x64;
            vtx->cn[2] = 0x64;
            vtx->cn[3] = 0xFF;
            vtx++;
            vtx->ob[0] = next.x - normal.x;
            vtx->ob[1] = next.y - normal.y;
            vtx->ob[2] = next.z - normal.z;
            vtx->tc[0] = 0x3C0;
            vtx->tc[1] = texture;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0x64;
            vtx->cn[2] = 0x64;
            vtx->cn[3] = 0xFF;
            vtx++;
            texture += arg1->scaledRadius;
            gSPVertex(arg0++, vtx - 4, 4, 0);
            gSP1Triangle(arg0++, 0, 1, 2, 0);
            gSP1Triangle(arg0++, 1, 3, 2, 0);
        }
    }
    return arg0;
}
extern void (*D_8008FB68[])(void *, s32, u8);

void func_151B3A34(void *arg0, s32 arg1, u8 arg2) {
    void (*temp_v0)(void *, s32, u8);

    temp_v0 = D_8008FB68[*(u8 *)((u8 *)arg0 + 0x44)];
    if (temp_v0 != 0) {
        temp_v0(arg0, arg1, arg2);
    }
}

s32 func_151B3A7C(u8 *arg0) {
    HoltenRopeEffect *effect = (HoltenRopeEffect *)arg0;
    Vec3f delta;
    Vec3f pos;
    Vec3f *start = (Vec3f *)effect->primaryState;
    Vec3f *end = (Vec3f *)effect->secondaryState;
    s32 i;

    delta.x = end->x - start->x;
    delta.y = end->y - start->y;
    delta.z = end->z - start->z;
    pos = *start;
    for (i = 0; i < 10; i++) {
        HoltenRopePoint *point = &effect->points[i];

        *(Vec3f *)point = pos;
        point->velocity.x = 0.0f;
        point->velocity.y = 0.0f;
        point->velocity.z = 0.0f;
        pos.x += delta.x * 0.11111111f;
        pos.y += delta.y * 0.11111111f;
        pos.z += delta.z * 0.11111111f;
    }
    effect->flags &= ~2;
    return 1;
}
/* Call context: func_15047D60: unique active project prototype */
/* Call context: func_150484A0: unique active project prototype */
f32 func_15047D60(f32);
f32 func_150484A0(f32, f32);
f32 func_15047C00(f32);                             /* extern */
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 func_151B3CF0(HoltenRopeEffect *arg0) {
    Vec3f delta;
    Vec3f mid;
    Vec3f a;
    Vec3f b;
    f32 inv;
    f32 nx;
    f32 nz;
    f32 px;
    f32 py;
    f32 heading;
    f32 angle;
    f32 r;
    s32 i;

    delta.x = ((Vec3f *)arg0->secondaryState)->x - ((Vec3f *)arg0->primaryState)->x;
    delta.y = ((Vec3f *)arg0->secondaryState)->y - ((Vec3f *)arg0->primaryState)->y;
    delta.z = ((Vec3f *)arg0->secondaryState)->z - ((Vec3f *)arg0->primaryState)->z;
    if ((0.0001f < fabsf(delta.x)) || (0.0001f < fabsf(delta.z))) {
        mid.x = ((Vec3f *)arg0->primaryState)->x + (delta.x * 0.5f);
        mid.y = ((Vec3f *)arg0->primaryState)->y + (delta.y * 0.5f);
        mid.z = ((Vec3f *)arg0->primaryState)->z + (delta.z * 0.5f);
        a.x = ((Vec3f *)arg0->primaryState)->x - mid.x;
        a.y = ((Vec3f *)arg0->primaryState)->y - mid.y;
        a.z = ((Vec3f *)arg0->primaryState)->z - mid.z;
        b.x = ((Vec3f *)arg0->secondaryState)->x - mid.x;
        b.y = ((Vec3f *)arg0->secondaryState)->y - mid.y;
        b.z = ((Vec3f *)arg0->secondaryState)->z - mid.z;
        inv = 1.0f / sqrtf((delta.x * delta.x) + (delta.z * delta.z));
        nx = delta.z * inv;
        nz = delta.x * inv;
        px = ((b.z * nx) + (b.x * nz)) - ((a.z * nx) + (a.x * nz));
        py = b.y - a.y;
        heading = func_150484A0(py, px);
        r = sqrtf((px * px) + (py * py)) * 0.5f;
        angle = heading - 3.1415927f;
        for (i = 0; i < 10; i++, angle += 0.34906587f) {
            HoltenRopePoint *point = &arg0->points[i];
            f32 s = func_15047D60(angle);
            f32 c = func_15047C00(angle);

            point->x = (r * c * nz) + mid.x;
            point->y = (r * s) + mid.y;
            point->z = (r * c * nx) + mid.z;
        }
    }
    return 1;
}
extern f32 D_800AA3AC;

s32 func_151B3F28(void *arg0, f32 *arg1, u8 arg2) {
    s32 result;

    result = 1;
    if (arg2 != 0) {
        u8 *base;

        base = (u8 *)arg0 + 0x150;
        if (*(s32 *)*(u8 **)base != 0 && base[4] == (*(u8 **)base)[0x3B]) {
            arg1[0] = *(f32 *)(*(u8 **)base + 0x14);
            arg1[1] = *(f32 *)(*(u8 **)base + 0x18);
            arg1[2] = *(f32 *)(*(u8 **)base + 0x1C);
            *(u8 *)((u8 *)arg0 + 0x10) &= ~4;
        } else {
            result = 0;
            *(u8 *)((u8 *)arg0 + 0x10) |= 0xC;
        }
    } else {
        arg1[0] = 0.0f;
        arg1[1] = D_800AA3AC;
        arg1[2] = 0.0f;
        *(u8 *)((u8 *)arg0 + 0x10) &= ~8;
    }
    return result;
}
/* Call context: func_15047D60: unique active project prototype */
s32 func_151B3A7C(u8 *);

s32 func_151B3FDC(HoltenRopeEffect *arg0) {
    Vec3f delta;
    Vec3f mid;
    Vec3f a;
    Vec3f b;

    delta.x = ((Vec3f *)arg0->secondaryState)->x - ((Vec3f *)arg0->primaryState)->x;
    delta.y = ((Vec3f *)arg0->secondaryState)->y - ((Vec3f *)arg0->primaryState)->y;
    delta.z = ((Vec3f *)arg0->secondaryState)->z - ((Vec3f *)arg0->primaryState)->z;
    if ((0.0001f < fabsf(delta.x)) || (0.0001f < fabsf(delta.z))) {
        f32 dist;
        f32 inv;
        f32 nx;
        f32 nz;
        f32 ax;
        f32 px;
        f32 bx;
        f32 py;
        // RULE-EXCEPTION: frame, the reference reserves homes at sp+0xC4/0xC0 that no instruction touches; without rx/rz the frame is 0x110 not 0x118 (score 178)
        f32 rx;
        f32 rz;
        f32 len;
        f32 invLen;
        f32 ux;
        f32 uy;
        f32 r;
        f32 q;
        f32 lenSq;
        f32 angle;
        s32 i;
        f32 h;

        mid.x = ((Vec3f *)arg0->primaryState)->x + (delta.x * 0.5f);
        mid.y = ((Vec3f *)arg0->primaryState)->y + (delta.y * 0.5f);
        mid.z = ((Vec3f *)arg0->primaryState)->z + (delta.z * 0.5f);
        a.x = ((Vec3f *)arg0->primaryState)->x - mid.x;
        a.y = ((Vec3f *)arg0->primaryState)->y - mid.y;
        a.z = ((Vec3f *)arg0->primaryState)->z - mid.z;
        b.x = ((Vec3f *)arg0->secondaryState)->x - mid.x;
        b.y = ((Vec3f *)arg0->secondaryState)->y - mid.y;
        b.z = ((Vec3f *)arg0->secondaryState)->z - mid.z;
        dist = sqrtf((delta.x * delta.x) + (delta.z * delta.z));
        inv = 1.0f / dist;
        nx = delta.z * inv;
        nz = delta.x * inv;
        ax = (a.z * nx) + (a.x * nz);
        bx = (b.z * nx) + (b.x * nz);
        px = bx - ax;
        py = b.y - a.y;
        lenSq = (px * px) + (py * py);
        len = sqrtf(lenSq);
        invLen = 1.0f / len;
        r = len * 0.5f;
        ux = px * invLen;
        uy = py * invLen;
        q = lenSq * 0.25f;
        if (arg0->doubledRadiusSquared < q) {
            return func_151B3A7C((u8 *)arg0);
        }
        h = sqrtf(arg0->doubledRadiusSquared - q);
        angle = 0.0f;
        for (i = 0; i < 10; i++, angle += 0.34906587f) {
            HoltenRopePoint *point = &arg0->points[i];
            f32 sinA = func_15047D60(angle);
            f32 cosA = func_15047C00(angle);
            f32 c = r * cosA;
            f32 s = h * sinA;
            f32 t = (c * ux) - (s * uy);
            f32 u = (c * uy) - (s * ux);
            f32 x;
            f32 y = u + mid.y;
            f32 z;

            rx = t * nz;
            rz = t * nx;
            x = rx + mid.x;
            z = rz + mid.z;
            point->x = x;
            point->y = y;
            point->z = z;
        }
    }
    return 1;
}
extern f32 D_800BE9A4;
extern u8 D_800DBFF4[4];
extern Vec3f D_800A5480;

s32 func_151B42A4(HoltenRopeEffect *arg0) {
    u8 result;

    result = 1;
    {
        Vec3f delta;

        delta.x = ((Vec3f *)arg0->secondaryState)->x - ((Vec3f *)arg0->primaryState)->x;
        delta.y = ((Vec3f *)arg0->secondaryState)->y - ((Vec3f *)arg0->primaryState)->y;
        delta.z = ((Vec3f *)arg0->secondaryState)->z - ((Vec3f *)arg0->primaryState)->z;
        if ((0.0001f < fabsf(delta.x)) || (0.0001f < fabsf(delta.z))) {
            Vec3f mid;
            Vec3f a;
            Vec3f b;
            f32 halfX;
            f32 halfY;
            f32 halfZ;
            f32 distance;
            f32 inv;
            f32 farSide;
            f32 nearSide;
            f32 nx;
            f32 nz;
            f32 px;
            f32 ux;
            f32 uy;
            f32 py;
            f32 lengthSquared;
            f32 r;
            f32 length;
            f32 invLength;
            f32 halfSquared;

            halfX = delta.x * 0.5f;
            halfY = delta.y * 0.5f;
            halfZ = delta.z * 0.5f;
            mid.x = ((Vec3f *)arg0->primaryState)->x + halfX;
            mid.y = ((Vec3f *)arg0->primaryState)->y + halfY;
            mid.z = ((Vec3f *)arg0->primaryState)->z + halfZ;
            a.x = ((Vec3f *)arg0->primaryState)->x - mid.x;
            a.y = ((Vec3f *)arg0->primaryState)->y - mid.y;
            a.z = ((Vec3f *)arg0->primaryState)->z - mid.z;
            b.x = ((Vec3f *)arg0->secondaryState)->x - mid.x;
            b.y = ((Vec3f *)arg0->secondaryState)->y - mid.y;
            b.z = ((Vec3f *)arg0->secondaryState)->z - mid.z;
            distance = sqrtf((delta.x * delta.x) + (delta.z * delta.z));
            inv = 1.0f / distance;
            nx = delta.z * inv;
            nz = delta.x * inv;
            farSide = (b.z * nx) + (b.x * nz);
            nearSide = (a.z * nx) + (a.x * nz);
            px = farSide - nearSide;
            py = b.y - a.y;
            lengthSquared = (px * px) + (py * py);
            length = sqrtf(lengthSquared);
            invLength = 1.0f / length;
            r = length * 0.5f;
            ux = px * invLength;
            uy = py * invLength;
            halfSquared = lengthSquared * 0.25f;
            if (arg0->doubledRadiusSquared < halfSquared) {
                result = func_151B3A7C((u8 *)arg0);
            } else {
                f32 angle;
                f32 h;
                f32 dampAngle;
                s32 i;
                HoltenRopePoint *point;
                f32 s;
                f32 c;
                f32 damp;
                f32 v;
                f32 t;
                f32 w;
                Vec3f prev;
                Vec3f pos;
                f32 lift;
                f32 offsetX;
                f32 offsetZ;

                h = sqrtf(arg0->doubledRadiusSquared - halfSquared);
                for (i = 0, angle = 0.0f, dampAngle = 0.0f; i < 10; i++) {
                    point = &arg0->points[i];
                    prev = *(Vec3f *)point;
                    s = func_15047D60(angle);
                    c = func_15047C00(angle);
                    damp = func_15047D60(dampAngle);
                    v = r * c;
                    t = h * s;
                    w = (v * ux) - (t * uy);
                    offsetX = w * nz;
                    lift = (v * uy) - (t * ux);
                    offsetZ = w * nx;
                    pos.x = offsetX + mid.x;
                    pos.y = lift + mid.y;
                    pos.z = offsetZ + mid.z;
                    if (arg0->flags & 2) {
                        *(Vec3f *)point = pos;
                        point->velocity.x = 0.0f;
                        point->velocity.y = 0.0f;
                        point->velocity.z = 0.0f;
                    } else if (*(s32 *)D_800DBFF4 != 0) {
                        *(Vec3f *)point = pos;
                        point->velocity = D_800A5480;
                    } else {
                        f32 diffX;
                        f32 diffY;
                        f32 diffZ;
                        f32 dx;
                        f32 dy;
                        f32 dz;
                        f32 ax;
                        f32 ay;
                        f32 az;

                        diffX = prev.x - pos.x;
                        dx = diffX * damp;
                        dx *= arg0->stiffness;
                        diffY = prev.y - pos.y;
                        dy = diffY * damp;
                        dy *= arg0->stiffness;
                        diffZ = prev.z - pos.z;
                        dz = diffZ * damp;
                        dz *= arg0->stiffness;
                        point->x = pos.x + dx;
                        point->y = pos.y + dy;
                        point->z = pos.z + dz;
                        ax = arg0->gain * dx;
                        ay = arg0->gain * dy;
                        az = arg0->gain * dz;
                        point->x += (point->velocity.x * D_800BE9A4) + (0.5f * ax * D_800BE9A4 * D_800BE9A4);
                        point->y += (point->velocity.y * D_800BE9A4) + (0.5f * ay * D_800BE9A4 * D_800BE9A4);
                        point->z += (point->velocity.z * D_800BE9A4) + (0.5f * az * D_800BE9A4 * D_800BE9A4);
                        point->velocity.x += ax * D_800BE9A4;
                        point->velocity.y += ay * D_800BE9A4;
                        point->velocity.z += az * D_800BE9A4;
                    }
                    angle += 0.34906587f;
                    dampAngle += 0.34906587f;
                }
            }
        }
    }
    arg0->flags &= ~2;
    return result;
}
typedef struct {
    s32 active;
    u8 pad4[0x37];
    u8 index;
    u8 pad3C[0x198];
    s32 transform;
} HoltenRopeResource;

typedef struct {
    HoltenRopeResource *primary;
    u8 primaryIndex;
    u8 primaryOffset;
    u8 pad6[2];
    f32 primaryVector[3];
    HoltenRopeResource *secondary;
    u8 secondaryIndex;
    u8 secondaryOffset;
    u8 pad1A[2];
    f32 secondaryVector[3];
} HoltenRopePair;

void func_15143134(f32 *, f32 *, s32);

s32 func_151B47D8(HoltenRopeEffect *arg0, HoltenRopePair *arg1, f32 *arg2, u8 arg3) {
    f32 *input;
    HoltenRopeResource *primary;
    HoltenRopeResource *secondary;

    primary = arg1->primary;
    secondary = arg1->secondary;
    if (primary->transform == 0 || secondary->transform == 0) {
        arg0->flags |= 0xC;
        return 1;
    }
    if (primary->active == 0 || primary->index != arg1->primaryIndex ||
        secondary->active == 0 || secondary->index != arg1->secondaryIndex) {
        return 0;
    }
    arg0->flags &= ~(arg3 ? 4 : 8);
    if (arg3 != 0) {
        input = arg1->primaryVector;
    } else {
        input = arg1->secondaryVector;
    }
    func_15143134(input, arg2,
                  arg3 ? primary->transform + (arg1->primaryOffset << 6)
                       : secondary->transform + (arg1->secondaryOffset << 6));
    return 1;
}

s32 func_151B48DC(HoltenRopeEffect *arg0) {
    f32 start;
    f32 end;
    f32 step;
    f32 x;
    s32 i;

    start = *(f32 *)arg0->primaryState;
    end = *(f32 *)arg0->secondaryState;
    step = -(start - end) * 0.1f;
    x = start;
    for (i = 0; i < 10; i++, x += step) {
        HoltenRopePoint *point = &arg0->points[i];

        point->x = x;
        point->y = 0.0f;
        point->z = 0.0f;
    }
    arg0->flags &= ~2;
    return 1;
}
s32 func_151B498C(s32 arg0, u32 *arg1, u32 *arg2, u32 *arg3, u32 *arg4, u32 *arg5, u32 *arg6, u32 *arg7, u32 *arg8, u32 *arg9, u32 *arg10, u32 *arg11, s8 *arg12, s8 *arg13) {
    *arg1 = 0x220005;
    *arg2 = 0x40600;
    *arg3 = 0xFF;
    *arg4 = 0xFF;
    *arg5 = 0xFF;
    *arg6 = 0xFF;
    *arg7 = 0xFF;
    *arg8 = 0xFF;
    *arg9 = 0xFF;
    *arg10 = 0xFF;
    *arg11 = 0;
    *arg12 = 5;
    *arg13 = 0x2B;
    return 1;
}
void func_1502EC34(u8 *, s32 *, s32 *, s32 *, s32 *);

u8 func_151B4A14(void *arg0, u32 *arg1, u32 *arg2, u32 *arg3,
                 u32 *arg4, u32 *arg5, u32 *arg6, u32 *arg7,
                 u32 *arg8, u32 *arg9, u32 *arg10, u32 *arg11,
                 s8 *arg12, s8 *arg13) {
    u8 result;
    HoltenRopeEffect *effect = (HoltenRopeEffect *)arg0;
    // RULE-EXCEPTION: frame, the reference reserves a home at sp+0x5C that no instruction touches; without link the named homes sit one word higher (target at 0x5C not 0x58, score 44)
    HoltenRopeLink *link = &effect->link;
    HoltenRopeTarget *target = link->target;
    s32 value0;
    s32 value1;
    s32 value2;
    s32 value3;

    result = 1;
    func_1502EC34((u8 *)target, &value0, &value1, &value2, &value3);
    if (target->mode & 1) {
        *arg1 = 0x200005;
        *arg2 = 0x60600;
        *arg3 = value0;
        *arg4 = value1;
        *arg5 = value2;
        *arg6 = 0xFF;
        *arg7 = *arg8 = *arg9 = value3;
        *arg10 = 0xFF;
        *arg11 = 0x100000;
        *arg12 = 5;
        *arg13 = 0x2F;
    } else {
        result = func_151B498C((s32)effect, arg1, arg2, arg3, arg4,
                              arg5, arg6, arg7, arg8, arg9, arg10,
                              arg11, arg12, arg13);
    }
    return result;
}

s32 func_151B4B78(HoltenRopeEffect *arg0) {
    f32 x;
    s32 i;

    x = -1000.0f;
    for (i = 0; i < 10; i++, x += 222.22223f) {
        HoltenRopePoint *point = &arg0->points[i];

        point->x = x;
        point->y = 0.0f;
        point->z = 0.0f;
    }
    arg0->flags &= ~2;
    return 1;
}
typedef struct {
    u8 pad_0[0x44];
    u8 field_44;
} HoltenRopeState;

void func_151D5E30(void *, void *);
extern void (*D_8008FB70[])(void *);

void func_151B4C1C(u8 *arg0) {
    void (*temp_v0)(void *);

    func_151D5E30(arg0 + 0x140, arg0);
    temp_v0 = D_8008FB70[((HoltenRopeState *)arg0)->field_44];
    if (temp_v0 != 0) {
        temp_v0(arg0);
    }
}
void func_151B4C1C(u8 *arg0);

void func_151B4C6C(void *arg0) {
    func_151B4C1C(arg0);
    func_15169824(arg0);
}
void func_151B4C98(void *arg0) {
    func_151B4C1C(arg0);
    func_15169824(arg0);
}

/*
 * This unit's complete .data section, 0x8008FAF0-0x8008FB74 plus end-of-object
 * padding to 0x8008FB80: the state, update and render callback tables, the two
 * display lists referenced only by the record at 0x8008BF00, which carries this
 * unit's callbacks, and two callback tables indexed by the byte at 0x44.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
extern Mtx D_80089470;

HoltenRopeStateCallback D_8008FAF0[] = {
    (HoltenRopeStateCallback)func_151B3F28,
    (HoltenRopeStateCallback)func_151B2FA0,
};
HoltenRopeUpdateCallback D_8008FAF8[] = {
    (HoltenRopeUpdateCallback)func_151B3A7C,
    func_151B3CF0,
    func_151B3FDC,
    func_151B42A4,
    func_151B48DC,
    func_151B4B78,
};
HoltenRopeRenderCallback D_8008FB10[] = {
    (HoltenRopeRenderCallback)func_151B498C,
    (HoltenRopeRenderCallback)func_151B4A14,
};

Gfx D_8008FB18[] = {
    gsDPPipeSync(),
    gsSPMatrix(&D_80089470, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPTexture(32768, 32768, 0, 0, 1),
    gsDPSetConvert(0, 0, 0, 0, 0, 255),
    gsSPEndDisplayList(),
};

Gfx D_8008FB40[] = {
    gsDPPipeSync(),
    gsSPTexture(0, 0, 0, 0, 0),
    gsDPPipeSync(),
    gsDPSetConvert(175, -33, 7, 222, 114, 42),
    gsSPEndDisplayList(),
};

void (*D_8008FB68[])(void *, s32, u8) = { NULL, NULL };
void (*D_8008FB70[])(void *) = { (void (*)(void *))func_151B2950 };
