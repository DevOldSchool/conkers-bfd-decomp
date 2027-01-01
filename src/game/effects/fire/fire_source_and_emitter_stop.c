#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/fire/fire_source_and_emitter_stop.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 */

void character_fire_swap_damage_source(CharacterFireEffect *fire, EffectEvent *event, u8 code) {
    s32 firstAddress;
    CharacterFireDamage *damage;

    damage = (CharacterFireDamage *)(fire + 1);
    if (code == 0x2D) {
        firstAddress = event->subject.address;
        if (firstAddress == (s32)damage->source) {
            damage->source = (Actor *)event->unk_04.address;
            return;
        }
        if ((s32)damage->source == event->unk_04.address) {
            damage->source = (Actor *)firstAddress;
        }
    }
}
void particle_list_send_event();

void actor_stop_particle_emitters(Actor *arg0) {
    struct {
        void *object;
        u8 kind;
    } descriptor;

    descriptor.object = arg0;
    descriptor.kind = arg0->unique_id;
    particle_list_send_event((s32)&descriptor, 0x2A);
    joint_emitter_send_event((s32)&descriptor, 0x49);
}
