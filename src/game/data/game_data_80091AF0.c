#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x80091AF0-0x80091D18 (552 bytes).
 * Original file unknown. The two tables follow the last switch table of
 * level_geometry, their only reader, and end eight zero bytes before the table of
 * level_model_and_collision (0x80091D20). An object's constants stand before its switch
 * tables, so they are not part of level_geometry's object as that unit stands.
 * Candidates: an object of its own between level_geometry and level_model_and_collision, which
 * are adjacent in link order, or a second object holding level_geometry's later
 * functions, which the tables open.
 * Read by: level_geometry (collision_alloc_triangles, collision_tree_alloc).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* A size for each of the 69 levels: collision_tree_alloc passes it to memory_alloc, doubled when its
 * cartridge check fails. */
const s32 gLevelCollisionTreeSizes[69] = {
    15000, 10000, 20000, 30000, 30000, 30000, 30000, 10000, 30000, 30000,
    15000, 10000, 20000, 30000, 20000, 30000, 20000, 30000, 10000, 30000,
    40000, 30000, 30000, 30000, 30000, 30000, 20000, 10000, 20000, 10000,
    10000, 30000, 30000, 10000, 30000, 20000, 30000, 30000, 30000, 30000,
    30000, 30000, 30000, 30000, 10000, 20000, 10000, 10000, 30000, 10000,
    50000, 50000, 50000, 50000, 50000, 50000, 50000, 50000, 50000, 50000,
    50000, 50000, 50000, 50000, 50000, 50000, 50000, 50000, 50000,
};

/* A second size for each level, read by collision_alloc_triangles. */
const s32 gLevelTriangleDataSizes[69] = {
    45000, 60000, 100000, 100000, 70000, 100000, 125000, 50000, 100000, 100000,
    61000, 60000, 100000, 100000, 70000, 100000, 60000, 100000, 24000, 110000,
    50000, 100000, 100000, 110000, 30000, 100000, 70000, 70000, 110000, 40000,
    40000, 100000, 100000, 20000, 100000, 83000, 91000, 100000, 100000, 100000,
    100000, 100000, 100000, 105000, 100000, 105000, 50000, 50000, 100000, 50000,
    100000, 100000, 120000, 100000, 135000, 100000, 36000, 100000, 100000, 120000,
    150000, 130000, 130000, 130000, 100000, 100000, 8000, 54000, 18000,
};
