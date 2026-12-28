#include "types.h"
#include <PR/os_cont.h>
#include "game_functions.h"
#include "game_vec.h"
#include "game_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_156D70.c
 * Boundary evidence: docs/evidence/boundaries/game/game_object_seams.md
 */

typedef struct Game156160Record {
    u8 pad0[2];
    s16 field_2;
    f32 field_4;
    f32 field_8;
    u8 padC[0x18];
} Game156160Record;

extern Game156160Record D_800DC028[];


/* This unit's complete .data section, 0x80089550-0x80089552 plus end-of-object
 * padding to 0x80089560. Both functions of the unit read it and game_32740
 * writes it; see docs/evidence/boundaries/game/game_object_seams.md for why it
 * is defined here.
 */
s16 gCameraPointCount = 0;

void func_151298C0(Camera *arg0, s32 arg1) {
    if (gCameraPointCount != 0) {
        D_800DC028[arg0->viewIndex].field_2 = 0;
        D_800DC028[arg0->viewIndex].field_4 = -1.0f;
        D_800DC028[arg0->viewIndex].field_8 = 0.011111111f;
    }
}
void vector_scale(void *, f32, void *);
void vector_normalize_or_zero(void *, void *);
void math_spring_to_target(f32 *, f32, f32 *, f32, f32, f32);
s32 collision_triangle_height(f32, f32, s32, void *, f32 *);
void collision_query_ground_in_range(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
void camera_update_special_flags(u8 *);
void camera_ease_control_yaw(void *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void camera_move_fixed(Camera *actor) {
    f32 x;
    Vec3f direction;
    f32 z;
    f32 y;
    f32 distance;
    f32 surface;
    f32 dx;
    f32 dy;
    f32 dz;

    if (gCameraPointCount != 0 && actor->aiming == 0) {
        actor->unk_27C.x = actor->fixedPosition.x;
        actor->unk_27C.y = actor->fixedPosition.y;
        actor->unk_27C.z = actor->fixedPosition.z;
        vector_subtract(&actor->unk_27C, &actor->lookAt, &direction);
        vector_normalize_or_zero(&direction, &direction);
        dx = actor->lookAt.x - actor->unk_27C.x;
        dy = actor->lookAt.y - actor->unk_27C.y;
        dz = actor->lookAt.z - actor->unk_27C.z;
        distance = sqrtf(dx * dx + dy * dy + dz * dz);
        distance -= actor->fixedMaxDistance;
        if (distance < 0.0f) distance = 0.0f;
        vector_scale(&direction, distance, &direction);
        x = actor->unk_27C.x + direction.x;
        if (actor->unk_704 & 0xF) y = actor->unk_27C.y;
        else y = actor->unk_27C.y + direction.y * 1.2f;
        z = actor->unk_27C.z + direction.z;
        if (actor->snapUpdates != 0) {
            actor->position.x = x;
            actor->previousPosition.x = x;
            actor->positionVelocity.x = 0;
        } else {
            math_spring_to_target(&actor->position.x, x, &actor->positionVelocity.x,
                         1.0f, 3.0f, actor->timeStep);
        }
        if (actor->snapUpdates != 0) {
            actor->position.y = y;
            actor->previousPosition.y = y;
            actor->positionVelocity.y = 0;
        } else {
            math_spring_to_target(&actor->position.y, y, &actor->positionVelocity.y,
                         1.0f, 2.0f, actor->timeStep);
        }
        if (actor->snapUpdates != 0) {
            actor->position.z = z;
            actor->previousPosition.z = z;
            actor->positionVelocity.z = 0;
        } else {
            math_spring_to_target(&actor->position.z, z, &actor->positionVelocity.z,
                         1.0f, 3.0f, actor->timeStep);
        }
        camera_ease_control_yaw(actor);
        if (actor->snapUpdates != 0 || (actor->availableModes & 0x400000U) != 0 ||
            collision_triangle_height(actor->position.x, actor->position.z,
                         actor->floorTriangle, &actor->floorVertices, &actor->unk35C) == 0) {
            collision_query_ground_in_range(0, 0, &surface, (s32)&actor->waterY, (s32)&actor->attributes, 0,
                         actor->position.x, actor->position.y, actor->position.z, actor->position.y,
                         0, 0, -10000.0f, actor->position.y);
            if (actor->waterYOverride != -10000.0f) actor->waterY = actor->waterYOverride;
            camera_update_special_flags((u8 *)actor);
        }
        actor->targetFollowRate = 1.0f;
        actor->easedFollowRate = 1.0f;
        actor->targetYawFollowRate = 1.0f;
        actor->yawFollowRate = 1.0f;
        actor->targetFollowResponse = 2.0f;
        actor->easedFollowResponse = 2.0f;
        actor->targetYawFollowResponse = 2.0f;
        actor->yawFollowResponse = 2.0f;
    }
}
