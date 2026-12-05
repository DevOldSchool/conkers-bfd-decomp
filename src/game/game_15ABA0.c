#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_15ABA0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parser_actor_state_groups.md
 */

extern u8 D_800DC2C0[];

void func_1512D6F0(void *arg0) {
    void *temp_v0;

    temp_v0 = D_800DC2C0 + (*(u8 *)((u8 *)arg0 + 0x23D) * 0x68);
    *(s32 *)((u8 *)temp_v0 + 0x50) = 5;
    *(f32 *)((u8 *)temp_v0 + 0x54) = 0.0f;
    *(f32 *)((u8 *)temp_v0 + 0x58) = 0.0f;
    *(f32 *)((u8 *)temp_v0 + 0x5C) = 0.0f;
    *(f32 *)((u8 *)temp_v0 + 0x60) = 0.0f;
    *(f32 *)((u8 *)temp_v0 + 0x2C) = 0.0f;
    *(f32 *)((u8 *)temp_v0 + 0x28) = -1.0f;
}
typedef struct Game15ABA0Envelope {
    f32 frequency0;
    f32 frequency1;
    f32 frequency2;
    f32 frequency3;
    f32 rise_time;
    f32 fall_time;
    f32 hold_time;
    f32 release_time;
    f32 peak_level;
    f32 sustain_level;
    f32 elapsed;
    f32 amplitude;
    f32 threshold[4];
    f32 rate[4];
    s32 state;
    f32 output[4];
    s32 mode;
} Game15ABA0Envelope;

extern u8 D_800895D0[];

void func_1512D748(void *view, s32 preset_index, s32 mode) {
    Game15ABA0Envelope *envelope;
    u8 *preset;
    f32 sustain;
    f32 rise;
    f32 fall;
    f32 release;
    f32 peak;
    f32 fall_end;
    f32 sustain_end;
    f32 release_end;

    envelope = (Game15ABA0Envelope *)(D_800DC2C0 +
        (*(u8 *)((u8 *)view + 0x23D) * 0x68));
    if (*(u8 *)((u8 *)*(void **)((u8 *)view + 0x3D4) + 0x120) == 0) {
        preset = D_800895D0 + preset_index * 10;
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
extern u8 D_800BE9A0;
extern f32 D_800BE9A4;

typedef struct Game15ABA0View {
    u8 unk_0[0x84];
    s32 unk_84;
    u8 unk_88[0x1B5];
    u8 unk_23D;
} Game15ABA0View;

void func_1512D980(void *view) {
    Game15ABA0Envelope *envelope;
    f32 sign;

    envelope = (Game15ABA0Envelope *)(D_800DC2C0 + ((Game15ABA0View *)view)->unk_23D * 0x68);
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
    if (((Game15ABA0View *)view)->unk_84 & 0x80000) {
        return;
    }
    envelope->output[0] = func_15047D60(envelope->elapsed * 0.033333335f * envelope->frequency0 * 360.0f * 0.017453292f) * (sign * envelope->amplitude);
    // RULE-EXCEPTION: reuse, sign holds 1.0f for the second wave (0x1512DAB4 lui at,0x3F80; 0x1512DAC8 mul.s $f10,$f6,$f8); a literal 1.0f * amplitude is folded away and scores 885
    sign = 1.0f;
    envelope->output[1] = func_15047D60(envelope->elapsed * 0.033333335f * envelope->frequency1 * 360.0f * 0.017453292f) * (sign * envelope->amplitude);
    envelope->output[2] = func_15047D60(envelope->elapsed * 0.033333335f * envelope->frequency2 * 360.0f * 0.017453292f) * (-1.0f * envelope->amplitude);
    envelope->output[3] = func_15047D60(envelope->elapsed * 0.033333335f * envelope->frequency3 * 360.0f * 0.017453292f) * (-1.0f * envelope->amplitude);
    if (envelope->elapsed <= envelope->threshold[3] && envelope->amplitude >= 0.0f) {
        if (envelope->elapsed <= envelope->threshold[0]) {
            if (envelope->state == 0 && envelope->mode != 0) {
                envelope->state = 1;
            }
            envelope->amplitude += envelope->rate[0] * D_800BE9A4;
        } else if (envelope->elapsed <= envelope->threshold[1]) {
            if (envelope->state == 1 && envelope->mode != 0) {
                envelope->state = 2;
            }
            envelope->amplitude -= envelope->rate[1] * D_800BE9A4;
        } else if (envelope->elapsed <= envelope->threshold[2]) {
            if (envelope->state == 2 && envelope->mode != 0) {
                envelope->state = 3;
            }
        } else if (envelope->elapsed < envelope->threshold[3]) {
            if (envelope->state == 3 && envelope->mode != 0) {
                envelope->state = 4;
            }
            envelope->amplitude -= envelope->rate[3] * D_800BE9A4;
        } else {
            func_1512D6F0(view);
        }
        envelope->elapsed += (f32)(u32)D_800BE9A0;
    } else {
        envelope->state = 5;
    }
}
