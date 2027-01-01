#include "types.h"

/*
 * Reviewed source unit: src/game/rendering/sky_visible_points.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/rendering/sky_visible_points.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/rendering/sky_visible_points/sky_emit_visible_points.s")
