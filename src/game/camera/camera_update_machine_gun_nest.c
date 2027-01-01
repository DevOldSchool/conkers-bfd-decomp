#include "types.h"

/*
 * Reviewed source unit: src/game/camera/camera_update_machine_gun_nest.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_single_function_units_up_to_256_bytes.md
 */

typedef struct Game10ECB0State {
    u8 pad0[0x84];
    s32 flags;
} Game10ECB0State;

s32 event_script_query(s32, s32, s32, ...);

void level_w2_machinegunnest_camera_update(Game10ECB0State *arg0) {
    if (event_script_query(1, 0x403E, 6, 0x2000) != 0) {
        arg0->flags |= 0x20;
    } else {
        arg0->flags &= ~0x20;
    }
}
