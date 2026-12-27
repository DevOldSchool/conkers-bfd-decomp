#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800A5760-0x800A5768 (8 bytes, placed with the eight zero
 * bytes up to 0x800A5770).
 * Original file unknown. The list starts on a 16-byte address after the twelve zero bytes that end
 * game_173D40's object, and eight zero bytes follow it up to the next list, which is game_data_800A5770.c:
 * one object's whole .rodata. It fits game_174BF0, which passes the list on and links directly after
 * game_173D40; it is not defined there because a second unit, game_1FA770, reads it too, and the rule for a
 * table in its only reader asks for one reader.
 * Candidates: game_174BF0; game_175250, which links after it and reads neither list; an object of its own.
 * Read by: game_174BF0 (trail_effect_send_event), game_1FA770 (func_151CE634).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Two effect kinds: trail_effect_send_event passes the list with its length, 2, to effect_send_event, and func_151CE634 walks
 * the effect lists of both. */
const s32 gTrailEffectTypes[2] = { 77, 34 };
