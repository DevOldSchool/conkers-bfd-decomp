#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/lighting/ambient_bright_red_flicker.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_units_3D6F0_3FC30.md
 */

void *memcpy(void *, const void *, u32);

void zone_ambient_start_bright_red_flicker(s32 slot) {
    f32 parameters[3];
    TimedEffect *effect;

    parameters[0] = 50.0f;
    parameters[1] = 50.0f;
    parameters[2] = 0.0f;
    effect = timer_callback_object_create(0x12C, -1, 0x47, -1, 0, 0, 0xC, 0xFF, 1);
    if (effect != 0) {
        memcpy(effect + 1, parameters, 0xC);
    }
}
