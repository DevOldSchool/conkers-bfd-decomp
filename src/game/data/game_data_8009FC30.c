#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x8009FC30-0x8009FC60 (48 bytes).
 * Original file unknown. The two objects fill the bytes from one 16-byte address to another, so they are one
 * object with each other, but neither the literals of actor_electric_shock before them nor the tables of spark_trail_bursts
 * after them (0x8009FC60) are tied to them by alignment.
 * Candidates: spark_trail_bursts, the likely one: it reads the first, and cutscene_create_pipe_stream of arc_stream_light_and_shot_effects indexes the
 * second by the same kind as the tables that spark_trail_bursts defines. model_4b_facing, which links between actor_electric_shock
 * and spark_trail_bursts without .rodata, or an object that holds only data, is not ruled out.
 * Read by: spark_trail_bursts (gSparkJoint5Offset), arc_stream_light_and_shot_effects (gPipeStreamOrigins).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* A point in a joint's space that actor_get_joint_5_point of spark_trail_bursts passes to matrix_transform_offset. */
const Vec3f gSparkJoint5Offset = { 0.0f, -205.0f, 0.0f };
/* cutscene_create_pipe_stream computes the origin for kind 0 and reads
 * the other positions here. Three rows fit before the next table.
 * The reader leaves the index unchecked. */
const Vec3f gPipeStreamOrigins[3] = { { 0.0f, 0.0f, 0.0f }, { 2325.0f, 2915.0f, 904.0f }, { -1815.0f, 1412.0f,
    -3192.0f } };
