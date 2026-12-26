#include "types.h"
#include "game_functions.h"
#include "game_view.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_F8590.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

void func_15143134(const f32 *, f32 *, s32);
s32 func_15046C80(f32 *, u16, f32, void *);
void func_1504715C(void *, void *);

/* The point of joint 47 and the point of joint 40 that func_150CB0E0 hands to func_15143134. */
const f32 D_800A05E0[3] = { 7.0f, 0.0f, 0.0f };
const f32 D_800A05EC[3] = { -7.0f, 0.0f, 0.0f };

s32 func_150CB0E0(f32 *arg0, struct127 *arg1, s32 arg2, u8 arg3) {
    f32 position[3];
    const f32 *var_a0;
    s32 var_a2;

    if ((arg3 != 1) && (arg3 != 2)) {
        return 0;
    }
    if (arg3 == 1) {
        var_a0 = D_800A05EC;
    } else {
        var_a0 = D_800A05E0;
    }
    if (arg3 == 1) {
        var_a2 = (s32)&arg1->jointMatrices[40];
    } else {
        var_a2 = (s32)&arg1->jointMatrices[47];
    }
    func_15143134(var_a0, arg0, var_a2);
    if (arg2 == 0) {
        return 1;
    }
    position[0] = arg0[0];
    position[1] = arg0[1] + 100.0f;
    position[2] = arg0[2];
    func_1504715C((void *)arg2, arg1);
    return func_15046C80(position, 0, arg0[1] - 500.0f, (void *)arg2);
}
s32 func_150CB1E0(s32 arg0, s32 arg1) {
    return 0xB;
}
typedef struct GameF8590Spray {
    u8 field0;
    u8 pad1;
    s16 kind;
    s16 duration;
    u8 pad6[2];
    s32 field8;
    s32 fieldC;
    u8 color[4];
    f32 size0;
    f32 size1;
    f32 position[3];
    f32 rotation[3];
    f32 scale[3];
    s32 flags;
    u8 field44;
    u8 field45;
    u8 field46;
    u8 field47;
    u8 pad48[0x10];
} GameF8590Spray;

typedef struct GameF8590SprayTail {
    s16 duration;
    f32 scale;
    u8 pad8[4];
} GameF8590SprayTail;

typedef struct GameF8590SprayEffect {
    BeamEffect beam;
    u8 unk_110[0x18];
    GameF8590SprayTail tail;
} GameF8590SprayEffect;

void func_1512D748(struct108 *, s32, s32);
f32 func_150ADA68(void);
void *memcpy(void *, const void *, u32);
s32 func_1518ABD0(void *, void *, u8);
void func_1514C678(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, u8 *, u8);

void func_150CB1F4(struct127 *arg0, s32 arg1, s32 arg2) {
    f32 position[3];
    u8 buffer[0x20];
    f32 ground;
    f32 red;
    f32 green;
    f32 blue;
    u8 r;
    u8 g;
    u8 b;
    GameF8590SprayTail tail;
    GameF8590Spray packet;
    GameF8590SprayEffect *result;
    s16 colors[4][5];
    s16 count;
    s16 sparks;
    u8 sparkColor[4];

    if (arg0->jointMatrices == NULL) {
        return;
    }
    if (func_150CB0E0(position, arg0, (s32)&ground, (u8)arg1) == 0) {
        return;
    }
    func_1512D748(&gCameras[D_800BE9E8], 7, 1);
    func_151D5404(position, 1502.0f, 3000.0f, 0.00033333333f, 0xC, 0xF, 0xFF, 0);
    {
        void func_150CCD90(f32, f32 *, f32 *, f32 *);

        func_150CCD90(position[2], &red, &green, &blue);
        r = red;
        g = green;
        b = blue;
    }
    colors[0][0] = r;
    colors[0][1] = g;
    colors[0][2] = b;
    colors[0][3] = 0xFF;
    colors[0][4] = 0;
    colors[1][0] = r;
    colors[1][1] = g;
    colors[1][2] = b;
    colors[1][3] = 0xFF;
    colors[1][4] = 0;
    colors[2][0] = r;
    colors[2][1] = g;
    colors[2][2] = b;
    colors[2][3] = 0xFF;
    colors[2][4] = 0;
    colors[3][0] = r;
    colors[3][1] = g;
    colors[3][2] = b;
    colors[3][3] = 0xFF;
    colors[3][4] = 0;
    if (arg1 == 1) {
        packet.field0 = 0x4C;
    } else {
        packet.field0 = 0x4B;
    }
    packet.kind = 0x2603;
    packet.duration = 2;
    packet.field8 = 0;
    packet.fieldC = 0;
    packet.color[0] = 0xFF;
    packet.color[1] = 0xFF;
    packet.color[2] = 0xFF;
    packet.color[3] = 0xFF;
    packet.size0 = packet.size1 = ((func_150ADA68() * 50.0f) + 325.0f) * 0.001f;
    packet.flags = 0x401C0000;
    packet.scale[0] = 1.0f;
    packet.scale[1] = 1.0f;
    packet.scale[2] = 1.0f;
    packet.position[0] = position[0];
    packet.rotation[0] = 0.0f;
    packet.rotation[1] = 0.0f;
    packet.rotation[2] = 0.0f;
    packet.position[1] = ground + 10.0f;
    packet.position[2] = position[2];
    packet.field44 = (func_150ADA20() % 51U) + 0xA0;
    packet.field45 = 0xFF;
    tail.duration = (func_150ADA20() & 3) + 7;
    tail.scale = ((func_150ADA68() * 30.0f) + 30.0f) * packet.size0 * 0.001f;
    packet.field46 = 0;
    packet.field47 = 6;
    // RULE-EXCEPTION: R17, unused arg2 reused as the offset; a new local grows the frame from 0x130 (addiu sp,sp,-0x130 at 0x150CB1F4) to 0x138
    arg2 = (arg1 == 1) ? -8 : 8;
    result = func_1513D668(
        (s32)&packet, (s32)colors, 0, 0x17, 0, 0,
        (arg0->facingAngle >> 8) - arg2, 500.0f, 500.0f, 0,
        (s32)buffer, 1, 8, 0xFF, 0);
    if (result != NULL) {
        memcpy(&result->tail, &tail, 8);
        if (func_1518ABD0(D_800D98E0, result, 2) == 0) {
            effect_destroy(result);
        }
    }
    count = (func_150ADA20() & 0xF) + 0xA;
    func_1514C678(position[0], position[1], position[2], (func_150ADA68() * 59.0f) + 80.0f,
                  0, 0xFF, count, 0xE, 0, 0.0f, NULL, 0xFF);
    sparks = (func_150ADA20() & 0xF) + 5;
    sparkColor[0] = r;
    sparkColor[1] = g;
    sparkColor[2] = b;
    func_1514C678(position[0], position[1], position[2], (func_150ADA68() * 59.0f) + 70.0f,
                  0, 0xFF, sparks, 0xF, 0, 0.0f, sparkColor, 0xFF);
}
s32 func_150CB7CC(QuadEffect *arg0) {
    s16 timer;
    s32 temp_v1;

    timer = arg0->timer;
    if (timer < 0x20) {
        temp_v1 = timer * 8;
        if (temp_v1 < (s32)arg0->alpha) {
            arg0->alpha = (u8) temp_v1;
        }
    }
    return 1;
}
void math_spherical_to_vector(s16, s16, f32, void *);
f32 func_150ADA68(void);

typedef struct GameF8590EffectPacket {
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
    u8 unknown76[0xA];
} GameF8590EffectPacket;

void *func_15132A4C(void *, s32, s32, s32, u8, s32);

s32 func_150CB800(s32 arg0, s32 arg1, f32 positionX, f32 positionY, f32 positionZ,
                   s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                   s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14) {
    GameF8590EffectPacket packet;
    f32 fraction;
    u32 random;

    packet.positionX = positionX;
    packet.positionY = positionY;
    packet.positionZ = positionZ;
    packet.scaleZ = packet.scaleY = packet.scaleX = 1.0f;
    packet.flags = 0x29E8;
    packet.rotationZ = packet.rotationY = packet.rotationX = 0.0f;
    packet.rotationSpeedY = 0.0f;
    packet.field0 = 1.0f;
    packet.field56 = 0x20;
    packet.field4 = 0.2f;
    random = func_150ADA20();
    fraction = func_150ADA68();
    math_spherical_to_vector(((s16 *)&arg8)[1], (s16)((random % 36U) - 0x37),
                 ((fraction * 200.0f) + 200.0f) * 0.1f, &packet.velocityX);
    packet.rotationSpeedX = ((func_150ADA68() * 300.0f) + -149.0f) * 0.1f;
    packet.rotationSpeedZ = ((func_150ADA68() * 300.0f) + -149.0f) * 0.1f;
    packet.timer = (func_150ADA20() % 33U) + 0x20;
    packet.gravity = ((func_150ADA68() * 603.0f) + -2402.0f) * 0.001f;
    packet.field8 = packet.fieldC = ((func_150ADA68() * 300.0f) + 101.0f) * 0.001f;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.alpha = (func_150ADA20() % 101U) + 0x9B;
    packet.updateCallback = 2;
    packet.updateCallback2 = 0;
    packet.groundCallback = 0;
    packet.field64 = 0;
    packet.wallCallback = 0;
    packet.expiredCallback = 0;
    packet.field67 = 0;
    packet.matrixCallback = 0;
    packet.field6A = 2;
    packet.actor = 0;
    packet.actorKey = 0;
    packet.fadeTime = 0x20;
    packet.fadeRate = 7;
    func_15132A4C(&packet, 3, 0xFF, 0, ((u8 *)&arg14)[3], 0);
    return 1;
}

s32 func_150CBA30(GameF8590SprayEffect *arg0) {
    f32 temp_fv0;
    s16 timer;
    s32 temp_v1;

    arg0->tail.duration = (s16) (arg0->tail.duration - gFrameTicks);
    if (arg0->tail.duration > 0) {
        temp_fv0 = arg0->tail.scale * gFrameTimeStep;
        arg0->beam.width = arg0->beam.width + temp_fv0;
        arg0->beam.height = arg0->beam.height + temp_fv0;
    }
    if (arg0->beam.flags & 1) {
        timer = arg0->beam.timer;
        if (timer < 0x20) {
            temp_v1 = timer * 8;
            if (temp_v1 < (s32) arg0->beam.alpha) {
                arg0->beam.alpha = (u8) temp_v1;
            }
        }
    }
    return 1;
}
typedef struct GameF8590Particle {
    s32 geometrySet, geometryClear;
    s16 modes, duration;
    s32 frame, frameSpeed;
    u8 color0[4], color1[4];
    u8 intensity, texture;
    s16 fadeTime, fadeRate, field22;
    f32 field24, halfWidth, halfHeight;
    f32 position[3];
    u8 pad3C[0xC];
    f32 velocity[3];
    f32 gravity;
    s32 flags;
    u8 pad5C[4];
    u8 field60, field61, updateCallback;
    s8 expiredCallback;
    u8 pad64[0xC];
} GameF8590Particle;

void *memcpy(void *, const void *, u32);
void *func_15130374(s32, u8, s32, u8, s32);

s32 func_150CBABC(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                   s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14) {
    SpriteEffect *temp_v0;
    GameF8590Particle packet;
    f32 size;
    f32 sp2C;
    f32 fraction;
    u32 sp24;

    packet.texture = 0x29;
    packet.modes = 0xE03;
    packet.geometrySet = 0x200005;
    packet.geometryClear = 0;
    packet.duration = (func_150ADA20() % 41U) + 0x28;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.color1[0] = 0xB0;
    packet.color1[1] = 0xA0;
    packet.color1[2] = 0x2A;
    packet.color0[0] = 0x40;
    packet.color0[1] = 0xB;
    packet.color0[2] = 0x6A;
    packet.color0[3] = 0xFF;
    packet.color1[3] = (func_150ADA20() % 157U) + 0x64;
    packet.intensity = 0xFF;
    packet.field60 = 3;
    packet.field61 = 3;
    size = (func_150ADA68() * 401.0f) + 300.0f;
    packet.halfWidth = size;
    packet.halfHeight = size;
    packet.position[0] = arg2;
    packet.position[1] = arg3;
    packet.position[2] = arg4;
    sp24 = func_150ADA20();
    fraction = func_150ADA68();
    math_spherical_to_vector(((s16 *)&arg8)[1], (s16) ((sp24 % 26U) - 0x19), ((fraction * 500.0f) + 1000.0f) * 0.01f, &packet.velocity);
    packet.flags = 0xE05;
    packet.gravity = 0.0f;
    if (func_150ADA20() & 1) {
        packet.flags |= 0x40;
    }
    if (func_150ADA20() & 1) {
        packet.flags |= 0x80;
    }
    packet.updateCallback = 7;
    packet.expiredCallback = -1;
    packet.fadeTime = 0x19;
    packet.fadeRate = 0xA;
    packet.field22 = 0x3C;
    packet.field24 = 1.02f;
    sp2C = 0.9620001f;
    temp_v0 = func_15130374((s32) &packet, 1U, 4, ((u8 *)&arg14)[3], 1);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 1, &sp2C, 4U);
    }
    return 1;
}
s32 func_150CBCE0(SpriteEffect *arg0, s32 arg1) {
    f32 *factor;
    s32 remaining;

    factor = (f32 *)(arg0 + 1);
    remaining = gFrameTicks;
    while (remaining != 0) {
        arg0->velocity.x *= *factor;
        arg0->velocity.z *= *factor;
        remaining--;
    }
    return 1;
}
s32 func_150CBE88(ModelEffect *arg0) {
    f32 *rate = &gFrameTimeStep;

    arg0->position.x += arg0->velocity.x * *rate;
    arg0->position.y += (arg0->velocity.y * *rate) + (arg0->gravity * *rate * *rate * 0.5f);
    arg0->position.z += arg0->velocity.z * *rate;
    arg0->velocity.y += arg0->gravity * *rate;
    arg0->rotation.x += arg0->rotationSpeed.x * *rate;
    arg0->rotation.y += arg0->rotationSpeed.y * *rate;
    arg0->rotation.z += arg0->rotationSpeed.z * *rate;
    return 1;
}
void func_150CBF5C(BeamEffect *arg0) {
    arg0->flags |= 1;
    arg0->timer = 0x20;
}
