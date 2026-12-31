#include "types.h"

/*
 * Reviewed source unit: src/game/effects/beams/underside_beam_event.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

void effect_follow_owner_event(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void underside_beam_event(s32 effect, s32 payload, u8 eventId) {
    effect_follow_owner_event(payload, (s32) eventId, effect + 0x28, effect + 0x2C, effect);
}
