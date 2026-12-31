#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/beam_quad_and_debris_callbacks.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

s32 beam_effect_fall_and_stretch(BeamEffect *beam) {
    f32 *fallSpeed = (f32 *)(beam + 1);
    f32 scale;

    if (beam->timer < 0x50) {
        *fallSpeed += 0.3f * gFrameTimeStep;
        beam->position.y -= *fallSpeed;
    }
    if (beam->timer >= 0x73) {
        scale = 1.35f;
        beam->width *= scale;
        beam->height *= scale;
    } else if (beam->timer < 0x41) {
        beam->height += 1.2f;
    }
    return 1;
}
typedef struct BeamQuadFadeState {
    u8 unk_0[0x1C];
    s16 timer;
    u8 unk_1E[0xA];
    s8 quadAlpha;
    u8 unk_29[0x33];
    s8 beamAlpha;
} BeamQuadFadeState;

s32 beam_effect_fade_last_32_ticks(BeamQuadFadeState *beam) {
    s16 timer = beam->timer;

    if (timer < 0x20) {
        beam->beamAlpha = timer * 8;
    }

    return 1;
}
s32 quad_effect_fade_last_64_ticks(BeamQuadFadeState *quad) {
    s16 timer = quad->timer;

    if (timer < 0x40) {
        quad->quadAlpha = timer * 4;
    }

    return 1;
}
typedef struct DebrisTrackingState {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[3];
    f32 groundOffset;
    u8 unk_14[0xC];
    Vec3f target;
    u8 unk_2C[0xC];
    Vec3f position;
    Vec3f velocity;
    u8 unk_50[0x10];
    s32 flags;
    s16 timer;
    u8 unk_66[0xB];
    u8 updateCallback;
    u8 unk_72;
    u8 groundCallback;
    u8 unk_74;
    u8 wallCallback;
    u8 unk_76[2];
    u8 matrixCallback;
    u8 unk_79[0x97];
    f32 floorY;
    u8 groundPoints[0x14];
    s32 groundObject;
    u8 unk_12C[0x20];
    s32 maxLights;
    u8 unk_150[0x18];
    s32 lightMask;
} DebrisTrackingState;
typedef struct DebrisContactBeam {
    u8 unk_0[0x128];
    f32 growthPayload[2];
} DebrisContactBeam;
typedef struct SplashTrailBurst {
    Vec3f position;
    f32 widthBase, widthRange, gravityBase, gravityRange, speedBase, speedRange;
    s16 countBase, countRange, yawBase, yawRange, pitchBase, pitchRange;
    s16 capacityBase, capacityRange, lifeBase, lifeRange;
    u8 texture, trailFlags, motionFlags, unk_3B;
    s32 callbacks[6];
    u8 intensity, alphaBase, alphaRange, unk_57;
    s32 maxLights, lightMask;
    s32 renderSettings[7];
    u8 primMode, envMode, unk_7E[2];
    s16 fadeOutStart, fadeOutRate;
    s32 groundMaterial;
} SplashTrailBurst;

s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void *memcpy(void *, const void *, u32);
s32 collision_find_ground(f32 *, u16, f32, void *);
void *actor_find_by_id(u8);
f32 random_fraction(void);
void *beam_effect_create_on_ground_with_lights(BeamEffectParams *, s32, u8, u8, u8, u8, s16, f32, f32, s32, s32, s32, s32, u8, s32, u8, s32);
void trail_motion_emit(SplashTrailBurst *, u8, s32);

s32 model_0d_debris_track_conker(DebrisTrackingState *debris) {
    f32 distanceSquared;
    f32 actorZ;
    f32 actorY;
    f32 actorX;

    if (gDebrisContactActor == NULL || gDebrisContactActor->interaction_state == 0 ||
         gDebrisContactActor->unique_id != 1) {
        gDebrisContactActor = actor_find_by_id(1);
    }
    if (gDebrisContactActor != NULL) {
        actorX = gDebrisContactActor->x_position;
        actorY = gDebrisContactActor->y_position;
        actorZ = gDebrisContactActor->z_position;
        distanceSquared = (debris->position.x - actorX) * (debris->position.x - actorX) +
                          (debris->position.y - actorY) * (debris->position.y - actorY) +
                   (debris->position.z - actorZ) * (debris->position.z - actorZ);
        if (distanceSquared < debris->groundOffset * debris->groundOffset + 2500.0f) {
            if (gDebrisContactActor->xz_velocity > 15.0f && (random_u32() & 1)) {
                f32 sine;
                f32 cosine;

                sine = effect_cos_byte(gDebrisContactActor->moveAngle >> 8);
                cosine = effect_cos_byte((gDebrisContactActor->moveAngle >> 8) + 0x40);
                debris->updateCallback = 1;
                debris->flags |= 0x7D;
                debris->groundCallback = 1;
                debris->wallCallback = 1;
                debris->matrixCallback = 0;
                debris->velocity.x = gDebrisContactActor->xz_velocity * sine * 1.3f;
                debris->velocity.y = random_fraction() * 15.0f + 10.0f;
                debris->velocity.z = gDebrisContactActor->xz_velocity * cosine * 1.3f;
                debris->timer = 0x12C;
                debris->flags |= 0x80;
                debris->target.x = 0.0f;
                debris->target.y = 0.0f;
                debris->target.z = 0.0f;
                return 1;
            } else {
                Vec3f probe;

                probe.x = debris->position.x;
                probe.y = debris->position.y + 100.0f;
                probe.z = debris->position.z;
                if (collision_find_ground(&probe.x, 0, debris->position.y - 2000.0f, &debris->floorY) != 0) {
                    probe.y = debris->floorY;
                    {
                    BeamEffectParams descriptor;
                    DebrisContactBeam *beam;
                    f32 growthRate;

                    descriptor.fadeTime = 0x19;
                    descriptor.fadeRate = 0xA;
                    descriptor.texture = 4;
                    descriptor.callbackSet = 0;
                    descriptor.modes = 0x3B02;
                    descriptor.timer = (random_u32() % 31U) + 0x28;
                    descriptor.frame = 0;
                    descriptor.frameSpeed = 0;
                    descriptor.red = 0xFF;
                    descriptor.green = 0xFF;
                    descriptor.blue = 0xFF;
                    descriptor.colorAlpha = 0xFF;
                    descriptor.width = descriptor.height = (random_fraction() * 25.0f + 25.0f) * 0.001f;
                    descriptor.position = probe;
                    descriptor.flags = 0x0C5C0001;
                    descriptor.alpha = 0xFF;
                    descriptor.intensity = 0xFF;
                    descriptor.unk_46 = 0;
                    descriptor.unk_47 = 7;
                    descriptor.unk_28.x = 0.0f;
                    descriptor.unk_28.y = 0.0f;
                    descriptor.unk_28.z = 0.0f;
                    descriptor.unk_34.x = 0.0f;
                    descriptor.unk_34.y = 0.0f;
                    descriptor.unk_34.z = 0.0f;
                    growthRate = (random_fraction() * 80.0f + 50.0f) * 0.00001f;
                    descriptor.groundMaterial = debris->groundObject;
                    beam = beam_effect_create_on_ground_with_lights(&descriptor, (s32)gBeamDefaultColors, 0x18, 0, 0,
                                           (random_u32() & 1) * 2 + (random_u32() & 1), random_u32() & 0xFF,
                                           500.0f, 500.0f, 0, (s32)debris->groundPoints, debris->maxLights,
                                           debris->lightMask, 0, 8, debris->eventKey, debris->group);
                    if (beam != NULL) {
                        memcpy(beam->growthPayload, &growthRate, 8);
                    }
                    }
                }
            }
            {
                SplashTrailBurst burst;

                burst.position = debris->position;
                burst.widthBase = 3.0f;
                burst.widthRange = 3.1000001f;
                burst.countBase = 6;
                burst.countRange = 6;
                burst.yawRange = 0xFF;
                burst.pitchBase = -0x40;
                burst.pitchRange = 0x1E;
                burst.yawBase = 0;
                burst.capacityBase = 3;
                burst.capacityRange = 3;
                burst.lifeBase = 0x1E;
                burst.lifeRange = 0x14;
                burst.texture = 1;
                burst.trailFlags = 0x21;
                burst.motionFlags = 0x48;
                burst.callbacks[0] = 1;
                burst.callbacks[1] = 0;
                burst.callbacks[2] = 0;
                burst.callbacks[3] = 0;
                burst.callbacks[4] = 0;
                burst.callbacks[5] = 0;
                burst.intensity = 0;
                burst.alphaBase = 0x9A;
                burst.alphaRange = 0x65;
                burst.gravityBase = 0.70500004f;
                burst.gravityRange = 0.31f;
                burst.speedBase = 5.0f;
                burst.speedRange = 7.0f;
                burst.maxLights = debris->maxLights;
                burst.lightMask = debris->lightMask;
                burst.renderSettings[0] = 0;
                burst.renderSettings[1] = 0x220005;
                burst.renderSettings[2] = 0x1D0600;
                burst.renderSettings[3] = 1;
                burst.renderSettings[4] = 0x3B;
                burst.renderSettings[5] = 0x80;
                burst.renderSettings[6] = 0x20;
                burst.primMode = 0;
                burst.envMode = 7;
                burst.fadeOutStart = 0xA;
                burst.fadeOutRate = 0x19;
                burst.groundMaterial = debris->groundObject;
                trail_motion_emit(&burst, debris->eventKey, debris->group);
            }
            sound_play(gDebrisContactSound, 25000, 0, 0, 0, debris->position.x, debris->position.y,
                       debris->position.z, 1000, 4000);
            return 0;
        }
    }
    if (gConkerActor == NULL || gConkerActor->interaction_state == 0 || gConkerActor->unique_id != 1) {
        gConkerActor = actor_find_by_id(1);
    }
    if (gConkerActor != NULL) {
        gDebrisLookTarget.x = gConkerActor->x_position;
        gDebrisLookTarget.y = gConkerActor->y_position + 50.0f;
        gDebrisLookTarget.z = gConkerActor->z_position;
    }
    debris->target.x += 0.2f * (gDebrisLookTarget.x - debris->target.x);
    debris->target.y += 0.2f * (gDebrisLookTarget.y - debris->target.y);
    debris->target.z += 0.2f * (gDebrisLookTarget.z - debris->target.z);
    return 1;
}
typedef struct {
    u8 unk_0[0x18];
    s32 xzScaleBits;
    s32 yScaleBits;
    f32 targetX;
    f32 targetY;
    f32 targetZ;
    s32 scaleXBits;
    f32 scaleY;
    f32 scaleZ;
    f32 x;
    f32 y;
    f32 z;
} ModelLookAtTransform;

void matrix_build_look_along(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);

s32 model_effect_matrix_look_at_point(void *matrix, ModelLookAtTransform *transform) {
    matrix_build_look_along(matrix, transform->xzScaleBits, transform->yScaleBits, transform->scaleXBits,
        transform->scaleY, transform->scaleZ, transform->x, transform->y,
        transform->z, transform->targetX, transform->targetY, transform->targetZ);
    return 1;
}

void drip_sprite_place_quad_on_frame_minus_one(DripSpriteEffect *sprite) {
    s32 unused0;
    QuadEffectParams packet;
    s32 highBitSource;

    if (sprite->packet.frame == -1) {
        s32 lowBitSource;
        s32 angleBits;

        packet.texture = 4;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.flags = 0x11;
        packet.timer = 0x64;
        packet.alpha = 0xFF;
        packet.intensity = sprite->packet.unk_80;
        packet.red = 0;
        packet.green = 0;
        packet.blue = 0;
        packet.colorAlpha = 0xFF;
        packet.unk_18 = 0x30001;
        angleBits = random_u32();
        lowBitSource = random_u32();
        highBitSource = random_u32();
        quad_effect_create_flat_with_lights(&packet, 0, 2, 0, (f32) sprite->packet.x,
            (f32) (sprite->packet.unk_96 + 2),
            (f32) sprite->packet.z, ((f32) sprite->packet.halfWidth), ((f32) sprite->packet.halfWidth),
            angleBits & 0xFF, ((highBitSource & 1) * 2) + (lowBitSource & 1),
            3, 0xFF, 0, sprite->eventKey, sprite->link.group);
    }
}

/*
 * This unit's .data section, 0x80088740-0x80088744 plus end-of-object padding to 0x80088750 (maintainer
 * ruling 2026-12-12, one end fixed: the end follows from the references, the start is the 16-byte address
 * above the sound ids of model_0d_debris_hits): the sound that model_0d_debris_track_conker plays.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 gDebrisContactSound = 0x69;
