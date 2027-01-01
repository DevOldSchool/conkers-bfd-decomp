#include "types.h"

/*
 * Reviewed source unit: src/game/system/memory_fill_bytes.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_units_up_to_64_bytes.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/system/memory_fill_bytes.s; this
 * GLOBAL_ASM line is kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/system/memory_fill_bytes/memory_fill_bytes.s")
