#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_12B050.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups.md
 */

void *beam_effect_build_billboard_shifted(void *, s16);
void func_150FDC2C(BeamEffect *);

typedef struct Game12B050Cleanup {
    u8 pad0[0x14];
    f32 unk_14;
    f32 unk_18;
    u8 unk_1C[8];
    void *unk_24;
    void *resource;
    u8 pad2C[0x28];
    u16 sound1;
    u16 sound2;
} Game12B050Cleanup;

void *func_150FDBA0(BeamEffect *arg0, s16 arg1) {
    Vtx *temp_v0;

    temp_v0 = beam_effect_build_billboard_shifted(arg0, arg1);
    if (temp_v0 != 0) {
        temp_v0->v.tc[0] = (s16)(s32)((Game12B050Cleanup *)(arg0 + 1))->unk_14;
        temp_v0[1].v.tc[0] = (s16)(s32)((Game12B050Cleanup *)(arg0 + 1))->unk_18;
        temp_v0[2].v.tc[0] = (s16)(s32)((Game12B050Cleanup *)(arg0 + 1))->unk_18;
        temp_v0[3].v.tc[0] = (s16)(s32)((Game12B050Cleanup *)(arg0 + 1))->unk_14;
    }
    return temp_v0;
}
void sound_stop(u16);

void func_150FDC2C(BeamEffect *arg0) {
    Game12B050Cleanup *state = (Game12B050Cleanup *)(arg0 + 1);

    if (state->unk_24 != NULL) {
        effect_destroy(state->unk_24);
    }
    if (state->resource != NULL) {
        effect_destroy(state->resource);
    }
    if (state->sound1 != 0) {
        sound_stop(state->sound1);
    }
    if (state->sound2 != 0) {
        sound_stop(state->sound2);
    }
}

void func_150FDCAC(void *arg0) {
    func_150FDC2C(arg0);
    beam_effect_free_later(arg0);
}
void func_150FDCD8(void *arg0) {
    func_150FDC2C(arg0);
    beam_effect_free(arg0);
}
