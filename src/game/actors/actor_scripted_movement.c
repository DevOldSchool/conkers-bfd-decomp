#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/actors/actor_scripted_movement.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

void cutscene_move_actor(void *, s32, s32);
s32 cutscene_controls_actor(void *);
void actor_consume_task_requests(Actor *);
s32 actor_check_death(u8 *);
void actor_run_script_movement(u8 *);
void actor_update_stunned(u8 *, f32);
void actor_update_physics(Actor *);
void particle_emitter_create_at_actor_joint(s32, s32, s32, s32, u8, s32);
void actor_approach_target_scale(Actor *);
void actor_update_scripted_model(u8 *);
void actor_update_carried(u8 *);
void actor_test_pick_up();

void actor_update_scripted_movement(Actor *owner) {
    s32 flags;

    flags = owner->taskAttributes;
    if (flags & 0x80) {
        owner->taskAttributes = flags & ~0x80;
        particle_emitter_create_at_actor_joint(gDebugActorIndex, 3, 0x3FC, 6, 0xFF, 0);
        particle_emitter_create_at_actor_joint(gDebugActorIndex, 2, 0x3FC, 6, 0xFF, 0);
    }
    if ((gCutsceneState[0] != 1) || ((gCutsceneUpdateAllActors[0] != 0) && (cutscene_controls_actor(owner) == 0))) {
        actor_approach_target_scale(owner);
        actor_consume_task_requests(owner);
        owner->counter2 = 0xA;
        if (owner->stunned == 0) {
            actor_run_script_movement((u8 *)owner);
        } else if (owner->carrierActor == 0) {
            actor_update_stunned((u8 *)owner, 0.05f);
        }
        owner->yaw = (f32)(s16)(owner->facingAngle + 0x4000) * 0.0054931640625f;
        actor_update_physics(owner);
        if ((owner->heightAboveGround == 0.0f) && ((owner->groundMaterial & 0x1F) == 0xE)) {
            owner->health = 0;
        }
        actor_test_pick_up((u8 *)owner);
        if (owner->carrierActor != 0) {
            actor_update_carried((u8 *)owner);
        } else {
            owner->roll += (0.0f - owner->roll) * 0.2f;
        }
        actor_update_scripted_model((u8 *)owner);
        if (actor_check_death((u8 *)owner) == 0) {
            cutscene_move_actor(owner, 0, -1);
        }
    }
}
