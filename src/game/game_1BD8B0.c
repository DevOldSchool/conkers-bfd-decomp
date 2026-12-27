#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1BD8B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups.md
 */

typedef struct Game1BD8B0Inner {
    u8 pad0[0x84];
    s32 field_84;
} Game1BD8B0Inner;

typedef struct Game1BD8B0Object {
    LightEffect light;
    u8 pad18[0x28];
    Game1BD8B0Inner *inner;
} Game1BD8B0Object;

void light_effect_destroy_with_actor_event(LightEffect *arg0, EffectEvent *arg1, u8 arg2) {
    s32 stateWord;
    s32 dataWord;
    u8 actorKey;
    u8 key;

    if (!arg2 && ((stateWord = (s32)((EffectOwner *)(arg0 + 1))->actor, dataWord = arg1->subject.address,
        actorKey = ((EffectOwner *)(arg0 + 1))->actorKey, key = arg1->unk_04.key,
        (stateWord == dataWord)) || (actorKey == key))) {
        effect_destroy(arg0);
    }
}
Game1BD8B0Inner *func_15190454(Game1BD8B0Object *arg0) {
    Game1BD8B0Inner *inner = arg0->inner;

    inner->field_84 = 0;
    return inner;
}

void func_15190464(LightEffect *arg0) {
    func_15190454((Game1BD8B0Object *)arg0);
    light_effect_free_later(arg0);
}
