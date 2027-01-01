#include "types.h"
#include "game_functions.h"
#include "game_view.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/liquids/spray_emitter.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_loader_transfer_emission_groups.md
 */

typedef struct SprayEmitter {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 key;
    u8 unk_D[3];
    s16 yaw;
    s16 yawSpread;
    s16 pitch;
    s16 pitchRange;
    f32 x;
    f32 y;
    f32 z;
    f32 deltaX;
    f32 deltaY;
    f32 deltaZ;
    f32 speedBase;
    f32 speedRange;
    f32 rateBase;
    f32 rateRange;
    f32 widthBase;
    f32 widthRange;
    s16 alphaBase;
    s16 alphaRange;
    f32 gravityBase;
    f32 gravityRange;
    s16 timerBase;
    s16 timerRange;
    s32 capacityBase;
    s32 capacityRange;
    s16 distanceCheckTimer;
    u8 unk_62[2];
    f32 spawnBudget;
    f32 rippleHeight;
    s16 *leaf;
    u8 rippleFlags;
} SprayEmitter;

void *memcpy(void *, const void *, u32);
void collision_select_layer(s32);
s32 spatial_tree_find_leaf(s32, s32);

void spray_emitter_create(void *params, u8 enableRipples) {
    f32 deltaY;
    s32 ripples;
    SprayEmitter *effect;

    effect = effect_create(0x1A, 1, 0x78, 1, 0xFF, 1);
    if (effect != 0) {
        memcpy(&effect->yaw, params, 0x50);
        collision_select_layer(0);
        effect->leaf = (s16 *)spatial_tree_find_leaf(
            (s32)(effect->x + (effect->deltaX * 0.5f)),
            (s32)(effect->z + (effect->deltaZ * 0.5f)));
        if (enableRipples != 0) {
            ripples = 1;
        } else {
            ripples = 0;
        }
        deltaY = effect->deltaY;
        effect->rippleFlags = ripples;
        effect->distanceCheckTimer = 0;
        effect->spawnBudget = 0.0f;
        if (deltaY < 0.0f) {
            effect->rippleHeight = effect->y + deltaY;
            return;
        }
        effect->rippleHeight = effect->y;
    }
}
f32 random_fraction(void);

void spray_emitter_update(SprayEmitter *emitter) {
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
    SprayEmitter *effect;
    s32 secondaryUpdate;

    effect = emitter;
    if (effect->leaf == NULL || view_mask_is_hidden(effect->leaf) == 0) {
        effect->distanceCheckTimer -= gFrameTicks;
        if (effect->distanceCheckTimer < 0) {
            effect->distanceCheckTimer += 50;
            found = 0;
            for (i = 0; i <= gViewLastIndex && found == 0; i++) {
                player = gViewOrder[i];
                values = &gCameras[player].position.x;
                dx = values[0] - emitter->x;
                dy = values[1] - emitter->y;
                dz = values[2] - emitter->z;
                if (dx * dx + dy * dy + dz * dz < 2500000.0f) {
                    found = 1;
                }
            }
            if (found == 0) {
                return;
            }
        }
        effect->spawnBudget += (effect->rateBase + random_fraction() * effect->rateRange) * gFrameTimeStep;
        if (effect->spawnBudget > 1.0f) {
            height = effect->rippleHeight;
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
                spawn.capacity = random_u32() % (u32)(effect->capacityRange + 1) + effect->capacityBase;
                {
                    f32 random;

                    random = random_fraction();
                    spawn.position.x = emitter->x + random * effect->deltaX;
                    spawn.position.y = emitter->y + random * effect->deltaY;
                    spawn.position.z = emitter->z + random * effect->deltaZ;
                }
                motion.width = random_fraction() * effect->widthRange + effect->widthBase;
                {
                    s16 yaw, pitch;
                    f32 speed;
                    f32 sinYaw, cosYaw, sinPitch, cosPitch;
                    f32 horizontal;

                    yaw = effect->yaw - random_u32() % (u32)(effect->yawSpread * 2 + 1) - -effect->yawSpread;
                    pitch = random_u32() % (u32)(effect->pitchRange + 1) + effect->pitch;
                    speed = random_fraction() * effect->speedRange + effect->speedBase;
                    sinYaw = effect_cos_byte(yaw);
                    cosYaw = effect_cos_byte(yaw - 0x40);
                    sinPitch = effect_cos_byte(pitch);
                    cosPitch = effect_cos_byte(pitch - 0x40);
                    horizontal = speed * sinPitch;
                    motion.velocity.x = horizontal * cosYaw;
                    motion.velocity.y = -speed * cosPitch;
                    motion.velocity.z = horizontal * sinYaw;
                }
                motion.gravity = random_fraction() * effect->gravityRange + effect->gravityBase;
                motion.alpha = random_u32() % (u32)(effect->alphaRange + 1) + effect->alphaBase;
                spawn.timer = random_u32() % (u32)(effect->timerRange + 1) + effect->timerBase;
                if (effect->rippleFlags & 1) {
                    secondaryUpdate = 10;
                } else {
                    secondaryUpdate = 0;
                }
                particle = trail_effect_create_with_motion(&spawn, &motion, 8, 1, secondaryUpdate,
                                         0, 0, 0, 0, 0, 0, &options, 0, effect->key, effect->group);
                if (particle != NULL) {
                    values = particle->data;
                    memcpy(&values[18], &height, 4);
                }
                effect->spawnBudget -= 1.0f;
            } while (effect->spawnBudget > 1.0f);
        }
    }
}
typedef struct SprayTrailPayload {
    TrailMotion motion;
    f32 height;
} SprayTrailPayload;

u8 liquid_get_level_kind(void);
void liquid_ripple_create(s32, f32, s16, s32, f32 *, u8, s32);
f32 random_fraction(void);

s32 spray_trail_check_water(TrailEffect *trail) {
    f64 chance;
    SprayTrailPayload *payload;
    TrailMotionPoint *points;
    f32 position[3];

    points = trail->points;
    payload = trail->data;
    if (points[trail->tail].position.y < payload->height) {
        chance = (f64)random_fraction();
        if (chance < 0.8) {
            position[0] = points[trail->tail].position.x;
            position[1] = payload->height;
            position[2] = points[trail->tail].position.z;
            liquid_ripple_create(liquid_get_level_kind() & 0xFF, payload->motion.width * 6.0f,
                          payload->motion.alpha, 0, position, trail->eventKey,
                          trail->link.group);
        }
        payload->motion.update = 4;
        payload->height = -10000.0f;
    }
    return 1;
}
