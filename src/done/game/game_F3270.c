#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_F3270.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_paired_owner_streams.md
 */

s32 func_150C6460(ActorStateEffect *);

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
} GameF3270Timer;

void func_150C5DC0(ActorStateEffect *effect) {
    if (*(s32 *)(effect + 1) != 0) {
        GameF3270Timer *timer = (GameF3270Timer *)(*(QuadEffect **)(effect + 1) + 1);

        timer->unk4 = 1;
    } else {
        *(s32 *)(effect + 1) = func_150C6460(effect);
    }
}
f32 func_150ADA68();                                /* extern */

s8 func_150C5E0C(QuadEffect *arg0) {
    s8 var_a2;
    GameF3270Timer *timer;

    var_a2 = 1;
    timer = (GameF3270Timer *)(arg0 + 1);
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

typedef struct GameF3270Owned {
    ActorStateEffect *owner;    // keeps this quad in its GameF3270Payload
} GameF3270Owned;

s32 func_150C5EFC(void *arg0) {
    void *owner;

    owner = ((GameF3270Owned *)((QuadEffect *)arg0 + 1))->owner;
    owner = (ActorStateEffect *) owner + 1;
    *(s32 *) owner = 0;
    ((GameF3270Owned *)((QuadEffect *)arg0 + 1))->owner = 0;
    ((QuadEffect *)arg0)->flags |= 2;
    func_1513F6C0(arg0, 0, 0);
    return 0;
}
typedef struct GameF3270Payload {
    QuadEffect *unk_00;           // from func_150C6460
    BloodDripEffect *unk_04;  // from func_150C5F94
} GameF3270Payload;

s32 func_150C5F94(struct127 *, ActorStateEffect *);

void func_150C5F40(ActorStateEffect *arg0) {
    GameF3270Payload *payload;
    struct127 *actor;

    payload = (GameF3270Payload *)(arg0 + 1);
    actor = arg0->actor;
    if (*(BloodDripEffect *volatile *)&payload->unk_04 != 0) { // volatile: the ROM loads the pointer twice, lw at 0x150C5F4C (test) and 0x150C5F5C (use); one load scores 420
        GameF3270Timer *timer = (GameF3270Timer *)(payload->unk_04 + 1);

        timer->unk4 = 1;
    } else {
        payload->unk_04 = (BloodDripEffect *)func_150C5F94(actor, arg0);
    }
}
s32 func_15045800(f32 *, u16, f32, void *);
void *func_10022EC0(void *, const void *, u32);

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

s32 func_150C5F94(struct127 *owner, ActorStateEffect *arg1) {
    GameF3270SpawnPacket packet;
    GameF3270RayPacket ray;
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
    packet.field_20 = 25.0f;
    packet.field_24 = 0.132485f;
    packet.field_28 = 0x12C;
    packet.field_2A = 0xA;
    packet.field_2B = 4;
    packet.field_2C = 1;
    packet.field_2D = 2;
    spawned = func_1513418C(&packet, 0xC, 0xFF, 0);
    if (spawned != 0) {
        func_10022EC0((BloodDripEffect *)spawned + 1, &ray, 0xC);
    }
    return (s32)spawned;
}
typedef struct GameF3270Burst {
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
} GameF3270Burst;

typedef struct GameF3270BurstMotion {
    f32 size;
    u8 mode0, mode1, count0, count1;
    f32 amount0, amount1, speed, damping;
    u8 mode2, mode3, count2, count3;
    f32 amount2, amount3, sourceScale;
} GameF3270BurstMotion;

void *func_151303BC(s32, u8, s32);

void func_150C60D8(f32 arg0, f32 arg1, f32 arg2, f32 arg3,
                  f32 arg4, f32 arg5, BloodDripEffect *arg6) {
    GameF3270Burst burst;
    SpriteEffect *spawned;
    GameF3270BurstMotion motion;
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
    motion.sourceScale = ((GameF3270RayPacket *)(arg6 + 1))->result;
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
s32 func_150C63EC(BloodDripEffect *arg0) {
    s32 var_v1;

    var_v1 = 1;
    if (((GameF3270RayPacket *)(arg0 + 1))->flag == 0) {
        var_v1 = 0;
    }
    ((GameF3270RayPacket *)(arg0 + 1))->flag = 0U;
    return var_v1;
}

void func_150C6410(BloodDripEffect *arg0) {
    GameF3270Payload *temp_v0;

    temp_v0 = (GameF3270Payload *)(*(ActorStateEffect **)(arg0 + 1) + 1);
    temp_v0->unk_04 = 0;
    func_151346EC(arg0);
}

void func_150C6438(BloodDripEffect *arg0) {
    GameF3270Payload *temp_v0;

    temp_v0 = (GameF3270Payload *)(*(ActorStateEffect **)(arg0 + 1) + 1);
    temp_v0->unk_04 = 0;
    func_1513470C(arg0);
}
typedef struct GameF3270ParticleDescriptor {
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
} GameF3270ParticleDescriptor;

typedef struct GameF3270ParticleState {
    void *owner;
    u8 request;
    f32 base;
    f32 range;
    f32 current;
    s16 timer;
    s16 basePeriod;
    s16 periodRange;
    f32 interpolation;
} GameF3270ParticleState;

void func_15143134(const f32 *, f32 *, s32);
u8 func_151D8E20(void);

s32 func_150C6460(ActorStateEffect *effect) {
    void *result;
    Vec3f position;
    struct127 *actor;

    result = 0;
    actor = effect->actor;
    if (actor->jointMatrices) {
        Vec3f anchor = D_800887D0;

        func_15143134(&anchor.x, &position.x,
                      (s32)actor->jointMatrices);
    } else {
        position.x = actor->x_position;
        position.y = actor->y_position;
        position.z = actor->z_position;
    }
    {
    Vec3f query;
    GameF3270ParticleDescriptor descriptor;
    GameF3270ParticleState state;
    f32 scale;
    u8 color;
    QuadEffect *particle;
    u32 secondRandom;
    u32 firstRandom;

    query.x = position.x;
    query.y = position.y + 200.0f;
    query.z = position.z;
    if (func_15045800(&query.x, 0, position.y - 200.0f,
                      &effect->ground) != 0) {
        color = func_151D8E20();
        query.y = effect->ground.height;
        scale = func_150ADA68() * 50.0f + 100.0f;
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
        descriptor.red = D_800AB414[color][0];
        descriptor.green = D_800AB414[color][1];
        descriptor.blue = D_800AB414[color][2];
        descriptor.colorAlpha = 0xFF;
        descriptor.field18 = 0x440001;
        descriptor.field16 = 0;
        descriptor.field17 = 6;
        firstRandom = func_150ADA20();
        secondRandom = func_150ADA20();
        particle = func_1513C73C((s32)&descriptor, 8, 2, (s32)effect->ground.points,
                                 query.x, query.y, query.z,
                                 scale, scale, (u8)(firstRandom & 0xFF),
                                 (u8)(((func_150ADA20() & 1) * 2) + (secondRandom & 1)),
                                 0x20, effect->unk_0C, effect->link.group);
        result = particle;
        if (particle != 0) {
            func_10022EC0(particle + 1, &state, 0x20);
        }
    }
    }
    return (s32)result;
}

/*
 * This unit's complete .data section, 0x800887D0-0x800887DC plus end-of-object padding to 0x800887E0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Vec3f D_800887D0 = { 0.0f, 0.0f, 0.0f };
