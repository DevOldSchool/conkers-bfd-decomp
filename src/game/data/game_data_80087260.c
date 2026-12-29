#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x80087260-0x80087288 (40 bytes, placed with the eight zero
 * bytes up to 0x80087290).
 * Original file unknown. These are the match settings that the menu hands to the game. They start on a
 * 16-byte address after the placed .data of game_B21B0, whose 16-byte block ends there, and eight zero
 * bytes after them reach the placed .data of game_B3020. Neither of those two units reads them, and every
 * reader links elsewhere.
 * Candidates: game_B21B0 or game_B3020; the zero bytes after the last table favour game_B21B0
 * as it was before its split at 0x15084D70, so now game_B2220, the unit behind the split.
 * Read by: game_20B0D0 (it writes them), game_447B0, game_A9D90, game_215960, game_BC510, game_CCD00,
 * game_34F20.
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Four settings; game_447B0 and game_A9D90 pass the first and the fourth to each player as values 2 and 5. */
s8 gStartingLives = 100;
s8 gStartingScore = 0;
s8 gMatchScoreTarget = 0;
s8 gStartingHealth = 6;
/* The character kind of each of the 16 player slots, 10 for a slot that does not play. */
s8 gPlayerAppearances[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
/* game_start_at_level of game_34F20 takes the entry of the player count, 1 to 4; eight entries are what stands before
 * the zero bytes. */
u8 gViewCountsByPlayerState[8] = { 1, 2, 2, 3, 4, 2, 3, 4 };
