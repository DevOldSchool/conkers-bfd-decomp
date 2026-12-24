#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_204660.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_render_effect_lifecycles.md
 */

/* Attachment points and their joints.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const f32 D_800AB280[7][3] = {
    { -21.0f, -12.0f, 32.0f },
    { -22.0f, -4.0f, 16.0f },
    { -8.0f, 24.0f, 2.0f },
    { -24.0f, 16.0f, 18.0f },
    { 6.0f, 14.0f, 35.0f },
    { 35.0f, 27.0f, 59.0f },
    { -79.0f, 18.0f, 36.0f },
};
const u8 D_800AB2D4[7] = { 15, 17, 15, 2, 6, 6, 14 };

void *func_10022EC0(void *, const void *, u32);

s32 func_151D71B0(s16 arg0, u8 arg1, u8 arg2, f32 arg3,
                  s32 arg4, u8 arg5, s32 arg6) {
    TimedEffect *result;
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
        func_10022EC0(result + 1, &packet, 0x18);
    }
    return (s32)result;
}
void func_151D7830(struct TimedEffect *);
void func_151D77C8();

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
    Game204660ActorState *state;
} Game204660Actor;

typedef struct Game204660ActorContext {
    u8 pad0[0x28];
    Game204660Actor *actor;
} Game204660ActorContext;

/* Whom a point follows; func_151D74B0 fills it in. */
typedef struct Game204660FollowOwner {
    struct127 *actor;
    u8 actorKey;            // the actor's unique_id
    u8 point;               // row of D_800AB280 and D_800AB2D4
    s8 check;               // row of D_8008FCA8, -1 for none
    u8 unk_07;
} Game204660FollowOwner;

typedef struct Game204660Follow {
    TrailEffect *trail;     // from func_151D7830 while the point moves
    u8 callbackSet;         // row of D_8008FCA0
    u8 flags;               // 1: the position is valid
    u8 unk_06[2];
    Vec3f position;
    f32 unk_14;
    Game204660FollowOwner owner;
} Game204660Follow;

void func_151D7264(TimedEffect *arg0) {
    Game204660Follow *link;
    Vec3f previous;
    u8 flag;
    Vec3f delta;

    link = (Game204660Follow *)(arg0 + 1);
    previous = link->position;
    flag = link->flags & 1;
    if (D_8008FCA0[((Game204660Follow *)(arg0 + 1))->callbackSet](arg0) == 0) {
        arg0->timer = -1;
        arg0->flags |= 1;
        return;
    }
    if (link->flags & 1) {
        if (flag != 0) {
            delta.x = link->position.x - previous.x;
            delta.y = link->position.y - previous.y;
            delta.z = link->position.z - previous.z;
            if (func_15143E64(&delta) < link->unk_14) {
                if (link->trail == NULL) {
                    func_151D7830(arg0);
                }
            } else {
                func_151D77C8((Game204660ActorContext *)arg0);
            }
        } else {
            func_151D77C8((Game204660ActorContext *)arg0);
        }
    } else {
        func_151D77C8((Game204660ActorContext *)arg0);
    }
}

/* The payload of what func_151D71B0 makes. The actor is what its callers add. */
void func_151D73A8(void *arg0, s32 arg1, u8 arg2) {
    u8 *selector;

    selector = &((Game204660Follow *)((TimedEffect *)arg0 + 1))->callbackSet;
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

void func_151D747C(struct127 *arg0) {
    struct {
        void *sp18;
        u8 sp1C;
    } sp;

    sp.sp18 = arg0;
    sp.sp1C = arg0->unique_id;
    func_151494E0(&sp, 0x3D);
}
void *func_10022EC0(void *, const void *, u32);
s32 func_151D71B0(s16, u8, u8, f32, s32, u8, s32);

void func_151D74B0(struct127 *arg0, u8 arg1, s8 arg2, u8 arg3, s32 arg4) {
    Game204660FollowOwner packet;
    s32 temp_v0;

    packet.actor = arg0;
    packet.actorKey = arg0->unique_id;
    packet.point = arg1;
    packet.check = arg2;
    temp_v0 = func_151D71B0(0x12C, 0, 0, 12.0f, 8, (s32)arg3, arg4);
    if (temp_v0 != 0) {
        func_10022EC0((void *)(temp_v0 + 0x40), &packet, 8);
    }
}
void func_15149514(s32, u8, s32, s32, s32);

void func_151D7538(TimedEffect *arg0, EffectEvent *arg1, u8 arg2) {
    Game204660FollowOwner *temp_a2;

    temp_a2 = &((Game204660Follow *)(arg0 + 1))->owner;
    if (arg2 == 0x3D) {
        if (arg1->subject.address == (s32)temp_a2->actor) {
            goto hit;
        }
        if (arg1->unk_04.key == temp_a2->actorKey) {
        hit:
            func_1516972C(arg0);
        }
    } else {
        func_15149514((s32) arg1, arg2, (s32) temp_a2, (s32) &temp_a2->actorKey, (s32) arg0);
    }
}
void func_15143134(const f32 *, f32 *, s32);

s32 func_151D75C4(void *arg0) {
    Game204660FollowOwner *packet;
    struct127 *object;
    Game204660Follow *link;

    link = (Game204660Follow *)((TimedEffect *)arg0 + 1);
    packet = &((Game204660Follow *)((TimedEffect *)arg0 + 1))->owner;
    object = packet->actor;
    if (object->interaction_state == 0 || object->unique_id != packet->actorKey) {
        return 0;
    }
    if ((s32)object->jointMatrices == 0) {
        link->flags &= ~1;
        return 1;
    }
    if (object->extension != 0 &&
        object->extension->firstPersonView != 0 &&
        (s32)object->camera != 0) {
        link->flags &= ~1;
        return 1;
    }
    if (object->opacity != 0xFF) {
        link->flags &= ~1;
        return 1;
    }
    func_15143134((f32 *)D_800AB280[packet->point], &link->position.x,
                  (s32)object->jointMatrices + (D_800AB2D4[packet->point] << 6));
    link->flags |= 1;
    if (packet->check != -1) {
        return D_8008FCA8[packet->check](arg0);
    }
    return 1;
}
s32 func_151D7724(TimedEffect *arg0) {
    Game204660Follow *state = (Game204660Follow *)(arg0 + 1);
    struct127 *owner = ((Game204660Follow *)(arg0 + 1))->owner.actor;

    if ((owner->hiddenParts & 2) || (owner->animationId.uh == 4) ||
        (owner->animationId.uh == 0xA) || (owner->animationId.uh == 0xC)) {
        state->flags &= ~1;
    }
    return 1;
}
s32 func_151D7770(TimedEffect *arg0) {
    struct127 *temp_v0;
    Game204660Follow *temp_v0_2;

    temp_v0 = ((Game204660Follow *)(arg0 + 1))->owner.actor;
    temp_v0_2 = (Game204660Follow *)(arg0 + 1);
    if (temp_v0->animationId.uh == 0) {
        temp_v0_2->flags = (u8)(temp_v0_2->flags & 0xFFFE);
    }
    return 1;
}
s32 func_151D779C(TimedEffect *arg0) {
    struct127 *temp_v0;
    Game204660Follow *temp_v0_2;
    u8 temp_t7;

    temp_v0 = ((Game204660Follow *)(arg0 + 1))->owner.actor;
    temp_v0_2 = (Game204660Follow *)(arg0 + 1);
    if (temp_v0->in_water != 0) {
        temp_v0_2->flags = (u8)(temp_v0_2->flags & 0xFFFE);
    }
    return 1;
}
void func_151D77C8(Game204660ActorContext *arg0) {
    Game204660ActorState *temp_v1;
    Game204660Actor **temp_v0;

    temp_v0 = &arg0->actor;
    if (*temp_v0 != 0) {
        temp_v1 = (*temp_v0)->state;
        (*temp_v0)->mode = 0;
        (*temp_v0)->flags &= 0xFFFD;
        (*temp_v0)->flags |= 8;
        (*temp_v0)->flags |= 1;
        (*temp_v0)->timer = 0x14;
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

void func_151D7830(TimedEffect *arg0) {
    TrailEffect *result;
    struct {
        Game204660Spawn spawn;
        Game204660Link link;
    } locals;
    Vec3i *source;

    locals.link.owner = arg0;
    source = (Vec3i *)&((Game204660Follow *)(arg0 + 1))->position;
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
                           arg0->unk_0C,
                           arg0->link.group);
    if (result != 0) {
        source = result->data;
        func_10022EC0(source, &locals.link, 0x1C);
        ((Game204660Follow *)(arg0 + 1))->trail = result;
    }
}
void func_151D8718(Vec3f *, f32 *, f32);

s32 func_151D792C(void *arg0) {
    u8 *points;

    points = *(u8 **)((u8 *)arg0 + 0x94);
    if ((*(s8 *)((u8 *)arg0 + 0x2C) < 2) &&
        (*(u16 *)((u8 *)arg0 + 0x1E) & 8)) {
        return 0;
    } else {
        s32 index = *(s8 *)((u8 *)arg0 + 0x2E);

        while (index != *(s8 *)((u8 *)arg0 + 0x2D)) {
            u8 *point;

            index--;
            if (index < 0) {
                index = *(u8 *)((u8 *)arg0 + 0x25) - 1;
            }
            point = points + (index * 0x1C);
            func_151D8718((Vec3f *)point, (f32 *)(point + 0xC), D_800BE9A4);
        }
    }
    if (*(s8 *)((u8 *)arg0 + 0x2C) > 0) {
        *(Vec3i *)((u8 *)arg0 + 0x54) =
            *(Vec3i *)((u8 (*)[0x1C])points)[*(s8 *)((u8 *)arg0 + 0x2D)];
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
            func_151D8718((Vec3f *)point, &point->velocity, time);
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
        state->angle = func_15144528(state->angle, 16383.0f, -16384.0f);
        walkDistance = 0.0f;
        walkIndex = trail->end;
        do {
            Game204660TrailPoint *walkPoint;
            f32 phase;

            walkIndex--;
            if (walkIndex < 0) walkIndex = trail->capacity - 1;
            walkPoint = &points[walkIndex];
            walkDistance += walkPoint->value10;
            phase = state->angle + walkDistance * 46.879997f;
            walkPoint->value18 = func_15144528(phase,
                                               16383.0f, -16384.0f);
        } while (walkIndex != trail->start);
    }
    if (trail->count >= 2) {
        fadeDistance = 0.0f;
        fadeStart = total * 0.29900002f;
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
    func_151D5D60((u8 *)trail + 0x84, arg2, (trail->capacity * 2 + 10) * sizeof(Game204660TrailVertex), (void **)&vtx, NULL);
    if (vtx == NULL) {
        return gdl;
    }
    flag = 1;
    gdl = (Gfx *)func_15142E24((s32)gdl, (s32)&D_80090B60[31], 0, 0, 0, 0, 0x1F, 0, 0, &flag, 0x3E);
    gdl = func_15142B7C(gdl, 0x200005, 0x1F0600);
    gdl = func_1513F4E4(gdl, 0x4C, &flag);
    gdl = func_15142FBC(gdl, D_800D2C9C | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, D_800A4AC8[1][0] | D_800A4AC8[1][1], &flag);
    if (*(u16 *)((u8 *)trail + 0x1E) & 2) {
        index = trail->end - 1;
        if (index < 0) {
            index = trail->capacity - 1;
        }
        previous = trail->position;
        previousAlpha = 0;
        previousS = *(f32 *)((u8 *)state + 0x18);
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
    if (*(u16 *)((u8 *)trail + 0x1E) & 8) {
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

void func_151D8718(Vec3f *arg0, f32 *arg1, f32 arg2) {
    f32 temp_fv1;

    temp_fv1 = *arg1;
    *arg1 += 0.23400001f * arg2;
    arg0->y = (f32) (arg0->y + ((temp_fv1 * arg2) + (0.117000006f * (arg2 * arg2))));
}
void func_151D8764(TrailEffect *arg0) {
    register void **link = (void **)arg0->data;
    register void *leaf = *link;

    if (leaf) {
        ((Game204660Follow *)((TimedEffect *)leaf + 1))->trail = NULL;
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

/*
 * This unit's complete .data section, 0x8008FCA0-0x8008FCB4 plus end-of-object
 * padding to 0x8008FCC0: the test table indexed by the byte at 0x2C, the
 * message table and the packet table, all holding this unit's functions.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 (*D_8008FCA0[])(void *) = { func_151D75C4 };
void (*D_8008FCA4[])(void *, s32, u8) = { (void (*)(void *, s32, u8))func_151D7538 };
s32 (*D_8008FCA8[])(void *) = {
    (s32 (*)(void *))func_151D7724,
    (s32 ( *)(void*))func_151D7770,
    (s32 ( *)(void*))func_151D779C,
};
