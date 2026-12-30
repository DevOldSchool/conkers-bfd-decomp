#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800A5770-0x800A5778 (8 bytes, placed with the eight zero
 * bytes up to 0x800A5780).
 * Original file unknown. The list starts on a 16-byte address after the object of game_data_800A5760.c, and
 * eight zero bytes follow it up to the literals of game_176A00: one object's whole .rodata. It fits
 * game_1765E0, which passes the list on and links directly before game_176A00; it is not defined there
 * because two more units, game_131F30 and game_1D3FC0, read it too, and the rule for a table in its only
 * reader asks for one reader.
 * Candidates: game_1765E0; game_175250, which links before it and reads neither list; an object of its own.
 * Read by: game_1765E0 (timed_effect_send_event), game_131F30 (electric_rectangle_find_by_zone), game_1D3FC0 (flame_column_find_trigger).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Two effect kinds: timed_effect_send_event passes the list with its length, 2, to effect_send_event, and the two other
 * readers walk the effect lists of both. */
const s32 gTimedEffectTypes[2] = { 35, 95 };
