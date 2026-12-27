#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_14F580.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

void func_15122980(Camera *);

void func_151220D0(Camera *camera) {
    f32 vector[3];
    f32 temp_fv0;

    if (!(camera->controller->button & 4)) {
        vector_subtract((u8 *)&camera->position, (u8 *)&camera->lookAt, vector);
        vector[0] += camera->previousLookAt.x - camera->lookAt.x;
        vector[2] += camera->previousLookAt.z - camera->lookAt.z;
        temp_fv0 = func_15048FC8(&vector[0]);
        camera->yaw = temp_fv0;
        camera->yawRadians = temp_fv0 * 0.017453292f;
    }
    func_15122980(camera);
}
f32 func_15048C30(f32);
void math_spring_angle_to_target(void *, f32, void *, f32, f32, f32);
void func_15125330(void *);
void func_15123A54(void *);
void func_1512A390(void *);
void func_1512E140(void *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_15122170(Camera *camera) {
    f32 deltaZ;
    f32 deltaX;
    f32 distance;
    f32 angle;
    f32 heading;
    f32 *point;
    s32 flags;

    if (camera->controller->button & 4) {
        func_15122980(camera);
        return;
    }
    camera->panButtonYaw -= camera->panButtonYaw * 0.08f;
    camera->unk_6C4 = 0.0f;
    func_15125330(camera);
    point = (f32 *)camera->activeFacedPoint;
    if (point == 0) {
        func_15122980(camera);
        return;
    }
    deltaX = point[0] - camera->lookAt.x;
    deltaZ = point[2] - camera->lookAt.z;
    distance = sqrtf(deltaX * deltaX + deltaZ * deltaZ);
    if (distance == 0.0f) {
        func_15122980(camera);
        return;
    }
    angle = func_15048C30(-deltaX / distance);
    if (deltaZ > 0.0f) {
        heading = 270.0f - angle * 57.295776f;
    } else {
        heading = angle * 57.295776f + 90.0f;
    }
    heading += -90.0f + camera->panButtonYaw;
    while (heading < 0.0f) {
        heading += 360.0f;
    }
    while (heading > 360.0f) {
        heading -= 360.0f;
    }
    if (camera->unk698 == 0) {
        if (camera->snapUpdates != 0) {
            camera->autoRotateVelocity = 0.0f;
            camera->yaw = heading;
        } else {
            flags = camera->availableModes;
            if (flags & 0x40000000) {
                math_spring_angle_to_target(&camera->yaw, heading, &camera->autoRotateVelocity,
                    3.0f, 6.0f, camera->timeStep);
            } else if (flags & 0x04000000) {
                math_spring_angle_to_target(&camera->yaw, heading, &camera->autoRotateVelocity,
                    3.0f, 6.0f, camera->timeStep);
            } else {
                math_spring_angle_to_target(&camera->yaw, heading, &camera->autoRotateVelocity,
                    1.5f, 2.0f, camera->timeStep);
            }
        }
        camera->yawRadians = camera->yaw * 0.017453292f;
    }
    func_1512A390(camera);
    func_15123A54(camera);
    func_1512E140(camera);
    if (camera->availableModes & 0x40000000) {
        func_15123A54(camera);
        camera->targetVerticalOffset = 30.0f;
        func_1512E140(camera);
    }
}
