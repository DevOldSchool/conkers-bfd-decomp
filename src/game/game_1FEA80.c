#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

/*
 * Reviewed source unit: src/game/game_1FEA80.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups_final.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151D15D0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct {
    u8 *owner;
    u8 pad04[8];
    f32 limit;
    f32 widthBase;
    f32 widthScale;
    f32 alphaScale;
    f32 ownerScale;
} Game1FEA80TrailState;

typedef struct {
    f32 x, y, z, length;
    u8 pad10[4];
    u8 alpha;
    u8 pad15[7];
    f32 width;
    u8 pad20[8];
} Game1FEA80TrailPoint;

typedef struct Game1FEA80Vec2 {
    f32 x, z;
} Game1FEA80Vec2;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 func_15144528(f32, f32, f32);
extern f32 D_800AB0A8, D_800AB0AC;
extern s32 D_800BE9E4;

typedef struct Game1FEA80Body {
    u8 *model;
    u8 unk_04[0x14];
    Vec3f position;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    f32 speed;
} Game1FEA80Body;
typedef struct Game1FEA80Owner {
    u8 unk_00[0x28];
    Game1FEA80Body body;
} Game1FEA80Owner;
typedef struct {
    Game1FEA80Owner *owner;
    f32 texture;
    u8 unk_08[4];
    f32 limit;
    f32 widthBase;
    f32 widthScale;
    f32 alphaScale;
    f32 ownerScale;
} Game1FEA80TrailStateR42;
typedef struct {
    f32 x, y, z, length;
    f32 inverseLength;
    u8 alpha;
    u8 pad15[3];
    f32 texture;
    f32 width;
    Game1FEA80Vec2 direction;
} Game1FEA80TrailPointR42;
typedef struct {
    u8 pad00[0x10];
    Vec3f position;
    s16 field1C;
    u16 flags;
    u8 pad20[5];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 head;
    s8 tail;
    u8 pad2F[0x65];
    Game1FEA80TrailPointR42 *points;
    Game1FEA80TrailStateR42 *state;
} Game1FEA80TrailActorR42;
#if 0 /* CONKER_DEFERRED_CANDIDATE func_151D15D0 CURRENT (240) */
s32 func_151D15D0(Game1FEA80TrailActorR42 *arg0) {
    Game1FEA80TrailStateR42 *state;
    Game1FEA80TrailPointR42 *points;
    Game1FEA80Owner *owner;
    Game1FEA80Body *body;
    Game1FEA80TrailPointR42 *current;
    f32 speed;
    f32 texture;

    state = arg0->state;
    points = arg0->points;
    owner = state->owner;
    body = &owner->body;
    if (D_800BE9E4 > 0) {
        arg0->position = body->position;
        arg0->flags |= 4;
        current = &points[arg0->tail];
        *(Vec3f *)&current->x = arg0->position;
        current->length = body->speed;
        speed = sqrtf(body->velocityX * body->velocityX + body->velocityZ * body->velocityZ);
        if (speed == 0.0f) {
            current->inverseLength = 1.0f;
        } else {
            current->inverseLength = 1.0f / speed;
        }
        current->width = 100.0f;
        current->texture = state->texture;
        current->alpha = 255;
        state->texture += current->length * D_800AB0A8;
        texture = func_15144528(state->texture, 8192.0f, 0.0f);
        state->texture = texture;
        if (speed != 0) {
            current->direction.x = -body->velocityZ * current->inverseLength;
            current->direction.z = body->velocityX * current->inverseLength;
        } else {
            current->direction.x = 0.0f;
            current->direction.z = 0.0f;
        }
        arg0->tail++;
        if (arg0->tail == arg0->capacity) arg0->tail = 0;
        arg0->count++;
        if (arg0->tail == arg0->head) {
            arg0->head++;
            if (arg0->head == arg0->capacity) arg0->head = 0;
            arg0->count--;
        }
        if (arg0->count >= 3) {
            s16 index;
            s16 previous;

            index = arg0->tail - 1;
            if (index < 0) index = arg0->capacity - 1;
            index--;
            if (index < 0) index = arg0->capacity - 1;
            previous = index - 1;
            if (previous < 0) previous = arg0->capacity - 1;
            if (current->length != 0) {
                Game1FEA80TrailPointR42 *middle;

                middle = &points[index];
                if (middle->length != 0) {
                    Game1FEA80TrailPointR42 *older;
                    f32 previousInverse;
                    Game1FEA80Vec2 previousDirection;
                    f32 nextX;
                    f32 nextZ;
                    Game1FEA80Vec2 normal;
                    f32 magnitude;

                    older = &points[previous];
                    previousInverse = middle->inverseLength;
                    nextX = (current->x - middle->x) * current->inverseLength;
                    nextZ = (current->z - middle->z) * current->inverseLength;
                    previousDirection.x = (older->x - middle->x) * previousInverse;
                    previousDirection.z = (older->z - middle->z) * previousInverse;
                    normal.x = -(nextZ - previousDirection.z);
                    normal.z = nextX - previousDirection.x;
                    magnitude = normal.x * normal.x + normal.z * normal.z;
                    if (D_800AB0AC < magnitude) {
                        f32 inverse = 1.0f / sqrtf(magnitude);

                        normal.x *= inverse;
                        normal.z *= inverse;
                        middle->direction = normal;
                    } else {
                        middle->direction.x = 0.0f;
                        middle->direction.z = 0.0f;
                    }
                }
            }
        }
    }
    return 1;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151D15D0 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1FEA80/func_151D15D0.s")
typedef struct {
    u8 pad00[0x1C];
    s16 field1C;
    u16 flags;
    u8 pad20[5];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 head;
    s8 tail;
    u8 pad2F[0x65];
    Game1FEA80TrailPoint *points;
    Game1FEA80TrailState *state;
} Game1FEA80TrailActor;

s32 func_151D197C(Game1FEA80TrailActor *arg0) {
    Game1FEA80TrailState *state;
    Game1FEA80TrailPoint *points;
    f32 total;
    f32 inverse;
    s32 count;

    state = arg0->state;
    points = arg0->points;
    if (state->owner != NULL) {
        u8 *model = *(u8 **)(state->owner + 0x28);

        state->ownerScale = *(f32 *)(model + 0x14C);
    }
    count = arg0->count;
    if (count >= 2) {
        f32 limit;
        s32 index;
        s32 current;
        Game1FEA80TrailPoint *point;

        total = 0.0f;
        index = arg0->tail - 1;
        if (index < 0) index = arg0->capacity - 1;
        if (index != arg0->head) {
            limit = state->limit;
            do {
                current = index;
                index--;
                if (index < 0) index = arg0->capacity - 1;
                point = &points[current];
                total += point->length;
                if (limit < total) {
                    if (point->length != 0) {
                        Game1FEA80TrailPoint *next;
                        f32 ratio;
                        f32 nx, ny, nz;
                        f32 dx, dy, dz;

                        ratio = (total - limit) / point->length;
                        next = &points[index];
                        nx = next->x; ny = next->y; nz = next->z;
                        dx = nx - point->x; dy = ny - point->y; dz = nz - point->z;
                        next->x = nx - dx * ratio;
                        next->y = ny - dy * ratio;
                        next->z = nz - dz * ratio;
                        point->length *= 1.0f - ratio;
                    }
                    if (index != arg0->head) {
                        do {
                            arg0->head++;
                            if (arg0->head == arg0->capacity) {
                                arg0->head = 0;
                            }
                            arg0->count--;
                        } while (index != arg0->head);
                    }
                    limit = state->limit;
                    total = limit;
                }
            } while (index != arg0->head);
            count = arg0->count;
        }
        inverse = total != 0 ? 1.0f / total : 0.0f;
    }
    if (count >= 2) {
        f32 remaining;
        f32 widthFactor;
        f32 alphaFactor;
        s32 index;

        index = arg0->tail;
        remaining = total;
        widthFactor = state->widthScale * state->ownerScale * inverse;
        alphaFactor = state->alphaScale * inverse;
        do {
            Game1FEA80TrailPoint *point;

            index--;
            if (index < 0) index = arg0->capacity - 1;
            point = &points[index];
            point->width = state->widthBase * state->ownerScale + remaining * widthFactor;
            point->alpha = remaining * alphaFactor;
            remaining -= point->length;
        } while (index != arg0->head);
    }
    if ((arg0->flags & 1) && (arg0->flags & 8)) {
        *((s8 *)state + 8) = arg0->field1C * 6;
    }
    return 1;
}
typedef struct Game1FEA80RibbonPoint {
    Vec3f position;
    u8 pad0C[8];
    u8 alpha;
    u8 pad15[3];
    f32 texture;
    f32 width;
    f32 directionX;
    f32 directionZ;
} Game1FEA80RibbonPoint;

typedef struct Game1FEA80RibbonVertex {
    s16 x, y, z;
    s16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Game1FEA80RibbonVertex;

typedef struct Game1FEA80RibbonState {
    u8 pad0[8];
    u8 alpha;
} Game1FEA80RibbonState;

void *func_10022EC0(void *, const void *, u32);
void func_151D5D60(void *, s16, s32, void **, u8 *);
s32 func_15142E24(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *func_15142B7C(Gfx *, s32, s32);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, s32, s32, u8 *);
extern u8 D_80091430[];
extern s32 D_800A4AC8[][2];
extern s32 D_800D2C9C;

Gfx *func_151D1C98(u8 *arg0, Gfx *arg1, s16 arg2) {
    Game1FEA80RibbonState *state;
    Vec3f next;
    Vec3f first;
    Game1FEA80RibbonPoint *points;
    s32 index;
    s32 previous;
    u8 flag;
    u8 nextAlpha;
    f32 firstX;
    f32 firstZ;
    f32 nextX;
    f32 nextZ;
    f32 firstTexture;
    f32 nextTexture;
    u16 firstAlpha;
    Game1FEA80RibbonVertex *vtx;

    if (*(s8 *)(arg0 + 0x2C) < 2) {
        return arg1;
    }
    state = *(Game1FEA80RibbonState **)(arg0 + 0x98);
    points = *(Game1FEA80RibbonPoint **)(arg0 + 0x94);
    func_151D5D60(arg0 + 0x84, arg2, (arg0[0x25] * 2 + 10) * sizeof(Game1FEA80RibbonVertex), (void **)&vtx, NULL);
    if (vtx == NULL) {
        return arg1;
    }
    flag = 1;
    arg1 = (Gfx *)func_15142E24((s32)arg1, (s32)D_80091430, 0, 0, 0, 0, 0xBC, 0, 0, &flag, 3);
    arg1 = func_15142B7C(arg1, 0x220005, 0x1D0600);
    arg1 = func_1513F4E4(arg1, 0x4C, &flag);
    arg1 = func_15142FBC(arg1, D_800D2C9C | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, D_800A4AC8[1][0] | D_800A4AC8[1][1], &flag);
    previous = *(s8 *)(arg0 + 0x2E) - 1;
    if (previous < 0) {
        previous = arg0[0x25] - 1;
    }
    index = previous - 1;
    if (index < 0) {
        index = arg0[0x25] - 1;
    }
    first = points[previous].position;
    firstX = points[previous].width * points[previous].directionX;
    firstZ = points[previous].width * points[previous].directionZ;
    firstAlpha = (points[previous].alpha * state->alpha) >> 8;
    firstTexture = points[previous].texture;
    next = points[index].position;
    nextX = points[index].width * points[index].directionX;
    nextZ = points[index].width * points[index].directionZ;
    nextAlpha = (points[index].alpha * state->alpha) >> 8;
    nextTexture = points[index].texture;
    vtx->x = first.x + firstX;
    vtx->y = first.y;
    vtx->z = first.z + firstZ;
    vtx->a = firstAlpha;
    vtx->t = firstTexture;
    vtx->s = 0x7FF;
    vtx->flag = 0;
    vtx++;
    vtx->x = first.x - firstX;
    vtx->y = first.y;
    vtx->z = first.z - firstZ;
    vtx->a = firstAlpha;
    vtx->t = firstTexture;
    vtx->s = 0;
    vtx->flag = 0;
    vtx++;
    do {
        vtx->x = next.x + nextX;
        vtx->y = next.y;
        vtx->z = next.z + nextZ;
        vtx->a = nextAlpha;
        vtx->t = nextTexture;
        vtx->s = 0x7FF;
        vtx->flag = 0;
        vtx++;
        vtx->x = next.x - nextX;
        vtx->y = next.y;
        vtx->z = next.z - nextZ;
        vtx->a = nextAlpha;
        vtx->t = nextTexture;
        vtx->s = 0;
        vtx->flag = 0;
        vtx++;
        gSPVertex(arg1++, vtx - 4, 4, 0);
        gSP2Triangles(arg1++, 0, 1, 2, 0, 1, 3, 2, 0);
        if (firstTexture < nextTexture) {
            func_10022EC0(vtx, vtx - 2, 0x20);
            vtx[-2].t -= 0x2000;
            vtx++;
            vtx[-2].t -= 0x2000;
            vtx++;
        }
        previous = index;
        index--;
        if (index < 0) {
            index = arg0[0x25] - 1;
        }
        if (previous != *(s8 *)(arg0 + 0x2D)) {
            next = points[index].position;
            nextX = points[index].width * points[index].directionX;
            firstTexture = points[previous].texture;
            nextZ = points[index].width * points[index].directionZ;
            nextTexture = points[index].texture;
            nextAlpha = (points[index].alpha * state->alpha) >> 8;
        }
    } while (previous != *(s8 *)(arg0 + 0x2D));
    return arg1;
}
typedef struct Game1FEA80Leaf {
    u8 pad0[0x30];
    s32 field_30;
} Game1FEA80Leaf;

typedef struct Game1FEA80Object {
    u8 pad0[0x98];
    Game1FEA80Leaf **field_98;
} Game1FEA80Object;

void func_151D223C(Game1FEA80Object *arg0) {
    register Game1FEA80Leaf **link = arg0->field_98;
    register Game1FEA80Leaf *leaf = *link;

    if (leaf) {
        leaf->field_30 = 0;
    }
}
void func_151D2258(Game1FEA80Object *arg0) {
    func_151D223C(arg0);
    func_151478F4(arg0);
}
void func_151D2284(Game1FEA80Object *arg0) {
    func_151D223C(arg0);
    func_15147928(arg0);
}
