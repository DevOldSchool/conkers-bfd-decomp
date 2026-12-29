#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_159940.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_state_resource_helpers.md
 */

typedef struct Game159940Object {
    u8 pad0[0x84D];
    u8 viewAnimationStage;
    u8 viewAnimationFrame;
    u8 pad84F;
    s32 viewAnimation;
} Game159940Object;

typedef struct Game159940Resource Game159940Resource;

extern Game159940Resource *gCameraViewAnimations[];

typedef struct Game159940Target {
    u8 unk_0[0x120];
    u8 unk_120;
    u8 unk_121[0xF];
    Vec3f unk_130;
    Vec3f unk_13C;
    Vec3f unk_148;
    u8 unk_154[0x43];
    u8 unk_197;
} Game159940Target;

typedef struct Game159940Owner {
    u8 unk_0[0xC4];
    f32 unk_C4;
    u8 unk_C8[0x3A];
    u8 unk_102;
} Game159940Owner;

typedef struct Game159940Motion {
    u8 pad0[0x2C];
    s32 mode;
    u8 pad30[0x15C];
    f32 verticalOffset;
    f32 targetVerticalOffset;
    f32 sideOffset;
    f32 targetSideOffset;
    u8 unk_19C[0xA0];
    u8 direct;
    u8 matrixIndex;
    u8 unk_23E;
    u8 unk_23F[0x25];
    f32 rollVelocity;
    u8 unk_268[0x30];
    s16 variant;
    u8 pad29A[0xA];
    Vec3f focus;
    u8 unk_2B0[0xC];
    Vec3f lookAt;
    u8 unk_2C8[0x18];
    Vec3f savedLookAt;
    Vec3f savedPosition;
    Vec3f position;
    u8 unk_304[0x84];
    f32 pitch;
    f32 addedPitch;
    u8 unk_390[8];
    f32 pitchRadians;
    u8 unk_39C[4];
    f32 viewYawRadians;
    u8 unk_3A4[4];
    f32 pitchOffset;
    u8 unk_3AC[0x24];
    Game159940Owner *owner;
    Game159940Target *target;
    u8 unk_3D8[0x1F8];
    f32 clampYAngle;
    u8 unk_5D4[0x14];
    f32 yawOffset;
    f32 roll;
    s32 flags;
    u8 pad5F4[0x158];
    f32 offsetX;
    u8 unk_750[4];
    f32 offsetZ;
    u8 unk_758[0x58];
    f32 angle;
    f32 rate;
    u8 pad7B8[0x18];
    f32 sideOffsetVelocity;
    f32 verticalOffsetVelocity;
    f32 velocity;
    f32 amplitude;
    u8 unk_7E0[0x6D];
    u8 viewAnimationStage;
    u8 viewAnimationFrame;
    u8 unk_84F;
    s32 viewAnimation;
    f32 animationRoll;
    f32 animationPitch;
    f32 animationYaw;
    f32 deltaX;
    f32 deltaY;
    f32 deltaZ;
} Game159940Motion;

struct Game159940Resource {
    Vec3f rotation;
    Vec3f position;
};

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void func_15047B80(s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
f32 cosf(f32);
f32 sinf(f32);
f32 math_atan2(f32, f32);
void vector_get_direction(void *, void *, void *);
void math_spring_to_target(f32 *, f32, f32 *, f32, f32, f32);
void matrix_translate_fixed(void *, f32, f32, f32);
void matrix_rotate_fixed(void *, f32, f32, f32);
void matrix_rotate(void *, f32, f32, f32);
void camera_update_pitch(void *);
void camera_update_angles(void *);
void camera_stretch_view(Game159940Motion *);
void camera_update_view_animation(Game159940Object *);
void func_1512D368(s32);
void guMtxCatL(void *, void *, void *);
void guMtxXFMF(void *, f32, f32, f32, f32 *, f32 *, f32 *);

/* gViewShakeOffsets holds one pair per view: [0] position offset, [1] rotation in degrees (pitch, yaw, roll). */
void camera_build_view_matrix(Game159940Motion *arg0) {
    f32 matrix[16];
    f32 offsetMatrix[16];
    f32 value;
    f32 radius;
    f32 height;
    f32 offsetX;
    f32 offsetZ;
    s32 mode;
    Game159940Resource *frames;
    f32 sinValue;
    Vec3f eye;
    Vec3f at;
    Vec3f savedEye;
    Vec3f savedAt;
    f32 scale;
    Vec3f direction;
    f32 cosValue;
    f32 pitch;
    f32 outZ;
    f32 outY;
    f32 outX;
    f32 rotation[16];
    f32 yaw;
    f32 dist;
    f32 minRate;
    f32 maxRate;
    Game159940Resource *frame;


    // RULE-EXCEPTION: in-place update, the reference stores scale's home twice (swc1 $f4,0xC4($sp) at 0x1512C4C8, swc1 $f10,0xC4($sp) at 0x1512C4E4); one expression scores 2090
    scale = gViews[arg0->matrixIndex].projectionScale;
    scale = (1.0f - scale) * 0.5f + scale;
    if (arg0->target->unk_120 != 0) {
        arg0->targetSideOffset = 0.0f;
        arg0->targetVerticalOffset = 0.0f;
        arg0->offsetX = 0.0f;
        arg0->offsetZ = 0.0f;
    }
    if (arg0->direct != 0) {
        arg0->sideOffsetVelocity = 0.0f;
        arg0->verticalOffsetVelocity = 0.0f;
        arg0->sideOffset = arg0->targetSideOffset;
        arg0->verticalOffset = arg0->targetVerticalOffset;
    } else if (arg0->mode == 0x100 || arg0->unk_23E != 0) {
        math_spring_to_target(&arg0->sideOffset, arg0->targetSideOffset, &arg0->sideOffsetVelocity, 4.0f, 6.0f, arg0->rate);
        math_spring_to_target(&arg0->verticalOffset, arg0->targetVerticalOffset, &arg0->verticalOffsetVelocity, 4.0f, 6.0f, arg0->rate);
    } else {
        math_spring_to_target(&arg0->sideOffset, arg0->targetSideOffset, &arg0->sideOffsetVelocity, 0.75f, 1.1f, arg0->rate);
        math_spring_to_target(&arg0->verticalOffset, arg0->targetVerticalOffset, &arg0->verticalOffsetVelocity, 0.75f, 1.1f, arg0->rate);
    }
    arg0->savedLookAt = arg0->lookAt;
    arg0->savedPosition = arg0->position;
    mode = arg0->mode;
    if ((mode & 0x40000) || (mode & 0x20)) {
        eye = arg0->position;
        at = arg0->focus;
    } else if (arg0->target->unk_197 != 0) {
        eye = arg0->position;
        at = arg0->lookAt;
        camera_update_pitch(arg0);
        camera_update_angles(arg0);
    } else {
        radius = arg0->sideOffset;
        height = arg0->verticalOffset;
        offsetX = arg0->offsetX;
        offsetZ = arg0->offsetZ;
        sinValue = sinf(arg0->viewYawRadians - 1.5707964f) * radius;
        cosValue = cosf(arg0->viewYawRadians - 1.5707964f) * radius;
        eye.x = arg0->position.x + offsetX + sinValue;
        eye.y = arg0->position.y + height;
        eye.z = arg0->position.z + offsetZ + cosValue;
        at.x = arg0->lookAt.x + offsetX + sinValue;
        at.y = arg0->lookAt.y + height;
        at.z = arg0->lookAt.z + offsetZ + cosValue;
        savedEye = arg0->position;
        savedAt = arg0->lookAt;
        arg0->position = eye;
        arg0->lookAt = at;
        camera_update_pitch(arg0);
        camera_update_angles(arg0);
    }
    vector_get_direction(&eye, &at, &direction);
    arg0->target->unk_148 = at;
    arg0->target->unk_13C = eye;
    arg0->target->unk_130 = direction;
    // RULE-EXCEPTION: block, its start keeps the look-at call setup apart from the target copies (0x1512C8C4 lbu $v0 before lbu $t6, lwc1 0xE0/0xE4/0xE8($sp) in order, swc1 $ft3,0x1C($sp) in the jal delay slot); without it scores 422, starting it before the copies scores 350; an unused block local instead of roll scores 510 (frame 0x1A0)
    {
        // RULE-EXCEPTION: field copy, roll is the lowest named home 0x4C($sp) that the decays store and reload (0x1512CAC8 swc1 $ft1,0x4C($sp); 0x1512CB44); `-=` on the field scores 26 (spill words 0x48/0x44 move to 0x4C/0x48)
        f32 roll;

        func_15047B80((s32)(gViewMatrices[gFrameBufferIndex] + (arg0->matrixIndex << 6)), (s32)&D_800D9B90[gFrameBufferIndex],
                      eye.x, eye.y, eye.z, at.x, at.y, at.z, 0.0f, 1.0f, 0.0f);
        mode = arg0->mode;
        if (mode & 0x80000) {
            camera_stretch_view(arg0);
            func_1512D368((s32)arg0);
            return;
        }
        if (mode == 0x40000) {
            matrix_rotate_fixed(matrix, 0.0f, 0.0f, arg0->roll);
            guMtxCatL(gViewMatrices[gFrameBufferIndex] + (arg0->matrixIndex << 6), matrix,
                          gViewMatrices[gFrameBufferIndex] + (arg0->matrixIndex << 6));
            camera_stretch_view(arg0);
            return;
        }
        if (arg0->target->unk_197 != 0) {
            if (arg0->viewAnimationStage == 2) {
                // RULE-EXCEPTION: block, declaration-only: its end keeps the last rotation store out of the delay slot (0x1512CA64 b, nop at 0x1512CA68); without it scores 270, and frame or frames declared here takes a home below roll (26 / 226)
                void camera_update_view_animation(Game159940Object *);

                frames = gCameraViewAnimations[arg0->viewAnimation];
                frame = &frames[arg0->viewAnimationFrame];
                arg0->animationRoll += frame->position.x;
                arg0->animationPitch += frame->position.y;
                arg0->animationYaw += frame->position.z;
                arg0->deltaX += frame->rotation.x;
                arg0->deltaY += frame->rotation.y;
                arg0->deltaZ += frame->rotation.z;
            } else {
                arg0->animationRoll -= arg0->animationRoll * 0.08f;
                arg0->animationPitch -= arg0->animationPitch * 0.08f;
                arg0->animationYaw -= arg0->animationYaw * 0.08f;
                arg0->deltaX -= arg0->deltaX * 0.08f;
                arg0->deltaY -= arg0->deltaY * 0.08f;
                roll = arg0->deltaZ;
                arg0->deltaZ = roll - roll * 0.08f;
            }
            camera_update_view_animation((Game159940Object *)arg0);
        } else {
            arg0->animationRoll -= arg0->animationRoll * 0.08f;
            arg0->animationPitch -= arg0->animationPitch * 0.08f;
            arg0->animationYaw -= arg0->animationYaw * 0.08f;
            arg0->deltaX -= arg0->deltaX * 0.08f;
            arg0->deltaY -= arg0->deltaY * 0.08f;
            roll = arg0->deltaZ;
            arg0->deltaZ = roll - roll * 0.08f;
        }
        arg0->roll += arg0->animationRoll * scale;
        matrix_rotate_fixed(matrix, -arg0->animationPitch * scale, arg0->animationYaw * scale, arg0->animationRoll * scale);
        guMtxCatL(gViewMatrices[gFrameBufferIndex] + (arg0->matrixIndex << 6), matrix,
                      gViewMatrices[gFrameBufferIndex] + (arg0->matrixIndex << 6));
        if (arg0->target != NULL) {
            yaw = vector_get_yaw_degrees(&arg0->target->unk_130.x) - 180.0f;
            dist = sqrtf(arg0->target->unk_130.x * arg0->target->unk_130.x +
                       arg0->target->unk_130.z * arg0->target->unk_130.z);
            pitch = -math_atan2(arg0->target->unk_130.y, dist) * 57.295776f;
            matrix_rotate(rotation, pitch - arg0->animationPitch * scale, yaw - arg0->animationYaw * scale, 0.0f);
            guMtxXFMF(rotation, 0.0f, 0.0f, 1.0f, &outX, &outY, &outZ);
            arg0->target->unk_130.x = outX;
            arg0->target->unk_130.y = outY;
            arg0->target->unk_130.z = outZ;
        }
        if (arg0->target->unk_197 != 0) {
            matrix_rotate_fixed(matrix, gViewShakeOffsets[arg0->matrixIndex][1].x,
                                gViewShakeOffsets[arg0->matrixIndex][1].y,
                          gViewShakeOffsets[arg0->matrixIndex][1].z);
            matrix_translate_fixed(offsetMatrix, gViewShakeOffsets[arg0->matrixIndex][0].x,
                                   gViewShakeOffsets[arg0->matrixIndex][0].y,
                          gViewShakeOffsets[arg0->matrixIndex][0].z);
            guMtxCatL(matrix, offsetMatrix, matrix);
            guMtxCatL(gViewMatrices[gFrameBufferIndex] + (arg0->matrixIndex << 6), matrix,
                          gViewMatrices[gFrameBufferIndex] + (arg0->matrixIndex << 6));
            return;
        }
        mode = arg0->mode;
        if (((mode & 0x80) || arg0->owner->unk_102 != 0) && arg0->variant != 0) {
            value = arg0->owner->unk_C4 * 0.25f;
        } else if ((arg0->flags & 0x80) && mode != 0x40) {
            value = arg0->owner->unk_C4 * 0.5f;
        } else {
            value = 0.0f;
        }
        if (!(mode & 0x40000)) {
            if ((arg0->flags & 0x80) || arg0->owner->unk_102 != 0) {
                minRate = 2.0f;
                maxRate = 4.0f;
            } else {
                minRate = 4.0f;
                maxRate = 8.0f;
            }
            math_spring_to_target(&arg0->roll, value, &arg0->rollVelocity, minRate, maxRate, arg0->rate);
        }
        func_1512D368((s32)arg0);
        mode = arg0->mode;
        if (mode != 0x8000) {
            if (mode == 1) {
                arg0->pitch -= arg0->clampYAngle;
                arg0->pitchRadians = arg0->pitch * 0.017453292f;
            }
            matrix_rotate_fixed(matrix,
                          gViewShakeOffsets[arg0->matrixIndex][1].x +
                              (arg0->clampYAngle + arg0->pitchOffset + arg0->addedPitch),
                          gViewShakeOffsets[arg0->matrixIndex][1].y + arg0->yawOffset,
                          (arg0->roll + gCameraShakes[arg0->matrixIndex].roll * 0.5f) +
                              gViewShakeOffsets[arg0->matrixIndex][1].z);
            if (arg0->mode == 0x40000) {
                matrix_rotate_fixed(matrix, 0.0f, 0.0f, arg0->roll);
            }
        }
        guMtxCatL(gViewMatrices[gFrameBufferIndex] + (arg0->matrixIndex << 6), matrix,
                      gViewMatrices[gFrameBufferIndex] + (arg0->matrixIndex << 6));
        camera_stretch_view(arg0);
        if (!(arg0->mode & 0x40000)) {
            matrix_translate_fixed(offsetMatrix,
                          gCameraShakes[arg0->matrixIndex].offset.x + gViewShakeOffsets[arg0->matrixIndex][0].x,
                          gCameraShakes[arg0->matrixIndex].offset.y + gViewShakeOffsets[arg0->matrixIndex][0].y,
                          gCameraShakes[arg0->matrixIndex].offset.z + gViewShakeOffsets[arg0->matrixIndex][0].z);
            guMtxCatL(gViewMatrices[gFrameBufferIndex] + (arg0->matrixIndex << 6), offsetMatrix,
                          gViewMatrices[gFrameBufferIndex] + (arg0->matrixIndex << 6));
        }
    }
}

void math_spring_to_target(f32 *, f32, f32 *, f32, f32, f32);
void matrix_identity(void *);
void matrix_to_fixed(void *, s32);
f32 math_cos(f32);
f32 math_sin(f32);
void guMtxCatL(void *, void *, void *);

void camera_stretch_view(Game159940Motion *arg0) {
    u32 fixedMatrix[16];
    f32 matrix[16];
    f32 amplitude;
    void *destination;

    if (arg0->mode & 0x80000) {
        amplitude = 0.003f;
    } else if (arg0->variant != 0) {
        amplitude = 0.04f;
    } else {
        amplitude = 0.03f;
    }
    if ((arg0->mode & 0x80000) || (arg0->flags & 1) ||
        (arg0->mode != 0x40000 && (arg0->flags & 8))) {
        arg0->angle += 0.04363323f * (f32)gFrameTicks;
        if (3.1415927f < arg0->angle) {
            arg0->angle -= 6.2831855f;
        }
    } else {
        amplitude = 0.0f;
    }
    if (arg0->direct != 0 || (arg0->flags & 4)) {
        arg0->amplitude = amplitude;
    } else {
        math_spring_to_target(&arg0->amplitude, amplitude, &arg0->velocity,
                      0.2f, 0.4f, arg0->rate);
    }
    matrix_identity(matrix);
    matrix[0] = 2.0f * (math_sin(arg0->angle) * arg0->amplitude) +
                (arg0->amplitude + arg0->amplitude) + 1.0f;
    matrix[5] = math_cos(arg0->angle) * arg0->amplitude +
                arg0->amplitude + 1.0f;
    matrix_to_fixed(matrix, (s32)fixedMatrix);
    destination = gViewMatrices[gFrameBufferIndex] + (arg0->matrixIndex << 6);
    guMtxCatL(destination, fixedMatrix, destination);
}
Game159940Resource *asset_load(u32 *arg0, s32 arg1, ...);

void camera_load_view_animations(void) {
    u32 size;
    s32 i;

    for (i = 0; i < 4; i++) {
        gCameraViewAnimations[i] = asset_load(&size, 2, 0x1B, i);
        gCameraViewAnimationLengths[i] = size / 24;
    }
}
void camera_start_view_animation(Game159940Object *arg0, s32 arg1) {
    arg0->viewAnimation = arg1;
    arg0->viewAnimationStage = 1;
}
void camera_update_view_animation(Game159940Object *arg0) {
    u8 state;
    u8 value;

    state = arg0->viewAnimationStage;
    switch (state) {
    case 1:
        arg0->viewAnimationFrame = 0;
        arg0->viewAnimationStage = 2;
        return;
    case 2:
        value = arg0->viewAnimationFrame + gFrameTicks;
        arg0->viewAnimationFrame = value;
        if ((value & 0xFF) >= (s32)gCameraViewAnimationLengths[arg0->viewAnimation]) {
            arg0->viewAnimationStage = 0;
        }
        return;
    }
}
void func_1512D368(s32 arg0) {

}
