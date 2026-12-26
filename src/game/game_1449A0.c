#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1449A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups_continued.md
 */

f32 func_151172D8(void *, f32);                     /* extern */

void func_151174F0(PlacedObject *arg0) {
    arg0->angleX = func_151172D8(arg0, arg0->angleX);
}
f32 math_angle_difference(f32, f32);
void placed_object_play_sound(s32, s32, s32, s16, s32, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

f32 func_15117518(PlacedObject *arg0, f32 current) {
    f32 velocity;
    s32 sound_index;
    f32 target;
    f32 after;
    f32 before;
    f32 rebound;
    f32 acceleration;

    rebound = arg0->unk_7C.f;
    acceleration = arg0->unk_80.f * (f32)gFrameTicks;
    velocity = arg0->unk_84.f;
    target = (f32)((arg0->settings.w << 22) >> 22);
    if (current != target || velocity != 0.0f) {
        sound_index = arg0->settings.w >> 10;
        if (velocity == 0.0f && sound_index != 0 && D_80089260[sound_index][0] != 0) {
            placed_object_play_sound((s32)arg0, D_80089260[sound_index][0], 24000, 200, 2500, 0);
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
        arg0->unk_84.f = velocity;
    }
    return current;
}
f32 func_15117518(PlacedObject *, f32);

void func_15117770(PlacedObject *arg0) {
    arg0->angleX = func_15117518(arg0, arg0->angleX);
}
void func_15117798(PlacedObject *arg0) {
    arg0->angleZ = func_15117518(arg0, arg0->angleZ);
}
