#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_33020.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_32F10_33080.md
 */

s32 event_script_command(s32, s32, s32, ...);

void level_w1_barn_inside_camera_init(s32 arg0) {
    s32 var_s0;

    event_script_command(0, 0x4014, 0);
    var_s0 = 0;
    do {
        event_script_command(0, var_s0 + 0x400C, 0);
        var_s0 += 1;
    } while (var_s0 != 3);
}
