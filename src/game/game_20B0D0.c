#include "types.h"
#include <PR/os_cont.h>
#include <PR/os_pi.h>
#include "game_functions.h"
#include "game_vec.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_20B0D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_reconciled_empty_stub_splits.md
 */

typedef struct Game20F9A0SpawnConfig {
    f32 scale;
    s8 yOffset;
    u8 model;
    u8 appearance;
    u8 pad7;
} Game20F9A0SpawnConfig;

typedef struct Game20BDA0Entry {
    s16 unk0;
    s16 unk2;
    s8 unk4;
    s8 team;
    s8 unk6;
    s8 unk7;
    s8 unk8;
    s8 unk9;
} Game20BDA0Entry;

typedef struct Game20BDA0Teams {
    s8 teams;
    s8 minPlayers;
    s8 maxPlayers;
    s8 teamSize;
    s8 minPlayersLarge;
    s8 maxPlayersLarge;
    s8 teamSizeLarge;
    s8 otherTeamSize;
    s8 colors[4];
} Game20BDA0Teams;

typedef struct {
    s16 value;
    s8 alternate;
    s8 selected;
} Game20F9A0Selection;

typedef struct Game20F9A0Sound {
    u16 start;
    u16 stop;
} Game20F9A0Sound;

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
 * First run, before every string: the order of the pages (func_151E50C8, func_151E6C1C), the 22
 * playable characters (func_151E7F60, func_151E2834), ten team colours of three bytes each
 * (menu_update_teams; game_BC510 reads them too), the option menu script (option_menu_update), the 13 rule
 * sets, the five team layouts they select, player limits, match flags and the two selection lists
 * (menu_update_bots, func_151E2834, func_151E4314, func_151E43DC).
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 D_800AB570[10] = { 0, 5, 3, 1, 4, 6, 2, 7, 8, 9 };
const Game20F9A0SpawnConfig D_800AB57C[22] = {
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
const u8 D_800AB62C[30] = {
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
const Game20BDA0Entry D_800AB68C[13] = {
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
const Game20BDA0Teams gTeamModes[5] = {
    { 4, 0, 8, 2, 0, 4, 1, 0, { 0, 1, 2, 3 } },
    { 2, 4, 8, 2, 4, 4, 2, 0, { 0, 1, -1, -1 } },
    { 2, 0, 12, 8, 0, 12, 8, 2, { 9, 5, -1, -1 } },
    { 2, 0, 12, 8, 0, 4, 2, 0, { 4, 5, -1, -1 } },
    { 2, 0, 12, 8, 0, 8, 2, 2, { 7, 8, -1, -1 } },
};
const s8 gCharacterLimits[2][4] = { { 10, 8, 4, 4 }, { 8, 4, 4, 4 } };
const s32 D_800AB754[10] = {
    0x3001C, 0x3404C, 0x36008, 0x7000C, 0x3004C, 0x50008, 0x3000C, 0x70008, 0x10084, 0x10084,
};
const s16 D_800AB77C[10] = { 0x15, 0xC14, 0x1C, 0x4014, 0xC14, 0x54, 0x114, (s16)0xA014, 0x94, 0x94 };
const s16 D_800AB790[10] = { 0x100, 0, 0xB, 0x300, 0, 0x21, 0, 0, 0x100, 0x140 };
const Game20F9A0Selection D_800AB7A4[6] = { { 26, 1, 1 }, { 36, 1, 1 }, { 45, 1, 3 }, { 43, 1, 2 }, { 48, 3, 4 }, { 63, 1, 3 } };
const Game20F9A0Selection D_800AB7BC[6] = { { 26, 2, 3 }, { 36, 2, 2 }, { 48, 1, 5 }, { 45, 2, 4 }, { 43, 4, 3 }, { 63, 2, 4 } };

void osInvalDCache(void *, s32);
void osWritebackDCache(void *, s32);
s32 func_10023440(OSMesgQueue *, OSMesg *, s32);
s32 osPiStartDma(OSIoMesg *, s32, s32, u32, void *, u32, OSMesgQueue *);
void sound_play_with_pan(s32, s32, s32, s32, s32);
void hud_set_layout_position(s16, s16);
s32 func_1517EFDC(void);
s32 func_151DDB94(s32);
void func_151DDBA0(void);
void func_151E2834(void);

/* This unit's .data runs from 0x8008FEF0 to 0x8008FFC0. game_unit_data.md records
 * the evidence. Most of it is defined just before the functions that use it. */
s8 D_8008FEF0 = 0;

void menu_update_in_play(void) {
    static s8 D_8008FEF4 = 0;
    s8 stickX;
    s8 stickY;
    u8 blocked;
    u8 single;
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

    D_800E0B96 = 0;
    sound = 0;
    blocked = 0;
    single = D_8008FDB8;
    if (gLevel == LEVEL_WFRONTEND_HELL) {
        single = 1;
    }
    if ((gCutsceneState[0] != 1) || (gLevel != LEVEL_W5_THRONE_ROOM) || (gCutsceneIndex[0] != 1)) {
        if (func_1517EFDC() != 0) {
            blocked = 1;
        }
    }
    if ((gCutsceneState[0] == 1) && (D_800C3683 != 0)) {
        blocked = 1;
    }
    if (D_8008FEEC > 0) {
        D_8008FEEC--;
    }
    if ((gPaused == 0) && (gPauseRequested == 0) && (blocked == 0) && (D_8008FEEC == 0)) {
        for (i = 0; (gViewLastIndex >= i) && (gPauseRequested == 0); i++) {
            if ((D_800BE930[i] & 0x1000) && !(D_800D18A0 & (1 << i))) {
                gPauseRequested = 1;
                D_800BEAC3 = 1;
                gPausePlayer = i;
                D_8008FE2C = 0;
                D_8008FEF4 = D_800BE918[i].stick_y;
                D_8008FEEC = 10;
            }
        }
    }
    if ((gPaused == 0) && (D_800D2E48 != 0xC7)) {
        D_800E0A99 += gFrameTicks;
        if (D_800E0A99 >= 60) {
            D_800E0A99 -= 60;
            D_800BE3E8++;
        }
    }
    if ((gMultiplayer != 0) && (gPauseRequested == 0) && (D_800E0BE3 >= 3)) {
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
    if (D_8008FEF0 > 0) {
        D_8008FEF0--;
        if (D_8008FEF0 < 2) {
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
        D_800E0B9A = D_800BE930[player];
        if (D_8008FEEC != 0) {
            D_800E0B9A = 0;
        }
        // RULE-EXCEPTION: unneeded pointer local (ruling of 2026-12-25): the ROM shows
        // only its size, an untouched home at 0x7C-0x83(sp) between seconds (0x78) and sound (0x84) in the 0x98 frame.
        // An unused declaration also scores 0; without it the frame is 0x90 and the score 303.
        pad = &D_800BE918[player];
        stickX = pad->stick_x;
        stickY = pad->stick_y;
        if (D_8008FE2C < count) {
            if (((D_8008FEF4 < 0x1F) && (stickX >= 0x1F)) || ((D_8008FEF4 >= -0x1E) && (stickX < -0x1E))) {
                if (D_8008FE2C == 2) {
                    D_8008FE2C = 0;
                } else {
                    D_8008FE2C = 1 - D_8008FE2C;
                }
                sound = 0x62D;
            }
            if ((D_8008FE2C != 0) && (count == 3) &&
                (((D_800E0A85 >= -0x1E) && (stickY < -0x1E)) || ((D_800E0A85 < 0x1F) && (stickY >= 0x1F)))) {
                sound = 0x62D;
                if (D_8008FE2C == 2) {
                    D_8008FE2C = 1;
                } else {
                    D_8008FE2C = 2;
                }
            }
        } else if (((D_8008FEF4 >= -0x1E) && (stickX < -0x1E)) || ((D_8008FEF4 < 0x1F) && (stickX >= 0x1F))) {
            D_8008FD98 = 1 - D_8008FD98;
            sound = 0x62D;
        }
        D_8008FEF4 = stickX;
        D_800E0A85 = stickY;
        hud_set_primary_rgba(0xFF, 0xFF, 0xFF, D_8008FDCC);
        y = offset + 0x73;
        // RULE-EXCEPTION: mask without effect on a u8 (ruling of 2026-12-25): the ROM has
        // no andi; the lbu at 0x151DE188 takes $t9 instead of $t7, so one more temporary was used before it.
        // The mask value is a guess (0x1FF and 0xFFFF also score 0); without it 760.
        if (single & 0xFF) {
            D_8008FE2C = 0;
            hud_queue_layout_at(0x94, y, 1, "#", 0xD);
        } else {
            hud_queue_layout_at(0x94, y, 1, "#", 0x1A);
            if (D_8008FE2C < count) {
                hud_queue_layout_at(0xD5, y, 1, "#", (D_8008FE2C == 0) + 0xC);
            }
            hud_set_layout_position(0x94, offset + 0x55);
            if (count == D_8008FE2C) {
                hud_queue_layout_at_current_position("#", 0x32);
            } else if (count < D_8008FE2C) {
                hud_queue_layout_at_current_position("#", 0x33);
            }
        }
        hud_set_layout_position(0x53, y);
        if (D_8008FE2C < count) {
            if (!single) {
                // RULE-EXCEPTION: variable reuse (ruling of 2026-12-25): i holds the
                // pad index, then the menu row; the ROM keeps the row in $v0 with the loop counter's home 0x90(sp)
                // (sw 0x151DE324, lw 0x151DE348). A separate local takes $s0 and scores 535.
                i = 1;
                if (count == 3) {
                    hud_set_layout_position(0x53, offset + 0x63);
                    hud_queue_layout_at_current_position("#", (D_8008FE2C == 1) + 0x21);
                    i = 2;
                    hud_set_layout_position(0x53, offset + 0x82);
                }
                hud_queue_layout_at_current_position("#", (i == D_8008FE2C) + 0xE);
            }
            if (D_800E0B9A & 0x1000) {
                D_8008FEF0 = 5;
                D_8008FEEC = 10;
            } else if ((D_8008FE2C == 0) || (D_800E0B9A & 0x4000)) {
                if (D_800E0B9A & 0xC000) {
                    D_8008FEF0 = 5;
                    D_8008FEEC = 10;
                }
            } else if (D_800E0B9A & 0x8000) {
                D_8008FD98 = 0;
                D_8008FE2C = D_8008FE2C + count - 1;
                if (count == 2) {
                    D_8008FE2C++;
                }
                sound = 0x500;
            }
        } else {
            hud_queue_layout_at(0x6C, y, 1, "#", D_8008FD98 + 0x1F);
            hud_queue_layout_at(0xBC, y, 1, "#", 0x1E - D_8008FD98);
            if (D_800E0B9A & 0x8000) {
                if (D_8008FD98 != 0) {
                    gMenuScreen = 7;
                    D_800E0A88 = func_151DDBA0;
                    D_8008FD74 = 8;
                    if (gMultiplayer != 0) {
                        gMenuState->setupScreen = 4;
                        if (count == D_8008FE2C) {
                            D_8008FD9C = 1;
                            D_800E0A88 = func_151E2834;
                        }
                    } else if (D_8008FDA8 >= 0) {
                        save_request_write(D_8008FDA8);
                    }
                    D_8008FE2C = 0;
                    gPlayerAppearances[0] = 0;
                } else {
                    u32 *p = buf;

                    while ((u32)p & 0xF) {
                        p++;
                    }
                    addr = func_151DDB94(-0xF81);
                    osWritebackDCache(p, 0x10);
                    osPiStartDma(&D_800388E0, 0, 0, addr, p, 0x10, &D_80038908[0]);
                    func_10023440(&D_80038908[0], NULL, 1);
                    osInvalDCache(p, 0x10);
                    p[0] -= 0x3E0EF0F0;
                    p[1] -= 0x3E0EF0F0;
                    if ((p[0] != 0x3050A14A) || (p[1] != 0xBCFCF506)) {
                        osPiStartDma(&D_800388E0, 0, 0, random_u32() & 0xFFFF,
                                      (void *)((random_u32() & 0xFFFFE) + 0x80300000), 0x100, &D_80038908[0]);
                        func_10023440(&D_80038908[0], NULL, 1);
                    }
                    D_8008FE2C -= 2;
                }
                sound = 0x500;
            } else if (D_800E0B9A & 0x4000) {
                D_8008FE2C -= 2;
            }
        }
        if (sound != 0) {
            sound_play_with_pan(sound, 0x5DC0, 0x40, 0, 0);
        }
    }
}
void func_151DE6CC(void) {

}
void level_request_change(s32, s32, s32, s32, s32);
void func_151E530C(void);

void menu_update_boot_logos(void) {
    s32 var_v0;

    func_151E530C();
    gActors[0].taskAttributes |= 0x200;
    gActors[0].y_position = 1000.0f;
    if (osTvType == 0) {
        gMenuTicks = 0;
    }
    var_v0 = gMenuTicks;
    if ((var_v0 >= 0x14B) && (D_800E0B9A & 0x8000)) {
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
        D_8008FE28 = 2;
        gMenuScreen = 1;
        D_800D2E40 = 0;
        level_request_change(6, LEVEL_WFRONTEND_TABLE, 0, 0, 1);
        D_800E0B96 = 0xFF;
    }
}
void func_151DE85C(void);

void func_151DE7D4(void) {
    gMenuTicks = 0;
    D_800E0B97 = 0;
    D_800E0B98 = 0;
    D_800E0A8C = 0;
    D_8008FE28 = 2;
    func_151DE85C();
}
void func_1500764C(void);

void func_151DE81C(void) {
    D_8008FD74 = 4;
    D_800E0B96 = 0;
    if (D_8008FE30 == 0) {
        func_1500764C();
    }
}
/* Call context: level_request_change: unique active project prototype */
void level_request_change(s32, s32, s32, s32, s32);

void func_151DE85C(void) {
    D_800D2E40 = 0;
    level_request_change(6, LEVEL_FRONTEND, 0, 0, 1);
    gMenuScreen = 3;
    D_8008FD80 = 1;
    D_8008FE28 = 2;
    D_8008FDA4 = 0;
    gMenuState->mode = 0;
    gMenuState->stop = 5;
    gMenuState->page = gMenuState->stop;
}
void func_151DE8E8(void) {

}


void func_1500764C(void);
void func_15007684(void);
void save_request_load(s32);
void save_reset_state(void);
void cutscene_start(s32, s32, s32, s32, s32);
void func_1000E7A0(s32, s8);
void menu_update_options(void);
void menu_update_chapters(void);
void func_151DFF38(void);
void func_151E0424(void);
void func_151E09DC(void);
void menu_update_join(void);
void menu_update_bots(void);
void menu_update_teams(void);
void func_151E2284(void);
void func_151E530C(void);
void func_151E7DC0(void);
void func_151E81EC(void);
void ui_text_entry_key_models_load(void);

s8 D_8008FEF8 = 0;

void menu_update_title(void) {
    static s16 D_8008FEFC = 0xF0;
    s32 i;
    s32 j;

    if (D_8008FDA4 < 5) {
        s32 state = D_8008FDA4;

        if (state == 0) {
            ui_text_entry_key_models_load();
            save_reset_state();
            func_151E7DC0();
            func_151E81EC();
        }
        if (D_8008FDA4 < 4) {
            save_request_load(D_8008FDA4);
        } else {
            func_15007684();
        }
        D_8008FDA4++;
        // RULE-EXCEPTION: goto (ruling of 2026-12-25): the ROM jumps from here past the
        // D_8008FE30 test (b at 0x151DE974) and leaves the delay slot of the branch at 0x151DE904 empty.
        // Without it (else if) that slot is filled and the score is 1575.
        goto loaded;
    }
    if (D_8008FE30 == 0) {
        func_1500764C();
    }
loaded:
    if (D_8008FD80 != 0) {
        gCameras->movementMode = 0x80000;
        cutscene_start(gLevel, 1, 0, 0, 0);
        D_8008FD80 = 0;
        return;
    }
    if (D_8008FD70 != 0) {
        for (j = D_8008FD70; j < 16 - D_8008FD70; j++) {
            i = j + D_8008FD70;
            gMenuSlotPlayers[j] = gMenuSlotPlayers[i];
            D_800E0C00[j] = D_800E0C00[i];
        }
        D_8008FD70 = 0;
    }
    if (D_8008FDA4 >= 5) {
        func_151E530C();
    }
    // The ROM ends this loop on equality (li $at, 4 at 0x151DED9C, then bne); i < 4 gives slti and scores 430.
    for (i = 0; i != 4; i++) {
        s32 mask = 1 << i;

        gMenuState->playerButtons[i] = 0;
        if (D_800E0B96 == 0) {
            if (gMenuState->stickY[i] >= -0x31 && D_800BE918[i].stick_y < -0x31) {
                gMenuState->playerButtons[i] |= 2;
            }
            if (gMenuState->stickY[i] < 0x32 && D_800BE918[i].stick_y >= 0x32) {
                gMenuState->playerButtons[i] |= 1;
            }
            if (gMenuState->stickX[i] >= -0x31 && D_800BE918[i].stick_x < -0x31) {
                gMenuState->playerButtons[i] |= 4;
            }
            if (gMenuState->stickX[i] < 0x32 && D_800BE918[i].stick_x >= 0x32) {
                gMenuState->playerButtons[i] |= 8;
            }
            if (D_800BE930[i] & 0x1000) {
                gMenuState->playerButtons[i] |= 0x10;
            }
            if (D_800BE930[i] & 0x8000) {
                gMenuState->playerButtons[i] |= 0x10;
            }
            if (D_800BE930[i] & 0x4000) {
                gMenuState->playerButtons[i] |= 0x20;
            }
            if (D_800BE930[i] & 2) {
                gMenuState->playerButtons[i] |= 0x40;
            }
            if (D_800BE930[i] & 1) {
                gMenuState->playerButtons[i] |= 0x80;
            }
            gMenuState->stickY[i] = D_800BE918[i].stick_y;
            gMenuState->stickX[i] = D_800BE918[i].stick_x;
        } else {
            gMenuState->stickX[i] = 0;
            gMenuState->stickY[i] = 0;
        }
        if (gMenuState->stickX[i] >= -0x31 && gMenuState->stickX[i] < 0x32) {
            gMenuState->holdX[i] = 0;
            D_8008FDDC &= ~mask;
        } else if (!(D_8008FDDC & mask)) {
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
        D_8008FE24 = 0;
        if (gMenuTicks < 0x546 && D_800BE930[0] != 0) {
            D_8008FD84 = 1;
        }
    } else {
        if (D_8008FEFC > 0) {
            D_8008FEFC -= gFrameTicks;
            if (D_8008FEFC >= 0x3D) {
                s32 alpha;

                if (D_8008FEFC >= 0xB5) {
                    alpha = 0xFF - ((D_8008FEFC - 0xB4) << 3);
                    if (alpha < 0) {
                        alpha = 0;
                    }
                } else {
                    alpha = (D_8008FEFC - 0x3C) << 3;
                    if (alpha >= 0x100) {
                        alpha = 0xFF;
                    }
                    if (alpha == 0xFF && D_8008FEFC >= 0x79) {
                        D_8008FEFC = 0x8C;
                    }
                    if (gMenuState->buttons & 0x10) {
                        D_8008FEFC = 0x78;
                    }
                }
                hud_set_primary_rgba(0xFF, 0x32, 0x32, alpha - (alpha >> 2));
                hud_queue_layout_at(0x94, 0xC0, 0x81, gMenuTexts[0x8F]);
            }
        }
        gCameras->movementMode = 0x80000;
        func_1000E7A0(4, gMenuState->mode);
        if (gMenuState != NULL && D_8008FDA4 >= 5) {
            gMenuState->drawnSetupScreen = gMenuState->setupScreen;
            {
                s32 value;

                value = (gMenuState->travel - 0.5f) * 512.0f;
                if (value < 0) {
                    value = 0;
                } else if (value >= 0x100) {
                    value = 0xFF;
                }
                D_800E0A94 = value;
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
                            D_8008FEF8 = 0;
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
                                func_151DFF38();
                                break;
                            case 6:
                                break;
                        }
                        break;
                    case 1:
                        D_8008FDA8 = -1;
                        switch (gMenuState->setupScreen) {
                            case 0:
                                func_151E0424();
                                break;
                            case 2:
                                func_151E09DC();
                                break;
                            case 3:
                                func_151E2284();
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
                D_800E0A96 = -1;
                D_800E0A95 = 0xFF;
                gMenuState->setupScreen = 0;
                gMenuState->cursor = 0;
                gJoinedPlayerCount = 1;
                gMenuSlotPlayers[0] = 0;
                D_8008FE2C = 0;
                for (i = 1; i < 16; i++) {
                    gMenuSlotPlayers[i] = -1;
                }
                for (i = 0; i < 16; i++) {
                    D_800E0C00[i] = 0;
                }
                D_8008FE34 = 0;
                D_8008FE38 = 0.0f;
                D_8008FE3C = 0.0f;
                D_8008FDE8 = 0.0f;
                D_8008FDE4 = 0;
            }
        }
    }
}
void music_stop(s32, s32);
void voice_play(s32, s32, s32);
u16 func_1000EA94(s32);
void options_request_save(void);
s32 func_1507BB28(s32, s32);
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
    if (D_800E0A96 != -1) {
        alpha = D_800E0A95 - (gFrameTicks << 5);
        if (alpha <= 0) {
            alpha = 0;
            D_8008FEF8 = D_8008FEF8 == 0;
            if (D_8008FEF8 == 0) {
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
                actor->scriptCommand = (struct216 *)func_1507BB28(0, actor->scriptKey);
                actor->unk21C = 0;
                actor->unk_201 = 0x14;
            }
            D_800E0A96 = -1;
        }
        gMenuState->buttons &= 0xFFCF;
    } else {
        alpha = D_800E0A95 + (gFrameTicks << 5);
        if (alpha >= 0x100) alpha = 0xFF;
    }
    D_800E0A95 = alpha;
    alpha = (D_800E0A94 * alpha) >> 8;
    if (alpha >= 0xFE) alpha = 0xFF;
    if (D_8008FEF8 == 0) {
        option_menu_update(0x200200, 0, 1, (u8)alpha, 1);
        if (D_8008FE34 == 9 && (gMenuState->buttons & 0xC)) {
            sound_apply_output_option();
            music_stop(D_800E0A97, 0);
            D_800E0A97 = func_1000EA94(D_800E0BE9);
        }
        buttons = gMenuState->buttons;
        if ((buttons & 0x10) && D_8008FE34 == 0x15 && D_8008FDE8 == 0.0f) {
            D_800E0A96 = 1;
            gMenuState->buttons &= 0xFFCF;
        }
        if (gMenuState->buttons & 0x20) options_request_save();
    }
    if (actor != NULL) {
        if (func_151F2CDC() == 1) {
            if (actor->unk1FF == 0) actor->unk1FF = 1;
        } else actor->unk1FF = 0;
    }
    if (D_8008FEF8 != 0) {
        if (gMenuState->buttons & 0x20) D_800E0A96 = 1;
        gMenuState->buttons &= 0xFFDF;
        if (D_8008FEF8 != 0) {
            hud_set_primary_rgba(0xFF, 0, 0, alpha);
            hud_queue_layout_at(0x94, 0x14, 0x81, "#", 0x10);
        }
        D_800BE9EC = 0;
        if (gCheatFlags & 0x400000) D_800BE9EC = 1;
        if (gCheatFlags & 0x800000) D_800BE9EC = 2;
    }
}
void sound_play_with_pan(s32, s32, s32, s32, s32);
u8 chapter_load_tasks(s32, s32 *);
void chapter_free_tasks(void);
void chapter_start(void);

/* Page and selected entry; chapter_start reads both. */
s8 gChapterSelected = 0;
u8 gSubChapterSelected = 0;

/* The number of scenes in each of the nine chapters. In the ROM it stands between the string of
 * menu_update_options and the string of menu_update_chapters, its only reader.
 */
const s8 D_800AB804[9] = { 4, 9, 10, 9, 5, 10, 5, 14, 5 };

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
    s8 previous;
    s8 row;
    u8 loaded;
    s32 green;
    s32 blue;
    s32 fade;
    s8 list[24];
    static u8 D_8008FF08[27] = {
        0xD0, 0x3A, 0xFF, 0x70, 0xB0, 0x31, 0xFF, 0x29, 0x16, 0xFF, 0xD9, 0x00, 0xD1, 0x64,
        0x00, 0xFF, 0x80, 0x00, 0x98, 0x83, 0x95, 0x29, 0xA6, 0x60, 0xFF, 0xD9, 0x00,
    };
    static s8 D_8008FF24 = 0;
    static s8 D_8008FF28 = -1;
    static s8 D_8008FF2C = 1;
    static u8 D_8008FF30 = 0;

    sound = 0;
    fade = D_800E0A94;
    do {
        previous = gChapterSelected;
        retry = 0;
        if (D_800E0A96 == 1) {
            gChapterSelected--;
            if (gChapterSelected < 0) {
                gChapterSelected = 8;
            }
            D_8008FF2C = -1;
        } else if (D_800E0A96 == 2) {
            gChapterSelected++;
            if (gChapterSelected >= 9) {
                gChapterSelected = 0;
            }
            D_8008FF2C = 1;
        }
        do {
            firstName = 1;
            for (i = 0, mask = 0, count = 0; i < gChapterSelected; i++) {
                firstName += D_800AB804[i];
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
                for (i = 0; i < D_800AB804[gChapterSelected] - 1; i++) {
                    if (chapter_get_task(gChapterSelected, i, &j, NULL) != 0) {
                        mask |= 1 << i;
                    }
                    if ((1 << i) & mask) {
                        count++;
                    }
                }
                chapter_free_tasks();
                if (gChapterSelected == 8 && D_800BE3DE != 0 && !(mask & 8)) {
                    mask |= 8;
                    count++;
                }
            } else {
                mask |= 1 << i;
                count = 1;
            }
            if (count == 0) {
                gChapterSelected += D_8008FF2C;
                if (gChapterSelected >= 9) {
                    gChapterSelected = 0;
                }
                if (gChapterSelected < 0) {
                    gChapterSelected = 8;
                }
            }
        } while (count == 0);
        if (D_800E0A96 == 1 || D_800E0A96 == 2) {
            if (previous == gChapterSelected) {
                D_800E0A96 = -1;
            } else {
                D_800E0A96 += 2;
                gChapterSelected = previous;
            }
            retry = 1;
        }
    } while (retry != 0);
    if (D_800E0A96 > 0) {
        alpha = D_800E0A95 - (gFrameTicks << 5);
        if (alpha <= 0) {
            alpha = 0;
            if (D_800E0A96 == 3) {
                gChapterSelected--;
                if (gChapterSelected < 0) {
                    gChapterSelected = 8;
                }
                D_8008FF2C = -1;
            } else {
                gChapterSelected++;
                if (gChapterSelected >= 9) {
                    gChapterSelected = 0;
                }
                D_8008FF2C = 1;
            }
            D_800E0A96 = -1;
        }
    } else {
        alpha = D_800E0A95 + (gFrameTicks << 5);
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
    }
    D_800E0A95 = alpha;
    alpha = (alpha * fade) >> 8;
    if (alpha >= 0xFE) {
        alpha = 0xFF;
    }
    if (D_8008FF24 > 0) {
        D_8008FF24 -= 2;
    } else if (D_8008FF24 < 0) {
        D_8008FF24 += 2;
    }
    if (D_8008FF24 == 0 && D_800E0A95 == 0xFF) {
        if (D_800BE91B < -0x31) {
            D_8008FF28 = D_8008FDB0;
            D_8008FDB0++;
            D_8008FF24 = -10;
            sound = 0x4FF;
        } else if (D_800BE91B >= 0x32) {
            D_8008FF28 = D_8008FDB0;
            D_8008FDB0--;
            D_8008FF24 = 10;
            sound = 0x4FF;
        }
    }
    if (D_8008FDB0 < 0) {
        D_8008FDB0 = 0;
        D_8008FF24 = 0;
        sound = 0;
    }
    if (D_8008FDB0 >= count) {
        D_8008FDB0 = count - 1;
        D_8008FF24 = 0;
        sound = 0;
    }
    hud_set_primary_rgba(0xFF, 0xFF, 0xFF, alpha);
    hud_queue_layout_at(0x94, 0x4D, 0x81, "#", gChapterSelected + 0x42);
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
        y = 0x45 - D_8008FDB0 * 11 - D_8008FF24;
        height = 0x37;
        if (y >= 0x30) {
            y = 0x2F;
        }
    }
    row = -1;
    i = count - 3;
    for (j = -3; j < count + 3; j++) {
        glow = D_8008FF24 * 12;
        if (glow < 0) {
            glow = -glow;
        }
        if (i == D_8008FDB0) {
            glow = 0xFF - glow;
            if (glow == 0xFF) {
                pulse = (D_8008FF30 * 2) & 0x7F;
                if (pulse >= 0x40) {
                    pulse = 0x7F - pulse;
                }
                glow = pulse + 0xC0;
                D_8008FF30 += gFrameTicks;
            } else {
                D_8008FF30 = 0x1F;
            }
        } else if (D_8008FF28 == i) {
            glow += 0x80;
        } else {
            glow = 0x80;
        }
        if (i == D_8008FDB0) {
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
        red = (D_8008FF08[colorIndex] * glow) >> 8;
        green = (D_8008FF08[colorIndex + 1] * glow) >> 8;
        blue = (D_8008FF08[colorIndex + 2] * glow) >> 8;
        hud_set_primary_rgba(red, green, blue, opacity);
        if (y >= 0x46 && y < height + 0x50 && row == 0) {
            hud_queue_layout_at(0x94, y + 0xF, 0x81, D_800E0B88[firstName + list[i]]);
        }
        y += 11;
        i++;
        if (i >= count) {
            row++;
            i = 0;
        }
    }
    if (D_800E0A95 == 0xFF) {
        if (gMenuState->buttons & 4) {
            D_800E0A96 = 1;
            sound = 0x4FF;
        } else if (gMenuState->buttons & 8) {
            D_800E0A96 = 2;
            sound = 0x4FF;
        }
        if ((gMenuState->buttons & 0x10) && gSubChapterSelected != 0xFF) {
            gMenuScreen = 7;
            D_800E0A88 = chapter_start;
            D_8008FD74 = 3;
            sound = 0x500;
        }
    }
    if (sound != 0) {
        sound_play_with_pan(sound, 0x4650, 0x40, 0, 0);
    }
}

void sound_play_with_pan(s32, s32, s32, s32, s32);
void save_request_load(s32);
void func_15007750(s32);
void task_reset_all(void);
void hud_set_layout_scale(f32);
void hud_set_layout_position(s16, s16);
void game_continue(void);

void func_151DFF38(void) {
    s32 slot;
    u8 alpha;
    s32 sound;
    s32 score;

    alpha = D_800E0A94;
    sound = 0;
    slot = gMenuState->page - 3;
    if (D_8008FE2C < 2) {
        if (gMenuState->buttons & 0xC) {
            D_8008FE2C = 1 - D_8008FE2C;
            sound = 0x62D;
        }
    } else if (gMenuState->buttons & 0xC) {
        D_8008FE2C = 5 - D_8008FE2C;
        sound = 0x62D;
    }
    hud_set_layout_position(0x94, 0x46);
    if (gSaveSlots[slot].index == -1) {
        D_8008FE2C = 0;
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
        hud_queue_layout_at(0x94, 0xAF, 1, "#", 0x1A);
        hud_set_layout_position(0x58, 0xAF);
        if (D_8008FE2C < 2) {
            hud_queue_layout_at_current_position("#", (D_8008FE2C == 0) + 0x16);
        } else {
            hud_queue_layout_at(0x94, 0x91, 1, "#", 0x19);
        }
    } else {
        hud_queue_layout_at(0x94, 0x6E, 1, "#", 0x31);
    }
    hud_set_layout_position(0xD0, 0xAF);
    if (D_8008FE2C < 2) {
        if (gSaveSlots[slot].index >= 0) {
            hud_queue_layout_at_current_position("#", (D_8008FE2C != 0) + 0x18);
        }
        if (D_8008FE2C == 0) {
            if (gMenuState->buttons & 0x10) {
                s32 copy;

                gMenuScreen = 7;
                D_800E0A88 = game_continue;
                D_8008FD74 = 3;
                D_8008FDA8 = slot;
                D_800BE3DC = -1;
                D_80082BC0 = 0;
                copy = gSaveSlots[slot].unk_0E;
                save_request_load(copy);
                sound = 0x500;
            }
        } else if (gMenuState->buttons & 0x10) {
            D_8008FE2C = 2;
            sound = 0x500;
        }
    } else {
        hud_queue_layout_at(0x6C, 0xAF, 1, "#", (D_8008FE2C == 3) + 0x1F);
        hud_queue_layout_at(0xBC, 0xAF, 1, "#", (D_8008FE2C == 2) + 0x1D);
        if (gMenuState->buttons & 0x10) {
            if (D_8008FE2C == 3) {
                D_8008FE2C = 0;
                func_15007750(slot);
                gCheckpointLevel = LEVEL_W1_TRAINING;
                gCheckpointEntrance = 0;
                D_800BE3E4 = 0;
                task_reset_all();
                gSaveSlots[slot].status = 0x18;
                gSaveSlots[slot].score = 0;
                gSaveSlots[slot].index = -1;
                D_8008FDA4 = 0;
            } else {
                D_8008FE2C = 1;
            }
            sound = 0x500;
        } else if (gMenuState->buttons & 0x20) {
            D_8008FE2C = 1;
        }
        gMenuState->buttons &= 0xFFDF;
    }
    if (sound != 0) {
        sound_play_with_pan(sound, 0x4650, 0x40, 0, 0);
    }
}

void func_151E22BC(void);
s8 D_800E0BE0[23];

void func_151E0424(void) {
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

    alpha = D_800E0A94;
    if (gMenuState->page != 0) {
        fade = alpha;
        if (D_800E0A96 != -1) {
            gMenuState->buttons &= 0xFFDF;
            i = D_800E0A95 - (gFrameTicks << 5);
            if (i <= 0) {
                D_800E0A95 = 0;
                gMenuState->setupScreen = D_800E0A96;
                if (D_800E0A96 == 2) {
                    D_8008FDE0 = 0;
                    D_8008FDDC = 1;
                    D_8008FE34 = 0;
                }
                func_151E22BC();
                D_800E0A96 = -1;
                return;
            }
            alpha = D_800E0A95 = i;
            if (D_800E0A96 != 2) {
                fade = alpha;
            }
        } else {
            i = D_800E0A95 + (gFrameTicks << 5);
            if (i >= 0x100) {
                i = 0xFF;
            }
            D_800E0A95 = i;
            alpha = (alpha * i) >> 8;
            if (alpha >= 0xFE) {
                alpha = 0xFF;
            }
        }
        count = D_8008FE9C[gMenuState->page - 1];
        D_8008FDA0 = 0;
        D_8008FDC4 = 0;
        D_800E0B8C = 0;
        if (gMenuState->buttons & 0xC) {
            D_8008FE2C = 1 - D_8008FE2C;
            sound_play_with_pan(0x62D, 0x4650, 0x40, 0, 0);
        }
        hud_set_primary_rgba(0xFF, 0xFF, 0xFF, fade);
        hud_queue_layout_at(0x94, 0x7E, 1, "#", 0x1A);
        hud_set_primary_rgba(0xFF, 0xFF, 0xFF, alpha);
        hud_queue_layout_at(0xD5, 0x7E, 1, "#", (D_8008FE2C == 1) + 0x1B);
        if (alpha == 0xFF && D_8008FE2C == 0) {
            // RULE-EXCEPTION: redundant test, the reference tests count == 5 twice (0x151E066C and 0x151E0674 bne s3,s1); count != 5 || D_8008FDE8 == 0.0f scores 870
            if (count != 5 || (count == 5 && D_8008FDE8 == 0.0f)) {
                if (gMenuState->buttons & 1) {
                    D_8008FDE8 = 1.0f;
                    gMenuState->cursor--;
                    sound_play_with_pan(0x62D, 0x4650, 0x40, 0, 0);
                } else if (gMenuState->buttons & 2) {
                    D_8008FDE8 = -1.0f;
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
            sum += D_8008FE9C[i];
        }
        gMenuState->rules = gMenuState->cursor + sum;
        if (count != 5) {
            x = 0x8C - ((count * 28) >> 1);
            for (i = 0; i < count; i++) {
                hud_set_layout_position(0x53, x);
                v = D_800AB68C[sum + i].unk0;
                if (i == sel && D_8008FE2C == 0) {
                    v++;
                }
                hud_queue_layout_at_current_position("#", v);
                x += 0x1C;
            }
        } else {
            step = gFrameTicks * 0.05f;

            if (D_8008FDE8 < 0.0f) {
                D_8008FDE8 += step;
                if (D_8008FDE8 > 0.0f) {
                    D_8008FDE8 = 0.0f;
                }
            } else if (D_8008FDE8 > 0.0f) {
                D_8008FDE8 -= step;
                if (D_8008FDE8 < 0.0f) {
                    D_8008FDE8 = 0.0f;
                }
            }
            if (D_8008FE2C == 0 && D_8008FDE8 != 0.0f) {
                gMenuState->buttons &= 0xFFEF;
            }
        }
        if (alpha == 0xFF && (gMenuState->buttons & 0x10)) {
            gMenuState->buttons &= 0xFFDF;
            if (D_8008FE2C == 0) {
                D_800E0A96 = 4;
                D_800E0BE0[0] = gMenuState->cursor;
                team = D_800AB68C[gMenuState->rules].team;
                if (team < 0) {
                    // RULE-EXCEPTION: shift stride, (-team - 1) * 4 moves li t7,2 (reference 0x151E092C) and scores 960; (-1 - team) * 4 scores 1150
                    D_800E0B90[0] = D_8008FEC4[(-team - 1) << 2];
                } else {
                    D_800E0B90[0] = 0;
                }
                gJoinedPlayerCount = 1;
            } else {
                D_800E0A96 = 2;
                // RULE-EXCEPTION: same-value store, the reference repeats the 0xFFDF store (0x151E09B0..0x151E09BC lw/lhu/andi/sh); without it scores 898
                gMenuState->buttons &= 0xFFDF;
            }
        }
    }
}
void hud_set_layout_flags(u8);
void func_151E2404(void);

void func_151E09DC(void) {
    s32 sp24;
    s32 var_v1;

    hud_set_primary_rgba(0xFF, 0xFF, 0xFF, 0xFF);
    hud_queue_layout_at(0x94, 0x7E, 1, "#", 0x1A);
    hud_set_layout_flags(0x81);
    sp24 = D_800AB754[D_800AB68C[gMenuState->rules].unk4];
    if (D_800E0A96 == 0) {
        gMenuState->buttons &= 0xFFDF;
        var_v1 = D_800E0A95 - (gFrameTicks << 5);
        if (var_v1 <= 0) {
            gMenuState->setupScreen = 0;
            if (D_8008FDE0 != 0) {
                func_151E2404();
            }
            D_8008FDE0 = 0;
            D_800E0A96 = -1;
            return;
        }
        D_800E0A95 = var_v1;
    } else {
        var_v1 = D_800E0A95 + (gFrameTicks << 5);
        if (var_v1 >= 0x100) {
            var_v1 = 0xFF;
        }
    }
    D_800E0A95 = var_v1;
    if (var_v1 != 0xFF) {
        gMenuState->buttons = 0;
    }
    option_menu_update(sp24, 1, 0, var_v1, 0);
    if (gMenuState->buttons & 0x20) {
        D_800E0A96 = 0;
    }
    gMenuState->buttons &= 0xFFDF;
}
void actor_remove(u8 *, s32);
void func_151E7F60(s32, s32);
Actor *D_800E0BA0[4];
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
    if (D_800E0A96 != -1) {
        gMenuState->buttons &= 0xFFDF;
        fade = D_800E0A95 - (gFrameTicks << 5);
        if (fade <= 0) {
            D_800E0A95 = 0;
            gMenuState->setupScreen = D_800E0A96;
            D_800E0A96 = -1;
            for (i = 0; i < 4; i++) {
                if (D_800E0BA0[i] != NULL) {
                    actor_remove((u8 *)D_800E0BA0[i], 1);
                    D_800E0BA0[i] = NULL;
                }
            }
            return;
        }
        D_800E0A95 = fade;
    } else {
        fade = D_800E0A95 + (gFrameTicks << 5);
        if (fade >= 0x100) {
            fade = 0xFF;
        }
        D_800E0A95 = fade;
    }
    alpha = fade;
    hud_set_primary_rgba(0xFF, 0xFF, 0xFF, alpha);
    if (D_800AB68C[gMenuState->rules].team < 0) {
        mode = 5;
        i = -(D_800AB68C[gMenuState->rules].team + 1);
        // RULE-EXCEPTION: shift stride, the reference shifts the slot twice (0x151E0CDC, 0x151E0CE4); i * 4 shares one shift with the mask index and scores 2290
        table = &D_8008FEC4[i << 2];
        mask = D_8008FEA4[i];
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
    D_800E0B8C = 0;
    if (mode == 5 && D_800AB68C[gMenuState->rules].unk8 != 8) {
        if (D_800E0BA0[0] == NULL) {
            func_151E7F60(0, D_800E0B90[0]);
        }
        hud_queue_layout_at(0x94, 0x9B, 1, "#", 0x1A);
        D_800E0B8C = 1;
    }
    for (i = 1; i < 4; i++) {
        if (i < limit && alpha == 0xFF && (D_800BE930[i] & 0x1000)) {
            found = 0;
            for (index = 0; index < gJoinedPlayerCount; index++) {
                if (i == gMenuSlotPlayers[index]) {
                    gJoinedPlayerCount--;
                    found = 1;
                    for (j = index; j < gJoinedPlayerCount; j++) {
                        gMenuSlotPlayers[j] = gMenuSlotPlayers[j + 1];
                        D_800E0B90[j] = D_800E0B90[j + 1];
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
                    D_800E0B90[j] = D_800E0B90[j - 1];
                }
                gMenuSlotPlayers[index] = i;
                if (table != NULL) {
                    D_800E0B90[index] = table[i];
                } else {
                    D_800E0B90[index] = i;
                }
                gJoinedPlayerCount++;
                if (D_800E0BA0[i] != NULL) {
                    refresh = 1;
                }
            }
        }
    }
    for (i = 0; i < gJoinedPlayerCount; i++) {
        D_800E0C00[i] = i;
        if (D_800E0B8C != 0) {
            index = gMenuSlotPlayers[i];
            j = D_800E0B90[i];
            step = 1;
            if (gMenuState->playerButtons[index] & 8) {
                D_800E0B90[i]++;
                if (D_800E0B90[i] >= 0x16) {
                    D_800E0B90[i] = 0;
                }
            }
            if (gMenuState->playerButtons[index] & 4) {
                D_800E0B90[i]--;
                step = -1;
                if (D_800E0B90[i] < 0) {
                    D_800E0B90[i] = 0x15;
                }
            }
            while (!((1 << D_800E0B90[i]) & mask)) {
                D_800E0B90[i] += step;
                if (D_800E0B90[i] < 0) {
                    D_800E0B90[i] = 0x15;
                }
                if (D_800E0B90[i] >= 0x16) {
                    D_800E0B90[i] = 0;
                }
            }
            if (j != D_800E0B90[i] || refresh != 0) {
                func_151E7F60(index, D_800E0B90[i]);
            }
        }
    }
    for (i = gJoinedPlayerCount; i < 0x10; i++) {
        gMenuSlotPlayers[i] = -1;
    }
    if (alpha == 0xFF) {
        if (gMenuState->buttons & 0x10) {
            D_8008FD74 = 8;
            sound_play_with_pan(0x500, 0x7D00, 0x40, 0, 0);
            D_800E0A96 = mode;
        }
        if (gMenuState->buttons & 0x20) {
            D_800E0A96 = 0;
            D_8008FE2C = 0;
        }
    }
    gMenuState->buttons &= 0xFFDF;
}
void sound_play_with_pan(s32, s32, s32, s32, s32);
void hud_set_layout_position(s16, s16);
void func_151E2834(void);
void func_151E4314(void);

void menu_update_bots(void) {
    s32 alpha;
    const s8 *limits;
    s32 limit;
    s32 i;
    s32 x;

    if (D_800E0A96 != -1) {
        gMenuState->buttons &= 0xFFDF;
        alpha = D_800E0A95 - (gFrameTicks << 5);
        if (alpha <= 0) {
            D_800E0A95 = 0;
            gMenuState->setupScreen = D_800E0A96;
            D_800E0A96 = -1;
            return;
        }
        D_800E0A95 = alpha;
    } else {
        alpha = D_800E0A95 + (gFrameTicks << 5);
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
        D_800E0A95 = alpha;
    }
    hud_set_primary_rgba(0xFF, 0xFF, 0xFF, alpha);
    limits = gCharacterLimits[D_8008FEE4[-D_800AB68C[gMenuState->rules].team - 1]];
    limit = *(limits - 1 + gJoinedPlayerCount);
    for (i = 0; i < gJoinedPlayerCount; i++) {
        if (gMenuSlotPlayers[i] >= 0) {
            if (gMenuState->playerButtons[gMenuSlotPlayers[i]] & 9) {
                D_8008FDA0++;
                if (limit >= gJoinedPlayerCount + D_8008FDA0) {
                    sound_play_with_pan(0x4FF, 0x4650, 0x40, 0, 0);
                }
            }
            if (gMenuState->playerButtons[gMenuSlotPlayers[i]] & 6) {
                D_8008FDA0--;
                if (D_8008FDA0 >= 0) {
                    sound_play_with_pan(0x4FF, 0x4650, 0x40, 0, 0);
                }
            }
            if (D_8008FDA0 < 0) {
                D_8008FDA0 = 0;
            }
        }
    }
    if (limit < gJoinedPlayerCount + D_8008FDA0) {
        D_8008FDA0 = limit - gJoinedPlayerCount;
    }
    limit = gJoinedPlayerCount + D_8008FDA0;
    if (limit < 2) {
        limit = 2;
    }
    D_8008FDA0 = limit - gJoinedPlayerCount;
    for (i = gJoinedPlayerCount; i < limit; i++) {
        gMenuSlotPlayers[i] = -2;
        D_800E0C00[i] = 0;
    }
    for (i = limit; i < 16; i++) gMenuSlotPlayers[i] = -1;
    if (alpha == 0xFF && (gMenuState->buttons & 0x10)) {
        gMenuScreen = 7;
        D_8008FD74 = 8;
        sound_play_with_pan(0x500, 0x7D00, 0x40, 0, 0);
        if (D_800AB68C[gMenuState->rules].unk6 == -1) {
            D_800E0A88 = func_151E2834;
        } else {
            D_800E0A88 = func_151E4314;
        }
    }
    hud_queue_layout_at(0x94, 0x55, 1, "#", 0x1A);
    x = 0xA1 - gJoinedPlayerCount * 13 - D_8008FDA0 * 10;
    for (i = 0; i < limit; i++) {
        hud_set_layout_position(x, 0x82);
        if (gMenuSlotPlayers[i] >= 0) {
            hud_queue_layout_at_current_position("#", gMenuSlotPlayers[i] + 1);
            x += 0x1A;
        } else {
            hud_queue_layout_at_current_position("#", 5);
            x += 0x14;
        }
    }
    if (alpha == 0xFF && (gMenuState->buttons & 0x20)) {
        D_800E0A96 = 4;
    }
    gMenuState->buttons &= 0xFFDF;
}
typedef struct Game20BDA0Offsets {
    s8 offsets[4];
} Game20BDA0Offsets;

s32 func_151E24F0(s32 *);
Game20BDA0Offsets D_8008FF34 = { { -12, -12, -12, -12 } };
void menu_update_teams(void) {
    s32 alpha;
    s32 i;
    const Game20BDA0Teams *entry;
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
    Game20BDA0Offsets offs;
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
    offs = D_8008FF34;
    if (D_800E0A96 != -1) {
        gMenuState->buttons &= 0xFFDF;
        alpha = D_800E0A95 - (gFrameTicks << 5);
        if (alpha <= 0) {
            D_800E0A95 = 0;
            gMenuState->setupScreen = D_800E0A96;
            D_800E0A96 = -1;
            return;
        }
        D_800E0A95 = alpha;
    } else {
        alpha = D_800E0A95 + (gFrameTicks << 5);
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
        D_800E0A95 = alpha;
    }
    hud_set_primary_rgba(0xFF, 0xFF, 0xFF, alpha);
    entry = &gTeamModes[D_800AB68C[gMenuState->rules].team];
    other = entry->otherTeamSize;
    D_800E0BB0 = entry->teams;
    D_800E0BC8[0] = entry->colors[0];
    D_800E0BC8[1] = entry->colors[1];
    D_800E0BC8[2] = entry->colors[2];
    D_800E0BC8[3] = entry->colors[3];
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
    while (i < D_800E0BB0) {
        counts[i] = 0;
        ys[i++] = 0x6E;
    }
    for (i = 0; i < gJoinedPlayerCount; i++) {
        counts[D_800E0C00[i]]++;
    }
    for (i = gJoinedPlayerCount; i < 16; i++) {
        gMenuSlotPlayers[i] = -1;
    }
    for (i = 0; i < gJoinedPlayerCount; i++) {
        if (gMenuSlotPlayers[i] >= 0) {
            team = D_800E0C00[i];
            if (gMenuState->playerButtons[gMenuSlotPlayers[i]] & 0xF) {
                sound = 0x4FF;
            }
            if (gMenuState->playerButtons[gMenuSlotPlayers[i]] & 8) {
                D_800E0C00[i]++;
            }
            if (gMenuState->playerButtons[gMenuSlotPlayers[i]] & 4) {
                D_800E0C00[i]--;
            }
            if (gMenuState->playerButtons[gMenuSlotPlayers[i]] & 2) {
                D_8008FDA0++;
            }
            if (gMenuState->playerButtons[gMenuSlotPlayers[i]] & 1) {
                D_8008FDA0--;
            }
            if (D_8008FDA0 < 0) {
                D_8008FDA0 = 0;
                sound = 0;
            }
            D_800E0C00[i] &= D_800E0BB0 - 1;
            if (counts[D_800E0C00[i]] >= maxs[D_800E0C00[i]]) {
                D_800E0C00[i] = team;
            }
            counts[D_800E0C00[i]]++;
            counts[team]--;
        }
    }
    D_800E0BB1 = 1;
    for (i = 0; i < D_800E0BB0; i++) {
        if (D_800E0BB1 < counts[i]) {
            D_800E0BB1 = counts[i];
        }
    }
    D_800E0BB1 += D_8008FDA0;
    while (D_800E0BB1 * D_800E0BB0 < minPlayers) {
        D_800E0BB1++;
        D_8008FDA0++;
    }
    while (maxPlayers < D_800E0BB1 * D_800E0BB0) {
        D_800E0BB1--;
        D_8008FDA0--;
        if (D_8008FDA0 < 0) {
            D_8008FDA0 = 0;
        }
    }
    if (other != 0 && D_800E0BB1 == 1) {
        other = 1;
    }
    for (i = 0; i < 4; i++) {
        value = D_800E0BB1;
        if (i == 1 && other != 0) {
            value = other;
        }
        rows[i] = value;
    }
    if (D_800E0BB0 == 2) {
        if (gMenuState->buttons & 0x40) {
            D_8008FDC4++;
        } else if (gMenuState->buttons & 0x80) {
            D_8008FDC4--;
        }
        if (gJoinedPlayerCount >= 3) {
            D_8008FDC4 = 0;
        }
        range = D_800E0BB1;
        if (D_8008FDC4 < -range) {
            D_8008FDC4 = -range;
        } else if (D_8008FDC4 > range) {
            D_8008FDC4 = range;
        } else if (gMenuState->buttons & 0xC0) {
            sound = 0x4FF;
        }
        rows[0] += D_8008FDC4;
        rows[1] -= D_8008FDC4;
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
    spacing = 0x128 / D_800E0BB0;
    x = spacing >> 1;
    slot = gJoinedPlayerCount;
    for (i = 0; i < D_800E0BB0; i++) {
        xs[i] = x;
        x += spacing;
        // RULE-EXCEPTION: reuse, value holds the row count here as well (0x151E1DE0 lb $a0 loads rows[i] before counts[i], and its range decides $a0/$v0 at 0x151E1BB4); reading rows[i] in the test scores 390
        value = rows[i];
        while (counts[i] < value) {
            gMenuSlotPlayers[slot] = -2;
            D_800E0C00[slot] = i;
            counts[i]++;
            slot++;
        }
    }
    if (alpha == 0xFF) {
        if (gMenuState->buttons & 0x10) {
            gMenuScreen = 7;
            D_800E0A88 = func_151E4314;
            D_8008FD74 = 8;
            sound = 0x500;
        } else if (gMenuState->buttons & 0x20) {
            D_800E0A96 = 4;
        }
    }
    gMenuState->buttons &= 0xFFDF;
    hud_set_primary_rgba(0xFF, 0xFF, 0, alpha);
    hud_set_layout_position(0x94, (D_800E0BB0 == 4) * 32 + 0x78);
    hud_queue_layout_at_current_position("#", 0x1A);
    for (i = 0; i < D_800E0BB0; i++) {
        x = xs[i];
        // RULE-EXCEPTION: reuse, team holds the colour offset (0x151E1F4C mflo $t0 keeps the product in a coloured register and the frame has no free word for another local); the inline product scores 645
        team = D_800E0BC8[i] * 3;
        hud_set_primary_rgba((D_800AB62C + team)[0], (D_800AB62C + team)[1], (D_800AB62C + team)[2], alpha);
        hud_set_layout_position(x, 0x50);
        if (D_800E0BC8[i] == 4) {
            hud_queue_layout_at_current_position("#", 9);
        } else if (D_800E0BC8[i] == 5) {
            hud_queue_layout_at_current_position("#", 8);
        } else if (D_800E0BC8[i] == 7) {
            hud_queue_layout_at_current_position("#", 0xA);
        } else if (D_800E0BC8[i] == 8) {
            hud_queue_layout_at_current_position("#", 0xB);
        } else if (D_800E0BC8[i] == 9) {
            hud_queue_layout_at_current_position("#", 0x34);
        } else {
            // RULE-EXCEPTION: reuse, team holds the glyph base (0x151E2038 li $t0,89 uses the same register); the inline form scores 50
            team = D_800E0BC8[i] < 4 ? 0x59 : 0x4C;
            hud_queue_layout_at_current_position("#", team + D_800E0BC8[i]);
        }
    }
    hasPicks = func_151E24F0(picks);
    hud_set_primary_rgba(0xFF, 0xFF, 0xFF, alpha);
    for (i = 0; i < slot; i++) {
        team = D_800E0C00[i];
        if (slot == D_800E0BB0) {
            offs.offsets[team] = 0;
        }
        x = xs[team] + offs.offsets[team];
        y = ys[team];
        offs.offsets[team] = -offs.offsets[team];
        if (offs.offsets[team] < 0) {
            ys[team] += 0x18;
        }
        hud_set_layout_position(x, y);
        if (gMenuSlotPlayers[i] >= 0) {
            hud_queue_layout_at_current_position("#", gMenuSlotPlayers[i] + 1);
            if (hasPicks != 0) {
                hud_queue_layout_at_current_position("    :%d", picks[i] + 1);
            }
        } else {
            hud_queue_layout_at_current_position("#", 5);
        }
    }
    if (sound != 0) {
        sound_play_with_pan(sound, (u16)(sound == 0x4FF ? 0x4650 : 0x7D00), 0x40, 0, 0);
    }
    if (D_800E0BB0 == 2) {
        hud_queue_layout_at(0x94, 0xB4, 0x81, "#", 0x3A);
        hud_queue_layout_at(0x7B, 0xB4, 0x81, "#", 0x3B);
        hud_queue_layout_at(0xAD, 0xB4, 0x81, "#", 0x3C);
    }
}
void func_151E530C(void);
void func_151E43DC(void);

void func_151E2284(void) {
    D_8008FD80 = 3;
    func_151E530C();
    func_151E43DC();
    D_8008FD80 = 0;
}
void options_reset_invalid();

void func_151E22BC(void) {
    MatchSettings *record;
    s32 index;

    index = D_800AB68C[gMenuState->rules].unk4;
    record = &D_80082BBC[index];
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
    D_800E0BE0[2] = record->lives;
    D_800E0BE0[3] = record->timeLimit;
    D_800E0BE0[0xB] = 0;
    D_800E0BE0[0x10] = record->botLevel;
    D_800E0BE0[0x11] = record->showRadar;
    switch (index) {
        case 0:
            D_800E0BE0[4] = record->unk_05;
            break;
        case 1:
        case 2:
            D_800E0BE0[0xD] = record->unk_05;
            D_800E0BE0[0xE] = record->unk_06;
            break;
        case 7:
            D_800E0BE0[0x12] = record->unk_05;
            break;
        case 5:
            D_800E0BE0[0x11] = 0;
            D_800E0BE0[0x12] = record->unk_05;
            break;
        case 8:
        case 9:
            D_800E0BE0[7] = record->unk_05;
            D_800E0BE0[0x13] = record->unk_06;
            D_800E0BE0[0x11] = 1;
            D_800E0BE0[3] = 2;
            break;
        default:
            break;
    }
    D_800E0BE0[0x16] = record->unk_08;
    D_800E0BE0[6] = record->scoreLimit;
    options_reset_invalid();
}
/* Unprototyped: the raw call passes D_800E0BE0, which the callee ignores. */
void func_150076A0();

void func_151E2404(void) {
    MatchSettings *record;
    s32 index;

    index = D_800AB68C[gMenuState->rules].unk4;
    record = &D_80082BBC[index];
    record->unk_00 = 0;
    record->lives = D_800E0BE0[2];
    record->timeLimit = D_800E0BE0[3];
    record->botLevel = D_800E0BE0[0x10];
    record->showRadar = D_800E0BE0[0x11];
    switch (index) {
        case 0:
            record->unk_05 = D_800E0BE0[4];
            break;
        case 1:
        case 2:
            record->unk_05 = D_800E0BE0[0xD];
            record->unk_06 = D_800E0BE0[0xE];
            break;
        case 5:
        case 7:
            record->unk_05 = D_800E0BE0[0x12];
            break;
        case 8:
        case 9:
            record->unk_05 = D_800E0BE0[7];
            record->unk_06 = D_800E0BE0[0x13];
            break;
    }
    record->unk_08 = D_800E0BE0[0x16];
    record->scoreLimit = D_800E0BE0[6];
    func_150076A0(D_800E0BE0);
}

s32 func_151E24F0(s32 *arg0) {
    s32 count;
    s32 i;
    s32 old;
    s32 slot;
    s8 used[4];
    s8 allowed[4];
    u8 mask;
    s16 available;

    if (arg0 == NULL) {
        D_800E0BCE[0] = 0;
        D_800E0BCE[1] = 0;
    }
    if (D_800AB68C[gMenuState->rules].unk8 == 8) {
        mask = 0;
        count = 0;
        if (D_800E0BE0[14] != 0) {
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
                        D_800E0C00[slot] = D_800E0C00[slot - count];
                    }
                    slot = count;
                    for (i = 0; i < 4 && slot < count * 2; i++) {
                        if (used[i] == 0 && allowed[i] != 0) {
                            old = slot - count;
                            gMenuSlotPlayers[slot] = i;
                            D_800E0C00[slot] = D_800E0C00[old];
                            D_800E0BCE[old] = slot;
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
void func_151E7EF8(void);
void level_request_change(s32, s32, s32, s32, s32);
void bzero(void *, u32);

void func_151E2834(void) {
    s32 i;
    // RULE-EXCEPTION: frame, the reference keeps an untouched home at 0x48(sp); passing D_8008FF37[D_8008FD88] directly gives frame 0x48 not 0x50 (score 124)
    s32 tableValue;
    s32 flags;
    s32 value;
    s32 count;
    s32 mask;
    s32 slot;
    const Game20BDA0Entry *mode;
    s32 used;

    mode = &D_800AB68C[gMenuState->rules];
    if (D_800E0BE0[3] < 3) {
        D_800E0BE0[3] = 0;
    }
    if (D_8008FD9C) {
        if (D_8008FD70) {
            for (slot = D_8008FD70; slot < 0x10 - D_8008FD70; slot++) {
                i = slot + D_8008FD70;
                gMenuSlotPlayers[slot] = gMenuSlotPlayers[i];
                D_800E0C00[slot] = D_800E0C00[i];
            }
        }
    }
    D_8008FD9C = 0;
    D_8008FD70 = 0;
    task_reset_all();
    D_800BE3E4 = 0;
    bzero(gMenuState->players, 0x30);
    bzero(gMenuState->scores, 0x20);
    bzero(D_800E0AD0, 0x20);
    gPauseRequested = 0;
    gPaused = 0;
    gMenuScreen = 0;
    D_8008FDA8 = -1;
    gPlayerPads[1] = 0xFF;
    gPlayerPads[2] = 0xFF;
    gPlayerPads[3] = 0xFF;
    value = mode->unk2;
    D_8008FDC8 = mode->team < 0;
    flags = D_800AB754[mode->unk4];
    D_8008FDC0 = D_800AB77C[mode->unk4];
    D_8008FDBC = D_800AB790[mode->unk4] | 1;
    if (flags & 0x80000) {
        gRaceReversed = D_800E0BE0[0x13];
    } else {
        gRaceReversed = 0;
    }
    if (flags & 8) {
        gMatchTicksLeft = D_800E0BE0[3] * 3600;
    } else {
        gMatchTicksLeft = 0;
    }
    if (flags & 0x10000) {
        gBotSkill = D_800E0BE0[0x10];
    } else {
        gBotSkill = 2;
    }
    if ((flags & 4) && gMatchTicksLeft == 0) {
        D_8008FDC0 |= 2;
        D_8008FDBC = (u16)D_8008FDBC & 0xFFFE;
    }
    if (D_8008FDC0 & 0x80) {
        D_8008FDC0 |= 0x1000;
    }
    if ((flags & 0x20000) && D_800E0BE0[0x11] != 0) {
        D_8008FDC0 |= 0x20;
    }
    if ((D_8008FDC0 & 0x100) && gMatchTicksLeft != 0) {
        D_8008FDC0 &= 0xFEFF;
        D_8008FDC0 |= 0x200;
    }
    gStartingLives = D_800E0BE0[2];
    gStartingGrenades = 3;
    D_80087264 = 0;
    D_800D2132 = 0;
    D_80087268 = D_800E0BE0[4];
    if (D_800E0BE0[3] >= 3) {
        gStartingLives = 99;
    }
    if (mode->unk8 == 8) {
        // RULE-EXCEPTION: loop form, the reference's unrolled fill stores -4..-1(v1) in order from 0x151E2B8C and keeps mask in ra; a for loop scores 1256
        i = 0;
        do {
            gPlayerAppearances[i] = 8;
            i++;
        } while (i < 16);
        D_8008FD70 = func_151E24F0(NULL);
    }
    mask = 1;
    D_8008FD88 = 1;
    if (gMenuSlotPlayers[1] != -1) {
        mask |= 2;
        gPlayerPads[1] = gMenuSlotPlayers[1];
        D_8008FD88++;
    }
    if (gMenuSlotPlayers[2] != -1) {
        mask |= 4;
        D_8008FD88++;
        gPlayerPads[2] = gMenuSlotPlayers[2];
    }
    if (gMenuSlotPlayers[3] != -1) {
        mask |= 8;
        gPlayerPads[3] = gMenuSlotPlayers[3];
        D_8008FD88++;
    }
    for (i = 4; i < 16; i++) {
        // RULE-EXCEPTION: loop form, with the test wrapped around the body the -1 constant takes s0 and the frame is 0x58 not 0x50 (score 2129)
        if (gMenuSlotPlayers[i] == -1) {
            continue;
        }
        mask |= 1 << i;
        D_8008FD88++;
    }
    if (mode->unk8 != 8) {
        if (D_800E0B8C != 0) {
            for (i = 0; gMenuSlotPlayers[i] >= 0 && i != 4; i++) {
                gPlayerAppearances[i] = D_800AB57C[D_800E0B90[i]].appearance;
            }
            count = i;
        } else {
            count = 0;
        }
        for (i = count; i < 16; i++) {
            gPlayerAppearances[i] = mode->unk8;
            // RULE-EXCEPTION: loop form, as one else-if chain the -1 constant takes s0 and the frame is 0x58 not 0x50 (score 2129); a continue on the first arm alone also scores 0
            if (gMenuState->rules == 7) {
                if (gMenuSlotPlayers[i] < -1) {
                    gPlayerAppearances[i] = 0xB;
                }
                continue;
            }
            if (gMenuState->rules == 2) {
                if (D_800E0C00[i] == 0) {
                    gPlayerAppearances[i] = 0xB;
                }
                continue;
            }
            if (gMenuState->rules == 8) {
                if (D_800E0C00[i] != 0) {
                    gPlayerAppearances[i] = 3;
                } else {
                    gPlayerAppearances[i] = (random_u32() & 0xF) + 0x11;
                }
                continue;
            }
            if (D_800E0C00[i] != 0 && mode->unk8 == 4) {
                gPlayerAppearances[i] = 3;
            } else if (gMenuSlotPlayers[i] < -1 && mode->unk8 == 0xB) {
                gPlayerAppearances[i] = (i & 3) + 0xC;
            }
        }
    }
    D_800E0B99 = 2;
    gPlayerCount = 0;
    D_800E0AA8 = 0;
    gPlayerCountWithBots = D_8008FD88;
    for (i = 0; i < D_8008FD88; i++) {
        if (gMenuSlotPlayers[i] >= 0) {
            gPlayerCount++;
            D_800E0AA8 |= 1 << D_800E0C00[i];
        }
    }
    D_8008FD94 = gPlayerCount;
    D_800BE618 = gPlayerCountWithBots;
    bzero(D_800E0BB8, 0x10);
    D_800E0AAA = -1;
    D_800E0AA9 = 4;
    for (i = 0; i < 16; i++) {
        D_800E0AB0[i] = -1;
        D_800E0AC0[i] = 0;
    }
    used = 0;
    if (D_8008FDC8 != 0) {
        slot = 0;
        D_800E0AA9 = gPlayerCountWithBots;
        for (i = 0; i < D_8008FD88; i++) {
            if (gMenuSlotPlayers[i] >= 0) {
                D_800E0C00[i] = gMenuSlotPlayers[i];
                used |= 1 << D_800E0C00[i];
            } else {
                while ((1 << slot) & used) {
                    slot++;
                }
                D_800E0C00[i] = slot;
                used |= 1 << slot;
                slot++;
            }
        }
    }
    D_800E0C10[0] = -1;
    D_800E0C10[1] = -1;
    D_800E0C18[0] = -1;
    D_800E0C18[1] = -1;
    D_800E0AA0[0] = 0;
    D_800E0AA0[1] = 0;
    func_151E7EF8();
    D_800E0C20 = 0;
    D_800D2E40 = 0;
    D_8008FD7C = gPlayerAppearances[0];
    tableValue = D_8008FF37[D_8008FD88];
    level_request_change(6, value, 0, tableValue, mask);
}
void task_reset_all(void);
void func_1509CC94();
void func_1509CDDC(s32);
u8 chapter_load_tasks(s32, s32 *);
void chapter_free_tasks(void);
u16 task_get_level(s32);
s32 task_get_entrance(s32);
void player_set_stat(s16, s16, s32);
void func_151E7EF8(void);
void level_request_change(s32, s32, s32, s32, s32);

void chapter_start(void) {
    s32 sp2C;
    s32 sp28;
    s32 sp24;

    sp24 = 0;
    if (D_8008FDB4 != 0) {
        sp28 = D_8008FDAC;
    } else {
        chapter_load_tasks(gChapterSelected, &sp2C);
        chapter_get_task(gChapterSelected, gSubChapterSelected, &sp28, &sp24);
        chapter_free_tasks();
    }
    task_reset_all();
    func_1509CC94(sp28);
    func_1509CDDC(sp28);
    gNextLevel = task_get_level(sp28);
    player_set_stat(0, 9, sp24);
    D_800BE3E4 = sp24;
    gLevelEntrances[0] = task_get_entrance(sp28);
    if (D_8008FDB4 == 2) {
        gLevelEntrances[0] = D_800E0BD1;
    }
    D_8008FD70 = 0;
    gRaceReversed = 0;
    D_8008FDBC = 0;
    D_8008FDA8 = -1;
    gMenuScreen = 0;
    *(u8 *)&D_800E0B99 = 1;
    gPlayerCountWithBots = 1;
    gPlayerCount = 1;
    D_8008FD94 = 1;
    D_800BE618 = 1;
    gStartingLives = 3;
    if (gCheatFlags & 0x200) {
        gStartingLives = 0x33;
    }
    gPlayerAppearances[0] = 0;
    D_800D18A8 = 0;
    D_800E0BB1 = 1;
    func_151E7EF8();
    *(u8 *)&D_800D2E40 = 1;
    level_request_change(6, gNextLevel, task_get_entrance(sp28), 0, 1);
}
/* Call context: level_request_change: unique active declaration in the allowed source */
void level_request_change(s32, s32, s32, s32, s32);
extern void func_151E2834(void);
extern s32 func_151F2CDC(void);
extern void func_151F2D6C(s32 arg0, s32 arg1);
extern void func_151E530C(void);

void game_continue(void) {
    gStartingLives = 3;
    if (gCheatFlags & 0x200) {
        gStartingLives = 0x33;
    }
    gPlayerAppearances[0] = 0;
    gPlayerCountWithBots = 1;
    gPlayerCount = 1;
    D_8008FD94 = 1;
    D_8008FDBC = 0;
    D_800BE618 = 1;
    gRaceReversed = 0;
    gMenuScreen = 0;
    D_800D2E40 = 0;
    level_request_change(6, (s32) gCheckpointLevel, (s32) gCheckpointEntrance, 0, 1);
    *(u8 *)&D_800E0B99 = 1;
    D_800E0BB1 = 1;
    func_151E7EF8();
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
    if (arg2 != 0 && D_8008FDE8 != 0.0f) {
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
        t = sinf(D_8008FE38 * 3.14159f - 1.570795f) * 0.5f + 0.5f;
        index = 0;
        for (i = 0; i < 23; i++) {
            if (i < D_8008FE34 && (mask & (1 << i))) {
                index++;
            }
        }
        if (index >= count) {
            index = 0;
        }
    }
    if (fade) {
        D_800E0A82 += 0x5C;
        if (D_800E0A82 >= 0x100) {
            D_800E0A82 = 0xFF;
        }
        shade = D_800E0A82;
        if (shade < 0) {
            shade = -shade;
        }
        shade = (alpha * shade) >> 8;
        if (shade >= 0xFE) {
            shade = 0xFF;
        }
        if (D_800E0A82 < 0) {
            shown = D_800E0A84;
        } else {
            shown = D_800E0BE0[D_8008FE34];
        }
    } else {
        D_800E0A82 = 0xFF;
        shade = alpha;
    }
    selected = 0;
    cursor = 0;
    row = 0;
    for (i = 0; i < 23; i++) {
        type = gOptionRecords[cursor + 1];
        if (mask & (1 << i)) {
            value = D_800E0BE0[i];
            if (i == D_8008FE34) {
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
                hud_queue_layout_at_current_position("#", -gOptionRecords[cursor]);
                hud_set_layout_position(x, y + 0x16);
            }
            if (i == D_8008FE34 && D_8008FE38 <= 0.0f) {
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
                    hud_queue_layout_at_current_position("#", value - type);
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
                    if (D_800E0BE0[3] >= 3) {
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
        if (D_800E0BE0[i] < gOptionMinimums[i]) {
            D_800E0BE0[i] = gOptionMinimums[i];
            D_8008FDE0 = 1;
        }
        if (gOptionMaximums[i] < D_800E0BE0[i]) {
            D_800E0BE0[i] = gOptionMaximums[i];
            D_8008FDE0 = 1;
        }
    }
    // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): cursor holds the offset into the
    // option table, then the selected option; the ROM keeps both in $s3 (cleared at 0x151E3880, set from $a1 at
    // 0x151E3CE8). Without it a separate local for the option scores 681, one for the offset 820.
    cursor = D_8008FE34;
    forward = 1;
    if (D_800E0A82 != 0xFF) {
        gMenuState->buttons = 0;
    }
    old = D_800E0BE0[cursor];
    start = cursor;
    if (D_8008FE38 <= 0.0f) {
        // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): i holds the loop index, then
        // the value-changed flag; the ROM clears the loop register $s0 for the flag at 0x151E3D30, although the flag
        // does not live across a call. Without it a separate flag (function or block scope, s32 or s8) scores 1581.
        i = 0;
        if (curved != 0) {
            if (gMenuState->buttons & 1) {
                D_800E0BE0[cursor]++;
                D_8008FDE0 = 1;
                i = 1;
            } else if (gMenuState->buttons & 2) {
                D_800E0BE0[cursor]--;
                D_8008FDE0 = 1;
                i = 1;
            } else if (gMenuState->buttons & 8) {
                D_8008FE3C = 0.075f;
            } else if (gMenuState->buttons & 4) {
                cursor--;
                if (cursor < 0) {
                    cursor += 23;
                }
                forward = 0;
                D_8008FE3C = -0.075f;
                D_8008FE38 = 1.0f;
            }
            if (i && cursor == 2) {
                D_800E0BE0[3] = 2;
            }
        } else {
            if (gMenuState->buttons & 4) {
                D_800E0BE0[cursor]--;
                D_8008FDE0 = 1;
                i = 1;
            } else if (gMenuState->buttons & 8) {
                D_800E0BE0[cursor]++;
                D_8008FDE0 = 1;
                i = 1;
            } else if (gMenuState->buttons & 2) {
                D_8008FE3C = 1.0f;
            } else if (gMenuState->buttons & 1) {
                cursor--;
                if (cursor < 0) {
                    cursor += 23;
                }
                forward = 0;
                D_8008FE38 = 0.0f;
            }
            if (i && cursor == 2) {
                D_800E0BE0[3] = 2;
            }
        }
        if (gMenuState->buttons & 0xF) {
            sound_play_with_pan(0x4FF, 0x4650, 0x40, 0, 0);
        }
        if (D_800E0BE0[cursor] < gOptionMinimums[cursor]) {
            D_800E0BE0[cursor] = gOptionMaximums[cursor];
            D_8008FDE0 = 1;
        }
        if (gOptionMaximums[cursor] < D_800E0BE0[cursor]) {
            D_800E0BE0[cursor] = gOptionMinimums[cursor];
            D_8008FDE0 = 1;
        }
    }
    D_8008FE38 += D_8008FE3C * gFrameTicks;
    if (D_8008FE38 >= 1.0f) {
        cursor++;
        if (cursor >= 23) {
            cursor -= 23;
        }
        D_8008FE3C = 0.0f;
        D_8008FE38 = 0.0f;
    } else if (D_8008FE38 <= 0.0f) {
        D_8008FE3C = 0.0f;
        D_8008FE38 = 0.0f;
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
    if (cursor == start && old != D_800E0BE0[cursor]) {
        D_800E0A82 = -0xFF;
        D_800E0A84 = old;
    }
    D_8008FE34 = cursor;
    if (arg2 != 0) {
        // RULE-EXCEPTION: constant-only start value (maintainer ruling 2026-12-22, MATCH-PENDING): width slides from
        // 100 to 100. The ROM converts an integer zero (0x151E40D0 mtc1 $zero, 0x151E40DC cvt.s.w); without it the
        // literal difference 100 - 100 scores 2465.
        width = 100;
        width = (width + D_8008FDE8 * (100 - width)) * 0.5f;
        top = (D_8008FDE4 * 0x22 + 0x46) + D_8008FDE8 * ((selected - D_8008FDE4) * 0x22);
        width += 20.0f * sinf(D_8008FDE8 * 3.1415f);
        hud_set_primary_rgba(0xFF, 0xFF, 0xFF, alpha);
        hud_queue_layout_at(width + 0x94, top, 1, "#", 0x1A);
        hud_queue_layout_at(0x94 - width, top, 1, "#", 0x1A);
        if (selected != D_8008FDE4) {
            D_8008FDE8 += 0.1f * gFrameTicks;
            if (D_8008FDE8 >= 1.0f) {
                D_8008FDE4 = selected;
                D_8008FDE8 = 0.0f;
            }
        }
    }
}
void func_151E4264(void) {
    if (D_8008FD80 != 0) {
        D_8008FD80 = 0;
        return;
    }
    func_151E530C();
    if ((D_800E0B9A != 0) || (gCutsceneState[0] != 1)) {
        if ((gCutsceneState[0] == 1) && (func_151F2CDC() == 1)) {
            func_151F2D6C(0, 0x2DE0);
        }
        gMenuScreen = 7;
        D_800E0A88 = func_151E2834;
        D_8008FD74 = 8;
    }
}
void cutscene_start(s32, s32, s32, s32, s32);

void func_151E4314(void) {
    const Game20F9A0Selection *entry;
    s8 index;
    s8 choice;

    index = D_800AB68C[gMenuState->rules].unk6;
    if (index >= 0) {
        entry = &D_800AB7A4[index];
        if (D_800E0C00[0] != 0) {
            choice = entry->selected;
        } else {
            choice = entry->alternate;
        }
        cutscene_start(entry->value, choice, 0, 0, 0);
        D_8008FD80 = 1;
        gMenuScreen = 5;
        gPlayerCountWithBots = 1;
        gPlayerCount = 1;
    } else {
        func_151E2834();
    }
}
void func_151E557C(void);



void sound_play_with_pan(s32, s32, s32, s32, s32);
void hud_set_layout_position(s16, s16);
void func_150916B4(s32, s32, s32, s32);
void func_151E4E00(void);



/* func_151E2834 reads these bytes as D_8008FF37[D_8008FD88], counting from 1. */
u8 D_8008FF38[4] = { 0, 2, 3, 4 };

void func_151E43DC(void) {
    s8 choice;
    s32 i;
    s32 y;
    s32 count;
    s8 ready;
    s8 joined;
    s8 cur;
    const Game20F9A0Selection *entry;
    s8 index;
    s32 j;
    static s8 D_8008FF3C = 0;

    if (D_8008FD80 == 1) {
        index = D_800AB68C[gMenuState->rules].unk7;
        entry = &D_800AB7BC[index];
        choice = entry->alternate;
        if (gMenuState->rules == 0) {
            // RULE-EXCEPTION: reuse, count first holds the no-player-joined flag; a separate flag local adds a named home below count and scores 61 (frame still 0x60, 0x151E43DC addiu sp,sp,-96)
            count = 1;
            for (i = 0; i < D_8008FD88; i++) {
                if (gMenuSlotPlayers[i] >= 0 && D_800E0AC0[D_800E0C00[i]] == 1) {
                    count = 0;
                }
            }
            if (count != 0) {
                choice = entry->selected;
            }
        } else if (D_800E0AC0[0] != 1) {
            choice = entry->selected;
        }
        cutscene_start(entry->value, choice, 0, 0, 0);
        D_8008FD80 = 0;
        return;
    }
    if (gMenuState->rules != 11 && gMenuState->rules != 12) {
        func_151E530C();
    }
    if (D_8008FD80 == 2 || D_8008FD80 == 3 || D_8008FD80 == 4) {
        D_8008FDCC += gFrameTicks * 4;
        if (D_8008FDCC >= 0x100) {
            D_8008FDCC = 0xFF;
        }
        D_800E0BDC = 0xFF - D_8008FDCC;
        hud_set_primary_rgba(0xFF, 0xFF, 0, D_8008FDCC);
        hud_queue_layout_at(0x94, 0x14, 0x81, "#", 0x4B);
        hud_queue_layout_at_current_position(" ");
        hud_set_primary_rgba(0xFF, 0xFF, 0xFF, D_8008FDCC);
        hud_set_layout_position(0x94, 0x32);
        if (D_8008FD80 == 4) {
            gCameras->movementMode = 0x80000;
        }
        if (D_800AB68C[gMenuState->rules].team < 0) {
            if (gMenuState->rules == 11 || gMenuState->rules == 12) {
                y = 0x48;
                for (i = 0; i < D_8008FD88; i++) {
                    if (gMenuSlotPlayers[i] >= 0) {
                        // RULE-EXCEPTION: reuse, count holds the player's character here; a separate local scores 876, indexing D_800E0AC0[i] inline 1593
                        count = D_800E0AC0[i];
                        hud_queue_layout_at(0x58, y, 0x81, "       : %s", gMenuTexts[count + 0x5D]);
                        func_150916B4(0x8A, y, D_800E0C18[i], 0x80);
                        func_150916B4(0xBC, y, D_800E0C10[i], 0x80);
                        hud_queue_layout_at(0xA8, y, 0x80, "(");
                        hud_queue_layout_at(0xD6, y, 0x80, ")");
                        y += 0x12;
                    }
                }
            }
        } else {
            count = 0;
            for (i = 0; i < D_8008FD88; i++) {
                if (gMenuSlotPlayers[i] >= 0) {
                    count++;
                }
            }
            joined = 0;
            for (i = 0; i < 4; i++) {
                if (D_800E0AC0[i] == 1) {
                    joined++;
                }
            }
            // RULE-EXCEPTION: once-used copy, the reference makes the comparison an s8 value before testing it (0x151E47C0 slti $t2,$a0,2; xori $t2,$t2,1; sll $t9,$t2,24; sra $t3,$t9,24); testing joined >= 2 directly scores 1425
            ready = joined >= 2;
            if (ready) {
                hud_queue_layout_at(0x94, 0x32, 0x81, "#", 0x58);
            } else if (count == 1) {
                hud_queue_layout_at(0x76, 0x32, 0x81, "#", 0x52);
                // RULE-EXCEPTION: reuse, count holds the text id here; a separate local scores 41
                if (D_800E0AC0[D_800E0C00[0]] == 1) {
                    count = 0x56;
                } else {
                    count = 0x57;
                }
                hud_queue_layout_at(0xB2, 0x32, 0x81, "#", count);
            } else {
                for (i = 0; i < 4; i++) {
                    if (D_800E0AC0[i] == 1) {
                        hud_queue_layout_at(0x71 - (D_800E0BC8[i] == 4 ? -12 : 0), 0x32, 0x81, "#", D_800E0BC8[i] + 0x4C);
                        hud_queue_layout_at((D_800E0BC8[i] == 4 ? 0x15 : 0) + 0xB7, 0x32, 0x81, "#", 0x56);
                        i = 4;
                    }
                }
            }
        }
        cur = D_800BE91A;
        if ((D_8008FF3C >= -30 && cur < -30) || (D_8008FF3C < 31 && cur >= 31)) {
            D_8008FE2C = 1 - D_8008FE2C;
            sound_play_with_pan(0x62D, 0x4650, 0x40, 0, 0);
        }
        D_8008FF3C = cur;
        hud_queue_layout_at(0x53, 0xB4, 1, "#", (D_8008FE2C == 0) + 0x21);
        hud_queue_layout_at(0xD5, 0xB4, 1, "#", (D_8008FE2C == 1) + 0xE);
        hud_queue_layout_at(0x94, 0xB4, 1, "#", 0x1A);
        if ((D_800E0B9A & 0x8000) || gMenuTicks >= 0x961) {
            if (gCutsceneState[0] == 1 && func_151F2CDC() == 1) {
                func_151F2D6C(0, 0x2DE0);
            }
            if (gMenuTicks >= 0x961) {
                D_8008FE2C = 1;
            }
            gMenuScreen = 7;
            if (D_8008FE2C == 0) {
                if (D_8008FD70 != 0) {
                    for (j = D_8008FD70; j < 16 - D_8008FD70; j++) {
                        i = j + D_8008FD70;
                        gMenuSlotPlayers[j] = gMenuSlotPlayers[i];
                        D_800E0C00[j] = D_800E0C00[i];
                    }
                    D_8008FD70 = 0;
                }
                D_800E0A88 = func_151E2834;
            } else {
                gMenuState->setupScreen = 4;
                if (D_8008FD80 == 3) {
                    gMenuScreen = 3;
                } else {
                    D_800E0A88 = func_151E4E00;
                }
            }
            D_8008FD74 = 8;
            D_8008FD80 = 0;
            func_151E557C();
            gPlayerCountWithBots = 1;
            gPlayerCount = 1;
        }
    } else if (D_800E0B9A != 0 || D_800C3C8C == 2) {
        D_8008FDCC = 0;
        D_8008FD80 = 2;
    }
    gMenuState->buttons &= 0xFFDF;
}

/* The camera travel sounds of the two menu layouts (func_151E6C1C) and the four places where a
 * chosen character stands (func_151E7F60). In the ROM they stand after the last string of
 * func_151E43DC, which is the last string of the unit.
 */
const Game20F9A0Sound D_800AB908[6] = { { 40, 41 }, { 38, 39 }, { 38, 39 }, { 38, 39 }, { 38, 39 }, { 38, 39 } };
const Game20F9A0Sound D_800AB920[8] = {
    { 41, 40 },
    { 42, 43 },
    { 42, 43 },
    { 42, 43 },
    { 42, 43 },
    { 42, 43 },
    { 42, 43 },
    { 42, 43 },
};
const Game20F9A0SpawnPosition D_800AB940[4] = {
    { -30, -5, -52, 201, 0 },
    { -9, -5, -52, 192, 0 },
    { 11, -5, -52, 192, 0 },
    { 32, -5, -52, 179, 0 },
};

void func_151E4BD8(void) {
    s16 selection;
    s8 alternate;
    s8 count;
    s32 i;

    D_8008FE2C = 0;
    gPauseRequested = 0;
    D_8008FDA4 = 0;
    gMenuTicks = 0;
    count = 0;
    alternate = D_800AB68C[gMenuState->rules].unk7;
    D_8008FDC0 &= 0xF369;
    if (D_800AB68C[gMenuState->rules].team >= 0) {
        for (i = 0; i < 4; i++) {
            if (D_800E0AC0[i] == 1) count++;
        }
        count = count >= 2;
    }
    if (alternate < 0 || count != 0) {
        if (alternate == -2 && D_800E0A86 == 0) {
            gMenuScreen = 6;
            D_8008FD80 = 2;
            D_8008FDC0 = 0;
            return;
        }
        selection = 0x1D;
        if (count == 0) {
            gMenuScreen = 3;
        } else {
            gMenuScreen = 6;
            D_8008FD80 = 4;
        }
    } else {
        selection = D_800AB7BC[alternate].value;
        gMenuScreen = 6;
        D_8008FD80 = 1;
    }
    D_800D2E40 = 0;
    level_request_change(6, selection, 0, 0, 1);
    func_151E557C();
    gPlayerCountWithBots = 1;
    gPlayerCount = 1;
}

void func_151E4DC4(void) {
    gMenuScreen = 0xA;
}

void menu_update_game_over(void) {
    if (D_800E0B9A & 0x8020) {
        gMenuScreen = 4;
    }
}
void func_151E557C(void);
void level_request_change(s32, s32, s32, s32, s32);

void func_151E4E00(void) {
    D_8008FDCC = 0;
    func_151E557C();
    gMenuScreen = 3;
    D_8008FDA4 = 0;
    D_8008FD80 = 0;
    D_800D2E40 = 0;
    level_request_change(6, LEVEL_FRONTEND, 0, 0, 1);
}
void func_151E55A8(void);

void func_151E4E64(void) {
    func_151E530C();
    func_151E55A8();
    if (gMenuTicks >= 0x4B1) {
        D_800E0B9A |= 0x8000;
    }
    if (D_800E0B9A != 0) {
        gMenuScreen = 7;
        D_800E0A88 = func_151E4E00;
        D_8008FD74 = 8;
    }
}

void func_151E4EE8(void) {
    s32 alpha;

    D_8008FDD0 = 1.0f - (f32)(u32)D_800E0B96 / 255.0f;
    if (D_8008FD74 == 0xFF) {
        if (gWipeLevels[0] > 0.87f) {
            D_800E0B96 += gFrameTicks;
            if (D_800E0B96 < 0x55) {
                gWipeSpeeds[0] = 0.000001f;
            } else {
                gWipeSpeeds[0] = 0.011111111f;
            }
        }
        if (gWipeLevels[0] < 1.0f) {
            return;
        }
        if (D_800E0B96 < 0x6E) {
            return;
        }
    } else if (D_800E0B96 != 0xFF) {
        alpha = D_800E0B96 + gFrameTicks * D_8008FD74;
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
        D_800E0B96 = alpha;
        return;
    }
    D_800E0B96 = 0xFF;
    D_8008FD74 = 8;
    D_8008FDD0 = 1.0f;
    D_800E0A88();
}

void func_151E5034(void) {
    gMenuState->turn = 0.0f;
    gMenuState->turnSpeed = 0.0f;
    gMenuState->stop = 0;
    gMenuState->buttons = 0;
    gMenuState->mode = 0;
    gMenuState->setupScreen = 0;
    gMenuState->cursor = 0;
    gMenuState->unk_43 = 0;
    gMenuState->unk_44 = 0;
    gMenuState->sway = 0.0f;
    gMenuState->route = 0;
    gMenuState->swayDir[0] = 0.0f;
    gMenuState->swayDir[1] = 0.0f;
    gMenuState->swayDir[2] = 0.0f;
    gMenuState->travelSpeed = 0.0f;
    gMenuState->travel = 0.0f;
}
void task_reset_all(void);
void func_151E6BFC(void);

void func_151E50C8(void) {
    s32 i;

    i = 0;
    while (i < 23) {
        D_800E0BE0[i] = gOptionDefaults[i];
        i++;
    }
    gMenuTicks = 0;
    func_151E6BFC();
    if (gMenuState == 0) {
        gMenuState = &D_800E0AF0;
        func_151E5034();
        if (gMenuState->mode == 1) {
            gMenuState->page = D_800AB570[gMenuState->page];
        }
    }
    task_reset_all();
    gMenuScreen = 0xB;
    D_800D2E40 = 0;
    level_request_change(6, LEVEL_GENERIC_CUTSCENES, 0, 0, 1);
    D_800E0B95 = gMenuScreen;
}
void hud_set_layout_flags(u8);
void menu_load_text(s32);

void menu_update(void) {
    u8 sp1F;

    sp1F = gMenuScreen;
    gLastActivity = 0x08000000;
    D_800E0BDC = 0xFF;
    hud_set_layout_flags(0x81);
    D_800E0B9A = D_800BE930[0];
    if (D_8008FE28 != 0) {
        D_8008FE28 -= 1;
        D_800E0B9A = 0;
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
            D_800E0B95 = sp1F;
            gMenuTicks = 0;
        }
    }
    gLastActivity = 0;
}

void func_151E530C(void) {
    f32 travel;
    s32 var_v1;

    if ((u8) gMenuScreen != 2) {
        if (D_800E0B96 != 0) {
            var_v1 = D_800E0B96 - (gFrameTicks * D_8008FD74);
            if (var_v1 < 0) {
                var_v1 = 0;
            }
            D_800E0B96 = (u8) var_v1;
        }
        if ((gMenuState != 0) && (gMenuState->stop == 0) && (gMenuState->travelSpeed > 0.0f)) {
            travel = gMenuState->travel;
            if (travel > 0.5f) {
                var_v1 = (s32) ((travel - 0.5f) * 524.0f);
                if (var_v1 >= 0x100) {
                    var_v1 = 0xFF;
                }
                D_800E0B96 = (u8) var_v1;
            }
        }
    }
}
void func_151DDBA0(void);
void func_151E4BD8(void);

void func_151E53E8(s32 arg0) {
    s32 i;

    gMenuTicks = 0;
    D_8008FE2C = 0;
    gPlayerAppearances[0] = 0;
    if (gMultiplayer != 0) {
        gMenuScreen = 7;
        D_8008FD74 = 8;
        if (D_800AB68C[gMenuState->rules].unk7 != -1) {
            gMenuState->setupScreen = 4;
            D_800E0A88 = func_151E4BD8;
        } else {
            gMenuState->setupScreen = 3;
            D_800E0A88 = func_151DDBA0;
        }
        for (i = 0; i < gPlayerCount; i++) {
            gMenuState->players[i].attackCount = gActors[i].extension->attackCount;
        }
        D_8008FDC0 &= 0xE35F;
        D_800E0A86 = arg0;
        if (D_800AB68C[gMenuState->rules].unk7 == -2) {
            if (arg0 == 0) {
                func_151E4BD8();
                return;
            }
            D_800E0A88 = func_151DDBA0;
            gMenuState->setupScreen = 3;
        }
    } else {
        gMenuScreen = 4;
    }
}

void func_151E557C(void) {
    gPlayerPads[0] = 0;
    gPlayerPads[1] = 1;
    gPlayerPads[2] = 2;
    gPlayerPads[3] = 3;
}

void func_151E55A8(void) {
    s32 value;
    s32 step;

    if (D_800E0B98 == 0) {
        step = gFrameTicks * 8;
    } else {
        step = -gFrameTicks * 8;
    }
    value = D_800E0B97;
    value += step;
    if (value >= 0x100) {
        value = 0x1FE - value;
        D_800E0B98 ^= 1;
    } else if (value < 0) {
        value = -value;
        D_800E0B98 ^= 1;
    }
    D_800E0B97 = (u8)value;
}

void func_151E562C(void) {
    if (D_800E0A8C != 0) {
        D_800E0A8C = 0;
    }
}

s8 func_151E564C(void) {
    return D_8008FDC8;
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


s32 func_151E565C(void) {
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
    if (D_800E0C20 != 0) {
        return 1;
    }
    if (D_800E0BE0[3] >= 3 && gMatchTicksLeft <= 0) {
        D_800E0AAA = -1;
        result = 1;
    }
    if (D_8008FDC8 != 0) {
        best = -1;
        for (i = 0; i < gPlayerCountWithBots; i++) {
            if (D_800E0BE0[6] != 0 && gMenuState->scores[i] >= D_800E0BE0[6]) {
                result = 1;
                best = D_800E0BE0[6];
            }
            if ((D_800D18A0 & (1 << i)) && D_800E0AB0[i] == -1) {
                D_800E0AB0[i] = D_800E0AA9--;
            }
        }
        if (D_800BE618 - D_8008FD70 < 2 || D_8008FD94 - D_8008FD70 <= 0) {
            result = 1;
        }
        D_800E0AAA = -1;
        if (D_8008FDC0 & 0x80) {
            for (i = 0; i < gPlayerCount; i++) {
                if (D_800E0AB0[i] != -1) {
                    D_800E0AC0[i] = D_800E0AB0[i];
                } else if (gRaceEntries[i].place == 0x7F) {
                    D_800E0AC0[i] = gRaceEntries[i].rank;
                } else {
                    D_800E0AC0[i] = gRaceEntries[i].place;
                }
            }
        } else {
            for (i = 0; i < gPlayerCount; i++) {
                if (gPlayerAppearances[i] != 10) {
                    if (D_800E0AB0[i] != -1) {
                        D_800E0AC0[i] = D_800E0AB0[i];
                    } else {
                        D_800E0AC0[i] = 1;
                        score = gMenuState->scores[i];
                        if (score >= best) {
                            score += 1000;
                        }
                        score -= D_800E0AD0[i];
                        for (j = 0; j < gPlayerCountWithBots; j++) {
                            if (j != i && D_800E0AB0[j] == -1 && gPlayerAppearances[j] != 10) {
                                other = gMenuState->scores[j];
                                if (other >= best) {
                                    other += 1000;
                                }
                                other -= D_800E0AD0[j];
                                if (score < other) {
                                    D_800E0AC0[i]++;
                                } else if (score == other) {
                                    if (((Game20F9A0ActorState *)gActors[j].extension)->unk_1AA < ((Game20F9A0ActorState *)gActors[i].extension)->unk_1AA) {
                                        D_800E0AC0[i]++;
                                    } else if (((Game20F9A0ActorState *)gActors[i].extension)->unk_1AA == ((Game20F9A0ActorState *)gActors[j].extension)->unk_1AA && j < i && gViewLastIndex < j) {
                                        D_800E0AC0[i]++;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        D_800E0C20 = result;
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
            threshold = D_800E0BE0[4];
            break;
        case 2:
        case 8:
        case 10:
            threshold = D_800E0BE0[0x12];
            break;
        case 9:
            if (D_800E0BE0[3] < 3) {
                category = 4;
            } else {
                category = 0;
            }
            break;
        default:
            break;
    }
    if (threshold > 0) {
        for (i = 0; i < D_800E0BB0; i++) {
            // RULE-EXCEPTION: variable reuse (ruling of 2026-12-25): j holds the loop index then the team
            // total; the ROM loads the total into $t0 (0x151E5BF4 lw $t0,0($v0)), the register of j. $t0 is caller-saved, so the
            // ROM does not show which local was shared; a separate local grows the 0xC0 frame to 0xC8 (2148), and scores 2035 without k.
            j = totals[i + category];
            if (j >= threshold) {
                result = 1;
                D_800E0AAA = i;
            }
        }
    }
    hud_set_layout_position(0x14, 0x14);
    for (i = 0; i < D_800E0BB0; i++) {
        if (D_800E0AB0[i] != -1) {
            D_800E0AC0[i] = D_800E0AB0[i];
        } else {
            D_800E0AC0[i] = 1;
            for (j = 0; j < D_800E0BB0; j++) {
                if (j != i && D_800E0AB0[j] == -1) {
                    if (totals[i + category] < totals[j + category]) {
                        D_800E0AC0[i]++;
                    } else if (totals[i + category] == totals[j + category]) {
                        if (totals[i + tiebreak] < totals[j + tiebreak]) {
                            D_800E0AC0[i]++;
                        } else if (totals[i + tiebreak] == totals[j + tiebreak] && totals[j + 12] < totals[i + 12]) {
                            D_800E0AC0[i]++;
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
            if (!(D_800D18A0 & (1 << i))) {
                mask |= 1 << team;
            }
        }
    }
    ready = 0;
    for (k = 0; k < 4; k++) {
        if (mask & (1 << k)) {
            j++;
            if (D_800E0AA8 & (1 << k)) {
                ready++;
            }
        } else if (D_800E0AB0[k] == -1) {
            D_800E0AB0[k] = D_800E0AA9--;
        }
    }
    if (ready == 0 || j < 2) {
        result = 1;
        D_800E0AAA = -1;
    }
    D_800E0C20 = result;
    return result;
}

s32 func_151E5F64(s32 arg0) {
    s8 var_v1;

    if ((gMultiplayer != 0) || (gMenuScreen != 0)) {
        var_v1 = D_800E0C00[(s32)arg0];
        if (var_v1 < 0) {
            var_v1 = 0;
        }
        return var_v1;
    }
    return arg0;
}

s8 player_get_count(void) {
    if (D_800E0BE0[11] != 0) {
        if (gPlayerCountWithBots >= 5) {
            return gPlayerCount;
        }
        return gPlayerCountWithBots;
    }
    return gPlayerCount;
}

s32 sound_pick_variant(s32, s32);
void func_10010558(u16, void *, s32, s32, s32, s32);
void func_10010630(u16, void *, s32, s32, s32);

void func_151E5FF4(Actor *arg0, Actor *arg1, s32 arg2) {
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
        D_800E0BB8[victim] = index | 0x80;
        if (index < gPlayerCount) {
            if (D_800E0C00[index] != D_800E0C00[victim]) {
                gMenuState->players[index].hits++;
                if (arg2 == 0x2E) {
                    gMenuState->players[index].unk_04++;
                }
            }
            if (arg1->health <= 0 && D_800E0C00[index] == D_800E0C00[victim] && arg2 != 0x2D) {
                gMenuState->players[index].teamKills++;
            }
        }
        if (arg1->health <= 0) {
            if (gMenuState->scores[index] < 9999 && D_800E0C00[index] != D_800E0C00[victim]) {
                gMenuState->scores[index]++;
                if (D_8008FDBC & 0x200) {
                    player_set_stat(D_800E0C00[index] != 0, 10, 1);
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
                    func_10010630(0x510, arg1, 25000, 300, 400);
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
                        func_10010558(sound, source, 0x6D60, 0x320, 0xBB8, 0);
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
                        func_10010558(sound, source, 0x7D00, 0x258, 0x7D0, delay);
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
                        func_10010558(sound, source, 0x7D00, 0x258, 0x7D0, delay);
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
                        func_10010558(sound, source, 0x6D60, 0x320, 0xBB8, delay);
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

    if (D_800E0BE0[10] != D_800BEAAB) {
        D_800BEAAB = D_800E0BE0[10];
        D_800E0BD3 = 0;
    }
    if (kind == D_800E0BD3) {
        return;
    }
    if (D_800E0BD4 != NULL) {
        memory_free((s32)D_800E0BD4);
        D_800E0BD4 = NULL;
        if (D_8008FDD8 != NULL) {
            memory_free((s32)D_8008FDD8);
            memory_free((s32)D_800E0B88);
            memory_free((s32)gMenuTexts);
            D_8008FDD8 = NULL;
        }
    }
    D_800E0BD3 = kind;
    if (D_800E0BD3 != 0) {
        D_800E0BD4 = (u8 *)asset_load(&length, 3, 0x1C, D_800BEAAB, kind - 1);
        cursor = D_800E0BD4;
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
        cursor = D_800E0BD4;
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
            D_8008FDD8 = (u8 *)asset_load(&length, 3, 0x1C, D_800BEAAB, 2);
            D_800E0B88 = memory_alloc(0x140, 1, 0, 0);
            cursor = D_8008FDD8;
            for (i = 0; i < 0x50; i++) {
                D_800E0B88[i] = cursor;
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

void func_151E6BFC(void) {
    D_800E0BD3 = 0;
    D_800E0BD4 = 0;
    D_8008FDD8 = 0;
}
u8 D_8008FF40[6] = { 1, 2, 3, 4, 5, 6 };
f32 D_8008FF48[6] = { 0.0085f, 0.05f, 0.03f, 0.03f, 0.03f, 0.03f };
f32 D_8008FF60[6] = { 0.0f, 0.0f, 0.47000003f, 0.5f, 0.5f, 0.5f };
s8 D_8008FF78[6] = { 30, 0, 45, 40, 45, 45 };
s8 D_8008FF80[6] = { 30, 100, 80, 60, 60, 60 };
u8 D_8008FF88[8] = { 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18 };
f32 D_8008FF90[8] = { 0.012f, 0.05f, 0.05f, 0.05f, 0.05f, 0.05f, 0.05f, 0.05f };
u8 D_8008FFB0[2][6] = { { 0x01, 0xFF, 0x04, 0x06, 0x08, 0x03 }, { 0xFF, 0xFF, 0xFF, 0xFF, 0x09, 0x05 } };

typedef struct Game20F9A0Lamp {
    u8 unk_00[0x6E];
    u8 visible;
    u8 unk_6F[0x11];
    s32 lit;
} Game20F9A0Lamp;

void music_change(s32, s32, s32);
f32 sinf(f32);
f32 math_catmull_rom(f32 *, s32, f32);
s32 path_node_get_position(s32, f32 *, f32 *, f32 *);
s32 path_node_find_index_by_id(s32);

void func_151E6C1C(s32 arg0) {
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
    const Game20F9A0Sound *sounds;
    PathNode *node;
    PathNode *cur;
    Game20F9A0Lamp *lamp;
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

    camera = &gCameras[arg0];
    if (gMenuState->mode == 0) {
        home = 0;
        count = 6;
        stops = D_8008FF40;
        speeds = D_8008FF48;
        sounds = D_800AB908;
    } else {
        home = 0x10;
        count = 8;
        stops = D_8008FF88;
        speeds = D_8008FF90;
        sounds = D_800AB920;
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
            music_change(sounds[gMenuState->stop].stop, D_800E0A97, 0);
            D_800E0A97 = sounds[gMenuState->stop].stop;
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
            if (gMenuState->page == 0 && gMenuState->mode == 1 && gMenuState->unk_44 != 0) {
                gMenuState->unk_43 = 1;
                gMenuState->unk_44 = 0;
            }
        }
    } else if (gMenuState->buttons & 0x10) {
        gMenuState->travelSpeed = speeds[gMenuState->stop];
        music_change(sounds[gMenuState->stop].start, D_800E0A97, 0);
        D_800E0A97 = sounds[gMenuState->stop].start;
    } else {
        if (gMenuState->buttons & 4) {
            gMenuState->stop--;
            gMenuState->turn = 1.0f;
            gMenuState->turnSpeed = -0.05f;
            if (gMenuState->stop < 0) {
                gMenuState->stop += count;
            }
        }
        if ((gMenuState->buttons & 8) || gMenuState->unk_43 != 0) {
            gMenuState->turnSpeed = 0.05f;
        }
        gMenuState->unk_43 = 0;
        if (gMenuState->stop < 0) {
            gMenuState->stop += count;
        }
        if (gMenuState->stop >= count) {
            gMenuState->stop -= count;
        }
    }
    travel = gMenuState->travel;
    if (gMenuState->mode == 0) {
        travel *= 1.0f - D_8008FF60[gMenuState->page] * D_8008FDD0;
    } else if (gMenuState->page != 0) {
        travel *= 0.6f;
    }
    phase = sinf(gMenuState->turn * 3.14159f - 1.570795f) * 0.5f + 0.5f;
    spline = sinf(travel * 3.14159f - 1.570795f) * 0.5f + 0.5f;
    if (gMenuState->mode == 0) {
        for (j = 0; j < 2; j++) {
            u8 id;

            id = D_8008FFB0[j][gMenuState->page];
            if (id != 0xFF) {
                lamp = placed_object_find_by_id(id);
                if (lamp != NULL) {
                    if (gMenuState->travelSpeed > 0.0f || D_8008FDD0 < 1.0f) {
                        if (D_8008FF78[gMenuState->page] < (s32)(travel * 100.0f)) {
                            lamp->lit = 1;
                        }
                    } else if (gMenuState->travelSpeed < 0.0f && D_8008FF80[gMenuState->page] >= (s32)(travel * 100.0f)) {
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
            music_change(sounds[gMenuState->stop].start, D_800E0A97, 0);
            D_800E0A97 = sounds[gMenuState->stop].start;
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
            gMenuState->travelSpeed = -D_8008FF90[0];
        } else {
            gMenuState->travelSpeed = -D_8008FF48[0];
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
        gMenuState->page = D_800AB570[gMenuState->page];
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
        Game20F9A0Lamp *camLamp = placed_object_find_by_id(0xF8);
        Game20F9A0Lamp *left;
        Game20F9A0Lamp *right;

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

void func_151E7DC0(void) {
    s32 index;
    u8 id;
    PlacedObject *resource;

    if ((gMenuState->travel < 0.8f) && (gMenuState->mode == 0)) {
        return;
    }
    for (index = 0; index < 2; index++) {
        if (gMenuState->mode == 0) {
            id = D_8008FFB0[index][gMenuState->page];
        } else {
            id = D_8008FFB0[index][0];
        }
        resource = placed_object_find_by_id(id);
        if (resource != 0) {
            resource->unk_80.w = 2;
        }
    }
}
void func_10017870(s32);

void sound_apply_output_option(void) {
    if (D_800E0BE0[9] == 2) {
        func_10017870(1);
        return;
    }
    if (D_800E0BE0[9] == 0) {
        func_10017870(2);
        return;
    }
    func_10017870(4);
}
void menu_update_in_play(void);
void func_151DE7D4(void);

void func_151E7EF8(void) {
    u32 cursor;
    u32 checksum;
    u32 end;

    sound_apply_output_option();
    cursor = (u32)menu_update_in_play;
    end = (u32)func_151DE7D4;
    checksum = 0;
    if (cursor < end) {
        do {
            checksum += *(u32 *)cursor;
            cursor += 4;
        } while (cursor < end);
    }
    if (checksum != 0xBFC924E3U) {
        *(s32 *)(u32)D_10003330 = 0;
    }
}
void actor_remove(u8 *, s32);
s32 spawn_find_index_by_id(u8);
void *memory_alloc(s32, s32, s32, s32);
void bzero(void *, u32);
s32 actor_spawn(SpawnRecord *, s32, s32, s32, s32);
void func_15083384(void *, s32);
void actor_play_animation(void *, u16, f32, f32, f32, f32, s32);

void func_151E7F60(s32 arg0, s32 arg1) {
    s32 objectId;
    s32 descriptorId;
    SpawnRecord *descriptor;
    const Game20F9A0SpawnPosition *position;
    s32 model;
    s32 positionId;
    Actor *actor;

    if (D_800E0BA0[arg0] != NULL) {
        actor_remove((u8 *)D_800E0BA0[arg0], 1);
    }
    descriptorId = spawn_find_index_by_id(arg0 + 0x10);
    descriptor = &gSpawnRecords[descriptorId];
    model = D_800AB57C[arg1].model;
    positionId = arg0;
    if (gMenuState->page == 7) {
        positionId = arg0 + 1;
    }
    descriptor->kind = model;
    position = &D_800AB940[positionId];
    descriptor->x = position->x;
    descriptor->y = position->y;
    descriptor->y += D_800AB57C[arg1].yOffset;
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
        D_800E0BA0[arg0] = actor;
        actor->drawType = 7;
        actor->unk2F8 |= 3;
        actor->y_scale = D_800AB57C[arg1].scale;
        actor->xz_scale = D_800AB57C[arg1].scale;
        if (actor->id == 0 || actor->id == 0x80) {
            actor->extension = memory_alloc(0x1C0, 1, 0, 0);
            bzero(actor->extension, 0x1C0);
        }
        if (model == 0x3B) {
            actor->textureIndex[0] = arg0 + 1;
        }
        func_15083384(actor, D_800AB57C[arg1].appearance);
        actor_play_animation(actor, 0xF, 1.0f, 0.0f, 0.0f, 0.0f, 0);
    }
}

void func_151E81EC(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800E0BA0[i] = NULL;
    }
    D_8008FD84 = 0;
}
s32 func_1517EFDC(void);                                /* extern */

void credits_start(void) {
    if ((u8) gMenuScreen != 8) {
        if (func_1517EFDC() == 0) {
            gMenuTicks = 0;
        }
        if (gMenuTicks >= 0xA1) {
            D_8008FDCC = 0;
            gMenuScreen = 8;
            gPlayerCountWithBots = 1;
            gPlayerCount = 1;
            D_8008FDA4 = 0;
            D_800E0A80 = -2;
            gMenuTicks = 0;
            D_800D2E43 = 1;
        }
    }
}
void level_request_change(s32, s32, s32, s32, s32);

void func_151E82B8(void) {
    func_151E530C();
    if ((D_800E0A80 == -1) && (gMenuTicks >= 0x79)) {
        gMenuScreen = 9;
        gMenuTicks = 0;
        D_8008FDCC = 0xFF;
        D_800E0A80 = 0;
        level_request_change(6, LEVEL_FRONTEND, 0, 0, 1);
        return;
    }
    if (D_800E0A80 == -2) {
        D_800E0A80 = 0;
    }
    if ((gMenuTicks >= 0x1BE) && (D_800E0A80 >= 0)) {
        if (gMenuTexts[D_800E0A80][0] != 0x2A) {
            do {
                D_800E0A80 += 1;
            } while (gMenuTexts[D_800E0A80][0] != 0x2A);
        }
        D_800E0A80 += 1;
        if (gMenuTexts[D_800E0A80][0] == 0x3D) {
            D_800E0A80 = -1;
        }
        gMenuTicks = 0;
    }
}
/* Call context: level_request_change: unique active declaration in the allowed source */
/* Call context: cutscene_start: unique active project prototype */
/* Call context: func_151E5034: unique active declaration in the allowed source */
/* Call context: func_151E530C: unique active declaration in the allowed source */
void cutscene_start(s32, s32, s32, s32, s32);

void func_151E83E8(void) {
    if (D_800E0A80 == 0) {
        D_800E0A80 = -1;
        cutscene_start(LEVEL_FRONTEND, 6, 0, 0U, 0);
    }
    func_151E530C();
    if (func_1517EFDC() == 0) {
        gMenuTicks = 0;
    }
    if (gMenuTicks >= 0x65) {
        func_151E5034();
        D_8008FDA4 = 0;
        gMenuScreen = 1;
        gMenuTicks = 0;
        D_800D2E40 = 0;
        level_request_change(6, LEVEL_WFRONTEND_TABLE, 0, 0, 1);
    }
}
