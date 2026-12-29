#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x80089630-0x80089670 (64 bytes).
 * Original file unknown. The table stands after the camera shake presets and
 * directly before the .data of game_15D6E0; none of its four readers has
 * .data next to it.
 * Candidates: a unit linked from game_157840 to game_15D6E0 without .data of
 * its own, or an object of its own.
 * Read by: game_157840 (camera_scan_depth), game_16DC80 (flare_beam_build_vertices),
 * game_1A11B0 (depth_samples_process) and game_1AB530 (flare_project_and_decode_depth).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Shift and base of each of the eight depth ranges; the readers index it with the top three bits of
 * a 16-bit depth. */
DepthEncoding gDepthEncodings[8] = {
    { 6, 0x0 },
    { 5, 0x20000 },
    { 4, 0x30000 },
    { 3, 0x38000 },
    { 2, 0x3C000 },
    { 1, 0x3E000 },
    { 0, 0x3F000 },
    { 0, 0x3F800 },
};
