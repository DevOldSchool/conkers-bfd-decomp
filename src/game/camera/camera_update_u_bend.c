#include "types.h"

/*
 * Reviewed source unit: src/game/camera/camera_update_u_bend.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons.md
 */

typedef struct {
    u8 unk_0[0x84];
    s32 availableModes;
    u8 unk_88[0x72C];
    f32 timeStep;
} UBendZoneCamera;

/* Call context: math_spring_to_target: unique active project prototype */
void math_spring_to_target(f32 *, f32, f32 *, f32, f32, f32);

s32 event_script_query(s32, s32, s32, ...);
s32 event_script_command(s32, s32, s32, ...);
/* This unit's .data section, 0x800888C0-0x800888E4 plus end-of-object padding
 * to 0x800888F0 (partial: the zero block at 0x800888F0 stays outside).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
f32 gUBendObjectF5AndFAAlpha = 255.0f;
f32 gUBendObjectF4AndF9Alpha = 255.0f;
f32 gUBendObjectF3AndF8Alpha = 255.0f;
f32 gUBendObjectF5AndFAAlphaTarget = 255.0f;
f32 gUBendObjectF4AndF9AlphaTarget = 255.0f;
f32 gUBendObjectF3AndF8AlphaTarget = 255.0f;
f32 gUBendObjectF5AndFAAlphaVelocity = 0.0f;
f32 gUBendObjectF4AndF9AlphaVelocity = 0.0f;
f32 gUBendObjectF3AndF8AlphaVelocity = 0.0f;

void level_w1_u_bend_camera_update(UBendZoneCamera *camera) {

    if (event_script_query(1, 0x403D, 6, 0x9000) != 0) {
        camera->availableModes = (s32) (camera->availableModes | 0x80021000);
        if (event_script_query(1, 0x4043, 6, 0x9000) != 0) {
            gUBendObjectF5AndFAAlphaTarget = 64.0f;
            gUBendObjectF4AndF9AlphaTarget = 255.0f;
            gUBendObjectF3AndF8AlphaTarget = 255.0f;
        } else if (event_script_query(1, 0x4044, 6, 0x9000) != 0) {
            gUBendObjectF5AndFAAlphaTarget = 255.0f;
            gUBendObjectF4AndF9AlphaTarget = 64.0f;
            gUBendObjectF3AndF8AlphaTarget = 255.0f;
        } else if (event_script_query(1, 0x4045, 6, 0x9000) != 0) {
            gUBendObjectF5AndFAAlphaTarget = 255.0f;
            gUBendObjectF4AndF9AlphaTarget = 255.0f;
            gUBendObjectF3AndF8AlphaTarget = 64.0f;
        } else {
            gUBendObjectF5AndFAAlphaTarget = 255.0f;
            gUBendObjectF4AndF9AlphaTarget = 255.0f;
            gUBendObjectF3AndF8AlphaTarget = 255.0f;
        }
    } else {
        gUBendObjectF5AndFAAlphaTarget = 255.0f;
        gUBendObjectF4AndF9AlphaTarget = 255.0f;
        gUBendObjectF3AndF8AlphaTarget = 255.0f;
        camera->availableModes &= 0x7FFDEFFF;
        camera->availableModes |= 8;
    }
    math_spring_to_target(&gUBendObjectF5AndFAAlpha, gUBendObjectF5AndFAAlphaTarget,
                          &gUBendObjectF5AndFAAlphaVelocity, 4.0f, 6.0f, camera->timeStep);
    math_spring_to_target(&gUBendObjectF4AndF9Alpha, gUBendObjectF4AndF9AlphaTarget,
                          &gUBendObjectF4AndF9AlphaVelocity, 4.0f, 6.0f, camera->timeStep);
    math_spring_to_target(&gUBendObjectF3AndF8Alpha, gUBendObjectF3AndF8AlphaTarget,
                          &gUBendObjectF3AndF8AlphaVelocity, 4.0f, 6.0f, camera->timeStep);
    event_script_command(1, 0x30F5, 0x12, (u32) gUBendObjectF5AndFAAlpha & 0xFF);
    event_script_command(1, 0x30F4, 0x12, (u32) gUBendObjectF4AndF9Alpha & 0xFF);
    event_script_command(1, 0x30F3, 0x12, (u32) gUBendObjectF3AndF8Alpha & 0xFF);
    event_script_command(1, 0x30FA, 0x12, (u32) gUBendObjectF5AndFAAlpha & 0xFF);
    event_script_command(1, 0x30F9, 0x12, (u32) gUBendObjectF4AndF9Alpha & 0xFF);
    event_script_command(1, 0x30F8, 0x12, (u32) gUBendObjectF3AndF8Alpha & 0xFF);
}
