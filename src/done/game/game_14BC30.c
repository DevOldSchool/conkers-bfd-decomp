#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_14BC30.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_table_runs.md
 */

void func_15114D24(void *, s32, s32, s16, s32, s32);
f32 func_15047D60(f32);

// settings: movement type in the high half, sound set (row of D_80089260) in the low half;
// unk_7C.w: started, unk_80.w: mode, unk_84.f: angle at the start, or the swing phase for types 10 to 13
void func_1511E780(PlacedObject *arg0) {
    f32 speed;
    s32 cue;
    s32 sfx;
    s32 state;
    f32 range;
    f32 rate;

    state = arg0->state & 3;
    cue = -1;
    if (arg0->unk_80.w == 1) {
        if (state == 0 || state == 1) {
            state = 2;
            cue = 0;
        }
        speed = 1.0f;
    } else if (arg0->unk_80.w == 0) {
        if (state == 3 || state == 2) {
            state = 1;
            cue = 1;
        }
        speed = -1.0f;
    } else {
        speed = 90.0f;
    }
    if (cue != -1) {
        sfx = arg0->settings.w & 0xFFFF;
        sfx = D_80089260[sfx][cue];
        if (sfx > 0) {
            func_15114D24(arg0, sfx, 0x5DC0, 0xC8, 0x9C4, 0);
        }
    }
    speed *= (f32) D_800BE9E4;
    range = 70.0f;
    rate = 6.0f;
    switch (arg0->settings.w >> 16) {
    case 6:
        rate = 3.0f;
        range = 82.0f;
        break;
    case 2:
    case 4:
        range = 80.0f;
        break;
    }
    switch (arg0->settings.w >> 16) {
    case 0:
        if (arg0->unk_7C.w == 0) {
            arg0->unk_84.f = arg0->angleZ;
        }
        arg0->angleZ -= speed * rate;
        if (arg0->unk_84.f < arg0->angleZ) {
            arg0->angleZ = arg0->unk_84.f;
            state = 0;
        }
        if (arg0->angleZ < -110.0f) {
            arg0->angleZ = -110.0f;
            state = 3;
        }
        break;
    case 3:
        if (arg0->unk_7C.w == 0) {
            arg0->unk_84.f = arg0->angleY;
        }
        arg0->angleY -= speed * 3.0f;
        if (arg0->angleY < 260.0f) {
            arg0->angleY = 260.0f;
            state = 3;
        }
        if (arg0->unk_84.f < arg0->angleY) {
            arg0->angleY = arg0->unk_84.f;
            state = 0;
        }
        break;
    case 2:
    case 8:
        if (arg0->unk_7C.w == 0) {
            arg0->unk_84.f = arg0->angleY;
        }
        arg0->angleY += speed * rate;
        if (arg0->unk_84.f + range < arg0->angleY) {
            arg0->angleY = arg0->unk_84.f + range;
            state = 3;
        }
        if (arg0->angleY < arg0->unk_84.f) {
            arg0->angleY = arg0->unk_84.f;
            state = 0;
        }
        break;
    case 4:
    case 6:
    case 7:
        if (arg0->unk_7C.w == 0) {
            arg0->unk_84.f = arg0->angleY;
        }
        arg0->angleY -= speed * rate;
        if (arg0->unk_84.f < arg0->angleY) {
            arg0->angleY = arg0->unk_84.f;
            state = 0;
        }
        if (arg0->angleY < arg0->unk_84.f - range) {
            arg0->angleY = arg0->unk_84.f - range;
            state = 3;
        }
        break;
    case 10:
        arg0->unk_84.f += 0.01f;
        /* fallthrough */
    case 11:
        arg0->unk_84.f += 0.04f * (f32) D_800BE9E4;
        arg0->angleZ = func_15047D60(arg0->unk_84.f) * 10.0f;
        if (arg0->unk_84.f > 12.566371f) {
            arg0->unk_84.f -= 12.566371f * ((func_150ADA20() & 4) + 1);
            func_15114D24(arg0, 0x503, 0x1F40, 0x96, 0x258, 0);
        }
        break;
    case 12:
        arg0->unk_84.f += 0.01f;
        /* fallthrough */
    case 13:
        arg0->unk_84.f += 0.04f * (f32) D_800BE9E4;
        arg0->angleZ = 180.0 - func_15047D60(arg0->unk_84.f) * 10.0f;
        break;
    }
    arg0->unk_7C.w = 1;
    arg0->state &= ~3;
    arg0->state |= state;
}

void func_1511EC50(PlacedObject *arg0) {
    f32 temp_fa0;
    f32 temp_fa0_2;
    f32 var_fv1;

    if (arg0->unk_7C.w == 0) {
        arg0->unk_84.f = (f32)arg0->y;
    }
    var_fv1 = (f32) D_800BE9E4 * 4.0f;
    if (arg0->settings.w != 0) {
        var_fv1 *= 0.25f;
    }
    if (arg0->unk_80.w != 0) {
        arg0->y = (s16)(s32)((f32)arg0->y + var_fv1 * 5.0f);
        temp_fa0 = arg0->unk_84.f + 500.0f;
        if (temp_fa0 < (f32)arg0->y) {
            arg0->y = (s16) (s32) temp_fa0;
            arg0->disabled = 1;
        }
    } else {
        temp_fa0_2 = arg0->unk_84.f;
        arg0->y = (s16)(s32)((f32)arg0->y - var_fv1);
        if ((f32)arg0->y < temp_fa0_2) {
            arg0->y = (s16) (s32) temp_fa0_2;
        }
    }
    arg0->unk_7C.w = 1;
}
void func_1511ED84(PlacedObject *arg0) {
    f32 step;
    s32 direction;

    if (arg0->unk_7C.w == 0) {
        arg0->unk_84.f = (f32)arg0->z;
    }
    step = (f32) D_800BE9E4 * 4.0f;
    direction = 1 - (arg0->objectId & 1);
    if (arg0->unk_80.w != 0) {
        if (direction & 1) {
            arg0->z = (s16)(s32)((f32)arg0->z + step);
            if (arg0->unk_84.f < (f32)arg0->z) {
                arg0->z = (s16)(s32)arg0->unk_84.f;
            }
        } else {
            arg0->z = (s16)(s32)((f32)arg0->z - step);
            if ((f32)arg0->z < arg0->unk_84.f) {
                arg0->z = (s16)(s32)arg0->unk_84.f;
            }
        }
    } else if (direction & 1) {
        arg0->z = (s16)(s32)((f32)arg0->z - step);
        if ((f32)arg0->z < (arg0->unk_84.f - 350.0f)) {
            arg0->z = (s16)(s32)(arg0->unk_84.f - 350.0f);
        }
    } else {
        arg0->z = (s16)(s32)((f32)arg0->z + step);
        if ((arg0->unk_84.f + 350.0f) < (f32)arg0->z) {
            arg0->z = (s16)(s32)(arg0->unk_84.f + 350.0f);
        }
    }
    arg0->unk_7C.w = 1;
}
