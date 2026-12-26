#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1865D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families.md
 */

s32 func_15159120(struct127 *arg0, u8 arg1) {
    s32 var_v1;

    if ((arg1 == 2) || (arg1 == 3)) {
        var_v1 = 1;
    } else {
        if (arg0->groundY < (arg0->waterY - 35.0f)) {
            var_v1 = 1;
        } else {
            var_v1 = 0;
        }
    }
    return var_v1;
}

s32 func_15159184(struct127 *arg0, u8 arg1) {
    s32 var_v1;

    if ((arg1 == 2) || (arg1 == 3)) {
        if (D_800C35EA[0] != 1) {
            var_v1 = 0;
        } else if ((arg0->waterY - 75.0f) < arg0->y_position) {
            var_v1 = 1;
        } else {
            var_v1 = 0;
        }
    } else {
        if ((arg0->waterY - 75.0f) < arg0->y_position) {
            var_v1 = 1;
        } else {
            var_v1 = 0;
        }
    }
    return var_v1;
}
s32 func_15159230(struct127 *arg0, Vec3f *arg1, u8 arg2) {
    s32 var_v1;

    if ((arg0->x_position != arg1->x) || (arg0->y_position != arg1->y) || (arg0->z_position != arg1->z)) {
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

s32 func_151592B8(struct127 *arg0, u8 arg1) {
    s32 var_v1;
    s32 var_v0;
    union { u16 value; u8 bytes[2]; } data;

    if (arg1 == 0) {
        var_v0 = 0;
        data.value = D_8008B040;
        var_v1 = 1;
        do {
            if (arg0->animationId.uh == data.bytes[var_v1--]) {
                var_v0 = 1;
            }
        } while ((var_v0 == 0) && (var_v1 >= 0));
    } else {
        var_v0 = 0;
    }
    if (var_v0 != 0) {
        var_v1 = 3;
    } else if (arg0->in_water != 0) {
        var_v1 = 2;
    } else if (arg0->heightAboveGround != 0.0f) {
        var_v1 = 1;
    } else {
        var_v1 = 4;
    }
    return var_v1;
}

s32 func_15159370(struct127 *arg0, s8 *arg1) {
    u8 var_v1;
    u8 temp_v0;
    u8 temp_v0_2;

    var_v1 = 0;
    if (D_800BE616 != 0) {
        *(u8 *)arg1 = 0;
        var_v1 = 1;
    }
    if (arg0->unique_id == 1) {
        *(u8 *)arg1 = 0;
        var_v1 = 1;
    }
    temp_v0 = arg0->drawType;
    if ((temp_v0 == 5) || (temp_v0 == 2)) {
        *(u8 *)arg1 = 1;
        var_v1 = 1;
    }
    temp_v0_2 = arg0->id;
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

u8 func_1515942C(struct127 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5) {
    s32 actual;
    AttachedEffect *sp38;
    u8 var_t2;
    s32 temp_v0;
    s32 var_a0;
    s32 var_a2;
    s32 var_a3;
    s32 var_t0;
    s32 var_t1;
    ActorStateEffect *temp_a1;

    var_t2 = 0;
    if (func_1514ECE0(arg0->attachedEffects, 0x13, &sp38) == 0) {
        return 0U;
    }
    temp_a1 = sp38->object;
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
    actual = (1 << (temp_a1->state[1] + 3)) | (1 << (temp_a1->state[2] + 6)) | (1 << (temp_a1->state[3] + 9)) | (1 << (temp_a1->state[4] + 0xD)) | (1 << temp_a1->state[0]);
    temp_v0 = var_a0 | var_a3 | var_a2 | var_t0 | var_t1;
    if (temp_v0 == (temp_v0 | actual)) {
        var_t2 = 1;
    }
    return var_t2;
}
u8 func_151596BC(SpriteEffect *, Vec3f *);
u8 func_151D8E20(void);
void func_151DBCBC(s32, f32, s16, s32, f32 *, u8, s32);
s32 func_15046C00(f32 *, u16, f32, u8 *);
s32 func_1514672C(f32 *);

typedef struct {
    f32 size;
    u8 phase0, phase1;
    s8 step0, step1;
    f32 amount0, amount1, speed, damping;
    u8 phase2, phase3, step2, step3;
    f32 amount2, amount3, limit;
} Game1865D0ParticleMotion;

u8 func_15159594(SpriteEffect *arg0, Vec3f *arg1) {
    u8 result;
    s32 found;

    result = 1;
    if (func_151596BC(arg0, arg1) != 0) {
        if (arg0->velocity.y > 0.0f) {
            f32 position[3];

            position[0] = arg0->position.x + arg0->offset.x;
            position[1] = arg1->y;
            position[2] = arg0->position.z + arg0->offset.z;
            if (func_1514672C(position) == 0) {
                return 0;
            }
            found = func_15046C00(position, 0, arg0->position.y, (u8 *)&arg0->ground);
            if (found != 0) {
                position[1] = arg0->ground.height;
                if (arg0->ground.active == 3) {
                    func_151DBCBC(func_151D8E20() & 0xFF, ((Game1865D0ParticleMotion *)(arg0 + 1))->size * 0.2f,
                                  0xFF, (s32)arg0->ground.points, position,
                                  arg0->unk_0C, arg0->link.group);
                }
                result = 0;
            }
        }
    } else {
        result = 0;
    }
    return result;
}
/* Call context: effect_cos_byte: unique active project prototype */

u8 func_151596BC(SpriteEffect *arg0, Vec3f *arg1) {
    Game1865D0ParticleMotion *motion = (Game1865D0ParticleMotion *)(arg0 + 1);
    f32 cosA;
    f32 cosB;
    u8 result;
    f32 scale;

    result = 1;
    motion->phase0 += motion->step0 * gFrameTicks;
    motion->phase1 += motion->step1 * gFrameTicks;
    cosA = effect_cos_byte(motion->phase0 - 0x40);
    cosB = effect_cos_byte(motion->phase1 - 0x40);
    arg0->halfWidth = motion->size + motion->amount0 * cosA;
    arg0->halfHeight = motion->size + motion->amount1 * cosB;
    if (arg0->velocity.y > 0.0f) {
        if (motion->speed < arg0->velocity.y) {
            arg0->velocity.y = motion->speed;
        }
        scale = arg0->velocity.y * motion->damping;
        motion->phase2 += motion->step2 * gFrameTicks;
        motion->phase3 += motion->step3 * gFrameTicks;
        cosA = effect_cos_byte(motion->phase2 - 0x40);
        cosB = effect_cos_byte(motion->phase3 - 0x40);
        arg0->offset.x = motion->amount2 * cosA * scale;
        arg0->offset.z = motion->amount3 * cosB * scale;
    }
    if ((arg0->flags & 0x2000) &&
        (motion->limit < arg0->offset.y + arg0->position.y)) {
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

f32 func_150ADA68(void);
void *func_151303BC(void *, u8, s32);
void *memcpy(void *, const void *, u32);

void *func_15159890(f32 *arg0, f32 *arg1, u8 arg2, u8 arg3) {
    Game1865D0Particle particle;
    SpriteEffect *result;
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
    motion.amount0 = (func_150ADA68() * 0.25f + 0.15f) * motion.size;
    motion.amount1 = (func_150ADA68() * 0.25f + 0.15f) * motion.size;
    motion.step2 = (func_150ADA20() % 5U) + 4;
    motion.step3 = (func_150ADA20() % 5U) + 4;
    motion.amount2 = (func_150ADA68() * 0.1f + 0.08f) * motion.size;
    motion.amount3 = (func_150ADA68() * 0.1f + 0.08f) * motion.size;
    particle.rotation = (func_150ADA68() * 254.0f + 108.0f) * 0.001f;
    result = func_151303BC(&particle, 2, 0x28);
    if (result != NULL) {
        memcpy(result + 1, &motion, 0x28);
    }
    return result;
}
void *func_15159890(f32 *, f32 *, u8, u8);

void func_15159BB0(f32 arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4, s32 arg5, BloodTrailEffect *arg6) {
    f32 position[3];
    f32 velocity[3];

    position[0] = arg0;
    position[1] = arg1;
    velocity[0] = 0.0f;
    velocity[1] = 0.0f;
    velocity[2] = 0.0f;
    position[2] = arg2;
    func_15159890(&position[0], &velocity[0], arg6->unk_0C, arg6->link.group);
}
typedef struct {
    f32 size;
    u8 phase0, phase1;
    s8 step0, step1;
    f32 amount0, amount1;
    Vec3f offset;
    f32 angle, spin;
} Game159C08Motion;

f32 func_15047D60(f32);
f32 func_15047C00(f32);
void func_150A8050(void *, f32, f32, f32);
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
s32 func_151454BC(u8, f32, void *);

void func_15159C08(TimedEffect *arg0) {
    f32 *emitter;
    Game1865D0Particle particle;
    Game159C08Motion motion;

    emitter = (f32 *)(arg0 + 1);
    if (!func_151454BC(D_800BE9EB, 3000.0f, emitter)) {
        return;
    }
    emitter[10] += (emitter[11] + func_150ADA68() * emitter[12]) * gFrameTimeStep;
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
                SpriteEffect *result;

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
                    memcpy(result + 1, &motion, 0x24);
                }
            }
            emitter[10] -= 1.0f;
        } while (emitter[10] > 1.0f);
    }
}

/* Call context: func_15047D60: unique active project prototype */
/* Call context: effect_cos_byte: unique active project prototype */
f32 func_15047D60(f32);
f32 math_wrap_two_pi(f32);                             /* extern */

s32 func_1515A11C(SpriteEffect *arg0, s32 arg1) {
    Game159C08Motion *motion = (Game159C08Motion *)(arg0 + 1);
    f32 cosA;
    f32 cosB;

    motion->phase0 += motion->step0 * gFrameTicks;
    motion->phase1 += motion->step1 * gFrameTicks;
    cosA = effect_cos_byte(motion->phase0 - 0x40);
    cosB = effect_cos_byte(motion->phase1 - 0x40);
    arg0->halfWidth = motion->size + motion->amount0 * cosA;
    arg0->halfHeight = motion->size + motion->amount1 * cosB;
    {
        f32 angle;

        motion->angle += motion->spin * gFrameTimeStep;
        motion->angle = math_wrap_two_pi(motion->angle);
        angle = func_15047D60(motion->angle);
        arg0->offset.x = motion->offset.x * angle;
        arg0->offset.y = motion->offset.y * angle;
        arg0->offset.z = motion->offset.z * angle;
    }
    return 1;
}
typedef struct {
    f32 size;
    u8 phase0, phase1;
    s8 step0, step1;
    f32 amount0, amount1;
    u8 phase2, phase3, step2, step3;
    f32 amount2, amount3, speed, limit;
} Game1865D0A238Motion;

typedef struct Game1865D0A238Collision { u32 words[9]; } Game1865D0A238Collision;

void *func_1515A238(f32 *arg0, f32 *arg1, f32 rotation, f32 speed,
                    Game1865D0A238Collision *arg4, f32 arg5,
                    s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 group) {
    SpriteEffect *result;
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
    *(s8 *)particle.pad64 = -1;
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
    motion.amount0 = (func_150ADA68() * 0.25f + 0.15f) * motion.size;
    amount = func_150ADA68() * 0.25f;
    motion.phase2 = 0;
    motion.phase3 = 0;
    motion.amount1 = (amount + 0.15f) * motion.size;
    motion.step2 = func_150ADA20() % 5U + 4;
    motion.step3 = func_150ADA20() % 5U + 4;
    motion.amount2 = (func_150ADA68() * 0.1f + 0.08f) * motion.size;
    motion.amount3 = (func_150ADA68() * 0.1f + 0.08f) * motion.size;
    particle.velocity = *(Vec3f *)arg1;
    particle.pad64[1] = 0;
    particle.lifetime = ((s16 *)&arg6)[1];
    particle.alpha = ((u8 *)&arg7)[3];
    particle.rotation = rotation;
    motion.speed = speed;
    if (arg1[0] != 0 || arg1[2] != 0) {
        motion.limit = -99999.9f;
    } else {
        if (arg4 != 0) collision = *arg4;
        else ((Game71820Hit *)&collision)->flags = 0;
        if (func_1514672C(arg0) != 0) {
            if (func_15046C00(arg0, 0, 19500.0, (u8 *)&collision) != 0) {
                arg4 = &collision;
                motion.limit = *(f32 *)&collision;
            } else motion.limit = 10000.0f;
        } else motion.limit = 10000.0f;
    }
    result = func_15130280(&particle, 2, (struct Game15D730CopyBlock *)arg4,
                           0x24, ((u8 *)&arg9)[3], group);
    if (result != 0) {
        memcpy(result + 1, &motion, 0x24);
    }
    return result;
}
/* Call context: effect_cos_byte: unique active project prototype */

s32 func_1515A60C(SpriteEffect *arg0, Vec3f *arg1) {
    s32 var_v0;
    Game1865D0A238Motion *temp_s1;

    temp_s1 = (Game1865D0A238Motion *)(arg0 + 1);
    arg0->halfWidth = temp_s1->size + temp_s1->amount0 * effect_cos_byte(temp_s1->phase0 - 0x40);
    arg0->halfHeight = temp_s1->size + temp_s1->amount1 * effect_cos_byte(temp_s1->phase1 - 0x40);
    arg0->offset.x = temp_s1->amount2 * effect_cos_byte(temp_s1->phase2 - 0x40);
    arg0->offset.z = temp_s1->amount3 * effect_cos_byte(temp_s1->phase3 - 0x40);
    temp_s1->phase0 += temp_s1->step0 * gFrameTicks;
    temp_s1->phase1 += temp_s1->step1 * gFrameTicks;
    temp_s1->phase2 += temp_s1->step2 * gFrameTicks;
    temp_s1->phase3 += temp_s1->step3 * gFrameTicks;
    var_v0 = gFrameTicks;
    if (var_v0 > 0) {
        do {
            var_v0 -= 1;
            arg0->velocity.x *= temp_s1->speed;
            arg0->velocity.y *= temp_s1->speed;
            arg0->velocity.z *= temp_s1->speed;
        } while (var_v0 > 0);
    }
    return 1;
}
s32 func_1515A60C(SpriteEffect *, Vec3f *);
f32 func_150ADA68(void);

u8 func_1515A78C(SpriteEffect *arg0, Vec3f *arg1) {
    Game1865D0A238Motion *motion = (Game1865D0A238Motion *)(arg0 + 1);
    u8 result;
    f32 position[3];

    result = 1;
    func_1515A60C(arg0, arg1);
    if (arg0->velocity.y < 0.0f) {
        return 1;
    }
    position[0] = arg0->position.x + arg0->offset.x;
    position[1] = arg1->y;
    position[2] = arg0->position.z + arg0->offset.z;
    if (-99999.9f == motion->limit) {
        if (func_1514672C(position) == 0) {
            return 0;
        }
        if (func_15046C00(position, 0, arg0->position.y, (u8 *)&arg0->ground) != 0) {
            position[1] = arg0->ground.height;
            result = 0;
        }
    } else if (motion->limit <= arg0->position.y) {
        position[1] = motion->limit;
        result = 0;
    }
    if (result == 0 && func_150ADA68() < 0.2f && arg0->ground.active == 3) {
        func_151DBCBC(func_151D8E20() & 0xFF, motion->size * 0.2f,
                      arg0->alpha, (s32)arg0->ground.points, position,
                      arg0->unk_0C, arg0->link.group);
    }
    return result;
}
s32 func_1514ECE0();

s32 func_1515A920(struct127 *arg0, s32 *arg1) {
    AttachedEffect *sp1C;
    s32 temp_v1;

    if (func_1514ECE0(arg0->attachedEffects, 0x13, &sp1C, arg0) == 0) {
        return 0;
    }
    temp_v1 = (s32)sp1C->object;
    *arg1 = temp_v1 + 0x34;
    return 1;
}
typedef struct Game1865D0A974Payload {
    u8 bytes[0x2C];
} Game1865D0A974Payload;

typedef struct Game1865D0A974Descriptor {
    s8 field00;
    u8 pad01[3];
    void *owner;
    f32 rate;
    f32 randomRate;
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

void *func_151A8B20(void *, s16, s32, u8, s32);
void *memcpy(void *, const void *, u32);

/* An entry of D_8008F984: func_151A9060 calls it with the trigger zone and the number of the entry. */
void func_1515A974(struct178 *zone, s32 arg1) {
    typedef struct { u8 bytes[4]; } Byte4;
    typedef struct { s32 words[10]; } Copy40;
    Game1865D0A974Descriptor descriptor;
    const Game1865D0EmitterPreset *temp_v0;
    ScatterEffect *result;
    Game1865D0A974Payload payload;
    u8 temp_v1;

    temp_v1 = zone->unk_1C.ub[3];
    if (temp_v1 > 0) {
        return;
    }
    temp_v0 = &D_800A636C[temp_v1];
    descriptor.field00 = 0xF;
    descriptor.owner = zone;
    descriptor.rate = temp_v0->rate;
    descriptor.randomRate = temp_v0->randomRate;
    descriptor.field24 = 0;
    descriptor.field25 = -1;
    descriptor.field26 = 2;
    descriptor.zero10 = 0.0f;
    descriptor.zero14 = 0.0f;
    descriptor.zero18 = 0.0f;
    descriptor.zero1C = 0.0f;
    descriptor.zero20 = 0.0f;
    *(Byte4 *)&payload.bytes[0] = *(Byte4 *)&temp_v0->lifeBase;
    *(Copy40 *)&payload.bytes[4] = *(Copy40 *)&temp_v0->rateBase;
    result = func_151A8B20(&descriptor, -1, 0x2C, 0xFF, 0);
    if (result != 0) {
        memcpy(result + 1, &payload, 0x2C);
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
    u8 group;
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

void *memcpy(void *, const void *, u32);

void func_1515AA84(Game1865D0Arg *arg0, Game1865D0Copy12 *arg1, f32 scale, s32 arg3) {
    /* The base and range members of Game1865D0Arg. The code keeps their address in a register, so it reads them here. */
    typedef struct { s16 base; s16 range; } Game1865D0DurationRange;
    Game1865D0Spawn spawn;
    Game1865D0DurationRange *range = (Game1865D0DurationRange *)&arg0->base;
    TimedEffect *result;

    spawn.zero = 0.0f;
    spawn.input = *arg1;
    spawn.scale = scale;
    spawn.copied = arg0->copied;
    result = timer_callback_object_create((s16)((func_150ADA20() % (u32)(range->range + 1)) + range->base), -1, 0x3F, -1, 1, 0, 0x3C,
                          arg0->valueC, arg0->group);
    if (result != 0) {
        memcpy(result + 1, &spawn, 0x3C);
    }
}
typedef struct Game1865D0AB88Descriptor {
    s32 geometrySet, geometryClear;
    s16 modes, timer;
    s32 frame, frameSpeed;
    u8 red, green, blue, colorAlpha;
    u8 red2, green2, blue2, alpha, intensity, texture;
    s16 fadeTime, fadeRate, field22;
    f32 field24, halfWidth, halfHeight;
    Vec3f position;
    f32 offsetX, offsetY, offsetZ, velocityX, velocityY, velocityZ, gravity;
    s32 flags, visibility;
    s8 field60, field61, updateCallback, expiredCallback, drawCallback, callbackSet;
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


void func_1515AB88(TimedEffect *arg0) {
    SpriteEffect *result;
    Game1865D0AB88Descriptor packet;
    Game1865D0ParticleMotion motion;
    Game1865D0AB88State *state;

    state = (Game1865D0AB88State *)(arg0 + 1);
    state->pending += (state->rateBase + func_150ADA68() * state->rateRange) * gFrameTimeStep;
    if (state->pending > 1.0f) {
        s32 first;

        motion.phase0 = 0;
        motion.phase1 = 0;
        motion.phase2 = 0;
        motion.phase3 = 0;
        motion.speed = state->speed;
        motion.damping = state->damping;
        motion.limit = state->limit;
        packet.texture = 0x2F;
        packet.modes = 0x4403;
        packet.geometrySet = 0x200005;
        packet.geometryClear = 0x9F0600;
        packet.timer = 0x12C;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.red2 = 0xFF;
        packet.green2 = 0xFF;
        packet.blue2 = 0xFF;
        packet.colorAlpha = 0xFF;
        packet.red = state->color[0];
        packet.green = state->color[1];
        packet.blue = state->color[2];
        packet.intensity = 0xFF;
        packet.position = state->position;
        packet.velocityX = 0.0f;
        packet.velocityY = 0.0f;
        packet.velocityZ = 0.0f;
        packet.fadeTime = 1;
        packet.fadeRate = 0xFF;
        packet.field22 = 1;
        packet.field24 = 1.0f;
        packet.field60 = 6;
        packet.field61 = 9;
        packet.updateCallback = 4;
        packet.expiredCallback = -1;
        packet.drawCallback = -1;
        packet.callbackSet = 0;
        packet.offsetX = 0.0f;
        packet.offsetY = 0.0f;
        packet.offsetZ = 0.0f;
        do {
            motion.step0 = func_150ADA20() % 5U + 4;
            motion.step1 = func_150ADA20() % 5U + 4;
            motion.size = packet.halfWidth = packet.halfHeight = func_150ADA68() * state->sizeRange + state->sizeBase;
            motion.amount0 = (func_150ADA68() * 0.25f + 0.15f) * motion.size;
            motion.amount1 = (func_150ADA68() * 0.25f + 0.15f) * motion.size;
            motion.step2 = func_150ADA20() % 5U + 4;
            motion.step3 = func_150ADA20() % 5U + 4;
            motion.amount2 = (func_150ADA68() * 0.1f + 0.08f) * motion.size;
            motion.amount3 = (func_150ADA68() * 0.1f + 0.08f) * motion.size;
            packet.gravity = func_150ADA68() * state->rotationRange + state->rotationBase;
            packet.alpha = func_150ADA20() % (u32)(state->alphaRange + 1) + state->alphaBase;
            if (func_150ADA20() & 1) {
                first = 0x40;
            } else {
                first = 0;
            }
            packet.flags = ((func_150ADA20() & 1) ? 0x80 : 0) | 6 | first | 0x1000 | 0x2000 | 0x4000 | 0x8000;
            result = func_15130280(&packet, 2, NULL, 0x28, arg0->unk_0C, arg0->link.group);
            if (result != NULL) {
                memcpy(result + 1, &motion, sizeof(motion));
            }
            state->pending -= 1.0f;
        } while (state->pending > 1.0f);
    }
}
