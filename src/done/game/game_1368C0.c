#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1368C0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 */

/*
 * The unit's const tables, 0x800A24B0-0x800A2634, in ROM order. The float literals of func_15109848,
 * func_15109C20, func_1510A344 and func_1510A40C follow them at 0x800A2634-0x800A2698, so the unit's .rodata
 * is one piece.
 * Extent: docs/evidence/data-layout/game_1368c0_float_constants.md
 */

/* Joint-space line of seven points; func_151094FC draws a spawn position on one of its six segments. */
const Vec3f D_800A24B0[7] = {
    { 10.0f, -2.0f, 73.0f },
    { 10.0f, 7.0f, 211.0f },
    { 10.0f, 0.0f, 231.0f },
    { 10.0f, -17.0f, 238.0f },
    { 10.0f, -36.0f, 231.0f },
    { 10.0f, -41.0f, 209.0f },
    { 10.0f, -34.0f, 78.0f },
};

/* Six segment weights, then their total: the lengths of the segments of D_800A24B0. func_15109FB8 uses them
 * for the segments of D_800A2568 as well. */
const f32 D_800A2504[7] = {
    138.29312f, 21.189621f, 18.384777f, 20.248457f,
    22.561028f, 131.18689f, 351.8639f,
};

/* The third corner func_151094FC hands the spawn callback with each segment of D_800A24B0. */
const Vec3f D_800A2520[6] = {
    { 10.0f, 22.0f, 211.0f },
    { 10.0f, 7.0f, 236.0f },
    { 10.0f, -19.0f, 248.0f },
    { 10.0f, -40.0f, 243.0f },
    { 10.0f, -50.0f, 213.0f },
    { 10.0f, -47.0f, 79.0f },
};

/* The line and third corners of func_15109FB8, in the same form. */
const Vec3f D_800A2568[7] = {
    { 0.0f, 6.765f, -3.0f },
    { 0.0f, 10.824f, 79.8f },
    { 0.0f, 7.6670003f, 91.8f },
    { 0.0f, 0.0f, 96.0f },
    { 0.0f, -8.569f, 91.8f },
    { 0.0f, -10.824f, 78.600006f },
    { 0.0f, -7.6670003f, 0.0f },
};

const Vec3f D_800A25BC[6] = {
    { 0.0f, 17.589f, 79.8f },
    { 0.0f, 10.824f, 94.8f },
    { 0.0f, -0.902f, 102.00001f },
    { 0.0f, -10.373f, 99.00001f },
    { 0.0f, -14.883f, 81.0f },
    { 0.0f, -13.53f, 0.6f },
};

/* Two origins and two targets that func_1510A40C transforms; a spawn leaves one origin toward its target. */
const Vec3f D_800A2604 = { -11.0f, -24.0f, 43.0f };
const Vec3f D_800A2610 = { 31.0f, -24.0f, 43.0f };
const Vec3f D_800A261C = { -51.0f, -24.0f, 43.0f };
const Vec3f D_800A2628 = { 81.0f, -24.0f, 43.0f };

void *memcpy(void *, const void *, u32);

typedef struct Game1368C0Spawn9410 {
    void *source;
    u8 type;
    u8 pad5[3];
    f32 zero;
    f32 value;
    s8 field_10;
    s8 field_11;
    u8 pad12[2];
} Game1368C0Spawn9410;

void *func_15109410(struct127 *arg0, s16 arg1, s8 arg2, s8 arg3,
                   f32 arg4, s32 arg5, u8 arg6, s32 group) {
    TimedEffect *result;
    Game1368C0Spawn9410 spawn;
    s16 type;
    s32 enabled;

    if (arg0 == 0) {
        return 0;
    }
    enabled = 0;
    if (arg1 < 0) {
        type = 0x12C;
    } else {
        enabled = 1;
        type = arg1;
    }
    spawn.zero = 0.0f;
    spawn.value = arg4;
    spawn.field_10 = arg2;
    spawn.field_11 = arg3;
    spawn.source = arg0;
    spawn.type = arg0->unique_id;
    result = timer_callback_object_create(type, -1, 0x1A, -1, enabled, 0x1A,
                          arg5 + 0x14, arg6, group);
    if (result != 0) {
        memcpy(result + 1, &spawn, 0x14U);
    }
    return result;
}

void func_15143134(const f32 *, f32 *, s32);
s32 vector_normalize(void *, void *, f32 *, f32 *);
f32 func_150ADA68(void);

typedef struct Game1368C0Effect {
    u8 unk_00[0xE];
    s16 unk_0E;
    u8 unk_10[0x18];
    Game1368C0Spawn9410 state;
} Game1368C0Effect;

void func_151094FC(Game1368C0Effect *arg0) {
    s32 callback;
    struct127 *source;
    Vec3f position;
    Vec3f first;
    Vec3f second;
    Vec3f third;
    Vec3f direction;
    Vec3f local;
    f32 random;
    s32 index;
    const Vec3f *segment;
    s32 transform;
    Game1368C0Spawn9410 *state;
    f32 remaining;

    source = arg0->state.source;
    state = &arg0->state;
    if (source->interaction_state == 0 || source->unique_id != state->type) {
        arg0->unk_0E = -1;
        return;
    }
    state->zero += state->value * D_800A2504[6] * gFrameTimeStep;
    if (state->field_11 != -1 && source->jointMatrices != NULL) {
        if (state->zero > 1.0f) {
            do {
                // RULE-EXCEPTION: reuse, random holds each of the three draws; a separate local per draw scores 215 (frame 0xd0), multiplying the call directly 20 (mul.s operand order)
                random = func_150ADA68();
                remaining = D_800A2504[6] * random;
                for (index = 0; D_800A2504[index] < remaining; index++) {
                    remaining -= D_800A2504[index];
                }
                random = func_150ADA68();
                segment = &D_800A24B0[index];
                local.x = ((segment[1].x - segment->x) * random) + segment->x;
                local.y = ((segment[1].y - segment->y) * random) + segment->y;
                local.z = ((segment[1].z - segment->z) * random) + segment->z;
                transform = (s32)&source->jointMatrices[9];
                func_15143134(&local.x, &position.x, transform);
                func_15143134(&segment->x, &first.x, transform);
                func_15143134(&segment[1].x, &second.x, transform);
                func_15143134(&D_800A2520[index].x, &third.x, transform);
                random = func_150ADA68();
                direction.x = (((third.x - second.x) * random) + second.x) - first.x;
                direction.y = (((third.y - second.y) * random) + second.y) - first.y;
                direction.z = (((third.z - second.z) * random) + second.z) - first.z;
                vector_normalize(&direction, &direction, NULL, NULL);
                D_80088C64[state->field_11](arg0, &position, &first, &second, &third, &direction);
                state->zero -= 1.0f;
            } while (state->zero > 1.0f);
        }
    } else if (state->zero > 1.0f) {
        do {
            state->zero -= 1.0f;
        } while (state->zero > 1.0f);
    }
    callback = state->field_10;
    if (callback != -1) {
        D_80088C60[callback](arg0);
    }
}


typedef struct Game1368C0EmitterParticle {
    s32 countBase;
    s32 countRange;
    Vec3f position8;
    f32 sizeBase;
    f32 sizeRange;
    f32 spreadBase;
    f32 spreadRange;
    f32 speedBase;
    f32 speedRange;
    s16 yawBase;
    s16 yawRange;
    s16 pitchBase;
    s16 pitchRange;
    s32 burstBase;
    s32 burstRange;
    s16 lifeBase;
    s16 lifeRange;
    s16 kind;
    u8 fields42[23];
    s32 flags;
    s32 mode;
    s16 duration;
    s16 period;
    s16 repeat;
    u8 field6A;
    f32 scale;
    s8 fields70[4];
} Game1368C0EmitterParticle;

typedef struct Game1368C0EmitterSpawn {
    s32 geometrySet;
    s32 geometryClear;
    s16 modes;
    s16 timer;
    s32 frame;
    s32 frameSpeed;
    u8 colors14[9];
    u8 texture;
    s16 fadeTime;
    s16 fadeRate;
    s16 field22;
    f32 field24;
    f32 halfWidth;
    f32 halfHeight;
    Vec3f position30;
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    f32 gravity;
    s32 flags;
    s32 visibility;
    s8 fields60[6];
    /* The constructor copies a full 0x70-byte record; these fields are unused here. */
    u8 fields66[0xA];
} Game1368C0EmitterSpawn;

typedef struct Game1368C0EmitterOwner {
    u8 pad0;
    u8 group;
    u8 pad2[0xA];
    u8 fieldC;
} Game1368C0EmitterOwner;

void *func_15130374(s32, u8, s32, u8, s32);
void func_15152B38(void *, u8, s32);
f32 func_150ADA68();

void func_15109848(Game1368C0EmitterOwner *arg0, Vec3f *arg1,
                   s32 arg2, s32 arg3, s32 arg4, Vec3f *arg5) {
    Game1368C0EmitterSpawn spawn;
    f32 speed;
    Game1368C0EmitterParticle descriptor;
    s32 flag80;
    s32 flag40;

    speed = (func_150ADA68() * 851.0f + 525.0f) * 0.001f;
    spawn.texture = 0x2B;
    spawn.modes = 0x4401;
    spawn.geometrySet = 0x200005;
    spawn.geometryClear = 0x20000;
    spawn.timer = (func_150ADA20() & 0xF) + 0xA;
    spawn.frame = 0;
    spawn.frameSpeed = 0;
    spawn.colors14[0] = 0xFF;
    spawn.colors14[1] = 0xFF;
    spawn.colors14[2] = 0xFF;
    spawn.colors14[3] = 0xFF;
    spawn.colors14[4] = 0xFF;
    spawn.colors14[5] = 0xFF;
    spawn.colors14[6] = 0xFF;
    spawn.colors14[7] = 0xFF;
    spawn.colors14[8] = 0xFF;
    spawn.halfWidth = spawn.halfHeight = func_150ADA68() * 25.0f + 35.0f;
    spawn.position30 = *arg1;
    spawn.offsetX = 0.0f;
    spawn.offsetY = 0.0f;
    spawn.offsetZ = 0.0f;
    spawn.velocityX = arg5->x * speed;
    spawn.velocityY = arg5->y * speed;
    spawn.velocityZ = arg5->z * speed;
    spawn.fadeTime = 5;
    spawn.fadeRate = 0x33;
    spawn.field22 = 1;
    spawn.gravity = 0.0f;
    spawn.field24 = 1.0f;
    if (func_150ADA20() & 1) {
        flag40 = 0x40;
    } else {
        flag40 = 0;
    }
    if (func_150ADA20() & 1) {
        flag80 = 0x80;
    } else {
        flag80 = 0;
    }
    spawn.flags = flag80 | 5 | flag40 | 0x8000 | 0x4000 | 0x200;
    spawn.fields60[0] = 6;
    spawn.fields60[1] = 6;
    spawn.fields60[2] = -1;
    spawn.fields60[3] = -1;
    spawn.fields60[4] = -1;
    spawn.fields60[5] = 4;
    func_15130374((s32)&spawn, 1, 0, arg0->fieldC, arg0->group);
    descriptor.countBase = 1;
    descriptor.countRange = 4;
    descriptor.position8 = *arg1;
    descriptor.sizeBase = 1.05f;
    descriptor.sizeRange = 1.89f;
    descriptor.spreadBase = -0.81500006f;
    descriptor.spreadRange = 0.577f;
    descriptor.speedBase = 2.0f;
    descriptor.speedRange = 6.0f;
    descriptor.yawBase = 0;
    descriptor.yawRange = 0xFF;
    descriptor.pitchBase = -0x40;
    descriptor.pitchRange = 0x2E;
    descriptor.burstBase = 4;
    descriptor.burstRange = 3;
    descriptor.lifeBase = 0x14;
    descriptor.lifeRange = 0xF;
    descriptor.kind = 1;
    descriptor.fields42[0] = 0xC;
    descriptor.fields42[1] = 2;
    descriptor.fields42[2] = 3;
    descriptor.fields42[3] = 0xFF;
    descriptor.fields42[4] = 0xFF;
    descriptor.fields42[5] = 0xFF;
    descriptor.fields42[6] = 0xFF;
    descriptor.fields42[7] = 0;
    descriptor.fields42[8] = 0;
    descriptor.fields42[9] = 0;
    descriptor.fields42[10] = 0;
    descriptor.fields42[11] = 0xFF;
    descriptor.fields42[12] = 0xFF;
    descriptor.fields42[13] = 0xFF;
    descriptor.fields42[14] = 0xFF;
    descriptor.fields42[15] = 0;
    descriptor.fields42[16] = 0;
    descriptor.fields42[17] = 0;
    descriptor.fields42[18] = 0;
    descriptor.fields42[19] = 0xFF;
    descriptor.fields42[20] = 0;
    descriptor.fields42[21] = 3;
    descriptor.fields42[22] = 0x24;
    descriptor.flags = 0x200005;
    descriptor.mode = 0x60600;
    descriptor.duration = 0xA;
    descriptor.period = 0x19;
    descriptor.repeat = 1;
    descriptor.field6A = 0;
    descriptor.scale = 1.0f;
    descriptor.fields70[0] = -1;
    descriptor.fields70[1] = 0;
    descriptor.fields70[2] = -1;
    descriptor.fields70[3] = -1;
    func_15152B38(&descriptor, arg0->fieldC, arg0->group);
}
typedef struct { u8 pad0[0x3B]; u8 kind; } Game1368C0BurstParent;
typedef struct {
    u8 pad0, color, pad2[0xA], flags, padD[6], kind;
    u8 pad14[0x14];
    Game1368C0BurstParent *parent;
} Game1368C0BurstOwner;
typedef struct {
    f32 first, second, width, height;
    Vec3f angles, scale, position, velocity, acceleration;
    f32 scalar4C;
    s32 flags;
    s16 life, kind;
    u8 byte58, pad59[3];
    s32 word5C;
    u8 colors[9], pad69, variant, pad6B;
    Game1368C0BurstParent *parent;
    u8 parentKind, pad71;
    s16 value72, value74;
    u8 pad76[6];
} Game1368C0Burst;
void *func_15132A4C(void *, s32, s32, s32, u8, s32);

void func_15109C20(Game1368C0BurstOwner *arg0, Vec3f *arg1,
                   s32 arg2, s32 arg3, s32 arg4, Vec3f *arg5) {
    f32 size;
    Game1368C0BurstParent *parent;
    f32 speed;
    Game1368C0Burst burst;

    parent = arg0->parent;
    speed = (func_150ADA68() * 4611.0f + 1581.0f) * 0.001f;
    burst.first = 1.0f;
    burst.second = 1.0f;
    size = func_150ADA68();
    burst.width = burst.height = (size * 3522.0f + 4599.0f) * 0.000001f;
    burst.angles.x = func_150ADA68() * 360.0f;
    burst.angles.y = func_150ADA68() * 360.0f;
    burst.angles.z = func_150ADA68() * 360.0f;
    burst.scale.x = 1.0f;
    burst.scale.y = 1.0f;
    burst.scale.z = 1.0f;
    burst.position = *arg1;
    burst.velocity.x = arg5->x * speed;
    burst.velocity.y = arg5->y * speed;
    burst.velocity.z = arg5->z * speed;
    burst.acceleration.x = (func_150ADA68() * 24546.0f + -12273.0f) * 0.001f;
    burst.acceleration.y = 0.0f;
    burst.acceleration.z = (func_150ADA68() * 24546.0f + -12273.0f) * 0.001f;
    burst.scalar4C = (func_150ADA68() * 124.0f + -231.0f) * 0.001f;
    burst.flags = 0x29E8;
    burst.life = ((u32)func_150ADA20() % 15U) + 20;
    if (func_150ADA20() & 1) burst.kind = 0x23;
    else burst.kind = 0x24;
    burst.byte58 = 0;
    burst.word5C = 0;
    burst.colors[0] = 0xFF;
    burst.colors[1] = 8;
    burst.colors[2] = 0;
    burst.colors[3] = 0;
    burst.colors[4] = 0;
    burst.colors[5] = 0;
    burst.colors[6] = 0;
    burst.colors[7] = 0;
    burst.colors[8] = 2;
    if (arg0->kind == 0x1A) burst.variant = 1;
    else burst.variant = 2;
    burst.parent = parent;
    burst.parentKind = parent->kind;
    burst.value72 = 10;
    burst.value74 = 25;
    func_15132A4C(&burst, 3, 0xFF, 0, arg0->flags, arg0->color);
}
void *memcpy(void *, const void *, u32);

typedef struct Game1368C0Spawn {
    void *source;
    f32 zero;
    f32 value;
    s8 field_C;
    s8 field_D;
    u8 padE[2];
} Game1368C0Spawn;

s32 func_15109ED4(s32 arg0, s16 arg1, s8 arg2, s8 arg3,
                   f32 arg4, s32 arg5, u8 arg6, s32 group) {
    TimedEffect *value;
    Game1368C0Spawn spawn;
    s16 var_a0;
    u8 enabled;

    if (arg0 == 0) {
        return 0;
    }
    enabled = 0;
    if (arg1 < 0) {
        var_a0 = 0x12C;
    } else {
        enabled = 1;
        var_a0 = arg1;
    }
    spawn.zero = 0.0f;
    spawn.value = arg4;
    spawn.field_C = arg2;
    spawn.field_D = arg3;
    spawn.source = (void *)arg0;
    /* The size addition wraps in the 32-bit target; signed overflow is not valid C. */
    value = timer_callback_object_create(var_a0, -1, 0x1B, -1, enabled,
                             0x1B, (s32)((u32)arg5 + 0x10U), arg6, group);
    if (value != 0) {
        memcpy(value + 1, &spawn, 0x10);
    }
    /* Preserve the existing s32 return ABI for the target pointer bits. */
    return (s32)value;
}
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void placed_object_build_transform(void *, void *);

typedef struct Game1368C0Owner9FB8 {
    u8 unk_00[0x28];
    Game1368C0Spawn spawn;
} Game1368C0Owner9FB8;

void func_15109FB8(Game1368C0Owner9FB8 *arg0) {
    s32 callback;
    f32 matrix[16];
    Vec3f position;
    Vec3f first;
    Vec3f second;
    Vec3f third;
    Vec3f direction;
    f32 x;
    f32 y;
    f32 z;
    f32 random;
    s32 index;
    const Vec3f *segment;
    Game1368C0Spawn *state;

    state = &arg0->spawn;
    state->zero += state->value * D_800A2504[6] * gFrameTimeStep;
    if (state->field_D != -1) {
        if (state->zero > 1.0f) {
            do {
                f32 remaining;

                placed_object_build_transform(matrix, state->source);
                // RULE-EXCEPTION: reuse, random holds each of the three draws; a separate local per draw scores 215 (frame 0x118), multiplying the call directly 20 (mul.s operand order)
                random = func_150ADA68();
                remaining = D_800A2504[6] * random;
                for (index = 0; D_800A2504[index] < remaining; index++) {
                    remaining -= D_800A2504[index];
                }
                random = func_150ADA68();
                segment = &D_800A2568[index];
                x = ((segment[1].x - segment->x) * random) + segment->x;
                y = ((segment[1].y - segment->y) * random) + segment->y;
                z = ((segment[1].z - segment->z) * random) + segment->z;
                func_150A7960(matrix, x, y, z, &position.x, &position.y, &position.z);
                func_150A7960(matrix, segment->x, segment->y, segment->z,
                    &first.x, &first.y, &first.z);
                func_150A7960(matrix, segment[1].x, segment[1].y, segment[1].z,
                    &second.x, &second.y, &second.z);
                func_150A7960(matrix, D_800A25BC[index].x, D_800A25BC[index].y, D_800A25BC[index].z,
                    &third.x, &third.y, &third.z);
                random = func_150ADA68();
                direction.x = (((third.x - second.x) * random) + second.x) - first.x;
                direction.y = (((third.y - second.y) * random) + second.y) - first.y;
                direction.z = (((third.z - second.z) * random) + second.z) - first.z;
                vector_normalize(&direction, &direction, NULL, NULL);
                D_80088C64[state->field_D](arg0, &position, &first, &second, &third, &direction);
                state->zero -= 1.0f;
            } while (state->zero > 1.0f);
        }
    } else if (state->zero > 1.0f) {
        do {
            state->zero -= 1.0f;
        } while (state->zero > 1.0f);
    }
    callback = state->field_C;
    if (callback != -1) {
        D_80088C60[callback](arg0);
    }
}

typedef struct Game1368C0Locals {
    struct127 *source;
    u8 type;
    u8 pad5[3];
    f32 zero;
    f32 value_1;
    f32 value_2;
    s32 saved;
} Game1368C0Locals;

void *func_1510A344(struct127 *arg0, s16 initialTimer, u8 arg2, s32 group) {
    TimedEffect *value;
    struct {
        void *source;
        u8 type;
        u8 pad5[3];
        f32 zero;
        f32 value_1;
        f32 value_2;
    } locals;

    if (arg0 == 0) {
        return 0;
    }
    locals.source = arg0;
    locals.type = arg0->unique_id;
    locals.zero = 0.0f;
    locals.value_1 = 0.20400001f;
    locals.value_2 = 0.822f;
    value = timer_callback_object_create(initialTimer, -1, 0x1C, -1, 1, 0x1C, 0x14, arg2, group);
    if (value != 0) {
        memcpy(value + 1, &locals.source, 0x14);
    }
    return value;
}

void func_1510A40C(TimedEffect *arg0) {
    Game1368C0Locals *state;
    struct127 *source;
    Vec3f origins[2];
    Vec3f directions[2];
    s32 transform;
    Game1368C0EmitterSpawn spawn;
    f32 extra;
    u8 index;
    f32 speed;
    SpriteEffect *created;
    Game1368C0EmitterSpawn *packet;

    state = (Game1368C0Locals *)(arg0 + 1);
    source = state->source;
    if (source->interaction_state == 0 || source->unique_id != state->type) {
        arg0->timer = -1;
        return;
    }
    state->zero += (state->value_1 + func_150ADA68() * state->value_2) * gFrameTimeStep;
    if (state->zero > 1.0f && source->jointMatrices != NULL) {
        transform = (s32)&source->jointMatrices[9];
        func_15143134(&D_800A2604.x, &origins[0].x, transform);
        func_15143134(&D_800A2610.x, &origins[1].x, transform);
        func_15143134(&D_800A261C.x, &directions[0].x, transform);
        func_15143134(&D_800A2628.x, &directions[1].x, transform);
        directions[0].x -= origins[0].x;
        directions[0].y -= origins[0].y;
        directions[0].z -= origins[0].z;
        directions[1].x -= origins[1].x;
        directions[1].y -= origins[1].y;
        directions[1].z -= origins[1].z;
        spawn.texture = 0x29;
        spawn.modes = 0xE03;
        spawn.geometrySet = 0x200005;
        spawn.fadeTime = 0x19;
        spawn.fadeRate = 0xA;
        spawn.flags = 0xCE05;
        spawn.fields60[0] = 3;
        spawn.fields60[1] = 3;
        spawn.fields60[2] = 0x10;
        spawn.fields60[3] = -1;
        spawn.fields60[4] = -1;
        spawn.geometryClear = 0;
        spawn.frame = 0;
        spawn.frameSpeed = 0;
        spawn.fields60[5] = 0;
        spawn.field22 = 0x19;
        spawn.colors14[0] = 0xDD;
        spawn.colors14[1] = 0xD3;
        spawn.colors14[2] = 0xCD;
        spawn.colors14[3] = 0xFF;
        spawn.colors14[4] = 0x57;
        spawn.colors14[5] = 0x55;
        spawn.colors14[6] = 0x5A;
        spawn.colors14[7] = 0xFF;
        spawn.colors14[8] = 0xFF;
        extra = 0.910801f;
        spawn.field24 = 1.043206f;
        spawn.offsetX = 0.0f;
        spawn.offsetY = 0.0f;
        spawn.offsetZ = 0.0f;
        spawn.gravity = 0.0f;
        packet = &spawn;
        do {
            if (func_150ADA20() & 1) {
                spawn.flags |= 0x40;
            } else {
                spawn.flags &= ~0x40;
            }
            if (func_150ADA20() & 1) {
                spawn.flags |= 0x80;
            } else {
                spawn.flags &= ~0x80;
            }
            index = func_150ADA20() & 1;
            speed = (func_150ADA68() * 203.0f + 96.0f) * 0.001f;
            spawn.timer = (func_150ADA20() & 0xF) + 0x14;
            spawn.halfWidth = spawn.halfHeight = func_150ADA68() * 60.0f + 60.0f;
            spawn.position30 = origins[index];
            spawn.velocityX = directions[index].x * speed;
            spawn.velocityY = directions[index].y * speed;
            spawn.velocityZ = directions[index].z * speed;
            created = func_15130374((s32)packet, 1, 4, arg0->unk_0C, arg0->link.group);
            if (created != NULL) {
                memcpy(created + 1, &extra, 4);
            }
            state->zero -= 1.0f;
        } while (state->zero > 1.0f);
    } else {
        while (state->zero > 1.0f) {
            state->zero -= 1.0f;
        }
    }
}

/*
 * This unit's .data section, 0x80088C60-0x80088C6C plus end-of-object padding
 * to 0x80088C70 (partial: the records from 0x80088C70 stay outside).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void (*D_80088C60[])(void *) = { NULL };
void (*D_80088C64[])(void *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, Vec3f *) = {
    (void (*)(void *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, Vec3f *))func_15109848,
    (void (*)(void *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, Vec3f *))func_15109C20,
};
