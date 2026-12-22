#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_117D90.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_code_selected_callback_groups.md
 */

void func_150EA8E0(s32 arg0) {
    func_150E5AE0();
}
extern PlacedObject *D_800DBEF4;

void func_150EA904(void *arg0, s32 arg1) {
    if (D_800DBEF4[arg1].objectId == 0xE0) {
        D_800DBEF4[arg1].state = (D_800DBEF4[arg1].state & ~3) | 3;
    }
}

void func_150EA944(PlacedObject *arg0) {
    f32 temp_fv0;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 temp_fv1_3;
    s32 temp_v0;

    if ((arg0->state & 3) == 3) {
        temp_fv0 = (f32) D_800BE9E4;
        arg0->angleX += arg0->spinX * temp_fv0;
        temp_fv1 = arg0->angleX;
        if (temp_fv1 < 0.0f) {
            arg0->angleX = (f32) (temp_fv1 + 360.0f);
        } else if (temp_fv1 >= 360.0f) {
            arg0->angleX = (f32) (temp_fv1 - 360.0f);
        }
        arg0->angleY += arg0->spinY * temp_fv0;
        temp_fv1_2 = arg0->angleY;
        if (temp_fv1_2 < 0.0f) {
            arg0->angleY = (f32) (temp_fv1_2 + 360.0f);
        } else if (temp_fv1_2 >= 360.0f) {
            arg0->angleY = (f32) (temp_fv1_2 - 360.0f);
        }
        arg0->angleZ += arg0->spinZ * temp_fv0;
        temp_fv1_3 = arg0->angleZ;
        if (temp_fv1_3 < 0.0f) {
            arg0->angleZ = (f32) (temp_fv1_3 + 360.0f);
        } else if (temp_fv1_3 >= 360.0f) {
            arg0->angleZ = (f32) (temp_fv1_3 - 360.0f);
        }
        temp_v0 = arg0->alpha;
        arg0->velocityY = (s16) (arg0->velocityY - (arg0->settings.w * D_800BE9E4));
        arg0->x += arg0->velocityX * (u32)D_800BE9E4;
        arg0->unk_7C.w += arg0->velocityY * D_800BE9E4;
        arg0->y = (s16) (arg0->unk_7C.w >> 3);
        arg0->z += arg0->velocityZ * (u32)D_800BE9E4;
        temp_v0 -= D_800BE9E4 * 4;
        if (temp_v0 > 0) {
            arg0->alpha = (u8) temp_v0;
            return;
        }
        arg0->disabled = 1;
    }
}
