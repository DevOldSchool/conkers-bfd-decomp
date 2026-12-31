#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x8009FF40-0x8009FFD0 (144 bytes).
 * Original file unknown. The three tables follow the switch tables and
 * literals of shed_pieces_and_edge_trails (which end at 0x8009FF40) and are followed by six
 * float words that the next function, arc_point_edge_trail, reads
 * (0x8009FFD0-0x8009FFE7). An
 * object's constants stand before its literals, so the tables are not part of
 * shed_pieces_and_edge_trails's object as that unit stands.
 * Candidates: a second object holding shed_pieces_and_edge_trails's later functions, which the
 * tables open and whose literals are the six float words; or an object of its
 * own.
 * Read by: shed_pieces_and_edge_trails (actor_emit_edge_trails).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Four points each; actor_emit_edge_trails transforms them by the owner's matrix. */
const f32 gEdgeTrailCorners[12] = {
    -270.0f, 3.0f, -270.0f,
    270.0f, 3.0f, -270.0f,
    270.0f, 3.0f, 270.0f,
    -270.0f, 3.0f, 270.0f,
};
const f32 gEdgeTrailDirectionStarts[12] = {
    0.0f, 3.0f, -270.0f,
    270.0f, 3.0f, 0.0f,
    0.0f, 3.0f, 270.0f,
    -270.0f, 3.0f, 0.0f,
};
const f32 gEdgeTrailDirectionEnds[12] = {
    0.0f, 139.0f, -360.0f,
    360.0f, 139.0f, 0.0f,
    0.0f, 139.0f, 360.0f,
    -360.0f, 139.0f, 0.0f,
};
