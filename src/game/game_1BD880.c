#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1BD880.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

void func_15163DEC(LightEffect *, LightFlicker *);
s32 func_15163F50(LightEffect *, LightOwner *);

/* Payload: a LightOwner, then a LightFlicker. */
s32 func_151903D0(LightEffect *arg0) {
    func_15163DEC(arg0, (LightFlicker *)((LightOwner *)(arg0 + 1) + 1));
    return func_15163F50(arg0, (LightOwner *)(arg0 + 1));
}
