#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x8009FC30-0x8009FC98 (104 bytes).
 * Original file unknown. The tables start on a 16-byte address where the literals of game_E2880 end, and
 * the nine literals of game_E2E00 (0x8009FC98), then the placed literals of game_E35C0 (0x8009FCBC) and of
 * game_E3900 (0x8009FCCC) follow them without a gap or a 16-byte start. An object writes its tables before
 * its literals, and six of these tables are read only by game_E3900, whose own literals come last: the bytes
 * show one original object mapped as game_E2E00, game_E35C0 and game_E3900 (game_E2DA0, which links
 * before them without .rodata, may be its first part), of which this is the table part. game_E2E00's
 * literals are not placed yet, so no unit's placement reaches the tables.
 * Candidates: that one object. The unit boundaries are not changed here.
 * Read by: game_E2E00 (D_8009FC30), game_E3900 (the rest).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* A point in a joint's space that func_150B60E0 of game_E2E00 passes to func_15143134. */
const Vec3f D_8009FC30 = { 0.0f, -205.0f, 0.0f };
/* One value for each spawn kind of func_150B648C of game_E3900, in six tables: the position (not read for kind
 * 0, which the function builds in code), three factors, and two integers. The reader does not bound the kind;
 * three rows each are what fits up to the next table. */
const Vec3f D_8009FC3C[3] = { { 0.0f, 0.0f, 0.0f }, { 2325.0f, 2915.0f, 904.0f }, { -1815.0f, 1412.0f, -3192.0f } };
const f32 D_8009FC60[3] = { -3.71f, -1.302f, -1.302f };
const f32 D_8009FC6C[3] = { 1.84f, 1.5430001f, 1.5430001f };
const f32 D_8009FC78[3] = { 47.0f, 130.0f, 130.0f };
const s16 D_8009FC84[3] = { 30, 70, 70 };
/* The reader passes the low half of the word. */
const s32 D_8009FC8C[3] = { 20, 50, 50 };
