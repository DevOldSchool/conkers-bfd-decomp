#include "types.h"
#include "game_functions.h"
#include "game_vec.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_14F8F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

typedef struct Game14F8F0Actor {
    u8 pad0[0x84];
    s32 flags;
    u8 pad88[0x54];
    s32 state;
    u8 padE0[0x15C];
    u8 locked;
    u8 pad23D[0x5B];
    s16 enabled;
    u8 pad29A[0x22];
    Vec3f first;
    f32 second[3];
    u8 pad2D4[0x24];
    Vec3f origin;
    u8 pad304[0x40];
    f32 height;
    f32 targetHeight;
    u8 pad34C[8];
    f32 baseY;
    u8 pad358[4];
    f32 floor;
    u8 pad360[0xA];
    u16 pressedButtons;
    u16 *controller;
    f32 distance;
    f32 targetDistance;
    u8 pad378[4];
    f32 yaw;
    u8 pad380[0x10];
    f32 relativeYaw;
    u8 pad394[8];
    f32 yawRadians;
    u8 pad3A0[0x20];
    Vec3f velocity;
    u8 pad3CC[4];
    Actor *owner;
    u8 pad3D4[8];
    f32 swimLockedYaw;
    u8 pad3E0[8];
    u8 collisionFree;
    u8 pad3E9[0x1FF];
    f32 yawOffset;
    f32 roll;
    s32 field5F0;
    u8 pad5F4[0x1C0];
    f32 timeStep;
    u8 pad7B8[0xB4];
    f32 pitchOverride;
    u8 pad870[0x64];
    f32 targetYawTurnFraction;
    f32 yawTurnFractionVelocity;
    f32 yawTurnFraction;
} Game14F8F0Actor;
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
Vec3f D_800894C8 = { 0.0f, 0.0f, 0.0f };

void camera_move_swim(Game14F8F0Actor *arg0) {
    Vec3f offset;
    f32 horizontal;
    f32 yaw;
    f32 pitch;
    f32 sinYaw;
    f32 cosYaw;

    offset = D_800894C8;
    yaw = (arg0->owner->yaw + 90.0f) * 0.017453292f;
    camera_update_floor(arg0);
    if (!(arg0->field5F0 & 1) && arg0->owner->unk102 == 0) {
        yaw = arg0->yawRadians - 1.5707964f;
    }
    if (arg0->pitchOverride != 999.0f) {
        pitch = arg0->pitchOverride;
    } else if (arg0->owner->health == 0) {
        pitch = 0.0f;
    } else {
        pitch = (arg0->owner->unk102 ? 10.0f : 0.0f) + arg0->owner->pitch;
    }
    if (arg0->owner->unk102) {
        pitch *= 0.5f;
    }
    pitch = (pitch < -88.0f) ? -88.0f : (pitch > 88.0f) ? 88.0f : pitch;
    if (fabsf(gSwimCameraPitch - pitch) < 10.0f) {
        pitch = gSwimCameraPitch;
    } else {
        gSwimCameraPitch = pitch;
    }
    pitch *= 0.017453292f;
    camera_update_relative_yaw((Camera *)arg0);
    if (*arg0->controller & 0x10) {
        offset.x = 150.0f;
    } else {
        offset.x = arg0->targetDistance;
    }
    if (arg0->owner->unk102 != 0 && arg0->collisionFree == 0 && arg0->distance < arg0->targetDistance) {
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
    // on halfword 0x290, `*arg0->controller & 0x10` or `arg0->owner->unk102`, around these three statements; its else arm
    // takes both values from the old arg0->swimLockedYaw.
    if (1) {
        sinYaw = sinf(yaw);
        cosYaw = cosf(yaw);
        arg0->swimLockedYaw = yaw;
    }
    offset.z = -offset.x * sinYaw;
    offset.x = offset.x * cosYaw;
    offset.y = (offset.y < -200.0f) ? -200.0f : (offset.y > 200.0f) ? 200.0f : offset.y;
    offset.x += arg0->first.x;
    offset.y += arg0->first.y;
    offset.z += arg0->first.z;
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
        if (arg0->locked) {
            arg0->origin.x = x;
            arg0->origin.y = y;
            arg0->origin.z = z;
            arg0->velocity.x = 0.0f;
            arg0->velocity.y = 0.0f;
            arg0->velocity.z = 0.0f;
        } else {
            speed *= 2.0f;
            rate *= 2.0f;
            if (arg0->owner->unk102 != 0) {
                speed *= 2.0f;
                rate *= 2.0f;
            }
            math_spring_to_target(&arg0->origin.x, x, &arg0->velocity.x, speed, rate, arg0->timeStep);
            math_spring_to_target(&arg0->origin.y, y, &arg0->velocity.y, speed, rate, arg0->timeStep);
            math_spring_to_target(&arg0->origin.z, z, &arg0->velocity.z, speed, rate, arg0->timeStep);
        }
    }
    if (arg0->owner->unk102 == 0 && !(arg0->pressedButtons & 0x10)) {
        if (sqrtf((arg0->origin.x - arg0->first.x) * (arg0->origin.x - arg0->first.x) + (arg0->origin.y - arg0->first.y) * (arg0->origin.y - arg0->first.y) + (arg0->origin.z - arg0->first.z) * (arg0->origin.z - arg0->first.z)) < 120.0f) {
            Vec3f dir;

            vector_get_direction(&arg0->first, &arg0->origin, &dir);
            arg0->origin.x = arg0->first.x + 120.0f * dir.x;
            arg0->origin.y = arg0->first.y + 120.0f * dir.y;
            arg0->origin.z = arg0->first.z + 120.0f * dir.z;
        }
    }
    if (arg0->origin.y < arg0->floor + 30.0f) {
        arg0->origin.y = arg0->floor + 30.0f;
    }
    arg0->yawOffset += (arg0->roll - arg0->yawOffset) * 0.15f;
    arg0->distance = sqrtf((arg0->origin.x - arg0->first.x) * (arg0->origin.x - arg0->first.x) + (arg0->origin.z - arg0->first.z) * (arg0->origin.z - arg0->first.z));
    arg0->targetHeight = arg0->height = arg0->origin.y - arg0->baseY;
}

f32 math_angle_difference(f32, f32);
void camera_update_distance(void *);
void camera_update_height(void *);

void camera_move_follow(Game14F8F0Actor *camera) {
    f32 sp44[3];
    f32 sp38[3];
    f32 sp34;
    f32 sp30;

    if (camera->state != 4) {
        vector_subtract(&camera->origin, camera->second, sp44);
        vector_subtract(&camera->origin, &camera->first, sp38);
        sp34 = vector_get_yaw_degrees(sp44);
        sp30 = vector_get_yaw_degrees(sp38);
        if (camera->enabled == 0) {
            camera->targetYawTurnFraction = 0.0f;
        } else if ((camera->flags & 0x100000) ||
                   ((camera->relativeYaw > 180.0f) &&
                    (camera->relativeYaw < 270.0f))) {
            camera->targetYawTurnFraction = 0.75f;
        } else {
            camera->targetYawTurnFraction = 0.5f;
        }
        math_spring_to_target(&camera->yawTurnFraction, camera->targetYawTurnFraction,
                        &camera->yawTurnFractionVelocity, 1.0f, 2.0f, camera->timeStep);
        camera->yaw += math_angle_difference(sp34, sp30) * camera->yawTurnFraction;
        camera->yawRadians = camera->yaw * 0.017453292f;
    }
    camera_update_distance(camera);
    camera_update_height(camera);
    camera_update_floor(camera);
}
