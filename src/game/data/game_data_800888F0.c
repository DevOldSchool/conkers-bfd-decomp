#include "types.h"

/*
 * Data-only source file: US GAME .data 0x800888F0-0x80088900 (16 bytes).
 * Original file unknown. Not read.
 * Candidates: the fourteen units from game_FE340 to game_1048D0, or the start of
 * game_104AE0. It is not game_FD1D0 or game_FDD70.
 * No US code or data word refers to these bytes. The EU, debug and ECTS builds have
 * the block too, and no reader was found there.
 * The type and the count are only a reading: one to four zero words give the same bytes.
 * Evidence: docs/evidence/data-layout/game_unread_data.md
 */

s32 D_800888F0[4] = { 0, 0, 0, 0 };
