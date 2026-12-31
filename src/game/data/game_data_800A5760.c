#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800A5760-0x800A5768 (8 bytes, placed with the eight zero
 * bytes up to 0x800A5770).
 * Original file unknown. The list starts on a 16-byte address after the twelve zero bytes that end
 * conker_ground_effects's object, and eight zero bytes follow it up to the next list, which is game_data_800A5770.c:
 * one object's whole .rodata. It fits trail_effects, which passes the list on and links directly after
 * conker_ground_effects; it is not defined there because a second unit, liquid_column, reads it too, and the rule for a
 * table in its only reader asks for one reader.
 * Candidates: trail_effects; trail_motion, which links after it and reads neither list; an object of its own.
 * Read by: trail_effects (trail_effect_send_event), liquid_column (liquid_column_find).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* trail_effect_send_event passes both kinds to effect_send_event. liquid_column_find walks both lists. */
const s32 gTrailEffectTypes[2] = { 77, 34 };
