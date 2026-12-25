#include "types.h"
#include "game_functions.h"
#include "game_view.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1B6DB0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_loader_transfer_emission_groups.md
 */

typedef struct Game1B6DB0Effect {
    u8 pad0;
    u8 field01;
    u8 pad2[0xA];
    u8 field0C;
    u8 padD[3];
    s16 field10;
    s16 field12;
    s16 field14;
    s16 field16;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    f32 field2C;
    f32 field30;
    f32 field34;
    f32 field38;
    f32 field3C;
    f32 field40;
    f32 field44;
    s16 field48;
    s16 field4A;
    f32 field4C;
    f32 field50;
    s16 field54;
    s16 field56;
    s32 field58;
    s32 field5C;
    s16 field60;
    u8 pad62[2];
    f32 field64;
    f32 field68;
    s16 *field6C;
    u8 field70;
} Game1B6DB0Effect;

void *func_10022EC0(void *, const void *, u32);
void func_1510F800(s32);
s32 func_1510FD20(s32, s32);

void func_15189900(void *arg0, u8 arg1) {
    f32 temp_fv0;
    s32 var_v0;
    Game1B6DB0Effect *effect;

    effect = func_15167A68(0x1A, 1, 0x78, 1, 0xFF, 1);
    if (effect != 0) {
        func_10022EC0(&effect->field10, arg0, 0x50);
        func_1510F800(0);
        effect->field6C = (s16 *)func_1510FD20(
            (s32)(effect->field18 + (effect->field24 * 0.5f)),
            (s32)(effect->field20 + (effect->field2C * 0.5f)));
        if (arg1 != 0) {
            var_v0 = 1;
        } else {
            var_v0 = 0;
        }
        temp_fv0 = effect->field28;
        effect->field70 = var_v0;
        effect->field60 = 0;
        effect->field64 = 0.0f;
        if (temp_fv0 < 0.0f) {
            effect->field68 = effect->field1C + temp_fv0;
            return;
        }
        effect->field68 = effect->field1C;
    }
}
typedef struct Game1B6DB0Spawn {
    f32 x, y, z;
    s16 lifetime, flags;
    s32 callbackSet;
    u8 updateCallback3, capacity;
} Game1B6DB0Spawn;

typedef struct Game1B6DB0Motion {
    f32 width, vx, vy, vz, gravity, field14;
    u8 flags, texture, intensity, alpha;
    s16 fadeOutStart, fadeOutRate;
} Game1B6DB0Motion;

typedef struct Game1B6DB0Options {
    s32 renderFlags, geometrySet, geometryClear, renderMode, combineMode, renderFlags2, renderFlags3;
    u8 primMode, envMode;
} Game1B6DB0Options;

f32 func_150ADA68(void);

void func_15189A00(Game1B6DB0Effect *arg0) {
    Game1B6DB0Effect *effect;
    s32 found;
    s32 i;
    u8 player;
    f32 *values;
    f32 dx, dy, dz;
    TrailEffect *particle;
    Game1B6DB0Spawn spawn;
    Game1B6DB0Motion motion;
    f32 height;
    Game1B6DB0Options options;
    s32 flag;

    effect = arg0;
    if (effect->field6C == NULL || func_151464B8(effect->field6C) == 0) {
        effect->field60 -= D_800BE9E4;
        if (effect->field60 < 0) {
            effect->field60 += 50;
            found = 0;
            for (i = 0; i <= D_80082FA0 && found == 0; i++) {
                player = D_800BE630[i];
                values = &D_800DBFF0[player].position.x;
                dx = values[0] - arg0->field18;
                dy = values[1] - arg0->field1C;
                dz = values[2] - arg0->field20;
                if (dx * dx + dy * dy + dz * dz < 2500000.0f) {
                    found = 1;
                }
            }
            if (found == 0) {
                return;
            }
        }
        effect->field64 += (effect->field38 + func_150ADA68() * effect->field3C) * D_800BE9A4;
        if (effect->field64 > 1.0f) {
            height = effect->field68;
            spawn.callbackSet = 1;
            spawn.flags = 5;
            motion.fadeOutStart = 0x10;
            motion.fadeOutRate = 0xF;
            motion.field14 = -10000.0f;
            motion.flags = 0x48;
            motion.texture = 3;
            motion.intensity = 0xFF;
            options.renderFlags = 0;
            options.geometrySet = 1;
            options.geometryClear = 0x160600;
            options.renderMode = 3;
            options.combineMode = 0x22;
            options.renderFlags2 = 0x80;
            options.renderFlags3 = 0x20;
            options.primMode = 0;
            options.envMode = 7;
            do {
                spawn.capacity = func_150ADA20() % (u32)(effect->field5C + 1) + effect->field58;
                {
                    f32 random;

                    random = func_150ADA68();
                    spawn.x = arg0->field18 + random * effect->field24;
                    spawn.y = arg0->field1C + random * effect->field28;
                    spawn.z = arg0->field20 + random * effect->field2C;
                }
                motion.width = func_150ADA68() * effect->field44 + effect->field40;
                {
                    s16 yaw, pitch;
                    f32 speed;
                    f32 sinYaw, cosYaw, sinPitch, cosPitch;
                    f32 horizontal;

                    yaw = effect->field10 - func_150ADA20() % (u32)(effect->field12 * 2 + 1) - -effect->field12;
                    pitch = func_150ADA20() % (u32)(effect->field16 + 1) + effect->field14;
                    speed = func_150ADA68() * effect->field34 + effect->field30;
                    sinYaw = func_151423D8(yaw);
                    cosYaw = func_151423D8(yaw - 0x40);
                    sinPitch = func_151423D8(pitch);
                    cosPitch = func_151423D8(pitch - 0x40);
                    horizontal = speed * sinPitch;
                    motion.vx = horizontal * cosYaw;
                    motion.vy = -speed * cosPitch;
                    motion.vz = horizontal * sinYaw;
                }
                motion.gravity = func_150ADA68() * effect->field50 + effect->field4C;
                motion.alpha = func_150ADA20() % (u32)(effect->field4A + 1) + effect->field48;
                spawn.lifetime = func_150ADA20() % (u32)(effect->field56 + 1) + effect->field54;
                if (effect->field70 & 1) {
                    flag = 10;
                } else {
                    flag = 0;
                }
                particle = func_15147DA0(&spawn, &motion, 8, 1, flag,
                                         0, 0, 0, 0, 0, 0, &options, 0, effect->field0C, effect->field01);
                if (particle != NULL) {
                    values = particle->data;
                    func_10022EC0(&values[18], &height, 4);
                }
                effect->field64 -= 1.0f;
            } while (effect->field64 > 1.0f);
        }
    }
}
typedef struct Game1B6DB0TrailPayload {
    TrailMotion motion;
    f32 height;
} Game1B6DB0TrailPayload;

u8 func_151D8E20(void);
void func_151DBCBC(s32, f32, s16, s32, f32 *, u8, s32);
f32 func_150ADA68(void);

s32 func_15189EBC(TrailEffect *arg0) {
    f64 chance;
    Game1B6DB0TrailPayload *payload;
    TrailMotionPoint *points;
    f32 position[3];

    points = arg0->points;
    payload = arg0->data;
    if (points[arg0->tail].position.y < payload->height) {
        chance = (f64)func_150ADA68();
        if (chance < 0.8) {
            position[0] = points[arg0->tail].position.x;
            position[1] = payload->height;
            position[2] = points[arg0->tail].position.z;
            func_151DBCBC(func_151D8E20() & 0xFF, payload->motion.width * 6.0f,
                          payload->motion.alpha, 0, position, arg0->unk_0C,
                          arg0->link.group);
        }
        payload->motion.update = 4;
        payload->height = -10000.0f;
    }
    return 1;
}
