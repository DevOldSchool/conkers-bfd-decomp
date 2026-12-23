#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_331B0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_330E0_33460.md
 */

void func_15124B18(void *arg0);

void func_15005D00(struct108 *arg0) {
    arg0->unk2C = 8;
    arg0->unk84 |= 0x300000;
    arg0->unk84 &= ~4;
    arg0->unk1B4 = 1;
    arg0->unk1E0 = 3;
    func_15124B18(arg0);
    arg0->unk134 = 0;
}
