#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800A1290-0x800A12F0 (96 bytes).
 * Original file unknown. The table stands between the line segments that
 * game_113D60 reads (up to 0x800A1290) and two tables tied to that unit's first
 * literal by alignment (0x800A12F0 and 0x800A12F4). It starts and ends on a
 * 16-byte address, and units without literals link before game_113D60, so
 * neither test for the owner applies.
 * Candidates: game_113480, game_1136E0 and game_113D60, none of which reads it,
 * or an object of its own. Its reader links later.
 * Read by: game_114B80 (func_150E81A8).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Effect positions; func_150E81A8 reads rows 4 to 7 (it checks arg0 for those four values), so rows 0 to 3 are
 * not read. */
const Vec3f D_800A1290[8] = {
    { -780.895f, -32.0f, 2153.627f },
    { -172.0f, -32.0f, 942.0f },
    { -852.0f, -32.0f, -638.0f },
    { -242.0f, -32.0f, -4208.0f },
    { -7.0f, -798.0f, 7530.0f },
    { -2207.0f, -480.0f, 7286.0f },
    { -1488.0f, -454.0f, 5528.0f },
    { 610.0f, -452.0f, 5605.0f },
};
