#include "types.h"
#include "game_functions.h"
#include "game_view.h"
#include "globals.h"

/* Position and facing of the three pipes. game_3F820 reads them too.
 * Extent: docs/evidence/data-layout/effects_pipeexplode_rodata.md
 */
const PipeOrigin D_8009F920[3] = {
    { { 975.0f, 351.0f, 1723.0f }, 148 },
    { { 1005.0f, 351.0f, -1706.0f }, 234 },
    { { -1980.0f, 351.0f, -17.0f }, 63 },
};

/*
 * Reviewed source unit: src/game/effects/pipeexplode.c
 * Boundary evidence: docs/evidence/boundaries/effects/effects_pipeexplode.md
 */

typedef struct PipeExplodeState {
    u8 pad0[0x1B];
    u8 unk1B;
} PipeExplodeState;

typedef struct PipeExplodeActor {
    u8 pad0[0x1C];
    s16 unk1C;
    u8 pad1E[0x7A];
    PipeExplodeState *state;
} PipeExplodeActor;

typedef struct PipeExplodeSmoke {
    s16 count;
    u8 unk_2[2];
    Vec3f position;
    s16 unk_10;
    u8 unk_12[2];
    f32 radius;
    s16 pitchBase, pitchRange;
    s16 yawBase, yawRange;
    f32 speedBase, speedRange;
    f32 upBase, upRange;
    Vec3f direction;
    f32 sizeBase, sizeRange;
    f32 spinBase, spinRange;
    f32 rollBase, rollRange;
    u8 spawn, alternate;
    s16 first, last;
} PipeExplodeSmoke;

typedef struct PipeExplodeColor {
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
} PipeExplodeColor;

typedef struct PipeExplodeBurst {
    s16 countBase, countRange;
    Vec3f position;
    s16 yawBase, pitchBase, yawRange, pitchRange;
    f32 speedBase, speedRange, sizeBase, sizeRange;
    PipeExplodeColor firstColor, secondColor;
    u8 flags;
    s16 lifeBase, lifeRange;
    u16 variant;
    f32 scaleBase, scaleRange;
    u8 modeBase, modeRange;
    s16 fadeStart, fadeRate;
    u8 kind;
} PipeExplodeBurst;

typedef struct PipeExplodeDebris {
    Vec3f position;
    f32 sizeBase, sizeRange, growthBase, growthRange, speedBase, speedRange;
    s16 countBase, countRange, yawBase, yawRange, pitchBase, pitchRange;
    s16 fadeBase, fadeRange, lifeBase, lifeRange;
    u8 green, red, unk_3A[2];
    s32 callbacks[6];
    u8 blue, alpha;
} PipeExplodeDebris;

typedef struct PipeExplodeSpark {
    Vec3f position;
    f32 unk_C;
    u8 unk_10;
    u8 unk_11[3];
    f32 unk_14;
    f32 unk_18;
    u8 unk_1C;
    u8 unk_1D[3];
    f32 unk_20;
    u8 unk_24;
    u8 unk_25;
    s16 unk_26;
    f32 unk_28;
    f32 unk_2C;
    u8 unk_30, unk_31, unk_32, unk_33, unk_34, unk_35;
    s16 unk_36;
    u8 unk_38;
    u8 unk_39[3];
    f32 unk_3C;
} PipeExplodeSpark;

typedef struct PipeExplodeMessage {
    u8 id;
    u8 unk_1[3];
} PipeExplodeMessage;

void func_1512D748(struct108 *, s32, s32);
void func_151A6F00(s16 *, u8, u8, s32);
void func_1514C858(f32, f32, f32, f32, s16, s16, s16, s16, u8, s32, f32, s32, u8);
void func_151539B4(void *, u8);
void func_15152F70(void *, u8);
void *func_150B3F5C(void *, Vec3f *, s16);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
f32 func_150ADA68(void);

void func_150B2740(u8 arg0, u8 arg1) {
    PipeExplodeSmoke smoke;
    f32 size;
    s16 count;
    PipeExplodeBurst burst;

    func_1512D748(&D_800DBFF0[D_800BE9E8], 7, 1);
    smoke.count = (func_150ADA20() & 1) + 3;
    smoke.position = D_8009F920[arg0].position;
    smoke.radius = 170.0f;
    smoke.speedBase = 16.2f;
    smoke.speedRange = 17.6f;
    smoke.upBase = 19.300001f;
    smoke.upRange = 21.300001f;
    smoke.unk_10 = 0x12C;
    smoke.pitchBase = D_8009F920[arg0].angle - 0x20;
    smoke.pitchRange = 0x41;
    smoke.yawBase = -0x28;
    smoke.yawRange = 0x50;
    smoke.spawn = 1;
    smoke.alternate = 0;
    smoke.first = 0x32;
    smoke.last = 0x19;
    smoke.direction.x = 0.0f;
    smoke.direction.y = 0.0f;
    smoke.direction.z = 0.0f;
    smoke.sizeBase = 0.467f;
    smoke.sizeRange = 0.514f;
    smoke.spinBase = -1.0f;
    smoke.spinRange = -2.6000001f;
    smoke.rollBase = -5.0f;
    smoke.rollRange = 10.0f;
    func_151A6F00(&smoke.count, 0, arg1, 1);
    count = (func_150ADA20() & 1) + 1;
    while (count--) {
        size = func_150ADA68() * 73.0f + 31.0f;
        func_1514C858(D_8009F920[arg0].position.x, D_8009F920[arg0].position.y, D_8009F920[arg0].position.z,
                      size, D_8009F920[arg0].angle + 0x40, 0, 0xFF,
                      func_150ADA20() % 3U + 4, 9, 0, 0.009615385f, 0, arg1);
    }
    burst.countBase = 0x1E;
    burst.countRange = 0xF;
    burst.position = D_8009F920[arg0].position;
    burst.yawBase = D_8009F920[arg0].angle - 0x40;
    burst.yawRange = 0x80;
    burst.pitchBase = -0x2D;
    burst.pitchRange = 0x5A;
    burst.firstColor.red = 0xFF;
    burst.firstColor.green = 0xFF;
    burst.firstColor.blue = 0xFF;
    burst.firstColor.alpha = 0xFF;
    burst.secondColor.red = 0xFF;
    burst.secondColor.green = 0xFF;
    burst.secondColor.blue = 0xFF;
    burst.secondColor.alpha = 0xFF;
    burst.flags = 9;
    burst.lifeBase = 0x10;
    burst.lifeRange = 0x16;
    burst.variant = 0x1601;
    burst.modeBase = 0x7F;
    burst.modeRange = 0x7F;
    burst.fadeStart = 0xA;
    burst.fadeRate = 0x19;
    burst.kind = 0;
    burst.speedBase = 6.0f;
    burst.speedRange = 2.55f;
    burst.sizeBase = 2.7f;
    burst.sizeRange = 3.4199998f;
    burst.scaleBase = 4.14f;
    burst.scaleRange = 4.8599997f;
    func_151539B4(&burst, arg1);
    {
        PipeExplodeDebris debris;

        debris.position = D_8009F920[arg0].position;
        debris.countBase = 0xF;
        debris.countRange = 8;
        debris.yawBase = D_8009F920[arg0].angle - 0x19;
        debris.yawRange = 0x32;
        debris.pitchBase = -0x32;
        debris.pitchRange = 0x3C;
        debris.fadeBase = 3;
        debris.fadeRange = 2;
        debris.lifeBase = 0x3C;
        debris.lifeRange = 0x14;
        debris.green = 6;
        debris.red = 8;
        debris.callbacks[0] = 1;
        debris.callbacks[1] = 7;
        debris.callbacks[2] = 0;
        debris.callbacks[3] = 0;
        debris.callbacks[4] = 0;
        debris.callbacks[5] = 0;
        debris.blue = 0xFF;
        debris.alpha = 0xA0;
        debris.speedBase = 20.0f;
        debris.speedRange = 40.0f;
        debris.sizeBase = 10.0f;
        debris.sizeRange = 30.0f;
        debris.growthBase = 1.5f;
        debris.growthRange = 1.0f;
        func_15152F70(&debris, arg1);
        debris.countBase = 0xA;
        debris.countRange = 6;
        debris.lifeBase = 0x64;
        debris.lifeRange = 0;
        debris.red = 9;
        debris.callbacks[3] = 5;
        func_15152F70(&debris, arg1);
    }
    {
        f32 sinYaw;
        f32 cosYaw;
        Vec3f position;
        PipeExplodeSpark spark;
        PipeExplodeMessage message;

        cosYaw = func_151423D8(D_8009F920[arg0].angle);
        sinYaw = func_151423D8(D_8009F920[arg0].angle - 0x40);
        position.x = D_8009F920[arg0].position.x - 150.0f * sinYaw;
        position.y = D_8009F920[arg0].position.y;
        position.z = D_8009F920[arg0].position.z - 150.0f * cosYaw;
        spark.unk_24 = 0x80;
        spark.position.x = 10.0f * sinYaw;
        spark.position.y = 3.0f;
        spark.position.z = 10.0f * cosYaw;
        spark.unk_C = -3.71f;
        spark.unk_26 = 0xFF;
        spark.unk_30 = 2;
        spark.unk_31 = 5;
        spark.unk_10 = 4;
        spark.unk_38 = 0;
        spark.unk_36 = 0x1E;
        spark.unk_1C = 6;
        spark.unk_32 = 5;
        spark.unk_33 = 0x33;
        spark.unk_34 = 3;
        spark.unk_35 = 0x55;
        spark.unk_20 = 0.4f;
        spark.unk_2C = 47.0f;
        spark.unk_28 = 1.84f;
        spark.unk_14 = 3.3f;
        spark.unk_18 = 0.7f;
        spark.unk_3C = 0.3f;
        {
            const s32 firstIds[3] = { 0, 2, 4 };
            const s32 secondIds[3] = { 1, 3, 5 };

            message.id = firstIds[arg0];
            // RULE-EXCEPTION: value-neutral cast, (s32) on both message addresses keeps the reference frame (0x150B2740 addiu sp,sp,-0x1F8); &message alone gives frame 0x1F0 and scores 1473
            func_151494E0((void *)(s32)&message, 0x17);
            message.id = secondIds[arg0];
            func_151494E0((void *)(s32)&message, 0x17);
        }
        func_150B3F5C(&spark, &position, 0x14);
        func_10010F88(0xE7, 0x7FFF, 0, 2, 0, D_8009F920[arg0].position.x, D_8009F920[arg0].position.y,
                      D_8009F920[arg0].position.z, 0x3E8, 0xBB8);
        func_10010F88(0x22, 0x7FFF, 0, 0, 0, D_8009F920[arg0].position.x, D_8009F920[arg0].position.y,
                      D_8009F920[arg0].position.z, 0x3E8, 0xBB8);
    }
}
typedef struct {
    f32 field0, field4, field8, fieldC;
    f32 angle[3], scale[3], position[3], velocity[3], acceleration[3];
    f32 field4C;
    s32 flags;
    s16 duration, kind;
    u8 field58, pad59[3];
    s32 field5C;
    u8 color[9], pad69, field6A, pad6B;
    s32 field6C;
    u8 field70, pad71;
    s16 field72, field74;
    u8 pad76[6];
} PipeExplodePacket;

void *func_15132A4C(void *, s32, s32, s32, u8, s32);
f32 func_150ADA68(void);

s32 func_150B2EB4(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                   f32 arg10, s32 arg11, f32 arg12, s32 arg13, u8 arg14) {
    f32 cosYaw;
    f32 sinYaw;
    f32 sinTilt;
    f32 cosPitch;
    f32 sinPitch;
    f32 cosTilt;
    f32 size;
    f32 magnitude;
    PipeExplodePacket packet;

    cosYaw = func_151423D8(arg8 - 0x40);
    sinYaw = func_151423D8(arg8);
    packet.flags = 0x9E8;
    packet.angle[0] = 0.0f;
    packet.angle[1] = 0.0f;
    packet.angle[2] = 0.0f;
    packet.scale[0] = 1.0f;
    packet.scale[1] = 1.0f;
    packet.scale[2] = 1.0f;
    packet.position[0] = arg2;
    packet.position[1] = arg3;
    packet.position[2] = arg4;
    packet.field4 = 0.2f;
    magnitude = func_150ADA68() * 31.0f + 18.0f;
    cosPitch = func_151423D8((s16)(arg9 - 0x40 + (s16)(60.0f * sinYaw * arg10 * arg12)) - 0x40);
    sinPitch = func_151423D8((s16)(arg9 - 0x40 + (s16)(60.0f * sinYaw * arg10 * arg12)));
    cosTilt = func_151423D8((s16)((s16)(48.0f * cosYaw) - 0x14) - 0x40);
    sinTilt = func_151423D8((s16)((s16)(48.0f * cosYaw) - 0x14));
    packet.velocity[0] = magnitude * sinTilt * cosPitch;
    packet.velocity[1] = -magnitude * cosTilt;
    packet.velocity[2] = magnitude * sinTilt * sinPitch;
    packet.acceleration[0] = func_150ADA68() * 80.0f + -40.0f;
    packet.acceleration[1] = 0.0f;
    packet.acceleration[2] = func_150ADA68() * 80.0f + -40.0f;
    packet.duration = 100;
    packet.field4C = func_150ADA68() * -1.7520001f + -0.837f;
    packet.field0 = 1.0f;
    size = func_150ADA68() * 72.5f + 29.800001f;
    packet.kind = 0x1C;
    packet.field58 = 0;
    packet.field8 = size;
    packet.field5C = 0;
    packet.color[0] = 0xFF;
    packet.color[1] = 1;
    packet.color[2] = 0;
    packet.color[3] = 0;
    packet.color[4] = 0;
    packet.color[5] = 0;
    packet.color[6] = 0;
    packet.color[7] = 0;
    packet.color[8] = 0;
    packet.field6A = 2;
    packet.field6C = 0;
    packet.field70 = 0;
    packet.field72 = 1;
    packet.field74 = 0xFF;
    packet.fieldC = size;
    func_15132A4C(&packet, 3, 0xFF, 0, arg14, 0);
    return 1;
}
void *func_10022EC0(void *, const void *, u32);

s32 func_150B3188(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                   f32 arg10, s32 arg11, f32 arg12, s32 arg13, u8 arg14) {
    f32 cosYaw;
    f32 sinYaw;
    f32 sinTilt;
    f32 cosPitch;
    f32 sinPitch;
    f32 cosTilt;
    f32 size;
    f32 magnitude;
    s16 life;
    f32 rateBase;
    f32 rateRange;
    f32 speedBase;
    f32 speedRange;
    f32 sizeBase;
    f32 sizeRange;
    f32 spread;
    f32 tilt;
    PipeExplodePacket packet;
    void *result;
    f32 offset;

    cosYaw = func_151423D8(arg8 - 0x40);
    sinYaw = func_151423D8(arg8);
    life = func_151422DC(6, "life", 1, 0x1F4, 0x12C,
                             "../Effects/PipeExplode/pipeexplode.c", 0x742);
    rateBase = func_151422DC(7, "min grav", -0x1388, 0, 0,
                             "../Effects/PipeExplode/pipeexplode.c", 0x750) * 0.001f;
    rateRange = func_151422DC(8, "grav range", -0x1388, 0, 0,
                             "../Effects/PipeExplode/pipeexplode.c", 0x752) * 0.001f;
    speedBase = func_151422DC(9, "min speed", 0, 0x1F4, 0,
                             "../Effects/PipeExplode/pipeexplode.c", 0x75A);
    speedRange = func_151422DC(0xA, "speeed range", 0, 0x1F4, 0,
                             "../Effects/PipeExplode/pipeexplode.c", 0x75C);
    sizeBase = func_151422DC(0xB, "min scale", 0, 0x1388, 0x3E8,
                             "../Effects/PipeExplode/pipeexplode.c", 0x761) * 0.1f;
    sizeRange = func_151422DC(0xC, "scale  range", 0, 0x1388, 0,
                             "../Effects/PipeExplode/pipeexplode.c", 0x763) * 0.1f;
    spread = func_151422DC(0xD, "xz angle", -0xFF, 0xFF, 0,
                             "../Effects/PipeExplode/pipeexplode.c", 0x769);
    tilt = func_151422DC(0xE, "yz angle", -0xFF, 0xFF, 0,
                             "../Effects/PipeExplode/pipeexplode.c", 0x76F);
    packet.flags = 0x29E9;
    packet.scale[0] = 1.0f;
    packet.scale[1] = 1.0f;
    packet.scale[2] = 1.0f;
    packet.angle[0] = 0.0f;
    packet.angle[1] = 0.0f;
    packet.angle[2] = 0.0f;
    offset = -18.0f;
    packet.position[0] = arg2;
    packet.position[1] = arg3;
    packet.position[2] = arg4;
    packet.field4 = 0.2f;
    magnitude = func_150ADA68() * speedRange + speedBase;
    cosPitch = func_151423D8((s16)(arg9 - 0x40 + (s16)(spread * sinYaw * arg10 * arg12)) - 0x40);
    sinPitch = func_151423D8((s16)(arg9 - 0x40 + (s16)(spread * sinYaw * arg10 * arg12)));
    cosTilt = func_151423D8((s16)((s16)(tilt * cosYaw) - 0x14) - 0x40);
    sinTilt = func_151423D8((s16)((s16)(tilt * cosYaw) - 0x14));
    packet.velocity[0] = magnitude * sinTilt * cosPitch;
    packet.velocity[1] = -magnitude * cosTilt;
    packet.velocity[2] = magnitude * sinTilt * sinPitch;
    packet.acceleration[0] = func_150ADA68() * 4.0f + -2.0f;
    packet.acceleration[1] = 0.0f;
    packet.acceleration[2] = func_150ADA68() * 4.0f + -2.0f;
    packet.duration = life + 0x20;
    packet.field4C = func_150ADA68() * rateRange + rateBase;
    size = func_150ADA68() * sizeRange + sizeBase;
    packet.field8 = size;
    packet.field0 = size * 0.1f;
    packet.kind = 0x1C;
    packet.field58 = 0;
    packet.field5C = 0;
    packet.color[0] = 0xFF;
    packet.color[1] = 1;
    packet.color[2] = 0;
    packet.color[3] = 5;
    packet.color[4] = 0;
    packet.color[5] = 0;
    packet.color[6] = 0;
    packet.color[7] = 0;
    packet.color[8] = 0;
    packet.field6A = 2;
    packet.field6C = 0;
    packet.field70 = 0;
    packet.field72 = 0x20;
    packet.field74 = 7;
    packet.fieldC = size;
    result = func_15132A4C(&packet, 3, 0xFF, 4, arg14, 0);
    if (result != NULL) {
        func_10022EC0((u8 *)result + 0x170, &offset, 4);
    }
    return 1;
}
s32 func_150B36AC(void *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4) {
    f32 scale;

    *(f32 *)((u8 *)arg0 + 0x3C) = *(f32 *)((u8 *)arg0 + 0x10) + arg4;
    if (*(f32 *)((u8 *)arg0 + 0x170) < *(f32 *)((u8 *)arg0 + 0x48)) {
        *(s32 *)((u8 *)arg0 + 0x60) &= ~7;
        *(s32 *)((u8 *)arg0 + 0x60) &= ~8;
        *(s32 *)((u8 *)arg0 + 0x60) &= ~0x40;
        *(s32 *)((u8 *)arg0 + 0x60) &= ~0x20;
        *(f32 *)((u8 *)arg0 + 0x44) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0x48) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0x4C) = 0.0f;
        if (*(s16 *)((u8 *)arg0 + 0x64) > 0x20) {
            *(s16 *)((u8 *)arg0 + 0x64) = 0x20;
        }
    } else {
        scale = *(f32 *)((u8 *)arg0 + 0x14);
        *(f32 *)((u8 *)arg0 + 0x44) *= scale;
        *(f32 *)((u8 *)arg0 + 0x48) = -*(f32 *)((u8 *)arg0 + 0x48) * scale;
        *(f32 *)((u8 *)arg0 + 0x4C) *= scale;
        *(f32 *)((u8 *)arg0 + 0x50) *= scale;
        *(f32 *)((u8 *)arg0 + 0x54) *= scale;
        *(f32 *)((u8 *)arg0 + 0x58) *= scale;
    }
    return 1;
}
s32 func_150B378C(PipeExplodeActor *arg0) {
    s32 var_v1;
    PipeExplodeState *temp_v0 = arg0->state;

    var_v1 = arg0->unk1C << 4;
    if (var_v1 >= 0x100) {
        var_v1 = 0xFF;
    }
    if (var_v1 < temp_v0->unk1B) {
        temp_v0->unk1B = var_v1;
    }
    return 1;
}
typedef struct {
    s32 flags;
    s16 life;
    u8 kind, reserved7;
    s32 frame, rate;
    u8 colors[6], reserved16[2];
    s32 renderMode;
    u8 inactiveOptions[12];
} PipeExplodeParticle;

typedef struct {
    f32 position[3];
    s16 life, flags;
    s32 mode;
    u8 reserved14, capacity, reserved16[2];
    u8 inactiveOptions[4];
} PipeExplodeTrail;

typedef struct {
    f32 width, velocityX, velocityY, velocityZ, acceleration;
    u8 reserved14[4];
    u8 flags, texture, color, alpha;
    u8 inactiveFade[4];
} PipeExplodeMotion;

typedef struct {
    s32 words[7];
    u8 colorMode, alphaMode, reserved1E[2];
} PipeExplodeRender;

typedef struct { s16 kind[3]; } PipeExplodeKinds;

extern PipeExplodeKinds D_80088700;

typedef struct PipeExplodeEntry {
    f32 x, y, z;
    u8 padC[8];
} PipeExplodeEntry;

s32 func_150B37C8(PipeExplodeActor *arg0, s32 arg1, s32 arg2, s32 arg3,
                   f32 arg4, s32 arg5) {
    u8 *state;
    PipeExplodeEntry *points;
    PipeExplodeParticle particle;
    f32 size;
    PipeExplodeKinds kinds;

    state = (u8 *)arg0->state;
    points = *(PipeExplodeEntry **)((u8 *)arg0 + 0x94);
    kinds = D_80088700;
    state[0x20] = 4;
    size = func_150ADA68() * 50.0f + 50.0f;
    particle.kind = kinds.kind[func_150ADA20() % 3U];
    particle.frame = 0;
    particle.rate = 0;
    particle.flags = 0x11;
    particle.life = 0x96;
    particle.colors[0] = state[0x1B];
    particle.colors[1] = state[0x1A];
    particle.colors[2] = 0;
    particle.colors[3] = 0;
    particle.colors[4] = 0;
    particle.colors[5] = 0xFF;
    particle.renderMode = 0x30002;
    /* The disabled option flags leave these copied bytes unused. */
    func_1513C73C((s32)&particle, 1, 0, arg5, points[*(s8 *)((u8 *)arg0 + 0x2D)].x, arg4,
                  points[*(s8 *)((u8 *)arg0 + 0x2D)].z, size, size, func_150ADA20() & 0xFF,
                  (func_150ADA20() & 1) + (func_150ADA20() & 1), 0, ((u8 *)arg0)[0xC], ((u8 *)arg0)[1]);
    {
        PipeExplodeTrail trail;
        PipeExplodeMotion motion;
        PipeExplodeRender render;

        render.words[0] = 0;
        render.words[1] = 1;
        render.words[2] = 0x160600;
        render.words[3] = 3;
        render.words[4] = 0x10;
        render.words[5] = 0x80;
        render.words[6] = 0x20;
        render.colorMode = 0;
        render.alphaMode = 9;
        trail.mode = 1;
        trail.flags = 1;
        motion.texture = state[0x19];
        motion.color = state[0x1A];
        motion.flags = 8;
        motion.alpha = state[0x1B];
        trail.position[0] = points[*(s8 *)((u8 *)arg0 + 0x2D)].x;
        trail.position[1] = arg4;
        trail.position[2] = points[*(s8 *)((u8 *)arg0 + 0x2D)].z;
        trail.capacity = ((u8 *)arg0)[0x25];
        trail.life = 0x3C;
        motion.width = *(f32 *)state * 0.75f;
        motion.acceleration = *(f32 *)(state + 0x10);
        motion.velocityX = *(f32 *)(state + 4);
        motion.velocityY = func_150ADA68() * 15.0f + 15.0f;
        motion.velocityZ = *(f32 *)(state + 0xC);
        func_15147DA0(&trail, &motion, 0, 1, 7, 0, 0, 0, 0, 0, 0, &render, 0,
                      ((u8 *)arg0)[0xC], ((u8 *)arg0)[1]);
    }
    return 1;
}

/*
 * This unit's .data section, 0x80088700-0x80088706 plus end-of-object padding
 * to 0x80088710: the three particle kinds func_150B37C8 copies whole.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
PipeExplodeKinds D_80088700 = { { 15, 16, 17 } };
