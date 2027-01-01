#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/ui/quit_to_title.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_code_selected_callback_groups.md
 */

void level_request_change(s32, s32, s32, s32, s32);
void player_pads_reset(void);
void music_reset(void);
void sound_reset(void);

void game_quit_to_title(void) {
    gChapterReplayMode = 0;
    level_request_change(6, LEVEL_FRONTEND, 0, 0, 1);
    gMenuScreen = 3;
    gTitleLoadStep = 0;
    gPauseRequested = 0;
    player_pads_reset();
    sound_reset();
    music_reset();
    gPlayerCountWithBots = 1;
    gPlayerCount = 1;
}
