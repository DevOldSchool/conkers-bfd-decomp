#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1CBE20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct Game1CBE20TrackEntry {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
} Game1CBE20TrackEntry;

typedef struct Game1CBE20Owner {
    u8 pad0[0x30];
    s32 effect;
} Game1CBE20Owner;

typedef struct Game1CBE20Effect {
    u8 pad0[0x10];
    u32 flags;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s16 timer;
    u8 pad22[2];
    Game1CBE20Owner *owner;
    u8 field_28;
} Game1CBE20Effect;

void *func_1519E970(s16 timer, s32 owner, u8 arg2, s32 arg3, s32 arg4, u8 arg5, s32 group) {
    Game1CBE20Effect *temp_v0;

    temp_v0 = effect_create(0x26, group, 0x2C, 1, arg5, 1);
    if (temp_v0 == 0) {
        return 0;
    }
    temp_v0->unk_18 = arg3;
    temp_v0->unk_1C = arg4;
    temp_v0->timer = timer;
    temp_v0->field_28 = arg2;
    temp_v0->owner = (Game1CBE20Owner *)owner;
    temp_v0->flags = 1;
    temp_v0->unk_14 = 0;
    return temp_v0;
}
void func_1519EA04(Game1CBE20Effect *arg0) {
    Game1CBE20Owner *owner;
    s32 expired;

    if (arg0->flags & 1) {
        expired = 0;
        arg0->timer = (s16)(arg0->timer - gFrameTicks);
        if (arg0->timer < 0) {
            expired = 1;
        }
        if (expired != 0) {
            if (arg0->field_28 == 0) {
                owner = arg0->owner;
                owner->effect = 0;
            }
            effect_destroy(arg0);
        }
    }
}

void model_effect_emit(RandomModelBurst *, const void *, const void *, u32, f32, u8, u8, s32);

void func_1519EA78(Vec3f *arg0, u16 arg1, f32 arg2, u8 arg3,
                   s32 group) {
    RandomModelBurst config;
    s32 local_arg1;
    f32 local_arg2;

    config.countBase = 0xA;
    config.countRange = 7;
    config.position = *arg0;
    config.speedBase = 10.0f;
    config.speedRange = 8.0f;
    config.yawBase = 0;
    config.yawRange = 0xFF;
    config.pitchBase = -0x35;
    config.pitchRange = 0x18;
    config.lifeBase = 0x32;
    config.lifeRange = 0x14;
    local_arg2 = arg2;
    config.gravityBase = -1.3240001f;
    config.gravityRange = 0.744f;
    config.sizeBase = 0.6f;
    config.sizeRange = 0.8f;
    config.spinRange = 26.182001f;
    local_arg1 = arg1;
    model_effect_emit(&config, &local_arg1, &local_arg2, 1, 0.0f, 0, arg3,
                  group);
}
void *memcpy(void *, const void *, u32);
void *model_effect_create_with_params(ModelEffectParams *, s32, s32, s32, s32, u8, s32);

void func_1519EB8C(f32 *arg0, u16 arg1, s16 arg2, u8 arg3, s32 group) {
    ModelEffectParams params;
    f32 *owner;
    ModelEffect *result;

    owner = arg0;
    params.groundOffset = 1.0f;
    params.bounce = 1.0f;
    params.xzScale = arg0[6] * 0.1f;
    params.yScale = arg0[7] * 0.1f;
    params.rotation.x = arg0[3];
    params.rotation.y = arg0[4];
    params.rotation.z = arg0[5];
    params.scale.x = 1.0f;
    params.scale.y = 1.0f;
    params.scale.z = 1.0f;
    params.position.x = arg0[0];
    params.position.y = arg0[1];
    params.position.z = arg0[2];
    params.velocity = gVectorZero;
    params.rotationSpeed = gVectorZero;
    params.gravity = 0.0f;
    params.flags = 0x980;
    params.timer = arg2;
    params.modelIndex = arg1;
    params.callbackSet = 0;
    params.visibility = 0;
    params.alpha = 0xFF;
    params.updateCallback = 0x15;
    params.updateCallback2 = 0;
    params.groundCallback = 0;
    params.secondListCallback = 0;
    params.wallCallback = 0;
    params.expiredCallback = 0;
    params.impactCallback = 0;
    params.matrixCallback = 2;
    params.lightMode = 0;
    params.actor = 0;
    params.actorKey = 0;
    params.fadeTime = 1;
    params.fadeRate = 0xFF;
    params.soundHandle = 0;
    result = model_effect_create_with_params(&params, 3, 0xFF, 0, 4, arg3, group);
    if (result != 0) {
        memcpy(result + 1, &owner, 4);
    }
}

s32 func_1519ED24(void *arg0) {
    f32 scale;
    Game1CBE20TrackEntry *temp_v1;

    scale = 0.1f;
    temp_v1 = *(Game1CBE20TrackEntry **)((ModelEffect *)arg0 + 1);
    ((ModelEffect *)arg0)->xzScale = (temp_v1->unk18 * scale);
    ((ModelEffect *)arg0)->yScale = (temp_v1->unk1C * scale);
    ((ModelEffect *)arg0)->rotation.x = temp_v1->unkC;
    ((ModelEffect *)arg0)->rotation.y = temp_v1->unk10;
    ((ModelEffect *)arg0)->rotation.z = temp_v1->unk14;
    ((ModelEffect *)arg0)->position.x = temp_v1->unk0;
    ((ModelEffect *)arg0)->position.y = temp_v1->unk4;
    ((ModelEffect *)arg0)->position.z = temp_v1->unk8;
    return 1;
}
void *memcpy(void *, const void *, u32);
void *beam_effect_create_with_colors(BeamEffectParams *, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

void func_1519ED84(f32 *arg0, s32 texture, s16 timer, u8 arg3, s32 group) {
    BeamEffectParams packet;
    f32 *owner;
    BeamEffect *result;

    owner = arg0;
    packet.texture = texture;
    packet.callbackSet = 0;
    packet.modes = 0x3B03;
    packet.timer = timer;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.red = 0xFF;
    packet.green = 0xFF;
    packet.blue = 0xFF;
    packet.colorAlpha = 0xFF;
    packet.width = arg0[6] * 10.0f;
    packet.height = arg0[7] * 10.0f;
    packet.position.x = arg0[0];
    packet.position.y = arg0[1];
    packet.position.z = arg0[2];
    packet.unk_28.x = arg0[3];
    packet.unk_28.y = arg0[4];
    packet.unk_28.z = arg0[5];
    packet.unk_34.x = 1.0f;
    packet.unk_34.y = 1.0f;
    packet.unk_34.z = 1.0f;
    packet.flags = 0x045C0081;
    packet.alpha = 0xFF;
    packet.intensity = 0xFF;
    packet.unk_46 = 0;
    packet.unk_47 = 7;
    packet.visibility = 0;
    packet.viewMask = 0xFF;
    packet.groundMaterial = 0;
    packet.fadeTime = 1;
    packet.fadeRate = 0xFF;
    result = beam_effect_create_with_colors(&packet, (s32)&gBeamDefaultColors, 0x27, 0, 0,
                          0x17, 0, 3, 0xFF, 4, arg3, group);
    if (result != 0) {
        memcpy((u8 *)(result + 1), &owner, 4);
    }
}
s32 func_1519EF04(void *arg0) {
    Game1CBE20TrackEntry *temp_v1;

    temp_v1 = *(Game1CBE20TrackEntry **)((BeamEffect *)arg0 + 1);
    ((BeamEffect *)arg0)->width = (temp_v1->unk18 * 10.0f);
    ((BeamEffect *)arg0)->height = (temp_v1->unk1C * 10.0f);
    ((BeamEffect *)arg0)->unk_40.x = temp_v1->unkC;
    ((BeamEffect *)arg0)->unk_40.y = temp_v1->unk10;
    ((BeamEffect *)arg0)->unk_40.z = temp_v1->unk14;
    ((BeamEffect *)arg0)->position.x = temp_v1->unk0;
    ((BeamEffect *)arg0)->position.y = temp_v1->unk4;
    ((BeamEffect *)arg0)->position.z = temp_v1->unk8;
    return 1;
}
