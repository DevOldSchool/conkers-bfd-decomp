#include "types.h"
#include <PR/os_cont.h>
#include <PR/os_pi.h>
#include "game_functions.h"
#include "game_vec.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/ui/menu_and_match_flow.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_reconciled_empty_stub_splits.md
 */

typedef struct Game20F9A0SpawnConfig {
    f32 scale;
    s8 yOffset;
    u8 model;
    u8 appearance;
    u8 pad7;
} Game20F9A0SpawnConfig;

typedef struct MatchRule {
    s16 label;
    s16 level;
    s8 settingsIndex;
    s8 team;
    s8 introIndex;
    s8 resultIndex;
    s8 appearance;
    s8 unk9;
} MatchRule;

typedef struct MatchTeamMode {
    s8 teams;
    s8 minPlayers;
    s8 maxPlayers;
    s8 teamSize;
    s8 minPlayersLarge;
    s8 maxPlayersLarge;
    s8 teamSizeLarge;
    s8 otherTeamSize;
    s8 colors[4];
} MatchTeamMode;

typedef struct {
    s16 level;
    s8 alternate;
    s8 selected;
} MatchCutscene;

typedef struct MenuStopMusic {
    u16 start;
    u16 stop;
} MenuStopMusic;

typedef struct Game20F9A0SpawnPosition {
    s16 x;
    s16 y;
    s16 z;
    u8 angle;
    u8 pad7;
} Game20F9A0SpawnPosition;

/* Tables of the multiplayer menus. The ROM has them in three runs with the string literals of the
 * menu functions between them. The compiler writes tables and string literals in source order, so
 * each run is defined at the place among the functions that its place among the strings gives.
 *
 * First run, before every string: the order of the pages (menu_init, menu_update_camera), the 22
 * playable characters (menu_spawn_character, match_start), ten team colours of three bytes each
 * (menu_update_teams; hud_gauges_timer_and_radar reads them too), the option menu script (option_menu_update), the 13 rule
 * sets, the five team layouts they select, player limits, match flags and the two selection lists
 * (menu_update_bots, match_start, match_start_intro, menu_update_results).
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 gMatchMenuPages[10] = { 0, 5, 3, 1, 4, 6, 2, 7, 8, 9 };
const Game20F9A0SpawnConfig gMenuCharacterTable[22] = {
    { 0.07f, 0, 128, 4, 0 },
    { 0.08f, 0, 176, 37, 0 },
    { 0.07f, 0, 117, 3, 0 },
    { 0.08f, 0, 177, 38, 0 },
    { 0.07f, 0, 59, 1, 0 },
    { 0.07f, 0, 152, 2, 0 },
    { 0.07f, 0, 136, 11, 0 },
    { 0.055f, 0, 144, 12, 0 },
    { 0.055f, 0, 144, 13, 0 },
    { 0.055f, 0, 144, 14, 0 },
    { 0.046f, -1, 83, 9, 0 },
    { 0.07f, 0, 156, 24, 0 },
    { 0.055f, 3, 155, 35, 0 },
    { 0.055f, 3, 154, 36, 0 },
    { 0.055f, 0, 144, 15, 0 },
    { 0.07f, 0, 0, 0, 0 },
    { 0.07f, 0, 150, 16, 0 },
    { 0.07f, 0, 157, 32, 0 },
    { 0.07f, 0, 159, 33, 0 },
    { 0.07f, 0, 160, 34, 0 },
    { 0.07f, 0, 178, 39, 0 },
    { 0.07f, 0, 180, 40, 0 },
};
const u8 gTeamColors[30] = {
    255, 55, 55, 32, 85, 255, 120, 255, 22, 255, 177, 30,
    255, 255, 255, 64, 64, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255,
};
const s8 gOptionRecords[61] = {
    2, 3, 4, 5, 6, 127, -53, 123, -61, 125, -64, 126,
    10, 126, -55, 122, -54, 126, 13, 14, 15, -1, -19, 21,
    22, 25, 23, 24, 26, 27, 127, 2, 28, 4, 29, 9,
    124, -56, 127, 31, 32, 33, -6, 35, 36, 37, 38, 39,
    -57, 127, -65, 122, -62, 43, 44, -1, -17, -1, -16, -63,
    127,
};
const MatchRule gMatchRules[13] = {
    { 22, 26, 0, 0, 0, 0, 1, 0 },
    { 22, 36, 1, -8, 1, 1, 8, 0 },
    { 22, 63, 3, 4, 5, 5, 9, 0 },
    { 43, 45, 4, -1, -1, -1, 3, 0 },
    { 47, 52, 4, -2, -1, -1, 3, 0 },
    { 45, 48, 4, -3, -1, -1, 3, 0 },
    { 41, 26, 4, -4, -1, -1, 1, 0 },
    { 39, 63, 4, -5, -1, -1, 3, 0 },
    { 22, 43, 5, 2, 3, 4, 4, 0 },
    { 43, 45, 6, 3, 2, 3, 4, 0 },
    { 45, 48, 7, 3, 4, 2, 4, 0 },
    { 35, 51, 8, -6, -1, -2, 11, 0 },
    { 37, 51, 9, -6, -1, -2, 11, 0 },
};
const MatchTeamMode gTeamModes[5] = {
    { 4, 0, 8, 2, 0, 4, 1, 0, { 0, 1, 2, 3 } },
    { 2, 4, 8, 2, 4, 4, 2, 0, { 0, 1, -1, -1 } },
    { 2, 0, 12, 8, 0, 12, 8, 2, { 9, 5, -1, -1 } },
    { 2, 0, 12, 8, 0, 4, 2, 0, { 4, 5, -1, -1 } },
    { 2, 0, 12, 8, 0, 8, 2, 2, { 7, 8, -1, -1 } },
};
const s8 gCharacterLimits[2][4] = { { 10, 8, 4, 4 }, { 8, 4, 4, 4 } };
const s32 gMatchOptionMasks[10] = {
    0x3001C, 0x3404C, 0x36008, 0x7000C, 0x3004C, 0x50008, 0x3000C, 0x70008, 0x10084, 0x10084,
};
const s16 gMatchHudFlagTable[10] = { 0x15, 0xC14, 0x1C, 0x4014, 0xC14, 0x54, 0x114, (s16)0xA014, 0x94, 0x94 };
const s16 gMatchFlagTable[10] = { 0x100, 0, 0xB, 0x300, 0, 0x21, 0, 0, 0x100, 0x140 };
const MatchCutscene gMatchIntroScenes[6] = { { 26, 1, 1 }, { 36, 1, 1 }, { 45, 1, 3 }, { 43, 1, 2 }, { 48, 3, 4 },
    { 63, 1, 3 } };
const MatchCutscene gMatchResultScenes[6] = { { 26, 2, 3 }, { 36, 2, 2 }, { 48, 1, 5 }, { 45, 2, 4 }, { 43, 4, 3 },
    { 63, 2, 4 } };

void osInvalDCache(void *, s32);
void osWritebackDCache(void *, s32);
s32 osRecvMesg(OSMesgQueue *, OSMesg *, s32);
s32 osPiStartDma(OSIoMesg *, s32, s32, u32, void *, u32, OSMesgQueue *);
s32 sound_play_with_pan(s32, s32, s32, s32, s32);
void hud_set_layout_position(s16, s16);
s32 fade_covers_all_views(void);
s32 menu_invert_dma_offset(s32);
void game_quit_to_title(void);
void match_start(void);

/* This unit's .data runs from 0x8008FEF0 to 0x8008FFC0. game_unit_data.md records
 * the evidence. Most of it is defined just before the functions that use it. */
s8 gPauseCloseFrames = 0;

void menu_update_in_play(void) {
    static s8 sPausePrevStickX = 0;
    s8 stickX;
    s8 stickY;
    u8 blocked;
    u8 singleChoice;
    s32 i;
    s32 offset;
    s32 count;
    s32 sound;
    s32 y;
    OSContPad *pad;
    s32 seconds;
    s32 x;
    u32 buf[8];
    s32 addr;
    u8 player;

    gMenuFade = 0;
    sound = 0;
    blocked = 0;
    singleChoice = gPauseSingleChoice;
    if (gLevel == LEVEL_WFRONTEND_HELL) {
        singleChoice = 1;
    }
    if ((gCutsceneState[0] != 1) || (gLevel != LEVEL_W5_THRONE_ROOM) || (gCutsceneIndex[0] != 1)) {
        if (fade_covers_all_views() != 0) {
            blocked = 1;
        }
    }
    if ((gCutsceneState[0] == 1) && (gCutsceneBlockPause != 0)) {
        blocked = 1;
    }
    if (gPauseCooldown > 0) {
        gPauseCooldown--;
    }
    if ((gPaused == 0) && (gPauseRequested == 0) && (blocked == 0) && (gPauseCooldown == 0)) {
        for (i = 0; (gViewLastIndex >= i) && (gPauseRequested == 0); i++) {
            if ((gPlayerPadPressed[i] & 0x1000) && !(gPlayersOutMask & (1 << i))) {
                gPauseRequested = 1;
                gPauseStarted = 1;
                gPausePlayer = i;
                gMenuChoice = 0;
                sPausePrevStickX = gPlayerPadState[i].stick_y;
                gPauseCooldown = 10;
            }
        }
    }
    if ((gPaused == 0) && (gCurrentEventScriptKey != 0xC7)) {
        gPlayTicks += gFrameTicks;
        if (gPlayTicks >= 60) {
            gPlayTicks -= 60;
            gPlaySeconds++;
        }
    }
    if ((gMultiplayer != 0) && (gPauseRequested == 0) && (gMatchTimeLimitMinutes >= 3)) {
        x = 0xC6;
        // One source line: the ROM schedules 0x151DDE84 before the branch at 0x151DDE90; split over lines it scores 120.
        if (gViewLastIndex > 0) { x = 0x64; }
        if (gMatchTicksLeft > 0) {
            gMatchTicksLeft -= gFrameTicksUnscaled;
        } else {
            gMatchTicksLeft = 0;
        }
        seconds = gMatchTicksLeft / 60;
        hud_set_primary_rgba(0xFF, 0xFF, 0xFF, 0xFF);
        hud_queue_layout_at(0x87, x, 0x80, "%d:%02d", seconds / 60, seconds % 60);
    }
    if (gPauseCloseFrames > 0) {
        gPauseCloseFrames--;
        if (gPauseCloseFrames < 2) {
            gPauseRequested = 0;
        }
    } else if (gPaused != 0) {
        if (gMultiplayer != 0) {
            offset = -0x24;
            count = 3;
        } else {
            offset = 5;
            count = 2;
        }
        player = gPausePlayer;
        gMenuButtonsPressed = gPlayerPadPressed[player];
        if (gPauseCooldown != 0) {
            gMenuButtonsPressed = 0;
        }
        // RULE-EXCEPTION: unneeded pointer local (ruling of 2026-12-25): the ROM shows
        // only its size, an untouched home at 0x7C-0x83(sp) between seconds (0x78) and sound (0x84) in the 0x98 frame.
        // An unused declaration also scores 0; without it the frame is 0x90 and the score 303.
        pad = &gPlayerPadState[player];
        stickX = pad->stick_x;
        stickY = pad->stick_y;
        if (gMenuChoice < count) {
            if (((sPausePrevStickX < 0x1F) && (stickX >= 0x1F)) || ((sPausePrevStickX >= -0x1E) && (stickX < -0x1E))) {
                if (gMenuChoice == 2) {
                    gMenuChoice = 0;
                } else {
                    gMenuChoice = 1 - gMenuChoice;
                }
                sound = 0x62D;
            }
            if ((gMenuChoice != 0) && (count == 3) &&
                (((gPausePrevStickY >= -0x1E) && (stickY < -0x1E)) ||
                 ((gPausePrevStickY < 0x1F) && (stickY >= 0x1F)))) {
                sound = 0x62D;
                if (gMenuChoice == 2) {
                    gMenuChoice = 1;
                } else {
                    gMenuChoice = 2;
                }
            }
        } else if (((sPausePrevStickX >= -0x1E) && (stickX < -0x1E)) ||
                   ((sPausePrevStickX < 0x1F) && (stickX >= 0x1F))) {
            gPauseConfirmYes = 1 - gPauseConfirmYes;
            sound = 0x62D;
        }
        sPausePrevStickX = stickX;
        gPausePrevStickY = stickY;
        hud_set_primary_rgba(0xFF, 0xFF, 0xFF, gHudFade);
        y = offset + 0x73;
        // RULE-EXCEPTION: mask without effect on a u8 (ruling of 2026-12-25): the ROM has
        // no andi; the lbu at 0x151DE188 takes $t9 instead of $t7, so one more temporary was used before it.
        // The mask value is a guess (0x1FF and 0xFFFF also score 0); without it 760.
        if (singleChoice & 0xFF) {
            gMenuChoice = 0;
            hud_queue_layout_at(0x94, y, 1, (u8 *)"#\0", 0xD);
        } else {
            hud_queue_layout_at(0x94, y, 1, (u8 *)"#\0", 0x1A);
            if (gMenuChoice < count) {
                hud_queue_layout_at(0xD5, y, 1, (u8 *)"#\0", (gMenuChoice == 0) + 0xC);
            }
            hud_set_layout_position(0x94, offset + 0x55);
            if (count == gMenuChoice) {
                hud_queue_layout_at_current_position((u8 *)"#\0", 0x32);
            } else if (count < gMenuChoice) {
                hud_queue_layout_at_current_position((u8 *)"#\0", 0x33);
            }
        }
        hud_set_layout_position(0x53, y);
        if (gMenuChoice < count) {
            if (!singleChoice) {
                // RULE-EXCEPTION: variable reuse (ruling of 2026-12-25): i holds the
                // pad index, then the menu row; the ROM keeps the row in $v0 with the loop counter's home 0x90(sp)
                // (sw 0x151DE324, lw 0x151DE348). A separate local takes $s0 and scores 535.
                i = 1;
                if (count == 3) {
                    hud_set_layout_position(0x53, offset + 0x63);
                    hud_queue_layout_at_current_position((u8 *)"#\0", (gMenuChoice == 1) + 0x21);
                    i = 2;
                    hud_set_layout_position(0x53, offset + 0x82);
                }
                hud_queue_layout_at_current_position((u8 *)"#\0", (i == gMenuChoice) + 0xE);
            }
            if (gMenuButtonsPressed & 0x1000) {
                gPauseCloseFrames = 5;
                gPauseCooldown = 10;
            } else if ((gMenuChoice == 0) || (gMenuButtonsPressed & 0x4000)) {
                if (gMenuButtonsPressed & 0xC000) {
                    gPauseCloseFrames = 5;
                    gPauseCooldown = 10;
                }
            } else if (gMenuButtonsPressed & 0x8000) {
                gPauseConfirmYes = 0;
                gMenuChoice = gMenuChoice + count - 1;
                if (count == 2) {
                    gMenuChoice++;
                }
                sound = 0x500;
            }
        } else {
            hud_queue_layout_at(0x6C, y, 1, (u8 *)"#\0", gPauseConfirmYes + 0x1F);
            hud_queue_layout_at(0xBC, y, 1, (u8 *)"#\0", 0x1E - gPauseConfirmYes);
            if (gMenuButtonsPressed & 0x8000) {
                if (gPauseConfirmYes != 0) {
                    gMenuScreen = 7;
                    gMenuFadeCallback = game_quit_to_title;
                    gMenuFadeSpeed = 8;
                    if (gMultiplayer != 0) {
                        gMenuState->setupScreen = 4;
                        if (count == gMenuChoice) {
                            gMatchRestart = 1;
                            gMenuFadeCallback = match_start;
                        }
                    } else if (gSaveSlotPlaying >= 0) {
                        save_request_write(gSaveSlotPlaying);
                    }
                    gMenuChoice = 0;
                    gPlayerAppearances[0] = 0;
                } else {
                    u32 *p = buf;

                    while ((u32)p & 0xF) {
                        p++;
                    }
                    addr = menu_invert_dma_offset(-0xF81);
                    osWritebackDCache(p, 0x10);
                    osPiStartDma(&gMenuRomRequest, 0, 0, addr, p, 0x10, &gRomBlockingQueues[0]);
                    osRecvMesg(&gRomBlockingQueues[0], NULL, 1);
                    osInvalDCache(p, 0x10);
                    p[0] -= 0x3E0EF0F0;
                    p[1] -= 0x3E0EF0F0;
                    if ((p[0] != 0x3050A14A) || (p[1] != 0xBCFCF506)) {
                        osPiStartDma(&gMenuRomRequest, 0, 0, random_u32() & 0xFFFF,
                                      (void *)((random_u32() & 0xFFFFE) + 0x80300000), 0x100, &gRomBlockingQueues[0]);
                        osRecvMesg(&gRomBlockingQueues[0], NULL, 1);
                    }
                    gMenuChoice -= 2;
                }
                sound = 0x500;
            } else if (gMenuButtonsPressed & 0x4000) {
                gMenuChoice -= 2;
            }
        }
        if (sound != 0) {
            sound_play_with_pan(sound, 0x5DC0, 0x40, 0, 0);
        }
    }
}
void menu_unassigned_noop(void) {

}
void level_request_change(s32, s32, s32, s32, s32);
void menu_update_fade_in(void);

void menu_update_boot_logos(void) {
    s32 var_v0;

    menu_update_fade_in();
    gActors[0].taskAttributes |= 0x200;
    gActors[0].y_position = 1000.0f;
    if (osTvType == 0) {
        gMenuTicks = 0;
    }
    var_v0 = gMenuTicks;
    if ((var_v0 >= 0x14B) && (gMenuButtonsPressed & 0x8000)) {
        if (var_v0 < 0x1E0) {
            gMenuTicks = 0x1E0;
            var_v0 = gMenuTicks;
        }
        if ((var_v0 >= 0x259) && (var_v0 < 0x2D0)) {
            gMenuTicks = 0x2D0;
            var_v0 = gMenuTicks;
        }
    }
    if (var_v0 >= 0x349) {
        gMenuIgnoreFrames = 2;
        gMenuScreen = 1;
        gChapterReplayMode = 0;
        level_request_change(6, LEVEL_WFRONTEND_TABLE, 0, 0, 1);
        gMenuFade = 0xFF;
    }
}
void menu_open_title(void);

void menu_start_title(void) {
    gMenuTicks = 0;
    gMenuPulse = 0;
    gMenuPulseFalling = 0;
    gMenuTitleAndLevelResetByte = 0;
    gMenuIgnoreFrames = 2;
    menu_open_title();
}
void options_request_load(void);

void menu_update_title_intro(void) {
    gMenuFadeSpeed = 4;
    gMenuFade = 0;
    if (gOptionsLoaded == 0) {
        options_request_load();
    }
}
/* Call context: level_request_change: unique active project prototype */
void level_request_change(s32, s32, s32, s32, s32);

void menu_open_title(void) {
    gChapterReplayMode = 0;
    level_request_change(6, LEVEL_FRONTEND, 0, 0, 1);
    gMenuScreen = 3;
    gMenuStep = 1;
    gMenuIgnoreFrames = 2;
    gTitleLoadStep = 0;
    gMenuState->mode = 0;
    gMenuState->stop = 5;
    gMenuState->page = gMenuState->stop;
}
void menu_update_demo(void) {

}


void options_request_load(void);
void match_settings_request_load(void);
void save_request_load(s32);
void save_reset_state(void);
void cutscene_start(s32, s32, s32, s32, s32);
void music_post_cue(s32, s8);
void menu_update_options(void);
void menu_update_chapters(void);
void menu_update_save_slot(void);
void menu_update_match_select(void);
void menu_update_match_options(void);
void menu_update_join(void);
void menu_update_bots(void);
void menu_update_teams(void);
void menu_update_results_page(void);
void menu_update_fade_in(void);
void menu_set_title_lamps(void);
void menu_characters_reset(void);
void ui_text_entry_key_models_load(void);

s8 gCheatEntryOpen = 0;

void menu_update_title(void) {
    static s16 sTitlePromptTicks = 0xF0;
    s32 i;
    s32 j;

    if (gTitleLoadStep < 5) {
        s32 state = gTitleLoadStep;

        if (state == 0) {
            ui_text_entry_key_models_load();
            save_reset_state();
            menu_set_title_lamps();
            menu_characters_reset();
        }
        if (gTitleLoadStep < 4) {
            save_request_load(gTitleLoadStep);
        } else {
            match_settings_request_load();
        }
        gTitleLoadStep++;
        // RULE-EXCEPTION: goto (ruling of 2026-12-25): the ROM jumps from here past the
        // gOptionsLoaded test (b at 0x151DE974) and leaves the delay slot of the branch at 0x151DE904 empty.
        // Without it (else if) that slot is filled and the score is 1575.
        goto loaded;
    }
    if (gOptionsLoaded == 0) {
        options_request_load();
    }
loaded:
    if (gMenuStep != 0) {
        gCameras->movementMode = 0x80000;
        cutscene_start(gLevel, 1, 0, 0, 0);
        gMenuStep = 0;
        return;
    }
    if (gMatchPartnerCount != 0) {
        for (j = gMatchPartnerCount; j < 16 - gMatchPartnerCount; j++) {
            i = j + gMatchPartnerCount;
            gMenuSlotPlayers[j] = gMenuSlotPlayers[i];
            gMenuSlotTeams[j] = gMenuSlotTeams[i];
        }
        gMatchPartnerCount = 0;
    }
    if (gTitleLoadStep >= 5) {
        menu_update_fade_in();
    }
    // The ROM ends this loop on equality (li $at, 4 at 0x151DED9C, then bne); i < 4 gives slti and scores 430.
    for (i = 0; i != 4; i++) {
        s32 mask = 1 << i;

        gMenuState->playerButtons[i] = 0;
        if (gMenuFade == 0) {
            if (gMenuState->stickY[i] >= -0x31 && gPlayerPadState[i].stick_y < -0x31) {
                gMenuState->playerButtons[i] |= 2;
            }
            if (gMenuState->stickY[i] < 0x32 && gPlayerPadState[i].stick_y >= 0x32) {
                gMenuState->playerButtons[i] |= 1;
            }
            if (gMenuState->stickX[i] >= -0x31 && gPlayerPadState[i].stick_x < -0x31) {
                gMenuState->playerButtons[i] |= 4;
            }
            if (gMenuState->stickX[i] < 0x32 && gPlayerPadState[i].stick_x >= 0x32) {
                gMenuState->playerButtons[i] |= 8;
            }
            if (gPlayerPadPressed[i] & 0x1000) {
                gMenuState->playerButtons[i] |= 0x10;
            }
            if (gPlayerPadPressed[i] & 0x8000) {
                gMenuState->playerButtons[i] |= 0x10;
            }
            if (gPlayerPadPressed[i] & 0x4000) {
                gMenuState->playerButtons[i] |= 0x20;
            }
            if (gPlayerPadPressed[i] & 2) {
                gMenuState->playerButtons[i] |= 0x40;
            }
            if (gPlayerPadPressed[i] & 1) {
                gMenuState->playerButtons[i] |= 0x80;
            }
            gMenuState->stickY[i] = gPlayerPadState[i].stick_y;
            gMenuState->stickX[i] = gPlayerPadState[i].stick_x;
        } else {
            gMenuState->stickX[i] = 0;
            gMenuState->stickY[i] = 0;
        }
        if (gMenuState->stickX[i] >= -0x31 && gMenuState->stickX[i] < 0x32) {
            gMenuState->holdX[i] = 0;
            gMenuStickXBlockMask &= ~mask;
        } else if (!(gMenuStickXBlockMask & mask)) {
            gMenuState->holdX[i] += gFrameTicks;
            if (gMenuState->holdX[i] >= 0x33) {
                gMenuState->holdX[i] = 0x28;
                gMenuState->stickX[i] = 0;
            }
        }
        if (gMenuState->stickY[i] >= -0x31 && gMenuState->stickY[i] < 0x32) {
            gMenuState->holdY[i] = 0;
        } else {
            gMenuState->holdY[i] += gFrameTicks;
            if (gMenuState->holdY[i] >= 0x33) {
                gMenuState->holdY[i] = 0x28;
                gMenuState->stickY[i] = 0;
            }
        }
    }
    gMenuState->buttons = gMenuState->playerButtons[0];
    if (gCutsceneState[0] == 1) {
        gMenuIdleTicks = 0;
        if (gMenuTicks < 0x546 && gPlayerPadPressed[0] != 0) {
            gCutsceneFrontendSkipRequest = 1;
        }
    } else {
        if (sTitlePromptTicks > 0) {
            sTitlePromptTicks -= gFrameTicks;
            if (sTitlePromptTicks >= 0x3D) {
                s32 alpha;

                if (sTitlePromptTicks >= 0xB5) {
                    alpha = 0xFF - ((sTitlePromptTicks - 0xB4) << 3);
                    if (alpha < 0) {
                        alpha = 0;
                    }
                } else {
                    alpha = (sTitlePromptTicks - 0x3C) << 3;
                    if (alpha >= 0x100) {
                        alpha = 0xFF;
                    }
                    if (alpha == 0xFF && sTitlePromptTicks >= 0x79) {
                        sTitlePromptTicks = 0x8C;
                    }
                    if (gMenuState->buttons & 0x10) {
                        sTitlePromptTicks = 0x78;
                    }
                }
                hud_set_primary_rgba(0xFF, 0x32, 0x32, alpha - (alpha >> 2));
                hud_queue_layout_at(0x94, 0xC0, 0x81, gMenuTexts[0x8F]);
            }
        }
        gCameras->movementMode = 0x80000;
        music_post_cue(4, gMenuState->mode);
        if (gMenuState != NULL && gTitleLoadStep >= 5) {
            gMenuState->drawnSetupScreen = gMenuState->setupScreen;
            {
                s32 value;

                value = (gMenuState->travel - 0.5f) * 512.0f;
                if (value < 0) {
                    value = 0;
                } else if (value >= 0x100) {
                    value = 0xFF;
                }
                gMenuTravelFade = value;
            }
            // RULE-EXCEPTION: second spelling of 0.5f (ruling of 2026-12-25): the ROM loads the
            // constant again (lui 0x3F00 at 0x151DEFAC) after its use at 0x151DEF58; the source spelling is a guess.
            // Without it (0.5f in both places) one register holds it and the score is 880.
            if (gMenuState->travel >= .5f) {
                if (gMenuState->travel < 1.0f) {
                    gMenuState->buttons &= 0xFFEF;
                }
                switch (gMenuState->mode) {
                    case 0:
                        if (gMenuState->page != 1) {
                            gCheatEntryOpen = 0;
                        }
                        switch (gMenuState->page) {
                            case 1:
                                menu_update_options();
                                break;
                            case 2:
                                menu_update_chapters();
                                break;
                            case 3:
                            case 4:
                            case 5:
                                menu_update_save_slot();
                                break;
                            case 6:
                                break;
                        }
                        break;
                    case 1:
                        gSaveSlotPlaying = -1;
                        switch (gMenuState->setupScreen) {
                            case 0:
                                menu_update_match_select();
                                break;
                            case 2:
                                menu_update_match_options();
                                break;
                            case 3:
                                menu_update_results_page();
                                break;
                            case 4:
                                menu_update_join();
                                break;
                            case 1:
                                menu_update_teams();
                                break;
                            case 5:
                                menu_update_bots();
                                break;
                        }
                        break;
                }
            } else {
                gMenuPageNext = -1;
                gMenuPageFade = 0xFF;
                gMenuState->setupScreen = 0;
                gMenuState->cursor = 0;
                gJoinedPlayerCount = 1;
                gMenuSlotPlayers[0] = 0;
                gMenuChoice = 0;
                for (i = 1; i < 16; i++) {
                    gMenuSlotPlayers[i] = -1;
                }
                for (i = 0; i < 16; i++) {
                    gMenuSlotTeams[i] = 0;
                }
                gOptionCursor = 0;
                gOptionCursorMove = 0.0f;
                gOptionCursorMoveSpeed = 0.0f;
                gMenuMarkerMove = 0.0f;
                gMenuMarkerLine = 0;
            }
        }
    }
}
void music_stop(s32, s32);
void voice_play(s32, s32, s32);
u16 music_play_sound_option(s32);
void options_request_save(void);
s32 actor_find_script_command(s32, s32);
void *actor_find_by_id(u8);
s32 func_151F2CDC(void);
void sound_apply_output_option(void);
void option_menu_update(s32, s32, s32, u8, s8);

void menu_update_options(void) {
    u32 buttons;
    s32 alpha;
    s32 animation;
    Actor *actor;

    actor = actor_find_by_id(9);
    if (gMenuPageNext != -1) {
        alpha = gMenuPageFade - (gFrameTicks << 5);
        if (alpha <= 0) {
            alpha = 0;
            gCheatEntryOpen = gCheatEntryOpen == 0;
            if (gCheatEntryOpen == 0) {
                animation = 0xE;
                voice_play((random_u32() & 1) + 0xC8, 0x7D00, 0x40);
            } else {
                animation = 0xF;
                voice_play(random_u32() % 3U + 0xBE, 0x7D00, 0x40);
            }
            if (actor != NULL) {
                actor->scriptKey = animation;
                gActorCurrent = actor;
                gDebugActorIndex = gActorCurrent - gActors;
                actor->scriptCommand = (ActorScriptCommand *)actor_find_script_command(0, actor->scriptKey);
                actor->scriptTimer = 0;
                actor->firstJointRange = 0x14;
            }
            gMenuPageNext = -1;
        }
        gMenuState->buttons &= 0xFFCF;
    } else {
        alpha = gMenuPageFade + (gFrameTicks << 5);
        if (alpha >= 0x100) alpha = 0xFF;
    }
    gMenuPageFade = alpha;
    alpha = (gMenuTravelFade * alpha) >> 8;
    if (alpha >= 0xFE) alpha = 0xFF;
    if (gCheatEntryOpen == 0) {
        option_menu_update(0x200200, 0, 1, (u8)alpha, 1);
        if (gOptionCursor == 9 && (gMenuState->buttons & 0xC)) {
            sound_apply_output_option();
            music_stop(gMenuMusic, 0);
            gMenuMusic = music_play_sound_option(gSoundOption);
        }
        buttons = gMenuState->buttons;
        if ((buttons & 0x10) && gOptionCursor == 0x15 && gMenuMarkerMove == 0.0f) {
            gMenuPageNext = 1;
            gMenuState->buttons &= 0xFFCF;
        }
        if (gMenuState->buttons & 0x20) options_request_save();
    }
    if (actor != NULL) {
        if (func_151F2CDC() == 1) {
            if (actor->firstJointMode == 0) actor->firstJointMode = 1;
        } else actor->firstJointMode = 0;
    }
    if (gCheatEntryOpen != 0) {
        if (gMenuState->buttons & 0x20) gMenuPageNext = 1;
        gMenuState->buttons &= 0xFFDF;
        if (gCheatEntryOpen != 0) {
            hud_set_primary_rgba(0xFF, 0, 0, alpha);
            hud_queue_layout_at(0x94, 0x14, 0x81, (u8 *)"#\0", 0x10);
        }
        gActorScriptCheatMode = 0;
        if (gCheatFlags & 0x400000) gActorScriptCheatMode = 1;
        if (gCheatFlags & 0x800000) gActorScriptCheatMode = 2;
    }
}
u8 chapter_load_tasks(s32, s32 *);
void chapter_free_tasks(void);
void chapter_start(void);

/* Page and selected entry; chapter_start reads both. */
s8 gChapterSelected = 0;
u8 gSubChapterSelected = 0;

/* The number of scenes in each of the nine chapters. In the ROM it stands between the string of
 * menu_update_options and the string of menu_update_chapters, its only reader.
 */
const s8 gSubChapterCounts[9] = { 4, 9, 10, 9, 5, 10, 5, 14, 5 };

void menu_update_chapters(void) {
    s32 pulse;
    s32 retry;
    s32 i;
    s32 j;
    s32 mask;
    s32 count;
    s32 firstName;
    s32 alpha;
    s32 y;
    s32 height;
    s32 glow;
    s32 opacity;
    s32 colorIndex;
    s32 red;
    s32 sound;
    s8 previousChapter;
    s8 row;
    u8 loaded;
    s32 green;
    s32 blue;
    s32 fade;
    s8 list[24];
    static u8 sChapterColors[27] = {
        0xD0, 0x3A, 0xFF, 0x70, 0xB0, 0x31, 0xFF, 0x29, 0x16, 0xFF, 0xD9, 0x00, 0xD1, 0x64,
        0x00, 0xFF, 0x80, 0x00, 0x98, 0x83, 0x95, 0x29, 0xA6, 0x60, 0xFF, 0xD9, 0x00,
    };
    static s8 sSubChapterScrollY = 0;
    static s8 sPreviousSubChapter = -1;
    static s8 sChapterStep = 1;
    static u8 sSubChapterPulseTicks = 0;

    sound = 0;
    fade = gMenuTravelFade;
    do {
        previousChapter = gChapterSelected;
        retry = 0;
        if (gMenuPageNext == 1) {
            gChapterSelected--;
            if (gChapterSelected < 0) {
                gChapterSelected = 8;
            }
            sChapterStep = -1;
        } else if (gMenuPageNext == 2) {
            gChapterSelected++;
            if (gChapterSelected >= 9) {
                gChapterSelected = 0;
            }
            sChapterStep = 1;
        }
        do {
            firstName = 1;
            for (i = 0, mask = 0, count = 0; i < gChapterSelected; i++) {
                firstName += gSubChapterCounts[i];
            }
            if (gCheatFlags & 0x8000) {
                mask = -1;
            }
            if (gChapterSelected == 8 && (gCheatFlags & 2)) {
                mask |= 1;
            }
            if (gChapterSelected == 7 && (gCheatFlags & 4)) {
                mask |= 1;
            }
            if (gChapterSelected == 6 && (gCheatFlags & 0x1000)) {
                mask |= 1;
            }
            if (gChapterSelected == 5 && (gCheatFlags & 0x4000)) {
                mask |= 1;
            }
            if (gChapterSelected == 4 && (gCheatFlags & 0x1000000)) {
                mask |= 1;
            }
            if (gChapterSelected == 3 && (gCheatFlags & 0x2000000)) {
                mask |= 1;
            }
            if (gChapterSelected == 2 && (gCheatFlags & 0x4000000)) {
                mask |= 1;
            }
            loaded = chapter_load_tasks(gChapterSelected, &i);
            if (gChapterSelected == 0) {
                mask |= 1;
            }
            if (loaded != 0) {
                for (i = 0; i < gSubChapterCounts[gChapterSelected] - 1; i++) {
                    if (chapter_get_task(gChapterSelected, i, &j, NULL) != 0) {
                        mask |= 1 << i;
                    }
                    if ((1 << i) & mask) {
                        count++;
                    }
                }
                chapter_free_tasks();
                if (gChapterSelected == 8 && gChapter8Task3Unlocked != 0 && !(mask & 8)) {
                    mask |= 8;
                    count++;
                }
            } else {
                mask |= 1 << i;
                count = 1;
            }
            if (count == 0) {
                gChapterSelected += sChapterStep;
                if (gChapterSelected >= 9) {
                    gChapterSelected = 0;
                }
                if (gChapterSelected < 0) {
                    gChapterSelected = 8;
                }
            }
        } while (count == 0);
        if (gMenuPageNext == 1 || gMenuPageNext == 2) {
            if (previousChapter == gChapterSelected) {
                gMenuPageNext = -1;
            } else {
                gMenuPageNext += 2;
                gChapterSelected = previousChapter;
            }
            retry = 1;
        }
    } while (retry != 0);
    if (gMenuPageNext > 0) {
        alpha = gMenuPageFade - (gFrameTicks << 5);
        if (alpha <= 0) {
            alpha = 0;
            if (gMenuPageNext == 3) {
                gChapterSelected--;
                if (gChapterSelected < 0) {
                    gChapterSelected = 8;
                }
                sChapterStep = -1;
            } else {
                gChapterSelected++;
                if (gChapterSelected >= 9) {
                    gChapterSelected = 0;
                }
                sChapterStep = 1;
            }
            gMenuPageNext = -1;
        }
    } else {
        alpha = gMenuPageFade + (gFrameTicks << 5);
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
    }
    gMenuPageFade = alpha;
    alpha = (alpha * fade) >> 8;
    if (alpha >= 0xFE) {
        alpha = 0xFF;
    }
    if (sSubChapterScrollY > 0) {
        sSubChapterScrollY -= 2;
    } else if (sSubChapterScrollY < 0) {
        sSubChapterScrollY += 2;
    }
    if (sSubChapterScrollY == 0 && gMenuPageFade == 0xFF) {
        if (gFirstPadStickY < -0x31) {
            sPreviousSubChapter = gSubChapterCursor;
            gSubChapterCursor++;
            sSubChapterScrollY = -10;
            sound = 0x4FF;
        } else if (gFirstPadStickY >= 0x32) {
            sPreviousSubChapter = gSubChapterCursor;
            gSubChapterCursor--;
            sSubChapterScrollY = 10;
            sound = 0x4FF;
        }
    }
    if (gSubChapterCursor < 0) {
        gSubChapterCursor = 0;
        sSubChapterScrollY = 0;
        sound = 0;
    }
    if (gSubChapterCursor >= count) {
        gSubChapterCursor = count - 1;
        sSubChapterScrollY = 0;
        sound = 0;
    }
    hud_set_primary_rgba(0xFF, 0xFF, 0xFF, alpha);
    hud_queue_layout_at(0x94, 0x4D, 0x81, (u8 *)"#\0", gChapterSelected + 0x42);
    j = 0;
    for (i = 0; i < count; i++) {
        while (!((1 << j) & mask)) {
            j++;
        }
        list[i] = j++;
    }
    /* The ROM adds the page twice (addu at 0x151DFB60 and 0x151DFB70); `* 3` compiles to a shift. */
    colorIndex = gChapterSelected + gChapterSelected + gChapterSelected;
    hud_set_primary_rgba(0xFF, 0, 0, alpha);
    if (count < 6) {
        y = 0x2F;
        height = count * 11;
    } else {
        y = 0x45 - gSubChapterCursor * 11 - sSubChapterScrollY;
        height = 0x37;
        if (y >= 0x30) {
            y = 0x2F;
        }
    }
    row = -1;
    i = count - 3;
    for (j = -3; j < count + 3; j++) {
        glow = sSubChapterScrollY * 12;
        if (glow < 0) {
            glow = -glow;
        }
        if (i == gSubChapterCursor) {
            glow = 0xFF - glow;
            if (glow == 0xFF) {
                pulse = (sSubChapterPulseTicks * 2) & 0x7F;
                if (pulse >= 0x40) {
                    pulse = 0x7F - pulse;
                }
                glow = pulse + 0xC0;
                sSubChapterPulseTicks += gFrameTicks;
            } else {
                sSubChapterPulseTicks = 0x1F;
            }
        } else if (sPreviousSubChapter == i) {
            glow += 0x80;
        } else {
            glow = 0x80;
        }
        if (i == gSubChapterCursor) {
            gSubChapterSelected = list[i];
        }
        if (y < 0x50) {
            opacity = (y - 70) * 25;
        } else if (height + 0x46 < y && y < height + 0x50) {
            opacity = (10 - (y - height - 70)) * 25;
        } else {
            opacity = 0xFF;
        }
        if (opacity < 0) {
            opacity = 0;
        }
        if (opacity >= 0xFA) {
            opacity = 0xFF;
        }
        if (opacity > alpha) {
            opacity = alpha;
        }
        red = (sChapterColors[colorIndex] * glow) >> 8;
        green = (sChapterColors[colorIndex + 1] * glow) >> 8;
        blue = (sChapterColors[colorIndex + 2] * glow) >> 8;
        hud_set_primary_rgba(red, green, blue, opacity);
        if (y >= 0x46 && y < height + 0x50 && row == 0) {
            hud_queue_layout_at(0x94, y + 0xF, 0x81, gChapterTexts[firstName + list[i]]);
        }
        y += 11;
        i++;
        if (i >= count) {
            row++;
            i = 0;
        }
    }
    if (gMenuPageFade == 0xFF) {
        if (gMenuState->buttons & 4) {
            gMenuPageNext = 1;
            sound = 0x4FF;
        } else if (gMenuState->buttons & 8) {
            gMenuPageNext = 2;
            sound = 0x4FF;
        }
        if ((gMenuState->buttons & 0x10) && gSubChapterSelected != 0xFF) {
            gMenuScreen = 7;
            gMenuFadeCallback = chapter_start;
            gMenuFadeSpeed = 3;
            sound = 0x500;
        }
    }
    if (sound != 0) {
        sound_play_with_pan(sound, 0x4650, 0x40, 0, 0);
    }
}

void save_request_load(s32);
void save_request_erase(s32);
void task_reset_all(void);
void hud_set_layout_scale(f32);
void hud_set_layout_position(s16, s16);
void game_continue(void);

void menu_update_save_slot(void) {
    s32 slot;
    u8 alpha;
    s32 sound;
    s32 score;

    alpha = gMenuTravelFade;
    sound = 0;
    slot = gMenuState->page - 3;
    if (gMenuChoice < 2) {
        if (gMenuState->buttons & 0xC) {
            gMenuChoice = 1 - gMenuChoice;
            sound = 0x62D;
        }
    } else if (gMenuState->buttons & 0xC) {
        gMenuChoice = 5 - gMenuChoice;
        sound = 0x62D;
    }
    hud_set_layout_position(0x94, 0x46);
    if (gSaveSlots[slot].index == -1) {
        gMenuChoice = 0;
    }
    if (slot == 2) {
        hud_set_primary_rgba(0xFF, 0x37, 0x37, alpha);
    } else if (slot == 1) {
        hud_set_primary_rgba(0x78, 0xFF, 0x16, alpha);
    } else {
        hud_set_primary_rgba(0x20, 0x55, 0xFF, alpha);
    }
    if (gSaveSlots[slot].index != -1) {
        s32 y;

        score = gSaveSlots[slot].score;
        y = 0;
        if (score == 0x7D00) {
            score = 1000000;
            hud_set_layout_scale(0.75f);
            y = 2;
        }
        hud_queue_layout_at(0x70, y + 0x33, 0, "%d", score);
        hud_set_layout_scale(1.0f);
        {
            u32 seconds;
            u32 minutes;
            u32 time;

            time = gSaveSlots[slot].time;
            seconds = time % 60;
            time /= 60;
            minutes = time % 60;
            hud_queue_layout_at(0xA4, 0x33, 0, "%d:%02d:%02d", time / 60, minutes, seconds);
        }
    }
    hud_set_primary_rgba(0xFF, 0xFF, 0xFF, alpha);
    if (gSaveSlots[slot].index >= 0) {
        hud_queue_layout_at(0x94, 0xAF, 1, (u8 *)"#\0", 0x1A);
        hud_set_layout_position(0x58, 0xAF);
        if (gMenuChoice < 2) {
            hud_queue_layout_at_current_position((u8 *)"#\0", (gMenuChoice == 0) + 0x16);
        } else {
            hud_queue_layout_at(0x94, 0x91, 1, (u8 *)"#\0", 0x19);
        }
    } else {
        hud_queue_layout_at(0x94, 0x6E, 1, (u8 *)"#\0", 0x31);
    }
    hud_set_layout_position(0xD0, 0xAF);
    if (gMenuChoice < 2) {
        if (gSaveSlots[slot].index >= 0) {
            hud_queue_layout_at_current_position((u8 *)"#\0", (gMenuChoice != 0) + 0x18);
        }
        if (gMenuChoice == 0) {
            if (gMenuState->buttons & 0x10) {
                s32 copy;

                gMenuScreen = 7;
                gMenuFadeCallback = game_continue;
                gMenuFadeSpeed = 3;
                gSaveSlotPlaying = slot;
                gSaveMostTasks = -1;
                gSaveScanning = 0;
                copy = gSaveSlots[slot].unk_0E;
                save_request_load(copy);
                sound = 0x500;
            }
        } else if (gMenuState->buttons & 0x10) {
            gMenuChoice = 2;
            sound = 0x500;
        }
    } else {
        hud_queue_layout_at(0x6C, 0xAF, 1, (u8 *)"#\0", (gMenuChoice == 3) + 0x1F);
        hud_queue_layout_at(0xBC, 0xAF, 1, (u8 *)"#\0", (gMenuChoice == 2) + 0x1D);
        if (gMenuState->buttons & 0x10) {
            if (gMenuChoice == 3) {
                gMenuChoice = 0;
                save_request_erase(slot);
                gCheckpointLevel = LEVEL_W1_TRAINING;
                gCheckpointEntrance = 0;
                gStoryScore = 0;
                task_reset_all();
                gSaveSlots[slot].status = 0x18;
                gSaveSlots[slot].score = 0;
                gSaveSlots[slot].index = -1;
                gTitleLoadStep = 0;
            } else {
                gMenuChoice = 1;
            }
            sound = 0x500;
        } else if (gMenuState->buttons & 0x20) {
            gMenuChoice = 1;
        }
        gMenuState->buttons &= 0xFFDF;
    }
    if (sound != 0) {
        sound_play_with_pan(sound, 0x4650, 0x40, 0, 0);
    }
}

void match_options_load(void);
s8 gOptions[23];

void menu_update_match_select(void) {
    s32 fade;
    s32 count;
    s32 i;
    s32 sel;
    s32 sum;
    s32 x;
    s32 v;
    s32 alpha;
    f32 step;
    s32 team;

    alpha = gMenuTravelFade;
    if (gMenuState->page != 0) {
        fade = alpha;
        if (gMenuPageNext != -1) {
            gMenuState->buttons &= 0xFFDF;
            i = gMenuPageFade - (gFrameTicks << 5);
            if (i <= 0) {
                gMenuPageFade = 0;
                gMenuState->setupScreen = gMenuPageNext;
                if (gMenuPageNext == 2) {
                    gOptionsChanged = 0;
                    gMenuStickXBlockMask = 1;
                    gOptionCursor = 0;
                }
                match_options_load();
                gMenuPageNext = -1;
                return;
            }
            alpha = gMenuPageFade = i;
            if (gMenuPageNext != 2) {
                fade = alpha;
            }
        } else {
            i = gMenuPageFade + (gFrameTicks << 5);
            if (i >= 0x100) {
                i = 0xFF;
            }
            gMenuPageFade = i;
            alpha = (alpha * i) >> 8;
            if (alpha >= 0xFE) {
                alpha = 0xFF;
            }
        }
        count = gMenuPageRuleCounts[gMenuState->page - 1];
        gBotCount = 0;
        gTeamSizeShift = 0;
        gMenuCharactersShown = 0;
        if (gMenuState->buttons & 0xC) {
            gMenuChoice = 1 - gMenuChoice;
            sound_play_with_pan(0x62D, 0x4650, 0x40, 0, 0);
        }
        hud_set_primary_rgba(0xFF, 0xFF, 0xFF, fade);
        hud_queue_layout_at(0x94, 0x7E, 1, (u8 *)"#\0", 0x1A);
        hud_set_primary_rgba(0xFF, 0xFF, 0xFF, alpha);
        hud_queue_layout_at(0xD5, 0x7E, 1, (u8 *)"#\0", (gMenuChoice == 1) + 0x1B);
        if (alpha == 0xFF && gMenuChoice == 0) {
            // RULE-EXCEPTION: redundant test, the reference tests count == 5 twice (0x151E066C and 0x151E0674 bne s3,s1); count != 5 || gMenuMarkerMove == 0.0f scores 870
            if (count != 5 || (count == 5 && gMenuMarkerMove == 0.0f)) {
                if (gMenuState->buttons & 1) {
                    gMenuMarkerMove = 1.0f;
                    gMenuState->cursor--;
                    sound_play_with_pan(0x62D, 0x4650, 0x40, 0, 0);
                } else if (gMenuState->buttons & 2) {
                    gMenuMarkerMove = -1.0f;
                    gMenuState->cursor++;
                    sound_play_with_pan(0x62D, 0x4650, 0x40, 0, 0);
                }
            }
        }
        if (gMenuState->cursor < 0) {
            gMenuState->cursor += count;
        }
        if (gMenuState->cursor >= count) {
            gMenuState->cursor -= count;
        }
        sel = gMenuState->cursor;
        sum = 0;
        for (i = 0; i < gMenuState->page - 1; i++) {
            sum += gMenuPageRuleCounts[i];
        }
        gMenuState->rules = gMenuState->cursor + sum;
        if (count != 5) {
            x = 0x8C - ((count * 28) >> 1);
            for (i = 0; i < count; i++) {
                hud_set_layout_position(0x53, x);
                v = gMatchRules[sum + i].label;
                if (i == sel && gMenuChoice == 0) {
                    v++;
                }
                hud_queue_layout_at_current_position((u8 *)"#\0", v);
                x += 0x1C;
            }
        } else {
            step = gFrameTicks * 0.05f;

            if (gMenuMarkerMove < 0.0f) {
                gMenuMarkerMove += step;
                if (gMenuMarkerMove > 0.0f) {
                    gMenuMarkerMove = 0.0f;
                }
            } else if (gMenuMarkerMove > 0.0f) {
                gMenuMarkerMove -= step;
                if (gMenuMarkerMove < 0.0f) {
                    gMenuMarkerMove = 0.0f;
                }
            }
            if (gMenuChoice == 0 && gMenuMarkerMove != 0.0f) {
                gMenuState->buttons &= 0xFFEF;
            }
        }
        if (alpha == 0xFF && (gMenuState->buttons & 0x10)) {
            gMenuState->buttons &= 0xFFDF;
            if (gMenuChoice == 0) {
                gMenuPageNext = 4;
                gOptions[0] = gMenuState->cursor;
                team = gMatchRules[gMenuState->rules].team;
                if (team < 0) {
                    // RULE-EXCEPTION: shift stride, (-team - 1) * 4 moves li t7,2 (reference 0x151E092C) and scores 960; (-1 - team) * 4 scores 1150
                    gMenuCharacterChoices[0] = gMatchDefaultCharacters[(-team - 1) << 2];
                } else {
                    gMenuCharacterChoices[0] = 0;
                }
                gJoinedPlayerCount = 1;
            } else {
                gMenuPageNext = 2;
                // RULE-EXCEPTION: same-value store, the reference repeats the 0xFFDF store (0x151E09B0..0x151E09BC lw/lhu/andi/sh); without it scores 898
                gMenuState->buttons &= 0xFFDF;
            }
        }
    }
}
void hud_set_layout_flags(u8);
void match_options_store(void);

void menu_update_match_options(void) {
    s32 sp24;
    s32 var_v1;

    hud_set_primary_rgba(0xFF, 0xFF, 0xFF, 0xFF);
    hud_queue_layout_at(0x94, 0x7E, 1, (u8 *)"#\0", 0x1A);
    hud_set_layout_flags(0x81);
    sp24 = gMatchOptionMasks[gMatchRules[gMenuState->rules].settingsIndex];
    if (gMenuPageNext == 0) {
        gMenuState->buttons &= 0xFFDF;
        var_v1 = gMenuPageFade - (gFrameTicks << 5);
        if (var_v1 <= 0) {
            gMenuState->setupScreen = 0;
            if (gOptionsChanged != 0) {
                match_options_store();
            }
            gOptionsChanged = 0;
            gMenuPageNext = -1;
            return;
        }
        gMenuPageFade = var_v1;
    } else {
        var_v1 = gMenuPageFade + (gFrameTicks << 5);
        if (var_v1 >= 0x100) {
            var_v1 = 0xFF;
        }
    }
    gMenuPageFade = var_v1;
    if (var_v1 != 0xFF) {
        gMenuState->buttons = 0;
    }
    option_menu_update(sp24, 1, 0, var_v1, 0);
    if (gMenuState->buttons & 0x20) {
        gMenuPageNext = 0;
    }
    gMenuState->buttons &= 0xFFDF;
}
void actor_remove(u8 *, s32);
void menu_spawn_character(s32, s32);
Actor *gMenuCharacters[4];
void menu_update_join(void) {
    s32 fade;
    s32 alpha;
    s32 i;
    s32 index;
    s32 j;
    s32 flags;
    s32 mode;
    s8 *table;
    u32 mask;
    s8 limit;
    s8 refresh;
    s8 found;
    s8 step;

    table = NULL;
    mask = -1;
    refresh = 0;
    if (gMenuPageNext != -1) {
        gMenuState->buttons &= 0xFFDF;
        fade = gMenuPageFade - (gFrameTicks << 5);
        if (fade <= 0) {
            gMenuPageFade = 0;
            gMenuState->setupScreen = gMenuPageNext;
            gMenuPageNext = -1;
            for (i = 0; i < 4; i++) {
                if (gMenuCharacters[i] != NULL) {
                    actor_remove((u8 *)gMenuCharacters[i], 1);
                    gMenuCharacters[i] = NULL;
                }
            }
            return;
        }
        gMenuPageFade = fade;
    } else {
        fade = gMenuPageFade + (gFrameTicks << 5);
        if (fade >= 0x100) {
            fade = 0xFF;
        }
        gMenuPageFade = fade;
    }
    alpha = fade;
    hud_set_primary_rgba(0xFF, 0xFF, 0xFF, alpha);
    if (gMatchRules[gMenuState->rules].team < 0) {
        mode = 5;
        i = -(gMatchRules[gMenuState->rules].team + 1);
        // RULE-EXCEPTION: shift stride, the reference shifts the slot twice (0x151E0CDC, 0x151E0CE4); i * 4 shares one shift with the mask index and scores 2290
        table = &gMatchDefaultCharacters[i << 2];
        mask = gMatchCharacterMasks[i];
        flags = gCheatFlags;
        if (flags & 0x20) {
            mask |= 0x8000;
        }
        if (flags & 0x10) {
            mask |= 0x10000;
        }
        if (flags & 0x40) {
            mask |= 0x30;
        }
        if (flags & 0x80) {
            mask |= 0x43C0;
        }
        if (flags & 0x100) {
            mask |= 0xE0800;
        }
        if (flags & 0x10000) {
            mask |= 0xA;
        }
        if (flags & 0x20000) {
            mask |= 0x300000;
        }
    } else {
        mode = 1;
    }
    if (gMenuState->page == 7) {
        limit = 2;
    } else {
        limit = 4;
    }
    gMenuCharactersShown = 0;
    if (mode == 5 && gMatchRules[gMenuState->rules].appearance != 8) {
        if (gMenuCharacters[0] == NULL) {
            menu_spawn_character(0, gMenuCharacterChoices[0]);
        }
        hud_queue_layout_at(0x94, 0x9B, 1, (u8 *)"#\0", 0x1A);
        gMenuCharactersShown = 1;
    }
    for (i = 1; i < 4; i++) {
        if (i < limit && alpha == 0xFF && (gPlayerPadPressed[i] & 0x1000)) {
            found = 0;
            for (index = 0; index < gJoinedPlayerCount; index++) {
                if (i == gMenuSlotPlayers[index]) {
                    gJoinedPlayerCount--;
                    found = 1;
                    for (j = index; j < gJoinedPlayerCount; j++) {
                        gMenuSlotPlayers[j] = gMenuSlotPlayers[j + 1];
                        gMenuCharacterChoices[j] = gMenuCharacterChoices[j + 1];
                    }
                }
            }
            if (!found) {
                index = 0;
                while (index < gJoinedPlayerCount && gMenuSlotPlayers[index] < i) {
                    index++;
                }
                for (j = gJoinedPlayerCount; j > index; j--) {
                    gMenuSlotPlayers[j] = gMenuSlotPlayers[j - 1];
                    gMenuCharacterChoices[j] = gMenuCharacterChoices[j - 1];
                }
                gMenuSlotPlayers[index] = i;
                if (table != NULL) {
                    gMenuCharacterChoices[index] = table[i];
                } else {
                    gMenuCharacterChoices[index] = i;
                }
                gJoinedPlayerCount++;
                if (gMenuCharacters[i] != NULL) {
                    refresh = 1;
                }
            }
        }
    }
    for (i = 0; i < gJoinedPlayerCount; i++) {
        gMenuSlotTeams[i] = i;
        if (gMenuCharactersShown != 0) {
            index = gMenuSlotPlayers[i];
            j = gMenuCharacterChoices[i];
            step = 1;
            if (gMenuState->playerButtons[index] & 8) {
                gMenuCharacterChoices[i]++;
                if (gMenuCharacterChoices[i] >= 0x16) {
                    gMenuCharacterChoices[i] = 0;
                }
            }
            if (gMenuState->playerButtons[index] & 4) {
                gMenuCharacterChoices[i]--;
                step = -1;
                if (gMenuCharacterChoices[i] < 0) {
                    gMenuCharacterChoices[i] = 0x15;
                }
            }
            while (!((1 << gMenuCharacterChoices[i]) & mask)) {
                gMenuCharacterChoices[i] += step;
                if (gMenuCharacterChoices[i] < 0) {
                    gMenuCharacterChoices[i] = 0x15;
                }
                if (gMenuCharacterChoices[i] >= 0x16) {
                    gMenuCharacterChoices[i] = 0;
                }
            }
            if (j != gMenuCharacterChoices[i] || refresh != 0) {
                menu_spawn_character(index, gMenuCharacterChoices[i]);
            }
        }
    }
    for (i = gJoinedPlayerCount; i < 0x10; i++) {
        gMenuSlotPlayers[i] = -1;
    }
    if (alpha == 0xFF) {
        if (gMenuState->buttons & 0x10) {
            gMenuFadeSpeed = 8;
            sound_play_with_pan(0x500, 0x7D00, 0x40, 0, 0);
            gMenuPageNext = mode;
        }
        if (gMenuState->buttons & 0x20) {
            gMenuPageNext = 0;
            gMenuChoice = 0;
        }
    }
    gMenuState->buttons &= 0xFFDF;
}
void hud_set_layout_position(s16, s16);
void match_start(void);
void match_start_intro(void);

void menu_update_bots(void) {
    s32 alpha;
    const s8 *limits;
    s32 limit;
    s32 i;
    s32 x;

    if (gMenuPageNext != -1) {
        gMenuState->buttons &= 0xFFDF;
        alpha = gMenuPageFade - (gFrameTicks << 5);
        if (alpha <= 0) {
            gMenuPageFade = 0;
            gMenuState->setupScreen = gMenuPageNext;
            gMenuPageNext = -1;
            return;
        }
        gMenuPageFade = alpha;
    } else {
        alpha = gMenuPageFade + (gFrameTicks << 5);
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
        gMenuPageFade = alpha;
    }
    hud_set_primary_rgba(0xFF, 0xFF, 0xFF, alpha);
    limits = gCharacterLimits[gBotLimitRows[-gMatchRules[gMenuState->rules].team - 1]];
    limit = *(limits - 1 + gJoinedPlayerCount);
    for (i = 0; i < gJoinedPlayerCount; i++) {
        if (gMenuSlotPlayers[i] >= 0) {
            if (gMenuState->playerButtons[gMenuSlotPlayers[i]] & 9) {
                gBotCount++;
                if (limit >= gJoinedPlayerCount + gBotCount) {
                    sound_play_with_pan(0x4FF, 0x4650, 0x40, 0, 0);
                }
            }
            if (gMenuState->playerButtons[gMenuSlotPlayers[i]] & 6) {
                gBotCount--;
                if (gBotCount >= 0) {
                    sound_play_with_pan(0x4FF, 0x4650, 0x40, 0, 0);
                }
            }
            if (gBotCount < 0) {
                gBotCount = 0;
            }
        }
    }
    if (limit < gJoinedPlayerCount + gBotCount) {
        gBotCount = limit - gJoinedPlayerCount;
    }
    limit = gJoinedPlayerCount + gBotCount;
    if (limit < 2) {
        limit = 2;
    }
    gBotCount = limit - gJoinedPlayerCount;
    for (i = gJoinedPlayerCount; i < limit; i++) {
        gMenuSlotPlayers[i] = -2;
        gMenuSlotTeams[i] = 0;
    }
    for (i = limit; i < 16; i++) gMenuSlotPlayers[i] = -1;
    if (alpha == 0xFF && (gMenuState->buttons & 0x10)) {
        gMenuScreen = 7;
        gMenuFadeSpeed = 8;
        sound_play_with_pan(0x500, 0x7D00, 0x40, 0, 0);
        if (gMatchRules[gMenuState->rules].introIndex == -1) {
            gMenuFadeCallback = match_start;
        } else {
            gMenuFadeCallback = match_start_intro;
        }
    }
    hud_queue_layout_at(0x94, 0x55, 1, (u8 *)"#\0", 0x1A);
    x = 0xA1 - gJoinedPlayerCount * 13 - gBotCount * 10;
    for (i = 0; i < limit; i++) {
        hud_set_layout_position(x, 0x82);
        if (gMenuSlotPlayers[i] >= 0) {
            hud_queue_layout_at_current_position((u8 *)"#\0", gMenuSlotPlayers[i] + 1);
            x += 0x1A;
        } else {
            hud_queue_layout_at_current_position((u8 *)"#\0", 5);
            x += 0x14;
        }
    }
    if (alpha == 0xFF && (gMenuState->buttons & 0x20)) {
        gMenuPageNext = 4;
    }
    gMenuState->buttons &= 0xFFDF;
}
typedef struct MatchTeamOffsets {
    s8 offsets[4];
} MatchTeamOffsets;

s32 match_add_partners(s32 *);
MatchTeamOffsets gTeamLabelOffsets = { { -12, -12, -12, -12 } };
void menu_update_teams(void) {
    s32 alpha;
    s32 i;
    const MatchTeamMode *entry;
    s8 minPlayers;
    s8 maxPlayers;
    s32 picks[4];
    s32 hasPicks;
    s8 counts[4];
    s32 team;
    s32 value;
    s16 y;
    s16 x;
    s16 xs[4];
    s16 ys[4];
    MatchTeamOffsets labelOffsets;
    s8 maxs[4];
    s8 rows[4];
    s32 sound;
    s8 teamSize;
    s8 other;
    s8 limit;
    s8 range;
    s16 spacing;
    s16 slot;

    sound = 0;
    labelOffsets = gTeamLabelOffsets;
    if (gMenuPageNext != -1) {
        gMenuState->buttons &= 0xFFDF;
        alpha = gMenuPageFade - (gFrameTicks << 5);
        if (alpha <= 0) {
            gMenuPageFade = 0;
            gMenuState->setupScreen = gMenuPageNext;
            gMenuPageNext = -1;
            return;
        }
        gMenuPageFade = alpha;
    } else {
        alpha = gMenuPageFade + (gFrameTicks << 5);
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
        gMenuPageFade = alpha;
    }
    hud_set_primary_rgba(0xFF, 0xFF, 0xFF, alpha);
    entry = &gTeamModes[gMatchRules[gMenuState->rules].team];
    other = entry->otherTeamSize;
    gTeamCount = entry->teams;
    gTeamColorIndices[0] = entry->colors[0];
    gTeamColorIndices[1] = entry->colors[1];
    gTeamColorIndices[2] = entry->colors[2];
    gTeamColorIndices[3] = entry->colors[3];
    if (gJoinedPlayerCount < 3) {
        minPlayers = entry->minPlayers;
        maxPlayers = entry->maxPlayers;
        teamSize = entry->teamSize;
    } else {
        minPlayers = entry->minPlayersLarge;
        maxPlayers = entry->maxPlayersLarge;
        teamSize = entry->teamSizeLarge;
    }
    for (i = 0; i < 4; i++) {
        maxs[i] = teamSize;
        if (other != 0 && i >= 1) {
            maxs[i] = other;
        }
    }
    // RULE-EXCEPTION: loop form, the reference steps the ys pointer before the counts pointer (0x151E192C addiu $v0,$v0,2 ... 0x151E1940 addiu $v1,$v1,1); a for loop with ys[i] scores 145
    i = 0;
    while (i < gTeamCount) {
        counts[i] = 0;
        ys[i++] = 0x6E;
    }
    for (i = 0; i < gJoinedPlayerCount; i++) {
        counts[gMenuSlotTeams[i]]++;
    }
    for (i = gJoinedPlayerCount; i < 16; i++) {
        gMenuSlotPlayers[i] = -1;
    }
    for (i = 0; i < gJoinedPlayerCount; i++) {
        if (gMenuSlotPlayers[i] >= 0) {
            team = gMenuSlotTeams[i];
            if (gMenuState->playerButtons[gMenuSlotPlayers[i]] & 0xF) {
                sound = 0x4FF;
            }
            if (gMenuState->playerButtons[gMenuSlotPlayers[i]] & 8) {
                gMenuSlotTeams[i]++;
            }
            if (gMenuState->playerButtons[gMenuSlotPlayers[i]] & 4) {
                gMenuSlotTeams[i]--;
            }
            if (gMenuState->playerButtons[gMenuSlotPlayers[i]] & 2) {
                gBotCount++;
            }
            if (gMenuState->playerButtons[gMenuSlotPlayers[i]] & 1) {
                gBotCount--;
            }
            if (gBotCount < 0) {
                gBotCount = 0;
                sound = 0;
            }
            gMenuSlotTeams[i] &= gTeamCount - 1;
            if (counts[gMenuSlotTeams[i]] >= maxs[gMenuSlotTeams[i]]) {
                gMenuSlotTeams[i] = team;
            }
            counts[gMenuSlotTeams[i]]++;
            counts[team]--;
        }
    }
    gTeamSize = 1;
    for (i = 0; i < gTeamCount; i++) {
        if (gTeamSize < counts[i]) {
            gTeamSize = counts[i];
        }
    }
    gTeamSize += gBotCount;
    while (gTeamSize * gTeamCount < minPlayers) {
        gTeamSize++;
        gBotCount++;
    }
    while (maxPlayers < gTeamSize * gTeamCount) {
        gTeamSize--;
        gBotCount--;
        if (gBotCount < 0) {
            gBotCount = 0;
        }
    }
    if (other != 0 && gTeamSize == 1) {
        other = 1;
    }
    for (i = 0; i < 4; i++) {
        value = gTeamSize;
        if (i == 1 && other != 0) {
            value = other;
        }
        rows[i] = value;
    }
    if (gTeamCount == 2) {
        if (gMenuState->buttons & 0x40) {
            gTeamSizeShift++;
        } else if (gMenuState->buttons & 0x80) {
            gTeamSizeShift--;
        }
        if (gJoinedPlayerCount >= 3) {
            gTeamSizeShift = 0;
        }
        range = gTeamSize;
        if (gTeamSizeShift < -range) {
            gTeamSizeShift = -range;
        } else if (gTeamSizeShift > range) {
            gTeamSizeShift = range;
        } else if (gMenuState->buttons & 0xC0) {
            sound = 0x4FF;
        }
        rows[0] += gTeamSizeShift;
        rows[1] -= gTeamSizeShift;
        for (i = 0; i < 2; i++) {
            limit = (i == 1 && other != 0) ? other : 8;
            if (rows[i] <= 0) {
                rows[i] = 1;
            }
            if (rows[i] > limit) {
                rows[i] = limit;
            }
        }
    }
    spacing = 0x128 / gTeamCount;
    x = spacing >> 1;
    slot = gJoinedPlayerCount;
    for (i = 0; i < gTeamCount; i++) {
        xs[i] = x;
        x += spacing;
        // RULE-EXCEPTION: reuse, value holds the row count here as well (0x151E1DE0 lb $a0 loads rows[i] before counts[i], and its range decides $a0/$v0 at 0x151E1BB4); reading rows[i] in the test scores 390
        value = rows[i];
        while (counts[i] < value) {
            gMenuSlotPlayers[slot] = -2;
            gMenuSlotTeams[slot] = i;
            counts[i]++;
            slot++;
        }
    }
    if (alpha == 0xFF) {
        if (gMenuState->buttons & 0x10) {
            gMenuScreen = 7;
            gMenuFadeCallback = match_start_intro;
            gMenuFadeSpeed = 8;
            sound = 0x500;
        } else if (gMenuState->buttons & 0x20) {
            gMenuPageNext = 4;
        }
    }
    gMenuState->buttons &= 0xFFDF;
    hud_set_primary_rgba(0xFF, 0xFF, 0, alpha);
    hud_set_layout_position(0x94, (gTeamCount == 4) * 32 + 0x78);
    hud_queue_layout_at_current_position((u8 *)"#\0", 0x1A);
    for (i = 0; i < gTeamCount; i++) {
        x = xs[i];
        // RULE-EXCEPTION: reuse, team holds the colour offset (0x151E1F4C mflo $t0 keeps the product in a coloured register and the frame has no free word for another local); the inline product scores 645
        team = gTeamColorIndices[i] * 3;
        hud_set_primary_rgba((gTeamColors + team)[0], (gTeamColors + team)[1], (gTeamColors + team)[2], alpha);
        hud_set_layout_position(x, 0x50);
        if (gTeamColorIndices[i] == 4) {
            hud_queue_layout_at_current_position((u8 *)"#\0", 9);
        } else if (gTeamColorIndices[i] == 5) {
            hud_queue_layout_at_current_position((u8 *)"#\0", 8);
        } else if (gTeamColorIndices[i] == 7) {
            hud_queue_layout_at_current_position((u8 *)"#\0", 0xA);
        } else if (gTeamColorIndices[i] == 8) {
            hud_queue_layout_at_current_position((u8 *)"#\0", 0xB);
        } else if (gTeamColorIndices[i] == 9) {
            hud_queue_layout_at_current_position((u8 *)"#\0", 0x34);
        } else {
            // RULE-EXCEPTION: reuse, team holds the glyph base (0x151E2038 li $t0,89 uses the same register); the inline form scores 50
            team = gTeamColorIndices[i] < 4 ? 0x59 : 0x4C;
            hud_queue_layout_at_current_position((u8 *)"#\0", team + gTeamColorIndices[i]);
        }
    }
    hasPicks = match_add_partners(picks);
    hud_set_primary_rgba(0xFF, 0xFF, 0xFF, alpha);
    for (i = 0; i < slot; i++) {
        team = gMenuSlotTeams[i];
        if (slot == gTeamCount) {
            labelOffsets.offsets[team] = 0;
        }
        x = xs[team] + labelOffsets.offsets[team];
        y = ys[team];
        labelOffsets.offsets[team] = -labelOffsets.offsets[team];
        if (labelOffsets.offsets[team] < 0) {
            ys[team] += 0x18;
        }
        hud_set_layout_position(x, y);
        if (gMenuSlotPlayers[i] >= 0) {
            hud_queue_layout_at_current_position((u8 *)"#\0", gMenuSlotPlayers[i] + 1);
            if (hasPicks != 0) {
                hud_queue_layout_at_current_position("    :%d", picks[i] + 1);
            }
        } else {
            hud_queue_layout_at_current_position((u8 *)"#\0", 5);
        }
    }
    if (sound != 0) {
        sound_play_with_pan(sound, (u16)(sound == 0x4FF ? 0x4650 : 0x7D00), 0x40, 0, 0);
    }
    if (gTeamCount == 2) {
        hud_queue_layout_at(0x94, 0xB4, 0x81, (u8 *)"#\0", 0x3A);
        hud_queue_layout_at(0x7B, 0xB4, 0x81, (u8 *)"#\0", 0x3B);
        hud_queue_layout_at(0xAD, 0xB4, 0x81, (u8 *)"#\0", 0x3C);
    }
}
void menu_update_fade_in(void);
void menu_update_results(void);

void menu_update_results_page(void) {
    gMenuStep = 3;
    menu_update_fade_in();
    menu_update_results();
    gMenuStep = 0;
}
void options_reset_invalid();

void match_options_load(void) {
    MatchSettings *record;
    s32 index;

    index = gMatchRules[gMenuState->rules].settingsIndex;
    record = &gMatchSettings[index];
    if (record->botLevel >= 5) {
        record->botLevel = 4;
    }
    // RULE-EXCEPTION: always-false test, botLevel is unsigned but the reference tests its sign (0x151E2308 lbu $v1,0x3($v0); 0x151E2320 bgezl $v1; 0x151E2328 sb $zero,0x3($v0))
    if (record->botLevel < 0) {
        record->botLevel = 0;
    }
    if (record->lives <= 0) {
        record->lives = 1;
    }
    gOptions[2] = record->lives;
    gOptions[3] = record->timeLimit;
    gOptions[0xB] = 0;
    gOptions[0x10] = record->botLevel;
    gOptions[0x11] = record->showRadar;
    switch (index) {
        case 0:
            gOptions[4] = record->unk_05;
            break;
        case 1:
        case 2:
            gOptions[0xD] = record->unk_05;
            gOptions[0xE] = record->unk_06;
            break;
        case 7:
            gOptions[0x12] = record->unk_05;
            break;
        case 5:
            gOptions[0x11] = 0;
            gOptions[0x12] = record->unk_05;
            break;
        case 8:
        case 9:
            gOptions[7] = record->unk_05;
            gOptions[0x13] = record->unk_06;
            gOptions[0x11] = 1;
            gOptions[3] = 2;
            break;
        default:
            break;
    }
    gOptions[0x16] = record->unk_08;
    gOptions[6] = record->scoreLimit;
    options_reset_invalid();
}
/* Unprototyped: the raw call passes gOptions, which the callee ignores. */
void match_settings_request_save();

void match_options_store(void) {
    MatchSettings *record;
    s32 index;

    index = gMatchRules[gMenuState->rules].settingsIndex;
    record = &gMatchSettings[index];
    record->unk_00 = 0;
    record->lives = gOptions[2];
    record->timeLimit = gOptions[3];
    record->botLevel = gOptions[0x10];
    record->showRadar = gOptions[0x11];
    switch (index) {
        case 0:
            record->unk_05 = gOptions[4];
            break;
        case 1:
        case 2:
            record->unk_05 = gOptions[0xD];
            record->unk_06 = gOptions[0xE];
            break;
        case 5:
        case 7:
            record->unk_05 = gOptions[0x12];
            break;
        case 8:
        case 9:
            record->unk_05 = gOptions[7];
            record->unk_06 = gOptions[0x13];
            break;
    }
    record->unk_08 = gOptions[0x16];
    record->scoreLimit = gOptions[6];
    match_settings_request_save(gOptions);
}

s32 match_add_partners(s32 *arg0) {
    s32 count;
    s32 i;
    s32 old;
    s32 slot;
    s8 used[4];
    s8 allowed[4];
    u8 mask;
    s16 available;

    if (arg0 == NULL) {
        gMatchPartnerSlots[0] = 0;
        gMatchPartnerSlots[1] = 0;
    }
    if (gMatchRules[gMenuState->rules].appearance == 8) {
        mask = 0;
        count = 0;
        if (gOptions[14] != 0) {
            for (i = 0; i < 4; i++) {
                used[i] = 0;
            }
            for (i = 0; i < 4; i++) {
                if (gMenuSlotPlayers[i] >= 0) {
                    count++;
                    used[gMenuSlotPlayers[i]] = 1;
                    mask |= 1 << gMenuSlotPlayers[i];
                }
            }
            available = gControllerConnectedMask;
            mask = available & ~mask;
            if (count < 3 && mask != 0) {
                for (i = 0; i < 4; i++) {
                    allowed[i] = 1;
                    if (count == 1 && !(available & (1 << i))) {
                        allowed[i] = 0;
                    }
                }
                slot = 0;
                if (arg0 == NULL) {
                    for (slot = 16; slot >= count * 2; slot--) {
                        gMenuSlotPlayers[slot] = gMenuSlotPlayers[slot - count];
                        gMenuSlotTeams[slot] = gMenuSlotTeams[slot - count];
                    }
                    slot = count;
                    for (i = 0; i < 4 && slot < count * 2; i++) {
                        if (used[i] == 0 && allowed[i] != 0) {
                            old = slot - count;
                            gMenuSlotPlayers[slot] = i;
                            gMenuSlotTeams[slot] = gMenuSlotTeams[old];
                            gMatchPartnerSlots[old] = slot;
                            gPlayerAppearances[slot] = 10;
                            slot++;
                        }
                    }
                } else {
                    for (i = 0; i < 4 && slot < count; i++) {
                        if (used[i] == 0 && allowed[i] != 0) {
                            arg0[slot] = i;
                            slot++;
                        }
                    }
                }
                return count;
            }
        }
    }
    return 0;
}


void task_reset_all(void);
void menu_check_code(void);
void level_request_change(s32, s32, s32, s32, s32);
void bzero(void *, u32);

void match_start(void) {
    s32 i;
    // RULE-EXCEPTION: frame, the reference keeps an untouched home at 0x48(sp); passing gMatchViewModesOneBased[gMatchSlotCount] directly gives frame 0x48 not 0x50 (score 124)
    s32 viewMode;
    s32 flags;
    s32 level;
    s32 count;
    s32 mask;
    s32 slot;
    const MatchRule *mode;
    s32 used;

    mode = &gMatchRules[gMenuState->rules];
    if (gOptions[3] < 3) {
        gOptions[3] = 0;
    }
    if (gMatchRestart) {
        if (gMatchPartnerCount) {
            for (slot = gMatchPartnerCount; slot < 0x10 - gMatchPartnerCount; slot++) {
                i = slot + gMatchPartnerCount;
                gMenuSlotPlayers[slot] = gMenuSlotPlayers[i];
                gMenuSlotTeams[slot] = gMenuSlotTeams[i];
            }
        }
    }
    gMatchRestart = 0;
    gMatchPartnerCount = 0;
    task_reset_all();
    gStoryScore = 0;
    bzero(gMenuState->players, 0x30);
    bzero(gMenuState->scores, 0x20);
    bzero(gPlayerDeaths, 0x20);
    gPauseRequested = 0;
    gPaused = 0;
    gMenuScreen = 0;
    gSaveSlotPlaying = -1;
    gPlayerPads[1] = 0xFF;
    gPlayerPads[2] = 0xFF;
    gPlayerPads[3] = 0xFF;
    level = mode->level;
    gMatchFreeForAll = mode->team < 0;
    flags = gMatchOptionMasks[mode->settingsIndex];
    gMatchHudFlags = gMatchHudFlagTable[mode->settingsIndex];
    gMatchFlags = gMatchFlagTable[mode->settingsIndex] | 1;
    if (flags & 0x80000) {
        gRaceReversed = gOptions[0x13];
    } else {
        gRaceReversed = 0;
    }
    if (flags & 8) {
        gMatchTicksLeft = gOptions[3] * 3600;
    } else {
        gMatchTicksLeft = 0;
    }
    if (flags & 0x10000) {
        gBotSkill = gOptions[0x10];
    } else {
        gBotSkill = 2;
    }
    if ((flags & 4) && gMatchTicksLeft == 0) {
        gMatchHudFlags |= 2;
        gMatchFlags = (u16)gMatchFlags & 0xFFFE;
    }
    if (gMatchHudFlags & 0x80) {
        gMatchHudFlags |= 0x1000;
    }
    if ((flags & 0x20000) && gOptions[0x11] != 0) {
        gMatchHudFlags |= 0x20;
    }
    if ((gMatchHudFlags & 0x100) && gMatchTicksLeft != 0) {
        gMatchHudFlags &= 0xFEFF;
        gMatchHudFlags |= 0x200;
    }
    gStartingLives = gOptions[2];
    gStartingGrenades = 3;
    gStartingScore = 0;
    gLevelChangeAirUsedTicks = 0;
    gMatchScoreTarget = gOptions[4];
    if (gOptions[3] >= 3) {
        gStartingLives = 99;
    }
    if (mode->appearance == 8) {
        // RULE-EXCEPTION: loop form, the reference's unrolled fill stores -4..-1(v1) in order from 0x151E2B8C and keeps mask in ra; a for loop scores 1256
        i = 0;
        do {
            gPlayerAppearances[i] = 8;
            i++;
        } while (i < 16);
        gMatchPartnerCount = match_add_partners(NULL);
    }
    mask = 1;
    gMatchSlotCount = 1;
    if (gMenuSlotPlayers[1] != -1) {
        mask |= 2;
        gPlayerPads[1] = gMenuSlotPlayers[1];
        gMatchSlotCount++;
    }
    if (gMenuSlotPlayers[2] != -1) {
        mask |= 4;
        gMatchSlotCount++;
        gPlayerPads[2] = gMenuSlotPlayers[2];
    }
    if (gMenuSlotPlayers[3] != -1) {
        mask |= 8;
        gPlayerPads[3] = gMenuSlotPlayers[3];
        gMatchSlotCount++;
    }
    for (i = 4; i < 16; i++) {
        // RULE-EXCEPTION: loop form, with the test wrapped around the body the -1 constant takes s0 and the frame is 0x58 not 0x50 (score 2129)
        if (gMenuSlotPlayers[i] == -1) {
            continue;
        }
        mask |= 1 << i;
        gMatchSlotCount++;
    }
    if (mode->appearance != 8) {
        if (gMenuCharactersShown != 0) {
            for (i = 0; gMenuSlotPlayers[i] >= 0 && i != 4; i++) {
                gPlayerAppearances[i] = gMenuCharacterTable[gMenuCharacterChoices[i]].appearance;
            }
            count = i;
        } else {
            count = 0;
        }
        for (i = count; i < 16; i++) {
            gPlayerAppearances[i] = mode->appearance;
            // RULE-EXCEPTION: loop form, as one else-if chain the -1 constant takes s0 and the frame is 0x58 not 0x50 (score 2129); a continue on the first arm alone also scores 0
            if (gMenuState->rules == 7) {
                if (gMenuSlotPlayers[i] < -1) {
                    gPlayerAppearances[i] = 0xB;
                }
                continue;
            }
            if (gMenuState->rules == 2) {
                if (gMenuSlotTeams[i] == 0) {
                    gPlayerAppearances[i] = 0xB;
                }
                continue;
            }
            if (gMenuState->rules == 8) {
                if (gMenuSlotTeams[i] != 0) {
                    gPlayerAppearances[i] = 3;
                } else {
                    gPlayerAppearances[i] = (random_u32() & 0xF) + 0x11;
                }
                continue;
            }
            if (gMenuSlotTeams[i] != 0 && mode->appearance == 4) {
                gPlayerAppearances[i] = 3;
            } else if (gMenuSlotPlayers[i] < -1 && mode->appearance == 0xB) {
                gPlayerAppearances[i] = (i & 3) + 0xC;
            }
        }
    }
    gWipeOpenOnLoad = 2;
    gPlayerCount = 0;
    gTeamsWithPlayersMask = 0;
    gPlayerCountWithBots = gMatchSlotCount;
    for (i = 0; i < gMatchSlotCount; i++) {
        if (gMenuSlotPlayers[i] >= 0) {
            gPlayerCount++;
            gTeamsWithPlayersMask |= 1 << gMenuSlotTeams[i];
        }
    }
    gPlayersAlive = gPlayerCount;
    gPlayersAliveWithBots = gPlayerCountWithBots;
    bzero(gPlayerLastAttackers, 0x10);
    gMatchWinner = -1;
    gNextPlaceOut = 4;
    for (i = 0; i < 16; i++) {
        gMatchPlacesOut[i] = -1;
        gMatchPlaces[i] = 0;
    }
    used = 0;
    if (gMatchFreeForAll != 0) {
        slot = 0;
        gNextPlaceOut = gPlayerCountWithBots;
        for (i = 0; i < gMatchSlotCount; i++) {
            if (gMenuSlotPlayers[i] >= 0) {
                gMenuSlotTeams[i] = gMenuSlotPlayers[i];
                used |= 1 << gMenuSlotTeams[i];
            } else {
                while ((1 << slot) & used) {
                    slot++;
                }
                gMenuSlotTeams[i] = slot;
                used |= 1 << slot;
                slot++;
            }
        }
    }
    gRaceBestTimes[0] = -1;
    gRaceBestTimes[1] = -1;
    gRaceTotalTimes[0] = -1;
    gRaceTotalTimes[1] = -1;
    gTeamScoresShown[0] = 0;
    gTeamScoresShown[1] = 0;
    menu_check_code();
    gMatchOver = 0;
    gChapterReplayMode = 0;
    gMatchFirstAppearance = gPlayerAppearances[0];
    viewMode = gMatchViewModesOneBased[gMatchSlotCount];
    level_request_change(6, level, 0, viewMode, mask);
}
void task_reset_all(void);
void chapter_complete_start_dependencies();
void task_propagate_related_completion(s32);
u8 chapter_load_tasks(s32, s32 *);
void chapter_free_tasks(void);
u16 task_get_level(s32);
s32 task_get_entrance(s32);
void player_set_stat(s16, s16, s32);
void menu_check_code(void);
void level_request_change(s32, s32, s32, s32, s32);

void chapter_start(void) {
    s32 sceneCount;
    s32 taskId;
    s32 startScore;

    startScore = 0;
    if (gChapterOverrideMode != 0) {
        taskId = gChapterTaskOverride;
    } else {
        chapter_load_tasks(gChapterSelected, &sceneCount);
        chapter_get_task(gChapterSelected, gSubChapterSelected, &taskId, &startScore);
        chapter_free_tasks();
    }
    task_reset_all();
    chapter_complete_start_dependencies(taskId);
    task_propagate_related_completion(taskId);
    gNextLevel = task_get_level(taskId);
    player_set_stat(0, 9, startScore);
    gStoryScore = startScore;
    gLevelEntrances[0] = task_get_entrance(taskId);
    if (gChapterOverrideMode == 2) {
        gLevelEntrances[0] = gDemoEntrance;
    }
    gMatchPartnerCount = 0;
    gRaceReversed = 0;
    gMatchFlags = 0;
    gSaveSlotPlaying = -1;
    gMenuScreen = 0;
    *(u8 *)&gWipeOpenOnLoad = 1;
    gPlayerCountWithBots = 1;
    gPlayerCount = 1;
    gPlayersAlive = 1;
    gPlayersAliveWithBots = 1;
    gStartingLives = 3;
    if (gCheatFlags & 0x200) {
        gStartingLives = 0x33;
    }
    gPlayerAppearances[0] = 0;
    gRespawnAfterDeath = 0;
    gTeamSize = 1;
    menu_check_code();
    *(u8 *)&gChapterReplayMode = 1;
    level_request_change(6, gNextLevel, task_get_entrance(taskId), 0, 1);
}
/* Call context: level_request_change: unique active declaration in the allowed source */
void level_request_change(s32, s32, s32, s32, s32);
extern void match_start(void);
extern s32 func_151F2CDC(void);
extern void func_151F2D6C(s32 arg0, s32 arg1);
extern void menu_update_fade_in(void);

void game_continue(void) {
    gStartingLives = 3;
    if (gCheatFlags & 0x200) {
        gStartingLives = 0x33;
    }
    gPlayerAppearances[0] = 0;
    gPlayerCountWithBots = 1;
    gPlayerCount = 1;
    gPlayersAlive = 1;
    gMatchFlags = 0;
    gPlayersAliveWithBots = 1;
    gRaceReversed = 0;
    gMenuScreen = 0;
    gChapterReplayMode = 0;
    level_request_change(6, (s32) gCheckpointLevel, (s32) gCheckpointEntrance, 0, 1);
    *(u8 *)&gWipeOpenOnLoad = 1;
    gTeamSize = 1;
    menu_check_code();
}
f32 sinf(f32);
f32 math_catmull_rom(f32 *, s32, f32);

/* Draws the option menu as a carousel (curved) or a list, then applies the pad input to the selected option. */
void option_menu_update(s32 mask, s32 curved, s32 arg2, u8 alpha, s8 fade) {
    s32 i;
    s32 count;
    s32 x;
    s32 y;
    s32 row;
    s32 half;
    s32 rows;
    s32 spacing;
    s32 pos;
    s32 cursor; // offset into the option table, then the selected option
    s32 index;
    s32 forward;
    s32 value;
    s32 next;
    s32 type;
    s32 selected;
    s32 shade;
    f32 xs[15];
    f32 ys[14];
    f32 t;
    s8 shown;
    s32 width;
    s32 top;
    s32 old;
    s32 start;

    count = 0;
    for (i = 0; i < 23; i++) {
        if (mask & (1 << i)) {
            count++;
        }
    }
    half = count >> 1;
    index = half;
    if (arg2 != 0 && gMenuMarkerMove != 0.0f) {
        gMenuState->buttons &= ~3;
    }
    pos = 0x46;
    if (curved != 0) {
        rows = half;
        if (count >= 4 && (count & 1)) {
            rows = half + 1;
        }
        spacing = 0x82 / (rows + 1);
        if (count >= 4) {
            spacing -= 5;
        }
        for (i = 0; i < count; i++) {
            // RULE-EXCEPTION: one value under two names (maintainer ruling 2026-12-22, MATCH-PENDING): next indexes the
            // arrays and i + 1 stands in the half test. The ROM computes i + 1 again for that test (0x151E351C) and
            // steps i + 2 in its own register ($t0, 0x151E34BC and 0x151E35F8); without it (i + 1 everywhere) scores
            // 10813, next everywhere 4905.
            next = i + 1;
            ys[next] = pos;
            if (i == 0) {
                xs[next] = 148.0f;
                pos += spacing;
            } else if (i < half) {
                xs[next] = 222.0f;
                pos += spacing;
                if (i + 1 != half || (count & 1)) {
                    pos += 0x10;
                }
            } else if (i == half) {
                if (count & 1) {
                    xs[next] = 222.0f;
                } else {
                    xs[next] = 148.0f;
                    pos -= spacing;
                }
            } else {
                pos -= spacing + 0x10;
                xs[next] = 74.0f;
            }
        }
        pos = 0x46;
        xs[0] = xs[count];
        ys[0] = ys[count];
        xs[count + 1] = xs[1];
        ys[count + 1] = ys[1];
        xs[count + 2] = xs[2];
        ys[count + 2] = ys[2];
        t = sinf(gOptionCursorMove * 3.14159f - 1.570795f) * 0.5f + 0.5f;
        index = 0;
        for (i = 0; i < 23; i++) {
            if (i < gOptionCursor && (mask & (1 << i))) {
                index++;
            }
        }
        if (index >= count) {
            index = 0;
        }
    }
    if (fade) {
        gOptionValueFade += 0x5C;
        if (gOptionValueFade >= 0x100) {
            gOptionValueFade = 0xFF;
        }
        shade = gOptionValueFade;
        if (shade < 0) {
            shade = -shade;
        }
        shade = (alpha * shade) >> 8;
        if (shade >= 0xFE) {
            shade = 0xFF;
        }
        if (gOptionValueFade < 0) {
            shown = gOptionValueOld;
        } else {
            shown = gOptions[gOptionCursor];
        }
    } else {
        gOptionValueFade = 0xFF;
        shade = alpha;
    }
    selected = 0;
    cursor = 0;
    row = 0;
    for (i = 0; i < 23; i++) {
        type = gOptionRecords[cursor + 1];
        if (mask & (1 << i)) {
            value = gOptions[i];
            if (i == gOptionCursor) {
                selected = row;
            }
            if (curved != 0) {
                x = math_catmull_rom(xs, index, t);
                y = math_catmull_rom(ys, index, t);
                index--;
                if (index < 0) {
                    index += count;
                }
            } else {
                y = pos;
                x = 0x94;
                pos += 0x22;
            }
            hud_set_primary_rgba(0xFF, 0xFF, 0xFF, shade);
            hud_set_layout_position(x, y);
            if (gOptionRecords[cursor] >= 0) {
                hud_queue_layout_at_current_position(gMenuTexts[gOptionRecords[cursor]]);
            } else if (gOptionRecords[cursor] < -1) {
                hud_set_layout_position(x, y + 9);
                hud_queue_layout_at_current_position((u8 *)"#\0", -gOptionRecords[cursor]);
                hud_set_layout_position(x, y + 0x16);
            }
            if (i == gOptionCursor && gOptionCursorMove <= 0.0f) {
                hud_set_primary_rgba(0xFF, 0xFF, 0xFF, shade);
                if (fade) {
                    value = shown;
                }
            } else if (fade) {
                hud_set_primary_rgba(0xFF, 0xFF, 0xFF, alpha);
            } else {
                hud_set_primary_rgba(0xFF, 0xFF, 0xFF, alpha >> 2);
            }
            if (type < 0) {
                if (type < -1) {
                    hud_queue_layout_at_current_position((u8 *)"#\0", value - type);
                }
            } else {
                switch (type) {
                case 0x7F:
                    hud_queue_layout_at_current_position(gMenuTexts[value != 0]);
                    break;
                case 0x7E:
                    hud_queue_layout_at_current_position("%d", value);
                    break;
                case 0x7A:
                    if (value == 0) {
                        hud_queue_layout_at_current_position("%s", gMenuTexts[0x73]);
                    } else {
                        hud_queue_layout_at_current_position("%d", value);
                    }
                    break;
                case 0x7B:
                    if (gOptions[3] >= 3) {
                        hud_queue_layout_at_current_position("%s", gMenuTexts[0x2D]);
                    } else {
                        hud_queue_layout_at_current_position("%d", value);
                    }
                    break;
                case 0x7C:
                    hud_queue_layout_at_current_position("%d", value * 1000);
                    break;
                case 0x7D:
                    if (value >= 3) {
                        hud_queue_layout_at_current_position("%d %s", value, gMenuTexts[0x72]);
                    } else {
                        hud_queue_layout_at_current_position(gMenuTexts[0x73]);
                    }
                    break;
                default:
                    hud_queue_layout_at_current_position(gMenuTexts[gOptionRecords[cursor + 1 + value]]);
                    break;
                }
            }
            row++;
        }
        switch (type) {
        case 0x7A:
        case 0x7B:
        case 0x7C:
        case 0x7D:
        case 0x7E:
        case 0x7F:
            cursor += 2;
            break;
        default:
            if (type >= 0) {
                cursor += gOptionMaximums[i] + 2;
            } else {
                cursor += 2;
            }
            break;
        }
        if (gOptions[i] < gOptionMinimums[i]) {
            gOptions[i] = gOptionMinimums[i];
            gOptionsChanged = 1;
        }
        if (gOptionMaximums[i] < gOptions[i]) {
            gOptions[i] = gOptionMaximums[i];
            gOptionsChanged = 1;
        }
    }
    // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): cursor holds the offset into the
    // option table, then the selected option; the ROM keeps both in $s3 (cleared at 0x151E3880, set from $a1 at
    // 0x151E3CE8). Without it a separate local for the option scores 681, one for the offset 820.
    cursor = gOptionCursor;
    forward = 1;
    if (gOptionValueFade != 0xFF) {
        gMenuState->buttons = 0;
    }
    old = gOptions[cursor];
    start = cursor;
    if (gOptionCursorMove <= 0.0f) {
        // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): i holds the loop index, then
        // the value-changed flag; the ROM clears the loop register $s0 for the flag at 0x151E3D30, although the flag
        // does not live across a call. Without it a separate flag (function or block scope, s32 or s8) scores 1581.
        i = 0;
        if (curved != 0) {
            if (gMenuState->buttons & 1) {
                gOptions[cursor]++;
                gOptionsChanged = 1;
                i = 1;
            } else if (gMenuState->buttons & 2) {
                gOptions[cursor]--;
                gOptionsChanged = 1;
                i = 1;
            } else if (gMenuState->buttons & 8) {
                gOptionCursorMoveSpeed = 0.075f;
            } else if (gMenuState->buttons & 4) {
                cursor--;
                if (cursor < 0) {
                    cursor += 23;
                }
                forward = 0;
                gOptionCursorMoveSpeed = -0.075f;
                gOptionCursorMove = 1.0f;
            }
            if (i && cursor == 2) {
                gOptions[3] = 2;
            }
        } else {
            if (gMenuState->buttons & 4) {
                gOptions[cursor]--;
                gOptionsChanged = 1;
                i = 1;
            } else if (gMenuState->buttons & 8) {
                gOptions[cursor]++;
                gOptionsChanged = 1;
                i = 1;
            } else if (gMenuState->buttons & 2) {
                gOptionCursorMoveSpeed = 1.0f;
            } else if (gMenuState->buttons & 1) {
                cursor--;
                if (cursor < 0) {
                    cursor += 23;
                }
                forward = 0;
                gOptionCursorMove = 0.0f;
            }
            if (i && cursor == 2) {
                gOptions[3] = 2;
            }
        }
        if (gMenuState->buttons & 0xF) {
            sound_play_with_pan(0x4FF, 0x4650, 0x40, 0, 0);
        }
        if (gOptions[cursor] < gOptionMinimums[cursor]) {
            gOptions[cursor] = gOptionMaximums[cursor];
            gOptionsChanged = 1;
        }
        if (gOptionMaximums[cursor] < gOptions[cursor]) {
            gOptions[cursor] = gOptionMinimums[cursor];
            gOptionsChanged = 1;
        }
    }
    gOptionCursorMove += gOptionCursorMoveSpeed * gFrameTicks;
    if (gOptionCursorMove >= 1.0f) {
        cursor++;
        if (cursor >= 23) {
            cursor -= 23;
        }
        gOptionCursorMoveSpeed = 0.0f;
        gOptionCursorMove = 0.0f;
    } else if (gOptionCursorMove <= 0.0f) {
        gOptionCursorMoveSpeed = 0.0f;
        gOptionCursorMove = 0.0f;
    }
    while (forward && !(mask & (1 << cursor))) {
        cursor++;
        if (cursor >= 23) {
            cursor -= 23;
        }
    }
    while (!forward && !(mask & (1 << cursor))) {
        cursor--;
        if (cursor < 0) {
            cursor += 23;
        }
    }
    if (cursor == start && old != gOptions[cursor]) {
        gOptionValueFade = -0xFF;
        gOptionValueOld = old;
    }
    gOptionCursor = cursor;
    if (arg2 != 0) {
        // RULE-EXCEPTION: constant-only start value (maintainer ruling 2026-12-22, MATCH-PENDING): width slides from
        // 100 to 100. The ROM converts an integer zero (0x151E40D0 mtc1 $zero, 0x151E40DC cvt.s.w); without it the
        // literal difference 100 - 100 scores 2465.
        width = 100;
        width = (width + gMenuMarkerMove * (100 - width)) * 0.5f;
        top = (gMenuMarkerLine * 0x22 + 0x46) + gMenuMarkerMove * ((selected - gMenuMarkerLine) * 0x22);
        width += 20.0f * sinf(gMenuMarkerMove * 3.1415f);
        hud_set_primary_rgba(0xFF, 0xFF, 0xFF, alpha);
        hud_queue_layout_at(width + 0x94, top, 1, (u8 *)"#\0", 0x1A);
        hud_queue_layout_at(0x94 - width, top, 1, (u8 *)"#\0", 0x1A);
        if (selected != gMenuMarkerLine) {
            gMenuMarkerMove += 0.1f * gFrameTicks;
            if (gMenuMarkerMove >= 1.0f) {
                gMenuMarkerLine = selected;
                gMenuMarkerMove = 0.0f;
            }
        }
    }
}
void menu_update_match_intro(void) {
    if (gMenuStep != 0) {
        gMenuStep = 0;
        return;
    }
    menu_update_fade_in();
    if ((gMenuButtonsPressed != 0) || (gCutsceneState[0] != 1)) {
        if ((gCutsceneState[0] == 1) && (func_151F2CDC() == 1)) {
            func_151F2D6C(0, 0x2DE0);
        }
        gMenuScreen = 7;
        gMenuFadeCallback = match_start;
        gMenuFadeSpeed = 8;
    }
}
void cutscene_start(s32, s32, s32, s32, s32);

void match_start_intro(void) {
    const MatchCutscene *entry;
    s8 introIndex;
    s8 sceneIndex;

    introIndex = gMatchRules[gMenuState->rules].introIndex;
    if (introIndex >= 0) {
        entry = &gMatchIntroScenes[introIndex];
        if (gMenuSlotTeams[0] != 0) {
            sceneIndex = entry->selected;
        } else {
            sceneIndex = entry->alternate;
        }
        cutscene_start(entry->level, sceneIndex, 0, 0, 0);
        gMenuStep = 1;
        gMenuScreen = 5;
        gPlayerCountWithBots = 1;
        gPlayerCount = 1;
    } else {
        match_start();
    }
}
void player_pads_reset(void);



void hud_set_layout_position(s16, s16);
void hud_queue_time(s32, s32, s32, s32);
void menu_return_to_title(void);



/* match_start reads these bytes as gMatchViewModesOneBased[gMatchSlotCount], counting from 1. */
u8 gMatchViewModes[4] = { 0, 2, 3, 4 };

void menu_update_results(void) {
    s8 sceneIndex;
    s32 i;
    s32 y;
    s32 count;
    s8 ready;
    s8 joined;
    s8 stickX;
    const MatchCutscene *entry;
    s8 resultIndex;
    s32 j;
    static s8 sResultsPrevStickX = 0;

    if (gMenuStep == 1) {
        resultIndex = gMatchRules[gMenuState->rules].resultIndex;
        entry = &gMatchResultScenes[resultIndex];
        sceneIndex = entry->alternate;
        if (gMenuState->rules == 0) {
            // RULE-EXCEPTION: reuse, count first holds the no-player-joined flag; a separate flag local adds a named home below count and scores 61 (frame still 0x60, 0x151E43DC addiu sp,sp,-96)
            count = 1;
            for (i = 0; i < gMatchSlotCount; i++) {
                if (gMenuSlotPlayers[i] >= 0 && gMatchPlaces[gMenuSlotTeams[i]] == 1) {
                    count = 0;
                }
            }
            if (count != 0) {
                sceneIndex = entry->selected;
            }
        } else if (gMatchPlaces[0] != 1) {
            sceneIndex = entry->selected;
        }
        cutscene_start(entry->level, sceneIndex, 0, 0, 0);
        gMenuStep = 0;
        return;
    }
    if (gMenuState->rules != 11 && gMenuState->rules != 12) {
        menu_update_fade_in();
    }
    if (gMenuStep == 2 || gMenuStep == 3 || gMenuStep == 4) {
        gHudFade += gFrameTicks * 4;
        if (gHudFade >= 0x100) {
            gHudFade = 0xFF;
        }
        gTextBoxHudAlpha = 0xFF - gHudFade;
        hud_set_primary_rgba(0xFF, 0xFF, 0, gHudFade);
        hud_queue_layout_at(0x94, 0x14, 0x81, (u8 *)"#\0", 0x4B);
        hud_queue_layout_at_current_position(" ");
        hud_set_primary_rgba(0xFF, 0xFF, 0xFF, gHudFade);
        hud_set_layout_position(0x94, 0x32);
        if (gMenuStep == 4) {
            gCameras->movementMode = 0x80000;
        }
        if (gMatchRules[gMenuState->rules].team < 0) {
            if (gMenuState->rules == 11 || gMenuState->rules == 12) {
                y = 0x48;
                for (i = 0; i < gMatchSlotCount; i++) {
                    if (gMenuSlotPlayers[i] >= 0) {
                        // RULE-EXCEPTION: reuse, count holds the player's character here; a separate local scores 876, indexing gMatchPlaces[i] inline 1593
                        count = gMatchPlaces[i];
                        hud_queue_layout_at(0x58, y, 0x81, "       : %s", gMenuTexts[count + 0x5D]);
                        hud_queue_time(0x8A, y, gRaceTotalTimes[i], 0x80);
                        hud_queue_time(0xBC, y, gRaceBestTimes[i], 0x80);
                        hud_queue_layout_at(0xA8, y, 0x80, "(");
                        hud_queue_layout_at(0xD6, y, 0x80, ")");
                        y += 0x12;
                    }
                }
            }
        } else {
            count = 0;
            for (i = 0; i < gMatchSlotCount; i++) {
                if (gMenuSlotPlayers[i] >= 0) {
                    count++;
                }
            }
            joined = 0;
            for (i = 0; i < 4; i++) {
                if (gMatchPlaces[i] == 1) {
                    joined++;
                }
            }
            // RULE-EXCEPTION: once-used copy, the reference makes the comparison an s8 value before testing it (0x151E47C0 slti $t2,$a0,2; xori $t2,$t2,1; sll $t9,$t2,24; sra $t3,$t9,24); testing joined >= 2 directly scores 1425
            ready = joined >= 2;
            if (ready) {
                hud_queue_layout_at(0x94, 0x32, 0x81, (u8 *)"#\0", 0x58);
            } else if (count == 1) {
                hud_queue_layout_at(0x76, 0x32, 0x81, (u8 *)"#\0", 0x52);
                // RULE-EXCEPTION: reuse, count holds the text id here; a separate local scores 41
                if (gMatchPlaces[gMenuSlotTeams[0]] == 1) {
                    count = 0x56;
                } else {
                    count = 0x57;
                }
                hud_queue_layout_at(0xB2, 0x32, 0x81, (u8 *)"#\0", count);
            } else {
                for (i = 0; i < 4; i++) {
                    if (gMatchPlaces[i] == 1) {
                        hud_queue_layout_at(0x71 - (gTeamColorIndices[i] == 4 ? -12 : 0), 0x32, 0x81, (u8 *)"#\0", gTeamColorIndices[i] + 0x4C);
                        hud_queue_layout_at((gTeamColorIndices[i] == 4 ? 0x15 : 0) + 0xB7, 0x32, 0x81, (u8 *)"#\0", 0x56);
                        i = 4;
                    }
                }
            }
        }
        stickX = gFirstPadStickX;
        if ((sResultsPrevStickX >= -30 && stickX < -30) || (sResultsPrevStickX < 31 && stickX >= 31)) {
            gMenuChoice = 1 - gMenuChoice;
            sound_play_with_pan(0x62D, 0x4650, 0x40, 0, 0);
        }
        sResultsPrevStickX = stickX;
        hud_queue_layout_at(0x53, 0xB4, 1, (u8 *)"#\0", (gMenuChoice == 0) + 0x21);
        hud_queue_layout_at(0xD5, 0xB4, 1, (u8 *)"#\0", (gMenuChoice == 1) + 0xE);
        hud_queue_layout_at(0x94, 0xB4, 1, (u8 *)"#\0", 0x1A);
        if ((gMenuButtonsPressed & 0x8000) || gMenuTicks >= 0x961) {
            if (gCutsceneState[0] == 1 && func_151F2CDC() == 1) {
                func_151F2D6C(0, 0x2DE0);
            }
            if (gMenuTicks >= 0x961) {
                gMenuChoice = 1;
            }
            gMenuScreen = 7;
            if (gMenuChoice == 0) {
                if (gMatchPartnerCount != 0) {
                    for (j = gMatchPartnerCount; j < 16 - gMatchPartnerCount; j++) {
                        i = j + gMatchPartnerCount;
                        gMenuSlotPlayers[j] = gMenuSlotPlayers[i];
                        gMenuSlotTeams[j] = gMenuSlotTeams[i];
                    }
                    gMatchPartnerCount = 0;
                }
                gMenuFadeCallback = match_start;
            } else {
                gMenuState->setupScreen = 4;
                if (gMenuStep == 3) {
                    gMenuScreen = 3;
                } else {
                    gMenuFadeCallback = menu_return_to_title;
                }
            }
            gMenuFadeSpeed = 8;
            gMenuStep = 0;
            player_pads_reset();
            gPlayerCountWithBots = 1;
            gPlayerCount = 1;
        }
    } else if (gMenuButtonsPressed != 0 || gCutsceneEndHoldState == 2) {
        gHudFade = 0;
        gMenuStep = 2;
    }
    gMenuState->buttons &= 0xFFDF;
}

/* The camera travel sounds of the two menu layouts (menu_update_camera) and the four places where a
 * chosen character stands (menu_spawn_character). In the ROM they stand after the last string of
 * menu_update_results, which is the last string of the unit.
 */
const MenuStopMusic gMenuStopMusic[6] = { { 40, 41 }, { 38, 39 }, { 38, 39 }, { 38, 39 }, { 38, 39 }, { 38, 39 } };
const MenuStopMusic gMatchMenuStopMusic[8] = {
    { 41, 40 },
    { 42, 43 },
    { 42, 43 },
    { 42, 43 },
    { 42, 43 },
    { 42, 43 },
    { 42, 43 },
    { 42, 43 },
};
const Game20F9A0SpawnPosition gMenuCharacterPositions[4] = {
    { -30, -5, -52, 201, 0 },
    { -9, -5, -52, 192, 0 },
    { 11, -5, -52, 192, 0 },
    { 32, -5, -52, 179, 0 },
};

void match_show_results(void) {
    s16 level;
    s8 resultIndex;
    s8 count;
    s32 i;

    gMenuChoice = 0;
    gPauseRequested = 0;
    gTitleLoadStep = 0;
    gMenuTicks = 0;
    count = 0;
    resultIndex = gMatchRules[gMenuState->rules].resultIndex;
    gMatchHudFlags &= 0xF369;
    if (gMatchRules[gMenuState->rules].team >= 0) {
        for (i = 0; i < 4; i++) {
            if (gMatchPlaces[i] == 1) count++;
        }
        count = count >= 2;
    }
    if (resultIndex < 0 || count != 0) {
        if (resultIndex == -2 && gGameEndArgument == 0) {
            gMenuScreen = 6;
            gMenuStep = 2;
            gMatchHudFlags = 0;
            return;
        }
        level = 0x1D;
        if (count == 0) {
            gMenuScreen = 3;
        } else {
            gMenuScreen = 6;
            gMenuStep = 4;
        }
    } else {
        level = gMatchResultScenes[resultIndex].level;
        gMenuScreen = 6;
        gMenuStep = 1;
    }
    gChapterReplayMode = 0;
    level_request_change(6, level, 0, 0, 1);
    player_pads_reset();
    gPlayerCountWithBots = 1;
    gPlayerCount = 1;
}

void menu_show_game_over(void) {
    gMenuScreen = 0xA;
}

void menu_update_game_over(void) {
    if (gMenuButtonsPressed & 0x8020) {
        gMenuScreen = 4;
    }
}
void player_pads_reset(void);
void level_request_change(s32, s32, s32, s32, s32);

void menu_return_to_title(void) {
    gHudFade = 0;
    player_pads_reset();
    gMenuScreen = 3;
    gTitleLoadStep = 0;
    gMenuStep = 0;
    gChapterReplayMode = 0;
    level_request_change(6, LEVEL_FRONTEND, 0, 0, 1);
}
void menu_update_pulse(void);

void menu_update_end_picture(void) {
    menu_update_fade_in();
    menu_update_pulse();
    if (gMenuTicks >= 0x4B1) {
        gMenuButtonsPressed |= 0x8000;
    }
    if (gMenuButtonsPressed != 0) {
        gMenuScreen = 7;
        gMenuFadeCallback = menu_return_to_title;
        gMenuFadeSpeed = 8;
    }
}

void menu_update_fade_out(void) {
    s32 alpha;

    gMenuInverseFade = 1.0f - (f32)(u32)gMenuFade / 255.0f;
    if (gMenuFadeSpeed == 0xFF) {
        if (gWipeLevels[0] > 0.87f) {
            gMenuFade += gFrameTicks;
            if (gMenuFade < 0x55) {
                gWipeSpeeds[0] = 0.000001f;
            } else {
                gWipeSpeeds[0] = 0.011111111f;
            }
        }
        if (gWipeLevels[0] < 1.0f) {
            return;
        }
        if (gMenuFade < 0x6E) {
            return;
        }
    } else if (gMenuFade != 0xFF) {
        alpha = gMenuFade + gFrameTicks * gMenuFadeSpeed;
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
        gMenuFade = alpha;
        return;
    }
    gMenuFade = 0xFF;
    gMenuFadeSpeed = 8;
    gMenuInverseFade = 1.0f;
    gMenuFadeCallback();
}

void menu_state_reset(void) {
    gMenuState->turn = 0.0f;
    gMenuState->turnSpeed = 0.0f;
    gMenuState->stop = 0;
    gMenuState->buttons = 0;
    gMenuState->mode = 0;
    gMenuState->setupScreen = 0;
    gMenuState->cursor = 0;
    gMenuState->queuedTurn = 0;
    gMenuState->turnOnReturn = 0;
    gMenuState->sway = 0.0f;
    gMenuState->route = 0;
    gMenuState->swayDir[0] = 0.0f;
    gMenuState->swayDir[1] = 0.0f;
    gMenuState->swayDir[2] = 0.0f;
    gMenuState->travelSpeed = 0.0f;
    gMenuState->travel = 0.0f;
}
void task_reset_all(void);
void menu_text_reset(void);

void menu_init(void) {
    s32 i;

    i = 0;
    while (i < 23) {
        gOptions[i] = gOptionDefaults[i];
        i++;
    }
    gMenuTicks = 0;
    menu_text_reset();
    if (gMenuState == 0) {
        gMenuState = &gMenuStateStorage;
        menu_state_reset();
        if (gMenuState->mode == 1) {
            gMenuState->page = gMatchMenuPages[gMenuState->page];
        }
    }
    task_reset_all();
    gMenuScreen = 0xB;
    gChapterReplayMode = 0;
    level_request_change(6, LEVEL_GENERIC_CUTSCENES, 0, 0, 1);
    gMenuScreenPrevious = gMenuScreen;
}
void hud_set_layout_flags(u8);
void menu_load_text(s32);

void menu_update(void) {
    u8 sp1F;

    sp1F = gMenuScreen;
    gLastActivity = 0x08000000;
    gTextBoxHudAlpha = 0xFF;
    hud_set_layout_flags(0x81);
    gMenuButtonsPressed = gPlayerPadPressed[0];
    if (gMenuIgnoreFrames != 0) {
        gMenuIgnoreFrames -= 1;
        gMenuButtonsPressed = 0;
    }
    if ((u8)gMenuScreen == 0) {
        menu_load_text(2);
    } else if ((u8)gMenuScreen == 8) {
        menu_load_text(4);
    } else {
        menu_load_text(1);
    }
    gMenuUpdateCallbacks[(u8)gMenuScreen]();
    if ((u8)gMenuScreen != 7) {
        gMenuTicks += gFrameTicks;
        if (gMenuScreen != sp1F) {
            gMenuScreenPrevious = sp1F;
            gMenuTicks = 0;
        }
    }
    gLastActivity = 0;
}

void menu_update_fade_in(void) {
    f32 travel;
    s32 var_v1;

    if ((u8) gMenuScreen != 2) {
        if (gMenuFade != 0) {
            var_v1 = gMenuFade - (gFrameTicks * gMenuFadeSpeed);
            if (var_v1 < 0) {
                var_v1 = 0;
            }
            gMenuFade = (u8) var_v1;
        }
        if ((gMenuState != 0) && (gMenuState->stop == 0) && (gMenuState->travelSpeed > 0.0f)) {
            travel = gMenuState->travel;
            if (travel > 0.5f) {
                var_v1 = (s32) ((travel - 0.5f) * 524.0f);
                if (var_v1 >= 0x100) {
                    var_v1 = 0xFF;
                }
                gMenuFade = (u8) var_v1;
            }
        }
    }
}
void game_quit_to_title(void);
void match_show_results(void);

void game_end(s32 arg0) {
    s32 i;

    gMenuTicks = 0;
    gMenuChoice = 0;
    gPlayerAppearances[0] = 0;
    if (gMultiplayer != 0) {
        gMenuScreen = 7;
        gMenuFadeSpeed = 8;
        if (gMatchRules[gMenuState->rules].resultIndex != -1) {
            gMenuState->setupScreen = 4;
            gMenuFadeCallback = match_show_results;
        } else {
            gMenuState->setupScreen = 3;
            gMenuFadeCallback = game_quit_to_title;
        }
        for (i = 0; i < gPlayerCount; i++) {
            gMenuState->players[i].attackCount = gActors[i].extension->attackCount;
        }
        gMatchHudFlags &= 0xE35F;
        gGameEndArgument = arg0;
        if (gMatchRules[gMenuState->rules].resultIndex == -2) {
            if (arg0 == 0) {
                match_show_results();
                return;
            }
            gMenuFadeCallback = game_quit_to_title;
            gMenuState->setupScreen = 3;
        }
    } else {
        gMenuScreen = 4;
    }
}

void player_pads_reset(void) {
    gPlayerPads[0] = 0;
    gPlayerPads[1] = 1;
    gPlayerPads[2] = 2;
    gPlayerPads[3] = 3;
}

void menu_update_pulse(void) {
    s32 value;
    s32 step;

    if (gMenuPulseFalling == 0) {
        step = gFrameTicks * 8;
    } else {
        step = -gFrameTicks * 8;
    }
    value = gMenuPulse;
    value += step;
    if (value >= 0x100) {
        value = 0x1FE - value;
        gMenuPulseFalling ^= 1;
    } else if (value < 0) {
        value = -value;
        gMenuPulseFalling ^= 1;
    }
    gMenuPulse = (u8)value;
}

void menu_reset_on_level_load(void) {
    if (gMenuTitleAndLevelResetByte != 0) {
        gMenuTitleAndLevelResetByte = 0;
    }
}

s8 match_is_free_for_all(void) {
    return gMatchFreeForAll;
}

typedef struct Game20F9A0ActorState {
    u8 unk_00[0x78];
    u8 unk_78;
    u8 unk_79[0x36];
    s8 unk_AF;
    u8 unk_B0[0xFA];
    s16 unk_1AA;
    u8 unk_1AC;
} Game20F9A0ActorState;

s32 player_get_stat(s16, s16);


s32 match_update_ranking(void) {
    s32 i;
    s32 j;
    s16 best;
    s16 score;
    s16 other;
    s8 mask;
    s32 team;
    s32 category;
    s32 threshold;
    s32 ready;
    s32 result;
    s32 totals[16];
    s32 tiebreak;
    s32 k;

    result = 0;
    if (gMatchOver != 0) {
        return 1;
    }
    if (gOptions[3] >= 3 && gMatchTicksLeft <= 0) {
        gMatchWinner = -1;
        result = 1;
    }
    if (gMatchFreeForAll != 0) {
        best = -1;
        for (i = 0; i < gPlayerCountWithBots; i++) {
            if (gOptions[6] != 0 && gMenuState->scores[i] >= gOptions[6]) {
                result = 1;
                best = gOptions[6];
            }
            if ((gPlayersOutMask & (1 << i)) && gMatchPlacesOut[i] == -1) {
                gMatchPlacesOut[i] = gNextPlaceOut--;
            }
        }
        if (gPlayersAliveWithBots - gMatchPartnerCount < 2 || gPlayersAlive - gMatchPartnerCount <= 0) {
            result = 1;
        }
        gMatchWinner = -1;
        if (gMatchHudFlags & 0x80) {
            for (i = 0; i < gPlayerCount; i++) {
                if (gMatchPlacesOut[i] != -1) {
                    gMatchPlaces[i] = gMatchPlacesOut[i];
                } else if (gRaceEntries[i].place == 0x7F) {
                    gMatchPlaces[i] = gRaceEntries[i].rank;
                } else {
                    gMatchPlaces[i] = gRaceEntries[i].place;
                }
            }
        } else {
            for (i = 0; i < gPlayerCount; i++) {
                if (gPlayerAppearances[i] != 10) {
                    if (gMatchPlacesOut[i] != -1) {
                        gMatchPlaces[i] = gMatchPlacesOut[i];
                    } else {
                        gMatchPlaces[i] = 1;
                        score = gMenuState->scores[i];
                        if (score >= best) {
                            score += 1000;
                        }
                        score -= gPlayerDeaths[i];
                        for (j = 0; j < gPlayerCountWithBots; j++) {
                            if (j != i && gMatchPlacesOut[j] == -1 && gPlayerAppearances[j] != 10) {
                                other = gMenuState->scores[j];
                                if (other >= best) {
                                    other += 1000;
                                }
                                other -= gPlayerDeaths[j];
                                if (score < other) {
                                    gMatchPlaces[i]++;
                                } else if (score == other) {
                                    if (((Game20F9A0ActorState *)gActors[j].extension)->unk_1AA < ((Game20F9A0ActorState *)gActors[i].extension)->unk_1AA) {
                                        gMatchPlaces[i]++;
                                    } else if (((Game20F9A0ActorState *)gActors[i].extension)->unk_1AA == ((Game20F9A0ActorState *)gActors[j].extension)->unk_1AA && j < i && gViewLastIndex < j) {
                                        gMatchPlaces[i]++;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        gMatchOver = result;
        return result;
    }
    for (i = 0; i < 16; i++) {
        totals[i] = 0;
    }
    for (i = 0; i < gPlayerCountWithBots; i++) {
        team = gActors[i].team;
        totals[team] += gMenuState->scores[i];
        totals[team + 4] += player_get_stat(i, 3) * 6 + player_get_stat(i, 4);
        totals[team + 8] = player_get_stat(team, 6);
        totals[team + 12] += ((Game20F9A0ActorState *)gActors[i].extension)->unk_1AA;
    }
    category = 8;
    // RULE-EXCEPTION: constant-only local (ruling of 2026-12-25): the tie-break row is always 0. The ROM
    // shares &totals[i] and &totals[j] between the first two compares ($v1/$a1 at 0x151E5C84 and 0x151E5C94) and computes them
    // again for the third (0x151E5CF8); without it, reading totals[i] and totals[j] directly scores 4730.
    tiebreak = 0;
    threshold = -1;
    switch (gMenuState->rules) {
        case 0:
            threshold = gOptions[4];
            break;
        case 2:
        case 8:
        case 10:
            threshold = gOptions[0x12];
            break;
        case 9:
            if (gOptions[3] < 3) {
                category = 4;
            } else {
                category = 0;
            }
            break;
        default:
            break;
    }
    if (threshold > 0) {
        for (i = 0; i < gTeamCount; i++) {
            // RULE-EXCEPTION: variable reuse (ruling of 2026-12-25): j holds the loop index then the team
            // total; the ROM loads the total into $t0 (0x151E5BF4 lw $t0,0($v0)), the register of j. $t0 is caller-saved, so the
            // ROM does not show which local was shared; a separate local grows the 0xC0 frame to 0xC8 (2148), and scores 2035 without k.
            j = totals[i + category];
            if (j >= threshold) {
                result = 1;
                gMatchWinner = i;
            }
        }
    }
    hud_set_layout_position(0x14, 0x14);
    for (i = 0; i < gTeamCount; i++) {
        if (gMatchPlacesOut[i] != -1) {
            gMatchPlaces[i] = gMatchPlacesOut[i];
        } else {
            gMatchPlaces[i] = 1;
            for (j = 0; j < gTeamCount; j++) {
                if (j != i && gMatchPlacesOut[j] == -1) {
                    if (totals[i + category] < totals[j + category]) {
                        gMatchPlaces[i]++;
                    } else if (totals[i + category] == totals[j + category]) {
                        if (totals[i + tiebreak] < totals[j + tiebreak]) {
                            gMatchPlaces[i]++;
                        } else if (totals[i + tiebreak] == totals[j + tiebreak] && totals[j + 12] < totals[i + 12]) {
                            gMatchPlaces[i]++;
                        }
                    }
                }
            }
        }
    }
    mask = 0;
    // RULE-EXCEPTION: variable reuse (ruling of 2026-12-25): j holds the loop index then the count of teams
    // still playing; the ROM clears and increments it in $t0 (0x151E5D54, 0x151E5E44), the register of j. $t0 is caller-saved, so
    // the ROM does not show which local was shared; a separate local grows the 0xC0 frame to 0xC8 (2773), and scores 2660 without k.
    j = 0;
    for (i = 0; i < gPlayerCountWithBots; i++) {
        if (gPlayerAppearances[i] != 10) {
            team = gActors[i].team;
            if (!(gPlayersOutMask & (1 << i))) {
                mask |= 1 << team;
            }
        }
    }
    ready = 0;
    for (k = 0; k < 4; k++) {
        if (mask & (1 << k)) {
            j++;
            if (gTeamsWithPlayersMask & (1 << k)) {
                ready++;
            }
        } else if (gMatchPlacesOut[k] == -1) {
            gMatchPlacesOut[k] = gNextPlaceOut--;
        }
    }
    if (ready == 0 || j < 2) {
        result = 1;
        gMatchWinner = -1;
    }
    gMatchOver = result;
    return result;
}

s32 player_get_team(s32 arg0) {
    s8 var_v1;

    if ((gMultiplayer != 0) || (gMenuScreen != 0)) {
        var_v1 = gMenuSlotTeams[(s32)arg0];
        if (var_v1 < 0) {
            var_v1 = 0;
        }
        return var_v1;
    }
    return arg0;
}

s8 player_get_count(void) {
    if (gOptions[11] != 0) {
        if (gPlayerCountWithBots >= 5) {
            return gPlayerCount;
        }
        return gPlayerCountWithBots;
    }
    return gPlayerCount;
}

s32 sound_pick_variant(s32, s32);
void sound_play_at_actor_delayed(u16, void *, s32, s32, s32, s32);
void sound_play_at_actor_overlap(u16, void *, s32, s32, s32);

void match_record_hit(Actor *arg0, Actor *arg1, s32 arg2) {
    Actor *source;
    s32 count;
    s32 index;
    s32 victim;
    s32 sound;
    s32 delay;
    s32 variant;
    s32 kind;
    s32 pick;
    s32 health;

    count = gPlayerCountWithBots;
    source = arg0;
    index = arg0 - gActors;
    if (index >= count) {
        index = arg0->owner - 1;
        if (index >= 0) {
            source = &gActors[index];
        }
    }
    // RULE-EXCEPTION: redundant test, the reference compares index < count twice (0x151E60A4/0x151E60AC slt $at,$a3,$v1; 0x151E60A8/0x151E60B0 beqz); a single test scores 410
    if (index >= 0 && index < count && index < count) {
        victim = arg1 - gActors;
        gPlayerLastAttackers[victim] = index | 0x80;
        if (index < gPlayerCount) {
            if (gMenuSlotTeams[index] != gMenuSlotTeams[victim]) {
                gMenuState->players[index].hits++;
                if (arg2 == 0x2E) {
                    gMenuState->players[index].unk_04++;
                }
            }
            if (arg1->health <= 0 && gMenuSlotTeams[index] == gMenuSlotTeams[victim] && arg2 != 0x2D) {
                gMenuState->players[index].teamKills++;
            }
        }
        if (arg1->health <= 0) {
            if (gMenuState->scores[index] < 9999 && gMenuSlotTeams[index] != gMenuSlotTeams[victim]) {
                gMenuState->scores[index]++;
                if (gMatchFlags & 0x200) {
                    player_set_stat(gMenuSlotTeams[index] != 0, 10, 1);
                }
            }
        }
        if (victim < gPlayerCount) {
            gMenuState->players[victim].hitsTaken++;
        }
        if (source != arg1 && arg1->extension != NULL && source->health != 0) {
            sound = 0;
            delay = 0;
            ((Game20F9A0ActorState *)source->extension)->unk_AF = 0;
            variant = 0;
            if (arg2 == 0x33) {
                kind = ((Game20F9A0ActorState *)arg1->extension)->unk_78;
                if (kind == 0x21 || kind == 0x22) {
                    sound_play_at_actor_overlap(0x510, arg1, 25000, 300, 400);
                }
            } else {
                if (source->id == 0x75 && arg1->health <= 0) {
                    if (source->id == arg1->id) {
                        if (victim < gPlayerCount && gMenuState->players[victim].teamKills >= 4) {
                            sound = 0x665;
                            variant = 4;
                        }
                    } else if (arg2 == 0x34) {
                        if ((random_u32() & 3) == 3) {
                            sound = 0x52A;
                        }
                    } else {
                        sound = 0x4D1;
                        variant = 3;
                    }
                    if (sound != 0) {
                        if (variant != 0) {
                            sound = sound_pick_variant(sound, variant);
                        }
                        sound_play_at_actor_delayed(sound, source, 0x6D60, 0x320, 0xBB8, 0);
                    }
                } else if (source->id == 0x80) {
                    s32 mode = -1;

                    if (arg0 != source && arg0->interaction_state == 4) {
                        mode = arg0->unk278;
                    }
                    if (source->id == arg1->id) {
                        if (victim < gPlayerCount && gMenuState->players[victim].teamKills >= 4) {
                            variant = 8;
                            sound = 0x65A;
                        }
                    } else if (mode == 2) {
                        if (arg1->health <= 0 || (random_u32() & 7) == 0) {
                            variant = 3;
                            sound = 0x571;
                        }
                    } else if (((Game20F9A0ActorState *)arg1->extension)->unk_1AC != 0) {
                        if (arg2 != 0x21 && (arg1->health <= 0 || (random_u32() & 3) == 3)) {
                            variant = 4;
                            sound = 0x582;
                            delay = 30;
                        }
                    } else if (arg2 == 0x2E) {
                        delay = 30;
                        if (((Game20F9A0ActorState *)source->extension)->unk_78 == 0x23 && (random_u32() & 3) == 0) {
                            sound = 0x587;
                        } else {
                            sound = 0x579;
                            variant = 3;
                        }
                    } else if (arg2 == 0x2F) {
                        if (random_u32() & 1) {
                            sound = 0x588;
                            delay = 30;
                        }
                    } else if (arg2 == 0x2C) {
                        sound = 0x56D;
                        variant = 7;
                        delay = 60;
                    } else if ((arg2 == 0x21 || arg2 == 0x20 || arg2 == 0x31) &&
                               (arg1->health <= 0 || (random_u32() & 7) == 3)) {
                        sound = 0x571;
                        variant = 3;
                        delay = 30;
                    }
                    if (sound != 0) {
                        if (variant != 0) {
                            sound = sound_pick_variant(sound, variant);
                        }
                        sound_play_at_actor_delayed(sound, source, 0x7D00, 0x258, 0x7D0, delay);
                    }
                } else if (source->id == 0x3B) {
                    s32 mode = -1;

                    if (arg0 != source && arg0->interaction_state == 4) {
                        mode = arg0->unk278;
                    }
                    if (mode == 2) {
                        if (arg1->health <= 0 || (random_u32() & 7) == 7) {
                            sound = 0x538;
                            variant = 3;
                        }
                    } else if (arg2 == 0x2E) {
                        sound = 0x52F;
                        variant = 3;
                        delay = 30;
                    } else if (arg2 == 0x2C || arg2 == 0x2F) {
                        sound = 0x540;
                        variant = 2;
                        delay = 60;
                    } else if (arg2 == 0x25 || arg2 == 0x26) {
                        health = arg1->health;
                        if (index & 1) {
                            if (health >= 2) {
                                sound = 0x55F - health;
                                delay = 30;
                            }
                        } else {
                            sound = 0x565 - health;
                            delay = 30;
                        }
                    } else if (arg2 == 0x21) {
                        if ((random_u32() & 3) == 3) {
                            sound = 0x52C;
                            delay = 30;
                        }
                    } else if (arg2 == 0x20) {
                        pick = random_u32() & 0xF;
                        if (pick != 0) {
                            pick++;
                        }
                        if (pick < 4) {
                            sound = pick + 0x52B;
                            delay = 30;
                        }
                    }
                    if (sound != 0) {
                        if (variant != 0) {
                            sound = sound_pick_variant(sound, variant);
                        }
                        sound_play_at_actor_delayed(sound, source, 0x7D00, 0x258, 0x7D0, delay);
                    }
                } else if (source->id == 0x88 && arg1->health <= 0) {
                    if (arg2 == 0x34) {
                        if ((random_u32() & 3) == 3) {
                            sound = 0x52A;
                        }
                    } else if (arg2 == 0x21) {
                        sound = 0x41A;
                    } else {
                        sound = 0x415;
                        delay = 30;
                        variant = 5;
                    }
                    if (sound != 0) {
                        if (variant != 0) {
                            sound = sound_pick_variant(sound, variant);
                        }
                        sound_play_at_actor_delayed(sound, source, 0x6D60, 0x320, 0xBB8, delay);
                    }
                }
            }
        }
    }
}
void *memory_alloc(s32, s32, s32, s32);
void memory_free(s32);
s32 asset_load(u32 *, s32, ...);

void menu_load_text(s32 kind) {
    u8 *cursor;
    u8 *end;
    s32 i;
    u32 length;

    if (gOptions[10] != gLanguage) {
        gLanguage = gOptions[10];
        gMenuTextKind = 0;
    }
    if (kind == gMenuTextKind) {
        return;
    }
    if (gMenuTextData != NULL) {
        memory_free((s32)gMenuTextData);
        gMenuTextData = NULL;
        if (gChapterTextData != NULL) {
            memory_free((s32)gChapterTextData);
            memory_free((s32)gChapterTexts);
            memory_free((s32)gMenuTexts);
            gChapterTextData = NULL;
        }
    }
    gMenuTextKind = kind;
    if (gMenuTextKind != 0) {
        gMenuTextData = (u8 *)asset_load(&length, 3, 0x1C, gLanguage, kind - 1);
        cursor = gMenuTextData;
        end = cursor + length;
        i = 0;
        do {
            while (*cursor != 0) {
                cursor++;
            }
            while (*cursor == 0) {
                cursor++;
            }
            i++;
        } while (cursor < end);
        gMenuTexts = memory_alloc((i + 1) << 2, 1, 0, 0);
        cursor = gMenuTextData;
        end = cursor + length;
        i = 0;
        do {
            gMenuTexts[i] = cursor;
            i++;
            while (*cursor != 0) {
                cursor++;
            }
            while (*cursor == 0) {
                cursor++;
            }
        } while (cursor < end);
        if (kind == 1) {
            gChapterTextData = (u8 *)asset_load(&length, 3, 0x1C, gLanguage, 2);
            gChapterTexts = memory_alloc(0x140, 1, 0, 0);
            cursor = gChapterTextData;
            for (i = 0; i < 0x50; i++) {
                gChapterTexts[i] = cursor;
                while (*cursor != 0) {
                    cursor++;
                }
                while (*cursor == 0) {
                    cursor++;
                }
            }
        }
    }
}

void menu_text_reset(void) {
    gMenuTextKind = 0;
    gMenuTextData = 0;
    gChapterTextData = 0;
}
u8 gMenuStopNodeIds[6] = { 1, 2, 3, 4, 5, 6 };
f32 gMenuTravelSpeeds[6] = { 0.0085f, 0.05f, 0.03f, 0.03f, 0.03f, 0.03f };
f32 gMenuTravelReductions[6] = { 0.0f, 0.0f, 0.47000003f, 0.5f, 0.5f, 0.5f };
s8 gMenuLampOnPercent[6] = { 30, 0, 45, 40, 45, 45 };
s8 gMenuLampOffPercent[6] = { 30, 100, 80, 60, 60, 60 };
u8 gMatchMenuStopNodeIds[8] = { 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18 };
f32 gMatchMenuTravelSpeeds[8] = { 0.012f, 0.05f, 0.05f, 0.05f, 0.05f, 0.05f, 0.05f, 0.05f };
u8 gMenuLampIds[2][6] = { { 0x01, 0xFF, 0x04, 0x06, 0x08, 0x03 }, { 0xFF, 0xFF, 0xFF, 0xFF, 0x09, 0x05 } };

typedef struct MenuLamp {
    u8 unk_00[0x6E];
    u8 visible;
    u8 unk_6F[0x11];
    s32 lit;
} MenuLamp;

void music_change(s32, s32, s32);
f32 sinf(f32);
f32 math_catmull_rom(f32 *, s32, f32);
s32 path_node_get_position(s32, f32 *, f32 *, f32 *);
s32 path_node_find_index_by_id(s32);

void menu_update_camera(s32 viewIndex) {
    Camera *camera;
    s32 i;
    s32 k;
    s32 n;
    s32 home;
    s32 count;
    f32 *speeds;
    f32 phase;
    f32 spline;
    s32 j;
    s32 index;
    f32 travel;
    f32 xs[16];
    f32 ys[16];
    f32 zs[16];
    s8 path[16];
    u8 *stops;
    const MenuStopMusic *sounds;
    PathNode *node;
    PathNode *cur;
    MenuLamp *lamp;
    s32 change;
    s32 seg;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 nextX;
    f32 nextY;
    f32 nextZ;
    f32 toX;
    f32 toY;
    f32 toZ;
    f32 fromX;
    f32 fromY;
    f32 fromZ;

    camera = &gCameras[viewIndex];
    if (gMenuState->mode == 0) {
        home = 0;
        count = 6;
        stops = gMenuStopNodeIds;
        speeds = gMenuTravelSpeeds;
        sounds = gMenuStopMusic;
    } else {
        home = 0x10;
        count = 8;
        stops = gMatchMenuStopNodeIds;
        speeds = gMatchMenuTravelSpeeds;
        sounds = gMatchMenuStopMusic;
    }
    path_node_get_position(path_node_find_index_by_id(home), &camera->position.x, &camera->position.y, &camera->position.z);
    if (gMenuState->turnSpeed != 0.0f) {
        gMenuState->turn += gMenuState->turnSpeed * gFrameTicks;
        if (gMenuState->turn <= 0.0f) {
            gMenuState->turn = 0.0f;
            gMenuState->turnSpeed = 0.0f;
        }
        if (gMenuState->turn >= 1.0f) {
            gMenuState->turn = 0.0f;
            gMenuState->turnSpeed = 0.0f;
            gMenuState->stop++;
            if (gMenuState->stop >= count) {
                gMenuState->stop -= count;
            }
        }
    } else if (gMenuState->travelSpeed != 0.0f || gMenuState->travel != 0.0f) {
        if ((gMenuState->buttons & 0x20) && (gMenuState->mode == 0 || gMenuState->stop != 0)) {
            gMenuState->travelSpeed = -speeds[gMenuState->stop];
            music_change(sounds[gMenuState->stop].stop, gMenuMusic, 0);
            gMenuMusic = sounds[gMenuState->stop].stop;
        }
        if (gMenuState->route != 0 && gMenuState->mode == 1 && gMenuState->stop == 0) {
            if (gMenuState->buttons & 0x20) {
                gMenuState->travelSpeed = speeds[gMenuState->stop];
            }
        } else if (gMenuState->buttons & 0x10) {
            gMenuState->travelSpeed = speeds[gMenuState->stop];
        }
        gMenuState->travel += gMenuState->travelSpeed * gFrameTicks;
        if (gMenuState->travel >= 1.0f) {
            gMenuState->travel = 1.0f;
            gMenuState->travelSpeed = 0.0f;
        } else if (gMenuState->travel < 0.0f) {
            gMenuState->travel = 0.0f;
            gMenuState->travelSpeed = 0.0f;
            if (gMenuState->page == 0 && gMenuState->mode == 1 && gMenuState->turnOnReturn != 0) {
                gMenuState->queuedTurn = 1;
                gMenuState->turnOnReturn = 0;
            }
        }
    } else if (gMenuState->buttons & 0x10) {
        gMenuState->travelSpeed = speeds[gMenuState->stop];
        music_change(sounds[gMenuState->stop].start, gMenuMusic, 0);
        gMenuMusic = sounds[gMenuState->stop].start;
    } else {
        if (gMenuState->buttons & 4) {
            gMenuState->stop--;
            gMenuState->turn = 1.0f;
            gMenuState->turnSpeed = -0.05f;
            if (gMenuState->stop < 0) {
                gMenuState->stop += count;
            }
        }
        if ((gMenuState->buttons & 8) || gMenuState->queuedTurn != 0) {
            gMenuState->turnSpeed = 0.05f;
        }
        gMenuState->queuedTurn = 0;
        if (gMenuState->stop < 0) {
            gMenuState->stop += count;
        }
        if (gMenuState->stop >= count) {
            gMenuState->stop -= count;
        }
    }
    travel = gMenuState->travel;
    if (gMenuState->mode == 0) {
        travel *= 1.0f - gMenuTravelReductions[gMenuState->page] * gMenuInverseFade;
    } else if (gMenuState->page != 0) {
        travel *= 0.6f;
    }
    phase = sinf(gMenuState->turn * 3.14159f - 1.570795f) * 0.5f + 0.5f;
    spline = sinf(travel * 3.14159f - 1.570795f) * 0.5f + 0.5f;
    if (gMenuState->mode == 0) {
        for (j = 0; j < 2; j++) {
            u8 id;

            id = gMenuLampIds[j][gMenuState->page];
            if (id != 0xFF) {
                lamp = placed_object_find_by_id(id);
                if (lamp != NULL) {
                    if (gMenuState->travelSpeed > 0.0f || gMenuInverseFade < 1.0f) {
                        if (gMenuLampOnPercent[gMenuState->page] < (s32)(travel * 100.0f)) {
                            lamp->lit = 1;
                        }
                    } else if (gMenuState->travelSpeed < 0.0f &&
                               gMenuLampOffPercent[gMenuState->page] >= (s32)(travel * 100.0f)) {
                        lamp->lit = 0;
                    }
                }
            }
        }
    }
    camera->actor->taskAttributes |= 0x200;
    camera->actor->y_position = 1000.0f;
    if (travel > 0.0f) {
        path[0] = path_node_find_index_by_id(home);
        path[1] = path_node_find_index_by_id(stops[gMenuState->stop]);
        node = &gPathNodes[path[1]];
        n = 1;
        while (node != NULL) {
            cur = node;
            node = NULL;
            for (i = 0; i < 5; i++) {
                if (cur->links[i] != 0xFF && cur->links[i] != path[n - 1]) {
                    n++;
                    path[n] = cur->links[i];
                    node = &gPathNodes[cur->links[i]];
                    i = 5;
                }
            }
        }
        n++;
        if (n >= 4) {
            spline *= n - 2.0f;
            seg = spline;
            phase = spline - seg;
            if (seg >= n - 2) {
                seg--;
                phase = 1.0f;
            }
            // Loop form: after the call the reference reloads n (lw $t0,0x198($sp)) at 0x151E7464; written as a multi-line for
            // loop the load moves to 0x151E746C (score 280)
            i = 1;
            while (i <= n) {
                path_node_get_position(path[i - 1], &xs[i], &ys[i], &zs[i]);
                i++;
            }
            xs[0] = xs[1] - (xs[2] - xs[1]);
            ys[0] = ys[1] - (ys[2] - ys[1]);
            zs[0] = zs[1] - (zs[2] - zs[1]);
            xs[n + 1] = xs[n] + (xs[n - 1] - xs[n]);
            ys[n + 1] = ys[n] + (ys[n - 1] - ys[n]);
            zs[n + 1] = zs[n] + (zs[n - 1] - zs[n]);
            camera->position.x = math_catmull_rom(xs, seg, phase);
            camera->position.y = math_catmull_rom(ys, seg, phase);
            camera->position.z = math_catmull_rom(zs, seg, phase);
            camera->focus.x = math_catmull_rom(xs, seg + 1, phase);
            camera->focus.y = math_catmull_rom(ys, seg + 1, phase);
            camera->focus.z = math_catmull_rom(zs, seg + 1, phase);
        } else {
            path_node_get_position(path[0], &xs[0], &ys[0], &zs[0]);
            path_node_get_position(path[1], &xs[1], &ys[1], &zs[1]);
            if (n == 3) {
                path_node_get_position(path[2], &xs[2], &ys[2], &zs[2]);
            } else {
                xs[2] = xs[1] + (xs[1] - xs[0]);
                ys[2] = ys[1] + (ys[1] - ys[0]);
                zs[2] = zs[1] + (zs[1] - zs[0]);
            }
            camera->position.x = xs[0] + (xs[1] - xs[0]) * spline;
            camera->position.y = ys[0] + (ys[1] - ys[0]) * spline;
            camera->position.z = zs[0] + (zs[1] - zs[0]) * spline;
            camera->focus.x = xs[1] + (xs[2] - xs[1]) * spline;
            camera->focus.y = ys[1] + (ys[2] - ys[1]) * spline;
            camera->focus.z = zs[1] + (zs[2] - zs[1]) * spline;
        }
    } else {
        k = gMenuState->stop - 1;
        if (k < 0) {
            k += count;
        }
        for (i = 0; i < 4; i++) {
            path_node_get_position(path_node_find_index_by_id(stops[k]), &xs[i], &ys[i], &zs[i]);
            k++;
            if (k >= count) {
                k -= count;
            }
        }
        camera->focus.x = math_catmull_rom(xs, 0, phase);
        camera->focus.y = math_catmull_rom(ys, 0, phase);
        camera->focus.z = math_catmull_rom(zs, 0, phase);
    }
    if (gMenuState->route != 0) {
        dx = camera->position.x - camera->focus.x;
        dy = camera->position.y - camera->focus.y;
        dz = camera->position.z - camera->focus.z;
        camera->focus.x = camera->position.x + dx;
        camera->focus.y = camera->position.y + dy;
        camera->focus.z = camera->position.z + dz;
    }
    camera->focus.x += gMenuState->sway * gMenuState->swayDir[0];
    camera->focus.y += gMenuState->sway * gMenuState->swayDir[1];
    camera->focus.z += gMenuState->sway * gMenuState->swayDir[2];
    if (gMenuState->route != 3) {
        gMenuState->sway *= 0.85f;
    } else {
        gMenuState->sway = -((0.25f - gMenuState->travel) * 4.0f);
    }
    if (gMenuState->mode == 1) {
        change = 0;
        path_node_get_position(path_node_find_index_by_id(home), &fromX, &fromY, &fromZ);
        index = gMenuState->stop;
        if (index >= count) {
            index = 0;
        }
        path_node_get_position(path_node_find_index_by_id(stops[index]), &toX, &toY, &toZ);
        toX -= fromX;
        toY -= fromY;
        toZ -= fromZ;
        if (gMenuState->route != 0) {
            toX = -toX;
            toY = -toY;
            toZ = -toZ;
        }
        if (gMenuState->travel == 0.0f && (gMenuState->buttons & 0x20) && gMenuState->sway < 0.01f && gMenuState->turnSpeed == 0.0f) {
            gMenuState->stop = 0;
            if (gMenuState->nearestStop >= 2 && gMenuState->nearestStop < 7) {
                gMenuState->route = 2;
            }
            change = 1;
            gMenuState->travelSpeed = speeds[gMenuState->stop];
            music_change(sounds[gMenuState->stop].start, gMenuMusic, 0);
            gMenuMusic = sounds[gMenuState->stop].start;
        }
        if (gMenuState->travel < 0.25f && gMenuState->route == 1) {
            gMenuState->stop = 4;
            gMenuState->route = 0;
            change = 2;
        }
        if (gMenuState->travel == 0.0f && gMenuState->route == 3) {
            gMenuState->stop = 4;
            gMenuState->route = 0;
            gMenuState->sway = 0.0f;
        }
        if (change != 0) {
            path_node_get_position(path_node_find_index_by_id(stops[gMenuState->stop]), &nextX, &nextY, &nextZ);
            nextX -= fromX;
            nextY -= fromY;
            nextZ -= fromZ;
            if (gMenuState->route != 0) {
                nextX = -nextX;
                nextY = -nextY;
                nextZ = -nextZ;
            }
            gMenuState->sway = 1.0f;
            gMenuState->swayDir[0] = toX - nextX;
            gMenuState->swayDir[1] = toY - nextY;
            gMenuState->swayDir[2] = toZ - nextZ;
        }
        if (change == 2) {
            gMenuState->sway = 0.0f;
            gMenuState->stop = 0;
            gMenuState->route = 3;
        }
    }
    if (gMenuState->travel >= 1.0f && gMenuState->stop == 0) {
        gMenuState->mode = 1 - gMenuState->mode;
        gMenuState->travel = 0.99f;
        if (gMenuState->mode != 0) {
            gMenuState->travelSpeed = -gMatchMenuTravelSpeeds[0];
        } else {
            gMenuState->travelSpeed = -gMenuTravelSpeeds[0];
        }
        if (gMenuState->mode != 0) {
            gMenuState->route = 1;
        } else {
            gMenuState->route = 0;
        }
    }
    gMenuState->page = gMenuState->stop;
    if (gMenuState->turn > 0.5f) {
        gMenuState->page++;
    }
    if (gMenuState->page < 0) {
        gMenuState->page += count;
    }
    if (gMenuState->page >= count) {
        gMenuState->page -= count;
    }
    gMenuState->nearestStop = gMenuState->page;
    if (gMenuState->mode == 1) {
        gMenuState->page = gMatchMenuPages[gMenuState->page];
    }
    camera->lookAt.x = camera->focus.x;
    camera->lookAt.y = camera->focus.y;
    camera->lookAt.z = camera->focus.z;
    camera->relativeYaw = 0.0f;
    camera->targetFovOffsetX = 20.0f;
    camera->fovOffsetX = 20.0f;
    camera->targetFovOffsetY = 15.0f;
    camera->fovOffsetY = 15.0f;
    camera->focus = camera->lookAt;
    // RULE-EXCEPTION: block scope, the reference keeps li $a0,0xF8 in the delay slot at 0x151E7D44 instead of moving it above
    // the camera stores, so a block with declarations starts here; the same three locals at function level score 130.
    // Reusing lamp instead of camLamp loses a stack home (frame 0x1A0 not 0x1A8, score 1352). The reference does not show
    // which scope camLamp was declared in: at function level, with left and right in the block, it compiles to the same code
    {
        MenuLamp *camLamp = placed_object_find_by_id(0xF8);
        MenuLamp *left;
        MenuLamp *right;

        if (camLamp != NULL) {
            camLamp->visible = 1;
        }
        left = placed_object_find_by_id(0xF6);
        right = placed_object_find_by_id(0xF7);
        if (left != NULL && right != NULL) {
            if (gMenuState->mode == 0) {
                left->visible = 0;
                right->visible = 1;
            } else {
                left->visible = 1;
                right->visible = 0;
            }
        }
    }
}

void menu_set_title_lamps(void) {
    s32 index;
    u8 id;
    PlacedObject *lamp;

    if ((gMenuState->travel < 0.8f) && (gMenuState->mode == 0)) {
        return;
    }
    for (index = 0; index < 2; index++) {
        if (gMenuState->mode == 0) {
            id = gMenuLampIds[index][gMenuState->page];
        } else {
            id = gMenuLampIds[index][0];
        }
        lamp = placed_object_find_by_id(id);
        if (lamp != 0) {
            lamp->unk_80.w = 2;
        }
    }
}
void func_10017870(s32);

void sound_apply_output_option(void) {
    if (gOptions[9] == 2) {
        func_10017870(1);
        return;
    }
    if (gOptions[9] == 0) {
        func_10017870(2);
        return;
    }
    func_10017870(4);
}
void menu_update_in_play(void);
void menu_start_title(void);

void osSpTaskLoad(OSTask *);

void menu_check_code(void) {
    u32 cursor;
    u32 checksum;
    u32 end;

    sound_apply_output_option();
    cursor = (u32)menu_update_in_play;
    end = (u32)menu_start_title;
    checksum = 0;
    if (cursor < end) {
        do {
            checksum += *(u32 *)cursor;
            cursor += 4;
        } while (cursor < end);
    }
    if (checksum != 0xBFC924E3U) {
        *(s32 *)(u32)osSpTaskLoad = 0;
    }
}
void actor_remove(u8 *, s32);
s32 spawn_find_index_by_id(u8);
void *memory_alloc(s32, s32, s32, s32);
void bzero(void *, u32);
s32 actor_spawn(SpawnRecord *, s32, s32, s32, s32);
void actor_apply_appearance(void *, s32);
void actor_play_animation(void *, u16, f32, f32, f32, f32, s32);

void menu_spawn_character(s32 arg0, s32 arg1) {
    s32 objectId;
    s32 descriptorId;
    SpawnRecord *descriptor;
    const Game20F9A0SpawnPosition *position;
    s32 model;
    s32 positionId;
    Actor *actor;

    if (gMenuCharacters[arg0] != NULL) {
        actor_remove((u8 *)gMenuCharacters[arg0], 1);
    }
    descriptorId = spawn_find_index_by_id(arg0 + 0x10);
    descriptor = &gSpawnRecords[descriptorId];
    model = gMenuCharacterTable[arg1].model;
    positionId = arg0;
    if (gMenuState->page == 7) {
        positionId = arg0 + 1;
    }
    descriptor->kind = model;
    position = &gMenuCharacterPositions[positionId];
    descriptor->x = position->x;
    descriptor->y = position->y;
    descriptor->y += gMenuCharacterTable[arg1].yOffset;
    descriptor->z = position->z;
    descriptor->heading = position->angle;
    if (model == 0x53) {
        descriptor->scriptKey = 0x24;
    } else {
        descriptor->scriptKey = 0xE;
    }
    objectId = actor_spawn(descriptor, descriptorId, 0, 0, 0);
    if (objectId != 0) {
        actor = &gActors[objectId - 1];
        gMenuCharacters[arg0] = actor;
        actor->drawType = 7;
        actor->lookAndAnimationFlags |= 3;
        actor->y_scale = gMenuCharacterTable[arg1].scale;
        actor->xz_scale = gMenuCharacterTable[arg1].scale;
        if (actor->id == 0 || actor->id == 0x80) {
            actor->extension = memory_alloc(0x1C0, 1, 0, 0);
            bzero(actor->extension, 0x1C0);
        }
        if (model == 0x3B) {
            actor->textureIndex[0] = arg0 + 1;
        }
        actor_apply_appearance(actor, gMenuCharacterTable[arg1].appearance);
        actor_play_animation(actor, 0xF, 1.0f, 0.0f, 0.0f, 0.0f, 0);
    }
}

void menu_characters_reset(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        gMenuCharacters[i] = NULL;
    }
    gCutsceneFrontendSkipRequest = 0;
}
s32 fade_covers_all_views(void);                                /* extern */

void credits_start(void) {
    if ((u8) gMenuScreen != 8) {
        if (fade_covers_all_views() == 0) {
            gMenuTicks = 0;
        }
        if (gMenuTicks >= 0xA1) {
            gHudFade = 0;
            gMenuScreen = 8;
            gPlayerCountWithBots = 1;
            gPlayerCount = 1;
            gTitleLoadStep = 0;
            gCreditsText = -2;
            gMenuTicks = 0;
            gSavePending = 1;
        }
    }
}
void level_request_change(s32, s32, s32, s32, s32);

void menu_update_credits(void) {
    menu_update_fade_in();
    if ((gCreditsText == -1) && (gMenuTicks >= 0x79)) {
        gMenuScreen = 9;
        gMenuTicks = 0;
        gHudFade = 0xFF;
        gCreditsText = 0;
        level_request_change(6, LEVEL_FRONTEND, 0, 0, 1);
        return;
    }
    if (gCreditsText == -2) {
        gCreditsText = 0;
    }
    if ((gMenuTicks >= 0x1BE) && (gCreditsText >= 0)) {
        if (gMenuTexts[gCreditsText][0] != 0x2A) {
            do {
                gCreditsText += 1;
            } while (gMenuTexts[gCreditsText][0] != 0x2A);
        }
        gCreditsText += 1;
        if (gMenuTexts[gCreditsText][0] == 0x3D) {
            gCreditsText = -1;
        }
        gMenuTicks = 0;
    }
}
/* Call context: level_request_change: unique active declaration in the allowed source */
/* Call context: cutscene_start: unique active project prototype */
/* Call context: menu_state_reset: unique active declaration in the allowed source */
/* Call context: menu_update_fade_in: unique active declaration in the allowed source */
void cutscene_start(s32, s32, s32, s32, s32);

void menu_update_credits_end(void) {
    if (gCreditsText == 0) {
        gCreditsText = -1;
        cutscene_start(LEVEL_FRONTEND, 6, 0, 0U, 0);
    }
    menu_update_fade_in();
    if (fade_covers_all_views() == 0) {
        gMenuTicks = 0;
    }
    if (gMenuTicks >= 0x65) {
        menu_state_reset();
        gTitleLoadStep = 0;
        gMenuScreen = 1;
        gMenuTicks = 0;
        gChapterReplayMode = 0;
        level_request_change(6, LEVEL_WFRONTEND_TABLE, 0, 0, 1);
    }
}
