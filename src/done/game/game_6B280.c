#include "types.h"

/*
 * Reviewed source unit: src/game/game_6B280.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

typedef struct Game6B280Entry {
    s16 x;
    s16 y;
    s16 z;
    u16 flags;
    u32 rsq;
    s16 unk_C;
    s16 xmax;
    s16 xmin;
    s16 unk_12;
} Game6B280Entry;

extern Game6B280Entry *D_800C6650;
extern u32 D_800C6654;

void func_1503DDD0(s32 arg0) {
    if (arg0 >= 0 && (u32)arg0 < D_800C6654) {
        D_800C6650[arg0].flags = 2;
        // RULE-EXCEPTION: reuse, arg0 becomes the scan index at 0x1503DE18 (addiu $a0,$v0,-1); a separate local scores 35
        arg0 = D_800C6654 - 1;
        while (D_800C6654 != 0 && (D_800C6650[arg0].flags & 2)) {
            D_800C6654--;
            arg0--;
        }
    }
}
