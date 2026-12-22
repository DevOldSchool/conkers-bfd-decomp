#include "types.h"

/*
 * Reviewed source unit: src/game/game_E2DA0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

typedef struct GameE2DA0Output {
    s16 type;
    u16 value;
} GameE2DA0Output;

extern u8 D_800C35EA[2];
extern u16 D_800CC34A;

GameE2DA0Output *func_150B58F0(GameE2DA0Output *arg0, s32 arg1) {
    if (D_800C35EA[0] == 1) {
        return arg0;
    }
    arg0->type = 0x1A;
    arg0->value = *(u16 *)((u8 *)&D_800CC34A + arg1 * 0x32C);
    return arg0 + 1;
}
