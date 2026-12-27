#include "types.h"

/*
 * Reviewed source unit: src/game/game_123870.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

void effect_follow_owner_event(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void underside_beam_event(s32 arg0, s32 arg1, u8 arg2) {
    effect_follow_owner_event(arg1, (s32) arg2, arg0 + 0x28, arg0 + 0x2C, arg0);
}
