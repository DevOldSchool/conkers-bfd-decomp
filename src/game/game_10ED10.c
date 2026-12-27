#include "types.h"

/*
 * Reviewed source unit: src/game/game_10ED10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

typedef struct {
    u8 pad0[0x84];
    u32 flags;
    u8 pad88[0x72C];
    f32 delta;
} Game10ED10Actor;

void math_spring_to_target(f32 *, f32, f32 *, f32, f32, f32);
s32 event_script_query(s32, s32, s32, ...);
s32 event_script_command(s32, s32, s32, ...);
/* This unit's complete .data section, five four-entry tables at
 * 0x80088990-0x800889E0. 0x800889E0 is only the loop bound of D_800889D0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
f32 D_80088990[] = { 255.0f, 255.0f, 255.0f, 255.0f };
f32 D_800889A0[] = { 255.0f, 255.0f, 255.0f, 255.0f };
f32 D_800889B0[] = { 0.0f, 0.0f, 0.0f, 0.0f };
s32 D_800889C0[] = { 0x4039, 0x403A, 0x403B, 0x403C };
s32 D_800889D0[] = { 0x30E4, 0x30E5, 0x30E6, 0x30E7 };

void level_w2_outside_molehole_camera_update(Game10ED10Actor *arg0) {
    s32 index;
    s32 active;

    active = 0;
    arg0->flags |= 0x10;
    for (index = 0; index < 4; index++) {
        if (event_script_query(1, D_800889C0[index], 6, 0x9000)) {
            D_800889A0[index] = 192.0f;
            active = 1;
            arg0->flags |= 0x80021010;
        } else {
            D_800889A0[index] = 255.0f;
        }
        math_spring_to_target(&D_80088990[index], D_800889A0[index], &D_800889B0[index], 4.0f, 6.0f, arg0->delta);
        event_script_command(1, D_800889D0[index], 0x12, (u32)D_80088990[index] & 0xFF);
    }
    if (active == 0) {
        arg0->flags &= 0x7FFDEFFF;
    }
    if (event_script_query(1, 0x403D, 6, 0x2000)) {
        arg0->flags &= 0x7FFFFFFF;
        return;
    }
    arg0->flags |= 0x80000000;
}
