#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/placed_objects/placed_object_spring_x_and_rebound.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups_continued.md
 */

f32 placed_object_step_spring_angle(void *, f32);                     /* extern */

void placed_object_spring_x(PlacedObject *object) {
    object->angleX = placed_object_step_spring_angle(object, object->angleX);
}
f32 math_angle_difference(f32, f32);
void placed_object_play_sound(s32, s32, s32, s16, s32, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

f32 placed_object_step_rebound_angle(PlacedObject *object, f32 current) {
    f32 velocity;
    s32 sound_index;
    f32 target;
    f32 after;
    f32 before;
    f32 rebound;
    f32 acceleration;

    rebound = object->unk_7C.f;
    acceleration = object->unk_80.f * (f32)gFrameTicks;
    velocity = object->unk_84.f;
    target = (f32)((object->settings.w << 22) >> 22);
    if (current != target || velocity != 0.0f) {
        sound_index = object->settings.w >> 10;
        if (velocity == 0.0f && sound_index != 0 && gPlacedObjectMotionSounds[sound_index][0] != 0) {
            placed_object_play_sound((s32)object, gPlacedObjectMotionSounds[sound_index][0], 24000, 200, 2500, 0);
        }
        before = math_angle_difference(current, target);
        current += velocity * (f32)gFrameTicks;
        after = math_angle_difference(current, target);
        if ((after <= 0.0f && before > 0.0f) || (after >= 0.0f && before < 0.0f)) {
            current = target;
            velocity = -rebound * velocity;
            after = 0;
        } else if (after > 0.0f) {
            velocity += acceleration;
        } else {
            velocity -= acceleration;
        }
        if (fabsf(after) < 2.0f && fabsf(velocity) < 1.0f) {
            current = target;
            velocity = 0.0f;
        } else if (current < 0.0f) {
            current += 360.0f;
        } else if (current >= 360.0f) {
            current -= 360.0f;
        }
        object->unk_84.f = velocity;
    }
    return current;
}
f32 placed_object_step_rebound_angle(PlacedObject *, f32);

void placed_object_rebound_x(PlacedObject *object) {
    object->angleX = placed_object_step_rebound_angle(object, object->angleX);
}
void placed_object_rebound_z(PlacedObject *object) {
    object->angleZ = placed_object_step_rebound_angle(object, object->angleZ);
}
