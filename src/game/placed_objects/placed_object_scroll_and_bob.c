#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/placed_objects/placed_object_scroll_and_bob.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

void placed_object_start_texture_scroll(PlacedObject *object) {
    s32 packed;
    s32 low;
    u16 high;
    u16 middle;

    if (object->unk_7C.p == NULL) {
        packed = object->settings.w;
        high = packed >> 24;
        high &= 0xFF;
        middle = packed >> 16;
        middle &= 0xFF;
        // RULE-EXCEPTION: field re-read and (u16) cast, the low argument reads
        // object->settings.w again beside the packed copy (one lw at 0x15116128
        // serves both) and truncates before the mask; the mask is then
        // scheduled after both shifts (andi at 0x15116140). Reading it from
        // packed, or dropping the cast, moves the andi before the shifts.
        low = (u16)object->settings.w & 0x7FFF;
        object->unk_7C.p = texture_scroll_add_to_object(object, low, packed >> 15, -1, 0, high, middle);
        object->settings.w = 0;
    }
}
f32 collision_get_placed_object_height(f32, f32, f32);                   /* extern */

f32 fabsf(f32);
#pragma intrinsic(fabsf)

void placed_object_follow_surface_height(PlacedObject *object) {
    s32 sp20[2];
    s16 previousHeights[2];
    f32 surfaceY;
    s16 previousY;
    s32 targetOffset;
    f32 delta;

    previousY = object->y;
    previousHeights[1] = previousY;
    surfaceY = collision_get_placed_object_height((f32)object->x, (f32) previousY, (f32)object->z);
    object->unk_7C.f = surfaceY;
    if (fabsf(surfaceY - (f32)object->y) > 200.0f) {
        object->settings.w = 0;
    }
    if (!(object->flags & 4)) {
        delta = -object->settings.w;
        object->settings.w = object->settings.w + delta * 0.2f;
    } else {
        targetOffset = -0x14;
        if (gFirstActorAnimationId == 0x4B) {
            targetOffset = -0x28;
        }
        delta = targetOffset - object->settings.w;
        object->settings.w = object->settings.w + delta * 0.3f;
    }
    object->y = (s16)(s32)(object->unk_7C.f + (f32)object->settings.w);
    object->velocityY = (s16)(object->y - previousHeights[1]);
}
f32 cosf(f32);                             /* extern */

void placed_object_bob_y(PlacedObject *object) {
    f32 scale;
    u32 step;
    s16 prev;
    f32 offset;

    prev = (f32)object->y + object->yOffset;
    scale = (s16)(object->settings.w & 0xFFFF);
    step = (object->settings.w >> 16) & 0xFFFF;
    offset = cosf((f32)object->unk_7C.w * 0.0054931640625f) * scale;
    object->yOffset = offset;
    object->unk_7C.w += step * gFrameTicks;
    object->velocityY = ((f32)object->y + offset) - prev;
}
