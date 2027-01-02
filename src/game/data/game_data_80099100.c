#include "types.h"

/*
 * Data-only source file: US GAME .rodata 0x80099100-0x80099140 (64 bytes).
 * Original file unknown. Not read.
 * The values have the form of the two tables of eight push speeds directly before them
 * (game_data_800990C0.c); the bytes do not show whether they were in the same file.
 * Candidates: that file, actor_and_player_updates, or an object of its own.
 * No US code or data word refers to these bytes, and no reader was found in the EU,
 * debug or ECTS builds.
 * Evidence: docs/evidence/data-layout/game_unread_data.md
 */

const f32 D_80099100[8] = { 0.75f, 0.75f, 0.75f, 0.75f, 0.75f, 0.75f, 0.75f, 0.75f };
const f32 D_80099120[8] = { 0.0f, 0.75f, 0.75f, 1.0f, 1.25f, 0.5f, 0.5f, 0.5f };
