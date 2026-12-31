#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_view.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/holtenrope.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_beta_camera_rope_bee.md
 */

typedef s32 (*HoltenRopeStateCallback)(HoltenRopeEffect *, void *, s32);
typedef s32 (*HoltenRopeUpdateCallback)(HoltenRopeEffect *);

void bzero(void *, s32);
void *memcpy(void *, const void *, u32);

HoltenRopeEffect *holten_rope_create(void *request, f32 scale, s32 extraSize, u8 arg3, s32 group) {
    HoltenRopeEffect *result;
    f32 radius;

    result = effect_create(0x33, group, extraSize + 0x150, 1, arg3, 1);
    if (result == 0) {
        return 0;
    }
    memcpy(&result->flags, request, 0x38);
    radius = result->radius;
    result->flags |= 0xE;
    result->doubledRadiusSquared = 2.0f * ((radius * radius) / 9.869605f);
    result->scaledRadius = (s32)(radius * scale * 4096.0f);
    bzero(result->vertexBuffers, 0x10);
    return result;
}

void holten_rope_update(HoltenRopeEffect *rope) {
    s32 callback;
    u8 finished = 0;

    if (rope->flags & 1) {
        rope->timer -= gFrameTicks;
        if (rope->timer < 0) {
            finished = 1;
        }
    }
    if (finished == 0) {
        callback = rope->primaryCallback;
        if (callback != -1) {
            if (gHoltenRopeEndCallbacks[callback](rope, rope->primaryState, 1) == 0) {
                finished = 1;
            }
        }
        callback = rope->secondaryCallback;
        if (callback != -1) {
            if (gHoltenRopeEndCallbacks[callback](rope, rope->secondaryState, 0) == 0) {
                finished = 1;
            }
        }
        if ((rope->flags & 4) || (rope->flags & 8)) {
            rope->flags |= 2;
        } else {
            callback = rope->updateCallback;
            if (callback != -1) {
                if (gHoltenRopeUpdateCallbacks[callback](rope) == 0) {
                    finished = 1;
                }
            }
        }
    }
    if (finished != 0) {
        effect_destroy(rope);
    }
}
typedef s32 (*HoltenRopeRenderCallback)(HoltenRopeEffect *, u32 *, u32 *, u32 *, u32 *, u32 *, u32 *, u32 *, u32 *, u32 *,
                                        u32 *, u32 *, u8 *, u8 *);

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void double_buffer_get(void *, s16, s32, void **, u8 *);
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_prim_color(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

Gfx *holten_rope_draw(Gfx *gdl, HoltenRopeEffect *rope, s16 view) {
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

    flags = rope->flags;
    if (flags & 4) {
        return gdl;
    }
    if (flags & 8) {
        return gdl;
    }
    if (flags & 2) {
        return gdl;
    }
    double_buffer_get(rope->vertexBuffers, view, 25 * sizeof(Vtx_t), (void **)&vtx, NULL);
    if (vtx != NULL) {
        point = rope->points;
        camera = &gCameras[view].position;
        flag = 1;
        {
            u32 geometrySet;
            u32 geometryClear;
            u32 primitiveR;
            u32 primitiveG;
            u32 primitiveB;
            u32 primitiveA;
            u32 environmentR;
            u32 environmentG;
            u32 environmentB;
            u32 environmentA;
            u32 renderFlags;
            u8 renderMode;
            u8 combine;

            if (gHoltenRopeRenderCallbacks[rope->renderCallback](rope, &geometrySet, &geometryClear, &primitiveR,
                 &primitiveG, &primitiveB, &primitiveA, &environmentR, &environmentG, &environmentB,
                                                 &environmentA, &renderFlags, &renderMode, &combine) == 0) {
                return gdl;
            }
            gdl = render_set_geometry_mode(gdl, geometrySet, geometryClear);
            gdl = render_set_env_color(gdl, environmentR, environmentG, environmentB, environmentA, &flag);
            gdl = render_set_prim_color(gdl, 0, 0, primitiveR, primitiveG, primitiveB, primitiveA, &flag);
            gdl = render_set_combine_mode(gdl, combine, &flag);
            gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[54], 0, 0, 0, 0, 0x36, 0, 0, &flag, 3);
            gdl = render_set_other_mode(gdl, renderFlags | 0x80000 | gTextureLutMode | 0x2000 | 0xC00 | 0x80 | 0x20,
                                 gRenderModes[renderMode][0] | gRenderModes[renderMode][1], &flag);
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
            f32 scale = rope->width / sqrtf(lengthSquared);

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
        texture = rope->scaledRadius;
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
                f32 scale = rope->width / sqrtf(lengthSquared);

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
            texture += rope->scaledRadius;
            gSPVertex(gdl++, vtx - 4, 4, 0);
            gSP1Triangle(gdl++, 0, 1, 2, 0);
            gSP1Triangle(gdl++, 1, 3, 2, 0);
        }
    }
    return gdl;
}

void holten_rope_call_event(HoltenRopeEffect *rope, s32 event, u8 code) {
    void (*callback)(void *, s32, u8);

    callback = gHoltenRopeEventCallbacks[rope->lifecycleCallback];
    if (callback != 0) {
        callback(rope, event, code);
    }
}

s32 holten_rope_build_straight_points(u8 *arg0) {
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
/* Call context: sinf: unique active project prototype */
/* Call context: math_atan2: unique active project prototype */
f32 sinf(f32);
f32 math_atan2(f32, f32);
f32 cosf(f32);                             /* extern */
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 holten_rope_build_semicircle(HoltenRopeEffect *rope) {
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

    delta.x = ((Vec3f *)rope->secondaryState)->x - ((Vec3f *)rope->primaryState)->x;
    delta.y = ((Vec3f *)rope->secondaryState)->y - ((Vec3f *)rope->primaryState)->y;
    delta.z = ((Vec3f *)rope->secondaryState)->z - ((Vec3f *)rope->primaryState)->z;
    if ((0.0001f < fabsf(delta.x)) || (0.0001f < fabsf(delta.z))) {
        mid.x = ((Vec3f *)rope->primaryState)->x + (delta.x * 0.5f);
        mid.y = ((Vec3f *)rope->primaryState)->y + (delta.y * 0.5f);
        mid.z = ((Vec3f *)rope->primaryState)->z + (delta.z * 0.5f);
        a.x = ((Vec3f *)rope->primaryState)->x - mid.x;
        a.y = ((Vec3f *)rope->primaryState)->y - mid.y;
        a.z = ((Vec3f *)rope->primaryState)->z - mid.z;
        b.x = ((Vec3f *)rope->secondaryState)->x - mid.x;
        b.y = ((Vec3f *)rope->secondaryState)->y - mid.y;
        b.z = ((Vec3f *)rope->secondaryState)->z - mid.z;
        inv = 1.0f / sqrtf((delta.x * delta.x) + (delta.z * delta.z));
        nx = delta.z * inv;
        nz = delta.x * inv;
        px = ((b.z * nx) + (b.x * nz)) - ((a.z * nx) + (a.x * nz));
        py = b.y - a.y;
        heading = math_atan2(py, px);
        r = sqrtf((px * px) + (py * py)) * 0.5f;
        angle = heading - 3.1415927f;
        for (i = 0; i < 10; i++, angle += 0.34906587f) {
            HoltenRopePoint *point = &rope->points[i];
            f32 s = sinf(angle);
            f32 c = cosf(angle);

            point->x = (r * c * nz) + mid.x;
            point->y = (r * s) + mid.y;
            point->z = (r * c * nx) + mid.z;
        }
    }
    return 1;
}

s32 holten_rope_resolve_actor_or_fixed_end(HoltenRopeEffect *rope, Vec3f *position, u8 primary) {
    s32 result;

    result = 1;
    if (primary != 0) {
        u8 *base;

        base = (u8 *)&rope->link;
        if (*(s32 *)*(u8 **)base != 0 && base[4] == (*(u8 **)base)[0x3B]) {
            position->x = *(f32 *)(*(u8 **)base + 0x14);
            position->y = *(f32 *)(*(u8 **)base + 0x18);
            position->z = *(f32 *)(*(u8 **)base + 0x1C);
            rope->flags &= ~4;
        } else {
            result = 0;
            rope->flags |= 0xC;
        }
    } else {
        position->x = 0.0f;
        position->y = 3000.0f;
        position->z = 0.0f;
        rope->flags &= ~8;
    }
    return result;
}
/* Call context: sinf: unique active project prototype */
s32 holten_rope_build_straight_points(u8 *);

s32 holten_rope_build_sagging_arc(HoltenRopeEffect *rope) {
    Vec3f delta;
    Vec3f mid;
    Vec3f a;
    Vec3f b;

    delta.x = ((Vec3f *)rope->secondaryState)->x - ((Vec3f *)rope->primaryState)->x;
    delta.y = ((Vec3f *)rope->secondaryState)->y - ((Vec3f *)rope->primaryState)->y;
    delta.z = ((Vec3f *)rope->secondaryState)->z - ((Vec3f *)rope->primaryState)->z;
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

        mid.x = ((Vec3f *)rope->primaryState)->x + (delta.x * 0.5f);
        mid.y = ((Vec3f *)rope->primaryState)->y + (delta.y * 0.5f);
        mid.z = ((Vec3f *)rope->primaryState)->z + (delta.z * 0.5f);
        a.x = ((Vec3f *)rope->primaryState)->x - mid.x;
        a.y = ((Vec3f *)rope->primaryState)->y - mid.y;
        a.z = ((Vec3f *)rope->primaryState)->z - mid.z;
        b.x = ((Vec3f *)rope->secondaryState)->x - mid.x;
        b.y = ((Vec3f *)rope->secondaryState)->y - mid.y;
        b.z = ((Vec3f *)rope->secondaryState)->z - mid.z;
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
        if (rope->doubledRadiusSquared < q) {
            return holten_rope_build_straight_points((u8 *)rope);
        }
        h = sqrtf(rope->doubledRadiusSquared - q);
        angle = 0.0f;
        for (i = 0; i < 10; i++, angle += 0.34906587f) {
            HoltenRopePoint *point = &rope->points[i];
            f32 sinA = sinf(angle);
            f32 cosA = cosf(angle);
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

s32 holten_rope_update_spring_arc(HoltenRopeEffect *rope) {
    u8 result;

    result = 1;
    {
        Vec3f delta;

        delta.x = ((Vec3f *)rope->secondaryState)->x - ((Vec3f *)rope->primaryState)->x;
        delta.y = ((Vec3f *)rope->secondaryState)->y - ((Vec3f *)rope->primaryState)->y;
        delta.z = ((Vec3f *)rope->secondaryState)->z - ((Vec3f *)rope->primaryState)->z;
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
            mid.x = ((Vec3f *)rope->primaryState)->x + halfX;
            mid.y = ((Vec3f *)rope->primaryState)->y + halfY;
            mid.z = ((Vec3f *)rope->primaryState)->z + halfZ;
            a.x = ((Vec3f *)rope->primaryState)->x - mid.x;
            a.y = ((Vec3f *)rope->primaryState)->y - mid.y;
            a.z = ((Vec3f *)rope->primaryState)->z - mid.z;
            b.x = ((Vec3f *)rope->secondaryState)->x - mid.x;
            b.y = ((Vec3f *)rope->secondaryState)->y - mid.y;
            b.z = ((Vec3f *)rope->secondaryState)->z - mid.z;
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
            if (rope->doubledRadiusSquared < halfSquared) {
                result = holten_rope_build_straight_points((u8 *)rope);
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

                h = sqrtf(rope->doubledRadiusSquared - halfSquared);
                for (i = 0, angle = 0.0f, dampAngle = 0.0f; i < 10; i++) {
                    point = &rope->points[i];
                    prev = *(Vec3f *)point;
                    s = sinf(angle);
                    c = cosf(angle);
                    damp = sinf(dampAngle);
                    v = r * c;
                    t = h * s;
                    w = (v * ux) - (t * uy);
                    offsetX = w * nz;
                    lift = (v * uy) - (t * ux);
                    offsetZ = w * nx;
                    pos.x = offsetX + mid.x;
                    pos.y = lift + mid.y;
                    pos.z = offsetZ + mid.z;
                    if (rope->flags & 2) {
                        *(Vec3f *)point = pos;
                        point->velocity.x = 0.0f;
                        point->velocity.y = 0.0f;
                        point->velocity.z = 0.0f;
                    } else if (*(s32 *)gCameraSnapFrames != 0) {
                        *(Vec3f *)point = pos;
                        point->velocity = gVectorZero;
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
                        dx *= rope->stiffness;
                        diffY = prev.y - pos.y;
                        dy = diffY * damp;
                        dy *= rope->stiffness;
                        diffZ = prev.z - pos.z;
                        dz = diffZ * damp;
                        dz *= rope->stiffness;
                        point->x = pos.x + dx;
                        point->y = pos.y + dy;
                        point->z = pos.z + dz;
                        ax = rope->gain * dx;
                        ay = rope->gain * dy;
                        az = rope->gain * dz;
                        point->x += (point->velocity.x * gFrameTimeStep) + (0.5f * ax * gFrameTimeStep * gFrameTimeStep);
                        point->y += (point->velocity.y * gFrameTimeStep) + (0.5f * ay * gFrameTimeStep * gFrameTimeStep);
                        point->z += (point->velocity.z * gFrameTimeStep) + (0.5f * az * gFrameTimeStep * gFrameTimeStep);
                        point->velocity.x += ax * gFrameTimeStep;
                        point->velocity.y += ay * gFrameTimeStep;
                        point->velocity.z += az * gFrameTimeStep;
                    }
                    angle += 0.34906587f;
                    dampAngle += 0.34906587f;
                }
            }
        }
    }
    rope->flags &= ~2;
    return result;
}
typedef struct HoltenRopePair {
    Actor *primary;
    u8 primaryKey;
    u8 primaryJoint;
    u8 pad6[2];
    f32 primaryOffset[3];
    Actor *secondary;
    u8 secondaryKey;
    u8 secondaryJoint;
    u8 pad1A[2];
    f32 secondaryOffset[3];
} HoltenRopePair;

void matrix_transform_offset(const f32 *, f32 *, s32);

s32 holten_rope_resolve_joint_end(HoltenRopeEffect *rope, HoltenRopePair *pair, f32 *position, u8 first) {
    f32 *input;
    Actor *primary;
    Actor *secondary;

    primary = pair->primary;
    secondary = pair->secondary;
    if (primary->jointMatrices == NULL || secondary->jointMatrices == NULL) {
        rope->flags |= 0xC;
        return 1;
    }
    if (primary->interaction_state == 0 || primary->unique_id != pair->primaryKey ||
        secondary->interaction_state == 0 || secondary->unique_id != pair->secondaryKey) {
        return 0;
    }
    rope->flags &= ~(first ? 4 : 8);
    if (first != 0) {
        input = pair->primaryOffset;
    } else {
        input = pair->secondaryOffset;
    }
    matrix_transform_offset(input, position,
                  first ? (s32)&primary->jointMatrices[pair->primaryJoint]
                       : (s32)&secondary->jointMatrices[pair->secondaryJoint]);
    return 1;
}

s32 holten_rope_build_x_steps(HoltenRopeEffect *rope) {
    f32 start;
    f32 end;
    f32 step;
    f32 x;
    s32 i;

    start = *(f32 *)rope->primaryState;
    end = *(f32 *)rope->secondaryState;
    step = -(start - end) * 0.1f;
    x = start;
    for (i = 0; i < 10; i++, x += step) {
        HoltenRopePoint *point = &rope->points[i];

        point->x = x;
        point->y = 0.0f;
        point->z = 0.0f;
    }
    rope->flags &= ~2;
    return 1;
}
s32 holten_rope_set_white_material(s32 arg0, u32 *geometrySet, u32 *geometryClear, u32 *primR, u32 *primG,
                                   u32 *primB, u32 *primA, u32 *envR, u32 *envG, u32 *envB, u32 *envA,
                                   u32 *renderFlags, s8 *renderMode, s8 *combine) {
    *geometrySet = 0x220005;
    *geometryClear = 0x40600;
    *primR = 0xFF;
    *primG = 0xFF;
    *primB = 0xFF;
    *primA = 0xFF;
    *envR = 0xFF;
    *envG = 0xFF;
    *envB = 0xFF;
    *envA = 0xFF;
    *renderFlags = 0;
    *renderMode = 5;
    *combine = 0x2B;
    return 1;
}
void actor_get_tint(Actor *, s32 *, s32 *, s32 *, s32 *);

u8 holten_rope_set_actor_material(void *rope, u32 *geometrySet, u32 *geometryClear, u32 *primR,
                 u32 *primG, u32 *primB, u32 *primA, u32 *envR,
                 u32 *envG, u32 *envB, u32 *envA, u32 *renderFlags,
                 s8 *renderMode, s8 *combine) {
    u8 result;
    HoltenRopeEffect *effect = (HoltenRopeEffect *)rope;
    // RULE-EXCEPTION: frame, the reference reserves a home at sp+0x5C that no instruction touches; without link the named homes sit one word higher (target at 0x5C not 0x58, score 44)
    HoltenRopeLink *link = &effect->link;
    Actor *target = link->target;
    s32 red;
    s32 green;
    s32 blue;
    s32 tintAlpha;

    result = 1;
    actor_get_tint(target, &red, &green, &blue, &tintAlpha);
    if (target->tintMode & 1) {
        *geometrySet = 0x200005;
        *geometryClear = 0x60600;
        *primR = red;
        *primG = green;
        *primB = blue;
        *primA = 0xFF;
        *envR = *envG = *envB = tintAlpha;
        *envA = 0xFF;
        *renderFlags = 0x100000;
        *renderMode = 5;
        *combine = 0x2F;
    } else {
        result = holten_rope_set_white_material((s32)effect, geometrySet, geometryClear, primR, primG,
                              primB, primA, envR, envG, envB, envA,
                              renderFlags, renderMode, combine);
    }
    return result;
}

s32 holten_rope_build_fixed_x_span(HoltenRopeEffect *rope) {
    f32 x;
    s32 i;

    x = -1000.0f;
    for (i = 0; i < 10; i++, x += 222.22223f) {
        HoltenRopePoint *point = &rope->points[i];

        point->x = x;
        point->y = 0.0f;
        point->z = 0.0f;
    }
    rope->flags &= ~2;
    return 1;
}
typedef struct {
    u8 pad_0[0x44];
    u8 lifecycleCallback;
} HoltenRopeState;

void effect_release_slots(void *, void *);

void holten_rope_release(u8 *rope) {
    void (*callback)(void *);

    effect_release_slots(rope + 0x140, rope);
    callback = gHoltenRopeFreeCallbacks[((HoltenRopeState *)rope)->lifecycleCallback];
    if (callback != 0) {
        callback(rope);
    }
}
void holten_rope_release(u8 *arg0);

void holten_rope_free_later(void *effect) {
    holten_rope_release(effect);
    effect_free(effect);
}
void holten_rope_free(void *effect) {
    holten_rope_release(effect);
    effect_free(effect);
}

/*
 * This unit's complete .data section, 0x8008FAF0-0x8008FB74 plus end-of-object
 * padding to 0x8008FB80: the state, update and render callback tables, the two
 * display lists referenced only by the record at 0x8008BF00, which carries this
 * unit's callbacks, and two callback tables indexed by the byte at 0x44.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */

HoltenRopeStateCallback gHoltenRopeEndCallbacks[] = {
    (HoltenRopeStateCallback)holten_rope_resolve_actor_or_fixed_end,
    (HoltenRopeStateCallback)reins_resolve_rope_end,
};
HoltenRopeUpdateCallback gHoltenRopeUpdateCallbacks[] = {
    (HoltenRopeUpdateCallback)holten_rope_build_straight_points,
    holten_rope_build_semicircle,
    holten_rope_build_sagging_arc,
    holten_rope_update_spring_arc,
    holten_rope_build_x_steps,
    holten_rope_build_fixed_x_span,
};
HoltenRopeRenderCallback gHoltenRopeRenderCallbacks[] = {
    (HoltenRopeRenderCallback)holten_rope_set_white_material,
    (HoltenRopeRenderCallback)holten_rope_set_actor_material,
};

Gfx gHoltenRopeSetupDL[] = {
    gsDPPipeSync(),
    gsSPMatrix(&gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPTexture(32768, 32768, 0, 0, 1),
    gsDPSetConvert(0, 0, 0, 0, 0, 255),
    gsSPEndDisplayList(),
};

Gfx gHoltenRopeEndDL[] = {
    gsDPPipeSync(),
    gsSPTexture(0, 0, 0, 0, 0),
    gsDPPipeSync(),
    gsDPSetConvert(175, -33, 7, 222, 114, 42),
    gsSPEndDisplayList(),
};

void (*gHoltenRopeEventCallbacks[])(void *, s32, u8) = { NULL, NULL };
void (*gHoltenRopeFreeCallbacks[])(void *) = { (void (*)(void *))reins_clear_rope_slot };
