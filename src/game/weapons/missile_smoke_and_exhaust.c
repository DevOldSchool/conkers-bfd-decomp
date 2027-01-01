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
 * Reviewed source unit: src/game/weapons/missile_smoke_and_exhaust.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_composite_emitter_timed_groups.md
 */

typedef struct MissileTrailParams {
    void *owner;
    u8 actorKey;
    u8 jointIndex;
    u8 unk_6[2];
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    f32 pointsPerUnit;
    s16 intensity;
    s16 fadeDelay;
    s16 fadeRate;
    u8 unk_1E[2];
    f32 width;
    f32 growthRate;
    u8 texStepBase;
    u8 texStepRange;
    u8 scrollRate;
    u8 fadeInCount;
    u8 fadeInStep;
    u8 fadeOutCount;
    u8 fadeOutStep;
    u8 unk_2F;
} MissileTrailParams;

void *missile_smoke_trail_create(void *, u8);
void missile_drip_create(Actor *, u8);
void missile_exhaust_create(Actor *, u8);
void sound_play_at_actor_channel2(s32, void *, s32, s32, s32);

void missile_effects_create(Actor *missile, u8 eventKey) {
    MissileTrailParams packet;
    f32 origin[3];

    packet.owner = missile;
    packet.actorKey = missile->unique_id;
    packet.jointIndex = 1;
    packet.offsetX = 0.0f;
    packet.offsetY = 0.0f;
    packet.offsetZ = 0.0f;
    packet.fadeInCount = 1;
    packet.fadeInStep = 0xFF;
    packet.fadeOutCount = 8;
    packet.fadeOutStep = 0x1F;
    packet.intensity = 0xAA;
    packet.fadeDelay = 0x28;
    packet.fadeRate = 7;
    packet.texStepBase = 2;
    packet.texStepRange = 4;
    packet.scrollRate = 1;
    packet.pointsPerUnit = 0.018000001f;
    packet.width = 30.0f;
    packet.growthRate = 0.98100007f;
    missile_smoke_trail_create(&packet, eventKey);
    missile_drip_create(missile, eventKey);
    missile_exhaust_create(missile, eventKey);
    sound_play_at_actor_channel2(0x1AA, missile, 0x55F0, 0x3E8, 0xFA0);
    origin[0] = 0.0f;
    origin[1] = 0.0f;
    origin[2] = 0.0f;
    light_effect_create_at_joint(missile, 1, origin, 2, 0x12C, 0x50, 0xFF, 0xFF,
                   0x75, 0xFF, 0, -1, 0, 0, eventKey, 1);
}

typedef struct {
    MissileTrailParams request;
    s8 flags;
    u8 unk_31[3];
    Vec3f previous;
    f32 pendingPoints;
    s8 texture;
    u8 unk_45[3];
    f32 age;
    s8 textureOffset;
    u8 unk_4D[3];
} MissileTrailInit;

void *memcpy(void *, const void *, u32);
struct TrailGroundPacket;
void *trail_effect_create(TrailEffectParams *, s32, s32, s32, s32, s32, s32, s32, struct TrailGroundPacket *, u8, s32);
s32 missile_get_trail_point();

void *missile_smoke_trail_create(void *request, u8 eventKey) {
    TrailEffectParams params;
    MissileTrailInit init;
    TrailEffect *result;

    if (((MissileTrailParams *)request)->owner == NULL) {
        return NULL;
    }
    memcpy(&init.request, request, sizeof(init.request));
    init.texture = 0;
    params.capacity = 0x32;
    params.flags = 2;
    params.timer = 0x3E8;
    init.flags = 6;
    init.textureOffset = 0;
    init.pendingPoints = 0.0f;
    init.age = 0.0f;
    if (missile_get_trail_point(&init.request, &params.position.x) != 0) {
        init.previous = params.position;
        params.flags |= 4;
    }
    params.callbackSet = 8;
    result = trail_effect_create(&params, sizeof(init), 0x18, 6, 6, 6, 0, 0, NULL, eventKey, 0);
    if (result != NULL) {
        memcpy(result->data, &init, sizeof(init));
    }
    return result;
}

typedef struct MissileTrailPoint {
    Vec3f position;
    f32 width;
    s16 intensity;
    s16 fadeDelay;
    u8 alpha;
    u8 texture;
    u8 unk_16[2];
} MissileTrailPoint;

typedef struct MissileTrailActor {
    s32 interactionState;
    u8 unk_4[0x37];
    u8 actorKey;
} MissileTrailActor;

typedef struct MissileTrailState {
    MissileTrailActor *owner;
    u8 actorKey;
    u8 jointIndex;
    u8 unk_6[2];
    Vec3f offset;
    f32 pointsPerUnit;
    s16 intensity;
    s16 fadeDelay;
    s16 fadeRate;
    u8 unk_1E[2];
    f32 width;
    f32 growthRate;
    u8 texStepBase;
    u8 texStepRange;
    s8 scrollRate;
    u8 unk_2B[5];
    u8 flags;
    u8 unk_31[3];
    Vec3f previous;
    f32 pendingPoints;
    u8 texture;
    u8 unk_45[3];
    f32 age;
    u8 textureOffset;
} MissileTrailState;

typedef struct MissileTrail {
    u8 unk_0[0xC];
    u8 eventKey;
    u8 unk_D[3];
    Vec3f position;
    u8 unk_1C[2];
    u16 flags;
    u8 unk_20[5];
    u8 capacity;
    u8 unk_26[6];
    s8 count;
    s8 tail;
    s8 head;
    u8 unk_2F[0x25];
    Vec3f lightPosition;
    u8 unk_60[0x34];
    MissileTrailPoint *points;
    MissileTrailState *state;
} MissileTrail;

s32 missile_smoke_trail_age(MissileTrail *trail) {
    MissileTrailState *state = trail->state;
    MissileTrailPoint *entries = trail->points;
    MissileTrailPoint *entry;
    s32 index;

    if (trail->count < 2 && (state->flags & 1)) {
        return 0;
    }
    state->textureOffset = (u32)state->textureOffset + (u32)(s32)state->scrollRate * (u32)gFrameTicks;
    index = trail->head;
    if (index != trail->tail) {
        do {
            index--;
            if (index < 0) {
                index = trail->capacity - 1;
            }
            entry = &entries[index];
            if (entry->fadeDelay > 0) {
                entry->fadeDelay = (u32)(s32)entry->fadeDelay - (u32)gFrameTicks;
            } else {
                entry->intensity = (u32)(s32)entry->intensity - (u32)gFrameTicks * (u32)(s32)state->fadeRate;
            }
            entry->alpha = 0xFF;
            entry->width += gFrameTimeStep * state->growthRate;
            if (entry->intensity < 0) {
                state->flags &= ~2;
                while (index != trail->tail) {
                    trail->tail++;
                    if (trail->tail == trail->capacity) {
                        trail->tail = 0;
                    }
                    trail->count--;
                }
                entries[trail->tail].intensity = 0;
            }
        } while (index != trail->tail);
    }
    if (trail->count > 0) {
        trail->lightPosition = entries[trail->tail].position;
    } else {
        trail->lightPosition.x = 0.0f;
        trail->lightPosition.y = 0.0f;
        trail->lightPosition.z = 0.0f;
    }
    return 1;
}
void missile_smoke_trail_detach(TrailEffect *);
f32 sqrtf(f32);
f32 fabsf(f32);

typedef struct MissileRestartTimer {
    u8 unk_0[0x28];
    MissileTrailParams params;
} MissileRestartTimer;

#pragma intrinsic(sqrtf)
#pragma intrinsic(fabsf)
s32 missile_smoke_trail_update(MissileTrail *object) {
    MissileTrailState *state;
    MissileTrailPoint *entries;
    s32 started;
    Vec3f delta;

    state = object->state;
    entries = object->points;
    if (state->owner->interactionState == 0) {
        return 0;
    }
    if (state->owner->actorKey != state->actorKey) {
        return 0;
    }
    started = 0;
    if (!(object->flags & 4)) {
        if (missile_get_trail_point(state, &object->position.x) != 0) {
            started = 1;
            state->previous = object->position;
            object->flags |= 4;
        } else {
            return 1;
        }
    }
    if ((started == 0) && (missile_get_trail_point(state, &object->position.x) == 0)) {
        MissileRestartTimer *restartTimer;
        MissileTrailParams params;

        missile_smoke_trail_detach((TrailEffect *)object);
        memcpy(&params, state, 0x30);
        restartTimer = timer_callback_object_create_without_draw_callback(0x12C, -1, 0xA, 0, 5, 0x30,
            object->eventKey, 0);
        if (restartTimer != NULL) {
            memcpy(&restartTimer->params, &params, 0x30);
        }
        return 1;
    }
    delta.x = object->position.x - state->previous.x;
    delta.y = object->position.y - state->previous.y;
    delta.z = object->position.z - state->previous.z;
    if ((0.0001f < fabsf(delta.x)) || (0.0001f < fabsf(delta.y)) ||
        (0.0001f < fabsf(delta.z))) {
        state->pendingPoints += sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z) * state->pointsPerUnit;
    }
    if (state->pendingPoints > 1.0f) {
        f32 inverse;
        f32 age;
        f32 ageStep;
        f32 widthRange;
        f32 widthStep;
        Vec3f point;
        f32 width;
        f32 xStep;
        f32 yStep;
        f32 zStep;

        inverse = 1.0f / state->pendingPoints;
        age = state->age + gFrameTimeStep;
        point = state->previous;
        ageStep = age * inverse;
        xStep = delta.x * inverse;
        yStep = delta.y * inverse;
        zStep = delta.z * inverse;
        width = state->width + state->growthRate * age;
        widthRange = state->width - width;
        widthStep = widthRange * inverse;
        do {
            MissileTrailPoint *entry;

            entry = &entries[object->head];
            entry->position = point;
            entry->width = width;
            entry->intensity = state->intensity;
            entry->fadeDelay = state->fadeDelay;
            entry->texture = state->texture;
            state->texture += state->texStepBase + (u32) random_u32() % (state->texStepRange + 1);
            entry->alpha = 0xFF;
            object->head++;
            if (object->head == object->capacity) {
                object->head = 0;
            }
            object->count++;
            if (object->head == object->tail) {
                object->tail++;
                if (object->tail == object->capacity) {
                    object->tail = 0;
                }
                object->count--;
            }
            point.x += xStep;
            point.y += yStep;
            point.z += zStep;
            width += widthStep;
            age -= ageStep;
            state->pendingPoints -= 1.0f;
        } while (state->pendingPoints > 1.0f);
        state->previous = point;
        state->age = age;
    }
    return 1;
}
typedef struct MissileRibbonPoint {
    Vec3f position;
    f32 width;
    s16 intensity;
    u8 unk_12[2];
    u8 alpha;
    u8 texture;
    u8 unk_16[2];
} MissileRibbonPoint;

typedef struct MissileRibbonSettings {
    u8 unk_0[0x2B];
    u8 fadeInCount;
    u8 fadeInStep;
    u8 fadeOutCount;
    u8 fadeOutStep;
    u8 unk_2F;
    u8 flags;
    u8 unk_31[0x1B];
    u8 textureOffset;
} MissileRibbonSettings;

void double_buffer_get(void *, s16, s32, void **, u8 *);
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_prim_color(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

Gfx *missile_smoke_trail_draw(TrailEffect *trail, Gfx *gdl, s16 view) {
    Vtx_t *vtx;
    MissileRibbonPoint *records;
    MissileRibbonSettings *settings;
    Vec3f *camera;
    Vec3f toCamera;
    Vec3f delta;
    Vec3f normal;
    f32 lengthSquared;
    Vec3f next;
    Vec3f cur;
    s32 index;
    s32 previous;
    u8 nextTexture;
    u8 curTexture;
    u8 nextAlpha;
    u8 curAlpha;
    u8 flag;

    if (trail->count >= 2) {
        double_buffer_get(trail->buffers, view, (trail->capacity * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
        if (vtx != NULL) {
            camera = &gCameras[view].position;
            settings = trail->data;
            records = trail->points;
            flag = 1;
            {
                s32 cursor;

                if (settings->flags & 2) {
                    s16 remaining;
                    u8 value;

                    value = 0;
                    remaining = settings->fadeInCount;
                    cursor = trail->tail;
                    do {
                        records[cursor].alpha = value;
                        cursor++;
                        value += settings->fadeInStep;
                        if (cursor == trail->capacity) {
                            cursor = 0;
                        }
                        remaining--;
                    } while (remaining != 0 && cursor != trail->head);
                }
                if (settings->flags & 4) {
                    s16 remaining;
                    u8 value;

                    value = 0;
                    remaining = settings->fadeOutCount;
                    cursor = trail->head - 1;
                    if (cursor < 0) {
                        cursor = trail->capacity - 1;
                    }
                    do {
                        records[cursor].alpha = (records[cursor].alpha * value) >> 8;
                        cursor--;
                        value += settings->fadeOutStep;
                        remaining--;
                        if (cursor < 0) {
                            cursor = trail->capacity - 1;
                        }
                    } while (remaining != 0 && cursor != trail->head);
                }
            }
            gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[31], 0, 0, 0, 0, 0x1F, 0, 0, &flag, 3);
            gdl = render_set_geometry_mode(gdl, 1, 0x160600);
            gdl = render_set_env_color(gdl, 0xFF, 0xFF, 0xFF, 0xFF, &flag);
            gdl = render_set_prim_color(gdl, 0, 0, 0, 0, 0, 0, &flag);
            gdl = render_set_combine_mode(gdl, 6, &flag);
            gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, 0x5049D8, &flag);
            if (trail->flags & 2) {
                index = trail->head - 1;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                cur = trail->position;
                curTexture = records[index].texture + settings->textureOffset;
                curAlpha = (records[index].intensity * records[index].alpha) >> 8;
            } else {
                previous = trail->head - 1;
                if (previous < 0) {
                    previous = trail->capacity - 1;
                }
                index = previous - 1;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                cur = records[previous].position;
                curTexture = records[previous].texture + settings->textureOffset;
                curAlpha = (records[previous].intensity * records[previous].alpha) >> 8;
            }
            next = records[index].position;
            nextTexture = records[index].texture + settings->textureOffset;
            nextAlpha = (records[index].intensity * records[index].alpha) >> 8;
            delta.x = cur.x - next.x;
            delta.y = cur.y - next.y;
            delta.z = cur.z - next.z;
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
                f32 scale = records[index].width / sqrtf(lengthSquared);
                normal.x *= scale;
                normal.y *= scale;
                normal.z *= scale;
            }
            vtx->ob[0] = cur.x + normal.x;
            vtx->ob[1] = cur.y + normal.y;
            vtx->ob[2] = cur.z + normal.z;
            vtx->tc[0] = curTexture << 6;
            vtx->tc[1] = 0x7C0;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = curAlpha;
            vtx->flag = 0;
            vtx++;
            vtx->ob[0] = cur.x - normal.x;
            vtx->ob[1] = cur.y - normal.y;
            vtx->ob[2] = cur.z - normal.z;
            vtx->tc[0] = curTexture << 6;
            vtx->tc[1] = 0;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = curAlpha;
            vtx->flag = 0;
            vtx++;
            do {
                delta.x = cur.x - next.x;
                delta.y = cur.y - next.y;
                delta.z = cur.z - next.z;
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
                    f32 scale = records[index].width / sqrtf(lengthSquared);
                    normal.x *= scale;
                    normal.y *= scale;
                    normal.z *= scale;
                }
                vtx->ob[0] = next.x + normal.x;
                vtx->ob[1] = next.y + normal.y;
                vtx->ob[2] = next.z + normal.z;
                vtx->tc[0] = nextTexture << 6;
                vtx->tc[1] = 0x7C0;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = nextAlpha;
                vtx->flag = 0;
                vtx++;
                vtx->ob[0] = next.x - normal.x;
                vtx->ob[1] = next.y - normal.y;
                vtx->ob[2] = next.z - normal.z;
                vtx->tc[0] = nextTexture << 6;
                vtx->tc[1] = 0;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = nextAlpha;
                vtx->flag = 0;
                vtx++;
                gSPVertex(gdl++, vtx - 4, 4, 0);
                gSP1Triangle(gdl++, 0, 1, 2, 0);
                gSP1Triangle(gdl++, 1, 3, 2, 0);
                if (curTexture < nextTexture) {
                    memcpy(vtx, vtx - 2, 0x20);
                    vtx[-2].tc[0] -= 0x4000;
                    vtx++;
                    vtx[-2].tc[0] -= 0x4000;
                    vtx++;
                }
                previous = index;
                index--;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                if (previous != trail->tail) {
                    curTexture = nextTexture;
                    cur = next;
                    next = records[index].position;
                    nextTexture = records[index].texture + settings->textureOffset;
                    nextAlpha = (records[index].intensity * records[index].alpha) >> 8;
                }
            } while (previous != trail->tail);
        }
    }
    return gdl;
}

void missile_drip_create(Actor *arg0, u8 arg1) {
    struct {
        s32 zero0;
        s32 zero4;
        u8 selector;
        u8 pad9[3];
        void *object;
        s8 kind;
        u8 pad11[3];
        f32 x;
        f32 y;
        f32 z;
        f32 scale;
        f32 size;
        s16 lifetime;
        s8 a;
        s8 b;
        s8 c;
        s8 d;
    } packet;

    if (0 != arg0) {
        packet.zero0 = 0;
        packet.zero4 = 0;
        packet.selector = arg0->unique_id;
        packet.x = 0.0f;
        packet.y = 0.0f;
        packet.z = 0.0f;
        packet.kind = 1;
        packet.scale = 14.7f;
        packet.lifetime = 0x64;
        packet.a = 0xA;
        packet.b = 1;
        packet.c = -1;
        packet.d = 0;
        packet.object = arg0;
        packet.size = 3.0f;
        blood_drip_create((void *)&packet, 0, arg1, 0);
    }
}
f32 random_fraction(void);
void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);

void blood_drip_emit_red_sprite(f32 x, f32 y, f32 z, f32 velocityX, f32 velocityY,
                   f32 velocityZ, u8 *owner) {
    SpriteEffectParams packet;
    f32 scale;
    SparkFadeLimits parameters;
    u8 *result;

    packet.texture = 0x27;
    packet.modes = 0x1401;
    packet.geometrySet = 0x200005;
    packet.geometryClear = 0;
    packet.timer = (random_u32() % 5U) + 0xF;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.red = 0x8A;
    packet.green = 0;
    packet.blue = 0;
    packet.colorAlpha = 0xFF;
    packet.red2 = 0;
    packet.green2 = 0;
    packet.blue2 = 0;
    packet.fadeTime = 1;
    packet.fadeRate = 0xFF;
    packet.resizeTime = 1;
    packet.resizeRate = 1.0f;
    packet.halfWidth = packet.halfHeight = random_fraction() * 50.0f + 500.0f;
    packet.position.x = x;
    packet.position.y = y;
    packet.position.z = z;
    scale = 0.087f * gFrameTimeStepInverse;
    packet.velocity.x = -velocityX * scale;
    packet.velocity.y = -velocityY * scale;
    packet.flags = 0xD;
    packet.primMode = 1;
    packet.envMode = 1;
    packet.velocity.z = -velocityZ * scale;
    packet.gravity = 0.0f;
    if (random_u32() & 1) {
        packet.flags |= 0x40;
    }
    if (random_u32() & 1) {
        packet.flags |= 0x80;
    }
    packet.alpha = 0xFF;
    packet.intensity = 0xFF;
    packet.updateCallback = 0;
    packet.expiredCallback = -1;
    parameters.colorLimit = 0x10;
    parameters.colorRate = 0xF;
    parameters.alphaLimit = 0xD;
    parameters.alphaRate = 0x13;
    parameters.sizeLimit = 0x11;
    parameters.sizeRate = -0x18;
    result = sprite_effect_create(&packet, 0, 0xC, owner[0xC], 1);
    if (result != 0) {
        memcpy(result + 0xA8, &parameters, 0xC);
    }
}

s32 sprite_spark_begin_fade(u8 *sprite, s32 arg1) {
    SparkFadeLimits *fade = (SparkFadeLimits *)((SpriteEffect *)sprite + 1);

    if (((SpriteEffect *)sprite)->timer < fade->alphaLimit) {
        ((SpriteEffect *)sprite)->alpha = ((SpriteEffect *)sprite)->timer * fade->alphaRate;
    }
    if (((SpriteEffect *)sprite)->timer < fade->sizeLimit) {
        f32 sizeChange = fade->sizeRate * gFrameTicks;

        ((SpriteEffect *)sprite)->halfWidth += sizeChange;
        ((SpriteEffect *)sprite)->halfHeight += sizeChange;
    }
    if (((SpriteEffect *)sprite)->timer < fade->colorLimit) {
        ((SpriteEffect *)sprite)->updateCallback = 1;
        ((SpriteEffect *)sprite)->primMode = 2;
        ((SpriteEffect *)sprite)->envMode = 2;
        ((SpriteEffect *)sprite)->intensity = ((SpriteEffect *)sprite)->timer * fade->colorRate;
        ((SpriteEffect *)sprite)->modes = 0x5203;
    }
    return 1;
}

s32 sprite_spark_continue_fade(u8 *sprite, s32 arg1) {
    SparkFadeLimits *fade = (SparkFadeLimits *)((SpriteEffect *)sprite + 1);

    if (((SpriteEffect *)sprite)->timer < fade->alphaLimit) {
        ((SpriteEffect *)sprite)->alpha = ((SpriteEffect *)sprite)->timer * fade->alphaRate;
    }
    if (((SpriteEffect *)sprite)->timer < fade->sizeLimit) {
        f32 sizeChange = fade->sizeRate * gFrameTicks;

        ((SpriteEffect *)sprite)->halfWidth += sizeChange;
        ((SpriteEffect *)sprite)->halfHeight += sizeChange;
    }
    ((SpriteEffect *)sprite)->intensity = ((SpriteEffect *)sprite)->timer * fade->colorRate;
    return 1;
}
void *memcpy(void *, const void *, u32);

typedef struct MissileExhaustState {
    Actor *actor;
    u8 actorKey;
    u8 unk_5[3];
    f32 rate;
    f32 pending;
    u8 jointIndex;
    u8 unk_11[3];
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    u8 unk_20[4];
} MissileExhaustState;

void missile_exhaust_create(Actor *missile, u8 eventKey) {
    MissileExhaustState packet;
    TimedEffect *emitter;

    packet.actor = missile;
    packet.actorKey = missile->unique_id;
    packet.rate = 0.722f;
    packet.pending = 0.0f;
    packet.jointIndex = 1;
    packet.offsetX = 0.0f;
    packet.offsetY = 0.0f;
    packet.offsetZ = 0.0f;
    emitter = timer_callback_object_create_without_draw_callback(0x12C, -1, 5, 0, 1, 0x20, (s32) eventKey, 0);
    if (emitter != 0) {
        memcpy(emitter + 1, &packet, 0x20);
    }
}
typedef struct MissileExhaustBurst {
    s16 countBase;
    s16 countRange;
    u8 texture;
    u8 unk_5;
    u16 renderModes;
    u32 geometrySet;
    s32 geometryClear;
    s16 lifeBase;
    s16 lifeRange;
    s32 frameSpeedBase;
    s32 frameSpeedRange;
    u8 red;
    u8 green;
    u8 blue;
    u8 colorAlpha;
    u8 red2;
    u8 green2;
    u8 blue2;
    u8 alphaBase;
    u8 alphaRange;
    u8 intensity;
    s16 fadeTime;
    s16 fadeRate;
    s16 unk_2A;
    f32 unk_2C;
    f32 sizeBase;
    f32 sizeRange;
    Vec3f position;
    s16 yawBase;
    s16 pitchBase;
    s16 yawRange;
    s16 pitchRange;
    f32 speedBase;
    f32 speedRange;
    f32 gravityBase;
    f32 gravityRange;
    u32 spriteFlags;
    s8 updateCallback;
    s8 expiredCallback;
    u8 unk_62;
    u8 unk_63;
    u8 spawnKind;
    u8 unk_65[3];
    f32 extra;
} MissileExhaustBurst;

void matrix_transform_offset(const f32 *, f32 *, s32);
void sprite_effect_emit(MissileExhaustBurst *, u8, u8, s32);

void missile_exhaust_update(TimedEffect *object) {
    MissileExhaustState *state;
    Vec3f position;
    MissileExhaustBurst packet;
    s16 angle;

    state = (MissileExhaustState *)(object + 1);
    if (((MissileExhaustState *)(object + 1))->actor->interaction_state == 0 ||
        (state->actor->interaction_state == 8) ||
        (state->actor->unique_id != state->actorKey)) {
        object->timer = -1;
        object->flags |= 1;
        return;
    }
    if ((state->actor->jointMatrices != NULL) &&
        ((state->actor->hiddenViews & 0xF) != 0xF)) {
        state->pending += state->rate * gFrameTimeStep;
        if (state->pending > 1.0f) {
            angle = (state->actor->moveAngle >> 8) - 0x40;
            matrix_transform_offset(&state->offsetX, &position.x,
                         (s32)&state->actor->jointMatrices[state->jointIndex]);
            packet.countBase = (s32) state->pending;
            packet.countRange = 0;
            state->pending -= (f32) packet.countBase;
            packet.texture = 0x28;
            packet.renderModes = 0xC01;
            packet.geometrySet = 0x200005;
            packet.geometryClear = 0;
            packet.lifeBase = 0x17;
            packet.lifeRange = 0xD;
            packet.frameSpeedBase = 0;
            packet.frameSpeedRange = 0;
            packet.red = 0;
            packet.green = 0;
            packet.blue = 0;
            packet.colorAlpha = 0xFF;
            packet.red2 = 0;
            packet.green2 = 0;
            packet.blue2 = 0;
            packet.sizeBase = 300.0f;
            packet.sizeRange = 400.0f;
            packet.position = position;
            packet.unk_2C = 1.0f;
            packet.fadeTime = 1;
            packet.fadeRate = 0;
            packet.unk_2A = 1;
            packet.spawnKind = 0;
            packet.yawBase = angle - 0x19;
            packet.pitchBase = -0x2C;
            packet.yawRange = 0x32;
            packet.pitchRange = 0x32;
            packet.spriteFlags = 7;
            packet.unk_62 = 1;
            packet.unk_63 = 0;
            packet.gravityBase = -0.5f;
            packet.gravityRange = -0.5f;
            packet.speedBase = 0.0f;
            packet.speedRange = 15.0f;
            if (random_u32() & 1) {
                packet.spriteFlags |= 0x40;
            }
            if (random_u32() & 1) {
                packet.spriteFlags |= 0x80;
            }
            packet.alphaBase = 0xFF;
            packet.alphaRange = 0;
            packet.intensity = 0xFF;
            packet.updateCallback = -1;
            packet.expiredCallback = -1;
            sprite_effect_emit(&packet, 0xFF, object->eventKey, object->link.group);
        }
    }
}
typedef struct MissileEffectTarget {
    Actor *actor;
    u8 key;
} MissileEffectTarget;

void missile_smoke_trail_event(TrailEffect *trail, EffectEvent *event, u8 eventId) {
    MissileEffectTarget *target;
    Actor *actor;

    target = trail->data;
    if (eventId == 0) {
        if ((event->subject.actor == target->actor) || (event->unk_04.key == target->key)) {
            missile_smoke_trail_detach(trail);
        }
    } else if (eventId == 0x2D) {
        actor = event->subject.actor;
        if (target->actor == actor) {
            target->actor = event->unk_04.actor;
            target->key = event->unk_09;
            return;
        }
        if (target->actor == event->unk_04.actor) {
            target->actor = actor;
            target->key = event->unk_08;
        }
    }
}

void missile_exhaust_event(TimedEffect *emitter, EffectEvent *event, u8 eventId) {
    MissileEffectTarget *target;

    target = (MissileEffectTarget *)(emitter + 1);
    if (eventId == 0) {
        if ((event->subject.actor == target->actor) || (event->unk_04.key == target->key)) {
            effect_destroy(emitter);
        }
    } else if (eventId == 0x2D) {
        if (target->actor == event->subject.actor) {
            target->actor = event->unk_04.actor;
            target->key = event->unk_09;
        } else if (target->actor == event->unk_04.actor) {
            target->actor = event->subject.actor;
            target->key = event->unk_08;
        }
    }
}
typedef struct MissileJointRequest {
    Actor *source;
    u8 unk_4;
    u8 jointIndex;
    u8 unk_6[2];
    f32 offset[3];
} MissileJointRequest;

void matrix_transform_offset(const f32 *, f32 *, s32);

s32 missile_get_trail_point(MissileJointRequest *request, f32 *position) {
    f32 (*jointMatrices)[4][4];
    Actor *actor;

    actor = request->source;
    jointMatrices = actor->jointMatrices;
    if (jointMatrices == NULL) {
        return 0;
    }
    if ((actor->hiddenViews & 0xF) == 0xF) {
        return 0;
    }
    matrix_transform_offset(request->offset, position, (s32)jointMatrices + (request->jointIndex << 6));
    return 1;
}
void missile_smoke_trail_detach(TrailEffect *trail) {
    u8 *state;

    state = trail->data;
    trail->updateCallback2 = 0;
    trail->flags = (u16)(trail->flags & 0xFFFD);
    state[0x30] |= 1;
    state[0x30] |= 4;
}

typedef struct {
    Actor *target;
    u8 actorKey;
} MissileRestartTarget;

typedef struct MissileRestartState {
    u8 unk_0[0xC];
    u8 eventKey;
    u8 flags;
    s16 timer;
    u8 unk_10[0x28 - 0x10];
    MissileRestartTarget link;
} MissileRestartState;

void missile_trail_restart_update(MissileRestartState *timer) {
    MissileRestartTarget *link;
    u8 finished;
    Actor *target;

    finished = 0;
    link = &timer->link;
    if (timer->link.target->interaction_state == 0) {
        finished = 1;
    }
    target = link->target;
    if (target->unique_id != link->actorKey) {
        finished = 1;
    }
    if (!finished && (target->jointMatrices != NULL) && ((target->hiddenViews & 0xF) != 0xF)) {
        missile_smoke_trail_create(&timer->link, timer->eventKey);
        finished = 1;
    }
    if (finished != 0) {
        timer->timer = -1;
        timer->flags |= 1;
    }
}
typedef struct MissileRestartKey {
    s32 actor;
    u8 actorKey;
} MissileRestartKey;

typedef struct MissileRestartEventTarget {
    u8 unk_0[0x28];
    MissileRestartKey target;
} MissileRestartEventTarget;

void missile_trail_restart_event(MissileRestartEventTarget *timer, MissileRestartKey *event, u8 eventId) {
    MissileRestartKey *data = &timer->target;

    if ((eventId == 0) && ((event->actor == data->actor) ||
        (event->actorKey == data->actorKey))) {
        effect_destroy(timer);
    }
}
