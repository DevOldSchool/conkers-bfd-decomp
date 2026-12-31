#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/players/player_lift_and_actor_motion.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct LiftController {
    u8 unk_0[0x6B];
    u8 mode;
    s16 targetX;
    s16 targetY;
    s16 targetZ;
} LiftController;

typedef struct LiftActor {
    u8 unk_0[0x14];
    f32 x;
    f32 y;
    f32 z;
    f32 yVelocity;
    f32 gravity;
    f32 heightAboveGround;
    u8 unk_2C[0x57];
    s8 counter5;
    u8 unk_84[0x29];
    s8 inWater;
    u8 unk_AE[0x6A];
    f32 waterY;
    u8 unk_11C[0xB0];
    f32 fallStartY;
    u8 unk_1D0[0x14C];
    LiftController *controller;
} LiftActor;

void actor_play_animation(LiftActor *, u16, f32, f32, f32, f32, s32);
void actor_apply_gravity(LiftActor *);

void player_update_lift_motion(LiftActor *actor) {
    LiftController *controller;
    f32 factor;

    controller = actor->controller;
    if (controller->mode == 1 || controller->mode == 3) {
        factor = 0.4f;
    } else {
        factor = 1.0f;
    }
    actor->fallStartY = actor->y;
    if (controller->mode < 4) {
        actor->x = actor->x + ((f32)controller->targetX - actor->x) * factor;
        actor->y = actor->y + ((f32)(controller->targetY - 0x50) - actor->y) * factor;
        actor->z = actor->z + ((f32)controller->targetZ - actor->z) * factor;
        actor_play_animation(actor, 0x14, 1.0f, 6.0f, 0.0f, 0.0f, 0);
        actor->yVelocity = -10.0f;
    } else {
        if ((s32)actor->heightAboveGround == 0) {
            controller->mode = 0;
        } else {
            actor_play_animation(actor, 0x38, 1.0f, 6.0f, 0.0f, 0.0f, 0);
        }
        actor_apply_gravity(actor);
    }
    actor->gravity = 6.2f;
    if (actor->y < actor->waterY) {
        actor->gravity = 0.0f;
        actor->yVelocity = 0.0f;
        actor->controller->mode = 0;
        actor->counter5 = 0;
        actor->inWater = 1;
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
void actor_state_6_noop(s32 actor) {

}
void actor_remove(u8 *arg0, s32 arg1);

void actor_remove_if_dead(u8 *actor) {
    if (actor[0x1CA] == 0) {
        actor_remove(actor, 1);
    }
}

void actor_pitch_by_travel_direction(Actor *actor, u16 travelAngle, f32 speed, f32 rate) {
    u16 facingAngle;

    facingAngle = actor->facingAngle;
    rate *= gActorTimeStep;
    actor->yaw = (f32) ((f32) (facingAngle + 0x4000) * 0.005493164f);
    if (((travelAngle - facingAngle) + 0x4000) & 0x8000) {
        actor->pitch = (actor->pitch - (speed * rate));
        return;
    }
    actor->pitch = (actor->pitch + (speed * rate));
}
void actor_approach_root_offset(Actor *actor, s32 arg1) {
    s16 target;
    s16 rootOffsetY;

    target = actor->targetRootOffsetY;
    rootOffsetY = actor->rootOffsetY;
    if (target != rootOffsetY) {
        if (rootOffsetY < target) {
            actor->rootOffsetY = (s16) (rootOffsetY + ((s32) (target - rootOffsetY) / 12) + 1);
            if (target < actor->rootOffsetY) {
                actor->rootOffsetY = target;
            }
        } else {
            actor->rootOffsetY = (s16) ((rootOffsetY + ((s32) (target - rootOffsetY) / 12)) - 1);
            if (actor->rootOffsetY < target) {
                actor->rootOffsetY = target;
            }
        }
    }
}
