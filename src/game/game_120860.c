#include "types.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_120860.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 */


typedef struct Game120860Flags {
    u8 pad0[0x4F];
    u8 bits : 7;
    u8 flag : 1;
} Game120860Flags;

void placed_object_set_flag_by_camera_z(Game120860Flags *object) {
    if (gCameras->position.z < -2000.0f) {
        object->flag = 0;
        return;
    }
    object->flag = 1;
}

void func_150F33F8(s32 arg0) {
    if (gCameras[arg0].position.z < -2100.0f) {
        if (gCameras[arg0].position.y > 840.0f) {
            *D_800D9A40 |= 1 << arg0;
            return;
        }
        *D_800D9A40 &= ~(1 << arg0);
    }
}
