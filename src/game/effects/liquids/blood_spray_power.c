#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/liquids/blood_spray_power.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

typedef struct SprayPowerOscillator {
    u32 phase;
    s32 step;
    f32 base;
    f32 amplitude;
} SprayPowerOscillator;

typedef struct OscillatingSpray {
    u8 unk_0[0x80];
    SprayPowerOscillator phase;
} OscillatingSpray;

f32 blood_spray_power_sine(OscillatingSpray *spray) {
    SprayPowerOscillator *phase = &spray->phase;
    f32 result;

    result = (effect_cos_byte((phase->phase >> 16) - 0x40) * phase->amplitude) + phase->base;
    phase->phase += (u32)phase->step * (u32)gFrameTicks;
    return result;
}
