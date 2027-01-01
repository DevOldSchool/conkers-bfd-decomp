#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/rendering/vertex_waves.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_entry_families.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/rendering/vertex_waves.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/rendering/vertex_waves/vertex_wave_heights_per_vertex.s")

#pragma GLOBAL_ASM("asm/nonmatchings/rendering/vertex_waves/vertex_wave_heights.s")
#pragma GLOBAL_ASM("asm/nonmatchings/rendering/vertex_waves/vertex_wave_colours.s")
#pragma GLOBAL_ASM("asm/nonmatchings/rendering/vertex_waves/vertex_wave_colours_per_vertex.s")
#pragma GLOBAL_ASM("asm/nonmatchings/rendering/vertex_waves/vertex_wave_normals_per_vertex.s")
/* Semantic candidate only; the raw entry consumes live registers and tail-jumps. */
#pragma GLOBAL_ASM("asm/nonmatchings/rendering/vertex_waves/vertex_wave_cosine.s")
