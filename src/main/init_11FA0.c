#include "types.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/main/init_11FA0.c
 * Boundary evidence: docs/evidence/boundaries/main/main_allocator_transfer_controller_boundaries.md
 */

void sound_set_filter(s32 selector) {
    gSoundFilter = selector;
}

void sound_set_cutscene_filter(s32 selector) {
    s32 previous = gSoundFilterCutscene;

    if (previous == 3) {
        gSoundFxBus = 1;
    }
    gSoundFilterCutscene = selector;
}

void sound_set_actor_filter(s32 selector) {
    gSoundFilterActor = selector;
}

void sound_reset_filters(void) {
    gSoundFilter = gSoundFilterCutscene = gSoundFilterActor = gSoundFilterReleaseMode = 0;
}
typedef struct {
    f32 values[2];
} SoundFilterPair;

SoundFilterPair gSoundFilterDefaultGains = { { 0.0f, 0.0f } };
SoundFilterPair gSoundFilterDefaultFrequencies = { { 11025.0f, 11025.0f } };
f32 func_85047D60(f32);
void sequence_set_effect_mix(u8, f32, f32);
void sequence_set_effect_param(u8, u8, u8, u8, s32);

void sound_update_filter(void) {
    s32 i;
    f32 mixLevel = 0.0f;
    s32 selector;
    SoundFilterPair gains = gSoundFilterDefaultGains;
    SoundFilterPair frequencies = gSoundFilterDefaultFrequencies;
    f32 major;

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
            mixLevel = (13.0f - gSoundFilterMixLevel) + gSoundFilterMixLevel;
            gSoundFilterReleaseMode = 0;
            gains.values[0] = 127.0f;
            frequencies.values[0] = gSoundFilterFrequencies[0] +
                ((519.0f + func_85047D60(gSoundFilterTime * 0.052359879f) * 200.0f) -
                 gSoundFilterFrequencies[0]);
            break;
        case 2:
            gSoundFilterReleaseMode = 0;
            mixLevel = 70.0f;
            gains.values[0] = 127.0f;
            frequencies.values[0] = func_85047D60(gSoundFilterTime * 0.34906584f) * 200.0f + 450.0f;
            break;
        case 3:
            mixLevel = (52.0f - gSoundFilterMixLevel) * 0.08f + gSoundFilterMixLevel;
            gSoundFilterReleaseMode = 0;
            gains.values[0] = gSoundFilterGains[0] + (127.0f - gSoundFilterGains[0]) * 0.08f;
            frequencies.values[0] = gSoundFilterFrequencies[0] +
                ((436.0f + func_85047D60(gSoundFilterTime * 0.122173049f) * 282.0f) -
                 gSoundFilterFrequencies[0]) * 0.08f;
            gSoundFxBus = 0;
            break;
        case 4:
            gSoundFilterReleaseMode = 4;
            gains.values[1] = 127.0f;
            if (gLevelStartKind != 0) {
                frequencies.values[1] = 400.0f;
            } else {
                frequencies.values[1] = gSoundFilterSecondFrequency + (400.0f - gSoundFilterSecondFrequency);
            }
            gSoundFxBus = 0;
            break;
        case 5:
            gains.values[1] = 127.0f;
            frequencies.values[1] = 520.0f;
            gSoundFxBus = 0;
            break;
        default:
            if (gSoundFilterReleaseMode == 4) {
                frequencies.values[1] = gSoundFilterSecondFrequency + (11000.0f - gSoundFilterSecondFrequency) * 0.05f;
                if (frequencies.values[1] < 9000.0f) {
                    gSoundFilterReleaseMode = 4;
                } else {
                    gSoundFilterReleaseMode = 0;
                    gSoundFxBus = 1;
                }
            }
            break;
    }
    gSoundFilterTime += gFrameTimeStep;
    if (mixLevel != gSoundFilterMixLevel || gSoundFilterMegaMix != 1.0f) {
        major = mixLevel / 127.0f;
        for (i = 0; i < 3; i++) {
            sequence_set_effect_mix((u8)i, major, 1.0f);
        }
        gSoundFilterMixLevel = mixLevel;
        gSoundFilterMegaMix = 1.0f;
    }
    for (i = 0; i < 2; i++) {
        if (frequencies.values[i] != gSoundFilterFrequencies[i]) {
            sequence_set_effect_param((u8)i, (u8)i, 9, 0, (s32)frequencies.values[i]);
            gSoundFilterFrequencies[i] = frequencies.values[i];
        }
        if (gains.values[i] != gSoundFilterGains[i]) {
            sequence_set_effect_param((u8)i, (u8)i, 8, 0, (s32)gains.values[i]);
            gSoundFilterGains[i] = gains.values[i];
        }
    }
    gSoundFilter = 0;
}
