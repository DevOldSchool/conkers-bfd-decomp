#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x80087260-0x80087288 (40 bytes, placed with the eight zero
 * bytes up to 0x80087290).
 * Original file unknown. These are the match settings that the menu hands to the game. They start on a
 * 16-byte address after the placed .data of actor_animation_model, whose 16-byte block ends there, and eight zero
 * bytes after them reach the placed .data of path_node_search. Neither of those two units reads them, and every
 * reader links elsewhere.
 * Candidates: actor_animation_model or path_node_search; the zero bytes after the last table favour actor_animation_model
 * as it was before its split at 0x15084D70, so now respawn_points_and_stats, the unit behind the split.
 * Read by: menu_and_match_flow (it writes them), player_and_scene_setup, player_death_and_respawn, menu_and_hud_draw, hud_gauges_timer_and_radar, event_task,
 * level_start.
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Four settings; player_and_scene_setup and player_death_and_respawn pass the first and the fourth to each player as values 2 and 5. */
s8 gStartingLives = 100;
s8 gStartingScore = 0;
s8 gMatchScoreTarget = 0;
s8 gStartingHealth = 6;
/* The character kind of each of the 16 player slots, 10 for a slot that does not play. */
s8 gPlayerAppearances[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
/* game_start_at_level of level_start takes the entry of the player count, 1 to 4; eight entries are what stands before
 * the zero bytes. */
u8 gViewCountsByPlayerState[8] = { 1, 2, 2, 3, 4, 2, 3, 4 };
