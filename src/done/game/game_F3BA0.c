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

f32 func_150ADA68();                                /* extern */

s8 func_150C673C(QuadEffect *arg0) {
    s8 var_a2;
    GameF3BA0Timer *timer;

    var_a2 = 1;
    timer = (GameF3BA0Timer *)(arg0 + 1);
    if (timer->unk4 == 0) {
        var_a2 = 0;
    }
    timer->unk4 = 0;
    timer->unk14 = timer->unk14 - D_800BE9E4;
    if (timer->unk14 < 0) {
        timer->unk14 = timer->unk16 + (func_150ADA20() % (u32) (timer->unk18 + 1));
        timer->unk10 = timer->unk8 + (timer->unkC * func_150ADA68());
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
    func_1513F6C0(arg0, 0, 0);
    return 0;
}
s32 func_150C68C4(struct127 *, struct ActorStateEffect *);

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
s32 func_15045800(f32 *, u16, f32, void *);
void *func_10022EC0(void *, const void *, u32);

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

s32 func_150C68C4(struct127 *owner, ActorStateEffect *arg1) {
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
        if (func_15045800(coordinates, 0, owner->y_position - 100.0f,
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
    spawned = func_1513418C(&packet, 0xC, 0xFF, 0);
    if (spawned != 0) {
        func_10022EC0((BloodDripEffect *)spawned + 1, &ray, 0xC);
    }
    return (s32)spawned;
}
typedef struct GameF3BA0Burst {
    s32 flags, zero4;
    s16 texture, lifetime;
    s32 zeroC, zero10;
    u8 zero14, zero15, zero16, zero17, zero18, zero19, zero1A;
    u8 alpha, maximum, kind;
    s16 duration, period, zero22;
    f32 zero24, width, height;
    f32 x, y, z;
    f32 zero3C, zero40, zero44;
    f32 vx, vy, vz, rotation;
    s32 mode, unused5C;
    s8 field60, field61, field62, field63;
    u8 pad64[0xC];
} GameF3BA0Burst;

typedef struct GameF3BA0BurstMotion {
    f32 size;
    u8 mode0, mode1, count0, count1;
    f32 amount0, amount1, speed, damping;
    u8 mode2, mode3, count2, count3;
    f32 amount2, amount3, sourceScale;
} GameF3BA0BurstMotion;

void *func_151303BC(s32, u8, s32);

void func_150C6A08(f32 arg0, f32 arg1, f32 arg2, f32 arg3,
                  f32 arg4, f32 arg5, BloodDripEffect *arg6) {
    GameF3BA0Burst burst;
    SpriteEffect *spawned;
    GameF3BA0BurstMotion motion;
    burst.kind = 0x2F;
    burst.texture = 0xC01;
    burst.flags = 0x200005;
    burst.zero4 = 0;
    burst.zero1A = 0;
    burst.zero19 = 0;
    burst.zero18 = 0;
    burst.zero17 = 0;
    burst.zero16 = 0;
    burst.zero15 = 0;
    burst.zero14 = 0;
    burst.zero10 = 0;
    burst.zeroC = 0;
    burst.maximum = 0xFF;
    burst.zero22 = 0;
    burst.zero24 = 0.0f;
    burst.mode = 0x3207;
    burst.field60 = 5;
    burst.field61 = 5;
    burst.field62 = 4;
    burst.field63 = -1;
    burst.x = arg0;
    burst.y = arg1;
    burst.zero3C = 0.0f;
    burst.zero40 = 0.0f;
    burst.zero44 = 0.0f;
    burst.duration = 30;
    burst.period = 8;
    burst.z = arg2;
    motion.sourceScale = ((GameF3BA0RayPacket *)(arg6 + 1))->result;
    motion.speed = 4.0f;
    motion.damping = 0.25f;
    motion.mode0 = 0;
    motion.mode1 = 0;
    motion.mode2 = 0;
    motion.mode3 = 0;
    burst.vx = -arg3 * 0.2f;
    burst.vy = 0.0f;
    burst.vz = -arg5 * 0.2f;
    if (func_150ADA20() & 1) burst.mode |= 0x40;
    if (func_150ADA20() & 1) burst.mode |= 0x80;
    burst.lifetime = func_150ADA20() % 51U + 106;
    burst.alpha = func_150ADA20() % 101U + 100;
    motion.size = burst.width = burst.height = func_150ADA68() * 62.0f + 41.0f;
    motion.count0 = func_150ADA20() % 5U + 4;
    motion.count1 = func_150ADA20() % 5U + 4;
    motion.amount0 = (func_150ADA68() * 0.25f + 0.15f) * motion.size;
    motion.amount1 = (func_150ADA68() * 0.25f + 0.15f) * motion.size;
    motion.count2 = func_150ADA20() % 5U + 4;
    motion.count3 = func_150ADA20() % 5U + 4;
    motion.amount2 = (func_150ADA68() * 0.1f + 0.08f) * motion.size;
    motion.amount3 = (func_150ADA68() * 0.1f + 0.08f) * motion.size;
    burst.rotation = (func_150ADA68() * 60.0f + 21.0f) * 0.001f;
    spawned = func_151303BC((s32)&burst, 2, 0x28);
    if (spawned != NULL) func_10022EC0(spawned + 1, &motion, 0x28);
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
    func_151346EC(arg0);
}

void func_150C6D68(BloodDripEffect *arg0) {
    GameF3BA0Payload *temp_v0;

    temp_v0 = (GameF3BA0Payload *)(*(ActorStateEffect **)(arg0 + 1) + 1);
    temp_v0->drips = 0;
    func_1513470C(arg0);
}
typedef struct GameF3BA0Vector {
    f32 coordinates[3];
} GameF3BA0Vector;

typedef struct GameF3BA0ParticleDescriptor {
    s32 flags;
    s16 timer;
    u8 texture;
    u8 callbackSet;
    s32 frame;
    s32 frameSpeed;
    u8 alpha;
    u8 intensity;
    u8 red;
    u8 green;
    u8 blue;
    u8 colorAlpha;
    u8 field16;
    u8 field17;
    s32 field18;
    u8 pad1C[6];
    s16 fadeTime;
    s16 fadeRate;
} GameF3BA0ParticleDescriptor;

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

void func_15143134(const f32 *, f32 *, s32);
u8 func_151D8E20(void);
/* This unit's complete .data section, a zero vector at 0x800887E0 plus
 * end-of-object padding to 0x800887F0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
GameF3BA0Vector D_800887E0 = { { 0.0f, 0.0f, 0.0f } };

s32 func_150C6D90(void *owner) {
    void *result;
    GameF3BA0Vector position;
    struct127 *actor;

    result = 0;
    actor = ((ActorStateEffect *)owner)->actor;
    if (actor->jointMatrices) {
        GameF3BA0Vector anchor = D_800887E0;

        func_15143134(anchor.coordinates, position.coordinates,
                      (s32)actor->jointMatrices);
    } else {
        position.coordinates[0] = actor->x_position;
        position.coordinates[1] = actor->y_position;
        position.coordinates[2] = actor->z_position;
    }
    {
    GameF3BA0Vector query;
    GameF3BA0ParticleDescriptor descriptor;
    GameF3BA0ParticleState state;
    f32 scale;
    u8 color;
    QuadEffect *particle;
    u32 secondRandom;
    u32 firstRandom;

    query.coordinates[0] = position.coordinates[0];
    query.coordinates[1] = position.coordinates[1] + 200.0f;
    query.coordinates[2] = position.coordinates[2];
    if (func_15045800(query.coordinates, 0, position.coordinates[1] - 200.0f,
                      &((ActorStateEffect *)owner)->ground) != 0) {
        color = func_151D8E20();
        query.coordinates[1] = *(f32 *)(&((ActorStateEffect *)owner)->ground);
        scale = func_150ADA68() * 100.0f + 200.0f;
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
        descriptor.red = D_800AB414[color][0];
        descriptor.green = D_800AB414[color][1];
        descriptor.blue = D_800AB414[color][2];
        descriptor.colorAlpha = 0xFF;
        descriptor.field18 = 0x440001;
        descriptor.field16 = 0;
        descriptor.field17 = 6;
        firstRandom = func_150ADA20();
        secondRandom = func_150ADA20();
        particle = func_1513C73C((s32)&descriptor, 9, 3, (s32)((ActorStateEffect *)owner)->ground.points,
                                 query.coordinates[0], query.coordinates[1], query.coordinates[2],
                                 scale, scale, (u8)(firstRandom & 0xFF),
                                 (u8)(((func_150ADA20() & 1) * 2) + (secondRandom & 1)),
                                 0x20, ((ActorStateEffect *)owner)->unk_0C, ((ActorStateEffect *)owner)->link.group);
        result = particle;
        if (particle != 0) {
            func_10022EC0(particle + 1, &state, 0x20);
        }
    }
    }
    return (s32)result;
}
