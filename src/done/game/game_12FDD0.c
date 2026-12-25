#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_12FDD0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

typedef struct Game12FDD0Particle {
    s32 flags;
    s16 lifetime;
    u8 texture;
    u8 callbackSet;
    s32 frame;
    s32 frameSpeed;
    u8 alpha;
    u8 intensity;
    u8 red;
    u8 green;
    u8 blue;
    u8 colorAlpha;
    u8 field16;
    u8 field17;
    s32 field18;
    u8 pad1C[6];
    s16 fadeTime;
    s16 fadeRate;
    u8 pad26[2];
} Game12FDD0Particle;

s32 func_1510F8CC(s32);
void *func_1513C650(s32, u8, u8, s32, f32, f32, f32, f32, f32,
    u8, u8, s32, s32, s32, u8, s32);

void *func_15102920(f32 arg0, u8 alpha, s32 arg2, f32 *arg3, s16 lifetime, u8 arg5, u8 arg6, s32 arg7, u8 arg8, s32 group) {
    void *result;
    Game12FDD0Particle particle;
    s32 sp60;
    s32 sp5C;
    s32 temp_v0;

    particle.fadeTime = 0xA;
    particle.fadeRate = 0x19;
    temp_v0 = func_1510F8CC(arg7);
    particle.texture = 0x5C;
    switch (D_800BE9F0) {
    case LEVEL_W5_BANK:
        if (temp_v0 == 9) {
            return 0;
        }
        particle.texture = 0x85;
        arg0 *= 0.6f;
        break;
    case LEVEL_W2_MACHINEGUNNEST:
        if (temp_v0 == 2) {
            return 0;
        }
        break;
    }
    particle.callbackSet = 0;
    particle.flags = ((lifetime == -1) ? 0 : 1) | 0x100 | 0x200 | 0x400 | 0x1000 | 0x8000 | 0x20000;
    if (lifetime == -1) {
        particle.lifetime = 0x12C;
    } else {
        particle.lifetime = lifetime;
    }
    particle.frame = 0;
    particle.frameSpeed = 0;
    if (D_800BE9F0 == LEVEL_W5_BANK) {
        particle.alpha = (s32)alpha >> 1;
    } else {
        particle.alpha = alpha;
    }
    particle.intensity = 0xFF;
    particle.blue = 0;
    particle.green = 0;
    particle.red = 0;
    particle.colorAlpha = 0xFF;
    particle.field18 = (arg6 ? 2 : 1) + 0x3B0000;
    particle.field16 = 0;
    particle.field17 = 7;
    if (arg5 != 0) {
        sp60 = 3;
        sp5C = 0xFF;
    } else {
        sp60 = 0;
        sp5C = 0;
    }
    result = func_1513C650((s32)&particle, 0, 0, arg2, arg3[0], arg3[1],
        arg3[2], arg0, arg0, func_150ADA20() & 0xFF,
        (func_150ADA20() & 1) + ((func_150ADA20() & 1) * 2), sp60, sp5C, 0,
        arg8, group);
    return result;
}

typedef struct Game12FDD0Object {
    u8 pad0[0x3B];
    u8 kind;
} Game12FDD0Object;

typedef struct Game12FDD0Copy3 {
    s32 words[3];
} Game12FDD0Copy3;

typedef struct Game12FDD0Copy2 {
    s32 words[2];
} Game12FDD0Copy2;

typedef struct Game12FDD0Effect {
    u8 texture;
    u8 callbackSet;
    s16 modes;
    s16 lifetime;
    u8 pad6[2];
    s32 frame;
    s32 frameSpeed;
    u8 color[4];
    Game12FDD0Copy2 size;
    Game12FDD0Copy3 field1C;
    Game12FDD0Copy3 field28;
    f32 field34;
    f32 field38;
    f32 field3C;
    s32 flags;
    u8 alpha;
    u8 intensity;
    u8 field46;
    u8 field47;
    u8 pad48[4];
    u8 viewMask;
    u8 pad4D[3];
    s32 field50;
    s16 fadeTime;
    s16 fadeRate;
} Game12FDD0Effect;

void *func_10022EC0(void *, const void *, u32);
void *func_1513D2F0(s32, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void func_15103254(s32, s32, f32, s32, s32, u8, s32);

void *func_15102B38(Game12FDD0Object *actor, u8 arg1, Game12FDD0Copy3 *arg2,
    Game12FDD0Copy3 *arg3, Game12FDD0Copy2 *arg4, s16 lifetime, u8 alpha,
    f32 arg7, s32 arg8, u8 viewMask, s32 arg10, s16 part, u8 arg12,
    s32 group) {
    BeamEffect *result;
    Game12FDD0Effect effect;
    Game130240Link extra;

    if (actor == 0) {
        return 0;
    }
    extra.flags = 0;
    extra.points[0] = D_800A5480;
    extra.points[1] = D_800A5480;
    extra.unk_10 = arg1;
    extra.owner.actor = (struct127 *) actor;
    extra.part = part;
    extra.owner.actorKey = actor->kind;
    extra.matrixOffset = arg1 << 6;
    effect.texture = 0x5F;
    effect.callbackSet = 5;
    effect.modes = 0x2203;
    effect.lifetime = lifetime;
    effect.frame = 0;
    effect.frameSpeed = 0;
    effect.color[0] = 0xFF;
    effect.color[1] = 0xFF;
    effect.color[2] = 0xFF;
    effect.color[3] = 0xFF;
    effect.size = *arg4;
    effect.field1C = *arg2;
    effect.field28 = *arg3;
    effect.flags = 0x40CC0009;
    effect.field34 = 0.0f;
    effect.field38 = 0.0f;
    effect.field3C = 0.0f;
    effect.alpha = alpha;
    effect.intensity = 0xFF;
    effect.field46 = 0;
    effect.field47 = 7;
    effect.viewMask = viewMask;
    result = func_1513D2F0((s32)&effect, (s32)&D_800A4AA0, 0x29, 0, 0,
        0x16, ((func_150ADA20() & 1) ? 2 : 0) + 1, 0, 0,
        arg10 + 0x30, arg12, group);
    if (result != 0) {
        func_10022EC0((u8 *)(result + 1), &extra, 0x30);
    }
    func_15103254(lifetime, alpha, arg7, arg8, viewMask, arg12, group);
    return result;
}
