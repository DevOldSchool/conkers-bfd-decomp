#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/pulsing_model_2.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_reconciled_empty_stub_splits.md
 */

void *memcpy(void *, const void *, u32);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);
void level_load_header(s32);
void level_load_header_end(void);

void *pulsing_model_2_create(Vec3f *position, Vec3f *velocity,
                   f32 baseScale, Vec3f *rotation, Vec3f *rotationSpeed,
                   f32 gravity, s16 lifetime, u8 alpha, s32 arg8, f32 bounce,
                   u8 fadeShift, u8 enableGroundCallback, u8 eventKey, s32 group) {
    ModelEffect *result;
    ModelEffectParams spawn;
    f32 extra[2];
    s32 step;

    extra[1] = baseScale;
    extra[0] = 0.0f;
    spawn.yScale = baseScale;
    spawn.xzScale = baseScale;
    spawn.groundOffset = 24.7f * baseScale;
    spawn.bounce = bounce;
    spawn.rotation = *rotation;
    spawn.scale.x = 1.0f;
    spawn.scale.y = 1.0f;
    spawn.scale.z = 1.0f;
    spawn.position = *position;
    spawn.flags = 0xB908;
    spawn.gravity = gravity;
    if (lifetime == -1) {
        spawn.timer = 300;
        step = 0x100 >> fadeShift;
    } else {
        step = 0x100 >> fadeShift;
        spawn.timer = lifetime + step;
        spawn.flags = 0xB988;
    }
    if (velocity != 0) {
        spawn.velocity = *velocity;
        spawn.flags |= 0x20;
    } else {
        spawn.velocity.x = 0.0f;
        spawn.velocity.y = 0.0f;
        spawn.velocity.z = 0.0f;
    }
    {
        u32 checksum = 0;
        u32 cursor = (u32)level_load_header;
        u32 end = (u32)level_load_header_end;

        if (cursor < end) {
            do {
                checksum += *(u32 *)cursor;
                cursor += 4;
                checksum <<= 1;
            } while (cursor < end);
        }
        if (checksum != 0x80D2D760U) {
            gSaveSlotPlaying = -1;
        }
    }
    if (rotationSpeed != 0) {
        spawn.rotationSpeed = *rotationSpeed;
        spawn.flags |= 0x40;
    } else {
        spawn.rotationSpeed.x = 0.0f;
        spawn.rotationSpeed.y = 0.0f;
        spawn.rotationSpeed.z = 0.0f;
    }
    if (enableGroundCallback != 0) {
        spawn.flags |= 1;
    }
    spawn.modelIndex = 2;
    spawn.alpha = alpha;
    spawn.callbackSet = 0;
    spawn.visibility = 0;
    spawn.updateCallback = 5;
    spawn.updateCallback2 = 0;
    spawn.groundCallback = 6;
    spawn.secondListCallback = 0;
    spawn.wallCallback = 0;
    spawn.expiredCallback = 2;
    spawn.impactCallback = 0;
    spawn.matrixCallback = 2;
    spawn.lightMode = 0;
    spawn.actor = 0;
    spawn.actorKey = 0;
    spawn.fadeTime = step;
    spawn.fadeRate = 0xFF / step;
    result = model_effect_create(&spawn, 3, 0xFF, 8, eventKey, group);
    if (result != 0) {
        memcpy((u8 *)(result + 1), extra, sizeof(extra));
    }
    return result;
}

void pulsing_model_2_noop(void) {

}
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
f32 sinf(f32);
s8 model_effect_move_and_test_ground(void *);

typedef struct ModelPulse { f32 phase; f32 baseScale; } ModelPulse;
typedef struct PulsingModel { u8 unk_0[0x18]; f32 xzScale; f32 yScale; u8 unk_20[0x18]; f32 x; f32 y; f32 z; u8 unk_44[0x170-0x44]; ModelPulse pulse; } PulsingModel;
void pulsing_model_2_update(PulsingModel *model) {
    f32 value;
    ModelPulse *values = &model->pulse;
    values->phase += 1.0020001f * gFrameTimeStep;
    if (values->phase > 29.9f) {
        values->phase = 0.0f;
        sound_play(0x502, 0x5DC0U, 0, 0, -1, (s32)model->x, (s32)model->y, (s32)model->z, 0x64, 0x1F4);
    }
    if (values->phase < 12.566371f) {
        f32 t = sinf(values->phase);
        value = values->baseScale + (t * (0.05f * values->baseScale));
        model->yScale = value;
        model->xzScale = value;
    } else {
        value = values->baseScale;
        model->yScale = value;
        model->xzScale = value;
    }
    model_effect_move_and_test_ground(model);
}
/* Call context: sound_stop: unique active project prototype */
void sound_stop(s32, void *);

void pulsing_model_2_stop_sound(ModelEffect *model) {
    s32 soundHandle;

    soundHandle = model->soundHandle;
    if (soundHandle != 0) {
        sound_stop(soundHandle & 0xFFFF, model);
        model->soundHandle = 0;
    }
}
