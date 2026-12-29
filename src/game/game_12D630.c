#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_12D630.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_selected_particle_resource_groups.md
 */

void func_15100180(Actor *arg0) {
    struct {
        void *sp18;
        u8 sp1C;
    } sp;

    sp.sp18 = arg0;
    sp.sp1C = arg0->unique_id;
    timed_effect_send_event(&sp, 0x48);
}
typedef struct Game12D630Actor {
    u8 pad0[0x3B];
    u8 uniqueId;
} Game12D630Actor;

typedef struct {
    Game12D630Actor *actor;
    u8 field4;
    u8 pad5;
    s16 field6;
} Game12D630EffectPacket;

void *memcpy(void *, const void *, u32);

void actor_view_timer_create(Game12D630Actor *actor) {
    Game12D630EffectPacket packet;
    u8 *effect;

    packet.actor = actor;
    packet.field4 = actor->uniqueId;
    packet.field6 = 0;
    effect = timer_callback_object_create(0x12C, -1, 0x4E, -1, 0, 0x3B, 8, 0xFF, 1);
    if (effect != 0) {
        memcpy(effect + 0x28, &packet, sizeof(packet));
    }
}
void effect_forward_owner_event(s32, u8, s32, s32, s32);
void actor_view_timer_event(TimedEffect *arg0, EffectEvent *arg1, u8 arg2) {
    EffectOwner *owner;

    owner = (EffectOwner *)(arg0 + 1);
    if (arg2 == 0x48) {
        if (arg1->subject.address == (s32)owner->actor) {
            goto hit;
        }
        if (arg1->unk_04.key == owner->actorKey) {
        hit:
            effect_destroy(arg0);
        }
    } else {
        effect_forward_owner_event((s32) arg1, arg2, (s32) &owner->actor, (s32) &owner->actorKey, (s32) arg0);
    }
}

typedef struct Game12D630Payload {
    Actor *actor;
    u8 actorKey;            // the actor's unique_id
    s16 timer;              // goes down while the actor has a camera
} Game12D630Payload;

void actor_view_timer_update(TimedEffect *arg0) {
    Actor *actor;
    Game12D630Payload *temp_v0;

    temp_v0 = (Game12D630Payload *)(arg0 + 1);
    actor = temp_v0->actor;
    if ((actor->interaction_state == 0) || ((actor->id == 0xFF)) || (actor->unique_id != temp_v0->actorKey)) {
        arg0->timer = -1;
        return;
    }
    if ((s32)actor->camera != 0) {
        temp_v0->timer = (s16) (temp_v0->timer - gFrameTicks);
    }
}
