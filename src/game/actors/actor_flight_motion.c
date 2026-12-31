#include "types.h"
#include "game_path.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/actors/actor_flight_motion.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md
 */

void actor_update_turn_roll(Actor *actor, s16 previousAngle) {
    f32 roll;
    f32 rollBlend;
    s8 direction;
    s32 divisor;
    s32 turnRate;
    s32 model;
    s32 moveTurnStep;

    previousAngle = (previousAngle & 0xFFFF) - actor->moveAngle;
    turnRate = (previousAngle * 0x64) / (s16) gActorTimeStepPercent;
    model = actor->id;
    if (((model == 0x29) || (model != 8)) && !(actor->moveFlags & 8)) {
        rollBlend = 0.08f;
        divisor = 7;
        if (model == 0xA) {
            divisor = 0x28;
        }
        if (actor->unk226 == 0xFF) {
            direction = (s8) (turnRate >> 8);
            if ((actor->unk87 ^ direction) & 0x80) {
                turnRate = 0;
            }
            rollBlend = 0.3f;
            divisor = 4;
            actor->unk87 = direction;
        }
        moveTurnStep = actor->moveTurnStep;
        if (moveTurnStep != 0) {
            roll = actor->roll;
            actor->roll = (f32) ((f32) roll + ((f32) (turnRate / (s32) (moveTurnStep * divisor)) - roll) * rollBlend);
        }
    }
}
typedef struct Game7FC10Rider {
    u8 unk_00[0x75];
    u8 unk_75;
    u8 unk_76[0x16];
    u16 unk_8C;
    u8 unk_8E[0x9E];
    u16 matchItemCharge;
} Game7FC10Rider;

void cutscene_move_actor(void *, s32, s32);
void actor_hover_above_ground(Actor *);
s32 actor_check_death(u8 *);
void actor_run_script_movement(u8 *);
void actor_update_stunned(u8 *, f32);
void actor_keep_height_between(void *, f32, f32, f32, f32, f32, f32);
void actor_update_physics(u8 *);
u16 math_heading(f32, f32, s32);
void race_use_item(u8 *, s32);

void actor_update_flight(Actor *actor) {
    f32 targetY;
    f32 scale;
    f32 width;
    s16 angle;
    f32 limit;
    s32 updateRoll;
    s32 mode;

    scale = actor->unk22B;
    angle = actor->moveAngle;
    limit = gSpawnPaths[actor->spawnIndex]->y;
    mode = 0;
    updateRoll = 1;
    if (actor->id == 0x4F && actor->parentIndexPlusOne && actor->jointMatrices) {
        actor->y_position = gActors[actor->parentIndexPlusOne].y_position + gActors[actor->parentIndexPlusOne - 1].y_scale * 284.0f;
    }
    actor->noShoveFlags |= 0x10000;
    actor->counter2 = 10;
    if (actor->id == 0xA) {
        targetY = gActors[actor->scriptTarget].y_position + 80.0f;
    } else {
        targetY = gSpawnPaths[actor->spawnIndex][actor->pathPointIndex + 1].y;
    }
    if (actor->unk224 != 0) {
        targetY = actor->unk224;
    }
    if (actor->moveMode == 0xE || actor->moveMode == 3) {
        targetY = gActors[actor->scriptTarget].y_position - 40.0f;
    }
    if (actor->id == 0x4F || actor->id == 0x83) {
        if (actor->scriptState == 1) {
            updateRoll = 0;
            actor->pitch = (u32)math_heading(actor->xz_velocity, actor->y_velocity, 0) * -0.005493164f;
        } else {
            mode = 1;
            if (gActors[actor->owner - 1].playerIndex == 0xFF) {
                actor->pitch *= 0.2f;
            }
        }
    }
    if (actor->id == 8) {
        targetY = gActors[actor->scriptTarget].y_position - 40.0f;
        if (actor->unk224 != 0) {
            targetY = actor->unk224;
        }
        if (limit < actor->y_position && actor->y_velocity > 0.0f) {
            actor->y_velocity *= 0.8f;
        }
        if (actor->moveMode != 3) {
            mode = 1;
        }
    }
    if (limit < targetY) {
        targetY = limit;
    }
    if (mode != 0) {
        f32 delta;
        f32 tolerance;

        tolerance = scale * gFrameTimeStep;
        delta = targetY - actor->y_position;
        if (delta < tolerance && -tolerance < delta) {
            actor->y_position += delta * 0.15f;
            mode = 2;
            actor->y_velocity = 0.0f;
            actor->gravity = 0.0f;
        }
    }
    if (actor->unk226 == 0xFF) {
        f32 speed;

        if (actor->extension != NULL) {
            if (gFrameTicks < ((Game7FC10Rider *)actor->extension)->matchItemCharge) {
                ((Game7FC10Rider *)actor->extension)->matchItemCharge -= gFrameTicks;
                if (actor->health > 0) {
                    actor->xz_velocity = 254.0f;
                }
            } else {
                ((Game7FC10Rider *)actor->extension)->matchItemCharge = 0;
            }
            if ((actor->extension->pressedButtons & 0x2000) && actor->health != 0) {
                race_use_item((u8 *)actor, actor->extension->availableAction & 0x7F);
            }
        }
        actor_hover_above_ground(actor);
        speed = -actor->y_velocity;
        if (speed > 30.0f) {
            speed = 30.0f;
        }
        actor->pitch += (speed - actor->pitch) * 0.4f;
    } else {
        if (mode != 2 && actor->unk226) {
            width = actor->unk226 * 0.1f;
            actor_keep_height_between(actor, targetY, width, targetY, -width, scale, -scale);
        }
        if (updateRoll != 0 && actor->id != 0x49 && !(actor->moveFlags & 8)) {
            actor->pitch += (actor->y_velocity * -2.5f - actor->pitch) * 0.18f;
        }
    }
    if (actor->stunned != 0) {
        actor_update_stunned((u8 *)actor, 0.05f);
    } else {
        actor_run_script_movement((u8 *)actor);
    }
    actor->yaw = (s16)(actor->facingAngle + 0x4000) * 0.005493164f;
    actor_update_physics((u8 *)actor);
    if (updateRoll != 0) {
        actor_update_turn_roll(actor, angle);
    }
    if (actor->id == 0x9E) {
        actor->unk2E4.w = 0;
    }
    if ((gMultiplayer != 0 && gDebugActorIndex < gPlayerCount) || actor_check_death((u8 *)actor) == 0) {
        cutscene_move_actor(actor, 0, -1);
    }
}
