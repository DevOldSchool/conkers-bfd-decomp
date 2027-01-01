#include "types.h"

/*
 * Reviewed source unit: src/game/camera/camera_update_outside_molehole.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

typedef struct {
    u8 unk_0[0x84];
    u32 availableModes;
    u8 unk_88[0x72C];
    f32 timeStep;
} MoleholeCamera;

void math_spring_to_target(f32 *, f32, f32 *, f32, f32, f32);
s32 event_script_query(s32, s32, s32, ...);
s32 event_script_command(s32, s32, s32, ...);
/* This unit's complete .data section, five four-entry tables at
 * 0x80088990-0x800889E0. 0x800889E0 is only the loop bound of gMoleholeObjectDescriptors.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
f32 gMoleholeObjectAlpha[] = { 255.0f, 255.0f, 255.0f, 255.0f };
f32 gMoleholeTargetAlpha[] = { 255.0f, 255.0f, 255.0f, 255.0f };
f32 gMoleholeAlphaVelocity[] = { 0.0f, 0.0f, 0.0f, 0.0f };
s32 gMoleholeZoneDescriptors[] = { 0x4039, 0x403A, 0x403B, 0x403C };
s32 gMoleholeObjectDescriptors[] = { 0x30E4, 0x30E5, 0x30E6, 0x30E7 };

void level_w2_outside_molehole_camera_update(MoleholeCamera *camera) {
    s32 index;
    s32 active;

    active = 0;
    camera->availableModes |= 0x10;
    for (index = 0; index < 4; index++) {
        if (event_script_query(1, gMoleholeZoneDescriptors[index], 6, 0x9000)) {
            gMoleholeTargetAlpha[index] = 192.0f;
            active = 1;
            camera->availableModes |= 0x80021010;
        } else {
            gMoleholeTargetAlpha[index] = 255.0f;
        }
        math_spring_to_target(&gMoleholeObjectAlpha[index], gMoleholeTargetAlpha[index],
                              &gMoleholeAlphaVelocity[index], 4.0f, 6.0f, camera->timeStep);
        event_script_command(1, gMoleholeObjectDescriptors[index], 0x12, (u32)gMoleholeObjectAlpha[index] & 0xFF);
    }
    if (active == 0) {
        camera->availableModes &= 0x7FFDEFFF;
    }
    if (event_script_query(1, 0x403D, 6, 0x2000)) {
        camera->availableModes &= 0x7FFFFFFF;
        return;
    }
    camera->availableModes |= 0x80000000;
}
