#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x800895D0-0x8008962A (90 bytes, placed
 * with the six zero bytes up to 0x80089630).
 * Original file unknown. The presets stand 16 bytes after the .data of
 * game_157840 (those 16 bytes are in game_data_800895C0.c) and before
 * the depth table at 0x80089630; their reader, game_15ABA0, has no .data of
 * its own.
 * Candidates: game_15ABA0 or another unit linked from game_157840 to
 * game_15D6E0 without .data of its own, or an object of its own.
 * Read by: game_15ABA0 (camera_shake).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Nine camera shake presets of ten bytes: camera_shake converts them, in this order, to the four
 * frequencies, the rise, fall, hold and release times and the peak and sustain levels of a CameraShake. */
u8 gCameraShakePresets[9][10] = {
    { 5, 5, 5, 5, 30, 20, 30, 30, 7, 3 },
    { 3, 4, 0, 0, 13, 5, 7, 14, 3, 5 },
    { 9, 4, 7, 0, 13, 5, 7, 14, 3, 5 },
    { 9, 4, 7, 0, 13, 5, 7, 14, 3, 5 },
    { 0, 12, 13, 3, 1, 1, 1, 1, 4, 1 },
    { 3, 4, 0, 0, 13, 5, 7, 14, 3, 5 },
    { 9, 4, 7, 0, 13, 5, 7, 14, 3, 5 },
    { 9, 4, 7, 0, 13, 5, 7, 14, 3, 5 },
    { 0, 12, 13, 3, 1, 1, 1, 1, 4, 1 },
};
