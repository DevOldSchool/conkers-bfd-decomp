#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/placed_objects/placed_object_sound_and_slide.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_table_runs.md
 */

void placed_object_play_sound(void *, s32, s32, s16, s32, s32);
f32 sinf(f32);

// settings: movement type in the high half, sound set (row of gPlacedObjectMotionSounds) in the low half;
// unk_7C.w: started, unk_80.w: mode, unk_84.f: angle at the start, or the swing phase for types 10 to 13
void placed_object_update_motion_with_sound(PlacedObject *object) {
    f32 speed;
    s32 cue;
    s32 sfx;
    s32 state;
    f32 range;
    f32 rate;

    state = object->state & 3;
    cue = -1;
    if (object->unk_80.w == 1) {
        if (state == 0 || state == 1) {
            state = 2;
            cue = 0;
        }
        speed = 1.0f;
    } else if (object->unk_80.w == 0) {
        if (state == 3 || state == 2) {
            state = 1;
            cue = 1;
        }
        speed = -1.0f;
    } else {
        speed = 90.0f;
    }
    if (cue != -1) {
        sfx = object->settings.w & 0xFFFF;
        sfx = gPlacedObjectMotionSounds[sfx][cue];
        if (sfx > 0) {
            placed_object_play_sound(object, sfx, 0x5DC0, 0xC8, 0x9C4, 0);
        }
    }
    speed *= (f32) gFrameTicks;
    range = 70.0f;
    rate = 6.0f;
    switch (object->settings.w >> 16) {
    case 6:
        rate = 3.0f;
        range = 82.0f;
        break;
    case 2:
    case 4:
        range = 80.0f;
        break;
    }
    switch (object->settings.w >> 16) {
    case 0:
        if (object->unk_7C.w == 0) {
            object->unk_84.f = object->angleZ;
        }
        object->angleZ -= speed * rate;
        if (object->unk_84.f < object->angleZ) {
            object->angleZ = object->unk_84.f;
            state = 0;
        }
        if (object->angleZ < -110.0f) {
            object->angleZ = -110.0f;
            state = 3;
        }
        break;
    case 3:
        if (object->unk_7C.w == 0) {
            object->unk_84.f = object->angleY;
        }
        object->angleY -= speed * 3.0f;
        if (object->angleY < 260.0f) {
            object->angleY = 260.0f;
            state = 3;
        }
        if (object->unk_84.f < object->angleY) {
            object->angleY = object->unk_84.f;
            state = 0;
        }
        break;
    case 2:
    case 8:
        if (object->unk_7C.w == 0) {
            object->unk_84.f = object->angleY;
        }
        object->angleY += speed * rate;
        if (object->unk_84.f + range < object->angleY) {
            object->angleY = object->unk_84.f + range;
            state = 3;
        }
        if (object->angleY < object->unk_84.f) {
            object->angleY = object->unk_84.f;
            state = 0;
        }
        break;
    case 4:
    case 6:
    case 7:
        if (object->unk_7C.w == 0) {
            object->unk_84.f = object->angleY;
        }
        object->angleY -= speed * rate;
        if (object->unk_84.f < object->angleY) {
            object->angleY = object->unk_84.f;
            state = 0;
        }
        if (object->angleY < object->unk_84.f - range) {
            object->angleY = object->unk_84.f - range;
            state = 3;
        }
        break;
    case 10:
        object->unk_84.f += 0.01f;
        /* fallthrough */
    case 11:
        object->unk_84.f += 0.04f * (f32) gFrameTicks;
        object->angleZ = sinf(object->unk_84.f) * 10.0f;
        if (object->unk_84.f > 12.566371f) {
            object->unk_84.f -= 12.566371f * ((random_u32() & 4) + 1);
            placed_object_play_sound(object, 0x503, 0x1F40, 0x96, 0x258, 0);
        }
        break;
    case 12:
        object->unk_84.f += 0.01f;
        /* fallthrough */
    case 13:
        object->unk_84.f += 0.04f * (f32) gFrameTicks;
        object->angleZ = 180.0 - sinf(object->unk_84.f) * 10.0f;
        break;
    }
    object->unk_7C.w = 1;
    object->state &= ~3;
    object->state |= state;
}

void placed_object_raise_and_hide(PlacedObject *object) {
    f32 maxY;
    f32 f;
    f32 step;

    if (object->unk_7C.w == 0) {
        object->unk_84.f = (f32)object->y;
    }
    step = (f32) gFrameTicks * 4.0f;
    if (object->settings.w != 0) {
        step *= 0.25f;
    }
    if (object->unk_80.w != 0) {
        object->y = (s16)(s32)((f32)object->y + step * 5.0f);
        maxY = object->unk_84.f + 500.0f;
        if (maxY < (f32)object->y) {
            object->y = (s16) (s32) maxY;
            object->disabled = 1;
        }
    } else {
        f = object->unk_84.f;
        object->y = (s16)(s32)((f32)object->y - step);
        if ((f32)object->y < f) {
            object->y = (s16) (s32) f;
        }
    }
    object->unk_7C.w = 1;
}
void placed_object_slide_paired_z(PlacedObject *object) {
    f32 step;
    s32 direction;

    if (object->unk_7C.w == 0) {
        object->unk_84.f = (f32)object->z;
    }
    step = (f32) gFrameTicks * 4.0f;
    direction = 1 - (object->objectId & 1);
    if (object->unk_80.w != 0) {
        if (direction & 1) {
            object->z = (s16)(s32)((f32)object->z + step);
            if (object->unk_84.f < (f32)object->z) {
                object->z = (s16)(s32)object->unk_84.f;
            }
        } else {
            object->z = (s16)(s32)((f32)object->z - step);
            if ((f32)object->z < object->unk_84.f) {
                object->z = (s16)(s32)object->unk_84.f;
            }
        }
    } else if (direction & 1) {
        object->z = (s16)(s32)((f32)object->z - step);
        if ((f32)object->z < (object->unk_84.f - 350.0f)) {
            object->z = (s16)(s32)(object->unk_84.f - 350.0f);
        }
    } else {
        object->z = (s16)(s32)((f32)object->z + step);
        if ((object->unk_84.f + 350.0f) < (f32)object->z) {
            object->z = (s16)(s32)(object->unk_84.f + 350.0f);
        }
    }
    object->unk_7C.w = 1;
}
