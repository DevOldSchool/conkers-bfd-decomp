#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_view.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_10EF60.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_path_owner_lifecycles.md
 */

typedef struct {
    s16 pos[3];
    s16 zero;
    s16 u;
    s16 v;
    u8 padC[4];
} Game10EF60Vertex;

typedef struct Game10EF60Effect {
    u8 pad0[0x10];
    Game10EF60Vertex quads[2][4];
    s16 lifetime;
    u8 pad92[2];
    f32 x, y, z;
    f32 pitch, yaw;
    f32 scale, speed;
    f32 target_x, target_y, target_z;
    f32 range, rate;
    f32 dx, dy, dz;
    s8 mode;
    u8 padD1;
    s16 fieldD2, fieldD4, fieldD6;
    s16 material;
    u8 fieldDA, fieldDB;
    Actor *owner;
    s16 timeout;
    u8 fieldE2, fieldE3;
    f32 fieldE4, fieldE8, fieldEC, fieldF0, fieldF4, fieldF8;
    u8 fieldFC, fieldFD, fieldFE, padFF;
} Game10EF60Effect;

/* This unit's complete .data section, one display list at
 * 0x800889E0-0x80088A00. Native code does not reference it; the record at
 * 0x8008B6E0 that carries this unit's callbacks points at it.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx D_800889E0[] = {
    gsDPPipeSync(),
    gsSPClearGeometryMode(G_CULL_BOTH | G_LIGHTING),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsSPEndDisplayList(),
};
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 math_atan2(f32, f32);

void func_150E1AB0(s32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 scale, f32 speed, f32 range, f32 rate, s16 lifetime, u16 material, s8 arg13, s16 arg14, s16 arg15, s32 owner, u8 arg17, u8 arg18, s32 timeout, u8 arg20, u8 arg21, f32 arg22, f32 arg23, f32 arg24, f32 arg25, f32 arg26, f32 arg27) {
    Game10EF60Effect *effect;
    s32 width;
    s32 height;
    s32 i;

    effect = effect_create(0xB, 0, 0x100, 1, 0xFF, 1);
    if (effect != NULL) {
        effect->lifetime = lifetime;
        effect->x = arg1;
        effect->y = arg2;
        effect->z = arg3;
        effect->yaw = math_atan2(-(arg4 - arg1), -(arg6 - arg3));
        effect->pitch = math_atan2(arg5 - arg2, sqrtf((arg4 - arg1) * (arg4 - arg1) + (arg6 - arg3) * (arg6 - arg3)));
        effect->dx = 0.0f;
        effect->dy = 0.0f;
        effect->dz = 0.0f;
        effect->target_x = arg4;
        effect->target_y = arg5;
        effect->target_z = arg6;
        effect->speed = speed;
        effect->scale = scale;
        effect->range = range;
        effect->rate = rate;
        effect->fieldE3 = 0;
        effect->fieldFC = arg20;
        effect->fieldFD = 0;
        effect->fieldFE = arg21;
        effect->owner = (Actor *)owner;
        effect->material = material;
        effect->mode = arg13;
        if (effect->mode != 0) {
            if (owner == 0) {
                effect_free_now(effect);
                return;
            }
            effect->fieldD2 = arg14;
            effect->fieldD6 = -arg15;
            effect->fieldD4 = arg15;
            effect->fieldDA = arg17;
            effect->fieldE2 = arg18;
            effect->timeout = timeout;
            effect->fieldE4 = arg22;
            effect->fieldE8 = arg23;
            effect->fieldEC = arg24;
            effect->fieldF0 = arg25;
            effect->fieldF4 = arg26;
            effect->fieldF8 = arg27;
        } else {
            effect->fieldD6 = 1;
            effect->timeout = -1;
        }
        for (i = 0; i < 2; i++) {
            width = (gEffectTextureSources[effect->material]->width - 1) << 5;
            height = (gEffectTextureSources[effect->material]->height - 1) << 5;
            effect->quads[i][2].u = 0x2000;
            effect->quads[i][2].v = 0x2000;
            effect->quads[i][2].zero = 0;
            effect->quads[i][0].u = width + 0x2000;
            effect->quads[i][0].v = 0x2000;
            effect->quads[i][0].zero = 0;
            effect->quads[i][3].u = 0x2000;
            effect->quads[i][3].v = height + 0x2000;
            effect->quads[i][3].zero = 0;
            effect->quads[i][1].u = width + 0x2000;
            effect->quads[i][1].v = height + 0x2000;
            effect->quads[i][1].zero = 0;
        }
        effect->fieldDB = 0;
    }
}

s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void vector_subtract_second(void *, void *, void *);
void vector_scale(void *, f32, void *);
s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
f32 math_cos(f32);
f32 math_sin(f32);
f32 vector_dot(f32 *, f32 *);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void math_heading_offset(u16, f32, f32, f32 *, f32 *, f32 *);
s32 shot_hit_first_actor(u8 *, f32, f32, f32, f32, f32, f32, s32, s32);
void func_150E4550(f32, f32, f32, s32, s32, s32, s32);
s32 material_get_kind(s32);
s32 guRandom(void);

void func_150E1D14(void *arg0) {
    f32 x;
    f32 y;
    f32 z;
    f32 dirZ;
    f32 dirY;
    f32 dirX;
    f32 s;
    f32 c;
    f32 hitAlpha;
    f32 distance;
    f32 speed;
    f32 (*matrix)[4];
    s32 range;
    s32 material;
    s32 fire;
    s32 surface;
    Game10EF60Effect *effect = arg0;
    f32 delta[3];
    f32 spray[3];
    f32 length;
    f32 scale;
    f32 hitX;
    f32 hitY;
    f32 hitZ;
    s16 angle;
    s32 hit;
    s32 index;
    s32 ownerIndex;

    material = 0x23;
    distance = 0.0f;
    effect->lifetime -= gFrameTicks;
    if (effect->lifetime < 0 ||
        (effect->owner != NULL && effect->timeout != -1 && effect->owner->animationId.uh != effect->timeout)) {
        effect_destroy(effect);
        return;
    }
    if (effect->mode != 0) {
        if (effect->fieldE3 == 0) {
            if (effect->owner != NULL && effect->owner->jointMatrices != NULL && effect->owner->unique_id == effect->fieldDA) {
                range = effect->owner->playerIndex;
                if (range != 0xFF) {
                    matrix = effect->owner->jointMatrices[effect->fieldE2];
                    matrix_transform_point(matrix, effect->fieldE4, effect->fieldE8, effect->fieldEC, &effect->x, &effect->y, &effect->z);
                    matrix_transform_point(matrix, effect->fieldF0, effect->fieldF4, effect->fieldF8, &effect->target_x, &effect->target_y, &effect->target_z);
                    effect->fieldE3 = 3;
                }
            }
        } else {
            effect->fieldE3--;
        }
        effect->fieldD6 -= gFrameTicks;
        if (effect->fieldD6 < -effect->fieldD4) {
            effect->fieldD6 = effect->fieldD2;
            if (effect->owner != NULL && effect->owner->jointMatrices != NULL && effect->owner->unique_id == effect->fieldDA) {
                matrix = effect->owner->jointMatrices[effect->fieldE2];
                matrix_transform_point(matrix, effect->fieldE4, effect->fieldE8, effect->fieldEC, &effect->x, &effect->y, &effect->z);
                range = effect->owner->playerIndex;
                matrix_transform_point(matrix, effect->fieldF0, effect->fieldF4, effect->fieldF8, &effect->target_x, &effect->target_y, &effect->target_z);
                hitAlpha = 0.0f;
                if (effect->fieldFD-- == 0) {
                    effect->fieldFD = 2;
                    fire = 1;
                } else {
                    fire = 0;
                }
                if (effect->scale == 0.0f) {
                    speed = guRandom() % 70 + 40.0f;
                } else {
                    speed = effect->scale;
                }
                surface = 0;
                if (range != 0xFF) {
                    if (effect->owner->moveAngle - effect->owner->extension->aimYawOffset == D_800D9960[range].yaw &&
                        effect->owner->aimPitch == D_800D9960[range].pitch) {
                        effect->target_x = D_800D9960[range].x;
                        effect->target_y = D_800D9960[range].y;
                        effect->target_z = D_800D9960[range].z;
                        if (gMultiplayer == 0 && guRandom() % 100 < D_800D9960[range].chance) {
                            delta[0] = effect->target_x - effect->x;
                            delta[1] = effect->target_y - effect->y;
                            delta[2] = effect->target_z - effect->z;
                            vector_scale(D_800D9960[range].normal, 2.0f * vector_dot(D_800D9960[range].normal, delta), spray);
                            vector_subtract_second(delta, spray, spray);
                            spray[0] += effect->target_x;
                            spray[1] += effect->target_y;
                            spray[2] += effect->target_z;
                            func_150E1AB0(0, effect->target_x, effect->target_y, effect->target_z, spray[0], spray[1], spray[2],
                                          guRandom() % 35 + 20.0f, 0.0f, 8.0f, 320.0f, 0x1E, 0x23, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                          0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
                            sound_play(guRandom() % 6 + 0x2B, 10000, 0, 0, range, effect->target_x, effect->target_y,
                                          effect->target_z, 500, 2000);
                        }
                        hitAlpha = 1.0f;
                    } else {
                        angle = effect->owner->aimPitch * 200;
                        math_heading_offset(effect->owner->moveAngle - effect->owner->extension->aimYawOffset, 2000.0f, angle * 0.005493164f,
                                      &effect->target_x, &effect->target_z, &effect->target_y);
                        effect->target_x += effect->x;
                        effect->target_y += effect->y;
                        effect->target_z += effect->z;
                    }
                    effect->rate = guRandom() % 3 * 80.0f + 80.0f;
                } else {
                    if (fire) {
                        hitX = effect->target_x - effect->x;
                        hitY = effect->target_y - effect->y;
                        hitZ = effect->target_z - effect->z;
                        // RULE-EXCEPTION: variable reuse (ruling of 2026-12-25): length and scale hold a vector length and a vector
                        // multiplier here and again in the step below; the ROM frame (0x128) has no room for another local; without it 666 (frame 0x130).
                        length = sqrtf(hitX * hitX + hitY * hitY + hitZ * hitZ);
                        scale = 75.0f * speed / length;
                        if (collision_cast_ray(effect->x, effect->y, effect->z, hitX * scale, hitY * scale, hitZ * scale, &hit, NULL,
                                          &hitX, &hitY, &hitZ, NULL, NULL, NULL, 0.0f) != 0) {
                            effect->target_x = hitX;
                            effect->target_y = hitY;
                            effect->target_z = hitZ;
                            hitAlpha = 1.0f;
                            index = (u32)(hit - (s32)gCollisionTriangles) / 12;
                            if (index >= 0 && index < gCollisionTriangleCount && gCollisionSurfaceFlags != NULL) {
                                surface = material_get_kind(gCollisionSurfaceFlags[index]);
                            }
                        }
                    }
                    material = 0x43;
                }
                effect->yaw = math_atan2(-(effect->target_x - effect->x), -(effect->target_z - effect->z));
                effect->pitch = math_atan2(effect->target_y - effect->y,
                                              sqrtf((effect->target_x - effect->x) * (effect->target_x - effect->x) +
                                                    (effect->target_z - effect->z) * (effect->target_z - effect->z)));
                effect->dx = 0.0f;
                effect->dy = 0.0f;
                effect->dz = 0.0f;
                if (fire) {
                    func_150E1AB0(0, effect->x, effect->y, effect->z, effect->target_x, effect->target_y, effect->target_z,
                                  speed, hitAlpha, 15.0f, 820.0f, 0x4B, material, 0, 0, 0, (s32)effect->owner, 0, 0, 0, surface,
                                  effect->fieldFE, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
                }
            } else {
                effect_destroy(effect);
                return;
            }
        }
    } else {
        // RULE-EXCEPTION: empty else (ruling of 2026-12-25): the ROM reloads fieldD6 on the mode == 0 edge in the delay slot at 0x150E1D94,
        // but does not show what this arm held;
        // rom-leftover: 0x150E2594 lh $v0,0xD6($s0) is that arm's own reload, which no branch reaches;
        // without it 10062, or 1885 with distance = 0 as an integer constant.
    }
    if (effect->fieldD6 > 0) {
        x = -1.0f;
        y = 0.0f;
        z = 0.0f;
        s = math_sin(effect->pitch);
        c = math_cos(effect->pitch);
        dirZ = z;
        dirY = c * y - s * x;
        dirX = s * y + c * x;
        s = math_sin(effect->yaw);
        c = math_cos(effect->yaw);
        x = c * dirZ + s * dirX;
        y = dirY;
        z = -s * dirZ + c * dirX;
        if (effect->speed != 0.0f) {
            distance = sqrtf((effect->target_x - effect->x) * (effect->target_x - effect->x) +
                             (effect->target_y - effect->y) * (effect->target_y - effect->y) +
                             (effect->target_z - effect->z) * (effect->target_z - effect->z));
        }
        if (effect->fieldDB == 0) {
            x *= 0.5f;
            y *= 0.5f;
            z *= 0.5f;
        }
        effect->dx = x;
        effect->dy = y;
        effect->dz = z;
        scale = effect->scale * gFrameTicks;
        if (distance < scale && effect->speed != 0.0f) {
            x *= distance;
            y *= distance;
            z *= distance;
            effect->rate = distance;
        } else {
            x *= scale;
            y *= scale;
            z *= scale;
        }
        if (effect->fieldFE == 1) {
            ownerIndex = effect->owner != NULL ? effect->owner - gActors : 0;
            shot_hit_first_actor((u8 *)effect->owner, effect->x, effect->y, effect->z, effect->x + x, effect->y + y, effect->z + z,
                          ownerIndex, 0);
        }
        effect->x += x;
        effect->y += y;
        effect->z += z;
        if (effect->speed != 0.0f) {
            length = sqrtf((effect->target_x - effect->x) * (effect->target_x - effect->x) +
                           (effect->target_y - effect->y) * (effect->target_y - effect->y) +
                           (effect->target_z - effect->z) * (effect->target_z - effect->z));
            if (length < effect->speed || distance < length) {
                if (effect->fieldFC != 0) {
                    func_150E4550(effect->target_x, effect->target_y, effect->target_z, 1, effect->fieldFC, 0, 0xFF);
                }
                effect_destroy(effect);
                return;
            }
            if (length < effect->rate) {
                effect->rate = length;
            }
        }
    }
}
typedef struct Game10EF60Owner {
    u8 pad0[0x10];
    void *output;
} Game10EF60Owner;

s32 texture_source_load(s32, TextureSource *, s32, void *, s32, s32, s32, s32, s32);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

Gfx *func_150E28DC(Gfx *gdl, Game10EF60Effect *arg1, s16 arg2) {
    Vec3f points[2];
    f32 camera[3];
    f32 normal[3];
    f32 delta[3];
    s32 i;
    s32 j;
    f32 corners[4][3];
    f32 length;
    f32 scale;
    f32 temp;
    f32 distances[2];
    f32 range;
    Game10EF60Owner owner;
    u8 flag;

    if (arg1->fieldD6 > 0) {
        points[0].x = arg1->x;
        points[0].y = arg1->y;
        points[0].z = arg1->z;
        points[1].x = arg1->x + arg1->rate * arg1->dx;
        points[1].y = arg1->y + arg1->rate * arg1->dy;
        points[1].z = arg1->z + arg1->rate * arg1->dz;
        camera[0] = gCameras[arg2].position.x;
        camera[1] = gCameras[arg2].position.y;
        camera[2] = gCameras[arg2].position.z;
        range = arg1->range;
        for (i = 0; i < 2; i++) {
            distances[i] = (points[i].x - camera[0]) * (points[i].x - camera[0]) + (points[i].y - camera[1]) * (points[i].y - camera[1]) + (points[i].z - camera[2]) * (points[i].z - camera[2]);
        }
        temp = points[1].x;
        points[1].x = points[0].x;
        points[0].x = temp;
        temp = points[1].y;
        points[1].y = points[0].y;
        points[0].y = temp;
        temp = points[1].z;
        points[1].z = points[0].z;
        points[0].z = temp;
        delta[0] = camera[0] - arg1->x;
        delta[1] = camera[1] - arg1->y;
        delta[2] = camera[2] - arg1->z;
        normal[0] = delta[1] * arg1->dz - delta[2] * arg1->dy;
        normal[1] = delta[2] * arg1->dx - delta[0] * arg1->dz;
        normal[2] = delta[0] * arg1->dy - delta[1] * arg1->dx;
        for (i = 0; i < 2; i++) {
            delta[0] = points[i].x - camera[0];
            delta[1] = points[i].y - camera[1];
            delta[2] = points[i].z - camera[2];
            normal[0] = delta[1] * arg1->dz - delta[2] * arg1->dy;
            normal[1] = delta[2] * arg1->dx - delta[0] * arg1->dz;
            normal[2] = delta[0] * arg1->dy - delta[1] * arg1->dx;
            length = sqrtf(normal[0] * normal[0] + normal[1] * normal[1] + normal[2] * normal[2]);
            if (length == 0.0f) {
                return gdl;
            }
            scale = range / length;
            normal[0] *= scale;
            normal[1] *= scale;
            normal[2] *= scale;
            corners[i * 2][0] = points[i].x + normal[0];
            corners[i * 2][1] = points[i].y + normal[1];
            corners[i * 2][2] = points[i].z + normal[2];
            corners[i * 2 + 1][0] = points[i].x - normal[0];
            corners[i * 2 + 1][1] = points[i].y - normal[1];
            corners[i * 2 + 1][2] = points[i].z - normal[2];
        }
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                arg1->quads[gFrameBufferIndex][i].pos[j] = corners[i][j];
            }
        }
        gdl = (Gfx *)texture_source_load((s32)gdl, gEffectTextureSources[arg1->material], 0, &owner, 0, 0, 0, 2, 3);
        flag = 0;
        gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, 0x504A50, &flag);
        gSPVertex(gdl++, arg1->quads[gFrameBufferIndex], 4, 0);
        gSP1Triangle(gdl++, 0, 1, 3, 0);
        gSP1Triangle(gdl++, 0, 3, 2, 0);
    }
    arg1->fieldDB = 1;
    return gdl;
}
s32 func_150E2DA4(s32 arg0, s32 arg1) {
    return arg0;
}
void func_150E1AB0(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32,
                   f32, s16, u16, s8, s16, s16, s32, u8, u8, s32,
                   u8, u8, f32, f32, f32, f32, f32, f32);

void func_150E2DB4(s32 owner, u8 arg1, s16 arg2, s32 timeout,
                   f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8,
                   f32 arg9, s16 arg10, s16 arg11, u16 lifetime, u8 arg13) {
    func_150E1AB0(0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                  40.0f, 400.0f, (s32)lifetime, 0x27, 1, (s32)arg10,
                  (s32)arg11, owner, (s32)arg1, (s32)arg2, timeout, 0,
                  (s32)arg13, arg4, arg5, arg6, arg7, arg8, arg9);
}

void func_150E2EA4(s32 owner, u8 arg1, s16 arg2, s32 timeout,
                   f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8,
                   f32 arg9, s16 arg10, s16 arg11, u16 lifetime,
                   f32 range, f32 rate, u8 arg15, f32 scale) {
    func_150E1AB0(0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, scale, 0.0f,
                  range, rate, (s32)lifetime, 0x27, 1, (s32)arg10,
                  (s32)arg11, owner, (s32)arg1, (s32)arg2, timeout, 0,
                  (s32)arg15, arg4, arg5, arg6, arg7, arg8, arg9);
}
void func_150E2F90(s32 arg0, s32 arg1, s16 arg2) {
    func_150E2DA4(arg0, (s32) arg2);
}
void func_150E2FC0(Game10EF60Effect *arg0, EffectEvent *arg1, u8 arg2) {
    Actor *owner;

    if (arg2 == 0x2D) {
        owner = arg1->subject.actor;
        if (owner == arg0->owner) {
            arg0->owner = arg1->unk_04.actor;
            arg0->fieldDA = arg1->unk_09;
            return;
        }
        if (arg0->owner == arg1->unk_04.actor) {
            arg0->owner = owner;
            arg0->fieldDA = arg1->unk_08;
        }
    }
}
