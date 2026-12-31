#include "types.h"

/*
 * Reviewed source unit: src/game/camera/camera_update_barn_outside.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

typedef struct GameE8BB0State {
    u8 pad0[0x84];
    s32 flags;
} GameE8BB0State;

s32 event_script_query(s32, s32, s32, ...);

void level_w1_barn_outside_camera_update(GameE8BB0State *arg0) {
    if (event_script_query(1, 0x4047, 6, 0x2000) != 0) {
        arg0->flags |= 0x1000;
    } else {
        arg0->flags &= ~0x1000;
    }
}
