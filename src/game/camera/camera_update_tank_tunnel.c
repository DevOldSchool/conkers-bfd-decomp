#include "types.h"

/*
 * Reviewed source unit: src/game/camera/camera_update_tank_tunnel.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_single_function_units_up_to_256_bytes.md
 */

typedef struct Game119960State {
    u8 pad0[0x84];
    u32 flags_84;
} Game119960State;

s32 event_script_query(s32, s32, s32, ...);

void level_w2_tanktunnel_camera_update(Game119960State *arg0) {
    if (event_script_query(1, 0x4023, 6, 0x2000) != 0) {
        arg0->flags_84 |= 0x1010;
    } else {
        arg0->flags_84 &= ~0x1010;
    }
    arg0->flags_84 &= ~8;
}
