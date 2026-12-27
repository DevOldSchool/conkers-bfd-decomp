#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_14F130.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

typedef struct Game14F130Actor {
    u8 pad00[0x40];
    f32 yaw;
    u8 pad44[0x38];
    u16 angle;
    u8 pad7E[0x266];
    s32 rotation;
} Game14F130Actor;
typedef struct Game14F130Target {
    u8 pad00[0x12];
    s16 angle;
    u8 pad14[0x14C];
    Vec3i position;
    u8 pad16C[0x20];
    f32 yaw;
    u8 pad190[0x23];
    u8 enabled;
} Game14F130Target;
typedef struct Game14F130Camera {
    u8 pad00[0x84];
    s32 flags84;
    u8 pad88[0x1B4];
    u8 instant;
    u8 pad23D;
    u8 mode;
    u8 pad23F[0xB9];
    Vec3i position, previousPosition;
    u8 pad310[0x5C];
    u16 *controls;
    u8 pad370[0xC];
    f32 yaw;
    u8 pad380[0x1C];
    f32 yawRadians;
    u8 pad3A0[0x30];
    Game14F130Actor *actor;
    Game14F130Target *target;
    u8 pad3D8[0x218];
    s32 flags5F0;
    u8 pad5F4[0xC];
    u8 fast;
    u8 pad601[0x97];
    s32 locked;
    u8 pad69C[0x118];
    f32 delta;
    u8 pad7B8[0x10];
    f32 yawVelocity;
    u8 pad7CC[0x1A0];
    f32 speed, limit;
    u8 pad974[8];
    f32 targetSpeed, targetLimit;
    u8 pad984[8];
    f32 speedVelocity, limitVelocity;
} Game14F130Camera;

void math_wrap_degrees_in_place(f32 *);
void math_spring_to_target(f32 *, f32, f32 *, f32, f32, f32);
void math_spring_angle_to_target(void *, f32, void *, f32, f32, f32);
void camera_update_height(void *);
void camera_update_distance(void *);
void camera_update_floor(void *);

void camera_move_behind_actor(Game14F130Camera *arg0, f32 arg1) {
    f32 angle;
    f32 speed;
    f32 limit;
    s32 mode;
    s32 active;
    Vec3i position;

    active = (arg0->flags5F0 & 0x10) != 0;
    if (active != 0) {
        active = (*arg0->controls & 0x10) != 0;
    }
    if (active == 0 && (gMultiplayer != 0 || (mode = arg0->mode) == 9 || mode == 0x3B) && arg0->target->enabled != 0) {
        if (gMultiplayer != 0) {
            arg0->targetSpeed = 5.0f;
            arg0->targetLimit = 8.0f;
            math_spring_to_target(&arg0->speed, 5.0f, &arg0->speedVelocity, 1.0f, 2.0f, arg0->delta);
            math_spring_to_target(&arg0->limit, arg0->targetLimit, &arg0->limitVelocity, 1.0f, 2.0f, arg0->delta);
            math_spring_angle_to_target(&arg0->yaw, arg0->actor->yaw - 180.0f, &arg0->yawVelocity, arg0->speed, arg0->limit, arg0->delta);
        } else {
            math_spring_angle_to_target(&arg0->yaw, arg0->actor->yaw - 180.0f, &arg0->yawVelocity, 5.0f, 8.0f, arg0->delta);
        }
        arg0->yawRadians = arg0->yaw * 0.017453292f;
    } else if (arg0->locked == 0) {
        angle = ((arg0->actor->yaw + (f32) (u32) arg0->actor->angle * 0.0054931640625f) - 180.0f) - arg1;
        if (active != 0 && arg0->mode != 0x1C) {
            angle -= (f32) (arg0->actor->rotation >> 16) * 0.02f;
        }
        mode = arg0->mode;
        if (mode == 9 || mode == 0x38 || mode == 0x39 || mode == 0x37 || mode == 0x3B || mode == 0x12) {
            angle -= (f32) arg0->target->angle * 0.0054931640625f;
        }
        math_wrap_degrees_in_place(&angle);
        if (arg0->instant != 0) {
            if (arg0->target->yaw != 999.0f) {
                arg0->yaw = arg0->target->yaw;
                position = arg0->target->position;
                arg0->position = position;
                arg0->previousPosition = position;
                arg0->target->yaw = 999.0f;
            } else {
                arg0->yaw = angle;
            }
            arg0->yawVelocity = 0.0f;
        } else {
            if (active != 0 || arg0->fast != 0) {
                speed = 4.0f;
                limit = 6.0f;
            } else {
                mode = arg0->mode;
                if ((mode == 9 && gMultiplayer != 0) || mode == 0x38 || mode == 0x39 || mode == 0x37 || mode == 0x3B || mode == 0x12) {
                    speed = 2.0f;
                    limit = 6.0f;
                } else if (arg0->flags84 & 0x200000) {
                    speed = 1.0f;
                    limit = 2.8f;
                } else {
                    speed = 0.75f;
                    limit = 2.2f;
                }
            }
            if (gFrameTimeDivisor == 0) {
                math_spring_angle_to_target(&arg0->yaw, angle, &arg0->yawVelocity, speed, limit, arg0->delta);
            }
        }
        arg0->yawRadians = arg0->yaw * 0.017453292f;
    }
    camera_update_floor(arg0);
    camera_update_distance(arg0);
    camera_update_height(arg0);
}
