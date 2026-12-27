#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_E8710.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

s32 func_150BB260(f32 *arg0, s32 arg1) {
    s32 count;
    f32 *damping;

    damping = &arg0[0x2A];
    for (count = gFrameTicks; count != 0; count--) {
        arg0[0x16] *= *damping;
        arg0[0x18] *= *damping;
    }
    return 1;
}
/* The payload that func_150BB408 and func_150BB450 keep behind a QuadEffect. */
typedef struct GameE8710Fade {
    s16 time;               // once the timer is below this, alpha is at most timer * rate
    s16 rate;
} GameE8710Fade;

void func_150BB408(QuadEffect *arg0) {
    arg0->flags |= 1;
    arg0->timer = 0x32;
    ((GameE8710Fade *)(arg0 + 1))->time = arg0->timer;
    ((GameE8710Fade *)(arg0 + 1))->rate = 5;
    quad_effect_set_callbacks(arg0, 6, arg0->expiredCallback);
}
s32 func_150BB450(QuadEffect *arg0) {
    s16 temp_lo;
    s16 timer;

    timer = arg0->timer;
    if (timer < ((GameE8710Fade *)(arg0 + 1))->time) {
        temp_lo = timer * ((GameE8710Fade *)(arg0 + 1))->rate;
        if (temp_lo < (s32)arg0->alpha) {
            arg0->alpha = (u8)temp_lo;
        }
    }
    return 1;
}
f32 random_fraction(void);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

s32 func_150BB498(s32 arg0, s32 arg1, f32 positionX, f32 positionY, f32 positionZ,
                 s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                 s32 arg10, s32 arg11, s32 arg12, s32 arg13, u8 arg14) {
    s16 spBE;
    f32 spB8;
    f32 spB4;
    f32 spB0;
    f32 spAC;
    f32 temp_fa0;
    ModelEffectParams packet;
    f32 temp_fv1;

    spB8 = effect_cos_byte((u8)(arg8 - 0x40));
    spB4 = effect_cos_byte((u8) arg8);
    packet.flags = 0x9E8;
    packet.rotation.z = packet.rotation.y = packet.rotation.x = 0.0f;
    packet.scale.z = packet.scale.y = packet.scale.x = 1.0f;
    packet.position.x = positionX;
    packet.position.y = positionY;
    packet.position.z = positionZ;
    packet.unk_04 = 0.2f;
    spBE = (random_u32() % 13U) - 0x34;
    spB0 = effect_cos_byte((u8)(spBE - 0x40));
    spAC = effect_cos_byte((u8) spBE);
    temp_fv1 = (random_fraction() * 9.0f) + 3.0f;
    temp_fa0 = temp_fv1 * spAC;
    packet.velocity.x = temp_fa0 * spB8;
    packet.velocity.y = -temp_fv1 * spB0;
    packet.velocity.z = temp_fa0 * spB4;
    packet.rotationSpeed.x = random_fraction() * 50.0f + -25.0f;
    packet.rotationSpeed.y = 0.0f;
    packet.rotationSpeed.z = (random_fraction() * 50.0f) + -25.0f;
    packet.timer = (random_u32() % 68U) + 0x26;
    packet.gravity = random_fraction() * -0.1f + -0.3f;
    packet.unk_00 = 1.0f;
    temp_fv1 = (random_fraction() * 18.800001f) + 5.6f;
    packet.modelIndex = 0x1F;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.unk_08 = temp_fv1;
    packet.alpha = 0xFF;
    packet.updateCallback = 1;
    packet.updateCallback2 = 0;
    packet.groundCallback = 0;
    packet.unk_64 = 0;
    packet.wallCallback = 0;
    packet.expiredCallback = 0;
    packet.unk_67 = 0;
    packet.matrixCallback = 0;
    packet.unk_6A = 0;
    packet.actor = 0;
    packet.actorKey = 0;
    packet.fadeTime = 1;
    packet.fadeRate = 0xFF;
    packet.unk_0C = temp_fv1;
    model_effect_create(&packet, 3, 0xFF, 0, (u8) (s32) arg14, 0);
    return 1;
}
