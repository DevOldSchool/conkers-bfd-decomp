#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1114C0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

f32 func_150484A0(f32, f32);
void func_1505D1C4(f32, f32, s32, s32, s32, u16, s32, s32);
extern f32 D_800A1050;

void func_150E4010(void *arg0) {
    u8 *temp_v0;

    temp_v0 = (u8 *)arg0 + 0x110;
    if (*(s32 *)((u8 *)arg0 + 0x1B4) != 0) {
        func_1505D1C4(*(f32 *)(temp_v0 + 0x30),
                      *(f32 *)(temp_v0 + 0x34),
                      *(s32 *)(temp_v0 + 0x38),
                      *(s32 *)(temp_v0 + 0xA4) | 0x60000,
                      -1,
                      (((u32)(func_150484A0(*(f32 *)(temp_v0 + 0x60),
                                            *(f32 *)(temp_v0 + 0x64)) *
                               D_800A1050) &
                        0xFFFF) -
                       0x4000) |
                          1,
                      0, 0);
    }
}
void func_151C3B0C(void *, f32, f32, f32, f32, u8, u8, u8);
extern f32 D_800A1054;

void func_150E411C(void *arg0) {
    func_151C3B0C(arg0, 0.35200003f, 0.70100003f, 0.56600004f, D_800A1054, 0xFF, 0xFF, 0xFF);
}
extern f32 D_800BE9A4;

s32 func_150E4174(void *arg0) {
    *(f32 *)((u8 *)arg0 + 0x2C) = (f32) ((*(f32 *)((u8 *)arg0 + 0x4C) * D_800BE9A4) + *(f32 *)((u8 *)arg0 + 0x2C));
    *(f32 *)((u8 *)arg0 + 0x30) = (f32) ((*(f32 *)((u8 *)arg0 + 0x54) * D_800BE9A4) + *(f32 *)((u8 *)arg0 + 0x30));
    return 1;
}
