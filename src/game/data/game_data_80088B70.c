#include "types.h"

/*
 * Data-only source file: US GAME .data 0x80088B70-0x80088B80 (16 bytes).
 * Original file unknown. Not read.
 * Candidates: the eleven units from animated_model_fade to level_update_beach, the end of twin_jets_zone_lights_and_million_display,
 * or the start of gun_slot_3.
 * No US code or data word refers to these bytes. The EU, debug and ECTS builds have
 * the block too, and no reader was found there.
 * The type and the count are only a reading: one to four zero words give the same bytes.
 * Evidence: docs/evidence/data-layout/game_unread_data.md
 */

s32 D_80088B70[4] = { 0, 0, 0, 0 };
