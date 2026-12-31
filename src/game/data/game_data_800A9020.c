#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800A9020-0x800A9268 (584 bytes, placed with the eight zero
 * bytes up to 0x800A9270).
 * Original file unknown. The six tables are one object's whole .rodata: they start on a 16-byte address where
 * the literals of actor_liquid_spray end, and eight zero bytes after the last one reach the 16-byte address where
 * the placed .rodata of climb_rope_and_rider starts. The tables of the two readers interleave, and both index the
 * first one, so they are not two objects' tables one after the other.
 * Candidates: surface_splash_trails and splash_drops_and_beam_scale as one original object; either of the two, with the other
 * reading its tables as externs; or body_drip_stop, which links before them and reads none of it. Neither
 * reader has literals of its own.
 * Read by: surface_splash_trails (surface_splash_create, surface_splash_emit_trail), splash_drops_and_beam_scale (surface_splash_emit_drop).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* A kind selects two burst ranges and styles, then a ripple.
 * Kind 4 skips both bursts but still selects ripple 0. */
const SurfaceSplashSelection gSurfaceSplashSelections[6] = {
    { 0, 0, 0, 0, 0 },
    { 1, 1, 1, 1, 0 },
    { 2, 2, 2, 2, 0 },
    { 3, 3, 3, 3, 0 },
    { -1, -1, -1, -1, 0 },
    { 4, 4, 4, 4, 0 },
};
/* The first burst of each kind. The rows of this table and of the three after it are the ones the
 * selection rows name, 0 to 4. */
const SurfaceSplashRange gSurfaceSplashTrailRanges[5] = { { 10.0f, 10, 0 }, { 6.0f, 8, 4 }, { 8.0f, 10, 5 },
    { 6.0f, 7, 2 }, { 3.0f, 3, 2 } };
/* The particle style of the first burst (surface_splash_emit_trail). */
const SurfaceSplashTrailStyle gSurfaceSplashTrailStyles[5] = {
    { 120, 0, -45, 30, { 0 }, 10.0f, 0.0f, 6, 0, 300, 0, 5.0f, 0.0f, 1.0f, 0.0f, 1.0f },
    { 100, 40, -50, 13, { 0 }, 13.99f, 3.04f, 3, 2, 45, 25, 5.0499997f, 1.1999999f, 0.9f, 0.2f, 0.5f },
    { 100, 40, -63, 8, { 0 }, 17.23f, 7.3599997f, 4, 2, 80, 50, 6.0f, 1.0f, 0.765f, 0.15f, 0.4f },
    { 100, 40, -46, 11, { 0 }, 9.48f, 1.55f, 3, 2, 60, 30, 3.82f, 2.3799999f, 0.583f, 0.12f, 0.5f },
    { 120, 120, -63, 20, { 0 }, 9.0f, 3.0f, 4, 1, 60, 30, 4.49f, 1.4499999f, 0.583f, 0.12f, 0.5f },
};
/* The second burst of each kind. */
const SurfaceSplashRange gSurfaceSplashDropRanges[5] = { { 10.0f, 10, 0 }, { 10.0f, 15, 10 }, { 10.0f, 15, 5 },
    { 10.0f, 15, 5 }, { 5.0f, 15, 10 } };
/* The emitter of the second burst (surface_splash_emit_drop of splash_drops_and_beam_scale). The first four bytes of a row, 0, 10, 0
 * and 25 in every row, are not read. */
const SurfaceSplashDropStyle gSurfaceSplashDropStyles[5] = {
    { { 0, 10, 0, 25 }, -63, 50, 5.19f, 9.849999f, 40, 30, 100, 155, { 0 }, 49.0f, 105.5f, -1.0780001f,
      0.49400002f, 1.0f },
    { { 0, 10, 0, 25 }, -48, 4, 7.0699997f, 3.9099998f, 50, 20, 100, 100, { 0 }, 39.5f, 65.0f, -0.57000005f,
      0.07f, 0.4f },
    { { 0, 10, 0, 25 }, -61, 8, 6.99f, 3.76f, 50, 20, 100, 100, { 0 }, 40.0f, 70.0f, -0.61f, 0.07f, 0.4f },
    { { 0, 10, 0, 25 }, -53, 6, 7.0699997f, 3.9099998f, 50, 20, 100, 100, { 0 }, 40.0f, 60.0f, -0.57000005f,
      0.07f, 0.4f },
    { { 0, 10, 0, 25 }, -63, 20, 7.0699997f, 3.9099998f, 50, 20, 100, 155, { 0 }, 45.0f, 70.0f, -0.57000005f,
      0.07f, 0.4f },
};
/* The camera shake; every selection row names row 0, so one row. */
const SurfaceSplashRipple gSurfaceSplashRipples[1] = { { 60.0f, 75, { 0 }, 0.1f } };
