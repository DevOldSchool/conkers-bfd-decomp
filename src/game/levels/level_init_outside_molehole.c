#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/level_init_outside_molehole.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_units_3D6F0_3FC30.md
 */

void outside_molehole_bullet_hit_object(void *, s32);

void level_w2_outside_molehole_init(void) {
    gBulletHitObjectCallback = outside_molehole_bullet_hit_object;
}
