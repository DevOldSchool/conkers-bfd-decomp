#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/camera/camera_angle_offsets.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

typedef struct Game155C90Actor { u8 pad00[0x3C]; f32 speed; } Game155C90Actor;
typedef struct Game155C90Target { u8 pad00[0x120]; u8 active; } Game155C90Target;
typedef struct Game155C90Camera {
    u8 pad00[0x2C];
    s32 flags;
    u8 pad30[0x104];
    s32 setting;
    u8 pad138[0x104];
    u8 instant;
    u8 pad23D[0x153];
    f32 angle;
    u8 pad394[0x14];
    f32 pitchOffset;
    u8 pad3AC[0x24];
    Game155C90Actor *actor;
    Game155C90Target *target;
    u8 pad3D8[0x210];
    f32 yawOffset;
    u8 pad5EC[0x70];
    f32 velocityA, velocityB;
    u8 pad664[0x64];
    s32 state;
    u8 pad6CC[0x30];
    s32 mode;
    u8 pad700[0x3C];
    s16 state73C;
    u8 pad73E[0x76];
    f32 delta;
} Game155C90Camera;

void math_spring_to_target(f32 *, f32, f32 *, f32, f32, f32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)
/* This unit's complete .data section, two five-value rows at
 * 0x800894F0-0x80089518 indexed by the camera setting, plus end-of-object
 * padding to 0x80089520.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
f32 gCameraAngleOffsetPresets[][5] = {
    { 3.8f, 4.0f, 0.0f, 0.0f, 4.0f },
    { 5.8f, 6.0f, 0.0f, 8.0f, 0.0f },
};

void camera_update_angle_offsets(Game155C90Camera *camera, f32 *yawOffsetOut, f32 *pitchOffsetOut) {
    f32 angle;
    s32 savedSetting;
    f32 scaleA;
    f32 scaleB;
    f32 speedScaleA;
    f32 speedScaleB;
    f32 bias;
    f32 value;
    f32 angle2;
    f32 speed;

    savedSetting = camera->setting;
    if (camera->flags & 0x40) {
        camera->setting = 0;
    }
    if (gCameraPointViewActive != 0 || (camera->state73C != 0 && camera->state73C != 3) ||
        camera->target->active != 0) {
        math_spring_to_target(&camera->yawOffset, 0.0f, &camera->velocityB, 6.0f, 9.0f, camera->delta);
        math_spring_to_target(&camera->pitchOffset, 0.0f, &camera->velocityA, 1.5f, 2.5f, camera->delta);
        return;
    }
    scaleA = gCameraAngleOffsetPresets[camera->setting][0];
    scaleB = gCameraAngleOffsetPresets[camera->setting][1];
    speedScaleA = gCameraAngleOffsetPresets[camera->setting][2];
    speedScaleB = gCameraAngleOffsetPresets[camera->setting][3];
    bias = gCameraAngleOffsetPresets[camera->setting][4];
    if (camera->instant != 0 || scaleA == speedScaleA) {
        speed = 0.0f;
    } else {
        speed = camera->actor->speed;
    }
    if (speed > 30.0f) {
        speed = 30.0f;
    }
    angle = camera->angle;
    if (camera->state != 0 && (camera->mode == 10 || camera->mode == 14)) {
        angle = fabsf(camera->angle);
    }
    while (angle > 180.0f) {
        angle = 360.0f - angle;
    }
    if (angle < 90.0f) {
        angle = -180.0f + angle;
    }
    angle -= 90.0f * (angle < 0.0f ? -1.0f : 1.0f);
    value = (angle * 0.011111111f * scaleA - angle * speed * 0.00037037037f * speedScaleA) + bias;
    if (camera->flags & 0x100) {
        value = 0.0f;
    }
    if (pitchOffsetOut != 0) {
        *pitchOffsetOut = value;
    } else if (camera->instant != 0) {
        camera->pitchOffset = value;
        camera->velocityA = 0.0f;
    } else {
        math_spring_to_target(&camera->pitchOffset, value, &camera->velocityA, 1.5f, 2.5f, camera->delta);
    }
    angle2 = camera->angle;
    while (angle2 > 180.0f) {
        angle2 -= 360.0f;
    }
    if (angle2 > 90.0f) {
        angle2 = 180.0f - angle2;
    } else if (angle2 < -90.0f) {
        angle2 = -180.0f - angle2;
    }
    if (yawOffsetOut != 0) {
        *yawOffsetOut = -(angle2 * 0.011111111f * scaleB) - angle2 * speed * 0.00037037037f * speedScaleB;
    } else if (camera->instant != 0) {
        camera->yawOffset = -(angle2 * 0.011111111f * scaleB) - angle2 * speed * 0.00037037037f * speedScaleB;
        camera->velocityB = 0.0f;
    } else if (camera->flags & 0x100) {
        math_spring_to_target(&camera->yawOffset, -(angle2 * 0.011111111f * scaleB) - angle2 * speed * 0.00037037037f *
                              speedScaleB, &camera->velocityB, 6.0f, 9.0f, camera->delta);
    } else {
        math_spring_to_target(&camera->yawOffset, -(angle2 * 0.011111111f * scaleB) - angle2 * speed * 0.00037037037f *
                              speedScaleB, &camera->velocityB, 1.5f, 2.5f, camera->delta);
    }
    camera->setting = savedSetting;
}
