#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_F4890.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

s32 sound_play_with_pan(s32, s32, s32, s32, s32);

s32 func_150C73E0(ActorAttachment *arg0, Actor *arg1) {
    f32 brightness;
    f32 quarter;
    f32 frac;
    u32 random;

    brightness = (f32)arg0->unk_3C / 255.0f;
    if (arg0->unk_38 == 0) {
        arg0->hiddenParts = 0xC;
        if (arg1->unk2E4.w != 0) {
            light_effect_send_event(0x11, 0x41, 0);
            arg1->unk2E4.w = 0;
        }
        return 0;
    } else {
        if (arg0->unk_38 < 60) {
            random = random_u32();
            brightness = (f32)(random & 1U) * (((f32)arg0->unk_38 / 60.0f) * 0.25f);
        } else if (arg0->unk_38 < 300) {
            frac = (f32)(arg0->unk_38 - 60) / 240.0f;
            brightness = frac * 0.75f + 0.25f;
        } else if ((f32)arg0->unk_38 < 330.0f) {
            // RULE-EXCEPTION: double constant. The ROM loads this quarter into $f2 at
            // 0x150C7518. With 0.25f IDO uses $f12 in all three arms.
            quarter = 0.25;
            if (1.0f - quarter < brightness) {
                brightness = 0.25f;
            } else {
                brightness = brightness + quarter;
            }
        } else {
            brightness += (1.0f - brightness) * 0.1f;
        }
        if (gFrameTicks >= arg0->unk_38) {
            arg0->unk_38 = 0;
        } else {
            arg0->unk_38 = (s32)((u32)arg0->unk_38 - (u32)gFrameTicks);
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
