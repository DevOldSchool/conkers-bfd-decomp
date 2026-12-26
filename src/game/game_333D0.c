#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_333D0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_330E0_33460.md
 */

typedef struct Game333D0State {
    u8 pad0[0x134];
    s32 angleOffsetPreset;
    u8 pad138[0x7C];
    s16 distancePreset;
    u8 pad1B6[0x2A];
    s16 allowedPresets;
} Game333D0State;

void func_15124B18(void *);

void func_15005F20(Game333D0State *arg0) {
    arg0->distancePreset = 3;
    arg0->allowedPresets = 0xF;
    func_15124B18(arg0);
    arg0->angleOffsetPreset = 1;
}
