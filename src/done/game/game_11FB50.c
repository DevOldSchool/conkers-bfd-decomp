#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_11FB50.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_model_owner_mode_cores.md
 */

s32 func_1509BE40(s32, s32, s32, ...);
void func_15124B18(u8 *);
void func_150F2994(s32, s32);

void level_w3_haunted_house_camera_update(struct108 *actor) {
    struct127 *state;
    s32 mode;

    state = actor->actor;
    if (state->unk102 != 0 && state->stunned == 0) {
        func_150F2994((s32)actor, 1);
        if (actor->movementMode != 0x100 && actor->zoneCommandApplied == 0) {
            if (func_15123934(actor, 0x80, 0, 0, CAMERA_SLOT_TRANSPORT) != 0) {
                actor->availableModes |= 0x300400;
                actor->availableModes &= ~6U;
                actor->distancePreset = 1;
                actor->allowedPresets = 3;
                func_15124B18((u8 *)actor);
            }
            actor->targetHeight = 29.0f;
            actor->defaultHeight = 29.0f;
            actor->targetDistance = 200.0f;
            actor->targetVerticalOffset = -19.0f;
            if (actor->collisionFree == 0) {
                if (actor->distance - actor->targetDistance > 0.5f * actor->targetDistance) {
                    func_15128774(actor, actor->actor);
                }
            }
        }
    } else {
        state->opacity = 0xFF;
        if (actor->actorContext == 0x3B) {
            func_150F2994((s32)actor, 1);
            if (actor->movementMode != 0x100 && actor->zoneCommandApplied == 0) {
                if (func_15123934(actor, 8, 0, 0, CAMERA_SLOT_TRANSPORT) != 0) {
                    actor->availableModes |= 0x300000;
                    actor->availableModes &= ~4U;
                    actor->distancePreset = 1;
                    actor->allowedPresets = 3;
                }
                actor->angleOffsetPreset = 0;
                actor->targetHeight = 125.0f;
                actor->defaultHeight = 125.0f;
                actor->targetDistance = 220.0f;
                actor->targetVerticalOffset = 30.0f;
            }
        } else {
            mode = actor->movementMode;
            if ((mode == 8 || mode == 0x80) && actor->zoneCommandApplied == 0) {
                func_151239CC(actor, CAMERA_SLOT_TRANSPORT);
            }
            if (actor->distancePreset == 1) {
                actor->distancePreset = 2;
                func_15124B18((u8 *)actor);
            }
            func_150F2994((s32)actor, 0);
        }
    }
    if (func_1509BE40(1, 0x405A, 6, 0x9000) != 0) {
        actor->availableModes |= 0x80000000;
    } else {
        actor->availableModes &= 0x7FFFFFFF;
    }
    if (func_1509BE40(1, 0x405E, 6, 0x9000) != 0) {
        actor->availableModes |= 0x10000;
    } else {
        actor->availableModes &= 0xFFFEFFFF;
    }
    if (func_1509BE40(1, 0x405F, 6, 0x2000) != 0) {
        actor->availableModes |= 0x10;
        return;
    }
    actor->availableModes &= ~0x10U;
}
s32 func_1509BFB0(s32, s32, s32, ...);

void func_150F2994(s32 arg0, s32 arg1) {
    register s32 index;
    register s32 limit;
    register s32 saved_arg1;

    saved_arg1 = arg1;
    index = 0;
    limit = 0xE;
    do {
        func_1509BFB0(0, index + 0x4016, saved_arg1);
        index += 1;
    } while (index != limit);
    func_1509BFB0(0, 0x405D, saved_arg1);
    func_1509BFB0(0, 0x405F, saved_arg1);
    if (gTaskDoneBits[TASK_ZOMBIE_FEST >> 3] & (1 << (TASK_ZOMBIE_FEST & 7))) {
        func_1509BFB0(0, 0x4063, saved_arg1);
        func_1509BFB0(0, 0x4064, saved_arg1);
        func_1509BFB0(0, 0x4065, saved_arg1);
    }
}
