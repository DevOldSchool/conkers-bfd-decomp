#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/actors/actor_death.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md
 */

void actor_start_death_action(void *, u8);
s32 actor_create_death_effect(u8 *);
void actor_become_corpse(u8 *, s32);
void actor_die_with_fade(Actor *);
void actor_enter_death_effect_state(u8 *);
void actor_remove(u8 *, s32);

s32 actor_die(Actor *owner) {
    u8 flags;
    u8 index;

    index = owner->id;
    if (index == 0xFF) {
        actor_remove((u8 *)owner, 1);
        return 1;
    }
    flags = gModelDescriptors[index]->flags;
    if (owner->deathActionKind != 0 && owner->deathActionKind < 0xF0) {
        actor_start_death_action(owner, 9);
    } else {
        s32 result = 0;

        if (owner->deathActionKind < 0xF0 && (flags & 0x20)) {
            triple_strip_create(owner->x_position, owner->y_position + 50.0f, owner->z_position, 0.5f, 0xFF, 0);
        }
        if (flags & 4) {
            result = actor_create_death_effect((u8 *)owner);
        }
        if (flags & 2) {
            owner->interaction_state = 0x2A;
        } else if (flags & 0x80) {
            actor_become_corpse((u8 *)owner, 0x4B0);
        } else if (flags & 1) {
            actor_die_with_fade(owner);
        } else if (flags & 0x40) {
            gSpawnDelays[owner->spawnIndex] = 0x4E2;
            actor_remove((u8 *)owner, 1);
        } else if (result == 1) {
            actor_enter_death_effect_state((u8 *)owner);
        } else if (result == 0) {
            actor_remove((u8 *)owner, 1);
        }
        return 1;
    }
    return 0;
}

/* Call context: actor_remove: unique active project prototype */
void actor_remove(u8 *, s32);
s32 actor_die(Actor *);

s32 actor_check_death(Actor *owner) {
    u8 flags;
    u8 model;

    if (owner->health == 0) {
        model = owner->id;
        if (model == 0xFF) {
            actor_remove((u8 *)owner, 1);
            return 1;
        }
        flags = gModelDescriptors[model]->flags;
        if ((flags & 0x10) ||
            ((flags & 8) && (owner->heightAboveGround == 0.0f)) ||
            (owner->actionFramesLeft == 0)) {
            return actor_die(owner);
        }
    }
    return 0;
}
/* Call context: actor_fade: unique active project prototype */
void actor_fade(Actor *, u8, u8, u8, u8);

void actor_die_with_fade(Actor *arg0) {
    arg0->interaction_state = 8;
    arg0->collisionRadius = 0;
    arg0->collisionHalfHeight = 0;
    actor_fade(arg0, 6, 0, 0, 0U);
}
