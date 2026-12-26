#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_15ABA0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parser_actor_state_groups.md
 */

void func_1512D6F0(struct108 *arg0) {
    CameraShake *temp_v0;

    temp_v0 = &D_800DC2C0[arg0->viewIndex];
    temp_v0->state = 5;
    temp_v0->offset.x = 0.0f;
    temp_v0->offset.y = 0.0f;
    temp_v0->offset.z = 0.0f;
    temp_v0->roll = 0.0f;
    temp_v0->amplitude = 0.0f;
    temp_v0->elapsed = -1.0f;
}

void func_1512D748(struct108 *view, s32 preset_index, s32 mode) {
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

    envelope = &D_800DC2C0[view->viewIndex];
    if (view->actorExtension->deathStage == 0) {
        preset = (u8 *)D_800895D0 + preset_index * 10;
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
/* Call context: func_15047D60: unique active project prototype */
/* Call context: func_1512D6F0: unique active declaration in the allowed source */
f32 func_15047D60(f32);

void func_1512D980(struct108 *view) {
    CameraShake *envelope;
    f32 sign;

    envelope = &D_800DC2C0[view->viewIndex];
    if (func_150ADA20() & 1) {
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
    envelope->offset.x = func_15047D60(envelope->elapsed * 0.033333335f * envelope->frequency0 * 360.0f * 0.017453292f) * (sign * envelope->amplitude);
    // RULE-EXCEPTION: reuse, sign holds 1.0f for the second wave (0x1512DAB4 lui at,0x3F80; 0x1512DAC8 mul.s $f10,$f6,$f8); a literal 1.0f * amplitude is folded away and scores 885
    sign = 1.0f;
    envelope->offset.y = func_15047D60(envelope->elapsed * 0.033333335f * envelope->frequency1 * 360.0f * 0.017453292f) * (sign * envelope->amplitude);
    envelope->offset.z = func_15047D60(envelope->elapsed * 0.033333335f * envelope->frequency2 * 360.0f * 0.017453292f) * (-1.0f * envelope->amplitude);
    envelope->roll = func_15047D60(envelope->elapsed * 0.033333335f * envelope->frequency3 * 360.0f * 0.017453292f) * (-1.0f * envelope->amplitude);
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
            func_1512D6F0(view);
        }
        envelope->elapsed += (f32)(u32)D_800BE9A0;
    } else {
        envelope->state = 5;
    }
}
