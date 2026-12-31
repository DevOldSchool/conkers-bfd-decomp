#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/effects/beams/underside_and_flare_beam_release.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups.md
 */


void underside_beam_child_free_later(void *beam) {
    underside_beam_unlink(beam);
    beam_effect_free_later(beam);
}
void underside_beam_child_free(void *beam) {
    underside_beam_unlink(beam);
    beam_effect_free(beam);
}
void flare_beam_release_noop(u8 *beam) {

}
/* Call context: flare_beam_release_noop: unique active project prototype */
/* Call context: flare_beam_free_later: unique active project prototype */

void flare_beam_set_16_free_later(void *beam) {
    flare_beam_release_noop(beam);
    flare_beam_free_later(beam);
}
