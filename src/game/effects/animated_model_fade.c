#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/animated_model_fade.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_helper_pairs.md
 */

void effect_fade_in_alpha(u8 *alpha, s16 timer, s16 duration, s16 fadeTime, s16 fadeRate) {
    if ((duration - fadeTime) < timer) {
        *alpha = (duration - timer) * fadeRate;
        return;
    }
    *alpha = 0xFF;
}
s32 animated_model_fade_in(AnimatedModelEffect *effect) {
    effect_fade_in_alpha(&effect->alpha, effect->timer, *(s16 *)(effect + 1), effect->fadeTime,
                         (s16)(s32)effect->fadeRate);
    return 1;
}
