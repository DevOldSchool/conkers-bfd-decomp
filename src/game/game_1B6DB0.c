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
    u8 group;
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

void *memcpy(void *, const void *, u32);
void collision_select_layer(s32);
s32 spatial_tree_find_leaf(s32, s32);

void func_15189900(void *arg0, u8 arg1) {
    f32 temp_fv0;
    s32 var_v0;
    Game1B6DB0Effect *effect;

    effect = effect_create(0x1A, 1, 0x78, 1, 0xFF, 1);
    if (effect != 0) {
        memcpy(&effect->field10, arg0, 0x50);
        collision_select_layer(0);
        effect->field6C = (s16 *)spatial_tree_find_leaf(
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
f32 random_fraction(void);

void func_15189A00(Game1B6DB0Effect *arg0) {
    s32 found;
    s32 i;
    u8 player;
    f32 *values;
    f32 dx;
    f32 dy;
    f32 dz;
    TrailEffect *particle;
    TrailEffectParams spawn;
    TrailMotionParams motion;
    f32 height;
    TrailRenderParams options;
    Game1B6DB0Effect *effect;
    s32 flag;

    effect = arg0;
    if (effect->field6C == NULL || view_mask_is_hidden(effect->field6C) == 0) {
        effect->field60 -= gFrameTicks;
        if (effect->field60 < 0) {
            effect->field60 += 50;
            found = 0;
            for (i = 0; i <= gViewLastIndex && found == 0; i++) {
                player = gViewOrder[i];
                values = &gCameras[player].position.x;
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
        effect->field64 += (effect->field38 + random_fraction() * effect->field3C) * gFrameTimeStep;
        if (effect->field64 > 1.0f) {
            height = effect->field68;
            spawn.callbackSet = 1;
            spawn.flags = 5;
            motion.fadeOutStart = 0x10;
            motion.fadeOutRate = 0xF;
            motion.unk_14 = -10000.0f;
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
                spawn.capacity = random_u32() % (u32)(effect->field5C + 1) + effect->field58;
                {
                    f32 random;

                    random = random_fraction();
                    spawn.position.x = arg0->field18 + random * effect->field24;
                    spawn.position.y = arg0->field1C + random * effect->field28;
                    spawn.position.z = arg0->field20 + random * effect->field2C;
                }
                motion.width = random_fraction() * effect->field44 + effect->field40;
                {
                    s16 yaw, pitch;
                    f32 speed;
                    f32 sinYaw, cosYaw, sinPitch, cosPitch;
                    f32 horizontal;

                    yaw = effect->field10 - random_u32() % (u32)(effect->field12 * 2 + 1) - -effect->field12;
                    pitch = random_u32() % (u32)(effect->field16 + 1) + effect->field14;
                    speed = random_fraction() * effect->field34 + effect->field30;
                    sinYaw = effect_cos_byte(yaw);
                    cosYaw = effect_cos_byte(yaw - 0x40);
                    sinPitch = effect_cos_byte(pitch);
                    cosPitch = effect_cos_byte(pitch - 0x40);
                    horizontal = speed * sinPitch;
                    motion.velocity.x = horizontal * cosYaw;
                    motion.velocity.y = -speed * cosPitch;
                    motion.velocity.z = horizontal * sinYaw;
                }
                motion.gravity = random_fraction() * effect->field50 + effect->field4C;
                motion.alpha = random_u32() % (u32)(effect->field4A + 1) + effect->field48;
                spawn.timer = random_u32() % (u32)(effect->field56 + 1) + effect->field54;
                if (effect->field70 & 1) {
                    flag = 10;
                } else {
                    flag = 0;
                }
                particle = trail_effect_create_with_motion(&spawn, &motion, 8, 1, flag,
                                         0, 0, 0, 0, 0, 0, &options, 0, effect->field0C, effect->group);
                if (particle != NULL) {
                    values = particle->data;
                    memcpy(&values[18], &height, 4);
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

u8 liquid_get_level_kind(void);
void liquid_ripple_create(s32, f32, s16, s32, f32 *, u8, s32);
f32 random_fraction(void);

s32 func_15189EBC(TrailEffect *arg0) {
    f64 chance;
    Game1B6DB0TrailPayload *payload;
    TrailMotionPoint *points;
    f32 position[3];

    points = arg0->points;
    payload = arg0->data;
    if (points[arg0->tail].position.y < payload->height) {
        chance = (f64)random_fraction();
        if (chance < 0.8) {
            position[0] = points[arg0->tail].position.x;
            position[1] = payload->height;
            position[2] = points[arg0->tail].position.z;
            liquid_ripple_create(liquid_get_level_kind() & 0xFF, payload->motion.width * 6.0f,
                          payload->motion.alpha, 0, position, arg0->unk_0C,
                          arg0->link.group);
        }
        payload->motion.update = 4;
        payload->height = -10000.0f;
    }
    return 1;
}
