#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1FA770.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

/* The three trail textures of func_151CDE20. Only game_1FC830 reads the rest: attachment points and resource ids of
 * seven burst pieces (func_151CFA4C), two beam starts, the beam end and two joints (func_151D014C), and the points of
 * func_151D09A8 and func_151D10E4.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 D_800AAEE0[3] = { 25, 26, 192 };
const f32 D_800AAEEC[7][3] = {
    { 12.219999f, 63.100998f, -34.88f },
    { 59.459f, 27.048f, 23.373001f },
    { -30.837f, 62.339996f, 27.969f },
    { 36.037003f, -40.093f, -43.316998f },
    { -41.902f, -24.303999f, -39.914f },
    { -51.708f, -18.105f, 40.625f },
    { 14.183f, -58.028f, 35.02f },
};
const Game1FC830ImpactResources D_800AAF40 = { { 111, 112, 113, 114, 115, 116, 117 } };
const Vec3f D_800AAF5C[2] = { { -109.0f, -87.0f, 31.0f }, { 109.0f, -87.0f, 31.0f } };
const Vec3f D_800AAF74 = { -1.0f, -27.0f, 1.0f };
const u8 D_800AAF80[2] = { 23, 34 };
const Vec3f D_800AAF84 = { 0.0f, -26.0f, -20.0f };
const Vec3f D_800AAF90 = { 0.0f, 29.0f, 131.0f };
const Vec3f D_800AAF9C[2] = { { 100.0f, 8.0f, -20.0f }, { -100.0f, 8.0f, -20.0f } };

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
    packet.field_4 = ((struct178 *)arg0)->unk_18.w;
    packet.field_8 = 0;
    packet.field_C = (s8) ((struct178 *)arg0)->unk_1C.w;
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
            ((struct178 *)state->object)->disabled = 0;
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
        ((struct178 *)state->object)->disabled = 1;
    }
}

void *func_15147A80(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);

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
    data.values[4] = 0.030000001f;
    data.values[2] = 0.0f;
    data.values[3] = 0.0f;
    data.values[1] = vertical * 0.125f;
    data.values[5] = 0.040000003f;
    data.values[6] = spawn.position.x;
    data.values[7] = spawn.position.z;
    data.values[9] = vertical * 0.875f;
    data.values[13] = data.values[9];
    data.values[10] = vertical * 0.0625f;
    data.values[11] = 0.0f;
    data.values[12] = 0.055000003f;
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
    EffectLink link;
    u8 unk_0C[4];
    Vec3f position;
    u8 unk_1C[2];
    u16 flags;
    s32 unk_20;
    u8 unk_24;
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

typedef struct Game1FA770FadePoint {
    Vec3f position;
    u8 unk_0C[8];
    s16 alpha;
    u8 unk_16[6];
} Game1FA770FadePoint;

s32 func_151CDB94(TrailEffect *arg0) {
    Game1FA770FadePoint *base;
    s32 prev;
    s32 i;
    Game1FA770FadePoint *first;
    Game1FA770FadePoint *entry;
    f32 span;
    f32 inv;
    f32 diff;
    f32 scale;
    f32 ratio;

    base = arg0->points;
    if (arg0->count <= 0) {
        return 1;
    }
    prev = arg0->head - 1;
    if (prev < 0) {
        prev = arg0->capacity - 1;
    }
    first = &base[arg0->tail];
    span = fabsf((prev + base)->position.y - first->position.y);
    if (span == 0.0f) {
        return 1;
    }
    inv = 1.0f / span;
    scale = inv * 10.0f;
    i = arg0->tail;
    do {
        entry = &base[i];
        diff = entry->position.y - first->position.y;
        entry->alpha = 0xFF;
        if (diff < span * 0.19700001f) {
            ratio = inv * 5.076142f;
            entry->alpha = (u32)(diff * ratio * 255.0f) & 0xFF;
        } else if (span - span * 0.1f < diff) {
            entry->alpha = (u32)((span - diff) * scale * 255.0f) & 0xFF;
        }
        i++;
        if (i >= arg0->capacity) {
            i = 0;
        }
    } while (i != arg0->head);
    return 1;
}
void func_151D5D60(void *, s16, s32, void **, u8 *);
s32 func_15142E24(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142B7C(Gfx *, s32, s32);
Gfx *func_15142FBC(Gfx *, s32, s32, u8 *);

/*
 * Draws the trail as a ribbon of quads, two vertices per particle.
 * RULE-EXCEPTION: interchangeable forms, the merged assignments in the three wrap
 * tests before the loop and the explicit `!= 0` select ugen's node numbering, which
 * keeps vtx in $t2 for the loop's second vertex (ROM 0x151CE2B8-0x151CE320). Splitting
 * any one of those tests, or dropping only the `!= 0`, reloads vtx before the stores
 * there; merging just two of the tests without the `!= 0` also matches. The numbering
 * also depends on func_151CD7BC, so check this function again after editing that one.
 */
Gfx *func_151CDE20(Game1FA770Trail *trail, Gfx *gdl, s16 view) {
    Vtx_t *vtx;
    Game1FA770Particle *points;
    Game1FA770Owner *owner;
    u8 changed;
    s32 index;
    s32 previous;
    Vec3f next;
    Vec3f first;
    f32 offsetZ;
    f32 offsetX;

    if (trail->count >= 2) {
        func_151D5D60(trail->buffers, view, (trail->capacity * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
        if (vtx != NULL) {
            owner = trail->owner;
            points = trail->particles;
            changed = 1;
            gdl = (Gfx *)func_15142E24((s32)gdl, (s32)&D_80090B60[D_800AAEE0[owner->texture]], 0, 0, 0, 0, D_800AAEE0[owner->texture], 0, 0, &changed, 3);
            gdl = func_1513F4E4(gdl, 0x4E, &changed);
            gdl = func_15142B7C(gdl, 0x200005, 0x1F0600);
            gdl = func_15142FBC(gdl, D_800D2C9C | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, D_800A4AC8[3][0] | D_800A4AC8[3][1], &changed);
            if ((trail->flags & 2) != 0) {
                if ((index = trail->head - 1) < 0) {
                    index = trail->capacity - 1;
                }
                first = trail->position;
                previous = index;
            } else {
                if ((previous = trail->head - 1) < 0) {
                    previous = trail->capacity - 1;
                }
                if ((index = previous - 1) < 0) {
                    index = trail->capacity - 1;
                }
                first = points[previous].position;
            }
            next = points[index].position;
            offsetZ = D_800DD1D8[view] * points[previous].phase;
            offsetX = D_800DD1E8[view] * points[previous].phase;
            vtx->ob[0] = first.x + offsetX;
            vtx->ob[1] = first.y;
            vtx->ob[2] = first.z - offsetZ;
            vtx->tc[0] = 0;
            vtx->tc[1] = points[previous].angle;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = points[previous].alpha;
            vtx->flag = 0;
            vtx++;
            vtx->ob[0] = first.x - offsetX;
            vtx->ob[1] = first.y;
            vtx->ob[2] = first.z + offsetZ;
            vtx->tc[0] = 0x7FF;
            vtx->tc[1] = points[previous].angle;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = points[previous].alpha;
            vtx->flag = 0;
            vtx++;
            do {
                offsetZ = D_800DD1D8[view] * points[index].phase;
                offsetX = D_800DD1E8[view] * points[index].phase;
                vtx->ob[0] = next.x + offsetX;
                vtx->ob[1] = next.y;
                vtx->ob[2] = next.z - offsetZ;
                vtx->tc[0] = 0;
                vtx->tc[1] = points[index].angle;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = points[index].alpha;
                vtx->flag = 0;
                vtx++;
                vtx->ob[0] = next.x - offsetX;
                vtx->ob[1] = next.y;
                vtx->ob[2] = next.z + offsetZ;
                vtx->tc[0] = 0x7FF;
                vtx->tc[1] = points[index].angle;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = points[index].alpha;
                vtx->flag = 0;
                vtx++;
                gSPVertex(gdl++, vtx - 4, 4, 0);
                gSP1Triangle(gdl++, 0, 1, 2, 0);
                gSP1Triangle(gdl++, 1, 3, 2, 0);
                if (points[previous].angle < points[index].angle) {
                    func_10022EC0(vtx, vtx - 2, 2 * sizeof(Vtx_t));
                    vtx[-2].tc[1] -= 0x4000;
                    vtx++;
                    vtx[-2].tc[1] -= 0x4000;
                    vtx++;
                }
                previous = index;
                if (--index < 0) {
                    index = trail->capacity - 1;
                }
                /* The ROM makes this copy (0x151CE404-0x151CE420), though nothing reads it. */
                first = points[previous].position;
                next = points[index].position;
            } while (previous != trail->tail);
        }
    }
    return gdl;
}
struct Game1FA770Object {
    u8 pad0[0x1E];
    u16 flags;
    u8 pad20[0x10];
    s8 field_30;
};

void func_151CE47C(Game1FA770Object *arg0) {
    arg0->field_30 = 0;
    arg0->flags &= 0xFFFD;
    arg0->flags |= 8;
}
void func_151CE49C(TrailEffect *arg0) {
    s32 sp1C;
    Game1CD4C0Data *state;

    state = arg0->data;
    sp1C = state->id;
    func_151494E0(&sp1C, 0x23);
    func_151478F4(arg0);
}
void func_151CE4DC(TrailEffect *arg0) {
    s32 sp1C;
    Game1CD4C0Data *state;

    state = arg0->data;
    sp1C = state->id;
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

void func_151CE51C(struct127 *arg0, struct178 *arg1) {
    f32 position[3];
    f32 radius;
    f32 height;
    Game1FA770Trail *obj;

    obj = func_151CE634(arg1->unk_18.w);
    if (obj != 0) {
        func_1515C1A0(arg0, position, &radius, &height);
        if (obj->flags & 8) {
            f32 bottom;
            f32 level;

            bottom = position[1] - height;
            if (obj->count > 0) {
                s32 index;
                Game1FA770TrailPoint *points;

                index = obj->head - 1;
                if (index < 0) {
                    index = obj->capacity - 1;
                }
                points = (Game1FA770TrailPoint *)obj->particles;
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
            if (obj->count > 0) {
                Game1FA770TrailPoint *points;

                points = (Game1FA770TrailPoint *)obj->particles;
                level = points[obj->tail].position[1];
            } else {
                return;
            }
            if (level <= top) {
                func_1505D024(arg0, 0x60019, 0, -1);
            }
        }
    }
}

void *func_151CE634(s32 arg0) {
    u8 i;
    s32 j;
    EffectLink *node;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            for (node = D_800DCE50[j][D_800A5760[i]]; node != 0; node = node->next) {
                if (((Game1FA770Trail *)node)->unk_20 == 0xB) {
                    Game1FA770Owner *owner = ((Game1FA770Trail *)node)->owner;

                    if (arg0 == owner->id) {
                        return node;
                    }
                }
            }
        }
    }
    return 0;
}
