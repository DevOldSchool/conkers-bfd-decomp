#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/liquids/actor_mark_8_and_drips_4.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_paired_owner_streams.md
 */

s32 actor_state_create_mark_8(ActorStateEffect *);

typedef struct {
    u8 pad0[4];
    u8 request;
    u8 pad5[3];
    f32 base;
    f32 range;
    f32 targetSpeed;
    s16 timer;
    s16 basePeriod;
    s16 periodRange;
    u8 pad1A[2];
    f32 interpolation;
} ActorMark8Timer;

void actor_state_request_mark_8(ActorStateEffect *effect) {
    if (*(s32 *)(effect + 1) != 0) {
        ActorMark8Timer *timer = (ActorMark8Timer *)(*(QuadEffect **)(effect + 1) + 1);

        timer->request = 1;
    } else {
        *(s32 *)(effect + 1) = actor_state_create_mark_8(effect);
    }
}
f32 random_fraction();                                /* extern */

s8 actor_state_update_mark_8(QuadEffect *mark) {
    s8 requested;
    ActorMark8Timer *timer;

    requested = 1;
    timer = (ActorMark8Timer *)(mark + 1);
    if (timer->request == 0) {
        requested = 0;
    }
    timer->request = 0;
    timer->timer = timer->timer - gFrameTicks;
    if (timer->timer < 0) {
        timer->timer = timer->basePeriod + (random_u32() % (u32) (timer->periodRange + 1));
        timer->targetSpeed = timer->base + (timer->range * random_fraction());
    }
    mark->frameSpeed += (s32)((timer->targetSpeed - (f32)mark->frameSpeed) * timer->interpolation);
    return requested;
}

typedef struct ActorMark8Owner {
    ActorStateEffect *owner;    // keeps this quad in its ActorMark8Effects
} ActorMark8Owner;

s32 actor_state_detach_mark_8(void *mark) {
    void *owner;

    owner = ((ActorMark8Owner *)((QuadEffect *)mark + 1))->owner;
    owner = (ActorStateEffect *) owner + 1;
    *(s32 *) owner = 0;
    ((ActorMark8Owner *)((QuadEffect *)mark + 1))->owner = 0;
    ((QuadEffect *)mark)->flags |= 2;
    quad_effect_set_callbacks(mark, 0, 0);
    return 0;
}
typedef struct ActorMark8Effects {
    QuadEffect *mark;           // from actor_state_create_mark_8
    BloodDripEffect *drips;  // from actor_state_create_drips_4
} ActorMark8Effects;

s32 actor_state_create_drips_4(Actor *, ActorStateEffect *);

void actor_state_request_drips_4(ActorStateEffect *effect) {
    ActorMark8Effects *payload;
    Actor *actor;

    payload = (ActorMark8Effects *)(effect + 1);
    actor = effect->actor;
    if (*(BloodDripEffect *volatile *)&payload->drips != 0) { // volatile: the ROM loads the pointer twice, lw at 0x150C5F4C (test) and 0x150C5F5C (use); one load scores 420
        ActorMark8Timer *timer = (ActorMark8Timer *)(payload->drips + 1);

        timer->request = 1;
    } else {
        payload->drips = (BloodDripEffect *)actor_state_create_drips_4(actor, effect);
    }
}
s32 collision_find_second_list_ground(f32 *, u16, f32, void *);
void *memcpy(void *, const void *, u32);

typedef struct GameF3270SpawnPacket {
    s32 field_0;
    s32 field_4;
    u8 field_8;
    u8 pad_9[3];
    void *owner;
    u8 field_10;
    u8 pad_11[3];
    f32 field_14;
    f32 field_18;
    f32 field_1C;
    f32 field_20;
    f32 field_24;
    s16 field_28;
    u8 field_2A;
    u8 field_2B;
    u8 field_2C;
    u8 field_2D;
} GameF3270SpawnPacket;

typedef struct GameF3270RayPacket {
    void *source;
    u8 flag;
    u8 pad_11[3];
    f32 result;
} GameF3270RayPacket;

s32 actor_state_create_drips_4(Actor *owner, ActorStateEffect *stateEffect) {
    GameF3270SpawnPacket packet;
    GameF3270RayPacket ray;
    void *spawned;

    {
        f32 coordinates[3];

        ray.source = stateEffect;
        ray.flag = 1;
        coordinates[0] = owner->x_position;
        coordinates[1] = owner->y_position + 5000.0f;
        coordinates[2] = owner->z_position;
        if (collision_find_second_list_ground(coordinates, 0, owner->y_position - 100.0f,
                          &stateEffect->ground) != 0) {
            ray.result = stateEffect->ground.height;
        } else {
            ray.result = owner->y_position + 5000.0f;
        }
    }
    packet.field_0 = 0;
    packet.field_4 = 0;
    packet.field_8 = owner->unique_id;
    packet.owner = owner;
    packet.field_10 = 0;
    packet.field_14 = 0.0f;
    packet.field_18 = 0.0f;
    packet.field_1C = 0.0f;
    packet.field_20 = 25.0f;
    packet.field_24 = 0.132485f;
    packet.field_28 = 0x12C;
    packet.field_2A = 0xA;
    packet.field_2B = 4;
    packet.field_2C = 1;
    packet.field_2D = 2;
    spawned = blood_drip_create(&packet, 0xC, 0xFF, 0);
    if (spawned != 0) {
        memcpy((BloodDripEffect *)spawned + 1, &ray, 0xC);
    }
    return (s32)spawned;
}
typedef struct GameF3270BurstMotion {
    f32 size;
    u8 mode0, mode1, count0, count1;
    f32 amount0, amount1, speed, damping;
    u8 mode2, mode3, count2, count3;
    f32 amount2, amount3, sourceScale;
} GameF3270BurstMotion;

void *sprite_effect_create_default(SpriteEffectParams *, u8, s32);

void blood_drip_emit_bubbles_4(f32 x, f32 y, f32 z, f32 arg3,
                  f32 arg4, f32 arg5, BloodDripEffect *drip) {
    SpriteEffectParams burst;
    SpriteEffect *spawned;
    GameF3270BurstMotion motion;
    burst.texture = 0x2F;
    burst.modes = 0xC01;
    burst.geometrySet = 0x200005;
    burst.geometryClear = 0;
    burst.blue2 = 0;
    burst.green2 = 0;
    burst.red2 = 0;
    burst.colorAlpha = 0;
    burst.blue = 0;
    burst.green = 0;
    burst.red = 0;
    burst.frameSpeed = 0;
    burst.frame = 0;
    burst.intensity = 0xFF;
    burst.resizeTime = 0;
    burst.resizeRate = 0.0f;
    burst.flags = 0x3207;
    burst.primMode = 5;
    burst.envMode = 5;
    burst.updateCallback = 4;
    burst.expiredCallback = -1;
    burst.position.x = x;
    burst.position.y = y;
    burst.offset.x = 0.0f;
    burst.offset.y = 0.0f;
    burst.offset.z = 0.0f;
    burst.fadeTime = 30;
    burst.fadeRate = 8;
    burst.position.z = z;
    motion.sourceScale = ((GameF3270RayPacket *)(drip + 1))->result;
    motion.speed = 4.0f;
    motion.damping = 0.25f;
    motion.mode0 = 0;
    motion.mode1 = 0;
    motion.mode2 = 0;
    motion.mode3 = 0;
    burst.velocity.x = -arg3 * 0.2f;
    burst.velocity.y = 0.0f;
    burst.velocity.z = -arg5 * 0.2f;
    if (random_u32() & 1) burst.flags |= 0x40;
    if (random_u32() & 1) burst.flags |= 0x80;
    burst.timer = random_u32() % 51U + 106;
    burst.alpha = random_u32() % 101U + 100;
    motion.size = burst.halfWidth = burst.halfHeight = random_fraction() * 62.0f + 41.0f;
    motion.count0 = random_u32() % 5U + 4;
    motion.count1 = random_u32() % 5U + 4;
    motion.amount0 = (random_fraction() * 0.25f + 0.15f) * motion.size;
    motion.amount1 = (random_fraction() * 0.25f + 0.15f) * motion.size;
    motion.count2 = random_u32() % 5U + 4;
    motion.count3 = random_u32() % 5U + 4;
    motion.amount2 = (random_fraction() * 0.1f + 0.08f) * motion.size;
    motion.amount3 = (random_fraction() * 0.1f + 0.08f) * motion.size;
    burst.gravity = (random_fraction() * 60.0f + 21.0f) * 0.001f;
    spawned = sprite_effect_create_default(&burst, 2, 0x28);
    if (spawned != NULL) memcpy(spawned + 1, &motion, 0x28);
}
s32 blood_drip_update_emitter_4(BloodDripEffect *drip) {
    s32 requested;

    requested = 1;
    if (((GameF3270RayPacket *)(drip + 1))->flag == 0) {
        requested = 0;
    }
    ((GameF3270RayPacket *)(drip + 1))->flag = 0U;
    return requested;
}

void blood_drip_free_later_emitter_4(BloodDripEffect *drip) {
    ActorMark8Effects *payload;

    payload = (ActorMark8Effects *)(*(ActorStateEffect **)(drip + 1) + 1);
    payload->drips = 0;
    blood_drip_free_later(drip);
}

void blood_drip_free_emitter_4(BloodDripEffect *drip) {
    ActorMark8Effects *payload;

    payload = (ActorMark8Effects *)(*(ActorStateEffect **)(drip + 1) + 1);
    payload->drips = 0;
    blood_drip_free(drip);
}
typedef struct ActorMark8State {
    void *owner;
    u8 request;
    f32 base;
    f32 range;
    f32 current;
    s16 timer;
    s16 basePeriod;
    s16 periodRange;
    f32 interpolation;
} ActorMark8State;

void matrix_transform_offset(const f32 *, f32 *, s32);
u8 liquid_get_level_kind(void);

s32 actor_state_create_mark_8(ActorStateEffect *effect) {
    void *result;
    Vec3f position;
    Actor *actor;

    result = 0;
    actor = effect->actor;
    if (actor->jointMatrices) {
        Vec3f anchor = gActorStateMark8Anchor;

        matrix_transform_offset(&anchor.x, &position.x,
                      (s32)actor->jointMatrices);
    } else {
        position.x = actor->x_position;
        position.y = actor->y_position;
        position.z = actor->z_position;
    }
    {
    Vec3f query;
    QuadEffectParams descriptor;
    ActorMark8State state;
    f32 scale;
    u8 color;
    QuadEffect *particle;
    u32 secondRandom;
    u32 firstRandom;

    query.x = position.x;
    query.y = position.y + 200.0f;
    query.z = position.z;
    if (collision_find_second_list_ground(&query.x, 0, position.y - 200.0f,
                      &effect->ground) != 0) {
        color = liquid_get_level_kind();
        query.y = effect->ground.height;
        scale = random_fraction() * 50.0f + 100.0f;
        state.owner = effect;
        state.request = 1;
        state.base = 26214.4f;
        state.range = 32768.0f;
        state.current = 0.0f;
        state.timer = 0;
        state.basePeriod = 10;
        state.periodRange = 10;
        state.interpolation = 0.231f;
        descriptor.frameSpeed = (s32)(state.base + state.range * 0.5f);
        descriptor.texture = 0x38;
        descriptor.flags = 0x20300;
        descriptor.timer = 0x12C;
        descriptor.alpha = 0x96;
        descriptor.frame = 0;
        descriptor.intensity = 0xFF;
        descriptor.red = gLiquidRippleColors[color][0];
        descriptor.green = gLiquidRippleColors[color][1];
        descriptor.blue = gLiquidRippleColors[color][2];
        descriptor.colorAlpha = 0xFF;
        descriptor.unk_18 = 0x440001;
        descriptor.unk_16 = 0;
        descriptor.unk_17 = 6;
        firstRandom = random_u32();
        secondRandom = random_u32();
        particle = quad_effect_create_on_triangle(&descriptor, 8, 2, (s32)effect->ground.points,
                                 query.x, query.y, query.z,
                                 scale, scale, (u8)(firstRandom & 0xFF),
                                 (u8)(((random_u32() & 1) * 2) + (secondRandom & 1)),
                                 0x20, effect->eventKey, effect->link.group);
        result = particle;
        if (particle != 0) {
            memcpy(particle + 1, &state, 0x20);
        }
    }
    }
    return (s32)result;
}

/*
 * This unit's complete .data section, 0x800887D0-0x800887DC plus end-of-object padding to 0x800887E0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Vec3f gActorStateMark8Anchor = { 0.0f, 0.0f, 0.0f };
