#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x80089470-0x800894B4 (68 bytes, placed with the twelve zero
 * bytes up to 0x800894C0).
 * Original file unknown. The identity matrix and the counter stand between the tables of
 * game_data_80089320.c, which end at 0x8008946C, and the placed .data of game_14F8F0 at 0x800894C0. Both
 * start on 16-byte addresses, so each could start an object, and none of the units linked between
 * game_142560 and game_14F8F0 reads either.
 * Candidates: the original object mapped as game_142560 to game_14C3F0, whose scroll records end four bytes
 * before the matrix (the alignment of a matrix after them); or one of game_14CE30, game_14D0D0, game_14D110,
 * game_14EE80, game_14F0B0, game_14F130, game_14F580 and game_14F620, which link after it. The two may be
 * objects of different files.
 * Read by: 15 units for the matrix (game_3F670 copies it; game_45B80, game_63A20, game_F4B20, game_FECC0,
 * game_138B40, game_13AE20, game_13D350, game_13F9D0, game_1844C0, game_193E50, game_1944C0, game_1A1E50,
 * game_1B5CC0 and game_215960 use its address, most of them in display lists), camera/camera (it counts
 * gCameraFrameCount up), game_32740 (it clears gCameraFrameCount).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* The identity matrix: integer parts, then fractions. */
Mtx gMatrixIdentity = { {
    { 0x00010000, 0x00000000, 0x00000001, 0x00000000 },
    { 0x00000000, 0x00010000, 0x00000000, 0x00000001 },
    { 0x00000000, 0x00000000, 0x00000000, 0x00000000 },
    { 0x00000000, 0x00000000, 0x00000000, 0x00000000 },
} };
/* A frame counter: camera/camera adds one to it, and game_32740 clears it. */
s32 gCameraFrameCount = 0;
