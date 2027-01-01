#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/actors/actor_pushed_movement.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

void cutscene_move_actor(void *, s32, s32);
s32 actor_check_death(u8 *);
void actor_run_script_movement(u8 *);
void actor_update_stunned(u8 *, f32);
void actor_update_physics(Actor *);
u8 actor_turn_towards(u8 *, u8, u16);
void actor_event_play_channel1_to_1800(void);

void actor_update_pushed_movement(Actor *actor) {
    s32 counter;
    u16 updated;

    actor->floatWeight = 0xF;
    actor->counter2 = 0xA;
    if (actor->unk87 != 0) {
        counter = actor->counter5;
        if (counter < 0x64) {
            updated = (s32)counter + gFrameSteps;
            actor->counter5 = updated;
            counter = updated & 0xFF;
        }
        if (counter >= 5) {
            counter = actor->scriptState;
            if (counter != 3) {
                actor->targetAngle = gFirstActorMoveAngle;
                actor->scriptCommand = 0;
                actor->scriptKey = 4;
                if (counter == 2) {
                    actor->scriptKey = 2;
                }
            }
        }
    } else {
        if (actor->counter5 >= 0x3D) {
            gActorEventParameter = 0xFF020133;
            gActorCurrent = gActors;
            actor_event_play_channel1_to_1800();
            gActorCurrent = actor;
        }
        actor->counter5 = 0;
    }
    if (actor->scriptKey == 4) {
        if (actor->counter5 == 0) {
            actor->targetAngle = actor->moveAngle;
        }
        actor_turn_towards((u8 *)actor, 3, actor->targetAngle);
    }
    actor->unk87 = 0;
    if (actor->stunned == 0) {
        actor_run_script_movement((u8 *)actor);
    } else {
        actor_update_stunned((u8 *)actor, 0.05f);
    }
    actor->yaw = (s16)(actor->facingAngle + 0x4000) * 0.005493164f;
    actor_update_physics(actor);
    actor->unk_BC = actor->x_position - actor->old_x_position;
    actor->unk148 = actor->z_position - actor->old_z_position;
    if (actor_check_death((u8 *)actor) == 0) {
        cutscene_move_actor(actor, 0, -1);
    }
}
