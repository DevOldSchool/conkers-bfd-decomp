#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/camera/camera_init_barn_inside.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_32F10_33080.md
 */

s32 event_script_command(s32, s32, s32, ...);

void level_w1_barn_inside_camera_init(s32 arg0) {
    s32 offset;

    event_script_command(0, 0x4014, 0);
    offset = 0;
    do {
        event_script_command(0, offset + 0x400C, 0);
        offset += 1;
    } while (offset != 3);
}
