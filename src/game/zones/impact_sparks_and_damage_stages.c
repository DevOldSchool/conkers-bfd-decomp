#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/zones/impact_sparks_and_damage_stages.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups_continued.md
 */

typedef struct ImpactSparkActor {
    u8 unk_0[0x14];
    Vec3f position;
} ImpactSparkActor;

/* The raw callee consumes only a0-a2; incoming a3 is not saved before its call. */
void colored_trail_emit(ColoredTrailEmission *, u8, s32);

void actor_impact_white_sparks(s32 attacker, ImpactSparkActor *victim, s32 outAction) {
    Vec3f position;

    position.x = victim->position.x;
    position.y = victim->position.y + 50.0f;
    position.z = victim->position.z;
    {
        LightSettings light;
        s32 coordinates[3];
        ColoredTrailEmission descriptor;

        light.flags = 3;
        light.updateCallback = -1;
        light.timer = (random_u32() % 9U) + 5;
        coordinates[0] = (s32) position.x;
        light.callbackSet = 0;
        coordinates[1] = (s32) position.y;
        coordinates[2] = (s32) position.z;
        light_effect_create(&light, coordinates, (random_u32() % 31U) + 0x5A,
                     0xFF, 0xFF, 0xFF, 0xFF, 0, 0, 0xFF, 1);
        descriptor.countBase = 8;
        descriptor.countRange = 0xC;
        descriptor.position = position;
        descriptor.widthBase = 3.07f;
        descriptor.widthRange = 6.2f;
        descriptor.gravityBase = -0.96900004f;
        descriptor.gravityRange = 0.71800005f;
        descriptor.speedBase = 15.0f;
        descriptor.speedRange = 30.0f;
        descriptor.yawBase = 0;
        descriptor.yawRange = 0xFF;
        descriptor.pitchBase = -0x40;
        descriptor.pitchRange = 0x50;
        descriptor.capacityBase = 3;
        descriptor.capacityRange = 1;
        descriptor.lifeBase = 0x14;
        descriptor.lifeRange = 0xF;
        descriptor.trailFlags = 1;
        descriptor.motionFlags = 4;
        descriptor.primMode = 2;
        descriptor.envMode = 3;
        descriptor.secondColorBase[0] = 0xFF;
        descriptor.secondColorBase[1] = 0xFF;
        descriptor.secondColorBase[2] = 0xFF;
        descriptor.secondColorBase[3] = 0xFF;
        descriptor.secondColorRange[0] = 0;
        descriptor.secondColorRange[1] = 0;
        descriptor.secondColorRange[2] = 0;
        descriptor.secondColorRange[3] = 0;
        descriptor.colorBase[0] = 0xFF;
        descriptor.colorBase[1] = 0xFF;
        descriptor.colorBase[2] = 0xFF;
        descriptor.colorBase[3] = 0xFF;
        descriptor.colorRange[0] = 0;
        descriptor.colorRange[1] = 0;
        descriptor.colorRange[2] = 0;
        descriptor.colorRange[3] = 0;
        descriptor.intensityBase = 0xFF;
        descriptor.intensityRange = 0;
        descriptor.renderMode = 3;
        descriptor.combineMode = 0x24;
        descriptor.geometrySet = 0x200005;
        descriptor.geometryClear = 0x60600;
        descriptor.fadeOutStart = 8;
        descriptor.fadeOutRate = 0x1F;
        descriptor.widthDecayStart = 1;
        descriptor.widthDecayPaused = 0;
        descriptor.widthDecayFactor = 1.0f;
        descriptor.pointCallback = -1;
        descriptor.lengthCallback = 0;
        descriptor.unk_72 = -1;
        descriptor.unk_73 = -1;
        colored_trail_emit(&descriptor, 0xFF, 1);
    }
}

void zone_send_timed_effect_event(s32 actor, s32 zone) {
    s32 message[2];

    message[0] = zone;
    timed_effect_send_event(&message[0], 0x3F);
}
typedef struct DamageStageObject {
    u8 unk_0[0x10];
    s16 x;
    s16 y;
    s16 z;
    u8 unk_16[0x58];
    u8 disabled;
} DamageStageObject;

typedef struct DamageStageState {
    s32 zone;
    u8 selector;
    u8 mirrorAngles;
    s16 stageTimer;
    u8 stage;
    u8 unk_9[3];
    DamageStageObject *objects[8];
    f32 pendingMist;
    f32 pendingSmokeBursts;
    f32 pendingDebrisBursts;
    f32 pendingSparks;
    s16 soundTimer;
    u8 unk_3E[2];
    f32 originX;
    f32 originZ;
    f32 radius;
} DamageStageState;

typedef struct DamageStageEffect {
    u8 type;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[0x1B];
    DamageStageState stages;
} DamageStageEffect;

typedef struct DamageStageEvent {
    s32 zone;
    u8 selector;
} DamageStageEvent;

void damage_stages_advance(DamageStageEffect *effect);

void damage_stages_event(DamageStageEffect *effect, DamageStageEvent *message, u8 code) {
    DamageStageState *stages = &effect->stages;

    if (code == 0x42) {
        if (stages->selector == message->selector) {
            u8 i;

            for (i = 0; i < 7; i++) {
                stages->objects[i]->disabled = 1;
            }
            stages->objects[7]->disabled = 0;
            stages->stage = 7;
        }
    } else if (code == 0x3F) {
        if (stages->zone == message->zone) {
            damage_stages_advance(effect);
        }
    }
}
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void *camera_shake_effect_create(u8, u8, void *, u8, s32);
void *rumble_effect_create(RumbleEffectParams *, s32, u8, s32);
f32 random_fraction(void);
void spark_burst_create(Vec3f *, u8, s32);
void math_spherical_to_vector(s16, s16, f32, void *);
void *model_effect_create_with_params(ModelEffectParams *, s32, s32, void *, s32, u8, s32);
void *liquid_mist_create(u8, f32 *, f32 *, f32, f32, f32, f32, s16, u8, s16, s16, u8, u8, s32);

void damage_stages_advance(DamageStageEffect *effect) {
    DamageStageState *stages;
    s32 matches;

    matches = 0;
    {
        Actor *actor;
        s32 i;

        actor = gActors;
        for (i = 0; i < 25; i++) {
            if (actor->id == 0x98 && actor->animationId.uh == 0x1EB && actor->scriptTarget == 0) {
                matches++;
            }
            actor++;
        }
    }
    stages = &effect->stages;
    if (matches != 0) {
        if (stages->stage < 7) {
            stages->stageTimer -= gFrameTicks * matches;
            if (stages->stageTimer < 0) {
                RumbleEffectParams event;

                sound_play((random_u32() % 3U) + 0x2B3, 0x5DC0, 0, 0, -1, stages->objects[stages->stage]->x,
                              stages->objects[stages->stage]->y, stages->objects[stages->stage]->z, 500, 1000);
                stages->objects[stages->stage]->disabled = 1;
                stages->stage++;
                stages->objects[stages->stage]->disabled = 0;
                camera_shake_effect_create(7, 0, NULL, effect->eventKey, effect->group);
                event.flags = 1;
                event.timer = 0x19;
                event.viewMask = 1;
                event.strength = 8;
                event.updateCallback = -1;
                rumble_effect_create(&event, 0, effect->eventKey, effect->group);
                stages->stageTimer = (random_u32() % 31U) + 0x46;
            }
        }
        stages->soundTimer -= gFrameTicks * matches;
        if (stages->soundTimer < 0) {
            RumbleEffectParams event;

            event.flags = 1;
            event.timer = (random_u32() % 21U) + 0xA;
            event.viewMask = 1;
            event.strength = (random_u32() & 3) + 1;
            event.updateCallback = -1;
            rumble_effect_create(&event, 0, effect->eventKey, effect->group);
            sound_play((random_u32() & 3) + 0x6D6, 0x5DC0, 0, 0, -1, stages->objects[stages->stage]->x,
                          stages->objects[stages->stage]->y, stages->objects[stages->stage]->z, 500, 1000);
            stages->soundTimer = (random_u32() % 151U) + 0x96;
        }
        stages->pendingSparks += (0.020000001f + random_fraction() * 0.025f) * (gFrameTimeStep * matches);
        if (stages->pendingSparks > 1.0f) {
            s16 angleSign;
            Vec3f position;

            angleSign = (stages->mirrorAngles & 1) ? -1 : 1;
            do {
                math_polar_to_xy(((random_u32() % 126U) - 0xDC) * angleSign, stages->radius, &position.x, &position.z);
                position.y = (random_fraction() * 150.0f) + 30.0f;
                position.x += stages->originX;
                position.z += stages->originZ;
                spark_burst_create(&position, effect->eventKey, effect->group);
                stages->pendingSparks -= 1.0f;
            } while (stages->pendingSparks > 1.0f);
        }
        stages->pendingDebrisBursts += (0.020000001f + random_fraction() * 0.060000002f) * (gFrameTimeStep * matches);
        if (stages->pendingDebrisBursts > 1.0f) {
            s16 angleSign;
            s16 debrisLeft;
            ModelEffectParams debris;

            angleSign = (stages->mirrorAngles & 1) ? -1 : 1;
            debris.groundOffset = 1.0f;
            debris.bounce = 1.0f;
            debris.scale.x = 1.0f;
            debris.scale.y = 1.0f;
            debris.scale.z = 1.0f;
            debris.flags = 0x39E8;
            debris.modelIndex = 0x86;
            debris.callbackSet = 0;
            debris.visibility = 0;
            debris.alpha = 0xFF;
            debris.updateCallback = 8;
            debris.updateCallback2 = 0;
            debris.groundCallback = 0;
            debris.secondListCallback = 0;
            debris.wallCallback = 0;
            debris.expiredCallback = 0;
            debris.impactCallback = 0;
            debris.matrixCallback = 0;
            debris.lightMode = 2;
            debris.actor = 0;
            debris.actorKey = 0;
            debris.fadeTime = 0xC;
            debris.fadeRate = 0x15;
            debris.soundHandle = 0;
            debris.rotationSpeed.y = 0.0f;
            do {
                s16 angle;

                debrisLeft = (random_u32() % 7U) + 5;
                angle = ((random_u32() % 126U) - 0xDC) * angleSign;
                math_polar_to_xy(angle, stages->radius, &debris.position.x, &debris.position.z);
                debris.position.y = (random_fraction() * 150.0f) + 30.0f;
                debris.position.x += stages->originX;
                debris.position.z += stages->originZ;
                while (debrisLeft > 0) {
                    debris.timer = (random_u32() & 0xF) + 0x23;
                    debris.xzScale = debris.yScale = (random_fraction() * 0.012f) + 0.005f;
                    debris.rotation.x = random_fraction() * 360.0f;
                    debris.rotation.y = random_fraction() * 360.0f;
                    debris.rotation.z = random_fraction() * 360.0f;
                    math_spherical_to_vector((random_u32() & 0xF) + (angle - 7), (random_u32() % 37U) - 0x3F,
                                  (random_fraction() * 8.0f) + 10.0f, &debris.velocity);
                    debris.rotationSpeed.x = (random_fraction() * 32.41f) + -16.205f;
                    debris.rotationSpeed.z = (random_fraction() * 32.41f) + -16.205f;
                    debris.gravity = (random_fraction() * 0.337f) + -1.177f;
                    model_effect_create_with_params(&debris, 3, 1, NULL, 0, 0xFF, 1);
                    debrisLeft--;
                }
                stages->pendingDebrisBursts -= 1.0f;
            } while (stages->pendingDebrisBursts > 1.0f);
        }
        stages->pendingSmokeBursts += (0.055000003f + random_fraction() * 0.05f) * (gFrameTimeStep * matches);
        if (stages->pendingSmokeBursts > 1.0f) {
            s16 angleSign;
            s32 smokeLeft;
            SpriteEffectParams smoke;

            angleSign = (stages->mirrorAngles & 1) ? -1 : 1;
            smoke.texture = 0x86;
            smoke.modes = 0x4404;
            smoke.geometrySet = 0x200005;
            smoke.geometryClear = 0x9F0600;
            smoke.frame = 0;
            smoke.frameSpeed = 0;
            smoke.red = 0xFF;
            smoke.green = 0xFF;
            smoke.blue = 0xFF;
            smoke.colorAlpha = 0xFF;
            smoke.red2 = 0xFF;
            smoke.green2 = 0xFF;
            smoke.blue2 = 0xFF;
            smoke.offset = gVectorZero;
            smoke.fadeTime = 8;
            smoke.fadeRate = 0x1F;
            smoke.resizeTime = 1;
            smoke.flags = 0x1C207;
            smoke.primMode = 6;
            smoke.envMode = 5;
            smoke.updateCallback = -1;
            smoke.expiredCallback = -1;
            smoke.drawCallback = -1;
            smoke.callbackSet = 0;
            smoke.visibility = 0;
            smoke.viewMask = 0xFF;
            smoke.minSize = 0;
            smoke.resizeRate = 1.0f;
            smoke.maxSize = 0.0f;
            do {
                u32 random1;
                u32 random0;
                s16 angle;

                smokeLeft = (random_u32() % 13U) + 7;
                angle = ((random_u32() % 126U) - 0xDC) * angleSign;
                math_polar_to_xy(angle, stages->radius, &smoke.position.x, &smoke.position.z);
                smoke.position.y = (random_fraction() * 150.0f) + 30.0f;
                smoke.position.x += stages->originX;
                smoke.position.z += stages->originZ;
                while (smokeLeft > 0) {
                    smoke.timer = (random_u32() % 21U) + 0x1E;
                    smoke.alpha = (random_u32() % 156U) + 100;
                    smoke.halfWidth = smoke.halfHeight = (random_fraction() * 110.0f) + 70.0f;
                    smoke.flags &= ~0xC0;
                    random1 = (random_u32() & 1) ? 0x80 : 0;
                    random0 = (random_u32() & 1) ? 0x40 : 0;
                    smoke.flags |= (s32)(random0 | random1);
                    random1 = random_u32();
                    random0 = random_u32();
                    math_spherical_to_vector((random1 % 9U) + (angle - 4), (random0 & 7) - 0x10,
                                  (random_fraction() * 10.0f) + 6.0f, &smoke.velocity);
                    smoke.gravity = (random_fraction() * 0.268f) + -0.38700002f;
                    sprite_effect_create_with_ground(&smoke, 1, NULL, 0, 0xFF, 1);
                    smokeLeft--;
                }
                stages->pendingSmokeBursts -= 1.0f;
            } while (stages->pendingSmokeBursts > 1.0f);
        }
        stages->pendingMist += (0.33600003f + random_fraction() * 0.126f) * (gFrameTimeStep * matches);
        if (stages->pendingMist > 1.0f) {
            s16 angleSign;
            Vec3f position;
            Vec3f velocity;

            angleSign = (stages->mirrorAngles & 1) ? -1 : 1;
            do {
                s16 angle;

                angle = ((random_u32() % 126U) - 0xDC) * angleSign;
                math_polar_to_xy(angle, stages->radius, &position.x, &position.z);
                position.y = (random_fraction() * 150.0f) + 30.0f;
                position.x += stages->originX;
                position.z += stages->originZ;
                math_spherical_to_vector((random_u32() % 9U) + angle - 4, (random_u32() & 7) - 0x10,
                              (random_fraction() * 6.0f) + 4.0f, &velocity);
                liquid_mist_create(8, &position.x, &velocity.x, (random_fraction() * 200.0f) + 200.0f, 1.025439f, 0.938816f,
                              (random_fraction() * 0.20700002f) + -0.16900001f, (random_u32() % 21U) + 0x23,
                              (random_u32() % 121U) + 100, 0x32, 5, 0, 0xFF, 1);
                stages->pendingMist -= 1.0f;
            } while (stages->pendingMist > 1.0f);
        }
    }
}
