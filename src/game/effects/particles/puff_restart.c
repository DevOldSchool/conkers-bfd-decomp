#include "types.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/particles/puff_restart.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_units_up_to_64_bytes.md
 */

/* Restart with equal scale steps and clear the end callback to prevent another restart. */
void puff_restart_half_step(s8 *puff) {
    MovingEffect *effect = (MovingEffect *)puff;
    s16 step;

    step = (effect->unk_14 & 0xFF) >> 1;
    effect->lifetime = 300;
    effect->fade = 10;
    effect->unk_14 = (step << 16) + step;
    effect->unk_3B = 0;
}
