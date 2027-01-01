#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/particles/explosion_debris.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups_continued.md
 */

typedef struct ExplosionDebrisTrail {
    f32 *x, *y, *z;
    f32 radius;
    f32 rate;
    s16 duration;
    u8 flags, emitter;
    u8 unk_18[4];
} ExplosionDebrisTrail;

typedef struct ExplosionDebrisParams {
    s16 count;
    u8 unk_2[2];
    Vec3f position;
    s16 timer;
    u8 unk_12[2];
    f32 radius;
    s16 azimuthBase, azimuthRange;
    s16 pitchBase, pitchRange;
    f32 speedBase, speedRange;
    f32 upBase, upRange;
    Vec3f direction;
    f32 sizeBase, sizeRange;
    f32 gravityBase, gravityRange;
    f32 spinBase, spinRange;
    u8 spawnFlames, useExpiry;
    s16 flameLifeBase, flameLifeRange;
} ExplosionDebrisParams;

void *memcpy(void *, const void *, u32);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);
f32 random_fraction();

void explosion_emit_debris(ExplosionDebrisParams *params, u8 velocityMode, u8 eventKey, s32 group) {
    ModelEffect *result;
    ModelEffectParams desc;
    s16 count;
    ExplosionDebrisState entry;
    f32 size;
    u8 azimuth;
    f32 sinAzimuth, cosAzimuth;
    u8 pitchDown;
    f32 sinPitchDown, cosPitchDown;
    f32 speed, horizontal;
    ExplosionDebrisState *state;
    void *linked;
    ExplosionDebrisTrail link;

    count = params->count;
    desc.scale.x = 1.0f;
    desc.scale.y = 1.0f;
    desc.scale.z = 1.0f;
    desc.flags = 0x21E9;
    desc.callbackSet = 0;
    desc.timer = params->timer;
    desc.bounce = 0.2f;
    desc.modelIndex = 0x1B;
    desc.rotation.x = 0.0f;
    desc.rotation.y = 0.0f;
    desc.rotation.z = 0.0f;
    desc.rotationSpeed.y = 0.0f;
    entry.settleVelocity = -18.0f;
    entry.spawnFlames = params->spawnFlames;
    entry.useExpiry = params->useExpiry;
    entry.flameLifeBase = params->flameLifeBase;
    entry.flameLifeRange = params->flameLifeRange;
    desc.visibility = 0;
    desc.alpha = 0xFF;
    desc.updateCallback = 1;
    desc.updateCallback2 = 5;
    desc.groundCallback = 4;
    desc.secondListCallback = 0;
    desc.wallCallback = 0;
    desc.expiredCallback = 1;
    desc.impactCallback = 0;
    desc.matrixCallback = 0;
    desc.lightMode = 0;
    desc.actor = 0;
    desc.actorKey = 0;
    desc.fadeTime = 0x20;
    desc.fadeRate = 7;
    while (count--) {
        azimuth = random_u32() % (u32)(params->azimuthRange + 1) + params->azimuthBase;
        pitchDown = random_u32() % (u32)(params->pitchRange + 1) + params->pitchBase;
        sinAzimuth = effect_cos_byte(azimuth - 64);
        cosAzimuth = effect_cos_byte(azimuth);
        sinPitchDown = effect_cos_byte(pitchDown - 64);
        cosPitchDown = effect_cos_byte(pitchDown);
        speed = random_fraction() * params->radius;
        horizontal = speed * cosPitchDown;
        desc.position.x = params->position.x + horizontal * sinAzimuth;
        desc.position.y = params->position.y - speed * sinPitchDown;
        desc.position.z = params->position.z + horizontal * cosAzimuth;
        switch (velocityMode) {
        case 0: {
            f32 horizontalSpeed;
            horizontalSpeed = random_fraction() * params->speedRange + params->speedBase;
            speed = random_fraction() * params->upRange + params->upBase;
            desc.velocity.x = horizontalSpeed * sinAzimuth;
            desc.velocity.y = speed;
            desc.velocity.z = horizontalSpeed * cosAzimuth;
        }
            break;
        case 1: {
            f32 radialSpeed;
            speed = random_fraction() * params->speedRange + params->speedBase;
            radialSpeed = speed * cosPitchDown;
            desc.velocity.x = radialSpeed * sinAzimuth;
            desc.velocity.y = -speed * sinPitchDown;
            desc.velocity.z = radialSpeed * cosAzimuth;
        }
            break;
        case 2:
            desc.velocity = params->direction;
            break;
        case 3:
            speed = random_fraction() * params->speedRange + params->speedBase;
            desc.velocity.x = params->direction.x * speed;
            desc.velocity.y = params->direction.y * speed;
            desc.velocity.z = params->direction.z * speed;
            break;
        }
        size = desc.xzScale = desc.yScale = random_fraction() * params->sizeRange + params->sizeBase;
        desc.groundOffset = size * 30.0f;
        desc.gravity = random_fraction() * params->gravityRange + params->gravityBase;
        desc.rotationSpeed.x = random_fraction() * params->spinRange + params->spinBase;
        desc.rotationSpeed.z = random_fraction() * params->spinRange + params->spinBase;
        result = model_effect_create(&desc, 0, 0, 0x10, eventKey, group);
        if (result != NULL) {
            state = (ExplosionDebrisState *)(result + 1);
            memcpy(state, &entry, 0x10);
            link.x = &result->position.x;
            link.y = &result->position.y;
            link.z = &result->position.z;
            link.radius = 15.0f * desc.yScale;
            link.duration = 0x12C;
            link.flags = 0;
            link.emitter = 1;
            link.rate = 0.358f;
            state->trail = NULL;
            linked = blood_trail_create(&link, 4, eventKey, group);
            state->trail = linked;
            if (linked != NULL) {
                memcpy((BloodTrailEffect *)linked + 1, &size, 4);
            }
        }
    }
}
typedef struct {
    f32 settleVelocity;
    void *trail;
    u8 spawnFlames;
    u8 useExpiry;
    s16 flameLifeBase;
    s16 flameLifeRange;
} ExplosionDebrisContact;

typedef struct ExplosionDebrisModel {
    u8 unk_0[0x10];
    f32 heightOffset;
    f32 bounce;
    f32 scale;
    u8 unk_1C[0x20];
    f32 y;
    u8 unk_40[4];
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    f32 spinX;
    f32 spinY;
    f32 spinZ;
    u8 unk_5C[4];
    s32 flags;
    s16 timer;
    u8 unk_66[0x10A];
    ExplosionDebrisContact state;
} ExplosionDebrisModel;

s32 explosion_debris_update_trail(ExplosionDebrisModel *model) {
    ExplosionDebrisContact *state;

    state = &model->state;
    if (model->timer < 0x20) {
        if (state->trail != 0) {
            effect_destroy(state->trail);
            state->trail = 0;
        }
    }
    return 1;
}
void flames_create_in_circle(f32, f32, f32, f32, s16, f32, f32, f32, f32, s16, s16, u8);

s32 explosion_debris_hit_ground(ExplosionDebrisModel *model, f32 x, s32 arg2, f32 z, f32 floorY) {
    ExplosionDebrisContact *state;
    u8 expiredCallback;

    state = &model->state;
    model->y = model->heightOffset + floorY;
    if (model->state.trail != 0) {
        effect_destroy(state->trail);
        state->trail = 0;
    }
    if (state->settleVelocity < model->velocityY) {
        model->flags &= ~7;
        model->flags &= ~8;
        model->flags &= ~0x40;
        model->flags &= ~0x20;
        model->velocityX = 0.0f;
        model->velocityY = 0.0f;
        model->velocityZ = 0.0f;
        if (model->timer >= 0x21) {
            model->timer = 0x20;
        }
        if (state->spawnFlames != 0) {
            expiredCallback = 0;
            if (state->useExpiry != 0) {
                expiredCallback = 1;
            }
            flames_create_in_circle(x, floorY, z, model->scale * 35.0f,
                         random_u32() % 3U + 2,
                         model->scale, model->scale * 0.5f,
                         model->scale, model->scale * 0.5f,
                         state->flameLifeBase, state->flameLifeRange, expiredCallback);
        }
    } else {
        model->velocityX *= model->bounce;
        model->velocityY = -model->velocityY * model->bounce;
        model->velocityZ *= model->bounce;
        model->spinX *= model->bounce;
        model->spinY *= model->bounce;
        model->spinZ *= model->bounce;
    }
    return 1;
}
