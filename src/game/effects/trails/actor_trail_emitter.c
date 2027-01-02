#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/trails/actor_trail_emitter.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

f32 random_fraction(void);

typedef struct ActorTrailEmitter {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 key;
    u8 unk_D[3];
    f32 speedBase;
    f32 speedRange;
    f32 widthBase;
    f32 widthRange;
    s16 countRange;
    s16 angleRange;
    Actor *model;
    u8 ownerId;
    u8 textureIndex;
    u8 motionFlags;
    u8 unk_2B;
    s32 timers[2];
    f32 x[2];
    f32 z[2];
} ActorTrailEmitter;

typedef struct ActorTrailLink {
    ActorTrailEmitter *owner;
    s8 index;
} ActorTrailLink;

typedef struct ActorTrailPayload {
    TrailMotion motion;
    ActorTrailLink link;
} ActorTrailPayload;

void actor_trail_emitter_update(u8 *data) {
    ActorTrailEmitter *emitter = (ActorTrailEmitter *)data;
    f32 speed;
    TrailEffectParams spawn;
    TrailMotionParams motion;
    f32 sine;
    TrailRenderParams setup;
    f32 cosine;
    u32 angle;
    u8 index;
    TrailEffect *trail;
    ActorTrailLink *link;
    Actor *model;

    for (index = 0; index < 2; index++) {
        emitter->timers[index] -= gFrameTicks;
        model = emitter->model;
        if (model != NULL && model->interaction_state != 0 && model->jointMatrices != NULL &&
             model->unique_id == emitter->ownerId) {
            if (emitter->timers[index] < 0) {
                angle = random_u32() % (u32)(emitter->angleRange + 1);
                sine = effect_cos_byte(angle);
                cosine = effect_cos_byte(angle - 0x40);
                speed = random_fraction() * emitter->speedRange + emitter->speedBase;
                emitter->timers[index] = random_u32() % 23U + 5;
                setup.renderFlags = 0;
                setup.geometrySet = 1;
                setup.geometryClear = 0x160600;
                setup.renderMode = 3;
                setup.combineMode = 0x10;
                setup.renderFlags2 = 0x80;
                setup.renderFlags3 = 0x20;
                setup.primMode = 0;
                setup.envMode = 9;
                spawn.capacity = random_u32() % (u32)(emitter->countRange + 1) + 3;
                spawn.callbackSet = 1;
                spawn.flags = 1;
                spawn.timer = random_u32() % 21U + 0x50;
                motion.texture = emitter->textureIndex;
                motion.width = random_fraction() * emitter->widthRange + emitter->widthBase;
                motion.velocity.y = 0.0f;
                motion.gravity = 0.654f;
                motion.velocity.x = speed * cosine;
                motion.velocity.z = speed * sine;
                motion.flags = emitter->motionFlags | 8;
                motion.intensity = 0xFF - ((emitter->model->groundMaterial >> 5) & 3) * 64;
                motion.alpha = 0xFF;
                trail = trail_effect_create_with_motion(&spawn, &motion,
                    spawn.capacity * sizeof(Vec3f) + sizeof(ActorTrailLink), 5, 1, 0, 2, 1, 0, 0, 0, &setup, 0,
                    emitter->key, emitter->group);
                // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test
                // here, so its wording and position are a guess. The ROM only shows index, promoted to int, saved at
                // 0x1518BE24 (or $s4,$s3,$zero) for the store at 0x1518C018 (sb $s4,0x4($v1)), so index is evaluated on every
                // path of this arm; the test gives the same bytes at each place tried in the arm. Without it 0x1518BE24 is missing.
                if (index == 0) {
                }
                if (trail != NULL) {
                    link = &((ActorTrailPayload *)trail->data)->link;
                    link->owner = emitter;
                    link->index = index;
                }
                model = emitter->model;
            }
            emitter->x[index] = ((s16 (*)[3])&model->boxPointAX)[index][0];
            emitter->z[index] = ((s16 (*)[3])&emitter->model->boxPointAX)[index][2];
        }
    }
}

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

s32 actor_trail_grow_from_box(TrailEffect *trail) {
    ActorTrailPayload *payload;
    TrailMotionPoint *points;
    ActorTrailLink *link;
    Vec3f *velocities;
    s32 i;
    Vec3f base;
    f32 sine;
    f32 cosine;
    f32 dx;
    f32 dz;
    f32 rate;
    f32 rotatedX;
    Vec3f *velocity;
    f32 offsetX;
    f32 offsetZ;
    u16 angle;
    u16 step;

    points = trail->points;
    payload = trail->data;
    link = &payload->link;
    velocities = (Vec3f *)(payload + 1);
    i = trail->tail;
    if (link->owner->model == NULL || link->owner->model->interaction_state == 0 ||
        link->owner->model->jointMatrices == NULL || link->owner->model->unique_id != link->owner->ownerId) {
        return 0;
    }
    base.x = ((s16 (*)[3])&link->owner->model->boxPointAX)[link->index][0];
    base.y = ((s16 (*)[3])&link->owner->model->boxPointAX)[link->index][1];
    base.z = ((s16 (*)[3])&link->owner->model->boxPointAX)[link->index][2];
    dx = link->owner->model->boxForward[0] * 0.00390625f;
    dz = link->owner->model->boxForward[2] * 0.00390625f;
    if (dx * dx + dz * dz != 0.0f) {
        f32 inverse;

        inverse = 1.0f / sqrtf(dx * dx + dz * dz);
        sine = dx * inverse;
        cosine = dz * inverse;
    } else {
        // RULE-EXCEPTION: int zero for floats (as in the stores below), one mtc1 zero,$f0 at 0x1518C230 copied by mov.s; 0.0f scores 465
        cosine = sine = 0;
    }
    while (i != trail->head) {
        // RULE-EXCEPTION: in-place update, keeps addu t1,a2,t8 (base first) at 0x1518C288; &velocities[i] or velocities + i scores 10
        velocity = velocities;
        velocity += i;
        points[i].velocityY -= payload->motion.gravity * gFrameTimeStep;
        velocity->x += payload->motion.velocityX * gFrameTimeStep;
        velocity->y += points[i].velocityY;
        velocity->z += payload->motion.velocityZ * gFrameTimeStep;
        points[i].position.x = velocity->z * sine + (base.x + velocity->x * cosine);
        points[i].position.y = velocity->y + base.y;
        points[i].position.z = -(velocity->x * sine) + (base.z + velocity->z * cosine);
        i++;
        if (i == trail->capacity) {
            i = 0;
        }
    }
    if (trail->count < trail->capacity - 1) {
        angle = 0;
        step = 0;
        if (trail->count != 0) {
            step = 0x1000 / trail->count;
        }
        points[trail->head].position = base;
        points[trail->head].velocityY = 0;
        velocities[trail->head].x = 0;
        velocities[trail->head].y = 0;
        velocities[trail->head].z = 0;
        trail->count++;
        trail->head++;
        if (trail->head == trail->capacity) {
            trail->head = 0;
        }
        i = trail->tail;
        while (i != trail->head) {
            points[i].textureOffset = angle;
            i++;
            angle += step;
            if (i == trail->capacity) {
                i = 0;
            }
        }
    } else {
        f32 rotatedZ;

        rate = 1.0f / gFrameTimeStep;
        rotatedX = payload->motion.velocityX * cosine + payload->motion.velocityZ * sine;
        rotatedZ = payload->motion.velocityZ * cosine - payload->motion.velocityX * sine;
        offsetX = (base.x - link->owner->x[link->index]) * rate;
        offsetZ = (base.z - link->owner->z[link->index]) * rate;
        payload->motion.velocityX = rotatedX + offsetX;
        payload->motion.velocityZ = rotatedZ + offsetZ;
        if (payload->motion.flags & 0x17) {
            payload->motion.update = 3;
        } else {
            payload->motion.update = 2;
        }
    }
    return 1;
}
s32 actor_trail_fade(TrailEffect *trail) {
    s32 alpha;
    TrailMotion *motion;

    motion = trail->data;
    alpha = trail->timer;
    alpha *= 8;
    if (alpha >= 0x100) {
        alpha = 0xFF;
    }
    motion->alpha = alpha;
    if ((alpha & 0xFF) < 0) {
        return 0;
    }
    return 1;
}
typedef struct ActorTrailSplash {
    u8 unk_0[0x80];
    s32 unk_80;
    u8 unk_84[6];
    s16 frameSpeed;
    s16 x;
    s16 y;
    s16 z;
    s16 halfWidth;
    s16 halfHeight;
    s16 surfaceY;
    s16 flags;
    u8 unk_9A[6];
    s8 texture;
    s8 unk_A1;
    s8 callback;
    u8 unk_A3;
    u8 alpha;
    u8 unk_A5[3];
} ActorTrailSplash;

void upright_sprite_init_vertices(void *, u8, u8, u8, u8);

s32 actor_trail_hit_ground(TrailEffect *trail, s32 arg1, s32 arg2, s32 arg3, f32 height) {
    ActorTrailSplash packet;
    TrailMotion *motion;
    TrailMotionPoint *points;

    motion = trail->data;
    points = trail->points;
    packet.unk_80 = 0;
    packet.frameSpeed = 0x100;
    packet.x = (s32)points[trail->tail].position.x;
    packet.y = (s32)height;
    packet.z = (s32)points[trail->tail].position.z;
    packet.halfWidth = packet.halfHeight = (random_u32() % 21U) + 0x23;
    packet.callback = -1;
    packet.texture = 0x12;
    packet.flags = 0xC;
    packet.unk_A1 = 0;
    packet.surfaceY = (s32)height;
    upright_sprite_init_vertices(&packet, 0xFF, 0xFF, 0xFF, 0xFF);
    upright_sprite_create(&packet, trail->eventKey, trail->link.group);
    motion->update = 4;
    return 1;
}

u8 liquid_get_level_kind(void);
f32 random_fraction(void);
void liquid_ripple_create(u8, f32, s16, s32, f32 *, u8, s32);

s32 actor_trail_hit_water(TrailEffect *trail, s32 arg1, s32 arg2, s32 arg3, f32 height,
                   s32 arg5) {
    ActorTrailSplash packet;
    TrailMotion *motion;
    TrailMotionPoint *points;

    motion = trail->data;
    points = trail->points;
    packet.unk_80 = 0;
    packet.frameSpeed = 0x100;
    packet.x = (s32)points[trail->tail].position.x;
    packet.y = (s32)height;
    packet.z = (s32)points[trail->tail].position.z;
    packet.halfWidth = packet.halfHeight = (random_u32() % 21U) + 0x23;
    packet.callback = -1;
    packet.texture = 0x12;
    packet.flags = 0xC;
    packet.unk_A1 = 0;
    packet.surfaceY = (s32)height;
    upright_sprite_init_vertices(&packet, 0xFF, 0xFF, 0xFF, 0xFF);
    upright_sprite_create(&packet, trail->eventKey, trail->link.group);
    motion->update = 4;
    {
        u8 kind;
        f32 position[3];

        position[0] = points[trail->tail].position.x;
        position[1] = height;
        position[2] = points[trail->tail].position.z;
        kind = liquid_get_level_kind();
        liquid_ripple_create(kind, random_fraction() * 40.0f + 100.0f, 0xFF,
                      arg5, position, trail->eventKey, trail->link.group);
    }
    return 1;
}

void actor_trail_emitter_event(ActorTrailEmitter *emitter, EffectEvent *event, u8 eventType) {
    if (eventType == 0x2D) {
        if (emitter->model == event->subject.object) {
            emitter->model = event->unk_04.object;
            emitter->ownerId = event->unk_09;
        } else if (emitter->model == event->unk_04.object) {
            // RULE-EXCEPTION: copy, after sb $t0,40($a0) the ROM leaves by a branch of its own, with a nop in its delay slot; with
            // emitter the store moves into that slot
            ActorTrailEmitter *dst = emitter;

            dst->model = event->subject.object;
            dst->ownerId = event->unk_08;
        }
    } else if (eventType == 0) {
        void *subject = event->subject.object;

        if ((subject == emitter->model) || (event->unk_04.key == emitter->ownerId)) {
            effect_destroy(emitter);
        }
    }
}
