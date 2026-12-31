#include "types.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/weapons/molehole_tracers.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

f32 cosf(f32);
f32 sinf(f32);
void shot_impacts_scatter_near_camera(s32);
s32 guRandom(void);
void shot_tracer_create(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32,
                  s16, u16, s8, s16, s16, void *, u8, u8, s32, u8, u8,
                  f32, f32, f32, f32, f32, f32);
/* This unit's complete .data section, 0x80088A00-0x80088A08 plus end-of-object
 * padding to 0x80088A10.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
/* Unreferenced by native code: one zero word before the state flag. */
u32 D_80088A00[1] = { 0 };
s32 gMoleholeTracersActive = 0;

void molehole_update_tracers(void) {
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

    if (gMoleholeTracersActive == 1) {
        gMoleholeTracerCycleTicks += gFrameTicks;
        if (gMoleholeTracerCycleTicks > 130) {
            gMoleholeTracerCycleTicks = -(guRandom() % 30);
        }
        if (gMoleholeTracerCycleTicks > 30) {
            if (gMoleholeTracerIntensity < gMoleholeTracerTargetIntensity) {
                gMoleholeTracerIntensity += gFrameTicks * 2;
            }
        } else if (gFrameTicks < gMoleholeTracerIntensity) {
            gMoleholeTracerIntensity -= gFrameTicks;
        } else {
            gMoleholeTracersActive = 0;
            gMoleholeTracerIntensity = 0;
        }
        count = (gMoleholeTracerIntensity + 10) / 10;
        chance = gMoleholeTracerIntensity + 1;
        shot_impacts_scatter_near_camera(gMoleholeTracerIntensity);
        for (i = 0; i < count; i++, chance -= 10) {
            // RULE-EXCEPTION: interchangeable, the reference tests the remainder as bnel t8,s3 at
            // 0x150E5C48 (subtract-compare); `% 11 == chance` scores 165, `!(a - b)` and `(a ^ b) == 0` also score 0
            if (chance >= 10 || guRandom() % 11 - chance == 0) {
                angleInt1 = (guRandom() % gMoleholeTracerSpreadDegrees) * 2 - gMoleholeTracerSpreadDegrees + gMoleholeTracerHeadingDegrees;
                angleInt2 = (guRandom() % gMoleholeTracerSpreadDegrees) * 2 - gMoleholeTracerSpreadDegrees + gMoleholeTracerHeadingDegrees;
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
                x1 = sinf(radians1) * 3000.0f;
                z1 = cosf(radians1) * 3000.0f;
                radians2 = (f32) angleInt2 * 0.017453292f;
                x2 = sinf(radians2) * 3000.0f;
                z2 = cosf(radians2) * 3000.0f;
                x1 += gCameras->position.x;
                height1 += gCameras->position.y;
                z1 += gCameras->position.z;
                x2 += gCameras->position.x;
                height2 += gCameras->position.y;
                z2 += gCameras->position.z;
                shot_tracer_create(0, x1, height1, z1, x2, height2, z2,
                              160.0f, 10.0f, 4.0f, 360.0f, 15, 0x43, 0, 0, 0, 0, 0, 0, -1, 0, 0,
                              0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            }
        }
    }
}
