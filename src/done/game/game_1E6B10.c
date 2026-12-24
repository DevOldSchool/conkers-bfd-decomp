#include "types.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1E6B10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */


/* The payload of the model whose growth func_151B9660 sets. */
typedef struct Game1E6B10Payload {
    u8 unk_00[0x18];
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
} Game1E6B10Payload;

void func_151B9660(ModelEffect *arg0) {
    ((Game1E6B10Payload *)(arg0 + 1))->unk_18 = 5.0f;
    ((Game1E6B10Payload *)(arg0 + 1))->unk_1C = 9.256801f;
    ((Game1E6B10Payload *)(arg0 + 1))->unk_20 = 0.005399999f;
}
