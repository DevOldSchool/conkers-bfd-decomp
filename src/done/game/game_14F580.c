#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_14F580.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

void func_15122980(void *);

void func_151220D0(struct108 *arg0) {
    f32 vector[3];
    f32 temp_fv0;

    if (!(arg0->controller->button & 4)) {
        func_15048F90((u8 *)&arg0->position, (u8 *)&arg0->lookAt, vector);
        vector[0] += arg0->previousLookAt.x - arg0->lookAt.x;
        vector[2] += arg0->previousLookAt.z - arg0->lookAt.z;
        temp_fv0 = func_15048FC8(&vector[0]);
        arg0->yaw = temp_fv0;
        arg0->yawRadians = temp_fv0 * 0.017453292f;
    }
    func_15122980(arg0);
}
f32 func_15048C30(f32);
void func_15049688(void *, f32, void *, f32, f32, f32);
void func_15125330(void *);
void func_15123A54(void *);
void func_1512A390(void *);
void func_1512E140(void *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_15122170(struct108 *arg0) {
    f32 deltaZ;
    f32 deltaX;
    f32 distance;
    f32 angle;
    f32 heading;
    f32 *point;
    s32 flags;

    if (arg0->controller->button & 4) {
        func_15122980(arg0);
        return;
    }
    arg0->PanButtonAddOn -= arg0->PanButtonAddOn * 0.08f;
    arg0->unk_6C4 = 0.0f;
    func_15125330(arg0);
    point = (f32 *)arg0->activeFacedPoint;
    if (point == 0) {
        func_15122980(arg0);
        return;
    }
    deltaX = point[0] - arg0->lookAt.x;
    deltaZ = point[2] - arg0->lookAt.z;
    distance = sqrtf(deltaX * deltaX + deltaZ * deltaZ);
    if (distance == 0.0f) {
        func_15122980(arg0);
        return;
    }
    angle = func_15048C30(-deltaX / distance);
    if (deltaZ > 0.0f) {
        heading = 270.0f - angle * 57.295776f;
    } else {
        heading = angle * 57.295776f + 90.0f;
    }
    heading += -90.0f + arg0->PanButtonAddOn;
    while (heading < 0.0f) {
        heading += 360.0f;
    }
    while (heading > 360.0f) {
        heading -= 360.0f;
    }
    if (arg0->unk698 == 0) {
        if (arg0->snapUpdates != 0) {
            arg0->AutoRotateAngleVel = 0.0f;
            arg0->yaw = heading;
        } else {
            flags = arg0->unk84;
            if (flags & 0x40000000) {
                func_15049688(&arg0->yaw, heading, &arg0->AutoRotateAngleVel,
                    3.0f, 6.0f, arg0->timeStep);
            } else if (flags & 0x04000000) {
                func_15049688(&arg0->yaw, heading, &arg0->AutoRotateAngleVel,
                    3.0f, 6.0f, arg0->timeStep);
            } else {
                func_15049688(&arg0->yaw, heading, &arg0->AutoRotateAngleVel,
                    1.5f, 2.0f, arg0->timeStep);
            }
        }
        arg0->yawRadians = arg0->yaw * 0.017453292f;
    }
    func_1512A390(arg0);
    func_15123A54(arg0);
    func_1512E140(arg0);
    if (arg0->unk84 & 0x40000000) {
        func_15123A54(arg0);
        arg0->targetVerticalOffset = 30.0f;
        func_1512E140(arg0);
    }
}
