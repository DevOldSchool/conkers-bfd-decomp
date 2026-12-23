#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x8009A220-0x8009A324 (260 bytes).
 * Original file unknown. The table stands 16 bytes after the last literal of
 * game_A28B0 (which ends at 0x8009A210) and is followed by 264 bytes that no
 * code reads; the 16 bytes before it are not read either, and neither run is
 * defined here.
 * Candidates: game_A9260, linked next without .rodata of its own, or an
 * object of its own; no unit linked near it refers to the table.
 * Read by: game_75E60 (func_150489B0), game_16EE20 (func_151423D8) and the
 * assembly unit game_D4450.
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* A quarter wave of 65 steps, from 1 down to 0. The readers mirror the index for the other three
 * quarters. */
const f32 D_8009A220[65] = {
    1.0f, 0.9996988f, 0.9987954f, 0.9972904f, 0.9951847f,
    0.9924795f, 0.9891765f, 0.9852775f, 0.9807852f, 0.9757021f,
    0.9700312f, 0.963776f, 0.9569403f, 0.9495281f, 0.941544f,
    0.9329928f, 0.9238795f, 0.9142097f, 0.9039892f, 0.8932243f,
    0.8819212f, 0.8700869f, 0.8577286f, 0.8448535f, 0.8314696f,
    0.8175848f, 0.8032075f, 0.7883464f, 0.7730104f, 0.7572088f,
    0.7409511f, 0.724247f, 0.7071067f, 0.6895405f, 0.6715589f,
    0.6531728f, 0.6343932f, 0.6152315f, 0.5956993f, 0.5758081f,
    0.5555702f, 0.5349976f, 0.5141027f, 0.4928981f, 0.4713967f,
    0.4496113f, 0.427555f, 0.4052413f, 0.3826834f, 0.359895f,
    0.3368898f, 0.3136817f, 0.2902846f, 0.2667127f, 0.2429801f,
    0.2191012f, 0.1950903f, 0.1709618f, 0.1467304f, 0.1224104f,
    0.0980171f, 0.0735645f, 0.0490676f, 0.0245412f, 0.0f,
};
