#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/ground/heavy_footstep_dust.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

s32 heavy_footstep_dust_update(f32 *sprite, s32 arg1) {
    s32 count;
    f32 *damping;

    damping = &sprite[0x2A];
    for (count = gFrameTicks; count != 0; count--) {
        sprite[0x16] *= *damping;
        sprite[0x18] *= *damping;
    }
    return 1;
}
/* The payload that heavy_footstep_mark_start_fade and quad_effect_fade_from_tail keep behind a QuadEffect. */
typedef struct QuadEffectFade {
    s16 time;               // once the timer is below this, alpha is at most timer * rate
    s16 rate;
} QuadEffectFade;

void heavy_footstep_mark_start_fade(QuadEffect *quad) {
    quad->flags |= 1;
    quad->timer = 0x32;
    ((QuadEffectFade *)(quad + 1))->time = quad->timer;
    ((QuadEffectFade *)(quad + 1))->rate = 5;
    quad_effect_set_callbacks(quad, 6, quad->expiredCallback);
}
s32 quad_effect_fade_from_tail(QuadEffect *quad) {
    s16 alpha;
    s16 timer;

    timer = quad->timer;
    if (timer < ((QuadEffectFade *)(quad + 1))->time) {
        alpha = timer * ((QuadEffectFade *)(quad + 1))->rate;
        if (alpha < (s32)quad->alpha) {
            quad->alpha = (u8)alpha;
        }
    }
    return 1;
}
f32 random_fraction(void);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

s32 arc_point_heavy_footstep_fragment(s32 arcMode, s32 pointIndex, f32 positionX, f32 positionY, f32 positionZ,
                 s32 originXBits, s32 originYBits, s32 originZBits, s32 yaw, s32 baseAngle,
                 s32 radiusBits, s32 userParam, s32 userValueBits, s32 userData, u8 eventKey) {
    s16 pitch;
    f32 yawSin;
    f32 yawCos;
    f32 pitchSin;
    f32 pitchCos;
    f32 horizontalSpeed;
    ModelEffectParams packet;
    f32 temp_fv1;

    yawSin = effect_cos_byte((u8)(yaw - 0x40));
    yawCos = effect_cos_byte((u8) yaw);
    packet.flags = 0x9E8;
    packet.rotation.z = packet.rotation.y = packet.rotation.x = 0.0f;
    packet.scale.z = packet.scale.y = packet.scale.x = 1.0f;
    packet.position.x = positionX;
    packet.position.y = positionY;
    packet.position.z = positionZ;
    packet.bounce = 0.2f;
    pitch = (random_u32() % 13U) - 0x34;
    pitchSin = effect_cos_byte((u8)(pitch - 0x40));
    pitchCos = effect_cos_byte((u8) pitch);
    temp_fv1 = (random_fraction() * 9.0f) + 3.0f;
    horizontalSpeed = temp_fv1 * pitchCos;
    packet.velocity.x = horizontalSpeed * yawSin;
    packet.velocity.y = -temp_fv1 * pitchSin;
    packet.velocity.z = horizontalSpeed * yawCos;
    packet.rotationSpeed.x = random_fraction() * 50.0f + -25.0f;
    packet.rotationSpeed.y = 0.0f;
    packet.rotationSpeed.z = (random_fraction() * 50.0f) + -25.0f;
    packet.timer = (random_u32() % 68U) + 0x26;
    packet.gravity = random_fraction() * -0.1f + -0.3f;
    packet.groundOffset = 1.0f;
    temp_fv1 = (random_fraction() * 18.800001f) + 5.6f;
    packet.modelIndex = 0x1F;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.xzScale = temp_fv1;
    packet.alpha = 0xFF;
    packet.updateCallback = 1;
    packet.updateCallback2 = 0;
    packet.groundCallback = 0;
    packet.secondListCallback = 0;
    packet.wallCallback = 0;
    packet.expiredCallback = 0;
    packet.impactCallback = 0;
    packet.matrixCallback = 0;
    packet.lightMode = 0;
    packet.actor = 0;
    packet.actorKey = 0;
    packet.fadeTime = 1;
    packet.fadeRate = 0xFF;
    packet.yScale = temp_fv1;
    model_effect_create(&packet, 3, 0xFF, 0, (u8) (s32) eventKey, 0);
    return 1;
}
