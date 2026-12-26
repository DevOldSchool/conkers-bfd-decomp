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
    func_1513F6C0(arg0, 6, arg0->expiredCallback);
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
typedef struct GameE8710Packet {
    f32 field0;
    f32 field4;
    f32 field8;
    f32 fieldC;
    f32 rotationX;
    f32 rotationY;
    f32 rotationZ;
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
    f32 positionX;
    f32 positionY;
    f32 positionZ;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    f32 rotationSpeedX;
    f32 rotationSpeedY;
    f32 rotationSpeedZ;
    f32 gravity;
    s32 flags;
    s16 timer;
    s16 field56;
    s8 callbackSet;
    u8 pad59[0x3];
    s32 visibility;
    u8 alpha;
    s8 updateCallback;
    s8 updateCallback2;
    s8 groundCallback;
    s8 field64;
    s8 wallCallback;
    s8 expiredCallback;
    s8 field67;
    s8 matrixCallback;
    u8 pad69[0x1];
    s8 field6A;
    u8 pad6B[0x1];
    s32 actor;
    s8 actorKey;
    u8 pad71[0x1];
    s16 fadeTime;
    s16 fadeRate;
    u8 unknown76[6];
} GameE8710Packet;

f32 func_150ADA68(void);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);


s32 func_150BB498(s32 arg0, s32 arg1, f32 positionX, f32 positionY, f32 positionZ,
                 s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                 s32 arg10, s32 arg11, s32 arg12, s32 arg13, u8 arg14) {
    s16 spBE;
    f32 spB8;
    f32 spB4;
    f32 spB0;
    f32 spAC;
    f32 temp_fa0;
    GameE8710Packet packet;
    f32 temp_fv1;

    spB8 = effect_cos_byte((u8)(arg8 - 0x40));
    spB4 = effect_cos_byte((u8) arg8);
    packet.flags = 0x9E8;
    packet.rotationZ = packet.rotationY = packet.rotationX = 0.0f;
    packet.scaleZ = packet.scaleY = packet.scaleX = 1.0f;
    packet.positionX = positionX;
    packet.positionY = positionY;
    packet.positionZ = positionZ;
    packet.field4 = 0.2f;
    spBE = (func_150ADA20() % 13U) - 0x34;
    spB0 = effect_cos_byte((u8)(spBE - 0x40));
    spAC = effect_cos_byte((u8) spBE);
    temp_fv1 = (func_150ADA68() * 9.0f) + 3.0f;
    temp_fa0 = temp_fv1 * spAC;
    packet.velocityX = temp_fa0 * spB8;
    packet.velocityY = -temp_fv1 * spB0;
    packet.velocityZ = temp_fa0 * spB4;
    packet.rotationSpeedX = func_150ADA68() * 50.0f + -25.0f;
    packet.rotationSpeedY = 0.0f;
    packet.rotationSpeedZ = (func_150ADA68() * 50.0f) + -25.0f;
    packet.timer = (func_150ADA20() % 68U) + 0x26;
    packet.gravity = func_150ADA68() * -0.1f + -0.3f;
    packet.field0 = 1.0f;
    temp_fv1 = (func_150ADA68() * 18.800001f) + 5.6f;
    packet.field56 = 0x1F;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.field8 = temp_fv1;
    packet.alpha = 0xFF;
    packet.updateCallback = 1;
    packet.updateCallback2 = 0;
    packet.groundCallback = 0;
    packet.field64 = 0;
    packet.wallCallback = 0;
    packet.expiredCallback = 0;
    packet.field67 = 0;
    packet.matrixCallback = 0;
    packet.field6A = 0;
    packet.actor = 0;
    packet.actorKey = 0;
    packet.fadeTime = 1;
    packet.fadeRate = 0xFF;
    packet.fieldC = temp_fv1;
    func_15132A4C(&packet, 3, 0xFF, 0, (u8) (s32) arg14, 0);
    return 1;
}
