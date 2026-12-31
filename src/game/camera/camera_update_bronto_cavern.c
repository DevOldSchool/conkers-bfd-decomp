#include "types.h"

/*
 * Reviewed source unit: src/game/camera/camera_update_bronto_cavern.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

s32 event_script_query(s32, s32, s32, ...);

void level_w1_bronto_cavern_camera_update(Camera *arg0) {
    if (event_script_query(1, 0x4063, 6, 0x2000) != 0 ||
        event_script_query(1, 0x4001, 6, 0x9000) != 0) {
        arg0->availableModes |= 0x1010;
    } else {
        arg0->availableModes &= ~0x1010;
    }
    if (event_script_query(1, 0x4069, 6, 0x2000) != 0) {
        arg0->availableModes |= 0x01000000;
    } else {
        arg0->availableModes &= 0xFEFFFFFF;
    }
}
