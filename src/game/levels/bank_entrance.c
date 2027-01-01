#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/levels/bank_entrance.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

typedef struct Game122760State {
    u8 pad0[0x84];
    s32 flags;
} Game122760State;

s32 event_script_query(s32, s32, s32, ...);

void level_w5_bank_entrance_camera_update(Game122760State *arg0) {
    if (event_script_query(1, 0x401C, 6, 0x9000) != 0) {
        arg0->flags |= 0x80000000;
    } else {
        arg0->flags &= 0x7FFFFFFF;
    }
}

void level_w5_bank_entrance_update(s32 arg0) {
    wave_surface_update();
}
