#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/camera/camera_update_haunted_house.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_model_owner_mode_cores.md
 */

s32 event_script_query(s32, s32, s32, ...);
void camera_apply_distance_preset(u8 *);
void level_w3_haunted_house_set_zones_disabled(s32, s32);

void level_w3_haunted_house_camera_update(Camera *actor) {
    Actor *state;
    s32 mode;

    state = actor->actor;
    if (state->unk102 != 0 && state->stunned == 0) {
        level_w3_haunted_house_set_zones_disabled((s32)actor, 1);
        if (actor->movementMode != 0x100 && actor->zoneCommandApplied == 0) {
            if (camera_save_mode(actor, 0x80, 0, 0, CAMERA_SLOT_TRANSPORT) != 0) {
                actor->availableModes |= 0x300400;
                actor->availableModes &= ~6U;
                actor->distancePreset = 1;
                actor->allowedPresets = 3;
                camera_apply_distance_preset((u8 *)actor);
            }
            actor->targetHeight = 29.0f;
            actor->defaultHeight = 29.0f;
            actor->targetDistance = 200.0f;
            actor->targetVerticalOffset = -19.0f;
            if (actor->collisionFree == 0) {
                if (actor->distance - actor->targetDistance > 0.5f * actor->targetDistance) {
                    camera_place_on_actor(actor, actor->actor);
                }
            }
        }
    } else {
        state->opacity = 0xFF;
        if (actor->actorContext == 0x3B) {
            level_w3_haunted_house_set_zones_disabled((s32)actor, 1);
            if (actor->movementMode != 0x100 && actor->zoneCommandApplied == 0) {
                if (camera_save_mode(actor, 8, 0, 0, CAMERA_SLOT_TRANSPORT) != 0) {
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
                camera_restore_mode(actor, CAMERA_SLOT_TRANSPORT);
            }
            if (actor->distancePreset == 1) {
                actor->distancePreset = 2;
                camera_apply_distance_preset((u8 *)actor);
            }
            level_w3_haunted_house_set_zones_disabled((s32)actor, 0);
        }
    }
    if (event_script_query(1, 0x405A, 6, 0x9000) != 0) {
        actor->availableModes |= 0x80000000;
    } else {
        actor->availableModes &= 0x7FFFFFFF;
    }
    if (event_script_query(1, 0x405E, 6, 0x9000) != 0) {
        actor->availableModes |= 0x10000;
    } else {
        actor->availableModes &= 0xFFFEFFFF;
    }
    if (event_script_query(1, 0x405F, 6, 0x2000) != 0) {
        actor->availableModes |= 0x10;
        return;
    }
    actor->availableModes &= ~0x10U;
}
s32 event_script_command(s32, s32, s32, ...);

void level_w3_haunted_house_set_zones_disabled(s32 camera, s32 disabled) {
    register s32 index;
    register s32 limit;
    register s32 zoneCommand;

    zoneCommand = disabled;
    index = 0;
    limit = 0xE;
    do {
        event_script_command(0, index + 0x4016, zoneCommand);
        index += 1;
    } while (index != limit);
    event_script_command(0, 0x405D, zoneCommand);
    event_script_command(0, 0x405F, zoneCommand);
    if (gTaskDoneBits[TASK_ZOMBIE_FEST >> 3] & (1 << (TASK_ZOMBIE_FEST & 7))) {
        event_script_command(0, 0x4063, zoneCommand);
        event_script_command(0, 0x4064, zoneCommand);
        event_script_command(0, 0x4065, zoneCommand);
    }
}
