#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_15B960.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

f32 func_15047D60(f32);
f32 func_15047C00(f32);

void func_1512E4B0(void *arg0) {
    s16 angle;
    f32 temp_ft2;
    u8 *temp_v0;
    f32 temp_fa0;
    register s32 var_a1;
    struct108 *state;

    state = arg0;
    var_a1 = 0;
    if (state->unk23D == 3) {
        var_a1 = 1;
    }
    temp_v0 = (u8 *)&D_800CC2D0[var_a1];
    state->unk2BC.x = *(f32 *)(temp_v0 + 0x14);
    state->unk2BC.y = *(f32 *)(temp_v0 + 0x18) + 150.0f;
    state->unk2BC.z = *(f32 *)(temp_v0 + 0x1C);
    angle = -*(s16 *)(temp_v0 + 0x2E4);
    angle += *(f32 *)(temp_v0 + 0x40) * 10.0f;
    temp_fa0 = ((f32)angle * D_800A3730) / 1800.0f;
    temp_ft2 = func_15047D60(temp_fa0) * 60.0f;
    state->position.x = state->unk2BC.x - temp_ft2;
    state->position.y = state->unk2BC.y;
    state->position.z = state->unk2BC.z - (func_15047C00(temp_fa0) * 60.0f);
}
