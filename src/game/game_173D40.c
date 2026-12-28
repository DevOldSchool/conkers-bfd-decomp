#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_173D40.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dispatch_position_groups.md
 */

s32 collision_find_ground(f32 *, u16, f32, void *);
void collision_get_actor_ground(void *, void *);

s32 func_15146890(f32 *arg0, Actor *arg1, s32 arg2, u8 arg3) {
    f32 position[3];
    s32 var_a1;

    if ((arg3 != 1) && (arg3 != 2)) {
        return 0;
    }
    if (arg3 == 1) {
        var_a1 = 0x13;
    } else {
        var_a1 = 0x17;
    }
    matrix_get_position(arg1->jointMatrices, var_a1, arg0);
    if (arg2 == 0) {
        return 1;
    }
    position[0] = arg0[0];
    position[1] = arg0[1] + 10.0f;
    position[2] = arg0[2];
    collision_get_actor_ground((void *)arg2, arg1);
    return collision_find_ground(position, 0, arg0[1] - 50.0f, (void *)arg2);
}
s32 func_151420F8();
u32 zone_find_first_actor_hit(u32, s32, s32 *, s32);

s32 func_15146970(u32 arg0, void *arg1) {
    switch (arg0) {
    case 8:
        return 0x10;
    case 7:
        return 0xF;
    case 5:
        return 5;
    case 2:
        return 2;
    case 0:
        return 0;
    case 1:
        if (gLevel == LEVEL_W2_OUTSIDE_MOLEHOLE) {
            if (func_151420F8(arg1) != 0) {
                return 6;
            }
            return 3;
        }
        return 1;
    case 4:
        return 4;
    case 3:
        return 3;
    case 6: {
        const s32 ids[5] = { 0x401D, 0x401E, 0x401F, 0x4020, 0x4021 };

        if (zone_find_first_actor_hit((Actor *)arg1 - gActors, 5, (s32 *)ids,
                          (s32)arg1) == -1) {
            return -1;
        }
    }
        return 6;
    default:
        return -1;
    }
}
void func_15150F90(ParticleBurstConfig *, u8, u8, s32);

void func_15146A98(Actor *arg0, s32 arg1, s32 arg2) {
    Vec3f position;
    ParticleBurstConfig effect;

    if (arg0->jointMatrices == 0) {
        return;
    }
    func_15146890((f32 *)&position, arg0, 0, (u8)arg1);
    effect.countBase = 5;
    effect.countRange = 0x16;
    effect.position = position;
    effect.scaleBase = 0.024999999f;
    effect.scaleRange = 0.0199f;
    effect.angleBase = 0;
    effect.angleRange = 0xFF;
    effect.pitchBase = -0x14;
    effect.pitchRange = 0xE;
    effect.kind = 3;
    effect.lifeBase = 0x19;
    effect.lifeRange = 0x19;
    effect.speedBase = 6.0f;
    effect.speedRange = 3.0f;
    effect.spin = 7.9760003f;
    effect.gravityBase = -0.40300003f;
    effect.gravityRange = 0.284f;
    effect.damping = 0.95355f;
    func_15150F90(&effect, 0, 0xFF, 1);
}
void func_15146BF8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

void func_15146BB8(s32 arg0, s32 arg1, s32 arg2) {
    func_15146BF8(arg0, arg1, arg2, 0);
}
void func_15146BD8(s32 arg0, s32 arg1, s32 arg2) {
    func_15146BF8(arg0, arg1, arg2, 1);
}
void ground_decal_create(s32, void *, f32, s32, f32 *, u8);

void func_15146BF8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    struct {
        s32 work[9];
        f32 position[3];
    } locals;

    if (*(s32 *)((u32)arg0 + 0x1D4U) != 0) {
        if (func_15146890(locals.position, (void *)arg0,
                          (s32)locals.work, (u8)arg1) != 0) {
            ground_decal_create((u8)((u8)arg3 != 0 ? 0xC : 0xB), locals.work,
                          (f32)arg2 * 0.0076923077f,
                          (u32)(*(f32 *)((u32)arg0 + 0x40U) * 0.7111111f) & 0xFF,
                          locals.position, (u8)arg1);
            if (arg2 >= 0x73) {
                func_15142180(2, (s32 *)locals.position, locals.work[6], 1.0f, 1.0f);
            }
        }
    }
}
void ground_decal_create(s32, void *, f32, s32, f32 *, u8);

void func_15146D60(Actor *arg0, s32 arg1, s32 arg2) {
    f32 position[3];
    s32 work[9];

    if (arg0->jointMatrices == 0) {
        return;
    }
    if (func_15146890(position, arg0, (s32)work, (u8)arg1) != 0) {
        ground_decal_create(0xA, work, (f32)arg2 * 0.011764706f,
                      (u32)(arg0->yaw * 0.7111111f) & 0xFF,
                      position, (u8)arg1);
    }
}
typedef struct Game146E84Work {
    u8 data[0x24];
    f32 position[3];
} Game146E84Work;



s32 func_15146890(f32 *, Actor *, s32, u8);
f32 random_fraction(void);
u8 liquid_get_level_kind(void);
void liquid_splat_create(u8, f32, u8, s32, f32 *, s16,
                   u8, u8, u8, u8, s32);

void func_15146E84(void *arg0, s32 arg1, s32 arg2) {
    Game146E84Work work;
    u8 kind;
    f32 copy[3];

    if (((Actor *)arg0)->jointMatrices == NULL) {
        return;
    }
    if (func_15146890(work.position, arg0,
                       (s32)work.data, (u8)arg1) == 0) {
        return;
    }
    kind = liquid_get_level_kind();
    if (arg2 >= 0x47) {
        func_15142180(kind, work.position,
                       *(s32 *)(work.data + 0x18), 1.0f, 1.0f);
    }
    copy[0] = work.position[0];
    copy[1] = *(f32 *)work.data;
    copy[2] = work.position[2];
    if (random_u32() & 1) {
        liquid_splat_create(kind,
                       random_fraction() * 10.0f + 10.0f,
                       random_u32() % 101U + 0x64,
                       (s32)(work.data + 4), copy,
                       (random_u32() % 41U) + 0x50,
                       1, 1, 0, 0xFF, 1);
        return;
    }
    liquid_splash_sprite_create(kind, random_fraction() * 8.0f + 5.0f,
                   random_u32() % 101U + 0x64,
                   copy, 1, 0xFF, 1);
}
s32 func_15146890(f32 *, Actor *, s32, u8);
f32 random_fraction(void);
void arc_run_point_callback(f32, f32, s32, f32, s16, s16, s16, u8, s32, f32, s32, u8);

void func_15147040(Actor *arg0, s32 arg1, s32 arg2) {
    f32 coordinates[3];
    s16 sp42;

    if (arg0->jointMatrices == 0) {
        return;
    }
    func_15146890(coordinates, arg0, 0, (u8)arg1);
    sp42 = (s16)((random_u32() % 11U) + 5);
    arc_run_point_callback(coordinates[0], coordinates[1], *(s32 *)&coordinates[2], random_fraction() * 11.0f,
                  0, 0xFF, sp42, 0x16, 0, 0.0f, 0, 0xFF);
}
void *memcpy(void *, const void *, u32);
void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);
void math_spherical_to_vector(s16, s16, f32, void *);
f32 random_fraction(void);

s32 func_151470FC(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                   s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14) {
    SpriteEffectParams packet;
    SpriteEffect *temp_v0;
    f32 sp2C;
    f32 fraction;
    u32 sp24;

    packet.texture = 0x29;
    packet.modes = 0xE03;
    packet.geometrySet = 0x200005;
    packet.geometryClear = 0;
    packet.timer = (random_u32() & 0xFU) + 0x14;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.red2 = 0xB0;
    packet.green2 = 0xA0;
    packet.blue2 = 0x2A;
    packet.red = 0x40;
    packet.green = 0xB;
    packet.blue = 0x6A;
    packet.colorAlpha = 0xFF;
    packet.alpha = (random_u32() % 101U) + 0x64;
    packet.intensity = 0xFF;
    packet.unk_60 = 3;
    packet.unk_61 = 3;
    packet.halfHeight = (random_fraction() * 95.0f) + 101.0f;
    packet.position.x = arg2;
    packet.position.y = arg3;
    packet.position.z = arg4;
    packet.halfWidth = packet.halfHeight;
    sp24 = random_u32();
    fraction = random_fraction();
    math_spherical_to_vector(((s16 *)&arg8)[1], (s16) ((sp24 % 11U) - 0xB), ((fraction * 396.0f) + 202.0f) * 0.01f, &packet.velocity);
    packet.flags = 0xE05;
    packet.gravity = 0.0f;
    if (random_u32() & 1) {
        packet.flags |= 0x40;
    }
    if (random_u32() & 1) {
        packet.flags |= 0x80;
    }
    packet.updateCallback = 0xA;
    packet.expiredCallback = -1;
    packet.fadeTime = 0x14;
    packet.fadeRate = 0xC;
    packet.unk_22 = 0x1B;
    packet.unk_24 = 1.02f;
    sp2C = 0.94000006f;
    temp_v0 = sprite_effect_create(&packet, 1U, 4, ((u8 *)&arg14)[3], 1);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 1, &sp2C, 4U);
    }
    return 1;
}

void func_15147318(Actor *arg0, s32 arg1, s32 arg2) {
    f32 position[3];
    s32 work[9];

    if (arg0->jointMatrices == 0) {
        return;
    }
    if (func_15146890(position, arg0, (s32)work, (u8)arg1) != 0) {
        if (arg2 >= 0x73) {
            func_15142180(0, position, work[6], 1.0f, 1.0f);
        }
        ground_decal_create(gLiquidSplatTextureCallbacks[0]() & 0xFF, work,
                      (f32)arg2 * 0.0076923077f,
                      (u32)(arg0->yaw * 0.7111111f) & 0xFF,
                      position, (u8)arg1);
    }
}

void func_15147478(Actor *arg0, s32 arg1, s32 arg2) {
    f32 position[3];
    s32 work[9];

    if (arg0->jointMatrices == 0) {
        return;
    }
    if (func_15146890(position, arg0, (s32)work, (u8)arg1) != 0) {
        ground_decal_create(D_8008FD1C() & 0xFF, work,
                      (f32)arg2 * 0.0076923077f,
                      (u32)(arg0->yaw * 0.7111111f) & 0xFF,
                      position, (u8)arg1);
        if (arg2 >= 0x73) {
            func_15142180(6, position, work[6], 1.0f, 1.0f);
        }
    }
}

void func_151475D8(Actor *arg0, s32 arg1, s32 arg2) {
    f32 position[3];
    s32 work[9];

    if (arg0->jointMatrices == 0) {
        return;
    }
    if (func_15146890(position, arg0, (s32)work, (u8)arg1) != 0) {
        ground_decal_create(D_8008FD30() & 0xFF, work,
                      (f32)arg2 * 0.0076923077f,
                      (u32)(arg0->yaw * 0.7111111f) & 0xFF,
                      position, (u8)arg1);
        if (arg2 >= 0x73) {
            func_15142180(0xB, position, work[6], 1.0f, 1.0f);
        }
    }
}
