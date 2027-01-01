#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/beams/rising_beam_initial_size.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */


void rising_beam_update_initial_size(BeamEffect *beam) {
    rising_beam_vary_size_and_frame_speed(beam, (RisingBeamMotion *)(beam + 1));
}
