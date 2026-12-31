#include "types.h"

/*
 * Data-only source file: US GAME .data 0x800895C0-0x800895D0 (16 bytes).
 * Original file unknown. Not read.
 * Candidates: the units from camera_view_animation to camera_shake. The library object
 * syncputchars.o has the same .data, but nothing else points to it.
 * No US code or data word refers to these bytes, and no reader was found in the EU,
 * debug or ECTS builds.
 * The type is only a reading of the bytes.
 * Evidence: docs/evidence/data-layout/game_unread_data.md
 */

s32 D_800895C0[4] = { 0, 1, 0, 0 };
