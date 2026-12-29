#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_129DE0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups.md
 */

/* The payload of the effect that actor_gunfire_destroy_child cleans up. */
typedef struct Game129DE0Payload {
    u8 unk_00[0x10];
    void *child;
} Game129DE0Payload;

s32 shot_filter_exclude_models_12_23_73_8a(Actor *actor, s32 arg1, s32 arg2) {
    u8 model;

    model = actor->id;
    if ((model == 0x12) || (model == 0x23) || (model == 0x73) || (model == 0x8A)) {
        return 0;
    }
    return 1;
}
void actor_gunfire_destroy_child(struct TimedEffect *);

void actor_gunfire_destroy_child(TimedEffect *arg0) {
    void **field_38 = &((Game129DE0Payload *)(arg0 + 1))->child;

    if (*field_38 != 0) {
        effect_destroy(*field_38);
    }
}
void actor_gunfire_free_later(void *arg0) {
    actor_gunfire_destroy_child(arg0);
    timed_effect_free_later(arg0);
}
