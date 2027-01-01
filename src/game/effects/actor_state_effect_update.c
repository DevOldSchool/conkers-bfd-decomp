#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/actor_state_effect_update.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups.md
 */

typedef struct ActorStateTransitionRule { u32 before; u32 after; } ActorStateTransitionRule;

/* Each transition has a before mask and an after mask. Each of the five
 * profiles selects a callback per transition, with -1 disabling the rule.
 * The final record is the preset used by bubble_emitter_create_for_zone.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const ActorStateTransitionRule gActorStateTransitionRules[28] = {
    { 0x21FFA, 0x3FFC9 },
    { 0x3FFFF, 0x3FFC9 },
    { 0x21FFA, 0x3FFD1 },
    { 0x3FFFF, 0x3FFD1 },
    { 0x05FFA, 0x3FFC9 },
    { 0x05FFA, 0x3FFD1 },
    { 0x11FFA, 0x3FFC9 },
    { 0x11FFA, 0x3FFD1 },
    { 0x3FFC9, 0x3FFFA },
    { 0x3FFD1, 0x3FFFA },
    { 0x3FF7F, 0x3FEB9 },
    { 0x3FEB9, 0x3FF7F },
    { 0x3FFFF, 0x20DC9 },
    { 0x3FFFF, 0x20289 },
    { 0x3FFFF, 0x3E291 },
    { 0x3FFFF, 0x08C91 },
    { 0x3FFFF, 0x3E5C9 },
    { 0x3FFFF, 0x3E491 },
    { 0x3FFFF, 0x3E451 },
    { 0x3FFFF, 0x3FE51 },
    { 0x3FFFF, 0x3E851 },
    { 0x3FFFF, 0x3E251 },
    { 0x3ECB9, 0x3E2B9 },
    { 0x3E2B9, 0x3ECB9 },
    { 0x3FFFF, 0x3E2B9 },
    { 0x2BEB9, 0x3FE51 },
    { 0x3FFF9, 0x3FFFA },
    { 0x3FFD1, 0x3FFEF },
};
const s8 gActorStateProfile0[28] = {
    0, 8, 1, -1, 2, 3, 4, 5, 6, 7, 9, 10,
    -1, -1, -1, -1, -1, -1, -1, 13, -1, -1, 11, 12,
    14, 15, 16, 21,
};
const s8 gActorStateProfile1[28] = {
    22, -1, 22, -1, 22, 22, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1,
};
const s8 gActorStateProfile2[28] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1,
};
const s8 gActorStateProfile3[28] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, 18, -1, -1, -1, -1,
    17, -1, -1, -1,
};
const s8 gActorStateProfile4[28] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1,
};
const BubbleZoneEmitterPreset gBubbleZoneEmitterPresets[1] = {
    { 3.7e-07f, 1.12e-06f, 20, 90, 0.15f, 0.37f, 60.0f, 88.0f, 0.079f, 0.12900001f, 7.0f, 0.14285715f, 60, 140, { 163, 216, 0 }, { 0 } },
};

void wake_trails_stop(ActorStateEffect *arg0);

void actor_state_effect_free(ActorStateEffect *effect) {
    actor_detach_effect(effect, effect->actor);
    effect_free(effect);
}
s32 actor_state_effect_is_out_of_water(Actor *, u8);
s32 actor_state_effect_is_deep_water(Actor *, u8);
s32 actor_state_effect_is_near_surface(Actor *, u8);
s32 actor_state_effect_motion_state(void *, void *, u8);
s32 actor_state_effect_contact_state(Actor *, u8);

void actor_state_effect_update(ActorStateEffect *effect) {
    s32 index;
    u8 contact;
    u8 oldOutOfWater;
    u8 oldDepth;
    u8 oldSurface;
    u8 oldMotion;
    u8 oldContact;
    u32 after;
    s8 callback;
    ActorStateTransitionRule *rule;

    oldOutOfWater = effect->state[0];
    oldDepth = effect->state[1];
    oldSurface = effect->state[2];
    oldMotion = effect->state[3];
    oldContact = effect->state[4];
    if ((effect->state[0] = actor_state_effect_is_out_of_water(effect->actor, effect->id)) == 0) {
        effect->state[1] = actor_state_effect_is_deep_water(effect->actor, effect->id);
    } else {
        effect->state[1] = 2;
    }
    if (effect->state[0] == 0) {
        if (effect->state[1] == 0) {
            effect->state[2] = 1;
        } else {
            effect->state[2] = actor_state_effect_is_near_surface(effect->actor, effect->id);
        }
    } else {
        effect->state[2] = 0;
    }
    effect->state[3] = actor_state_effect_motion_state(effect->actor, &effect->position, effect->state[3]);
    effect->position.x = effect->actor->x_position;
    effect->position.y = effect->actor->y_position;
    effect->position.z = effect->actor->z_position;
    effect->state[4] = contact = actor_state_effect_contact_state(effect->actor, effect->id);
    if (effect->flags & 1) {
        after = (1 << (effect->state[1] + 3)) | (1 << (effect->state[2] + 6)) | (1 << (effect->state[3] + 9)) |
            (1 << effect->state[0]) | (1 << (contact + 13));
        for (index = 0; index != 28; index++) {
            callback = gActorStateEffectProfiles[effect->id][index];
            rule = &gActorStateTransitionRules[index];
            if (callback != -1) {
                u32 before = (1 << oldOutOfWater) | (1 << (oldDepth + 3)) | (1 << (oldSurface + 6)) |
                    (1 << (oldMotion + 9)) | (1 << (oldContact + 13));
                if (rule->before == (rule->before | before) && rule->after == (rule->after | after)) {
                    gActorStateEffectCallbacks[callback](effect);
                }
            }
        }
    }
}
void actor_state_effect_event(ActorStateEffect *effect, EffectEvent *event, u8 eventId) {
    s32 eventOrAddress;

    eventOrAddress = eventId;
    if (eventOrAddress == 0) {
        if ((event->subject.actor == effect->actor) ||
            (event->unk_04.key == effect->actorKey)) {
            effect_destroy(effect);
        }
    } else if (eventOrAddress == 0x2D) {
        eventOrAddress = event->subject.address;
        if (eventOrAddress == (s32)effect->actor) {
            effect->actor = event->unk_04.actor;
            effect->actorKey = event->unk_09;
        } else if (effect->actor == event->unk_04.actor) {
            ActorStateEffect *dst = effect;

            dst->actor = (Actor *)eventOrAddress;
            dst->actorKey = event->unk_08;
        }
    } else if (eventOrAddress == 4) {
        if ((event->subject.actor == effect->actor) ||
            (event->unk_04.key == effect->actorKey)) {
            wake_trails_stop(effect);
        }
    }
}

s32 actor_state_effect_is_out_of_water(Actor *actor, u8 profile) {
    s32 materialFlags;
    s32 outOfWater;

    materialFlags = actor->groundMaterial & 0x1F;
    if ((profile == 2) || (profile == 3)) {
        outOfWater = 0;
    } else {
        if ((-10000.0f == actor->waterY) && !(materialFlags & 0xA)) {
            outOfWater = 1;
        } else if ((actor->waterY < actor->y_position) || (actor->unk137 != 0)) {
            outOfWater = 1;
        } else {
            outOfWater = 0;
        }
    }
    return outOfWater;
}

/*
 * This unit's complete .data section, 0x8008AFD0-0x8008B040.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void actor_state_splash_ground_to_shallow(ActorStateEffect *);
void actor_state_splash_ground_to_deep(ActorStateEffect *);
void actor_state_splash_air_to_shallow(ActorStateEffect *);
void actor_state_splash_air_to_deep(ActorStateEffect *);
void actor_state_splash_animation_to_shallow(ActorStateEffect *);
void actor_state_splash_animation_to_deep(ActorStateEffect *);
void actor_state_splash_leave_shallow(ActorStateEffect *);
void actor_state_splash_leave_deep(ActorStateEffect *);
void actor_state_effect_noop_8(s32);
void actor_state_start_wake_at_surface(ActorStateEffect *);
void actor_state_stop_wake_off_surface(void);
void actor_state_stop_wake_when_still(void);
void actor_state_start_wake_on_motion(ActorStateEffect *);
void actor_state_request_submerged_effects(ActorStateEffect *);
void actor_state_request_surface_mark(ActorStateEffect *);
void actor_state_splash_submerge(ActorStateEffect *);
void actor_state_request_exit_timer(ActorStateEffect *);
void actor_state_request_mark_8(ActorStateEffect *);
void actor_state_request_drips_4(ActorStateEffect *);
void actor_state_request_mark_9(ActorStateEffect *);
void actor_state_request_drips_5(ActorStateEffect *);
void actor_state_create_body_drip(ActorStateEffect *);
void actor_state_splash_profile_1(ActorStateEffect *);

void (*gActorStateEffectCallbacks[])(ActorStateEffect *) = {
    actor_state_splash_ground_to_shallow,
    actor_state_splash_ground_to_deep,
    actor_state_splash_air_to_shallow,
    actor_state_splash_air_to_deep,
    actor_state_splash_animation_to_shallow,
    actor_state_splash_animation_to_deep,
    actor_state_splash_leave_shallow,
    actor_state_splash_leave_deep,
    (void (*)(ActorStateEffect *))actor_state_effect_noop_8,
    actor_state_start_wake_at_surface,
    (void (*)(ActorStateEffect *))actor_state_stop_wake_off_surface,
    (void (*)(ActorStateEffect *))actor_state_stop_wake_when_still,
    actor_state_start_wake_on_motion,
    actor_state_request_submerged_effects,
    actor_state_request_surface_mark,
    actor_state_splash_submerge,
    actor_state_request_exit_timer,
    actor_state_request_mark_8,
    actor_state_request_drips_4,
    actor_state_request_mark_9,
    actor_state_request_drips_5,
    (void (*)(ActorStateEffect *))actor_state_create_body_drip,
    actor_state_splash_profile_1,
};

s8 *gActorStateEffectProfiles[] = {
    (s8 *)gActorStateProfile0, (s8 *)gActorStateProfile1, (s8 *)gActorStateProfile2, (s8 *)gActorStateProfile3,
        (s8 *)gActorStateProfile4,
};
