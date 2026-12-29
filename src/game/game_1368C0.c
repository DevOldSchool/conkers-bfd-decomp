#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1368C0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 */

/*
 * The unit's const tables, 0x800A24B0-0x800A2634, in ROM order. The float literals of line_emitter_emit_sprites,
 * line_emitter_emit_models, actor_twin_smoke_create and actor_twin_smoke_update follow them at 0x800A2634-0x800A2698, so the unit's .rodata
 * is one piece.
 * Extent: docs/evidence/data-layout/game_1368c0_float_constants.md
 */

/* Joint-space line of seven points; actor_joint_9_line_emitter_update draws a spawn position on one of its six segments. */
const Vec3f D_800A24B0[7] = {
    { 10.0f, -2.0f, 73.0f },
    { 10.0f, 7.0f, 211.0f },
    { 10.0f, 0.0f, 231.0f },
    { 10.0f, -17.0f, 238.0f },
    { 10.0f, -36.0f, 231.0f },
    { 10.0f, -41.0f, 209.0f },
    { 10.0f, -34.0f, 78.0f },
};

/* Six segment weights, then their total: the lengths of the segments of D_800A24B0. placed_object_line_emitter_update uses them
 * for the segments of D_800A2568 as well. */
const f32 D_800A2504[7] = {
    138.29312f, 21.189621f, 18.384777f, 20.248457f,
    22.561028f, 131.18689f, 351.8639f,
};

/* The third corner actor_joint_9_line_emitter_update hands the spawn callback with each segment of D_800A24B0. */
const Vec3f D_800A2520[6] = {
    { 10.0f, 22.0f, 211.0f },
    { 10.0f, 7.0f, 236.0f },
    { 10.0f, -19.0f, 248.0f },
    { 10.0f, -40.0f, 243.0f },
    { 10.0f, -50.0f, 213.0f },
    { 10.0f, -47.0f, 79.0f },
};

/* The line and third corners of placed_object_line_emitter_update, in the same form. */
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

/* Two origins and two targets that actor_twin_smoke_update transforms; a spawn leaves one origin toward its target. */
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

void *actor_joint_9_line_emitter_create(Actor *arg0, s16 arg1, s8 arg2, s8 arg3,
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

void matrix_transform_offset(const f32 *, f32 *, s32);
s32 vector_normalize(void *, void *, f32 *, f32 *);
f32 random_fraction(void);

typedef struct Game1368C0Effect {
    u8 unk_00[0xE];
    s16 unk_0E;
    u8 unk_10[0x18];
    Game1368C0Spawn9410 state;
} Game1368C0Effect;

void actor_joint_9_line_emitter_update(Game1368C0Effect *arg0) {
    s32 callback;
    Actor *source;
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
                random = random_fraction();
                remaining = D_800A2504[6] * random;
                for (index = 0; D_800A2504[index] < remaining; index++) {
                    remaining -= D_800A2504[index];
                }
                random = random_fraction();
                segment = &D_800A24B0[index];
                local.x = ((segment[1].x - segment->x) * random) + segment->x;
                local.y = ((segment[1].y - segment->y) * random) + segment->y;
                local.z = ((segment[1].z - segment->z) * random) + segment->z;
                transform = (s32)&source->jointMatrices[9];
                matrix_transform_offset(&local.x, &position.x, transform);
                matrix_transform_offset(&segment->x, &first.x, transform);
                matrix_transform_offset(&segment[1].x, &second.x, transform);
                matrix_transform_offset(&D_800A2520[index].x, &third.x, transform);
                random = random_fraction();
                direction.x = (((third.x - second.x) * random) + second.x) - first.x;
                direction.y = (((third.y - second.y) * random) + second.y) - first.y;
                direction.z = (((third.z - second.z) * random) + second.z) - first.z;
                vector_normalize(&direction, &direction, NULL, NULL);
                gLineEmitterEmitCallbacks[state->field_11](arg0, &position, &first, &second, &third, &direction);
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

typedef struct Game1368C0EmitterOwner {
    u8 pad0;
    u8 group;
    u8 pad2[0xA];
    u8 fieldC;
} Game1368C0EmitterOwner;

void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);
void colored_trail_emit(ColoredTrailEmission *, u8, s32);
f32 random_fraction();

void line_emitter_emit_sprites(Game1368C0EmitterOwner *arg0, Vec3f *arg1,
                   s32 arg2, s32 arg3, s32 arg4, Vec3f *arg5) {
    SpriteEffectParams spawn;
    f32 speed;
    ColoredTrailEmission descriptor;
    s32 flag80;
    s32 flag40;

    speed = (random_fraction() * 851.0f + 525.0f) * 0.001f;
    spawn.texture = 0x2B;
    spawn.modes = 0x4401;
    spawn.geometrySet = 0x200005;
    spawn.geometryClear = 0x20000;
    spawn.timer = (random_u32() & 0xF) + 0xA;
    spawn.frame = 0;
    spawn.frameSpeed = 0;
    spawn.red = 0xFF;
    spawn.green = 0xFF;
    spawn.blue = 0xFF;
    spawn.colorAlpha = 0xFF;
    spawn.red2 = 0xFF;
    spawn.green2 = 0xFF;
    spawn.blue2 = 0xFF;
    spawn.alpha = 0xFF;
    spawn.intensity = 0xFF;
    spawn.halfWidth = spawn.halfHeight = random_fraction() * 25.0f + 35.0f;
    spawn.position = *arg1;
    spawn.offset.x = 0.0f;
    spawn.offset.y = 0.0f;
    spawn.offset.z = 0.0f;
    spawn.velocity.x = arg5->x * speed;
    spawn.velocity.y = arg5->y * speed;
    spawn.velocity.z = arg5->z * speed;
    spawn.fadeTime = 5;
    spawn.fadeRate = 0x33;
    spawn.resizeTime = 1;
    spawn.gravity = 0.0f;
    spawn.resizeRate = 1.0f;
    if (random_u32() & 1) {
        flag40 = 0x40;
    } else {
        flag40 = 0;
    }
    if (random_u32() & 1) {
        flag80 = 0x80;
    } else {
        flag80 = 0;
    }
    spawn.flags = flag80 | 5 | flag40 | 0x8000 | 0x4000 | 0x200;
    spawn.primMode = 6;
    spawn.envMode = 6;
    spawn.updateCallback = -1;
    spawn.expiredCallback = -1;
    spawn.drawCallback = -1;
    spawn.callbackSet = 4;
    sprite_effect_create(&spawn, 1, 0, arg0->fieldC, arg0->group);
    descriptor.countBase = 1;
    descriptor.countRange = 4;
    descriptor.position = *arg1;
    descriptor.widthBase = 1.05f;
    descriptor.widthRange = 1.89f;
    descriptor.gravityBase = -0.81500006f;
    descriptor.gravityRange = 0.577f;
    descriptor.speedBase = 2.0f;
    descriptor.speedRange = 6.0f;
    descriptor.yawBase = 0;
    descriptor.yawRange = 0xFF;
    descriptor.pitchBase = -0x40;
    descriptor.pitchRange = 0x2E;
    descriptor.capacityBase = 4;
    descriptor.capacityRange = 3;
    descriptor.lifeBase = 0x14;
    descriptor.lifeRange = 0xF;
    descriptor.trailFlags = 1;
    descriptor.motionFlags = 0xC;
    descriptor.primMode = 2;
    descriptor.envMode = 3;
    descriptor.secondColorBase[0] = 0xFF;
    descriptor.secondColorBase[1] = 0xFF;
    descriptor.secondColorBase[2] = 0xFF;
    descriptor.secondColorBase[3] = 0xFF;
    descriptor.secondColorRange[0] = 0;
    descriptor.secondColorRange[1] = 0;
    descriptor.secondColorRange[2] = 0;
    descriptor.secondColorRange[3] = 0;
    descriptor.colorBase[0] = 0xFF;
    descriptor.colorBase[1] = 0xFF;
    descriptor.colorBase[2] = 0xFF;
    descriptor.colorBase[3] = 0xFF;
    descriptor.colorRange[0] = 0;
    descriptor.colorRange[1] = 0;
    descriptor.colorRange[2] = 0;
    descriptor.colorRange[3] = 0;
    descriptor.intensityBase = 0xFF;
    descriptor.intensityRange = 0;
    descriptor.renderMode = 3;
    descriptor.combineMode = 0x24;
    descriptor.geometrySet = 0x200005;
    descriptor.geometryClear = 0x60600;
    descriptor.fadeOutStart = 0xA;
    descriptor.fadeOutRate = 0x19;
    descriptor.widthDecayStart = 1;
    descriptor.widthDecayPaused = 0;
    descriptor.widthDecayFactor = 1.0f;
    descriptor.pointCallback = -1;
    descriptor.lengthCallback = 0;
    descriptor.unk_72 = -1;
    descriptor.unk_73 = -1;
    colored_trail_emit(&descriptor, arg0->fieldC, arg0->group);
}
typedef struct { u8 pad0[0x3B]; u8 kind; } Game1368C0BurstParent;
typedef struct {
    u8 pad0, color, pad2[0xA], flags, padD[6], kind;
    u8 pad14[0x14];
    Game1368C0BurstParent *parent;
} Game1368C0BurstOwner;
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

void line_emitter_emit_models(Game1368C0BurstOwner *arg0, Vec3f *arg1,
                   s32 arg2, s32 arg3, s32 arg4, Vec3f *arg5) {
    f32 size;
    Game1368C0BurstParent *parent;
    f32 speed;
    ModelEffectParams burst;

    parent = arg0->parent;
    speed = (random_fraction() * 4611.0f + 1581.0f) * 0.001f;
    burst.groundOffset = 1.0f;
    burst.bounce = 1.0f;
    size = random_fraction();
    burst.xzScale = burst.yScale = (size * 3522.0f + 4599.0f) * 0.000001f;
    burst.rotation.x = random_fraction() * 360.0f;
    burst.rotation.y = random_fraction() * 360.0f;
    burst.rotation.z = random_fraction() * 360.0f;
    burst.scale.x = 1.0f;
    burst.scale.y = 1.0f;
    burst.scale.z = 1.0f;
    burst.position = *arg1;
    burst.velocity.x = arg5->x * speed;
    burst.velocity.y = arg5->y * speed;
    burst.velocity.z = arg5->z * speed;
    burst.rotationSpeed.x = (random_fraction() * 24546.0f + -12273.0f) * 0.001f;
    burst.rotationSpeed.y = 0.0f;
    burst.rotationSpeed.z = (random_fraction() * 24546.0f + -12273.0f) * 0.001f;
    burst.gravity = (random_fraction() * 124.0f + -231.0f) * 0.001f;
    burst.flags = 0x29E8;
    burst.timer = ((u32)random_u32() % 15U) + 20;
    if (random_u32() & 1) burst.modelIndex = 0x23;
    else burst.modelIndex = 0x24;
    burst.callbackSet = 0;
    burst.visibility = 0;
    burst.alpha = 0xFF;
    burst.updateCallback = 8;
    burst.updateCallback2 = 0;
    burst.groundCallback = 0;
    burst.secondListCallback = 0;
    burst.wallCallback = 0;
    burst.expiredCallback = 0;
    burst.impactCallback = 0;
    burst.matrixCallback = 2;
    if (arg0->kind == 0x1A) burst.lightMode = 1;
    else burst.lightMode = 2;
    burst.actor = (Actor *)parent;
    burst.actorKey = parent->kind;
    burst.fadeTime = 10;
    burst.fadeRate = 25;
    model_effect_create(&burst, 3, 0xFF, 0, arg0->flags, arg0->color);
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

s32 placed_object_line_emitter_create(s32 arg0, s16 arg1, s8 arg2, s8 arg3,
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
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void placed_object_build_transform(void *, void *);

typedef struct Game1368C0Owner9FB8 {
    u8 unk_00[0x28];
    Game1368C0Spawn spawn;
} Game1368C0Owner9FB8;

void placed_object_line_emitter_update(Game1368C0Owner9FB8 *arg0) {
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
                random = random_fraction();
                remaining = D_800A2504[6] * random;
                for (index = 0; D_800A2504[index] < remaining; index++) {
                    remaining -= D_800A2504[index];
                }
                random = random_fraction();
                segment = &D_800A2568[index];
                x = ((segment[1].x - segment->x) * random) + segment->x;
                y = ((segment[1].y - segment->y) * random) + segment->y;
                z = ((segment[1].z - segment->z) * random) + segment->z;
                matrix_transform_point(matrix, x, y, z, &position.x, &position.y, &position.z);
                matrix_transform_point(matrix, segment->x, segment->y, segment->z,
                    &first.x, &first.y, &first.z);
                matrix_transform_point(matrix, segment[1].x, segment[1].y, segment[1].z,
                    &second.x, &second.y, &second.z);
                matrix_transform_point(matrix, D_800A25BC[index].x, D_800A25BC[index].y, D_800A25BC[index].z,
                    &third.x, &third.y, &third.z);
                random = random_fraction();
                direction.x = (((third.x - second.x) * random) + second.x) - first.x;
                direction.y = (((third.y - second.y) * random) + second.y) - first.y;
                direction.z = (((third.z - second.z) * random) + second.z) - first.z;
                vector_normalize(&direction, &direction, NULL, NULL);
                gLineEmitterEmitCallbacks[state->field_D](arg0, &position, &first, &second, &third, &direction);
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
    Actor *source;
    u8 type;
    u8 pad5[3];
    f32 zero;
    f32 value_1;
    f32 value_2;
    s32 saved;
} Game1368C0Locals;

void *actor_twin_smoke_create(Actor *arg0, s16 initialTimer, u8 arg2, s32 group) {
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

void actor_twin_smoke_update(TimedEffect *arg0) {
    Game1368C0Locals *state;
    Actor *source;
    Vec3f origins[2];
    Vec3f directions[2];
    s32 transform;
    SpriteEffectParams spawn;
    f32 extra;
    u8 index;
    f32 speed;
    SpriteEffect *created;
    SpriteEffectParams *packet;

    state = (Game1368C0Locals *)(arg0 + 1);
    source = state->source;
    if (source->interaction_state == 0 || source->unique_id != state->type) {
        arg0->timer = -1;
        return;
    }
    state->zero += (state->value_1 + random_fraction() * state->value_2) * gFrameTimeStep;
    if (state->zero > 1.0f && source->jointMatrices != NULL) {
        transform = (s32)&source->jointMatrices[9];
        matrix_transform_offset(&D_800A2604.x, &origins[0].x, transform);
        matrix_transform_offset(&D_800A2610.x, &origins[1].x, transform);
        matrix_transform_offset(&D_800A261C.x, &directions[0].x, transform);
        matrix_transform_offset(&D_800A2628.x, &directions[1].x, transform);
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
        spawn.primMode = 3;
        spawn.envMode = 3;
        spawn.updateCallback = 0x10;
        spawn.expiredCallback = -1;
        spawn.drawCallback = -1;
        spawn.geometryClear = 0;
        spawn.frame = 0;
        spawn.frameSpeed = 0;
        spawn.callbackSet = 0;
        spawn.resizeTime = 0x19;
        spawn.red = 0xDD;
        spawn.green = 0xD3;
        spawn.blue = 0xCD;
        spawn.colorAlpha = 0xFF;
        spawn.red2 = 0x57;
        spawn.green2 = 0x55;
        spawn.blue2 = 0x5A;
        spawn.alpha = 0xFF;
        spawn.intensity = 0xFF;
        extra = 0.910801f;
        spawn.resizeRate = 1.043206f;
        spawn.offset.x = 0.0f;
        spawn.offset.y = 0.0f;
        spawn.offset.z = 0.0f;
        spawn.gravity = 0.0f;
        packet = &spawn;
        do {
            if (random_u32() & 1) {
                spawn.flags |= 0x40;
            } else {
                spawn.flags &= ~0x40;
            }
            if (random_u32() & 1) {
                spawn.flags |= 0x80;
            } else {
                spawn.flags &= ~0x80;
            }
            index = random_u32() & 1;
            speed = (random_fraction() * 203.0f + 96.0f) * 0.001f;
            spawn.timer = (random_u32() & 0xF) + 0x14;
            spawn.halfWidth = spawn.halfHeight = random_fraction() * 60.0f + 60.0f;
            spawn.position = origins[index];
            spawn.velocity.x = directions[index].x * speed;
            spawn.velocity.y = directions[index].y * speed;
            spawn.velocity.z = directions[index].z * speed;
            created = sprite_effect_create(packet, 1, 4, arg0->unk_0C, arg0->link.group);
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
void (*gLineEmitterEmitCallbacks[])(void *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, Vec3f *) = {
    (void (*)(void *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, Vec3f *))line_emitter_emit_sprites,
    (void (*)(void *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, Vec3f *))line_emitter_emit_models,
};
