#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1238D0.c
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
void func_150F6478(u8 *arg0) {

}
/* Call context: func_150F6478: unique active project prototype */
/* Call context: flare_beam_free_later: unique active project prototype */

void func_150F6484(void *arg0) {
    func_150F6478(arg0);
    flare_beam_free_later(arg0);
}
