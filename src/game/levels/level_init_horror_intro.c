#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/levels/level_init_horror_intro.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_medium_single_function_units.md
 */

void camera_drifting_model_emitter_create(Camera *, s8, u8, u8, s32);
s32 sound_callback_stop_when_silent_runtime(void *, s32, s32 *, s32, s32, s32, s16 *);

void level_w3_horror_intro_init(void) {
    gDriftingModelsRequested = 0;
    camera_drifting_model_emitter_create(gCameras, 0, 0, 0xFF, 1);
    sound_start_dynamic(0x6C, -0xDFC, -0x222, -0x17F1, 0x4650, 0x457, 0x44C,
                        (void *)(s32)&sound_callback_random_interval_runtime, 0, 0, 8, 0);
    sound_start_dynamic(0x6C, -0xB71, -0x461, -0x86E, 0x4650, 0x636, 0x62C,
                        (void *)(s32)&sound_callback_random_interval_runtime, 0, 0, 8, 0);
    sound_start_dynamic(0x6C, 0x1F1, -0x42F, -0x839, 0x4650, 0x7F8, 0x7EE,
                        (void *)(s32)&sound_callback_random_interval_runtime, 0, 0, 8, 0);
    sound_start_dynamic(0x61F, 0x1A, 0, 0, 0x2EE0, 0x9C4, 0x708, sound_callback_stop_when_silent_runtime, 0, 0,
                        0x48, 0);
    sound_start_dynamic(0x61F, 0x1B, 0, 0, 0x1F40, 0x7D0, 0x3E8, sound_callback_stop_when_silent_runtime, 0, 0,
                        0x48, 0);
}
