#include "types.h"

/*
 * Reviewed source unit: src/game/game_1A6300.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_single_function_units_up_to_256_bytes.md
 */

typedef struct Game1A6300WorldState {
    u8 pad0[0x2FC];
    f32 value2FC;
} Game1A6300WorldState;

extern SceneHeader *D_800B0DF0;
extern Game1A6300WorldState *D_800DBFF0;

s32 func_15178E50(s32 arg0) {
    if (D_800B0DF0->unk_14 == 1) {
        s32 value = (s32) D_800DBFF0->value2FC;
        if (D_800B0DF0->threshold < value) {
            return 1;
        }
    }
    return 0;
}
