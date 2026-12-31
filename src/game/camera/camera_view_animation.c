#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/camera/camera_view_animation.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_state_resource_helpers.md
 */

typedef struct CameraViewAnimationState {
    u8 unk_0[0x84D];
    u8 viewAnimationStage;
    u8 viewAnimationFrame;
    u8 unk_84F;
    s32 viewAnimation;
} CameraViewAnimationState;

typedef struct CameraViewAnimationFrame CameraViewAnimationFrame;

extern CameraViewAnimationFrame *gCameraViewAnimations[];

typedef struct CameraViewExtension {
    u8 unk_0[0x120];
    u8 deathStage;
    u8 unk_121[0xF];
    Vec3f viewDirection;
    Vec3f viewOrigin;
    Vec3f viewTarget;
    u8 unk_154[0x43];
    u8 firstPersonView;
} CameraViewExtension;

typedef struct CameraViewActor {
    u8 unk_0[0xC4];
    f32 roll;
    u8 unk_C8[0x3A];
    u8 unk_102;
} CameraViewActor;

typedef struct CameraViewMotion {
    u8 unk_0[0x2C];
    s32 movementMode;
    u8 unk_30[0x15C];
    f32 verticalOffset;
    f32 targetVerticalOffset;
    f32 sideOffset;
    f32 targetSideOffset;
    u8 unk_19C[0xA0];
    u8 snapUpdates;
    u8 viewIndex;
    u8 actorContext;
    u8 unk_23F[0x25];
    f32 rollVelocity;
    u8 unk_268[0x30];
    s16 actorMoved;
    u8 unk_29A[0xA];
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
    CameraViewActor *actor;
    CameraViewExtension *actorExtension;
    u8 unk_3D8[0x1F8];
    f32 clampYAngle;
    u8 unk_5D4[0x14];
    f32 yawOffset;
    f32 roll;
    s32 specialFlags;
    u8 unk_5F4[0x158];
    f32 offsetX;
    u8 unk_750[4];
    f32 offsetZ;
    u8 unk_758[0x58];
    f32 stretchPhase;
    f32 timeStep;
    u8 unk_7B8[0x18];
    f32 sideOffsetVelocity;
    f32 verticalOffsetVelocity;
    f32 stretchAmplitudeVelocity;
    f32 stretchAmplitude;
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
} CameraViewMotion;

struct CameraViewAnimationFrame {
    Vec3f rotation;
    Vec3f position;
};

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void matrix_look_at_view_reflect_fixed(s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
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
void camera_stretch_view(CameraViewMotion *);
void camera_update_view_animation(CameraViewAnimationState *);
void camera_view_matrix_noop(s32);
void guMtxCatL(void *, void *, void *);
void guMtxXFMF(void *, f32, f32, f32, f32 *, f32 *, f32 *);

/* gViewShakeOffsets holds one pair per view: [0] position offset, [1] rotation in degrees (pitch, yaw, roll). */
void camera_build_view_matrix(CameraViewMotion *camera) {
    f32 matrix[16];
    f32 offsetMatrix[16];
    f32 value;
    f32 radius;
    f32 height;
    f32 offsetX;
    f32 offsetZ;
    s32 mode;
    CameraViewAnimationFrame *frames;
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
    CameraViewAnimationFrame *frame;


    // RULE-EXCEPTION: in-place update, the reference stores scale's home twice (swc1 $f4,0xC4($sp) at 0x1512C4C8, swc1 $f10,0xC4($sp) at 0x1512C4E4); one expression scores 2090
    scale = gViews[camera->viewIndex].projectionScale;
    scale = (1.0f - scale) * 0.5f + scale;
    if (camera->actorExtension->deathStage != 0) {
        camera->targetSideOffset = 0.0f;
        camera->targetVerticalOffset = 0.0f;
        camera->offsetX = 0.0f;
        camera->offsetZ = 0.0f;
    }
    if (camera->snapUpdates != 0) {
        camera->sideOffsetVelocity = 0.0f;
        camera->verticalOffsetVelocity = 0.0f;
        camera->sideOffset = camera->targetSideOffset;
        camera->verticalOffset = camera->targetVerticalOffset;
    } else if (camera->movementMode == 0x100 || camera->actorContext != 0) {
        math_spring_to_target(&camera->sideOffset, camera->targetSideOffset, &camera->sideOffsetVelocity, 4.0f,
                              6.0f, camera->timeStep);
        math_spring_to_target(&camera->verticalOffset, camera->targetVerticalOffset,
                              &camera->verticalOffsetVelocity, 4.0f, 6.0f, camera->timeStep);
    } else {
        math_spring_to_target(&camera->sideOffset, camera->targetSideOffset, &camera->sideOffsetVelocity, 0.75f,
                              1.1f, camera->timeStep);
        math_spring_to_target(&camera->verticalOffset, camera->targetVerticalOffset,
                              &camera->verticalOffsetVelocity, 0.75f, 1.1f, camera->timeStep);
    }
    camera->savedLookAt = camera->lookAt;
    camera->savedPosition = camera->position;
    mode = camera->movementMode;
    if ((mode & 0x40000) || (mode & 0x20)) {
        eye = camera->position;
        at = camera->focus;
    } else if (camera->actorExtension->firstPersonView != 0) {
        eye = camera->position;
        at = camera->lookAt;
        camera_update_pitch(camera);
        camera_update_angles(camera);
    } else {
        radius = camera->sideOffset;
        height = camera->verticalOffset;
        offsetX = camera->offsetX;
        offsetZ = camera->offsetZ;
        sinValue = sinf(camera->viewYawRadians - 1.5707964f) * radius;
        cosValue = cosf(camera->viewYawRadians - 1.5707964f) * radius;
        eye.x = camera->position.x + offsetX + sinValue;
        eye.y = camera->position.y + height;
        eye.z = camera->position.z + offsetZ + cosValue;
        at.x = camera->lookAt.x + offsetX + sinValue;
        at.y = camera->lookAt.y + height;
        at.z = camera->lookAt.z + offsetZ + cosValue;
        savedEye = camera->position;
        savedAt = camera->lookAt;
        camera->position = eye;
        camera->lookAt = at;
        camera_update_pitch(camera);
        camera_update_angles(camera);
    }
    vector_get_direction(&eye, &at, &direction);
    camera->actorExtension->viewTarget = at;
    camera->actorExtension->viewOrigin = eye;
    camera->actorExtension->viewDirection = direction;
    // RULE-EXCEPTION: block, its start keeps the look-at call setup apart from the target copies (0x1512C8C4 lbu $v0 before lbu $t6, lwc1 0xE0/0xE4/0xE8($sp) in order, swc1 $ft3,0x1C($sp) in the jal delay slot); without it scores 422, starting it before the copies scores 350; an unused block local instead of roll scores 510 (frame 0x1A0)
    {
        // RULE-EXCEPTION: field copy, roll is the lowest named home 0x4C($sp) that the decays store and reload (0x1512CAC8 swc1 $ft1,0x4C($sp); 0x1512CB44); `-=` on the field scores 26 (spill words 0x48/0x44 move to 0x4C/0x48)
        f32 roll;

        matrix_look_at_view_reflect_fixed((s32)(gViewMatrices[gFrameBufferIndex] + (camera->viewIndex << 6)),
                                          (s32)&gViewLookAt[gFrameBufferIndex],
                      eye.x, eye.y, eye.z, at.x, at.y, at.z, 0.0f, 1.0f, 0.0f);
        mode = camera->movementMode;
        if (mode & 0x80000) {
            camera_stretch_view(camera);
            camera_view_matrix_noop((s32)camera);
            return;
        }
        if (mode == 0x40000) {
            matrix_rotate_fixed(matrix, 0.0f, 0.0f, camera->roll);
            guMtxCatL(gViewMatrices[gFrameBufferIndex] + (camera->viewIndex << 6), matrix,
                          gViewMatrices[gFrameBufferIndex] + (camera->viewIndex << 6));
            camera_stretch_view(camera);
            return;
        }
        if (camera->actorExtension->firstPersonView != 0) {
            if (camera->viewAnimationStage == 2) {
                // RULE-EXCEPTION: block, declaration-only: its end keeps the last rotation store out of the delay slot (0x1512CA64 b, nop at 0x1512CA68); without it scores 270, and frame or frames declared here takes a home below roll (26 / 226)
                void camera_update_view_animation(CameraViewAnimationState *);

                frames = gCameraViewAnimations[camera->viewAnimation];
                frame = &frames[camera->viewAnimationFrame];
                camera->animationRoll += frame->position.x;
                camera->animationPitch += frame->position.y;
                camera->animationYaw += frame->position.z;
                camera->deltaX += frame->rotation.x;
                camera->deltaY += frame->rotation.y;
                camera->deltaZ += frame->rotation.z;
            } else {
                camera->animationRoll -= camera->animationRoll * 0.08f;
                camera->animationPitch -= camera->animationPitch * 0.08f;
                camera->animationYaw -= camera->animationYaw * 0.08f;
                camera->deltaX -= camera->deltaX * 0.08f;
                camera->deltaY -= camera->deltaY * 0.08f;
                roll = camera->deltaZ;
                camera->deltaZ = roll - roll * 0.08f;
            }
            camera_update_view_animation((CameraViewAnimationState *)camera);
        } else {
            camera->animationRoll -= camera->animationRoll * 0.08f;
            camera->animationPitch -= camera->animationPitch * 0.08f;
            camera->animationYaw -= camera->animationYaw * 0.08f;
            camera->deltaX -= camera->deltaX * 0.08f;
            camera->deltaY -= camera->deltaY * 0.08f;
            roll = camera->deltaZ;
            camera->deltaZ = roll - roll * 0.08f;
        }
        camera->roll += camera->animationRoll * scale;
        matrix_rotate_fixed(matrix, -camera->animationPitch * scale, camera->animationYaw * scale,
                            camera->animationRoll * scale);
        guMtxCatL(gViewMatrices[gFrameBufferIndex] + (camera->viewIndex << 6), matrix,
                      gViewMatrices[gFrameBufferIndex] + (camera->viewIndex << 6));
        if (camera->actorExtension != NULL) {
            yaw = vector_get_yaw_degrees(&camera->actorExtension->viewDirection.x) - 180.0f;
            dist = sqrtf(camera->actorExtension->viewDirection.x * camera->actorExtension->viewDirection.x +
                       camera->actorExtension->viewDirection.z * camera->actorExtension->viewDirection.z);
            pitch = -math_atan2(camera->actorExtension->viewDirection.y, dist) * 57.295776f;
            matrix_rotate(rotation, pitch - camera->animationPitch * scale, yaw - camera->animationYaw * scale, 0.0f);
            guMtxXFMF(rotation, 0.0f, 0.0f, 1.0f, &outX, &outY, &outZ);
            camera->actorExtension->viewDirection.x = outX;
            camera->actorExtension->viewDirection.y = outY;
            camera->actorExtension->viewDirection.z = outZ;
        }
        if (camera->actorExtension->firstPersonView != 0) {
            matrix_rotate_fixed(matrix, gViewShakeOffsets[camera->viewIndex][1].x,
                                gViewShakeOffsets[camera->viewIndex][1].y,
                          gViewShakeOffsets[camera->viewIndex][1].z);
            matrix_translate_fixed(offsetMatrix, gViewShakeOffsets[camera->viewIndex][0].x,
                                   gViewShakeOffsets[camera->viewIndex][0].y,
                          gViewShakeOffsets[camera->viewIndex][0].z);
            guMtxCatL(matrix, offsetMatrix, matrix);
            guMtxCatL(gViewMatrices[gFrameBufferIndex] + (camera->viewIndex << 6), matrix,
                          gViewMatrices[gFrameBufferIndex] + (camera->viewIndex << 6));
            return;
        }
        mode = camera->movementMode;
        if (((mode & 0x80) || camera->actor->unk_102 != 0) && camera->actorMoved != 0) {
            value = camera->actor->roll * 0.25f;
        } else if ((camera->specialFlags & 0x80) && mode != 0x40) {
            value = camera->actor->roll * 0.5f;
        } else {
            value = 0.0f;
        }
        if (!(mode & 0x40000)) {
            if ((camera->specialFlags & 0x80) || camera->actor->unk_102 != 0) {
                minRate = 2.0f;
                maxRate = 4.0f;
            } else {
                minRate = 4.0f;
                maxRate = 8.0f;
            }
            math_spring_to_target(&camera->roll, value, &camera->rollVelocity, minRate, maxRate, camera->timeStep);
        }
        camera_view_matrix_noop((s32)camera);
        mode = camera->movementMode;
        if (mode != 0x8000) {
            if (mode == 1) {
                camera->pitch -= camera->clampYAngle;
                camera->pitchRadians = camera->pitch * 0.017453292f;
            }
            matrix_rotate_fixed(matrix,
                          gViewShakeOffsets[camera->viewIndex][1].x +
                              (camera->clampYAngle + camera->pitchOffset + camera->addedPitch),
                          gViewShakeOffsets[camera->viewIndex][1].y + camera->yawOffset,
                          (camera->roll + gCameraShakes[camera->viewIndex].roll * 0.5f) +
                              gViewShakeOffsets[camera->viewIndex][1].z);
            if (camera->movementMode == 0x40000) {
                matrix_rotate_fixed(matrix, 0.0f, 0.0f, camera->roll);
            }
        }
        guMtxCatL(gViewMatrices[gFrameBufferIndex] + (camera->viewIndex << 6), matrix,
                      gViewMatrices[gFrameBufferIndex] + (camera->viewIndex << 6));
        camera_stretch_view(camera);
        if (!(camera->movementMode & 0x40000)) {
            matrix_translate_fixed(offsetMatrix,
                          gCameraShakes[camera->viewIndex].offset.x + gViewShakeOffsets[camera->viewIndex][0].x,
                          gCameraShakes[camera->viewIndex].offset.y + gViewShakeOffsets[camera->viewIndex][0].y,
                          gCameraShakes[camera->viewIndex].offset.z + gViewShakeOffsets[camera->viewIndex][0].z);
            guMtxCatL(gViewMatrices[gFrameBufferIndex] + (camera->viewIndex << 6), offsetMatrix,
                          gViewMatrices[gFrameBufferIndex] + (camera->viewIndex << 6));
        }
    }
}

void math_spring_to_target(f32 *, f32, f32 *, f32, f32, f32);
void matrix_identity(void *);
void matrix_to_fixed(void *, s32);
f32 math_cos(f32);
f32 math_sin(f32);
void guMtxCatL(void *, void *, void *);

void camera_stretch_view(CameraViewMotion *camera) {
    u32 fixedMatrix[16];
    f32 matrix[16];
    f32 amplitude;
    void *destination;

    if (camera->movementMode & 0x80000) {
        amplitude = 0.003f;
    } else if (camera->actorMoved != 0) {
        amplitude = 0.04f;
    } else {
        amplitude = 0.03f;
    }
    if ((camera->movementMode & 0x80000) || (camera->specialFlags & 1) ||
        (camera->movementMode != 0x40000 && (camera->specialFlags & 8))) {
        camera->stretchPhase += 0.04363323f * (f32)gFrameTicks;
        if (3.1415927f < camera->stretchPhase) {
            camera->stretchPhase -= 6.2831855f;
        }
    } else {
        amplitude = 0.0f;
    }
    if (camera->snapUpdates != 0 || (camera->specialFlags & 4)) {
        camera->stretchAmplitude = amplitude;
    } else {
        math_spring_to_target(&camera->stretchAmplitude, amplitude, &camera->stretchAmplitudeVelocity,
                      0.2f, 0.4f, camera->timeStep);
    }
    matrix_identity(matrix);
    matrix[0] = 2.0f * (math_sin(camera->stretchPhase) * camera->stretchAmplitude) +
                (camera->stretchAmplitude + camera->stretchAmplitude) + 1.0f;
    matrix[5] = math_cos(camera->stretchPhase) * camera->stretchAmplitude +
                camera->stretchAmplitude + 1.0f;
    matrix_to_fixed(matrix, (s32)fixedMatrix);
    destination = gViewMatrices[gFrameBufferIndex] + (camera->viewIndex << 6);
    guMtxCatL(destination, fixedMatrix, destination);
}
CameraViewAnimationFrame *asset_load(u32 *arg0, s32 arg1, ...);

void camera_load_view_animations(void) {
    u32 size;
    s32 i;

    for (i = 0; i < 4; i++) {
        gCameraViewAnimations[i] = asset_load(&size, 2, 0x1B, i);
        gCameraViewAnimationLengths[i] = size / 24;
    }
}
void camera_start_view_animation(CameraViewAnimationState *camera, s32 animation) {
    camera->viewAnimation = animation;
    camera->viewAnimationStage = 1;
}
void camera_update_view_animation(CameraViewAnimationState *camera) {
    u8 stage;
    u8 frame;

    stage = camera->viewAnimationStage;
    switch (stage) {
    case 1:
        camera->viewAnimationFrame = 0;
        camera->viewAnimationStage = 2;
        return;
    case 2:
        frame = camera->viewAnimationFrame + gFrameTicks;
        camera->viewAnimationFrame = frame;
        if ((frame & 0xFF) >= (s32)gCameraViewAnimationLengths[camera->viewAnimation]) {
            camera->viewAnimationStage = 0;
        }
        return;
    }
}
void camera_view_matrix_noop(s32 camera) {

}
