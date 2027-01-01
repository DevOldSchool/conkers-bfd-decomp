#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/cutscenes/cutscene_track_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct CutsceneEffectTransform {
    f32 x;
    f32 y;
    f32 z;
    f32 rotationX;
    f32 rotationY;
    f32 rotationZ;
    f32 scaleX;
    f32 scaleY;
} CutsceneEffectTransform;

typedef struct CutsceneTimerOwner {
    u8 unk_0[0x30];
    s32 effect;
} CutsceneTimerOwner;

typedef struct CutsceneAttachmentTimer {
    u8 unk_0[0x10];
    u32 flags;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s16 timer;
    u8 unk_22[2];
    CutsceneTimerOwner *owner;
    u8 keepOwnerLink;
} CutsceneAttachmentTimer;

void *cutscene_attachment_timer_create(s16 timer, s32 owner, u8 keepOwnerLink, s32 arg3, s32 arg4, u8 eventKey,
                                       s32 group) {
    CutsceneAttachmentTimer *effect;

    effect = effect_create(0x26, group, 0x2C, 1, eventKey, 1);
    if (effect == 0) {
        return 0;
    }
    effect->unk_18 = arg3;
    effect->unk_1C = arg4;
    effect->timer = timer;
    effect->keepOwnerLink = keepOwnerLink;
    effect->owner = (CutsceneTimerOwner *)owner;
    effect->flags = 1;
    effect->unk_14 = 0;
    return effect;
}
void cutscene_attachment_timer_update(CutsceneAttachmentTimer *effect) {
    CutsceneTimerOwner *owner;
    s32 expired;

    if (effect->flags & 1) {
        expired = 0;
        effect->timer = (s16)(effect->timer - gFrameTicks);
        if (effect->timer < 0) {
            expired = 1;
        }
        if (expired != 0) {
            if (effect->keepOwnerLink == 0) {
                owner = effect->owner;
                owner->effect = 0;
            }
            effect_destroy(effect);
        }
    }
}

void model_effect_emit(RandomModelBurst *, const void *, const void *, u32, f32, u8, u8, s32);

void cutscene_emit_model_burst(Vec3f *position, u16 modelId, f32 scale, u8 eventKey,
                   s32 group) {
    RandomModelBurst config;
    s32 model;
    f32 modelScale;

    config.countBase = 0xA;
    config.countRange = 7;
    config.position = *position;
    config.speedBase = 10.0f;
    config.speedRange = 8.0f;
    config.yawBase = 0;
    config.yawRange = 0xFF;
    config.pitchBase = -0x35;
    config.pitchRange = 0x18;
    config.lifeBase = 0x32;
    config.lifeRange = 0x14;
    modelScale = scale;
    config.gravityBase = -1.3240001f;
    config.gravityRange = 0.744f;
    config.sizeBase = 0.6f;
    config.sizeRange = 0.8f;
    config.spinRange = 26.182001f;
    model = modelId;
    model_effect_emit(&config, &model, &modelScale, 1, 0.0f, 0, eventKey,
                  group);
}
void *memcpy(void *, const void *, u32);
void *model_effect_create_with_params(ModelEffectParams *, s32, s32, s32, s32, u8, s32);

void cutscene_track_model_create(f32 *track, u16 modelId, s16 timer, u8 eventKey, s32 group) {
    ModelEffectParams params;
    f32 *transform;
    ModelEffect *result;

    transform = track;
    params.groundOffset = 1.0f;
    params.bounce = 1.0f;
    params.xzScale = track[6] * 0.1f;
    params.yScale = track[7] * 0.1f;
    params.rotation.x = track[3];
    params.rotation.y = track[4];
    params.rotation.z = track[5];
    params.scale.x = 1.0f;
    params.scale.y = 1.0f;
    params.scale.z = 1.0f;
    params.position.x = track[0];
    params.position.y = track[1];
    params.position.z = track[2];
    params.velocity = gVectorZero;
    params.rotationSpeed = gVectorZero;
    params.gravity = 0.0f;
    params.flags = 0x980;
    params.timer = timer;
    params.modelIndex = modelId;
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
    result = model_effect_create_with_params(&params, 3, 0xFF, 0, 4, eventKey, group);
    if (result != 0) {
        memcpy(result + 1, &transform, 4);
    }
}

s32 cutscene_track_model_update(void *effect) {
    f32 scale;
    CutsceneEffectTransform *track;

    scale = 0.1f;
    track = *(CutsceneEffectTransform **)((ModelEffect *)effect + 1);
    ((ModelEffect *)effect)->xzScale = (track->scaleX * scale);
    ((ModelEffect *)effect)->yScale = (track->scaleY * scale);
    ((ModelEffect *)effect)->rotation.x = track->rotationX;
    ((ModelEffect *)effect)->rotation.y = track->rotationY;
    ((ModelEffect *)effect)->rotation.z = track->rotationZ;
    ((ModelEffect *)effect)->position.x = track->x;
    ((ModelEffect *)effect)->position.y = track->y;
    ((ModelEffect *)effect)->position.z = track->z;
    return 1;
}
void *memcpy(void *, const void *, u32);
void *beam_effect_create_with_colors(BeamEffectParams *, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

void cutscene_track_beam_create(f32 *track, s32 texture, s16 timer, u8 eventKey, s32 group) {
    BeamEffectParams packet;
    f32 *transform;
    BeamEffect *result;

    transform = track;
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
    packet.width = track[6] * 10.0f;
    packet.height = track[7] * 10.0f;
    packet.position.x = track[0];
    packet.position.y = track[1];
    packet.position.z = track[2];
    packet.unk_28.x = track[3];
    packet.unk_28.y = track[4];
    packet.unk_28.z = track[5];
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
                          0x17, 0, 3, 0xFF, 4, eventKey, group);
    if (result != 0) {
        memcpy((u8 *)(result + 1), &transform, 4);
    }
}
s32 cutscene_track_beam_update(void *effect) {
    CutsceneEffectTransform *track;

    track = *(CutsceneEffectTransform **)((BeamEffect *)effect + 1);
    ((BeamEffect *)effect)->width = (track->scaleX * 10.0f);
    ((BeamEffect *)effect)->height = (track->scaleY * 10.0f);
    ((BeamEffect *)effect)->unk_40.x = track->rotationX;
    ((BeamEffect *)effect)->unk_40.y = track->rotationY;
    ((BeamEffect *)effect)->unk_40.z = track->rotationZ;
    ((BeamEffect *)effect)->position.x = track->x;
    ((BeamEffect *)effect)->position.y = track->y;
    ((BeamEffect *)effect)->position.z = track->z;
    return 1;
}
