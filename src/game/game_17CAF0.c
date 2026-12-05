#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_17CAF0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_emission_descriptor_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15152520
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

f32 func_15144A74(void *, void *);                  /* extern */
s32 func_15144E80(void *, void *, void *, void *);  /* extern */
s32 func_15145128(f32 *, f32 *, f32 *, f32 *);      /* extern */

void func_1514F640(s32 arg0, u8 *arg1) {

    *(s8 *)((u8 *)arg1 + 0) = 2;
    *(f32 *)((u8 *)arg1 + 0x28) = (f32) *(f32 *)(arg0 + 0x20);
    if ((func_15144E80((void *)(arg0 + 0xC), arg1 + 0x10, arg1 + 0x1C, (arg1 + 4)) != 0) && (func_15144A74((arg1 + 4), (void *)arg0) < 0.0f)) {
        *(f32 *)((u8 *)arg1 + 4) = (f32) -*(f32 *)((u8 *)arg1 + 4);
        *(f32 *)((u8 *)arg1 + 8) = (f32) -*(f32 *)((u8 *)arg1 + 8);
        *(f32 *)((u8 *)arg1 + 0xC) = (f32) -*(f32 *)((u8 *)arg1 + 0xC);
    }
}
s32 func_15146078(void *, void *, void *);

s32 func_1514F6E8(void *arg0) {
    f32 *temp_a0;
    f32 *temp_a0_2;
    f32 *temp_a0_3;
    s32 var_v0;

    var_v0 = *(u8 *)arg0;
    temp_a0 = (f32 *)((u8 *)arg0 + 4);
    if (!(var_v0 & 1)) {
        if (func_15145128(temp_a0, temp_a0, 0, 0) == 0) {
            return 0;
        }
        *(u8 *)arg0 |= 1;
        *(f32 *)((u8 *)arg0 + 4) *= 1000.0f;
        var_v0 = *(u8 *)arg0;
        *(f32 *)((u8 *)arg0 + 8) *= 1000.0f;
        *(f32 *)((u8 *)arg0 + 0xC) *= 1000.0f;
    }
    if (!(var_v0 & 2)) {
        if ((var_v0 = func_15146078((u8 *)arg0 + 4, (u8 *)arg0 + 0x10,
                          (u8 *)arg0 + 0x1C)) == 0) {
            return 0;
        }
        *(u8 *)arg0 |= 6;
        var_v0 = *(u8 *)arg0;
    }
    temp_a0_2 = (f32 *)((u8 *)arg0 + 0x10);
    if (!(var_v0 & 4)) {
        if (func_15145128(temp_a0_2, temp_a0_2, 0, 0) == 0) {
            return 0;
        }
        temp_a0_3 = (f32 *)((u8 *)arg0 + 0x1C);
        if (func_15145128(temp_a0_3, temp_a0_3, 0, 0) == 0) {
            return 0;
        }
        *(u8 *)arg0 |= 4;
    }
    return 1;
}
f32 func_150ADA68(void);

void func_1514F808(u8 *arg0, f32 arg1, f32 *arg2) {
    f32 second;
    f32 first;

    func_15143874((s16)(func_150ADA20() & 0xFF), *(f32 *)(arg0 + 0x28) * func_150ADA68(), &first, &second);
    arg2[0] = (*(f32 *)(arg0 + 0x4) + (*(f32 *)(arg0 + 0x1C) * second + *(f32 *)(arg0 + 0x10) * first)) * arg1;
    arg2[1] = (*(f32 *)(arg0 + 0x8) + (*(f32 *)(arg0 + 0x20) * second + *(f32 *)(arg0 + 0x14) * first)) * arg1;
    arg2[2] = (*(f32 *)(arg0 + 0xC) + (*(f32 *)(arg0 + 0x24) * second + *(f32 *)(arg0 + 0x18) * first)) * arg1;
}

typedef struct {
    u8 pad_0[0xC];
    f32 field_C;
    u8 field_10;
} Game17CAF0Emitter;

typedef struct Game17CAF0SpreadConfig {
    s32 countBase, countRange;
    Vec3f position;
    f32 speedBase, speedRange;
    f32 sizeBase, sizeRange;
    f32 durationBase, durationRange;
    s32 lifeBase, lifeRange;
    f32 field34, field38, field3C, field40;
    s16 field44, field46, field48, field4A, field4C, field4E;
    s8 field50;
} Game17CAF0SpreadConfig;

void func_151A2AD4(Vec3f *, Vec3f *, f32, f32, s32, f32, f32, f32, f32,
                  s16, s16, s16, s16, s16, s16, s8, u8, s32);

void func_1514F8F8(Game17CAF0SpreadConfig *config, Vec3f *base,
                   Vec3f *axis0, Vec3f *axis1,
                   f32 spread, u8 arg5, s32 arg6) {
    s32 count;
    Vec3f velocity;
    struct { f32 first, second; } cone;
    f32 speed;

    base->x *= 1000.0f;
    base->y *= 1000.0f;
    base->z *= 1000.0f;
    count = (func_150ADA20() % ((u32)config->countRange + 1)) + config->countBase;
    while (count != 0) {
        speed = func_150ADA68() * config->speedRange + config->speedBase;
        func_15143874((s16)(func_150ADA20() & 0xFF), func_150ADA68() * spread, &cone.first, &cone.second);
        velocity.x = (axis0->x * cone.first + axis1->x * cone.second + base->x) * speed;
        velocity.y = (axis0->y * cone.first + axis1->y * cone.second + base->y) * speed;
        velocity.z = (axis0->z * cone.first + axis1->z * cone.second + base->z) * speed;
        func_151A2AD4(&config->position, &velocity,
            func_150ADA68() * config->sizeRange + config->sizeBase,
            func_150ADA68() * config->durationRange + config->durationBase,
            (func_150ADA20() % ((u32)config->lifeRange + 1)) + config->lifeBase,
            config->field34, config->field38, config->field3C, config->field40,
            config->field44, config->field46, config->field48, config->field4A,
            config->field4C, config->field4E, config->field50, arg5, arg6);
        count--;
    }
}



void func_1514FB98(void *arg0, u8 arg1, s32 arg2) {
    Vec3f sp34;
    Vec3f sp28;

    if (func_15146078(arg0, &sp34, &sp28) != 0) {
        func_1514F8F8((Game17CAF0SpreadConfig *)&((Game17CAF0Emitter *)arg0)->field_10, arg0, &sp34, &sp28,
                      ((Game17CAF0Emitter *)arg0)->field_C,
                      arg1, arg2);
    }
}
void func_1514FBFC(void *arg0, u8 arg1, s32 arg2) {
    struct {
        f32 out_2C;
        f32 out_30;
        Vec3f third;
        f32 out_40;
        f32 out_44;
        Vec3f second;
        f32 out_54;
        f32 out_58;
        Vec3f first;
    } locals;

    if (func_15144E80((u8 *) arg0 + 0xC, &locals.first, &locals.second, &locals.third)) {
        func_15145128(&locals.first.x, &locals.first.x, &locals.out_58, &locals.out_54);
        func_15145128(&locals.second.x, &locals.second.x, &locals.out_44, &locals.out_40);
        func_15145128(&locals.third.x, &locals.third.x, &locals.out_30, &locals.out_2C);
        if (func_15144A74(&locals.third, arg0) < 0.0f) {
            locals.third.x = -locals.third.x;
            locals.third.y = -locals.third.y;
            locals.third.z = -locals.third.z;
        }
        func_1514F8F8(
            (Game17CAF0SpreadConfig *) ((u8 *) arg0 + 0x24),
            &locals.third,
            &locals.first,
            &locals.second,
            *(f32 *) ((u8 *) arg0 + 0x20),
            arg1,
            arg2);
    }
}
typedef struct {
    s16 firstBase;
    s16 firstRange;
    s16 secondBase;
    s16 secondRange;
    s32 countBase;
    s32 countRange;
    Vec3f position;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    f32 field2C;
    f32 field30;
    s32 field34;
    s32 field38;
    f32 field3C;
    f32 field40;
    f32 field44;
    f32 field48;
    s16 field4C;
    s16 field4E;
    s16 field50;
    s16 field52;
    s16 field54;
    s16 field56;
    s8 field58;
} Game17CAF0RangeConfig;

void func_151A2A14(s32, s16, s16, f32, f32, f32, s32, f32, f32, f32,
                    f32, s16, s16, s16, s16, s16, s16, s8, u8, s32);

void func_1514FCE8(s16 *arg0, u8 arg1, s32 arg2) {
    Game17CAF0RangeConfig *config;
    s32 count;

    config = (Game17CAF0RangeConfig *)arg0;
    count = (func_150ADA20() % (u32)(config->countRange + 1)) + config->countBase;
    while (count != 0) {
        func_151A2A14((s32)&config->position,
            (s16)((func_150ADA20() % (u32)(config->firstRange + 1)) + config->firstBase),
            (s16)((func_150ADA20() % (u32)(config->secondRange + 1)) + config->secondBase),
            (func_150ADA68() * config->field20) + config->field1C,
            (func_150ADA68() * config->field28) + config->field24,
            (func_150ADA68() * config->field30) + config->field2C,
            (func_150ADA20() % (u32)(config->field38 + 1)) + config->field34,
            config->field3C, config->field40, config->field44, config->field48,
            config->field4C, config->field4E, config->field50,
            config->field52, config->field54, config->field56,
            config->field58, arg1, arg2);
        count--;
    }
}
void func_1514F640(s32, u8 *);
typedef struct {
    Vec3f position;
    s16 countBase;
    s16 countRange;
    f32 directionBase;
    f32 directionRange;
    s16 lifeBase;
    s16 lifeRange;
    f32 speedBase;
    f32 speedRange;
    u8 alphaBase;
    u8 alphaRange;
    u8 pad26[2];
    f32 sizeBase;
    f32 sizeRange;
    u8 pad30;
    u8 kind;
    u8 pad32[2];
    f32 variantChance;
    u8 flag;
    u8 pad39[3];
    f32 flagChance;
} Game17CAF0ParticleConfig;
void func_1514FF44(void *, Game17CAF0ParticleConfig *, s32, u8, s32);

void func_1514FEFC(s32 arg0, Game17CAF0ParticleConfig *arg1, s32 arg2, u8 arg3, s32 arg4) {
    u8 sp24[0x30];

    func_1514F640(arg0, sp24 + 4);
    func_1514FF44(sp24 + 4, arg1, arg2, arg3, arg4);
}

void func_1514F808(u8 *, f32, f32 *);
void *func_151D9014(f32 *, f32 *, u8, f32, s16, u8, f32, u8, f32, f32, u8, void *, u8, u8, u8, s32);

void func_1514FF44(void *arg0, Game17CAF0ParticleConfig *arg1, s32 arg2, u8 arg3, s32 arg4) {
    s32 count;
    f32 direction[3];

    if (func_1514F6E8(arg0) != 0) {
        count = (func_150ADA20() % (u32)(arg1->countRange + 1)) + arg1->countBase;
        if (count != 0) {
            do {
                func_1514F808(arg0,
                    func_150ADA68() * arg1->directionRange + arg1->directionBase,
                    direction);
                func_151D9014(&arg1->position.x, direction, arg1->kind,
                    func_150ADA68() * arg1->speedRange + arg1->speedBase,
                    (func_150ADA20() % (u32)(arg1->lifeRange + 1)) + arg1->lifeBase,
                    (func_150ADA20() % (u32)(arg1->alphaRange + 1)) + arg1->alphaBase,
                    func_150ADA68() * arg1->sizeRange + arg1->sizeBase,
                    func_150ADA68() < arg1->variantChance,
                    1.4f, 1.4f, 1, (void *)arg2, arg1->flag,
                    func_150ADA68() < arg1->flagChance, arg3, arg4);
                count--;
            } while (count != 0);
        }
    }
}

void func_15143794(s16, s16, f32, void *);

void func_15150178(s16 *arg0, Game17CAF0ParticleConfig *config, s32 arg2, u8 arg3, s32 arg4) {
    s32 count;
    Vec3f direction;

    count = (func_150ADA20() % (u32)(config->countRange + 1)) + config->countBase;
    if (count != 0) {
        do {
            func_15143794(
                (s16)(arg0[0] + (func_150ADA20() % (u32)(arg0[1] + 1))),
                (s16)(arg0[2] + (func_150ADA20() % (u32)(arg0[3] + 1))),
                func_150ADA68() * config->directionRange + config->directionBase,
                &direction);
            func_151D9014(&config->position.x, &direction.x, config->kind,
                func_150ADA68() * config->speedRange + config->speedBase,
                config->lifeBase + (func_150ADA20() % (u32)(config->lifeRange + 1)),
                config->alphaBase + (func_150ADA20() % (u32)(config->alphaRange + 1)),
                func_150ADA68() * config->sizeRange + config->sizeBase,
                func_150ADA68() < config->variantChance,
                1.4f, 1.4f, 1, (void *)arg2, config->flag,
                func_150ADA68() < config->flagChance, arg3, arg4);
            count--;
        } while (count != 0);
    }
}
void *func_1513264C(void *, s32, s32, s32, s32, u8, s32);
void *func_10022EC0(void *, const void *, u32);

typedef struct Game150400Config {
    s32 countBase, countRange;
    f32 position[3];
    f32 distanceBase, distanceRange;
    f32 field1C, field20;
    s16 lifeBase, lifeRange;
    f32 sizeBase, sizeRange;
    f32 jitter;
    s32 field34;
    f32 chance;
    f32 speedBase, speedRange;
    f32 field44;
    s32 *kinds;
    f32 *scales;
    u32 kindCount;
    f32 offset;
    u8 flags;
    u8 field59;
    u32 copySize;
    void *copySource;
} Game150400Config;

typedef struct Game150400Particle {
    f32 field00, speed, field08, size;
    f32 angles[3];
    f32 scale[3];
    f32 position[3];
    f32 direction[3];
    f32 jitter[3];
    f32 field4C;
    s32 flags;
    s16 life, kind;
    u8 field58;
    s32 field5C;
    u8 field60, field61, field62, field63;
    u8 field64, field65, field66, field67;
    u8 field68;
    s8 field69;
    u8 field6A;
    s32 field6C;
    u8 field70;
    s16 field72, field74;
    s32 field78;
} Game150400Particle;

void func_15150400(Game150400Config *arg0, s16 *arg1, u8 arg2, s32 arg3) {
    u8 *result;
    Game150400Particle particle;
    s32 count;
    s16 angle;
    s16 pitch;

    particle.scale[0] = 1.0f;
    particle.scale[1] = 1.0f;
    particle.scale[2] = 1.0f;
    particle.jitter[1] = 0.0f;
    particle.flags = ((arg0->flags & 1) ? 0x800 : 0) | 0x21E8 | 1 | 0x10000;
    particle.field58 = 0;
    particle.field5C = 0;
    particle.field60 = 0xFF;
    particle.field62 = 0;
    particle.field64 = 0;
    particle.field65 = 0;
    particle.field66 = 0;
    particle.field67 = 0;
    particle.field68 = 2;
    particle.field69 = -1;
    particle.field6A = 0;
    particle.field6C = 0;
    particle.field70 = 0;
    particle.field72 = 0xC;
    particle.field74 = 0x15;
    particle.field78 = 0;
    count = (func_150ADA20() % (arg0->countRange + 1)) + arg0->countBase;
    if (count != 0) {
        do {
            angle = arg1[0] + func_150ADA20() % (arg1[1] + 1);
            pitch = arg1[2] + func_150ADA20() % (arg1[3] + 1);
            if (func_150ADA68() < arg0->chance) {
                particle.field61 = 0xD;
                particle.field63 = arg0->field59;
            } else {
                particle.field61 = 8;
                particle.field63 = 0;
            }
            particle.speed = func_150ADA68() * arg0->speedRange + arg0->speedBase;
            particle.angles[0] = func_150ADA68() * 360.0f;
            particle.angles[1] = func_150ADA68() * 360.0f;
            particle.angles[2] = func_150ADA68() * 360.0f;
            func_15143794(angle, pitch, func_150ADA68() * arg0->distanceRange + arg0->distanceBase, particle.direction);
            particle.jitter[0] = func_150ADA68() * (arg0->jitter + arg0->jitter) - arg0->jitter;
            particle.jitter[2] = func_150ADA68() * (arg0->jitter + arg0->jitter) - arg0->jitter;
            particle.field4C = func_150ADA68() * arg0->field20 + arg0->field1C;
            particle.life = (func_150ADA20() % (arg0->lifeRange + 1)) + arg0->lifeBase;
            func_15143794(angle, pitch, arg0->offset, particle.position);
            particle.position[0] += arg0->position[0];
            particle.position[1] += arg0->position[1];
            particle.position[2] += arg0->position[2];
            {
                s32 index;

                index = func_150ADA20() % arg0->kindCount;
                particle.kind = arg0->kinds[index];
                particle.size = (arg0->sizeBase + func_150ADA68() * arg0->sizeRange) * arg0->scales[index];
                particle.field08 = particle.size;
                particle.field00 = arg0->field44 * particle.field08;
                result = func_1513264C(&particle, (arg0->flags & 1) ? 3 : 0, 0xFF, arg0->field34, arg0->copySize, arg2, arg3);
                if ((s32)arg0->copySize > 0 && result != NULL) {
                    func_10022EC0(result + 0x170, arg0->copySource, arg0->copySize);
                }
            }
            count--;
        } while (count != 0);
    }
}
typedef struct Game15080CConfig {
    s32 countBase, countRange;
    Vec3f position;
    s16 yawBase, yawRange;
    s16 pitchBase, pitchRange;
    f32 speedBase, speedRange;
    f32 field24, field28;
    s16 field2C, field2E;
    f32 field30, field34;
    f32 field38, field3C;
    u8 field40;
} Game15080CConfig;

void *func_10003C40(s32, s32, s32, s32);

void func_1515080C(Game15080CConfig *arg0, s32 *arg1, f32 *arg2, s32 arg3, void *arg4, u32 arg5, u8 arg6, u8 arg7,
                   s8 arg8, s32 arg9, f32 arg10, u8 arg11, u8 arg12, u8 arg13, s32 arg14) {
    s32 j;
    Game150400Particle desc;
    u8 *used;
    u8 *result;
    s32 i;
    s32 done;
    s32 count;
    s32 remaining;
    s16 yaw;
    s16 pitch;

    used = func_10003C40(arg3, 2, 2, 1);
    if (used == NULL) {
        return;
    }
    for (j = 0; j < arg3; j++) {
        used[j] = 0;
    }
    {
        s32 flagA;
        s32 flagB;
        s32 flagC;

        remaining = arg3;
        desc.field00 = 1.0f;
        desc.scale[0] = 1.0f;
        desc.scale[1] = 1.0f;
        desc.scale[2] = 1.0f;
        desc.speed = 0.56100005f;
        desc.jitter[1] = 0.0f;
        flagA = arg11 ? 0x4000 : 0;
        // RULE-EXCEPTION: layout, flagB, flagC and the flags store must share a line; split, lui $at,0x1 at 0x15150904 drops into the beqz delay slot at 0x15150908 (120 split, 120 with any two of the three joined)
        flagB = arg7 ? 0x80 : 0; flagC = arg12 ? 0x100000 : 0; desc.flags = flagC | 0x68 | flagB | (1 << 13) | (1 << 12) | (1 << 11) | (1 << 8) | 0x10000 | flagA;
        count = func_150ADA20() % (arg0->countRange + 1) + arg0->countBase;
        if (arg3 < count) {
            count = arg3;
        }
    }
    desc.field58 = arg6;
    desc.field5C = 0;
    desc.field60 = 0xFF;
    desc.field62 = 0;
    desc.field64 = 0;
    desc.field65 = 0;
    desc.field66 = 0;
    desc.field67 = 0;
    desc.field68 = 2;
    desc.field6A = 0;
    desc.field6C = 0;
    desc.field70 = 0;
    desc.field72 = 0xC;
    desc.field74 = 0x15;
    desc.field69 = arg8;
    while (count != 0) {
        yaw = func_150ADA20() % (arg0->yawRange + 1) + arg0->yawBase;
        pitch = func_150ADA20() % (arg0->pitchRange + 1) + arg0->pitchBase;
        func_15143794(yaw, pitch, func_150ADA68() * arg0->speedRange + arg0->speedBase, desc.direction);
        func_15143794(yaw, pitch, arg10, desc.position);
        desc.position[0] += arg0->position.x;
        desc.position[1] += arg0->position.y;
        desc.position[2] += arg0->position.z;
        desc.angles[0] = func_150ADA68() * 360.0f;
        desc.angles[1] = func_150ADA68() * 360.0f;
        desc.angles[2] = func_150ADA68() * 360.0f;
        desc.jitter[0] = func_150ADA68() * (arg0->field38 + arg0->field38) - arg0->field38;
        desc.jitter[2] = func_150ADA68() * (arg0->field38 + arg0->field38) - arg0->field38;
        desc.field4C = func_150ADA68() * arg0->field28 + arg0->field24;
        desc.life = func_150ADA20() % (arg0->field2E + 1) + arg0->field2C;
        {
            s32 skip;

            skip = func_150ADA20() % remaining;
            i = 0;
            done = 0;

            do {
                while (used[i] != 0) {
                    i++;
                }
                if (skip != 0) {
                    skip--;
                    i++;
                    if (i >= arg3) {
                        i = 0;
                    }
                } else {
                    done = 1;
                }
            } while (done == 0);
            desc.kind = arg1[i];
            desc.field08 = desc.size = (arg0->field30 + func_150ADA68() * arg0->field34) * arg2[i];
            remaining--;
            used[i] = 1;
        }
        if (func_150ADA68() < arg0->field3C) {
            desc.flags |= 1;
            desc.field63 = arg0->field40;
            desc.field61 = 0xD;
        } else {
            desc.flags &= ~1;
            desc.field63 = 0;
            desc.field61 = 8;
        }
        result = func_1513264C(&desc, 3, 0xFF, arg9, arg5, arg13, arg14);
        if (arg4 != NULL && result != NULL) {
            func_10022EC0(result + 0x170, arg4, arg5);
        }
        count--;
    }
}
typedef struct Game150D1CConfig {
    s32 countBase, countRange;
    Vec3f origin;
    s16 angleBase, angleRange, pitchBase, pitchRange;
    f32 maxDistance;
    f32 sizeBase, sizeRange;
    s16 lifeBase, lifeRange;
    u8 kind;
} Game150D1CConfig;
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
void func_15143794(s16, s16, f32, void *);
s32 func_15145C90(s32);
void func_151D9B8C(u8, f32, u8, void *, f32 *, s16, u8, u8, u8, u8, s32);

void func_15150D1C(Game150D1CConfig *arg0, u8 arg1, s32 arg2) {
    s32 count;
    Vec3f direction;
    s16 triangle[9];
    Vec3f point;
    f32 distance;
    s32 surface;

    count = (func_150ADA20() % (u32)(arg0->countRange + 1)) + arg0->countBase;
    if (count != 0) {
        do {
            func_15143794((s16)((func_150ADA20() % (u32)(arg0->angleRange + 1)) + arg0->angleBase),
                (s16)((func_150ADA20() % (u32)(arg0->pitchRange + 1)) + arg0->pitchBase),
                100.0f, &direction);
            if (func_150AC9C0(arg0->origin.x, arg0->origin.y, arg0->origin.z,
                    direction.x, direction.y, direction.z, 0, triangle,
                    &point.x, &point.y, &point.z, &distance, &surface, 0, 0.0f) != 0 &&
                func_15145C90(surface) != 0 && distance < arg0->maxDistance) {
                func_151D9B8C(arg0->kind, func_150ADA68() * arg0->sizeRange + arg0->sizeBase,
                    (func_150ADA20() % 156U) + 100, triangle, &point.x,
                    (func_150ADA20() % (u32)(arg0->lifeRange + 1)) + arg0->lifeBase,
                    1, 1, 1, arg1, arg2);
            }
            count--;
        } while (count != 0);
    }
}

typedef struct {
    s32 countBase, countRange;
    f32 position[3];
    f32 speedBase, speedRange;
    s16 angleBase, angleRange, pitchBase, pitchRange;
    f32 directionBase, directionRange, jitter;
    f32 sizeBase, sizeRange, scale;
    u8 kind, pad3D;
    s16 lifeBase, lifeRange;
} Game150F90Config;

void func_15143794(s16, s16, f32, void *);
struct Game1B7870Vector;
void *func_1518A3C0(struct Game1B7870Vector *, struct Game1B7870Vector *, f32, struct Game1B7870Vector *, struct Game1B7870Vector *, f32, f32, u8, s16, u8, s32, u8, s32);

void func_15150F90(Game150F90Config *arg0, u8 arg1, u8 arg2, s32 arg3) {
    f32 jitter[3];
    f32 width;
    s32 count;
    f32 angles[3];
    f32 direction[3];

    width = arg0->jitter + arg0->jitter;
    jitter[1] = 0.0f;
    count = (func_150ADA20() % (u32)(arg0->countRange + 1)) + arg0->countBase;
    if (count != 0) {
        do {
            angles[0] = func_150ADA68() * 360.0f;
            angles[1] = func_150ADA68() * 360.0f;
            angles[2] = func_150ADA68() * 360.0f;
            func_15143794(
                (s16)((func_150ADA20() % (u32)(arg0->angleRange + 1)) + arg0->angleBase),
                (s16)((func_150ADA20() % (u32)(arg0->pitchRange + 1)) + arg0->pitchBase),
                func_150ADA68() * arg0->directionRange + arg0->directionBase,
                direction);
            jitter[0] = func_150ADA68() * width - arg0->jitter;
            jitter[2] = func_150ADA68() * width - arg0->jitter;
            func_1518A3C0(arg0->position, angles,
                func_150ADA68() * arg0->speedRange + arg0->speedBase,
                direction, jitter,
                func_150ADA68() * arg0->sizeRange + arg0->sizeBase,
                arg0->scale, arg0->kind,
                (func_150ADA20() % (u32)(arg0->lifeRange + 1)) + arg0->lifeBase,
                arg1, 0, arg2, arg3);
            count--;
        } while (count != 0);
    }
}
typedef struct {
    s16 countBase;
    s16 countRange;
    Vec3f position;
    Vec3f normal;
    u8 triangle[0x14];
    f32 spread;
    u8 field34;
    u8 field35;
    u16 field36;
    s16 field38;
    s16 field3A;
    f32 scaleBase;
    f32 scaleRange;
    s32 flags;
    u8 lifeBase;
    u8 lifeRange;
    u8 pad4A[2];
    f32 durationBase;
    f32 durationRange;
    f32 speedBase;
    f32 speedRange;
    u8 field5C;
    u8 field5D;
    u8 pad5E[2];
    s32 field60;
    s32 field64;
    s16 field68;
    s16 field6A;
    f32 field6C;
    f32 jitter;
} Game1511FCConfig;

typedef struct {
    u8 field0;
    u8 field1;
    s16 field2;
    s16 field4;
    u8 pad6[2];
    s32 field8;
    s32 fieldC;
    u8 colour[4];
    f32 scale[2];
    Vec3f position;
    Vec3f rotation;
    f32 size[3];
    s32 flags;
    u8 life;
    u8 field45;
    u8 field46;
    u8 field47;
    s32 field48;
    u8 field4C;
    u8 pad4D[3];
    s32 field50;
    s16 field54;
    s16 field56;
} Game1511FCPacket;

typedef struct {
    Vec3f velocity;
    f32 duration;
    f32 field10;
    f32 jitterX;
    f32 field18;
    f32 jitterZ;
} Game1511FCMotion;

void *func_10022EC0(void *, const void *, u32);
void *func_1513D2F0(void *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
extern u8 D_800A4AA0[];

void func_151511FC(Game1511FCConfig *arg0, u8 arg1, s32 arg2) {
    void *result;
    Vec3f basis1;
    f32 magnitude1, inverse1;
    Vec3f basis2;
    f32 magnitude2, inverse2;
    Vec3f basis3;
    f32 magnitude3, inverse3;
    Game1511FCPacket packet;
    Game1511FCMotion motion;
    f32 speed;
    f32 second;
    f32 first;
    s32 count;
    u32 random;

    packet.field54 = arg0->field68;
    packet.field56 = arg0->field6A;
    packet.field0 = arg0->field34;
    packet.field1 = arg0->field35;
    packet.field2 = arg0->field36;
    packet.field8 = 0;
    packet.fieldC = 0;
    packet.colour[0] = 0xFF;
    packet.colour[1] = 0xFF;
    packet.colour[2] = 0xFF;
    packet.colour[3] = 0xFF;
    packet.position = arg0->position;
    packet.size[0] = 1.0f;
    packet.size[1] = 1.0f;
    packet.size[2] = 1.0f;
    packet.flags = arg0->flags | 0x08000000;
    packet.field45 = 0xFF;
    packet.field46 = arg0->field5C;
    packet.field47 = arg0->field5D;
    motion.field10 = arg0->field6C;
    if (func_15144E80(arg0->triangle, &basis1, &basis2, &basis3) != 0) {
        func_15145128(&basis1.x, &basis1.x, &magnitude1, &inverse1);
        func_15145128(&basis2.x, &basis2.x, &magnitude2, &inverse2);
        func_15145128(&basis3.x, &basis3.x, &magnitude3, &inverse3);
        if (func_15144A74(&basis3, &arg0->normal) < 0.0f) {
            basis3.x = -basis3.x;
            basis3.y = -basis3.y;
            basis3.z = -basis3.z;
        }
        motion.field18 = 0.0f;
        basis3.x *= 1000.0f;
        basis3.y *= 1000.0f;
        basis3.z *= 1000.0f;
        count = func_150ADA20() % (u32)(arg0->countRange + 1) + arg0->countBase;
        if (count != 0) {
            do {
                random = func_150ADA20();
                func_15143874((s16)(random & 0xFF), func_150ADA68() * arg0->spread, &first, &second);
                speed = func_150ADA68() * arg0->speedRange + arg0->speedBase;
                packet.field4 = func_150ADA68() * (f32)arg0->field3A + (f32)arg0->field38;
                packet.scale[1] = func_150ADA68() * arg0->scaleRange + arg0->scaleBase;
                packet.scale[0] = packet.scale[1];
                packet.rotation.x = func_150ADA68() * 360.0f;
                packet.rotation.y = func_150ADA68() * 360.0f;
                packet.rotation.z = func_150ADA68() * 360.0f;
                packet.life = func_150ADA20() % (u32)(arg0->lifeRange + 1) + arg0->lifeBase;
                motion.velocity.x = (basis1.x * first + basis2.x * second + basis3.x) * speed;
                motion.velocity.y = (basis1.y * first + basis2.y * second + basis3.y) * speed;
                motion.velocity.z = (basis1.z * first + basis2.z * second + basis3.z) * speed;
                motion.duration = func_150ADA68() * arg0->durationRange + arg0->durationBase;
                motion.jitterX = func_150ADA68() * (2.0f * arg0->jitter) - arg0->jitter;
                motion.jitterZ = func_150ADA68() * (2.0f * arg0->jitter) - arg0->jitter;
                result = func_1513D2F0(&packet, D_800A4AA0, 0x19, 0, 0, 0x17,
                                       (func_150ADA20() & 1) * 2 + (func_150ADA20() & 1),
                                       arg0->field60, arg0->field64, 0x20, arg1, arg2);
                if (result != NULL) {
                    func_10022EC0((u8 *)result + 0x110, &motion, sizeof(motion));
                }
                count--;
            } while (count != 0);
        }
    }
}
typedef struct {
    Vec3f position;
    s16 life, enabled;
    s32 active;
    u8 field14, fade, pad16[2];
    s32 field18;
} Game151A38Spawn;

typedef struct {
    f32 size;
    Vec3f velocity;
    f32 growth;
    u8 pad14[4];
    u8 red, green, blue, alpha;
    s16 field1C, field1E;
} Game151A38Motion;

typedef struct {
    Vec3f position;
    Vec3f normal;
    s16 triangle[9];
    u8 pad2A[2];
    f32 spread;
    f32 sizeBase, sizeRange, growthBase, growthRange, speedBase, speedRange;
    s16 countBase, countRange, fadeBase, fadeRange, lifeBase, lifeRange;
    u8 green, enabled, red, pad57;
    s32 callbacks[6];
    u8 blue, alphaBase, alphaRange, pad73;
    s32 field74, field78;
    s32 flags[8];
    s16 field9C, field9E;
    s32 fieldA0;
} Game151670Config;

void func_15151670(Game151670Config *arg0, u8 arg1, s32 arg2) {
    Game151A38Spawn spawn;
    Game151A38Motion motion;
    u8 kind;
    Vec3f basis1;
    f32 magnitude1, inverse1;
    Vec3f basis2;
    f32 magnitude2, inverse2;
    Vec3f basis3;
    f32 magnitude3, inverse3;
    f32 speed;
    f32 second;
    f32 first;
    s32 count;
    u32 random;

    kind = arg1;
    if (func_15144E80(arg0->triangle, &basis1, &basis2, &basis3) != 0) {
        func_15145128(&basis1.x, &basis1.x, &magnitude1, &inverse1);
        func_15145128(&basis2.x, &basis2.x, &magnitude2, &inverse2);
        func_15145128(&basis3.x, &basis3.x, &magnitude3, &inverse3);
        if (func_15144A74(&basis3, &arg0->normal) < 0.0f) {
            basis3.x = -basis3.x;
            basis3.y = -basis3.y;
            basis3.z = -basis3.z;
        }
        basis3.x *= 1000.0f;
        basis3.y *= 1000.0f;
        basis3.z *= 1000.0f;
        spawn.active = 1;
        spawn.enabled = arg0->enabled;
        motion.green = arg0->green;
        motion.blue = arg0->blue;
        motion.red = arg0->red;
        motion.field1C = arg0->field9C;
        motion.field1E = arg0->field9E;
        spawn.position = arg0->position;
        spawn.field18 = arg0->fieldA0;
        count = func_150ADA20() % (u32)(arg0->countRange + 1) + arg0->countBase;
        if (count != 0) {
            do {
                random = func_150ADA20();
                func_15143874((s16)(random & 0xFF), func_150ADA68() * arg0->spread,
                              &first, &second);
                speed = func_150ADA68() * arg0->speedRange + arg0->speedBase;
                motion.alpha = func_150ADA20() % (u32)(arg0->alphaRange + 1) + arg0->alphaBase;
                spawn.fade = func_150ADA20() % (u32)(arg0->fadeRange + 1) + arg0->fadeBase;
                spawn.life = func_150ADA20() % (u32)(arg0->lifeRange + 1) + arg0->lifeBase;
                motion.size = func_150ADA68() * arg0->sizeRange + arg0->sizeBase;
                motion.growth = func_150ADA68() * arg0->growthRange + arg0->growthBase;
                motion.velocity.x = (basis1.x * first + basis2.x * second + basis3.x) * speed;
                motion.velocity.y = (basis1.y * first + basis2.y * second + basis3.y) * speed;
                motion.velocity.z = (basis1.z * first + basis2.z * second + basis3.z) * speed;
                func_15147DA0(&spawn, &motion, 0, arg0->callbacks[0], arg0->callbacks[1],
                             arg0->callbacks[2], arg0->callbacks[3], arg0->callbacks[4],
                             arg0->callbacks[5], arg0->field74, arg0->field78,
                             arg0->flags, 0, kind, arg2);
                count--;
            } while (count != 0);
        }
    }
}

typedef struct {
    Vec3f position;
    f32 sizeBase, sizeRange, growthBase, growthRange, speedBase, speedRange;
    s16 countBase, countRange, yawBase, yawRange, pitchBase, pitchRange;
    s16 fadeBase, fadeRange, lifeBase, lifeRange;
    u8 green, enabled, red, pad3B;
    s32 callbacks[6];
    u8 blue, alphaBase, alphaRange, pad57;
    s32 field58, field5C;
    s32 flags[8];
    s16 field80, field82;
    s32 field84;
} Game151A38Config;

void func_15151A38(Game151A38Config *arg0, u8 arg1, s32 arg2) {
    Game151A38Spawn spawn;
    Game151A38Motion motion;
    f32 speed;
    f32 cosinePitch;
    f32 sineYaw;
    f32 cosineYaw;
    f32 sinePitch;
    f32 horizontal;
    s16 yaw;
    s16 pitch;
    s32 count;

    spawn.active = 1;
    spawn.enabled = arg0->enabled;
    motion.green = arg0->green;
    motion.blue = arg0->blue;
    motion.red = arg0->red;
    spawn.position = arg0->position;
    motion.field1C = arg0->field80;
    motion.field1E = arg0->field82;
    spawn.field18 = arg0->field84;
    count = func_150ADA20() % (u32)(arg0->countRange + 1) + arg0->countBase;
    if (count != 0) {
        do {
            yaw = func_150ADA20() % (u32)(arg0->yawRange + 1) + arg0->yawBase;
            pitch = func_150ADA20() % (u32)(arg0->pitchRange + 1) + arg0->pitchBase;
            sinePitch = func_151423D8(pitch);
            cosinePitch = func_151423D8(pitch - 64);
            sineYaw = func_151423D8(yaw);
            cosineYaw = func_151423D8(yaw - 64);
            speed = func_150ADA68() * arg0->speedRange + arg0->speedBase;
            motion.alpha = func_150ADA20() % (u32)(arg0->alphaRange + 1) + arg0->alphaBase;
            spawn.fade = func_150ADA20() % (u32)(arg0->fadeRange + 1) + arg0->fadeBase;
            spawn.life = func_150ADA20() % (u32)(arg0->lifeRange + 1) + arg0->lifeBase;
            motion.size = func_150ADA68() * arg0->sizeRange + arg0->sizeBase;
            horizontal = speed * sinePitch;
            motion.growth = func_150ADA68() * arg0->growthRange + arg0->growthBase;
            motion.velocity.x = horizontal * cosineYaw;
            motion.velocity.y = -speed * cosinePitch;
            motion.velocity.z = horizontal * sineYaw;
            func_15147DA0(&spawn, &motion, 0, arg0->callbacks[0], arg0->callbacks[1],
                         arg0->callbacks[2], arg0->callbacks[3], arg0->callbacks[4],
                         arg0->callbacks[5], arg0->field58, arg0->field5C,
                         arg0->flags, 0, arg1, arg2);
            count--;
        } while (count != 0);
    }
}

typedef struct Game154884Descriptor {
    f32 field00, field04, field08, field0C;
    Vec3f angles;
    Vec3f scale;
    Vec3f position;
    Vec3f velocity;
    f32 field40, field44, field48, field4C;
    s32 field50;
    s16 field54, field56;
    u8 field58;
    s32 field5C;
    u8 field60, field61, field62, field63;
    u8 field64, field65, field66, field67;
    u8 field68, pad69, field6A, pad6B;
    s32 field6C;
    u8 field70;
    s16 field72, field74;
    u8 unknown76[6];
} Game154884Descriptor;

typedef struct Game151D6CConfig {
    s32 countBase, countRange;
    Vec3f position;
    Vec3f normal;
    u8 triangle[0x14];
    f32 spread;
    f32 speedBase, speedRange, durationBase, durationRange;
    s16 lifeBase, lifeRange;
    f32 sizeBase, sizeRange, jitter;
} Game151D6CConfig;

void *func_15132A4C(void *, s32, s32, s32, u8, s32);

void func_15151D6C(Game151D6CConfig *arg0, s32 *arg1, f32 *arg2, u32 arg3, u8 arg4, s32 arg5) {
    s32 count;
    Game154884Descriptor packet;
    Vec3f basis1;
    f32 magnitude1, inverse1;
    Vec3f basis2;
    f32 magnitude2, inverse2;
    Vec3f basis3;
    f32 magnitude3, inverse3;
    f32 second;
    f32 first;
    f32 speed;
    u32 random;

    if (func_15144E80(arg0->triangle, &basis1, &basis2, &basis3) == 0) {
        return;
    }
    func_15145128(&basis1.x, &basis1.x, &magnitude1, &inverse1);
    func_15145128(&basis2.x, &basis2.x, &magnitude2, &inverse2);
    func_15145128(&basis3.x, &basis3.x, &magnitude3, &inverse3);
    if (func_15144A74(&basis3, &arg0->normal) < 0.0f) {
        basis3.x = -basis3.x;
        basis3.y = -basis3.y;
        basis3.z = -basis3.z;
    }
    basis3.x *= 1000.0f;
    basis3.y *= 1000.0f;
    basis3.z *= 1000.0f;
    packet.field00 = 1.0f;
    packet.field04 = 1.0f;
    packet.scale.x = 1.0f;
    packet.scale.y = 1.0f;
    packet.scale.z = 1.0f;
    packet.position = arg0->position;
    packet.field44 = 0.0f;
    packet.field50 = 0x29E8;
    count = func_150ADA20() % (u32)(arg0->countRange + 1) + arg0->countBase;
    packet.field58 = 0;
    packet.field5C = 0;
    packet.field60 = 0xFF;
    packet.field61 = 8;
    packet.field62 = 0;
    packet.field63 = 0;
    packet.field64 = 0;
    packet.field65 = 0;
    packet.field66 = 0;
    packet.field67 = 0;
    packet.field68 = 2;
    packet.field6A = 0;
    packet.field6C = 0;
    packet.field70 = 0;
    packet.field72 = 12;
    packet.field74 = 21;
    if (count != 0) {
        do {
            speed = func_150ADA68() * arg0->speedRange + arg0->speedBase;
            random = func_150ADA20();
            func_15143874((s16)(random & 0xFF), func_150ADA68() * arg0->spread, &first, &second);
            packet.velocity.x = (basis1.x * first + basis2.x * second + basis3.x) * speed;
            packet.velocity.y = (basis1.y * first + basis2.y * second + basis3.y) * speed;
            packet.velocity.z = (basis1.z * first + basis2.z * second + basis3.z) * speed;
            packet.angles.x = func_150ADA68() * 360.0f;
            packet.angles.y = func_150ADA68() * 360.0f;
            packet.angles.z = func_150ADA68() * 360.0f;
            {
                u32 index;

                index = func_150ADA20() % arg3;
                packet.field56 = arg1[index];
                packet.field0C = (arg0->sizeBase + func_150ADA68() * arg0->sizeRange) * arg2[index];
                packet.field08 = packet.field0C;
            }
            packet.field40 = func_150ADA68() * (2.0f * arg0->jitter) - arg0->jitter;
            packet.field48 = func_150ADA68() * (2.0f * arg0->jitter) - arg0->jitter;
            packet.field4C = func_150ADA68() * arg0->durationRange + arg0->durationBase;
            packet.field54 = func_150ADA20() % (u32)(arg0->lifeRange + 1) + arg0->lifeBase;
            func_15132A4C(&packet, 3, 0xFF, 0, arg4, arg5);
            count--;
        } while (count != 0);
    }
}

typedef struct Game152190Config {
    s32 countBase, countRange;
    Vec3f position;
    s16 yawBase, yawRange, pitchBase, pitchRange;
    f32 speedBase, speedRange, durationBase, durationRange;
    s16 lifeBase, lifeRange;
    f32 sizeBase, sizeRange, jitter;
} Game152190Config;

void *func_15132A4C(void *, s32, s32, s32, u8, s32);

void func_15152190(Game152190Config *arg0, s32 *arg1, f32 *arg2, u32 arg3,
                   f32 arg4, u8 arg5, u8 arg6, s32 arg7) {
    u32 flags;
    Game154884Descriptor packet;
    s16 yaw;
    s16 pitch;
    s32 count;

    packet.field00 = 1.0f;
    packet.field04 = 1.0f;
    packet.scale.x = 1.0f;
    packet.scale.y = 1.0f;
    packet.scale.z = 1.0f;
    packet.field44 = 0.0f;
    if (arg5 != 0) {
        flags = 0x100000;
    } else {
        flags = 0;
    }
    packet.field50 = flags | 0x29E8;
    packet.field58 = 0;
    packet.field5C = 0;
    packet.field60 = 0xFF;
    packet.field61 = 8;
    packet.field62 = 0;
    packet.field63 = 0;
    packet.field64 = 0;
    packet.field65 = 0;
    packet.field66 = 0;
    packet.field67 = 0;
    packet.field68 = 2;
    packet.field6A = 0;
    packet.field6C = 0;
    packet.field70 = 0;
    packet.field72 = 12;
    packet.field74 = 21;
    count = func_150ADA20() % (u32)(arg0->countRange + 1) + arg0->countBase;
    if (count != 0) {
        do {
            yaw = func_150ADA20() % (u32)(arg0->yawRange + 1) + arg0->yawBase;
            pitch = func_150ADA20() % (u32)(arg0->pitchRange + 1) + arg0->pitchBase;
            packet.angles.x = func_150ADA68() * 360.0f;
            packet.angles.y = func_150ADA68() * 360.0f;
            packet.angles.z = func_150ADA68() * 360.0f;
            func_15143794(yaw, pitch, func_150ADA68() * arg0->speedRange + arg0->speedBase,
                          &packet.velocity);
            packet.field40 = func_150ADA68() * (2.0f * arg0->jitter) - arg0->jitter;
            packet.field48 = func_150ADA68() * (2.0f * arg0->jitter) - arg0->jitter;
            packet.field4C = func_150ADA68() * arg0->durationRange + arg0->durationBase;
            packet.field54 = func_150ADA20() % (u32)(arg0->lifeRange + 1) + arg0->lifeBase;
            func_15143794(yaw, pitch, arg4, &packet.position);
            packet.position.x += arg0->position.x;
            packet.position.y += arg0->position.y;
            packet.position.z += arg0->position.z;
            {
                u32 index;

                index = func_150ADA20() % arg3;
                packet.field56 = arg1[index];
                packet.field0C = (arg0->sizeBase + func_150ADA68() * arg0->sizeRange) * arg2[index];
                packet.field08 = packet.field0C;
            }
            func_15132A4C(&packet, 3, 0xFF, 0, arg6, arg7);
            count--;
        } while (count != 0);
    }
}

typedef struct {
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
} Game17CAF0Color;

typedef struct {
    s32 countBase, countRange;
    Vec3f position;
    s16 yawBase, yawRange, pitchBase, pitchRange;
    f32 speedBase, speedRange, jitter, sizeBase, sizeRange;
    s16 lifeBase, lifeRange;
    s32 field34, field38, field3C;
    f32 field40, field44, scaleBase, scaleRange;
    Vec3f velocityBase, velocityRange;
    Game17CAF0Color firstColor, secondColor;
    u8 flags, mode;
    s16 field72, field74;
} Game152520Config;

typedef struct {
    u8 flags, field01, field02;
    s8 field03, field04;
    u8 pad05;
    s16 life;
    s32 field08, field0C, field10, field14, field18;
    s32 field1C, field20, field24, field28;
    u8 field2C, field2D, pad2E[2];
    Game17CAF0Color firstColor, secondColor;
    u8 field38, pad39[3];
    s32 field3C;
    u8 field40, field41, pad42[2];
    Vec3f position;
    u8 pad50[4];
    s16 field54, field56;
} Game152520Descriptor;

typedef struct {
    Vec3f angles;
    f32 scale;
    Vec3f direction, velocity;
    f32 size, jitter;
    u8 mode, pad31[3];
} Game152520Motion;

s32 func_15157898(s32, s32, s32, f32, s32, s32, s32, u8, s32);

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15152520 CURRENT (1067) */
void func_15152520(Game152520Config *arg0, s32 arg1, s32 arg2) {
    u8 priority;
    /* The 0x38-byte motion copy includes the descriptor's first four bytes. */
    struct {
        Game152520Motion motion;
        Game152520Descriptor descriptor;
    } packet;
    s32 count;
    u32 randomPitch;

    priority = arg1;
    packet.descriptor.field38 = 0;
    packet.descriptor.flags = arg0->flags | 2;
    packet.descriptor.field01 = 0;
    packet.descriptor.field02 = 1;
    packet.descriptor.field03 = -1;
    packet.descriptor.field04 = -1;
    packet.descriptor.field08 = arg0->field34;
    packet.descriptor.field0C = arg0->field38;
    packet.descriptor.field24 = 0x80;
    packet.descriptor.field28 = 0x20;
    packet.descriptor.field10 = 0;
    packet.descriptor.field14 = 0x220405;
    packet.descriptor.field18 = 0x40200;
    packet.descriptor.field2C = 0;
    packet.descriptor.field2D = 8;
    packet.descriptor.field1C = 1;
    packet.descriptor.field20 = 0x38;
    packet.descriptor.field3C = 0;
    packet.descriptor.field40 = 0;
    packet.descriptor.field41 = 2;
    packet.descriptor.position = arg0->position;
    packet.motion.jitter = arg0->jitter;
    packet.descriptor.firstColor = arg0->firstColor;
    packet.descriptor.secondColor = arg0->secondColor;
    packet.descriptor.field54 = arg0->field72;
    packet.descriptor.field56 = arg0->field74;
    packet.motion.mode = arg0->mode;
    count = func_150ADA20() % (u32)(arg0->countRange + 1) + arg0->countBase;
    if (count != 0) {
        do {
            packet.descriptor.life = func_150ADA20() % (u32)(arg0->lifeRange + 1) + arg0->lifeBase;
            packet.motion.angles.x = func_150ADA68() * 360.0f;
            packet.motion.angles.y = func_150ADA68() * 360.0f;
            packet.motion.angles.z = func_150ADA68() * 360.0f;
            packet.motion.scale = func_150ADA68() * arg0->scaleRange + arg0->scaleBase;
            arg1 = func_150ADA20();
            randomPitch = func_150ADA20();
            func_15143794(
                (s16)((u32)arg1 % (u32)(arg0->yawRange + 1) + arg0->yawBase),
                (s16)(randomPitch % (u32)(arg0->pitchRange + 1) + arg0->pitchBase),
                func_150ADA68() * arg0->speedRange + arg0->speedBase,
                &packet.motion.direction);
            packet.motion.velocity.x = func_150ADA68() * arg0->velocityRange.x + arg0->velocityBase.x;
            packet.motion.velocity.y = func_150ADA68() * arg0->velocityRange.y + arg0->velocityBase.y;
            packet.motion.velocity.z = func_150ADA68() * arg0->velocityRange.z + arg0->velocityBase.z;
            packet.motion.size = func_150ADA68() * arg0->sizeRange + arg0->sizeBase;
            func_15157898((s32)&packet.descriptor, (s32)&packet, arg0->field3C,
                func_150ADA68() * arg0->field44 + arg0->field40,
                0, 0, 0, priority, arg2);
            count--;
        } while (count != 0);
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15152520 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_17CAF0/func_15152520.s")

typedef struct {
    s32 countBase, countRange;
    Vec3f position;
    s16 angleBase, angleRange, pitchBase, pitchRange;
    f32 speedBase, speedRange, field24;
    f32 scaleBase, scaleRange;
    s8 colorIndex;
    u8 pad31;
    s16 lifeBase, lifeRange;
    u8 pad36[2];
    f32 field38, field3C, field40, field44, field48;
} Game152874Config;

typedef struct {
    Vec3f position, direction;
    f32 field18, field1C;
    Game17CAF0Color color;
    s32 lifetime;
    f32 field28, field2C, field30;
} Game152874Packet;

void func_15143794(s16, s16, f32, void *);
void *func_150CCEB0(Game152874Packet *, u8, u8);
extern void (*D_8008AC60[])(Game17CAF0Color *);

void func_15152874(Game152874Config *arg0, u8 arg1, s32 arg2) {
    u8 mode;
    Game152874Packet packet;
    s32 count;
    u32 randomPitch;
    u8 priority;

    mode = arg1;
    count = (func_150ADA20() % (u32)(arg0->countRange + 1)) + arg0->countBase;
    packet.position = arg0->position;
    packet.field18 = arg0->field24;
    packet.field30 = arg0->field48;
    priority = arg2;
    if (count != 0) {
        do {
            arg2 = func_150ADA20();
            randomPitch = func_150ADA20();
            func_15143794(
                ((u32)arg2 % (u32)(arg0->angleRange + 1)) + arg0->angleBase,
                (randomPitch % (u32)(arg0->pitchRange + 1)) + arg0->pitchBase,
                func_150ADA68() * arg0->speedRange + arg0->speedBase,
                &packet.direction);
            packet.field1C = func_150ADA68() * arg0->scaleRange + arg0->scaleBase;
            packet.lifetime = (func_150ADA20() % (u32)(arg0->lifeRange + 1)) + arg0->lifeBase;
            packet.field28 = func_150ADA68() * arg0->field40 + arg0->field38;
            packet.field2C = func_150ADA68() * arg0->field44 + arg0->field3C;
            if (arg0->colorIndex != -1) {
                D_8008AC60[arg0->colorIndex](&packet.color);
            } else {
                packet.color.red = 0xFF;
                packet.color.green = 0xFF;
                packet.color.blue = 0xFF;
                packet.color.alpha = 0xFF;
            }
            func_150CCEB0(&packet, mode, priority);
            count--;
        } while (count != 0);
    }
}
extern u8 D_800A5FE0[];

void func_15152ABC(Game17CAF0Color *arg0) {
    struct {
        u8 *color;
        u8 *unused;
    } locals;

    locals.color = (((func_150ADA20() % 5U) & 0xFF) * 3) + D_800A5FE0;
    arg0->alpha = (func_150ADA20() % 101U) + 0x9B;
    arg0->red = locals.color[0];
    arg0->green = locals.color[1];
    arg0->blue = locals.color[2];
}
typedef struct {
    s32 countBase, countRange;
    Vec3f position;
    f32 sizeBase, sizeRange, spreadBase, spreadRange, speedBase, speedRange;
    s16 yawBase, yawRange, pitchBase, pitchRange;
    s32 burstBase, burstRange;
    s16 lifeBase, lifeRange;
    u16 kind;
    u8 field42, field43, field44;
    u8 colorBase[4], colorRange[4], fadeBase[4], fadeRange[4];
    u8 field55, field56, field57, field58;
    u8 pad59[3];
    s32 flags, mode;
    s16 duration, period, repeat;
    u8 field6A, pad6B;
    f32 scale;
    s8 field70, field71;
} Game152B38Config;

typedef struct {
    Vec3f position;
    s16 lifetime;
    u16 kind;
    s32 flags;
    s8 mode, count;
} Game152B38Spawn;

typedef struct {
    f32 size;
    Vec3f velocity;
    f32 spread;
    u8 field14, field15, field16, field17, field18, field19, field1A;
    u8 field1B, field1C, field1D, field1E, field1F, field20, field21;
    s32 flags, mode;
    s16 duration, period, repeat;
    u8 field32;
    f32 scale;
    s8 field38, field39;
} Game152B38Motion;

void *func_1515C2F0(void *, void *, s32, s32, u8, s32);

void func_15152B38(Game152B38Config *arg0, u8 arg1, s32 arg2) {
    s32 count;
    Game152B38Spawn spawn;
    Game152B38Motion motion;
    Game152B38Motion *motionPtr;

    count = func_150ADA20() % (u32)(arg0->countRange + 1) + arg0->countBase;
    spawn.position = arg0->position;
    spawn.kind = arg0->kind;
    spawn.flags = 10;
    motion.field14 = arg0->field42;
    motion.field15 = arg0->field43;
    motion.field16 = arg0->field44;
    motion.field20 = arg0->field57;
    motion.field21 = arg0->field58;
    motion.flags = arg0->flags;
    motion.mode = arg0->mode;
    motion.duration = arg0->duration;
    motion.period = arg0->period;
    motion.field38 = arg0->field70;
    motion.field39 = arg0->field71;
    motion.repeat = arg0->repeat;
    motion.field32 = arg0->field6A;
    motion.scale = arg0->scale;
    motionPtr = &motion;
    if (count != 0) {
        do {
            spawn.count = func_150ADA20() % (u32)(arg0->burstRange + 1) + arg0->burstBase;
            spawn.lifetime = func_150ADA20() % (u32)(arg0->lifeRange + 1) + arg0->lifeBase;
            motion.size = func_150ADA68() * arg0->sizeRange + arg0->sizeBase;
            motion.spread = func_150ADA68() * arg0->spreadRange + arg0->spreadBase;
            func_15143794(
                func_150ADA20() % (u32)(arg0->yawRange + 1) + arg0->yawBase,
                func_150ADA20() % (u32)(arg0->pitchRange + 1) + arg0->pitchBase,
                func_150ADA68() * arg0->speedRange + arg0->speedBase,
                &motion.velocity);
            motion.field17 = arg0->colorBase[0] + func_150ADA20() % (u32)(arg0->colorRange[0] + 1);
            motion.field18 = arg0->colorBase[1] + func_150ADA20() % (u32)(arg0->colorRange[1] + 1);
            motion.field19 = arg0->colorBase[2] + func_150ADA20() % (u32)(arg0->colorRange[2] + 1);
            motion.field1A = arg0->colorBase[3] + func_150ADA20() % (u32)(arg0->colorRange[3] + 1);
            motion.field1B = arg0->fadeBase[0] + func_150ADA20() % (u32)(arg0->fadeRange[0] + 1);
            motion.field1C = arg0->fadeBase[1] + func_150ADA20() % (u32)(arg0->fadeRange[1] + 1);
            motion.field1D = arg0->fadeBase[2] + func_150ADA20() % (u32)(arg0->fadeRange[2] + 1);
            motion.field1E = arg0->fadeBase[3] + func_150ADA20() % (u32)(arg0->fadeRange[3] + 1);
            motion.field1F = arg0->field55 + func_150ADA20() % (u32)(arg0->field56 + 1);
            func_1515C2F0(&spawn, NULL, (s32)motionPtr, 0, arg1, arg2);
            count--;
        } while (count != 0);
    }
}
typedef struct {
    Vec3f position;
    f32 sizeBase, sizeRange, growthBase, growthRange, speedBase, speedRange;
    s16 countBase, countRange, yawBase, yawRange, pitchBase, pitchRange;
    s16 fadeBase, fadeRange, lifeBase, lifeRange;
    u8 green, red, pad3A[2];
    s32 callbacks[6];
    u8 blue, alpha;
} Game152F70Config;
typedef struct {
    Vec3f position;
    s16 life, enabled;
    s32 active;
    u8 field14, fade, pad16[2];
    u8 unknown18[4]; /* func_15147A80 copies the complete 0x1C-byte descriptor. */
} Game152F70Spawn;
typedef struct {
    f32 size;
    Vec3f velocity;
    f32 growth;
    u8 pad14[4];
    Game17CAF0Color color;
    u8 pad1C[4];
} Game152F70Motion;
typedef struct {
    s32 words[7];
    u8 callback, endCallback, pad1E[2];
} Game152F70Flags;

void func_15152F70(Game152F70Config *arg0, u8 arg1) {
    Game152F70Spawn spawn;
    Game152F70Motion motion;
    f32 speed;
    Game152F70Flags flags;
    f32 sinePitch;
    f32 cosinePitch;
    f32 sineYaw;
    f32 cosineYaw;
    s16 yaw;
    s16 pitch;
    s32 count;

    spawn.active = 1;
    spawn.enabled = 1;
    motion.color.green = arg0->green;
    motion.color.blue = arg0->blue;
    motion.color.red = arg0->red;
    motion.color.alpha = arg0->alpha;
    spawn.position = arg0->position;
    flags.words[0] = 0;
    flags.words[1] = 1;
    flags.words[2] = 0x160600;
    flags.words[3] = 3;
    flags.words[4] = 16;
    flags.words[5] = 128;
    flags.words[6] = 32;
    flags.callback = 0;
    flags.endCallback = 9;
    count = func_150ADA20() % (u32)(arg0->countRange + 1) + arg0->countBase;
    if (count != 0) {
        do {
            yaw = func_150ADA20() % (u32)(arg0->yawRange + 1) + arg0->yawBase;
            pitch = func_150ADA20() % (u32)(arg0->pitchRange + 1) + arg0->pitchBase;
            sinePitch = func_151423D8(pitch);
            cosinePitch = func_151423D8(pitch - 64);
            sineYaw = func_151423D8(yaw);
            cosineYaw = func_151423D8(yaw - 64);
            speed = func_150ADA68() * arg0->speedRange + arg0->speedBase;
            spawn.fade = func_150ADA20() % (u32)(arg0->fadeRange + 1) + arg0->fadeBase;
            spawn.life = func_150ADA20() % (u32)(arg0->lifeRange + 1) + arg0->lifeBase;
            motion.size = func_150ADA68() * arg0->sizeRange + arg0->sizeBase;
            motion.growth = func_150ADA68() * arg0->growthRange + arg0->growthBase;
            motion.velocity.x = (speed * sinePitch) * cosineYaw;
            motion.velocity.y = -speed * cosinePitch;
            motion.velocity.z = (speed * sinePitch) * sineYaw;
            func_15147DA0(&spawn, &motion, 0, arg0->callbacks[0], arg0->callbacks[1],
                         arg0->callbacks[2], arg0->callbacks[3], arg0->callbacks[4],
                         arg0->callbacks[5], 0, 0, &flags, 0, (u8)arg1, 1);
            count--;
        } while (count != 0);
    }
}
typedef struct {
    Vec3f position;
    s16 countBase, countRange, yawBase, yawRange, pitchBase, pitchRange;
    f32 speedBase, speedRange;
    s16 lifeBase, lifeRange, sizeBase, sizeRange;
    s8 mode;
    u8 kind;
    s16 fadeBase, fadeRange, field2E;
    s16 field30, field32, field34, field36;
    s32 flags;
    u8 color, alpha;
} Game153298Config;

typedef struct {
    s32 flags;
    u8 pad04[8];
    s16 field0C, field0E;
    s16 x, y, z, velocityX, velocityZ;
    u8 pad1A[2];
    s8 fractionX, fractionY, fractionZ, mode;
    s16 velocityY, size, field24, field26, life;
    s8 fade;
    u8 pad2B;
    Game17CAF0Color color;
    s8 field30, field31, field32;
    u8 pad33;
    s16 kind;
} Game153298Packet;

void func_15153298(Game153298Config *arg0, u8 arg1, s32 arg2) {
    Game153298Packet packet;
    f32 speed;
    f32 cosinePitch;
    f32 sineYaw;
    f32 cosineYaw;
    f32 sinePitch;
    f32 horizontal;
    s16 yaw;
    s16 pitch;
    s32 count;

    packet.x = (s32)arg0->position.x;
    packet.y = (s32)arg0->position.y;
    packet.z = (s32)arg0->position.z;
    packet.fractionX = (u16)(s32)(arg0->position.x * 256.0f);
    packet.fractionY = (u16)(s32)(arg0->position.y * 256.0f);
    packet.fractionZ = (u16)(s32)(arg0->position.z * 256.0f);
    packet.color.red = arg0->color;
    packet.color.green = arg0->color;
    packet.color.blue = arg0->color;
    packet.field30 = 0;
    packet.field31 = 0;
    packet.field32 = 0;
    packet.color.alpha = arg0->alpha;
    packet.mode = arg0->mode;
    packet.kind = arg0->kind;
    packet.field0C = 0;
    packet.field0E = arg0->field2E;
    packet.flags = arg0->flags;
    count = func_150ADA20() % (u32)(arg0->countRange + 1) + arg0->countBase;
    if (count != 0) {
        do {
            yaw = func_150ADA20() % (u32)(arg0->yawRange + 1) + arg0->yawBase;
            pitch = func_150ADA20() % (u32)(arg0->pitchRange + 1) + arg0->pitchBase;
            sinePitch = func_151423D8(pitch);
            cosinePitch = func_151423D8(pitch - 64);
            sineYaw = func_151423D8(yaw);
            cosineYaw = func_151423D8(yaw - 64);
            speed = func_150ADA68() * arg0->speedRange + arg0->speedBase;
            packet.life = func_150ADA20() % (u32)(arg0->lifeRange + 1) + arg0->lifeBase;
            horizontal = speed * sinePitch;
            packet.velocityX = (s32)(horizontal * cosineYaw);
            packet.velocityY = (s32)(-speed * cosinePitch);
            packet.velocityZ = (s32)(horizontal * sineYaw);
            packet.size = func_150ADA20() % (u32)(arg0->sizeRange + 1) + arg0->sizeBase;
            packet.fade = func_150ADA20() % (u32)(arg0->fadeRange + 1) + arg0->fadeBase;
            packet.field24 = func_150ADA20() % (u32)(arg0->field32 + 1) + arg0->field30;
            packet.field26 = func_150ADA20() % (u32)(arg0->field36 + 1) + arg0->field34;
            func_15167D84(&packet, 0, 0, -1, arg1, arg2);
            count--;
        } while (count != 0);
    }
}
typedef struct {
    s16 countBase, countRange;
    u8 kind, pad05;
    u16 variant;
    s32 flags, field0C;
    s16 lifeBase, lifeRange;
    s32 field14, field18;
    u8 colors[7], alphaBase, alphaRange, field25;
    s16 field26, field28, field2A;
    f32 size, sizeBase, sizeRange;
    Vec3f position;
    s16 yawBase, pitchBase, yawRange, pitchRange;
    f32 speedBase, speedRange, growthBase, growthRange;
    s32 flags5C;
    s8 modes[2];
    u8 mode62, mode63, spawnKind, pad65[3];
    f32 extra;
} Game153634Config;

/* The spawn helper copies the full 0x70-byte packet. */
typedef struct {
    s32 flags, field04;
    u16 variant;
    s16 life;
    s32 field0C, field10;
    u8 colors[8], field1C, kind;
    s16 field1E, field20, field22;
    f32 size, width, height;
    Vec3f position;
    u8 pad3C[0xC];
    Vec3f velocity;
    f32 growth;
    s32 flags58, field5C;
    u8 mode60, mode61;
    s8 modes[2];
    u8 pad64[2], priority, pad67[9];
} Game153634Packet;

void *func_10022EC0(void *, const void *, u32);

void func_15153634(Game153634Config *arg0, u8 arg1, u8 arg2, s32 arg3) {
    Game153634Packet packet;
    f32 extra;
    f32 speed;
    f32 cosineYaw;
    f32 sinePitch;
    f32 cosinePitch;
    f32 sineYaw;
    f32 horizontal;
    s16 yaw;
    s16 pitch;
    s32 count;
    u8 *result;

    count = func_150ADA20() % (u32)(arg0->countRange + 1) + arg0->countBase;
    extra = arg0->extra;
    packet.kind = arg0->kind;
    packet.variant = arg0->variant;
    packet.field04 = arg0->field0C;
    packet.flags = arg0->flags;
    packet.field0C = 0;
    packet.colors[0] = arg0->colors[0];
    packet.colors[1] = arg0->colors[1];
    packet.colors[2] = arg0->colors[2];
    packet.colors[3] = arg0->colors[3];
    packet.colors[4] = arg0->colors[4];
    packet.colors[5] = arg0->colors[5];
    packet.colors[6] = arg0->colors[6];
    packet.position = arg0->position;
    packet.flags58 = arg0->flags5C;
    packet.field1C = arg0->field25;
    packet.modes[0] = arg0->modes[0];
    packet.modes[1] = arg0->modes[1];
    packet.field1E = arg0->field26;
    packet.field20 = arg0->field28;
    packet.mode60 = arg0->mode62;
    packet.mode61 = arg0->mode63;
    packet.field22 = arg0->field2A;
    packet.size = arg0->size;
    packet.priority = arg1;
    if (count != 0) {
        do {
            yaw = (func_150ADA20() % (u32) (arg0->yawRange + 1)) + arg0->yawBase;
            pitch = (func_150ADA20() % (u32) (arg0->pitchRange + 1)) + arg0->pitchBase;
            sinePitch = func_151423D8(pitch);
            cosinePitch = func_151423D8(pitch - 0x40);
            sineYaw = func_151423D8(yaw);
            cosineYaw = func_151423D8(yaw - 0x40);
            speed = (func_150ADA68() * arg0->speedRange) + arg0->speedBase;
            packet.life = (func_150ADA20() % (u32) (arg0->lifeRange + 1)) + arg0->lifeBase;
            packet.field10 = (func_150ADA20() % (u32) (arg0->field18 + 1)) + arg0->field14;
            packet.height = (func_150ADA68() * arg0->sizeRange) + arg0->sizeBase;
            horizontal = speed * sinePitch;
            packet.width = packet.height;
            packet.velocity.x = horizontal * cosineYaw;
            packet.velocity.y = -speed * cosinePitch;
            packet.velocity.z = horizontal * sineYaw;
            packet.growth = (func_150ADA68() * arg0->growthRange) + arg0->growthBase;
            packet.colors[7] = (func_150ADA20() % (u32) (arg0->alphaRange + 1)) + arg0->alphaBase;
            result = func_15130280(&packet, arg0->spawnKind, NULL, 4, arg2, arg3);
            if (result != NULL) {
                func_10022EC0((u8 *) result + 0xA8, &extra, 4U);
            }
            count -= 1;
        } while (count != 0);
    }
}
typedef struct {
    s16 countBase, countRange;
    Vec3f position;
    s16 yawBase, pitchBase, yawRange, pitchRange;
    f32 speedBase, speedRange, sizeBase, sizeRange;
    Game17CAF0Color firstColor, secondColor;
    u8 flags;
    s16 lifeBase, lifeRange;
    u16 variant;
    f32 scaleBase, scaleRange;
    u8 modeBase, modeRange;
    s16 fadeStart, fadeRate;
    u8 kind;
} Game1539B4Config;

typedef struct {
    Vec3f position, direction;
    f32 speed, size;
    Game17CAF0Color firstColor, secondColor;
    u8 flags;
    s16 lifetime;
    u16 variant;
    f32 scale;
    u8 mode;
    s16 fadeStart, fadeRate;
} Game1539B4Packet;

void *func_15156190(s32, u8, s32, u8, s32);

void func_151539B4(Game1539B4Config *arg0, u8 arg1) {
    Game1539B4Packet packet;
    Game1539B4Packet *p = &packet;
    s32 count;
    s16 yaw, pitch;
    f32 pitchSin, pitchCos, yawSin;
    f32 radius;

    count = func_150ADA20() % (u32)(arg0->countRange + 1) + arg0->countBase;
    p->position = arg0->position;
    p->firstColor.red = arg0->firstColor.red;
    p->firstColor.green = arg0->firstColor.green;
    p->firstColor.blue = arg0->firstColor.blue;
    p->firstColor.alpha = arg0->firstColor.alpha;
    p->secondColor.red = arg0->secondColor.red;
    p->secondColor.green = arg0->secondColor.green;
    p->secondColor.blue = arg0->secondColor.blue;
    p->secondColor.alpha = arg0->secondColor.alpha;
    p->flags = arg0->flags;
    p->variant = arg0->variant;
    p->fadeStart = arg0->fadeStart;
    p->fadeRate = arg0->fadeRate;
    if (count != 0) {
        do {
            yaw = func_150ADA20() % (u32)(arg0->yawRange + 1) + arg0->yawBase;
            pitch = func_150ADA20() % (u32)(arg0->pitchRange + 1) + arg0->pitchBase;
            pitchSin = func_151423D8(pitch);
            pitchCos = func_151423D8(pitch - 0x40);
            yawSin = func_151423D8(yaw);
            radius = func_151423D8(yaw - 0x40);
            p->direction.x = (10.0f * pitchSin) * radius;
            p->direction.y = -10.0f * pitchCos;
            p->direction.z = (10.0f * pitchSin) * yawSin;
            p->speed = func_150ADA68() * arg0->speedRange + arg0->speedBase;
            p->size = func_150ADA68() * arg0->sizeRange + arg0->sizeBase;
            p->lifetime = func_150ADA20() % (u32)(arg0->lifeRange + 1) + arg0->lifeBase;
            p->scale = func_150ADA68() * arg0->scaleRange + arg0->scaleBase;
            p->mode = func_150ADA20() % (u32)(arg0->modeRange + 1) + arg0->modeBase;
            func_15156190((s32)p, arg0->kind, 0, arg1, 0);
            count--;
        } while (count != 0);
    }
}
void func_1514F640(s32, u8 *);
typedef struct {
    Vec3f position;
    f32 magnitudeBase, magnitudeRange;
    f32 scaleBase, scaleRange;
    f32 directionBase, directionRange;
    s16 countBase, countRange;
    s16 variantBase, variantRange;
    s16 lifeBase, lifeRange;
    s16 modeBase, modeRange;
    u8 kind;
    u8 pad35[3];
    f32 chance;
    s16 field3C, field3E;
    s32 field40;
} Game153CCCConfig;

void func_15153CCC(void *, Game153CCCConfig *, void *, u8, s32);

void func_15153C84(void *arg0, Game153CCCConfig *arg1, void *arg2, u8 arg3, s32 arg4) {
    u8 sp24[0x30];

    func_1514F640((s32)arg0, sp24 + 4);
    func_15153CCC(sp24 + 4, arg1, arg2, arg3, arg4);
}

void *func_151DA6F8(f32 *, f32 *, f32, s16, u8, f32, s32, u8, f32, f32, u8, u8, void *, s16, s16, s32, u8, s32);

void func_15153CCC(void *arg0, Game153CCCConfig *arg1, void *arg2, u8 arg3, s32 arg4) {
    s32 count;
    f32 direction[3];

    if (func_1514F6E8(arg0) != 0) {
        count = (func_150ADA20() % (u32)(arg1->countRange + 1)) + arg1->countBase;
        if (count != 0) {
            do {
                func_1514F808(arg0, func_150ADA68() * arg1->directionRange + arg1->directionBase, direction);
                func_151DA6F8(&arg1->position.x, direction,
                    func_150ADA68() * arg1->scaleRange + arg1->scaleBase,
                    (func_150ADA20() % (u32)(arg1->lifeRange + 1)) + arg1->lifeBase,
                    (func_150ADA20() % (u32)(arg1->modeRange + 1)) + arg1->modeBase,
                    func_150ADA68() * arg1->magnitudeRange + arg1->magnitudeBase,
                    (func_150ADA20() % (u32)(arg1->variantRange + 1)) + arg1->variantBase,
                    func_150ADA68() < arg1->chance, 1.7f, 1.7f, 1,
                    arg1->kind, arg2, arg1->field3C, arg1->field3E,
                    arg1->field40, arg3, arg4);
                count--;
            } while (count != 0);
        }
    }
}

void func_15143794(s16, s16, f32, void *);

typedef struct Game17CAF0AngleRanges {
    s16 yawBase, yawRange;
    s16 pitchBase, pitchRange;
} Game17CAF0AngleRanges;

void func_15153F18(Game17CAF0AngleRanges *arg0, Game153CCCConfig *arg1, void *arg2,
                   u8 arg3, s32 arg4) {
    s32 count;
    f32 direction[3];

    count = (func_150ADA20() % (u32)(arg1->countRange + 1)) + arg1->countBase;
    if (count != 0) {
        do {
            func_15143794((s16)((func_150ADA20() % (u32)(arg0->yawRange + 1)) + arg0->yawBase),
                (s16)((func_150ADA20() % (u32)(arg0->pitchRange + 1)) + arg0->pitchBase),
                func_150ADA68() * arg1->directionRange + arg1->directionBase, direction);
            func_151DA6F8(&arg1->position.x, direction,
                func_150ADA68() * arg1->scaleRange + arg1->scaleBase,
                (s16)((func_150ADA20() % (u32)(arg1->lifeRange + 1)) + arg1->lifeBase),
                (func_150ADA20() % (u32)(arg1->modeRange + 1)) + arg1->modeBase,
                func_150ADA68() * arg1->magnitudeRange + arg1->magnitudeBase,
                (func_150ADA20() % (u32)(arg1->variantRange + 1)) + arg1->variantBase,
                func_150ADA68() < arg1->chance, 1.7f, 1.7f, 1,
                arg1->kind, arg2, arg1->field3C, arg1->field3E, arg1->field40,
                arg3, arg4);
            count--;
        } while (count != 0);
    }
}
typedef struct {
    f32 elapsed, duration, size, alpha, decay;
    u8 mode;
    u8 pad15[3];
} Game1541B8Extra;

void *func_10022EC0(void *, const void *, u32);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
extern f32 D_800A6004, D_800A6008, D_800A600C;
extern f32 D_800A6010, D_800A6014, D_800A6018;

void *func_151541B8(void *arg0, f32 arg1, f32 arg2, f32 arg3,
                    f32 arg4, u8 arg5, s32 arg6) {
    void *result;
    Game154884Descriptor descriptor;
    Game1541B8Extra extra;
    s8 mode;

    if (arg1 <= 0.0f) {
        return 0;
    }
    extra.elapsed = 0.0f;
    extra.duration = arg1;
    extra.size = arg2;
    extra.alpha = arg3;
    extra.decay = arg3 / (arg1 * arg1);
    if (arg4) {
        mode = 1;
    } else {
        mode = 0;
    }
    extra.mode = mode;
    descriptor.field08 = 0.0f;
    descriptor.field0C = arg4;
    descriptor.field00 = 1.0f;
    descriptor.field04 = 1.0f;
    if (arg4) {
        descriptor.angles.x = 0.0f;
    } else {
        descriptor.angles.x = func_150ADA68() * 360.0f;
    }
    descriptor.angles.y = func_150ADA68() * 360.0f;
    if (arg4) {
        descriptor.angles.z = 0.0f;
    } else {
        descriptor.angles.z = func_150ADA68() * 360.0f;
    }
    descriptor.scale.x = 1.0f;
    descriptor.scale.y = 1.0f;
    descriptor.scale.z = 1.0f;
    descriptor.position = *(Vec3f *)arg0;
    descriptor.velocity.x = 0.0f;
    descriptor.velocity.y = 0.0f;
    descriptor.velocity.z = 0.0f;
    if (arg4) {
        descriptor.field40 = 0.0f;
    } else {
        descriptor.field40 = func_150ADA68() * D_800A6004 + D_800A6008;
    }
    if (arg4) {
        descriptor.field44 = func_150ADA68() * D_800A600C + D_800A6010;
    } else {
        descriptor.field44 = 0.0f;
    }
    if (arg4) {
        descriptor.field48 = 0.0f;
    } else {
        descriptor.field48 = func_150ADA68() * D_800A6014 + D_800A6018;
    }
    descriptor.field4C = 0.0f;
    descriptor.field50 = 0x100140;
    descriptor.field56 = 0x54;
    descriptor.field58 = 0;
    descriptor.field5C = 0;
    descriptor.field60 = (u32)arg3;
    descriptor.field61 = 0xF;
    descriptor.field62 = 0;
    descriptor.field63 = 0;
    descriptor.field64 = 0;
    descriptor.field65 = 0;
    descriptor.field66 = 0;
    descriptor.field67 = 0;
    descriptor.field68 = 2;
    descriptor.field6A = 0;
    descriptor.field6C = 0;
    descriptor.field70 = 0;
    descriptor.field72 = 1;
    descriptor.field74 = 0xFF;
    descriptor.field54 = 0x12C;
    result = func_15132A4C(&descriptor, 0, 0, 0x18, arg5, arg6);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x170, &extra, 0x18U);
    }
    return result;
}
extern f32 D_800BE9A4;
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

s32 func_1515452C(u8 *arg0) {
    f32 temp_fv1;
    u8 *temp_v0;

    temp_v0 = (void *)(arg0 + 0x170);
    temp_fv1 = *(f32 *)((u8 *)arg0 + 0x178) * sqrtf(*(f32 *)((u8 *)arg0 + 0x170));
    *(f32 *)((u8 *)arg0 + 0x18) = temp_fv1;
    if (!(*(u8 *)((u8 *)arg0 + 0x184) & 1)) {
        *(f32 *)((u8 *)arg0 + 0x1C) = temp_fv1;
    }
    {
        f32 temp_fv0 = *(f32 *)temp_v0;
    *(s8 *)((u8 *)arg0 + 0x70) = (s8) (u32) (*(f32 *)((u8 *)temp_v0 + 0xC) - (*(f32 *)((u8 *)temp_v0 + 0x10) * temp_fv0 * temp_fv0));
    *(f32 *)temp_v0 += D_800BE9A4;
    if (*(f32 *)((u8 *)temp_v0 + 4) < *(f32 *)temp_v0) {
        return 0;
    }
    *(f32 *)((u8 *)arg0 + 0x20) += *(f32 *)((u8 *)arg0 + 0x50) * D_800BE9A4;
    *(f32 *)((u8 *)arg0 + 0x24) += *(f32 *)((u8 *)arg0 + 0x54) * D_800BE9A4;
    *(f32 *)((u8 *)arg0 + 0x28) += *(f32 *)((u8 *)arg0 + 0x58) * D_800BE9A4;
    return 1;
    }
}
void func_15143794(s16, s16, f32, void *);
s32 func_151C5F44(s32, f32 *, f32, f32, u8, s16, f32, u8, s32, u8, s32);

typedef struct {
    s16 field00;
    s16 field02;
    s32 field04;
    s16 field08;
    s16 field0A;
    s16 field0C;
    s16 field0E;
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    u8 field24;
    u8 field25;
    s16 field26;
    s16 field28;
    u8 pad2A[2];
    f32 field2C;
    f32 field30;
    f32 field34;
    s32 field38;
} Game17CAF0Packet;

void func_15154684(s16 *arg0, u8 arg1, s32 arg2) {
    Game17CAF0Packet *packet = (Game17CAF0Packet *)arg0;
    f32 direction[3];
    s32 count;

    count = (func_150ADA20() % (u32)(packet->field02 + 1)) + packet->field00;
    if (count > 0) {
        do {
            func_15143794((s16)(func_150ADA20() & 0xFF),
                (s16)((func_150ADA20() % (u32)(packet->field0E + 1)) + packet->field0A),
                (func_150ADA68() * packet->field14) + packet->field10, direction);
            func_151C5F44(packet->field04, direction,
                (func_150ADA68() * packet->field1C) + packet->field18,
                packet->field20,
                (func_150ADA20() % (u32)(packet->field25 + 1)) + packet->field24,
                (func_150ADA20() % (u32)(packet->field28 + 1)) + packet->field26,
                func_150ADA68() * packet->field30 + packet->field2C,
                func_150ADA68() < packet->field34, packet->field38, arg1, arg2);
            count--;
        } while (count > 0);
    }
}

void *func_10022EC0(void *, const void *, u32);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
extern f32 D_800A601C, D_800A6020, D_800A6024, D_800A6028, D_800A602C;

void *func_15154884(Vec3f *arg0, f32 arg1, f32 arg2,
                    f32 arg3, u8 arg4, s32 arg5) {
    u8 *result;
    Game154884Descriptor descriptor;
    f32 payload[5];
    f32 random;

    if (arg1 <= 0.0f) {
        return 0;
    }
    payload[0] = arg1;
    payload[1] = arg2;
    payload[3] = 0.0f;
    descriptor.field08 = 0.0f;
    descriptor.field0C = 0.0f;
    descriptor.field00 = 1.0f;
    descriptor.field04 = 1.0f;
    payload[2] = arg3;
    payload[4] = D_800A601C / arg1;
    descriptor.angles.x = func_150ADA68() * 360.0f;
    descriptor.angles.y = func_150ADA68() * 360.0f;
    random = func_150ADA68();
    descriptor.scale.x = 1.0f;
    descriptor.scale.y = 1.0f;
    descriptor.scale.z = 1.0f;
    descriptor.angles.z = random * 360.0f;
    descriptor.position = *arg0;
    descriptor.velocity.x = 0.0f;
    descriptor.velocity.y = 0.0f;
    descriptor.velocity.z = 0.0f;
    random = func_150ADA68();
    descriptor.field44 = 0.0f;
    descriptor.field40 = (random * D_800A6020) + D_800A6024;
    descriptor.field48 = func_150ADA68() * D_800A6028 + D_800A602C;
    descriptor.field4C = 0.0f;
    descriptor.field50 = 0x140;
    descriptor.field56 = 0x55;
    descriptor.field58 = 0;
    descriptor.field5C = 0;
    descriptor.field60 = 0xFF;
    descriptor.field61 = 0x12;
    descriptor.field62 = 0;
    descriptor.field63 = 0;
    descriptor.field64 = 0;
    descriptor.field65 = 0;
    descriptor.field66 = 0;
    descriptor.field67 = 0;
    descriptor.field68 = 2;
    descriptor.field6A = 0;
    descriptor.field6C = 0;
    descriptor.field70 = 0;
    descriptor.field72 = 1;
    descriptor.field74 = 0xFF;
    descriptor.field54 = 0x12C;
    result = func_15132A4C(&descriptor, 0, 0, 0x14, arg4, arg5);
    if (result != 0) {
        func_10022EC0((u8 *) result + 0x170, payload, 0x14);
    }
    return result;
}
/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);

s32 func_15154A88(u8 *arg0) {
    f32 scale;
    u8 *timer;

    timer = arg0 + 0x170;
    scale = func_15047D60(*(f32 *)(arg0 + 0x17C));
    *(f32 *)(arg0 + 0x18) = *(f32 *)(arg0 + 0x1C) = *(f32 *)(timer + 4) * scale;
    arg0[0x70] = (u32)(((u32)*(f32 *)(timer + 8) & 0xFF) * scale);
    *(f32 *)timer -= D_800BE9A4;
    if (*(f32 *)timer <= 0.0f) {
        return 0;
    }
    *(f32 *)(timer + 0xC) += *(f32 *)(timer + 0x10) * D_800BE9A4;
    *(f32 *)(arg0 + 0x20) += *(f32 *)(arg0 + 0x50) * D_800BE9A4;
    *(f32 *)(arg0 + 0x24) += *(f32 *)(arg0 + 0x54) * D_800BE9A4;
    *(f32 *)(arg0 + 0x28) += *(f32 *)(arg0 + 0x58) * D_800BE9A4;
    return 1;
}
