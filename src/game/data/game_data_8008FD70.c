#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x8008FD70-0x8008FEF0 (384 bytes).
 * Original file unknown. These are the variables and tables of the multiplayer and options menu that stand
 * between the placed .data of liquid_effects, which ends at 0x8008FD70, and that of menu_and_match_flow, which the
 * one-end rule starts at 0x8008FEF0, the 16-byte address at or below that unit's first function static.
 * 0x8008FD70-0x8008FDE0 holds 28 variables, each alone on a 4-byte address; menu_and_match_flow reads or writes all
 * of them and is the only unit to use 16 of them, among them the first. 0x8008FDE0-0x8008FEF0 holds three
 * more variables, the mode callback table gMenuUpdateCallbacks, two scale factors, eight variables, eight tables and
 * one last variable; menu_and_match_flow uses all of these but the two scale factors gHudScaleX and gHudScaleY,
 * which it never reads (their readers are hud_layouts_and_ring_buffer, hud_gauges_timer_and_radar and menu_and_hud_draw).
 * Candidates: menu_and_match_flow, if the mode callback table at 0x8008FDEC, twelve of its own functions, is defined
 * in its object (only this unit reads that table): then the bytes from the table to 0x8008FEF0 are its
 * .data, with what lies before the table from some 16-byte address on. options_and_menu_dma, which reads the three
 * option tables, or quit_to_title, which stores to gPlayerCountWithBots, gPlayerCount and gTitleLoadStep; both link directly
 * before menu_and_match_flow, and either could hold a part that ends on a 16-byte address. Or an object that holds
 * only data. Objects start on 16-byte addresses at every one from 0x8008FD70 to 0x8008FDE0 and at 0x8008FE20,
 * 0x8008FE30, 0x8008FE40 and 0x8008FEF0, so an object boundary at any of these is not excluded, and nothing
 * shows at which variable menu_and_match_flow's object starts. The other readers link outside the neighbours and
 * cannot own any of it.
 * Read by: menu_and_match_flow (everything but gHudScaleX and gHudScaleY) and quit_to_title (gPlayerCountWithBots, gPlayerCount,
 * gTitleLoadStep). Twelve of the first 28 variables have a reader besides menu_and_match_flow; apart from quit_to_title
 * these are menu_and_hud_draw and 37 units that link before quit_to_title:
 *   gMatchFirstAppearance: menu_and_hud_draw.  gCutsceneFrontendSkipRequest: cutscene_tracks.  gTitleLoadStep: quit_to_title.
 *   gPlayerCountWithBots (29 units): level_effect_defaults, player_size_reset, spawn_data, collision_queries_and_triggers, actor_and_player_updates, actor_death_and_projectiles, actor_movement_combat_and_animation,
 *     actor_animation_events, actor_size, player_death_and_respawn, player_idle, actor_spawning_and_shots, respawn_points_and_stats, path_racing_and_bots, hud_gauges_timer_and_radar, event_actor,
 *     event_task, rideable_actor, attachment_trail, ground_spray_and_fragments, tank_controls_and_immune_states, placed_object_doors_and_vertices, placed_object_health_pickup, placed_object_mesh_and_sway,
 *     camera_overview, vehicle_and_projectile_effects, rockets_and_explosions, quit_to_title, menu_and_hud_draw.
 *   gPlayerCount (14 units): level_geometry, spawn_data, controller_rumble_and_saves, hud_layouts_and_ring_buffer, actor_flight_motion, path_racing_and_bots, hud_gauges_timer_and_radar,
 *     event_actor, event_task, event_zone, actor_impact_effects, vehicle_and_projectile_effects, quit_to_title, menu_and_hud_draw.
 *   gPlayersAlive: player_death_and_respawn, path_racing_and_bots.  gSaveSlotPlaying: player_death_and_respawn, task_scripts, pulsing_model_2, menu_and_hud_draw.
 *   gMatchFlags: actor_and_player_updates, actor_death_and_projectiles, player_death_and_respawn, respawn_points_and_stats, path_racing_and_bots, hud_gauges_timer_and_radar, event_actor, event_match_and_spring,
 *     event_task, menu_and_hud_draw.  gMatchHudFlags, gHudFade: hud_gauges_timer_and_radar, menu_and_hud_draw.  gMatchFreeForAll: menu_and_hud_draw.
 *   gMenuState: respawn_points_and_stats, path_racing_and_bots, hud_gauges_timer_and_radar, menu_and_hud_draw.
 * From 0x8008FDE0 on, besides menu_and_match_flow: gMenuMarkerMove, gMenuChoice and gJoinedPlayerCount: menu_and_hud_draw.
 *   gHudScaleX: hud_layouts_and_ring_buffer, hud_gauges_timer_and_radar, menu_and_hud_draw.  gHudScaleY: hud_layouts_and_ring_buffer, menu_and_hud_draw.
 *   gOptionsLoaded: save_slots_and_settings.  gMenuSlotPlayers: actor_spawning_and_shots, menu_and_hud_draw.
 *   gOptionDefaults, gOptionMinimums, gOptionMaximums: options_and_menu_dma.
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
/* The number of players, which 30 units read (menu_and_match_flow and the 29 the header names). */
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

/* 0x8008FDE0-0x8008FEF0: menu state that menu_and_match_flow and other units read (the header names them). */
s8 gOptionsChanged = 0;
s8 gMenuMarkerLine = 0;
f32 gMenuMarkerMove = 0.0f;
/* The mode callbacks: menu_update of menu_and_match_flow calls gMenuUpdateCallbacks[mode], and no other code reads the table. All
 * twelve functions are menu_and_match_flow's. Twelve entries are what fits before gHudScaleX; the reader does not bound the
 * mode. */
void (*gMenuUpdateCallbacks[12])(void) = {
    menu_update_in_play, menu_update_title_intro, menu_update_demo, menu_update_title,
    menu_update_end_picture, menu_update_match_intro, menu_update_results, menu_update_fade_out,
    menu_update_credits, menu_update_credits_end, menu_update_game_over, menu_update_boot_logos,
};
/* Two scale factors that only hud_layouts_and_ring_buffer, hud_gauges_timer_and_radar and menu_and_hud_draw read; menu_and_match_flow reads neither. */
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
/* The default, the lowest and the highest value of each of the 23 options; options_and_menu_dma reads all three. */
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
