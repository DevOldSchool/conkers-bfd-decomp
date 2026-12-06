#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_F4890.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

typedef struct GameF4890LightState {
    u8 pad0[0x13];
    u8 state;
    u8 pad14[0x24];
    s32 remaining;
    s32 brightness;
} GameF4890LightState;

typedef struct GameF4890LightOwner {
    u8 unk_0[0x2E4];
    s32 unk_2E4;
} GameF4890LightOwner;

void func_10010F30(s32, s32, s32, s32, s32);
extern f32 D_800A04B0;
extern s32 D_800BE9E4;

s32 func_150C73E0(GameF4890LightState *arg0, GameF4890LightOwner *arg1) {
    f32 brightness;
    f32 quarter;
    f32 frac;
    s32 remaining;
    u32 random;

    remaining = arg0->remaining;
    brightness = (f32)arg0->brightness / 255.0f;
    if (remaining == 0) {
        arg0->state = 0xC;
        if (arg1->unk_2E4 != 0) {
            func_151616D0(0x11, 0x41, 0);
            arg1->unk_2E4 = 0;
        }
        return 0;
    } else {
        if (remaining < 60) {
            random = func_150ADA20();
            remaining = arg0->remaining;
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
            brightness += (1.0f - brightness) * D_800A04B0;
        }
        if (D_800BE9E4 >= remaining) {
            arg0->remaining = 0;
        } else {
            arg0->remaining = (s32)((u32)remaining - (u32)D_800BE9E4);
        }
        arg0->brightness = (s32)(brightness * 255.0f);
        if (brightness != 0.0f) {
            if (arg0->state != 2) {
                func_10010F30((func_150ADA20() & 7U) + 0x44B, 0x7D00, 0x40, 0, 0);
            }
            arg0->state = 2;
            if (arg1->unk_2E4 != 1) {
                func_151616D0(0x11, 0x40, 0);
                arg1->unk_2E4 = 1;
            }
        } else {
            arg0->state = 0xC;
            if (arg1->unk_2E4 != 0) {
                func_151616D0(0x11, 0x41, 0);
                arg1->unk_2E4 = 0;
            }
        }
    }
    return 0;
}
