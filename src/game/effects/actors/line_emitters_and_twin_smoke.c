#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/actors/line_emitters_and_twin_smoke.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 */

/*
 * The unit's const tables, 0x800A24B0-0x800A2634, in ROM order. The float literals of line_emitter_emit_sprites,
 * line_emitter_emit_models, actor_twin_smoke_create and actor_twin_smoke_update follow them at 0x800A2634-0x800A2698, so the unit's .rodata
 * is one piece.
 * Extent: docs/evidence/data-layout/game_1368c0_float_constants.md
 */

/* Joint-space line of seven points; actor_joint_9_line_emitter_update draws a spawn position on one of its six segments. */
const Vec3f gLineEmitterJointPoints[7] = {
    { 10.0f, -2.0f, 73.0f },
    { 10.0f, 7.0f, 211.0f },
    { 10.0f, 0.0f, 231.0f },
    { 10.0f, -17.0f, 238.0f },
    { 10.0f, -36.0f, 231.0f },
    { 10.0f, -41.0f, 209.0f },
    { 10.0f, -34.0f, 78.0f },
};

/* Weights from the six joint segments followed by their total. The placed object uses the same weights. */
const f32 gLineEmitterWeights[7] = {
    138.29312f, 21.189621f, 18.384777f, 20.248457f,
    22.561028f, 131.18689f, 351.8639f,
};

/* The third corner sent with each segment of gLineEmitterJointPoints. */
const Vec3f gLineEmitterJointCorners[6] = {
    { 10.0f, 22.0f, 211.0f },
    { 10.0f, 7.0f, 236.0f },
    { 10.0f, -19.0f, 248.0f },
    { 10.0f, -40.0f, 243.0f },
    { 10.0f, -50.0f, 213.0f },
    { 10.0f, -47.0f, 79.0f },
};

/* The line and third corners of placed_object_line_emitter_update, in the same form. */
const Vec3f gLineEmitterObjectPoints[7] = {
    { 0.0f, 6.765f, -3.0f },
    { 0.0f, 10.824f, 79.8f },
    { 0.0f, 7.6670003f, 91.8f },
    { 0.0f, 0.0f, 96.0f },
    { 0.0f, -8.569f, 91.8f },
    { 0.0f, -10.824f, 78.600006f },
    { 0.0f, -7.6670003f, 0.0f },
};

const Vec3f gLineEmitterObjectCorners[6] = {
    { 0.0f, 17.589f, 79.8f },
    { 0.0f, 10.824f, 94.8f },
    { 0.0f, -0.902f, 102.00001f },
    { 0.0f, -10.373f, 99.00001f },
    { 0.0f, -14.883f, 81.0f },
    { 0.0f, -13.53f, 0.6f },
};

/* Two origins and two targets that actor_twin_smoke_update transforms; a spawn leaves one origin toward its target. */
const Vec3f gTwinSmokeOrigin0 = { -11.0f, -24.0f, 43.0f };
const Vec3f gTwinSmokeOrigin1 = { 31.0f, -24.0f, 43.0f };
const Vec3f gTwinSmokeTarget0 = { -51.0f, -24.0f, 43.0f };
const Vec3f gTwinSmokeTarget1 = { 81.0f, -24.0f, 43.0f };

void *memcpy(void *, const void *, u32);

typedef struct JointLineEmitterState {
    void *source;
    u8 actorKey;
    u8 unk_5[3];
    f32 emissionRemainder;
    f32 rate;
    s8 postCallback;
    s8 emitCallback;
    u8 unk_12[2];
} JointLineEmitterState;

void *actor_joint_9_line_emitter_create(Actor *actor, s16 initialTimer, s8 postCallback, s8 emitCallback,
                   f32 rate, s32 extraSize, u8 eventKey, s32 group) {
    TimedEffect *result;
    JointLineEmitterState spawn;
    s16 timer;
    s32 flags;

    if (actor == 0) {
        return 0;
    }
    flags = 0;
    if (initialTimer < 0) {
        timer = 0x12C;
    } else {
        flags = 1;
        timer = initialTimer;
    }
    spawn.emissionRemainder = 0.0f;
    spawn.rate = rate;
    spawn.postCallback = postCallback;
    spawn.emitCallback = emitCallback;
    spawn.source = actor;
    spawn.actorKey = actor->unique_id;
    result = timer_callback_object_create(timer, -1, 0x1A, -1, flags, 0x1A,
                          extraSize + 0x14, eventKey, group);
    if (result != 0) {
        memcpy(result + 1, &spawn, 0x14U);
    }
    return result;
}

void matrix_transform_offset(const f32 *, f32 *, s32);
s32 vector_normalize(void *, void *, f32 *, f32 *);
f32 random_fraction(void);

typedef struct JointLineEmitter {
    u8 unk_00[0xE];
    s16 timer;
    u8 unk_10[0x18];
    JointLineEmitterState state;
} JointLineEmitter;

void actor_joint_9_line_emitter_update(JointLineEmitter *effect) {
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
    JointLineEmitterState *state;
    f32 remaining;

    source = effect->state.source;
    state = &effect->state;
    if (source->interaction_state == 0 || source->unique_id != state->actorKey) {
        effect->timer = -1;
        return;
    }
    state->emissionRemainder += state->rate * gLineEmitterWeights[6] * gFrameTimeStep;
    if (state->emitCallback != -1 && source->jointMatrices != NULL) {
        if (state->emissionRemainder > 1.0f) {
            do {
                // RULE-EXCEPTION: reuse, random holds each of the three draws; a separate local per draw scores 215 (frame 0xd0), multiplying the call directly 20 (mul.s operand order)
                random = random_fraction();
                remaining = gLineEmitterWeights[6] * random;
                for (index = 0; gLineEmitterWeights[index] < remaining; index++) {
                    remaining -= gLineEmitterWeights[index];
                }
                random = random_fraction();
                segment = &gLineEmitterJointPoints[index];
                local.x = ((segment[1].x - segment->x) * random) + segment->x;
                local.y = ((segment[1].y - segment->y) * random) + segment->y;
                local.z = ((segment[1].z - segment->z) * random) + segment->z;
                transform = (s32)&source->jointMatrices[9];
                matrix_transform_offset(&local.x, &position.x, transform);
                matrix_transform_offset(&segment->x, &first.x, transform);
                matrix_transform_offset(&segment[1].x, &second.x, transform);
                matrix_transform_offset(&gLineEmitterJointCorners[index].x, &third.x, transform);
                random = random_fraction();
                direction.x = (((third.x - second.x) * random) + second.x) - first.x;
                direction.y = (((third.y - second.y) * random) + second.y) - first.y;
                direction.z = (((third.z - second.z) * random) + second.z) - first.z;
                vector_normalize(&direction, &direction, NULL, NULL);
                gLineEmitterEmitCallbacks[state->emitCallback](effect, &position, &first, &second, &third, &direction);
                state->emissionRemainder -= 1.0f;
            } while (state->emissionRemainder > 1.0f);
        }
    } else if (state->emissionRemainder > 1.0f) {
        do {
            state->emissionRemainder -= 1.0f;
        } while (state->emissionRemainder > 1.0f);
    }
    callback = state->postCallback;
    if (callback != -1) {
        gLineEmitterPostCallbacks[callback](effect);
    }
}

typedef struct LineEmitterSpriteOwner {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
} LineEmitterSpriteOwner;

void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);
void colored_trail_emit(ColoredTrailEmission *, u8, s32);
f32 random_fraction();

void line_emitter_emit_sprites(LineEmitterSpriteOwner *owner, Vec3f *position,
                   s32 first, s32 second, s32 third, Vec3f *direction) {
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
    spawn.position = *position;
    spawn.offset.x = 0.0f;
    spawn.offset.y = 0.0f;
    spawn.offset.z = 0.0f;
    spawn.velocity.x = direction->x * speed;
    spawn.velocity.y = direction->y * speed;
    spawn.velocity.z = direction->z * speed;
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
    sprite_effect_create(&spawn, 1, 0, owner->eventKey, owner->group);
    descriptor.countBase = 1;
    descriptor.countRange = 4;
    descriptor.position = *position;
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
    colored_trail_emit(&descriptor, owner->eventKey, owner->group);
}
typedef struct { u8 unk_0[0x3B]; u8 actorKey; } LineEmitterModelSource;
typedef struct {
    u8 unk_0, group, unk_2[0xA], eventKey, unk_D[6], callbackSet;
    u8 unk_14[0x14];
    LineEmitterModelSource *parent;
} LineEmitterModelOwner;
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

void line_emitter_emit_models(LineEmitterModelOwner *owner, Vec3f *position,
                   s32 first, s32 second, s32 third, Vec3f *direction) {
    f32 size;
    LineEmitterModelSource *parent;
    f32 speed;
    ModelEffectParams burst;

    parent = owner->parent;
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
    burst.position = *position;
    burst.velocity.x = direction->x * speed;
    burst.velocity.y = direction->y * speed;
    burst.velocity.z = direction->z * speed;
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
    if (owner->callbackSet == 0x1A) burst.lightMode = 1;
    else burst.lightMode = 2;
    burst.actor = (Actor *)parent;
    burst.actorKey = parent->actorKey;
    burst.fadeTime = 10;
    burst.fadeRate = 25;
    model_effect_create(&burst, 3, 0xFF, 0, owner->eventKey, owner->group);
}
void *memcpy(void *, const void *, u32);

typedef struct ObjectLineEmitterState {
    void *source;
    f32 emissionRemainder;
    f32 rate;
    s8 postCallback;
    s8 emitCallback;
    u8 unk_E[2];
} ObjectLineEmitterState;

s32 placed_object_line_emitter_create(s32 object, s16 initialTimer, s8 postCallback, s8 emitCallback,
                   f32 rate, s32 extraSize, u8 eventKey, s32 group) {
    TimedEffect *effect;
    ObjectLineEmitterState spawn;
    s16 timer;
    u8 flags;

    if (object == 0) {
        return 0;
    }
    flags = 0;
    if (initialTimer < 0) {
        timer = 0x12C;
    } else {
        flags = 1;
        timer = initialTimer;
    }
    spawn.emissionRemainder = 0.0f;
    spawn.rate = rate;
    spawn.postCallback = postCallback;
    spawn.emitCallback = emitCallback;
    spawn.source = (void *)object;
    /* The size addition wraps in the 32-bit target; signed overflow is not valid C. */
    effect = timer_callback_object_create(timer, -1, 0x1B, -1, flags,
                             0x1B, (s32)((u32)extraSize + 0x10U), eventKey, group);
    if (effect != 0) {
        memcpy(effect + 1, &spawn, 0x10);
    }
    /* Preserve the existing s32 return ABI for the target pointer bits. */
    return (s32)effect;
}
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void placed_object_build_transform(void *, void *);

typedef struct ObjectLineEmitter {
    u8 unk_00[0x28];
    ObjectLineEmitterState spawn;
} ObjectLineEmitter;

void placed_object_line_emitter_update(ObjectLineEmitter *effect) {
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
    ObjectLineEmitterState *state;

    state = &effect->spawn;
    state->emissionRemainder += state->rate * gLineEmitterWeights[6] * gFrameTimeStep;
    if (state->emitCallback != -1) {
        if (state->emissionRemainder > 1.0f) {
            do {
                f32 remaining;

                placed_object_build_transform(matrix, state->source);
                // RULE-EXCEPTION: reuse, random holds each of the three draws; a separate local per draw scores 215 (frame 0x118), multiplying the call directly 20 (mul.s operand order)
                random = random_fraction();
                remaining = gLineEmitterWeights[6] * random;
                for (index = 0; gLineEmitterWeights[index] < remaining; index++) {
                    remaining -= gLineEmitterWeights[index];
                }
                random = random_fraction();
                segment = &gLineEmitterObjectPoints[index];
                x = ((segment[1].x - segment->x) * random) + segment->x;
                y = ((segment[1].y - segment->y) * random) + segment->y;
                z = ((segment[1].z - segment->z) * random) + segment->z;
                matrix_transform_point(matrix, x, y, z, &position.x, &position.y, &position.z);
                matrix_transform_point(matrix, segment->x, segment->y, segment->z,
                    &first.x, &first.y, &first.z);
                matrix_transform_point(matrix, segment[1].x, segment[1].y, segment[1].z,
                    &second.x, &second.y, &second.z);
                matrix_transform_point(matrix, gLineEmitterObjectCorners[index].x,
                                       gLineEmitterObjectCorners[index].y, gLineEmitterObjectCorners[index].z,
                    &third.x, &third.y, &third.z);
                random = random_fraction();
                direction.x = (((third.x - second.x) * random) + second.x) - first.x;
                direction.y = (((third.y - second.y) * random) + second.y) - first.y;
                direction.z = (((third.z - second.z) * random) + second.z) - first.z;
                vector_normalize(&direction, &direction, NULL, NULL);
                gLineEmitterEmitCallbacks[state->emitCallback](effect, &position, &first, &second, &third, &direction);
                state->emissionRemainder -= 1.0f;
            } while (state->emissionRemainder > 1.0f);
        }
    } else if (state->emissionRemainder > 1.0f) {
        do {
            state->emissionRemainder -= 1.0f;
        } while (state->emissionRemainder > 1.0f);
    }
    callback = state->postCallback;
    if (callback != -1) {
        gLineEmitterPostCallbacks[callback](effect);
    }
}

typedef struct TwinSmokeState {
    Actor *source;
    u8 actorKey;
    u8 unk_5[3];
    f32 emissionRemainder;
    f32 rateBase;
    f32 rateRange;
    s32 unk_14;
} TwinSmokeState;

void *actor_twin_smoke_create(Actor *actor, s16 initialTimer, u8 eventKey, s32 group) {
    TimedEffect *effect;
    struct {
        void *source;
        u8 actorKey;
        u8 unk_5[3];
        f32 emissionRemainder;
        f32 rateBase;
        f32 rateRange;
    } locals;

    if (actor == 0) {
        return 0;
    }
    locals.source = actor;
    locals.actorKey = actor->unique_id;
    locals.emissionRemainder = 0.0f;
    locals.rateBase = 0.20400001f;
    locals.rateRange = 0.822f;
    effect = timer_callback_object_create(initialTimer, -1, 0x1C, -1, 1, 0x1C, 0x14, eventKey, group);
    if (effect != 0) {
        memcpy(effect + 1, &locals.source, 0x14);
    }
    return effect;
}

void actor_twin_smoke_update(TimedEffect *effect) {
    TwinSmokeState *state;
    Actor *source;
    Vec3f origins[2];
    Vec3f directions[2];
    s32 transform;
    SpriteEffectParams spawn;
    f32 damping;
    u8 index;
    f32 speed;
    SpriteEffect *created;
    SpriteEffectParams *packet;

    state = (TwinSmokeState *)(effect + 1);
    source = state->source;
    if (source->interaction_state == 0 || source->unique_id != state->actorKey) {
        effect->timer = -1;
        return;
    }
    state->emissionRemainder += (state->rateBase + random_fraction() * state->rateRange) * gFrameTimeStep;
    if (state->emissionRemainder > 1.0f && source->jointMatrices != NULL) {
        transform = (s32)&source->jointMatrices[9];
        matrix_transform_offset(&gTwinSmokeOrigin0.x, &origins[0].x, transform);
        matrix_transform_offset(&gTwinSmokeOrigin1.x, &origins[1].x, transform);
        matrix_transform_offset(&gTwinSmokeTarget0.x, &directions[0].x, transform);
        matrix_transform_offset(&gTwinSmokeTarget1.x, &directions[1].x, transform);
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
        damping = 0.910801f;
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
            created = sprite_effect_create(packet, 1, 4, effect->eventKey, effect->link.group);
            if (created != NULL) {
                memcpy(created + 1, &damping, 4);
            }
            state->emissionRemainder -= 1.0f;
        } while (state->emissionRemainder > 1.0f);
    } else {
        while (state->emissionRemainder > 1.0f) {
            state->emissionRemainder -= 1.0f;
        }
    }
}

/*
 * This unit's .data section, 0x80088C60-0x80088C6C plus end-of-object padding
 * to 0x80088C70 (partial: the records from 0x80088C70 stay outside).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void (*gLineEmitterPostCallbacks[])(void *) = { NULL };
void (*gLineEmitterEmitCallbacks[])(void *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, Vec3f *) = {
    (void (*)(void *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, Vec3f *))line_emitter_emit_sprites,
    (void (*)(void *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, Vec3f *))line_emitter_emit_models,
};
