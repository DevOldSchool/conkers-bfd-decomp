#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800A5E60-0x800A5FD4 (372 bytes, placed
 * with the twelve zero bytes up to 0x800A5FE0).
 * Original file unknown. The tables follow the literals of game_179F30, which
 * end at 0x800A5E60, and stand before the first table of game_17CAF0, which
 * starts at 0x800A5FE0; the twelve zero bytes mark an object end between the
 * two. The two units are adjacent in link order.
 * Candidate: an object of its own that holds only data. Not game_179F30: its
 * last function loads the literal directly before the block, and an object's
 * tables stand before its literals. Not game_17CAF0: its own data starts
 * after the object end.
 * Read by: game_179F30 (actor_create_start_effects directly and through gActorStartEffectsByLevel; the
 * records through gAttachedEffectKinds), game_50D80 (the records, through gAttachedEffectKinds).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Rows of action numbers for the 22 level slots, one array each: actor_create_start_effects calls
 * gActorStartEffectCallbacks[gActorStartEffectsByLevel[second][first]], and actor_get_start_effects sets both indices. It gives rows 0, 1 and 7
 * four, nine and two values of first, and every other row it reaches only 0. This one is row 3, for which
 * actor_get_start_effects sets no first index, so it is not read; its count of one is the least it can be and rests
 * on the space (four bytes with alignment). */
const u8 D_800A5E60[1] = { 0 };
/* Row 0. */
const u8 D_800A5E64[4] = { 1, 2, 8, 11 };
/* Row 1. */
const u8 D_800A5E68[9] = { 3, 7, 7, 7, 7, 4, 5, 6, 9 };
/* Row 2: not read, for the same reason as row 3; its count of one rests on the space in the same way. */
const u8 D_800A5E74[1] = { 0 };
/* Rows 4 to 21. */
const u8 D_800A5E78[1] = { 12 };
const u8 D_800A5E7C[1] = { 16 };
const u8 D_800A5E80[1] = { 14 };
const u8 D_800A5E84[2] = { 15, 31 };
const u8 D_800A5E88[1] = { 0 };
const u8 D_800A5E8C[1] = { 21 };
const u8 D_800A5E90[1] = { 24 };
const u8 D_800A5E94[1] = { 25 };
const u8 D_800A5E98[1] = { 26 };
const u8 D_800A5E9C[1] = { 27 };
const u8 D_800A5EA0[1] = { 32 };
const u8 D_800A5EA4[1] = { 33 };
const u8 D_800A5EA8[1] = { 34 };
const u8 D_800A5EAC[1] = { 35 };
const u8 D_800A5EB0[1] = { 37 };
const u8 D_800A5EB4[1] = { 40 };
const u8 D_800A5EB8[1] = { 44 };
const u8 D_800A5EBC[1] = { 57 };
/* Action numbers by second (0 to 21), for an actor on a level that has a row; all are 0, which means no
 * action. */
const u8 D_800A5EC0[22] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
/* Action numbers by third (0 to 27), which actor_get_start_effects sets from the actor id. */
const u8 gActorStartEffectsByModel[28] = {
    10, 13, 17, 18, 19, 20, 22, 28, 29, 30, 36, 38,
    39, 41, 42, 43, 45, 46, 47, 48, 49, 50, 51, 52,
    53, 54, 55, 56,
};
/* One record for each of the 28 effect kinds, reached through gAttachedEffectKinds, which lists them in kind order:
 * index of the query (gAttachedEffectControlCallbacks) and of the signal (gAttachedEffectDestroyCallbacks), then two parent kinds; -1 is none. Here
 * in address order: kinds 27 to 21, 8, 9, 10, 18, 11, 16, 17, 19, 20, 15, 12, 13, 14, 7, 6, 4, 3, 5, 2, 1
 * and 0. */
const s16 D_800A5EF4[4] = { 7, 0, -1, -1 };
const s16 D_800A5EFC[4] = { 7, 0, -1, 27 };
const s16 D_800A5F04[4] = { 6, 0, -1, 26 };
const s16 D_800A5F0C[4] = { 0, 2, -1, 25 };
const s16 D_800A5F14[4] = { 0, 0, -1, -1 };
const s16 D_800A5F1C[4] = { 0, 0, -1, 23 };
const s16 D_800A5F24[4] = { 0, 0, -1, 22 };
const s16 D_800A5F2C[4] = { 1, 0, 9, -1 };
const s16 D_800A5F34[4] = { 1, 0, -1, -1 };
const s16 D_800A5F3C[4] = { 1, 0, -1, 10 };
const s16 D_800A5F44[4] = { 0, 0, -1, 19 };
const s16 D_800A5F4C[4] = { 3, 1, 12, 16 };
const s16 D_800A5F54[4] = { 0, 0, 17, 18 };
const s16 D_800A5F5C[4] = { 0, 0, -1, -1 };
const s16 D_800A5F64[4] = { 0, 0, -1, 20 };
const s16 D_800A5F6C[4] = { 5, 0, -1, 21 };
const s16 D_800A5F74[4] = { 3, 0, -1, -1 };
const s16 D_800A5F7C[4] = { 3, 1, 14, 15 };
const s16 D_800A5F84[4] = { 4, 1, -1, -1 };
const s16 D_800A5F8C[4] = { 3, 1, -1, 13 };
const s16 D_800A5F94[4] = { 1, 0, -1, 8 };
const s16 D_800A5F9C[4] = { 2, 0, -1, 7 };
const s16 D_800A5FA4[4] = { 1, 0, -1, -1 };
const s16 D_800A5FAC[4] = { 1, 0, -1, 4 };
const s16 D_800A5FB4[4] = { 1, 0, 6, -1 };
const s16 D_800A5FBC[4] = { 1, 0, 3, 5 };
const s16 D_800A5FC4[4] = { 1, 0, 2, 11 };
const s16 D_800A5FCC[4] = { 0, -1, 1, -1 };
