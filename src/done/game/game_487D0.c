#include "types.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_487D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_record_transform_state_groups.md
 */

f32 func_15047C00(f32);
f32 func_15047D60(f32);
f32 func_15048A70(f32, f32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

extern f32 D_800BE6C0[4];
extern f32 D_800BE6D0[4];
extern u8 D_800BEAC0;
extern s32 D_800DBFF4;
extern u8 D_800DCD30[4][3];

void func_1501B320(s32 arg0) {
    f32 x;
    u8 *dir;
    f32 angle;
    f32 rate;
    f32 pitch;
    f32 y;
    f32 scale;
    f32 diff;
    f32 heading;
    s32 sign;

    if (D_800BEAC0 == 0) {
        if (D_800DBFF0[arg0].unk698 != 0) {
            rate = 0.1f;
        } else if (D_800DBFF4 != 0) {
            rate = 1.0f;
        } else {
            rate = 0.03f;
        }
        pitch = D_800DBFF0[arg0].unk388;
        heading = D_800DBFF0[arg0].unk380;
        if (pitch < 0.0f) {
            pitch += 360.0f;
        } else if (pitch >= 360.0f) {
            pitch -= 360.0f;
        }
        if (pitch > 180.0f) {
            pitch -= 360.0f;
        }
        diff = pitch - D_800BE6C0[arg0];
        D_800BE6C0[arg0] += diff * rate;
        diff = func_15048A70(D_800BE6D0[arg0], heading);
        D_800BE6D0[arg0] += rate * diff;
        if (D_800BE6D0[arg0] < 0.0f) {
            D_800BE6D0[arg0] += 360.0f;
        } else if (D_800BE6D0[arg0] >= 360.0f) {
            D_800BE6D0[arg0] -= 360.0f;
        }
        diff = func_15048A70(D_800BE6D0[arg0], heading);
        if (fabsf(diff) > 90.0f) {
            sign = (diff < 0) ? -1 : 1;
            D_800BE6D0[arg0] = heading - sign * 90.0f;
        }
        if (D_800BE6D0[arg0] < 0.0f) {
            D_800BE6D0[arg0] += 360.0f;
        } else if (D_800BE6D0[arg0] >= 360.0f) {
            D_800BE6D0[arg0] -= 360.0f;
        }
        angle = D_800BE6C0[arg0] * 0.017453292f;
        y = -func_15047D60(angle);
        scale = func_15047C00(angle);
        angle = D_800BE6D0[arg0] * 0.017453292f;
        x = func_15047D60(angle) * scale;
        scale = func_15047C00(angle) * scale;
        dir = D_800DCD30[arg0];
        dir[0] = (s8)(x * 127.0f);
        dir[1] = (s8)(y * 127.0f);
        dir[2] = (s8)(scale * 127.0f);
    }
}

void func_1501B640(s32 arg0) {
    func_1501B320(arg0);
}
