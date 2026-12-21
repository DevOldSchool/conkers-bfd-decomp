#include "types.h"

/*
 * Reviewed source unit: src/game/game_D36C0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_entry_families.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150A6210
 * - func_150A6354
 * - func_150A6360
 * - func_150A6500
 * - func_150A6760
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern f32 D_8009F6A0;
extern f32 D_800D35E0[2];
extern f32 D_800D9B20;

#pragma GLOBAL_ASM("asm/nonmatchings/game_D36C0/func_150A6210.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_D36C0/func_150A6354.s")
extern f32 D_800D9B20;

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

typedef struct GameD36C0TargetNode {
    s16 flags;
    u8 pad2[2];
    s16 alternate_offset;
    u8 pad6[6];
    s16 next_offset;
} GameD36C0TargetNode;

extern u8 *D_800BE5D0;
extern u8 *D_800BE5D4;
extern u8 *D_800BE5D8;
extern s16 D_800DBE30[];
extern u8 *D_800DBE48;

#pragma GLOBAL_ASM("asm/nonmatchings/game_D36C0/func_150A6760.s")
