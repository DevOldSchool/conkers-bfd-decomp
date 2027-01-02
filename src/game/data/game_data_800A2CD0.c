#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800A2CD0-0x800A2D19 (73 bytes, placed with the seven zero
 * bytes up to 0x800A2D20).
 * Original file unknown. The four tables start on a 16-byte address after the twelve zero bytes that end
 * the object of level_texture_orbit's literal, and seven zero bytes after them reach the 16-byte address where the
 * literals of ground_shadows start; ground_shadows does not load the zero word before its first literal. So this
 * is one object that holds only tables. Its only reader, view_tint_reset, is the third GAME unit and links long
 * before this address.
 * Candidates: flat_asset_cache_and_tint, texture_list_release or texture_bindings_and_release, the three units linked between level_texture_orbit and
 * ground_shadows, none of which has .rodata of its own or reads the tables (flat_asset_cache_and_tint works on the arrays
 * that the reader fills from them), or an object of its own.
 * Read by: view_tint_reset (views_reset_tint).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* The view tint presets. views_reset_tint takes the row of the level's viewTint, which names a row in each of
 * the three tables after it: rate, amplitude and base of the pulsing tint. The reader does not bound the
 * index; seven rows are what the other tables hold and what fits, and an eighth row of zeros is possible. */
const u8 gViewTintPresets[7][3] = { { 0, 0, 0 }, { 0, 1, 1 }, { 0, 2, 2 }, { 0, 3, 3 }, { 0, 4, 4 }, { 0, 5, 5 },
    { 0, 6, 6 } };
/* Rates: one row, as the first column above is 0 in every row. */
const u8 gViewTintRatePresets[1][3] = { { 11, 23, 34 } };
/* Amplitudes: seven rows by the second column above (0 to 6) and by the space. */
const u8 gViewTintAmplitudePresets[7][3] = {
    { 20, 40, 20 },
    { 20, 20, 40 },
    { 0, 16, 40 },
    { 20, 20, 20 },
    { 10, 10, 10 },
    { 0, 0, 0 },
    { 20, 20, 10 },
};
/* Bases: seven rows by the third column above (0 to 6) and by the space. */
const u8 gViewTintBasePresets[7][3] = {
    { 80, 127, 235 },
    { 80, 235, 127 },
    { 0, 71, 70 },
    { 59, 102, 12 },
    { 70, 85, 45 },
    { 128, 128, 128 },
    { 90, 67, 31 },
};
