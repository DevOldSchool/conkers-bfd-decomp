#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/level_update_outside_molehole.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_code_selected_callback_groups.md
 */

void level_w2_outside_molehole_update(s32 arg0) {
    molehole_update_tracers();
}

void outside_molehole_bullet_hit_object(void *hit, s32 objectIndex) {
    if (gPlacedObjects[objectIndex].objectId == 0xE0) {
        gPlacedObjects[objectIndex].state = (gPlacedObjects[objectIndex].state & ~3) | 3;
    }
}

void placed_object_spin_in_state_3(PlacedObject *object) {
    f32 ticks;
    f32 angleX;
    f32 angleY;
    f32 angleZ;
    s32 alpha;

    if ((object->state & 3) == 3) {
        ticks = (f32) gFrameTicks;
        object->angleX += object->spinX * ticks;
        angleX = object->angleX;
        if (angleX < 0.0f) {
            object->angleX = (f32) (angleX + 360.0f);
        } else if (angleX >= 360.0f) {
            object->angleX = (f32) (angleX - 360.0f);
        }
        object->angleY += object->spinY * ticks;
        angleY = object->angleY;
        if (angleY < 0.0f) {
            object->angleY = (f32) (angleY + 360.0f);
        } else if (angleY >= 360.0f) {
            object->angleY = (f32) (angleY - 360.0f);
        }
        object->angleZ += object->spinZ * ticks;
        angleZ = object->angleZ;
        if (angleZ < 0.0f) {
            object->angleZ = (f32) (angleZ + 360.0f);
        } else if (angleZ >= 360.0f) {
            object->angleZ = (f32) (angleZ - 360.0f);
        }
        alpha = object->alpha;
        object->velocityY = (s16) (object->velocityY - (object->settings.w * gFrameTicks));
        object->x += object->velocityX * (u32)gFrameTicks;
        object->unk_7C.w += object->velocityY * gFrameTicks;
        object->y = (s16) (object->unk_7C.w >> 3);
        object->z += object->velocityZ * (u32)gFrameTicks;
        alpha -= gFrameTicks * 4;
        if (alpha > 0) {
            object->alpha = (u8) alpha;
            return;
        }
        object->disabled = 1;
    }
}
