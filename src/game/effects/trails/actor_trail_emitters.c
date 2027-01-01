#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/trails/actor_trail_emitters.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 */

typedef struct ActorTrailNode {
    EffectLink link;
    u8 unk_C[0x18];
    void *owner;
    u8 ownerId;
} ActorTrailNode;

typedef struct ActorTrailStorage {
    u8 unk_0[0x10];
    u8 params[0x1C];
    s32 firstTimer;
    s32 secondTimer;
} ActorTrailStorage;

ActorTrailStorage *actor_trail_emitter_create(void *, u8, s32);

typedef struct ActorTrailParams {
    f32 speedBase;
    f32 speedRange;
    f32 widthBase;
    f32 widthRange;
    s16 countRange;
    s16 angleRange;
    void *owner;
    u8 ownerId;
    s8 texture;
    s8 motionFlags;
} ActorTrailParams;

ActorTrailStorage *actor_trail_find_or_create(Actor *owner, u8 key, s32 group) {
    EffectLink *(*block)[104];
    ActorTrailParams spawn;
    ActorTrailNode *node;
    s32 i;

    if (owner == 0) {
        return 0;
    }
    i = 0;
    do {
        block = &gEffectLists[i];
        for (node = (ActorTrailNode *)(*block)[31]; node != 0; node = (ActorTrailNode *)node->link.next) {
            if (node->owner == owner ||
                node->ownerId == owner->unique_id) {
                return (ActorTrailStorage *)node;
            }
        }
        i++;
    } while ((EffectLink *(*)[104])&gEffectWalkDepth != &gEffectLists[i]);

    switch (owner->id + 1) {
    case 0:
        return 0;
    case 8:
        spawn.angleRange = 0x37;
        spawn.countRange = 4;
        spawn.texture = 5;
        spawn.motionFlags = 0x13;
        spawn.speedBase = 2.76f;
        spawn.speedRange = 5.96f;
        spawn.widthBase = 3.21f;
        spawn.widthRange = 5.0f;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        spawn.angleRange = 0;
        spawn.countRange = 5;
        spawn.texture = 5;
        spawn.motionFlags = 0x13;
        spawn.speedBase = 10.0f;
        spawn.speedRange = 10.0f;
        spawn.widthBase = 10.0f;
        spawn.widthRange = 10.0f;
        break;
    default:
        return 0;
    }
    spawn.owner = owner;
    spawn.ownerId = owner->unique_id;
    return actor_trail_emitter_create(&spawn, key, group);
}

void actor_trail_destroy_all(Actor *owner) {
    EffectLink *(*block)[104];
    EffectLink *(*end)[104];

    if (owner != 0) {
        for (block = gEffectLists, end = gEffectLists + 2; block != end; block++) {
            ActorTrailNode *node;

            node = (ActorTrailNode *)(*block)[31];
            gEffectWalkDepth += 1;
            if (node != 0) {
                EffectLink **link;

                link = &gEffectWalkNext[gEffectWalkDepth];
                do {
                    *link = node->link.next;
                    node->owner = owner;
                    if ((owner != 0) || (node->ownerId == owner->unique_id)) {
                        effect_destroy((u8 *)node);
                    }
                    link = &gEffectWalkNext[gEffectWalkDepth];
                    node = (ActorTrailNode *)*link;
                } while (node != 0);
            }
            gEffectWalkDepth -= 1;
        }
    }
}
void *memcpy(void *, const void *, u32);

ActorTrailStorage *actor_trail_emitter_create(void *params, u8 key, s32 group) {
    ActorTrailStorage *emitter;

    emitter = effect_create(0x1F, group, 0x44, 1, (s32) key, 1);
    if (emitter == 0) {
        return 0;
    }
    memcpy(emitter->params, params, 0x1C);
    emitter->firstTimer = random_u32() & 0x1F;
    emitter->secondTimer = random_u32() & 0x1F;
    return emitter;
}
