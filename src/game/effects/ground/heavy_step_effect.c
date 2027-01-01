#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/ground/heavy_step_effect.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);
void arc_run_stepped_callback(f32, f32, f32, f32, u8, s8, s16, u8, s32, f32, s32, u8);
f32 random_fraction(void);

typedef struct FootSpawned {
    u8 unk_0[0x170];
    f32 height;
} FootSpawned;

/* Raw callers select foot 0 or 1 and supply the active actor. */
void heavy_step_effect_create(Actor *owner, u8 arg1) {
    Vec3f position;
    s32 joint;
    f32 scale;
    ModelEffectParams particle;
    f32 speed;
    f32 cosv;
    f32 sinv;
    f32 size;
    u8 angle;
    s32 count;
    FootSpawned *spawned;
    f32 radius;

    scale = (owner->xz_scale + owner->y_scale) * 0.5f;
    if (owner == NULL) {
        return;
    }
    if (owner->jointMatrices == NULL) {
        return;
    }
    // RULE-EXCEPTION: uninitialised read, the reference stores joint only for feet 0 and 1 (0x150C12F0, 0x150C12F4) and loads its slot for every foot at 0x150C12FC
    switch (arg1) {
    case 0:
        joint = 0xD;
        break;
    case 1:
        joint = 0x11;
        break;
    }
    matrix_get_position((void *)(s32)owner->jointMatrices, joint, &position.x);
    radius = scale * 80.0f;
    arc_run_stepped_callback(position.x, owner->groundY, position.z, radius, 0, 0x10, 0x10, 0, 0, radius * 4.0f, 0,
                             0xFF);
    expanding_quad_create(-1, (s32)position.x, (s32)((f32)(s32)owner->groundY + 2.0f), (s32)position.z, 0xB, 0x13,
                          0, 0xFF, 0);
    particle.modelIndex = 5;
    particle.flags = 0x29E8;
    particle.callbackSet = 0;
    particle.visibility = 0;
    particle.alpha = 0xFF;
    particle.updateCallback = 1;
    particle.updateCallback2 = 0;
    particle.groundCallback = 0;
    particle.secondListCallback = 0;
    particle.wallCallback = 0;
    particle.expiredCallback = 0;
    particle.impactCallback = 0;
    particle.matrixCallback = 0;
    particle.lightMode = 1;
    particle.actor = owner;
    particle.scale.x = 1.0f;
    particle.scale.y = 1.0f;
    particle.scale.z = 1.0f;
    particle.bounce = 0.4f;
    particle.rotationSpeed.z = 0.0f;
    particle.gravity = -0.9f;
    particle.actorKey = owner->unique_id;
    particle.fadeTime = 0x10;
    particle.fadeRate = 0xF;
    count = (random_u32() & 7) + 5;
    while (count--) {
        angle = random_u32() & 0xFF;
        speed = ((random_fraction() * 0.9f) + 0.1f) * 18.0f * scale;
        cosv = effect_cos_byte(angle - 0x40);
        sinv = effect_cos_byte(angle);
        particle.timer = (random_u32() & 0x1F) + 0xF;
        particle.position.x = (radius * cosv) + position.x;
        particle.position.y = owner->groundY + 2.0f;
        particle.velocity.y = speed;
        particle.position.z = (radius * sinv) + position.z;
        particle.velocity.x = speed * cosv;
        particle.velocity.z = speed * sinv;
        size = ((random_fraction() * 0.9f) + 0.1f) * scale * 2.23f;
        particle.xzScale = size;
        particle.yScale = size;
        particle.groundOffset = size;
        particle.rotation.x = random_fraction() * 360.0f;
        particle.rotation.y = random_fraction() * 360.0f;
        particle.rotation.z = random_fraction() * 360.0f;
        particle.rotationSpeed.x = 25.0f - (random_fraction() * 50.0f);
        particle.rotationSpeed.y = 25.0f - (random_fraction() * 50.0f);
        spawned = model_effect_create(&particle, 3, 0xFF, 4, 0xFF, 0);
        if (spawned != NULL) {
            spawned->height = owner->groundY;
        }
    }
}
