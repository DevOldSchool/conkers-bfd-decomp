#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800990C0-0x80099100 (64 bytes).
 * Original file unknown. The tables follow the literals of the library
 * function logf, whose object ends at 0x800990C0. The 64 bytes after them, up to
 * game_77BE0's table at 0x80099140, have no reader and are in game_data_80099100.c.
 * Candidates: game_77BE0, linked directly after logf, which does not read them,
 * or an object of its own. Their reader links later.
 * Read by: game_79F10 (func_15051558).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Push speeds by slide class (D_800CC27C). func_15051558 sets the class to 1 just before it reads either
 * table, so only entry 1 of each is read. The count of eight is the space up to the second table. */
const f32 D_800990C0[8] = { 0.0f, 0.6f, 0.18f, 0.3f, 0.0f, 2.0f, 2.0f, 4.0f };
/* The same for an actor with unk_110 set. No code bounds the count: eight rests on the first table's size and
 * on the change of value from 1.0 to 0.75 at 0x80099100, where the bytes without a reader start. */
const f32 D_800990E0[8] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
