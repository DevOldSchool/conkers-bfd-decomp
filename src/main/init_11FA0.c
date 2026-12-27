#include "types.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/main/init_11FA0.c
 * Boundary evidence: docs/evidence/boundaries/main/main_allocator_transfer_controller_boundaries.md
 */

void sound_set_filter(s32 arg0) {
    gSoundFilter = arg0;
}

void sound_set_cutscene_filter(s32 arg0) {
    s32 previous = gSoundFilterCutscene;

    if (previous == 3) {
        D_80041FD9 = 1;
    }
    gSoundFilterCutscene = arg0;
}

void sound_set_actor_filter(s32 arg0) {
    gSoundFilterActor = arg0;
}

void sound_reset_filters(void) {
    gSoundFilter = gSoundFilterCutscene = gSoundFilterActor = D_8004277C = 0;
}
typedef struct {
    f32 values[2];
} MainSelectorPair;

MainSelectorPair D_8002BA10 = { { 0.0f, 0.0f } };
MainSelectorPair D_8002BA18 = { { 11025.0f, 11025.0f } };
f32 func_85047D60(f32);
void func_80008BC0(u8, f32, f32);
void sequence_set_effect_param(u8, u8, u8, u8, s32);

void sound_update_filter(void) {
    s32 i;
    f32 volume = 0.0f;
    s32 selector;
    MainSelectorPair gains = D_8002BA10;
    MainSelectorPair frequencies = D_8002BA18;
    f32 scale;

    selector = gSoundFilter;
    if ((gCameras->specialFlags & 1) && !(gSceneHeader->unk_2A & 1)) {
        selector = 1;
    }
    if (gSoundFilterCutscene != 0) {
        selector = gSoundFilterCutscene;
    } else if (gSoundFilterActor != 0) {
        selector = gSoundFilterActor;
    }
    if (selector == 6) {
        selector = 0;
    }
    switch (selector) {
        case 1:
            volume = (13.0f - D_80042790) + D_80042790;
            D_8004277C = 0;
            gains.values[0] = 127.0f;
            frequencies.values[0] = D_80042780[0] + ((519.0f + func_85047D60(D_80042798 * 0.052359879f) * 200.0f) - D_80042780[0]);
            break;
        case 2:
            D_8004277C = 0;
            volume = 70.0f;
            gains.values[0] = 127.0f;
            frequencies.values[0] = func_85047D60(D_80042798 * 0.34906584f) * 200.0f + 450.0f;
            break;
        case 3:
            volume = (52.0f - D_80042790) * 0.08f + D_80042790;
            D_8004277C = 0;
            gains.values[0] = D_80042788[0] + (127.0f - D_80042788[0]) * 0.08f;
            frequencies.values[0] = D_80042780[0] + ((436.0f + func_85047D60(D_80042798 * 0.122173049f) * 282.0f) - D_80042780[0]) * 0.08f;
            D_80041FD9 = 0;
            break;
        case 4:
            D_8004277C = 4;
            gains.values[1] = 127.0f;
            if (gLevelStartKind != 0) {
                frequencies.values[1] = 400.0f;
            } else {
                frequencies.values[1] = D_80042784 + (400.0f - D_80042784);
            }
            D_80041FD9 = 0;
            break;
        case 5:
            gains.values[1] = 127.0f;
            frequencies.values[1] = 520.0f;
            D_80041FD9 = 0;
            break;
        default:
            if (D_8004277C == 4) {
                frequencies.values[1] = D_80042784 + (11000.0f - D_80042784) * 0.05f;
                if (frequencies.values[1] < 9000.0f) {
                    D_8004277C = 4;
                } else {
                    D_8004277C = 0;
                    D_80041FD9 = 1;
                }
            }
            break;
    }
    D_80042798 += gFrameTimeStep;
    if (volume != D_80042790 || D_80042794 != 1.0f) {
        scale = volume / 127.0f;
        for (i = 0; i < 3; i++) {
            func_80008BC0((u8)i, scale, 1.0f);
        }
        D_80042790 = volume;
        D_80042794 = 1.0f;
    }
    for (i = 0; i < 2; i++) {
        if (frequencies.values[i] != D_80042780[i]) {
            sequence_set_effect_param((u8)i, (u8)i, 9, 0, (s32)frequencies.values[i]);
            D_80042780[i] = frequencies.values[i];
        }
        if (gains.values[i] != D_80042788[i]) {
            sequence_set_effect_param((u8)i, (u8)i, 8, 0, (s32)gains.values[i]);
            D_80042788[i] = gains.values[i];
        }
    }
    gSoundFilter = 0;
}
