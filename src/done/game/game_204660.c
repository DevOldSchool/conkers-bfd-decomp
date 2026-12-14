#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

/*
 * Reviewed source unit: src/game/game_204660.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_render_effect_lifecycles.md
 */

void *func_10022EC0(void *, const void *, u32);

typedef struct Func151D71B0Result {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ u8 unk_28[0x4];
} Func151D71B0Result;

s32 func_151D71B0(s16 arg0, u8 arg1, u8 arg2, f32 arg3,
                  s32 arg4, u8 arg5, s32 arg6) {
    void *result;
    struct {
        s32 field0;
        u8 field4;
        s8 field5;
        f32 vector8[3];
        f32 value14;
    } packet;

    packet.field0 = 0;
    packet.field5 = 0;
    packet.vector8[0] = 0.0f;
    packet.vector8[1] = 0.0f;
    packet.vector8[2] = 0.0f;
    packet.value14 = arg3;
    packet.field4 = arg2;
    result = func_15149130((s16)arg0, -1, 0x42, -1,
                            (s32)arg1, 0x36, arg4 + 0x18,
                            (s32)arg5, arg6);
    if (result != 0) {
        func_10022EC0(((Func151D71B0Result *)result)->unk_28, &packet, 0x18);
    }
    return (s32)result;
}
extern s32 (*D_8008FCA0[])(void *);
void func_151D7830(void *);
void func_151D77C8();

typedef struct Func151D7264Arg0 {
    /* 0x00 */ u8 unk_00[0xD];
    /* 0x0D */ u8 unk_0D;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ u8 unk_10[0x18];
    /* 0x28 */ u8 unk_28[0x4];
    /* 0x2C */ u8 unk_2C;
} Func151D7264Arg0;

void func_151D7264(void *arg0) {
    struct {
        s32 active;
        u8 pad4;
        u8 flags;
        u8 pad6[2];
        Vec3f position;
        f32 threshold;
    } *link;
    Vec3f previous;
    u8 flag;
    Vec3f delta;

    link = (void *)((Func151D7264Arg0 *)arg0)->unk_28;
    previous = link->position;
    flag = link->flags & 1;
    if (D_8008FCA0[((Func151D7264Arg0 *)arg0)->unk_2C](arg0) == 0) {
        ((Func151D7264Arg0 *)arg0)->unk_0E = -1;
        ((Func151D7264Arg0 *)arg0)->unk_0D |= 1;
        return;
    }
    if (link->flags & 1) {
        if (flag != 0) {
            delta.x = link->position.x - previous.x;
            delta.y = link->position.y - previous.y;
            delta.z = link->position.z - previous.z;
            if (func_15143E64(&delta) < link->threshold) {
                if (link->active == 0) {
                    func_151D7830(arg0);
                }
            } else {
                func_151D77C8(arg0);
            }
        } else {
            func_151D77C8(arg0);
        }
    } else {
        func_151D77C8(arg0);
    }
}
extern void (*D_8008FCA4[])(void *, s32, u8);

typedef struct Func151D73A8Arg0 {
    /* 0x00 */ u8 unk_00[0x2C];
    /* 0x2C */ u8 unk_2C[0x4];
} Func151D73A8Arg0;

void func_151D73A8(void *arg0, s32 arg1, u8 arg2) {
    u8 *selector;

    selector = ((Func151D73A8Arg0 *)arg0)->unk_2C;
    if (D_8008FCA4[*selector] != 0) {
        D_8008FCA4[*selector](arg0, arg1, arg2);
    }
}
void func_151D77C8();

void func_151D7404() {
    func_151D77C8();
}

void func_151D7424(void *arg0) {
    func_151D7404(arg0);
    func_1514933C(arg0);
}

void func_151D7450(void *arg0) {
    func_151D7404(arg0);
    func_15149368(arg0);
}

typedef struct Func151D747CArg0 {
    /* 0x00 */ u8 unk_00[0x3B];
    /* 0x3B */ u8 unk_3B;
} Func151D747CArg0;

void func_151D747C(void *arg0) {
    struct {
        void *sp18;
        u8 sp1C;
    } sp;

    sp.sp18 = arg0;
    sp.sp1C = ((Func151D747CArg0 *)arg0)->unk_3B;
    func_151494E0(&sp, 0x3D);
}
void *func_10022EC0(void *, const void *, u32);
s32 func_151D71B0(s16, u8, u8, f32, s32, u8, s32);

typedef struct Game204660D74B0Packet {
    void *owner;
    u8 field34;
    u8 field35;
    s8 field36;
    u8 pad37;
} Game204660D74B0Packet;

typedef struct Func151D74B0Arg0 {
    /* 0x00 */ u8 unk_00[0x3B];
    /* 0x3B */ u8 unk_3B;
} Func151D74B0Arg0;

void func_151D74B0(void *arg0, u8 arg1, s8 arg2, u8 arg3, s32 arg4) {
    Game204660D74B0Packet packet;
    s32 temp_v0;

    packet.owner = arg0;
    packet.field34 = ((Func151D74B0Arg0 *)arg0)->unk_3B;
    packet.field35 = arg1;
    packet.field36 = arg2;
    temp_v0 = func_151D71B0(0x12C, 0, 0, 12.0f, 8, (s32)arg3, arg4);
    if (temp_v0 != 0) {
        func_10022EC0((void *)(temp_v0 + 0x40), &packet, 8);
    }
}
void func_15149514(s32, u8, s32, s32, s32);

void func_151D7538(void *arg0, void *arg1, u8 arg2) {
    u8 *temp_a2;

    temp_a2 = (u8 *)arg0 + 0x40;
    if (arg2 == 0x3D) {
        if (*(s32 *)temp_a2 == *(s32 *)arg1) {
            goto hit;
        }
        if (temp_a2[4] == ((u8 *)arg1)[4]) {
        hit:
            func_1516972C(arg0);
        }
    } else {
        func_15149514((s32) arg1, arg2, (s32) temp_a2, (s32) (temp_a2 + 4), (s32) arg0);
    }
}
void func_15143134(f32 *, f32 *, s32);
extern s32 (*D_8008FCA8[])(void *);
extern f32 D_800AB280[];
extern u8 D_800AB2D4[];

typedef struct {
    u8 *object;
    u8 unk4;
    u8 unk5;
    s8 unk6;
    u8 pad7;
} Game204660LinkPacket;

typedef struct {
    u8 pad0[5];
    u8 flags;
    u8 pad6[2];
    f32 vector[3];
} Game204660FlagLink;

typedef struct Func151D75C4Object {
    /* 0x000 */ u8 unk_00[0x1D4];
    /* 0x1D4 */ s32 unk_1D4;
    /* 0x1D8 */ u8 unk_1D8[0x140];
    /* 0x318 */ s32 unk_318;
    /* 0x31C */ u8 *unk_31C;
} Func151D75C4Object;

typedef struct Func151D75C4Arg0 {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ Game204660FlagLink unk_28;
    /* 0x3C */ u8 unk_3C[0x4];
    /* 0x40 */ Game204660LinkPacket unk_40;
} Func151D75C4Arg0;

s32 func_151D75C4(void *arg0) {
    Game204660LinkPacket *packet;
    u8 *object;
    Game204660FlagLink *link;

    link = &((Func151D75C4Arg0 *)arg0)->unk_28;
    packet = &((Func151D75C4Arg0 *)arg0)->unk_40;
    object = packet->object;
    if (*(s32 *)object == 0 || packet->unk4 != object[0x3B]) {
        return 0;
    }
    if (((Func151D75C4Object *)object)->unk_1D4 == 0) {
        link->flags &= ~1;
        return 1;
    }
    if (((Func151D75C4Object *)object)->unk_31C != 0 &&
        ((Func151D75C4Object *)object)->unk_31C[0x197] != 0 &&
        ((Func151D75C4Object *)object)->unk_318 != 0) {
        link->flags &= ~1;
        return 1;
    }
    if (object[7] != 0xFF) {
        link->flags &= ~1;
        return 1;
    }
    func_15143134((f32 *)((u8 *)D_800AB280 + packet->unk5 * 0xC), link->vector,
                  ((Func151D75C4Object *)object)->unk_1D4 + (D_800AB2D4[packet->unk5] << 6));
    link->flags |= 1;
    if (packet->unk6 != -1) {
        return D_8008FCA8[packet->unk6](arg0);
    }
    return 1;
}
typedef struct Func151D7724Owner {
    /* 0x00 */ u8 unk_00[0x84];
    /* 0x84 */ u16 unk_84;
    /* 0x86 */ u8 unk_86[0xE];
    /* 0x94 */ s32 unk_94;
} Func151D7724Owner;

typedef struct Func151D7724Arg0 {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ u8 *unk_40;
} Func151D7724Arg0;

s32 func_151D7724(u8 *arg0) {
    u8 *state = arg0 + 0x28;
    u8 *owner = ((Func151D7724Arg0 *)arg0)->unk_40;

    if ((((Func151D7724Owner *)owner)->unk_94 & 2) || (((Func151D7724Owner *)owner)->unk_84 == 4) ||
        (((Func151D7724Owner *)owner)->unk_84 == 0xA) || (((Func151D7724Owner *)owner)->unk_84 == 0xC)) {
        state[5] &= ~1;
    }
    return 1;
}
typedef struct Func151D7770Arg0 {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ u8 unk_28[0x18];
    /* 0x40 */ void *unk_40;
} Func151D7770Arg0;

typedef struct Func151D7770TempV0 {
    /* 0x00 */ u8 unk_00[0x84];
    /* 0x84 */ u16 unk_84;
} Func151D7770TempV0;

typedef struct Func151D7770TempV02 {
    /* 0x00 */ u8 unk_00[0x5];
    /* 0x05 */ u8 unk_05;
} Func151D7770TempV02;

s32 func_151D7770(void *arg0) {
    u8 *temp_v0;
    u8 *temp_v0_2;

    temp_v0 = (void *)(((Func151D7770Arg0 *)arg0)->unk_40);
    temp_v0_2 = (void *)((Func151D7770Arg0 *)arg0)->unk_28;
    if (((Func151D7770TempV0 *)temp_v0)->unk_84 == 0) {
        ((Func151D7770TempV02 *)temp_v0_2)->unk_05 = (u8)(((Func151D7770TempV02 *)temp_v0_2)->unk_05 & 0xFFFE);
    }
    return 1;
}
typedef struct Func151D779CArg0 {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ u8 unk_28[0x18];
    /* 0x40 */ void *unk_40;
} Func151D779CArg0;

typedef struct Func151D779CTempV0 {
    /* 0x00 */ u8 unk_00[0xAD];
    /* 0xAD */ u8 unk_AD;
} Func151D779CTempV0;

typedef struct Func151D779CTempV02 {
    /* 0x00 */ u8 unk_00[0x5];
    /* 0x05 */ u8 unk_05;
} Func151D779CTempV02;

s32 func_151D779C(void *arg0) {
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 temp_t7;

    temp_v0 = (void *)(((Func151D779CArg0 *)arg0)->unk_40);
    temp_v0_2 = (void *)((Func151D779CArg0 *)arg0)->unk_28;
    if (((Func151D779CTempV0 *)temp_v0)->unk_AD != 0) {
        ((Func151D779CTempV02 *)temp_v0_2)->unk_05 = (u8)(((Func151D779CTempV02 *)temp_v0_2)->unk_05 & 0xFFFE);
    }
    return 1;
}
typedef struct Game204660ActorState {
    s32 active;
} Game204660ActorState;

typedef struct Game204660Actor {
    u8 pad0[0x1C];
    s16 timer;
    u16 flags;
    u8 pad20[0x10];
    s8 mode;
    u8 pad31[0x67];
    Game204660ActorState * volatile state;
} Game204660Actor;

typedef struct Game204660ActorContext {
    u8 pad0[0x28];
    Game204660Actor *actor;
} Game204660ActorContext;

void func_151D77C8(Game204660ActorContext *arg0) {
    Game204660ActorState *temp_v1;
    Game204660Actor **temp_v0;
    s32 temp_t3;

    temp_v0 = &arg0->actor;
    if (*temp_v0 != 0) {
        temp_t3 = 0x14;
        temp_v1 = (*temp_v0)->state;
        (*temp_v0)->mode = 0;
        (*temp_v0)->flags &= 0xFFFD;
        (*temp_v0)->flags |= 8;
        (*temp_v0)->flags |= 1;
        (*temp_v0)->timer = temp_t3;
        temp_v1->active = 0;
        *temp_v0 = 0;
    }
}
void *func_15147A80(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);

typedef struct Game204660Spawn {
    Vec3i position;
    s16 fieldC;
    s16 fieldE;
    s32 field10;
    u8 field14;
    u8 field15;
    u8 pad16[2];
    s32 field18;
} Game204660Spawn;

typedef struct Game204660Link {
    void *owner;
    Vec3i position;
    f32 offset[3];
} Game204660Link;

typedef struct Func151D7830Arg0 {
    /* 0x00 */ u8 unk_00[0x1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02[0xA];
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 unk_0D[0x1B];
    /* 0x28 */ void *unk_28;
    /* 0x2C */ u8 unk_2C[0x4];
    /* 0x30 */ Vec3i unk_30;
} Func151D7830Arg0;

typedef struct Func151D7830Result {
    /* 0x00 */ u8 unk_00[0x98];
    /* 0x98 */ Vec3i *unk_98;
} Func151D7830Result;

void func_151D7830(void *arg0) {
    void *result;
    struct {
        Game204660Spawn spawn;
        Game204660Link link;
    } locals;
    Vec3i *source;

    locals.link.owner = arg0;
    source = &((Func151D7830Arg0 *)arg0)->unk_30;
    locals.link.position = *source;
    locals.link.offset[0] = 0.0f;
    locals.link.offset[1] = 0.0f;
    locals.link.offset[2] = 0.0f;
    locals.spawn.field15 = 0x19;
    locals.spawn.position = *source;
    locals.spawn.fieldC = 0x12C;
    locals.spawn.fieldE = 0x76;
    locals.spawn.field10 = 0x12;
    locals.spawn.field14 = 4;
    locals.spawn.field18 = 0;
    result = func_15147A80(&locals.spawn, (void *)0x20, 0x1C, 0xD,
                           0x10, 0x10, 0, 0, 0,
                           ((Func151D7830Arg0 *)arg0)->unk_0C,
                           ((Func151D7830Arg0 *)arg0)->unk_01);
    if (result != 0) {
        source = ((Func151D7830Result *)result)->unk_98;
        func_10022EC0(source, &locals.link, 0x1C);
        ((Func151D7830Arg0 *)arg0)->unk_28 = result;
    }
}
extern f32 D_800BE9A4;
void func_151D8718(void *, f32 *, f32);

typedef struct Func151D792CPoint {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ f32 unk_0C;
} Func151D792CPoint;

typedef struct Func151D792CArg0 {
    /* 0x00 */ u8 unk_00[0x1E];
    /* 0x1E */ u16 unk_1E;
    /* 0x20 */ u8 unk_20[0x5];
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u8 unk_26[0x6];
    /* 0x2C */ s8 unk_2C;
    /* 0x2D */ s8 unk_2D;
    /* 0x2E */ s8 unk_2E;
    /* 0x2F */ u8 unk_2F[0x25];
    /* 0x54 */ Vec3i unk_54;
    /* 0x60 */ u8 unk_60[0x34];
    /* 0x94 */ u8 *unk_94;
} Func151D792CArg0;

s32 func_151D792C(void *arg0) {
    u8 *points;

    points = ((Func151D792CArg0 *)arg0)->unk_94;
    if ((((Func151D792CArg0 *)arg0)->unk_2C < 2) &&
        (((Func151D792CArg0 *)arg0)->unk_1E & 8)) {
        return 0;
    } else {
        s32 index = ((Func151D792CArg0 *)arg0)->unk_2E;

        while (index != ((Func151D792CArg0 *)arg0)->unk_2D) {
            u8 *point;

            index--;
            if (index < 0) {
                index = ((Func151D792CArg0 *)arg0)->unk_25 - 1;
            }
            point = points + (index * 0x1C);
            func_151D8718(point, &((Func151D792CPoint *)point)->unk_0C, D_800BE9A4);
        }
    }
    if (((Func151D792CArg0 *)arg0)->unk_2C > 0) {
        ((Func151D792CArg0 *)arg0)->unk_54 =
            *(Vec3i *)((u8 (*)[0x1C])points)[((Func151D792CArg0 *)arg0)->unk_2D];
    } else {
        *(f32 *)((u8 *)arg0 + 0x54) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0x58) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0x5C) = 0.0f;
    }
    return 1;
}
typedef struct Game204660TrailOwner {
    u8 unknown0[0x2D];
    u8 flags;
    u8 unknown2E[2];
    Vec3f position;
} Game204660TrailOwner;

typedef struct Game204660TrailState {
    Game204660TrailOwner *owner;
    Vec3f previous;
    f32 time;
    f32 phase;
    f32 angle;
} Game204660TrailState;

typedef struct Game204660TrailPoint {
    Vec3f position;
    f32 velocity;
    f32 value10;
    u8 active;
    u8 unknown15[3];
    f32 value18;
} Game204660TrailPoint;

typedef struct Game204660Trail {
    u8 unknown0[0x10];
    Vec3f position;
    u8 unknown1C[2];
    u16 flags;
    u8 unknown20[5];
    u8 capacity;
    u8 unknown26[6];
    s8 count;
    s8 start;
    s8 end;
    u8 unknown2F[0x65];
    Game204660TrailPoint *points;
    Game204660TrailState *state;
} Game204660Trail;

s32 func_151D7A38(Game204660Trail *trail) {
    Game204660TrailState *state;
    Game204660TrailPoint *points;
    Vec3f endpoint;
    Game204660TrailOwner *owner;
    f32 phase;
    f32 reciprocal;
    f32 xDifference;
    f32 yDifference;
    f32 zDifference;
    f32 time;
    f32 timeStep;
    Vec3f position;
    f32 xStep;
    f32 yStep;
    f32 zStep;

    state = trail->state;
    points = trail->points;
    owner = state->owner;
    if (!(owner->flags & 1)) {
        return 0;
    }
    endpoint = owner->position;
    trail->position = endpoint;
    state->phase += 0.25f * D_800BE9A4;
    phase = state->phase;
    if (phase > 1.0f) {
        reciprocal = 1.0f / phase;
        time = state->time + D_800BE9A4;
        position = state->previous;
        xDifference = endpoint.x - state->previous.x;
        yDifference = endpoint.y - state->previous.y;
        zDifference = endpoint.z - state->previous.z;
        timeStep = time * reciprocal;
        xStep = xDifference * reciprocal;
        yStep = yDifference * reciprocal;
        zStep = zDifference * reciprocal;
        do {
            Game204660TrailPoint *point = &points[trail->end];
            point->position = position;
            point->velocity = 0.0f;
            point->value10 = 0.0f;
            point->active = 0;
            point->value18 = 0.0f;
            func_151D8718(point, &point->velocity, time);
            trail->end++;
            time -= timeStep;
            if (trail->end == trail->capacity) {
                trail->end = 0;
            }
            trail->count++;
            if (trail->end == trail->start) {
                trail->start++;
                if (trail->start == trail->capacity) {
                    trail->start = 0;
                }
                trail->count--;
            }
            position.x += xStep;
            position.y += yStep;
            position.z += zStep;
            state->phase -= 1.0f;
        } while (state->phase > 1.0f);
        state->previous = position;
        state->time = time;
    }
    return 1;
}
f32 func_15144528(f32, f32, f32);
extern f32 D_800AB2DC, D_800AB2E0, D_800AB2E4, D_800AB2E8;

s32 func_151D7CD0(Game204660Trail *trail) {
    f32 fraction;
    f32 inverse;
    f32 total;
    f32 fadeStart;
    f32 fadeSpan;
    Vec3f delta;
    f32 walkDistance;
    f32 fadeDistance;
    Vec3f *previous;
    Game204660TrailPoint *points;
    Game204660TrailState *state;
    s32 index;
    s32 walkIndex;
    s32 fadeIndex;
    f32 reciprocal;
    f32 measuredLength;

    state = trail->state;
    points = trail->points;
    if (trail->count >= 2) {
        total = 0.0f;
        index = trail->end;
        if (trail->flags & 2) {
            previous = &trail->position;
        } else {
            index--;
            if (index < 0) index = trail->capacity - 1;
            previous = &points[index].position;
        }
        do {
            Game204660TrailPoint *point;

            index--;
            if (index < 0) index = trail->capacity - 1;
            point = &points[index];
            delta.x = point->position.x - previous->x;
            delta.y = point->position.y - previous->y;
            delta.z = point->position.z - previous->z;
            measuredLength = func_15143E64(&delta);
            total += measuredLength;
            point->value10 = measuredLength;
            if (total > 80.0f) {
                if (point->value10 != 0) {
                    f32 excess;

                    inverse = 1.0f / point->value10;
                    excess = total - 80.0f;
                    fraction = excess * inverse;
                    point->position.x -= delta.x * fraction;
                    point->position.y -= delta.y * fraction;
                    point->position.z -= delta.z * fraction;
                    point->value10 *= 1.0f - fraction;
                }
                total = 80.0f;
                while (index != trail->start) {
                    trail->start++;
                    if (trail->start == trail->capacity) trail->start = 0;
                    trail->count--;
                }
            }
            previous = &point->position;
        } while (index != trail->start);
    }
    if (trail->count >= 2) {
        state->angle += -41.0f * D_800BE9A4;
        state->angle = func_15144528(state->angle, D_800AB2DC, -16384.0f);
        walkDistance = 0.0f;
        walkIndex = trail->end;
        do {
            Game204660TrailPoint *walkPoint;
            f32 phase;

            walkIndex--;
            if (walkIndex < 0) walkIndex = trail->capacity - 1;
            walkPoint = &points[walkIndex];
            walkDistance += walkPoint->value10;
            phase = state->angle + walkDistance * D_800AB2E0;
            walkPoint->value18 = func_15144528(phase,
                                               D_800AB2E4, -16384.0f);
        } while (walkIndex != trail->start);
    }
    if (trail->count >= 2) {
        fadeDistance = 0.0f;
        fadeStart = total * D_800AB2E8;
        fadeIndex = trail->end;
        fadeSpan = total - fadeStart;
        reciprocal = 1.0f / fadeSpan;
        do {
            Game204660TrailPoint *fadePoint;

            fadeIndex--;
            if (fadeIndex < 0) fadeIndex = trail->capacity - 1;
            fadePoint = &points[fadeIndex];
            if (fadeStart < fadeDistance) {
                f32 remainder;
                f32 alpha;

                remainder = fadeDistance - fadeStart;
                if (fadeSpan < remainder) remainder = fadeSpan;
                alpha = (fadeSpan - remainder) * reciprocal * 60.0f;
                fadePoint->active = (u32)alpha;
            } else {
                fadePoint->active = 60;
            }
            fadeDistance += fadePoint->value10;
        } while (fadeIndex != trail->start);
    }
    return 1;
}


typedef struct Game204660TrailVertex {
    s16 x, y, z;
    s16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Game204660TrailVertex;

void func_151D5D60(void *, s16, s32, void **, u8 *);
s32 func_15142E24(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *func_15142B7C(Gfx *, s32, s32);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, s32, s32, u8 *);
extern u8 D_80090CD4[];
extern s32 D_800A4AC8[][2];
extern s32 D_800D2C9C;
extern f32 D_800DD1D8[];
extern f32 D_800DD1E8[];

Gfx *func_151D80C4(Game204660Trail *trail, Gfx *gdl, s16 arg2) {
    Game204660TrailState *state;
    Vec3f next;
    Vec3f previous;
    s32 index;
    s32 last;
    Game204660TrailPoint *points;
    u8 flag;
    u8 previousAlpha;
    u8 alpha;
    f32 xOffset;
    f32 zOffset;
    f32 previousS;
    f32 s;
    u8 scale;
    Game204660TrailVertex *vtx;

    if (trail->count < 2) {
        return gdl;
    }
    points = trail->points;
    state = trail->state;
    func_151D5D60(&trail->unknown2F[85], arg2, (trail->capacity * 2 + 10) * sizeof(Game204660TrailVertex), (void **)&vtx, NULL);
    if (vtx == NULL) {
        return gdl;
    }
    flag = 1;
    gdl = (Gfx *)func_15142E24((s32)gdl, (s32)D_80090CD4, 0, 0, 0, 0, 0x1F, 0, 0, &flag, 0x3E);
    gdl = func_15142B7C(gdl, 0x200005, 0x1F0600);
    gdl = func_1513F4E4(gdl, 0x4C, &flag);
    gdl = func_15142FBC(gdl, D_800D2C9C | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, D_800A4AC8[1][0] | D_800A4AC8[1][1], &flag);
    if (trail->flags & 2) {
        index = trail->end - 1;
        if (index < 0) {
            index = trail->capacity - 1;
        }
        previous = trail->position;
        previousAlpha = 0;
        previousS = state->angle;
    } else {
        s32 cursor;

        cursor = trail->end - 1;
        if (cursor < 0) {
            cursor = trail->capacity - 1;
        }
        index = cursor - 1;
        if (index < 0) {
            index = trail->capacity - 1;
        }
        previous = points[cursor].position;
        previousAlpha = points[cursor].active;
        previousS = points[cursor].value18;
    }
    next = points[index].position;
    xOffset = D_800DD1E8[arg2] * 5.5f;
    zOffset = D_800DD1D8[arg2] * 5.5f;
    alpha = points[index].active;
    s = points[index].value18;
    if (trail->flags & 8) {
        scale = (u8)(*(s16 *)((u8 *)trail + 0x1C) * 12);
    } else {
        scale = 0xFF;
    }
    previousAlpha = (previousAlpha * scale) >> 8;
    vtx->x = previous.x + xOffset;
    vtx->y = previous.y;
    vtx->z = previous.z - zOffset;
    vtx->s = previousS;
    vtx->t = 0x800;
    vtx->r = 0xFF;
    vtx->g = 0xFF;
    vtx->b = 0xFF;
    vtx->a = previousAlpha;
    vtx->flag = 0;
    vtx++;
    vtx->x = previous.x - xOffset;
    vtx->y = previous.y;
    vtx->z = previous.z + zOffset;
    vtx->s = previousS;
    vtx->t = 0;
    vtx->r = 0xFF;
    vtx->g = 0xFF;
    vtx->b = 0xFF;
    vtx->a = previousAlpha;
    vtx->flag = 0;
    vtx++;
    do {
        alpha = (alpha * scale) >> 8;
        vtx->x = next.x + xOffset;
        vtx->y = next.y;
        vtx->z = next.z - zOffset;
        vtx->s = s;
        vtx->t = 0x800;
        vtx->r = 0xFF;
        vtx->g = 0xFF;
        vtx->b = 0xFF;
        vtx->a = alpha;
        vtx->flag = 0;
        vtx++;
        vtx->x = next.x - xOffset;
        vtx->y = next.y;
        vtx->z = next.z + zOffset;
        vtx->s = s;
        vtx->t = 0;
        vtx->r = 0xFF;
        vtx->g = 0xFF;
        vtx->b = 0xFF;
        vtx->a = alpha;
        vtx->flag = 0;
        vtx++;
        gSPVertex(gdl++, vtx - 4, 4, 0);
        gSP1Triangle(gdl++, 0, 1, 2, 0);
        gSP1Triangle(gdl++, 1, 3, 2, 0);
        if (s < previousS) {
            func_10022EC0(vtx, vtx - 2, 0x20);
            vtx[-2].s -= 0x8000;
            vtx++;
            vtx[-2].s -= 0x8000;
            vtx++;
        }
        last = index;
        index--;
        if (index < 0) {
            index = trail->capacity - 1;
        }
        next = points[index].position;
        alpha = points[index].active;
        previousS = points[last].value18;
        s = points[index].value18;
    } while (last != trail->start);
    return gdl;
}
extern f32 D_800AB2EC;
extern f32 D_800AB2F0;

typedef struct Func151D8718Arg0 {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ f32 unk_04;
} Func151D8718Arg0;

void func_151D8718(void *arg0, f32 *arg1, f32 arg2) {
    f32 temp_fv1;

    temp_fv1 = *arg1;
    *arg1 += D_800AB2EC * arg2;
    ((Func151D8718Arg0 *)arg0)->unk_04 = (f32) (((Func151D8718Arg0 *)arg0)->unk_04 + ((temp_fv1 * arg2) + (D_800AB2F0 * (arg2 * arg2))));
}
typedef struct Func151D8764Leaf {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ s32 unk_28;
} Func151D8764Leaf;

typedef struct Func151D8764Arg0 {
    /* 0x00 */ u8 unk_00[0x98];
    /* 0x98 */ void **unk_98;
} Func151D8764Arg0;

void func_151D8764(void *arg0) {
    register void **link = ((Func151D8764Arg0 *)arg0)->unk_98;
    register void *leaf = *link;

    if (leaf) {
        ((Func151D8764Leaf *)leaf)->unk_28 = 0;
    }
}
/* Call context: func_151D8764: unique active project prototype */
void func_151D8780(void *arg0) {
    func_151D8764(arg0);
    func_151478F4(arg0);
}
/* Call context: func_151D8764: unique active project prototype */
void func_151D87AC(void *arg0) {
    func_151D8764(arg0);
    func_15147928(arg0);
}
