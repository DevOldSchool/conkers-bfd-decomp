#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/actors/actor_view_timer.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_selected_particle_resource_groups.md
 */

void actor_view_timer_send_cancel(Actor *actor) {
    struct {
        void *target;
        u8 actorKey;
    } event;

    event.target = actor;
    event.actorKey = actor->unique_id;
    timed_effect_send_event(&event, 0x48);
}
typedef struct ViewTimerActor {
    u8 unk_0[0x3B];
    u8 uniqueId;
} ViewTimerActor;

typedef struct {
    ViewTimerActor *actor;
    u8 actorKey;
    u8 unk_5;
    s16 timer;
} ViewTimerParams;

void *memcpy(void *, const void *, u32);

void actor_view_timer_create(ViewTimerActor *actor) {
    ViewTimerParams packet;
    u8 *effect;

    packet.actor = actor;
    packet.actorKey = actor->uniqueId;
    packet.timer = 0;
    effect = timer_callback_object_create(0x12C, -1, 0x4E, -1, 0, 0x3B, 8, 0xFF, 1);
    if (effect != 0) {
        memcpy(effect + 0x28, &packet, sizeof(packet));
    }
}
void effect_forward_owner_event(s32, u8, s32, s32, s32);
void actor_view_timer_event(TimedEffect *effect, EffectEvent *event, u8 code) {
    EffectOwner *owner;

    owner = (EffectOwner *)(effect + 1);
    if (code == 0x48) {
        if (event->subject.address == (s32)owner->actor) {
            goto hit;
        }
        if (event->unk_04.key == owner->actorKey) {
        hit:
            effect_destroy(effect);
        }
    } else {
        effect_forward_owner_event((s32) event, code, (s32) &owner->actor, (s32) &owner->actorKey, (s32) effect);
    }
}

typedef struct ViewTimerState {
    Actor *actor;
    u8 actorKey;            // the actor's unique_id
    s16 timer;              // goes down while the actor has a camera
} ViewTimerState;

void actor_view_timer_update(TimedEffect *effect) {
    Actor *actor;
    ViewTimerState *state;

    state = (ViewTimerState *)(effect + 1);
    actor = state->actor;
    if ((actor->interaction_state == 0) || ((actor->id == 0xFF)) || (actor->unique_id != state->actorKey)) {
        effect->timer = -1;
        return;
    }
    if ((s32)actor->camera != 0) {
        state->timer = (s16) (state->timer - gFrameTicks);
    }
}
