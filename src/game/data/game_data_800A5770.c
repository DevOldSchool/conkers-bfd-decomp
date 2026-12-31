#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800A5770-0x800A5778 (8 bytes, placed with the eight zero
 * bytes up to 0x800A5780).
 * Original file unknown. The list starts on a 16-byte address after the object of game_data_800A5760.c, and
 * eight zero bytes follow it up to the literals of flame_effects: one object's whole .rodata. It fits
 * timed_effects, which passes the list on and links directly before flame_effects; it is not defined there
 * because two more units, electric_danger_zones and flame_column_release_and_trigger, read it too, and the rule for a table in its only
 * reader asks for one reader.
 * Candidates: timed_effects; trail_motion, which links before it and reads neither list; an object of its own.
 * Read by: timed_effects (timed_effect_send_event), electric_danger_zones (electric_rectangle_find_by_zone), flame_column_release_and_trigger (flame_column_find_trigger).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Two effect kinds: timed_effect_send_event passes the list with its length, 2, to effect_send_event, and the two other
 * readers walk the effect lists of both. */
const s32 gTimedEffectTypes[2] = { 35, 95 };
