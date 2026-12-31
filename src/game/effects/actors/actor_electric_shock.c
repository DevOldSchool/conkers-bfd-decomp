#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/actors/actor_electric_shock.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_audio_owner_emitters.md
 */

void *memcpy(void *, const void *, u32);
void emission_points_acquire(s32);

void *actor_electric_shock_create(Actor *arg0, s16 arg1, u8 arg2, s32 group) {
    struct {
        void *owner;
        u8 selector;
        u8 pad[3];
        f32 x;
        f32 y;
        TimedEffect *result;
    } locals;
    s32 duration;
    s32 var_v0;

    var_v0 = -1;
    if (arg0 == 0) {
        return 0;
    }
    locals.owner = arg0;
    locals.selector = arg0->unique_id;
    locals.x = 0.0f;
    locals.y = 0.0f;
    if (arg1 == var_v0) {
        duration = 0x12C;
    } else {
        duration = arg1;
    }
    if (arg1 == var_v0) {
        var_v0 = 0;
    } else {
        var_v0 = 1;
    }
    locals.result = timer_callback_object_create((s16)duration, -1, 0x24, -1, var_v0,
                                  0x23, 0x10, arg2, group);
    if (locals.result != 0) {
        memcpy(locals.result + 1, &locals.owner, 0x10);
        emission_points_acquire(6);
    }
    return locals.result;
}
typedef struct {
    Actor *owner;
    u8 selector;
    u8 pad[3];
    f32 first;
    f32 second;
} GameE2880Emitter;

f32 random_fraction(void);
void *actor_electric_arc_create(void *, s16, s16, s16, s32, f32, f32, s16, s16, u8 *, u8, s32);
void actor_spark_burst_create(void *, s16, s16, u8, s32);

void actor_electric_shock_update(TimedEffect *arg0) {
    u32 first;
    u32 second;
    u8 color[4];
    GameE2880Emitter *state;
    Actor *owner;

    state = (GameE2880Emitter *)(arg0 + 1);
    owner = state->owner;
    if (owner->interaction_state == 0 || owner->unique_id != state->selector || owner->id == 0xFF) {
        arg0->timer = -1;
        return;
    }
    actor_request_tint(owner, 0xFF, 0xFF, 0xFF, 0x1E, 0, 0xA);
    state->first += (0.256f + random_fraction() * 0.296f) * gFrameTimeStep;
    while (state->first > 1.0f) {
        color[0] = 0xBA;
        color[1] = 0xD2;
        color[2] = 0xFF;
        color[3] = random_u32() % 126U + 0x82;
        first = random_u32();
        second = random_u32();
        actor_electric_arc_create(owner, (s16)(first & 0xFF), (s16)(second % 101U - 0x3F),
                      (s16)((random_u32() & 0xF) + 0xF), 4, 129.0f,
                      random_fraction() * 75.0f + 35.0f, 0, 1, color, arg0->eventKey, arg0->link.group);
        state->first -= 1.0f;
    }
    state->second += (0.209f + random_fraction() * 0.18400002f) * gFrameTimeStep;
    while (state->second > 1.0f) {
        second = random_u32();
        actor_spark_burst_create(owner, (s16)(second & 0xFF), (s16)(random_u32() % 101U - 0x3F),
            arg0->eventKey, arg0->link.group);
        state->second -= 1.0f;
    }
}
void electric_shock_release_points(u8 *effect) {
    emission_points_release(6);
}

void actor_electric_shock_free_later(void *effect) {
    electric_shock_release_points(effect);
    timed_effect_free_later(effect);
}
void actor_electric_shock_free(void *effect) {
    electric_shock_release_points(effect);
    timed_effect_free(effect);
}
/* Call context: effect_destroy: unique active declaration in the allowed source */

void actor_electric_shock_event(u8 *effect, u8 *payload, u8 eventId) {
    s32 eventId32;
    EffectOwner *owner;

    eventId32 = eventId;
    owner = (EffectOwner *)((TimedEffect *)effect + 1);
    if (eventId32 == 0) {
        s32 subjectAddress = ((EffectEvent *)payload)->subject.address;

        if ((subjectAddress == (s32)owner->actor) || (((EffectEvent *)payload)->unk_04.key == owner->actorKey)) {
            effect_destroy(effect);
        }
    } else if (eventId32 == 0x2D) {
        if ((s32)owner->actor == ((EffectEvent *)payload)->subject.address) {
            owner->actor = (Actor *)((EffectEvent *)payload)->unk_04.address;
            owner->actorKey = ((EffectEvent *)payload)->unk_09;
        } else if ((s32)owner->actor == ((EffectEvent *)payload)->unk_04.address) {
            owner->actor = (Actor *)((EffectEvent *)payload)->subject.address;
            owner->actorKey = ((EffectEvent *)payload)->unk_08;
        }
    }
}
