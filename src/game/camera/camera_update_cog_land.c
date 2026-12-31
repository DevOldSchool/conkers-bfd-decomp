#include "types.h"

/*
 * Reviewed source unit: src/game/camera/camera_update_cog_land.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

s32 event_script_query(s32, s32, s32, ...);
s32 event_script_command(s32, s32, s32, ...);

void level_w1_cog_land_camera_update(Camera *camera) {
    if (event_script_query(3, 0x2000, 0xAC, 0x401B, 0x401C, 0x401D) != 0) {
        event_script_command(1, 0x2000, 0x3B, 2);
    }
    if (event_script_query(1, 0x4006, 6, 0x2000) != 0) {
        camera->availableModes |= 0x400000;
    } else {
        camera->availableModes &= 0xFFBFFFFF;
    }
    camera->availableModes |= 0x400000;
    if (event_script_query(1, 0x4030, 6, 0x2000) != 0) {
        camera->availableModes |= 0x01000000;
        return;
    }
    camera->availableModes &= 0xFEFFFFFF;
}
