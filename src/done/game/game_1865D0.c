#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1865D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families.md
 */

s32 func_15159120(void *arg0, u8 arg1) {
    s32 var_v1;

    if ((arg1 == 2) || (arg1 == 3)) {
        var_v1 = 1;
    } else {
        if (*(f32 *)((u8 *)arg0 + 0x180) < (*(f32 *)((u8 *)arg0 + 0x118) - 35.0f)) {
            var_v1 = 1;
        } else {
            var_v1 = 0;
        }
    }
    return var_v1;
}
extern u8 D_800C35EA[2];

s32 func_15159184(void *arg0, u8 arg1) {
    s32 var_v1;

    if ((arg1 == 2) || (arg1 == 3)) {
        if (D_800C35EA[0] != 1) {
            var_v1 = 0;
        } else if ((*(f32 *)((u8 *)arg0 + 0x118) - 75.0f) < *(f32 *)((u8 *)arg0 + 0x18)) {
            var_v1 = 1;
        } else {
            var_v1 = 0;
        }
    } else {
        if ((*(f32 *)((u8 *)arg0 + 0x118) - 75.0f) < *(f32 *)((u8 *)arg0 + 0x18)) {
            var_v1 = 1;
        } else {
            var_v1 = 0;
        }
    }
    return var_v1;
}
s32 func_15159230(void *arg0, void *arg1, u8 arg2) {
    s32 var_v1;

    if ((*(f32 *)((u8 *)arg1 + 0) != *(f32 *)((u8 *)arg0 + 0x14)) || (*(f32 *)((u8 *)arg1 + 4) != *(f32 *)((u8 *)arg0 + 0x18)) || (*(f32 *)((u8 *)arg1 + 8) != *(f32 *)((u8 *)arg0 + 0x1C))) {
        if ((arg2 == 1) || (arg2 == 2)) {
            var_v1 = 2;
        } else {
            var_v1 = 1;
        }
    } else {
        var_v1 = 0;
    }
    return var_v1;
}
/* This unit's complete .data section, one half-word at 0x8008B040 plus
 * alignment to 0x8008B050.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u16 D_8008B040 = 0x3B3C;

s32 func_151592B8(void *arg0, u8 arg1) {
    s32 var_v1;
    s32 var_v0;
    union { u16 value; u8 bytes[2]; } data;

    if (arg1 == 0) {
        var_v0 = 0;
        data.value = D_8008B040;
        var_v1 = 1;
        do {
            if (*(u16 *)((u8 *)arg0 + 0x84) == data.bytes[var_v1--]) {
                var_v0 = 1;
            }
        } while ((var_v0 == 0) && (var_v1 >= 0));
    } else {
        var_v0 = 0;
    }
    if (var_v0 != 0) {
        var_v1 = 3;
    } else if (*(u8 *)((u8 *)arg0 + 0xAD) != 0) {
        var_v1 = 2;
    } else if (*(f32 *)((u8 *)arg0 + 0x28) != 0.0f) {
        var_v1 = 1;
    } else {
        var_v1 = 4;
    }
    return var_v1;
}
extern u8 D_800BE616;

s32 func_15159370(void *arg0, s8 *arg1) {
    u8 var_v1;
    u8 temp_v0;
    u8 temp_v0_2;

    var_v1 = 0;
    if (D_800BE616 != 0) {
        *(u8 *)arg1 = 0;
        var_v1 = 1;
    }
    if (*(u8 *)((u8 *)arg0 + 0x3B) == 1) {
        *(u8 *)arg1 = 0;
        var_v1 = 1;
    }
    temp_v0 = *(u8 *)((u8 *)arg0 + 5);
    if ((temp_v0 == 5) || (temp_v0 == 2)) {
        *(u8 *)arg1 = 1;
        var_v1 = 1;
    }
    temp_v0_2 = *(u8 *)((u8 *)arg0 + 4);
    switch (temp_v0_2) {
    case 8:
        *(u8 *)arg1 = 2;
        var_v1 = 1;
        break;
    case 10:
        *(u8 *)arg1 = 3;
        var_v1 = 1;
        break;
    case 41:
    case 42:
        *(u8 *)arg1 = 4;
        var_v1 = 1;
        break;
    }
    return var_v1;
}
/* Call context: func_1514ECE0: unique active declaration in the allowed source */
s32 func_1514ECE0();

u8 func_1515942C(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5) {
    s32 actual;
    void *sp38;
    u8 var_t2;
    s32 temp_v0;
    s32 var_a0;
    s32 var_a2;
    s32 var_a3;
    s32 var_t0;
    s32 var_t1;
    void *temp_a1;

    var_t2 = 0;
    if (func_1514ECE0(*(s32 *)((u8 *)arg0 + 0x2F4), 0x13, &sp38) == 0) {
        return 0U;
    }
    temp_a1 = *(void **)((u8 *)sp38 + 0x10);
    if (arg4 == -1) {
        var_t1 = 0x1E00;
    } else {
        var_t1 = 1 << (arg4 + 9);
    }
    if ((s16) arg3 == -1) {
        var_t0 = 0x1C0;
    } else {
        var_t0 = 1 << ((s16) arg3 + 6);
    }
    if (arg2 == -1) {
        var_a2 = 0x38;
    } else {
        var_a2 = 1 << (arg2 + 3);
    }
    if (arg1 == -1) {
        var_a3 = 7;
    } else {
        var_a3 = 1 << arg1;
    }
    if (arg5 == -1) {
        var_a0 = 0x3E000;
    } else {
        var_a0 = 1 << (arg5 + 0xD);
    }
    actual = (1 << (*(u8 *)((u8 *)temp_a1 + 0x2D) + 3)) | (1 << (*(u8 *)((u8 *)temp_a1 + 0x2E) + 6)) | (1 << (*(u8 *)((u8 *)temp_a1 + 0x2F) + 9)) | (1 << (*(u8 *)((u8 *)temp_a1 + 0x30) + 0xD)) | (1 << *(u8 *)((u8 *)temp_a1 + 0x2C));
    temp_v0 = var_a0 | var_a3 | var_a2 | var_t0 | var_t1;
    if (temp_v0 == (temp_v0 | actual)) {
        var_t2 = 1;
    }
    return var_t2;
}
u8 func_151596BC(u8 *, s32);
u8 func_151D8E20(void);
void func_151DBCBC(s32, f32, s16, s32, f32 *, u8, s32);
s32 func_15046C00(f32 *, u16, f32, u8 *);
s32 func_1514672C(f32 *);
extern f32 D_800A63A4;

u8 func_15159594(u8 *arg0, s32 arg1) {
    u8 result;
    s32 found;

    result = 1;
    if (func_151596BC(arg0, arg1) != 0) {
        if (*(f32 *)(arg0 + 0x5C) > 0.0f) {
            f32 position[3];

            position[0] = *(f32 *)(arg0 + 0x4C) + *(f32 *)(arg0 + 0x40);
            position[1] = *(f32 *)((u8 *)arg1 + 4);
            position[2] = *(f32 *)(arg0 + 0x54) + *(f32 *)(arg0 + 0x48);
            if (func_1514672C(position) == 0) {
                return 0;
            }
            found = func_15046C00(position, 0, *(f32 *)(arg0 + 0x44), arg0 + 0x80);
            if (found != 0) {
                position[1] = *(f32 *)(arg0 + 0x80);
                if (*(u8 *)(arg0 + 0x9D) == 3) {
                    func_151DBCBC(func_151D8E20() & 0xFF, *(f32 *)(arg0 + 0xA8) * D_800A63A4,
                                  0xFF, (s32)(arg0 + 0x84), position,
                                  *(u8 *)(arg0 + 0xC), *(u8 *)(arg0 + 1));
                }
                result = 0;
            }
        }
    } else {
        result = 0;
    }
    return result;
}
/* Call context: func_151423D8: unique active project prototype */
extern s32 D_800BE9E4;

u8 func_151596BC(u8 *arg0, s32 arg1) {
    u8 *motion = arg0 + 0xA8;
    f32 cosA;
    f32 cosB;
    u8 result;
    f32 scale;

    result = 1;
    *(u8 *)(arg0 + 0xAC) += *(s8 *)(arg0 + 0xAE) * D_800BE9E4;
    *(u8 *)(arg0 + 0xAD) += *(s8 *)(arg0 + 0xAF) * D_800BE9E4;
    cosA = func_151423D8(*(u8 *)(arg0 + 0xAC) - 0x40);
    cosB = func_151423D8(*(u8 *)(motion + 5) - 0x40);
    *(f32 *)(arg0 + 0x38) = *(f32 *)(motion + 8) * cosA + *(f32 *)motion;
    *(f32 *)(arg0 + 0x3C) = *(f32 *)(motion + 0xC) * cosB + *(f32 *)motion;
    if (*(f32 *)(arg0 + 0x5C) > 0.0f) {
        if (*(f32 *)(motion + 0x10) < *(f32 *)(arg0 + 0x5C)) {
            *(f32 *)(arg0 + 0x5C) = *(f32 *)(motion + 0x10);
        }
        scale = *(f32 *)(motion + 0x14) * *(f32 *)(arg0 + 0x5C);
        *(u8 *)(motion + 0x18) += *(u8 *)(motion + 0x1A) * D_800BE9E4;
        *(u8 *)(motion + 0x19) += *(u8 *)(motion + 0x1B) * D_800BE9E4;
        cosA = func_151423D8(*(u8 *)(motion + 0x18) - 0x40);
        cosB = func_151423D8(*(u8 *)(motion + 0x19) - 0x40);
        *(f32 *)(arg0 + 0x4C) = *(f32 *)(motion + 0x1C) * cosA * scale;
        *(f32 *)(arg0 + 0x54) = *(f32 *)(motion + 0x20) * cosB * scale;
    }
    if ((*(s32 *)(arg0 + 0x68) & 0x2000) &&
        (*(f32 *)(motion + 0x24) < *(f32 *)(arg0 + 0x44) + *(f32 *)(arg0 + 0x50))) {
        result = 0;
    }
    return result;
}

typedef struct {
    s32 flags, zero4;
    s16 texture, lifetime;
    s32 zeroC, zero10;
    u8 zero14, zero15, zero16, zero17, zero18, zero19, zero1A;
    u8 alpha, maximum, kind;
    s16 duration, period, zero22;
    f32 zero24, width, height;
    Vec3f position;
    f32 zero3C, zero40, zero44;
    Vec3f velocity;
    f32 rotation;
    s32 mode, unused5C;
    s8 field60, field61, field62, field63;
    u8 pad64[0xC];
} Game1865D0Particle;

typedef struct {
    f32 size;
    u8 phase0, phase1, step0, step1;
    f32 amount0, amount1, speed, damping;
    u8 phase2, phase3, step2, step3;
    f32 amount2, amount3, limit;
} Game1865D0ParticleMotion;

f32 func_150ADA68(void);
void *func_151303BC(void *, u8, s32);
void *func_10022EC0(void *, const void *, u32);
extern f32 D_800A63A8, D_800A63AC, D_800A63B0, D_800A63B4;
extern f32 D_800A63B8, D_800A63BC, D_800A63C0;

void *func_15159890(f32 *arg0, f32 *arg1, u8 arg2, u8 arg3) {
    Game1865D0Particle particle;
    void *result;
    Game1865D0ParticleMotion motion;

    particle.kind = 0x2F;
    particle.texture = 0xC01;
    particle.flags = 0x200005;
    particle.zero4 = 0;
    particle.zero1A = 0;
    particle.zero19 = 0;
    particle.zero18 = 0;
    particle.zero17 = 0;
    particle.zero16 = 0;
    particle.zero15 = 0;
    particle.zero14 = 0;
    particle.zero10 = 0;
    particle.zeroC = 0;
    particle.maximum = 0xFF;
    particle.zero22 = 0;
    particle.zero24 = 0.0f;
    particle.mode = 0x3207;
    particle.field60 = 5;
    particle.field61 = 5;
    particle.field62 = 4;
    particle.field63 = -1;
    particle.position = *(Vec3f *)arg0;
    particle.zero3C = 0.0f;
    particle.zero40 = 0.0f;
    particle.zero44 = 0.0f;
    motion.phase0 = 0;
    motion.phase1 = 0;
    motion.phase2 = 0;
    motion.phase3 = 0;
    motion.limit = 1000.0f;
    motion.speed = 4.0f;
    motion.damping = 0.25f;
    particle.velocity = *(Vec3f *)arg1;
    if (func_150ADA20() & 1) particle.mode |= 0x40;
    if (func_150ADA20() & 1) particle.mode |= 0x80;
    particle.lifetime = (func_150ADA20() % 25U) + 0x1E;
    particle.duration = 0x1E;
    particle.period = 8;
    particle.alpha = (func_150ADA20() % 101U) + 0x64;
    particle.height = func_150ADA68() * 20.0f + 49.0f;
    particle.width = particle.height;
    motion.size = particle.height;
    motion.step0 = (func_150ADA20() % 5U) + 4;
    motion.step1 = (func_150ADA20() % 5U) + 4;
    motion.amount0 = (func_150ADA68() * 0.25f + D_800A63A8) * motion.size;
    motion.amount1 = (func_150ADA68() * 0.25f + D_800A63AC) * motion.size;
    motion.step2 = (func_150ADA20() % 5U) + 4;
    motion.step3 = (func_150ADA20() % 5U) + 4;
    motion.amount2 = (func_150ADA68() * D_800A63B0 + D_800A63B4) * motion.size;
    motion.amount3 = (func_150ADA68() * D_800A63B8 + D_800A63BC) * motion.size;
    particle.rotation = (func_150ADA68() * 254.0f + 108.0f) * D_800A63C0;
    result = func_151303BC(&particle, 2, 0x28);
    if (result != NULL) {
        func_10022EC0((u8 *)result + 0xA8, &motion, 0x28);
    }
    return result;
}
void *func_15159890(f32 *, f32 *, u8, u8);

void func_15159BB0(f32 arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4, s32 arg5, void *arg6) {
    f32 position[3];
    f32 velocity[3];

    position[0] = arg0;
    position[1] = arg1;
    velocity[0] = 0.0f;
    velocity[1] = 0.0f;
    velocity[2] = 0.0f;
    position[2] = arg2;
    func_15159890(&position[0], &velocity[0], *(u8 *)((u8 *)arg6 + 0xC), *(u8 *)((u8 *)arg6 + 1));
}
typedef struct {
    f32 size;
    u8 phase0, phase1, step0, step1;
    f32 amount0, amount1;
    Vec3f offset;
    f32 angle, spin;
} Game159C08Motion;

f32 func_15047D60(f32);
f32 func_15047C00(f32);
void func_150A8050(void *, f32, f32, f32);
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
s32 func_151454BC(u8, f32, void *);
extern u8 D_800BE9EB;
extern f32 D_800BE9A4;

void func_15159C08(u8 *arg0) {
    f32 *emitter;
    Game1865D0Particle particle;
    Game159C08Motion motion;

    emitter = (f32 *)(arg0 + 0x28);
    if (!func_151454BC(D_800BE9EB, 3000.0f, emitter)) {
        return;
    }
    emitter[10] += (emitter[11] + func_150ADA68() * emitter[12]) * D_800BE9A4;
    if (emitter[10] > 1.0f) {
        f32 angle;
        f32 radius;
        f32 x;
        f32 z;
        f32 speed;
        f32 inv;
        f32 matrix[4][4];

        particle.kind = 0x2F;
        particle.texture = 0xC01;
        particle.flags = 0x200005;
        particle.zero4 = 0;
        particle.zero1A = 0;
        particle.zero19 = 0;
        particle.zero18 = 0;
        particle.zero17 = 0;
        particle.zero16 = 0;
        particle.zero15 = 0;
        particle.zero14 = 0;
        particle.zero10 = 0;
        particle.zeroC = 0;
        particle.maximum = 0xFF;
        particle.zero22 = 0;
        particle.zero24 = 0.0f;
        particle.mode = 0x1205;
        particle.field60 = 5;
        particle.field61 = 5;
        particle.field62 = 0xC;
        particle.field63 = -1;
        particle.position = *(Vec3f *)emitter;
        particle.zero3C = 0.0f;
        particle.zero40 = 0.0f;
        particle.zero44 = 0.0f;
        motion.phase0 = 0;
        motion.phase1 = 0;
        particle.rotation = 0.0f;
        do {
            angle = func_150ADA68() * 6.2831855f;
            radius = emitter[7] * func_150ADA68();
            x = func_15047D60(angle) * radius;
            z = func_15047C00(angle) * radius;
            func_150A8050(matrix, emitter[8], emitter[9], 0.0f);
            func_150A7960(matrix, x, 0.0f, z, &motion.offset.x, &motion.offset.y, &motion.offset.z);
            motion.angle = func_150ADA68() * 6.2831855f;
            motion.spin = (func_150ADA68() * 320.0f + -160.0f) * 0.001f;
            {
                f32 dist;
                f32 spread;
                s32 duration;
                void *result;

                speed = (func_150ADA68() * 161.0f + 446.0f) * 0.01f;
                inv = 1.0f / speed;
                dist = emitter[6] * inv;
                spread = (func_150ADA68() * 6596.0f + 2402.0f) * 0.1f * inv;
                particle.velocity.x = emitter[3] * speed;
                particle.velocity.y = emitter[4] * speed;
                particle.velocity.z = emitter[5] * speed;
                if (500.0f < dist) {
                    particle.lifetime = 500;
                } else {
                    particle.lifetime = spread * 0.5f + dist;
                }
                duration = (s16)spread;
                particle.period = 255 / duration;
                particle.mode &= ~0xC0;
                particle.duration = duration;
                if (func_150ADA20() & 1) particle.mode |= 0x40;
                if (func_150ADA20() & 1) particle.mode |= 0x80;
                particle.alpha = (func_150ADA20() % 51U) + 0x7C;
                particle.height = func_150ADA68() * 100.0f + 240.0f;
                particle.width = particle.height;
                motion.size = particle.height;
                motion.step0 = (func_150ADA20() % 5U) + 4;
                motion.step1 = (func_150ADA20() % 5U) + 4;
                motion.amount0 = (func_150ADA68() * 0.25f + 0.15f) * motion.size;
                motion.amount1 = (func_150ADA68() * 0.25f + 0.15f) * motion.size;
                result = func_151303BC(&particle, 2, 0x24);
                if (result != NULL) {
                    func_10022EC0((u8 *)result + 0xA8, &motion, 0x24);
                }
            }
            emitter[10] -= 1.0f;
        } while (emitter[10] > 1.0f);
    }
}

/* Call context: func_15047D60: unique active project prototype */
/* Call context: func_151423D8: unique active project prototype */
f32 func_15047D60(f32);
f32 func_15144B68(f32);                             /* extern */
extern f32 D_800BE9A4;
extern s32 D_800BE9E4;

s32 func_1515A11C(u8 *arg0, s32 arg1) {
    u8 *motion = arg0 + 0xA8;
    f32 cosA;
    f32 cosB;

    *(u8 *)(motion + 4) += *(s8 *)(motion + 6) * D_800BE9E4;
    *(u8 *)(motion + 5) += *(s8 *)(motion + 7) * D_800BE9E4;
    cosA = func_151423D8(*(u8 *)(motion + 4) - 0x40);
    cosB = func_151423D8(*(u8 *)(motion + 5) - 0x40);
    *(f32 *)(arg0 + 0x38) = *(f32 *)(motion + 8) * cosA + *(f32 *)motion;
    *(f32 *)(arg0 + 0x3C) = *(f32 *)(motion + 0xC) * cosB + *(f32 *)motion;
    {
        f32 angle;

        *(f32 *)(motion + 0x1C) += *(f32 *)(motion + 0x20) * D_800BE9A4;
        *(f32 *)(motion + 0x1C) = func_15144B68(*(f32 *)(motion + 0x1C));
        angle = func_15047D60(*(f32 *)(motion + 0x1C));
        *(f32 *)(arg0 + 0x4C) = *(f32 *)(motion + 0x10) * angle;
        *(f32 *)(arg0 + 0x50) = *(f32 *)(motion + 0x14) * angle;
        *(f32 *)(arg0 + 0x54) = *(f32 *)(motion + 0x18) * angle;
    }
    return 1;
}
typedef struct {
    f32 size;
    u8 phase0, phase1, step0, step1;
    f32 amount0, amount1;
    u8 phase2, phase3, step2, step3;
    f32 amount2, amount3, speed, limit;
} Game1865D0A238Motion;

typedef struct { u32 words[9]; } Game1865D0A238Collision;

extern f32 D_800A63E4, D_800A63E8, D_800A63EC, D_800A63F0;
extern f32 D_800A63F4, D_800A63F8, D_800A63FC, D_800A6400, D_800A6404;

void *func_1515A238(f32 *arg0, f32 *arg1, f32 arg2, f32 arg3,
                    Game1865D0A238Collision *arg4, f32 arg5,
                    s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10) {
    void *result;
    Game1865D0Particle particle;
    Game1865D0A238Motion motion;
    Game1865D0A238Collision collision;
    f32 amount;
    s32 first;

    particle.kind = 0x2F;
    particle.texture = 0x2203;
    particle.flags = 0x200005;
    particle.zero4 = 0;
    particle.zero1A = 0;
    particle.zero19 = 0;
    particle.zero18 = 0;
    particle.zero17 = 0;
    particle.zero16 = 0;
    particle.zero15 = 0;
    particle.zero14 = 0;
    particle.zero10 = 0;
    particle.zeroC = 0;
    particle.maximum = 0xFF;
    particle.zero22 = 0;
    particle.zero24 = 0.0f;
    if (func_150ADA20() & 1) first = 0x40;
    else first = 0;
    particle.mode = ((func_150ADA20() & 1) ? 0x80 : 0) | 0x1007 | first | 0x8000 | 0x4000;
    particle.field60 = 6;
    particle.field61 = 8;
    if (((u8 *)&arg8)[3] != 0) particle.field62 = 0x15;
    else particle.field62 = 0x14;
    particle.field63 = -1;
    ((s8 *)particle.pad64)[0] = -1;
    particle.position = *(Vec3f *)arg0;
    particle.zero3C = 0.0f;
    particle.zero40 = 0.0f;
    particle.zero44 = 0.0f;
    particle.duration = 1;
    particle.period = 0xFF;
    motion.size = arg5;
    particle.width = arg5;
    particle.height = arg5;
    motion.phase0 = func_150ADA20() & 0xFF;
    motion.phase1 = func_150ADA20() & 0xFF;
    motion.step0 = func_150ADA20() % 5U + 4;
    motion.step1 = func_150ADA20() % 5U + 4;
    motion.amount0 = (func_150ADA68() * 0.25f + D_800A63E4) * motion.size;
    amount = func_150ADA68() * 0.25f;
    motion.phase2 = 0;
    motion.phase3 = 0;
    motion.amount1 = (amount + D_800A63E8) * motion.size;
    motion.step2 = func_150ADA20() % 5U + 4;
    motion.step3 = func_150ADA20() % 5U + 4;
    motion.amount2 = (func_150ADA68() * D_800A63EC + D_800A63F0) * motion.size;
    motion.amount3 = (func_150ADA68() * D_800A63F4 + D_800A63F8) * motion.size;
    particle.velocity = *(Vec3f *)arg1;
    particle.pad64[1] = 0;
    particle.lifetime = ((s16 *)&arg6)[1];
    particle.alpha = ((u8 *)&arg7)[3];
    particle.rotation = arg2;
    motion.speed = arg3;
    if (arg1[0] != 0 || arg1[2] != 0) {
        motion.limit = D_800A63FC;
    } else {
        if (arg4 != 0) collision = *arg4;
        else ((u8 *)&collision)[0x1C] = 0;
        if (func_1514672C(arg0) != 0) {
            if (func_15046C00(arg0, 0, 19500.0, (u8 *)&collision) != 0) {
                arg4 = &collision;
                motion.limit = *(f32 *)&collision;
            } else motion.limit = D_800A6400;
        } else motion.limit = D_800A6404;
    }
    result = func_15130280(&particle, 2, (struct Game15D730CopyBlock *)arg4,
                           0x24, ((u8 *)&arg9)[3], arg10);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0xA8, &motion, 0x24);
    }
    return result;
}
/* Call context: func_151423D8: unique active project prototype */

s32 func_1515A60C(u8 *arg0, s32 arg1) {
    s32 var_v0;
    u8 *temp_s1;

    temp_s1 = (void *)(arg0 + 0xA8);
    *(f32 *)((u8 *)arg0 + 0x38) = *(f32 *)temp_s1 + *(f32 *)(temp_s1 + 8) * func_151423D8(*(u8 *)(arg0 + 0xAC) - 0x40);
    *(f32 *)((u8 *)arg0 + 0x3C) = *(f32 *)temp_s1 + *(f32 *)(temp_s1 + 0xC) * func_151423D8(*(u8 *)(temp_s1 + 5) - 0x40);
    *(f32 *)((u8 *)arg0 + 0x4C) = *(f32 *)(temp_s1 + 0x14) * func_151423D8(*(u8 *)(temp_s1 + 0x10) - 0x40);
    *(f32 *)((u8 *)arg0 + 0x54) = *(f32 *)(temp_s1 + 0x18) * func_151423D8(*(u8 *)(temp_s1 + 0x11) - 0x40);
    *(u8 *)(temp_s1 + 4) += *(s8 *)(temp_s1 + 6) * D_800BE9E4;
    *(u8 *)(temp_s1 + 5) += *(s8 *)(temp_s1 + 7) * D_800BE9E4;
    *(u8 *)(temp_s1 + 0x10) += *(u8 *)(temp_s1 + 0x12) * D_800BE9E4;
    *(u8 *)(temp_s1 + 0x11) += *(u8 *)(temp_s1 + 0x13) * D_800BE9E4;
    var_v0 = D_800BE9E4;
    if (var_v0 > 0) {
        do {
            var_v0 -= 1;
            *(f32 *)(arg0 + 0x58) *= *(f32 *)(temp_s1 + 0x1C);
            *(f32 *)(arg0 + 0x5C) *= *(f32 *)(temp_s1 + 0x1C);
            *(f32 *)(arg0 + 0x60) *= *(f32 *)(temp_s1 + 0x1C);
        } while (var_v0 > 0);
    }
    return 1;
}
s32 func_1515A60C(u8 *, s32);
f32 func_150ADA68(void);
extern f32 D_800A6408;
extern f32 D_800A640C;
extern f32 D_800A6410;

u8 func_1515A78C(u8 *arg0, s32 arg1) {
    Game1865D0A238Motion *motion = (Game1865D0A238Motion *)(arg0 + 0xA8);
    u8 result;
    f32 position[3];

    result = 1;
    func_1515A60C(arg0, arg1);
    if (*(f32 *)(arg0 + 0x5C) < 0.0f) {
        return 1;
    }
    position[0] = *(f32 *)(arg0 + 0x4C) + *(f32 *)(arg0 + 0x40);
    position[1] = *(f32 *)((u8 *)arg1 + 4);
    position[2] = *(f32 *)(arg0 + 0x54) + *(f32 *)(arg0 + 0x48);
    if (D_800A6408 == motion->limit) {
        if (func_1514672C(position) == 0) {
            return 0;
        }
        if (func_15046C00(position, 0, *(f32 *)(arg0 + 0x44), arg0 + 0x80) != 0) {
            position[1] = *(f32 *)(arg0 + 0x80);
            result = 0;
        }
    } else if (motion->limit <= *(f32 *)(arg0 + 0x44)) {
        position[1] = motion->limit;
        result = 0;
    }
    if (result == 0 && func_150ADA68() < D_800A640C && arg0[0x9D] == 3) {
        func_151DBCBC(func_151D8E20() & 0xFF, motion->size * D_800A6410,
                      arg0[0x2B], (s32)(arg0 + 0x84), position,
                      arg0[0xC], arg0[1]);
    }
    return result;
}
typedef struct Game1865D0State {
    u8 pad_0[0x2F4];
    s32 field_2F4;
} Game1865D0State;

s32 func_1514ECE0();

s32 func_1515A920(Game1865D0State *arg0, s32 *arg1) {
    void *sp1C;
    s32 temp_v1;

    if (func_1514ECE0(arg0->field_2F4, 0x13, &sp1C, arg0) == 0) {
        return 0;
    }
    temp_v1 = *(s32 *)((u8 *)sp1C + 0x10);
    *arg1 = temp_v1 + 0x34;
    return 1;
}
typedef struct Game1865D0A974Payload {
    u8 bytes[0x2C];
} Game1865D0A974Payload;

typedef struct Game1865D0A974Entry {
    u8 bytes[0x34];
} Game1865D0A974Entry;

typedef struct Game1865D0A974Descriptor {
    s8 field00;
    u8 pad01[3];
    void *owner;
    f32 field08;
    f32 field0C;
    f32 zero10;
    f32 zero14;
    f32 zero18;
    f32 zero1C;
    f32 zero20;
    u8 field24;
    s8 field25;
    u8 field26;
    u8 pad27;
} Game1865D0A974Descriptor;

typedef struct Game1865D0A974Locals {
    Game1865D0A974Payload payload;
    u8 pad2C[8];
    Game1865D0A974Descriptor descriptor;
} Game1865D0A974Locals;

extern Game1865D0A974Entry D_800A636C[];
void *func_151A8B20(void *, s16, s32, u8, s32);
void *func_10022EC0(void *, const void *, u32);

void func_1515A974(void *arg0, s32 arg1) {
    typedef struct { u8 bytes[4]; } Byte4;
    typedef struct { s32 words[10]; } Copy40;
    Game1865D0A974Descriptor descriptor;
    Game1865D0A974Entry *temp_v0;
    void *result;
    Game1865D0A974Payload payload;
    u8 temp_v1;

    temp_v1 = *(u8 *)((u8 *)arg0 + 0x1F);
    if (temp_v1 > 0) {
        return;
    }
    temp_v0 = &D_800A636C[temp_v1];
    descriptor.field00 = 0xF;
    descriptor.owner = arg0;
    descriptor.field08 = *(f32 *)&temp_v0->bytes[0];
    descriptor.field0C = *(f32 *)&temp_v0->bytes[4];
    descriptor.field24 = 0;
    descriptor.field25 = -1;
    descriptor.field26 = 2;
    descriptor.zero10 = 0.0f;
    descriptor.zero14 = 0.0f;
    descriptor.zero18 = 0.0f;
    descriptor.zero1C = 0.0f;
    descriptor.zero20 = 0.0f;
    *(Byte4 *)&payload.bytes[0] = *(Byte4 *)&temp_v0->bytes[8];
    *(Copy40 *)&payload.bytes[4] = *(Copy40 *)&temp_v0->bytes[0xC];
    result = func_151A8B20(&descriptor, -1, 0x2C, 0xFF, 0);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x80, &payload, 0x2C);
    }
}
typedef struct {
    s32 words[10];
} Game1865D0Copy40;

typedef struct Game1865D0Copy12 {
    s32 words[3];
} Game1865D0Copy12;

typedef struct Game1865D0Arg {
    u8 pad0;
    u8 value1;
    u8 pad2[0xA];
    u8 valueC;
    u8 padD[0x73];
    s16 base;
    s16 range;
    Game1865D0Copy40 copied;
} Game1865D0Arg;

typedef struct {
    f32 zero;
    Game1865D0Copy12 input;
    f32 scale;
    Game1865D0Copy40 copied;
} Game1865D0Spawn;

void *func_10022EC0(void *, const void *, u32);

void func_1515AA84(Game1865D0Arg *arg0, Game1865D0Copy12 *arg1, f32 arg2, s32 arg3) {
    typedef struct { s16 base; s16 range; } Range;
    Game1865D0Spawn spawn;
    Range *range = (Range *)((u8 *)arg0 + 0x80);
    void *result;

    spawn.zero = 0.0f;
    spawn.input = *arg1;
    spawn.scale = arg2;
    spawn.copied = arg0->copied;
    result = func_15149130((s16)((func_150ADA20() % (u32)(range->range + 1)) + range->base), -1, 0x3F, -1, 1, 0, 0x3C,
                          arg0->valueC, arg0->value1);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x28, &spawn, 0x3C);
    }
}
typedef struct Game1865D0AB88Descriptor {
    s32 field00, field04;
    s16 field08, field0A;
    s32 field0C, field10;
    u8 field14, field15, field16, field17;
    u8 field18, field19, field1A, field1B, field1C, field1D;
    s16 field1E, field20, field22;
    f32 field24, scaleY, scaleX;
    Vec3f position;
    f32 x3C, y40, z44, x48, y4C, z50, field54;
    s32 flags, field5C;
    s8 field60, field61, field62, field63, field64, field65;
    u8 pad66[10];
} Game1865D0AB88Descriptor;

typedef struct Game1865D0AB88State {
    f32 pending;
    Vec3f position;
    f32 limit;
    f32 rateBase, rateRange;
    f32 sizeBase, sizeRange;
    f32 rotationBase, rotationRange;
    f32 speed, damping;
    u8 alphaBase, alphaRange;
    u8 color[3];
} Game1865D0AB88State;


void func_1515AB88(void *arg0) {
    void *result;
    Game1865D0AB88Descriptor packet;
    Game1865D0ParticleMotion motion;
    Game1865D0AB88State *state;

    state = (Game1865D0AB88State *)((u8 *)arg0 + 0x28);
    state->pending += (state->rateBase + func_150ADA68() * state->rateRange) * D_800BE9A4;
    if (state->pending > 1.0f) {
        s32 first;

        motion.phase0 = 0;
        motion.phase1 = 0;
        motion.phase2 = 0;
        motion.phase3 = 0;
        motion.speed = state->speed;
        motion.damping = state->damping;
        motion.limit = state->limit;
        packet.field1D = 0x2F;
        packet.field08 = 0x4403;
        packet.field00 = 0x200005;
        packet.field04 = 0x9F0600;
        packet.field0A = 0x12C;
        packet.field0C = 0;
        packet.field10 = 0;
        packet.field18 = 0xFF;
        packet.field19 = 0xFF;
        packet.field1A = 0xFF;
        packet.field17 = 0xFF;
        packet.field14 = state->color[0];
        packet.field15 = state->color[1];
        packet.field16 = state->color[2];
        packet.field1C = 0xFF;
        packet.position = state->position;
        packet.x48 = 0.0f;
        packet.y4C = 0.0f;
        packet.z50 = 0.0f;
        packet.field1E = 1;
        packet.field20 = 0xFF;
        packet.field22 = 1;
        packet.field24 = 1.0f;
        packet.field60 = 6;
        packet.field61 = 9;
        packet.field62 = 4;
        packet.field63 = -1;
        packet.field64 = -1;
        packet.field65 = 0;
        packet.x3C = 0.0f;
        packet.y40 = 0.0f;
        packet.z44 = 0.0f;
        do {
            motion.step0 = func_150ADA20() % 5U + 4;
            motion.step1 = func_150ADA20() % 5U + 4;
            motion.size = packet.scaleY = packet.scaleX = func_150ADA68() * state->sizeRange + state->sizeBase;
            motion.amount0 = (func_150ADA68() * 0.25f + 0.15f) * motion.size;
            motion.amount1 = (func_150ADA68() * 0.25f + 0.15f) * motion.size;
            motion.step2 = func_150ADA20() % 5U + 4;
            motion.step3 = func_150ADA20() % 5U + 4;
            motion.amount2 = (func_150ADA68() * 0.1f + 0.08f) * motion.size;
            motion.amount3 = (func_150ADA68() * 0.1f + 0.08f) * motion.size;
            packet.field54 = func_150ADA68() * state->rotationRange + state->rotationBase;
            packet.field1B = func_150ADA20() % (u32)(state->alphaRange + 1) + state->alphaBase;
            if (func_150ADA20() & 1) {
                first = 0x40;
            } else {
                first = 0;
            }
            packet.flags = ((func_150ADA20() & 1) ? 0x80 : 0) | 6 | first | 0x1000 | 0x2000 | 0x4000 | 0x8000;
            result = func_15130280(&packet, 2, NULL, 0x28, *((u8 *)arg0 + 0xC), *((u8 *)arg0 + 1));
            if (result != NULL) {
                func_10022EC0((u8 *)result + 0xA8, &motion, sizeof(motion));
            }
            state->pending -= 1.0f;
        } while (state->pending > 1.0f);
    }
}
