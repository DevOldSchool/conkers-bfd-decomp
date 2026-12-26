#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_39750.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 */

void func_1500C2A0(void) {
    s32 i;

    for (i = 0; i < 233; i++) {
        D_800DC468[i] = 0;
    }
    D_800DC460 = 0;
    D_800DC464 = 0;
    D_800DC63C = 0;
}
typedef struct {
    f32 scale[10];
    Vec3f position;
    f32 motion[7];
    u32 flags;
    s16 life;
    u16 resource;
    u8 mode, pad59[3];
    void *surface;
    u8 values[12];
    s32 word6C;
    u8 byte70, pad71;
    s16 half72, half74;
    u8 pad76[6];
} Game39750Particle;

u32 osGetCount(void);
void func_15008340(void *, f32 *, f32 *, f32 *, f32 *);
void func_1510F800(s32);
void *func_1510FD20(s32, s32);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void func_1500C2F0(void *arg0, f32 arg1) {
    f32 count;
    f32 range;
    Game39750Particle particle;
    f32 high;
    f32 low;
    f32 y;

    count = func_1514462C(arg0) * arg1 * 2e-06f;
    if (count > 1.0f) {
        particle.scale[0] = 1.0f;
        particle.scale[1] = 1.0f;
        particle.scale[7] = 1.0f;
        particle.scale[8] = 1.0f;
        particle.scale[9] = 1.0f;
        particle.flags = 0x5D40;
        particle.life = 300;
        particle.mode = 0;
        particle.values[0] = 0xFF;
        particle.values[1] = 0xE;
        particle.values[2] = 0;
        particle.values[3] = 0;
        particle.values[4] = 0;
        particle.values[5] = 0;
        particle.values[6] = 0;
        particle.values[7] = 0;
        particle.values[8] = 2;
        particle.values[10] = 0;
        particle.word6C = 0;
        particle.byte70 = 0;
        particle.half72 = 1;
        particle.half74 = 0xFF;
        particle.motion[4] = 0.0f;
        do {
            const u16 resources[9] = { 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4E, 0x4F, 0x50, 0x51 };
            u32 ticks;

            func_15008340(arg0, &particle.position.x, &particle.position.z, &high, &low);
            range = high - low;
            ticks = osGetCount();
            y = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * (range * 0.5f) + (low + range * 0.25f);
            particle.motion[1] = y;
            {
                f32 above = fabsf(y - high);
                f32 below;
                f32 dist;

                particle.position.y = y;
                below = fabsf(y - low);
                dist = (below < above) ? below : above;
                ticks = osGetCount();
                particle.motion[6] = ((f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 0.75f + 0.25f) * dist;
            }
            ticks = osGetCount();
            particle.motion[0] = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 2.0f * 3.1415927f;
            ticks = osGetCount();
            particle.motion[2] = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 0.013f + 0.0050000004f;
            ticks = osGetCount();
            particle.scale[4] = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 360.0f;
            ticks = osGetCount();
            particle.scale[5] = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 360.0f;
            ticks = osGetCount();
            particle.scale[6] = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 360.0f;
            ticks = osGetCount();
            particle.motion[3] = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 1.6f;
            ticks = osGetCount();
            particle.motion[5] = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 1.6f;
            ticks = osGetCount();
            particle.resource = resources[(func_150ADA20() * ticks) % 9];
            if (particle.resource == 0x4B || particle.resource == 0x48 || particle.resource == 0x4E ||
                particle.resource == 0x4F || particle.resource == 0x50 || particle.resource == 0x51) {
                ticks = osGetCount();
                particle.scale[3] = particle.scale[2] = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 0.25f + 0.5f;
            } else {
                ticks = osGetCount();
                particle.scale[3] = particle.scale[2] = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 0.25f + 1.0f;
            }
            func_1510F800(0);
            particle.surface = func_1510FD20((s32)particle.position.x, (s32)particle.position.z);
            func_15132A4C(&particle, 3, 0xFF, 0, 0xFF, 1);
            count -= 1.0f;
        } while (count > 1.0f);
    }
}

typedef struct Game39750Effect {
    u8 texture;
    u8 callbackSet;
    s16 modes;
    s16 lifetime;
    u8 pad6[2];
    s32 frame;
    s32 frameSpeed;
    u8 color[4];
    f32 width;
    f32 height;
    f32 pos[3];
    f32 rot[3];
    f32 field34[3];
    s32 flags;
    u8 alpha;
    u8 intensity;
    u8 field46;
    u8 field47;
    void *visibility;
    u8 pad4C[0xC];
} Game39750Effect;

void *func_10022EC0(void *, const void *, u32);
void *func_1513D2F0(void *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

#define RANDF() ((f32)((osGetCount() * func_150ADA20()) & 0xFFFF) * inv)

typedef struct Game39750Spark {
    s32 geometrySet;
    s32 geometryClear;
    s16 modes;
    s16 life;
    s32 frame;
    s32 frameSpeed;
    u8 bytes14[4];
    u8 bytes18[3];
    u8 alpha;
    u8 intensity;
    u8 texture;
    s16 fadeTime;
    s16 fadeRate;
    s16 half22;
    f32 scale;
    f32 halfWidth;
    f32 halfHeight;
    Vec3f position;
    Vec3f offset;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    f32 gravity;
    u32 flags;
    void *visibility;
    s8 bytes60[6];
    u8 pad66[0xA];
} Game39750Spark;

typedef struct Game39750SparkExtra {
    f32 size;
    u8 bytes4[4];
    f32 rangeX;
    f32 rangeZ;
    f32 scaleX;
    f32 scaleZ;
    f32 unused;
} Game39750SparkExtra;

void func_1500C8D0(struct178 *arg0, f32 arg1) {
    f32 count;
    f32 inv;

    count = func_1514462C(arg0) * arg1 * 2e-06f;
    if (count > 1.0f) {
        Game39750Spark packet;
        Game39750SparkExtra extra;
        f32 size;
        f32 top;
        f32 bottom;

        packet.modes = 0x4403;
        packet.geometrySet = 0x200005;
        packet.bytes14[3] = 0xFF;
        packet.geometryClear = 0;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.bytes14[0] = 0;
        packet.bytes14[1] = 0;
        packet.bytes14[2] = 0;
        packet.bytes18[0] = 0;
        packet.bytes18[1] = 0;
        packet.bytes18[2] = 0;
        packet.intensity = 0xFF;
        packet.offset.x = 0.0f;
        packet.offset.y = 0.0f;
        packet.offset.z = 0.0f;
        packet.half22 = 1;
        packet.scale = 1.0f;
        packet.life = 300;
        packet.fadeTime = 1;
        packet.fadeRate = 0xFF;
        packet.bytes60[0] = 6;
        packet.bytes60[1] = 8;
        packet.bytes60[2] = 0x17;
        packet.bytes60[3] = -1;
        packet.bytes60[4] = -1;
        packet.bytes60[5] = 0;
        extra.bytes4[0] = 0;
        extra.bytes4[1] = 0;
        extra.scaleX = 1.0f;
        extra.scaleZ = 1.0f;
        inv = 0.000015259022f;
        do {
            SpriteEffect *result;
            f32 y;

            {
                f32 above;
                f32 below;
                f32 dist;

                {
                    f32 range;
                    u32 bit40;

                    size = RANDF() * 350.0f + 50.0f;
                    if (func_150ADA20() & 1) {
                        packet.texture = 0x58;
                        packet.halfHeight = size;
                        packet.halfWidth = size;
                        extra.size = size;
                    } else {
                        packet.texture = 0x40;
                        packet.halfHeight = size * 0.7f;
                        packet.halfWidth = size * 0.7f;
                        extra.size = size * 0.7f;
                    }
                    packet.alpha = (osGetCount() * func_150ADA20()) % 101 + 50;
                    extra.bytes4[2] = ((osGetCount() * func_150ADA20()) & 3) + 2;
                    extra.bytes4[3] = ((osGetCount() * func_150ADA20()) & 3) + 2;
                    extra.rangeX = (RANDF() * 0.25f + 0.2f) * extra.size;
                    extra.rangeZ = (RANDF() * 0.25f + 0.2f) * extra.size;
                    bit40 = (func_150ADA20() & 1) ? 0x40 : 0;
                    packet.flags = bit40 | ((func_150ADA20() & 1) ? 0x80 : 0) | 0x4000 | 0x8000 | 0x10000 | 0x20000;
                    func_15008340(arg0, &packet.position.x, &packet.position.z, &top, &bottom);
                    range = top - bottom;
                    y = RANDF() * (range * 0.5f) + (bottom + range * 0.25f);
                    packet.velocityY = y;
                }
                above = fabsf(y - top);
                packet.position.y = y;
                below = fabsf(y - bottom);
                dist = (below < above) ? below : above;
                packet.gravity = (RANDF() * 0.75f + 0.25f) * dist;
            }
            packet.velocityX = 2.0f * RANDF() * 3.1415927f;
            packet.velocityZ = RANDF() * 0.013f + 0.0050000004f;
            func_1510F800(0);
            packet.visibility = func_1510FD20((s32)packet.position.x, (s32)packet.position.z);
            result = func_15130280(&packet, 2, NULL, 0x1C, 0xFF, 1);
            if (result != NULL) {
                func_10022EC0(result + 1, &extra, 0x1C);
            }
            count -= 1.0f;
        } while (count > 1.0f);
    }
}

void func_1500CE4C(struct178 *arg0, f32 arg1) {
    f32 count;
    f32 inv;

    count = func_1514462C(arg0) * arg1 * 0.0000002f;
    if (count > 1.0f) {
        Game39750Effect effect;
        f32 extra[7];
        f32 top;
        f32 bottom;

        effect.texture = 0x57;
        effect.callbackSet = 0;
        effect.modes = 0x3B03;
        effect.lifetime = 0x12C;
        effect.frame = 0;
        effect.frameSpeed = 0;
        effect.color[3] = 0xFF;
        effect.field34[0] = 0.0f;
        effect.field34[1] = 0.0f;
        effect.field34[2] = 0.0f;
        effect.flags = 0x037C0000;
        effect.intensity = 0xFF;
        effect.field46 = 0;
        effect.field47 = 6;
        extra[5] = 0.0f;
        effect.color[0] = 0xFF;
        effect.color[1] = 0xFF;
        effect.color[2] = 0xFF;
        inv = 0.000015259022f;
        do {
            BeamEffect *result;

            effect.width = effect.height = RANDF() * 12.0f + 10.0f;
            func_15008340(arg0, &effect.pos[0], &effect.pos[2], &top, &bottom);
            {
                f32 range;

                range = top - bottom;
                effect.pos[1] = RANDF() * (range * 0.5f) + (bottom + range * 0.25f);
                extra[0] = effect.pos[1];
            }
            {
                f32 above;
                f32 below;
                f32 dist;

                above = fabsf(effect.pos[1] - top);
                below = fabsf(effect.pos[1] - bottom);
                dist = (below < above) ? below : above;
                extra[1] = (RANDF() * 0.75f + 0.25f) * dist;
            }
            extra[2] = 2.0f * RANDF() * 3.1415927f;
            extra[3] = RANDF() * 0.013f + 0.0050000004f;
            extra[4] = RANDF();
            extra[6] = RANDF();
            effect.rot[0] = RANDF() * 360.0f;
            effect.rot[1] = RANDF() * 360.0f;
            effect.rot[2] = RANDF() * 360.0f;
            effect.alpha = (osGetCount() * func_150ADA20()) % 156 + 100;
            func_1510F800(0);
            effect.visibility = func_1510FD20(effect.pos[0], effect.pos[2]);
            result = func_1513D2F0(&effect, D_800A4AA0, 0x23, 0, 0, 0x1E, 0, 3, 0xFF, 0x1C, 0xFF, 1);
            if (result != NULL) {
                func_10022EC0((u8 *)(result + 1), extra, 0x1C);
            }
            count -= 1.0f;
        } while (count > 1.0f);
    }
}

void func_1500D3AC(void *arg0, f32 arg1) {
    f32 count;
    f32 range;
    Game39750Particle particle;
    f32 high;
    f32 low;
    f32 y;
    u32 ticks;

    count = func_1514462C(arg0) * arg1 * 2e-07f;
    if (count > 1.0f) {
        particle.scale[0] = 1.0f;
        particle.scale[1] = 1.0f;
        particle.scale[7] = 1.0f;
        particle.scale[8] = 1.0f;
        particle.scale[9] = 1.0f;
        particle.flags = 0x4D40;
        particle.life = 300;
        particle.mode = 0;
        particle.values[0] = 0xFF;
        particle.values[1] = 0xE;
        particle.values[2] = 0;
        particle.values[3] = 0;
        particle.values[4] = 0;
        particle.values[5] = 0;
        particle.values[6] = 0;
        particle.values[7] = 0;
        particle.values[8] = 2;
        particle.values[10] = 0;
        particle.word6C = 0;
        particle.byte70 = 0;
        particle.half72 = 1;
        particle.half74 = 0xFF;
        particle.resource = 0x53;
        particle.motion[4] = 0.0f;
        do {
            func_15008340(arg0, &particle.position.x, &particle.position.z, &high, &low);
            range = high - low;
            ticks = osGetCount();
            y = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * (range * 0.5f) + (low + range * 0.25f);
            particle.motion[1] = y;
            {
                f32 above = fabsf(y - high);
                f32 below;
                f32 dist;

                particle.position.y = y;
                below = fabsf(y - low);
                dist = (below < above) ? below : above;
                ticks = osGetCount();
                particle.motion[6] = ((f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 0.75f + 0.25f) * dist;
            }
            ticks = osGetCount();
            particle.motion[0] = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 2.0f * 3.1415927f;
            ticks = osGetCount();
            particle.motion[2] = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 0.013f + 0.0050000004f;
            ticks = osGetCount();
            particle.scale[4] = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 360.0f;
            ticks = osGetCount();
            particle.scale[5] = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 360.0f;
            ticks = osGetCount();
            particle.scale[6] = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 360.0f;
            ticks = osGetCount();
            particle.motion[3] = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 1.6f;
            ticks = osGetCount();
            particle.motion[5] = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 1.6f;
            ticks = osGetCount();
            particle.scale[3] = particle.scale[2] = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 0.25f + 1.0f;
            func_1510F800(0);
            particle.surface = func_1510FD20((s32)particle.position.x, (s32)particle.position.z);
            func_15132A4C(&particle, 3, 0xFF, 0, 0xFF, 1);
            count -= 1.0f;
        } while (count > 1.0f);
    }
}
void func_1500D8C8(void *arg0, f32 arg1) {
    f32 count;
    f32 range;
    Game39750Particle particle;
    f32 high;
    f32 low;
    f32 y;

    count = func_1514462C(arg0) * arg1 * 2e-06f;
    if (count > 1.0f) {
        particle.scale[0] = 1.0f;
        particle.scale[1] = 1.0f;
        particle.scale[7] = 1.0f;
        particle.scale[8] = 1.0f;
        particle.scale[9] = 1.0f;
        particle.flags = 0x4D40;
        particle.life = 300;
        particle.mode = 0;
        particle.values[0] = 0xFF;
        particle.values[1] = 0xE;
        particle.values[2] = 0;
        particle.values[3] = 0;
        particle.values[4] = 0;
        particle.values[5] = 0;
        particle.values[6] = 0;
        particle.values[7] = 0;
        particle.values[8] = 2;
        particle.values[10] = 0;
        particle.word6C = 0;
        particle.byte70 = 0;
        particle.half72 = 1;
        particle.half74 = 0xFF;
        particle.motion[4] = 0.0f;
        do {
            const u16 resources[14] = { 0x76, 0x77, 0x78, 0x79, 0x53, 0x3E, 0x3D, 0x39, 0x02, 0x03, 0x4E, 0x4F, 0x50, 0x51 };
            u32 ticks;

            func_15008340(arg0, &particle.position.x, &particle.position.z, &high, &low);
            range = high - low;
            ticks = osGetCount();
            y = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * (range * 0.5f) + (low + range * 0.25f);
            particle.motion[1] = y;
            {
                f32 above = fabsf(y - high);
                f32 below;
                f32 dist;

                particle.position.y = y;
                below = fabsf(y - low);
                dist = (below < above) ? below : above;
                ticks = osGetCount();
                particle.motion[6] = ((f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 0.75f + 0.25f) * dist;
            }
            ticks = osGetCount();
            particle.motion[0] = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 2.0f * 3.1415927f;
            ticks = osGetCount();
            particle.motion[2] = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 0.013f + 0.0050000004f;
            ticks = osGetCount();
            particle.scale[4] = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 360.0f;
            ticks = osGetCount();
            particle.scale[5] = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 360.0f;
            ticks = osGetCount();
            particle.scale[6] = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 360.0f;
            ticks = osGetCount();
            particle.motion[3] = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 1.6f;
            ticks = osGetCount();
            particle.motion[5] = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 1.6f;
            ticks = osGetCount();
            particle.resource = resources[(func_150ADA20() * ticks) % 14];
            ticks = osGetCount();
            particle.scale[3] = (f32)((func_150ADA20() * ticks) & 0xFFFF) * 1.5259022e-05f * 0.25f + 0.5f;
            particle.scale[2] = particle.scale[3];
            if (particle.resource == 0x39) {
                particle.scale[2] *= 0.35f;
                particle.scale[3] *= 0.35f;
            }
            func_1510F800(0);
            particle.surface = func_1510FD20((s32)particle.position.x, (s32)particle.position.z);
            func_15132A4C(&particle, 3, 0xFF, 0, 0xFF, 1);
            count -= 1.0f;
        } while (count > 1.0f);
    }
}
#define RANDF_LIT() ((f32)((osGetCount() * func_150ADA20()) & 0xFFFF) * 1.5259022e-05f)

void func_1500DE88(struct178 *arg0, f32 arg1) {
    f32 count;
    f32 y;

    count = func_1514462C(arg0) * arg1 * 2e-06f;
    if (count > 1.0f) {
        Game39750Spark packet;
        Game39750SparkExtra extra;
        f32 size;
        f32 top;
        f32 bottom;

        packet.modes = 0x5103;
        packet.geometrySet = 0x200005;
        packet.bytes14[3] = 0xFF;
        packet.intensity = 0xFF;
        packet.geometryClear = 0;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.bytes14[1] = 0;
        packet.bytes14[2] = 0;
        packet.bytes18[1] = 0;
        packet.bytes18[2] = 0;
        packet.offset.x = 0.0f;
        packet.offset.y = 0.0f;
        packet.offset.z = 0.0f;
        packet.half22 = 1;
        packet.scale = 1.0f;
        packet.life = 300;
        packet.fadeTime = 1;
        packet.fadeRate = 0xFF;
        packet.bytes60[0] = 8;
        packet.bytes60[1] = 6;
        packet.bytes60[2] = 0x17;
        packet.bytes60[3] = -1;
        packet.bytes60[4] = -1;
        packet.bytes60[5] = 0;
        extra.bytes4[0] = 0;
        extra.bytes4[1] = 0;
        extra.scaleX = 1.0f;
        extra.scaleZ = 1.0f;
        packet.texture = 0x6C;
        do {
            SpriteEffect *result;

            {
                f32 above;
                f32 below;
                f32 dist;

                {
                    f32 range;
                    u32 bit40;

                    size = RANDF_LIT() * 600.0f + 200.0f;
                    packet.halfHeight = size;
                    packet.halfWidth = size;
                    extra.size = size;
                    packet.alpha = (osGetCount() * func_150ADA20()) % 71 + 50;
                    extra.bytes4[2] = (osGetCount() * func_150ADA20()) % 3;
                    extra.bytes4[3] = (osGetCount() * func_150ADA20()) % 3;
                    extra.rangeX = (RANDF_LIT() * 0.15f + 0.3f) * extra.size;
                    extra.rangeZ = (RANDF_LIT() * 0.15f + 0.3f) * extra.size;
                    bit40 = (func_150ADA20() & 1) ? 0x40 : 0;
                    packet.flags = bit40 | ((func_150ADA20() & 1) ? 0x80 : 0) | 0x4000 | 0x8000 | 0x20000 | 0x800000;
                    packet.bytes18[0] = (osGetCount() * func_150ADA20()) % 56 + 80;
                    packet.bytes14[0] = (osGetCount() * func_150ADA20()) % 46 + 180;
                    func_15008340(arg0, &packet.position.x, &packet.position.z, &top, &bottom);
                    range = top - bottom;
                    y = RANDF_LIT() * (range * 0.5f) + (bottom + range * 0.25f);
                    packet.velocityY = y;
                }
                above = fabsf(y - top);
                packet.position.y = y;
                below = fabsf(y - bottom);
                dist = (below < above) ? below : above;
                packet.gravity = (RANDF_LIT() * 0.75f + 0.25f) * dist;
            }
            packet.velocityX = 2.0f * RANDF_LIT() * 3.1415927f;
            packet.velocityZ = RANDF_LIT() * 0.010000001f + 0.002f;
            func_1510F800(0);
            packet.visibility = func_1510FD20((s32)packet.position.x, (s32)packet.position.z);
            result = func_15130280(&packet, 2, NULL, 0x1C, 0xFF, 1);
            if (result != NULL) {
                func_10022EC0(result + 1, &extra, 0x1C);
            }
            count -= 1.0f;
        } while (count > 1.0f);
    }
}
