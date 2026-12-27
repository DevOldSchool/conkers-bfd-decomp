#include "types.h"

/*
 * Reviewed source unit: src/game/game_1D92B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

extern void effect_send_event_to_type(s32 arg0, s8 *arg1, u8 arg2, void *arg3);

void func_151ABE00(Actor *arg0) {
    struct {
        void *field0;
        u8 field8;
    } sp18;

    sp18.field0 = arg0;
    sp18.field8 = arg0->unique_id;
    effect_send_event_to_type(0x20, (s8 *) &sp18, 0xC, arg0);
}
