#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800A0010-0x800A0068 (88 bytes).
 * Original file unknown. The four tables belong to effects/sfx_w1_bee_cavern, the only unit linked between
 * actor_aim_mount and camera_update_bull_paddock and their only reader. They stand between that unit's literals: two literals of
 * view_drops_update at 0x800A0000 and eight zero bytes come before them, and the fifteen literals of
 * placed_object_interpolate_packed_path and actor_death_model_79_burst follow them directly.
 * An object writes its tables before all its literals, so the unit spans two original objects.
 * The second begins at view_drops_event or placed_object_update_paddock_spinner, the two functions
 * aligned to 16 bytes after view_drops_update. It holds these tables and the literals after them.
 * The unit stays together here and its literals remain unplaced.
 * Candidates: the second object inside effects/sfx_w1_bee_cavern.
 * Read by: effects/sfx_w1_bee_cavern (actor_death_model_79_burst).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* The model ids and scales of ten burst pieces, which actor_death_model_79_burst passes with their number, 10, to
 * model_effect_emit_each. */
const s32 gModel79DeathPieceModels[10] = { 198, 199, 200, 199, 200, 201, 202, 203, 204, 205 };
const f32 gModel79DeathPieceScales[10] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
/* The model id and scale of the one debris kind, which it passes with their number, 1, to model_effect_emit. */
const s32 gModel79DeathDebrisModels[1] = { 57 };
const f32 gModel79DeathDebrisScales[1] = { 1.0f };
