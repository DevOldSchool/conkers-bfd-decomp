#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_F4890.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

void sound_play_with_pan(s32, s32, s32, s32, s32);

s32 func_150C73E0(ActorAttachment *arg0, Actor *arg1) {
    f32 brightness;
    f32 quarter;
    f32 frac;
    s32 remaining;
    u32 random;

    remaining = arg0->unk_38;
    brightness = (f32)arg0->unk_3C / 255.0f;
    if (remaining == 0) {
        arg0->hiddenParts = 0xC;
        if (arg1->unk2E4.w != 0) {
            light_effect_send_event(0x11, 0x41, 0);
            arg1->unk2E4.w = 0;
        }
        return 0;
    } else {
        if (remaining < 60) {
            random = random_u32();
            remaining = arg0->unk_38;
            brightness = (f32)(random & 1U) * (((f32)remaining / 60.0f) * 0.25f);
        } else if (remaining < 300) {
            frac = (f32)(remaining - 60) / 240.0f;
            // RULE-EXCEPTION: empty test, keeps frac live across a block uopt removes so the div.s at 0x150C74E0 stays in $f2 as in the reference; without it 175, `if (frac > 1.0f) {}` and `if (frac != 0.0f) {}` also score 0
            if (frac) {}
            brightness = frac * 0.75f + 0.25f;
        } else if ((f32)remaining < 330.0f) {
            // RULE-EXCEPTION: double constant, with 0.25f the 0.25 is materialised at 0x150C7464 (lui at,0x3e80 hoisted into $f12) instead of after mtc1 v1,$f10 at 0x150C746C; 0.25f scores 1125
            quarter = 0.25;
            if (1.0f - quarter < brightness) {
                brightness = 0.25f;
            } else {
                brightness = brightness + quarter;
            }
        } else {
            brightness += (1.0f - brightness) * 0.1f;
        }
        if (gFrameTicks >= remaining) {
            arg0->unk_38 = 0;
        } else {
            arg0->unk_38 = (s32)((u32)remaining - (u32)gFrameTicks);
        }
        arg0->unk_3C = (s32)(brightness * 255.0f);
        if (brightness != 0.0f) {
            if (arg0->hiddenParts != 2) {
                sound_play_with_pan((random_u32() & 7U) + 0x44B, 0x7D00, 0x40, 0, 0);
            }
            arg0->hiddenParts = 2;
            if (arg1->unk2E4.w != 1) {
                light_effect_send_event(0x11, 0x40, 0);
                arg1->unk2E4.w = 1;
            }
        } else {
            arg0->hiddenParts = 0xC;
            if (arg1->unk2E4.w != 0) {
                light_effect_send_event(0x11, 0x41, 0);
                arg1->unk2E4.w = 0;
            }
        }
    }
    return 0;
}
