#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_E5E90.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

typedef struct GameE5E90Object {
    u8 pad00;
    u8 group;
    u8 pad02[0xA];
    u8 field0C;
    u8 pad0D[3];
    f32 field10;
    f32 damping;
    u8 pad18[8];
    Vec3f position;
    u8 pad2C[0xC];
    Vec3f origin;
    Vec3f velocity;
    Vec3f spin;
    u8 pad5C[4];
    s32 flags;
    u8 pad64[0xE];
    u8 field72;
    u8 pad73[5];
    u8 field78;
    u8 pad79[0xAF];
    s32 field128;
    u8 pad12C[0x14];
    f32 timer;
    u8 pad144[8];
    s32 maxLights;
    u8 pad150[0x18];
    s32 mask;
} GameE5E90Object;

typedef struct GameE5E90Particle {
    u8 pad000[0x128];
    f32 field128[2];
} GameE5E90Particle;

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

s32 func_150B89E0(GameE5E90Object *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5) {
    BeamEffectParams descriptor;
    GameE5E90Particle *object;
    f32 rate;

    arg0->origin.y = arg0->field10 + arg4;
    if (arg0->timer > 15.0f) {
        if (arg0->timer > 30.0f) {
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
            descriptor.position.x = arg1;
            descriptor.unk_28.x = 0.0f;
            descriptor.unk_28.y = 0.0f;
            descriptor.unk_28.z = 0.0f;
            descriptor.unk_34.x = 0.0f;
            descriptor.unk_34.y = 0.0f;
            descriptor.unk_34.z = 0.0f;
            descriptor.position.y = arg4;
            descriptor.position.z = arg3;
            rate = (random_fraction() * 80.0f + 50.0f) * 1e-05f;
            descriptor.groundMaterial = arg0->field128;
            object = beam_effect_create_on_ground_with_lights(&descriptor, (s32)gBeamDefaultColors, 0x18, 0, 0,
                                   (random_u32() & 1) * 2 + (random_u32() & 1),
                                   random_u32() & 0xFF, 500.0f, 500.0f, 0,
                                   arg5, arg0->maxLights, arg0->mask, 0, 8,
                                   arg0->field0C, arg0->group);
            if (object != NULL) {
                /* The original copies 8 bytes from the 4-byte rate local. */
                memcpy(object->field128, &rate, 8);
            }
            {
                BounceTrailBurst burst;

                burst.position.x = arg1;
                burst.position.y = arg4;
                burst.position.z = arg3;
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
                burst.maxLights = arg0->maxLights;
                burst.lightMask = arg0->mask;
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
                burst.groundMaterial = arg0->field128;
                trail_motion_emit(&burst, arg0->field0C, arg0->group);
            }
            sound_play(D_80088734[random_u32() & 1], 0x7D00, 0, 0, 0,
                          arg0->origin.x, arg4 + 25.0f, arg0->origin.z, 1000, 4000);
            return 0;
        }
        arg0->velocity.x *= arg0->damping;
        arg0->velocity.y = -arg0->velocity.y * arg0->damping;
        arg0->velocity.z *= arg0->damping;
        arg0->spin.x *= arg0->damping;
        arg0->spin.y *= arg0->damping;
        arg0->spin.z *= arg0->damping;
        sound_play(D_8008873C, 0x7D00, 0, 0, 0, arg0->origin.x, arg0->origin.y,
                      arg0->origin.z, 1000, 4000);
    } else {
        f32 matrix[4][4];

        arg0->field72 = 1;
        arg0->field78 = 1;
        arg0->flags &= ~0xFF;
        matrix_rotate(matrix, arg0->position.x, arg0->position.y, arg0->position.z);
        matrix_transform_point(matrix, 0.0f, 0.0f, 200.0f, &arg0->position.x, &arg0->position.y,
                      &arg0->position.z);
        arg0->position.x += arg0->origin.x;
        arg0->position.y += arg0->origin.y;
        arg0->position.z += arg0->origin.z;
    }
    return 1;
}

typedef struct GameE5E90Surface {
    s16 data[9];
} GameE5E90Surface;

typedef struct ImpactSurfaceTrailBurst {
    Vec3f position;
    Vec3f normal;
    GameE5E90Surface surface;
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

typedef struct GameE5E90Target {
    u8 pad00[0x14];
    Vec3f position;
} GameE5E90Target;

s32 zone_point_in_neutral_subtype(s32, s16, s16, s16);
s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *,
                  s32 *, void *, f32);
s32 placed_object_allows_surface_mark(s32);
void trail_motion_emit_from_surface(ImpactSurfaceTrailBurst *, u8, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 func_150B8F44(GameE5E90Object *arg0, GameE5E90Target *arg1, f32 arg2, f32 arg3, f32 arg4) {
    f32 height;

    height = arg0->timer - fabsf(arg0->velocity.y);
    if (height > 6.0f) {
        if (zone_point_in_neutral_subtype(1, arg1->position.x, arg1->position.y, arg1->position.z) == 0) {
            Vec3f delta;
            Vec3f hit;
            GameE5E90Surface surface;
            s32 id;
            BeamEffectParams descriptor;
            GameE5E90Particle *object;
            f32 rate;

            delta.x = arg0->origin.x - arg2;
            delta.y = arg0->origin.y - arg3;
            delta.z = arg0->origin.z - arg4;
            if (collision_cast_ray(arg2, arg3, arg4, delta.x, delta.y, delta.z, NULL, surface.data,
                              &hit.x, &hit.y, &hit.z, NULL, &id, NULL, 0.0f) != 0) {
                switch (placed_object_allows_surface_mark(id)) {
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
                    rate = (random_fraction() * 80.0f + 50.0f) * 1e-05f;
                    descriptor.groundMaterial = arg0->field128;
                    object = beam_effect_create_on_ground_with_lights(&descriptor, (s32)gBeamDefaultColors, 0x18, 0, 0,
                                           (random_u32() & 1) * 2 + (random_u32() & 1),
                                           random_u32() & 0xFF, 500.0f, 500.0f, 0,
                                           (s32)&surface, arg0->maxLights, arg0->mask, 0, 8,
                                           arg0->field0C, arg0->group);
                    if (object != NULL) {
                        /* The original copies 8 bytes from the 4-byte rate local. */
                        memcpy(object->field128, &rate, 8);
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
                    burst.maxLights = arg0->maxLights;
                    burst.lightMask = arg0->mask;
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
                    burst.groundMaterial = arg0->field128;
                    trail_motion_emit_from_surface(&burst, arg0->field0C, arg0->group);
                }
            }
        }
        sound_play(D_80088734[random_u32() & 1], 0x7D00, 0, 0, 0,
                      arg0->origin.x, arg0->origin.y, arg0->origin.z, 1000, 4000);
        return 0;
    }
    arg0->velocity.x = 0.0f;
    arg0->velocity.z = 0.0f;
    if (arg0->velocity.y > 0.0f) {
        arg0->velocity.y *= arg0->damping;
    }
    arg0->origin.x = arg1->position.x;
    arg0->origin.y = arg1->position.y;
    arg0->origin.z = arg1->position.z;
    arg0->spin.x *= arg0->damping;
    arg0->spin.y *= arg0->damping;
    arg0->spin.z *= arg0->damping;
    sound_play(D_8008873C, 0xFA00, 0, 0, 0, arg1->position.x, arg1->position.y,
                  arg1->position.z, 1000, 4000);
    return 1;
}
