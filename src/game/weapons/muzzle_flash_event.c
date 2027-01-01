#include "types.h"

/*
 * Reviewed source unit: src/game/weapons/muzzle_flash_event.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

void effect_follow_owner_event(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void muzzle_flash_owner_event(s32 beam, s32 event, u8 kind) {
    effect_follow_owner_event(event, (s32) kind, beam + 0x110, beam + 0x114, beam);
}
