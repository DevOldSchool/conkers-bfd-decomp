#include "types.h"

/*
 * Reviewed source unit: src/game/effects/effect_follow_two_owners.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_preserved_singleton_1b3040.md
 */

typedef struct Game1E04F0State {
    u8 pad0[0x150];
    s32 field_150;
    s32 field_154;
    u8 pad158[0xC];
    s32 field_164;
    s32 field_168;
} Game1E04F0State;

void effect_follow_owner_event(s32, u8, s32, s32, s32);

void effect_follow_two_owners(s32 effect, s32 event, u8 eventType) {
    u8 type;
    s32 firstOwner = effect + 0x150;
    type = eventType;

    effect_follow_owner_event(event, type, firstOwner, effect + 0x154, effect);
    effect_follow_owner_event(event, eventType, firstOwner + 0x14, firstOwner + 0x18, effect);
}
