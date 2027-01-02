#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800990C0-0x80099100 (64 bytes).
 * Original file unknown. The tables follow the literals of the library
 * function logf, whose object ends at 0x800990C0. The 64 bytes after them, up to
 * actor_and_player_updates's table at 0x80099140, have no reader and are in game_data_80099100.c.
 * Candidates: actor_and_player_updates, linked directly after logf, which does not read them,
 * or an object of its own. Their reader links later.
 * Read by: player_movement_and_slopes (player_update_slide_and_tilt).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Push speeds by slide class. The player sets the class to 1 just before reading either
 * table, so only entry 1 of each is read. The count of eight is the space up to the second table. */
const f32 gSlideStartSpeed[8] = { 0.0f, 0.6f, 0.18f, 0.3f, 0.0f, 2.0f, 2.0f, 4.0f };
/* The same for an actor with unk_110 set. No code bounds the count: eight rests on the first table's size and
 * on the change of value from 1.0 to 0.75 at 0x80099100, where the bytes without a reader start. */
const f32 gSlideContinueSpeed[8] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
