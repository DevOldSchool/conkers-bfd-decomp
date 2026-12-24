#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_11CC60.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

/* The payload of a beam that owns other effects. */
typedef struct Game11CC60Children {
    EffectOwner owners[2];
    u8 unk_10[0xC];
    void *unk_1C[2];
    void *unk_24;
    void *unk_28;
    void *unk_2C;
} Game11CC60Children;

void func_150EF7B0(BeamEffect *arg0) {
    Game11CC60Children *children = (Game11CC60Children *)(arg0 + 1);
    s32 i;

    for (i = 0; i < 2; i++) {
        if (children->unk_1C[i] != NULL) {
            func_1516972C(children->unk_1C[i]);
        }
    }
    if (children->unk_24 != NULL) {
        func_1516972C(children->unk_24);
    }
    if (children->unk_28 != NULL) {
        func_1516972C(children->unk_28);
    }
    if (children->unk_2C != NULL) {
        func_1516972C(children->unk_2C);
    }
    func_1513CA6C(arg0);
}
void func_150EF860(BeamEffect *arg0) {
    Game11CC60Children *children = (Game11CC60Children *)(arg0 + 1);
    s32 i;

    for (i = 0; i < 2; i++) {
        if (children->unk_1C[i] != NULL) {
            func_1516979C(children->unk_1C[i]);
        }
    }
    if (children->unk_24 != NULL) {
        func_1516979C(children->unk_24);
    }
    if (children->unk_28 != NULL) {
        func_1516979C(children->unk_28);
    }
    if (children->unk_2C != NULL) {
        func_1516979C(children->unk_2C);
    }
    func_1513CAA0(arg0);
}
/* Event 0x43: an actor and one of its effects. */
typedef struct Game11CC60SlotEvent {
    struct struct127 *actor;
    u8 actorKey;
    u8 slot;
} Game11CC60SlotEvent;

void func_150EF910(BeamEffect *arg0, EffectEvent *arg1, u8 arg2) {
    Game11CC60Children *children = (Game11CC60Children *)(arg0 + 1);

    if (arg2 == 0) {
        s32 actor;
        s32 subject;
        s32 actorKey;
        s32 subjectKey;

        actor = (s32)children->owners[0].actor;
        subject = arg1->subject.address;
        actorKey = children->owners[0].actorKey;
        subjectKey = arg1->unk_04.key;
        if ((actor == subject) || (subjectKey == actorKey)) {
            func_1516972C(arg0);
        }
    } else if (arg2 == 0x2D) {
        if ((s32)children->owners[0].actor == arg1->subject.address) {
            children->owners[0].actor = (struct127 *)arg1->unk_04.address;
            children->owners[0].actorKey = arg1->unk_09;
        } else if ((s32)children->owners[0].actor == arg1->unk_04.address) {
            children->owners[0].actor = (struct127 *)arg1->subject.address;
            children->owners[0].actorKey = arg1->unk_08;
        }
        if ((s32)children->owners[1].actor == arg1->subject.address) {
            children->owners[1].actor = (struct127 *)arg1->unk_04.address;
            children->owners[1].actorKey = arg1->unk_09;
        } else if ((s32)children->owners[1].actor == arg1->unk_04.address) {
            s32 actor = arg1->subject.address;

            children->owners[1].actor = (struct127 *)actor;
            children->owners[1].actorKey = arg1->unk_08;
        }
    } else if (arg2 == 0x43) {
        if ((((s32)children->owners[0].actor == arg1->subject.address) || (children->owners[0].actorKey == arg1->unk_04.key)) && (children->owners[1].unk_05[0] == ((Game11CC60SlotEvent *)arg1)->slot)) {
            func_1516972C(arg0);
        }
    }
}
typedef struct Game11CC60Actor {
    u8 unk_0[0x1D4];
    s32 unk_1D4;
} Game11CC60Actor;

typedef struct Game11CC60Link {
    Game11CC60Actor *actor;
    u8 unk_4[9];
    u8 slot;
    u8 unk_E[0xA];
    u8 flags;
    u8 unk_19[0x23];
    f32 distance;
    f32 inverse;
} Game11CC60Link;

typedef struct Game11CC60Beam {
    u8 unk_0[0x34];
    Vec3f start;
    Vec3f end;
    u8 unk_4C[0xC4];
    Game11CC60Link link;
} Game11CC60Beam;

typedef struct Game11CC60Parent {
    u8 unk_0[8];
    Game11CC60Beam *beam;
} Game11CC60Parent;

typedef struct Game11CC60Spark {
    u8 unk_0[0x1C];
    u8 flags;
    u8 unk_1D[0x13];
    Vec3f start;
    Vec3f end;
    Vec3f offset;
    f32 distance;
    f32 inverse;
    u8 unk_5C[4];
    Game11CC60Parent *parent;
} Game11CC60Spark;

void func_15143134(const f32 *, f32 *, s32);

s32 func_150EFA4C(Game11CC60Spark *arg0) {
    Game11CC60Parent *parent;
    Game11CC60Beam *beam;
    Game11CC60Link *link;

    parent = arg0->parent;
    beam = parent->beam;
    link = &beam->link;
    if (link->flags & 1) {
        Game11CC60Actor *actor = link->actor;

        if (actor->unk_1D4) {
            u8 slot;

            slot = link->slot;
            arg0->start = beam->start;
            arg0->end = beam->end;
            arg0->distance = link->distance;
            arg0->inverse = link->inverse;
            func_15143134(D_800A1620[slot], &arg0->offset.x,
                          actor->unk_1D4 + (D_800A1638[slot] << 6));
            arg0->offset.x -= arg0->start.x;
            arg0->offset.y -= arg0->start.y;
            arg0->flags |= 2;
            arg0->offset.z -= arg0->start.z;
        } else {
            arg0->flags &= ~2;
        }
    } else {
        arg0->flags &= ~2;
    }
    return 1;
}
