#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_view.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/weapons/shot_tracer.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_path_owner_lifecycles.md
 */

typedef struct {
    s16 pos[3];
    s16 zero;
    s16 u;
    s16 v;
    u8 unk_C[4];
} ShotTracerVertex;

typedef struct ShotTracer {
    u8 unk_0[0x10];
    ShotTracerVertex quads[2][4];
    s16 lifetime;
    u8 unk_92[2];
    f32 x, y, z;
    f32 pitch, yaw;
    f32 travelSpeed, stopDistance;
    f32 targetX, targetY, targetZ;
    f32 halfWidth, stripLength;
    f32 dx, dy, dz;
    s8 attached;
    u8 unk_D1;
    s16 activeTicks, idleTicks, pulseTimer;
    s16 texture;
    u8 ownerKey, drawn;
    Actor *owner;
    s16 requiredAnimation;
    u8 joint, jointRefreshDelay;
    f32 localStartX, localStartY, localStartZ, localEndX, localEndY, localEndZ;
    u8 impactMaterial, fireDelay, testActors, unk_FF;
} ShotTracer;

/* This unit's complete .data section, one display list at
 * 0x800889E0-0x80088A00. Native code does not reference it; the record at
 * 0x8008B6E0 that carries this unit's callbacks points at it.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx gShotTracerSetupDL[] = {
    gsDPPipeSync(),
    gsSPClearGeometryMode(G_CULL_BOTH | G_LIGHTING),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsSPEndDisplayList(),
};
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 math_atan2(f32, f32);

void shot_tracer_create(s32 arg0, f32 startX, f32 startY, f32 startZ, f32 targetX, f32 targetY, f32 targetZ,
                        f32 travelSpeed, f32 stopDistance, f32 halfWidth, f32 stripLength, s16 lifetime,
                        u16 texture, s8 attached, s16 activeTicks, s16 idleTicks, s32 owner, u8 ownerKey, u8 joint,
                        s32 requiredAnimation, u8 impactMaterial, u8 testActors, f32 localStartX, f32 localStartY,
                        f32 localStartZ, f32 localEndX, f32 localEndY, f32 localEndZ) {
    ShotTracer *effect;
    s32 width;
    s32 height;
    s32 i;

    effect = effect_create(0xB, 0, 0x100, 1, 0xFF, 1);
    if (effect != NULL) {
        effect->lifetime = lifetime;
        effect->x = startX;
        effect->y = startY;
        effect->z = startZ;
        effect->yaw = math_atan2(-(targetX - startX), -(targetZ - startZ));
        effect->pitch = math_atan2(targetY - startY,
                                   sqrtf((targetX - startX) * (targetX - startX) + (targetZ - startZ) * (targetZ - startZ)));
        effect->dx = 0.0f;
        effect->dy = 0.0f;
        effect->dz = 0.0f;
        effect->targetX = targetX;
        effect->targetY = targetY;
        effect->targetZ = targetZ;
        effect->stopDistance = stopDistance;
        effect->travelSpeed = travelSpeed;
        effect->halfWidth = halfWidth;
        effect->stripLength = stripLength;
        effect->jointRefreshDelay = 0;
        effect->impactMaterial = impactMaterial;
        effect->fireDelay = 0;
        effect->testActors = testActors;
        effect->owner = (Actor *)owner;
        effect->texture = texture;
        effect->attached = attached;
        if (effect->attached != 0) {
            if (owner == 0) {
                effect_free_now(effect);
                return;
            }
            effect->activeTicks = activeTicks;
            effect->pulseTimer = -idleTicks;
            effect->idleTicks = idleTicks;
            effect->ownerKey = ownerKey;
            effect->joint = joint;
            effect->requiredAnimation = requiredAnimation;
            effect->localStartX = localStartX;
            effect->localStartY = localStartY;
            effect->localStartZ = localStartZ;
            effect->localEndX = localEndX;
            effect->localEndY = localEndY;
            effect->localEndZ = localEndZ;
        } else {
            effect->pulseTimer = 1;
            effect->requiredAnimation = -1;
        }
        for (i = 0; i < 2; i++) {
            width = (gEffectTextureSources[effect->texture]->width - 1) << 5;
            height = (gEffectTextureSources[effect->texture]->height - 1) << 5;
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
        effect->drawn = 0;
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
void shot_impact_create(f32, f32, f32, s32, s32, s32, s32);
s32 material_get_kind(s32);
s32 guRandom(void);

void shot_tracer_update(void *data) {
    f32 x;
    f32 y;
    f32 z;
    f32 dirZ;
    f32 dirY;
    f32 dirX;
    f32 s;
    f32 c;
    f32 stopDistance;
    f32 distance;
    f32 shotSpeed;
    f32 (*matrix)[4];
    s32 playerIndex;
    s32 texture;
    s32 fire;
    s32 impactMaterial;
    ShotTracer *effect = data;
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

    texture = 0x23;
    distance = 0.0f;
    effect->lifetime -= gFrameTicks;
    if (effect->lifetime < 0 ||
        (effect->owner != NULL && effect->requiredAnimation != -1 &&
         effect->owner->animationId.uh != effect->requiredAnimation)) {
        effect_destroy(effect);
        return;
    }
    if (effect->attached != 0) {
        if (effect->jointRefreshDelay == 0) {
            if (effect->owner != NULL && effect->owner->jointMatrices != NULL &&
                 effect->owner->unique_id == effect->ownerKey) {
                playerIndex = effect->owner->playerIndex;
                if (playerIndex != 0xFF) {
                    matrix = effect->owner->jointMatrices[effect->joint];
                    matrix_transform_point(matrix, effect->localStartX, effect->localStartY, effect->localStartZ,
                                           &effect->x, &effect->y, &effect->z);
                    matrix_transform_point(matrix, effect->localEndX, effect->localEndY, effect->localEndZ,
                                           &effect->targetX, &effect->targetY, &effect->targetZ);
                    effect->jointRefreshDelay = 3;
                }
            }
        } else {
            effect->jointRefreshDelay--;
        }
        effect->pulseTimer -= gFrameTicks;
        if (effect->pulseTimer < -effect->idleTicks) {
            effect->pulseTimer = effect->activeTicks;
            if (effect->owner != NULL && effect->owner->jointMatrices != NULL &&
                 effect->owner->unique_id == effect->ownerKey) {
                matrix = effect->owner->jointMatrices[effect->joint];
                matrix_transform_point(matrix, effect->localStartX, effect->localStartY, effect->localStartZ,
                                       &effect->x, &effect->y, &effect->z);
                playerIndex = effect->owner->playerIndex;
                matrix_transform_point(matrix, effect->localEndX, effect->localEndY, effect->localEndZ,
                                       &effect->targetX, &effect->targetY, &effect->targetZ);
                stopDistance = 0.0f;
                if (effect->fireDelay-- == 0) {
                    effect->fireDelay = 2;
                    fire = 1;
                } else {
                    fire = 0;
                }
                if (effect->travelSpeed == 0.0f) {
                    shotSpeed = guRandom() % 70 + 40.0f;
                } else {
                    shotSpeed = effect->travelSpeed;
                }
                impactMaterial = 0;
                if (playerIndex != 0xFF) {
                    if (effect->owner->moveAngle - effect->owner->extension->aimYawOffset == gPlayerShotImpacts[playerIndex].yaw &&
                        effect->owner->aimPitch == gPlayerShotImpacts[playerIndex].pitch) {
                        effect->targetX = gPlayerShotImpacts[playerIndex].x;
                        effect->targetY = gPlayerShotImpacts[playerIndex].y;
                        effect->targetZ = gPlayerShotImpacts[playerIndex].z;
                        if (gMultiplayer == 0 && guRandom() % 100 < gPlayerShotImpacts[playerIndex].chance) {
                            delta[0] = effect->targetX - effect->x;
                            delta[1] = effect->targetY - effect->y;
                            delta[2] = effect->targetZ - effect->z;
                            vector_scale(gPlayerShotImpacts[playerIndex].normal,
                                         2.0f * vector_dot(gPlayerShotImpacts[playerIndex].normal, delta), spray);
                            vector_subtract_second(delta, spray, spray);
                            spray[0] += effect->targetX;
                            spray[1] += effect->targetY;
                            spray[2] += effect->targetZ;
                            shot_tracer_create(0, effect->targetX, effect->targetY, effect->targetZ, spray[0],
                                spray[1], spray[2],
                                          guRandom() % 35 + 20.0f, 0.0f, 8.0f, 320.0f, 0x1E, 0x23, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                          0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
                            sound_play(guRandom() % 6 + 0x2B, 10000, 0, 0, playerIndex, effect->targetX,
                                       effect->targetY,
                                          effect->targetZ, 500, 2000);
                        }
                        stopDistance = 1.0f;
                    } else {
                        angle = effect->owner->aimPitch * 200;
                        math_heading_offset(effect->owner->moveAngle - effect->owner->extension->aimYawOffset, 2000.0f, angle * 0.005493164f,
                                      &effect->targetX, &effect->targetZ, &effect->targetY);
                        effect->targetX += effect->x;
                        effect->targetY += effect->y;
                        effect->targetZ += effect->z;
                    }
                    effect->stripLength = guRandom() % 3 * 80.0f + 80.0f;
                } else {
                    if (fire) {
                        hitX = effect->targetX - effect->x;
                        hitY = effect->targetY - effect->y;
                        hitZ = effect->targetZ - effect->z;
                        // RULE-EXCEPTION: variable reuse (ruling of 2026-12-25): length and scale hold a vector length and a vector
                        // multiplier here and again in the step below; the ROM frame (0x128) has no room for another local; without it 666 (frame 0x130).
                        length = sqrtf(hitX * hitX + hitY * hitY + hitZ * hitZ);
                        scale = 75.0f * shotSpeed / length;
                        if (collision_cast_ray(effect->x, effect->y, effect->z, hitX * scale, hitY * scale, hitZ * scale, &hit, NULL,
                                          &hitX, &hitY, &hitZ, NULL, NULL, NULL, 0.0f) != 0) {
                            effect->targetX = hitX;
                            effect->targetY = hitY;
                            effect->targetZ = hitZ;
                            stopDistance = 1.0f;
                            index = (u32)(hit - (s32)gCollisionTriangles) / 12;
                            if (index >= 0 && index < gCollisionTriangleCount && gCollisionSurfaceFlags != NULL) {
                                impactMaterial = material_get_kind(gCollisionSurfaceFlags[index]);
                            }
                        }
                    }
                    texture = 0x43;
                }
                effect->yaw = math_atan2(-(effect->targetX - effect->x), -(effect->targetZ - effect->z));
                effect->pitch = math_atan2(effect->targetY - effect->y,
                                              sqrtf((effect->targetX - effect->x) * (effect->targetX - effect->x) +
                                                    (effect->targetZ - effect->z) * (effect->targetZ - effect->z)));
                effect->dx = 0.0f;
                effect->dy = 0.0f;
                effect->dz = 0.0f;
                if (fire) {
                    shot_tracer_create(0, effect->x, effect->y, effect->z, effect->targetX, effect->targetY,
                                       effect->targetZ,
                                  shotSpeed, stopDistance, 15.0f, 820.0f, 0x4B, texture, 0, 0, 0,
                                      (s32)effect->owner, 0, 0, 0, impactMaterial,
                                  effect->testActors, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
                }
            } else {
                effect_destroy(effect);
                return;
            }
        }
    } else {
        // RULE-EXCEPTION: empty else (ruling of 2026-12-25): the ROM reloads pulseTimer on the mode == 0 edge in the delay slot at 0x150E1D94,
        // but does not show what this arm held;
        // rom-leftover: 0x150E2594 lh $v0,0xD6($s0) is that arm's own reload, which no branch reaches;
        // without it 10062, or 1885 with distance = 0 as an integer constant.
    }
    if (effect->pulseTimer > 0) {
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
        if (effect->stopDistance != 0.0f) {
            distance = sqrtf((effect->targetX - effect->x) * (effect->targetX - effect->x) +
                             (effect->targetY - effect->y) * (effect->targetY - effect->y) +
                             (effect->targetZ - effect->z) * (effect->targetZ - effect->z));
        }
        if (effect->drawn == 0) {
            x *= 0.5f;
            y *= 0.5f;
            z *= 0.5f;
        }
        effect->dx = x;
        effect->dy = y;
        effect->dz = z;
        scale = effect->travelSpeed * gFrameTicks;
        if (distance < scale && effect->stopDistance != 0.0f) {
            x *= distance;
            y *= distance;
            z *= distance;
            effect->stripLength = distance;
        } else {
            x *= scale;
            y *= scale;
            z *= scale;
        }
        if (effect->testActors == 1) {
            ownerIndex = effect->owner != NULL ? effect->owner - gActors : 0;
            shot_hit_first_actor((u8 *)effect->owner, effect->x, effect->y, effect->z, effect->x + x, effect->y + y, effect->z + z,
                          ownerIndex, 0);
        }
        effect->x += x;
        effect->y += y;
        effect->z += z;
        if (effect->stopDistance != 0.0f) {
            length = sqrtf((effect->targetX - effect->x) * (effect->targetX - effect->x) +
                           (effect->targetY - effect->y) * (effect->targetY - effect->y) +
                           (effect->targetZ - effect->z) * (effect->targetZ - effect->z));
            if (length < effect->stopDistance || distance < length) {
                if (effect->impactMaterial != 0) {
                    shot_impact_create(effect->targetX, effect->targetY, effect->targetZ, 1, effect->impactMaterial,
                                       0, 0xFF);
                }
                effect_destroy(effect);
                return;
            }
            if (length < effect->stripLength) {
                effect->stripLength = length;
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

Gfx *shot_tracer_draw(Gfx *gdl, ShotTracer *tracer, s16 view) {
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
    f32 halfWidth;
    Game10EF60Owner owner;
    u8 flag;

    if (tracer->pulseTimer > 0) {
        points[0].x = tracer->x;
        points[0].y = tracer->y;
        points[0].z = tracer->z;
        points[1].x = tracer->x + tracer->stripLength * tracer->dx;
        points[1].y = tracer->y + tracer->stripLength * tracer->dy;
        points[1].z = tracer->z + tracer->stripLength * tracer->dz;
        camera[0] = gCameras[view].position.x;
        camera[1] = gCameras[view].position.y;
        camera[2] = gCameras[view].position.z;
        halfWidth = tracer->halfWidth;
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
        delta[0] = camera[0] - tracer->x;
        delta[1] = camera[1] - tracer->y;
        delta[2] = camera[2] - tracer->z;
        normal[0] = delta[1] * tracer->dz - delta[2] * tracer->dy;
        normal[1] = delta[2] * tracer->dx - delta[0] * tracer->dz;
        normal[2] = delta[0] * tracer->dy - delta[1] * tracer->dx;
        for (i = 0; i < 2; i++) {
            delta[0] = points[i].x - camera[0];
            delta[1] = points[i].y - camera[1];
            delta[2] = points[i].z - camera[2];
            normal[0] = delta[1] * tracer->dz - delta[2] * tracer->dy;
            normal[1] = delta[2] * tracer->dx - delta[0] * tracer->dz;
            normal[2] = delta[0] * tracer->dy - delta[1] * tracer->dx;
            length = sqrtf(normal[0] * normal[0] + normal[1] * normal[1] + normal[2] * normal[2]);
            if (length == 0.0f) {
                return gdl;
            }
            scale = halfWidth / length;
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
                tracer->quads[gFrameBufferIndex][i].pos[j] = corners[i][j];
            }
        }
        gdl = (Gfx *)texture_source_load((s32)gdl, gEffectTextureSources[tracer->texture], 0, &owner, 0, 0, 0, 2, 3);
        flag = 0;
        gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, 0x504A50, &flag);
        gSPVertex(gdl++, tracer->quads[gFrameBufferIndex], 4, 0);
        gSP1Triangle(gdl++, 0, 1, 3, 0);
        gSP1Triangle(gdl++, 0, 3, 2, 0);
    }
    tracer->drawn = 1;
    return gdl;
}
s32 shot_tracer_pass_display_list(s32 gdl, s32 viewIndex) {
    return gdl;
}
void shot_tracer_create(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32,
                   f32, s16, u16, s8, s16, s16, s32, u8, u8, s32,
                   u8, u8, f32, f32, f32, f32, f32, f32);

void shot_tracer_attach(s32 owner, u8 ownerKey, s16 joint, s32 requiredAnimation,
                   f32 localStartX, f32 localStartY, f32 localStartZ, f32 localEndX, f32 localEndY,
                   f32 localEndZ, s16 activeTicks, s16 idleTicks, u16 lifetime, u8 testActors) {
    shot_tracer_create(0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                  40.0f, 400.0f, (s32)lifetime, 0x27, 1, (s32)activeTicks,
                  (s32)idleTicks, owner, (s32)ownerKey, (s32)joint, requiredAnimation, 0,
                  (s32)testActors, localStartX, localStartY, localStartZ, localEndX, localEndY, localEndZ);
}

void shot_tracer_attach_sized(s32 owner, u8 ownerKey, s16 joint, s32 requiredAnimation,
                   f32 localStartX, f32 localStartY, f32 localStartZ, f32 localEndX, f32 localEndY,
                   f32 localEndZ, s16 activeTicks, s16 idleTicks, u16 lifetime,
                   f32 halfWidth, f32 stripLength, u8 testActors, f32 travelSpeed) {
    shot_tracer_create(0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, travelSpeed, 0.0f,
                  halfWidth, stripLength, (s32)lifetime, 0x27, 1, (s32)activeTicks,
                  (s32)idleTicks, owner, (s32)ownerKey, (s32)joint, requiredAnimation, 0,
                  (s32)testActors, localStartX, localStartY, localStartZ, localEndX, localEndY, localEndZ);
}
void shot_tracer_post_draw(s32 gdl, s32 type, s16 viewIndex) {
    shot_tracer_pass_display_list(gdl, (s32) viewIndex);
}
void shot_tracer_event(ShotTracer *tracer, EffectEvent *event, u8 eventType) {
    Actor *owner;

    if (eventType == 0x2D) {
        owner = event->subject.actor;
        if (owner == tracer->owner) {
            tracer->owner = event->unk_04.actor;
            tracer->ownerKey = event->unk_09;
            return;
        }
        if (tracer->owner == event->unk_04.actor) {
            tracer->owner = owner;
            tracer->ownerKey = event->unk_08;
        }
    }
}
