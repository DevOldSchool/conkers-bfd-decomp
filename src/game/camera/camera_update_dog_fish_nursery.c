#include "types.h"

/*
 * Reviewed source unit: src/game/camera/camera_update_dog_fish_nursery.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

typedef struct GameF4800State {
    u8 pad0[0x84];
    u32 flags;
} GameF4800State;

s32 event_script_query(s32, s32, s32, ...);

void level_w1_dog_fish_nursery_part1_camera_update(GameF4800State *arg0) {
    arg0->flags |= 0x80004000;
    if (event_script_query(3, 0x2000, 0xAC, 0x4002, 0x4003, 0x4004) != 0) {
        arg0->flags |= 0x400000;
    } else {
        arg0->flags &= 0xFFBFFFFF;
    }
}
