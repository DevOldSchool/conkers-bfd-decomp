#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/actors/actor_catch_and_launch.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 */

/* Call context: actor_play_animation: unique active project prototype */
void actor_play_animation(u8 *, u16, f32, f32, f32, f32, s32);

void actor_refresh_immunity_and_pose(Actor *actor) {
    actor->immune = 0x64;
    actor->yaw = ((f32)(s16)(actor->facingAngle + 0x4000) * 0.005493164f);
    actor_play_animation((u8 *)actor, 0, 1.0f, 0.0f, 0.0f, 0.0f, 0);
}

void actor_clear_passenger_and_set_script(s32 index, s32 scriptKey) {
    Actor *carrier;

    carrier = &gActors[index];
    carrier->carriedActor = 0;
    carrier->scriptCommand = 0;
    carrier->scriptKey = scriptKey;
}
ActorAttachment *actor_first_attachment(Actor *);
void actor_event_play_channel2_to_1800(void);
s32 actor_add_attachment_set(s32, s32, f32, s32);
void actor_remove(u8 *, s32);
void actor_fade(Actor *, u8, u8, u8, u8);

s32 actor_catch_owner(Actor *carrier, f32 catchHeight, s32 parentJoint, s32 attachmentFlags, s32 fadeOwner,
                  s32 scriptKey, s32 immune, s32 hitRuleSet, s32 forceCatch, s32 eventParameter) {
    Actor *owner;
    s32 subtype;
    s32 removeCarrier;
    ActorAttachment *info;

    removeCarrier = 0;
    subtype = -1;
    if (carrier->id == 0x48) {
        info = actor_first_attachment(carrier);
        if (info != NULL) {
            subtype = info->id;
        }
    }
    owner = &gActors[carrier->owner];
    if (forceCatch != 0 ||
         (owner->y_position < carrier->y_position + catchHeight * carrier->y_scale && owner->y_velocity < 0.0f)) {
        carrier->carriedActor = carrier->owner + 100;
        if (eventParameter != 0) {
            gActorEventParameter = eventParameter;
            actor_event_play_channel2_to_1800();
        }
        owner->fallStartY = owner->y_position;
        owner->moveAngle = carrier->facingAngle;
        owner->extension->pullTicks = 0;
        if (carrier->interaction_state == 0x20) {
            // RULE-EXCEPTION: frame, the reference reserves a home at 0x34 above mode (sw $v1,0x30($sp) at 0x15053118) that no instruction touches; an unused local fills it too, and without one mode moves to 0x34 (score 8)
            f32 scale;
            s32 mode;

            owner->y_velocity = 0.0f;
            mode = 2;
            carrier->y_velocity = 0.0f;
            if (carrier->id == 0x48) {
                if (subtype == 0x7A) {
                    carrier->parentIndexPlusOne = carrier->owner + 1;
                    carrier->parentJoint = parentJoint;
                    carrier->unk101 |= attachmentFlags;
                    actor_play_animation((u8 *)owner, 5, 1.0f, 0.0f, 0.0f, 0.0f, 0);
                    actor_add_attachment_set((s32)owner, 0x79, 1.0f, 0);
                    removeCarrier = 1;
                }
            } else {
                carrier->y_scale = 0.75f;
                owner->y_position = carrier->y_position;
                mode = 1;
                if (gLevel == LEVEL_THE_WINDMILL) {
                    mode = 0x81;
                }
            }
            owner->facingAngle = owner->targetAngle = owner->moveAngle = carrier->facingAngle;
            scale = 0.0054931640625f;
            owner->yaw = (f32)(s16)(owner->facingAngle + 0x4000) * scale;
            owner->extension->transport = mode;
            owner->counter5 = 0;
            owner->disable_run = 0;
        } else {
            owner->parentIndexPlusOne = gDebugActorIndex + 1;
            owner->parentJoint = parentJoint;
            owner->unk101 |= attachmentFlags;
            owner->disable_run = 0;
        }
        owner->immune = immune;
        owner->hitRuleSet = hitRuleSet;
        owner->extension->jumpOnActor = 0;
        carrier->scriptKey = scriptKey;
        carrier->scriptCommand = 0;
        if (fadeOwner != 0) {
            actor_fade(owner, 1, 0, 0, 0);
            owner->unk101 |= 0x40;
        }
    }
    if (removeCarrier != 0) {
        actor_remove((u8 *)carrier, 0);
    }
    // RULE-EXCEPTION: falls off the end, the reference sets no return value before its epilogue at 0x1505326C, but actor_update_transport tests $v0 right after the call (beql at 0x150D7CC0)
}

void actor_launch_owner(Actor *carrier, f32 verticalSpeed, f32 gravity, s32 scriptKey, s32 joint) {
    f32 (*source)[4];
    Actor *owner;
    Vec3f position;
    ActorExtension *state;

    owner = &gActors[carrier->owner];
    if (owner->disable_run != 0 || owner->stunned != 0) {
        return;
    }
    state = owner->extension;
    if (state == NULL || state->liftMode == 0) {
        owner->immune = 0xFF;
        owner->y_velocity = verticalSpeed;
        owner->gravity = gravity;
        owner->counter5 = 0xFF;
        owner->disable_run = 0xFF;
        owner->moveAngle = carrier->facingAngle;
        carrier->scriptKey = scriptKey;
        carrier->scriptCommand = 0;
        actor_play_animation((u8 *)owner, 0x32, 1.3f, 4.0f, 0.0f, 0.0f, 0);
        gActors[carrier->owner].extension->pullTicks = 0x46;
        gActors[carrier->owner].extension->pullX = carrier->x_position;
        gActors[carrier->owner].extension->pullZ = carrier->z_position;
        if (carrier->jointMatrices != NULL && joint != -1) {
            source = carrier->jointMatrices[joint];
            matrix_fixed_get_translation(&position, (struct Game71240TransformSource *)source);
            gActors[carrier->owner].extension->pullX = position.x;
            gActors[carrier->owner].extension->pullZ = position.z;
        }
        gActors[carrier->owner].extension->jumpOnActor = 1;
    }
}
