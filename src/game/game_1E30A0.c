#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1E30A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_reconciled_empty_stub_splits.md
 */

void *memcpy(void *, const void *, u32);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);
void level_load_header(s32);
void level_load_header_end(void);

void *pulsing_model_2_create(Vec3f *arg0, Vec3f *arg1,
                   f32 arg2, Vec3f *arg3, Vec3f *arg4,
                   f32 gravity, s16 arg6, u8 alpha, s32 arg8, f32 arg9,
                   u8 arg10, u8 arg11, u8 arg12, s32 group) {
    ModelEffect *result;
    ModelEffectParams spawn;
    f32 extra[2];
    s32 step;

    extra[1] = arg2;
    extra[0] = 0.0f;
    spawn.yScale = arg2;
    spawn.xzScale = arg2;
    spawn.groundOffset = 24.7f * arg2;
    spawn.bounce = arg9;
    spawn.rotation = *arg3;
    spawn.scale.x = 1.0f;
    spawn.scale.y = 1.0f;
    spawn.scale.z = 1.0f;
    spawn.position = *arg0;
    spawn.flags = 0xB908;
    spawn.gravity = gravity;
    if (arg6 == -1) {
        spawn.timer = 300;
        step = 0x100 >> arg10;
    } else {
        step = 0x100 >> arg10;
        spawn.timer = arg6 + step;
        spawn.flags = 0xB988;
    }
    if (arg1 != 0) {
        spawn.velocity = *arg1;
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
    if (arg4 != 0) {
        spawn.rotationSpeed = *arg4;
        spawn.flags |= 0x40;
    } else {
        spawn.rotationSpeed.x = 0.0f;
        spawn.rotationSpeed.y = 0.0f;
        spawn.rotationSpeed.z = 0.0f;
    }
    if (arg11 != 0) {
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
    result = model_effect_create(&spawn, 3, 0xFF, 8, arg12, group);
    if (result != 0) {
        memcpy((u8 *)(result + 1), extra, sizeof(extra));
    }
    return result;
}

void func_151B5E8C(void) {

}
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
f32 sinf(f32);
s8 model_effect_move_and_test_ground(void *);

typedef struct Game1E30A0Wobble { f32 a; f32 b; } Game1E30A0Wobble;
typedef struct Game1E30A0Actor { u8 pad0[0x18]; f32 f18; f32 f1C; u8 pad20[0x18]; f32 x; f32 y; f32 z; u8 pad44[0x170-0x44]; Game1E30A0Wobble s; } Game1E30A0Actor;
void func_151B5E94(Game1E30A0Actor *arg0) {
    f32 value;
    Game1E30A0Wobble *values = &arg0->s;
    values->a += 1.0020001f * gFrameTimeStep;
    if (values->a > 29.9f) {
        values->a = 0.0f;
        sound_play(0x502, 0x5DC0U, 0, 0, -1, (s32)arg0->x, (s32)arg0->y, (s32)arg0->z, 0x64, 0x1F4);
    }
    if (values->a < 12.566371f) {
        f32 t = sinf(values->a);
        value = values->b + (t * (0.05f * values->b));
        arg0->f1C = value;
        arg0->f18 = value;
    } else {
        value = values->b;
        arg0->f1C = value;
        arg0->f18 = value;
    }
    model_effect_move_and_test_ground(arg0);
}
/* Call context: sound_stop: unique active project prototype */
void sound_stop(s32, void *);

void func_151B5FCC(ModelEffect *arg0) {
    s32 soundHandle;

    soundHandle = arg0->soundHandle;
    if (soundHandle != 0) {
        sound_stop(soundHandle & 0xFFFF, arg0);
        arg0->soundHandle = 0;
    }
}
