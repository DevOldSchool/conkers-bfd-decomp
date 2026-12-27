#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800A0010-0x800A0068 (88 bytes).
 * Original file unknown. The four tables belong to effects/sfx_w1_bee_cavern, the only unit linked between
 * game_EB020 and game_EBD00 and their only reader. They stand between that unit's literals: two literals of
 * view_drops_update at 0x800A0000 and eight zero bytes come before them, and the fifteen literals of
 * func_150BE2E8 and func_150BE494 follow them directly. An object writes its tables before all its
 * literals, so the bytes show the unit as two original objects, the second starting at view_drops_event or
 * func_150BE210 (the two functions that start on 16-byte addresses after view_drops_update) and holding these
 * tables and the literals after them. The unit is not split here, and its literals are not placed.
 * Candidates: the second object inside effects/sfx_w1_bee_cavern.
 * Read by: effects/sfx_w1_bee_cavern (func_150BE494).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* The model ids and scales of ten burst pieces, which func_150BE494 passes with their number, 10, to
 * model_effect_emit_each. */
const s32 D_800A0010[10] = { 198, 199, 200, 199, 200, 201, 202, 203, 204, 205 };
const f32 D_800A0038[10] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
/* The model id and scale of the one debris kind, which it passes with their number, 1, to model_effect_emit. */
const s32 D_800A0060[1] = { 57 };
const f32 D_800A0064[1] = { 1.0f };
