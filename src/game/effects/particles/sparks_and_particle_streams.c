#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/particles/sparks_and_particle_streams.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_beta_groups.md
 */

void effect_preset_noop(f32, f32, f32, f32, f32, s32, s32, s32,
                   s32, s32, f32, s32, s32, s32, s32, s32,
                   s32, f32, s32, s32, s32, s32, s32, s32,
                   s32, s32, s32, s32);

void effect_forward_fixed_preset(f32 arg0, f32 arg1, f32 arg2, u8 arg3, s32 arg4) {
    effect_preset_noop(
        arg0, arg1, arg2, 163.0f, 2.019f, 0xA0, 0x4B, 0x41F, 0x4F6,
        1, 2.019f, 0x87, 0x44, 0x41F, 0x4F6, 2, 1, 2.019f, 0x46,
        0x42, 0x41F, 0x4F6, 7, 0x41, 4, 1, arg3, arg4);
}

void effect_forward_fixed_preset_copy(f32 arg0, f32 arg1, f32 arg2, u8 arg3, s32 arg4) {
    effect_preset_noop(
        arg0, arg1, arg2, 163.0f, 2.019f, 0xA0, 0x4B, 0x41F, 0x4F6,
        1, 2.019f, 0x87, 0x44, 0x41F, 0x4F6, 2, 1, 2.019f, 0x46,
        0x42, 0x41F, 0x4F6, 7, 0x41, 4, 1, arg3, arg4);
}

/* Inferred: effect_forward_scaled_preset takes its two scale words at 0x88($sp) and 0x8C($sp). They are read through an
 * address, but no caller is known that shows a struct argument; two f32 parameters read through a pointer to
 * the first give the same code. */
typedef struct EffectPresetScale {
    f32 axis[2]; /* 0: horizontal, 1: vertical */
} EffectPresetScale;

void effect_forward_scaled_preset(f32 arg0, f32 arg1, f32 arg2, s16 arg3, EffectPresetScale scale, u8 arg6, s32 arg7) {
    s32 interval;
    s16 bounded;
    s32 height;
    s32 depth;
    s32 speed;
    s32 range;
    f32 scaleX;
    f32 scaleY;
    f32 innerScaleX;
    f32 innerScaleY;

    bounded = arg3 - 0x20;
    interval = bounded;
    if (interval <= 0) {
        bounded = 1;
    }
    scaleX = scale.axis[0];
    scaleY = scale.axis[1];
    // RULE-EXCEPTION: duplicate scale copies (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM loads each scale
    // word once (0x151A1058, 0x151A1064) and shows no second read. With a second read of each, the compiler keeps the
    // four truncated values in $t0-$t3 (mfc1 at 0x151A10B0, 0x151A10BC, 0x151A10EC, 0x151A10F8) apart from their s16
    // forms, as the ROM does; without it 8512. The ROM does not show how the copies were used: unused copies and
    // another split of the uses also score 0.
    innerScaleX = scale.axis[0];
    innerScaleY = scale.axis[1];
    // RULE-EXCEPTION: assignments inside the argument list (maintainer ruling 2026-12-22, MATCH-PENDING): later arguments
    // of the same call read height, depth, speed and range without sequencing those reads after the assignments.
    // This is undefined behavior in C. IDO emits the assignments first.
    // The ROM computes the fourth argument, 250.0f * scaleX (0x151A1068), before these products (first at 0x151A1078);
    // with the four assigned before the call 3285.
    effect_preset_noop(
        arg0, arg1, arg2, 250.0f * scaleX,
        1.0f, (s16)(height = 70.0f * scaleY), (s16)(depth = 30.0f * scaleY),
        (s16)(speed = 1500.0f * scaleX), (s16)(range = 100.0f * scaleX), 0x12,
        1.0f, 90.0f * innerScaleY, 20.0f * innerScaleY, (s16)speed, (s16)range, bounded, 0x10,
        1.0f, (s16)height, (s16)depth, (s16)speed, (s16)range, 15.0f * innerScaleX, 10.0f * innerScaleX,
        0x12, interval + 0x10, arg6, arg7);
}

void effect_preset_noop(f32 arg0, f32 arg1, f32 arg2, f32 arg3,
                  f32 arg4, s32 arg5, s32 arg6, s32 arg7,
                  s32 arg8, s32 arg9, f32 arg10, s32 arg11,
                  s32 arg12, s32 arg13, s32 arg14, s32 arg15,
                  s32 arg16, f32 arg17, s32 arg18, s32 arg19,
                  s32 arg20, s32 arg21, s32 arg22, s32 arg23,
                  s32 arg24, s32 arg25, s32 arg26, s32 arg27) {
}
void *memcpy(void *, const void *, u32);
typedef struct { s16 rate; s16 base; s16 limit; } SparkRise;
typedef struct { s16 limit; s16 rate; } SparkFade;
typedef struct {
    SparkRise alphaIn;
    SparkRise scaleIn;
    SparkFade alphaOrColorOut;
    SparkFade scaleOrAlphaOut;
} SparkRamps;
f32 random_fraction(void);

typedef struct SparkSource {
    f32 x, y, z;
    f32 radius;
    f32 pending;
    f32 rate;
    s16 stepBase, stepRange;
    s16 scaleBase, scaleRange;
    s16 scaleStepBase, scaleStepRange;
} SparkSource;

typedef struct SparkEmitter {
    u8 unk_00;
    u8 group;
    u8 unk_02[0xA];
    u8 eventKey;
    u8 unk_0D[0x1B];
    SparkSource source;
} SparkEmitter;

typedef struct SparkParams {
    TextureSource *texture;
    s32 renderModes;
    u8 unk_08[4];
    s16 frame, step;
    s16 position[3];
    s16 vx, vz;
    u8 unk_1A[2];
    s8 fractions[3];
    s8 callback;
    s16 vy, gravity, scaleX, scaleY;
    s16 lifetime;
    s8 fade;
    u8 unk_2B;
    u8 red, green, blue;
    s8 alpha, env0, env1, env2;
    u8 unk_33;
    u16 flags;
    u8 unk_36[2];
} SparkParams;

typedef struct FallingSpark {
    SparkRamps ramp;
    s16 growBelow;
    s16 scaleStep;
    s16 gravityBelow;
    s16 gravity;
} FallingSpark;

typedef struct OutwardSpark {
    SparkRise alphaIn;
    SparkRise scaleIn;
    s16 moveUntil;
    s16 velocity[3];
    s16 velocityFractions[3];
    SparkFade alphaOut;
    SparkFade scaleOut;
} OutwardSpark;

typedef struct OutwardSparkParams {
    TextureSource *texture;
    s32 renderModes;
    u8 unk_08[4];
    s16 frame, step;
    s16 x, y, z;
    s16 vx, vz;
    u8 unk_1A[2];
    s8 fracX, fracZ, fracY;
    s8 callback;
    s16 vy, gravity, scaleX, scaleY;
    s16 lifetime;
    s8 fade;
    u8 unk_2B;
    u8 red, green, blue;
    s8 alpha, env0, env1, env2;
    u8 unk_33;
    u16 flags;
    u8 unk_36[2];
} OutwardSparkParams;

void spark_emit_outward(SparkEmitter *emitter) {
    SparkSource *src;
    OutwardSparkParams emit;
    OutwardSpark motion;
    u8 yaw;
    u8 pitch;
    f32 yawSin, yawCos, pitchSin, pitchCos;
    f32 radius;
    f32 x, z, y;
    s16 peakScale;
    f32 inverseSteps;
    u8 *result;

    emitter->source.pending += emitter->source.rate * gFrameTimeStep;
    src = &emitter->source;
    if (emitter->source.pending > 1.0f) {
        emit.red = 0xFF;
        emit.green = 0xFF;
        emit.blue = 0xFF;
        emit.env0 = 0;
        emit.env1 = 0;
        emit.env2 = 0;
        emit.callback = 0x10;
        emit.flags = 0x120;
        emit.renderModes = 0xC0001;
        emit.frame = 0;
        emit.texture = &gTextureSources[39];
        emit.vx = 0;
        emit.vy = 0;
        emit.vz = 0;
        emit.gravity = 0;
        emit.fade = 0;
        emit.alpha = 0;
        emit.scaleY = 0x7D0;
        emit.scaleX = 0x7D0;
        do {
            f32 dx, dy, dz;
            yaw = random_u32() & 0xFF;
            pitch = random_u32() & 0xFF;
            yawSin = effect_cos_byte(yaw - 0x40);
            yawCos = effect_cos_byte(yaw);
            pitchSin = effect_cos_byte(pitch - 0x40);
            pitchCos = effect_cos_byte(pitch);
            radius = random_fraction() * src->radius;
            x = src->x + radius * pitchCos * yawSin;
            y = src->y - radius * pitchSin;
            z = src->z + radius * pitchCos * yawCos;
            if (random_u32() & 1) {
                emit.flags |= 4;
            }
            if (random_u32() & 1) {
                emit.flags |= 8;
            }
            emit.step = random_u32() % (src->stepRange + 1) + src->stepBase;
            peakScale = random_u32() % (src->scaleRange + 1) + src->scaleBase;
            emit.lifetime = gTextureSources[39].frames * (0x100 / emit.step);
            motion.alphaIn.base = emit.lifetime;
            motion.scaleIn.base = emit.lifetime;
            motion.scaleIn.limit = motion.scaleIn.base >> 1;
            motion.alphaIn.limit = motion.alphaIn.base - (motion.alphaIn.base >> 2);
            motion.alphaIn.rate = 0xFF / (motion.alphaIn.base - motion.alphaIn.limit);
            motion.scaleIn.rate = peakScale / (motion.scaleIn.base - motion.scaleIn.limit);
            motion.alphaOut.limit = emit.lifetime >> 2;
            motion.alphaOut.rate = 0xFF / motion.alphaOut.limit;
            motion.scaleOut.limit = emit.lifetime >> 1;
            motion.scaleOut.rate = peakScale / motion.scaleOut.limit;
            emit.x = src->x;
            emit.y = src->y;
            emit.z = src->z;
            emit.fracX = (s32)(src->x * 256.0f) & 0xFF;
            emit.fracY = (s32)(src->y * 256.0f) & 0xFF;
            emit.fracZ = (s32)(src->z * 256.0f) & 0xFF;
            motion.moveUntil = motion.scaleOut.limit;
            inverseSteps = 1.0f / motion.scaleOut.limit;
            dx = (x - src->x) * inverseSteps;
            dy = (y - src->y) * inverseSteps;
            dz = (z - src->z) * inverseSteps;
            motion.velocity[0] = dx;
            motion.velocity[1] = dy;
            motion.velocity[2] = dz;
            motion.velocityFractions[0] = (s32)(dx * 256.0f) & 0xFF;
            motion.velocityFractions[1] = (s32)(dy * 256.0f) & 0xFF;
            motion.velocityFractions[2] = (s32)(dz * 256.0f) & 0xFF;
            result = moving_effect_create(&emit, 0, 0x22, -1, emitter->eventKey, emitter->group);
            if (result != NULL) {
                memcpy(result + 0x50, &motion, sizeof(motion));
            }
            src->pending -= 1.0f;
        } while (src->pending > 1.0f);
    }
}

void spark_update_outward(u8 *spark) {
    s16 growScale;
    s16 fadeScale;
    OutwardSpark *motion = (OutwardSpark *)((MovingEffect *)spark + 1);

    if (motion->alphaIn.limit < ((MovingEffect *)spark)->lifetime) {
        ((MovingEffect *)spark)->alpha =
        (motion->alphaIn.base - ((MovingEffect *)spark)->lifetime) * motion->alphaIn.rate;
    }
    if (motion->scaleIn.limit < ((MovingEffect *)spark)->lifetime) {
        growScale = (motion->scaleIn.base - ((MovingEffect *)spark)->lifetime) * motion->scaleIn.rate;
        ((MovingEffect *)spark)->scaleY = growScale;
        ((MovingEffect *)spark)->scaleX = growScale;
    }
    if (motion->moveUntil < ((MovingEffect *)spark)->lifetime) {
        s32 x;
        s32 y;
        s32 z;
        s32 vx;
        s32 velocity;

        x = ((MovingEffect *)spark)->x;
        x <<= 8;
        x |= ((MovingEffect *)spark)->fx;
        vx = motion->velocity[0];
        vx <<= 8;
        vx |= motion->velocityFractions[0];
        x += vx * gFrameTicks;
        ((MovingEffect *)spark)->x = x >> 8;
        ((MovingEffect *)spark)->fx = x & 0xFF;
        y = ((MovingEffect *)spark)->y;
        y <<= 8;
        y |= ((MovingEffect *)spark)->fy;
        velocity = motion->velocity[1];
        velocity <<= 8;
        velocity |= motion->velocityFractions[1];
        y += velocity * gFrameTicks;
        ((MovingEffect *)spark)->y = y >> 8;
        ((MovingEffect *)spark)->fy = y & 0xFF;
        z = ((MovingEffect *)spark)->z;
        z <<= 8;
        z |= ((MovingEffect *)spark)->fz;
        velocity = motion->velocity[2];
        velocity <<= 8;
        velocity |= motion->velocityFractions[2];
        z += velocity * gFrameTicks;
        ((MovingEffect *)spark)->z = z >> 8;
        ((MovingEffect *)spark)->fz = z & 0xFF;
    }
    if (((MovingEffect *)spark)->lifetime < motion->alphaOut.limit) {
        ((MovingEffect *)spark)->alpha = ((MovingEffect *)spark)->lifetime * motion->alphaOut.rate;
    }
    if (((MovingEffect *)spark)->lifetime < motion->scaleOut.limit) {
        fadeScale = ((MovingEffect *)spark)->lifetime * motion->scaleOut.rate;
        ((MovingEffect *)spark)->scaleY = fadeScale;
        ((MovingEffect *)spark)->scaleX = fadeScale;
    }
}

/* Settings copied on expiry to start a scattered or falling spark emitter. */
typedef struct SparkDelay {
    Vec3f position;
    f32 radius;
    f32 rate;
    s16 duration;           // of the emitter
    s16 stepBase, stepRange;
    s16 scaleBase, scaleRange;
    s16 scaleStepBase, scaleStepRange;   // only read by spark_start_falling_emitter
} SparkDelay;

void spark_start_scatter_emitter(TimedEffect *timer) {
    TimedEffect *result;
    struct {
        Vec3f position;
        f32 radius;
        f32 pending;
        f32 rate;
        s16 stepBase;
        s16 stepRange;
        s16 scaleBase;
        s16 scaleRange;
    } packet;
    SparkDelay *delay = (SparkDelay *)(timer + 1);

    packet.position = delay->position;
    packet.radius = delay->radius;
    packet.pending = 0.0f;
    packet.rate = delay->rate;
    packet.stepBase = delay->stepBase;
    packet.stepRange = delay->stepRange;
    packet.scaleBase = delay->scaleBase;
    packet.scaleRange = delay->scaleRange;
    result = timer_callback_object_create_without_draw_callback(delay->duration, -1, 3, 1, 0,
                           0x20, timer->eventKey,
                           timer->link.group);
    if (result != 0) {
        memcpy(result + 1, &packet, 0x20);
    }
}
void spark_emit_scattered(SparkEmitter *emitter) {
    SparkSource *src;
    SparkParams emit;
    SparkRamps fade;
    u8 yaw;
    u8 pitch;
    s16 lifetime;
    f32 yawSin, yawCos, pitchSin, pitchCos;
    f32 x, y, z;
    s16 peakScale;
    u8 *result;

    emitter->source.pending += emitter->source.rate * gFrameTimeStep;
    src = &emitter->source;
    if (emitter->source.pending > 1.0f) {
        emit.red = 0xFF;
        emit.green = 0xFF;
        emit.blue = 0xFF;
        emit.env0 = 0;
        emit.env1 = 0;
        emit.env2 = 0;
        emit.callback = 0x11;
        emit.flags = 0x120;
        emit.renderModes = 0xC0001;
        emit.frame = 0;
        emit.texture = &gTextureSources[39];
        emit.vx = 0;
        emit.vy = 0;
        emit.vz = 0;
        emit.gravity = 0;
        emit.fade = 0;
        emit.alpha = 0;
        emit.scaleX = emit.scaleY = 0x7D0;
        do {
            f32 radius;
            yaw = random_u32() & 0xFF;
            pitch = random_u32() & 0xFF;
            yawSin = effect_cos_byte(yaw - 0x40);
            yawCos = effect_cos_byte(yaw);
            pitchSin = effect_cos_byte(pitch - 0x40);
            pitchCos = effect_cos_byte(pitch);
            radius = random_fraction() * src->radius;
            x = src->x + radius * pitchCos * yawSin;
            y = src->y - radius * pitchSin;
            z = src->z + radius * pitchCos * yawCos;
            if (random_u32() & 1) {
                emit.flags |= 4;
            }
            if (random_u32() & 1) {
                emit.flags |= 8;
            }
            emit.step = random_u32() % (src->stepRange + 1) + src->stepBase;
            peakScale = random_u32() % (src->scaleRange + 1) + src->scaleBase;
            emit.lifetime = gTextureSources[39].frames * (0x100 / emit.step);
            lifetime = emit.lifetime;
            fade.alphaIn.base = lifetime;
            fade.alphaIn.limit = lifetime - (lifetime >> 2);
            fade.scaleIn.base = lifetime;
            fade.alphaIn.rate = 0xFF / (lifetime - fade.alphaIn.limit);
            fade.scaleIn.limit = lifetime >> 1;
            fade.scaleIn.rate = peakScale / (lifetime - fade.scaleIn.limit);
            fade.alphaOrColorOut.limit = lifetime >> 2;
            fade.alphaOrColorOut.rate = 0xFF / (s16)(lifetime >> 2);
            fade.scaleOrAlphaOut.limit = lifetime >> 1;
            fade.scaleOrAlphaOut.rate = peakScale / (s16)(lifetime >> 1);
            emit.position[0] = x;
            emit.position[1] = y;
            emit.position[2] = z;
            emit.fractions[0] = (s32)(x * 256.0f) & 0xFF;
            emit.fractions[2] = (s32)(y * 256.0f) & 0xFF;
            emit.fractions[1] = (s32)(z * 256.0f) & 0xFF;
            result = moving_effect_create(&emit, 0, 0x14, -1, emitter->eventKey, emitter->group);
            if (result != NULL) {
                memcpy(result + 0x50, &fade, sizeof(fade));
            }
            src->pending -= 1.0f;
        } while (src->pending > 1.0f);
    }
}
void spark_update_scattered(u8 *spark) {
    s16 lifetime;
    SparkRamps *ramps;

    ramps = (SparkRamps *)((MovingEffect *)spark + 1);
    lifetime = ((MovingEffect *)spark)->lifetime;

    if (ramps->alphaIn.limit < lifetime) {
        ((MovingEffect *)spark)->alpha = (ramps->alphaIn.base - lifetime) * ramps->alphaIn.rate;
    }
    if (ramps->scaleIn.limit < lifetime) {
        ((MovingEffect *)spark)->scaleX = ((MovingEffect *)spark)->scaleY =
        (ramps->scaleIn.base - lifetime) * ramps->scaleIn.rate;
    }
    if (lifetime < ramps->alphaOrColorOut.limit) {
        ((MovingEffect *)spark)->alpha = lifetime * ramps->alphaOrColorOut.rate;
    }
    if (lifetime < ramps->scaleOrAlphaOut.limit) {
        ((MovingEffect *)spark)->scaleX = ((MovingEffect *)spark)->scaleY = lifetime * ramps->scaleOrAlphaOut.rate;
    }
}
typedef struct SparkPosition {
    s32 words[3];
} SparkPosition;

typedef union FallingSparkParams {
    struct {
        SparkPosition position;
        f32 radius;
        f32 pending;
        f32 rate;
        s16 ranges[6];
    } fields;
    f64 align;
} FallingSparkParams;

void spark_start_falling_emitter(TimedEffect *timer) {
    FallingSparkParams params;
    TimedEffect *result;
    SparkDelay *delay = (SparkDelay *)(timer + 1);

    params.fields.position = *(SparkPosition *)&delay->position;
    params.fields.radius = delay->radius;
    params.fields.pending = 0.0f;
    params.fields.rate = delay->rate;
    params.fields.ranges[0] = delay->stepBase;
    params.fields.ranges[1] = delay->stepRange;
    params.fields.ranges[2] = delay->scaleBase;
    params.fields.ranges[3] = delay->scaleRange;
    params.fields.ranges[4] = delay->scaleStepBase;
    params.fields.ranges[5] = delay->scaleStepRange;
    result = timer_callback_object_create_without_draw_callback(delay->duration, -1, 4, 1, 0, 0x24,
                           timer->eventKey, timer->link.group);
    if (result != 0) {
        memcpy(result + 1, &params, 0x24);
    }
}

void spark_emit_falling(SparkEmitter *emitter) {
    SparkSource *src;
    SparkParams emit;
    FallingSpark fade;
    u8 yaw;
    u8 pitch;
    f32 yawSin, yawCos, pitchSin, pitchCos;
    f32 x, y, z;
    s16 peakScale;
    s16 halfLife;
    u8 *result;

    emitter->source.pending += emitter->source.rate * gFrameTimeStep;
    src = &emitter->source;
    if (emitter->source.pending > 1.0f) {
        emit.red = 5;
        emit.green = 0;
        emit.blue = 0;
        emit.env0 = 0;
        emit.env1 = 0;
        emit.env2 = 0;
        emit.callback = 0x12;
        emit.flags = 0x120;
        emit.renderModes = 0xC0001;
        emit.frame = 0;
        emit.texture = &gTextureSources[39];
        emit.vx = 0;
        emit.vy = 0;
        emit.vz = 0;
        emit.gravity = 0;
        emit.fade = 0;
        emit.alpha = 0;
        emit.scaleY = 0x7D0;
        emit.scaleX = 0x7D0;
        do {
            f32 radius;
            yaw = random_u32() & 0xFF;
            pitch = random_u32() & 0xFF;
            yawSin = effect_cos_byte(yaw - 0x40);
            yawCos = effect_cos_byte(yaw);
            pitchSin = effect_cos_byte(pitch - 0x40);
            pitchCos = effect_cos_byte(pitch);
            radius = random_fraction() * src->radius;
            x = src->x + radius * pitchCos * yawSin;
            y = src->y - radius * pitchSin;
            z = src->z + radius * pitchCos * yawCos;
            if (random_u32() & 1) {
                emit.flags |= 4;
            }
            if (random_u32() & 1) {
                emit.flags |= 8;
            }
            emit.step = random_u32() % (src->stepRange + 1) + src->stepBase;
            peakScale = random_u32() % (src->scaleRange + 1) + src->scaleBase;
            emit.lifetime = gTextureSources[39].frames * (0x100 / emit.step);
            fade.ramp.alphaIn.base = emit.lifetime;
            fade.ramp.alphaIn.limit = emit.lifetime - (emit.lifetime >> 2);
            fade.ramp.scaleIn.base = emit.lifetime;
            fade.ramp.alphaIn.rate = 0xFF / (emit.lifetime - fade.ramp.alphaIn.limit);
            halfLife = emit.lifetime >> 1;
            fade.ramp.scaleIn.limit = halfLife;
            fade.ramp.scaleIn.rate = peakScale / (emit.lifetime - halfLife);
            fade.ramp.alphaOrColorOut.limit = emit.lifetime >> 1;
            fade.ramp.alphaOrColorOut.rate = 0xFF / (emit.lifetime >> 1);
            fade.ramp.scaleOrAlphaOut.limit = emit.lifetime >> 2;
            fade.ramp.scaleOrAlphaOut.rate = 0xFF / (emit.lifetime >> 2);
            fade.growBelow = emit.lifetime >> 1;
            fade.scaleStep = random_u32() % (src->scaleStepRange + 1) + src->scaleStepBase;
            fade.gravityBelow = emit.lifetime >> 1;
            fade.gravity = random_u32() % 81 + 0x50;
            emit.position[0] = x;
            emit.position[1] = y;
            emit.position[2] = z;
            emit.fractions[0] = (s32)(x * 256.0f) & 0xFF;
            emit.fractions[2] = (s32)(y * 256.0f) & 0xFF;
            emit.fractions[1] = (s32)(z * 256.0f) & 0xFF;
            result = moving_effect_create(&emit, 0, 0x1C, -1, emitter->eventKey, emitter->group);
            if (result != NULL) {
                memcpy(result + 0x50, &fade, sizeof(fade));
            }
            src->pending -= 1.0f;
        } while (src->pending > 1.0f);
    }
}

void spark_begin_fall(u8 *spark) {
    s16 scale;
    u8 grey;
    FallingSpark *fade = (FallingSpark *)((MovingEffect *)spark + 1);

    if (fade->ramp.alphaIn.limit < ((MovingEffect *)spark)->lifetime) {
        ((MovingEffect *)spark)->alpha =
        (fade->ramp.alphaIn.base - ((MovingEffect *)spark)->lifetime) * fade->ramp.alphaIn.rate;
    }
    if (fade->ramp.scaleIn.limit < ((MovingEffect *)spark)->lifetime) {
        scale = (fade->ramp.scaleIn.base - ((MovingEffect *)spark)->lifetime) * fade->ramp.scaleIn.rate;
        ((MovingEffect *)spark)->scaleY = scale;
        ((MovingEffect *)spark)->scaleX = scale;
    }
    if (((MovingEffect *)spark)->lifetime < fade->ramp.scaleOrAlphaOut.limit) {
        ((MovingEffect *)spark)->alpha = ((MovingEffect *)spark)->lifetime * fade->ramp.scaleOrAlphaOut.rate;
    }
    if (((MovingEffect *)spark)->lifetime < fade->growBelow) {
        s16 scaleChange = fade->scaleStep * gFrameTicks;

        ((MovingEffect *)spark)->scaleX += scaleChange;
        ((MovingEffect *)spark)->scaleY += scaleChange;
    }
    if (((MovingEffect *)spark)->lifetime < fade->ramp.alphaOrColorOut.limit) {
        ((MovingEffect *)spark)->callback = 0x13;
        ((MovingEffect *)spark)->flags |= 0x101;
        grey = ((MovingEffect *)spark)->lifetime * fade->ramp.alphaOrColorOut.rate;
        ((MovingEffect *)spark)->unk_14 = 0x520003;
        ((MovingEffect *)spark)->env2 = grey;
        ((MovingEffect *)spark)->env1 = grey;
        ((MovingEffect *)spark)->env0 = grey;
    }
    if (((MovingEffect *)spark)->lifetime < fade->gravityBelow) {
        ((MovingEffect *)spark)->gravity = fade->gravity;
        fade->gravityBelow = -0x270F;
    }
}

void spark_update_fall(u8 *spark) {
    s16 scale;
    u8 grey;
    FallingSpark *fade = (FallingSpark *)((MovingEffect *)spark + 1);

    if (fade->ramp.alphaIn.limit < ((MovingEffect *)spark)->lifetime) {
        ((MovingEffect *)spark)->alpha =
        (fade->ramp.alphaIn.base - ((MovingEffect *)spark)->lifetime) * fade->ramp.alphaIn.rate;
    }
    if (fade->ramp.scaleIn.limit < ((MovingEffect *)spark)->lifetime) {
        scale = (fade->ramp.scaleIn.base - ((MovingEffect *)spark)->lifetime) * fade->ramp.scaleIn.rate;
        ((MovingEffect *)spark)->scaleY = scale;
        ((MovingEffect *)spark)->scaleX = scale;
    }
    if (((MovingEffect *)spark)->lifetime < fade->ramp.scaleOrAlphaOut.limit) {
        ((MovingEffect *)spark)->alpha = ((MovingEffect *)spark)->lifetime * fade->ramp.scaleOrAlphaOut.rate;
    }
    if (((MovingEffect *)spark)->lifetime < fade->growBelow) {
        s16 scaleChange = fade->scaleStep * gFrameTicks;

        ((MovingEffect *)spark)->scaleX += scaleChange;
        ((MovingEffect *)spark)->scaleY += scaleChange;
    }
    if (((MovingEffect *)spark)->lifetime < fade->gravityBelow) {
        ((MovingEffect *)spark)->gravity = fade->gravity;
        fade->gravityBelow = -0x270F;
    }
    grey = ((MovingEffect *)spark)->lifetime * fade->ramp.alphaOrColorOut.rate;
    ((MovingEffect *)spark)->env2 = grey;
    ((MovingEffect *)spark)->env1 = grey;
    ((MovingEffect *)spark)->env0 = grey;
}
typedef struct StreamSpriteParams {
    s32 geometrySet;
    s32 geometryClear;
    s16 modes;
    s16 duration;
    s32 frame;
    s32 frameSpeed;
    u8 color0[4];
    u8 color1[4];
    u8 intensity;
    u8 texture;
    s16 fadeSteps;
    s16 fadeRate;
    s16 unk_22;
    f32 unk_24;
    f32 halfWidth;
    f32 halfHeight;
    Vec3f position;
    Vec3f offset;
    Vec3f velocity;
    f32 gravity;
    s32 flags;
    u8 visibility[4];
    u8 unk_60;
    u8 unk_61;
    u8 updateCallback;
    s8 expiredCallback;
    s8 drawCallback;
    u8 callbackSet;
    u8 unk_66[0xA];
} StreamSpriteParams;

typedef struct StreamSpriteTrack {
    s16 intensitySteps;
    s16 intensityRate;
    s16 burstTimer;
    s8 burstIndex;
} StreamSpriteTrack;

/* What particle_stream_create_sprite puts after the SpriteEffect. */
typedef struct StreamSpritePayload {
    f32 damping;
    u8 unk_04[4];
    StreamSpriteTrack track;
} StreamSpritePayload;

typedef struct StreamSpriteMotion {
    f32 damping;
    StreamSpriteTrack track;
} StreamSpriteMotion;

void *sprite_effect_create(void *, u8, s32, u8, s32);

s32 particle_stream_create_sprite(Vec3f *position, Vec3f *scatter, Vec3f *initialVelocity, f32 damping,
                  f32 gravity, f32 size, s16 duration, u8 alpha, s16 fadeSteps,
                  s16 intensitySteps, s16 burstTimer, s8 burstIndex, u8 red,
                  u8 green, u8 blue, u8 eventKey, s32 group) {
    StreamSpriteMotion motion;
    u8 *result;
    StreamSpriteParams packet;

    if (fadeSteps <= 0) {
        fadeSteps = 1;
    }
    if (intensitySteps <= 0) {
        intensitySteps = 1;
    }
    motion.damping = damping;
    motion.track.intensitySteps = intensitySteps;
    motion.track.intensityRate = 0xFF / intensitySteps;
    packet.fadeSteps = fadeSteps;
    packet.fadeRate = 0xFF / fadeSteps;
    motion.track.burstTimer = burstTimer;
    motion.track.burstIndex = burstIndex;
    packet.texture = 0x27;
    packet.modes = 0x5203;
    packet.geometrySet = 0x200005;
    packet.geometryClear = 0;
    packet.duration = duration;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.color0[0] = red;
    packet.color0[1] = green;
    packet.color0[2] = blue;
    packet.color0[3] = 0xFF;
    packet.color1[0] = 0xFF;
    packet.color1[1] = 0xFF;
    packet.color1[2] = 0xFF;
    packet.color1[3] = alpha;
    packet.intensity = 0xFF;
    packet.halfWidth = packet.halfHeight = size;
    packet.position = *position;
    packet.offset = *scatter;
    packet.velocity = *initialVelocity;
    packet.unk_22 = 1;
    packet.gravity = gravity;
    packet.unk_24 = 1.0f;
    packet.flags = ((random_u32() & 1) ? 0x40 : 0) |
                     (((random_u32() & 1) ? 0x80 : 0) | 7) |
                     0x200 | 0x1000 | 0x4000 | 0x8000 | 0x800000;
    packet.unk_60 = 7;
    packet.unk_61 = 2;
    packet.updateCallback = 0x11;
    packet.expiredCallback = -1;
    packet.drawCallback = -1;
    packet.callbackSet = 2;
    result = sprite_effect_create(&packet, 1, 0x10, eventKey, group);
    if (result != NULL) {
        /* The ROM copies 8 bytes from the damping field, overlapping the track copy. */
        memcpy(result + 0xA8, &motion, 8);
        memcpy(result + 0xB0, &motion.track, sizeof(motion.track));
    }
    return 0;
}
s32 sprite_effect_damp(SpriteEffect *, s32);

void particle_stream_update_sprite(SpriteEffect *sprite, s32 arg1) {
    StreamSpriteTrack *track;

    track = &((StreamSpritePayload *)(sprite + 1))->track;
    if (sprite->timer < track->intensitySteps) {
        sprite->intensity = sprite->timer * track->intensityRate;
    }
    if (gMultiplayer == 0 && track->burstTimer != -1 && track->burstIndex != -1 &&
        track->burstTimer >= sprite->timer) {
        gParticleStreamBurstCallbacks[track->burstIndex](sprite);
        track->burstTimer = -1;
    }
    sprite_effect_damp(sprite, arg1);
}
void particle_stream_emit(Vec3f *, Vec3f *, s16, s16, f32, f32, f32, s32,
    f32, f32, f32, f32, s16, s16, s16, s16, s16, s16, s8, u8, s32, u8);
void particle_stream_emit_by_angles(Vec3f *position, s16 yaw, s16 pitch, f32 initialSpeed, f32 startSize,
                                    f32 growth, s32 count,
    f32 scatterRadius, f32 damping, f32 gravityBase, f32 gravityRange, s16 lifeBase, s16 lifeRange, s16 alphaBase,
    s16 alphaRange, s16 fadeSteps, s16 intensitySteps, s8 burstIndex, u8 eventKey, s32 group) {
    particle_stream_emit(position, NULL, yaw, pitch, initialSpeed, startSize, growth, count,
        scatterRadius, damping, gravityBase, gravityRange, lifeBase, lifeRange, alphaBase,
        alphaRange, fadeSteps, intensitySteps, burstIndex, eventKey, group, 1);
}

void particle_stream_emit_by_vector(Vec3f *position, Vec3f *initialVelocity, f32 startSize, f32 growth, s32 count,
    f32 scatterRadius, f32 damping, f32 gravityBase, f32 gravityRange, s16 lifeBase, s16 lifeRange,
    s16 alphaBase, s16 alphaRange, s16 fadeSteps, s16 intensitySteps, s8 burstIndex, u8 eventKey,
    s32 group) {
    particle_stream_emit(position, initialVelocity, 0, 0, 0.0f, startSize, growth, count,
        scatterRadius, damping, gravityBase, gravityRange, lifeBase, lifeRange, alphaBase, alphaRange, fadeSteps,
        intensitySteps, burstIndex, eventKey, group, 0);
}
/* One event-function type for the emitter callbacks: particle_stream_emit calls
   either through a single jalr with A1/A2 halfwords and A3 float bits. */
typedef void (*ParticleStreamVelocity)(Vec3f *, s16, s16, f32, f32, Vec3f *);

void particle_stream_scale_velocity(Vec3f *initialVelocity, s16 arg1, s16 arg2, f32 arg3, f32 fraction,
                                    Vec3f *velocity) {
    f32 scale;

    scale = 1.0f - fraction;
    velocity->x = initialVelocity->x * scale;
    velocity->y = initialVelocity->y * scale;
    velocity->z = initialVelocity->z * scale;
}
/* Call context: math_spherical_to_vector: unique active project prototype */
void math_spherical_to_vector(s16, s16, f32, void *);

void particle_stream_velocity_from_angles(Vec3f *arg0, s16 yaw, s16 pitch, f32 initialSpeed, f32 fraction,
                                          Vec3f *velocity) {
    math_spherical_to_vector(yaw, pitch, (1.0f - fraction) * initialSpeed, velocity);
}
typedef struct ParticleStreamColors {
    u8 rgb[4][3];
} ParticleStreamColors;

extern ParticleStreamColors gParticleStreamColors;

void particle_stream_emit(Vec3f *position, Vec3f *initialVelocity, s16 yaw, s16 pitch, f32 initialSpeed,
    f32 startSize, f32 growth, s32 count, f32 scatterRadius, f32 damping, f32 gravityBase, f32 gravityRange,
    s16 lifeBase, s16 lifeRange, s16 alphaBase, s16 alphaRange, s16 fadeSteps, s16 intensitySteps,
    s8 burstIndex, u8 eventKey, s32 group, u8 useAngles) {
    s16 extraLife;
    u32 randA;
    u32 randB;
    ParticleStreamVelocity getVelocity;
    Vec3f scatter;
    Vec3f velocity;
    s32 pick;
    ParticleStreamColors colors;
    f32 fraction;
    f32 step;
    f32 roll;

    if (useAngles == 0) {
        getVelocity = particle_stream_scale_velocity;
    } else {
        getVelocity = particle_stream_velocity_from_angles;
    }
    if (fadeSteps < intensitySteps) {
        extraLife = fadeSteps;
    } else {
        extraLife = intensitySteps;
    }
    fraction = 0.0f;
    step = 1.0f / count;
    while (count != 0) {
        s16 life;
        life = (random_u32() % (u32)(lifeRange + 1)) + lifeBase;
        randA = random_u32();
        randB = random_u32();
        roll = random_fraction();
        math_spherical_to_vector(randA & 0xFF, randB & 0xFF, roll * scatterRadius, &scatter);
        getVelocity(initialVelocity, yaw, pitch, initialSpeed, fraction, &velocity);
        colors = gParticleStreamColors;
        pick = random_u32() & 3;
        roll = random_fraction();
        randA = random_u32();
        if (random_fraction() < 0.0802f) {
            randB = 0x19;
        } else {
            randB = -1;
        }
        particle_stream_create_sprite(position, &scatter, &velocity, damping, (roll * gravityRange) + gravityBase,
            (growth * fraction) + startSize, life + extraLife, (randA % (u32)(alphaRange + 1)) + alphaBase,
            fadeSteps, intensitySteps, randB, burstIndex, colors.rgb[pick][0], colors.rgb[pick][1],
            colors.rgb[pick][2], eventKey, group);
        fraction += step;
        count--;
    }
}

typedef struct StreamBurstParams {
    s32 countBase;
    s32 countRange;
    Vec3f position;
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
    s32 capacityBase;
    s32 capacityRange;
    s16 lifeBase;
    s16 lifeRange;
    s16 trailFlags;
    u8 colorsAndModes[23];
    s32 geometrySet;
    s32 geometryClear;
    s16 duration;
    s16 period;
    s16 repeat;
    u8 unk_6A;
    f32 scale;
    s8 callbacks[4];
} StreamBurstParams;

typedef struct StreamBurstSprite {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[0x2B];
    f32 halfWidth;
    f32 halfHeight;
    Vec3f position;
    Vec3f offset;
    u8 unk_58[0x10];
    s32 flags;
} StreamBurstSprite;

void colored_trail_emit(void *, u8, s32, void *);

void particle_stream_burst_8_to_14(StreamBurstSprite *sprite) {
    StreamBurstParams descriptor;

    descriptor.countBase = 8;
    descriptor.countRange = 6;
    descriptor.position = sprite->position;
    if (sprite->flags & 0x1000) {
        descriptor.position.x += sprite->offset.x;
        descriptor.position.y += sprite->offset.y;
        descriptor.position.z += sprite->offset.z;
    }
    descriptor.sizeBase = (sprite->halfWidth + sprite->halfHeight) * 0.5f * 0.02f;
    descriptor.sizeRange = (sprite->halfWidth + sprite->halfHeight) * 0.5f * 0.035299998f;
    descriptor.spreadBase = -0.268f;
    descriptor.spreadRange = 0.0f;
    descriptor.speedBase = 8.0f;
    descriptor.speedRange = 10.0f;
    descriptor.yawBase = 0;
    descriptor.yawRange = 0xFF;
    descriptor.pitchBase = -0x40;
    descriptor.pitchRange = 0x56;
    descriptor.capacityBase = 3;
    descriptor.capacityRange = 1;
    descriptor.lifeBase = 0x11;
    descriptor.lifeRange = 0x12;
    descriptor.trailFlags = 1;
    descriptor.colorsAndModes[0] = 4;
    descriptor.colorsAndModes[1] = 2;
    descriptor.colorsAndModes[2] = 3;
    descriptor.colorsAndModes[3] = 0xFF;
    descriptor.colorsAndModes[4] = 0xC8;
    descriptor.colorsAndModes[5] = 0xC8;
    descriptor.colorsAndModes[6] = 0xFF;
    descriptor.colorsAndModes[7] = 0;
    descriptor.colorsAndModes[8] = 0x37;
    descriptor.colorsAndModes[9] = 0x37;
    descriptor.colorsAndModes[10] = 0;
    descriptor.colorsAndModes[11] = 0xFF;
    descriptor.colorsAndModes[12] = 0xFF;
    descriptor.colorsAndModes[13] = 0xFF;
    descriptor.colorsAndModes[14] = 0xFF;
    descriptor.colorsAndModes[15] = 0;
    descriptor.colorsAndModes[16] = 0;
    descriptor.colorsAndModes[17] = 0;
    descriptor.colorsAndModes[18] = 0;
    descriptor.colorsAndModes[19] = 0xFF;
    descriptor.colorsAndModes[20] = 0;
    descriptor.colorsAndModes[21] = 1;
    descriptor.colorsAndModes[22] = 0x24;
    descriptor.geometrySet = 0x200005;
    descriptor.geometryClear = 0x60600;
    descriptor.duration = 7;
    descriptor.period = 0x24;
    descriptor.repeat = 1;
    descriptor.unk_6A = 0;
    descriptor.scale = 1.0f;
    descriptor.callbacks[0] = -1;
    descriptor.callbacks[1] = 0;
    descriptor.callbacks[2] = -1;
    descriptor.callbacks[3] = -1;
    colored_trail_emit(&descriptor, (s32) sprite->eventKey, (s32) sprite->group, sprite);
}

/*
 * This unit's complete .data section, 0x8008F8E0-0x8008F8F4 plus end-of-object
 * padding to 0x8008F900: the callback table indexed by the state byte at 0xB6
 * and the four colours particle_stream_emit picks from.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void (*gParticleStreamBurstCallbacks[])(SpriteEffect *) = {
    (void (*)(SpriteEffect *))particle_stream_burst_8_to_14,
    (void (*)(SpriteEffect *))particle_stream_burst_10_to_25,
};
ParticleStreamColors gParticleStreamColors = {
    { { 0x00, 0x00, 0x00 }, { 0x59, 0x00, 0x00 }, { 0xFF, 0xFF, 0xFF }, { 0x80, 0x80, 0x80 } },
};
