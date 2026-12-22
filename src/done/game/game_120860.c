#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_120860.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 */

extern struct108 *D_800DBFF0;

typedef struct Game120860Flags {
    u8 pad0[0x4F];
    u8 bits : 7;
    u8 flag : 1;
} Game120860Flags;

void func_150F33B0(Game120860Flags *arg0) {
    if (D_800DBFF0->position.z < -2000.0f) {
        arg0->flag = 0;
        return;
    }
    arg0->flag = 1;
}

void func_150F33F8(s32 arg0) {
    if (D_800DBFF0[arg0].position.z < -2100.0f) {
        if (D_800DBFF0[arg0].position.y > 840.0f) {
            *D_800D9A40 |= 1 << arg0;
            return;
        }
        *D_800D9A40 &= ~(1 << arg0);
    }
}
