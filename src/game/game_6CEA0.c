#include "types.h"

/*
 * Reviewed source unit: src/game/game_6CEA0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parser_actor_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1503FB40
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

s16 D_80084480 = 0;
extern s8 **D_800BE728;

void func_1503F9F0(s16 arg0, s16 *arg1, s16 *arg2) {
    /* The unit's .data half-word at 0x80084484 (evidence: docs/evidence/data-layout/game_unit_data.md). */
    static s16 D_80084484 = 5;
    s8 first;
    s8 second;
    s8 *entry;

    entry = D_800BE728[arg0];
    D_80084484--;
    if (D_80084484 != 0) {
        *arg1 = 0;
        *arg2 = 0;
        return;
    }
    first = entry[2];
    D_80084484 = 5;
    if ((first < -0x14) || (first > 0x14)) {
        *arg1 = first;
    } else {
        *arg1 = 0;
    }
    second = entry[3];
    if ((second < -0x14) || (second > 0x14)) {
        *arg2 = second;
    } else {
        *arg2 = 0;
    }
    entry[2] = 0;
    entry[3] = 0;
    *arg1 = (*arg1 < -1) ? -1 : (*arg1 > 1) ? 1 : *arg1;
    *arg2 = (*arg2 < -1) ? -1 : (*arg2 > 1) ? 1 : *arg2;
}
s32 D_80084488 = 0;
s32 D_8008448C = 0;
s8 D_80084490 = 0;
u8 D_80084494 = 0;
u8 D_80084498 = 0;
char D_8008449C[] = "ERROR";
extern f32 D_800C6850;

void func_1503FB08(void) {
    D_80084488 = 0;
    D_800C6850 = 0.0f;
    D_8008448C = 0;
    D_80084490 = 0x1E;
    D_80084494 = 0;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_6CEA0/func_1503FB40.s")
