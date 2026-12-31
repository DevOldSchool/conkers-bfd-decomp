#include "types.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/scenery/swinging_beam_lamp_ramp.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */


/* The final three members of the swinging beam lamp motion block. */
typedef struct BeamLampRamp {
    u8 unk_00[0x18];
    f32 timer;
    f32 amplitudeRate;
    f32 speedRate;
} BeamLampRamp;

void swinging_beam_lamp_start_ramp(ModelEffect *lamp) {
    ((BeamLampRamp *)(lamp + 1))->timer = 5.0f;
    ((BeamLampRamp *)(lamp + 1))->amplitudeRate = 9.256801f;
    ((BeamLampRamp *)(lamp + 1))->speedRate = 0.005399999f;
}
