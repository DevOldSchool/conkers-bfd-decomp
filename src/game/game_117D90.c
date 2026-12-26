#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_117D90.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_code_selected_callback_groups.md
 */

void level_w2_outside_molehole_update(s32 arg0) {
    func_150E5AE0();
}

void func_150EA904(void *arg0, s32 arg1) {
    if (gPlacedObjects[arg1].objectId == 0xE0) {
        gPlacedObjects[arg1].state = (gPlacedObjects[arg1].state & ~3) | 3;
    }
}

void func_150EA944(PlacedObject *arg0) {
    f32 temp_fv0;
    f32 angleX;
    f32 angleY;
    f32 angleZ;
    s32 alpha;

    if ((arg0->state & 3) == 3) {
        temp_fv0 = (f32) gFrameTicks;
        arg0->angleX += arg0->spinX * temp_fv0;
        angleX = arg0->angleX;
        if (angleX < 0.0f) {
            arg0->angleX = (f32) (angleX + 360.0f);
        } else if (angleX >= 360.0f) {
            arg0->angleX = (f32) (angleX - 360.0f);
        }
        arg0->angleY += arg0->spinY * temp_fv0;
        angleY = arg0->angleY;
        if (angleY < 0.0f) {
            arg0->angleY = (f32) (angleY + 360.0f);
        } else if (angleY >= 360.0f) {
            arg0->angleY = (f32) (angleY - 360.0f);
        }
        arg0->angleZ += arg0->spinZ * temp_fv0;
        angleZ = arg0->angleZ;
        if (angleZ < 0.0f) {
            arg0->angleZ = (f32) (angleZ + 360.0f);
        } else if (angleZ >= 360.0f) {
            arg0->angleZ = (f32) (angleZ - 360.0f);
        }
        alpha = arg0->alpha;
        arg0->velocityY = (s16) (arg0->velocityY - (arg0->settings.w * gFrameTicks));
        arg0->x += arg0->velocityX * (u32)gFrameTicks;
        arg0->unk_7C.w += arg0->velocityY * gFrameTicks;
        arg0->y = (s16) (arg0->unk_7C.w >> 3);
        arg0->z += arg0->velocityZ * (u32)gFrameTicks;
        alpha -= gFrameTicks * 4;
        if (alpha > 0) {
            arg0->alpha = (u8) alpha;
            return;
        }
        arg0->disabled = 1;
    }
}
