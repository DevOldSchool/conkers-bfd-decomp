#include "types.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/levels/haunted_house_visibility.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 */


typedef struct CameraZFlags {
    u8 unk_0[0x4F];
    u8 bits : 7;
    u8 flag : 1;
} CameraZFlags;

void placed_object_set_flag_by_camera_z(CameraZFlags *object) {
    if (gCameras->position.z < -2000.0f) {
        object->flag = 0;
        return;
    }
    object->flag = 1;
}

void haunted_house_update_leaf_visibility(s32 view) {
    if (gCameras[view].position.z < -2100.0f) {
        if (gCameras[view].position.y > 840.0f) {
            *gHauntedHouseLeafViewMask |= 1 << view;
            return;
        }
        *gHauntedHouseLeafViewMask &= ~(1 << view);
    }
}
