#include "types.h"

/*
 * Reviewed source unit: src/game/effects/liquids/grab_drip_request.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

typedef struct GrabDripActor {
    u8 unk_0[4];
    u8 id;
} GrabDripActor;

void *actor_create_grab_drip(void *, u8, s32);

void actor_maybe_create_grab_drip(GrabDripActor *source, GrabDripActor *target) {
    if ((source->id == 0x53) && (target->id == 0x16)) {
        actor_create_grab_drip(target, 0xFF, 1);
    }
}
