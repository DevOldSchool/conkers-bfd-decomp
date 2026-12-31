#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x800895D0-0x8008962A (90 bytes, placed
 * with the six zero bytes up to 0x80089630).
 * Original file unknown. The presets stand 16 bytes after the .data of
 * camera_obstacle_scan (those 16 bytes are in game_data_800895C0.c) and before
 * the depth table at 0x80089630; their reader, camera_shake, has no .data of
 * its own.
 * Candidates: camera_shake or another unit linked from camera_obstacle_scan to
 * level_camera_updates without .data of its own, or an object of its own.
 * Read by: camera_shake (camera_shake).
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
