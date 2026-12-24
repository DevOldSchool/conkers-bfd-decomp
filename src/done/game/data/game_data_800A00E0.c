#include "types.h"

/*
 * Data-only source file: US GAME .rodata 0x800A00E0-0x800A0100 (32 bytes).
 * Original file unknown. Not read.
 * Candidates: game_EC360 and game_EC420.
 * No US code or data word refers to these bytes, and no reader was found in the EU,
 * debug or ECTS builds.
 * The type is only a reading of the values: four positions, each with a radius of 200.
 * Evidence: docs/evidence/data-layout/game_unread_data.md
 */

const s16 D_800A00E0[4][4] = {
    { 0, 1035, 505, 200 },
    { 0, 1035, -400, 200 },
    { 479, 1035, 0, 200 },
    { -479, 1035, 0, 200 },
};
