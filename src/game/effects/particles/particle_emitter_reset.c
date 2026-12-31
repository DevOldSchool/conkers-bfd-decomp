#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/particles/particle_emitter_reset.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_units_up_to_64_bytes.md
 */

void particle_emitter_reset_elapsed_steps(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        gParticleEmitterElapsedSteps[i] = 0xFF;
    }
}
