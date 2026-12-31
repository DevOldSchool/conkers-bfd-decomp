#include "types.h"

/*
 * Data-only source file: US GAME .data 0x800888F0-0x80088900 (16 bytes).
 * Original file unknown. Not read.
 * Candidates: the fourteen units from u_bend_and_split_spray to flare_beam_stages, or the start of
 * multiplayer_volcano_race. It is not captions or camera_update_u_bend.
 * No US code or data word refers to these bytes. The EU, debug and ECTS builds have
 * the block too, and no reader was found there.
 * The type and the count are only a reading: one to four zero words give the same bytes.
 * Evidence: docs/evidence/data-layout/game_unread_data.md
 */

s32 D_800888F0[4] = { 0, 0, 0, 0 };
