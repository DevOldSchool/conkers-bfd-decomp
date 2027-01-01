#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/beams/lightning_beam_events.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

/* The payload of a beam that owns other effects. */
typedef struct LightningBeamChildren {
    EffectOwner owners[2];
    u8 unk_10[0xC];
    void *bolts[2];
    void *sparks;
    void *flare;
    void *light;
} LightningBeamChildren;

void lightning_beam_free_later(BeamEffect *beam) {
    LightningBeamChildren *children = (LightningBeamChildren *)(beam + 1);
    s32 i;

    for (i = 0; i < 2; i++) {
        if (children->bolts[i] != NULL) {
            effect_destroy(children->bolts[i]);
        }
    }
    if (children->sparks != NULL) {
        effect_destroy(children->sparks);
    }
    if (children->flare != NULL) {
        effect_destroy(children->flare);
    }
    if (children->light != NULL) {
        effect_destroy(children->light);
    }
    beam_effect_free_later(beam);
}
void lightning_beam_free(BeamEffect *beam) {
    LightningBeamChildren *children = (LightningBeamChildren *)(beam + 1);
    s32 i;

    for (i = 0; i < 2; i++) {
        if (children->bolts[i] != NULL) {
            effect_free_now(children->bolts[i]);
        }
    }
    if (children->sparks != NULL) {
        effect_free_now(children->sparks);
    }
    if (children->flare != NULL) {
        effect_free_now(children->flare);
    }
    if (children->light != NULL) {
        effect_free_now(children->light);
    }
    beam_effect_free(beam);
}
/* Event 0x43: an actor and one of its effects. */
typedef struct LightningStopEvent {
    struct Actor *actor;
    u8 actorKey;
    u8 slot;
} LightningStopEvent;

void lightning_beam_event(BeamEffect *beam, EffectEvent *event, u8 kind) {
    LightningBeamChildren *children = (LightningBeamChildren *)(beam + 1);

    if (kind == 0) {
        s32 actor;
        s32 subject;
        s32 actorKey;
        s32 subjectKey;

        actor = (s32)children->owners[0].actor;
        subject = event->subject.address;
        actorKey = children->owners[0].actorKey;
        subjectKey = event->unk_04.key;
        if ((actor == subject) || (subjectKey == actorKey)) {
            effect_destroy(beam);
        }
    } else if (kind == 0x2D) {
        if ((s32)children->owners[0].actor == event->subject.address) {
            children->owners[0].actor = (Actor *)event->unk_04.address;
            children->owners[0].actorKey = event->unk_09;
        } else if ((s32)children->owners[0].actor == event->unk_04.address) {
            children->owners[0].actor = (Actor *)event->subject.address;
            children->owners[0].actorKey = event->unk_08;
        }
        if ((s32)children->owners[1].actor == event->subject.address) {
            children->owners[1].actor = (Actor *)event->unk_04.address;
            children->owners[1].actorKey = event->unk_09;
        } else if ((s32)children->owners[1].actor == event->unk_04.address) {
            s32 actor = event->subject.address;

            children->owners[1].actor = (Actor *)actor;
            children->owners[1].actorKey = event->unk_08;
        }
    } else if (kind == 0x43) {
        if ((((s32)children->owners[0].actor == event->subject.address) ||
             (children->owners[0].actorKey == event->unk_04.key)) &&
            (children->owners[1].unk_05[0] == ((LightningStopEvent *)event)->slot)) {
            effect_destroy(beam);
        }
    }
}
typedef struct LightningBoltSource {
    Actor *actor;
    u8 unk_4[9];
    u8 slot;
    u8 unk_E[0xA];
    u8 flags;
    u8 unk_19[0x23];
    f32 distance;
    f32 inverse;
} LightningBoltSource;

typedef struct LightningBoltBeam {
    u8 unk_0[0x34];
    Vec3f start;
    Vec3f end;
    u8 unk_4C[0xC4];
    LightningBoltSource link;
} LightningBoltBeam;

typedef struct LightningBoltParent {
    u8 unk_0[8];
    LightningBoltBeam *beam;
} LightningBoltParent;

typedef struct LightningBeamBolt {
    u8 unk_0[0x1C];
    u8 flags;
    u8 unk_1D[0x13];
    Vec3f start;
    Vec3f end;
    Vec3f offset;
    f32 distance;
    f32 inverse;
    u8 unk_5C[4];
    LightningBoltParent *parent;
} LightningBeamBolt;

void matrix_transform_offset(const f32 *, f32 *, s32);

s32 lightning_beam_bolt_update(LightningBeamBolt *bolt) {
    LightningBoltParent *parent;
    LightningBoltBeam *beam;
    LightningBoltSource *link;

    parent = bolt->parent;
    beam = parent->beam;
    link = &beam->link;
    if (link->flags & 1) {
        Actor *actor = link->actor;

        if (actor->jointMatrices) {
            u8 slot;

            slot = link->slot;
            bolt->start = beam->start;
            bolt->end = beam->end;
            bolt->distance = link->distance;
            bolt->inverse = link->inverse;
            matrix_transform_offset(gLightningBoltOffsets[slot], &bolt->offset.x,
                          (s32)&actor->jointMatrices[gLightningBeamJoints[slot]]);
            bolt->offset.x -= bolt->start.x;
            bolt->offset.y -= bolt->start.y;
            bolt->flags |= 2;
            bolt->offset.z -= bolt->start.z;
        } else {
            bolt->flags &= ~2;
        }
    } else {
        bolt->flags &= ~2;
    }
    return 1;
}
