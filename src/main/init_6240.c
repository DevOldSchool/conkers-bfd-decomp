#include "types.h"

/*
 * Reviewed source unit: src/main/init_6240.c
 * Boundary evidence: docs/evidence/boundaries/main/main_handwritten_family_boundaries.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The image and the objdiff candidate
 * assemble the maintained src/main/init_6240.s; these GLOBAL_ASM lines are
 * kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/main/main_maintained_assembly.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/main/init_6240/func_80006240.s")
#pragma GLOBAL_ASM("asm/nonmatchings/main/init_6240/inflate_unpack_stream.s")
#pragma GLOBAL_ASM("asm/nonmatchings/main/init_6240/inflate_read_blocks.s")
#pragma GLOBAL_ASM("asm/nonmatchings/main/init_6240/inflate_read_block.s")
#pragma GLOBAL_ASM("asm/nonmatchings/main/init_6240/inflate_read_dynamic_block.s")
#pragma GLOBAL_ASM("asm/nonmatchings/main/init_6240/inflate_copy_stored_block.s")
#pragma GLOBAL_ASM("asm/nonmatchings/main/init_6240/inflate_read_fixed_block.s")
#pragma GLOBAL_ASM("asm/nonmatchings/main/init_6240/inflate_build_decode_table.s")
#pragma GLOBAL_ASM("asm/nonmatchings/main/init_6240/inflate_decode_symbols.s")
#pragma GLOBAL_ASM("asm/nonmatchings/main/init_6240/inflate_build_fixed_tables.s")
