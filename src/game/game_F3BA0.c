#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_F3BA0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_paired_owner_streams.md
 */

s32 func_150C6D90();                                  /* extern */

typedef struct {
    u8 pad0[4];
    u8 unk4;
    u8 pad5[3];
    f32 unk8;
    f32 unkC;
    f32 unk10;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    u8 pad1A[2];
    f32 unk1C;
} GameF3BA0Timer;

/* What func_150C66F0 and func_150C6870 keep in the state of an actor. */
typedef struct GameF3BA0Payload {
    u8 unk_00[0x14];
    QuadEffect *mark;       // from func_150C6D90
    BloodDripEffect *drips; // from func_150C68C4
} GameF3BA0Payload;

void func_150C66F0(ActorStateEffect *arg0) {
    if (*(s32 *)&((GameF3BA0Payload *)(arg0 + 1))->mark != 0) {
        GameF3BA0Timer *timer = (GameF3BA0Timer *)(((GameF3BA0Payload *)(arg0 + 1))->mark + 1);

        timer->unk4 = 1;
    } else {
        ((GameF3BA0Payload *)(arg0 + 1))->mark = (QuadEffect *)func_150C6D90();
    }
}

f32 random_fraction();                                /* extern */

s8 func_150C673C(QuadEffect *arg0) {
    s8 var_a2;
    GameF3BA0Timer *timer;

    var_a2 = 1;
    timer = (GameF3BA0Timer *)(arg0 + 1);
    if (timer->unk4 == 0) {
        var_a2 = 0;
    }
    timer->unk4 = 0;
    timer->unk14 = timer->unk14 - gFrameTicks;
    if (timer->unk14 < 0) {
        timer->unk14 = timer->unk16 + (random_u32() % (u32) (timer->unk18 + 1));
        timer->unk10 = timer->unk8 + (timer->unkC * random_fraction());
    }
    arg0->frameSpeed += (s32)((timer->unk10 - (f32)arg0->frameSpeed) * timer->unk1C);
    return var_a2;
}

s32 func_150C682C(QuadEffect *arg0) {
    u8 (*temp_v0)[0x58];

    temp_v0 = *(void **)(arg0 + 1);
    *(s32 *)((++temp_v0)[0] + 0x14) = 0;
    *(void **)(arg0 + 1) = 0;
    arg0->flags |= 2;
    quad_effect_set_callbacks(arg0, 0, 0);
    return 0;
}
s32 func_150C68C4(Actor *, struct ActorStateEffect *);

void func_150C6870(ActorStateEffect *arg0) {
    s32 temp_a2;

    temp_a2 = (s32)arg0->actor;
    if (*(BloodDripEffect *volatile *)&((GameF3BA0Payload *)(arg0 + 1))->drips != 0) { // volatile: the ROM loads the pointer twice, lw at 0x150C687C (test) and 0x150C688C (use); one load scores 420
        GameF3BA0Timer *timer = (GameF3BA0Timer *)(((GameF3BA0Payload *)(arg0 + 1))->drips + 1);

        timer->unk4 = 1;
    } else {
        ((GameF3BA0Payload *)(arg0 + 1))->drips = (BloodDripEffect *)func_150C68C4((void *)temp_a2, arg0);
    }
}
s32 collision_find_second_list_ground(f32 *, u16, f32, void *);
void *memcpy(void *, const void *, u32);

typedef struct GameF3BA0SpawnPacket {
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
} GameF3BA0SpawnPacket;

typedef struct GameF3BA0RayPacket {
    void *source;
    u8 flag;
    u8 pad_11[3];
    f32 result;
} GameF3BA0RayPacket;

s32 func_150C68C4(Actor *owner, ActorStateEffect *arg1) {
    GameF3BA0SpawnPacket packet;
    GameF3BA0RayPacket ray;
    void *spawned;

    {
        f32 coordinates[3];

        ray.source = arg1;
        ray.flag = 1;
        coordinates[0] = owner->x_position;
        coordinates[1] = owner->y_position + 5000.0f;
        coordinates[2] = owner->z_position;
        if (collision_find_second_list_ground(coordinates, 0, owner->y_position - 100.0f,
                          &arg1->ground) != 0) {
            ray.result = arg1->ground.height;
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
    packet.field_20 = 80.0f;
    packet.field_24 = 0.60497f;
    packet.field_28 = 0x12C;
    packet.field_2A = 0xA;
    packet.field_2B = 5;
    packet.field_2C = 2;
    packet.field_2D = 3;
    spawned = blood_drip_create(&packet, 0xC, 0xFF, 0);
    if (spawned != 0) {
        memcpy((BloodDripEffect *)spawned + 1, &ray, 0xC);
    }
    return (s32)spawned;
}
typedef struct GameF3BA0BurstMotion {
    f32 size;
    u8 mode0, mode1, count0, count1;
    f32 amount0, amount1, speed, damping;
    u8 mode2, mode3, count2, count3;
    f32 amount2, amount3, sourceScale;
} GameF3BA0BurstMotion;

void *func_151303BC(SpriteEffectParams *, u8, s32);

void func_150C6A08(f32 arg0, f32 arg1, f32 arg2, f32 arg3,
                  f32 arg4, f32 arg5, BloodDripEffect *arg6) {
    SpriteEffectParams burst;
    SpriteEffect *spawned;
    GameF3BA0BurstMotion motion;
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
    burst.unk_22 = 0;
    burst.unk_24 = 0.0f;
    burst.flags = 0x3207;
    burst.unk_60 = 5;
    burst.unk_61 = 5;
    burst.updateCallback = 4;
    burst.expiredCallback = -1;
    burst.position.x = arg0;
    burst.position.y = arg1;
    burst.offset.x = 0.0f;
    burst.offset.y = 0.0f;
    burst.offset.z = 0.0f;
    burst.fadeTime = 30;
    burst.fadeRate = 8;
    burst.position.z = arg2;
    motion.sourceScale = ((GameF3BA0RayPacket *)(arg6 + 1))->result;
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
    spawned = func_151303BC(&burst, 2, 0x28);
    if (spawned != NULL) memcpy(spawned + 1, &motion, 0x28);
}
s32 func_150C6D1C(BloodDripEffect *arg0) {
    s32 var_v1;

    var_v1 = 1;
    if (((GameF3BA0RayPacket *)(arg0 + 1))->flag == 0) {
        var_v1 = 0;
    }
    ((GameF3BA0RayPacket *)(arg0 + 1))->flag = 0U;
    return var_v1;
}

void func_150C6D40(BloodDripEffect *arg0) {
    GameF3BA0Payload *temp_v0;

    temp_v0 = (GameF3BA0Payload *)(*(ActorStateEffect **)(arg0 + 1) + 1);
    temp_v0->drips = 0;
    blood_drip_free_later(arg0);
}

void func_150C6D68(BloodDripEffect *arg0) {
    GameF3BA0Payload *temp_v0;

    temp_v0 = (GameF3BA0Payload *)(*(ActorStateEffect **)(arg0 + 1) + 1);
    temp_v0->drips = 0;
    blood_drip_free(arg0);
}
typedef struct GameF3BA0Vector {
    f32 coordinates[3];
} GameF3BA0Vector;

typedef struct GameF3BA0ParticleState {
    void *owner;
    u8 request;
    f32 base;
    f32 range;
    f32 current;
    s16 timer;
    s16 basePeriod;
    s16 periodRange;
    f32 interpolation;
} GameF3BA0ParticleState;

void matrix_transform_offset(const f32 *, f32 *, s32);
u8 liquid_get_level_kind(void);
/* This unit's complete .data section, a zero vector at 0x800887E0 plus
 * end-of-object padding to 0x800887F0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
GameF3BA0Vector D_800887E0 = { { 0.0f, 0.0f, 0.0f } };

s32 func_150C6D90(void *owner) {
    void *result;
    GameF3BA0Vector position;
    Actor *actor;

    result = 0;
    actor = ((ActorStateEffect *)owner)->actor;
    if (actor->jointMatrices) {
        GameF3BA0Vector anchor = D_800887E0;

        matrix_transform_offset(anchor.coordinates, position.coordinates,
                      (s32)actor->jointMatrices);
    } else {
        position.coordinates[0] = actor->x_position;
        position.coordinates[1] = actor->y_position;
        position.coordinates[2] = actor->z_position;
    }
    {
    GameF3BA0Vector query;
    QuadEffectParams descriptor;
    GameF3BA0ParticleState state;
    f32 scale;
    u8 color;
    QuadEffect *particle;
    u32 secondRandom;
    u32 firstRandom;

    query.coordinates[0] = position.coordinates[0];
    query.coordinates[1] = position.coordinates[1] + 200.0f;
    query.coordinates[2] = position.coordinates[2];
    if (collision_find_second_list_ground(query.coordinates, 0, position.coordinates[1] - 200.0f,
                      &((ActorStateEffect *)owner)->ground) != 0) {
        color = liquid_get_level_kind();
        query.coordinates[1] = *(f32 *)(&((ActorStateEffect *)owner)->ground);
        scale = random_fraction() * 100.0f + 200.0f;
        state.owner = owner;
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
        particle = quad_effect_create_on_triangle(&descriptor, 9, 3, (s32)((ActorStateEffect *)owner)->ground.points,
                                 query.coordinates[0], query.coordinates[1], query.coordinates[2],
                                 scale, scale, (u8)(firstRandom & 0xFF),
                                 (u8)(((random_u32() & 1) * 2) + (secondRandom & 1)),
                                 0x20, ((ActorStateEffect *)owner)->unk_0C, ((ActorStateEffect *)owner)->link.group);
        result = particle;
        if (particle != 0) {
            memcpy(particle + 1, &state, 0x20);
        }
    }
    }
    return (s32)result;
}
