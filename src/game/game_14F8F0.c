#include "types.h"
#include "game_functions.h"
#include "game_vec.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_14F8F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

f32 cosf(f32);
f32 sinf(f32);
void vector_get_direction(Vec3f *, Vec3f *, Vec3f *);
void math_spring_to_target(f32 *, f32, f32 *, f32, f32, f32);
void camera_update_floor(void *);
f32 fabsf(f32);
#pragma intrinsic(fabsf)
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
/* This unit's .data section, 0x800894C0-0x800894D4 plus end-of-object padding
 * to 0x800894E0 (partial: the start is the nearest boundary).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
f32 gSwimCameraPitch = 0.0f;
/* Unreferenced by native code: one zero word between the pitch and the offset. */
u32 D_800894C4[1] = { 0 };
Vec3f gSwimCameraInitialOffset = { 0.0f, 0.0f, 0.0f };

void camera_move_swim(Camera *arg0) {
    Vec3f offset;
    f32 horizontal;
    f32 yaw;
    f32 pitch;
    f32 sinYaw;
    f32 cosYaw;

    offset = gSwimCameraInitialOffset;
    yaw = (arg0->actor->yaw + 90.0f) * 0.017453292f;
    camera_update_floor(arg0);
    if (!(arg0->specialFlags & 1) && arg0->actor->unk102 == 0) {
        yaw = arg0->yawRadians - 1.5707964f;
    }
    if (arg0->pitchOverride != 999.0f) {
        pitch = arg0->pitchOverride;
    } else if (arg0->actor->health == 0) {
        pitch = 0.0f;
    } else {
        pitch = (arg0->actor->unk102 ? 10.0f : 0.0f) + arg0->actor->pitch;
    }
    if (arg0->actor->unk102) {
        pitch *= 0.5f;
    }
    pitch = (pitch < -88.0f) ? -88.0f : (pitch > 88.0f) ? 88.0f : pitch;
    if (fabsf(gSwimCameraPitch - pitch) < 10.0f) {
        pitch = gSwimCameraPitch;
    } else {
        gSwimCameraPitch = pitch;
    }
    pitch *= 0.017453292f;
    camera_update_relative_yaw(arg0);
    if (arg0->controller->button & 0x10) {
        offset.x = 150.0f;
    } else {
        offset.x = arg0->targetDistance;
    }
    if (arg0->actor->unk102 != 0 && arg0->collisionFree == 0 && arg0->distance < arg0->targetDistance) {
        offset.x = arg0->distance;
    }
    horizontal = cosf(pitch) * offset.x;
    offset.y = sinf(pitch) * offset.x;
    offset.x = horizontal;
    // RULE-EXCEPTION: code-neutral if (1) (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test, branch or
    // label here, and other wrappers that emit no code also match, so the original wording is unknown. This one only
    // splits a uopt block: 0x15122670 mul.s puts offset.y in $f12, the register of the yaw argument (0x15122684), and
    // the yaw store at 0x151226A0 stays apart from the offset arithmetic from 0x151226A4. Without it the score is 1623,
    // or 1067 with the yaw store moved between the two calls, which is not the ROM order.
    // ./conker rules flags this form only through this note. The ECTS build (0x151141D8) has a real test here,
    // on halfword 0x290, `arg0->controller->button & 0x10` or `arg0->actor->unk102`, around these three statements; its else arm
    // takes both values from the old arg0->swimLockedYaw.
    if (1) {
        sinYaw = sinf(yaw);
        cosYaw = cosf(yaw);
        arg0->swimLockedYaw = yaw;
    }
    offset.z = -offset.x * sinYaw;
    offset.x = offset.x * cosYaw;
    offset.y = (offset.y < -200.0f) ? -200.0f : (offset.y > 200.0f) ? 200.0f : offset.y;
    offset.x += arg0->lookAt.x;
    offset.y += arg0->lookAt.y;
    offset.z += arg0->lookAt.z;
    {
        f32 z;
        f32 y;
        f32 x;
        f32 speed;
        f32 rate;

        speed = 1.0f;
        rate = 2.2f;
        x = offset.x;
        y = offset.y;
        z = offset.z;
        if (arg0->snapUpdates) {
            arg0->position.x = x;
            arg0->position.y = y;
            arg0->position.z = z;
            arg0->positionVelocity.x = 0.0f;
            arg0->positionVelocity.y = 0.0f;
            arg0->positionVelocity.z = 0.0f;
        } else {
            speed *= 2.0f;
            rate *= 2.0f;
            if (arg0->actor->unk102 != 0) {
                speed *= 2.0f;
                rate *= 2.0f;
            }
            math_spring_to_target(&arg0->position.x, x, &arg0->positionVelocity.x, speed, rate, arg0->timeStep);
            math_spring_to_target(&arg0->position.y, y, &arg0->positionVelocity.y, speed, rate, arg0->timeStep);
            math_spring_to_target(&arg0->position.z, z, &arg0->positionVelocity.z, speed, rate, arg0->timeStep);
        }
    }
    if (arg0->actor->unk102 == 0 && !(arg0->pressedButtons & 0x10)) {
        if (sqrtf((arg0->position.x - arg0->lookAt.x) * (arg0->position.x - arg0->lookAt.x) + (arg0->position.y - arg0->lookAt.y) * (arg0->position.y - arg0->lookAt.y) + (arg0->position.z - arg0->lookAt.z) * (arg0->position.z - arg0->lookAt.z)) < 120.0f) {
            Vec3f dir;

            vector_get_direction(&arg0->lookAt, &arg0->position, &dir);
            arg0->position.x = arg0->lookAt.x + 120.0f * dir.x;
            arg0->position.y = arg0->lookAt.y + 120.0f * dir.y;
            arg0->position.z = arg0->lookAt.z + 120.0f * dir.z;
        }
    }
    if (arg0->position.y < arg0->unk35C + 30.0f) {
        arg0->position.y = arg0->unk35C + 30.0f;
    }
    arg0->yawOffset += (arg0->roll - arg0->yawOffset) * 0.15f;
    arg0->distance = sqrtf((arg0->position.x - arg0->lookAt.x) * (arg0->position.x - arg0->lookAt.x) + (arg0->position.z - arg0->lookAt.z) * (arg0->position.z - arg0->lookAt.z));
    arg0->targetHeight = arg0->height = arg0->position.y - arg0->baseY;
}

f32 math_angle_difference(f32, f32);
void camera_update_distance(void *);
void camera_update_height(void *);

void camera_move_follow(Camera *camera) {
    f32 previousVector[3];
    f32 currentVector[3];
    f32 previousYaw;
    f32 currentYaw;

    if (camera->motion != 4) {
        vector_subtract(&camera->position, &camera->previousLookAt, previousVector);
        vector_subtract(&camera->position, &camera->lookAt, currentVector);
        previousYaw = vector_get_yaw_degrees(previousVector);
        currentYaw = vector_get_yaw_degrees(currentVector);
        if (camera->actorMoved == 0) {
            camera->targetYawTurnFraction = 0.0f;
        } else if ((camera->availableModes & 0x100000) ||
                   ((camera->relativeYaw > 180.0f) &&
                    (camera->relativeYaw < 270.0f))) {
            camera->targetYawTurnFraction = 0.75f;
        } else {
            camera->targetYawTurnFraction = 0.5f;
        }
        math_spring_to_target(&camera->yawTurnFraction, camera->targetYawTurnFraction,
                        &camera->yawTurnFractionVelocity, 1.0f, 2.0f, camera->timeStep);
        camera->yaw += math_angle_difference(previousYaw, currentYaw) * camera->yawTurnFraction;
        camera->yawRadians = camera->yaw * 0.017453292f;
    }
    camera_update_distance(camera);
    camera_update_height(camera);
    camera_update_floor(camera);
}
