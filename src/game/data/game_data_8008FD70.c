#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x8008FD70-0x8008FEF0 (384 bytes).
 * Original file unknown. These are the variables and tables of the multiplayer and options menu that stand
 * between the placed .data of game_2062D0, which ends at 0x8008FD70, and that of game_20B0D0, which the
 * one-end rule starts at 0x8008FEF0, the 16-byte address at or below that unit's first function static.
 * 0x8008FD70-0x8008FDE0 holds 28 variables, each alone on a 4-byte address; game_20B0D0 reads or writes all
 * of them and is the only unit to use 16 of them, among them the first. 0x8008FDE0-0x8008FEF0 holds three
 * more variables, the mode callback table gMenuUpdateCallbacks, two scale factors, eight variables, eight tables and
 * one last variable; game_20B0D0 uses all of these but the two scale factors gHudScaleX and gHudScaleY,
 * which it never reads (their readers are game_70200, game_BC510 and game_215960).
 * Candidates: game_20B0D0, if the mode callback table at 0x8008FDEC, twelve of its own functions, is defined
 * in its object (only this unit reads that table): then the bytes from the table to 0x8008FEF0 are its
 * .data, with what lies before the table from some 16-byte address on. game_20AE20, which reads the three
 * option tables, or game_20B050, which stores to gPlayerCountWithBots, gPlayerCount and gTitleLoadStep; both link directly
 * before game_20B0D0, and either could hold a part that ends on a 16-byte address. Or an object that holds
 * only data. Objects start on 16-byte addresses at every one from 0x8008FD70 to 0x8008FDE0 and at 0x8008FE20,
 * 0x8008FE30, 0x8008FE40 and 0x8008FEF0, so an object boundary at any of these is not excluded, and nothing
 * shows at which variable game_20B0D0's object starts. The other readers link outside the neighbours and
 * cannot own any of it.
 * Read by: game_20B0D0 (everything but gHudScaleX and gHudScaleY) and game_20B050 (gPlayerCountWithBots, gPlayerCount,
 * gTitleLoadStep). Twelve of the first 28 variables have a reader besides game_20B0D0; apart from game_20B050
 * these are game_215960 and 37 units that link before game_20B050:
 *   gMatchFirstAppearance: game_215960.  gCutsceneFrontendSkipRequest: game_49D30.  gTitleLoadStep: game_20B050.
 *   gPlayerCountWithBots (29 units): game_3BA70, game_43820, game_43D00, game_71820, game_77BE0, game_80B80, game_83300,
 *     game_981E0, game_A9820, game_A9D90, game_AC030, game_AEB40, game_B2220, game_B4080, game_BC510, game_C4DC0,
 *     game_CCD00, game_FBBF0, game_100810, game_1028F0, game_11A680, game_144C70, game_147470, game_1483E0,
 *     game_14EE80, game_1E73B0, game_1ED0F0, game_20B050, game_215960.
 *   gPlayerCount (14 units): game_2DF70, game_43D00, game_48FD0, game_70200, game_7FC10, game_B4080, game_BC510,
 *     game_C4DC0, game_CCD00, game_CD860, game_1C1150, game_1E73B0, game_20B050, game_215960.
 *   gPlayersAlive: game_A9D90, game_B4080.  gSaveSlotPlaying: game_A9D90, game_C8950, game_1E30A0, game_215960.
 *   gMatchFlags: game_77BE0, game_80B80, game_A9D90, game_B2220, game_B4080, game_BC510, game_C4DC0, game_CB3D0,
 *     game_CCD00, game_215960.  gMatchHudFlags, gHudFade: game_BC510, game_215960.  gMatchFreeForAll: game_215960.
 *   gMenuState: game_B2220, game_B4080, game_BC510, game_215960.
 * From 0x8008FDE0 on, besides game_20B0D0: gMenuMarkerMove, gMenuChoice and gJoinedPlayerCount: game_215960.
 *   gHudScaleX: game_70200, game_BC510, game_215960.  gHudScaleY: game_70200, game_215960.
 *   gOptionsLoaded: game_33990.  gMenuSlotPlayers: game_AEB40, game_215960.
 *   gOptionDefaults, gOptionMinimums, gOptionMaximums: game_20AE20.
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

void menu_update_in_play(void);
void menu_update_boot_logos(void);
void menu_update_title_intro(void);
void menu_update_demo(void);
void menu_update_title(void);
void menu_update_match_intro(void);
void menu_update_results(void);
void menu_update_game_over(void);
void menu_update_end_picture(void);
void menu_update_fade_out(void);
void menu_update_credits(void);
void menu_update_credits_end(void);

/* The width of each variable is that of its loads and stores; the bytes after a one- or two-byte variable are
 * alignment. gMatchRestart, gBotCount and gTeamSizeShift are only stored or have their address taken. */
s8 gMatchPartnerCount = 0;
u8 gMenuFadeSpeed = 8;
s32 gMatchTicksLeft = 1000;
s8 gMatchFirstAppearance = 0;
u8 gMenuStep = 0;
s8 gCutsceneFrontendSkipRequest = 0;
s8 gMatchSlotCount = 1;
/* The number of players, which 30 units read (game_20B0D0 and the 29 the header names). */
s8 gPlayerCountWithBots = 1;
s8 gPlayerCount = 1;
s8 gPlayersAlive = 1;
s8 gPauseConfirmYes = 0;
s8 gMatchRestart = 0;
s8 gBotCount = 0;
u8 gTitleLoadStep = 0;
s8 gSaveSlotPlaying = -1;
s16 gChapterTaskOverride = 0;
s8 gSubChapterCursor = 0;
u8 gChapterOverrideMode = 0;
u8 gPauseSingleChoice = 0;
u16 gMatchFlags = 0;
u16 gMatchHudFlags = 0;
s8 gTeamSizeShift = 0;
s8 gMatchFreeForAll = 0;
s16 gHudFade = 0;
f32 gMenuInverseFade = 1.0f;
/* The menu state. */
MenuState *gMenuState = NULL;
u8 *gChapterTextData = NULL;
s8 gMenuStickXBlockMask = 0;

/* 0x8008FDE0-0x8008FEF0: menu state that game_20B0D0 and other units read (the header names them). */
s8 gOptionsChanged = 0;
s8 gMenuMarkerLine = 0;
f32 gMenuMarkerMove = 0.0f;
/* The mode callbacks: menu_update of game_20B0D0 calls gMenuUpdateCallbacks[mode], and no other code reads the table. All
 * twelve functions are game_20B0D0's. Twelve entries are what fits before gHudScaleX; the reader does not bound the
 * mode. */
void (*gMenuUpdateCallbacks[12])(void) = {
    menu_update_in_play, menu_update_title_intro, menu_update_demo, menu_update_title,
    menu_update_end_picture, menu_update_match_intro, menu_update_results, menu_update_fade_out,
    menu_update_credits, menu_update_credits_end, menu_update_game_over, menu_update_boot_logos,
};
/* Two scale factors that only game_70200, game_BC510 and game_215960 read; game_20B0D0 reads neither. */
f32 gHudScaleX = 1.0f;
f32 gHudScaleY = 1.0f;
s32 gMenuIdleTicks = 0;
s8 gMenuIgnoreFrames = 0;
s8 gMenuChoice = 0;
s8 gOptionsLoaded = 0;
u8 gOptionCursor = 0;
f32 gOptionCursorMove = 0.0f;
f32 gOptionCursorMoveSpeed = 0.0f;
s8 gJoinedPlayerCount = 1;
/* The 16 player slots: -1 free, -2 reserved. */
s8 gMenuSlotPlayers[16] = { 0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };
/* The default, the lowest and the highest value of each of the 23 options; game_20AE20 reads all three. */
s8 gOptionDefaults[23] = { 0, 0, 3, 10, 3, 0, 0, 5, 0, 0, 0, 0, 0, 5, 0, 0, 2, 1, 20, 0, 1, 0, 1 };
s8 gOptionMinimums[23] = { 0, 0, 1, 2, 1, 0, 0, 1, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0 };
s8 gOptionMaximums[23] = { 2, 1, 5, 10, 5, 4, 10, 20, 1, 2, 4, 1, 2, 20, 1, 1, 4, 1, 40, 1, 1, 0, 1 };
/* The number of rule sets on each menu page; eight entries are what fits before gMatchCharacterMasks. */
s8 gMenuPageRuleCounts[8] = { 1, 1, 1, 5, 1, 2, 2, 0 };
/* Per team (index -(team + 1) of a rule record at gMatchRules, which reaches 7): a mask, a row of four bytes
 * and one more byte. The eight rows of each are what fits; no record has the team of row 6. */
s32 gMatchCharacterMasks[8] = { 0x815, 0x815, 0x815, 0x831, 0x5C0, 0x4380, 0x23800, 0 };
s8 gMatchDefaultCharacters[8 * 4] = {
    0, 2, 11, 4, 0, 2, 11, 4, 0, 2, 11, 4, 4, 5, 0, 11,
    6, 7, 8, 10, 7, 8, 9, 14, 13, 12, 11, 11, 0, 0, 0, 0,
};
s8 gBotLimitRows[8] = { 0, 0, 0, 0, 0, 1, 0, 1 };
s8 gPauseCooldown = 0;
