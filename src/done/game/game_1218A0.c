#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1218A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

s32 func_1509BE40(s32, s32, s32, ...);
s32 func_1509BFB0(s32, s32, s32, ...);
void func_15124B18(void *);

void func_150F43F0(struct108 *arg0) {
    if (arg0->unk23E == 0x3B) {
        func_1509BFB0(0, 0x405C, 1);
        if (arg0->unk2C != 0x100 && arg0->unk6C8 == 0) {
            if (func_15123934(arg0, 8, 0, 0, 0) != 0) {
                arg0->unk84 |= 0x300000;
                arg0->unk84 &= ~4;
                arg0->unk1B4 = 1;
                arg0->unk1E0 = 3;
                func_15124B18(arg0);
            }
            arg0->unk134 = 0;
            arg0->unk348 = 125.0f;
            arg0->unk34C = 125.0f;
            arg0->unk374 = 220.0f;
            arg0->unk190 = 30.0f;
        } else {
            arg0->unk190 = 0.0f;
        }
    } else if (arg0->unk2C == 8 && arg0->unk6C8 == 0) {
        func_151239CC(arg0, 0);
        func_1509BFB0(0, 0x405C, 0);
    }
    if (func_1509BE40(1, 0x4054, 6, 0x9000) != 0 &&
        func_1509BE40(1, 0x405E, 6, 0x9000) == 0) {
        arg0->unk84 |= 0x80000000;
        return;
    }
    arg0->unk84 &= 0x7FFFFFFF;
}
