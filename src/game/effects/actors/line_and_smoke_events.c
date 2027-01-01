#include "types.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/actors/line_and_smoke_events.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_table_runs.md
 */

void actor_joint_9_line_emitter_event(TimedEffect *effect, EffectEvent *event, u8 code) {
    EffectOwner *owner;
    s32 firstActor;

    owner = (EffectOwner *)(effect + 1);
    if (code == 0x2D) {
        firstActor = event->subject.address;
        if ((s32)owner->actor == firstActor) {
            owner->actor = (Actor *)event->unk_04.address;
            owner->actorKey = event->unk_09;
            return;
        }
        if ((s32)owner->actor == event->unk_04.address) {
            owner->actor = (Actor *)firstActor;
            owner->actorKey = event->unk_08;
        }
    }
}
void actor_twin_smoke_event(TimedEffect *effect, EffectEvent *event, u8 code) {
    EffectOwner *owner;

    owner = (EffectOwner *)(effect + 1);
    if (code == 0x2D) {
        if ((s32)owner->actor == event->subject.address) {
            owner->actor = (Actor *)event->unk_04.address;
            owner->actorKey = event->unk_09;
        } else if ((s32)owner->actor == event->unk_04.address) {
            owner->actor = (Actor *)event->subject.address;
            owner->actorKey = event->unk_08;
        }
    }
}
