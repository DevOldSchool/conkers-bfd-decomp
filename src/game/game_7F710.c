#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_7F710.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct Game7F710MotionController {
    u8 pad0[0x6B];
    u8 mode;
    s16 targetX;
    s16 targetY;
    s16 targetZ;
} Game7F710MotionController;

typedef struct Game7F710MotionObject {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
    f32 speed;
    f32 gravity;
    f32 timer;
    u8 pad2C[0x57];
    s8 field83;
    u8 pad84[0x29];
    s8 inWater;
    u8 padAE[0x6A];
    f32 threshold;
    u8 pad11C[0xB0];
    f32 cachedY;
    u8 pad1D0[0x14C];
    Game7F710MotionController *controller;
} Game7F710MotionObject;

void actor_play_animation(Game7F710MotionObject *, u16, f32, f32, f32, f32, s32);
void actor_apply_gravity(Game7F710MotionObject *);

void func_15052260(Game7F710MotionObject *arg0) {
    Game7F710MotionController *controller;
    f32 factor;

    controller = arg0->controller;
    if (controller->mode == 1 || controller->mode == 3) {
        factor = 0.4f;
    } else {
        factor = 1.0f;
    }
    arg0->cachedY = arg0->y;
    if (controller->mode < 4) {
        arg0->x = arg0->x + ((f32)controller->targetX - arg0->x) * factor;
        arg0->y = arg0->y + ((f32)(controller->targetY - 0x50) - arg0->y) * factor;
        arg0->z = arg0->z + ((f32)controller->targetZ - arg0->z) * factor;
        actor_play_animation(arg0, 0x14, 1.0f, 6.0f, 0.0f, 0.0f, 0);
        arg0->speed = -10.0f;
    } else {
        if ((s32)arg0->timer == 0) {
            controller->mode = 0;
        } else {
            actor_play_animation(arg0, 0x38, 1.0f, 6.0f, 0.0f, 0.0f, 0);
        }
        actor_apply_gravity(arg0);
    }
    arg0->gravity = 6.2f;
    if (arg0->y < arg0->threshold) {
        arg0->gravity = 0.0f;
        arg0->speed = 0.0f;
        arg0->controller->mode = 0;
        arg0->field83 = 0;
        arg0->inWater = 1;
    }
}
typedef struct {
    u8 unk_0[0x95];
    s8 climbZone;
} SwimExitExtension;

typedef struct {
    u8 unk_0[0x24];
    f32 gravity;
    u8 unk_28[0x14];
    f32 xz_velocity;
    u8 unk_40[0x41];
    s8 counter3;
    u8 unk_82[1];
    s8 counter5;
    u8 unk_84[5];
    s8 disable_run;
    u8 unk_8A[0x23];
    s8 in_water;
    u8 unk_AE[4];
    s16 airUsedTicks;
    u8 unk_B4[4];
    f32 pitch;
    u8 unk_BC[0x10E];
    u8 health;
    u8 unk_1CB[0x151];
    SwimExitExtension *extension;
} SwimExitActor;

void player_leave_water(SwimExitActor *actor) {
    actor->airUsedTicks = 0;
    actor->extension->climbZone = 0;
    if (actor->health != 0) {
        actor->counter3 = 0;
        actor->counter5 = 0;
        actor->disable_run = 6;
    }
    actor->in_water = 0;
    actor->gravity = 4.0f;
    actor->pitch = 0.0f;
    actor->xz_velocity = 15.0f;
}
void func_15052458(s32 arg0) {

}
void actor_remove(u8 *arg0, s32 arg1);

void func_15052464(u8 *arg0) {
    if (arg0[0x1CA] == 0) {
        actor_remove(arg0, 1);
    }
}

void func_15052490(Actor *arg0, u16 arg1, f32 arg2, f32 arg3) {
    u16 facingAngle;

    facingAngle = arg0->facingAngle;
    arg3 *= gActorTimeStep;
    arg0->yaw = (f32) ((f32) (facingAngle + 0x4000) * 0.005493164f);
    if (((arg1 - facingAngle) + 0x4000) & 0x8000) {
        arg0->pitch = (arg0->pitch - (arg2 * arg3));
        return;
    }
    arg0->pitch = (arg0->pitch + (arg2 * arg3));
}
void func_1505250C(Actor *arg0, s32 arg1) {
    s16 temp_v0;
    s16 rootOffsetY;

    temp_v0 = arg0->targetRootOffsetY;
    rootOffsetY = arg0->rootOffsetY;
    if (temp_v0 != rootOffsetY) {
        if (rootOffsetY < temp_v0) {
            arg0->rootOffsetY = (s16) (rootOffsetY + ((s32) (temp_v0 - rootOffsetY) / 12) + 1);
            if (temp_v0 < arg0->rootOffsetY) {
                arg0->rootOffsetY = temp_v0;
            }
        } else {
            arg0->rootOffsetY = (s16) ((rootOffsetY + ((s32) (temp_v0 - rootOffsetY) / 12)) - 1);
            if (arg0->rootOffsetY < temp_v0) {
                arg0->rootOffsetY = temp_v0;
            }
        }
    }
}
