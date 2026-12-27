#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_20B050.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_code_selected_callback_groups.md
 */

void level_request_change(s32, s32, s32, s32, s32);
void player_pads_reset(void);
void func_1000E934(void);
void func_1000F1A8(void);

void game_quit_to_title(void) {
    D_800D2E40 = 0;
    level_request_change(6, LEVEL_FRONTEND, 0, 0, 1);
    gMenuScreen = 3;
    gTitleLoadStep = 0;
    gPauseRequested = 0;
    player_pads_reset();
    func_1000F1A8();
    func_1000E934();
    gPlayerCountWithBots = 1;
    gPlayerCount = 1;
}
