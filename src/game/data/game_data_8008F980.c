#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x8008F980-0x8008FA68 (232 bytes, placed with the eight zero
 * bytes up to 0x8008FA70) and .rodata 0x800A8DF0-0x800A8F50 (352 bytes).
 * Original file unknown. Both pieces belong to the particle emitter code that is mapped as scatter_effect,
 * zone_scatter_dispatch and scatter_quads_and_beams. The .data follows scatter_effect's placed table gScatterEffectEmitCallbacks without
 * a gap, and
 * the references of the three units share its 16-byte blocks: gScatterEffectTestCallbacks (scatter_effect) and
 * gZoneScatterCallbacks
 * (zone_scatter_dispatch), then gScatterGroundQuadTextures (scatter_quads_and_beams) in the block of that table's last entry. The
 * .rodata records,
 * which the presets here point at, stand directly before the literals of scatter_effect (0x800A8F50) and of
 * scatter_quads_and_beams (0x800A8F58). So the data layout shows one original object mapped as those three units; no
 * single one of them can hold this data as they stand. The code does not decide it: scatter_effect and
 * zone_scatter_dispatch each end on a 16-byte address, so no padding would separate them as objects of their own either.
 * Candidates: that one object. For gGroundPointCallbacks, which starts on a 16-byte address, also a later object up to
 * climb_rope_and_rider, none of which reads it. The unit boundaries are not changed here.
 * Read by: scatter_effect (gScatterEffectTestCallbacks), zone_scatter_dispatch (gZoneScatterCallbacks), scatter_quads_and_beams (the
 * rest; the records through the
 * presets).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

void zone_create_smoke_vent_scatter(s32, s32);
void bubble_emitter_create_for_zone(Zone *, s32);
void zone_create_ground_quad_scatter(s32, s32);
void ground_point_create_flame(Vec3f *, s32, s32, u8, s32);
void ground_point_create_splat(f32 *, s32, u8 *, u8, s32);

/* The test callback of an emitter: scatter_effect_update of scatter_effect calls gScatterEffectTestCallbacks[testCallback] with the effect unless
 * testCallback is -1. One entry is the space before the next table; it may be entry 0 of that table.
 * The types of the three callback tables are in include/game_effects.h, each the call its one reader makes. */
ScatterTestCallback gScatterEffectTestCallbacks[1] = { NULL };
/* zone_dispatch_scatter passes a zone and an index from 0 through 7.
 * The zone constructors for ground quads and smoke vents declare the first
 * argument as s32. The bubble constructor declares a Zone pointer. The table
 * uses the caller's type and casts each entry. */
ZoneScatterCallback gZoneScatterCallbacks[8] = {
    (ZoneScatterCallback)zone_create_ground_quad_scatter, (ZoneScatterCallback)zone_create_ground_quad_scatter,
     (ZoneScatterCallback)zone_create_ground_quad_scatter,
    (ZoneScatterCallback)zone_create_ground_quad_scatter, (ZoneScatterCallback)zone_create_ground_quad_scatter,
     (ZoneScatterCallback)zone_create_ground_quad_scatter,
    (ZoneScatterCallback)bubble_emitter_create_for_zone, (ZoneScatterCallback)zone_create_smoke_vent_scatter,
};
/* Three particle kinds; scatter_emit_ground_quad copies them and takes one at random. */
ScatterQuadTextures gScatterGroundQuadTextures = { { 15, 16, 17 } };
/* Each of the nine presets supplies two rates, the light color and
 * settings, and a pointer to the beam settings. */
RisingBeamScatterPreset gRisingBeamScatterPresets[9] = {
    { 0.31f, 0.33900002f, 255, 200, 100, 6, 12, { 0 }, gRisingBeamSettings0 },
    { 9.867606e-06f, 1.0790705e-05f, 255, 200, 100, 6, 12, { 0 }, gRisingBeamSettings1And2 },
    { 9.867606e-06f, 1.0790705e-05f, 255, 200, 100, 6, 12, { 0 }, gRisingBeamSettings1And2 },
    { 3.573e-05f, 2.592e-05f, 255, 200, 100, 6, 12, { 0 }, gRisingBeamSettings3 },
    { 2.492e-05f, 2e-05f, 255, 194, 94, 6, 13, { 0 }, gRisingBeamSettings4 },
    { 1.456e-05f, 1.044e-05f, 255, 194, 94, 6, 13, { 0 }, gRisingBeamSettings5 },
    { 3.7e-07f, 7.4e-07f, 255, 194, 94, 6, 13, { 0 }, gRisingBeamSettings6 },
    { 1.27e-06f, 9.1e-07f, 255, 194, 94, 6, 13, { 0 }, gRisingBeamSettings7 },
    { 7.143e-05f, 5.639e-05f, 255, 194, 94, 6, 13, { 0 }, gRisingBeamSettings8 },
};
/* ground_points_run_callback calls gGroundPointCallbacks[kind] when a particle lands. Two entries are the two code addresses before the zero
 * bytes; the reader does not bound the index. The callees agree on the s32 second, u8 fourth and s32 fifth
 * parameter. They do not agree on the first (ground_point_create_splat an f32 *, ground_point_create_flame a Vec3f *) and the third
 * (ground_point_create_splat a u8 *, ground_point_create_flame an s32), where the table has what the reader passes (an f32 * and an s32), so
 * each entry is cast. */
Game1D6570LandCallback gGroundPointCallbacks[2] = {
    (Game1D6570LandCallback)ground_point_create_splat, (Game1D6570LandCallback)ground_point_create_flame,
};

/* The emitter records of the presets, each the target of one pointer (presets 1 and 2 share the second).
 * No code names them. */
const RisingBeamScatterSettings gRisingBeamSettings0[1] = { { 1.0f, 1.0f, 0.0f, 0.0f, 50, 0, 50, 0, 255, 0, 1, 255,
    1.0f, 0.0f, 0 } };
const RisingBeamScatterSettings gRisingBeamSettings1And2[1] = { { 0.80100006f, 0.901f, 0.906f, 0.702f, 16, 50, 50,
    50, 80, 120, 20, 12, 0.1f, 0.29900002f, 0 } };
const RisingBeamScatterSettings gRisingBeamSettings3[1] = {
    { 0.499f, 0.79700005f, 0.80600005f, 0.508f, 10, 50, 50, 25, 80, 150, 16, 15, 0.10700001f, 0.252f, 0 },
};
const RisingBeamScatterSettings gRisingBeamSettings4[1] = {
    { 0.814f, 0.69500005f, 0.32200003f, 0.54200006f, 10, 69, 60, 25, 80, 120, 16, 15, 0.08400001f, 0.29500002f, 0 },
};
const RisingBeamScatterSettings gRisingBeamSettings5[1] = {
    { 1.003f, 1.291f, 1.3050001f, 1.1680001f, 10, 50, 34, 20, 80, 120, 20, 12, 0.279f, 0.30100003f, 0 },
};
const RisingBeamScatterSettings gRisingBeamSettings6[1] = { { 1.322f, 1.7500001f, 1.238f, 1.108f, 4, 91, 60, 40,
    100, 100, 30, 8, 0.106000006f, 0.305f, 0 } };
const RisingBeamScatterSettings gRisingBeamSettings7[1] = { { 1.141f, 1.087f, 1.5400001f, 0.688f, 46, 74, 35, 25,
    100, 100, 30, 8, 0.037f, 0.09900001f, 0 } };
const RisingBeamScatterSettings gRisingBeamSettings8[1] = {
    { 0.41700003f, 0.48900002f, 0.38000003f, 0.344f, 30, 120, 49, 25, 100, 100, 15, 17, 0.09f, 0.05f, 0 },
};
