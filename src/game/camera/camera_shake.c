#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/camera/camera_shake.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parser_actor_state_groups.md
 */

void camera_shake_stop(Camera *view) {
    CameraShake *envelope;

    envelope = &gCameraShakes[view->viewIndex];
    envelope->state = 5;
    envelope->offset.x = 0.0f;
    envelope->offset.y = 0.0f;
    envelope->offset.z = 0.0f;
    envelope->roll = 0.0f;
    envelope->amplitude = 0.0f;
    envelope->elapsed = -1.0f;
}

void camera_shake(Camera *view, s32 preset_index, s32 mode) {
    CameraShake *envelope;
    u8 *preset;
    f32 sustain;
    f32 rise;
    f32 fall;
    f32 release;
    f32 peak;
    f32 fall_end;
    f32 sustain_end;
    f32 release_end;

    envelope = &gCameraShakes[view->viewIndex];
    if (view->actorExtension->deathStage == 0) {
        preset = (u8 *)gCameraShakePresets + preset_index * 10;
        envelope->frequency0 = (f32)(u32)preset[0];
        envelope->frequency1 = (f32)(u32)preset[1];
        envelope->frequency2 = (f32)(u32)preset[2];
        envelope->frequency3 = (f32)(u32)preset[3];
        envelope->rise_time = (f32)(u32)preset[4];
        envelope->fall_time = (f32)(u32)preset[5];
        envelope->hold_time = (f32)(u32)preset[6];
        envelope->release_time = (f32)(u32)preset[7];
        envelope->peak_level = (f32)(u32)preset[8];
        envelope->sustain_level = (f32)(u32)preset[9];
        rise = envelope->rise_time;
        fall = envelope->fall_time;
        fall_end = fall + rise;
        sustain_end = envelope->hold_time + fall_end;
        release = envelope->release_time;
        peak = envelope->peak_level;
        release_end = release + sustain_end;
        envelope->threshold[3] = release_end;
        envelope->threshold[1] = fall_end;
        envelope->threshold[2] = sustain_end;
        envelope->threshold[0] = rise;
        envelope->elapsed = 0.0f;
        envelope->amplitude = 0.0f;
        envelope->rate[0] = peak / rise;
        sustain = envelope->sustain_level;
        envelope->rate[1] = (peak - sustain) / fall;
        envelope->rate[2] = 0.0f;
        envelope->rate[3] = sustain / release;
        envelope->state = 0;
        envelope->mode = mode;
    }
}
/* Call context: sinf: unique active project prototype */
/* Call context: camera_shake_stop: unique active declaration in the allowed source */
f32 sinf(f32);

void camera_shake_update(Camera *view) {
    CameraShake *envelope;
    f32 sign;

    envelope = &gCameraShakes[view->viewIndex];
    if (random_u32() & 1) {
        sign = 1.0f;
    } else {
        sign = -1.0f;
    }
    if (envelope->elapsed == -1.0f) {
        return;
    }
    if (envelope->state == 5) {
        return;
    }
    if (view->availableModes & 0x80000) {
        return;
    }
    envelope->offset.x = sinf(envelope->elapsed * 0.033333335f * envelope->frequency0 * 360.0f * 0.017453292f) * (sign * envelope->amplitude);
    // RULE-EXCEPTION: reuse, sign holds 1.0f for the second wave (0x1512DAB4 lui at,0x3F80; 0x1512DAC8 mul.s $f10,$f6,$f8); a literal 1.0f * amplitude is folded away and scores 885
    sign = 1.0f;
    envelope->offset.y = sinf(envelope->elapsed * 0.033333335f * envelope->frequency1 * 360.0f * 0.017453292f) * (sign * envelope->amplitude);
    envelope->offset.z = sinf(envelope->elapsed * 0.033333335f * envelope->frequency2 * 360.0f * 0.017453292f) * (-1.0f * envelope->amplitude);
    envelope->roll = sinf(envelope->elapsed * 0.033333335f * envelope->frequency3 * 360.0f * 0.017453292f) * (-1.0f * envelope->amplitude);
    if (envelope->elapsed <= envelope->threshold[3] && envelope->amplitude >= 0.0f) {
        if (envelope->elapsed <= envelope->threshold[0]) {
            if (envelope->state == 0 && envelope->mode != 0) {
                envelope->state = 1;
            }
            envelope->amplitude += envelope->rate[0] * gFrameTimeStep;
        } else if (envelope->elapsed <= envelope->threshold[1]) {
            if (envelope->state == 1 && envelope->mode != 0) {
                envelope->state = 2;
            }
            envelope->amplitude -= envelope->rate[1] * gFrameTimeStep;
        } else if (envelope->elapsed <= envelope->threshold[2]) {
            if (envelope->state == 2 && envelope->mode != 0) {
                envelope->state = 3;
            }
        } else if (envelope->elapsed < envelope->threshold[3]) {
            if (envelope->state == 3 && envelope->mode != 0) {
                envelope->state = 4;
            }
            envelope->amplitude -= envelope->rate[3] * gFrameTimeStep;
        } else {
            camera_shake_stop(view);
        }
        envelope->elapsed += (f32)(u32)gFrameSteps;
    } else {
        envelope->state = 5;
    }
}
