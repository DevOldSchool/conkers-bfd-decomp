#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x8008F980-0x8008FA68 (232 bytes, placed with the eight zero
 * bytes up to 0x8008FA70) and .rodata 0x800A8DF0-0x800A8F50 (352 bytes).
 * Original file unknown. Both pieces belong to the particle emitter code that is mapped as game_1D5FD0,
 * game_1D6510 and game_1D6570. The .data follows game_1D5FD0's placed table gScatterEffectEmitCallbacks without a gap, and
 * the references of the three units share its 16-byte blocks: gScatterEffectTestCallbacks (game_1D5FD0) and D_8008F984
 * (game_1D6510), then D_8008F9A4 (game_1D6570) in the block of that table's last entry. The .rodata records,
 * which the presets here point at, stand directly before the literals of game_1D5FD0 (0x800A8F50) and of
 * game_1D6570 (0x800A8F58). So the data layout shows one original object mapped as those three units; no
 * single one of them can hold this data as they stand. The code does not decide it: game_1D5FD0 and
 * game_1D6510 each end on a 16-byte address, so no padding would separate them as objects of their own either.
 * Candidates: that one object. For gGroundPointCallbacks, which starts on a 16-byte address, also a later object up to
 * game_1D9F10, none of which reads it. The unit boundaries are not changed here.
 * Read by: game_1D5FD0 (gScatterEffectTestCallbacks), game_1D6510 (D_8008F984), game_1D6570 (the rest; the records through the
 * presets).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

void func_15012020(s32, s32);
void bubble_emitter_create_for_zone(Zone *, s32);
void func_151A90C0(s32, s32);
void ground_point_create_flame(Vec3f *, s32, s32, u8, s32);
void ground_point_create_splat(f32 *, s32, u8 *, u8, s32);

/* The test callback of an emitter: scatter_effect_update of game_1D5FD0 calls gScatterEffectTestCallbacks[testCallback] with the effect unless
 * testCallback is -1. One entry is the space before the next table; it may be entry 0 of that table.
 * The types of the three callback tables are in include/game_effects.h, each the call its one reader makes. */
Game1D5FD0TestCallback gScatterEffectTestCallbacks[1] = { NULL };
/* func_151A9060 of game_1D6510 calls D_8008F984[callbackIndex] with the effect and the index; it lets only indices 0
 * to 7 through and uses no result, and the three callees return none. The callees do not agree on the first
 * parameter (func_151A90C0 and func_15012020 declare an s32, bubble_emitter_create_for_zone a Zone *), so the table has the reader's
 * effect pointer there and every entry is cast. */
Game1D6510Callback D_8008F984[8] = {
    (Game1D6510Callback)func_151A90C0, (Game1D6510Callback)func_151A90C0, (Game1D6510Callback)func_151A90C0,
    (Game1D6510Callback)func_151A90C0, (Game1D6510Callback)func_151A90C0, (Game1D6510Callback)func_151A90C0,
    (Game1D6510Callback)bubble_emitter_create_for_zone, (Game1D6510Callback)func_15012020,
};
/* Three particle kinds; func_151A91AC copies them and takes one at random. */
Game1D6570Choices D_8008F9A4 = { { 15, 16, 17 } };
/* The nine presets of func_151A9390, which lets only numbers below 9 through: two rates, a light colour and
 * its settings, and the emitter record. */
Game1D6570Preset D_8008F9AC[9] = {
    { 0.31f, 0.33900002f, 255, 200, 100, 6, 12, { 0 }, D_800A8DF0 },
    { 9.867606e-06f, 1.0790705e-05f, 255, 200, 100, 6, 12, { 0 }, D_800A8E1C },
    { 9.867606e-06f, 1.0790705e-05f, 255, 200, 100, 6, 12, { 0 }, D_800A8E1C },
    { 3.573e-05f, 2.592e-05f, 255, 200, 100, 6, 12, { 0 }, D_800A8E48 },
    { 2.492e-05f, 2e-05f, 255, 194, 94, 6, 13, { 0 }, D_800A8E74 },
    { 1.456e-05f, 1.044e-05f, 255, 194, 94, 6, 13, { 0 }, D_800A8EA0 },
    { 3.7e-07f, 7.4e-07f, 255, 194, 94, 6, 13, { 0 }, D_800A8ECC },
    { 1.27e-06f, 9.1e-07f, 255, 194, 94, 6, 13, { 0 }, D_800A8EF8 },
    { 7.143e-05f, 5.639e-05f, 255, 194, 94, 6, 13, { 0 }, D_800A8F24 },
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
const Game1D6570Emitter D_800A8DF0[1] = { { 1.0f, 1.0f, 0.0f, 0.0f, 50, 0, 50, 0, 255, 0, 1, 255, 1.0f, 0.0f, 0 } };
const Game1D6570Emitter D_800A8E1C[1] = { { 0.80100006f, 0.901f, 0.906f, 0.702f, 16, 50, 50, 50, 80, 120, 20, 12, 0.1f, 0.29900002f, 0 } };
const Game1D6570Emitter D_800A8E48[1] = {
    { 0.499f, 0.79700005f, 0.80600005f, 0.508f, 10, 50, 50, 25, 80, 150, 16, 15, 0.10700001f, 0.252f, 0 },
};
const Game1D6570Emitter D_800A8E74[1] = {
    { 0.814f, 0.69500005f, 0.32200003f, 0.54200006f, 10, 69, 60, 25, 80, 120, 16, 15, 0.08400001f, 0.29500002f, 0 },
};
const Game1D6570Emitter D_800A8EA0[1] = {
    { 1.003f, 1.291f, 1.3050001f, 1.1680001f, 10, 50, 34, 20, 80, 120, 20, 12, 0.279f, 0.30100003f, 0 },
};
const Game1D6570Emitter D_800A8ECC[1] = { { 1.322f, 1.7500001f, 1.238f, 1.108f, 4, 91, 60, 40, 100, 100, 30, 8, 0.106000006f, 0.305f, 0 } };
const Game1D6570Emitter D_800A8EF8[1] = { { 1.141f, 1.087f, 1.5400001f, 0.688f, 46, 74, 35, 25, 100, 100, 30, 8, 0.037f, 0.09900001f, 0 } };
const Game1D6570Emitter D_800A8F24[1] = {
    { 0.41700003f, 0.48900002f, 0.38000003f, 0.344f, 30, 120, 49, 25, 100, 100, 15, 17, 0.09f, 0.05f, 0 },
};
