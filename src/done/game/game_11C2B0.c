#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_11C2B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 */

/* Effect attachment tables of an actor, two sides each. func_150EEE00 and func_150EF38C read the light points
 * D_800A15F0, the joints D_800A1638 and the hiddenParts bits D_800A163C. No code reads D_800A1608; its type and count are inferred from its neighbours. Only other units
 * read the rest: the beam points D_800A1620 (func_150EFA4C, game_11CC60) and, from D_800A1640 on, points, joints and
 * hiddenParts bits of func_150F03F8, func_150F0938 and func_150F16DC (game_11D830).
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f D_800A15F0[2] = { { -78.0f, 0.0f, 0.0f }, { 78.0f, 0.0f, 0.0f } };
const Vec3f D_800A1608[2] = { { -150.0f, 0.0f, 0.0f }, { 150.0f, 0.0f, 0.0f } };
const f32 D_800A1620[2][3] = { { -78.0f, 20.0f, 0.0f }, { 78.0f, 20.0f, 0.0f } };
const u8 D_800A1638[2] = { 22, 26 };
const u8 D_800A163C[2] = { 0x40, 0x20 };
const Vec3f D_800A1640[2] = { { -175.0f, 42.0f, 0.0f }, { 175.0f, 42.0f, 0.0f } };
const Vec3f D_800A1658[2] = { { -300.0f, 42.0f, 0.0f }, { 300.0f, 42.0f, 0.0f } };
const u8 D_800A1670[2] = { 22, 26 };
const Vec3f D_800A1674 = { 0.0f, -29.0f, 0.0f };
const Vec3f D_800A1680 = { 0.0f, 62.0f, 98.0f };
const Vec3f D_800A168C[2][4][2] = {
    {
        { { -125.0f, 10.0f, -30.0f }, { 125.0f, 10.0f, 30.0f } },
        { { -125.0f, 10.0f, 30.0f }, { 125.0f, 10.0f, -30.0f } },
        { { -125.0f, 75.0f, -30.0f }, { 125.0f, 75.0f, 30.0f } },
        { { -125.0f, 75.0f, 30.0f }, { 125.0f, 75.0f, -30.0f } },
    },
    {
        { { -170.0f, 20.0f, -40.0f }, { 170.0f, 20.0f, 40.0f } },
        { { -170.0f, 20.0f, 40.0f }, { 170.0f, 20.0f, -40.0f } },
        { { -170.0f, 90.0f, -40.0f }, { 170.0f, 90.0f, 40.0f } },
        { { -170.0f, 90.0f, 40.0f }, { 170.0f, 90.0f, -40.0f } },
    },
};
const Vec3f D_800A174C[2][4][2] = {
    {
        { { -200.0f, 10.0f, -30.0f }, { 200.0f, 10.0f, 30.0f } },
        { { -200.0f, 10.0f, 30.0f }, { 200.0f, 10.0f, -30.0f } },
        { { -200.0f, 75.0f, -30.0f }, { 200.0f, 75.0f, 30.0f } },
        { { -200.0f, 75.0f, 30.0f }, { 200.0f, 75.0f, -30.0f } },
    },
    {
        { { -270.0f, 20.0f, -40.0f }, { 270.0f, 20.0f, 40.0f } },
        { { -270.0f, 20.0f, 40.0f }, { 270.0f, 20.0f, -40.0f } },
        { { -270.0f, 90.0f, -40.0f }, { 270.0f, 90.0f, 40.0f } },
        { { -270.0f, 90.0f, 40.0f }, { 270.0f, 90.0f, -40.0f } },
    },
};
const u8 D_800A180C[2][2] = { { 22, 26 }, { 9, 6 } };
const Game11D830Flags D_800A1810 = { 0x0402 };

void func_15143134(const f32 *, f32 *, s32);
typedef struct Game11C2B0Actor {
    u8 unk_0[0x3B];
    u8 group;
} Game11C2B0Actor;

void *func_150EEF80(struct Game11C2B0Actor *, u8, u8, s32);

void func_150EEE00(struct127 *arg0, u8 arg1) {
    typedef struct { u8 beforeFlags[0x94]; s32 flags; } ActorFlags;
    struct {
        s32 position[3];
        LightSettings descriptor;
        f32 transformed[3];
    } work;

    if (!(D_800A163C[arg1] & ((ActorFlags *)arg0)->flags)) {
        func_150EEF80((Game11C2B0Actor *)arg0, arg1, 0xFF, 1);
        if (arg0->jointMatrices != 0) {
            func_15143134(&D_800A15F0[arg1].x, work.transformed,
                           (u32)arg0->jointMatrices + (D_800A1638[arg1] << 6));
            work.descriptor.flags = 3;
            work.descriptor.updateCallback = -1;
            work.descriptor.timer = (func_150ADA20() % 3U) + 4;
            work.descriptor.callbackSet = 0;
            work.position[0] = (s32)work.transformed[0];
            work.position[1] = (s32)work.transformed[1];
            work.position[2] = (s32)work.transformed[2];
            func_151602C0(&work.descriptor, work.position, 0xFF, 0xFF,
                           0xFF, 0xFF, 0xFF, 0, 0, 0xFF, 1);
            func_150F0A24(work.transformed);
        }
    }
}
void func_151403A8(void *, u8);

void func_150EEF40(struct127 *arg0, u8 arg1) {
    struct {
        void *field0;
        u8 field4;
        u8 field5;
    } sp18;

    sp18.field0 = arg0;
    sp18.field4 = arg0->unique_id;
    sp18.field5 = arg1;
    func_151403A8(&sp18, 0x43);
}
typedef struct Game11C2B0PartHandle {
    u8 unk_0[0x60];
    void *unk_60;
} Game11C2B0PartHandle;

typedef struct Game11C2B0Pair {
    void *effect;
    f32 value;
} Game11C2B0Pair;

typedef struct Game11C2B0Glow {
    u8 unk_0[0x28];
    Game11C2B0Pair unk_28;
} Game11C2B0Glow;

typedef struct Game11C2B0Link {
    struct127 *actor;
    u8 group;
    u8 pad5[3];
    struct127 *target;
    u8 targetGroup;
    u8 slot;
    u8 padE[2];
    f32 phase10;
    f32 phase14;
    u8 flags;
    Game11C2B0PartHandle *parts[2];
    Game11C2B0Glow *glow;
    s32 unk_28;
    LightEffect *light;
    Vec3f direction;
    f32 distance;
    f32 inverse;
} Game11C2B0Link;

typedef struct Game11C2B0Beam {
    u8 pad0[0x2C];
    f32 width;
    u8 pad30[4];
    Vec3f start;
    Vec3f end;
    u8 pad4C[0x10];
    u8 alpha;
    u8 pad5D[0xB3];
    Game11C2B0Link link;
} Game11C2B0Beam;

typedef struct Game11C2B0Spawn {
    u8 unk_00;
    u8 unk_01;
    s16 unk_02;
    s16 unk_04;
    s32 unk_08;
    s32 unk_0C;
    u8 unk_10;
    u8 unk_11;
    u8 unk_12;
    u8 unk_13;
    f32 unk_14;
    f32 unk_18;
    Vec3f unk_1C;
    Vec3f unk_28;
    f32 unk_34;
    f32 unk_38;
    f32 unk_3C;
    s32 unk_40;
    u8 unk_44;
    u8 unk_45;
    u8 unk_46;
    u8 unk_47;
    s32 unk_48;
    u8 unk_4C;
    s32 unk_50;
    s16 unk_54;
    s16 unk_56;
} Game11C2B0Spawn;

typedef struct Game11C2B0Part {
    s16 unk_00;
    s16 unk_02;
    f32 unk_04;
    f32 unk_08;
    u8 unk_0C;
    f32 unk_10;
    u8 unk_14;
    u8 unk_15;
    u8 unk_16;
    u8 unk_17;
    f32 unk_18;
    u8 unk_1C;
    s8 unk_1D;
    f32 unk_20[10];
    f32 unk_48;
    u8 unk_4C;
    s32 unk_50;
} Game11C2B0Part;

typedef struct Game11C2B0Attach {
    void *owner;
    u8 group;
    void *effect;
    u8 index;
} Game11C2B0Attach;

void *func_1513D2F0(void *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void *func_151A7950(void *, s32, u8, s32);
void *func_15083E90(u8);
s32 func_150EFEC8(u8 *, u8, u8, u8, u8, s32, u8, s32);
LightEffect *func_150F0198(u8, u8, u8, u8, s32, u8, s32);
void *func_10022EC0(void *, const void *, u32);
f32 func_150ADA68(void);

void *func_150EEF80(Game11C2B0Actor *arg0, u8 arg1, u8 arg2, s32 arg3) {
    Game11C2B0Beam *result;
    Game11C2B0Spawn spawn;
    Game11C2B0Link link;
    Game11C2B0Part part;
    Game11C2B0Attach attach;

    if (arg0 == NULL) {
        return NULL;
    }
    if (arg1 >= 2) {
        return NULL;
    }
    link.phase10 = func_150ADA68() * 6.2831855f;
    link.phase14 = func_150ADA68() * 6.2831855f;
    link.actor = (struct127 *)arg0;
    link.group = arg0->group;
    link.target = func_15083E90(0x12);
    link.targetGroup = 0x12;
    link.slot = arg1;
    link.direction = D_800A5480;
    link.flags = 0;
    spawn.unk_00 = 0x94;
    spawn.unk_01 = 7;
    spawn.unk_02 = 0x2203;
    spawn.unk_04 = 0x12C;
    spawn.unk_08 = 0;
    spawn.unk_0C = 0;
    spawn.unk_10 = 0xFF;
    spawn.unk_11 = 0xFF;
    spawn.unk_12 = 0xFF;
    spawn.unk_13 = 0xFF;
    link.inverse = 1.0f;
    spawn.unk_18 = 1.0f;
    link.distance = 0.0f;
    spawn.unk_34 = 0.0f;
    spawn.unk_38 = 0.0f;
    spawn.unk_3C = 0.0f;
    spawn.unk_14 = 100.0f;
    spawn.unk_1C = D_800A5480;
    spawn.unk_28 = D_800A5480;
    spawn.unk_40 = 0x046C0008;
    spawn.unk_44 = 0xFF;
    spawn.unk_45 = 0xFF;
    spawn.unk_46 = 0;
    spawn.unk_47 = 7;
    spawn.unk_48 = 0;
    spawn.unk_4C = 0xFF;
    spawn.unk_50 = 0;
    spawn.unk_54 = 1;
    spawn.unk_56 = 0xFF;
    result = func_1513D2F0(&spawn, D_800A4AA0, 0x1D, 0, 0, 0x1C, 0, 0, 0, 0x44, arg2, arg3);
    if (result != NULL) {
        func_10022EC0(&result->link, &link, sizeof(link));
        // RULE-EXCEPTION: block, opened after the link copy so the FP stores are not sunk past it (no block or a block opened before the copy scores 509); dest is declared inside it, reached first as &result->link (dest at function scope scores 13, pair's home moves from 0x64 to 0x60)
        {
            Game11C2B0Pair pair;
            Game11C2B0Link *dest;

            dest = &result->link;
            part.unk_00 = 0x12C;
            part.unk_02 = 9;
            part.unk_04 = 1.0f;
            part.unk_08 = 1.0f;
            part.unk_0C = 0;
            part.unk_14 = 0xFF;
            part.unk_15 = 0xDC;
            part.unk_16 = 0xA0;
            part.unk_17 = 0xC8;
            part.unk_1C = 0;
            part.unk_1D = -1;
            part.unk_20[0] = 0.0f;
            part.unk_20[1] = 0.0f;
            part.unk_20[2] = 0.0f;
            part.unk_20[3] = 0.0f;
            part.unk_20[4] = 0.0f;
            part.unk_20[5] = 0.0f;
            part.unk_20[6] = 0.0f;
            part.unk_20[7] = 0.0f;
            part.unk_20[8] = 0.0f;
            part.unk_20[9] = 0.0f;
            part.unk_48 = 1.0f;
            attach.owner = arg0;
            part.unk_10 = 0.95f;
            part.unk_18 = 40.0f;
            attach.group = arg0->group;
            attach.effect = result;
            part.unk_4C = 1;
            for (attach.index = 0; attach.index < 2; attach.index++) {
                dest->parts[attach.index] = func_151A7950(&part, 0x10, arg2, arg3);
                if (dest->parts[attach.index] != NULL) {
                    func_10022EC0(dest->parts[attach.index]->unk_60, &attach, sizeof(attach));
                }
            }
            pair.effect = result;
            pair.value = 0.0f;
            dest->glow = func_15149130(0x12C, -1, 0x22, -1, 0, 0x20, 8, arg2, arg3);
            if (dest->glow != NULL) {
                func_10022EC0(&dest->glow->unk_28, &pair, sizeof(pair));
            }
            dest->unk_28 = func_150EFEC8((u8 *)arg0, arg1, 0xFF, 0xD9, 0xA0, (s32)result, arg2, arg3);
            dest->light = func_150F0198(0x46, 0xFF, 0x82, 0, (s32)result, arg2, arg3);
        }
    }
    return result;
}
typedef struct Game11C2B0Hit {
    void *object;
    u8 pad4[0x55];
    u8 count;
    u8 pad5A[0xA];
} Game11C2B0Hit;

f32 func_15047D60(f32);
f32 func_15144B68(f32);
s32 func_15145128(f32 *, f32 *, f32 *, f32 *);
void func_15081690(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
s32 func_1505D024(void *, s32, u16, s32);

s32 func_150EF38C(Game11C2B0Beam *arg0) {
    Game11C2B0Link *link;
    struct127 *actor;
    struct127 *target;
    s16 *position;
    Game11C2B0Hit hit;
    f32 angle;
    void *object;

    link = &arg0->link;
    actor = link->actor;
    target = link->target;
    if (actor->unique_id != link->group || actor->interaction_state == 0 || actor->id == 0xFF) {
        return 0;
    }
    if (target->unique_id != link->targetGroup || target->interaction_state == 0) {
        return 0;
    }
    if (actor->hiddenParts & D_800A163C[link->slot]) {
        return 0;
    }
    link->flags &= ~1;
    if ((s32)actor->jointMatrices != 0) {
        func_15143134(&D_800A15F0[link->slot].x, &arg0->start.x,
                      (s32)actor->jointMatrices + (D_800A1638[link->slot] << 6));
        arg0->end.x = target->x_position;
        arg0->end.y = target->y_position;
        arg0->end.z = target->z_position;
        link->direction.x = arg0->end.x - arg0->start.x;
        link->direction.y = arg0->end.y - arg0->start.y;
        link->direction.z = arg0->end.z - arg0->start.z;
        if (func_15145128(&link->direction.x, &link->direction.x, &link->distance, &link->inverse) != 0) {
            link->flags |= 1;
        }
    }
    link->phase10 += 0.16000001f * D_800BE9A4;
    angle = func_15144B68(link->phase10);
    link->phase10 = angle;
    arg0->width = func_15047D60(angle) * 5.0f + 16.0f;
    link->phase14 += 0.16000001f * D_800BE9A4;
    angle = func_15144B68(link->phase14);
    link->phase14 = angle;
    arg0->alpha = func_15047D60(angle) * 25.0f + 230.0f;
    if (link->flags & 1) {
        if (link->light != NULL) {
            link->light->light->disabled = 0;
            position = link->light->light->position;
            position[0] = arg0->start.x;
            position[1] = arg0->start.y;
            position[2] = arg0->start.z;
        }
        func_15081690(actor, arg0->start.x, arg0->start.y, arg0->start.z,
                      link->direction.x, link->direction.y, link->direction.z,
                      &hit, link->distance, 1, 0, 1, 4, 0, 0);
        if (hit.count >= 2) {
            object = hit.object;
            func_1502EA98(object, 0xFF, 0, 0, 0x90, 0, 1);
            func_1505D024(object, 0xA0038, 0, actor - D_800CC2D0);
        }
    } else if (link->light != NULL) {
        link->light->light->disabled = 1;
    }
    return 1;
}
s32 func_150EF784(struct127 *arg0, s32 arg1, s32 arg2) {
    if (arg0->id == 0x28) {
        return 1;
    }
    return 0;
}
