#include "types.h"

/*
 * Reviewed source unit: src/game/effects/liquids/body_drip_stop.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

extern void effect_send_event_to_type(s32 arg0, s8 *arg1, u8 arg2, void *arg3);

void body_drip_stop_for_actor(Actor *actor) {
    struct {
        void *field0;
        u8 field8;
    } message;

    message.field0 = actor;
    message.field8 = actor->unique_id;
    effect_send_event_to_type(0x20, (s8 *) &message, 0xC, actor);
}
