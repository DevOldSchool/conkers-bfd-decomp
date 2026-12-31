#include "types.h"

/*
 * Data-only source file: US GAME .data 0x80088530-0x80088534 (4 bytes, placed with
 * the twelve zero bytes up to 0x80088540).
 * Original file unknown. Not read.
 * Candidates: the units from event_counters to animation_joint_matrices.
 * No US code or data word refers to these bytes, and no reader was found in the EU,
 * debug or ECTS builds.
 * Evidence: docs/evidence/data-layout/game_unread_data.md
 */

char gUnusedDecimalLineFormat[4] = "%d\n";
