#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/entrypoint.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_medium_single_function_units.md
 */

void osCreateMesgQueue(OSMesgQueue *, OSMesg *, s32);
void scheduler_init(void *);
void scheduler_notify_game(void);
void audio_init(void);
void music_init(void);
void flat_assets_read_sizes(void);
void serial_init(void);
void controller_init(void);
void game_clear_bss(void);
void game_start_at_level(s16, s16, s16);
void level_load(void);
void fades_reset(void);
void font_load(s16);
void action_dialogue_index_language(void);
void player_state_reset(void);
void game_run_level(void);
void hud_init_layouts(void);
void task_move_done_bits(void);
void random_set_seed(s32);
void options_reset(void);
void menu_init(void);
void cheat_flags_clear(void);

void game_main(void) {
    game_clear_bss();
    gCollisionSegmentBases[0] = 0;
    osCreateMesgQueue(&gGameQueue, gGameQueueMessages, 0x10);
    gGraphicsDoneMessages[0][0] = 2;
    gGraphicsDoneMessages[1][0] = 2;
    gViewCountPending = 0;
    scheduler_init(&gGameQueue);
    flat_assets_read_sizes();
    gLanguage = 0;
    audio_init();
    music_init();
    action_dialogue_index_language();
    cheat_flags_clear();
    gPendingFrames = 0;
    serial_init();
    controller_init();
    options_reset();
    font_load(0);
    fades_reset();
    hud_init_layouts();
    gLevelChange = 5;
    gNextViewMode = 0;
    gNextPlayerMask = 1;
    gLevelTreeDrawEnabled = 1;
    task_move_done_bits();
    while (1) {
        switch (gLevelChange) {
        case 1:
        case 5:
            menu_init();
            /* fallthrough */
        case 2:
            player_state_reset();
            if (gMenuScreen == 2) {
                random_set_seed(0x81280783);
            }
            game_start_at_level(((s16 *)&gNextViewMode)[1], ((s16 *)&gNextPlayerMask)[1], ((s16 *)&gNextLevel)[1]);
            /* fallthrough */
        case 3:
            level_load();
            gLevelChange = 0;
            break;
        case 4:
            break;
        }
        scheduler_notify_game();
        gPlayerViewLastIndex = 0;
        game_run_level();
    }
}
