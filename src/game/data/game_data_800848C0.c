#include "types.h"

/*
 * Data-only source file: US GAME .data 0x800848C0-0x800848D0 (16 bytes).
 * Original file unknown. Not read.
 * Candidates: framebuffer_squares is the likely one, the only unit that links between the
 * neighbours in every build. The end of display_list_checker or the start of font8x12
 * is not excluded.
 * No US code or data word refers to these bytes. The EU, debug and ECTS builds have
 * the block too, and no reader was found there.
 * The type and the count are only a reading: one to four zero words give the same bytes.
 * Evidence: docs/evidence/data-layout/game_unread_data.md
 */

s32 D_800848C0[4] = { 0, 0, 0, 0 };
