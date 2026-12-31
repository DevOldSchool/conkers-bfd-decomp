#include "types.h"

/*
 * Reviewed source unit: src/game/rendering/shadow_receivers.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/rendering/shadow_receivers.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/rendering/shadow_receivers/shadow_emit_level_receivers.s")
#pragma GLOBAL_ASM("asm/nonmatchings/rendering/shadow_receivers/shadow_emit_placed_receivers.s")
#pragma GLOBAL_ASM("asm/nonmatchings/rendering/shadow_receivers/shadow_transform_receiver_vertex.s")
