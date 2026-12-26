#include "types.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_112F90.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

f32 func_15047C00(f32);
f32 func_15047D60(f32);
void func_150E4514(s32);
s32 guRandom(void);
void func_150E1AB0(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32,
                  s16, u16, s8, s16, s16, void *, u8, u8, s32, u8, u8,
                  f32, f32, f32, f32, f32, f32);
/* This unit's complete .data section, 0x80088A00-0x80088A08 plus end-of-object
 * padding to 0x80088A10.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
/* Unreferenced by native code: one zero word before the state flag. */
u32 D_80088A00[1] = { 0 };
s32 D_80088A04 = 0;

void func_150E5AE0(void) {
    f32 height1;
    f32 height2;
    f32 radians1;
    f32 radians2;
    f32 x1;
    f32 z1;
    f32 x2;
    f32 z2;
    s32 angleInt1;
    s32 angleInt2;
    s32 count;
    s32 chance;
    s32 i;

    if (D_80088A04 == 1) {
        D_800D9A10 += gFrameTicks;
        if (D_800D9A10 > 130) {
            D_800D9A10 = -(guRandom() % 30);
        }
        if (D_800D9A10 > 30) {
            if (D_800D9A14 < D_800D9A0C) {
                D_800D9A14 += gFrameTicks * 2;
            }
        } else if (gFrameTicks < D_800D9A14) {
            D_800D9A14 -= gFrameTicks;
        } else {
            D_80088A04 = 0;
            D_800D9A14 = 0;
        }
        count = (D_800D9A14 + 10) / 10;
        chance = D_800D9A14 + 1;
        func_150E4514(D_800D9A14);
        for (i = 0; i < count; i++, chance -= 10) {
            // RULE-EXCEPTION: interchangeable, the reference tests the remainder as bnel t8,s3 at
            // 0x150E5C48 (subtract-compare); `% 11 == chance` scores 165, `!(a - b)` and `(a ^ b) == 0` also score 0
            if (chance >= 10 || guRandom() % 11 - chance == 0) {
                angleInt1 = (guRandom() % D_800D9A08) * 2 - D_800D9A08 + D_800D9A04;
                angleInt2 = (guRandom() % D_800D9A08) * 2 - D_800D9A08 + D_800D9A04;
                height2 = (f32) (guRandom() % 200);
                height1 = (f32) (guRandom() % 200) + height2 - 100.0f;
                if ((f32) angleInt2 - 5.0f < (f32) angleInt1 &&
                    (f32) angleInt1 < (f32) angleInt2 + 5.0f) {
                    height1 += 150.0f;
                    height2 += 150.0f;
                }
                if (guRandom() % 2) {
                    angleInt1 += 180.0f;
                } else {
                    angleInt2 += 180.0f;
                }
                radians1 = (f32) angleInt1 * 0.017453292f;
                x1 = func_15047D60(radians1) * 3000.0f;
                z1 = func_15047C00(radians1) * 3000.0f;
                radians2 = (f32) angleInt2 * 0.017453292f;
                x2 = func_15047D60(radians2) * 3000.0f;
                z2 = func_15047C00(radians2) * 3000.0f;
                x1 += gCameras->position.x;
                height1 += gCameras->position.y;
                z1 += gCameras->position.z;
                x2 += gCameras->position.x;
                height2 += gCameras->position.y;
                z2 += gCameras->position.z;
                func_150E1AB0(0, x1, height1, z1, x2, height2, z2,
                              160.0f, 10.0f, 4.0f, 360.0f, 15, 0x43, 0, 0, 0, 0, 0, 0, -1, 0, 0,
                              0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            }
        }
    }
}
