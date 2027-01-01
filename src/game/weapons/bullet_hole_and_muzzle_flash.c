#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/weapons/bullet_hole_and_muzzle_flash.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

s32 material_get_kind(s32);
void *quad_effect_create_on_triangle_with_lights(QuadEffectParams *, u8, u8, s32, f32, f32, f32, f32, f32,
    u8, u8, s32, s32, s32, u8, s32);

void *bullet_hole_create(f32 arg0, u8 alpha, s32 arg2, f32 *arg3, s16 lifetime, u8 arg5, u8 arg6, s32 arg7, u8 arg8, s32 group) {
    void *result;
    QuadEffectParams particle;
    s32 sp60;
    s32 sp5C;
    s32 temp_v0;

    particle.fadeTime = 0xA;
    particle.fadeRate = 0x19;
    temp_v0 = material_get_kind(arg7);
    particle.texture = 0x5C;
    switch (gLevel) {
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
        particle.timer = 0x12C;
    } else {
        particle.timer = lifetime;
    }
    particle.frame = 0;
    particle.frameSpeed = 0;
    if (gLevel == LEVEL_W5_BANK) {
        particle.alpha = (s32)alpha >> 1;
    } else {
        particle.alpha = alpha;
    }
    particle.intensity = 0xFF;
    particle.blue = 0;
    particle.green = 0;
    particle.red = 0;
    particle.colorAlpha = 0xFF;
    particle.unk_18 = (arg6 ? 2 : 1) + 0x3B0000;
    particle.unk_16 = 0;
    particle.unk_17 = 7;
    if (arg5 != 0) {
        sp60 = 3;
        sp5C = 0xFF;
    } else {
        sp60 = 0;
        sp5C = 0;
    }
    result = quad_effect_create_on_triangle_with_lights(&particle, 0, 0, arg2, arg3[0], arg3[1],
        arg3[2], arg0, arg0, random_u32() & 0xFF,
        (random_u32() & 1) + ((random_u32() & 1) * 2), sp60, sp5C, 0,
        arg8, group);
    return result;
}

typedef struct MuzzleFlashActor {
    u8 unk_0[0x3B];
    u8 actorKey;
} MuzzleFlashActor;

typedef struct MuzzleFlashPoint {
    s32 words[3];
} MuzzleFlashPoint;

typedef struct MuzzleFlashSize {
    s32 words[2];
} MuzzleFlashSize;

typedef struct MuzzleFlashBeamParams {
    u8 texture;
    u8 callbackSet;
    s16 modes;
    s16 timer;
    u8 unk_6[2];
    s32 frame;
    s32 frameSpeed;
    u8 color[4];
    MuzzleFlashSize size;
    MuzzleFlashPoint start;
    MuzzleFlashPoint end;
    f32 unk_34;
    f32 unk_38;
    f32 unk_3C;
    s32 flags;
    u8 alpha;
    u8 intensity;
    u8 unk_46;
    u8 unk_47;
    u8 unk_48[4];
    u8 viewMask;
    u8 unk_4D[3];
    s32 unk_50;
    s16 fadeTime;
    s16 fadeRate;
} MuzzleFlashBeamParams;

void *memcpy(void *, const void *, u32);
void *beam_effect_create_with_colors(BeamEffectParams *, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void muzzle_flash_sprite_create(s32, s32, f32, s32, s32, u8, s32);

void *muzzle_flash_create(MuzzleFlashActor *actor, u8 joint, MuzzleFlashPoint *start,
    MuzzleFlashPoint *end, MuzzleFlashSize *size, s16 lifetime, u8 alpha,
    f32 halfSize, s32 spritePosition, u8 viewMask, s32 extraSize, s16 part, u8 eventKey,
    s32 group) {
    BeamEffect *result;
    MuzzleFlashBeamParams effect;
    MuzzleFlashLink extra;

    if (actor == 0) {
        return 0;
    }
    extra.flags = 0;
    extra.points[0] = gVectorZero;
    extra.points[1] = gVectorZero;
    extra.joint = joint;
    extra.owner.actor = (Actor *) actor;
    extra.part = part;
    extra.owner.actorKey = actor->actorKey;
    extra.matrixOffset = joint << 6;
    effect.texture = 0x5F;
    effect.callbackSet = 5;
    effect.modes = 0x2203;
    effect.timer = lifetime;
    effect.frame = 0;
    effect.frameSpeed = 0;
    effect.color[0] = 0xFF;
    effect.color[1] = 0xFF;
    effect.color[2] = 0xFF;
    effect.color[3] = 0xFF;
    effect.size = *size;
    effect.start = *start;
    effect.end = *end;
    effect.flags = 0x40CC0009;
    effect.unk_34 = 0.0f;
    effect.unk_38 = 0.0f;
    effect.unk_3C = 0.0f;
    effect.alpha = alpha;
    effect.intensity = 0xFF;
    effect.unk_46 = 0;
    effect.unk_47 = 7;
    effect.viewMask = viewMask;
    result = beam_effect_create_with_colors((BeamEffectParams *)&effect, (s32)&gBeamDefaultColors, 0x29, 0, 0,
        0x16, ((random_u32() & 1) ? 2 : 0) + 1, 0, 0,
        extraSize + 0x30, eventKey, group);
    if (result != 0) {
        memcpy((u8 *)(result + 1), &extra, 0x30);
    }
    muzzle_flash_sprite_create(lifetime, alpha, halfSize, spritePosition, viewMask, eventKey, group);
    return result;
}
