#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_3F820.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_next_compact_units.md
 */

void guOrtho(void *, f32, f32, f32, f32, f32, f32, f32);

void func_15012370(void) {
    s32 i;
    f32 foo;

    i = 0;
    if (gViewLastIndex >= 0) {
        foo = 20000.0f;
        do {
            guOrtho(&D_800DCC10[i],
                    -(D_800BE628[i].width * 0.5f),
                    (D_800BE628[i].width * 0.5f),
                    -(D_800BE628[i].height * 0.5f),
                    D_800BE628[i].height * 0.5f,
                    1.0f, foo, 1.0f);
            i = (i + 1) & 0xFF;
        } while (gViewLastIndex >= i);
    }
}
void func_15012470(void) {
    D_80088750 = func_1518AADC(4, 0x12C, 0);
}
void *memcpy(void *, const void *, u32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);

void func_150124A0(void) {
    s32 row;
    s16 yaw;
    s16 pitch;
    f32 yawCos;
    f32 yawSin;
    TimedEffect *result;
    Vec3f hit;
    f32 pitchCos;
    f32 radius;
    f32 dirX;
    f32 dirY;
    f32 dirZ;
    s16 timer[3];

    for (row = 0; row < 3; row++) {
        s32 i;

        for (i = 0; i < 10; i++) {
            yaw = D_8009F920[row].angle + func_150ADA20() % 13U - 0x86;
            pitch = (func_150ADA20() & 0xF) - 10;
            yawCos = effect_cos_byte(yaw - 0x40);
            yawSin = effect_cos_byte(yaw);
            pitchCos = effect_cos_byte(pitch - 0x40);
            radius = effect_cos_byte(pitch);
            radius = 10.0f * radius;
            dirX = radius * yawCos;
            dirY = -10.0f * pitchCos;
            dirZ = radius * yawSin;
            if (func_150AC9C0(0.0f, 300.0f, 0.0f, dirX, dirY, dirZ, NULL, NULL,
                              &hit.x, &hit.y, &hit.z, NULL, NULL, NULL, 0.0f) == 0) {
                D_800DCA30[row][i].x = 0.0f;
                D_800DCA30[row][i].y = 0.0f;
                D_800DCA30[row][i].z = 0.0f;
            } else {
                D_800DCA30[row][i].x = hit.x * 0.97f;
                D_800DCA30[row][i].y = (hit.y - 300.0f) * 0.97f + 300.0f;
                D_800DCA30[row][i].z = hit.z * 0.97f;
            }
        }
    }
    timer[0] = 0x14;
    timer[1] = 0x32;
    timer[2] = 0;
    result = timer_callback_object_create_without_draw_callback(0x12C, -1, 7, 0, 0, 6, 0xFF, 0);
    if (result != NULL) {
        memcpy(result + 1, timer, 6);
    }
}
