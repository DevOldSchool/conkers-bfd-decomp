#include "types.h"
#include "game_functions.h"
#include <PR/mbi.h>

/*
 * Reviewed source unit: src/game/game_1FA770.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151CDE20
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void *func_10022EC0(void *, const void *, u32);

typedef struct Game1FA770Packet {
    void *field_0;
    s32 field_4;
    s32 field_8;
    s8 field_C;
    u8 padD[3];
} Game1FA770Packet;

s32 func_151CD2C0(void *arg0, u8 arg1, s32 arg2) {
    s32 result;
    Game1FA770Packet packet;

    packet.field_0 = arg0;
    packet.field_4 = *(s32 *)((u8 *)arg0 + 0x18);
    packet.field_8 = 0;
    packet.field_C = (s8) *(s32 *)((u8 *)arg0 + 0x1C);
    result = (s32)func_15149130(0x12C, -1, -1, -1, 0, 0x1E, 0x10, (s32) arg1, arg2);
    if (result != 0) {
        func_10022EC0((void *)(result + 0x28), &packet, 0x10);
    }
    return result;
}
void func_151CD35C(s32 arg0) {
    s32 sp1C;

    if ((arg0 >= 0) && (arg0 < 4)) {
        sp1C = arg0;
        func_151494E0(&sp1C, 0x17);
    }
}
void func_151CD394(s32 arg0) {
    s32 sp1C;

    if ((arg0 >= 0) && (arg0 < 4)) {
        sp1C = arg0;
        func_151494E0(&sp1C, 0x18);
    }
}
typedef struct Game1FA770DispatchState {
    void *object;
    s32 id;
    void *handle;
    u8 field_C;
} Game1FA770DispatchState;

typedef struct Game1FA770DispatchOwner {
    u8 pad0;
    u8 field_1;
    u8 pad2[0xA];
    u8 field_C;
    u8 padD[0x1B];
    Game1FA770DispatchState state;
} Game1FA770DispatchOwner;

typedef struct Game1CD4C0Source {
    s16 x;
    s16 y;
    s16 z;
    s16 vertical;
    s16 delta;
} Game1CD4C0Source;
s32 func_151CD4C0(Game1CD4C0Source *, u8, s32, u8, s32);
typedef struct Game1FA770Object Game1FA770Object;
void func_151CE47C(Game1FA770Object *);

void func_151CD3CC(Game1FA770DispatchOwner *arg0, s32 *arg1, u8 arg2) {
    s32 event = arg2;
    Game1FA770DispatchState *state = &arg0->state;
    if (event == 0x17) {
        s32 id = state->id;

        if ((id == *arg1) && (state->handle == 0)) {
            state->handle = (void *)func_151CD4C0(state->object, state->field_C, id, arg0->field_C, arg0->field_1);
            *(s8 *)((u8 *)state->object + 0x14) = 0;
        }
    } else if (event == 0x18) {
        if (state->id == *arg1) {
            void *handle = state->handle;

            if (handle != 0) {
                func_151CE47C(handle);
            }
        }
    } else if ((event == 0x23) && (state->id == *arg1)) {
        state->handle = 0;
        *(s8 *)((u8 *)state->object + 0x14) = 1;
    }
}

void *func_15147A80(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);
extern f32 D_800AAFB4;
extern f32 D_800AAFB8;
extern f32 D_800AAFBC;

typedef struct Game1CD4C0Spawn {
    Vec3f position;
    s16 duration;
    s16 count;
    s32 mode;
    u8 layer;
    u8 kind;
    u8 pad16[2];
    s32 zero;
} Game1CD4C0Spawn;

typedef struct Game1CD4C0Data {
    f32 values[18];
    s32 id;
    u8 shade;
    u8 pad4D[3];
} Game1CD4C0Data;

typedef struct Game1CD4C0Element {
    u8 pad0[0x98];
    Game1CD4C0Data *data;
} Game1CD4C0Element;

s32 func_151CD4C0(Game1CD4C0Source *arg0, u8 arg1, s32 arg2, u8 arg3, s32 arg4) {
    Game1CD4C0Element *result;
    Game1CD4C0Spawn spawn;
    Game1CD4C0Data data;
    f32 vertical;

    vertical = arg0->vertical;
    spawn.kind = 0x23;
    spawn.position.x = arg0->x;
    spawn.position.y = arg0->y + arg0->delta;
    spawn.position.z = arg0->z;
    spawn.duration = 0x12C;
    spawn.count = 0x34;
    spawn.mode = 0xB;
    data.values[17] = arg0->y;
    data.values[0] = vertical * 0.125f;
    data.values[4] = D_800AAFB4;
    data.values[2] = 0.0f;
    data.values[3] = 0.0f;
    data.values[1] = vertical * 0.125f;
    data.values[5] = D_800AAFB8;
    data.values[6] = spawn.position.x;
    data.values[7] = spawn.position.z;
    data.values[9] = vertical * 0.875f;
    data.values[13] = data.values[9];
    data.values[10] = vertical * 0.0625f;
    data.values[11] = 0.0f;
    data.values[12] = D_800AAFBC;
    data.values[16] = 0.0f;
    data.id = arg2;
    data.values[14] = -16384.0f;
    data.values[15] = -16384.0f;
    data.values[8] = 0.0f;
    data.shade = arg1;
    spawn.zero = 0;
    spawn.layer = 7;
    result = func_15147A80(&spawn, (void *)0x50, 0x1C, 9, 9, 9, 0, 0, 0, arg3, arg4);
    if (result != 0) {
        func_10022EC0(result->data, &data, 0x50);
    }
    return (s32)result;
}

typedef struct Game1FA770Particle {
    Vec3f position;
    f32 velocity;
    f32 phase;
    s16 alpha;
    u8 unk_16[2];
    f32 angle;
} Game1FA770Particle;

extern f32 D_800BE9A4;

s32 func_151CD674(u8 *actor) {
    u8 *owner;
    Game1FA770Particle *particles;
    Game1FA770Particle *particle;
    s32 cursor;
    f32 velocity;
    f32 gravity;
    f32 acceleration;
    f32 step;
    f32 travel;
    f32 squared;

    owner = *(u8 **)(actor + 0x98);
    particles = *(Game1FA770Particle **)(actor + 0x94);
    if ((*(s8 *)(actor + 0x2C) < 2) && (*(u16 *)(actor + 0x1E) & 8)) {
        return 0;
    }
    cursor = *(s8 *)(actor + 0x2E);
    if (cursor != *(s8 *)(actor + 0x2D)) {
        gravity = -0.25500003f;
        acceleration = -0.12750001f;
        do {
            cursor--;
            if (cursor < 0) {
                cursor = actor[0x25] - 1;
            }
            particle = &particles[cursor];
            velocity = particle->velocity;
            step = D_800BE9A4;
            travel = velocity * step;
            squared = step * step;
            particle->position.y = particle->position.y + (travel + acceleration * squared);
            particle->velocity = (f32)velocity + gravity * D_800BE9A4;
            if (particle->position.y < *(f32 *)(owner + 0x44)) {
                if (cursor != *(s8 *)(actor + 0x2D)) {
                    do {
                        *(s8 *)(actor + 0x2D) += 1;
                        if (actor[0x25] == *(s8 *)(actor + 0x2D)) {
                            *(s8 *)(actor + 0x2D) = 0;
                        }
                        *(s8 *)(actor + 0x2C) -= 1;
                    } while (cursor != *(s8 *)(actor + 0x2D));
                }
                particles[*(s8 *)(actor + 0x2D)].position.y = *(f32 *)(owner + 0x44);
            }
        } while (cursor != *(s8 *)(actor + 0x2D));
    }
    *(Vec3i *)(actor + 0x54) = *(Vec3i *)(actor + 0x10);
    return 1;
}
/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);
f32 func_150ADA68();                                /* extern */
f32 func_15144B68(f32);                             /* extern */
extern f32 D_800BE9A4;

typedef struct Game1FA770Position {
    f32 x, z;
} Game1FA770Position;

typedef struct Game1FA770Owner {
    f32 radiusX, radiusZ;
    f32 angleX, angleZ;
    f32 spinX, spinZ;
    Game1FA770Position position;
    f32 y;
    f32 phaseBase;
    f32 phaseRadius;
    f32 phaseAngle;
    f32 phaseSpin;
    f32 phase;
    f32 angle;
    f32 targetAngle;
    f32 steps;
    f32 floor;
    s32 id;
    u8 texture;
} Game1FA770Owner;

typedef struct Game1FA770Trail {
    u8 unk_00[0x10];
    Vec3f position;
    u8 unk_1C[2];
    u16 flags;
    u8 unk_20[5];
    u8 capacity;
    u8 unk_26[6];
    s8 count;
    s8 tail;
    s8 head;
    u8 unk_2F[0x55];
    void *buffers[4];
    Game1FA770Particle *particles;
    Game1FA770Owner *owner;
} Game1FA770Trail;

s32 func_151CD7BC(Game1FA770Trail *arg0) {
    Game1FA770Owner *owner;
    Game1FA770Particle *particles;
    f32 inv;
    f32 y;
    f32 stepY;
    f32 dz;
    f32 dx;
    Game1FA770Position position;
    f32 phase;
    f32 angle;
    f32 dPhase;
    f32 stepX;
    f32 stepZ;
    f32 dAngle;
    Game1FA770Particle *particle;
    s32 tail;
    f32 step;

    owner = arg0->owner;
    particles = arg0->particles;
    owner->angleX += owner->spinX * D_800BE9A4;
    owner->angleZ += owner->spinZ * D_800BE9A4;
    owner->angleX = func_15144B68(owner->angleX);
    owner->angleZ = func_15144B68(owner->angleZ);
    owner->phaseAngle += owner->phaseSpin * D_800BE9A4;
    owner->phaseAngle = func_15144B68(owner->phaseAngle);
    owner->steps += 0.273013f * D_800BE9A4;
    owner->targetAngle += (10220.0f + func_150ADA68() * 9434.0f) * 0.01f * D_800BE9A4;
    while (owner->targetAngle >= 16384.0f) {
        owner->targetAngle -= 16384.0f;
    }
    if (owner->steps > 1.0f) {
        inv = 1.0f / owner->steps;
        y = owner->y + D_800BE9A4;
        stepY = -(y * inv);
        position = owner->position;
        dx = func_15047D60(owner->angleX) * owner->radiusX + arg0->position.x - owner->position.x;
        dz = func_15047D60(owner->angleZ) * owner->radiusZ + arg0->position.z - owner->position.z;
        dPhase = func_15047D60(owner->phaseAngle) * owner->phaseRadius + owner->phaseBase - owner->phase;
        dAngle = owner->targetAngle - owner->angle;
        phase = owner->phase;
        angle = owner->targetAngle;
        stepX = dx * inv;
        stepZ = dz * inv;
        while (owner->steps > 1.0f) {
            particle = &particles[arg0->head];
            particle->position.x = position.x;
            particle->position.y = arg0->position.y;
            particle->position.z = position.z;
            particle->velocity = -3.772f;
            particle->phase = phase;
            particle->alpha = 0xFF;
            particle->angle = angle;
            step = D_800BE9A4;
            particle->position.y += -3.772f * step + -0.12750001f * (step * step);
            particle->velocity += -0.25500003f * D_800BE9A4;
            arg0->head++;
            if (arg0->head == arg0->capacity) {
                arg0->head = 0;
            }
            tail = arg0->tail;
            arg0->count++;
            if (tail == arg0->head) {
                arg0->tail = tail + 1;
                if (arg0->tail == arg0->capacity) {
                    arg0->tail = 0;
                }
                arg0->count--;
            }
            phase += dPhase * inv;
            angle += dAngle * inv;
            position.x += stepX;
            position.z += stepZ;
            y += stepY;
            owner->steps -= 1.0f;
        }
        owner->position = position;
        owner->phase = phase;
        owner->angle = angle;
        owner->y = y;
    }
    return 1;
}

f32 fabsf(f32);
#pragma intrinsic (fabsf)

s32 func_151CDB94(void *arg0) {
    u8 *base;
    s32 prev;
    s32 i;
    u8 *first;
    u8 *entry;
    f32 span;
    f32 inv;
    f32 diff;
    f32 scale;
    f32 ratio;

    base = *(u8 **)((u8 *)arg0 + 0x94);
    if (*(s8 *)((u8 *)arg0 + 0x2C) <= 0) {
        return 1;
    }
    prev = *(s8 *)((u8 *)arg0 + 0x2E) - 1;
    if (prev < 0) {
        prev = *(u8 *)((u8 *)arg0 + 0x25) - 1;
    }
    first = *(s8 *)((u8 *)arg0 + 0x2D) * 0x1C + base;
    span = fabsf(*(f32 *)(prev * 0x1C + base + 4) - *(f32 *)(first + 4));
    if (span == 0.0f) {
        return 1;
    }
    inv = 1.0f / span;
    scale = inv * 10.0f;
    i = *(s8 *)((u8 *)arg0 + 0x2D);
    do {
        entry = i * 0x1C + base;
        diff = *(f32 *)(entry + 4) - *(f32 *)(first + 4);
        *(s16 *)(entry + 0x14) = 0xFF;
        if (diff < span * 0.19700001f) {
            ratio = inv * 5.076142f;
            *(s16 *)(entry + 0x14) = (u32)(diff * ratio * 255.0f) & 0xFF;
        } else if (span - span * 0.1f < diff) {
            *(s16 *)(entry + 0x14) = (u32)((span - diff) * scale * 255.0f) & 0xFF;
        }
        i++;
        if (i >= *(u8 *)((u8 *)arg0 + 0x25)) {
            i = 0;
        }
    } while (i != *(s8 *)((u8 *)arg0 + 0x2E));
    return 1;
}
typedef struct Game1FA770TextureInfo {
    u8 data[0xC];
} Game1FA770TextureInfo;

void func_151D5D60(void *, s16, s32, void **, u8 *);
s32 func_15142E24(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142B7C(Gfx *, s32, s32);
Gfx *func_15142FBC(Gfx *, s32, s32, u8 *);
extern Game1FA770TextureInfo D_80090B60[];
extern s32 D_800AAEE0[];
extern s32 D_800A4AC8[][2];
extern s32 D_800D2C9C;
extern f32 D_800DD1D8[], D_800DD1E8[];

typedef struct Game1FA770ParticleBuffer {
    Game1FA770Particle entries[1];
} Game1FA770ParticleBuffer;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151CDE20 CURRENT (2650) */
Gfx *func_151CDE20(Game1FA770Trail *trail, Gfx *gdl, s16 view) {
    Vtx *vtx;
    Game1FA770ParticleBuffer *points;
    Game1FA770Owner *owner;
    u8 changed;
    s32 wrap;
    s32 index;
    Vec3f to;
    Vec3f from;
    s32 prev;
    f32 dz;
    f32 dx;

    if (trail->count >= 2) {
        func_151D5D60(trail->buffers, view, (trail->capacity << 5) + 0xA0, (void **)&vtx, NULL);
        if (vtx != NULL) {
            points = (Game1FA770ParticleBuffer *)trail->particles;
            owner = trail->owner;
            changed = 1;
            gdl = (Gfx *)func_15142E24((s32)gdl, (s32)&D_80090B60[D_800AAEE0[owner->texture]], 0, 0, 0, 0,
                                       D_800AAEE0[owner->texture], 0, 0, &changed, 3);
            gdl = func_1513F4E4(gdl, 0x4E, &changed);
            gdl = func_15142B7C(gdl, 0x200005, 0x1F0600);
            gdl = func_15142FBC(gdl, D_800D2C9C | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20,
                                D_800A4AC8[3][0] | D_800A4AC8[3][1], &changed);
            if (trail->flags & 2) {
                prev = trail->head - 1;
                if (prev < 0) { prev = trail->capacity - 1; }
                from = trail->position;
                index = prev;
            } else {
                index = trail->head - 1;
                if (index < 0) { index = trail->capacity - 1; }
                prev = index - 1;
                if (prev < 0) { prev = trail->capacity - 1; }
                from = points->entries[index].position;
            }
            to = points->entries[prev].position;
            dz = points->entries[index].phase;
            dx = dz;
            dz *= D_800DD1D8[view];
            dx *= D_800DD1E8[view];
            vtx->v.ob[0] = from.x + dx;
            vtx->v.ob[1] = from.y;
            vtx->v.ob[2] = from.z - dz;
            vtx->v.tc[0] = 0;
            vtx->v.tc[1] = points->entries[index].angle;
            vtx->v.cn[0] = 0xFF;
            vtx->v.cn[1] = 0xFF;
            vtx->v.cn[2] = 0xFF;
            vtx->v.cn[3] = points->entries[index].alpha;
            vtx->v.flag = 0;
            vtx++;
            vtx->v.ob[0] = from.x - dx;
            vtx->v.ob[1] = from.y;
            vtx->v.ob[2] = from.z + dz;
            vtx->v.tc[0] = 0x7FF;
            vtx->v.tc[1] = points->entries[index].angle;
            vtx->v.cn[0] = 0xFF;
            vtx->v.cn[1] = 0xFF;
            vtx->v.cn[2] = 0xFF;
            vtx->v.cn[3] = points->entries[index].alpha;
            vtx->v.flag = 0;
            vtx++;
            do {
                dz = points->entries[prev].phase;
                dx = points->entries[prev].phase;
                dz *= D_800DD1D8[view];
                dx *= D_800DD1E8[view];
                vtx->v.ob[0] = to.x + dx;
                vtx->v.ob[1] = to.y;
                vtx->v.ob[2] = to.z - dz;
                vtx->v.tc[0] = 0;
                vtx->v.tc[1] = points->entries[prev].angle;
                vtx->v.cn[0] = 0xFF;
                vtx->v.cn[1] = 0xFF;
                vtx->v.cn[2] = 0xFF;
                vtx->v.cn[3] = points->entries[prev].alpha;
                vtx->v.flag = 0;
                vtx++;
                {
                    Vtx *v = vtx;

                    v->v.ob[0] = to.x - dx;
                    v->v.ob[1] = to.y;
                    v->v.ob[2] = to.z + dz;
                    v->v.tc[0] = 0x7FF;
                    v->v.tc[1] = points->entries[prev].angle;
                    v->v.cn[0] = 0xFF;
                    v->v.cn[1] = 0xFF;
                    v->v.cn[2] = 0xFF;
                    v->v.cn[3] = points->entries[prev].alpha;
                    v->v.flag = 0;
                    vtx = v + 1;
                }
                {
                    Gfx *packet = gdl++;

                    packet->words.w0 = 0x01004008;
                    packet->words.w1 = (u32)(vtx - 4);
                }
                {
                    Gfx *packet = gdl++;

                    packet->words.w0 = 0x05000204;
                    packet->words.w1 = 0;
                }
                {
                    Gfx *packet = gdl++;

                    packet->words.w0 = 0x05020604;
                    packet->words.w1 = 0;
                }
                wrap = points->entries[index].angle < points->entries[prev].angle;
                index = prev;
                if (wrap) {
                    func_10022EC0(vtx, vtx - 2, sizeof(Vtx) * 2);
                    vtx[-2].v.tc[1] -= 0x4000;
                    vtx++;
                    vtx[-2].v.tc[1] -= 0x4000;
                    vtx++;
                }
                prev--;
                if (prev < 0) { prev = trail->capacity - 1; }
                from = points->entries[index].position;
                to = points->entries[prev].position;
            } while (index != trail->tail);
        }
    }
    return gdl;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151CDE20 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1FA770/func_151CDE20.s")
struct Game1FA770Object {
    u8 pad0[0x1E];
    volatile u16 flags;
    u8 pad20[0x10];
    s8 field_30;
};

void func_151CE47C(Game1FA770Object *arg0) {
    arg0->field_30 = 0;
    *(u16 *)&arg0->flags &= 0xFFFD;
    arg0->flags = *(u16 *)&arg0->flags | 8;
}
void func_151CE49C(void *arg0) {
    s32 sp1C;
    u8 *state;

    state = *(u8 **)((u8 *)arg0 + 0x98);
    sp1C = *(s32 *)(state + 0x48);
    func_151494E0(&sp1C, 0x23);
    func_151478F4(arg0);
}
void func_151CE4DC(void *arg0) {
    s32 sp1C;
    u8 *state;

    state = *(u8 **)((u8 *)arg0 + 0x98);
    sp1C = *(s32 *)(state + 0x48);
    func_151494E0(&sp1C, 0x23);
    func_15147928(arg0);
}
void *func_151CE634(s32);
void func_1515C1A0(void *, void *, f32 *, f32 *);
s32 func_1505D024(void *, s32, u16, s32);

typedef struct {
    f32 position[3];
    u8 unkC[0x10];
} Game1FA770TrailPoint;

void func_151CE51C(void *arg0, void *arg1) {
    f32 position[3];
    f32 radius;
    f32 height;
    u8 *obj;

    obj = func_151CE634(*(s32 *)((u8 *)arg1 + 0x18));
    if (obj != 0) {
        func_1515C1A0(arg0, position, &radius, &height);
        if (*(u16 *)(obj + 0x1E) & 8) {
            f32 bottom;
            f32 level;

            bottom = position[1] - height;
            if (*(s8 *)(obj + 0x2C) > 0) {
                s32 index;
                Game1FA770TrailPoint *points;

                index = *(s8 *)(obj + 0x2E) - 1;
                if (index < 0) {
                    index = obj[0x25] - 1;
                }
                points = *(Game1FA770TrailPoint **)(obj + 0x94);
                level = points[index].position[1];
            } else {
                return;
            }
            if (bottom <= level) {
                func_1505D024(arg0, 0x60019, 0, -1);
            }
        } else {
            f32 top;
            f32 level;

            top = position[1] + height;
            if (*(s8 *)(obj + 0x2C) > 0) {
                Game1FA770TrailPoint *points;

                points = *(Game1FA770TrailPoint **)(obj + 0x94);
                level = points[*(s8 *)(obj + 0x2D)].position[1];
            } else {
                return;
            }
            if (level <= top) {
                func_1505D024(arg0, 0x60019, 0, -1);
            }
        }
    }
}
extern s32 D_800A5760[];
extern u8 D_800DCE50[];
extern s8 D_800DD190[];

void *func_151CE634(s32 arg0) {
    u8 i;
    s32 j;
    u8 *node;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            for (node = ((u8 **)&D_800DCE50[j * 0x1A0])[D_800A5760[i]]; node != 0; node = *(u8 **)(node + 8)) {
                if (*(s32 *)(node + 0x20) == 0xB) {
                    u8 *owner = *(u8 **)(node + 0x98);

                    if (arg0 == *(s32 *)(owner + 0x48)) {
                        return node;
                    }
                }
            }
        }
    }
    return 0;
}
