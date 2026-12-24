#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1114C0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

f32 func_150484A0(f32, f32);
void func_1505D1C4(f32, f32, s32, s32, s32, u16, s32, s32);

typedef struct Game1114C0Payload {
    u8 unk_00[0x30];
    f32 unk_30;
    f32 unk_34;
    s32 unk_38;
    u8 unk_3C[0x24];
    f32 unk_60;
    f32 unk_64;
    u8 unk_68[0x3C];
    s32 unk_A4;
} Game1114C0Payload;

void func_150E4010(void *arg0) {
    Game1114C0Payload *temp_v0;

    temp_v0 = (Game1114C0Payload *)((BeamEffect *)arg0 + 1);
    if (((Game1114C0Payload *)((BeamEffect *)arg0 + 1))->unk_A4 != 0) {
        func_1505D1C4(temp_v0->unk_30,
                      temp_v0->unk_34,
                      temp_v0->unk_38,
                      temp_v0->unk_A4 | 0x60000,
                      -1,
                      (((u32)(func_150484A0(temp_v0->unk_60,
                                            temp_v0->unk_64) *
                               10430.378f) &
                        0xFFFF) -
                       0x4000) |
                          1,
                      0, 0);
    }
}
void func_151C3B0C(void *, f32, f32, f32, f32, u8, u8, u8);

void func_150E411C(void *arg0) {
    func_151C3B0C(arg0, 0.35200003f, 0.70100003f, 0.56600004f, 0.22800002f, 0xFF, 0xFF, 0xFF);
}

s32 func_150E4174(BeamEffect *arg0) {
    arg0->width = (arg0->width + (arg0->unk_4C.x * D_800BE9A4));
    arg0->height = (arg0->height + (arg0->unk_4C.z * D_800BE9A4));
    return 1;
}
