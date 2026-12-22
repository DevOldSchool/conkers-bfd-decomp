#include "types.h"
#include "game_functions.h"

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
    // another split of the uses also score 0. The rules checker does not flag this.
    innerScaleX = scale.axis[0];
    innerScaleY = scale.axis[1];
    // RULE-EXCEPTION: assignments inside the argument list (maintainer ruling 2026-12-22, MATCH-PENDING): later arguments
    // of the same call read height, depth, speed and range, an order C leaves unspecified; IDO evaluates left to right.
    // The ROM computes the fourth argument, 250.0f * scaleX (0x151A1068), before these products (first at 0x151A1078);
    // with the four assigned before the call 3285. The rules checker does not flag this.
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
void *func_10022EC0(void *, const void *, u32);
typedef struct { s16 mul; s16 base; s16 lim; } Game1CE2F0Ramp3;
typedef struct { s16 lim; s16 mul; } Game1CE2F0Ramp2;
typedef struct { Game1CE2F0Ramp3 a; Game1CE2F0Ramp3 b; Game1CE2F0Ramp2 c; Game1CE2F0Ramp2 d; } Game1CE2F0RampSet;
f32 func_150ADA68(void);
extern u8 D_80090B60[];
extern u8 D_80090D34[];
extern f32 D_800BE9A4;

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
    u8 *data;
    s32 flags;
    u8 unk_08[4];
    s16 fieldC, delay;
    s16 pos[3];
    s16 field16, field18;
    u8 unk_1A[2];
    s8 frac[3];
    s8 unk_1F;
    s16 field20, field22, field24, field26;
    s16 scale;
    s8 field2A;
    u8 unk_2B;
    u8 field2C, field2D, field2E;
    s8 field2F, field30, field31, field32;
    u8 unk_33;
    u16 flags34;
    u8 unk_36[2];
} Game1CE2F0SparkEmit;

typedef struct Game1CE2F0SparkFade {
    Game1CE2F0RampSet ramp;
    s16 unk_14;
    s16 unk_16;
    s16 unk_18;
    s16 unk_1A;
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
    u8 *data;
    s32 flags;
    u8 unk_08[4];
    s16 fieldC, delay;
    s16 x, y, z;
    s16 field16, field18;
    u8 unk_1A[2];
    s8 fracX, fracZ, fracY;
    s8 unk_1F;
    s16 field20, field22, field24, field26;
    s16 scale;
    s8 field2A;
    u8 unk_2B;
    u8 field2C, field2D, field2E;
    s8 field2F, field30, field31, field32;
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

    arg0->source.pending += arg0->source.rate * D_800BE9A4;
    src = &arg0->source;
    if (arg0->source.pending > 1.0f) {
        emit.field2C = 0xFF;
        emit.field2D = 0xFF;
        emit.field2E = 0xFF;
        emit.field30 = 0;
        emit.field31 = 0;
        emit.field32 = 0;
        emit.unk_1F = 0x10;
        emit.flags34 = 0x120;
        emit.flags = 0xC0001;
        emit.fieldC = 0;
        emit.data = D_80090D34;
        emit.field16 = 0;
        emit.field20 = 0;
        emit.field18 = 0;
        emit.field22 = 0;
        emit.field2A = 0;
        emit.field2F = 0;
        emit.field26 = 0x7D0;
        emit.field24 = 0x7D0;
        do {
            f32 dx, dy, dz;
            a = func_150ADA20() & 0xFF;
            b = func_150ADA20() & 0xFF;
            cosA = func_151423D8(a - 0x40);
            sinA = func_151423D8(a);
            cosB = func_151423D8(b - 0x40);
            sinB = func_151423D8(b);
            r = func_150ADA68() * src->radius;
            x = src->x + r * sinB * cosA;
            y = src->y - r * cosB;
            z = src->z + r * sinB * sinA;
            if (func_150ADA20() & 1) {
                emit.flags34 |= 4;
            }
            if (func_150ADA20() & 1) {
                emit.flags34 |= 8;
            }
            emit.delay = func_150ADA20() % (src->delayRange + 1) + src->delayBase;
            life = func_150ADA20() % (src->lifeRange + 1) + src->lifeBase;
            emit.scale = D_80090B60[0x1D8] * (0x100 / emit.delay);
            motion.a.base = emit.scale;
            motion.b.base = emit.scale;
            motion.b.lim = motion.b.base >> 1;
            motion.a.lim = motion.a.base - (motion.a.base >> 2);
            motion.a.mul = 0xFF / (motion.a.base - motion.a.lim);
            motion.b.mul = life / (motion.b.base - motion.b.lim);
            motion.c.lim = emit.scale >> 2;
            motion.c.mul = 0xFF / motion.c.lim;
            motion.d.lim = emit.scale >> 1;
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
            result = func_15167D84(&emit, 0, 0x22, -1, arg0->mode, arg0->group);
            if (result != NULL) {
                func_10022EC0(result + 0x50, &motion, sizeof(motion));
            }
            src->pending -= 1.0f;
        } while (src->pending > 1.0f);
    }
}
extern s32 D_800BE9E4;

void func_151A175C(u8 *arg0) {
    s16 temp_lo;
    s16 temp_lo_2;
    u8 *temp_v0 = arg0 + 0x50;

    if (*(s16 *)((u8 *)arg0 + 0x54) < *(s16 *)(arg0 + 0x38)) {
        *(s8 *)((u8 *)arg0 + 0x3F) = (s8) (*(s16 *)temp_v0 * (*(s16 *)(temp_v0 + 2) - *(s16 *)(arg0 + 0x38)));
    }
    if (*(s16 *)((u8 *)temp_v0 + 0xA) < *(s16 *)(arg0 + 0x38)) {
        temp_lo = *(s16 *)((u8 *)temp_v0 + 6) * (*(s16 *)((u8 *)temp_v0 + 8) - *(s16 *)(arg0 + 0x38));
        *(s16 *)((u8 *)arg0 + 0x36) = temp_lo;
        *(s16 *)((u8 *)arg0 + 0x34) = temp_lo;
    }
    if (*(s16 *)((u8 *)temp_v0 + 0xC) < *(s16 *)(arg0 + 0x38)) {
        s32 x;
        s32 y;
        s32 z;
        s32 vx;
        s32 v;

        x = *(s16 *)(arg0 + 0x20);
        x <<= 8;
        x |= *(u8 *)(arg0 + 0x2C);
        vx = *(s16 *)(temp_v0 + 0xE);
        vx <<= 8;
        vx |= *(s16 *)(temp_v0 + 0x14);
        x += vx * D_800BE9E4;
        *(s16 *)(arg0 + 0x20) = x >> 8;
        *(u8 *)(arg0 + 0x2C) = x & 0xFF;
        y = *(s16 *)(arg0 + 0x22);
        y <<= 8;
        y |= *(u8 *)(arg0 + 0x2E);
        v = *(s16 *)(temp_v0 + 0x10);
        v <<= 8;
        v |= *(s16 *)(temp_v0 + 0x16);
        y += v * D_800BE9E4;
        *(s16 *)(arg0 + 0x22) = y >> 8;
        *(u8 *)(arg0 + 0x2E) = y & 0xFF;
        z = *(s16 *)(arg0 + 0x24);
        z <<= 8;
        z |= *(u8 *)(arg0 + 0x2D);
        v = *(s16 *)(temp_v0 + 0x12);
        v <<= 8;
        v |= *(s16 *)(temp_v0 + 0x18);
        z += v * D_800BE9E4;
        *(s16 *)(arg0 + 0x24) = z >> 8;
        *(u8 *)(arg0 + 0x2D) = z & 0xFF;
    }
    if (*(s16 *)(arg0 + 0x38) < *(s16 *)((u8 *)temp_v0 + 0x1A)) {
        *(s8 *)((u8 *)arg0 + 0x3F) = (s8) (*(s16 *)((u8 *)temp_v0 + 0x1C) * *(s16 *)(arg0 + 0x38));
    }
    if (*(s16 *)(arg0 + 0x38) < *(s16 *)((u8 *)temp_v0 + 0x1E)) {
        temp_lo_2 = *(s16 *)((u8 *)temp_v0 + 0x20) * *(s16 *)(arg0 + 0x38);
        *(s16 *)((u8 *)arg0 + 0x36) = temp_lo_2;
        *(s16 *)((u8 *)arg0 + 0x34) = temp_lo_2;
    }
}

void func_151A18DC(void *arg0) {
    typedef struct { s32 words[3]; } Copy3;
    u8 *result;
    struct {
        Copy3 header;
        f32 value40;
        f32 value44;
        f32 value48;
        s16 value4C;
        s16 value4E;
        s16 value50;
        s16 value52;
    } packet;

    packet.header = *(Copy3 *)((u8 *)arg0 + 0x28);
    packet.value40 = *(f32 *)((u8 *)arg0 + 0x34);
    packet.value44 = 0.0f;
    packet.value48 = *(f32 *)((u8 *)arg0 + 0x38);
    packet.value4C = *(s16 *)((u8 *)arg0 + 0x3E);
    packet.value4E = *(s16 *)((u8 *)arg0 + 0x40);
    packet.value50 = *(s16 *)((u8 *)arg0 + 0x42);
    packet.value52 = *(s16 *)((u8 *)arg0 + 0x44);
    result = func_151491F4(*(s16 *)((u8 *)arg0 + 0x3C), -1, 3, 1, 0,
                           0x20, *(u8 *)((u8 *)arg0 + 0xC),
                           *(u8 *)((u8 *)arg0 + 1));
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x28, &packet, 0x20);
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

    arg0->source.pending += arg0->source.rate * D_800BE9A4;
    src = &arg0->source;
    if (arg0->source.pending > 1.0f) {
        emit.field2C = 0xFF;
        emit.field2D = 0xFF;
        emit.field2E = 0xFF;
        emit.field30 = 0;
        emit.field31 = 0;
        emit.field32 = 0;
        emit.unk_1F = 0x11;
        emit.flags34 = 0x120;
        emit.flags = 0xC0001;
        emit.fieldC = 0;
        emit.data = D_80090D34;
        emit.field16 = 0;
        emit.field20 = 0;
        emit.field18 = 0;
        emit.field22 = 0;
        emit.field2A = 0;
        emit.field2F = 0;
        emit.field24 = emit.field26 = 0x7D0;
        do {
            f32 r;
            a = func_150ADA20() & 0xFF;
            b = func_150ADA20() & 0xFF;
            cosA = func_151423D8(a - 0x40);
            sinA = func_151423D8(a);
            cosB = func_151423D8(b - 0x40);
            sinB = func_151423D8(b);
            r = func_150ADA68() * src->radius;
            x = src->x + r * sinB * cosA;
            y = src->y - r * cosB;
            z = src->z + r * sinB * sinA;
            if (func_150ADA20() & 1) {
                emit.flags34 |= 4;
            }
            if (func_150ADA20() & 1) {
                emit.flags34 |= 8;
            }
            emit.delay = func_150ADA20() % (src->delayRange + 1) + src->delayBase;
            life = func_150ADA20() % (src->lifeRange + 1) + src->lifeBase;
            emit.scale = D_80090B60[0x1D8] * (0x100 / emit.delay);
            scale = emit.scale;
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
            result = func_15167D84(&emit, 0, 0x14, -1, arg0->mode, arg0->group);
            if (result != NULL) {
                func_10022EC0(result + 0x50, &fade, sizeof(fade));
            }
            src->pending -= 1.0f;
        } while (src->pending > 1.0f);
    }
}
void func_151A1E34(u8 *arg0) {
    s16 t;
    Game1CE2F0RampSet *p;

    p = (Game1CE2F0RampSet *)(arg0 + 0x50);
    t = *(s16 *)(arg0 + 0x38);

    if (p->a.lim < t) {
        *(s8 *)(arg0 + 0x3F) = (p->a.base - t) * p->a.mul;
    }
    if (p->b.lim < t) {
        *(s16 *)(arg0 + 0x34) = *(s16 *)(arg0 + 0x36) = (p->b.base - t) * p->b.mul;
    }
    if (t < p->c.lim) {
        *(s8 *)(arg0 + 0x3F) = t * p->c.mul;
    }
    if (t < p->d.lim) {
        *(s16 *)(arg0 + 0x34) = *(s16 *)(arg0 + 0x36) = t * p->d.mul;
    }
}
typedef struct Game1CE2F0CopyHeader {
    s32 words[3];
} Game1CE2F0CopyHeader;

typedef union Game1CE2F0CopyParams {
    struct {
        Game1CE2F0CopyHeader header;
        f32 valueC;
        f32 value10;
        f32 value14;
        s16 values18[6];
    } fields;
    f64 align;
} Game1CE2F0CopyParams;

void func_151A1EE8(u8 *arg0) {
    Game1CE2F0CopyParams params;
    u8 *result;

    params.fields.header = *(Game1CE2F0CopyHeader *)(arg0 + 0x28);
    params.fields.valueC = *(f32 *)(arg0 + 0x34);
    params.fields.value10 = 0.0f;
    params.fields.value14 = *(f32 *)(arg0 + 0x38);
    params.fields.values18[0] = *(s16 *)(arg0 + 0x3E);
    params.fields.values18[1] = *(s16 *)(arg0 + 0x40);
    params.fields.values18[2] = *(s16 *)(arg0 + 0x42);
    params.fields.values18[3] = *(s16 *)(arg0 + 0x44);
    params.fields.values18[4] = *(s16 *)(arg0 + 0x46);
    params.fields.values18[5] = *(s16 *)(arg0 + 0x48);
    result = func_151491F4(*(s16 *)(arg0 + 0x3C), -1, 4, 1, 0, 0x24,
                           *(u8 *)(arg0 + 0xC), *(u8 *)(arg0 + 1));
    if (result != 0) {
        func_10022EC0((void *)(result + 0x28), &params, 0x24);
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

    arg0->source.pending += arg0->source.rate * D_800BE9A4;
    src = &arg0->source;
    if (arg0->source.pending > 1.0f) {
        emit.field2C = 5;
        emit.field2D = 0;
        emit.field2E = 0;
        emit.field30 = 0;
        emit.field31 = 0;
        emit.field32 = 0;
        emit.unk_1F = 0x12;
        emit.flags34 = 0x120;
        emit.flags = 0xC0001;
        emit.fieldC = 0;
        emit.data = D_80090D34;
        emit.field16 = 0;
        emit.field20 = 0;
        emit.field18 = 0;
        emit.field22 = 0;
        emit.field2A = 0;
        emit.field2F = 0;
        emit.field26 = 0x7D0;
        emit.field24 = 0x7D0;
        do {
            f32 r;
            a = func_150ADA20() & 0xFF;
            b = func_150ADA20() & 0xFF;
            cosA = func_151423D8(a - 0x40);
            sinA = func_151423D8(a);
            cosB = func_151423D8(b - 0x40);
            sinB = func_151423D8(b);
            r = func_150ADA68() * src->radius;
            x = src->x + r * sinB * cosA;
            y = src->y - r * cosB;
            z = src->z + r * sinB * sinA;
            if (func_150ADA20() & 1) {
                emit.flags34 |= 4;
            }
            if (func_150ADA20() & 1) {
                emit.flags34 |= 8;
            }
            emit.delay = func_150ADA20() % (src->delayRange + 1) + src->delayBase;
            life = func_150ADA20() % (src->lifeRange + 1) + src->lifeBase;
            emit.scale = D_80090B60[0x1D8] * (0x100 / emit.delay);
            fade.ramp.a.base = emit.scale;
            fade.ramp.a.lim = emit.scale - (emit.scale >> 2);
            fade.ramp.b.base = emit.scale;
            fade.ramp.a.mul = 0xFF / (emit.scale - fade.ramp.a.lim);
            half = emit.scale >> 1;
            fade.ramp.b.lim = half;
            fade.ramp.b.mul = life / (emit.scale - half);
            fade.ramp.c.lim = emit.scale >> 1;
            fade.ramp.c.mul = 0xFF / (emit.scale >> 1);
            fade.ramp.d.lim = emit.scale >> 2;
            fade.ramp.d.mul = 0xFF / (emit.scale >> 2);
            fade.unk_14 = emit.scale >> 1;
            fade.unk_16 = func_150ADA20() % (src->field22 + 1) + src->field20;
            fade.unk_18 = emit.scale >> 1;
            fade.unk_1A = func_150ADA20() % 81 + 0x50;
            emit.pos[0] = x;
            emit.pos[1] = y;
            emit.pos[2] = z;
            emit.frac[0] = (s32)(x * 256.0f) & 0xFF;
            emit.frac[2] = (s32)(y * 256.0f) & 0xFF;
            emit.frac[1] = (s32)(z * 256.0f) & 0xFF;
            result = func_15167D84(&emit, 0, 0x1C, -1, arg0->mode, arg0->group);
            if (result != NULL) {
                func_10022EC0(result + 0x50, &fade, sizeof(fade));
            }
            src->pending -= 1.0f;
        } while (src->pending > 1.0f);
    }
}
extern s32 D_800BE9E4;

void func_151A24A8(u8 *arg0) {
    s16 temp_lo;
    u8 temp_lo_3;
    u8 *temp_v0 = arg0 + 0x50;

    if (*(s16 *)((u8 *)arg0 + 0x54) < *(s16 *)(arg0 + 0x38)) {
        *(s8 *)((u8 *)arg0 + 0x3F) = (s8) (*(s16 *)temp_v0 * (*(s16 *)(temp_v0 + 2) - *(s16 *)(arg0 + 0x38)));
    }
    if (*(s16 *)((u8 *)temp_v0 + 0xA) < *(s16 *)(arg0 + 0x38)) {
        temp_lo = *(s16 *)((u8 *)temp_v0 + 6) * (*(s16 *)((u8 *)temp_v0 + 8) - *(s16 *)(arg0 + 0x38));
        *(s16 *)((u8 *)arg0 + 0x36) = temp_lo;
        *(s16 *)((u8 *)arg0 + 0x34) = temp_lo;
    }
    if (*(s16 *)(arg0 + 0x38) < *(s16 *)((u8 *)temp_v0 + 0x10)) {
        *(s8 *)((u8 *)arg0 + 0x3F) = (s8) (*(s16 *)((u8 *)temp_v0 + 0x12) * *(s16 *)(arg0 + 0x38));
    }
    if (*(s16 *)(arg0 + 0x38) < *(s16 *)((u8 *)temp_v0 + 0x14)) {
        s16 temp_lo_2 = *(s16 *)((u8 *)temp_v0 + 0x16) * D_800BE9E4;

        *(s16 *)((u8 *)arg0 + 0x34) = (s16) (*(s16 *)((u8 *)arg0 + 0x34) + temp_lo_2);
        *(s16 *)((u8 *)arg0 + 0x36) = (s16) (*(s16 *)((u8 *)arg0 + 0x36) + temp_lo_2);
    }
    if (*(s16 *)(arg0 + 0x38) < *(s16 *)((u8 *)temp_v0 + 0xC)) {
        *(s8 *)((u8 *)arg0 + 0x2F) = 0x13;
        *(u16 *)((u8 *)arg0 + 0x44) = (u16) (*(u16 *)((u8 *)arg0 + 0x44) | 0x101);
        temp_lo_3 = *(s16 *)((u8 *)temp_v0 + 0xE) * *(s16 *)(arg0 + 0x38);
        *(s32 *)((u8 *)arg0 + 0x14) = 0x520003;
        *(s8 *)((u8 *)arg0 + 0x42) = temp_lo_3;
        *(s8 *)((u8 *)arg0 + 0x41) = temp_lo_3;
        *(s8 *)((u8 *)arg0 + 0x40) = temp_lo_3;
    }
    if (*(s16 *)(arg0 + 0x38) < *(s16 *)((u8 *)temp_v0 + 0x18)) {
        *(s16 *)((u8 *)arg0 + 0x32) = (s16) *(s16 *)((u8 *)temp_v0 + 0x1A);
        *(s16 *)((u8 *)temp_v0 + 0x18) = -0x270F;
    }
}
extern s32 D_800BE9E4;

void func_151A25E0(u8 *arg0) {
    s16 temp_lo;
    u8 temp_lo_3;
    u8 *temp_v0 = arg0 + 0x50;

    if (*(s16 *)((u8 *)arg0 + 0x54) < *(s16 *)(arg0 + 0x38)) {
        *(s8 *)((u8 *)arg0 + 0x3F) = (s8) (*(s16 *)temp_v0 * (*(s16 *)(temp_v0 + 2) - *(s16 *)(arg0 + 0x38)));
    }
    if (*(s16 *)((u8 *)temp_v0 + 0xA) < *(s16 *)(arg0 + 0x38)) {
        temp_lo = *(s16 *)((u8 *)temp_v0 + 6) * (*(s16 *)((u8 *)temp_v0 + 8) - *(s16 *)(arg0 + 0x38));
        *(s16 *)((u8 *)arg0 + 0x36) = temp_lo;
        *(s16 *)((u8 *)arg0 + 0x34) = temp_lo;
    }
    if (*(s16 *)(arg0 + 0x38) < *(s16 *)((u8 *)temp_v0 + 0x10)) {
        *(s8 *)((u8 *)arg0 + 0x3F) = (s8) (*(s16 *)((u8 *)temp_v0 + 0x12) * *(s16 *)(arg0 + 0x38));
    }
    if (*(s16 *)(arg0 + 0x38) < *(s16 *)((u8 *)temp_v0 + 0x14)) {
        s16 temp_lo_2 = *(s16 *)((u8 *)temp_v0 + 0x16) * D_800BE9E4;

        *(s16 *)((u8 *)arg0 + 0x34) = (s16) (*(s16 *)((u8 *)arg0 + 0x34) + temp_lo_2);
        *(s16 *)((u8 *)arg0 + 0x36) = (s16) (*(s16 *)((u8 *)arg0 + 0x36) + temp_lo_2);
    }
    if (*(s16 *)(arg0 + 0x38) < *(s16 *)((u8 *)temp_v0 + 0x18)) {
        *(s16 *)((u8 *)arg0 + 0x32) = (s16) *(s16 *)((u8 *)temp_v0 + 0x1A);
        *(s16 *)((u8 *)temp_v0 + 0x18) = -0x270F;
    }
    temp_lo_3 = *(s16 *)((u8 *)temp_v0 + 0xE) * *(s16 *)(arg0 + 0x38);
    *(s8 *)((u8 *)arg0 + 0x42) = temp_lo_3;
    *(s8 *)((u8 *)arg0 + 0x41) = temp_lo_3;
    *(s8 *)((u8 *)arg0 + 0x40) = temp_lo_3;
}
typedef struct Game1CE2F0Particle {
    s32 flags;
    s32 field4;
    s16 kind;
    s16 duration;
    s32 fieldC;
    s32 field10;
    u8 color0[4];
    u8 color1[4];
    u8 field1C;
    u8 field1D;
    s16 fadeSteps;
    s16 fadeRate;
    s16 field22;
    f32 field24;
    f32 size0;
    f32 size1;
    Vec3f position;
    Vec3f velocity;
    Vec3f direction;
    f32 field54;
    s32 flags58;
    u8 unk_5C[4];
    u8 field60;
    u8 field61;
    u8 field62;
    s8 field63;
    s8 field64;
    u8 field65;
    u8 unk_66[0xA];
} Game1CE2F0Particle;

typedef struct Game1CE2F0ParticleTrack {
    s16 threshold;
    s16 multiplier;
    s16 current;
    s8 callbackIndex;
} Game1CE2F0ParticleTrack;

typedef struct Game1CE2F0ParticleMotion {
    f32 drag;
    Game1CE2F0ParticleTrack track;
} Game1CE2F0ParticleMotion;

void *func_15130374(void *, u8, s32, u8, s32);

s32 func_151A26EC(Vec3f *position, Vec3f *velocity, Vec3f *direction, f32 drag,
                  f32 field54, f32 size, s16 duration, u8 alpha, s16 fadeSteps,
                  s16 trackSteps, s16 trackCurrent, s8 callbackIndex, u8 red,
                  u8 green, u8 blue, u8 mode, s32 arg16) {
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
    packet.field1D = 0x27;
    packet.kind = 0x5203;
    packet.flags = 0x200005;
    packet.field4 = 0;
    packet.duration = duration;
    packet.fieldC = 0;
    packet.field10 = 0;
    packet.color0[0] = red;
    packet.color0[1] = green;
    packet.color0[2] = blue;
    packet.color0[3] = 0xFF;
    packet.color1[0] = 0xFF;
    packet.color1[1] = 0xFF;
    packet.color1[2] = 0xFF;
    packet.color1[3] = alpha;
    packet.field1C = 0xFF;
    packet.size0 = packet.size1 = size;
    packet.position = *position;
    packet.velocity = *velocity;
    packet.direction = *direction;
    packet.field22 = 1;
    packet.field54 = field54;
    packet.field24 = 1.0f;
    packet.flags58 = ((func_150ADA20() & 1) ? 0x40 : 0) |
                     (((func_150ADA20() & 1) ? 0x80 : 0) | 7) |
                     0x200 | 0x1000 | 0x4000 | 0x8000 | 0x800000;
    packet.field60 = 7;
    packet.field61 = 2;
    packet.field62 = 0x11;
    packet.field63 = -1;
    packet.field64 = -1;
    packet.field65 = 2;
    result = func_15130374(&packet, 1, 0x10, mode, arg16);
    if (result != NULL) {
        /* The ROM copies 8 bytes from the drag field, overlapping the track copy. */
        func_10022EC0(result + 0xA8, &motion, 8);
        func_10022EC0(result + 0xB0, &motion.track, sizeof(motion.track));
    }
    return 0;
}
extern u8 D_800BE616;
s32 func_1513170C(u8 *, s32);

extern void (*D_8008F8E0[])(u8 *);

void func_151A2960(u8 *arg0, s32 arg1) {
    struct State {
        s16 threshold;
        s16 multiplier;
        s16 current;
        s8 callback_index;
    } *state;

    state = (struct State *)(arg0 + 0xB0);
    if (*(s16 *)(arg0 + 0x1A) < state->threshold) {
        *(s8 *)(arg0 + 0x2C) = state->multiplier * *(s16 *)(arg0 + 0x1A);
    }
    if (D_800BE616 == 0 && state->current != -1 && state->callback_index != -1 &&
        state->current >= *(s16 *)(arg0 + 0x1A)) {
        D_8008F8E0[state->callback_index](arg0);
        state->current = -1;
    }
    func_1513170C(arg0, arg1);
}
void func_151A2C24(Vec3f *, Vec3f *, s16, s16, f32, f32, f32, s32,
    f32, f32, f32, f32, s16, s16, s16, s16, s16, s16, s8, u8, s32, u8);
void func_151A2A14(Vec3f *arg0, s16 arg1, s16 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6,
    f32 arg7, f32 arg8, f32 arg9, f32 arg10, s16 arg11, s16 arg12, s16 arg13,
    s16 arg14, s16 arg15, s16 arg16, s8 arg17, u8 arg18, s32 arg19) {
    func_151A2C24(arg0, NULL, arg1, arg2, arg3, arg4, arg5, arg6,
        arg7, arg8, arg9, arg10, arg11, arg12, arg13,
        arg14, arg15, arg16, arg17, arg18, arg19, 1);
}

void func_151A2AD4(Vec3f *arg0, Vec3f *arg1, f32 arg2, f32 arg3, s32 arg4,
    f32 arg5, f32 arg6, f32 arg7, f32 arg8, s16 arg9, s16 arg10,
    s16 arg11, s16 arg12, s16 arg13, s16 arg14, s8 arg15, u8 arg16,
    s32 arg17) {
    func_151A2C24(arg0, arg1, 0, 0, 0.0f, arg2, arg3, arg4,
        arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13,
        arg14, arg15, arg16, arg17, 0);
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
/* Call context: func_15143794: unique active project prototype */
void func_15143794(s16, s16, f32, void *);

void func_151A2BD0(Vec3f *arg0, s16 arg1, s16 arg2, f32 arg3, f32 arg4, Vec3f *arg5) {
    func_15143794(arg1, arg2, (1.0f - arg4) * arg3, arg5);
}
typedef struct Game1CE2F0EmitColors {
    u8 rgb[4][3];
} Game1CE2F0EmitColors;

extern Game1CE2F0EmitColors D_8008F8E8;

void func_151A2C24(Vec3f *position, Vec3f *origin, s16 arg2, s16 arg3, f32 arg4,
    f32 arg5, f32 arg6, s32 count, f32 speed, f32 arg9, f32 arg10, f32 arg11,
    s16 lifeBase, s16 lifeRange, s16 arg14, s16 arg15, s16 arg16, s16 arg17,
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
    if (arg16 < arg17) {
        minLife = arg16;
    } else {
        minLife = arg17;
    }
    t = 0.0f;
    step = 1.0f / count;
    while (count != 0) {
        s16 life;
        life = (func_150ADA20() % (u32)(lifeRange + 1)) + lifeBase;
        randA = func_150ADA20();
        randB = func_150ADA20();
        roll = func_150ADA68();
        func_15143794(randA & 0xFF, randB & 0xFF, roll * speed, &angles);
        emit(origin, arg2, arg3, arg4, t, &offset);
        colors = D_8008F8E8;
        pick = func_150ADA20() & 3;
        roll = func_150ADA68();
        randA = func_150ADA20();
        if (func_150ADA68() < 0.0802f) {
            randB = 0x19;
        } else {
            randB = -1;
        }
        func_151A26EC(position, &angles, &offset, arg9, (roll * arg11) + arg10,
            (arg6 * t) + arg5, life + minLife, (randA % (u32)(arg15 + 1)) + arg14,
            arg16, arg17, randB, eventIndex, colors.rgb[pick][0], colors.rgb[pick][1],
            colors.rgb[pick][2], owner, list);
        t += step;
        count--;
    }
}

typedef struct Game1CE2F0EmitterParticle {
    s32 field0;
    s32 field4;
    Vec3f position8;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    s16 field2C;
    s16 field2E;
    s16 field30;
    s16 field32;
    s32 field34;
    s32 field38;
    s16 field3C;
    s16 field3E;
    s16 field40;
    u8 fields42[23];
    s32 field5C;
    s32 field60;
    s16 field64;
    s16 field66;
    s16 field68;
    u8 field6A;
    f32 field6C;
    s8 fields70[4];
} Game1CE2F0EmitterParticle;

typedef struct Game1CE2F0EmitterOwner {
    u8 pad0;
    u8 field1;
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

void func_15152B38(void *, u8, s32, void *);
extern f32 D_800A8D30;
extern f32 D_800A8D34;
extern f32 D_800A8D38;

void func_151A2F0C(Game1CE2F0EmitterOwner *arg0) {
    Game1CE2F0EmitterParticle descriptor;

    descriptor.field0 = 8;
    descriptor.field4 = 6;
    descriptor.position8 = arg0->position40;
    if (arg0->flags68 & 0x1000) {
        descriptor.position8.x += arg0->offset4C.x;
        descriptor.position8.y += arg0->offset4C.y;
        descriptor.position8.z += arg0->offset4C.z;
    }
    descriptor.field14 = (arg0->field38 + arg0->field3C) * 0.5f * D_800A8D30;
    descriptor.field18 = (arg0->field38 + arg0->field3C) * 0.5f * D_800A8D34;
    descriptor.field1C = D_800A8D38;
    descriptor.field20 = 0.0f;
    descriptor.field24 = 8.0f;
    descriptor.field28 = 10.0f;
    descriptor.field2C = 0;
    descriptor.field2E = 0xFF;
    descriptor.field30 = -0x40;
    descriptor.field32 = 0x56;
    descriptor.field34 = 3;
    descriptor.field38 = 1;
    descriptor.field3C = 0x11;
    descriptor.field3E = 0x12;
    descriptor.field40 = 1;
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
    descriptor.field5C = 0x200005;
    descriptor.field60 = 0x60600;
    descriptor.field64 = 7;
    descriptor.field66 = 0x24;
    descriptor.field68 = 1;
    descriptor.field6A = 0;
    descriptor.field6C = 1.0f;
    descriptor.fields70[0] = -1;
    descriptor.fields70[1] = 0;
    descriptor.fields70[2] = -1;
    descriptor.fields70[3] = -1;
    func_15152B38(&descriptor, (s32) arg0->fieldC, (s32) arg0->field1, arg0);
}

/*
 * This unit's complete .data section, 0x8008F8E0-0x8008F8F4 plus end-of-object
 * padding to 0x8008F900: the callback table indexed by the state byte at 0xB6
 * and the four colours func_151A2C24 picks from.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void (*D_8008F8E0[])(u8 *) = {
    (void (*)(u8 *))func_151A2F0C,
    (void (*)(u8 *))func_151A3150,
};
Game1CE2F0EmitColors D_8008F8E8 = {
    { { 0x00, 0x00, 0x00 }, { 0x59, 0x00, 0x00 }, { 0xFF, 0xFF, 0xFF }, { 0x80, 0x80, 0x80 } },
};
