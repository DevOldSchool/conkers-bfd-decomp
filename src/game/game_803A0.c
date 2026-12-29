#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_803A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 */

/* Call context: actor_play_animation: unique active project prototype */
void actor_play_animation(u8 *, u16, f32, f32, f32, f32, s32);

void func_15052EF0(Actor *arg0) {
    arg0->immune = 0x64;
    arg0->yaw = ((f32)(s16)(arg0->facingAngle + 0x4000) * 0.005493164f);
    actor_play_animation((u8 *)arg0, 0, 1.0f, 0.0f, 0.0f, 0.0f, 0);
}

void func_15052F58(s32 arg0, s32 scriptKey) {
    Actor *temp_v0;

    temp_v0 = &gActors[arg0];
    temp_v0->carriedActor = 0;
    temp_v0->scriptCommand = 0;
    temp_v0->scriptKey = scriptKey;
}
ActorAttachment *actor_first_attachment(Actor *);
void actor_event_play_channel2_to_1800(void);
s32 actor_add_attachment_set(s32, s32, f32, s32);
void actor_remove(u8 *, s32);
void actor_fade(Actor *, u8, u8, u8, u8);

s32 func_15052F9C(Actor *arg0, f32 arg1, s32 parentJoint, s32 arg3, s32 arg4,
                  s32 scriptKey, s32 immune, s32 hitRuleSet, s32 arg8, s32 arg9) {
    Actor *actor;
    s32 subtype;
    s32 removeOwner;
    ActorAttachment *info;

    removeOwner = 0;
    subtype = -1;
    if (arg0->id == 0x48) {
        info = actor_first_attachment(arg0);
        if (info != NULL) {
            subtype = info->id;
        }
    }
    actor = &gActors[arg0->owner];
    if (arg8 != 0 || (actor->y_position < arg0->y_position + arg1 * arg0->y_scale && actor->y_velocity < 0.0f)) {
        arg0->carriedActor = arg0->owner + 100;
        if (arg9 != 0) {
            gActorEventParameter = arg9;
            actor_event_play_channel2_to_1800();
        }
        actor->fallStartY = actor->y_position;
        actor->moveAngle = arg0->facingAngle;
        actor->extension->pullTicks = 0;
        if (arg0->interaction_state == 0x20) {
            // RULE-EXCEPTION: frame, the reference reserves a home at 0x34 above mode (sw $v1,0x30($sp) at 0x15053118) that no instruction touches; an unused local fills it too, and without one mode moves to 0x34 (score 8)
            f32 scale;
            s32 mode;

            actor->y_velocity = 0.0f;
            mode = 2;
            arg0->y_velocity = 0.0f;
            if (arg0->id == 0x48) {
                if (subtype == 0x7A) {
                    arg0->parentIndexPlusOne = arg0->owner + 1;
                    arg0->parentJoint = parentJoint;
                    arg0->unk101 |= arg3;
                    actor_play_animation((u8 *)actor, 5, 1.0f, 0.0f, 0.0f, 0.0f, 0);
                    actor_add_attachment_set((s32)actor, 0x79, 1.0f, 0);
                    removeOwner = 1;
                }
            } else {
                arg0->y_scale = 0.75f;
                actor->y_position = arg0->y_position;
                mode = 1;
                if (gLevel == LEVEL_THE_WINDMILL) {
                    mode = 0x81;
                }
            }
            actor->facingAngle = actor->targetAngle = actor->moveAngle = arg0->facingAngle;
            scale = 0.0054931640625f;
            actor->yaw = (f32)(s16)(actor->facingAngle + 0x4000) * scale;
            actor->extension->transport = mode;
            actor->counter5 = 0;
            actor->disable_run = 0;
        } else {
            actor->parentIndexPlusOne = gDebugActorIndex + 1;
            actor->parentJoint = parentJoint;
            actor->unk101 |= arg3;
            actor->disable_run = 0;
        }
        actor->immune = immune;
        actor->hitRuleSet = hitRuleSet;
        actor->extension->jumpOnActor = 0;
        arg0->scriptKey = scriptKey;
        arg0->scriptCommand = 0;
        if (arg4 != 0) {
            actor_fade(actor, 1, 0, 0, 0);
            actor->unk101 |= 0x40;
        }
    }
    if (removeOwner != 0) {
        actor_remove((u8 *)arg0, 0);
    }
    // RULE-EXCEPTION: falls off the end, the reference sets no return value before its epilogue at 0x1505326C, but func_150D7928 tests $v0 right after the call (beql at 0x150D7CC0)
}

void func_1505327C(Actor *arg0, f32 arg1, f32 gravity, s32 scriptKey, s32 arg4) {
    f32 (*source)[4];
    Actor *actor;
    Vec3f position;
    ActorExtension *object;

    actor = &gActors[arg0->owner];
    if (actor->disable_run != 0 || actor->stunned != 0) {
        return;
    }
    object = actor->extension;
    if (object == NULL || object->liftMode == 0) {
        actor->immune = 0xFF;
        actor->y_velocity = arg1;
        actor->gravity = gravity;
        actor->counter5 = 0xFF;
        actor->disable_run = 0xFF;
        actor->moveAngle = arg0->facingAngle;
        arg0->scriptKey = scriptKey;
        arg0->scriptCommand = 0;
        actor_play_animation((u8 *)actor, 0x32, 1.3f, 4.0f, 0.0f, 0.0f, 0);
        gActors[arg0->owner].extension->pullTicks = 0x46;
        gActors[arg0->owner].extension->pullX = arg0->x_position;
        gActors[arg0->owner].extension->pullZ = arg0->z_position;
        if (arg0->jointMatrices != NULL && arg4 != -1) {
            source = arg0->jointMatrices[arg4];
            matrix_fixed_get_translation(&position, (struct Game71240TransformSource *)source);
            gActors[arg0->owner].extension->pullX = position.x;
            gActors[arg0->owner].extension->pullZ = position.z;
        }
        gActors[arg0->owner].extension->jumpOnActor = 1;
    }
}
