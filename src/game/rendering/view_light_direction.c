#include "types.h"
#include "game_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/rendering/view_light_direction.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_record_transform_state_groups.md
 */

f32 cosf(f32);
f32 sinf(f32);
f32 math_angle_difference(f32, f32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void view_update_light_direction(s32 view) {
    f32 x;
    s8 *direction;
    f32 angle;
    f32 rate;
    f32 pitch;
    f32 y;
    f32 scale;
    f32 difference;
    f32 heading;
    s32 sign;

    if (gPaused == 0) {
        if (gCameras[view].unk698 != 0) {
            rate = 0.1f;
        } else if (*(s32 *)gCameraSnapFrames != 0) {
            rate = 1.0f;
        } else {
            rate = 0.03f;
        }
        pitch = gCameras[view].pitch;
        heading = gCameras[view].viewYaw;
        if (pitch < 0.0f) {
            pitch += 360.0f;
        } else if (pitch >= 360.0f) {
            pitch -= 360.0f;
        }
        if (pitch > 180.0f) {
            pitch -= 360.0f;
        }
        difference = pitch - gViewLightPitch[view];
        gViewLightPitch[view] += difference * rate;
        difference = math_angle_difference(gViewLightYaw[view], heading);
        gViewLightYaw[view] += rate * difference;
        if (gViewLightYaw[view] < 0.0f) {
            gViewLightYaw[view] += 360.0f;
        } else if (gViewLightYaw[view] >= 360.0f) {
            gViewLightYaw[view] -= 360.0f;
        }
        difference = math_angle_difference(gViewLightYaw[view], heading);
        if (fabsf(difference) > 90.0f) {
            sign = (difference < 0) ? -1 : 1;
            gViewLightYaw[view] = heading - sign * 90.0f;
        }
        if (gViewLightYaw[view] < 0.0f) {
            gViewLightYaw[view] += 360.0f;
        } else if (gViewLightYaw[view] >= 360.0f) {
            gViewLightYaw[view] -= 360.0f;
        }
        angle = gViewLightPitch[view] * 0.017453292f;
        y = -sinf(angle);
        scale = cosf(angle);
        angle = gViewLightYaw[view] * 0.017453292f;
        x = sinf(angle) * scale;
        scale = cosf(angle) * scale;
        direction = gViewLightDirections[view];
        direction[0] = (s8)(x * 127.0f);
        direction[1] = (s8)(y * 127.0f);
        direction[2] = (s8)(scale * 127.0f);
    }
}

void view_prepare_light_direction(s32 view) {
    view_update_light_direction(view);
}
