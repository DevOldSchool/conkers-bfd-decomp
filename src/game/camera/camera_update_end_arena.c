#include "types.h"

/*
 * Reviewed source unit: src/game/camera/camera_update_end_arena.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

typedef struct Game126ED0State {
    u8 pad0[0x84];
    u32 flags;
    u8 pad88[0x108];
    f32 field190;
} Game126ED0State;

s32 event_script_query(s32, s32, s32, ...);

void level_w5_end_arena_camera_update(Game126ED0State *arg0) {
    if (event_script_query(1, 0x4025, 6, 0x2000) != 0) {
        arg0->flags |= 0x80;
        arg0->flags &= ~8;
        arg0->field190 = 85.0f;
        return;
    }
    arg0->flags &= ~0x80;
    arg0->flags |= 8;
    arg0->field190 = 0.0f;
}
