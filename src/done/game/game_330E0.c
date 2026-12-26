#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_330E0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_330E0_33460.md
 */

typedef struct Game330E0State {
    u8 pad0[0x84];
    s32 unk84;
    u8 pad88[0x12C];
    s16 distancePreset;
    u8 pad1B6[0x2A];
    s16 allowedPresets;
} Game330E0State;

void func_15124B18(void *arg0);

void level_w2_tunnels_camera_init(Game330E0State *arg0) {
    arg0->unk84 |= 0x100000;
    arg0->unk84 &= ~4;
    arg0->distancePreset = 2;
    arg0->allowedPresets = 5;
    func_15124B18(arg0);
}
