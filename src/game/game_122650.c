#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_122650.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_multi_function_units.md
 */

/* This unit's complete .data section, 0x80088B40-0x80088B45 plus end-of-object
 * padding to 0x80088B50. game_3BA70 and game_3E620 also write D_80088B40.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 D_80088B40 = 0;
u8 D_80088B44 = 0;

void func_150F51A0(s32 arg0, s32 arg1) {
    D_80088B40 = 1;
}
s32 func_150F51BC(void) {
    if (D_80088B40 != 0) {
        D_80088B40 = 0;
        return 1;
    }
    return 0;
}
void sound_play_with_pan(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void level_w3_horror_intro_update(s32 arg0) {
    s32 state = D_800CC454 & 0x1F;

    if ((state == 3) || (state == 4)) {
        if (gFrameTicks < D_80088B44) {
            if (gCutsceneState[0] == 1) {
                return;
            }
            D_80088B44 -= gFrameTicks;
        } else {
            D_80088B44 = (random_u32() & 0x3F) + 0xC0;
            sound_play_with_pan(
                0xF,
                0x4650,
                ((random_u32() & 0x3F) + 0x20) & 0xFF,
                0,
                0
            );
        }
    }
}
