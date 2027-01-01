#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/rendering/upright_sprite_draw.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/rendering/upright_sprite_draw.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/rendering/upright_sprite_draw/upright_sprite_draw.s")
