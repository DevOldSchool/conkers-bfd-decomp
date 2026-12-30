#include "types.h"

/*
 * Reviewed source unit: src/main/init_71D0.c
 * Boundary evidence: docs/evidence/boundaries/main/main_handwritten_family_boundaries.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The image and the objdiff candidate
 * assemble the maintained src/main/init_71D0.s; these GLOBAL_ASM lines are
 * kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/main/main_maintained_assembly.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/main/init_71D0/__osExceptionPreamble_cached.s")
#pragma GLOBAL_ASM("asm/nonmatchings/main/init_71D0/exception_handle_fault.s")
#pragma GLOBAL_ASM("asm/nonmatchings/main/init_71D0/__osEnqueueThread.s")
#pragma GLOBAL_ASM("asm/nonmatchings/main/init_71D0/__osPopThread.s")
#pragma GLOBAL_ASM("asm/nonmatchings/main/init_71D0/__osDispatchThread.s")
#pragma GLOBAL_ASM("asm/nonmatchings/main/init_71D0/fault_draw_hex_word.s")
#pragma GLOBAL_ASM("asm/nonmatchings/main/init_71D0/exception_raise_syscall.s")
#pragma GLOBAL_ASM("asm/nonmatchings/main/init_71D0/fault_display_and_start_debugger.s")
