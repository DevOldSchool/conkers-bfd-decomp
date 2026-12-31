#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/level_init_lift_tunnel.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_units_3D6F0_3FC30.md
 */

void distant_blast_timer_create(void);

void level_w2_lifttunnel_init(void) {
    distant_blast_timer_create();
    gSoundFxMixOffset = 0x10;
}
