#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1435C0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

void func_15116110(PlacedObject *arg0) {
    s32 packed;
    s32 low;
    u16 high;
    u16 middle;

    if (arg0->unk_7C.p == NULL) {
        packed = arg0->settings.w;
        high = packed >> 24;
        high &= 0xFF;
        middle = packed >> 16;
        middle &= 0xFF;
        // RULE-EXCEPTION: field re-read and (u16) cast, the low argument reads
        // arg0->settings.w again beside the packed copy (one lw at 0x15116128
        // serves both) and truncates before the mask; the mask is then
        // scheduled after both shifts (andi at 0x15116140). Reading it from
        // packed, or dropping the cast, moves the andi before the shifts.
        low = (u16)arg0->settings.w & 0x7FFF;
        arg0->unk_7C.p = func_15195FB0(arg0, low, packed >> 15, -1, 0, high, middle);
        arg0->settings.w = 0;
    }
}
f32 func_1510F648(f32, f32, f32);                   /* extern */

f32 fabsf(f32);
#pragma intrinsic(fabsf)

void func_1511617C(PlacedObject *arg0) {
    s32 sp20[2];
    s16 sp1C[2];
    f32 temp_fv0;
    s16 temp_v0;
    s32 var_v1;
    f32 delta;

    temp_v0 = arg0->y;
    sp1C[1] = temp_v0;
    temp_fv0 = func_1510F648((f32)arg0->x, (f32) temp_v0, (f32)arg0->z);
    arg0->unk_7C.f = temp_fv0;
    if (fabsf(temp_fv0 - (f32)arg0->y) > 200.0f) {
        arg0->settings.w = 0;
    }
    if (!(arg0->flags & 4)) {
        delta = -arg0->settings.w;
        arg0->settings.w = arg0->settings.w + delta * 0.2f;
    } else {
        var_v1 = -0x14;
        if (D_800CC354 == 0x4B) {
            var_v1 = -0x28;
        }
        delta = var_v1 - arg0->settings.w;
        arg0->settings.w = arg0->settings.w + delta * 0.3f;
    }
    arg0->y = (s16)(s32)(arg0->unk_7C.f + (f32)arg0->settings.w);
    arg0->velocityY = (s16)(arg0->y - sp1C[1]);
}
f32 func_15047C00(f32);                             /* extern */

void func_151162D4(PlacedObject *arg0) {
    f32 scale;
    u32 step;
    s16 prev;
    f32 offset;

    prev = (f32)arg0->y + arg0->yOffset;
    scale = (s16)(arg0->settings.w & 0xFFFF);
    step = (arg0->settings.w >> 16) & 0xFFFF;
    offset = func_15047C00((f32)arg0->unk_7C.w * 0.0054931640625f) * scale;
    arg0->yOffset = offset;
    arg0->unk_7C.w += step * gFrameTicks;
    arg0->velocityY = ((f32)arg0->y + offset) - prev;
}
