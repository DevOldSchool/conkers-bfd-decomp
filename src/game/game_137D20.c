#include "types.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_137D20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_table_runs.md
 */

void actor_joint_9_line_emitter_event(TimedEffect *arg0, EffectEvent *arg1, u8 arg2) {
    EffectOwner *owner;
    s32 temp_v1;

    owner = (EffectOwner *)(arg0 + 1);
    if (arg2 == 0x2D) {
        temp_v1 = arg1->subject.address;
        if ((s32)owner->actor == temp_v1) {
            owner->actor = (Actor *)arg1->unk_04.address;
            owner->actorKey = arg1->unk_09;
            return;
        }
        if ((s32)owner->actor == arg1->unk_04.address) {
            owner->actor = (Actor *)temp_v1;
            owner->actorKey = arg1->unk_08;
        }
    }
}
void actor_twin_smoke_event(TimedEffect *arg0, EffectEvent *arg1, u8 arg2) {
    EffectOwner *owner;

    owner = (EffectOwner *)(arg0 + 1);
    if (arg2 == 0x2D) {
        if ((s32)owner->actor == arg1->subject.address) {
            owner->actor = (Actor *)arg1->unk_04.address;
            owner->actorKey = arg1->unk_09;
        } else if ((s32)owner->actor == arg1->unk_04.address) {
            owner->actor = (Actor *)arg1->subject.address;
            owner->actorKey = arg1->unk_08;
        }
    }
}
