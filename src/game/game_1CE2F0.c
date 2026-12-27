#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1CE2F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_beta_groups.md
 */

void func_151A11CC(f32, f32, f32, f32, f32, s32, s32, s32,
                   s32, s32, f32, s32, s32, s32, s32, s32,
                   s32, f32, s32, s32, s32, s32, s32, s32,
                   s32, s32, s32, s32);

void func_151A0E40(f32 arg0, f32 arg1, f32 arg2, u8 arg3, s32 arg4) {
    func_151A11CC(
        arg0, arg1, arg2, 163.0f, 2.019f, 0xA0, 0x4B, 0x41F, 0x4F6,
        1, 2.019f, 0x87, 0x44, 0x41F, 0x4F6, 2, 1, 2.019f, 0x46,
        0x42, 0x41F, 0x4F6, 7, 0x41, 4, 1, arg3, arg4);
}

void func_151A0F28(f32 arg0, f32 arg1, f32 arg2, u8 arg3, s32 arg4) {
    func_151A11CC(
        arg0, arg1, arg2, 163.0f, 2.019f, 0xA0, 0x4B, 0x41F, 0x4F6,
        1, 2.019f, 0x87, 0x44, 0x41F, 0x4F6, 2, 1, 2.019f, 0x46,
        0x42, 0x41F, 0x4F6, 7, 0x41, 4, 1, arg3, arg4);
}

/* Inferred: func_151A1010 takes its two scale words at 0x88($sp) and 0x8C($sp). They are read through an
 * address, but no caller is known that shows a struct argument; two f32 parameters read through a pointer to
 * the first give the same code. */
typedef struct Game1CE2F0Scale {
    f32 axis[2]; /* 0: horizontal, 1: vertical */
} Game1CE2F0Scale;

void func_151A1010(f32 arg0, f32 arg1, f32 arg2, s16 arg3, Game1CE2F0Scale scale, u8 arg6, s32 arg7) {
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
    func_151A11CC(
        arg0, arg1, arg2, 250.0f * scaleX,
        1.0f, (s16)(height = 70.0f * scaleY), (s16)(depth = 30.0f * scaleY),
        (s16)(speed = 1500.0f * scaleX), (s16)(range = 100.0f * scaleX), 0x12,
        1.0f, 90.0f * innerScaleY, 20.0f * innerScaleY, (s16)speed, (s16)range, bounded, 0x10,
        1.0f, (s16)height, (s16)depth, (s16)speed, (s16)range, 15.0f * innerScaleX, 10.0f * innerScaleX,
        0x12, interval + 0x10, arg6, arg7);
}

void func_151A11CC(f32 arg0, f32 arg1, f32 arg2, f32 arg3,
                  f32 arg4, s32 arg5, s32 arg6, s32 arg7,
                  s32 arg8, s32 arg9, f32 arg10, s32 arg11,
                  s32 arg12, s32 arg13, s32 arg14, s32 arg15,
                  s32 arg16, f32 arg17, s32 arg18, s32 arg19,
                  s32 arg20, s32 arg21, s32 arg22, s32 arg23,
                  s32 arg24, s32 arg25, s32 arg26, s32 arg27) {
}
void *memcpy(void *, const void *, u32);
typedef struct { s16 mul; s16 base; s16 lim; } Game1CE2F0Ramp3;
typedef struct { s16 lim; s16 mul; } Game1CE2F0Ramp2;
typedef struct { Game1CE2F0Ramp3 a; Game1CE2F0Ramp3 b; Game1CE2F0Ramp2 c; Game1CE2F0Ramp2 d; } Game1CE2F0RampSet;
f32 random_fraction(void);

typedef struct Game1CE2F0SparkSource {
    f32 x, y, z;
    f32 radius;
    f32 pending;
    f32 rate;
    s16 delayBase, delayRange;
    s16 lifeBase, lifeRange;
    s16 field20, field22;
} Game1CE2F0SparkSource;

typedef struct Game1CE2F0SparkOwner {
    u8 unk_00;
    u8 group;
    u8 unk_02[0xA];
    u8 mode;
    u8 unk_0D[0x1B];
    Game1CE2F0SparkSource source;
} Game1CE2F0SparkOwner;

typedef struct Game1CE2F0SparkEmit {
    TextureSource *data;
    s32 flags;
    u8 unk_08[4];
    s16 frame, step;
    s16 pos[3];
    s16 vx, vz;
    u8 unk_1A[2];
    s8 frac[3];
    s8 callback;
    s16 vy, gravity, scaleX, scaleY;
    s16 lifetime;
    s8 fade;
    u8 unk_2B;
    u8 red, green, blue;
    s8 alpha, env0, env1, env2;
    u8 unk_33;
    u16 flags34;
    u8 unk_36[2];
} Game1CE2F0SparkEmit;

typedef struct Game1CE2F0SparkFade {
    Game1CE2F0RampSet ramp;
    s16 unk_14;
    s16 unk_16;
    s16 unk_18;
    s16 gravity;
} Game1CE2F0SparkFade;

typedef struct Game1CE2F0SparkTrail {
    Game1CE2F0Ramp3 a;
    Game1CE2F0Ramp3 b;
    s16 steps;
    s16 velocity[3];
    s16 frac[3];
    Game1CE2F0Ramp2 c;
    Game1CE2F0Ramp2 d;
} Game1CE2F0SparkTrail;

typedef struct Game1CE2F0SparkTrailEmit {
    TextureSource *data;
    s32 flags;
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
    u16 flags34;
    u8 unk_36[2];
} Game1CE2F0SparkTrailEmit;

void func_151A11E4(Game1CE2F0SparkOwner *arg0) {
    Game1CE2F0SparkSource *src;
    Game1CE2F0SparkTrailEmit emit;
    Game1CE2F0SparkTrail motion;
    u8 a;
    u8 b;
    f32 cosA, sinA, cosB, sinB;
    f32 r;
    f32 x, z, y;
    s16 life;
    f32 inv;
    u8 *result;

    arg0->source.pending += arg0->source.rate * gFrameTimeStep;
    src = &arg0->source;
    if (arg0->source.pending > 1.0f) {
        emit.red = 0xFF;
        emit.green = 0xFF;
        emit.blue = 0xFF;
        emit.env0 = 0;
        emit.env1 = 0;
        emit.env2 = 0;
        emit.callback = 0x10;
        emit.flags34 = 0x120;
        emit.flags = 0xC0001;
        emit.frame = 0;
        emit.data = &gTextureSources[39];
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
            a = random_u32() & 0xFF;
            b = random_u32() & 0xFF;
            cosA = effect_cos_byte(a - 0x40);
            sinA = effect_cos_byte(a);
            cosB = effect_cos_byte(b - 0x40);
            sinB = effect_cos_byte(b);
            r = random_fraction() * src->radius;
            x = src->x + r * sinB * cosA;
            y = src->y - r * cosB;
            z = src->z + r * sinB * sinA;
            if (random_u32() & 1) {
                emit.flags34 |= 4;
            }
            if (random_u32() & 1) {
                emit.flags34 |= 8;
            }
            emit.step = random_u32() % (src->delayRange + 1) + src->delayBase;
            life = random_u32() % (src->lifeRange + 1) + src->lifeBase;
            emit.lifetime = gTextureSources[39].frames * (0x100 / emit.step);
            motion.a.base = emit.lifetime;
            motion.b.base = emit.lifetime;
            motion.b.lim = motion.b.base >> 1;
            motion.a.lim = motion.a.base - (motion.a.base >> 2);
            motion.a.mul = 0xFF / (motion.a.base - motion.a.lim);
            motion.b.mul = life / (motion.b.base - motion.b.lim);
            motion.c.lim = emit.lifetime >> 2;
            motion.c.mul = 0xFF / motion.c.lim;
            motion.d.lim = emit.lifetime >> 1;
            motion.d.mul = life / motion.d.lim;
            emit.x = src->x;
            emit.y = src->y;
            emit.z = src->z;
            emit.fracX = (s32)(src->x * 256.0f) & 0xFF;
            emit.fracY = (s32)(src->y * 256.0f) & 0xFF;
            emit.fracZ = (s32)(src->z * 256.0f) & 0xFF;
            motion.steps = motion.d.lim;
            inv = 1.0f / motion.d.lim;
            dx = (x - src->x) * inv;
            dy = (y - src->y) * inv;
            dz = (z - src->z) * inv;
            motion.velocity[0] = dx;
            motion.velocity[1] = dy;
            motion.velocity[2] = dz;
            motion.frac[0] = (s32)(dx * 256.0f) & 0xFF;
            motion.frac[1] = (s32)(dy * 256.0f) & 0xFF;
            motion.frac[2] = (s32)(dz * 256.0f) & 0xFF;
            result = moving_effect_create(&emit, 0, 0x22, -1, arg0->mode, arg0->group);
            if (result != NULL) {
                memcpy(result + 0x50, &motion, sizeof(motion));
            }
            src->pending -= 1.0f;
        } while (src->pending > 1.0f);
    }
}

void func_151A175C(u8 *arg0) {
    s16 temp_lo;
    s16 temp_lo_2;
    Game1CE2F0SparkTrail *temp_v0 = (Game1CE2F0SparkTrail *)((Game1944C0MovingEffect *)arg0 + 1);

    if (temp_v0->a.lim < ((Game1944C0MovingEffect *)arg0)->lifetime) {
        ((Game1944C0MovingEffect *)arg0)->alpha = (temp_v0->a.base - ((Game1944C0MovingEffect *)arg0)->lifetime) * temp_v0->a.mul;
    }
    if (temp_v0->b.lim < ((Game1944C0MovingEffect *)arg0)->lifetime) {
        temp_lo = (temp_v0->b.base - ((Game1944C0MovingEffect *)arg0)->lifetime) * temp_v0->b.mul;
        ((Game1944C0MovingEffect *)arg0)->scaleY = temp_lo;
        ((Game1944C0MovingEffect *)arg0)->scaleX = temp_lo;
    }
    if (temp_v0->steps < ((Game1944C0MovingEffect *)arg0)->lifetime) {
        s32 x;
        s32 y;
        s32 z;
        s32 vx;
        s32 v;

        x = ((Game1944C0MovingEffect *)arg0)->x;
        x <<= 8;
        x |= ((Game1944C0MovingEffect *)arg0)->fx;
        vx = temp_v0->velocity[0];
        vx <<= 8;
        vx |= temp_v0->frac[0];
        x += vx * gFrameTicks;
        ((Game1944C0MovingEffect *)arg0)->x = x >> 8;
        ((Game1944C0MovingEffect *)arg0)->fx = x & 0xFF;
        y = ((Game1944C0MovingEffect *)arg0)->y;
        y <<= 8;
        y |= ((Game1944C0MovingEffect *)arg0)->fy;
        v = temp_v0->velocity[1];
        v <<= 8;
        v |= temp_v0->frac[1];
        y += v * gFrameTicks;
        ((Game1944C0MovingEffect *)arg0)->y = y >> 8;
        ((Game1944C0MovingEffect *)arg0)->fy = y & 0xFF;
        z = ((Game1944C0MovingEffect *)arg0)->z;
        z <<= 8;
        z |= ((Game1944C0MovingEffect *)arg0)->fz;
        v = temp_v0->velocity[2];
        v <<= 8;
        v |= temp_v0->frac[2];
        z += v * gFrameTicks;
        ((Game1944C0MovingEffect *)arg0)->z = z >> 8;
        ((Game1944C0MovingEffect *)arg0)->fz = z & 0xFF;
    }
    if (((Game1944C0MovingEffect *)arg0)->lifetime < temp_v0->c.lim) {
        ((Game1944C0MovingEffect *)arg0)->alpha = ((Game1944C0MovingEffect *)arg0)->lifetime * temp_v0->c.mul;
    }
    if (((Game1944C0MovingEffect *)arg0)->lifetime < temp_v0->d.lim) {
        temp_lo_2 = ((Game1944C0MovingEffect *)arg0)->lifetime * temp_v0->d.mul;
        ((Game1944C0MovingEffect *)arg0)->scaleY = temp_lo_2;
        ((Game1944C0MovingEffect *)arg0)->scaleX = temp_lo_2;
    }
}

/* The payload of the timed effects whose end func_151A18DC and func_151A1EE8 handle: the settings of the emitter
 * (Game1CE2F0SparkSource) that starts then. */
typedef struct Game1CE2F0SparkDelay {
    Vec3f position;
    f32 radius;
    f32 rate;
    s16 duration;           // of the emitter
    s16 delayBase, delayRange;
    s16 lifeBase, lifeRange;
    s16 field16, field18;   // only read by func_151A1EE8
} Game1CE2F0SparkDelay;

void func_151A18DC(TimedEffect *arg0) {
    TimedEffect *result;
    struct {
        Vec3f header;
        f32 value40;
        f32 value44;
        f32 value48;
        s16 value4C;
        s16 value4E;
        s16 value50;
        s16 value52;
    } packet;
    Game1CE2F0SparkDelay *delay = (Game1CE2F0SparkDelay *)(arg0 + 1);

    packet.header = delay->position;
    packet.value40 = delay->radius;
    packet.value44 = 0.0f;
    packet.value48 = delay->rate;
    packet.value4C = delay->delayBase;
    packet.value4E = delay->delayRange;
    packet.value50 = delay->lifeBase;
    packet.value52 = delay->lifeRange;
    result = timer_callback_object_create_without_draw_callback(delay->duration, -1, 3, 1, 0,
                           0x20, arg0->unk_0C,
                           arg0->link.group);
    if (result != 0) {
        memcpy(result + 1, &packet, 0x20);
    }
}
void func_151A1998(Game1CE2F0SparkOwner *arg0) {
    Game1CE2F0SparkSource *src;
    Game1CE2F0SparkEmit emit;
    Game1CE2F0RampSet fade;
    u8 a;
    u8 b;
    s16 scale;
    f32 cosA, sinA, cosB, sinB;
    f32 x, y, z;
    s16 life;
    u8 *result;

    arg0->source.pending += arg0->source.rate * gFrameTimeStep;
    src = &arg0->source;
    if (arg0->source.pending > 1.0f) {
        emit.red = 0xFF;
        emit.green = 0xFF;
        emit.blue = 0xFF;
        emit.env0 = 0;
        emit.env1 = 0;
        emit.env2 = 0;
        emit.callback = 0x11;
        emit.flags34 = 0x120;
        emit.flags = 0xC0001;
        emit.frame = 0;
        emit.data = &gTextureSources[39];
        emit.vx = 0;
        emit.vy = 0;
        emit.vz = 0;
        emit.gravity = 0;
        emit.fade = 0;
        emit.alpha = 0;
        emit.scaleX = emit.scaleY = 0x7D0;
        do {
            f32 r;
            a = random_u32() & 0xFF;
            b = random_u32() & 0xFF;
            cosA = effect_cos_byte(a - 0x40);
            sinA = effect_cos_byte(a);
            cosB = effect_cos_byte(b - 0x40);
            sinB = effect_cos_byte(b);
            r = random_fraction() * src->radius;
            x = src->x + r * sinB * cosA;
            y = src->y - r * cosB;
            z = src->z + r * sinB * sinA;
            if (random_u32() & 1) {
                emit.flags34 |= 4;
            }
            if (random_u32() & 1) {
                emit.flags34 |= 8;
            }
            emit.step = random_u32() % (src->delayRange + 1) + src->delayBase;
            life = random_u32() % (src->lifeRange + 1) + src->lifeBase;
            emit.lifetime = gTextureSources[39].frames * (0x100 / emit.step);
            scale = emit.lifetime;
            fade.a.base = scale;
            fade.a.lim = scale - (scale >> 2);
            fade.b.base = scale;
            fade.a.mul = 0xFF / (scale - fade.a.lim);
            fade.b.lim = scale >> 1;
            fade.b.mul = life / (scale - fade.b.lim);
            fade.c.lim = scale >> 2;
            fade.c.mul = 0xFF / (s16)(scale >> 2);
            fade.d.lim = scale >> 1;
            fade.d.mul = life / (s16)(scale >> 1);
            emit.pos[0] = x;
            emit.pos[1] = y;
            emit.pos[2] = z;
            emit.frac[0] = (s32)(x * 256.0f) & 0xFF;
            emit.frac[2] = (s32)(y * 256.0f) & 0xFF;
            emit.frac[1] = (s32)(z * 256.0f) & 0xFF;
            result = moving_effect_create(&emit, 0, 0x14, -1, arg0->mode, arg0->group);
            if (result != NULL) {
                memcpy(result + 0x50, &fade, sizeof(fade));
            }
            src->pending -= 1.0f;
        } while (src->pending > 1.0f);
    }
}
void func_151A1E34(u8 *arg0) {
    s16 t;
    Game1CE2F0RampSet *p;

    p = (Game1CE2F0RampSet *)((Game1944C0MovingEffect *)arg0 + 1);
    t = ((Game1944C0MovingEffect *)arg0)->lifetime;

    if (p->a.lim < t) {
        ((Game1944C0MovingEffect *)arg0)->alpha = (p->a.base - t) * p->a.mul;
    }
    if (p->b.lim < t) {
        ((Game1944C0MovingEffect *)arg0)->scaleX = ((Game1944C0MovingEffect *)arg0)->scaleY = (p->b.base - t) * p->b.mul;
    }
    if (t < p->c.lim) {
        ((Game1944C0MovingEffect *)arg0)->alpha = t * p->c.mul;
    }
    if (t < p->d.lim) {
        ((Game1944C0MovingEffect *)arg0)->scaleX = ((Game1944C0MovingEffect *)arg0)->scaleY = t * p->d.mul;
    }
}
typedef struct Game1CE2F0CopyHeader {
    s32 words[3];
} Game1CE2F0CopyHeader;

typedef union Game1CE2F0CopyParams {
    struct {
        Game1CE2F0CopyHeader header;
        f32 radius;
        f32 value10;
        f32 rate;
        s16 values18[6];
    } fields;
    f64 align;
} Game1CE2F0CopyParams;

void func_151A1EE8(TimedEffect *arg0) {
    Game1CE2F0CopyParams params;
    TimedEffect *result;
    Game1CE2F0SparkDelay *delay = (Game1CE2F0SparkDelay *)(arg0 + 1);

    params.fields.header = *(Game1CE2F0CopyHeader *)&delay->position;
    params.fields.radius = delay->radius;
    params.fields.value10 = 0.0f;
    params.fields.rate = delay->rate;
    params.fields.values18[0] = delay->delayBase;
    params.fields.values18[1] = delay->delayRange;
    params.fields.values18[2] = delay->lifeBase;
    params.fields.values18[3] = delay->lifeRange;
    params.fields.values18[4] = delay->field16;
    params.fields.values18[5] = delay->field18;
    result = timer_callback_object_create_without_draw_callback(delay->duration, -1, 4, 1, 0, 0x24,
                           arg0->unk_0C, arg0->link.group);
    if (result != 0) {
        memcpy(result + 1, &params, 0x24);
    }
}

void func_151A1FB4(Game1CE2F0SparkOwner *arg0) {
    Game1CE2F0SparkSource *src;
    Game1CE2F0SparkEmit emit;
    Game1CE2F0SparkFade fade;
    u8 a;
    u8 b;
    f32 cosA, sinA, cosB, sinB;
    f32 x, y, z;
    s16 life;
    s16 half;
    u8 *result;

    arg0->source.pending += arg0->source.rate * gFrameTimeStep;
    src = &arg0->source;
    if (arg0->source.pending > 1.0f) {
        emit.red = 5;
        emit.green = 0;
        emit.blue = 0;
        emit.env0 = 0;
        emit.env1 = 0;
        emit.env2 = 0;
        emit.callback = 0x12;
        emit.flags34 = 0x120;
        emit.flags = 0xC0001;
        emit.frame = 0;
        emit.data = &gTextureSources[39];
        emit.vx = 0;
        emit.vy = 0;
        emit.vz = 0;
        emit.gravity = 0;
        emit.fade = 0;
        emit.alpha = 0;
        emit.scaleY = 0x7D0;
        emit.scaleX = 0x7D0;
        do {
            f32 r;
            a = random_u32() & 0xFF;
            b = random_u32() & 0xFF;
            cosA = effect_cos_byte(a - 0x40);
            sinA = effect_cos_byte(a);
            cosB = effect_cos_byte(b - 0x40);
            sinB = effect_cos_byte(b);
            r = random_fraction() * src->radius;
            x = src->x + r * sinB * cosA;
            y = src->y - r * cosB;
            z = src->z + r * sinB * sinA;
            if (random_u32() & 1) {
                emit.flags34 |= 4;
            }
            if (random_u32() & 1) {
                emit.flags34 |= 8;
            }
            emit.step = random_u32() % (src->delayRange + 1) + src->delayBase;
            life = random_u32() % (src->lifeRange + 1) + src->lifeBase;
            emit.lifetime = gTextureSources[39].frames * (0x100 / emit.step);
            fade.ramp.a.base = emit.lifetime;
            fade.ramp.a.lim = emit.lifetime - (emit.lifetime >> 2);
            fade.ramp.b.base = emit.lifetime;
            fade.ramp.a.mul = 0xFF / (emit.lifetime - fade.ramp.a.lim);
            half = emit.lifetime >> 1;
            fade.ramp.b.lim = half;
            fade.ramp.b.mul = life / (emit.lifetime - half);
            fade.ramp.c.lim = emit.lifetime >> 1;
            fade.ramp.c.mul = 0xFF / (emit.lifetime >> 1);
            fade.ramp.d.lim = emit.lifetime >> 2;
            fade.ramp.d.mul = 0xFF / (emit.lifetime >> 2);
            fade.unk_14 = emit.lifetime >> 1;
            fade.unk_16 = random_u32() % (src->field22 + 1) + src->field20;
            fade.unk_18 = emit.lifetime >> 1;
            fade.gravity = random_u32() % 81 + 0x50;
            emit.pos[0] = x;
            emit.pos[1] = y;
            emit.pos[2] = z;
            emit.frac[0] = (s32)(x * 256.0f) & 0xFF;
            emit.frac[2] = (s32)(y * 256.0f) & 0xFF;
            emit.frac[1] = (s32)(z * 256.0f) & 0xFF;
            result = moving_effect_create(&emit, 0, 0x1C, -1, arg0->mode, arg0->group);
            if (result != NULL) {
                memcpy(result + 0x50, &fade, sizeof(fade));
            }
            src->pending -= 1.0f;
        } while (src->pending > 1.0f);
    }
}

void func_151A24A8(u8 *arg0) {
    s16 temp_lo;
    u8 temp_lo_3;
    Game1CE2F0SparkFade *temp_v0 = (Game1CE2F0SparkFade *)((Game1944C0MovingEffect *)arg0 + 1);

    if (temp_v0->ramp.a.lim < ((Game1944C0MovingEffect *)arg0)->lifetime) {
        ((Game1944C0MovingEffect *)arg0)->alpha = (temp_v0->ramp.a.base - ((Game1944C0MovingEffect *)arg0)->lifetime) * temp_v0->ramp.a.mul;
    }
    if (temp_v0->ramp.b.lim < ((Game1944C0MovingEffect *)arg0)->lifetime) {
        temp_lo = (temp_v0->ramp.b.base - ((Game1944C0MovingEffect *)arg0)->lifetime) * temp_v0->ramp.b.mul;
        ((Game1944C0MovingEffect *)arg0)->scaleY = temp_lo;
        ((Game1944C0MovingEffect *)arg0)->scaleX = temp_lo;
    }
    if (((Game1944C0MovingEffect *)arg0)->lifetime < temp_v0->ramp.d.lim) {
        ((Game1944C0MovingEffect *)arg0)->alpha = ((Game1944C0MovingEffect *)arg0)->lifetime * temp_v0->ramp.d.mul;
    }
    if (((Game1944C0MovingEffect *)arg0)->lifetime < temp_v0->unk_14) {
        s16 temp_lo_2 = temp_v0->unk_16 * gFrameTicks;

        ((Game1944C0MovingEffect *)arg0)->scaleX += temp_lo_2;
        ((Game1944C0MovingEffect *)arg0)->scaleY += temp_lo_2;
    }
    if (((Game1944C0MovingEffect *)arg0)->lifetime < temp_v0->ramp.c.lim) {
        ((Game1944C0MovingEffect *)arg0)->callback = 0x13;
        ((Game1944C0MovingEffect *)arg0)->flags |= 0x101;
        temp_lo_3 = ((Game1944C0MovingEffect *)arg0)->lifetime * temp_v0->ramp.c.mul;
        ((Game1944C0MovingEffect *)arg0)->unk_14 = 0x520003;
        ((Game1944C0MovingEffect *)arg0)->env2 = temp_lo_3;
        ((Game1944C0MovingEffect *)arg0)->env1 = temp_lo_3;
        ((Game1944C0MovingEffect *)arg0)->env0 = temp_lo_3;
    }
    if (((Game1944C0MovingEffect *)arg0)->lifetime < temp_v0->unk_18) {
        ((Game1944C0MovingEffect *)arg0)->gravity = temp_v0->gravity;
        temp_v0->unk_18 = -0x270F;
    }
}

void func_151A25E0(u8 *arg0) {
    s16 temp_lo;
    u8 temp_lo_3;
    Game1CE2F0SparkFade *temp_v0 = (Game1CE2F0SparkFade *)((Game1944C0MovingEffect *)arg0 + 1);

    if (temp_v0->ramp.a.lim < ((Game1944C0MovingEffect *)arg0)->lifetime) {
        ((Game1944C0MovingEffect *)arg0)->alpha = (temp_v0->ramp.a.base - ((Game1944C0MovingEffect *)arg0)->lifetime) * temp_v0->ramp.a.mul;
    }
    if (temp_v0->ramp.b.lim < ((Game1944C0MovingEffect *)arg0)->lifetime) {
        temp_lo = (temp_v0->ramp.b.base - ((Game1944C0MovingEffect *)arg0)->lifetime) * temp_v0->ramp.b.mul;
        ((Game1944C0MovingEffect *)arg0)->scaleY = temp_lo;
        ((Game1944C0MovingEffect *)arg0)->scaleX = temp_lo;
    }
    if (((Game1944C0MovingEffect *)arg0)->lifetime < temp_v0->ramp.d.lim) {
        ((Game1944C0MovingEffect *)arg0)->alpha = ((Game1944C0MovingEffect *)arg0)->lifetime * temp_v0->ramp.d.mul;
    }
    if (((Game1944C0MovingEffect *)arg0)->lifetime < temp_v0->unk_14) {
        s16 temp_lo_2 = temp_v0->unk_16 * gFrameTicks;

        ((Game1944C0MovingEffect *)arg0)->scaleX += temp_lo_2;
        ((Game1944C0MovingEffect *)arg0)->scaleY += temp_lo_2;
    }
    if (((Game1944C0MovingEffect *)arg0)->lifetime < temp_v0->unk_18) {
        ((Game1944C0MovingEffect *)arg0)->gravity = temp_v0->gravity;
        temp_v0->unk_18 = -0x270F;
    }
    temp_lo_3 = ((Game1944C0MovingEffect *)arg0)->lifetime * temp_v0->ramp.c.mul;
    ((Game1944C0MovingEffect *)arg0)->env2 = temp_lo_3;
    ((Game1944C0MovingEffect *)arg0)->env1 = temp_lo_3;
    ((Game1944C0MovingEffect *)arg0)->env0 = temp_lo_3;
}
typedef struct Game1CE2F0Particle {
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
    s16 field22;
    f32 field24;
    f32 halfWidth;
    f32 halfHeight;
    Vec3f position;
    Vec3f offset;
    Vec3f velocity;
    f32 gravity;
    s32 flags;
    u8 visibility[4];
    u8 field60;
    u8 field61;
    u8 updateCallback;
    s8 expiredCallback;
    s8 drawCallback;
    u8 callbackSet;
    u8 unk_66[0xA];
} Game1CE2F0Particle;

typedef struct Game1CE2F0ParticleTrack {
    s16 threshold;
    s16 multiplier;
    s16 current;
    s8 callbackIndex;
} Game1CE2F0ParticleTrack;

/* What func_151A26EC puts after the SpriteEffect. */
typedef struct Game1CE2F0ParticlePayload {
    f32 drag;
    u8 unk_04[4];
    Game1CE2F0ParticleTrack track;
} Game1CE2F0ParticlePayload;

typedef struct Game1CE2F0ParticleMotion {
    f32 drag;
    Game1CE2F0ParticleTrack track;
} Game1CE2F0ParticleMotion;

void *sprite_effect_create(void *, u8, s32, u8, s32);

s32 func_151A26EC(Vec3f *position, Vec3f *velocity, Vec3f *direction, f32 drag,
                  f32 field54, f32 size, s16 duration, u8 alpha, s16 fadeSteps,
                  s16 trackSteps, s16 trackCurrent, s8 callbackIndex, u8 red,
                  u8 green, u8 blue, u8 mode, s32 group) {
    Game1CE2F0ParticleMotion motion;
    u8 *result;
    Game1CE2F0Particle packet;

    if (fadeSteps <= 0) {
        fadeSteps = 1;
    }
    if (trackSteps <= 0) {
        trackSteps = 1;
    }
    motion.drag = drag;
    motion.track.threshold = trackSteps;
    motion.track.multiplier = 0xFF / trackSteps;
    packet.fadeSteps = fadeSteps;
    packet.fadeRate = 0xFF / fadeSteps;
    motion.track.current = trackCurrent;
    motion.track.callbackIndex = callbackIndex;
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
    packet.offset = *velocity;
    packet.velocity = *direction;
    packet.field22 = 1;
    packet.gravity = field54;
    packet.field24 = 1.0f;
    packet.flags = ((random_u32() & 1) ? 0x40 : 0) |
                     (((random_u32() & 1) ? 0x80 : 0) | 7) |
                     0x200 | 0x1000 | 0x4000 | 0x8000 | 0x800000;
    packet.field60 = 7;
    packet.field61 = 2;
    packet.updateCallback = 0x11;
    packet.expiredCallback = -1;
    packet.drawCallback = -1;
    packet.callbackSet = 2;
    result = sprite_effect_create(&packet, 1, 0x10, mode, group);
    if (result != NULL) {
        /* The ROM copies 8 bytes from the drag field, overlapping the track copy. */
        memcpy(result + 0xA8, &motion, 8);
        memcpy(result + 0xB0, &motion.track, sizeof(motion.track));
    }
    return 0;
}
s32 sprite_effect_damp(SpriteEffect *, s32);

void func_151A2960(SpriteEffect *arg0, s32 arg1) {
    Game1CE2F0ParticleTrack *track;

    track = &((Game1CE2F0ParticlePayload *)(arg0 + 1))->track;
    if (arg0->timer < track->threshold) {
        arg0->intensity = arg0->timer * track->multiplier;
    }
    if (gMultiplayer == 0 && track->current != -1 && track->callbackIndex != -1 &&
        track->current >= arg0->timer) {
        D_8008F8E0[track->callbackIndex](arg0);
        track->current = -1;
    }
    sprite_effect_damp(arg0, arg1);
}
void func_151A2C24(Vec3f *, Vec3f *, s16, s16, f32, f32, f32, s32,
    f32, f32, f32, f32, s16, s16, s16, s16, s16, s16, s8, u8, s32, u8);
void func_151A2A14(Vec3f *position, s16 arg1, s16 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6,
    f32 speed, f32 drag, f32 arg9, f32 arg10, s16 lifeBase, s16 lifeRange, s16 arg13,
    s16 arg14, s16 fadeSteps, s16 trackSteps, s8 eventIndex, u8 arg18, s32 arg19) {
    func_151A2C24(position, NULL, arg1, arg2, arg3, arg4, arg5, arg6,
        speed, drag, arg9, arg10, lifeBase, lifeRange, arg13,
        arg14, fadeSteps, trackSteps, eventIndex, arg18, arg19, 1);
}

void func_151A2AD4(Vec3f *position, Vec3f *origin, f32 arg2, f32 arg3, s32 arg4,
    f32 speed, f32 drag, f32 arg7, f32 arg8, s16 lifeBase, s16 lifeRange,
    s16 arg11, s16 arg12, s16 fadeSteps, s16 trackSteps, s8 eventIndex, u8 arg16,
    s32 arg17) {
    func_151A2C24(position, origin, 0, 0, 0.0f, arg2, arg3, arg4,
        speed, drag, arg7, arg8, lifeBase, lifeRange, arg11, arg12, fadeSteps,
        trackSteps, eventIndex, arg16, arg17, 0);
}
/* One event-function type for the emitter callbacks: func_151A2C24 calls
   either through a single jalr with A1/A2 halfwords and A3 float bits. */
typedef void (*Game1CE2F0EmitFunc)(Vec3f *, s16, s16, f32, f32, Vec3f *);

void func_151A2B84(Vec3f *arg0, s16 arg1, s16 arg2, f32 arg3, f32 arg4, Vec3f *arg5) {
    f32 temp_fv0;

    temp_fv0 = 1.0f - arg4;
    arg5->x = arg0->x * temp_fv0;
    arg5->y = arg0->y * temp_fv0;
    arg5->z = arg0->z * temp_fv0;
}
/* Call context: math_spherical_to_vector: unique active project prototype */
void math_spherical_to_vector(s16, s16, f32, void *);

void func_151A2BD0(Vec3f *arg0, s16 arg1, s16 arg2, f32 arg3, f32 arg4, Vec3f *arg5) {
    math_spherical_to_vector(arg1, arg2, (1.0f - arg4) * arg3, arg5);
}
typedef struct Game1CE2F0EmitColors {
    u8 rgb[4][3];
} Game1CE2F0EmitColors;

extern Game1CE2F0EmitColors D_8008F8E8;

void func_151A2C24(Vec3f *position, Vec3f *origin, s16 arg2, s16 arg3, f32 arg4,
    f32 arg5, f32 arg6, s32 count, f32 speed, f32 drag, f32 arg10, f32 arg11,
    s16 lifeBase, s16 lifeRange, s16 arg14, s16 arg15, s16 fadeSteps, s16 trackSteps,
    s8 eventIndex, u8 owner, s32 list, u8 useAngles) {
    s16 minLife;
    u32 randA;
    u32 randB;
    Game1CE2F0EmitFunc emit;
    Vec3f angles;
    Vec3f offset;
    s32 pick;
    Game1CE2F0EmitColors colors;
    f32 t;
    f32 step;
    f32 roll;

    if (useAngles == 0) {
        emit = func_151A2B84;
    } else {
        emit = func_151A2BD0;
    }
    if (fadeSteps < trackSteps) {
        minLife = fadeSteps;
    } else {
        minLife = trackSteps;
    }
    t = 0.0f;
    step = 1.0f / count;
    while (count != 0) {
        s16 life;
        life = (random_u32() % (u32)(lifeRange + 1)) + lifeBase;
        randA = random_u32();
        randB = random_u32();
        roll = random_fraction();
        math_spherical_to_vector(randA & 0xFF, randB & 0xFF, roll * speed, &angles);
        emit(origin, arg2, arg3, arg4, t, &offset);
        colors = D_8008F8E8;
        pick = random_u32() & 3;
        roll = random_fraction();
        randA = random_u32();
        if (random_fraction() < 0.0802f) {
            randB = 0x19;
        } else {
            randB = -1;
        }
        func_151A26EC(position, &angles, &offset, drag, (roll * arg11) + arg10,
            (arg6 * t) + arg5, life + minLife, (randA % (u32)(arg15 + 1)) + arg14,
            fadeSteps, trackSteps, randB, eventIndex, colors.rgb[pick][0], colors.rgb[pick][1],
            colors.rgb[pick][2], owner, list);
        t += step;
        count--;
    }
}

typedef struct Game1CE2F0EmitterParticle {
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
} Game1CE2F0EmitterParticle;

typedef struct Game1CE2F0EmitterOwner {
    u8 pad0;
    u8 group;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD[0x2B];
    f32 field38;
    f32 field3C;
    Vec3f position40;
    Vec3f offset4C;
    u8 pad58[0x10];
    s32 flags68;
} Game1CE2F0EmitterOwner;

void colored_trail_emit(void *, u8, s32, void *);

void func_151A2F0C(Game1CE2F0EmitterOwner *arg0) {
    Game1CE2F0EmitterParticle descriptor;

    descriptor.countBase = 8;
    descriptor.countRange = 6;
    descriptor.position8 = arg0->position40;
    if (arg0->flags68 & 0x1000) {
        descriptor.position8.x += arg0->offset4C.x;
        descriptor.position8.y += arg0->offset4C.y;
        descriptor.position8.z += arg0->offset4C.z;
    }
    descriptor.sizeBase = (arg0->field38 + arg0->field3C) * 0.5f * 0.02f;
    descriptor.sizeRange = (arg0->field38 + arg0->field3C) * 0.5f * 0.035299998f;
    descriptor.spreadBase = -0.268f;
    descriptor.spreadRange = 0.0f;
    descriptor.speedBase = 8.0f;
    descriptor.speedRange = 10.0f;
    descriptor.yawBase = 0;
    descriptor.yawRange = 0xFF;
    descriptor.pitchBase = -0x40;
    descriptor.pitchRange = 0x56;
    descriptor.burstBase = 3;
    descriptor.burstRange = 1;
    descriptor.lifeBase = 0x11;
    descriptor.lifeRange = 0x12;
    descriptor.kind = 1;
    descriptor.fields42[0] = 4;
    descriptor.fields42[1] = 2;
    descriptor.fields42[2] = 3;
    descriptor.fields42[3] = 0xFF;
    descriptor.fields42[4] = 0xC8;
    descriptor.fields42[5] = 0xC8;
    descriptor.fields42[6] = 0xFF;
    descriptor.fields42[7] = 0;
    descriptor.fields42[8] = 0x37;
    descriptor.fields42[9] = 0x37;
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
    descriptor.fields42[21] = 1;
    descriptor.fields42[22] = 0x24;
    descriptor.flags = 0x200005;
    descriptor.mode = 0x60600;
    descriptor.duration = 7;
    descriptor.period = 0x24;
    descriptor.repeat = 1;
    descriptor.field6A = 0;
    descriptor.scale = 1.0f;
    descriptor.fields70[0] = -1;
    descriptor.fields70[1] = 0;
    descriptor.fields70[2] = -1;
    descriptor.fields70[3] = -1;
    colored_trail_emit(&descriptor, (s32) arg0->fieldC, (s32) arg0->group, arg0);
}

/*
 * This unit's complete .data section, 0x8008F8E0-0x8008F8F4 plus end-of-object
 * padding to 0x8008F900: the callback table indexed by the state byte at 0xB6
 * and the four colours func_151A2C24 picks from.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void (*D_8008F8E0[])(SpriteEffect *) = {
    (void (*)(SpriteEffect *))func_151A2F0C,
    (void (*)(SpriteEffect *))func_151A3150,
};
Game1CE2F0EmitColors D_8008F8E8 = {
    { { 0x00, 0x00, 0x00 }, { 0x59, 0x00, 0x00 }, { 0xFF, 0xFF, 0xFF }, { 0x80, 0x80, 0x80 } },
};
