#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1BDB90.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 */

void func_151906E0(CharacterFireEffect *arg0, EffectEvent *arg1, u8 arg2) {
    s32 temp_v1;
    CharacterFireDamage *temp_v0;

    temp_v0 = (CharacterFireDamage *)(arg0 + 1);
    if (arg2 == 0x2D) {
        temp_v1 = arg1->subject.address;
        if (temp_v1 == (s32)temp_v0->source) {
            temp_v0->source = (Actor *)arg1->unk_04.address;
            return;
        }
        if ((s32)temp_v0->source == arg1->unk_04.address) {
            temp_v0->source = (Actor *)temp_v1;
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
