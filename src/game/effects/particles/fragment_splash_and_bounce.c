#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/particles/fragment_splash_and_bounce.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

typedef struct ModelFragmentEffect {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[0x83];
    f32 x;      /* 0x90 */
    f32 y;      /* 0x94 */
    f32 z;      /* 0x98 */
    f32 rotX;   /* 0x9C */
    f32 rotY;   /* 0xA0 */
    f32 rotZ;   /* 0xA4 */
    f32 velX;   /* 0xA8 */
    f32 velY;   /* 0xAC */
    f32 velZ;   /* 0xB0 */
    f32 spinX;  /* 0xB4 */
    f32 spinY;  /* 0xB8 */
    f32 spinZ;  /* 0xBC */
    u8 unk_C0[4];
    f32 scale;  /* 0xC4 */
    u8 unk_C8[4];
    s32 timer;  /* 0xCC */
    u8 unk_D0[4];
    f32 baseScale; /* 0xD4 */
    f32 friction;  /* 0xD8 */
    f32 bounce;    /* 0xDC */
    f32 spinDamp;  /* 0xE0 */
    u8 unk_E4;
    u8 alpha;      /* 0xE5 */
    u8 unk_E6;
    u8 phase;      /* 0xE7 */
    u8 flags;      /* 0xE8 */
    u8 floorOffset; /* 0xE9 */
    u8 modelId;      /* 0xEA */
    u8 impactKind;       /* 0xEB */
    s8 state;      /* 0xEC */
} ModelFragmentEffect;

f32 math_atan2(f32, f32);
void particle_sprite_scatter_upward(s32, s32, s32, s32, f32, u8, s32);
void model_fragment_scatter(s32, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, f32, u8, s32);
void particle_sprite_emit_horizontal_ring(f32, f32, f32, f32, s32, f32, s32, s32, u8, s32);
void shared_model_release(s32);
void collision_select_layer(s32);
s32 collision_get_level_height(s32, s32, s32, s32 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void model_fragment_update(ModelFragmentEffect *fragment) {
    f32 dt;
    f32 floor;
    f32 vx;
    f32 vz;
    s32 timer;
    s32 alpha;
    s32 height;

    dt = (f32)gFrameTicks;
    fragment->x += fragment->velX * dt;
    fragment->z += fragment->velZ * dt;
    fragment->rotX += fragment->spinX * dt;
    fragment->rotY += fragment->spinY * dt;
    fragment->rotZ += fragment->spinZ * dt;
    fragment->velY += -0.5f * dt;
    fragment->y += fragment->velY * dt;
    if (fragment->flags & 1) {
        fragment->phase += gFrameTicks * 8;
        fragment->scale = ((math_sin_byte(fragment->phase) * 0.4f) + 1.0f) * fragment->baseScale;
    }
    if (fragment->flags & 2) {
        fragment->rotY = math_atan2(fragment->velX, fragment->velZ) * 57.295776f;
        vx = fragment->velX;
        vz = fragment->velZ;
        fragment->rotX = math_atan2(-fragment->velY, sqrtf((vx * vx) + (vz * vz))) * 57.295776f;
    }
    collision_select_layer(0);
    height = collision_get_level_height((s32)fragment->x, (s32)fragment->y, (s32)fragment->z,
                                        0) + fragment->floorOffset;
    floor = height;
    if ((fragment->y < floor) && (fragment->velY < 0.0f)) {
        fragment->y = floor;
        if (fragment->impactKind == 1) {
            model_fragment_scatter(4, 0xB, fragment->x, fragment->y, fragment->z, fragment->velY * fragment->bounce,
                          0.5f, 1.0f, 60.0f, 2, 0xFF, -0.4f, fragment->eventKey, fragment->group);
            particle_sprite_emit_horizontal_ring(fragment->x,
                (fragment->y - (f32)(u32)fragment->floorOffset) + 30.0f, fragment->z,
                          50.0f, 0x28, 0.0030517578f, 0, 0x14, fragment->eventKey, fragment->group);
            particle_sprite_emit_horizontal_ring(fragment->x,
                (fragment->y - (f32)(u32)fragment->floorOffset) + 15.0f, fragment->z,
                          30.0f, 0x28, 0.0030517578f, 0, 0xA, fragment->eventKey, fragment->group);
            shared_model_release(fragment->modelId);
            effect_destroy(fragment);
            return;
        }
        if (fragment->impactKind == 4) {
            model_fragment_scatter(3, 0xB, fragment->x, fragment->y, fragment->z, fragment->velY * fragment->bounce,
                          0.5f, 0.7f, 40.0f, 2, 0x3C, -0.5f, fragment->eventKey, fragment->group);
            shared_model_release(fragment->modelId);
            effect_destroy(fragment);
            return;
        }
        if (fragment->impactKind == 3) {
            model_fragment_scatter(2, 0xCB, fragment->x, fragment->y, fragment->z, 6.0f,
                          0.5f, 1.0f, 60.0f, 5, 0x3C, -0.7f, fragment->eventKey, fragment->group);
            particle_sprite_scatter_upward(fragment->x, fragment->y + 10.0f, fragment->z, 4, fragment->velY * 200.0f,
                          fragment->eventKey, fragment->group);
            shared_model_release(fragment->modelId);
            effect_destroy(fragment);
            return;
        }
        if (fragment->impactKind == 6) {
            fragment->velZ = 0.0f;
            fragment->velY = 0.0f;
            fragment->velX = 0.0f;
            fragment->spinZ = 0.0f;
            fragment->spinY = 0.0f;
            fragment->spinX = 0.0f;
            fragment->bounce = 0.0f;
            fragment->impactKind = 0;
            fragment->timer = 0x3C;
            return;
        }
        if (fragment->impactKind == 8) {
            shared_model_release(fragment->modelId);
            effect_destroy(fragment);
            return;
        }
        fragment->velX *= fragment->friction;
        fragment->velZ *= fragment->friction;
        fragment->velY *= fragment->bounce;
        if (fragment->velY < 2.0f) {
            fragment->velX = 0;
            fragment->velY = 0;
            fragment->velZ = 0;
            fragment->spinX = 0;
            fragment->spinY = 0;
            fragment->spinZ = 0;
        } else {
            particle_sprite_emit_horizontal_ring(fragment->x,
                (fragment->y - (f32)(u32)fragment->floorOffset) + 15.0f, fragment->z,
                          20.0f, 0x32, 0.00045776367f, 0, 4, fragment->eventKey, fragment->group);
            if (fragment->impactKind == 2) {
                if (random_u32() & 0x8000) {
                    fragment->spinX = ((f32)((s32)random_u32() >> 16) * 0.00015258789f) + 40.0f;
                }
            } else if (fragment->impactKind == 5) {
                particle_sprite_scatter_upward(fragment->x, fragment->y + 10.0f, fragment->z, 4,
                    fragment->velY * 200.0f,
                              fragment->eventKey, fragment->group);
            }
        }
        fragment->spinX *= fragment->spinDamp;
        fragment->spinZ *= fragment->spinDamp;
    }
    timer = fragment->timer;
    if (timer != 0) {
        timer -= gFrameTicks;
        if (timer <= 0) {
            fragment->state = 2;
            timer = 1;
            alpha = fragment->alpha;
            alpha -= gFrameTicks * 4;
            if (alpha <= 0) {
                shared_model_release(fragment->modelId);
                effect_destroy(fragment);
                return;
            }
            fragment->alpha = alpha;
        }
        fragment->timer = timer;
    }
}
typedef struct GroundSplashParams {
    s32 resource;
    s16 frame;
    s16 step;
    s16 x;
    s16 y;
    s16 z;
    s16 scaleX;
    s16 scaleY;
    s8 fade;
    u8 unk_13;
    s8 callback;
    u8 sizeFactor;
} GroundSplashParams;

void collision_select_layer(s32);
s32 collision_get_level_height(s32, s32, s32, s32 *);
void animated_effect_create(void *, u8, s32);

void moving_effect_check_ground_splash(MovingEffect *effect) {
    s32 floorY;
    s32 contactY;
    s32 scale;
    GroundSplashParams packet;
    u8 sizeFactor;

    floorY = effect->unk_14;
    contactY = effect->y + effect->unk_2A;
    if (floorY >= contactY) {
        collision_select_layer(0);
        effect->unk_14 = collision_get_level_height(effect->x,
                                effect->y,
                                effect->z, 0);
        floorY = effect->unk_14;
    }
    if (floorY >= contactY) {
        effect->lifetime = 0;
        if ((contactY - floorY) < 0x32) {
            packet.resource = gEffectTextureSource36;
            packet.frame = 0;
            packet.step = 0x100;
            packet.x = effect->x;
            packet.y = effect->unk_14 + 0xA;
            packet.z = effect->z;
            sizeFactor = effect->unk_3B;
            scale = ((s32)(sizeFactor << 12) / 5100) + 0xCC;
            packet.fade = 0;
            packet.scaleX = scale;
            packet.scaleY = scale;
            packet.sizeFactor = sizeFactor;
            packet.callback = 3;
            animated_effect_create(&packet, effect->unk_0C[0],
                           effect->link.group);
        }
    } else {
        effect->vx = (s32)((f32)effect->vx * 0.98f);
        effect->vz = (s32)((f32)effect->vz * 0.98f);
    }
}
void decal_create(f32, f32, f32, s16, u16, u8, f32, s32, s32, s32, s32, s32, u8, s32);

void ground_splash_emit_decal(u8 *splash) {
    u32 yaw;
    u32 textureOffset;
    s32 sizeFactor;

    if (((Game1944C0AnimatedEffect *)splash)->frame >= 0x300) {
        textureOffset = random_u32(splash) % 3U;
        sizeFactor = ((Game1944C0AnimatedEffect *)splash)->unk_25;
        yaw = random_u32(splash) % 360U;
        decal_create((f32)((Game1944C0AnimatedEffect *)splash)->x,
                      (f32)(((Game1944C0AnimatedEffect *)splash)->y - 0xA),
                      (f32)((Game1944C0AnimatedEffect *)splash)->z, 0x64, 0,
                      textureOffset + 0x20, (f32)yaw, 0,
                      ((sizeFactor * 0x19) / 0xFF) + 0x19, 0, 0x100, 0,
                      splash[0xC], splash[1]);
    }
}
void particle_sprite_scale_velocity_xz(s32, s32);
s32 collision_get_level_height(s32, s32, s32, s32 *);

s32 particle_sprite_update_bounce(u8 *arg0) {
    s32 value;
    s32 height;

    value = ((ParticleSprite *)arg0)->alpha;
    if (((ParticleSprite *)arg0)->active != 0) {
        if (value != 0xFF) {
            value = (s32)((u32)value + (u32)gFrameTicks * 0x10U);
            if (value >= 0x100) {
                value = 0xFF;
            }
            ((ParticleSprite *)arg0)->alpha = value;
        }
    } else if (value != 0) {
        value = (s32)((u32)value - (u32)gFrameTicks * 4U);
        if (value < 0) {
            value = 0;
        }
        ((ParticleSprite *)arg0)->alpha = value;
    }
    if ((((ParticleSprite *)arg0)->active == 0) && (value == 0)) {
        return 1;
    }
    ((ParticleSprite *)arg0)->velocityY -= 0x12C;
    particle_sprite_advance_xz((ParticleSprite *)arg0);
    height = (s32)((u32)collision_get_level_height(((ParticleSprite *)arg0)->x, ((ParticleSprite *)arg0)->y,
                           ((ParticleSprite *)arg0)->z, 0) + 0xAU);
    ((ParticleSprite *)arg0)->sizeHigh = height >> 8;
    /* Redundant for u8 storage; omitting it shifts IDO's later scratch registers. */
    ((ParticleSprite *)arg0)->sizeLow = height & 0xFFFF;
    if (((ParticleSprite *)arg0)->y < height) {
        ((ParticleSprite *)arg0)->y = height;
        ((ParticleSprite *)arg0)->velocityY = (s32)((f32)((ParticleSprite *)arg0)->velocityY * -0.5f);
        particle_sprite_scale_velocity_xz((s32)arg0, 0xE6);
    }
    return 0;
}
