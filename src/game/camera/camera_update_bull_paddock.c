#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/camera/camera_update_bull_paddock.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

void camera_enter_aim(void *, s32);
s32 event_script_query(s32, s32, s32, ...);
s32 event_script_command(s32, s32, s32, ...);

void level_w1_bull_paddock_camera_update(Camera *arg0) {
    s32 group;
    s32 carriedActor;
    s32 spawnIndex;
    f32 value;

    group = event_script_query(0, 0x2006, 0xB7);
    carriedActor = event_script_query(0, group | 0x2000, 0xBC);
    spawnIndex = event_script_query(0, 0x2000, 0xBB);
    if (carriedActor != 0 && spawnIndex != -1) {
        event_script_command(0, 0x400E, 1);
        if (arg0->movementMode != 8) {
            camera_reset_to_player(arg0);
        }
        if (camera_save_mode(arg0, 8, 0, arg0->angleOffsetPreset, CAMERA_SLOT_TRANSPORT) != 0) {
            camera_enter_aim(arg0, gFirstActorParentIndexPlusOne - 1);
            arg0->availableModes |= 0x01000200;
            arg0->aiming = 0;
            arg0->availableModes &= ~4;
            arg0->targetFocusFollowFraction = 0.0f;
        }
        value = 575.0f;
        arg0->targetDistance = 778.0f;
        arg0->targetHeight = value;
        arg0->defaultHeight = value;
        arg0->targetVerticalOffset = 0.0f;
        camera_update_relative_yaw(arg0);
        return;
    }
    if (camera_restore_mode(arg0, CAMERA_SLOT_TRANSPORT) != 0) {
        camera_enter_aim(arg0, 0);
        arg0->targetFocusFollowFraction = 0.0f;
        event_script_command(0, 0x400E, 0);
    }
}
