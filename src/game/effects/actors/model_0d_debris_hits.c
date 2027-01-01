#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/actors/model_0d_debris_hits.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

typedef struct DebrisCollisionState {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[3];
    f32 groundOffset;
    f32 bounce;
    u8 unk_18[8];
    Vec3f rotation;
    u8 unk_2C[0xC];
    Vec3f position;
    Vec3f velocity;
    Vec3f rotationSpeed;
    u8 unk_5C[4];
    s32 flags;
    u8 unk_64[0xE];
    u8 updateCallback2;
    u8 unk_73[5];
    u8 matrixCallback;
    u8 unk_79[0xAF];
    s32 groundObject;
    u8 unk_12C[0x14];
    f32 speed;
    u8 unk_144[8];
    s32 maxLights;
    u8 unk_150[0x18];
    s32 lightMask;
} DebrisCollisionState;

typedef struct DebrisImpactBeam {
    u8 unk_0[0x128];
    f32 growthPayload[2];
} DebrisImpactBeam;

typedef struct BounceTrailBurst {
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
} BounceTrailBurst;

s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void *memcpy(void *, const void *, u32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void matrix_rotate(void *, f32, f32, f32);
f32 random_fraction(void);
void *beam_effect_create_on_ground_with_lights(BeamEffectParams *, s32, u8, u8, u8, u8, s16, f32, f32, s32, s32, s32, s32, u8, s32, u8, s32);
void trail_motion_emit(BounceTrailBurst *, u8, s32);

s32 model_0d_debris_hit_ground(DebrisCollisionState *debris, f32 priorX, f32 priorY, f32 priorZ, f32 groundY,
                               s32 triangle) {
    BeamEffectParams descriptor;
    DebrisImpactBeam *beam;
    f32 growthRate;

    debris->position.y = debris->groundOffset + groundY;
    if (debris->speed > 15.0f) {
        if (debris->speed > 30.0f) {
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
            descriptor.width = descriptor.height =
                (random_fraction() * 25.0f + 25.0f) * 0.001f;
            descriptor.flags = 0x0C5C0001;
            descriptor.alpha = 0xFF;
            descriptor.intensity = 0xFF;
            descriptor.unk_46 = 0;
            descriptor.unk_47 = 7;
            descriptor.position.x = priorX;
            descriptor.unk_28.x = 0.0f;
            descriptor.unk_28.y = 0.0f;
            descriptor.unk_28.z = 0.0f;
            descriptor.unk_34.x = 0.0f;
            descriptor.unk_34.y = 0.0f;
            descriptor.unk_34.z = 0.0f;
            descriptor.position.y = groundY;
            descriptor.position.z = priorZ;
            growthRate = (random_fraction() * 80.0f + 50.0f) * 1e-05f;
            descriptor.groundMaterial = debris->groundObject;
            beam = beam_effect_create_on_ground_with_lights(&descriptor, (s32)gBeamDefaultColors, 0x18, 0, 0,
                                   (random_u32() & 1) * 2 + (random_u32() & 1),
                                   random_u32() & 0xFF, 500.0f, 500.0f, 0,
                                   triangle, debris->maxLights, debris->lightMask, 0, 8,
                                   debris->eventKey, debris->group);
            if (beam != NULL) {
                /* The original copies 8 bytes from the 4-byte growthRate local. */
                memcpy(beam->growthPayload, &growthRate, 8);
            }
            {
                BounceTrailBurst burst;

                burst.position.x = priorX;
                burst.position.y = groundY;
                burst.position.z = priorZ;
                burst.widthBase = 3.0f;
                burst.widthRange = 3.0f;
                burst.gravityBase = 0.661f;
                burst.gravityRange = 0;
                burst.speedBase = 10.0f;
                burst.speedRange = 10.0f;
                burst.countBase = 6;
                burst.countRange = 6;
                burst.yawBase = 0;
                burst.yawRange = 0xFF;
                burst.pitchBase = -0x3F;
                burst.pitchRange = 0x1D;
                burst.capacityBase = 3;
                burst.capacityRange = 3;
                burst.lifeBase = 0x32;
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
                burst.alphaBase = 0x9B;
                burst.alphaRange = 0x64;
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
            sound_play(gDebrisBreakSounds[random_u32() & 1], 0x7D00, 0, 0, 0,
                          debris->position.x, groundY + 25.0f, debris->position.z, 1000, 4000);
            return 0;
        }
        debris->velocity.x *= debris->bounce;
        debris->velocity.y = -debris->velocity.y * debris->bounce;
        debris->velocity.z *= debris->bounce;
        debris->rotationSpeed.x *= debris->bounce;
        debris->rotationSpeed.y *= debris->bounce;
        debris->rotationSpeed.z *= debris->bounce;
        sound_play(gDebrisBounceSound, 0x7D00, 0, 0, 0, debris->position.x, debris->position.y,
                      debris->position.z, 1000, 4000);
    } else {
        f32 matrix[4][4];

        debris->updateCallback2 = 1;
        debris->matrixCallback = 1;
        debris->flags &= ~0xFF;
        matrix_rotate(matrix, debris->rotation.x, debris->rotation.y, debris->rotation.z);
        matrix_transform_point(matrix, 0.0f, 0.0f, 200.0f, &debris->rotation.x, &debris->rotation.y,
                      &debris->rotation.z);
        debris->rotation.x += debris->position.x;
        debris->rotation.y += debris->position.y;
        debris->rotation.z += debris->position.z;
    }
    return 1;
}

typedef struct DebrisHitTriangle {
    s16 points[9];
} DebrisHitTriangle;

typedef struct ImpactSurfaceTrailBurst {
    Vec3f position;
    Vec3f normal;
    DebrisHitTriangle surface;
    u8 unk_2A[2];
    f32 spread;
    f32 widthBase, widthRange, gravityBase, gravityRange, speedBase, speedRange;
    s16 countBase, countRange, capacityBase, capacityRange, lifeBase, lifeRange;
    u8 texture, trailFlags, motionFlags, unk_57;
    s32 callbacks[6];
    u8 intensity, alphaBase, alphaRange, unk_73;
    s32 maxLights, lightMask;
    s32 renderSettings[7];
    u8 primMode, envMode, unk_9A[2];
    s16 fadeOutStart, fadeOutRate;
    s32 groundMaterial;
} ImpactSurfaceTrailBurst;

typedef struct DebrisWallProbe {
    u8 unk_0[0x14];
    Vec3f position;
} DebrisWallProbe;

s32 zone_point_in_neutral_subtype(s32, s16, s16, s16);
s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *,
                  s32 *, void *, f32);
s32 placed_object_allows_surface_mark(s32);
void trail_motion_emit_from_surface(ImpactSurfaceTrailBurst *, u8, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 model_0d_debris_hit_wall(DebrisCollisionState *debris, DebrisWallProbe *probe, f32 priorX, f32 priorY,
                             f32 priorZ) {
    f32 speedDifference;

    speedDifference = debris->speed - fabsf(debris->velocity.y);
    if (speedDifference > 6.0f) {
        if (zone_point_in_neutral_subtype(1, probe->position.x, probe->position.y, probe->position.z) == 0) {
            Vec3f delta;
            Vec3f hit;
            DebrisHitTriangle surface;
            s32 objectId;
            BeamEffectParams descriptor;
            DebrisImpactBeam *beam;
            f32 growthRate;

            delta.x = debris->position.x - priorX;
            delta.y = debris->position.y - priorY;
            delta.z = debris->position.z - priorZ;
            if (collision_cast_ray(priorX, priorY, priorZ, delta.x, delta.y, delta.z, NULL, surface.points,
                              &hit.x, &hit.y, &hit.z, NULL, &objectId, NULL, 0.0f) != 0) {
                switch (placed_object_allows_surface_mark(objectId)) {
                case 0:
                    break;
                default:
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
                    descriptor.width = descriptor.height =
                        (random_fraction() * 25.0f + 25.0f) * 0.001f;
                    descriptor.position = hit;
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
                    growthRate = (random_fraction() * 80.0f + 50.0f) * 1e-05f;
                    descriptor.groundMaterial = debris->groundObject;
                    beam = beam_effect_create_on_ground_with_lights(&descriptor, (s32)gBeamDefaultColors, 0x18, 0, 0,
                                           (random_u32() & 1) * 2 + (random_u32() & 1),
                                           random_u32() & 0xFF, 500.0f, 500.0f, 0,
                                           (s32)&surface, debris->maxLights, debris->lightMask, 0, 8,
                                           debris->eventKey, debris->group);
                    if (beam != NULL) {
                        /* The original copies 8 bytes from the 4-byte growthRate local. */
                        memcpy(beam->growthPayload, &growthRate, 8);
                    }
                    break;
                }
                {
                    ImpactSurfaceTrailBurst burst;

                    burst.normal.x = -delta.x;
                    burst.normal.y = -delta.y;
                    burst.normal.z = -delta.z;
                    burst.surface = surface;
                    burst.spread = 502.0f;
                    burst.position = hit;
                    burst.widthBase = 3.0f;
                    burst.widthRange = 3.0f;
                    burst.gravityBase = 0.26500002f;
                    burst.gravityRange = 0.16100001f;
                    burst.speedBase = 0.0053999997f;
                    burst.speedRange = 0.013499999f;
                    burst.countBase = 6;
                    burst.countRange = 6;
                    burst.capacityBase = 3;
                    burst.capacityRange = 3;
                    burst.lifeBase = 0x32;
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
                    burst.alphaBase = 0x9B;
                    burst.alphaRange = 0x64;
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
                    trail_motion_emit_from_surface(&burst, debris->eventKey, debris->group);
                }
            }
        }
        sound_play(gDebrisBreakSounds[random_u32() & 1], 0x7D00, 0, 0, 0,
                      debris->position.x, debris->position.y, debris->position.z, 1000, 4000);
        return 0;
    }
    debris->velocity.x = 0.0f;
    debris->velocity.z = 0.0f;
    if (debris->velocity.y > 0.0f) {
        debris->velocity.y *= debris->bounce;
    }
    debris->position.x = probe->position.x;
    debris->position.y = probe->position.y;
    debris->position.z = probe->position.z;
    debris->rotationSpeed.x *= debris->bounce;
    debris->rotationSpeed.y *= debris->bounce;
    debris->rotationSpeed.z *= debris->bounce;
    sound_play(gDebrisBounceSound, 0xFA00, 0, 0, 0, probe->position.x, probe->position.y,
                  probe->position.z, 1000, 4000);
    return 1;
}
