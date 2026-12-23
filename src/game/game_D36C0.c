#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_D36C0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_entry_families.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/game_D36C0.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/game_D36C0/func_150A6210.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_D36C0/func_150A6354.s")

#pragma GLOBAL_ASM("asm/nonmatchings/game_D36C0/func_150A6360.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_D36C0/func_150A6500.s")
typedef struct GameD36C0CodeEntry {
    u16 byte_offset;
    s16 bit_index;
} GameD36C0CodeEntry;

typedef struct GameD36C0TreeNode {
    s16 value;
    s16 zero_offset;
    s16 one_offset;
} GameD36C0TreeNode;

#pragma GLOBAL_ASM("asm/nonmatchings/game_D36C0/func_150A6760.s")
