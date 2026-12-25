#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_3F670.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_medium_single_function_units.md
 */

typedef struct Game3F670Packet {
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
    u8 pad76[2];
} Game3F670Packet;

void *func_10022EC0(void *, const void *, u32);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);

/* Read only here: the point whose x and z are looked up below; its y is not read. */
const f32 D_80096550[3] = { -21.0f, 1631.0f, -1535.0f };

/* The raw caller forwards ignored integer arguments to this legacy entry. */
void func_1510F800();
void *func_1510FD20(s32, s32);

void func_150121C0(LightEffect *arg0) {
    s32 var_s0;
    ModelEffect *temp_v0;
    Game3F670Packet packet;
    LightEffect *sp34;

    packet.field0 = 1.0f;
    packet.field4 = 1.0f;
    packet.field8 = 1.0f;
    packet.fieldC = 1.0f;
    packet.rotationX = 0.0f;
    packet.rotationY = 0.0f;
    packet.rotationZ = 0.0f;
    packet.scaleX = 1.0f;
    packet.scaleY = 1.0f;
    packet.scaleZ = 1.0f;
    packet.positionX = 0.0f;
    packet.positionY = 0.0f;
    packet.positionZ = 0.0f;
    packet.velocityX = 0.0f;
    packet.velocityY = 0.0f;
    packet.velocityZ = 0.0f;
    packet.rotationSpeedX = 0.0f;
    packet.rotationSpeedY = 0.0f;
    packet.rotationSpeedZ = 0.0f;
    packet.gravity = 0.0f;
    packet.flags = 0xC0500;
    packet.timer = 0x12C;
    packet.field56 = 0x21;
    sp34 = arg0;
    packet.callbackSet = 0;
    func_1510F800(0, arg0);
    packet.visibility = (s32)func_1510FD20((s32) D_80096550[0], (s32) D_80096550[2]);
    packet.alpha = 0xFF;
    packet.updateCallback = 0;
    packet.updateCallback2 = 6;
    packet.groundCallback = 0;
    packet.field64 = 0;
    packet.wallCallback = 0;
    packet.expiredCallback = 0;
    packet.field67 = 0;
    packet.matrixCallback = 3;
    packet.field6A = 0;
    packet.actor = 0;
    packet.actorKey = 0;
    packet.fadeTime = 1;
    packet.fadeRate = 0xFF;
    temp_v0 = func_15132A4C(&packet, 0, 0, 4, 0xFFU, 1);
    if (temp_v0 != 0) {
        func_10022EC0((u8 *)(temp_v0 + 1), &sp34, 4U);
        for (var_s0 = 0; var_s0 < 2; var_s0++, var_s0 = (u8)var_s0) {
            func_10022EC0(temp_v0->matrices[var_s0], &D_80089470, sizeof(Mtx));
        }
    }
}
