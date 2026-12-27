#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x8009FC30-0x8009FC60 (48 bytes).
 * Original file unknown. The two objects fill the bytes from one 16-byte address to another, so they are one
 * object with each other, but neither the literals of game_E2880 before them nor the tables of game_E2E00
 * after them (0x8009FC60) are tied to them by alignment.
 * Candidates: game_E2E00, the likely one: it reads the first, and func_150B648C of game_E3900 indexes the
 * second by the same kind as the tables that game_E2E00 defines. game_E2DA0, which links between game_E2880
 * and game_E2E00 without .rodata, or an object that holds only data, is not ruled out.
 * Read by: game_E2E00 (D_8009FC30), game_E3900 (D_8009FC3C).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* A point in a joint's space that actor_get_joint_5_point of game_E2E00 passes to matrix_transform_offset. */
const Vec3f D_8009FC30 = { 0.0f, -205.0f, 0.0f };
/* The position for each spawn kind of func_150B648C of game_E3900 (not read for kind 0, which the function
 * builds in code). The reader does not bound the kind; three rows are what fits up to the next table. */
const Vec3f D_8009FC3C[3] = { { 0.0f, 0.0f, 0.0f }, { 2325.0f, 2915.0f, 904.0f }, { -1815.0f, 1412.0f, -3192.0f } };
