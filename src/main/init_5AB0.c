#include "types.h"

/*
 * Reviewed source unit: src/main/init_5AB0.c
 * Boundary evidence: docs/evidence/boundaries/main/main_handwritten_family_boundaries.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The image and the objdiff candidate
 * assemble the maintained src/main/init_5AB0.s; these GLOBAL_ASM lines are
 * kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/main/main_maintained_assembly.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/main/init_5AB0/paging_map_main_and_start.s")
#pragma GLOBAL_ASM("asm/nonmatchings/main/init_5AB0/paging_allocate_pool.s")
#pragma GLOBAL_ASM("asm/nonmatchings/main/init_5AB0/paging_mark_pool_free.s")
#pragma GLOBAL_ASM("asm/nonmatchings/main/init_5AB0/paging_handle_tlb_miss.s")
#pragma GLOBAL_ASM("asm/nonmatchings/main/init_5AB0/paging_invalidate_tlb_range.s")
